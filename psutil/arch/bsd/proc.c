/*
 * Copyright (c) 2009, Jay Loden, Giampaolo Rodola'. All rights reserved.
 * Use of this source code is governed by a BSD-style license that can be
 * found in the LICENSE file.
 */

#include <Python.h>
#include <kvm.h>
#include <sys/param.h>
#include <sys/proc.h>
#include <sys/sysctl.h>
#include <sys/types.h>
#include <sys/file.h>
#include <sys/vnode.h>
#ifdef PSUTIL_FREEBSD
    #include <sys/user.h>
    #include <libutil.h>
#endif

#include "../../arch/all/init.h"


#ifdef PSUTIL_FREEBSD
    #define KP(field)    kp.ki_##field
    #define KP_RU(field) kp.ki_rusage.ru_##field
#else
    #define KP(field)    kp.p_##field
    #define KP_RU(field) kp.p_uru_##field
#endif


// Collect different info about a process in one shot and return them
// as a Python dict.
PyObject *
psutil_proc_oneshot_kinfo(PyObject *self, PyObject *args) {
    pid_t pid;
    long rss;
    long vms;
    long memtext;
    long memdata;
    long memstack;
    long peak_rss;
    long ttynr;
    int oncpu;
    int status;
    double create_time;
    double user_time;
    double sys_time;
    double ch_user_time;
    double ch_sys_time;
#ifdef PSUTIL_NETBSD
    struct kinfo_proc2 kp;
#else
    struct kinfo_proc kp;
#endif
    long pagesize = psutil_getpagesize();
    char name_buf[256];  // buffer for process name
    PyObject *py_name = NULL;
    PyObject *dict = PyDict_New();

    if (!dict)
        return NULL;
    if (!PyArg_ParseTuple(args, _Py_PARSE_PID, &pid))
        goto error;
    if (psutil_kinfo_proc(pid, &kp) == -1)
        goto error;

    // Process name
#ifdef PSUTIL_FREEBSD
    str_format(name_buf, sizeof(name_buf), "%s", kp.ki_comm);
#elif defined(PSUTIL_OPENBSD) || defined(PSUTIL_NETBSD)
    str_format(name_buf, sizeof(name_buf), "%s", kp.p_comm);
#endif
    py_name = PyUnicode_DecodeFSDefault(name_buf);
    if (!py_name) {
        // If decoding fails, fall back to None safely
        PyErr_Clear();
        py_name = Py_None;
        Py_INCREF(py_name);
    }

    // Calculate memory.
#ifdef PSUTIL_FREEBSD
    rss = (long)kp.ki_rssize * pagesize;
    vms = (long)kp.ki_size;
    memtext = (long)kp.ki_tsize * pagesize;
    memdata = (long)kp.ki_dsize * pagesize;
    memstack = (long)kp.ki_ssize * pagesize;
    peak_rss = kp.ki_rusage.ru_maxrss * 1024;  // expressed in KB
#else
    rss = (long)kp.p_vm_rssize * pagesize;
    peak_rss = kp.p_uru_maxrss * 1024;  // expressed in KB
#ifdef PSUTIL_OPENBSD
    // VMS, this is how ps determines it on OpenBSD:
    // https://github.com/openbsd/src/blob/
    //     588f7f8c69786211f2d16865c552afb91b1c7cba/bin/ps/print.c#L505
    vms = (long)(kp.p_vm_dsize + kp.p_vm_ssize + kp.p_vm_tsize) * pagesize;
#elif PSUTIL_NETBSD
    // VMS, this is how top determines it on NetBSD:
    // https://github.com/IIJ-NetBSD/netbsd-src/blob/master/external/
    //     bsd/top/dist/machine/m_netbsd.c
    vms = (long)kp.p_vm_msize * pagesize;
#endif
    memtext = (long)kp.p_vm_tsize * pagesize;
    memdata = (long)kp.p_vm_dsize * pagesize;
    memstack = (long)kp.p_vm_ssize * pagesize;
#endif

    // kernel doesn't always update peak_rss atomically, so rss can
    // briefly exceed it. Difference is almost always 16KB. peak_rss is
    // 0 for kernel/root PIDs: we leave it as-is so the caller knows it
    // can't be relied upon.
    if (peak_rss < rss && peak_rss != 0) {
        psutil_debug(
            "pid: %ld, ru_maxrss (%ld KB) < rss (%ld KB); using rss as "
            "peak_rss",
            (long)pid,
            peak_rss / 1024,
            rss / 1024
        );
        peak_rss = rss;  // use rss as peak_rss
    }

#ifdef PSUTIL_FREEBSD
    create_time = PSUTIL_TV2DOUBLE(kp.ki_start);
    user_time = PSUTIL_TV2DOUBLE(kp.ki_rusage.ru_utime);
    sys_time = PSUTIL_TV2DOUBLE(kp.ki_rusage.ru_stime);
    ch_user_time = PSUTIL_TV2DOUBLE(kp.ki_rusage_ch.ru_utime);
    ch_sys_time = PSUTIL_TV2DOUBLE(kp.ki_rusage_ch.ru_stime);
#else
    create_time = PSUTIL_KPT2DOUBLE(kp.p_ustart);
    user_time = PSUTIL_KPT2DOUBLE(kp.p_uutime);
    sys_time = PSUTIL_KPT2DOUBLE(kp.p_ustime);
    // OpenBSD and NetBSD only provide children user + system times
    // summed together
    ch_user_time = PSUTIL_KPT2DOUBLE(kp.p_uctime);
    ch_sys_time = 0;
#endif

#ifdef PSUTIL_FREEBSD
    // what CPU we're on; top was used as an example:
    // https://svnweb.freebsd.org/base/head/usr.bin/top/machine.c?
    //     view=markup&pathrev=273835
    // XXX - note: for "intr" PID this is -1.
    if (kp.ki_stat == SRUN && kp.ki_oncpu != NOCPU)
        oncpu = kp.ki_oncpu;
    else
        oncpu = kp.ki_lastcpu;
#else
    // On Net/OpenBSD we have kp.p_cpuid but it appears it's always
    // set to KI_NOCPU. Even if it's not, ki_lastcpu does not exist
    // so there's no way to determine where "sleeping" processes
    // were. Not supported.
    oncpu = -1;
#endif

#ifdef PSUTIL_NETBSD
    // p_stat is the LWP status, except for a dying process, where it
    // holds the process status instead. The 2 sets of values overlap
    // (e.g. SDYING == LSSLEEP), so a process which is exiting would
    // look like it's sleeping. Report all such states as zombie.
    status = PSUTIL_KINFO_ZOMBIE(kp) ? LSZOMB : kp.p_stat;
#else
    status = KP(stat);
#endif

    // Controlling terminal, normalized to -1 when there's none.
#ifdef PSUTIL_FREEBSD
    ttynr = kp.ki_tdev == NODEV ? -1 : (long)kp.ki_tdev;
#else
    ttynr = kp.p_tdev == (uint32_t)NODEV ? -1 : (long)kp.p_tdev;
#endif

    // clang-format off
    if (!pydict_add(dict, "ppid", _Py_PARSE_PID, KP(ppid))) goto error;
    if (!pydict_add(dict, "status", "i", status)) goto error;
    if (!pydict_add(dict, "real_uid", "l", (long)KP(ruid))) goto error;
    if (!pydict_add(dict, "effective_uid", "l", (long)KP(uid))) goto error;
    if (!pydict_add(dict, "saved_uid", "l", (long)KP(svuid))) goto error;
    if (!pydict_add(dict, "real_gid", "l", (long)KP(rgid))) goto error;
    if (!pydict_add(dict, "effective_gid", "l", (long)KP(groups)[0])) goto error;
    if (!pydict_add(dict, "saved_gid", "l", (long)KP(svgid))) goto error;
    if (!pydict_add(dict, "ttynr", "l", ttynr)) goto error;
    if (!pydict_add(dict, "create_time", "d", create_time)) goto error;
    if (!pydict_add(dict, "ctx_switches_vol", "l", (long)KP_RU(nvcsw))) goto error;
    if (!pydict_add(dict, "ctx_switches_unvol", "l", (long)KP_RU(nivcsw))) goto error;
    if (!pydict_add(dict, "read_io_count", "l", (long)KP_RU(inblock))) goto error;
    if (!pydict_add(dict, "write_io_count", "l", (long)KP_RU(oublock))) goto error;
    if (!pydict_add(dict, "user_time", "d", user_time)) goto error;
    if (!pydict_add(dict, "sys_time", "d", sys_time)) goto error;
    if (!pydict_add(dict, "ch_user_time", "d", ch_user_time)) goto error;
    if (!pydict_add(dict, "ch_sys_time", "d", ch_sys_time)) goto error;
    if (!pydict_add(dict, "min_faults", "l", (long)KP_RU(minflt))) goto error;
    if (!pydict_add(dict, "maj_faults", "l", (long)KP_RU(majflt))) goto error;
    if (!pydict_add(dict, "nice", "i", KP(nice) - NZERO)) goto error;
    if (!pydict_add(dict, "rss", "l", rss)) goto error;
    if (!pydict_add(dict, "vms", "l", vms)) goto error;
    if (!pydict_add(dict, "memtext", "l", memtext)) goto error;
    if (!pydict_add(dict, "memdata", "l", memdata)) goto error;
    if (!pydict_add(dict, "memstack", "l", memstack)) goto error;
    if (!pydict_add(dict, "peak_rss", "l", peak_rss)) goto error;
    if (!pydict_add(dict, "cpunum", "i", oncpu)) goto error;
    if (!pydict_add(dict, "name", "O", py_name)) goto error;
    // clang-format on

    Py_DECREF(py_name);
    return dict;

error:
    Py_XDECREF(py_name);
    Py_DECREF(dict);
    return NULL;
}


PyObject *
psutil_proc_name(PyObject *self, PyObject *args) {
    pid_t pid;
#ifdef PSUTIL_NETBSD
    struct kinfo_proc2 kp;
#else
    struct kinfo_proc kp;
#endif
    char str[1000];

    if (!PyArg_ParseTuple(args, _Py_PARSE_PID, &pid))
        return NULL;
    if (psutil_kinfo_proc(pid, &kp) == -1)
        return NULL;

#ifdef PSUTIL_FREEBSD
    str_format(str, sizeof(str), "%s", kp.ki_comm);
#elif defined(PSUTIL_OPENBSD) || defined(PSUTIL_NETBSD)
    str_format(str, sizeof(str), "%s", kp.p_comm);
#endif
    return PyUnicode_DecodeFSDefault(str);
}


PyObject *
psutil_proc_environ(PyObject *self, PyObject *args) {
    int i, cnt = -1;
    long pid;
    char *s, **envs, errbuf[_POSIX2_LINE_MAX];
    PyObject *py_value = NULL, *py_retdict = NULL;
    kvm_t *kd;
#ifdef PSUTIL_NETBSD
    struct kinfo_proc2 *p;
    struct kinfo_proc2 kp;
#else
    struct kinfo_proc *p;
#endif
#ifdef PSUTIL_OPENBSD
    struct kinfo_proc kp;
#endif

    if (!PyArg_ParseTuple(args, "l", &pid))
        return NULL;

#if defined(PSUTIL_FREEBSD)
    kd = kvm_openfiles(NULL, "/dev/null", NULL, 0, errbuf);
#else
    kd = kvm_openfiles(NULL, NULL, NULL, KVM_NO_FILES, errbuf);
#endif
    if (!kd) {
        psutil_convert_kvm_err("kvm_openfiles", errbuf);
        return NULL;
    }

    py_retdict = PyDict_New();
    if (!py_retdict)
        goto error;

#if defined(PSUTIL_FREEBSD)
    p = kvm_getprocs(kd, KERN_PROC_PID, pid, &cnt);
#elif defined(PSUTIL_OPENBSD)
    p = kvm_getprocs(kd, KERN_PROC_PID, pid, sizeof(*p), &cnt);
#elif defined(PSUTIL_NETBSD)
    p = kvm_getproc2(kd, KERN_PROC_PID, pid, sizeof(*p), &cnt);
#endif
    if (!p) {
        psutil_oserror_nsp("kvm_getprocs");
        goto error;
    }
    if (cnt <= 0) {
        psutil_oserror_nsp(cnt < 0 ? kvm_geterr(kd) : "kvm_getprocs: cnt==0");
        goto error;
    }

    // A zombie has no environment.
    if (PSUTIL_KINFO_ZOMBIE(*p)) {
        PyErr_SetString(ZombieProcessError, "kvm_getprocs -> zombie");
        goto error;
    }

    // On *BSD kernels there are a few kernel-only system processes without an
    // environment (See e.g. "procstat -e 0 | 1 | 2 ..." on FreeBSD.)
    // Some system process have no stats attached at all
    // (they are marked with P_SYSTEM.)
    // On FreeBSD, it's possible that the process is swapped or paged out,
    // then there no access to the environ stored in the process' user area.
    // To make unittest suite happy, return an empty environment.
#if defined(PSUTIL_FREEBSD)
    if (!((p)->ki_flag & P_INMEM) || ((p)->ki_flag & P_SYSTEM)) {
        kvm_close(kd);
        return py_retdict;
    }
#elif defined(PSUTIL_OPENBSD)
    if ((p)->p_flag & P_SYSTEM) {
        kvm_close(kd);
        return py_retdict;
    }
#endif

#if defined(PSUTIL_NETBSD)
    envs = kvm_getenvv2(kd, p, 0);
#else
    envs = kvm_getenvv(kd, p, 0);
#endif
    if (!envs) {
        // Map to "psutil" general high-level exceptions
        switch (errno) {
            case 0:
                // Process has cleared it's environment, return empty one
                kvm_close(kd);
                return py_retdict;
            case EPERM:
                psutil_oserror_ad("kvm_getenvv -> EPERM");
                break;
            case ESRCH:
                psutil_oserror_nsp("kvm_getenvv -> ESRCH");
                break;
#if defined(PSUTIL_NETBSD) || defined(PSUTIL_OPENBSD)
            case EBUSY:
                // An exec is in progress (NetBSD: p_reflock is write
                // held; OpenBSD: PS_INEXEC is set).
                psutil_debug(
                    "proc %ld environ(): return empty dict due to EBUSY", pid
                );
                kvm_close(kd);
                return py_retdict;
            case EINVAL:
            case EFAULT:
                // The check above races. EINVAL: zombie, exiting or
                // system proc. EFAULT: started exiting.
                if (psutil_kinfo_proc(pid, &kp) == -1)
                    goto error;  // reaped in the meantime, raises NSP
                if (PSUTIL_KINFO_ZOMBIE(kp))
                    PyErr_SetString(
                        ZombieProcessError, "kvm_getenvv -> zombie"
                    );
                else
                    psutil_oserror_wsyscall("kvm_getenvv");
                break;
#elif defined(PSUTIL_FREEBSD)
            case ENOMEM:
                // Unfortunately, under FreeBSD kvm_getenvv() returns
                // failure for certain processes ( e.g. try
                // "sudo procstat -e <pid of your XOrg server>".)
                // Map the error condition to 'AccessDenied'.
                str_format(
                    errbuf,
                    sizeof(errbuf),
                    "kvm_getenvv(pid=%ld, ki_uid=%d) -> ENOMEM",
                    pid,
                    p->ki_uid
                );
                psutil_oserror_ad(errbuf);
                break;
#endif
            default:
                str_format(
                    errbuf, sizeof(errbuf), "kvm_getenvv(pid=%ld)", pid
                );
                psutil_oserror_wsyscall(errbuf);
                break;
        }
        goto error;
    }

    for (i = 0; envs[i] != NULL; i++) {
        s = strchr(envs[i], '=');
        if (!s)
            continue;
        *s++ = 0;
        py_value = PyUnicode_DecodeFSDefault(s);
        if (!py_value)
            goto error;
        if (PyDict_SetItemString(py_retdict, envs[i], py_value)) {
            goto error;
        }
        Py_DECREF(py_value);
    }

    kvm_close(kd);
    return py_retdict;

error:
    Py_XDECREF(py_value);
    Py_XDECREF(py_retdict);
    kvm_close(kd);
    return NULL;
}


// Return files opened by process as a list of (path, fd) tuples.
// TODO: this is broken as it may report empty paths. 'procstat'
// utility has the same problem see:
// https://github.com/giampaolo/psutil/issues/595
PyObject *
psutil_proc_open_files(PyObject *self, PyObject *args) {
    pid_t pid;
    int i;
    int cnt;
    int regular;
    int fd;
    char *path;
    struct kinfo_file *freep = NULL;
    struct kinfo_file *kif;
#ifdef PSUTIL_NETBSD
    struct kinfo_proc2 kipp;
#else
    struct kinfo_proc kipp;
#endif
    PyObject *py_path = NULL;
    PyObject *py_retlist = PyList_New(0);

    if (py_retlist == NULL)
        return NULL;
    if (!PyArg_ParseTuple(args, _Py_PARSE_PID, &pid))
        goto error;
    if (psutil_kinfo_proc(pid, &kipp) == -1)
        goto error;

    errno = 0;
    freep = kinfo_getfile(pid, &cnt);

    if (freep == NULL) {
#if defined(PSUTIL_OPENBSD)
        if ((pid == 0) && (errno == ESRCH)) {
            psutil_debug(
                "open_files() returned ESRCH for PID 0; forcing `return []`"
            );
            PyErr_Clear();
            return py_retlist;
        }
#else
        psutil_raise_for_pid(pid, "kinfo_getfile()");
#endif
        goto error;
    }

    for (i = 0; i < cnt; i++) {
        kif = &freep[i];

#ifdef PSUTIL_FREEBSD
        regular = (kif->kf_type == KF_TYPE_VNODE)
                  && (kif->kf_vnode_type == KF_VTYPE_VREG);
        fd = kif->kf_fd;
        path = kif->kf_path;
#elif PSUTIL_OPENBSD
        regular = (kif->f_type == DTYPE_VNODE) && (kif->v_type == VREG);
        fd = kif->fd_fd;
        // struct kinfo_file has no path field (FreeBSD has kf_path).
        path = "";
#elif PSUTIL_NETBSD
        regular = (kif->ki_ftype == DTYPE_VNODE) && (kif->ki_vtype == VREG);
        fd = kif->ki_fd;
        // struct kinfo_file has no path field (FreeBSD has kf_path).
        path = "";
#endif
        if (regular == 1) {
            py_path = PyUnicode_DecodeFSDefault(path);
            if (!py_path)
                goto error;
            if (!pylist_append_fmt(py_retlist, "(Oi)", py_path, fd))
                goto error;
            Py_CLEAR(py_path);
        }
    }
    free(freep);
    return py_retlist;

error:
    Py_XDECREF(py_path);
    Py_DECREF(py_retlist);
    if (freep != NULL)
        free(freep);
    return NULL;
}
