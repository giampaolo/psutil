..
   Sections a release can use, in this order. In brackets is the GitHub
   label each maps to.

   - New platforms [new-platform]: an OS, architecture or interpreter.
   - New APIs [new-api]: a new function, argument or field, or an existing
     one now working where it didn't.
   - API changes [api-change]: an API changed, was deprecated or removed.
   - Dropped support [dropped-support]: a platform, OS or Python version.
   - Performance [performance]: something got faster.
   - Build and packaging [packaging]: wheels, sdist, what gets installed.
   - Documentation [doc]: docs/ only.
   - Internals [internals, ci, tests, scripts]: psutil's own machinery,
     debug output included. Nothing user-facing.
   - Bug fixes [bug]: crashes, wrong results, leaks, build failures.

   Format: ``- :gh:`N`, [Platform], :label:`name`: text.`` Labels are
   ``breaking``, ``critical``, ``build-fail`` and ``memleak``, from the
   compatibility, critical, build-fail and memleak labels on the tracker.
   Platform tags come from the platform labels.
   Entries with a label come first in their section, in the order
   critical, build-fail, memleak, breaking.

   8.0.0 splits Bug fixes per platform (an entry for that platform alone
   has no platform tag), and has its own Other API changes and Type hints
   and enums sections.

Changelog
=========

8.0.0 — unreleased
^^^^^^^^^^^^^^^^^^

.. note::
   psutil 8.0 introduces breaking API changes. See the
   :ref:`migration guide <migration-8.0>` if upgrading from 7.x.

**New APIs**

- :gh:`3102`, :label:`breaking`: new :func:`memory_physical` and
  :func:`memory_swap` functions. :func:`virtual_memory` and :func:`swap_memory`
  still work, but are :term:`soft deprecated`. See
  :ref:`migration guide <migration-8.0-memory-names>`.
- :gh:`2798`, :label:`breaking`: new :attr:`Process.attrs` class attribute, a
  :class:`frozenset` of the attribute names accepted by :meth:`Process.as_dict`
  and :func:`process_iter`. Passing ``attrs=[]`` to :func:`process_iter` to
  mean "retrieve all attributes" is deprecated. See
  :ref:`migration guide <migration-8.0-attrs>`.
- :gh:`2776`, [Windows], :label:`breaking`: :func:`virtual_memory` now includes
  :field:`cached` and :field:`wired` fields. See
  :ref:`migration guide <migration-8.0-virtual-memory>`.
- :gh:`3052`: new :attr:`Process.snapshot` attribute, a read-only
  :class:`ProcessSnapshot` exposing the attributes collected by
  :func:`process_iter` (``p.snapshot.name`` instead of ``p.info["name"]``).
  ``Process.info`` still works but raises :exc:`DeprecationWarning`. See
  :ref:`migration guide <migration-8.0-snapshot>`.
- :gh:`1541`: new :meth:`Process.page_faults` method, returning a
  ``(minor, major)`` named tuple.
- :gh:`2780`, [Windows]: :func:`disk_usage` now accepts a file path, not only a
  directory.
- :gh:`2816`, [OpenBSD]: :func:`swap_memory` :field:`sin` and :field:`sout` are
  no longer set to ``0``.
- :gh:`3023`, [FreeBSD], [OpenBSD]: :func:`net_io_counters` :field:`dropout` is
  no longer always ``0``.
- :gh:`3119`, [Windows]: :func:`cpu_stats` :field:`soft_interrupts` is no
  longer always ``0``. It's the number of deferred procedure calls (DPCs).
- :gh:`3120`, [Windows]: :func:`net_if_stats` :field:`duplex` is no longer
  always :data:`NIC_DUPLEX_FULL`. It's now read from the NIC driver.
- :gh:`2977`: new :func:`bytes2human` function, converting bytes to a
  human-readable string (e.g. ``9.8K``).
- :gh:`1109`, [Linux]: :meth:`Process.memory_extras` returns a new
  :field:`locked` field: locked virtual memory (:manpage:`mlock(2)`).
- :gh:`1452`, :gh:`2993`, [Linux], [macOS], [Windows]:
  :meth:`Process.memory_footprint` returns a new :field:`shared` field:
  resident memory shared with other processes.
- :gh:`3100`, [Linux], [SunOS], [AIX]: new :func:`set_procfs_path` function to
  relocate ``/proc``, and :data:`PROCFS_PATH` now defaults to the
  :envvar:`PSUTIL_PROCFS_PATH` environment variable when set.

Reorganization of process memory APIs (:gh:`2731`, :gh:`2736`, :gh:`2733`,
:gh:`2988`).

- New :meth:`Process.memory_extras` method, returning extra platform-specific
  memory metrics on Linux, macOS and Windows. See
  :ref:`migration guide <migration-8.0-memory-extras>`.

- New :meth:`Process.memory_footprint` method, returning :field:`uss`,
  :field:`pss` and :field:`swap` (what :meth:`Process.memory_full_info` used to
  return).

- :label:`breaking`: :meth:`Process.memory_full_info` is deprecated. Use the
  new :meth:`Process.memory_footprint` instead. See
  :ref:`migration guide <migration-8.0-memory-full-info>`.

- :label:`breaking`: :meth:`Process.memory_info` named tuple changed on Linux,
  macOS, Windows and BSD: fields were added, removed and renamed. Most old
  names still work but raise :exc:`DeprecationWarning`; on macOS
  :field:`pfaults` and :field:`pageins` were removed with
  **no backward-compatible aliases**, use :meth:`Process.page_faults` instead.
  See :ref:`migration guide <migration-8.0-memory-info>`.

**Type hints and enums**

- :gh:`2753`: new enum classes (:class:`ProcessStatus`,
  :class:`ConnectionStatus`, :class:`ProcessIOPriority`,
  :class:`ProcessPriority`, :class:`ProcessRlimit`) grouping related constants.
  The top-level constants (e.g. :data:`STATUS_RUNNING`) remain the primary API,
  and are now aliases of the enum members. See
  :ref:`migration guide <migration-8.0-enums>`.
- :gh:`2753`: new :data:`STATUS_UNKNOWN` constant. :meth:`Process.status`
  returns it instead of ``"?"`` when the kernel reports a state psutil does not
  know about.
- :gh:`1946`: add inline type hints to all public APIs. mypy still relies on
  the ``types-psutil`` stubs.
- :gh:`2751`: named tuples are now :class:`typing.NamedTuple` classes with type
  annotations, instead of :func:`collections.namedtuple`.

**Other API changes**

- :gh:`2747`, :label:`breaking`: the :func:`cpu_times` field order is now the
  same on all platforms, starting with :field:`user`, :field:`system`,
  :field:`idle`. See :ref:`migration guide <migration-8.0-cpu-times>`.
- :gh:`2772`, [Windows], :label:`breaking`: :func:`cpu_times`
  :field:`interrupt` field renamed to :field:`irq`, as on Linux and BSD.
  :field:`interrupt` still works but raises :exc:`DeprecationWarning`. See
  :ref:`migration guide <migration-8.0-cpu-times-irq>`.
- :gh:`2889`, [Windows], :label:`breaking`: 32-bit psutil can no longer inspect
  64-bit processes: :meth:`Process.cwd` raises :exc:`AccessDenied`
  (:meth:`Process.cmdline` and :meth:`Process.environ` are unaffected). 32-bit
  wheels were already dropped in 7.1.2 (:gh:`2657`).
- :gh:`3129`, :label:`breaking`: :func:`users` :field:`host` is ``None``
  instead of ``"localhost"`` when the OS records no host, and X display names
  (``":0"``) are no longer turned into ``"localhost"``. See
  :ref:`migration guide <migration-8.0-users-host>`.
- :gh:`3126`, :label:`breaking`: :meth:`Process.num_ctx_switches` renamed to
  :meth:`Process.ctx_switches`. The old name is deprecated. See
  :ref:`migration guide <migration-8.0-ctx-switches>`.
- :gh:`3127`, [Windows], :label:`breaking`: :meth:`Process.ionice` returns a
  ``(ioclass, value)`` named tuple instead of an integer, like on Linux. See
  :ref:`migration guide <migration-8.0-ionice>`.
- :gh:`2992`: :meth:`Process.memory_percent` is now rounded to 2 decimal
  places, like the other ``*_percent`` APIs.
- :gh:`3123`: :meth:`Process.memory_percent` raises :exc:`UserWarning` if
  *memtype* is not physical memory (e.g. ``"vms"``, ``"swap"``).
- :gh:`3124`, :label:`breaking`: removed the ``psutil.OSX`` constant,
  deprecated since 5.4.7. Use :data:`MACOS` instead.
- :gh:`2754`: :func:`sensors_battery` :field:`percent` is now a ``float`` on
  all systems, not only Linux.
- :gh:`2799`: :meth:`Process.as_dict` now returns a dict with keys sorted
  alphabetically when *attrs* is not specified.
- :gh:`2805`, [BSD]: on NetBSD, :func:`cpu_stats` and :func:`memory_physical`
  no longer depend on ``procfs``.
- :gh:`2947`: psutil now emits a :exc:`RuntimeWarning` when it returns
  incomplete or approximated results (e.g. a failed sanity check on kernel
  data). Before, these were only visible with :envvar:`PSUTIL_DEBUG`.
- :gh:`3113`: :meth:`Process.connections` now raises :exc:`FutureWarning`, and
  will be removed in 9.0. See
  :ref:`migration guide <migration-8.0-connections>`.

**Dropped support**

- :gh:`2872`, :label:`breaking`: Python 3.6 and 3.7 (minimum is now 3.8).
- :gh:`2893`, [Windows], :label:`breaking`: Windows Vista, 7, 8, 8.1 and their
  server counterparts (minimum is now Windows 10 / Server 2016).
- :gh:`2936`, [Windows], :label:`breaking`: PyPy older than 7.3.14.
- :gh:`2987`, [macOS], :label:`breaking`: macOS 10.7 and 10.8 (minimum is now
  10.9).

**Performance**

- :gh:`2695`, [Windows]: :func:`net_io_counters` is **~5x faster**.
  :func:`net_if_stats` and :func:`net_if_addrs` also got faster.
- :gh:`2919`, :gh:`2920`, [Windows]: :meth:`Process.threads` is around
  **25x faster**, :meth:`Process.ppid` and :meth:`Process.children` around
  3.5x. :meth:`Process.threads` also no longer silently misses the threads
  which could not be opened due to :exc:`AccessDenied`.
- :gh:`2922`, [Windows]: :meth:`Process.ppid` is around **58x faster** (**99x**
  on ARM64).
- :gh:`2923`, [Windows]: :meth:`Process.status` is now part of the
  :meth:`Process.oneshot` group. Reading 4 methods of that group in one
  :meth:`Process.oneshot` block is now around **3.9x faster** than without it,
  up from 2x.
- :gh:`2932`, [Windows]: :meth:`Process.open_files` is **140x to 400x faster**
  (from 235 ms to 0.39 ms per call).
- :gh:`2939`: syscalls which can block (disk devices, mount points, NIC
  drivers, etc) now release the GIL, so a slow psutil call no longer freezes
  the other threads.

**Build and packaging**

- :gh:`2788`, :label:`breaking`: git tags renamed from ``release-X.Y.Z`` to
  ``vX.Y.Z`` (old tags are kept). See
  :ref:`migration guide <migration-8.0-git-tags>`.
- :gh:`2914`, [macOS], :label:`breaking`: Intel wheels now require macOS 10.15
  or higher, up from 10.9. ``arm64`` wheels are unaffected.
- :gh:`2915`, :label:`breaking`: stop publishing wheels for free-threaded
  CPython 3.13 (``cp313t``), which was experimental. Only ``cp314t`` wheels are
  published.
- :gh:`2837`: publish ``abi3t`` wheels (:pep:`803`) for free-threaded CPython
  3.15. A single ``cp315-abi3.abi3t`` wheel per platform also covers later
  free-threaded versions.
- :gh:`2976`, [Linux]: publish ppc64le and s390x wheels.
- :gh:`2576`: the C extension modules now use PEP 489 multi-phase
  initialization.
- :gh:`2844`: removed docs/ from the tarball (from 586K to 396K).
- :gh:`2883`: the platform-specific C extension modules are now built as a
  single private ``_psutil`` module.
- :gh:`2909`: ``setup.py`` no longer uses ``distutils`` (removed in Python
  3.12).
- :gh:`2925`: the C sources are now compiled in parallel, making builds
  **2x to 3.6x faster**. This mostly helps platforms with no wheels (\*BSD,
  Solaris, AIX). Use :envvar:`PSUTIL_BUILD_JOBS` to cap the number of jobs.

**Documentation**

- :gh:`2757`, :gh:`2760`: split docs from a single HTML file into multiple new
  sections: :doc:`/about <about>`, :doc:`/adoption <adoption>` (:gh:`2763`),
  :doc:`/alternatives <alternatives>` (:gh:`2775`),
  :doc:`/api-overview <api-overview>`, :doc:`/credits <credits>` (:gh:`2764`),
  :doc:`/faq <faq>` (:gh:`2769`), :doc:`/funding <funding>` (:gh:`2797`),
  :ref:`/genindex <genindex>` (:gh:`2808`), :doc:`/glossary <glossary>`
  (:gh:`2774`), :doc:`/install <install>`, :doc:`/migration <migration/index>`
  (:gh:`2771`), :doc:`/performance <performance>` (:gh:`2787`),
  :doc:`/platform <platform>`, :doc:`/recipes <recipes>` (:gh:`2761`),
  :doc:`/shell-equivalents <shell-equivalents>` (:gh:`2768`),
  :doc:`/stdlib-equivalents <stdlib-equivalents>` (:gh:`2781`).

- Blog: new blog at :doc:`/blog <blog>` (:gh:`2825`), with 20 posts imported
  from https://gmpy.dev, with comments via `giscus <https://giscus.app/>`__.

- Theming: renewed theme with a top bar (:gh:`2819`), dark theme (:gh:`2803`,
  ``Shift+D``), Monokai code snippets.

- Usability: right TOC sidebar (:gh:`2828`), COPY button on code snippets
  (:gh:`2761`), "copy page" button copying the page's RsT source (:gh:`2981`),
  "back to top" button. Identifiers in code blocks (e.g. ``psutil.Process()``,
  ``p.cpu_percent()``) are clickable (:gh:`2826`). Improved prose / clarity
  (:gh:`2745`, :gh:`2801`). Keyboard shortcuts (:gh:`2820`).

- Go to API definition by pressing ``@`` (:gh:`2995`).

- Testing: ``rstcheck`` was replaced by ``sphinx-lint`` + detect dead ref links
  (:gh:`2767`). Python code snippets are syntax-checked at build time
  (:gh:`2761`).

- Hosting: moved from Read the Docs to GitHub Pages at https://psutil.io, with
  no ``/en`` URL prefix (:gh:`2790`). Deployed on every push to ``master``
  (:gh:`2739`). Past releases are served too, e.g. https://psutil.io/7.2/
  (:gh:`2980`).

- Misc: doc is built in CI (fails on error), ``.rst`` files are wrapped via
  https://github.com/giampaolo/rstwrap (:gh:`2823`), added ``/sitemap.xml``.
  New 404 page (:gh:`2829`).

**Internals**

- :gh:`2765`: add a PR bot that uses Claude to update ``changelog.rst`` and
  ``credits.rst`` when commenting with /changelog.
- :gh:`2927`: Python dependencies are now installed with ``uv`` when available,
  saving ~10 secs per CI run.
- :gh:`3066`: the C extension is now compiled with ``-Wall -Wextra`` (``/W4``
  on Windows), with warnings as errors in CI.
- :gh:`3221`: ``make`` now runs Python from a virtual environment (``.venv``).

**Bug fixes: cross-platform**

- :gh:`2857`, [Linux], [SunOS], :label:`memleak`: :func:`disk_partitions`
  (Linux) and :meth:`Process.environ` (SunOS) leaked a reference when argument
  parsing failed. On SunOS :meth:`Process.environ` also checked the wrong
  variable for NULL.
- :gh:`2793`: :func:`process_iter` silently skipped zombie processes.
- :gh:`2830`, [Linux], [macOS], [BSD]: :meth:`Process.terminal` returned
  ``None`` for terminals opened after the first call (e.g. a new
  ``/dev/pts/N``).
- :gh:`2895`: :class:`Process` methods could wrongly raise :exc:`NoSuchProcess`
  ("PID has been reused") when the process creation time could not be
  determined (e.g. zombies on NetBSD / OpenBSD, :exc:`AccessDenied` on
  Windows).
- :gh:`2899`: two :class:`Process` instances for the same process could compare
  unequal if the creation time could not be determined. ``hash(Process)`` is
  now based on the PID alone.

**Bug fixes: Linux**

- :gh:`2860`, :gh:`2966`, :label:`critical`: :meth:`Process.cpu_affinity` could
  segfault under memory pressure, and on Python <= 3.11 it corrupted CPython's
  small integer cache.
- :gh:`2628`: :func:`cpu_freq` counted offline CPUs, reported with all-zero
  frequencies, which dragged down the averages.
- :gh:`2715`: :meth:`Process.wait` could fail with ``EINVAL`` due to a kernel
  race condition.
- :gh:`2732`: :func:`net_if_stats` didn't handle ``EBUSY`` from
  ``ioctl(SIOCETHTOOL)``.
- :gh:`2770`: :func:`cpu_count` (``logical=False``) raised :exc:`ValueError` on
  s390x.
- :gh:`2809`: :func:`memory_swap` and :func:`memory_physical` raised
  :exc:`ValueError` on arm64 when a :proc:`/proc/meminfo` field had no space
  after the colon (e.g. ``ShadowCallStack:10373888 kB``).
- :gh:`2967`: :func:`cpu_freq` returned ``None`` on ppc machines without
  cpufreq sysfs, and reported twice as many CPUs on s390x.
- :gh:`2512`: :func:`cpu_freq` with ``percpu=True`` returned one entry per
  cpufreq policy instead of one per CPU (fewer entries than :func:`cpu_count`
  on POWER9, Apple M1, RISC-V).
- :gh:`2611`: re-enable Android support, broken on Python 3.13.
  :func:`disk_partitions` no longer raises :exc:`PermissionError` there.
- :gh:`3082`: :meth:`Process.cmdline` and :meth:`Process.environ` turned ``\r``
  and ``\r\n`` into ``\n`` inside arguments and environment variable values.
- :gh:`3084`: :func:`disk_partitions` could return mixed-up entries when called
  from multiple threads on free-threaded Python.
- :gh:`2347`: :func:`disk_partitions` gave ``/dev/root`` mounts the device of
  ``/``, which is a different one inside a chroot (e.g. a host directory bind
  mounted into it).
- :gh:`3110`: on Python 3.15+ :data:`RLIM_INFINITY` is now ``2**64-1``, like
  :data:`resource.RLIM_INFINITY`.

**Bug fixes: Windows**

- :gh:`1967`, :label:`critical`: :meth:`Process.open_files` could deadlock the
  calling process when a handle name query timed out.
- :gh:`2859`, :label:`critical`: :func:`net_connections` /
  :meth:`Process.net_connections` could crash when argument parsing failed.
- :gh:`2847`, :label:`critical`: :func:`cpu_stats` read the context switches
  and syscalls counts from a buffer it had just freed.
- :gh:`2934`, :label:`cve`, :label:`critical`: :meth:`Process.memory_maps`
  could crash the calling process with a stack buffer overflow when the
  inspected process had a mapped file whose path exceeds 260 characters: the
  buffer size was passed to ``GetMappedFileNameW()`` in bytes instead of
  characters. Any user can map such a path, so a less privileged process could
  crash a more privileged one inspecting it. Such paths are now also returned
  in full instead of truncated.
- :gh:`2937`, :label:`critical`: :func:`disk_io_counters` could let a disk
  driver write past the end of a stack buffer.
- :gh:`2943`, :label:`critical`: :func:`win_service_iter` could crash the
  interpreter if the service enumeration failed.
- :gh:`2946`, :label:`critical`: :func:`heap_info` could read uninitialized
  memory and return bogus values if the number of process heaps changed
  mid-call.
- :gh:`2972`, :label:`critical`: on systems with more than 64 CPUs,
  :func:`cpu_times` (``percpu=True``) and :func:`cpu_stats` read uninitialized
  memory.
- :gh:`2932`, :label:`memleak`: :meth:`Process.open_files` leaked a thread and
  a handle for every name query which timed out, and could hang for ~1 minute
  on files open on an unreachable network share.
- :gh:`2935`, :label:`memleak`: :meth:`Process.kill` and
  :meth:`Process.terminate` leaked a process handle when ``TerminateProcess()``
  failed with an error other than ``ERROR_ACCESS_DENIED``.
- :gh:`1007`: :func:`boot_time` fluctuated by ~1 second across calls and
  processes.
- :gh:`1959`: :func:`disk_partitions` could raise :exc:`UnicodeDecodeError` on
  non-UTF-8 ANSI code pages (e.g. cp1251).
- :gh:`1986`: :func:`disk_partitions` listed volumes mounted in a folder (e.g.
  ``C:\mnt\data``) only when running as administrator.
- :gh:`2383`: :meth:`WindowsService.description` (and
  :meth:`WindowsService.as_dict`) could fail with ``ERROR_FILE_NOT_FOUND`` when
  the description points to a missing resource (e.g. ``WaaSMedicSvc``). It now
  returns an empty string.
- :gh:`2655`: :func:`net_if_stats` returned ``4294967295`` as the speed of NICs
  faster than ~4.29 Gbps (32-bit overflow).
- :gh:`2711`, :gh:`2940`: :func:`net_if_addrs` returned ``None`` for
  :field:`broadcast`, and could report an IPv4 :field:`netmask` for an IPv6
  address.
- :gh:`2875`: :func:`sensors_battery` returned ``4294967295`` instead of
  :data:`POWER_TIME_UNKNOWN` when the remaining time was unknown.
- :gh:`2938`: :func:`disk_partitions` :field:`opts` lacked the drive type
  (``fixed``, ``cdrom``, ...) for volume mount points.
- :gh:`2941`: :func:`net_io_counters` raised :exc:`RuntimeError` if a NIC was
  disabled or unplugged mid-call. Now it's skipped.
- :gh:`3002`: :func:`disk_io_counters` :field:`read_time` and
  :field:`write_time` were in seconds instead of milliseconds.
- :gh:`3016`: :meth:`Process.send_signal` with ``CTRL_C_EVENT`` or
  ``CTRL_BREAK_EVENT`` on PID 0 delivered the event to every process on the
  caller's console, the caller included. It now raises :exc:`AccessDenied`.
- :gh:`3019`: :meth:`Process.memory_maps` truncated :field:`rss` for regions of
  4 GiB or larger.
- :gh:`3022`: :meth:`Process.wait` returned exit codes with the high bit set
  (e.g. ``0xC0000005``) as negative numbers.
- :gh:`3107`: :func:`disk_partitions` was not thread-safe.
- :gh:`3108`: :func:`disk_partitions` gave volumes mounted in a folder the
  :field:`device`, :field:`fstype` and :field:`opts` of the drive holding the
  folder.
- :gh:`3118`: :func:`memory_swap` returned a negative :field:`total` and
  :field:`free` on systems with no page file. They are now ``0``.
- :gh:`3121`: :meth:`Process.exe`, :meth:`Process.memory_maps` and
  :meth:`Process.open_files` returned paths without a drive (e.g.
  ``\Windows\x.dll``) for volumes with no drive letter.

**Bug fixes: macOS**

- :gh:`2885`, :label:`critical`: :meth:`Process.memory_full_info`,
  :meth:`Process.memory_footprint` and :meth:`Process.threads` could hang
  forever on headless VMs (e.g. CI runners). They also raise
  :exc:`AccessDenied` less often.
- :gh:`2382`: :func:`cpu_freq` was undefined (or raised :exc:`RuntimeError`) on
  virtualized ARM64 (e.g. CI runners). It now returns ``None`` when the
  frequency can't be determined.
- :gh:`2411`: :meth:`Process.cpu_times` and :meth:`Process.cpu_percent` were
  ~41x too low on x86_64.
- :gh:`2642`: :func:`cpu_freq` returned values ~1000x too small on Apple M4+,
  and failed on M5.
- :gh:`2726`: :meth:`Process.num_ctx_switches` returned an unusually high
  number.
- :gh:`2841`: :func:`cpu_freq` could raise :exc:`SystemError` when frequency
  data is missing (e.g. Apple M5). It now returns ``None``.
- :gh:`2853`: :func:`memory_physical` and :func:`memory_swap` could raise
  :exc:`RuntimeError` (``(ipc/mig) array not large enough``) on newer macOS
  versions.
- :gh:`2854`: :meth:`Process.cmdline` and :meth:`Process.environ` could raise
  :exc:`SystemError` instead of :exc:`AccessDenied`.
- :gh:`3115`: :func:`cpu_stats` returned memory page counts instead of CPU
  statistics. All fields are now ``0``, since macOS doesn't keep these
  counters.
- :gh:`3117`: :func:`memory_swap` :field:`sin` and :field:`sout` counted all
  page-ins and page-outs, including file-backed ones, instead of swap-ins and
  swap-outs.

**Bug fixes: BSD**

- :gh:`2744`, [NetBSD], :label:`critical`: fix possible double ``free()`` in
  :func:`memory_swap`.
- :gh:`2848`, :label:`critical`: :func:`net_io_counters` could overflow a stack
  buffer on unusually long interface names.
- :gh:`3071`, [OpenBSD], :label:`critical`: :func:`users` crashed if
  ``/var/run/utmp`` could not be opened.
- :gh:`3073`, [NetBSD], :label:`critical`: :func:`net_connections` and
  :meth:`Process.net_connections` read freed memory.
- :gh:`1534`, [NetBSD]: :meth:`Process.exe` is now read via ``sysctl()``
  instead of the ``/proc/pid/exe`` symlink.
- :gh:`1801`, [FreeBSD]: :func:`cpu_freq` could raise :exc:`UnicodeDecodeError`
  on non-UTF-8 ``dev.cpu.N.freq_levels`` data.
- :gh:`2746`, [FreeBSD]: :meth:`Process.memory_maps` :field:`rss` and
  :field:`private` were in pages instead of bytes.
- :gh:`2782`, [FreeBSD]: :func:`cpu_count` (``logical=False``) returned
  ``None`` on systems without hyper-threading.
- :gh:`2791`, [FreeBSD]: ``sysctl()`` calls failed if the kernel returned fewer
  bytes than the buffer size (normal for variable-length data).
- :gh:`2795`, [FreeBSD]: :func:`cpu_freq` could raise :exc:`RuntimeError`
  (``size mismatch``) on some systems.
- :gh:`2811`, :gh:`2813`, [OpenBSD]: :func:`memory_physical` :field:`shared`
  was in pages instead of bytes, and overvalued. :field:`buffers` was always 0;
  it now equals :field:`cached`.
- :gh:`2814`, :gh:`2815`, [NetBSD]: :func:`memory_physical` :field:`cached`
  (included anonymous pages) and :field:`shared` were overvalued.
- :gh:`2822`: :meth:`Process.cmdline` on NetBSD could raise
  ``OSError: [Errno 14] Bad address`` instead of :exc:`NoSuchProcess` for an
  exiting process.
- :gh:`2888`, [FreeBSD], [OpenBSD]: :class:`Process` methods could wrongly
  raise :exc:`NoSuchProcess` ("PID has been reused") after a system clock
  update (e.g. NTP). The PID reuse check is now disabled there (and on SunOS
  and AIX).
- :gh:`2902`, [NetBSD], [OpenBSD]: :meth:`Process.cmdline` could raise
  ``OSError(EINVAL)`` (OpenBSD) or a broken :exc:`NoSuchProcess` (NetBSD) for a
  process which died mid-call.
- :gh:`2903`: :meth:`Process.nice` could raise :exc:`NoSuchProcess` for
  processes in ``SIDL`` state (not fully initialized).
- :gh:`2905`, [FreeBSD], [OpenBSD], [NetBSD]: :meth:`Process.gids`
  :field:`saved` reported the saved *user* ID instead of the group ID (since
  2011).
- :gh:`2907`, [NetBSD]: exiting processes (not yet zombies) weren't recognized:
  :class:`Process` methods raised :exc:`NoSuchProcess` instead of
  :exc:`ZombieProcess`, and :meth:`Process.status` returned ``"sleeping"`` or
  ``"?"``. :data:`STATUS_SUSPENDED` was never returned. :meth:`Process.environ`
  raised :exc:`OSError` for exiting or zombie processes.
- :gh:`2929`, [NetBSD], [OpenBSD]: :meth:`Process.num_fds` returned a wrong,
  system-wide number, and :meth:`Process.open_files` always returned an empty
  list.
- :gh:`2951`, [OpenBSD]: :func:`cpu_times` returned times averaged across CPUs
  instead of summed.
- :gh:`2952`, [OpenBSD]: :meth:`Process.environ` raised ``OSError(EINVAL)`` for
  an exiting process. For a zombie it now raises :exc:`ZombieProcess` on all
  BSDs.
- :gh:`3016`, [NetBSD]: :meth:`Process.num_fds` and :meth:`Process.open_files`
  for PID 0 returned the file descriptors of every process on the system.
- :gh:`3020`, [FreeBSD]: :meth:`Process.memory_maps` now brackets non-file
  mapping names, e.g. ``[sys:vm_anon]`` instead of ``sys:vm_anon``.
- :gh:`3013`: :func:`net_io_counters` returned garbage on 32-bit builds.
- :gh:`3032`, [FreeBSD]: :func:`cpu_stats` counters wrapped around at 2^32.
- :gh:`3017`, [FreeBSD]: :func:`pid_exists` returned ``False`` for PID 0 (the
  kernel), even though :func:`pids` lists it.
- :gh:`3072`, [OpenBSD]: :func:`users` could return trailing garbage in
  :field:`name`, :field:`terminal` or :field:`host`.
- :gh:`3116`, [OpenBSD], [NetBSD]: :meth:`Process.cpu_times` returned the
  children's user + system time in both :field:`children_user` and
  :field:`children_system`, counting it twice. Same for :meth:`Process.threads`
  :field:`user_time` and :field:`system_time` on NetBSD. The total now goes in
  the user field, and the system field is ``0``.
- :gh:`3128`, [FreeBSD]: :func:`cpu_freq` :field:`min` and :field:`max` were
  ``None`` instead of ``0.0`` when they could not be determined.
- :gh:`3128`, [FreeBSD]: :func:`sensors_temperatures` values were ``int``
  instead of ``float``.
- :gh:`3131`, [FreeBSD], [Windows]: :meth:`Process.memory_maps` :field:`addr`
  is now a ``"start-end"`` hex range with no ``0x`` prefix, as on Linux. On
  Windows it used to be the start address only.
- :gh:`3132`, [Windows]: :meth:`Process.memory_maps` :field:`perms` is now a 3
  characters ``"rwx"`` string (e.g. ``"r-x"``), as on FreeBSD. It used to be
  ``"xr"``, ``"rw"``, ``"wc"``, etc.
- :gh:`3130`, [BSD]: :meth:`Process.io_counters` :field:`read_bytes` and
  :field:`write_bytes` were ``-1`` instead of ``0``.

**Bug fixes: POSIX**

- :gh:`2877`, :label:`cve`, :label:`critical`: :func:`users` had a one-byte
  stack buffer overflow: when ``ut_host`` filled the entire field, which then
  has no null terminator, the terminator was written one byte past the end of
  the local buffer. The host value can come from an unprivileged source.
- :gh:`3070`, :label:`critical`: :func:`net_if_addrs` freed an uninitialized
  pointer if ``getifaddrs()`` failed.
- :gh:`3075`, [SunOS], :label:`cve`, :label:`critical`:
  :meth:`Process.memory_maps` could read past the end of a heap buffer if
  reading ``/proc/[pid]/xmap`` failed.
- :gh:`2789`, [AIX], :label:`build-fail`: compilation failed because of a typo.
- :gh:`2858`, [SunOS], :label:`memleak`: :func:`disk_io_counters` leaked the
  result dict when ``kstat_read()`` failed.
- :gh:`2687`, [SunOS]: :func:`users` failed with ``ValueError`` on illumos.
- :gh:`3074`, [SunOS]: :meth:`Process.terminal` returned the path of file
  descriptor 0 instead of ``None`` for processes without a controlling
  terminal.
- :gh:`3076`, [SunOS]: :meth:`Process.cmdline` and :meth:`Process.environ`
  could raise ``SystemError`` instead of :exc:`NoSuchProcess` if the process
  exited mid-read.
- :gh:`2778`: :func:`net_if_addrs` skipped interfaces with no addresses (e.g.
  tunnels), unlike :func:`net_io_counters` and :func:`net_if_stats`. They are
  now included, with :field:`family` set to :data:`socket.AF_UNSPEC`.
- :gh:`2964`: :func:`net_if_addrs` returned the interface's own address as
  :field:`broadcast` for ``/32`` IPv4 addresses. It now returns ``None``.
- :gh:`2953`, [SunOS]: :meth:`Process.gids` returned a ``puids`` named tuple,
  :meth:`Process.nice` was off by +20, and :meth:`Process.net_connections`
  returned UNIX sockets with ``type=-1`` / ``fd=-1`` and raised
  ``RuntimeError`` for zombies.
- :gh:`3015`: :meth:`Process.nice` on PID 0 changed the niceness of the calling
  process (on macOS and AIX the getter returned the caller's). It now raises
  :exc:`AccessDenied`.
- :gh:`3017`: :exc:`OSError` messages could raise :exc:`UnicodeDecodeError` in
  non-UTF-8 locales.
- :gh:`3018`, [SunOS], [AIX]: :func:`boot_time`, and :func:`cpu_times` per-CPU
  values on SunOS, lost precision.
- :gh:`3013`, [AIX]: :meth:`Process.uids` and :meth:`Process.gids` returned
  garbage on 32-bit builds.
- :gh:`3013`, [SunOS]: :meth:`Process.uids` and :meth:`Process.gids` returned
  negative numbers for ephemeral ids (>= 2**31, e.g. SMB and NFSv4 identities).

7.2.2 — 2026-01-28
^^^^^^^^^^^^^^^^^^

**Performance**

- :gh:`2705`, [Linux], [macOS], [BSD]: :meth:`Process.wait` no longer uses a
  busy loop. It now uses ``pidfd_open()`` + ``poll()`` on Linux (requires Linux
  >= 5.3 and Python >= 3.9), and ``kqueue()`` on macOS and BSD.

**Bug fixes**

- :gh:`2701`, [macOS], :label:`build-fail`: fix compilation error on macOS <
  10.7.
- :gh:`2707`, [macOS], :label:`memleak`: fix potential memory leaks in error
  paths of :meth:`Process.memory_full_info` and :meth:`Process.threads`.
- :gh:`2708`, [macOS]: :meth:`Process.cmdline` and :meth:`Process.environ` may
  fail with ``OSError: [Errno 0] Undefined error`` (from
  ``sysctl(KERN_PROCARGS2)``). They now raise :exc:`AccessDenied` instead.

7.2.1 — 2025-12-29
^^^^^^^^^^^^^^^^^^

**Bug fixes**

- :gh:`2699`, [FreeBSD], [NetBSD]: :func:`heap_info` does not detect small
  allocations (<= 1K). In order to fix that, we now flush internal jemalloc
  cache before fetching the metrics.

7.2.0 — 2025-12-23
^^^^^^^^^^^^^^^^^^

**New APIs**

- :gh:`1275`: new :func:`heap_info` and :func:`heap_trim` functions, providing
  direct access to the platform's native C :term:`heap` allocator (glibc,
  mimalloc, libmalloc). Useful to create tools to detect memory leaks.

**Build and packaging**

- :gh:`2680`, :label:`breaking`: unit tests are no longer installed / part of
  the distribution. They now live under ``tests/`` instead of ``psutil/tests``,
  so ``import psutil.tests`` no longer works (it was never documented to begin
  with).
- :gh:`2403`, [Linux]: publish wheels for Linux musl.

**Bug fixes**

- :gh:`2684`, [FreeBSD], :label:`build-fail`: compilation fails on FreeBSD 14
  due to missing include.
- :gh:`2691`, [Windows], :label:`memleak`: fix memory leak in
  :func:`net_if_stats` due to missing ``Py_CLEAR``.

7.1.3 — 2025-11-02
^^^^^^^^^^^^^^^^^^

**Internals**

- :gh:`2667`: enforce ``clang-format`` on all C and header files. It is now the
  mandatory formatting style for all C sources.
- :gh:`2676`, :gh:`2678`: replace unsafe ``sprintf`` / ``snprintf`` /
  ``sprintf_s`` with ``str_format``, and ``strlcat`` / ``strlcpy`` with
  ``str_copy`` / ``str_append``. Unifies string handling across platforms.

**Bug fixes**

- :gh:`2677`, [Windows], :label:`critical`: fix MAC address string construction
  in :func:`net_if_addrs` (buffer overflow / misformat risk).
- :gh:`2679`, [OpenBSD], [NetBSD], :label:`build-fail`: can't build due to C
  syntax error.
- :gh:`2672`, [macOS], [BSD]: increase the chances to recognize zombie
  processes and raise the appropriate exception (:exc:`ZombieProcess`).
- :gh:`2674`, [Windows]: :func:`disk_usage` could truncate values on 32-bit
  platforms, potentially reporting incorrect :field:`total`, :field:`free`,
  :field:`used` space for drives larger than 4GB.
- :gh:`2675`, [macOS]: :meth:`Process.status` incorrectly returns
  :data:`STATUS_RUNNING` for 99% of the processes.

7.1.2 — 2025-10-25
^^^^^^^^^^^^^^^^^^

**Build and packaging**

- :gh:`2657`, :label:`breaking`: stop publishing prebuilt Linux and Windows
  wheels for 32-bit Python. 32-bit CPython is still supported, but psutil must
  now be built from source.
- :gh:`2565`: produce wheels for free-threaded CPython 3.13 and 3.14.

**Bug fixes**

- :gh:`2658`, [macOS], :label:`critical`: double ``free()`` in
  :meth:`Process.environ` when it fails internally. This posed a risk of
  segfault.
- :gh:`2662`, [macOS], :label:`critical`: massive C code cleanup to guard
  against possible segfaults which were (not so) sporadically spotted on CI.
- :gh:`2650`, [macOS]: :meth:`Process.cmdline` and :meth:`Process.environ` may
  incorrectly raise :exc:`NoSuchProcess` instead of :exc:`ZombieProcess`.

7.1.1 — 2025-10-19
^^^^^^^^^^^^^^^^^^

**Dropped support**

- :gh:`2645`, [SunOS], :label:`breaking`: SunOS 10.

**Internals**

- :gh:`2646`, [SunOS]: add CI test runner for SunOS.

**Bug fixes**

- :gh:`2641`, [SunOS], :label:`build-fail`: cannot compile psutil from sources
  due to missing C include.
- :gh:`2357`, [SunOS]: :meth:`Process.cmdline` does not handle spaces properly.

7.1.0 — 2025-09-17
^^^^^^^^^^^^^^^^^^

**Dropped support**

- :gh:`2571`, [FreeBSD], :label:`breaking`: FreeBSD 8 and earlier. FreeBSD 8
  was maintained from 2009 to 2013.

**Build and packaging**

- :gh:`2581`, [Windows]: publish ARM64 wheels.

**Internals**

- :gh:`2575`: introduced ``dprint`` CLI tool to format .yml and .md files.

**Bug fixes**

- :gh:`2545`, [SunOS], :label:`critical`: fix handling of ``MIB2_UDP_ENTRY`` in
  :func:`net_connections`.
- :gh:`2586`, [macOS], :label:`critical`: fixed different places in C code
  which can trigger a segfault.
- :gh:`2610`, [macOS], :label:`critical`: fix :func:`cpu_freq` segfault on ARM
  architectures.
- :gh:`2473`, [macOS], :label:`build-fail`: fix build issue on macOS 11 and
  lower.
- :gh:`2494`, [Windows]: :meth:`Process.memory_maps`, :meth:`Process.exe` and
  :meth:`Process.open_files` now properly handle UNC paths (e.g.
  ``\\??\\C:\\Windows\\Temp`` → ``C:\\Windows\\Temp``).
- :gh:`2506`, [Windows]: Windows service APIs had issues with unicode services
  using special characters in their name.
- :gh:`2514`, [Linux]: :meth:`Process.cwd` sometimes fails with
  :exc:`FileNotFoundError` due to a race condition.
- :gh:`2526`, [Linux]: :meth:`Process.create_time` now uses a monotonic clock,
  preventing :meth:`Process.is_running` from returning wrong results after
  system clock updates.
- :gh:`2528`, [Linux]: :meth:`Process.children` may raise
  :exc:`PermissionError`. It will now raise :exc:`AccessDenied` instead.
- :gh:`2540`, [macOS]: :func:`boot_time` is off by 45 seconds (C precision
  issue).
- :gh:`2541`, :gh:`2570`, :gh:`2578`, [Linux], [macOS], [NetBSD]:
  :meth:`Process.create_time` does not reflect system clock updates.
- :gh:`2542`: if system clock is updated :meth:`Process.children` and
  :meth:`Process.parent` may not be able to return the right information.
- :gh:`2552`, [Windows]: :func:`boot_time` didn't take into account the time
  spent during suspend / hibernation.
- :gh:`2560`, [Linux]: :meth:`Process.memory_maps` may crash with
  :exc:`IndexError` on RISCV64 due to a malformed :proc:`/proc/pid/smaps` file.
- :gh:`2604`, [Linux]: :func:`virtual_memory` :field:`used` field does not
  match recent versions of ``free`` CLI utility.
- :gh:`2605`, [Linux]: :func:`sensors_battery` reports a negative amount for
  seconds left.
- :gh:`2607`, [Windows]: :meth:`WindowsService.description` method may fail
  with ``ERROR_NOT_FOUND``. Now it returns an empty string instead.

7.0.0 — 2025-02-13
^^^^^^^^^^^^^^^^^^

**New APIs**

- :gh:`669`, [Windows]: :func:`net_if_addrs` also returns the
  :field:`broadcast` address instead of ``None``.

**API changes**

- :gh:`2490`, :label:`breaking`: remove long deprecated
  ``Process.memory_info_ex()`` (deprecated since 4.0.0). Use
  :meth:`Process.memory_info` instead.

**Dropped support**

- :gh:`2480`, :label:`breaking`: Python 2.7. Latest version supporting it is
  psutil 6.1.X (``pip2 install psutil==6.1.*``).

**Bug fixes**

- :gh:`2496`, :label:`cve`, :label:`critical`: :meth:`Process.memory_maps`
  could overflow the C stack and crash the interpreter when the inspected
  process had a very large number of memory mappings. Grouped results were
  built as nested lazy ``map()`` objects, which recursed one level per mapping
  when evaluated. A process controls its own mapping count, so it could crash a
  tool inspecting it. The flawed code was cross-platform, not Linux-only.
- :gh:`2502`, [macOS]: :func:`virtual_memory` now uses ``host_statistics64``
  (same as ``vm_stat``), more accurate.

6.1.1 — 2024-12-19
^^^^^^^^^^^^^^^^^^

**Internals**

- :gh:`2471`: use Vulture CLI tool to detect dead code.

**Bug fixes**

- :gh:`2418`, [Linux]: fix race condition in case :proc:`/proc/pid/stat` does
  not exist, but :proc:`/proc/pid` does, resulting in :exc:`FileNotFoundError`.
- :gh:`2470`, [Linux]: :func:`users` may return "localhost" instead of the
  actual IP address of the user logged in.

6.1.0 — 2024-10-17
^^^^^^^^^^^^^^^^^^

**Performance**

- :gh:`2366`, [Windows]: drastically speedup :func:`process_iter` by using
  process "fast" create time to determine process identity.
- :gh:`2457`, [AIX]: significantly improve the speed of
  :meth:`Process.open_files` for some edge cases.

**Internals**

- :gh:`2446`: use pytest instead of unittest.
- :gh:`2448`: add ``make install-sysdeps`` target to install the necessary
  system dependencies (python-dev, gcc, etc.) on all supported UNIX flavors.
- :gh:`2449`: add ``make install-pydeps-test`` and ``make install-pydeps-dev``
  targets. They can be used to install dependencies meant for running tests and
  for local development. They can also be installed via ``pip install .[test]``
  and ``pip install .[dev]``.
- :gh:`2456`: allow running tests via ``python3 -m psutil.tests`` even if
  ``pytest`` is not installed.

**Bug fixes**

- :gh:`2427`, :label:`critical`: psutil (segfault) on import in the
  free-threaded (no GIL) version of Python 3.13.
- :gh:`2455`, [Linux]: :exc:`IndexError` may occur when reading
  :proc:`/proc/pid/stat` and field 40 (``blkio_ticks``) is missing.
- :gh:`2460`, [OpenBSD]: :meth:`Process.num_fds` and :meth:`Process.open_files`
  may fail with :exc:`NoSuchProcess` for PID 0. Instead, we now return "null"
  values (``0`` and ``[]`` respectively).

6.0.0 — 2024-06-18
^^^^^^^^^^^^^^^^^^

**New APIs**

- :gh:`2396`: a new ``process_iter.cache_clear()`` API can be used to clear
  :func:`process_iter` internal cache.

**API changes**

- :gh:`2109`, :label:`breaking`: the named tuple returned by
  :func:`disk_partitions` no longer has the :field:`maxfile` and
  :field:`maxpath` fields (they can be very slow to retrieve on NFS).
- :gh:`2407`, :label:`breaking`: rename :meth:`Process.connections` to
  :meth:`Process.net_connections`. Old name still works but is deprecated.

**Performance**

- :gh:`2396`, :label:`breaking`: :func:`process_iter` no longer preemptively
  checks whether PIDs have been reused, making it around **20x faster**. Use
  :meth:`Process.is_running` on yielded instances instead (it also removes
  reused PIDs from the internal cache).

**Build and packaging**

- :gh:`2369`, [Windows], :label:`build-fail`: wheels failed to build. Fixed by
  upgrading ``cibuildwheel``.
- :gh:`2375`, [macOS]: provide arm64 wheels.
- :gh:`2401`: support building with free-threaded CPython 3.13.
- :gh:`2425`, [Linux]: provide aarch64 wheels.

**Internals**

- :gh:`2366`, [Windows]: log debug message when using slower process APIs.

**Bug fixes**

- :gh:`2360`, [macOS], :label:`build-fail`: can't compile on macOS < 10.13.
- :gh:`2362`, [macOS], :label:`build-fail`: can't compile on macOS 10.11.
- :gh:`2365`, [macOS], :label:`build-fail`: can't compile on macOS < 10.9.
- :gh:`2412`, [macOS], :label:`build-fail`: can't compile on macOS 10.4 PowerPC
  due to missing ``MNT_`` constants.
- :gh:`2250`, [NetBSD]: :meth:`Process.cmdline` sometimes fails with ``EBUSY``
  for long cmdlines. Now retries up to 50 times, returning an empty list as
  last resort.
- :gh:`2254`, [Linux]: offline CPUs raise :exc:`NotImplementedError` in
  :func:`cpu_freq`.
- :gh:`2272`: add pickle support to psutil exceptions.
- :gh:`2359`, [Windows]: :func:`pid_exists` disagrees with :class:`Process` on
  whether a pid exists when ``ERROR_ACCESS_DENIED``.
- :gh:`2395`, [OpenBSD]: :func:`pid_exists` erroneously returns ``True`` if the
  argument is a thread ID (TID) instead of a PID (process ID).

5.9.8 — 2024-01-19
^^^^^^^^^^^^^^^^^^

**Performance**

- :gh:`2343`, [FreeBSD]: filter :func:`net_connections` in C instead of Python,
  **~4x faster**. Only requested connection types are now retrieved.
- :gh:`2342`, [NetBSD]: same as above (:gh:`2343`) but for NetBSD.

**Internals**

- :gh:`2349`: adopted black formatting style.

**Bug fixes**

- :gh:`930`, [NetBSD], :label:`critical`, :label:`memleak`:
  :func:`net_connections` implementation was broken. It could either leak
  memory or core dump.
- :gh:`2345`, [Linux], :label:`build-fail`: fix compilation on older compiler
  missing :data:`NIC_DUPLEX_UNKNOWN`.
- :gh:`2340`, [NetBSD]: if process is terminated, :meth:`Process.cwd` will
  return an empty string instead of raising :exc:`NoSuchProcess`.
- :gh:`2222`, [macOS]: :func:`cpu_freq` now returns fixed values for
  :field:`min` and :field:`max` frequencies in all Apple Silicon chips.

5.9.7 — 2023-12-17
^^^^^^^^^^^^^^^^^^

**Internals**

- :gh:`2324`: enforce Ruff rule ``raw-string-in-exception``, which helps
  provide clearer tracebacks when exceptions are raised by psutil.

**Bug fixes**

- :gh:`2321`, [Linux], [SunOS], :label:`build-fail`: missing
  ``#include <unistd.h>`` causes an implicit declaration of ``close()`` and
  ``syscall()``.
- :gh:`2325`, [PyPy], :label:`build-fail`: psutil did not compile on PyPy due
  to missing ``PyErr_SetExcFromWindowsErrWithFilenameObject`` CPython API.

5.9.6 — 2023-10-15
^^^^^^^^^^^^^^^^^^

**API changes**

- :gh:`1703`: :func:`cpu_percent` and :func:`cpu_times_percent` are now thread
  safe.
- :gh:`2266`: if :class:`Process` class is passed a very high PID, raise
  :exc:`NoSuchProcess` instead of :exc:`OverflowError`.
- :gh:`2290`: PID reuse is now preemptively checked for :meth:`Process.ppid`
  and :meth:`Process.parents`.

**Dropped support**

- :gh:`2246`, :label:`breaking`: Python 3.4 and 3.5.

**Internals**

- :gh:`2312`: use ``ruff`` linter instead of ``flake8 + isort``.

**Bug fixes**

- :gh:`2241`, [NetBSD], :label:`build-fail`: can't compile on NetBSD
  10.99.3/amd64.
- :gh:`2195`, [Linux]: no longer print exception at import time in case
  :proc:`/proc/stat` can't be read due to permission error. Redirect it to
  :envvar:`PSUTIL_DEBUG` instead.
- :gh:`2245`, [Windows]: fix possibly unbound variable error in
  :func:`swap_memory`.
- :gh:`2268`: ``bytes2human()`` utility function was unable to properly
  represent negative values.
- :gh:`2252`, [Windows]: :func:`disk_usage` fails on Python 3.12+.
- :gh:`2284`, [Linux]: :meth:`Process.memory_full_info` may incorrectly raise
  :exc:`ZombieProcess` if it's determined via ``/proc/pid/smaps_rollup``.
  Instead we now fallback on reading :proc:`/proc/pid/smaps`.
- :gh:`2287`, [OpenBSD], [NetBSD]: :meth:`Process.is_running` erroneously
  returns ``False`` for zombie processes, because creation time cannot be
  determined.
- :gh:`2288`, [Linux]: correctly raise :exc:`ZombieProcess` on
  :meth:`Process.exe`, :meth:`Process.cmdline` and :meth:`Process.memory_maps`
  instead of returning a "null" value.
- :gh:`2290`: contrary to what the doc stated, PID reuse is not preemptively
  checked for :meth:`Process.nice` (set), :meth:`Process.ionice` (set),
  :meth:`Process.cpu_affinity` (set), :meth:`Process.rlimit` (set),
  :meth:`Process.parent`.
- :gh:`2308`, [OpenBSD]: :meth:`Process.threads` always fails with
  :exc:`AccessDenied` (also as root).

5.9.5 — 2023-04-17
^^^^^^^^^^^^^^^^^^

**API changes**

- :gh:`2230`, [OpenBSD]: :func:`net_connections` rewritten from scratch: now
  retrieves :data:`socket.AF_UNIX` socket paths, is faster, and no longer
  produces duplicates.
- :gh:`2238`: :meth:`Process.cwd` now consistently returns ``""`` on all
  platforms when the directory can't be determined.
- :gh:`2239`, [POSIX]: for zombie processes, return the truncated
  :meth:`Process.name` (15 chars) instead of raising :exc:`ZombieProcess` when
  the full name can't be determined from :meth:`Process.cmdline`.

**Internals**

- :gh:`2196`: in case of exception, display a cleaner error traceback by hiding
  the :exc:`KeyError` bit deriving from a missed cache hit.
- :gh:`2217`: print the full traceback when a :exc:`DeprecationWarning` or
  :exc:`UserWarning` is raised.
- :gh:`2240`, [NetBSD], [OpenBSD]: add CI testing on every commit for NetBSD
  and OpenBSD platforms (Python 3 only).

**Bug fixes**

- :gh:`2164`, [Linux], :label:`build-fail`: compilation fails on kernels <
  2.6.27 (e.g. CentOS 5).
- :gh:`2186`, [FreeBSD], :label:`build-fail`: compilation fails with Clang 15.
- :gh:`1043`, [OpenBSD]: :func:`net_connections` returns duplicate entries.
- :gh:`1915`, [Linux]: on certain kernels, ``"MemAvailable"`` field from
  :proc:`/proc/meminfo` returns ``0`` (possibly a kernel bug), in which case we
  calculate an approximation for :field:`available` memory which matches "free"
  CLI utility.
- :gh:`2191`, [Linux]: :func:`disk_partitions`: do not unnecessarily read
  :proc:`/proc/filesystems` and raise :exc:`AccessDenied` unless user specified
  ``all=False`` argument.
- :gh:`2216`, [Windows]: fix tests when running in a virtual environment.
- :gh:`2225`, [POSIX]: :func:`users` loses precision for :field:`started` field
  (off by 1 minute).
- :gh:`2229`, [OpenBSD]: unable to properly recognize zombie processes.
  :exc:`NoSuchProcess` may be raised instead of :exc:`ZombieProcess`.
- :gh:`2231`, [NetBSD]: :field:`available` :func:`virtual_memory` is higher
  than :field:`total`.
- :gh:`2234`, [NetBSD]: :func:`virtual_memory` metrics are wrong:
  :field:`available` and :field:`used` are too high. We now match values shown
  by *htop* CLI utility.
- :gh:`2236`, [NetBSD]: :meth:`Process.num_threads` and :meth:`Process.threads`
  return threads that are already terminated.
- :gh:`2237`, [OpenBSD], [NetBSD]: :meth:`Process.cwd` may raise
  :exc:`FileNotFoundError` if cwd no longer exists. Return an empty string
  instead.

5.9.4 — 2022-11-07
^^^^^^^^^^^^^^^^^^

**Build and packaging**

- :gh:`2102`: use Limited API when building wheels with CPython 3.6+ on Linux,
  macOS and Windows.

**Bug fixes**

- :gh:`2156`, [Linux], :label:`build-fail`: compilation may fail on very old
  gcc compilers due to missing ``SPEED_UNKNOWN`` definition.
- :gh:`2010`, [macOS], :label:`build-fail`: on macOS, arm64 ``IFM_1000_TX`` and
  ``IFM_1000_T`` are the same value, causing a build failure.
- :gh:`2077`, [Windows]: use system-level values for :func:`virtual_memory`.
- :gh:`2160`, [Windows]: get :func:`swap_memory` :field:`percent` usage from
  performance counters.

5.9.3 — 2022-10-18
^^^^^^^^^^^^^^^^^^

**Build and packaging**

- :gh:`2040`, [macOS]: provide wheels for arm64 architecture.

**Internals**

- :gh:`2153`, [macOS]: fix race condition in
  ``test_posix.TestProcess.test_cmdline``.

**Bug fixes**

- :gh:`2135`, [macOS], :label:`critical`: :meth:`Process.environ` may contain
  garbage data. Fix out-of-bounds read around ``sysctl_procargs``.
- :gh:`2138`, [Linux], :label:`build-fail`: can't compile psutil on Android due
  to undefined ``ethtool_cmd_speed`` symbol.
- :gh:`2116`, [macOS]: :func:`net_connections` fails with :exc:`RuntimeError`.
- :gh:`2142`, [POSIX]: :func:`net_if_stats` :field:`flags` on Python 2 returned
  unicode instead of str.
- :gh:`2147`, [macOS]: fix disk usage report on macOS 12+.
- :gh:`2150`, [Linux]: :meth:`Process.threads` may raise :exc:`NoSuchProcess`.
  Fix race condition.

5.9.2 — 2022-09-04
^^^^^^^^^^^^^^^^^^

**Bug fixes**

- :gh:`2093`, [FreeBSD]: :func:`pids` may fail with ENOMEM. Dynamically
  increase the ``malloc()`` buffer size until it's big enough.
- :gh:`2095`, [Linux]: :func:`net_if_stats` returns incorrect interface speed
  for 100GbE network cards.
- :gh:`2113`, [FreeBSD]: :func:`virtual_memory` may raise ENOMEM due to missing
  ``#include <sys/param.h>`` directive.
- :gh:`2128`, [NetBSD]: :func:`swap_memory` was miscalculated.

5.9.1 — 2022-05-20
^^^^^^^^^^^^^^^^^^

**New APIs**

- :gh:`2037`: add :field:`flags` field to :func:`net_if_stats`.
- :gh:`2057`, [OpenBSD]: add support for :func:`cpu_freq`.

**Dropped support**

- :gh:`1053`, :label:`breaking`: Python 2.6 (minimum is now 2.7).

**Performance**

- :gh:`2107`, [Linux]: :meth:`Process.memory_full_info` now reads
  ``/proc/pid/smaps_rollup`` instead of :proc:`/proc/pid/smaps`
  (**5x faster**).

**Bug fixes**

- :gh:`2048`: :exc:`AttributeError` is raised if :exc:`psutil.Error` class is
  raised manually and passed through ``str``.
- :gh:`2049`, [Linux]: :func:`cpu_freq` erroneously returns :field:`current`
  value in GHz while :field:`min` and :field:`max` are in MHz.
- :gh:`2050`, [Linux]: :func:`virtual_memory` may raise :exc:`ValueError` if
  running in an LXC container. Fixed by increasing the :manpage:`read(2)`
  buffer size from 1k to 32k when reading ``/proc`` pseudo files line by line.

5.9.0 — 2021-12-29
^^^^^^^^^^^^^^^^^^

**New platforms**

- :gh:`1996`, [BSD]: MidnightBSD.

**API changes**

- :gh:`1992`: :exc:`NoSuchProcess` message now specifies if the PID has been
  reused. Error classes now have improved ``__repr__`` and ``__str__``.
- :gh:`1999`, [Linux]: :func:`disk_partitions`: convert ``/dev/root`` device
  (an alias used on some Linux distros) to real root device path.

**Performance**

- :gh:`1851`, [Linux]: :func:`cpu_freq` reads from :proc:`/proc/cpuinfo`
  instead of many files in ``/sys`` fs, faster on systems with many CPUs.

**Documentation**

- :gh:`2042`: rewrite HISTORY.rst to use hyperlinks pointing to psutil API doc.

**Internals**

- :gh:`2005`: :envvar:`PSUTIL_DEBUG` mode now prints file name and line number
  of the debug messages coming from C extension modules.

**Bug fixes**

- :gh:`1953`, [Windows], :label:`critical`: :func:`disk_partitions` crashes due
  to insufficient buffer len.
- :gh:`1965`, [Windows], :label:`critical`: fix "Fatal Python error:
  deallocating None" when calling :func:`users` multiple times.
- :gh:`1990`, [Windows], :label:`memleak`: starting a :class:`WindowsService`
  leaked a service handle.
- :gh:`1512`, [macOS]: sometimes :meth:`Process.connections` will crash with
  ``EOPNOTSUPP`` for one connection; this is now ignored.
- :gh:`1598`, [Windows]: :func:`disk_partitions` only returns mount points on
  drives where it first finds one.
- :gh:`1874`, [SunOS]: swap output error due to incorrect range.
- :gh:`1892`, [macOS]: :func:`cpu_freq` broken on Apple M1. Also, :field:`min`
  and :field:`max` are set to 0 if they can't be determined, instead of raising
  an exception.
- :gh:`1901`, [macOS]: :meth:`Process.open_files`, :meth:`Process.connections`
  and others could randomly raise :exc:`AccessDenied` because the internal
  buffer of ``proc_pidinfo(PROC_PIDLISTFDS)`` was too small. Now dynamically
  increased until sufficient.
- :gh:`1904`, [Windows]: ``OpenProcess`` fails with ``ERROR_SUCCESS`` due to
  ``GetLastError()`` called after ``sprintf()``.
- :gh:`1913`, [Linux]: :func:`wait_procs` should catch
  :exc:`subprocess.TimeoutExpired` exception.
- :gh:`1919`, [Linux]: :func:`sensors_battery` can raise :exc:`TypeError` on
  PureOS.
- :gh:`1921`, [Windows]: :func:`swap_memory` shows committed memory instead of
  swap.
- :gh:`1940`, [Linux]: psutil does not handle ``ENAMETOOLONG`` when accessing
  process file descriptors in procfs.
- :gh:`1948`: ``memoize_when_activated`` decorator is not thread-safe.
- :gh:`1980`, [Windows]: 32bit / WoW64 processes fail to read
  :meth:`Process.name` longer than 128 characters.
- :gh:`1991`: :func:`process_iter` is not thread safe and can raise
  :exc:`TypeError` if invoked from multiple threads.
- :gh:`1956`, [macOS]: :meth:`Process.cpu_times` reports incorrect timings on
  M1 machines.
- :gh:`2023`, [Linux]: :func:`cpu_freq` return order is wrong on systems with
  more than 9 CPUs.

5.8.0 — 2020-12-19
^^^^^^^^^^^^^^^^^^

**New platforms**

- :gh:`1872`, [Windows]: PyPy 2.7.

**New APIs**

- :gh:`1863`: :func:`disk_partitions` exposes 2 extra fields: :field:`maxfile`
  and :field:`maxpath`, which are the maximum file name and path name length.

**Build and packaging**

- :gh:`1879`: provide pre-compiled wheels for Linux and macOS (yay!).

**Internals**

- :gh:`1880`: switch CI from Travis/Cirrus to GitHub Actions (Linux, macOS,
  FreeBSD). AppVeyor still used for Windows.

**Bug fixes**

- :gh:`1708`, [Linux]: get rid of :func:`sensors_temperatures` duplicates.
- :gh:`1839`, [Windows]: always raise :exc:`AccessDenied` instead of
  :exc:`WindowsError` when failing to query 64 processes from 32 bit ones by
  using ``NtWoW64`` APIs.
- :gh:`1866`, [Windows]: :meth:`Process.exe`, :meth:`Process.cmdline`,
  :meth:`Process.environ` may raise "[WinError 998] Invalid access to memory
  location" on Python 3.9 / VS 2019.
- :gh:`1874`, [SunOS]: wrong swap output given when encrypted column is
  present.
- :gh:`1875`, [Windows]: :meth:`Process.username` may raise
  ``ERROR_NONE_MAPPED`` if the SID has no corresponding account name. In this
  case :exc:`AccessDenied` is now raised.
- :gh:`1886`, [macOS]: ``EIO`` error may be raised on :meth:`Process.cmdline`
  and :meth:`Process.environ`. Now it gets translated into :exc:`AccessDenied`.
- :gh:`1887`, [Windows]: ``OpenProcess`` may fail with "[WinError 0] The
  operation completed successfully". Turn it into :exc:`AccessDenied` or
  :exc:`NoSuchProcess` depending on whether the PID is alive.
- :gh:`1891`, [macOS]: get rid of deprecated ``getpagesize()``.

5.7.3 — 2020-10-24
^^^^^^^^^^^^^^^^^^

**New APIs**

- :gh:`809`, [FreeBSD]: add support for :meth:`Process.rlimit`.
- :gh:`893`, [BSD]: add support for :meth:`Process.environ`.

**API changes**

- :gh:`1830`, [POSIX]: :func:`net_if_stats` :field:`isup` also checks whether
  the :term:`NIC` is running (meaning Wi-Fi or ethernet cable is connected).
- :gh:`1837`, [Linux]: improved battery detection and charge :field:`secsleft`
  calculation.

**Bug fixes**

- :gh:`1823`, [Windows], :label:`critical`: :meth:`Process.open_files` may
  cause a segfault due to a NULL pointer.
- :gh:`1791`, [macOS], :label:`build-fail`: fix missing include for
  ``getpagesize()``.
- :gh:`1620`, [Linux]: :func:`cpu_count` with ``logical=False`` result is
  incorrect on systems with more than one CPU socket.
- :gh:`1738`, [macOS]: :meth:`Process.exe` may raise :exc:`FileNotFoundError`
  if process is still alive but the exe file which launched it got deleted.
- :gh:`1838`, [Linux]: :func:`sensors_battery`: if :field:`percent` can be
  determined but not the remaining values, still return a result instead of
  ``None``.

5.7.2 — 2020-07-15
^^^^^^^^^^^^^^^^^^

**Bug fixes**

- wheels for 2.7 were inadvertently deleted.

5.7.1 — 2020-07-15
^^^^^^^^^^^^^^^^^^

**New platforms**

- :gh:`1768`, [Windows]: Windows Nano Server.

**API changes**

- :gh:`1747`: :meth:`Process.wait` return value is cached so that the exit code
  can be retrieved on the next call.
- :gh:`1747`, [POSIX]: :meth:`Process.wait` on POSIX now returns an enum,
  showing the negative signal which was used to terminate the process. It
  returns something like ``<Negsignal.SIGTERM: -15>``.
- :gh:`1747`: :class:`Process` class provides more info about the process on
  ``str()`` and ``repr()`` (status and exit code).

**Performance**

- :gh:`1741`, [POSIX]: ``make build`` now runs in parallel on Python >= 3.6 and
  it's about **15% faster**.

**Internals**

- :gh:`1709`: parallel tests on POSIX (``make test-parallel``). They're twice
  as fast!
- :gh:`1757`: memory leak tests are now stable.

**Bug fixes**

- :gh:`1781`, :label:`critical`: :func:`getloadavg` can crash the Python
  interpreter.
- :gh:`1726`, [Linux]: :func:`cpu_freq` parsing should use spaces instead of
  tabs on ia64.
- :gh:`1760`, [Linux]: :meth:`Process.rlimit` does not handle long long type
  properly.
- :gh:`1766`, [macOS]: :exc:`NoSuchProcess` may be raised instead of
  :exc:`ZombieProcess`.

5.7.0 — 2020-02-18
^^^^^^^^^^^^^^^^^^

**New platforms**

- :gh:`1637`, [SunOS]: old SunOS 5.10 Update 0 to 3 (partial support).
- :gh:`1686`, [Windows]: PyPy on Windows.

**API changes**

- :gh:`1648`, [Linux]: :func:`sensors_temperatures` looks into an additional
  ``/sys/device/`` directory for additional data.
- :gh:`1677`, [Windows]: :meth:`Process.exe` will succeed for all process PIDs
  (instead of raising :exc:`AccessDenied`).
- :gh:`1693`, [Windows]: :func:`boot_time`, :meth:`Process.create_time` and
  :func:`users`'s login time now have 1 micro second precision (before the
  precision was of 1 second).

**Dropped support**

- :gh:`1652`, [Windows], :label:`breaking`: Windows XP and Windows Server 2003
  (minimum is now Windows Vista).

**Performance**

- :gh:`1679`, [Windows]: :func:`net_connections` and
  :meth:`Process.connections` are **10% faster**.

**Internals**

- :gh:`1671`, [FreeBSD]: add CI testing/service for FreeBSD (Cirrus CI).
- :gh:`1682`, [PyPy]: added CI / test integration for PyPy via Travis.

**Bug fixes**

- :gh:`1646`, [FreeBSD], :label:`critical`: many :class:`Process` methods may
  cause a segfault due to a backward incompatible change in a C type on FreeBSD
  12.0.
- :gh:`1695`, [Linux], :label:`build-fail`: could not compile on kernels <=
  2.6.13 due to ``PSUTIL_HAS_IOPRIO`` not being defined.
- :gh:`1538`, [NetBSD]: :meth:`Process.cwd` may return ``ENOENT`` instead of
  :exc:`NoSuchProcess`.
- :gh:`1627`, [Linux]: :meth:`Process.memory_maps` can raise :exc:`KeyError`.
- :gh:`1642`, [SunOS]: querying basic info for PID 0 results in
  :exc:`FileNotFoundError`.
- :gh:`1656`, [Windows]: :meth:`Process.memory_full_info` raises
  :exc:`AccessDenied` even for the current user and :func:`os.getpid`.
- :gh:`1660`, [Windows]: :meth:`Process.open_files` rewritten with proper error
  handling.
- :gh:`1662`, [Windows]: :meth:`Process.exe` may raise "[WinError 0] The
  operation completed successfully".
- :gh:`1665`, [Linux]: :func:`disk_io_counters` does not take into account
  extra fields added to recent kernels.
- :gh:`1672`: use the right C type when dealing with PIDs (int or long).
- :gh:`1673`, [OpenBSD]: :meth:`Process.connections`, :meth:`Process.num_fds`
  and :meth:`Process.threads` raised wrong exception if process is gone.
- :gh:`1674`, [SunOS]: :func:`disk_partitions` may raise :exc:`OSError`.
- :gh:`1684`, [Linux]: :func:`disk_io_counters` may raise :exc:`ValueError` on
  systems not having :proc:`/proc/diskstats`.

5.6.7 — 2019-11-26
^^^^^^^^^^^^^^^^^^

**Bug fixes**

- :gh:`1630`, [Windows], :label:`build-fail`: can't compile source distribution
  due to C syntax error.

5.6.6 — 2019-11-25
^^^^^^^^^^^^^^^^^^

**Bug fixes**

- :gh:`1616`, :label:`cve`, :label:`critical`: use of ``Py_DECREF`` instead of
  ``Py_CLEAR`` will result in double ``free()`` and segfault
  (`CVE-2019-18874 <https://cve.mitre.org/cgi-bin/cvename.cgi?name=CVE-2019-18874>`__).
- :gh:`1619`, [OpenBSD], :label:`build-fail`: compilation fails due to C syntax
  error.
- :gh:`1179`, [Linux]: :meth:`Process.cmdline` now handles processes that use
  inappropriate chars to separate args.

5.6.5 — 2019-11-06
^^^^^^^^^^^^^^^^^^

**Bug fixes**

- :gh:`1615`, :label:`build-fail`: remove ``pyproject.toml`` as it was causing
  installation issues.

5.6.4 — 2019-11-04
^^^^^^^^^^^^^^^^^^

**New APIs**

- :gh:`1527`, [Linux]: added :meth:`Process.cpu_times` :field:`iowait` counter,
  which is the time spent waiting for blocking I/O to complete.

**Build and packaging**

- :gh:`1565`: add PEP 517/8 build backend and requirements specification for
  better pip integration.

**Bug fixes**

- :gh:`1126`, [Linux], :label:`critical`: :meth:`Process.cpu_affinity`
  segfaults on CentOS 5 / manylinux. :meth:`Process.cpu_affinity` support for
  CentOS 5 was removed.
- :gh:`1528`, [AIX], :label:`build-fail`: compilation error on AIX 7.2 due to
  32 vs 64 bit differences.
- :gh:`1606`, [SunOS], :label:`build-fail`: compilation fails on SunOS 5.10.
- :gh:`875`, [Windows]: :meth:`Process.cmdline`, :meth:`Process.environ` or
  :meth:`Process.cwd` may occasionally fail with ``ERROR_PARTIAL_COPY`` which
  now gets translated to :exc:`AccessDenied`.
- :gh:`1535`: :field:`type` and :field:`family` fields returned by
  :func:`net_connections` are not always turned into enums.
- :gh:`1536`, [NetBSD]: :meth:`Process.cmdline` erroneously raises
  :exc:`ZombieProcess` error if cmdline has non encodable chars.
- :gh:`1546`: usage percent may be rounded to 0 on Python 2.
- :gh:`1552`, [Windows]: :func:`getloadavg` math for calculating 5 and 15 mins
  values is incorrect.
- :gh:`1568`, [Linux]: use CC compiler env var if defined.
- :gh:`1570`, [Windows]: ``NtWow64*`` syscalls fail to raise the proper error
  code.
- :gh:`1585`, [macOS]: avoid calling ``close()`` (in C) on possible negative
  integers.

5.6.3 — 2019-06-11
^^^^^^^^^^^^^^^^^^

**New APIs**

- :gh:`1494`, [AIX]: added support for :meth:`Process.environ`.

**Bug fixes**

- :gh:`1276`, [AIX]: can't get whole :meth:`Process.cmdline`.
- :gh:`1501`, [Windows]: :meth:`Process.cmdline` and :meth:`Process.exe` raise
  unhandled "WinError 1168 element not found" exceptions for "Registry" and
  "Memory Compression" pseudo processes on Windows 10.
- :gh:`1526`, [NetBSD]: :meth:`Process.cmdline` could raise :exc:`MemoryError`.

5.6.2 — 2019-04-26
^^^^^^^^^^^^^^^^^^

**New APIs**

- :gh:`604`, [Windows]: add new :func:`getloadavg`, returning system load
  average calculation, including on Windows (emulated).
- :gh:`1476`, [Windows]: :meth:`Process.ionice` can now set high I/O priority.
  New constants: :data:`IOPRIO_VERYLOW`, :data:`IOPRIO_LOW`,
  :data:`IOPRIO_NORMAL`, :data:`IOPRIO_HIGH`.

**API changes**

- :gh:`1404`, [Linux]: :func:`cpu_count` with ``logical=False`` falls back to
  reading ``/sys/devices/system/cpu/*/topology/core_id`` if
  :proc:`/proc/cpuinfo` doesn't provide the info.

**Documentation**

- :gh:`1464`: various docfixes (always point to Python 3 doc, fix links, etc.).

**Internals**

- :gh:`1458`: provide coloured test output. Also show failures on
  ``KeyboardInterrupt``.
- :gh:`1478`: add make command to re-run tests failed on last run.
- :gh:`1462`, [Linux]: (tests) make tests invariant to ``LANG`` setting.
- :gh:`1463`: :src:`scripts/cpu_distribution.py` was broken.

**Bug fixes**

- :gh:`1480`, [Windows], :label:`critical`: :func:`cpu_count` with
  ``logical=False`` could cause a crash due to fixed read violation.
- :gh:`1491`, [SunOS], :label:`memleak`: :func:`net_if_addrs`: use ``free()``
  against ``ifap`` struct on error.
- :gh:`1223`, [Windows]: :func:`boot_time` may return incorrect value on
  Windows XP.
- :gh:`1456`, [Linux]: :func:`cpu_freq` returns ``None`` instead of 0.0 when
  :field:`min` and :field:`max` fields can't be determined.
- :gh:`1470`, [Linux]: :func:`disk_partitions`: fix corner case when
  ``/etc/mtab`` doesn't exist.
- :gh:`1471`, [SunOS]: :meth:`Process.name` and :meth:`Process.cmdline` can
  return :exc:`SystemError`.
- :gh:`1472`, [Linux]: :func:`cpu_freq` does not return all CPUs on Raspberry
  Pi 3.
- :gh:`1474`: fix formatting of ``psutil.tests()`` which mimics ``ps aux``
  output.
- :gh:`1475`, [Windows]: :attr:`OSError.winerror` attribute wasn't properly
  checked resulting in ``WindowsError(ERROR_ACCESS_DENIED)`` being raised
  instead of :exc:`AccessDenied`.
- :gh:`1477`, [Windows]: wrong or absent error handling for private
  ``NTSTATUS`` Windows APIs. Different process methods were affected by this.
- :gh:`1486`, [AIX], [SunOS]: :exc:`AttributeError` when interacting with
  :class:`Process` methods involved in :meth:`Process.oneshot` context.
- :gh:`1493`, [Linux]: :func:`cpu_freq`: handle the case where
  ``/sys/devices/system/cpu/cpufreq/`` exists but it's empty.

5.6.1 — 2019-03-11
^^^^^^^^^^^^^^^^^^

**Bug fixes**

- :gh:`1448`, [Windows], :label:`critical`: crash on import due to
  ``rtlIpv6AddressToStringA`` not available on Wine.
- :gh:`1451`, [Windows], :label:`cve`, :label:`critical`:
  :meth:`Process.memory_full_info` could free an uninitialized pointer,
  corrupting the heap, when ``QueryWorkingSet`` failed, e.g. if the inspected
  process exited mid-call. It now uses ``NtQueryVirtualMemory`` to calculate
  :term:`USS` memory.
- :gh:`1329`, [AIX], :label:`build-fail`: psutil doesn't compile on AIX 6.1.

5.6.0 — 2019-03-05
^^^^^^^^^^^^^^^^^^

**New APIs**

- :gh:`1433`: new :meth:`Process.parents` method.

**API changes**

- :gh:`1291`, [macOS], :label:`cve`, :label:`critical`, :label:`breaking`:
  :meth:`Process.memory_maps` could free an already-freed Python object and
  corrupt memory when the inspected process exited mid-call (or, on macOS
  10.13+, on an internal error). It had been broken for years and was removed.
- :gh:`1420`, [Windows]: in case of exception :func:`disk_usage` now also shows
  the path name.
- :gh:`1437`: :func:`pids` are returned in sorted order.

**Performance**

- :gh:`1379`, [Windows]: :meth:`Process.suspend` and :meth:`Process.resume` now
  use ``NtSuspendProcess`` / ``NtResumeProcess`` instead of stopping / resuming
  all threads. Faster and more reliable.
- :gh:`1422`, [Windows]: DLL-loaded Windows APIs are now loaded once on startup
  instead of per function call, significantly faster.
- :gh:`1426`, [Windows]: ``PAGESIZE`` and number of processors is now
  calculated on startup.

**Internals**

- :gh:`1428`: in case of error, the traceback message now shows the underlying
  C function called which failed.
- :gh:`1442`: Python 3 is now the default interpreter used by Makefile.

**Bug fixes**

- :gh:`1411`, [BSD], :label:`critical`, :label:`memleak`: lack of ``Py_DECREF``
  could cause segmentation fault on process instantiation.
- :gh:`1353`: :func:`process_iter` is now thread safe (it rarely raised
  :exc:`TypeError`).
- :gh:`1394`, [Windows]: :meth:`Process.name` and :meth:`Process.exe` may
  erroneously return "Registry" or fail with "[Error 0] The operation completed
  successfully". ``QueryFullProcessImageNameW`` is now used instead of
  ``GetProcessImageFileNameW`` in order to prevent that.
- :gh:`1419`, [Windows]: :meth:`Process.environ` raises
  :exc:`NotImplementedError` when querying a 64-bit process in 32-bit-WoW mode.
  Now it raises :exc:`AccessDenied`.
- :gh:`1427`, [macOS]: :meth:`Process.cmdline` and :meth:`Process.environ` may
  erroneously raise :exc:`OSError` on failed ``malloc()``.
- :gh:`1429`, [Windows]: ``SE DEBUG`` was not properly set for current process.
  It is now, and it should result in less :exc:`AccessDenied` exceptions for
  low PID processes.
- :gh:`1432`, [Windows]: ``Process.memory_info_ex()``'s USS memory is
  miscalculated because we're not using the actual system ``PAGESIZE``.
- :gh:`1439`, [NetBSD]: :meth:`Process.connections` may return incomplete
  results if using :meth:`Process.oneshot`.
- :gh:`1447`: original exception wasn't turned into :exc:`NoSuchProcess` /
  :exc:`AccessDenied` exceptions when using :meth:`Process.oneshot` context
  manager.

5.5.1 — 2019-02-15
^^^^^^^^^^^^^^^^^^

**API changes**

- :gh:`1384`, [Windows]: on Windows >= 8.1, :meth:`Process.cmdline` falls back
  to ``NtQueryInformationProcess`` on ``ERROR_ACCESS_DENIED``.

**Bug fixes**

- :gh:`1408`, [AIX], :label:`build-fail`: psutil won't compile on AIX 7.1 due
  to missing header.
- :gh:`1394`, [Windows]: :meth:`Process.exe` returns "[Error 0] The operation
  completed successfully" when Python process runs in "Virtual Secure Mode".
- :gh:`1402`: psutil exceptions' ``repr()`` show the internal private module
  path.

5.5.0 — 2019-01-23
^^^^^^^^^^^^^^^^^^

**New APIs**

- :gh:`1350`, [FreeBSD]: added support for :func:`sensors_temperatures`.
- :gh:`1352`, [FreeBSD]: added support for :func:`cpu_freq`.

**Bug fixes**

- :gh:`1111`: :meth:`Process.oneshot` is now thread safe.
- :gh:`1354`, [Linux]: :func:`disk_io_counters` fails on Linux kernel 4.18+.
- :gh:`1357`, [Linux]: :meth:`Process.memory_maps` and
  :meth:`Process.io_counters` methods are no longer exposed if not supported by
  the kernel.
- :gh:`1368`, [Windows]: fix :meth:`Process.ionice` mismatch.
- :gh:`1370`, [Windows]: improper usage of ``CloseHandle()`` may lead to
  override the original error code when raising an exception.
- :gh:`1373`: incorrect handling of cache in :meth:`Process.oneshot` context
  causes :class:`Process` instances to return incorrect results.
- :gh:`1376`, [Windows]: ``OpenProcess`` now uses
  ``PROCESS_QUERY_LIMITED_INFORMATION`` where possible, reducing
  :exc:`AccessDenied` for system processes. Also check if a variable is
  ``NULL`` before freeing it.

5.4.8 — 2018-10-30
^^^^^^^^^^^^^^^^^^

**API changes**

- :gh:`1197`, [Linux]: :func:`cpu_freq` falls back to :proc:`/proc/cpuinfo` if
  ``/sys/devices/system/cpu/*`` is not available.
- :gh:`1310`, [Linux]: :func:`sensors_temperatures` falls back to
  ``/sys/class/thermal`` if ``/sys/class/hwmon`` is not available (e.g.
  Raspberry Pi).

**Build and packaging**

- :gh:`1320`, [POSIX]: better compilation support when using g++ instead of
  GCC.

**Bug fixes**

- :gh:`715`: do not print exception on import time in case :func:`cpu_times`
  fails.
- :gh:`1004`, [Linux]: :meth:`Process.io_counters` may raise :exc:`ValueError`.
- :gh:`1277`, [macOS]: available and used memory (:func:`virtual_memory`)
  metrics are not accurate.
- :gh:`1294`, [Windows]: :meth:`Process.connections` may sometimes fail with
  intermittent ``0xC0000001``.
- :gh:`1307`, [Linux]: :func:`disk_partitions` does not honour
  :data:`PROCFS_PATH`.
- :gh:`1320`, [AIX]: system CPU times (:func:`cpu_times`) were being reported
  with ticks unit as opposed to seconds.
- :gh:`1332`, [macOS]: psutil debug messages are erroneously printed all the
  time.
- :gh:`1346`, [SunOS]: :func:`net_connections` returns an empty list.

5.4.7 — 2018-08-14
^^^^^^^^^^^^^^^^^^

**New APIs**

- :gh:`1309`, [Linux]: added :data:`STATUS_PARKED` constant for
  :meth:`Process.status`.

**API changes**

- :gh:`1286`, [macOS]: ``OSX`` constant is now deprecated in favor of new
  :data:`MACOS`.
- :gh:`1321`, [Linux]: :func:`disk_io_counters` falls back to ``/sys/block`` if
  :proc:`/proc/diskstats` is not available.

**Bug fixes**

- :gh:`1209`, [macOS]: :meth:`Process.memory_maps` may fail with ``EINVAL`` due
  to poor ``task_for_pid()`` syscall. :exc:`AccessDenied` is now raised
  instead.
- :gh:`1278`, [macOS]: :meth:`Process.threads` incorrectly returns microseconds
  instead of seconds.
- :gh:`1279`, [Linux], [macOS], [BSD]: :func:`net_if_stats` may return
  ``ENODEV``.
- :gh:`1294`, [Windows]: :meth:`Process.connections` may sometimes fail with
  :exc:`MemoryError`.
- :gh:`1305`, [Linux]: :func:`disk_io_counters` may report inflated r/w bytes
  values.
- :gh:`1309`, [Linux]: :meth:`Process.status` is unable to recognize
  :field:`idle` and :field:`parked` statuses (returns ``"?"``).
- :gh:`1313`, [Linux]: :func:`disk_io_counters` can report inflated values due
  to counting base disk device and its partition(s) twice.
- :gh:`1323`, [Linux]: :func:`sensors_temperatures` may fail with
  :exc:`ValueError`.

5.4.6 — 2018-06-07
^^^^^^^^^^^^^^^^^^

**API changes**

- :gh:`1273`: :func:`net_if_addrs` named tuple's name has been renamed from
  ``snic`` to ``snicaddr``.

**Bug fixes**

- :gh:`1258`, [Windows], :label:`cve`, :label:`critical`:
  :meth:`Process.username` could decref uninitialized pointers, corrupting
  memory, when a token API call failed (e.g. ``OpenProcessToken``,
  ``GetTokenInformation`` or ``LookupAccountSidW``).
- :gh:`1274`, [Linux]: there was a small chance :meth:`Process.children` may
  swallow :exc:`AccessDenied` exceptions.

5.4.5 — 2018-04-13
^^^^^^^^^^^^^^^^^^

**Bug fixes**

- :gh:`1268`: setup.py's ``extra_require`` parameter requires latest setuptools
  version, breaking quite a lot of installations.

5.4.4 — 2018-04-13
^^^^^^^^^^^^^^^^^^

**New APIs**

- :gh:`1239`, [Linux]: expose kernel :field:`slab` memory field for
  :func:`virtual_memory`.

**API changes**

- :gh:`771`, [Windows], :label:`breaking`: :func:`cpu_count` with
  ``logical=False`` on Windows XP and Vista is no longer supported and returns
  ``None``.

**Bug fixes**

- :gh:`1194`, [SunOS], :label:`critical`: fix double ``free()`` in
  :meth:`Process.cpu_num`. Also return nice value from ``psinfo`` as
  ``getpriority()`` doesn't support real-time processes, and fix undefined
  behavior related to strict-aliasing rules and warnings.
- :gh:`694`, [SunOS]: :meth:`Process.cmdline` could be truncated at the 15th
  character when reading it from ``/proc``. An extra effort is made by reading
  it from process address space first.
- :gh:`771`, [Windows]: on systems using process groups (> 64 cores),
  :func:`cpu_count` (both logical and cores) returns a wrong (smaller) number,
  :func:`cpu_times` with ``percpu=True`` returns fewer CPUs, and
  :func:`cpu_stats` and :func:`cpu_freq` may return incorrect results.
- :gh:`1193`, [SunOS]: return uid/gid from ``/proc/pid/psinfo`` if there aren't
  enough permissions for ``/proc/pid/cred``.
- :gh:`1210`, [Linux]: :func:`cpu_percent` steal time may remain stuck at 100%
  due to Linux erroneously reporting a decreased steal time between calls.
- :gh:`1216`, [Windows]: fix compatibility with Python 2.6.
- :gh:`1222`, [Linux]: :meth:`Process.memory_full_info` was erroneously summing
  "Swap:" and "SwapPss:". Same for "Pss:" and "SwapPss". Not anymore.
- :gh:`1224`, [Windows]: :meth:`Process.wait` may erroneously raise
  :exc:`TimeoutExpired`.
- :gh:`1238`, [Linux]: :func:`sensors_battery` may return ``None`` in case
  battery is not listed as "BAT0" under ``/sys/class/power_supply``.
- :gh:`1240`, [Windows]: :func:`cpu_times` float loses accuracy in a long
  running system.
- :gh:`1245`, [Linux]: :func:`sensors_temperatures` may fail with
  :exc:`IOError` "no such file".
- :gh:`1255`, [FreeBSD]: :func:`swap_memory` stats were erroneously represented
  in KB.

5.4.3 — 2018-01-01
^^^^^^^^^^^^^^^^^^

**API changes**

- :gh:`775`, [Windows]: :func:`disk_partitions` returns mount points.

**Bug fixes**

- :gh:`1190`, [macOS]: :func:`pids` may return ``False`` on macOS.

5.4.2 — 2017-12-07
^^^^^^^^^^^^^^^^^^

**New APIs**

- :gh:`1173`: add :envvar:`PSUTIL_DEBUG` environment variable to print debug
  messages on stderr.
- :gh:`1177`, [macOS]: added support for :func:`sensors_battery`.

**API changes**

- :gh:`1188`: ``Process.memory_info_ex()`` now warns with :exc:`FutureWarning`
  instead of :exc:`DeprecationWarning`.

**Performance**

- :gh:`1183`: :meth:`Process.children` is **2x faster** on POSIX and
  **2.4x faster** on Linux.

**Internals**

- :gh:`1172`, [Windows]: ``make test`` does not work.

**Bug fixes**

- :gh:`1152`, [Windows]: :func:`disk_io_counters` may return an empty dict.
- :gh:`1169`, [Linux]: :func:`users` ``hostname`` returns username instead.
- :gh:`1179`, [Linux]: :meth:`Process.cmdline` can now split args for processes
  that overwrite :proc:`/proc/pid/cmdline` with spaces instead of null bytes.
- :gh:`1181`, [macOS]: :meth:`Process.memory_maps` may raise ``ENOENT``.
- :gh:`1187`, [macOS]: :func:`pids` does not return PID 0 on recent macOS
  versions.

5.4.1 — 2017-11-08
^^^^^^^^^^^^^^^^^^

**New APIs**

- :gh:`1164`, [AIX]: add support for :meth:`Process.num_ctx_switches`.

**Dropped support**

- :gh:`1053`, :label:`breaking`: Python 3.3 (psutil still works but it's no
  longer tested).

**Internals**

- :gh:`1151`: ``python -m psutil.tests`` fails.

**Bug fixes**

- :gh:`1154`, [AIX], :label:`build-fail`: psutil won't compile on AIX 6.1.0.
- :gh:`1150`, [Windows]: when a process is terminated now the exit code is set
  to ``SIGTERM`` instead of ``0``.
- :gh:`1167`, [Windows]: :func:`net_io_counters` packets count now also
  includes non-unicast packets.

5.4.0 — 2017-10-12
^^^^^^^^^^^^^^^^^^

**New platforms**

- :gh:`1123`, [AIX]: AIX.

**Bug fixes**

- :gh:`1127`, [macOS], :label:`cve`, :label:`critical`:
  :meth:`Process.open_files` could decref a stale Python object, corrupting
  memory, when the inspected process exited or hit an error mid-iteration.
- :gh:`1133`, [Windows], :label:`build-fail`: can't compile on newer versions
  of Visual Studio 2017 15.4.
- :gh:`1138`, [Linux], :label:`build-fail`: can't compile on CentOS 5.0 and
  RedHat 5.0.
- :gh:`1009`, [Linux]: :func:`sensors_temperatures` may crash with
  :exc:`IOError`.
- :gh:`1012`, [Windows]: :func:`disk_io_counters` :field:`read_time` and
  :field:`write_time` were expressed in tens of micro seconds instead of
  milliseconds.
- :gh:`1129`, [Linux]: :func:`sensors_fans` may crash with :exc:`IOError`.
- :gh:`1131`, [SunOS]: fix compilation warnings.

5.3.1 — 2017-09-10
^^^^^^^^^^^^^^^^^^

**Build and packaging**

- :gh:`1120`, [Windows], :label:`breaking`: ``.exe`` files are no longer
  uploaded on PyPI as per PEP-527. Only wheels are provided.

**Documentation**

- :gh:`1124`: documentation moved to http://psutil.readthedocs.io.

**Bug fixes**

- :gh:`1105`, [FreeBSD], :label:`build-fail`: psutil does not compile on
  FreeBSD 12.
- :gh:`1125`, [BSD]: :func:`net_connections` raises :exc:`TypeError`.

5.3.0 — 2017-09-01
^^^^^^^^^^^^^^^^^^

**New APIs**

- :gh:`802`: :func:`disk_io_counters` and :func:`net_io_counters` no longer
  wrap (restart from 0). New *nowrap* argument.
- :gh:`1022`: :func:`users` provides a new :field:`pid` field.
- :gh:`1025`: :func:`process_iter` accepts new *attrs* and *ad_value*
  parameters to invoke :meth:`Process.as_dict` inline.
- :gh:`1051`: :func:`disk_usage` on Python 3 is now able to accept bytes.
- :gh:`1091`, [SunOS]: implemented :meth:`Process.environ`.

**API changes**

- :gh:`1039`, :label:`breaking`: returned types consolidation. 1) Windows /
  :meth:`Process.cpu_times`: fields #3 and #4 were int instead of float. 2)
  Linux / FreeBSD / OpenBSD: :meth:`Process.connections` :field:`raddr` is now
  set to ``""`` instead of ``None`` when retrieving UNIX sockets.
- :gh:`1040`, :label:`breaking`: all strings are encoded by using OS fs
  encoding.
- :gh:`1040`, :label:`breaking`: the following Windows APIs on Python 2 now
  return a string instead of unicode: :meth:`Process.memory_maps`'s
  :field:`path` field, :meth:`WindowsService.binpath`,
  :meth:`WindowsService.description`, :meth:`WindowsService.display_name`,
  :meth:`WindowsService.username`.
- :gh:`928`: :func:`net_connections` and :meth:`Process.connections`
  :field:`laddr` and :field:`raddr` are now named tuples.
- :gh:`1015`: :func:`swap_memory` now reads :proc:`/proc/meminfo` instead of
  ``sysinfo()`` syscall, so it works with :data:`PROCFS_PATH` for containers.
- :gh:`1040`: implemented full unicode support.
- :gh:`1079`, [FreeBSD]: :func:`net_connections` :field:`fd` number is now
  being set for real (instead of ``-1``).

**Build and packaging**

- :gh:`1060`: source distribution now only includes relevant files.

**Internals**

- :gh:`1058`: test suite now enables all warnings by default.

**Bug fixes**

- :gh:`1064`, [NetBSD], :label:`critical`: :func:`swap_memory` may segfault in
  case of error.
- :gh:`1042`, [FreeBSD], :label:`build-fail`: psutil won't compile on FreeBSD
  12.
- :gh:`1033`, [macOS], [FreeBSD], :label:`memleak`: memory leak for
  :func:`net_connections` and :meth:`Process.connections` when retrieving UNIX
  sockets (``kind='unix'``).
- :gh:`1047`, [Windows], :label:`memleak`: :meth:`Process.username`: memory
  leak in case exception is thrown.
- :gh:`1050`, [Windows], :label:`memleak`: :meth:`Process.memory_maps` leaks
  memory.
- :gh:`1067`, [NetBSD], :label:`memleak`: :meth:`Process.cmdline` leaks memory
  if process has terminated.
- :gh:`1068`, [OpenBSD], :label:`memleak`: :func:`net_connections` leaks memory
  if ``sysctl()`` fails.
- :gh:`989`, [Windows]: :func:`boot_time` may return a negative value.
- :gh:`1007`, [Windows]: :func:`boot_time` can have a 1 sec fluctuation between
  calls. The first call value is now cached.
- :gh:`1013`, [FreeBSD]: :func:`net_connections` may return incorrect PID.
- :gh:`1014`, [Linux]: :class:`Process` class can mask legitimate ``ENOENT``
  exceptions as :exc:`NoSuchProcess`.
- :gh:`1016`: :func:`disk_io_counters` raises :exc:`RuntimeError` on a system
  with no disks.
- :gh:`1017`: :func:`net_io_counters` raises :exc:`RuntimeError` on a system
  with no network cards installed.
- :gh:`1021`, [Linux]: :meth:`Process.open_files` may erroneously raise
  :exc:`NoSuchProcess` instead of skipping a file which gets deleted while open
  files are retrieved.
- :gh:`1029`, [macOS], [FreeBSD]: :meth:`Process.connections` with
  ``family=unix`` on Python 3 doesn't properly handle unicode paths and may
  raise :exc:`UnicodeDecodeError`.
- :gh:`1040`: fixed many unicode related issues such as
  :exc:`UnicodeDecodeError` on Python 3 + POSIX and invalid encoded data on
  Windows.
- :gh:`1044`, [macOS]: different :class:`Process` methods incorrectly raise
  :exc:`AccessDenied` for zombie processes.
- :gh:`1046`, [Windows]: :func:`disk_partitions` on Windows overrides user's
  ``SetErrorMode``.
- :gh:`1048`, [Windows]: :func:`users`'s :field:`host` field reports an invalid
  IP address.
- :gh:`1055`: :func:`cpu_count` is no longer cached (CPUs can be disabled at
  runtime on Linux). :meth:`Process.cpu_percent` also affected.
- :gh:`1058`: fixed Python warnings.
- :gh:`1062`: :func:`disk_io_counters` and :func:`net_io_counters` raise
  :exc:`TypeError` if no disks or NICs are installed on the system.
- :gh:`1063`, [NetBSD]: :func:`net_connections` may list incorrect sockets.
- :gh:`1065`, [OpenBSD]: :meth:`Process.cmdline` may raise :exc:`SystemError`.
- :gh:`1069`, [FreeBSD]: :meth:`Process.cpu_num` may return 255 for certain
  kernel processes.
- :gh:`1071`, [Linux]: :func:`cpu_freq` may raise :exc:`IOError` on old RedHat
  distros.
- :gh:`1074`, [FreeBSD]: :func:`sensors_battery` raises :exc:`OSError` in case
  of no battery.
- :gh:`1075`, [Windows]: :func:`net_if_addrs`: ``inet_ntop()`` return value is
  not checked.
- :gh:`1077`, [SunOS]: on SunOS 5.10 :func:`net_if_addrs` shows garbage
  addresses and :func:`net_connections` does not work.
- :gh:`1079`, [FreeBSD]: :func:`net_connections` didn't list locally connected
  sockets.
- :gh:`1085`: :func:`cpu_count` return value is now checked and forced to
  ``None`` if <= 1.
- :gh:`1087`: :meth:`Process.cpu_percent` guards against :func:`cpu_count`
  returning ``None`` and assumes 1 instead.
- :gh:`1093`, [SunOS]: :meth:`Process.memory_maps` shows wrong 64 bit
  addresses.
- :gh:`1094`, [Windows]: fix :func:`pid_exists` returning wrong result. All
  ``OpenProcess`` APIs now verify the PID is actually running.
- :gh:`1098`, [Windows]: :meth:`Process.wait` may erroneously return sooner,
  when the PID is still alive.
- :gh:`1099`, [Windows]: :meth:`Process.terminate` may raise
  :exc:`AccessDenied` even if the process already died.
- :gh:`1101`, [Linux]: :func:`sensors_temperatures` may raise ``ENODEV``.

5.2.2 — 2017-04-10
^^^^^^^^^^^^^^^^^^

**Bug fixes**

- :gh:`1000`: fixed some setup.py warnings.
- :gh:`1002`, [SunOS]: remove C macro which will not be available on new
  Solaris versions.
- :gh:`1004`, [Linux]: :meth:`Process.io_counters` may raise :exc:`ValueError`.
- :gh:`1006`, [Linux]: :func:`cpu_freq` may return ``None`` on some Linux
  versions that do not support the function. Let's not make the function
  available instead.
- :gh:`1009`, [Linux]: :func:`sensors_temperatures` may raise :exc:`OSError`.
- :gh:`1010`, [Linux]: :func:`virtual_memory` may raise :exc:`ValueError` on
  Ubuntu 14.04.

5.2.1 — 2017-03-24
^^^^^^^^^^^^^^^^^^

**Bug fixes**

- :gh:`981`, [Linux]: :func:`cpu_freq` may return an empty list.
- :gh:`993`, [Windows]: :meth:`Process.memory_maps` on Python 3 may raise
  :exc:`UnicodeDecodeError`.
- :gh:`996`, [Linux]: :func:`sensors_temperatures` may not show all
  temperatures.
- :gh:`997`, [FreeBSD]: :func:`virtual_memory` may fail due to missing
  ``sysctl`` parameter on FreeBSD 12.

5.2.0 — 2017-03-05
^^^^^^^^^^^^^^^^^^

**New APIs**

- :gh:`974`, [Linux]: add :func:`sensors_fans` function.
- :gh:`976`, [Windows]: :meth:`Process.io_counters` has 2 new fields:
  :field:`other_count` and :field:`other_bytes`.
- :gh:`976`, [Linux]: :meth:`Process.io_counters` has 2 new fields:
  :field:`read_chars` and :field:`write_chars`.

**Bug fixes**

- :gh:`985`, [Windows], :label:`cve`, :label:`critical`:
  :meth:`Process.open_files` could crash when the worker thread querying a
  handle name timed out: the thread was killed and a fiber it owned was then
  deleted, a double-delete. An inspected process holding a handle whose name
  query blocks could trigger the timeout.
- :gh:`872`, [Linux], :label:`build-fail`: can now compile on Linux by using
  MUSL C library.
- :gh:`986`, [Linux]: :meth:`Process.cwd` may raise :exc:`NoSuchProcess`
  instead of :exc:`ZombieProcess`.

5.1.3 — 2017-02-07
^^^^^^^^^^^^^^^^^^

**Bug fixes**

- :gh:`971`, [Linux]: :func:`sensors_temperatures` didn't work on CentOS 7.
- :gh:`973`: :func:`cpu_percent` may raise :exc:`ZeroDivisionError`.

5.1.2 — 2017-02-03
^^^^^^^^^^^^^^^^^^

**Bug fixes**

- :gh:`966`, [Linux]: :func:`sensors_battery` :field:`power_plugged` may
  erroneously return ``None`` on Python 3.
- :gh:`968`, [Linux]: :func:`disk_io_counters` raises :exc:`TypeError` on
  Python 3.
- :gh:`970`, [Linux]: :func:`sensors_battery` :field:`name` and :field:`label`
  fields on Python 3 are bytes instead of str.

5.1.1 — 2017-02-03
^^^^^^^^^^^^^^^^^^

**API changes**

- :gh:`966`, [Linux]: :func:`sensors_battery` :field:`percent` is a float and
  is more precise.

**Bug fixes**

- :gh:`964`, [Windows]: :meth:`Process.username` and :func:`users` may return
  badly decoded characters on Python 3.
- :gh:`965`, [Linux]: :func:`disk_io_counters` may miscalculate sector size and
  report the wrong number of bytes read and written.
- :gh:`966`, [Linux]: :func:`sensors_battery` may fail with
  :exc:`FileNotFoundError`, and its :field:`power_plugged` field may lie.

5.1.0 — 2017-02-01
^^^^^^^^^^^^^^^^^^

**New APIs**

- :gh:`357`: added :meth:`Process.cpu_num` (what CPU a process is on).
- :gh:`371`, [Linux]: added :func:`sensors_temperatures`.
- :gh:`941`: added :func:`cpu_freq` (CPU frequency).
- :gh:`955`, [Linux], [Windows]: added :func:`sensors_battery`.
- :gh:`956`: :meth:`Process.cpu_affinity` can now be passed ``[]`` argument as
  an alias to set affinity against all eligible CPUs.

**Bug fixes**

- :gh:`948`, :label:`build-fail`: cannot install psutil with
  ``PYTHONOPTIMIZE=2``.
- :gh:`687`, [Linux]: :func:`pid_exists` no longer returns ``True`` if passed a
  process thread ID.
- :gh:`950`, [Windows]: :meth:`Process.cpu_percent` was calculated incorrectly
  and showed higher number than real usage.
- :gh:`951`, [Windows]: the uploaded wheels for Python 3.6 64 bit didn't work.
- :gh:`959`: psutil exception objects could not be pickled.
- :gh:`960`: :class:`Popen` ``wait()`` did not return the correct negative exit
  status if process is killed by a signal.
- :gh:`961`, [Windows]: :meth:`WindowsService.description` method may fail with
  ``ERROR_MUI_FILE_NOT_FOUND``.

5.0.1 — 2016-12-21
^^^^^^^^^^^^^^^^^^

**Build and packaging**

- :gh:`939`: tar.gz distribution went from 1.8M to 258K.

**Bug fixes**

- :gh:`609`, [SunOS], :label:`build-fail`: psutil does not compile on Solaris
  10.
- :gh:`936`, [Windows], :label:`build-fail`: fix compilation error on VS 2013.
- :gh:`811`, [Windows]: provide a more meaningful error message if trying to
  use psutil on unsupported Windows XP.
- :gh:`940`, [Linux]: :func:`cpu_percent` and :func:`cpu_times_percent` were
  calculated incorrectly as :field:`iowait`, :field:`guest` and
  :field:`guest_nice` times were not properly taken into account.
- :gh:`944`, [OpenBSD]: :func:`pids` was omitting PID 0.

5.0.0 — 2016-11-06
^^^^^^^^^^^^^^^^^^

**New APIs**

- :gh:`799`: new :meth:`Process.oneshot` context manager (**+2x faster** in
  general, **+2x to +6x** on Windows).

**Bug fixes**

- :gh:`933`, [Windows], :label:`memleak`: memory leak in :func:`cpu_stats` and
  :meth:`WindowsService.description` method.
- :gh:`932`, [NetBSD]: :func:`net_connections` and :meth:`Process.connections`
  may fail without raising an exception.
- :gh:`943`: better error message in case of version conflict on import.

4.4.2 — 2016-10-26
^^^^^^^^^^^^^^^^^^

**Bug fixes**

- :gh:`931`, [SunOS], :label:`build-fail`: psutil no longer compiles on
  Solaris.

4.4.1 — 2016-10-25
^^^^^^^^^^^^^^^^^^

**Bug fixes**

- :gh:`927`: :class:`Popen` ``__del__`` may cause maximum recursion depth
  error.

4.4.0 — 2016-10-23
^^^^^^^^^^^^^^^^^^

**New APIs**

- :gh:`874`, [Windows]: make :func:`net_if_addrs` also return the
  :field:`netmask`.

**API changes**

- :gh:`887`, [Linux]: :func:`virtual_memory` :field:`available` and
  :field:`used` are more precise and match ``free`` utility. Also handles LXC
  containers.

**Internals**

- :gh:`891`: :src:`scripts/procinfo.py` has been updated and provides a lot
  more info.

**Bug fixes**

- :gh:`514`, [macOS], :label:`critical`: :meth:`Process.memory_maps` can
  segfault.
- :gh:`926`, [macOS], :label:`cve`, :label:`critical`: :meth:`Process.environ`
  freed the same buffer twice (Python 3 only) when the inspected process had an
  environment variable that was not valid UTF-8, which the process controls.
- :gh:`783`, [macOS]: :meth:`Process.status` may erroneously return
  :data:`STATUS_RUNNING` for zombie processes.
- :gh:`798`, [Windows]: :meth:`Process.open_files` returns an empty list on
  Windows 10.
- :gh:`825`, [Linux]: :meth:`Process.cpu_affinity`: fix possible double close
  and use of unopened socket.
- :gh:`880`, [Windows]: fix race condition inside :func:`net_connections`.
- :gh:`885`: :exc:`ValueError` is raised if a negative integer is passed to
  :func:`cpu_percent` functions.
- :gh:`892`, [Linux]: :meth:`Process.cpu_affinity` with ``[-1]`` as arg raises
  :exc:`SystemError` with no error set; now :exc:`ValueError` is raised.
- :gh:`906`, [BSD]: :func:`disk_partitions` with ``all=False`` returned an
  empty list. Now the argument is ignored and all partitions are always
  returned.
- :gh:`907`, [FreeBSD]: :meth:`Process.exe` may fail with :exc:`OSError`
  ``ENOENT``.
- :gh:`908`, [macOS], [BSD]: different process methods could erroneously mask
  the real error for high-privileged PIDs and raise :exc:`NoSuchProcess` and
  :exc:`AccessDenied` instead of :exc:`OSError` and :exc:`RuntimeError`.
- :gh:`909`, [macOS]: :meth:`Process.open_files` and
  :meth:`Process.connections` methods may raise :exc:`OSError` with no
  exception set if process is gone.
- :gh:`916`, [macOS]: fix many compilation warnings.

4.3.1 — 2016-09-01
^^^^^^^^^^^^^^^^^^

**Build and packaging**

- :gh:`881`: ``make install`` now works also when using a virtual env.

**Bug fixes**

- :gh:`870`, [Windows], :label:`memleak`: handle leak inside
  ``psutil_get_process_data``.
- :gh:`854`: :meth:`Process.as_dict` raises :exc:`ValueError` if passed an
  erroneous attrs name.
- :gh:`857`, [SunOS]: :meth:`Process.cpu_times`, :meth:`Process.cpu_percent`,
  :meth:`Process.threads` and :meth:`Process.memory_maps` may raise
  :exc:`RuntimeError` if attempting to query a 64bit process with a 32bit
  Python. "Null" values are returned as a fallback.
- :gh:`858`: :meth:`Process.as_dict` should not call
  ``Process.memory_info_ex()`` because it's deprecated.
- :gh:`863`, [Windows]: :meth:`Process.memory_maps` truncates addresses above
  32 bits.
- :gh:`866`, [Windows]: :func:`win_service_iter` and services in general are
  not able to handle unicode service names / descriptions.
- :gh:`869`, [Windows]: :meth:`Process.wait` may raise :exc:`TimeoutExpired`
  with wrong timeout unit (ms instead of sec).

4.3.0 — 2016-06-18
^^^^^^^^^^^^^^^^^^

**Bug fixes**

- :gh:`812`, [NetBSD], :label:`build-fail`: fix compilation on NetBSD-5.x.
- :gh:`810`, [Windows]: Windows wheels are incompatible with pip 7.1.2.
- :gh:`823`, [NetBSD]: :func:`virtual_memory` raises :exc:`TypeError` on Python
  3.
- :gh:`829`, [POSIX]: :func:`disk_usage` :field:`percent` field takes root
  reserved space into account.
- :gh:`816`, [Windows]: fixed :func:`net_io_counters` values wrapping after
  4.3GB in Windows Vista (NT 6.0) and above using 64bit values from newer win
  APIs.

4.2.0 — 2016-05-14
^^^^^^^^^^^^^^^^^^

**New APIs**

- :gh:`795`, [Windows]: new APIs to deal with Windows services:
  :func:`win_service_iter` and :func:`win_service_get`.
- :gh:`800`, [Linux]: :func:`virtual_memory` returns a new :field:`shared`
  field.

**Performance**

- :gh:`819`, [Linux]: speedup ``/proc`` parsing: :meth:`Process.ppid` +20%
  faster. :meth:`Process.status` **+28% faster**. :meth:`Process.name`
  **+25% faster**. :meth:`Process.num_threads` **+20% faster** on Python 3.

**Bug fixes**

- :gh:`797`, [Linux]: :func:`net_if_stats` may raise :exc:`OSError` for certain
  NIC cards.
- :gh:`813`: :meth:`Process.as_dict` should ignore extraneous attribute names
  which get attached to the :class:`Process` instance.

4.1.0 — 2016-03-12
^^^^^^^^^^^^^^^^^^

**New APIs**

- :gh:`777`, [Linux]: :meth:`Process.open_files` on Linux returns 3 new fields:
  :field:`position`, :field:`mode` and :field:`flags`.
- :gh:`779`: :meth:`Process.cpu_times` returns two new fields,
  :field:`children_user` and :field:`children_system` (always set to 0 on macOS
  and Windows).
- :gh:`789`, [Windows]: :func:`cpu_times` returns two new fields:
  :field:`interrupt` and :field:`dpc`. Same for :func:`cpu_times_percent`.
- :gh:`792`: new :func:`cpu_stats` function returning number of CPU
  :field:`ctx_switches`, :field:`interrupts`, :field:`soft_interrupts` and
  :field:`syscalls`.

**Bug fixes**

- :gh:`780`, [macOS], :label:`build-fail`: psutil does not compile with some
  GCC versions.
- :gh:`790`, [macOS], :label:`build-fail`: psutil won't compile on macOS 10.4.
- :gh:`774`, [FreeBSD]: :func:`net_io_counters` dropout is no longer set to 0
  if the kernel provides it.
- :gh:`776`, [Linux]: :meth:`Process.cpu_affinity` may erroneously raise
  :exc:`NoSuchProcess`.
- :gh:`786`: :func:`net_if_addrs` may report incomplete MAC addresses.
- :gh:`788`, [NetBSD]: :func:`virtual_memory` :field:`buffers` and
  :field:`shared` values were set to 0.

4.0.0 — 2016-02-17
^^^^^^^^^^^^^^^^^^

**New APIs**

- :gh:`523`, [Linux], [FreeBSD]: :func:`disk_io_counters` returns a new
  :field:`busy_time` field.
- :gh:`732`: :meth:`Process.environ`.
- :gh:`753`, [Linux], [macOS], [Windows]: process :term:`USS` and :term:`PSS`
  (Linux) "real" memory stats.
- :gh:`755`: :meth:`Process.memory_percent` ``memtype`` parameter.
- :gh:`760`: expose OS constants (:data:`LINUX`, ``OSX``, etc.)
- :gh:`756`, [Linux]: :func:`disk_io_counters` returns 2 new fields:
  :field:`read_merged_count` and :field:`write_merged_count`.

**API changes**

- :gh:`757`, [Linux], [Windows], [BSD], :label:`breaking`:
  :meth:`Process.memory_info` now also returns the platform-specific fields
  previously provided by ``Process.memory_info_ex()``. It used to return
  :field:`rss` and :field:`vms` only, so positional unpacking
  (``rss, vms = p.memory_info()``) no longer works.
- :gh:`757`: ``Process.memory_info_ex()`` is deprecated in favor of
  :meth:`Process.memory_info`.

**Build and packaging**

- :gh:`660`, [Windows]: make.bat is smarter in finding alternative VS install
  locations.

**Internals**

- :gh:`758`: tests now live in psutil namespace.
- :gh:`762`: add :src:`scripts/procsmem.py`.

**Bug fixes**

- :gh:`751`, [Linux], :label:`critical`: fixed call to ``Py_DECREF`` on
  possible ``NULL`` object.
- :gh:`704`, [SunOS], :label:`build-fail`: psutil does not compile on Solaris
  sparc.
- :gh:`741`, [OpenBSD], :label:`build-fail`: psutil does not compile on mips64.
- :gh:`764`, [NetBSD], :label:`build-fail`: fix compilation on NetBSD-6.x.
- :gh:`685`, [Linux]: :func:`virtual_memory` provides wrong results on systems
  with a lot of physical memory.
- :gh:`734`: on Python 3 invalid UTF-8 data is not correctly handled for
  :meth:`Process.name`, :meth:`Process.cwd`, :meth:`Process.exe`,
  :meth:`Process.cmdline` and :meth:`Process.open_files` methods resulting in
  :exc:`UnicodeDecodeError` exceptions. ``'surrogateescape'`` error handler is
  now used as a workaround for replacing the corrupted data.
- :gh:`737`, [Windows]: when the bitness of psutil and the target process was
  different, :meth:`Process.cmdline` and :meth:`Process.cwd` could return a
  wrong result or incorrectly report an :exc:`AccessDenied` error.
- :gh:`754`, [Linux]: :meth:`Process.cmdline` can be wrong in case of zombie
  process.
- :gh:`759`, [Linux]: :meth:`Process.memory_maps` may return paths ending with
  ``" (deleted)"``.
- :gh:`761`, [Windows]: :func:`boot_time` wraps to 0 after 49 days.
- :gh:`766`, [Linux]: :func:`net_connections` can't handle malformed
  ``/proc/net/unix`` file.
- :gh:`767`, [Linux]: :func:`disk_io_counters` may raise :exc:`ValueError` on
  2.6 kernels and it's broken on 2.4 kernels.
- :gh:`770`, [NetBSD]: :func:`disk_io_counters` metrics didn't update.

3.4.2 — 2016-01-20
^^^^^^^^^^^^^^^^^^

**New APIs**

- :gh:`728`, [SunOS]: exposed :data:`PROCFS_PATH` constant to change the
  default location of ``/proc`` filesystem.

**Bug fixes**

- :gh:`724`, [FreeBSD]: :func:`virtual_memory` :field:`total` is incorrect.
- :gh:`730`, [FreeBSD]: :func:`virtual_memory` crashes with "OSError: [Errno
  12] Cannot allocate memory".

3.4.1 — 2016-01-15
^^^^^^^^^^^^^^^^^^

**New platforms**

- :gh:`557`, [NetBSD]: NetBSD.

**API changes**

- :gh:`718`: :func:`process_iter` is now thread safe.

**Performance**

- :gh:`708`, [Linux]: :func:`net_connections` and :meth:`Process.connections`
  on Python 2 can be up to **3x faster** in case of many connections. Also
  :meth:`Process.memory_maps` is slightly faster.

**Bug fixes**

- :gh:`715`, :label:`critical`: don't crash at import time if :func:`cpu_times`
  fails for some reason.
- :gh:`714`, [OpenBSD]: :func:`virtual_memory` :field:`cached` value was always
  set to 0.
- :gh:`717`, [Linux]: :meth:`Process.open_files` fails if deleted files are
  still visible.
- :gh:`722`, [Linux]: :func:`swap_memory` no longer crashes if :field:`sin` /
  :field:`sout` can't be determined due to missing :proc:`/proc/vmstat`.
- :gh:`724`, [FreeBSD]: :func:`virtual_memory` :field:`total` is slightly
  incorrect.

3.3.0 — 2015-11-25
^^^^^^^^^^^^^^^^^^

**New platforms**

- :gh:`615`, [OpenBSD]: OpenBSD.

**New APIs**

- :gh:`558`, [Linux]: exposed :data:`PROCFS_PATH` constant to change the
  default location of ``/proc`` filesystem.

**Bug fixes**

- :gh:`692`, [POSIX]: :meth:`Process.name` is no longer cached as it may
  change.

3.2.2 — 2015-10-04
^^^^^^^^^^^^^^^^^^

**Bug fixes**

- :gh:`610`, [SunOS], :label:`build-fail`: fix build and tests on Solaris 10.
- :gh:`678`, [Linux], :label:`build-fail`: can't install psutil due to bug in
  setup.py.
- :gh:`688`, [Windows], :label:`build-fail`: compilation fails with MSVC 2015,
  Python 3.5.
- :gh:`690`, [Windows], :label:`build-fail`: can't compile with MSVC 2015,
  which enforces the C++11 rule forbidding duplicate values in an unscoped
  enum.
- :gh:`517`, [SunOS]: :func:`net_io_counters` failed to detect network
  interfaces correctly on Solaris 10.
- :gh:`541`, [FreeBSD]: :func:`disk_io_counters` r/w times were expressed in
  seconds instead of milliseconds.
- :gh:`623`, [Linux]: process or system connections raise :exc:`ValueError` if
  IPv6 is not supported by the system.

3.2.1 — 2015-09-03
^^^^^^^^^^^^^^^^^^

**Bug fixes**

- :gh:`677`, [Linux], :label:`build-fail`: can't install psutil due to bug in
  setup.py.

3.2.0 — 2015-09-02
^^^^^^^^^^^^^^^^^^

**New APIs**

- :gh:`644`, [Windows]: added support for ``CTRL_C_EVENT`` and
  ``CTRL_BREAK_EVENT`` signals to use with :meth:`Process.send_signal`.

**API changes**

- :gh:`663`, [POSIX]: :func:`net_if_addrs` now returns point-to-point (VPNs)
  addresses.
- :gh:`655`, [Windows]: fix various unicode handling issues. On Python 2,
  string APIs now return encoded strings using
  :func:`sys.getfilesystemencoding`.

**Internals**

- :gh:`648`, [macOS]: CI test integration.

**Bug fixes**

- :gh:`670`, [Windows], :label:`critical`: segfault of :func:`net_if_addrs` in
  case of non-ASCII NIC names.
- :gh:`659`, [Linux], :label:`build-fail`: compilation error on Suse 10.
- :gh:`664`, [Linux], :label:`build-fail`: compilation error on Alpine Linux.
- :gh:`672`, [Windows], :label:`build-fail`: compilation fails if using Windows
  SDK v8.0.
- :gh:`513`, [Linux]: fixed integer overflow for :data:`RLIM_INFINITY`.
- :gh:`641`, [Windows]: fixed many compilation warnings.
- :gh:`652`, [Windows]: :func:`net_if_addrs` :exc:`UnicodeDecodeError` in case
  of non-ASCII NIC names.
- :gh:`655`, [Windows]: :func:`net_if_stats` :exc:`UnicodeDecodeError` in case
  of non-ASCII NIC names.
- :gh:`675`, [Linux]: :func:`net_connections`: :exc:`UnicodeDecodeError` may
  occur when listing UNIX sockets.

3.1.1 — 2015-07-15
^^^^^^^^^^^^^^^^^^

**Bug fixes**

- :gh:`603`, [Linux]: :meth:`Process.ionice` set value range is incorrect.
- :gh:`645`, [Linux]: :func:`cpu_times_percent` may produce negative results.
- :gh:`656`: ``from psutil import *`` does not work.

3.1.0 — 2015-07-15
^^^^^^^^^^^^^^^^^^

**API changes**

- :gh:`534`, [Linux]: :func:`disk_partitions` added support for ZFS
  filesystems.

**Documentation**

- :gh:`647`: new dev guide:
  https://github.com/giampaolo/psutil/blob/master/docs/devguide.rst.

**Internals**

- :gh:`646`, [Windows]: continuous tests integration for Windows with
  https://ci.appveyor.com/project/giampaolo/psutil.
- :gh:`651`: continuous code quality test integration with scrutinizer-ci.com.

**Bug fixes**

- :gh:`340`, [Windows], :label:`critical`: :meth:`Process.open_files` no longer
  hangs (uses a thread with timeout).
- :gh:`627`, [Windows]: :meth:`Process.name` no longer raises
  :exc:`AccessDenied` for pids owned by another user.
- :gh:`636`, [Windows]: :meth:`Process.memory_info` raises :exc:`AccessDenied`.
- :commit:`5ae30c79`, [POSIX]: raise exception if trying to send signal to PID
  0 as it will affect :func:`os.getpid` 's process group and not PID 0.
- :gh:`639`, [Linux]: :meth:`Process.cmdline` can be truncated.
- :gh:`640`, [Linux]: ``*connections`` functions may swallow errors and return
  an incomplete list of connections.
- :gh:`642`: ``repr()`` of exceptions is incorrect.
- :gh:`653`, [Windows]: add ``inet_ntop()`` function for Windows XP to support
  IPv6.
- :gh:`641`, [Windows]: replace deprecated string functions with safe
  equivalents.

3.0.1 — 2015-06-18
^^^^^^^^^^^^^^^^^^

**Bug fixes**

- :gh:`635`, [POSIX], :label:`critical`: crash on module import if :mod:`enum`
  package is installed on Python < 3.4.
- :gh:`632`, [Linux]: better error message if cannot parse process UNIX
  connections.
- :gh:`634`, [Linux]: :meth:`Process.cmdline` does not include empty string
  arguments.

3.0.0 — 2015-06-13
^^^^^^^^^^^^^^^^^^

**New APIs**

- :gh:`250`: new :func:`net_if_stats` returning NIC statistics (:field:`isup`,
  :field:`duplex`, :field:`speed`, :field:`mtu`).
- :gh:`376`: new :func:`net_if_addrs` returning all NIC addresses a-la
  ``ifconfig``.

**API changes**

- :gh:`594`, :label:`breaking`: all deprecated APIs were removed.
- :gh:`469`: on Python >= 3.4 ``IOPRIO_CLASS_*`` and ``*_PRIORITY_CLASS``
  constants returned by :meth:`Process.ionice` and :meth:`Process.nice` are
  enums instead of plain integers.
- :gh:`582`: connection constants returned by :func:`net_connections` and
  :meth:`Process.connections` were turned from int to enums on Python > 3.4.
- :gh:`589`: :meth:`Process.cpu_affinity` accepts any kind of iterable (set,
  tuple, ...), not only lists.
- :gh:`599`, [Windows]: :meth:`Process.name` can now be determined for all
  processes even when running as a limited user.

**Build and packaging**

- :gh:`587`: move native extension into the package.

**Internals**

- :gh:`581`: add ``.gitignore``.
- :gh:`602`: pre-commit GIT hook.
- :gh:`629`: enhanced support for ``pytest`` and ``nose`` test runners.
- :gh:`616`, [Windows]: add ``inet_ntop()`` function for Windows XP.

**Bug fixes**

- :gh:`512`, [BSD], :label:`critical`: fix segfault in :func:`net_connections`.
- :gh:`586`, [FreeBSD], :label:`critical`: :meth:`Process.cpu_affinity`
  segfaults on set in case an invalid CPU number is provided.
- :gh:`593`, [FreeBSD], :label:`critical`: :meth:`Process.memory_maps`
  segfaults.
- :gh:`607`, [Linux], :label:`build-fail`: can't compile on old RedHat versions
  where ``DUPLEX_UNKNOWN`` is not defined.
- :gh:`428`, [POSIX]: correct handling of zombie processes on POSIX. Introduced
  new :exc:`ZombieProcess` exception class.
- :gh:`555`, [Linux]: :func:`users` correctly handles ``":0"`` as an alias for
  ``"localhost"``.
- :gh:`579`, [Windows]: fixed :meth:`Process.open_files` for PID > 64K.
- :gh:`579`, [Windows]: fixed many compiler warnings.
- :gh:`585`, [FreeBSD]: :func:`net_connections` may raise :exc:`KeyError`.
- :gh:`606`: :meth:`Process.parent` may swallow :exc:`NoSuchProcess`
  exceptions.
- :gh:`611`, [SunOS]: :func:`net_io_counters` has the sent and received
  counters swapped.
- :gh:`614`, [Linux]: :func:`cpu_count` with ``logical=False`` returns the
  number of sockets instead of cores.
- :gh:`618`, [SunOS]: swap tests fail on Solaris when run as normal user.
- :gh:`628`, [Linux]: :meth:`Process.name` truncates string in case it contains
  spaces or parentheses.

2.2.1 — 2015-02-02
^^^^^^^^^^^^^^^^^^

**Bug fixes**

- :gh:`572`, [Linux]: fix "ValueError: ambiguous inode with multiple PIDs
  references" for :meth:`Process.connections`.

2.2.0 — 2015-01-06
^^^^^^^^^^^^^^^^^^

**New APIs**

- :gh:`569`, [FreeBSD]: add support for :meth:`Process.cpu_affinity` on
  FreeBSD.

**Dropped support**

- :gh:`521`, :label:`breaking`: Python 2.4 and 2.5.

**Internals**

- :gh:`553`: add :src:`scripts/pstree.py`.
- :gh:`568`: add :src:`scripts/pidof.py`.

**Bug fixes**

- :gh:`496`, [SunOS], :label:`critical`: can't import psutil.
- :gh:`556`, [Linux], :label:`memleak`: lots of file handles were left open.
- :gh:`569`, [FreeBSD], :label:`memleak`: fix memory leak in :func:`cpu_count`
  with ``logical=False``.
- :gh:`547`, [POSIX]: :meth:`Process.username` may raise :exc:`KeyError` if UID
  can't be resolved.
- :gh:`551`, [Windows]: get rid of the unicode hack for :func:`net_io_counters`
  NIC names.
- :gh:`561`, [Linux]: :func:`net_connections` might skip some legitimate UNIX
  sockets.
- :gh:`564`: C extension version mismatch is now detected at import time.
- :gh:`565`, [Windows]: use proper encoding for :meth:`Process.username` and
  :func:`users`.
- :gh:`567`, [Linux]: in the alternative implementation of
  :meth:`Process.cpu_affinity` ``PyList_Append`` and ``Py_BuildValue`` return
  values are not checked.
- :gh:`571`, [Linux]: :meth:`Process.open_files` might swallow
  :exc:`AccessDenied` exceptions and return an incomplete list of open files.

2.1.3 — 2014-09-26
^^^^^^^^^^^^^^^^^^

**Bug fixes**

- :gh:`536`, [Linux], :label:`build-fail`: fix "undefined symbol: CPU_ALLOC"
  compilation error.

2.1.2 — 2014-09-21
^^^^^^^^^^^^^^^^^^

**Build and packaging**

- :gh:`505`, [Windows]: distribution as wheel packages.

**Internals**

- :gh:`407`: project moved from Google Code to Github; code moved from
  Mercurial to Git.
- :gh:`492`: use ``tox`` to run tests on multiple Python versions.
- :gh:`511`: add :src:`scripts/ps.py`.

**Bug fixes**

- :gh:`340`, [Windows], :label:`critical`: :meth:`Process.open_files` no longer
  hangs.
- :gh:`501`, [Windows]: :func:`disk_io_counters` may return negative values.
- :gh:`503`, [Linux]: in rare conditions :meth:`Process.exe`,
  :meth:`Process.open_files` and :meth:`Process.connections` can raise
  ``OSError(ESRCH)`` instead of :exc:`NoSuchProcess`.
- :gh:`504`, [Linux]: can't build RPM packages via setup.py.
- :gh:`506`, [Linux]: Python 2.4 support was broken.
- :gh:`522`, [Linux]: :meth:`Process.cpu_affinity` might return ``EINVAL``.
- :gh:`529`, [Windows]: :meth:`Process.exe` may raise unhandled
  :exc:`WindowsError` exception for PIDs 0 and 4.
- :gh:`530`, [Linux]: :func:`disk_io_counters` may crash on old Linux distros
  (< 2.6.5).
- :gh:`533`, [Linux]: :meth:`Process.memory_maps` may raise :exc:`TypeError` on
  old Linux distros.

2.1.1 — 2014-04-30
^^^^^^^^^^^^^^^^^^

**Bug fixes**

- :gh:`446`, [Windows]: fix encoding error when using :func:`net_io_counters`
  on Python 3.
- :gh:`460`, [Windows]: :func:`net_io_counters` wraps after 4G.
- :gh:`497`, [Linux]: :func:`net_connections` exceptions.

2.1.0 — 2014-04-08
^^^^^^^^^^^^^^^^^^

**New APIs**

- :gh:`387`: system-wide open connections a-la ``netstat`` (add
  :func:`net_connections`).

**Bug fixes**

- :gh:`421`, [SunOS], :label:`build-fail`: psutil does not compile on SunOS
  5.10.
- :gh:`489`, [Linux]: :func:`disk_partitions` returns an empty list.

2.0.0 — 2014-03-10
^^^^^^^^^^^^^^^^^^

**New APIs**

- :gh:`427`: add :func:`cpu_count`.

**API changes**

- :gh:`447`: :func:`wait_procs` *timeout* parameter is now optional.
- :gh:`452`: make :class:`Process` instances hashable and usable with ``set()``
  s.

For the sake of consistency a lot of psutil APIs have been renamed. In most
cases accessing the old names will work but it will cause a
:exc:`DeprecationWarning`.

- ``psutil.*`` module level constants have been replaced by functions:

  +-----------------------+----------------------------------+
  | Old name              | Replacement                      |
  +=======================+==================================+
  | psutil.NUM_CPUS       | psutil.cpu_count()               |
  +-----------------------+----------------------------------+
  | psutil.BOOT_TIME      | psutil.boot_time()               |
  +-----------------------+----------------------------------+
  | psutil.TOTAL_PHYMEM   | virtual_memory.total             |
  +-----------------------+----------------------------------+

- Renamed ``psutil.*`` functions:

  +------------------------+-------------------------------+
  | Old name               | Replacement                   |
  +========================+===============================+
  | psutil.get_pid_list()  | psutil.pids()                 |
  +------------------------+-------------------------------+
  | psutil.get_users()     | psutil.users()                |
  +------------------------+-------------------------------+
  | psutil.get_boot_time() | psutil.boot_time()            |
  +------------------------+-------------------------------+

- All :class:`Process` ``get_*`` methods lost the ``get_`` prefix. E.g.
  ``get_ext_memory_info()`` was renamed to ``memory_info_ex()``. Assuming
  ``p = psutil.Process()``:

  +--------------------------+----------------------+
  | Old name                 | Replacement          |
  +==========================+======================+
  | p.get_children()         | p.children()         |
  +--------------------------+----------------------+
  | p.get_connections()      | p.connections()      |
  +--------------------------+----------------------+
  | p.get_cpu_affinity()     | p.cpu_affinity()     |
  +--------------------------+----------------------+
  | p.get_cpu_percent()      | p.cpu_percent()      |
  +--------------------------+----------------------+
  | p.get_cpu_times()        | p.cpu_times()        |
  +--------------------------+----------------------+
  | p.get_ext_memory_info()  | p.memory_info_ex()   |
  +--------------------------+----------------------+
  | p.get_io_counters()      | p.io_counters()      |
  +--------------------------+----------------------+
  | p.get_ionice()           | p.ionice()           |
  +--------------------------+----------------------+
  | p.get_memory_info()      | p.memory_info()      |
  +--------------------------+----------------------+
  | p.get_memory_maps()      | p.memory_maps()      |
  +--------------------------+----------------------+
  | p.get_memory_percent()   | p.memory_percent()   |
  +--------------------------+----------------------+
  | p.get_nice()             | p.nice()             |
  +--------------------------+----------------------+
  | p.get_num_ctx_switches() | p.num_ctx_switches() |
  +--------------------------+----------------------+
  | p.get_num_fds()          | p.num_fds()          |
  +--------------------------+----------------------+
  | p.get_num_threads()      | p.num_threads()      |
  +--------------------------+----------------------+
  | p.get_open_files()       | p.open_files()       |
  +--------------------------+----------------------+
  | p.get_rlimit()           | p.rlimit()           |
  +--------------------------+----------------------+
  | p.get_threads()          | p.threads()          |
  +--------------------------+----------------------+
  | p.getcwd()               | p.cwd()              |
  +--------------------------+----------------------+

- All :class:`Process` ``set_*`` methods lost the ``set_`` prefix. Assuming
  ``p = psutil.Process()``:

  +----------------------+---------------------------------+
  | Old name             | Replacement                     |
  +======================+=================================+
  | p.set_nice()         | p.nice(value)                   |
  +----------------------+---------------------------------+
  | p.set_ionice()       | p.ionice(ioclass, value=None)   |
  +----------------------+---------------------------------+
  | p.set_cpu_affinity() | p.cpu_affinity(cpus)            |
  +----------------------+---------------------------------+
  | p.set_rlimit()       | p.rlimit(resource, limits=None) |
  +----------------------+---------------------------------+

- Except for ``pid``, all :class:`Process` class properties have been turned
  into methods. This is the only case in which there are no aliases. Assuming
  ``p = psutil.Process()``:

  +---------------+-----------------+
  | Old name      | Replacement     |
  +===============+=================+
  | p.name        | p.name()        |
  +---------------+-----------------+
  | p.parent      | p.parent()      |
  +---------------+-----------------+
  | p.ppid        | p.ppid()        |
  +---------------+-----------------+
  | p.exe         | p.exe()         |
  +---------------+-----------------+
  | p.cmdline     | p.cmdline()     |
  +---------------+-----------------+
  | p.status      | p.status()      |
  +---------------+-----------------+
  | p.uids        | p.uids()        |
  +---------------+-----------------+
  | p.gids        | p.gids()        |
  +---------------+-----------------+
  | p.username    | p.username()    |
  +---------------+-----------------+
  | p.create_time | p.create_time() |
  +---------------+-----------------+

- :gh:`479`, :label:`breaking`: long deprecated ``psutil.error`` module is
  gone; exception classes now live in "psutil" namespace only.
- :gh:`463`: *timeout* parameter of ``cpu_percent*`` functions defaults to 0.0
  instead of 0.1, avoiding a common source of accidental slowdowns.
- :class:`Process` instances' ``retcode`` attribute returned by
  :func:`wait_procs` has been renamed to ``returncode`` for consistency with
  :class:`subprocess.Popen`.

**Performance**

- :gh:`477`: :meth:`Process.cpu_percent` is about **30% faster**.
- :gh:`478`, [Linux]: almost all APIs are about **30% faster** on Python 3.X.

**Build and packaging**

- :gh:`424`, [Windows]: installer for Python 3.X 64 bit.

**Documentation**

- :gh:`468`: move documentation to readthedocs.com.

**Internals**

- :gh:`453`: tests on Python < 2.7 require ``unittest2`` module.
- :gh:`459`: add a Makefile for running tests and other repetitive tasks (also
  on Windows).

**Bug fixes**

- :gh:`340`, [Windows], :label:`critical`: :meth:`Process.open_files` no longer
  hangs.
- :gh:`448`, [Windows], :label:`memleak`: :meth:`Process.children` and
  :meth:`Process.ppid` memory leak.
- :gh:`193`: :class:`Popen` constructor can throw an exception if the spawned
  process terminates quickly.
- :gh:`443`, [Linux]: fix a potential overflow issue for
  :meth:`Process.cpu_affinity` (set) on systems with more than 64 CPUs.
- :gh:`457`, [POSIX]: :func:`pid_exists` always returns ``True`` for PID 0.
- :gh:`461`: named tuples are not pickle-able.
- :gh:`466`, [Linux]: :meth:`Process.exe` improper null bytes handling.
- :gh:`470`: :func:`wait_procs` might not wait.
- :gh:`471`, [Windows]: :meth:`Process.exe` improper unicode handling.
- :gh:`473`: :class:`Popen` ``wait()`` method does not set ``returncode``
  attribute.
- :gh:`474`, [Windows]: :meth:`Process.cpu_percent` is no longer capped at
  100%.
- :gh:`476`, [Linux]: encoding error for :meth:`Process.name` and
  :meth:`Process.cmdline`.

1.2.1 — 2013-11-25
^^^^^^^^^^^^^^^^^^

**Bug fixes**

- :gh:`348`, [Windows], :label:`critical`: fixed "ImportError: DLL load failed"
  occurring on module import on Windows XP.
- :gh:`425`, [SunOS], :label:`critical`: crash on import due to failure at
  determining ``BOOT_TIME``.
- :gh:`443`, [Linux]: :meth:`Process.cpu_affinity` can't set affinity on
  systems with more than 64 cores.

1.2.0 — 2013-11-20
^^^^^^^^^^^^^^^^^^

**New APIs**

- :gh:`440`: new :func:`wait_procs` utility function which waits for multiple
  processes to terminate.

**API changes**

- :gh:`439`: assume :func:`os.getpid` if no argument is passed to
  :class:`Process` class constructor.

**Bug fixes**

- :gh:`348`, [Windows], :label:`critical`: fix "ImportError: DLL load failed"
  occurring on module import on Windows XP / Vista.

1.1.3 — 2013-11-07
^^^^^^^^^^^^^^^^^^

**Bug fixes**

- :gh:`442`, [Linux], :label:`build-fail`: psutil won't compile on certain
  versions of Linux because of missing :manpage:`prlimit(2)` syscall.

1.1.2 — 2013-10-22
^^^^^^^^^^^^^^^^^^

**Bug fixes**

- :gh:`442`, [Linux], :label:`build-fail`: psutil won't compile on Debian 6.0
  because of missing :manpage:`prlimit(2)` syscall.

1.1.1 — 2013-10-08
^^^^^^^^^^^^^^^^^^

**Bug fixes**

- :gh:`442`, [Linux], :label:`build-fail`: psutil won't compile on kernels <
  2.6.36 due to missing :manpage:`prlimit(2)` syscall.

1.1.0 — 2013-09-28
^^^^^^^^^^^^^^^^^^

**New APIs**

- :gh:`412`, [Linux]: add :meth:`Process.rlimit`.

**API changes**

- :gh:`408`: turn ``STATUS_*`` and ``CONN_*`` constants into plain Python
  strings.

**Performance**

- :gh:`415`, [Windows]: :meth:`Process.children` is an order of magnitude
  faster.
- :gh:`426`, [Windows]: :meth:`Process.name` is an order of magnitude faster.
- :gh:`431`, [POSIX]: :meth:`Process.name` is slightly faster because it
  unnecessarily retrieved also :meth:`Process.cmdline`.

**Build and packaging**

- :gh:`410`: host tar.gz and Windows binary files are on PyPI.

**Bug fixes**

- :gh:`413`, [Windows], :label:`memleak`: :meth:`Process.memory_info` leaks
  memory.
- :gh:`392`, [Windows]: :func:`cpu_times_percent` returns negative percentages.
- :gh:`408`: ``STATUS_*`` and ``CONN_*`` constants don't properly serialize on
  JSON.
- :gh:`411`, [Windows]: :src:`scripts/disk_usage.py` may pop-up a GUI error.
- :gh:`414`, [Windows]: :meth:`Process.exe` on Windows XP may raise
  ``ERROR_INVALID_PARAMETER``.
- :gh:`416`: :func:`disk_usage` doesn't work well with unicode path names.
- :gh:`430`, [Linux]: :meth:`Process.io_counters` reports wrong number of r/w
  syscalls.
- :gh:`435`, [Linux]: :func:`net_io_counters` might report erroneous NIC names.
- :gh:`436`, [Linux]: :func:`net_io_counters` reports a wrong ``dropin`` value.

1.0.1 — 2013-07-12
^^^^^^^^^^^^^^^^^^

**Bug fixes**

- :gh:`405`: :func:`net_io_counters` ``pernic=True`` no longer works as
  intended in 1.0.0.

1.0.0 — 2013-07-10
^^^^^^^^^^^^^^^^^^

**New platforms**

- :gh:`18`, [SunOS]: Solaris (yay!) (thanks Justin Venus).

**API changes**

- :gh:`367`: :meth:`Process.connections` :field:`status` is no longer a string
  but a constant object (``psutil.CONN_*``).
- :meth:`Process.connections` :field:`local_address` and
  :field:`remote_address` fields renamed to :field:`laddr` and :field:`raddr`.
- psutil.network_io_counters() renamed to :func:`net_io_counters`.

**Internals**

- :gh:`380`: test suite exits with non-zero on failure.
- :gh:`391`: introduce unittest2 facilities and provide workarounds if
  unittest2 is not installed (Python < 2.7).

**Bug fixes**

- :gh:`404`, [Linux], :label:`build-fail`: ``sched_*affinity()`` are implicitly
  declared.
- :gh:`374`, [Windows]: negative memory usage reported if process uses a lot of
  memory.
- :gh:`379`, [Linux]: :meth:`Process.memory_maps` may raise :exc:`ValueError`.
- :gh:`394`, [macOS]: :term:`mapped memory` regions of
  :meth:`Process.memory_maps` report incorrect file name.

0.7.1 — 2013-05-03
^^^^^^^^^^^^^^^^^^

**Bug fixes**

- :gh:`325`, [BSD]: :func:`virtual_memory` can raise :exc:`SystemError`.
- :gh:`370`, [BSD]: :meth:`Process.connections` requires root.
- :gh:`372`, [BSD]: different process methods raise :exc:`NoSuchProcess`
  instead of :exc:`AccessDenied`.

0.7.0 — 2013-04-12
^^^^^^^^^^^^^^^^^^

**New APIs**

- :gh:`328`, [Windows]: :meth:`Process.ionice` support.
- :gh:`359`: add :func:`boot_time` as a substitute of ``psutil.BOOT_TIME``
  since the latter cannot reflect system clock updates.
- :gh:`361`, [Linux]: :func:`cpu_times` now includes new :field:`steal`,
  :field:`guest` and :field:`guest_nice` fields available on recent Linux
  kernels. Also, :func:`cpu_percent` is more accurate.
- :gh:`362`: add :func:`cpu_times_percent` (per-CPU-time utilization as a
  percentage).

**API changes**

- :gh:`246`: psutil.error module is deprecated and scheduled for removal.

**Internals**

- :gh:`233`: code migrated to Mercurial (yay!)

**Bug fixes**

- :gh:`313`, [Linux], :label:`critical`: :func:`virtual_memory` and
  :func:`swap_memory` can crash on certain exotic Linux flavors having an
  incomplete ``/proc`` interface. If that's the case we now set the
  unretrievable stats to ``0`` and raise :exc:`RuntimeWarning` instead.
- :gh:`341`, [Linux], :label:`critical`: psutil might crash on import due to
  error in retrieving system terminals map.
- :gh:`333`, [macOS], :label:`memleak`: leak of Mach ports.
- :gh:`339`, [FreeBSD], :label:`memleak`: ``get_pid_list()`` can allocate all
  the memory on system.
- :gh:`234`, [Windows]: :func:`disk_io_counters` fails to list certain disks.
- :gh:`264`, [Windows]: use of :func:`disk_partitions` may cause a message box
  to appear.
- :gh:`315`, [macOS]: fix some compilation warnings.
- :gh:`317`, [Windows]: cannot set process :term:`CPU affinity` above 31 cores.
- :gh:`319`, [Linux]: :meth:`Process.memory_maps` raises :exc:`KeyError`
  'Anonymous' on Debian squeeze.
- :gh:`321`, [POSIX]: :meth:`Process.ppid` property is no longer cached as the
  kernel may set the PPID to 1 in case of a :term:`zombie process`.
- :gh:`323`, [macOS]: :func:`disk_io_counters` ``read_time`` and ``write_time``
  parameters were reporting microseconds not milliseconds.
- :gh:`331`: :meth:`Process.cmdline` is no longer cached after first access as
  it may change.
- :gh:`337`, [Linux]: :class:`Process` methods not working because of a poor
  ``/proc`` implementation will raise :exc:`NotImplementedError` rather than
  :exc:`RuntimeError` and :meth:`Process.as_dict` will not blow up.
- :gh:`338`, [Linux]: :func:`disk_io_counters` fails to find some disks.
- :gh:`344`, [FreeBSD]: :func:`swap_memory` might return incorrect results due
  to ``kvm_open(3)`` not being called.
- :gh:`351`, [Windows]: if psutil is compiled with MinGW32 (provided installers
  for py2.4 and py2.5 are) :func:`disk_io_counters` will fail.
- :gh:`353`, [macOS]: :func:`users` returns an empty list on macOS 10.8.
- :gh:`356`: :meth:`Process.parent` now checks whether parent PID has been
  reused in which case returns ``None``.
- :gh:`365`: :meth:`Process.nice` (set) should check PID has not been reused by
  another process.
- :gh:`366`, [FreeBSD]: :meth:`Process.memory_maps`, :meth:`Process.num_fds`,
  :meth:`Process.open_files` and :meth:`Process.cwd` methods raise
  :exc:`RuntimeError` instead of :exc:`AccessDenied`.

0.6.1 — 2012-08-16
^^^^^^^^^^^^^^^^^^

**API changes**

- :gh:`316`: :meth:`Process.cmdline` property now makes a better job at
  guessing the process executable from the cmdline.
- :meth:`Process.exe` can now return an empty string instead of raising
  :exc:`AccessDenied`.

**Bug fixes**

- :gh:`316`: :meth:`Process.exe` was resolved in case it was a symlink.
- :gh:`318`: Python 2.4 compatibility was broken.

0.6.0 — 2012-08-13
^^^^^^^^^^^^^^^^^^

**New APIs**

- :gh:`216`, [POSIX]: add :meth:`Process.connections` UNIX sockets support.
- :gh:`222`, [macOS]: add support for :meth:`Process.cwd`.
- :gh:`261`: add ``Process.memory_info_ex()``.
- :gh:`302`: add :meth:`Process.num_ctx_switches`.
- :gh:`311`: add :func:`virtual_memory` and :func:`swap_memory`. Old
  memory-related functions are deprecated. New example scripts:
  :src:`scripts/free.py` and :src:`scripts/meminfo.py`.
- :gh:`312`: :func:`net_io_counters` adds 4 new fields: :field:`errin`,
  :field:`errout`, :field:`dropin` and :field:`dropout`.

**API changes**

- :gh:`295`, [macOS]: :meth:`Process.exe` path is now determined by asking the
  OS instead of being guessed from :meth:`Process.cmdline`.
- :gh:`297`, [macOS]: :meth:`Process.name`, :meth:`Process.memory_info`,
  :meth:`Process.memory_percent`, :meth:`Process.cpu_times`,
  :meth:`Process.cpu_percent`, :meth:`Process.num_threads` no longer raise
  :exc:`AccessDenied` for other users' processes and are **2.5x faster**.
- :gh:`301`: :func:`process_iter` now yields processes sorted by their PIDs.
- :gh:`304`, [Windows]: :meth:`Process.create_time`, :meth:`Process.cpu_times`,
  :meth:`Process.cpu_percent`, :meth:`Process.memory_info`,
  :meth:`Process.memory_percent`, :meth:`Process.num_handles`,
  :meth:`Process.io_counters` no longer raise :exc:`AccessDenied` for other
  users' processes.
- ``psutil.phymem_usage()`` is deprecated (use :func:`virtual_memory`).
- ``psutil.virtmem_usage()`` is deprecated (use :func:`swap_memory`).
- [Linux]: ``psutil.phymem_buffers()`` is deprecated (use
  :func:`virtual_memory`).
- [Linux]: ``psutil.cached_phymem()`` is deprecated (use
  :func:`virtual_memory`).

**Performance**

- :gh:`220`, [FreeBSD]: :func:`net_connections` has been rewritten in C and no
  longer requires ``lsof``.

**Internals**

- :gh:`300`: add :src:`scripts/pmap.py`.
- :commit:`6e45ac1a`: add :src:`scripts/netstat.py`.

**Bug fixes**

- :gh:`303`, [Windows], :label:`critical`: potential heap corruption in
  :meth:`Process.num_threads` and :meth:`Process.status` methods.
- :gh:`306`, :label:`critical`: at C level, errors are not checked when
  invoking ``Py*`` functions which create or manipulate Python objects leading
  to potential memory related errors and/or segmentation faults.
- :gh:`305`, [FreeBSD], :label:`build-fail`: can't compile on FreeBSD 9 due to
  removal of ``utmp.h``.
- :gh:`298`, [macOS], [BSD], :label:`memleak`: memory leak in
  :meth:`Process.num_fds`.
- :gh:`299`, :label:`memleak`: potential memory leak every time
  ``PyList_New(0)`` is used.
- :gh:`307`, [FreeBSD]: values returned by :func:`net_io_counters` are wrong.
- :gh:`308`, [BSD], [Windows]: ``psutil.virtmem_usage()`` wasn't actually
  returning information about :term:`swap memory` usage as it was supposed to
  do. It does now.
- :gh:`310`: :meth:`Process.open_files` might not return files which can not be
  accessed due to limited permissions. :exc:`AccessDenied` is now raised
  instead.

0.5.1 — 2012-06-29
^^^^^^^^^^^^^^^^^^

**API changes**

- :gh:`293`, [Windows]: :meth:`Process.exe` path is now determined by asking
  the OS instead of being guessed from :meth:`Process.cmdline`.

**Bug fixes**

- :gh:`292`, [Linux]: race condition in process :meth:`Process.open_files`,
  :meth:`Process.connections`, :meth:`Process.threads`.
- :gh:`294`, [Windows]: :meth:`Process.cpu_affinity` is only able to set CPU
  #0.

0.5.0 — 2012-06-27
^^^^^^^^^^^^^^^^^^

**New APIs**

- :gh:`195`, [Windows]: add :meth:`Process.num_handles`.
- :gh:`209`: :func:`disk_partitions` now provides also mount options.
- :gh:`229`: add :func:`users`.
- :gh:`238`, [Linux], [Windows]: add :meth:`Process.cpu_affinity`.
- :gh:`242`: add ``recursive=True`` to :meth:`Process.children`: return all
  process descendants.
- :gh:`260`: add :meth:`Process.memory_maps`.
- :gh:`278`: add :meth:`Process.as_dict`.
- :gh:`284`, [POSIX]: add :meth:`Process.num_fds`.

**API changes**

- :gh:`273`: ``psutil.get_process_list()`` is deprecated.
- :gh:`281`: :meth:`Process.ppid`, :meth:`Process.name`, :meth:`Process.exe`,
  :meth:`Process.cmdline` and :meth:`Process.create_time` are now cached after
  first access, so :exc:`NoSuchProcess` is no longer raised if the process is
  gone in the meantime.
- :gh:`282`: ``psutil.STATUS_*`` constants can now be compared by using their
  string representation.
- :gh:`290`: :meth:`Process.nice` property is deprecated in favor of new
  ``get_nice()`` and ``set_nice()`` methods.

**Dropped support**

- :gh:`257`, [Windows], :label:`breaking`: Windows 2000.

**Performance**

- :gh:`245`, [POSIX]: :meth:`Process.wait` incrementally consumes less CPU
  cycles.
- :gh:`258`, [Linux]: :meth:`Process.memory_info` is now **0.5x faster**.
- :gh:`262`, [Windows]: :func:`disk_partitions` was slow due to inspecting the
  floppy disk drive also when parameter is ``all=False``.
- :gh:`283`: speedup :meth:`Process.is_running` by caching its return value in
  case the process is terminated.
- :gh:`287`: :func:`process_iter` now caches :class:`Process` instances between
  calls.

**Build and packaging**

- :gh:`274`: psutil no longer requires ``2to3`` at installation time in order
  to work with Python 3.

**Bug fixes**

- :gh:`240`, [macOS], :label:`critical`: incorrect use of ``free()`` for
  :meth:`Process.connections`.
- :gh:`193`: :class:`Popen` constructor can throw an exception if the spawned
  process terminates quickly.
- :gh:`244`, [POSIX]: :meth:`Process.wait` can hog CPU resources if called
  against a process which is not our children.
- :gh:`248`, [Linux]: :func:`net_io_counters` might return erroneous NIC names.
- :gh:`252`, [Windows]: :meth:`Process.cwd` erroneously raises
  :exc:`NoSuchProcess` for processes owned by another user. It now raises
  :exc:`AccessDenied` instead.
- :gh:`266`, [Windows]: ``psutil.get_pid_list()`` only shows 1024 processes.
- :gh:`267`, [macOS]: :meth:`Process.connections` returns wrong remote address.
- :gh:`272`, [Linux]: :meth:`Process.open_files` potential race condition can
  lead to unexpected :exc:`NoSuchProcess` exception. Also, we can get incorrect
  reports of not absolutized path names.
- :gh:`275`, [Linux]: :meth:`Process.io_counters` erroneously raises
  :exc:`NoSuchProcess` on old Linux versions. Where not available it now raises
  :exc:`NotImplementedError`.
- :gh:`286`: :meth:`Process.is_running` doesn't actually check whether PID has
  been reused.
- :gh:`314`: :meth:`Process.children` can sometimes return non-children.

0.4.1 — 2011-12-14
^^^^^^^^^^^^^^^^^^

**Bug fixes**

- :gh:`230`, [Windows], [macOS], :label:`memleak`: fix memory leak in
  :meth:`Process.connections`.
- :gh:`236`, [Windows], :label:`memleak`: fix memory/handle leak in
  :meth:`Process.memory_info`, :meth:`Process.suspend` and
  :meth:`Process.resume` methods.
- :gh:`228`: some example scripts were not working with Python 3.
- :gh:`232`, [Linux]: ``psutil.phymem_usage()`` can report erroneous values
  which are different than ``free`` command.

0.4.0 — 2011-10-29
^^^^^^^^^^^^^^^^^^

**New APIs**

- :gh:`150`: add :func:`net_io_counters`.
- :gh:`154`, [FreeBSD]: add support for :meth:`Process.cwd`.
- :gh:`206`: add :func:`disk_io_counters`.
- :gh:`217`: :meth:`Process.connections` now has a *kind* argument to filter
  for connections with different criteria.

**API changes**

- :gh:`198`: :meth:`Process.wait` with ``timeout=0`` can now be used to make
  the function return immediately.

**Performance**

- :gh:`221`, [FreeBSD]: :meth:`Process.open_files` has been rewritten in C and
  no longer relies on ``lsof``.

**Build and packaging**

- :gh:`157`, [Windows]: provide installer for Python 3.2 64-bit.

**Internals**

- :gh:`213`: add :src:`scripts/iotop.py`.
- :gh:`223`: add :src:`scripts/top.py`.
- :gh:`227`: add :src:`scripts/nettop.py`.

**Bug fixes**

- :gh:`188`, [Linux], :label:`critical`: psutil import error on Linux ARM
  architectures.
- :gh:`200`, [Linux], :label:`critical`: ``psutil.NUM_CPUS`` not working on
  armel and sparc architectures and causing crash on module import.
- :gh:`218`, [Linux], :label:`critical`: crash at import time on Debian 64-bit
  because of a missing line in :proc:`/proc/meminfo`.
- :gh:`226`, [FreeBSD], :label:`critical`: crash at import time on FreeBSD 7
  and minor.
- :gh:`135`, [macOS]: psutil cannot create :class:`Process` object.
- :gh:`144`, [Linux]: no longer support 0 special PID.
- :gh:`194`, [POSIX]: :meth:`Process.cpu_percent` now reports a percentage over
  100 on multi core processors.
- :gh:`197`, [Linux]: :meth:`Process.connections` is broken on platforms not
  supporting IPv6.
- :gh:`201`, [Linux]: :meth:`Process.connections` is broken on big-endian
  architectures.
- :gh:`211`: :class:`Process` instance can unexpectedly raise
  :exc:`NoSuchProcess` if tested for equality with another object.

0.3.0 — 2011-07-08
^^^^^^^^^^^^^^^^^^

**New APIs**

- :gh:`125`: add :func:`cpu_times` and :func:`cpu_percent` per-cpu support.
- :gh:`163`: add :meth:`Process.terminal`.
- :gh:`171`: add ``get_phymem()`` and ``get_virtmem()``. Old ``total_*``,
  ``avail_*`` and ``used_*`` memory functions are deprecated.
- :gh:`172`: add :func:`disk_usage`.
- :gh:`174`: add :func:`disk_partitions`.

**Build and packaging**

- :gh:`179`: setuptools is now used in setup.py.

**Bug fixes**

- :gh:`159`, [Windows], :label:`memleak`: ``SetSeDebug()`` does not close
  handles or unset impersonation on return.
- :gh:`166`, :label:`memleak`: :meth:`Process.memory_info` leaks handles
  hogging system resources.
- :gh:`178`, [macOS], :label:`memleak`: :meth:`Process.threads` leaks memory.
- :gh:`164`, [Windows]: :meth:`Process.wait` raises a ``TimeoutException`` when
  a process returns ``-1``.
- :gh:`165`: :meth:`Process.status` raises an unhandled exception.
- :gh:`168`: :func:`cpu_percent` returns erroneous results when used in
  non-blocking mode.
- :gh:`180`, [Windows]: :meth:`Process.num_threads` and :meth:`Process.threads`
  methods can raise :exc:`NoSuchProcess` exception while process still exists.

0.2.1 — 2011-03-20
^^^^^^^^^^^^^^^^^^

**New APIs**

- :gh:`64`: add :meth:`Process.io_counters`.
- :gh:`116`: add :meth:`Process.wait`.
- :gh:`134`: add :meth:`Process.threads`.
- :gh:`137`: add :meth:`Process.uids` and :meth:`Process.gids`.
- :gh:`140`: add :func:`boot_time`.
- :gh:`142`: add :meth:`Process.nice`.
- :gh:`143`: add :meth:`Process.status`.
- :gh:`147`, [Linux]: add :meth:`Process.ionice`.
- :gh:`148`: add :class:`Popen` class combining :class:`subprocess.Popen` and
  :class:`Process` in a single interface.

**API changes**

- :gh:`136`, [FreeBSD]: :meth:`Process.exe` path is now determined by asking
  the kernel instead of guessing it from cmdline[0].
- :class:`Process` ``uid`` and ``gid`` properties are deprecated in favor of
  ``uids`` and ``gids`` properties.

**Performance**

- :gh:`152`, [macOS]: :meth:`Process.open_files` rewritten in C (no longer
  relies on ``lsof``, **3x faster**).
- :gh:`153`, [macOS]: :meth:`Process.connections` rewritten in C (no longer
  relies on ``lsof``, **3x faster**).

**Bug fixes**

- :gh:`83`, [macOS]: :meth:`Process.cmdline` is empty on macOS 64-bit.
- :gh:`130`, [Linux]: a race condition can cause :exc:`IOError` exception be
  raised if process disappears between ``open()`` and the subsequent ``read()``
  call.
- :gh:`145`, [Windows]: :exc:`WindowsError` was raised instead of
  :exc:`AccessDenied` when using :meth:`Process.resume` or
  :meth:`Process.suspend`.
- :gh:`146`, [Linux]: :meth:`Process.exe` property can raise :exc:`TypeError`
  if path contains NULL bytes.
- :gh:`151`, [Linux]: :meth:`Process.exe` and :meth:`Process.cwd` for PID 0
  return inconsistent data.

0.2.0 — 2010-11-13
^^^^^^^^^^^^^^^^^^

**New platforms**

- :gh:`107`, [Windows]: Windows 64 bit.
- :gh:`117`, [Windows]: Windows 2000.

**New APIs**

- :gh:`79`: add :meth:`Process.open_files`.
- :gh:`88`: total system physical cached memory, and memory :term:`buffers`
  used by the kernel.
- :gh:`91`: add :meth:`Process.send_signal` and :meth:`Process.terminate`
  methods.
- :gh:`95`: :exc:`NoSuchProcess` and :exc:`AccessDenied` exception classes now
  provide ``pid``, ``name`` and ``msg`` attributes.
- :gh:`97`: add :meth:`Process.children`.
- :gh:`103`: add :meth:`Process.connections`.
- :gh:`111`: add :meth:`Process.exe`.
- :gh:`123`: :func:`cpu_percent` and :meth:`Process.cpu_percent` accept a new
  *interval* parameter.
- :gh:`129`: add :meth:`Process.threads`.

**API changes**

- :gh:`98`: :meth:`Process.cpu_times` and :meth:`Process.memory_info` now
  return a named tuple instead of a tuple.
- :gh:`113`: exception messages now include :meth:`Process.name` and
  :attr:`Process.pid`.
- ``psutil.Process.path`` property is deprecated and works as an alias for
  ``psutil.Process.exe`` property.
- :meth:`Process.kill`: *signal* argument was removed - to send a signal to the
  process use :meth:`Process.send_signal` method instead.
- :func:`cpu_times` returns a named tuple instead of a tuple.
- :meth:`Process.cpu_percent` and :func:`cpu_percent` no longer return
  immediately by default (see :gh:`123`).

**Performance**

- :gh:`114`, [Windows]: :meth:`Process.username` rewritten in C (no longer uses
  WMI, much faster, pywin32 no longer required).

**Bug fixes**

- :gh:`81`, [Windows], :label:`build-fail`: psutil fails to compile with Visual
  Studio.
- :gh:`86`, [FreeBSD], :label:`build-fail`: psutil didn't compile against
  FreeBSD 6.x.
- :gh:`102`, [Windows], :label:`memleak`: orphaned process handles obtained by
  using ``OpenProcess`` in C were left behind every time :class:`Process` class
  was instantiated.
- :gh:`80`: fixed warnings when installing psutil with easy_install.
- :gh:`94`: :meth:`Process.suspend` raises :exc:`OSError` instead of
  :exc:`AccessDenied`.
- :gh:`111`, [POSIX]: ``path`` and ``name`` :class:`Process` properties report
  truncated or erroneous values on POSIX.
- :gh:`120`, [macOS]: :func:`cpu_percent` always returning 100%.
- :gh:`112`: ``uid`` and ``gid`` properties don't change if process changes
  effective user/group id at some point.
- :gh:`126`: :meth:`Process.ppid`, :meth:`Process.uids`, :meth:`Process.gids`,
  :meth:`Process.name`, :meth:`Process.exe`, :meth:`Process.cmdline` and
  :meth:`Process.create_time` properties are no longer cached and correctly
  raise :exc:`NoSuchProcess` exception if the process disappears.

0.1.3 — 2010-03-02
^^^^^^^^^^^^^^^^^^

**New platforms**

- :gh:`61`, [FreeBSD]: FreeBSD 64 bit.
- :gh:`75`: Python 3.

**New APIs**

- :gh:`14`: :meth:`Process.username`.
- :gh:`51`, [Linux], [Windows]: add :meth:`Process.cwd`.
- :gh:`71`: add :meth:`Process.suspend` and :meth:`Process.resume`.

**Performance**

- :gh:`59`: :meth:`Process.is_running` is now **10 times faster**.

**Bug fixes**

- :gh:`49`, [FreeBSD], :label:`memleak`: possible memory leak due to missing
  ``free()`` on error condition in ``getcmdpath()``.
- :gh:`62`, [Windows], :label:`memleak`: :meth:`Process.cwd` leaked a string
  object on every call.
- :gh:`36`: :meth:`Process.cpu_times` and :meth:`Process.memory_info` functions
  succeeded also for dead processes while a :exc:`NoSuchProcess` exception is
  supposed to be raised.
- :gh:`48`, [FreeBSD]: incorrect size for MIB array defined in ``getcmdargs``.
- :gh:`50`, [macOS]: fixed ``getcmdargs()`` memory fragmentation.
- :gh:`55`, [Windows]: ``test_pid_4`` was failing on Windows Vista.
- :gh:`57`: some unit tests were failing on systems where no swap memory is
  available.
- :gh:`58`: :meth:`Process.is_running` is now called before
  :meth:`Process.kill` to make sure we are going to kill the correct process.
- :gh:`73`, [macOS]: virtual memory size reported on includes shared library
  size.
- :gh:`77`: :exc:`NoSuchProcess` wasn't raised on :meth:`Process.create_time`
  if :meth:`Process.kill` was used first.

0.1.2 — 2009-05-06
^^^^^^^^^^^^^^^^^^

**New APIs**

- :gh:`32`: add :meth:`Process.cpu_times`.
- :gh:`33`: add :meth:`Process.create_time`.
- :gh:`34`: add :meth:`Process.cpu_percent`.
- :gh:`38`: add :meth:`Process.memory_info`.
- :gh:`41`: add :meth:`Process.memory_percent`.
- :gh:`39`: add :func:`boot_time`.
- :gh:`43`: total system virtual memory.
- :gh:`46`: total system physical memory.
- :gh:`44`: total system used/free virtual and physical memory.

**Bug fixes**

- :gh:`36`, [Windows]: :exc:`NoSuchProcess` not raised when accessing timing
  methods.
- :gh:`40`, [FreeBSD], [macOS]: fix ``test_get_cpu_times`` failures.
- :gh:`42`, [Windows]: :meth:`Process.memory_percent` raises
  :exc:`AccessDenied`.

0.1.1 — 2009-03-06
^^^^^^^^^^^^^^^^^^

**New platforms**

- :gh:`4`, [FreeBSD]: support for all functions of psutil.

**New APIs**

- :gh:`9`, [macOS], [Windows]: add ``Process.uid`` and ``Process.gid``,
  returning process UID and GID.
- :gh:`11`: per-process parent object: :meth:`Process.parent` property returns
  a :class:`Process` object representing the parent process, and
  :meth:`Process.ppid` returns the parent PID.
- :gh:`21`, [Windows]: :exc:`AccessDenied` exception created for raising access
  denied errors from :exc:`OSError` or :exc:`WindowsError` on individual
  platforms.
- :gh:`26`: :func:`process_iter` function to iterate over processes as
  :class:`Process` objects with a generator.

**API changes**

- :gh:`12`, :gh:`15`: :exc:`NoSuchProcess` exception now raised when creating
  an object for a nonexistent process, or when retrieving information about a
  process that has gone away.
- :class:`Process` objects can now also be compared with == operator for
  equality (PID, name, command line are compared).

**Bug fixes**

- :gh:`16`, [Windows]: special case for "System Idle Process" (PID 0) which
  otherwise would return an "invalid parameter" exception.
- :gh:`17`: ``get_process_list()`` ignores :exc:`NoSuchProcess` and
  :exc:`AccessDenied` exceptions during building of the list.
- :gh:`22`, [Windows]: :meth:`Process.kill` for PID 0 was failing with an unset
  exception.
- :gh:`23`, [Linux], [macOS]: create special case for :func:`pid_exists` with
  PID 0.
- :gh:`24`, [Windows]: :meth:`Process.kill` for PID 0 now raises
  :exc:`AccessDenied` exception instead of :exc:`WindowsError`.
- :gh:`30`: psutil.get_pid_list() was returning two 0 PIDs.

0.1.0 — 2009-01-27
^^^^^^^^^^^^^^^^^^

Initial release. Supports Linux, Windows, and macOS via per-platform backends
(``_pslinux``, ``_psmswindows``, ``_psosx``) with C extensions for Windows and
macOS.

**New APIs**

- :class:`Process` class exposing ``pid``, ``name``, ``path``, and ``cmdline``,
  with a ``kill()`` method.
- ``get_process_list()`` returning all running processes.
- ``ProcessInfo`` value object passed between the public API and the platform
  backends.
