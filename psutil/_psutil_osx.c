/*
 * Copyright (c) 2009, Jay Loden, Giampaolo Rodola'. All rights reserved.
 * Use of this source code is governed by a BSD-style license that can be
 * found in the LICENSE file.
 */

#include <Python.h>
#include <sys/types.h>  // NODEV
#include <sys/time.h>   // needed for old macOS versions
#include <sys/proc.h>
#include <netinet/tcp_fsm.h>

#include "arch/all/init.h"
#include "arch/osx/init.h"


static PyMethodDef mod_methods[] = {
    // --- per-process functions
    // clang-format off
    {"proc_cmdline", psutil_proc_cmdline, METH_VARARGS},
    {"proc_cwd", psutil_proc_cwd, METH_VARARGS},
    {"proc_environ", psutil_proc_environ, METH_VARARGS},
    {"proc_exe", psutil_proc_exe, METH_VARARGS},
    {"proc_is_zombie", psutil_proc_is_zombie, METH_VARARGS},
    {"proc_memory_extras", psutil_proc_memory_extras, METH_VARARGS},
    {"proc_memory_footprint", psutil_proc_memory_footprint, METH_VARARGS},
    {"proc_name", psutil_proc_name, METH_VARARGS},
    {"proc_net_connections", psutil_proc_net_connections, METH_VARARGS},
    {"proc_num_fds", psutil_proc_num_fds, METH_VARARGS},
    {"proc_oneshot_kinfo", psutil_proc_oneshot_kinfo, METH_VARARGS},
    {"proc_oneshot_pidtaskinfo", psutil_proc_oneshot_pidtaskinfo, METH_VARARGS},
    {"proc_open_files", psutil_proc_open_files, METH_VARARGS},
    {"proc_threads", psutil_proc_threads, METH_VARARGS},
    // clang-format on

    // --- system-related functions
    {"boot_time", psutil_boot_time, METH_VARARGS},
    {"cpu_count_cores", psutil_cpu_count_cores, METH_VARARGS},
    {"cpu_count_logical", psutil_cpu_count_logical, METH_VARARGS},
    {"cpu_freq", psutil_cpu_freq, METH_VARARGS},
    {"cpu_times", psutil_cpu_times, METH_VARARGS},
    {"disk_io_counters", psutil_disk_io_counters, METH_VARARGS},
    {"disk_partitions", psutil_disk_partitions, METH_VARARGS},
    {"disk_usage_used", psutil_disk_usage_used, METH_VARARGS},
    {"heap_info", psutil_heap_info, METH_VARARGS},
    {"heap_trim", psutil_heap_trim, METH_VARARGS},
    {"memory_physical", psutil_memory_physical, METH_VARARGS},
    {"memory_swap", psutil_memory_swap, METH_VARARGS},
    {"net_io_counters", psutil_net_io_counters, METH_VARARGS},
    {"per_cpu_times", psutil_per_cpu_times, METH_VARARGS},
    {"pids", psutil_pids, METH_VARARGS},
    {"ppid_map", psutil_ppid_map, METH_VARARGS},
    {"sensors_battery", psutil_sensors_battery, METH_VARARGS},

    // --- others
    {"check_pid_range", psutil_check_pid_range, METH_VARARGS},
    {"set_debug", psutil_set_debug, METH_VARARGS},

    {NULL, NULL, 0, NULL}
};


static int
psutil_add_constants(PyObject *mod) {
    PSUTIL_ADD_INT(mod, "version", PSUTIL_VERSION);
    // process status constants, defined in:
    // http://fxr.watson.org/fxr/source/bsd/sys/proc.h?v=xnu-792.6.70#L149
    PSUTIL_ADD_INT(mod, "SIDL", SIDL);
    PSUTIL_ADD_INT(mod, "SRUN", SRUN);
    PSUTIL_ADD_INT(mod, "SSLEEP", SSLEEP);
    PSUTIL_ADD_INT(mod, "SSTOP", SSTOP);
    PSUTIL_ADD_INT(mod, "SZOMB", SZOMB);
    // for process tty
    PSUTIL_ADD_INT(mod, "NODEV", (long)NODEV);
    // connection status constants
    PSUTIL_ADD_INT(mod, "TCPS_CLOSED", TCPS_CLOSED);
    PSUTIL_ADD_INT(mod, "TCPS_CLOSING", TCPS_CLOSING);
    PSUTIL_ADD_INT(mod, "TCPS_CLOSE_WAIT", TCPS_CLOSE_WAIT);
    PSUTIL_ADD_INT(mod, "TCPS_LISTEN", TCPS_LISTEN);
    PSUTIL_ADD_INT(mod, "TCPS_ESTABLISHED", TCPS_ESTABLISHED);
    PSUTIL_ADD_INT(mod, "TCPS_SYN_SENT", TCPS_SYN_SENT);
    PSUTIL_ADD_INT(mod, "TCPS_SYN_RECEIVED", TCPS_SYN_RECEIVED);
    PSUTIL_ADD_INT(mod, "TCPS_FIN_WAIT_1", TCPS_FIN_WAIT_1);
    PSUTIL_ADD_INT(mod, "TCPS_FIN_WAIT_2", TCPS_FIN_WAIT_2);
    PSUTIL_ADD_INT(mod, "TCPS_LAST_ACK", TCPS_LAST_ACK);
    PSUTIL_ADD_INT(mod, "TCPS_TIME_WAIT", TCPS_TIME_WAIT);
    PSUTIL_ADD_INT(mod, "PSUTIL_CONN_NONE", PSUTIL_CONN_NONE);

    return 0;
}


static int
psutil_exec(PyObject *mod) {
    if (psutil_setup() != 0)
        return -1;
    if (psutil_setup_osx() != 0)
        return -1;
    if (psutil_posix_add_constants(mod) != 0)
        return -1;
    if (psutil_posix_add_methods(mod) != 0)
        return -1;
    if (psutil_add_exceptions(mod) != 0)
        return -1;
    if (psutil_add_constants(mod) != 0)
        return -1;
    return 0;
}

#ifdef Py_TARGET_ABI3T
PyMODEXPORT_FUNC
PyModExport__psutil(void) {
    return psutil_mod_export("_psutil", mod_methods, psutil_exec);
}
#else
PyMODINIT_FUNC
PyInit__psutil(void) {
    return psutil_mod_init("_psutil", mod_methods, psutil_exec);
}
#endif
