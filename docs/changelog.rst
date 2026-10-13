..
   Sections a release can use, in this order. In brackets is the GitHub
   label each maps to.

   - New APIs [new-api]: a new function, argument or field, or an existing
     one now working where it didn't.
   - New platforms [new-platform]: an OS, architecture or interpreter.
   - API changes [api-change]: an API changed, was deprecated or removed.
   - Performance [performance]: something got faster.
   - Build and packaging [packaging]: wheels, sdist, what gets installed.
   - Documentation [doc]: docs/ only.
   - Internals [internals, ci, tests, scripts]: psutil's own machinery,
     debug output included. Nothing user-facing.
   - Dropped support [dropped-support]: a platform, OS or Python version.
   - Bug fixes [bug]: crashes, wrong results, leaks, build failures.

   Format: ``- :gh:`N`, [Platform], :label:`name`: text.`` Labels are
   ``breaking``, ``critical``, ``build-fail`` and ``memleak``, from the
   compatibility, critical, build-fail and memleak labels on the tracker.
   Platform tags come from the platform labels.

   8.0.0 splits Bug fixes per platform, and has its own Other API changes
   and Type hints and enums sections.

Changelog
=========

8.0.0 (IN DEVELOPMENT)
^^^^^^^^^^^^^^^^^^^^^^

.. note::
   psutil 8.0 introduces breaking API changes. See the
   :ref:`migration guide <migration-8.0>` if upgrading from 7.x.

**New APIs**

- :gh:`2798`, :label:`breaking`: new :attr:`Process.attrs` class attribute, a
  :class:`frozenset` of the attribute names accepted by :meth:`Process.as_dict`
  and :func:`process_iter`. Passing ``attrs=[]`` to :func:`process_iter` to
  mean "retrieve all attributes" is deprecated. See
  :ref:`migration guide <migration-8.0-attrs>`.
- :gh:`2776`, [Windows], :label:`breaking`: :func:`virtual_memory` now includes
  :field:`cached` and :field:`wired` fields.
- :gh:`1541`: New :meth:`Process.page_faults` method, returning a
  ``(minor, major)`` named tuple.
- :gh:`2780`, [Windows]: :func:`disk_usage` now can accept a file path (not
  only a directory path).
- :gh:`2816`, [OpenBSD]: :func:`swap_memory` :field:`sin` and :field:`sout` are
  no longer set to ``0``.
- :gh:`3023`, [FreeBSD], [OpenBSD]: :func:`net_io_counters` :field:`dropout` is
  no longer always ``0``.
- :gh:`2977`: new :func:`bytes2human` utility function, converting a number of
  bytes to a human-readable string (e.g. ``9.8K``).
- :gh:`1109`, [Linux]: :meth:`Process.memory_extras` returns a new
  :field:`locked` field: locked virtual memory (:manpage:`mlock(2)`).
- :gh:`1452`, :gh:`2993`, [Linux, macOS, Windows]:
  :meth:`Process.memory_footprint` returns a new :field:`shared` field:
  resident memory shared with other processes.

Reorganization of process memory APIs (:gh:`2731`, :gh:`2736`, :gh:`2733`,
:gh:`2988`).

- New :meth:`Process.memory_extras` method, returning extra platform-specific
  memory metrics on Linux, macOS and Windows. See
  :ref:`migration guide <migration-8.0-memory-extras>`.

- New :meth:`Process.memory_footprint` method, which returns :field:`uss`,
  :field:`pss` and :field:`swap` metrics (what :meth:`Process.memory_full_info`
  used to return).

- :label:`breaking`: :meth:`Process.memory_full_info` is deprecated. Use the
  new :meth:`Process.memory_footprint` instead. See
  :ref:`migration guide <migration-8.0-memory-full-info>`.

- :label:`breaking`: :meth:`Process.memory_info` named tuple changed on all
  platforms: fields were added, removed and renamed. Most old names still work
  but raise :exc:`DeprecationWarning`; on macOS :field:`pfaults` and
  :field:`pageins` were removed with **no backward-compatible aliases**, use
  :meth:`Process.page_faults` instead. See
  :ref:`migration guide <migration-8.0-namedtuples>`.

**Type hints and enums**

- :gh:`2753`, :label:`breaking`: Introduce enum classes
  (:class:`ProcessStatus`, :class:`ConnectionStatus`,
  :class:`ProcessIOPriority`, :class:`ProcessPriority`, :class:`ProcessRlimit`)
  grouping related constants. The top-level constants (e.g.
  :data:`STATUS_RUNNING`) remain the primary API, and are now aliases for the
  corresponding enum members. See :ref:`migration guide <migration-8.0-enums>`.
- :gh:`1946`: Add inline type hints to all public APIs in
  ``psutil/__init__.py``. Editors and checkers that read inline annotations
  (pyright, Pylance) pick them up automatically. mypy ignores them until we
  ship a ``py.typed`` marker, so it still relies on the third-party
  ``types-psutil`` stubs. No runtime behavior is changed.
- :gh:`2751`: Convert all named tuples from :func:`collections.namedtuple` to
  :class:`typing.NamedTuple` classes with **type annotations**. This makes the
  classes self-documenting, effectively turning this module into a readable API
  reference.

**Other API changes**

- :gh:`2992`: :meth:`Process.memory_percent` result is now rounded to 2 decimal
  places. It was the only ``*_percent`` API returning an unrounded float.
- :gh:`2747`, :label:`breaking`: the field order of the named tuple returned by
  :func:`cpu_times` has been normalized on all platforms, and the first 3
  fields are now always :field:`user`, :field:`system`, :field:`idle`. See
  :ref:`migration guide <migration-8.0-namedtuples>`.
- :gh:`2772`, [Windows], :label:`breaking`: :func:`cpu_times`
  :field:`interrupt` field renamed to :field:`irq` to match the field name used
  on Linux and BSD. :field:`interrupt` still works but raises
  :exc:`DeprecationWarning`.
- :gh:`2784`, :label:`breaking`: :func:`process_iter`: when *attrs* is
  specified, the pre-fetched values are now cached on the :class:`Process`
  instance, so subsequent method calls return them without new system calls.
  The ``p.info`` dict is deprecated. See
  :ref:`migration guide <migration-8.0-process-iter>`.
- :gh:`2889`, [Windows], :label:`breaking`: 32-bit psutil can no longer inspect
  64-bit processes. This relied on the undocumented ``NtWow64*`` APIs and
  stopped being tested when 32-bit wheels were dropped in 7.1.2 (:gh:`2657`).
  :meth:`Process.cwd` now raises :exc:`AccessDenied` in that case;
  :meth:`Process.cmdline` and :meth:`Process.environ` are unaffected. The
  opposite direction (64-bit psutil inspecting 32-bit processes) still works.
- :gh:`2754`: standardize :func:`sensors_battery`'s :field:`percent` so that it
  returns a ``float`` instead of ``int`` on all systems, not only Linux.
- :gh:`2799`: :meth:`Process.as_dict` now returns a dict with keys sorted
  alphabetically when *attrs* is not specified.
- :gh:`2805`, [BSD]: remove ``procfs`` dependency on NetBSD for
  :func:`cpu_stats` and :func:`virtual_memory`; values are now retrieved via
  the ``sysctl(9)`` and ``uvm(9)`` kernel APIs instead. (patch by
  :user:`Santhosh Raju <fraggerfox>`)
- :gh:`2947`: psutil now emits a ``RuntimeWarning`` when it returns incomplete
  or approximated results due to an unexpected condition (e.g. a sanity check
  on kernel data which failed). Before, these events were only visible by
  enabling debug mode via the :envvar:`PSUTIL_DEBUG` environment variable, so
  in practice they went unnoticed.

**Performance**

- :gh:`2695`, [Windows]: :func:`net_io_counters` is **~5x faster**.
  ``GetAdaptersAddresses()`` is now invoked once instead of twice, and it skips
  collecting unicast / anycast / multicast / DNS details, which were retrieved
  but never used. :func:`net_if_stats` and :func:`net_if_addrs` also got
  faster. (patch by :user:`Arman Luthra <Arman-Luthra>`)
- :gh:`2919`, :gh:`2920`, [Windows]: :meth:`Process.threads` is around
  **25x faster**, :meth:`Process.ppid` and :meth:`Process.children` around
  3.5x. They no longer snapshot every thread / process on the system with
  ``CreateToolhelp32Snapshot``, and read
  ``NtQuerySystemInformation(SystemProcessInformation)`` in one shot instead.
  As a side effect :meth:`Process.threads` no longer silently misses the
  threads which could not be opened due to :exc:`AccessDenied`.
- :gh:`2922`, [Windows]: :meth:`Process.ppid` is around **58x faster** (**99x**
  on ARM64). Instead of fetching the whole process table to read one field, the
  parent PID is now read from
  ``NtQueryInformationProcess(ProcessBasicInformation)``.
- :gh:`2923`, [Windows]: :meth:`Process.status` is now part of the
  :meth:`Process.oneshot` group, so within that context (also used by
  :meth:`Process.as_dict`) it no longer costs an extra system-wide query.
  Reading 4 methods of that group in one :meth:`Process.oneshot` block is now
  around **3.9x faster** than reading them without it, up from 2x.
- :gh:`2932`, [Windows]: :meth:`Process.open_files` is **140x to 400x faster**
  (from 235 ms to 0.39 ms per call). It no longer enumerates every handle in
  the system with
  ``NtQuerySystemInformation(SystemExtendedHandleInformation)``, but
  per-process, via ``NtQueryInformationProcess(ProcessHandleInformation)``, and
  the ones which are not files are skipped by object type index, before being
  duplicated. Also, the internal thread used to query handle names is now
  created once per call instead of once per handle.
- :gh:`2939`: syscalls which can potentially block (disk devices, mount points,
  NIC drivers, etc) now release the GIL. Before, a slow psutil call would
  freeze all the other threads of the application for its whole duration.

**Build and packaging**

- :gh:`2976`, [Linux]: publish ppc64le and s390x wheels.
- :gh:`2788`, :label:`breaking`: git tags renamed from ``release-X.Y.Z`` to
  ``vX.Y.Z``. Old tags are kept for backward compatibility. See
  :ref:`migration guide <migration-8.0-git-tags>`.
- :gh:`2914`, [macOS], :label:`breaking`: Intel wheels now require macOS 10.15
  (Catalina) or higher, up from 10.9. Older versions account for 0.01% of macOS
  downloads, and they must now build from source. ``arm64`` wheels are
  unaffected: they already required macOS 11.
- :gh:`2915`, :label:`breaking`: stop publishing wheels for free-threaded
  CPython 3.13 (``cp313t``). Free-threading was experimental in 3.13 and is
  officially not recommended. Publish only ``cp314t`` wheels.
- :gh:`2576`: the C extension modules now use PEP 489 multi-phase
  initialization instead of single-phase, which is the preferred mechanism for
  extension modules. Runtime behavior is unchanged.
- :gh:`2765`: add a PR bot that uses Claude to summarize PR changes and update
  ``changelog.rst`` and ``credits.rst`` when commenting with /changelog.
- :gh:`2766`: remove remaining Python 2.7 compatibility shims from
  ``setup.py``, simplifying the build infrastructure.
- :gh:`2844`: removed docs/ from tarball. Tarball before: 586K. Tarball now:
  396K.
- :gh:`2883`: the platform-specific C extension modules (``_psutil_linux``,
  ``_psutil_windows``, etc.) are now built as a single private module named
  ``_psutil`` on all platforms.
- :gh:`2909`: ``setup.py`` no longer uses ``distutils``, which was removed from
  the stdlib in Python 3.12, and only relies on ``setuptools``.
- :gh:`2925`: the C sources are now compiled in parallel, making builds
  **2x to 3.6x faster**. This mostly benefits the platforms getting no wheels
  from PyPI (\*BSD, Solaris, AIX), where ``pip install psutil`` always
  compiles. Use :envvar:`PSUTIL_BUILD_JOBS` to cap the number of jobs.
- :gh:`2927`: python dependencies (``make install-pydeps-*``) are now installed
  with ``uv`` when available, saving around 10 secs for each CI run.

**Documentation**

- :gh:`2757`, :gh:`2760`: split docs from a single HTML file into multiple new
  sections: :doc:`/about <about>`, :doc:`/adoption <adoption>` (:gh:`2763`),
  :doc:`/alternatives <alternatives>` (:gh:`2775`),
  :doc:`/api-overview <api-overview>`, :doc:`/credits <credits>` (:gh:`2764`),
  :doc:`/faq <faq>` (:gh:`2769`), :doc:`/funding <funding>` (:gh:`2797`),
  :ref:`/genindex <genindex>` (:gh:`2808`), :doc:`/glossary <glossary>`
  (:gh:`2774`), :doc:`/install <install>`, :doc:`/migration <migration>`
  (:gh:`2771`), :doc:`/performance <performance>` (:gh:`2787`),
  :doc:`/platform <platform>`, :doc:`/recipes <recipes>` (:gh:`2761`),
  :doc:`/shell-equivalents <shell-equivalents>` (:gh:`2768`),
  :doc:`/stdlib-equivalents <stdlib-equivalents>` (:gh:`2781`). The old
  ``INSTALL.rst`` and ``CREDITS`` files, which lived in the root dir, moved
  there as well.

- Blog: new blog at :doc:`/blog <blog>` (:gh:`2825`), built via the
  `ablog <https://ablog.readthedocs.io/>`__ Sphinx extension, with 20 posts
  imported from https://gmpy.dev, covering psutil topics from 2014 to 2026.
  Posts are searchable, have an Atom feed, use OpenGraph for a nice preview
  when shared on social media, and have a comments section backed by
  `giscus <https://giscus.app/>`__ and GitHub Discussions (:gh:`2879`).

- Theming: renewed, modern, custom theme, with a top bar (:gh:`2819`), a
  toggable dark theme (:gh:`2803`, ``Shift+D``), Monokai code snippets, a "last
  updated" stamp in the footer and an icon marking external URLs.

- Usability: right TOC sidebar (:gh:`2828`), a COPY button on code snippets
  (:gh:`2761`), a "copy page" button copying the page's RsT source
  (:gh:`2981`), a "back to top" button, the ``psutil.`` prefix shown for all
  APIs, and search results styled as cards. Identifiers in code blocks (e.g.
  ``psutil.Process()``, ``p.cpu_percent()``) are now clickable and link to
  their API reference entry, via
  `sphinx-codeautolink <https://sphinx-codeautolink.readthedocs.io/>`__
  (:gh:`2826`). Doc clarity was improved and long sentences shortened
  (:gh:`2745`, :gh:`2801`). New keyboard shortcuts (:gh:`2820`): ``?`` shows
  the helper, ``Shift+D`` toggles dark/light mode, ``Ctrl+K`` focuses the
  search box, ``Up``/``Down`` navigate the search results and ``Enter`` opens
  the selected one.

- Go to API definition: pressing ``@`` on any page opens a menu that
  fuzzy-matches psutil's function, class and method names and jumps to their
  API definition, like in Sublime Text or VS Code (:gh:`2995`).

- Testing: ``rstcheck`` was replaced by ``sphinx-lint``, plus a custom script
  detecting dead reference links in ``.rst`` files (:gh:`2767`). Python code
  snippets are syntax-checked at build time (:gh:`2761`). New
  ``make test-docs`` with sanity checks for the built HTML docs.

- Hosting: doc is no longer hosted on Read the Docs. It's now self-hosted on
  GitHub Pages under a new domain, https://psutil.io, and URLs no longer carry
  the ``/en`` language and version prefixes, e.g. https://psutil.io/faq/
  (:gh:`2790`). It's rebuilt and deployed automatically on every push to
  ``master`` (:gh:`2739`). Past releases are also served, e.g.
  https://psutil.io/7.2/, with a version selector in the top bar (:gh:`2980`).

- Misc: doc is built as part of CI (fails on error), all ``.rst`` files are
  wrapped to 79 characters via https://github.com/giampaolo/rstwrap
  (:gh:`2823`), and ``/sitemap.xml`` was added to help search engine discovery.
  New custom 404 page (:gh:`2829`): hovering over the © copyright in the footer
  reveals an easter egg which takes you there.

**Dropped support**

- :gh:`2872`, :label:`breaking`: Dropped support for Python 3.6 and 3.7.
  Minimum version is now 3.8.
- :gh:`2893`, [Windows], :label:`breaking`: Dropped support for Windows Vista,
  7, 8, 8.1 and their server counterparts. Minimum version is now Windows 10 /
  Server 2016. See :ref:`migration guide <migration-8.0-windows>`.
- :gh:`2936`, [Windows], :label:`breaking`: dropped support for PyPy older than
  7.3.14 (December 2023).
- :gh:`2987`, [macOS], :label:`breaking`: dropped support for macOS 10.7 and
  10.8. Minimum version is now 10.9.

**Bug fixes: cross-platform**

- :gh:`2793`: :func:`process_iter` was silently dropping zombie processes
  because :exc:`ZombieProcess` (a subclass of :exc:`NoSuchProcess`) was caught
  by the wrong ``except`` clause. Zombie processes are now yielded correctly.
- :gh:`2895`: :class:`Process` methods could wrongly raise :exc:`NoSuchProcess`
  ("PID has been reused") when the process creation time could not be
  determined, e.g. for zombies on NetBSD / OpenBSD or on :exc:`AccessDenied` on
  Windows. An unknown creation time is no longer treated as proof of PID reuse.
- :gh:`2899`: two :class:`Process` instances for the same process could compare
  unequal if the creation time of either one could not be determined. They now
  compare equal, and ``hash(Process)`` is based on the PID alone.

**Bug fixes: Linux**

- :gh:`2860`, :gh:`2966`, [Linux], :label:`critical`:
  :meth:`Process.cpu_affinity` could crash the interpreter with a segfault when
  ``PyLong_FromLong()`` returned NULL under memory pressure (the NULL is now
  checked and a proper :exc:`MemoryError` is raised instead), and on Python <=
  3.11 it over-decref'ed the CPU numbers it returned, corrupting CPython's
  small integer cache.
- :gh:`2857`, [Linux], [SunOS], :label:`memleak`: fix refcount leak in
  ``disk_partitions()`` (Linux) and ``proc_environ()`` (SunOS) when
  ``PyArg_ParseTuple`` fails: parse arguments before allocating the result
  container, matching the pattern used in the other 26 call sites. Also fix a
  copy-paste typo in SunOS ``proc_environ()`` where the post-decode NULL check
  examined the wrong variable (``py_envname`` instead of ``py_envval``), which
  could let a NULL value reach ``PyDict_SetItem``.
- :gh:`2628`, [Linux]: :func:`cpu_freq` no longer takes offline CPU cores into
  account. They were reported with all-zero frequencies, which dragged down the
  average ``current``, ``min`` and ``max`` values.
- :gh:`2715`, [Linux]: ``wait_pid_pidfd_open()`` (from :meth:`Process.wait`)
  crashes with ``EINVAL`` due to kernel race condition.
- :gh:`2732`, [Linux]: :func:`net_if_stats`: handle ``EBUSY`` from
  ``ioctl(SIOCETHTOOL)``.
- :gh:`2770`, [Linux]: fix :func:`cpu_count` (``logical=False``) raising
  :exc:`ValueError` on s390x architecture, where :proc:`/proc/cpuinfo` uses
  spaces before the colon separator instead of a tab.
- :gh:`2809`, [Linux]: :func:`swap_memory` and :func:`virtual_memory` raise
  ``ValueError`` if :proc:`/proc/meminfo` contains a field with no space after
  the colon, e.g. ``ShadowCallStack:10373888 kB``, which occurs on arm64 when
  shadow call stacks exceed 10 GB.
- :gh:`2830`, [Linux], [macOS], [BSD]: :meth:`Process.terminal` returned
  ``None`` for terminals opened after the first call, e.g. a new ``/dev/pts/N``
  in a long running daemon. The list of terminal devices was cached forever,
  and is now refreshed when it doesn't know a device.
- :gh:`2871`, [Linux]: :meth:`Process.rlimit` returned ``RLIM_INFINITY`` as the
  unsigned ``2**64-1`` instead of ``-1`` on Python 3.15+, which changed
  ``resource.prlimit()`` accordingly. psutil now maps it back to
  :data:`psutil.RLIM_INFINITY` so the value stays consistent across Python
  versions.
- :gh:`2967`, [Linux]: :func:`cpu_freq` returned ``None`` on ppc machines
  without cpufreq sysfs. On s390x it matched both ``cpu MHz dynamic`` and
  ``cpu MHz static``, reporting twice as many CPUs as the machine has.
- :gh:`2512`, [Linux]: :func:`cpu_freq` with ``percpu=True`` returned one entry
  per cpufreq policy instead of one per CPU, so on hardware where a policy is
  shared by several CPUs (POWER9, Apple M1, RISC-V) it reported fewer entries
  than :func:`cpu_count`. Each policy is now asked which CPUs it affects.
  (patch by Julien Stephan)
- :gh:`2611`: re-enable support for Android, which got broken on Python 3.13.
  Also include a working :func:`disk_partitions` which no longer raises
  ``PermissionError``.

**Bug fixes: Windows**

- :gh:`1967`, [Windows], :label:`critical`: :meth:`Process.open_files` could
  deadlock the calling process. On timeout, the internal thread querying a
  handle name was killed with ``TerminateThread()``, which cannot terminate a
  thread blocked in the kernel (e.g. on a pipe with a pending read) and left
  locks and memory in an inconsistent state. The thread is now abandoned and
  cleans up after itself.
- :gh:`2859`, [Windows], :label:`critical`: :func:`net_connections` /
  :meth:`Process.net_connections` could crash with an invalid
  ``Py_DECREF(NULL)`` when argument parsing failed before the result list was
  allocated. The error path now uses ``Py_XDECREF`` (including the temporary
  address-family / socket-type objects).
- :gh:`2847`, [Windows], :label:`critical`: :func:`cpu_stats` read the context
  switches and syscalls counts from a buffer it had just freed.
- :gh:`2934`, [Windows], :label:`cve`, :label:`critical`:
  :meth:`Process.memory_maps` could crash the calling process with a stack
  buffer overflow when the inspected process had a mapped file whose path
  exceeds 260 characters: the buffer size was passed to
  ``GetMappedFileNameW()`` in bytes instead of characters. Any user can map
  such a path, so a less privileged process could crash a more privileged one
  inspecting it. Such paths are now also returned in full instead of truncated.
- :gh:`2937`, [Windows], :label:`critical`: :func:`disk_io_counters` could let
  a disk driver write past the end of the ``DISK_PERFORMANCE`` buffer. When the
  driver asked for more space we retried passing a bigger size, but the buffer
  was a fixed size struct on the stack. It is now allocated (and grown) on the
  heap.
- :gh:`2943`, [Windows], :label:`critical`: :func:`win_service_iter` could
  crash the interpreter instead of raising an exception if the service
  enumeration failed.
- :gh:`2946`, [Windows], :label:`critical`: if the number of process heaps
  changed while :func:`heap_info` was running, it could read uninitialized
  memory and return bogus :field:`mmap_used` and :field:`heap_count` values.
- :gh:`2972`, [Windows], :label:`critical`: on systems with more than 64 CPUs
  :func:`cpu_times` with ``percpu=True`` and :func:`cpu_stats` read
  uninitialized memory: the kernel only returns entries for the calling
  thread's processor group, but the entries for the remaining CPUs were used as
  well.
- :gh:`2932`, [Windows], :label:`memleak`: :meth:`Process.open_files` leaked a
  thread and a handle for every name query which timed out (e.g. a pipe with a
  pending read), and could hang for around 1 minute if the process had a file
  open on an unreachable network share, where the :func:`os.stat` used to
  filter out directories went over the wire with no timeout.
- :gh:`2935`, [Windows], :label:`memleak`: :meth:`Process.kill` and
  :meth:`Process.terminate` leaked a process handle when ``TerminateProcess()``
  failed with an error other than ``ERROR_ACCESS_DENIED``.
- :gh:`1007`, [Windows]: :func:`boot_time` no longer fluctuates by ~1 second
  across calls or across processes. It is now read atomically from the kernel
  via ``NtQuerySystemInformation(SystemTimeOfDayInformation)``, replacing the
  old ``time.time() - uptime()`` computation that sampled two counters from
  Python and produced sub-second differences.
- :gh:`1959`, [Windows]: :func:`disk_partitions` could raise
  ``UnicodeDecodeError`` on systems whose ANSI code page is not UTF-8 (e.g.
  cp1251). It now uses the wide-char Windows APIs throughout.
- :gh:`2383`, [Windows]: :meth:`WindowsService.description` may fail with
  ``ERROR_FILE_NOT_FOUND`` when the description points at a missing resource
  (e.g. ``WaaSMedicSvc``), which also broke :meth:`WindowsService.as_dict`. Now
  it returns an empty string instead.
- :gh:`2655`, [Windows]: :func:`net_if_stats` returned ``4294967295`` (32-bit
  overflow) as the speed for network interfaces faster than ~4.29 Gbps (e.g. 5
  Gbps NICs). Fixed by switching from the legacy ``GetIfTable()`` /
  ``MIB_IFROW`` API to ``GetIfEntry2()`` / ``MIB_IF_ROW2``, which uses a 64-bit
  ``TransmitLinkSpeed`` field.
- :gh:`2711`, :gh:`2940`, [Windows]: :func:`net_if_addrs` was returning
  ``None`` for the ``broadcast`` field of network interfaces instead of the
  correct broadcast address, and could report an IPv4 :field:`netmask` for an
  IPv6 address of the same NIC (the netmask was reset once per interface
  instead of once per address).
- :gh:`2875`, [Windows]: :func:`sensors_battery` never returned
  :data:`POWER_TIME_UNKNOWN` when the remaining battery time was unknown; it
  returned ``4294967295`` instead of ``-1`` due to ``BatteryLifeTime`` being
  passed as an unsigned integer.
- :gh:`2938`, [Windows]: :func:`disk_partitions` returned a different
  :field:`opts` string for volume mount points than for the drive they live on:
  the drive type (``fixed``, ``cdrom``, ...) was missing.
- :gh:`2941`, [Windows]: :func:`net_io_counters` raised :exc:`RuntimeError`,
  losing the counters of all the other NICs, if a NIC was disabled or unplugged
  mid-call. Now it's skipped.
- [Windows]: :meth:`Process.send_signal` with ``CTRL_C_EVENT`` or
  ``CTRL_BREAK_EVENT`` on PID 0 delivered the event to every process attached
  to the caller's console, the caller included. It now raises
  :exc:`AccessDenied`, as ``SIGTERM`` already did for PID 0.
- :gh:`3019`, [Windows]: :meth:`Process.memory_maps` returned a truncated
  :field:`rss` for memory regions of 4 GiB or larger, because the region size
  was passed through a 32-bit integer.
- :gh:`3022`, [Windows]: :meth:`Process.wait` returned exit codes with the high
  bit set, such as the ``0xC0000005`` NTSTATUS of a crashed process, as
  negative numbers. They are now unsigned, like :mod:`subprocess` reports them.

**Bug fixes: macOS**

- :gh:`2885`, [macOS], :label:`critical`: :meth:`Process.memory_full_info`,
  :meth:`Process.memory_footprint` and :meth:`Process.threads` no longer use
  ``task_for_pid()`` syscall, which can hang forever on headless VMs (e.g. CI
  runners). They now use ``proc_pidinfo()``, which is more permissive and so
  raises :exc:`AccessDenied` less often.
- :gh:`2382`, [macOS]: :func:`cpu_freq` is now always defined on ARM64 and
  returns ``None`` when CPU frequency can't be determined. Previously it was
  left undefined (or raised :exc:`RuntimeError`) when the ``pmgr`` IORegistry
  entry or its frequency data was unavailable, e.g. on virtualized ARM64 like
  CI runners.
- :gh:`2411`, [macOS]: :meth:`Process.cpu_times` and
  :meth:`Process.cpu_percent` calculation on macOS x86_64 (arm64 is fine) was
  highly inaccurate (41.67x lower).
- :gh:`2642`, [macOS]: fix :func:`cpu_freq` on Apple Silicon. On M4+ it
  returned values ~1000x too small because the ``voltage-statesN-sram``
  IORegistry tables switched from Hz to kHz; on M5-family chips it failed
  because the hardcoded table indexes were renumbered. The implementation now
  enumerates CPU ``voltage-states*-sram`` tables dynamically, detects the unit
  per-value by magnitude, and filters CPU clusters from GPU/NPU tables via a
  per-table fmax threshold. Works uniformly from M1 through M5 Max. (patch by
  Bert Pluymers)
- :gh:`2726`, [macOS]: :meth:`Process.num_ctx_switches` return an unusual high
  number due to a C type precision issue.
- :gh:`2841`, [macOS]: :func:`cpu_freq` could raise :exc:`SystemError` when CPU
  frequency data is missing or invalid in the IORegistry (e.g. on Apple M5
  chips). It now returns ``None`` instead (see :gh:`2382`).
- :gh:`2853`, [macOS]: :func:`virtual_memory` and :func:`swap_memory` could
  raise :exc:`RuntimeError` (``(ipc/mig) array not large enough``) on newer
  macOS versions.
- :gh:`2854`, [macOS]: :meth:`Process.cmdline` and :meth:`Process.environ`
  could raise :exc:`SystemError` after ``sysctl(KERN_PROCARGS2)`` failed with
  ``errno == 0``. They now raise :exc:`AccessDenied` instead.

**Bug fixes: BSD**

- :gh:`2744`, [NetBSD], :label:`critical`: fix possible double ``free()`` in
  :func:`swap_memory`.
- :gh:`2848`, [BSD], :label:`critical`: fix a stack buffer overflow in
  :func:`net_io_counters` when the kernel reports an unusually long interface
  name.
- :gh:`1534`, [NetBSD]: :meth:`Process.exe` is now fetched natively via
  ``sysctl(KERN_PROC_PATHNAME)`` instead of reading the ``/proc/pid/exe``
  symlink (a virtualization layer on NetBSD). (patch by Kamil Rytarowski)
- :gh:`1801`, [FreeBSD]: :func:`cpu_freq` could raise :exc:`UnicodeDecodeError`
  when the ``dev.cpu.N.freq_levels`` sysctl returned bytes which are not valid
  UTF-8.
- :gh:`2746`, [FreeBSD]: :meth:`Process.memory_maps`, :field:`rss` and
  :field:`private` fields are erroneously reported in memory pages instead of
  bytes. Other platforms (Linux, macOS, Windows) return bytes.
- :gh:`2782`, [FreeBSD]: :func:`cpu_count` ``logical=False`` return None on
  systems without hyper threading.
- :gh:`2791`, [FreeBSD]: relax ``psutil_sysctl()`` / ``psutil_sysctlbyname()``
  to allow the kernel to return fewer bytes than the buffer (normal for
  variable-length ``sysctl`` data).
- :gh:`2795`, [FreeBSD]: fix :func:`cpu_freq` failing with
  ``RuntimeError: sysctlbyname('dev.cpu.0.freq_levels') size mismatch`` on some
  systems.
- :gh:`2811`, :gh:`2813`, [OpenBSD]: :func:`virtual_memory` :field:`shared`
  returned pages instead of bytes, plus it was overvalued (summed shared
  ``virtual`` + ``real``, now we only return ``real``). :field:`buffers` was
  always 0, and now returns the same value as :field:`cached`, since OpenBSD
  does not distinguish between the 2.
- :gh:`2814`, :gh:`2815`, [NetBSD]: :func:`virtual_memory` :field:`cached` is
  overvalued, since it includes anonymous pages, and :field:`shared` was
  overvalued (summed shared ``virtual`` + ``real``, now we only return
  ``real``).
- :gh:`2822`, [BSD]: :meth:`Process.cmdline` on NetBSD could raise
  ``OSError: [Errno 14] Bad address`` if the process about to exit. It now
  raises :exc:`NoSuchProcess` instead.
- :gh:`2888`, [FreeBSD], [OpenBSD]: :class:`Process` methods could wrongly
  raise :exc:`NoSuchProcess` ("PID has been reused") for a process still alive,
  after a system clock update (e.g. NTP). Fixed by disabling the PID reuse
  check (also on SunOS and AIX).
- :gh:`2902`, [NetBSD], [OpenBSD]: :meth:`Process.cmdline` could fail with
  ``OSError(EINVAL)`` for a process which died mid-call (OpenBSD), or raise a
  broken :exc:`NoSuchProcess` whose ``str()`` in turn raised :exc:`TypeError`
  (NetBSD).
- :gh:`2903`, [BSD]: :meth:`Process.nice` could raise :exc:`NoSuchProcess` for
  processes in ``SIDL`` state (not yet fully initialized). It now retrieves the
  nice value via ``sysctl()`` instead of ``getpriority()``.
- :gh:`2905`, [FreeBSD], [OpenBSD], [NetBSD]: the ``saved`` field of
  :meth:`Process.gids` mistakenly reported the process saved *user* ID instead
  of the saved group ID. Bug existed since 2011.
- :gh:`2907`, [NetBSD]: a process which is exiting, but is not a zombie yet,
  was not recognized as such. :class:`Process` methods raised
  :exc:`NoSuchProcess` instead of :exc:`ZombieProcess`, and
  :meth:`Process.status` returned ``"sleeping"`` or ``"?"``. Also,
  :data:`STATUS_SUSPENDED` was never returned by :meth:`Process.status`,
  despite being documented as NetBSD only, and :meth:`Process.environ` raised
  ``OSError`` with ``EINVAL`` / ``EFAULT`` / ``EBUSY`` for a process which is
  exiting or is a zombie (it now returns an empty dict, or raises
  :exc:`NoSuchProcess` if the process is gone).
- :gh:`2929`, [NetBSD], [OpenBSD]: :meth:`Process.num_fds` returned a wrong,
  system-wide number which didn't change when the process opened a file, and
  :meth:`Process.open_files` always returned an empty list.
- :gh:`2951`, [OpenBSD]: :func:`cpu_times` returned times averaged across CPUs
  instead of summed, like on all the other platforms. Now it sums the per-CPU
  counters.
- :gh:`2952`, [OpenBSD]: :meth:`Process.environ` raised ``OSError(EINVAL)`` for
  a process which started exiting, e.g. mid-way to becoming a zombie. Also, for
  consistency, :meth:`Process.environ` for a zombie now raises
  :exc:`ZombieProcess` on all BSDs (NetBSD used to return an empty dict, see
  :gh:`2911`).
- [NetBSD]: :meth:`Process.num_fds` and :meth:`Process.open_files` for PID 0
  returned the file descriptors of every process on the system, because the
  kernel treats a PID of 0 as a wildcard in ``sysctl(KERN_FILE2)``. They now
  return ``0`` and an empty list, as on macOS and OpenBSD.
- :gh:`3020`, [FreeBSD]: :meth:`Process.memory_maps` returned the kernel's
  internal names for non-file mappings as plain strings, such as
  ``sys:vm_anon``, ``rtld:bss`` or ``pvclock``. They are now bracketed like the
  other pseudo paths, e.g. ``[sys:vm_anon]``.
- :gh:`3013`, [BSD]: :func:`net_io_counters` returned garbage on 32-bit builds.
  The kernel's 64-bit interface counters were passed as ``unsigned long``,
  which is 32 bits there.

**Bug fixes: UNIX**

- :gh:`2877`, [UNIX], :label:`cve`, :label:`critical`: :func:`users` had a
  one-byte stack buffer overflow: when ``ut_host`` filled the entire field,
  which then has no null terminator, the terminator was written one byte past
  the end of the local buffer. The host value can come from an unprivileged
  source.
- :gh:`2789`, [AIX], :label:`build-fail`: fix compilation error caused by a
  typo (accidental space) in ``psutil_net_io_counters()``, introduced during a
  previous code reformatting.
- :gh:`2858`, [SunOS], :label:`memleak`: :func:`disk_io_counters` leaked the
  result dictionary when ``kstat_read()`` failed mid-iteration; the error path
  now goes through the existing cleanup block.
- :gh:`2687`, [SunOS]: :func:`users` failed with ``ValueError`` on illumos.
- :gh:`2778`, [UNIX]: :func:`net_if_addrs` skips interfaces with no addresses,
  which are typically virtual IPv4/IPv6 tunnel interfaces. Now they are
  included in the returned dict with :field:`family` ==
  :data:`socket.AF_UNSPEC` and an empty list of addresses. Main reason: it
  creates an inconsistency with :func:`net_io_counters` and
  :func:`net_if_stats` which do return these interface names.
- :gh:`2964`, [POSIX]: :func:`net_if_addrs` returned the interface's own
  address as :field:`broadcast` for ``/32`` IPv4 addresses. A single-host
  network has no broadcast address, so ``None`` is returned now.
- :gh:`2953`, [SunOS]: :meth:`Process.gids` returned a ``puids`` namedtuple
  instead of ``pgids``. :meth:`Process.nice` was offset by +20 compared to
  ``getpriority(3)``. :meth:`Process.net_connections` returned UNIX sockets
  with ``type=-1`` and ``fd=-1``. Also, :meth:`Process.net_connections` now
  raises :exc:`ZombieProcess` instead of ``RuntimeError`` for zombie processes.
- :gh:`3015`, [POSIX]: :meth:`Process.nice` called on PID 0 with a value
  changed the niceness of the calling process instead, because
  ``setpriority(2)`` treats PID 0 as the caller. On macOS and AIX the getter
  returned the caller's niceness for the same reason. Both now raise
  :exc:`AccessDenied`.
- :gh:`3017`, [POSIX]: :exc:`OSError` messages built by the C extension from
  ``strerror()`` were decoded as UTF-8, so in a locale with a non-UTF-8 charset
  and translated messages a failing syscall could raise ``UnicodeDecodeError``.
- :gh:`3018`, [SunOS], [AIX]: :func:`boot_time`, and :func:`cpu_times` per-CPU
  values on SunOS, were computed as a C ``float`` and lost precision. They are
  now ``double``.
- :gh:`3013`, [AIX]: :meth:`Process.uids` and :meth:`Process.gids` returned
  garbage on 32-bit builds. The ids in ``/proc/PID/cred`` are 64-bit integers
  and were read as 32-bit ones.
- :gh:`3013`, [SunOS]: :meth:`Process.uids` and :meth:`Process.gids` returned
  negative numbers for ephemeral ids (>= 2**31), such as the ones idmap assigns
  to SMB and NFSv4 identities.

7.2.2 — 2026-01-28
^^^^^^^^^^^^^^^^^^

**Performance**

- :gh:`2705`, [Linux], [macOS], [BSD]: :meth:`Process.wait` no longer uses a
  busy loop. It now uses ``pidfd_open()`` + ``poll()`` on Linux (requires Linux
  >= 5.3 and Python >= 3.9), and ``kqueue()`` on macOS and BSD.

**Bug fixes**

- :gh:`2701`, [macOS], :label:`build-fail`: fix compilation error on macOS <
  10.7. (patch by :user:`Sergey Fedorov <barracuda156>`)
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
- :gh:`2565`: produce wheels for free-thread cPython 3.13 and 3.14. (patch by
  :user:`Lysandros Nikolaou <lysnikolaou>`)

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

**Internals**

- :gh:`2646`, [SunOS]: add CI test runner for SunOS.

**Dropped support**

- :gh:`2645`, [SunOS], :label:`breaking`: dropped support for SunOS 10.

**Bug fixes**

- :gh:`2641`, [SunOS], :label:`build-fail`: cannot compile psutil from sources
  due to missing C include.
- :gh:`2357`, [SunOS]: :meth:`Process.cmdline` does not handle spaces properly.
  (patch by :user:`Ben Raz <ben9923>`)

7.1.0 — 2025-09-17
^^^^^^^^^^^^^^^^^^

**Build and packaging**

- :gh:`2581`, [Windows]: publish ARM64 wheels. (patch by
  :user:`Matthieu Darbois <mayeut>`)

**Internals**

- :gh:`2575`: introduced ``dprint`` CLI tool to format .yml and .md files.

**Dropped support**

- :gh:`2571`, [FreeBSD], :label:`breaking`: Dropped support for FreeBSD 8 and
  earlier. FreeBSD 8 was maintained from 2009 to 2013.

**Bug fixes**

- :gh:`2545`, [SunOS], :label:`critical`: Fix handling of ``MIB2_UDP_ENTRY`` in
  :func:`net_connections`.
- :gh:`2586`, [macOS], :label:`critical`: fixed different places in C code
  which can trigger a segfault.
- :gh:`2610`, [macOS], :label:`critical`: fix :func:`cpu_freq` segfault on ARM
  architectures.
- :gh:`2473`, [macOS], :label:`build-fail`: Fix build issue on macOS 11 and
  lower.
- :gh:`2494`, [Windows]: :meth:`Process.memory_maps`, :meth:`Process.exe` and
  :meth:`Process.open_files` now properly handle UNC paths (e.g.
  ``\\??\\C:\\Windows\\Temp`` → ``C:\\Windows\\Temp``). (patch by
  :user:`Ben Peddell <klightspeed>`)
- :gh:`2506`, [Windows]: Windows service APIs had issues with unicode services
  using special characters in their name.
- :gh:`2514`, [Linux]: :meth:`Process.cwd` sometimes fail with
  :exc:`FileNotFoundError` due to a race condition.
- :gh:`2526`, [Linux]: :meth:`Process.create_time` now uses a monotonic clock,
  preventing :meth:`Process.is_running` from returning wrong results after
  system clock updates. (patch by :user:`Jonathan Kohler <kohlerjl>`)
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
  (patch by :user:`Julien Stephan <justeph>`)
- :gh:`2604`, [Linux]: :func:`virtual_memory` :field:`used` field does not
  match recent versions of ``free`` CLI utility. (patch by
  :user:`Isaac K. Ko <1saac-k>`)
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
  :meth:`Process.memory_full_info` instead.

**Dropped support**

- :gh:`2480`, :label:`breaking`: drop Python 2.7 support. Latest version
  supporting it is psutil 6.1.X (``pip2 install psutil==6.1.*``).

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
  free-threaded (no GIL) version of Python 3.13. (patch by
  :user:`Sam Gross <colesbury>`)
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
- :gh:`2375`, [macOS]: provide arm64 wheels. (patch by
  :user:`Matthieu Darbois <mayeut>`)
- :gh:`2401`, Support building with free-threaded CPython 3.13. (patch by
  :user:`Sam Gross <colesbury>`)
- :gh:`2425`, [Linux]: provide aarch64 wheels. (patch by
  :user:`Matthieu Darbois <mayeut>` / :user:`Ben Raz <ben9923>`)

**Internals**

- :gh:`2366`, [Windows]: log debug message when using slower process APIs.

**Bug fixes**

- :gh:`2360`, [macOS], :label:`build-fail`: can't compile on macOS < 10.13.
  (patch by :user:`Ryan Schmidt <ryandesign>`)
- :gh:`2362`, [macOS], :label:`build-fail`: can't compile on macOS 10.11.
  (patch by :user:`Ryan Schmidt <ryandesign>`)
- :gh:`2365`, [macOS], :label:`build-fail`: can't compile on macOS < 10.9.
  (patch by :user:`Ryan Schmidt <ryandesign>`)
- :gh:`2412`, [macOS], :label:`build-fail`: can't compile on macOS 10.4 PowerPC
  due to missing ``MNT_`` constants.
- :gh:`2250`, [NetBSD]: :meth:`Process.cmdline` sometimes fail with ``EBUSY``
  for long cmdlines. Now retries up to 50 times, returning an empty list as
  last resort.
- :gh:`2254`, [Linux]: offline cpus raise :exc:`NotImplementedError` in
  :func:`cpu_freq` (patch by :user:`Shade Gladden <shadeyg56>`)
- :gh:`2272`: Add pickle support to psutil Exceptions.
- :gh:`2359`, [Windows]: :func:`pid_exists` disagrees with :class:`Process` on
  whether a pid exists when ``ERROR_ACCESS_DENIED``.
- :gh:`2395`, [OpenBSD]: :func:`pid_exists` erroneously return True if the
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
  providing clearer tracebacks when exceptions are raised by psutil.

**Bug fixes**

- :gh:`2321`, [Linux], [SunOS], :label:`build-fail`: missing
  ``#include <unistd.h>`` causes an implicit declaration of ``close()`` and
  ``syscall()``.
- :gh:`2325`, [PyPy], :label:`build-fail`: psutil did not compile on PyPy due
  to missing ``PyErr_SetExcFromWindowsErrWithFilenameObject`` cPython API.

5.9.6 — 2023-10-15
^^^^^^^^^^^^^^^^^^

**API changes**

- :gh:`1703`: :func:`cpu_percent` and :func:`cpu_times_percent` are now thread
  safe.
- :gh:`2266`: if :class:`Process` class is passed a very high PID, raise
  :exc:`NoSuchProcess` instead of :exc:`OverflowError`. (patch by
  :user:`Xuehai Pan <XuehaiPan>`)
- :gh:`2290`: PID reuse is now preemptively checked for :meth:`Process.ppid`
  and :meth:`Process.parents`.

**Internals**

- :gh:`2312`: use ``ruff`` linter instead of ``flake8 + isort``.

**Dropped support**

- :gh:`2246`, :label:`breaking`: drop python 3.4 & 3.5 support. (patch by
  :user:`Matthieu Darbois <mayeut>`)

**Bug fixes**

- :gh:`2241`, [NetBSD], :label:`build-fail`: can't compile On NetBSD
  10.99.3/amd64. (patch by :user:`Thomas Klausner <0-wiz-0>`)
- :gh:`2195`, [Linux]: no longer print exception at import time in case
  :proc:`/proc/stat` can't be read due to permission error. Redirect it to
  :envvar:`PSUTIL_DEBUG` instead.
- :gh:`2245`, [Windows]: fix var unbound error on possibly in
  :func:`swap_memory` (patch by :user:`student_2333 <lgc2333>`)
- :gh:`2268`: ``bytes2human()`` utility function was unable to properly
  represent negative values.
- :gh:`2252`, [Windows]: :func:`disk_usage` fails on Python 3.12+. (patch by
  Matthieu Darbois)
- :gh:`2284`, [Linux]: :meth:`Process.memory_full_info` may incorrectly raise
  :exc:`ZombieProcess` if it's determined via ``/proc/pid/smaps_rollup``.
  Instead we now fallback on reading :proc:`/proc/pid/smaps`.
- :gh:`2287`, [OpenBSD], [NetBSD]: :meth:`Process.is_running` erroneously
  return ``False`` for zombie processes, because creation time cannot be
  determined.
- :gh:`2288`, [Linux]: correctly raise :exc:`ZombieProcess` on
  :meth:`Process.exe`, :meth:`Process.cmdline` and :meth:`Process.memory_maps`
  instead of returning a "null" value.
- :gh:`2290`: differently from what stated in the doc, PID reuse is not
  preemptively checked for :meth:`Process.nice` (set), :meth:`Process.ionice`,
  (set), :meth:`Process.cpu_affinity` (set), :meth:`Process.rlimit` (set),
  :meth:`Process.parent`.
- :gh:`2308`, [OpenBSD]: :meth:`Process.threads` always fail with
  :exc:`AccessDenied` (also as root).

5.9.5 — 2023-04-17
^^^^^^^^^^^^^^^^^^

**API changes**

- :gh:`2230`, [OpenBSD]: :func:`net_connections` rewritten from scratch: now
  retrieves :data:`socket.AF_UNIX` socket paths, is faster, and no longer
  produces duplicates.
- :gh:`2238`: :meth:`Process.cwd` now consistently returns ``""`` on all
  platforms when the directory can't be determined.
- :gh:`2239`, [UNIX]: for zombie processes, return the truncated
  :meth:`Process.name` (15 chars) instead of raising :exc:`ZombieProcess` when
  the full name can't be determined from :meth:`Process.cmdline`.

**Internals**

- :gh:`2196`: in case of exception, display a cleaner error traceback by hiding
  the :exc:`KeyError` bit deriving from a missed cache hit.
- :gh:`2217`: print the full traceback when a :exc:`DeprecationWarning` or
  :exc:`UserWarning` is raised.
- :gh:`2240`, [NetBSD], [OpenBSD]: add CI testing on every commit for NetBSD
  and OpenBSD platforms (python 3 only).

**Bug fixes**

- :gh:`2164`, [Linux], :label:`build-fail`: compilation fails on kernels <
  2.6.27 (e.g. CentOS 5).
- :gh:`2186`, [FreeBSD], :label:`build-fail`: compilation fails with Clang 15.
  (patch by :user:`Po-Chuan Hsieh <sunpoet>`)
- :gh:`1043`, [OpenBSD] :func:`net_connections` returns duplicate entries.
- :gh:`1915`, [Linux]: on certain kernels, ``"MemAvailable"`` field from
  :proc:`/proc/meminfo` returns ``0`` (possibly a kernel bug), in which case we
  calculate an approximation for :field:`available` memory which matches "free"
  CLI utility.
- :gh:`2191`, [Linux]: :func:`disk_partitions`: do not unnecessarily read
  :proc:`/proc/filesystems` and raise :exc:`AccessDenied` unless user specified
  ``all=False`` argument.
- :gh:`2216`, [Windows]: fix tests when running in a virtual environment (patch
  by Matthieu Darbois)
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
  macOS and Windows. (patch by :user:`Matthieu Darbois <mayeut>`)

**Bug fixes**

- :gh:`2156`, [Linux], :label:`build-fail`: compilation may fail on very old
  gcc compilers due to missing ``SPEED_UNKNOWN`` definition. (patch by
  :user:`Amir Rossert <arossert>`)
- :gh:`2010`, [macOS], :label:`build-fail`: on MacOS, arm64 ``IFM_1000_TX`` and
  ``IFM_1000_T`` are the same value, causing a build failure. (patch by
  :user:`Lawrence D'Anna <smoofra>`)
- :gh:`2077`, [Windows]: Use system-level values for :func:`virtual_memory`.
  (patch by :user:`Daniel Widdis <dbwiddis>`)
- :gh:`2160`, [Windows]: get :func:`swap_memory` :field:`percent` usage from
  performance counters. (patch by :user:`Daniel Widdis <dbwiddis>`)

5.9.3 — 2022-10-18
^^^^^^^^^^^^^^^^^^

**Build and packaging**

- :gh:`2040`, [macOS]: provide wheels for arm64 architecture. (patch by
  Matthieu Darbois)

**Internals**

- :gh:`2153`, [macOS] Fix race condition in
  ``test_posix.TestProcess.test_cmdline``. (patch by
  :user:`Matthieu Darbois <mayeut>`)

**Bug fixes**

- :gh:`2135`, [macOS], :label:`critical`: :meth:`Process.environ` may contain
  garbage data. Fix out-of-bounds read around ``sysctl_procargs``. (patch by
  :user:`Bernhard Urban-Forster <lewurm>`)
- :gh:`2138`, [Linux], :label:`build-fail`: can't compile psutil on Android due
  to undefined ``ethtool_cmd_speed`` symbol.
- :gh:`2116`, [macOS]: :func:`net_connections` fails with :exc:`RuntimeError`.
- :gh:`2142`, [POSIX]: :func:`net_if_stats` 's :field:`flags` on Python 2
  returned unicode instead of str. (patch by :user:`Matthieu Darbois <mayeut>`)
- :gh:`2147`, [macOS] Fix disk usage report on macOS 12+. (patch by
  :user:`Matthieu Darbois <mayeut>`)
- :gh:`2150`, [Linux] :meth:`Process.threads` may raise :exc:`NoSuchProcess`.
  Fix race condition. (patch by :user:`Daniel Li <li-dan>`)

5.9.2 — 2022-09-04
^^^^^^^^^^^^^^^^^^

**Bug fixes**

- :gh:`2093`, [FreeBSD]: :func:`pids` may fail with ENOMEM. Dynamically
  increase the ``malloc()`` buffer size until it's big enough.
- :gh:`2095`, [Linux]: :func:`net_if_stats` returns incorrect interface speed
  for 100GbE network cards.
- :gh:`2113`, [FreeBSD]: :func:`virtual_memory` may raise ENOMEM due to missing
  ``#include <sys/param.h>`` directive. (patch by
  :user:`Peter Jeremy <peterjeremy>`)
- :gh:`2128`, [NetBSD]: :func:`swap_memory` was miscalculated. (patch by
  :user:`Thomas Klausner <0-wiz-0>`)

5.9.1 — 2022-05-20
^^^^^^^^^^^^^^^^^^

**New APIs**

- :gh:`2037`: add :field:`flags` field to :func:`net_if_stats`.
- :gh:`2057`, [OpenBSD]: add support for :func:`cpu_freq`.

**Performance**

- :gh:`2050`, [Linux]: increase :manpage:`read(2)` buffer size from 1k to 32k
  when reading ``/proc`` pseudo files line by line.
- :gh:`2107`, [Linux]: :meth:`Process.memory_full_info` now reads
  ``/proc/pid/smaps_rollup`` instead of :proc:`/proc/pid/smaps`
  (**5x faster**).

**Dropped support**

- :gh:`1053`, :label:`breaking`: drop Python 2.6 support. (patches by Matthieu
  Darbois and Hugo van Kemenade)

**Bug fixes**

- :gh:`2048`: :exc:`AttributeError` is raised if :exc:`psutil.Error` class is
  raised manually and passed through ``str``.
- :gh:`2049`, [Linux]: :func:`cpu_freq` erroneously returns :field:`current`
  value in GHz while :field:`min` and :field:`max` are in MHz.
- :gh:`2050`, [Linux]: :func:`virtual_memory` may raise :exc:`ValueError` if
  running in a LCX container.

5.9.0 — 2021-12-29
^^^^^^^^^^^^^^^^^^

**New platforms**

- :gh:`1996`, [BSD]: add support for MidnightBSD. (patch by
  :user:`Saeed Rasooli <ilius>`)

**API changes**

- :gh:`1992`: :exc:`NoSuchProcess` message now specifies if the PID has been
  reused. Error classes now have improved ``__repr__`` and ``__str__``.
- :gh:`1999`, [Linux]: :func:`disk_partitions`: convert ``/dev/root`` device
  (an alias used on some Linux distros) to real root device path.

**Performance**

- :gh:`1851`, [Linux]: :func:`cpu_freq` reads from :proc:`/proc/cpuinfo`
  instead of many files in ``/sys`` fs, faster on systems with many CPUs.
  (patch by marxin)

**Documentation**

- :gh:`2042`: rewrite HISTORY.rst to use hyperlinks pointing to psutil API doc.

**Internals**

- :gh:`2005`: :envvar:`PSUTIL_DEBUG` mode now prints file name and line number
  of the debug messages coming from C extension modules.

**Bug fixes**

- :gh:`1953`, [Windows], :label:`critical`: :func:`disk_partitions` crashes due
  to insufficient buffer len. (patch by :user:`MaWe2019 <MaWe2019>`)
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
  ``GetLastError()`` called after ``sprintf()``. (patch by :user:`alxchk`)
- :gh:`1913`, [Linux]: :func:`wait_procs` should catch
  :exc:`subprocess.TimeoutExpired` exception.
- :gh:`1919`, [Linux]: :func:`sensors_battery` can raise :exc:`TypeError` on
  PureOS.
- :gh:`1921`, [Windows]: :func:`swap_memory` shows committed memory instead of
  swap.
- :gh:`1940`, [Linux]: psutil does not handle ``ENAMETOOLONG`` when accessing
  process file descriptors in procfs. (patch by
  :user:`Nikita Radchenko <nradchenko>`)
- :gh:`1948`: ``memoize_when_activated`` decorator is not thread-safe. (patch
  by :user:`Xuehai Pan <XuehaiPan>`)
- :gh:`1980`, [Windows]: 32bit / WoW64 processes fails to read
  :meth:`Process.name` longer than 128 characters. (patch by
  :user:`PetrPospisil <PetrPospisil>`)
- :gh:`1991`: :func:`process_iter` is not thread safe and can raise
  :exc:`TypeError` if invoked from multiple threads.
- :gh:`1956`, [macOS]: :meth:`Process.cpu_times` reports incorrect timings on
  M1 machines. (patch by :user:`Olivier Dormond <odormond>`)
- :gh:`2023`, [Linux]: :func:`cpu_freq` return order is wrong on systems with
  more than 9 CPUs.

5.8.0 — 2020-12-19
^^^^^^^^^^^^^^^^^^

**New APIs**

- :gh:`1863`: :func:`disk_partitions` exposes 2 extra fields: :field:`maxfile`
  and :field:`maxpath`, which are the maximum file name and path name length.

**New platforms**

- :gh:`1872`, [Windows]: added support for PyPy 2.7.

**Build and packaging**

- :gh:`1879`: provide pre-compiled wheels for Linux and macOS (yey!).

**Internals**

- :gh:`1880`: switch CI from Travis/Cirrus to GitHub Actions (Linux, macOS,
  FreeBSD). AppVeyor still used for Windows.

**Bug fixes**

- :gh:`1708`, [Linux]: get rid of :func:`sensors_temperatures` duplicates.
  (patch by :user:`Tim Schlueter <modelrockettier>`).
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
  operation completed successfully"." Turn it into :exc:`AccessDenied` or
  :exc:`NoSuchProcess` depending on whether the PID is alive.
- :gh:`1891`, [macOS]: get rid of deprecated ``getpagesize()``.

5.7.3 — 2020-10-24
^^^^^^^^^^^^^^^^^^

**New APIs**

- :gh:`809`, [FreeBSD]: add support for :meth:`Process.rlimit`.
- :gh:`893`, [BSD]: add support for :meth:`Process.environ` (patch by
  :user:`Armin Gruner <ArminGruner>`)

**API changes**

- :gh:`1830`, [POSIX]: :func:`net_if_stats` :field:`isup` also checks whether
  the :term:`NIC` is running (meaning Wi-Fi or ethernet cable is connected).
  (patch by Chris Burger)
- :gh:`1837`, [Linux]: improved battery detection and charge :field:`secsleft`
  calculation (patch by :user:`aristocratos`)

**Bug fixes**

- :gh:`1823`, [Windows], :label:`critical`: :meth:`Process.open_files` may
  cause a segfault due to a NULL pointer.
- :gh:`1791`, [macOS], :label:`build-fail`: fix missing include for
  ``getpagesize()``.
- :gh:`1620`, [Linux]: :func:`cpu_count` with ``logical=False`` result is
  incorrect on systems with more than one CPU socket. (patch by
  :user:`Vincent A. Arcila <jandrovins>`)
- :gh:`1738`, [macOS]: :meth:`Process.exe` may raise :exc:`FileNotFoundError`
  if process is still alive but the exe file which launched it got deleted.
- :gh:`1838`, [Linux]: :func:`sensors_battery`: if :field:`percent` can be
  determined but not the remaining values, still return a result instead of
  ``None``. (patch by :user:`aristocratos`)

5.7.2 — 2020-07-15
^^^^^^^^^^^^^^^^^^

**Bug fixes**

- wheels for 2.7 were inadvertently deleted.

5.7.1 — 2020-07-15
^^^^^^^^^^^^^^^^^^

**New platforms**

- :gh:`1768`, [Windows]: added support for Windows Nano Server. (contributed by
  Julien Lebot)

**API changes**

- :gh:`1747`: :meth:`Process.wait` return value is cached so that the exit code
  can be retrieved on then next call.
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
  interpreter. (patch by :user:`Ammar Askar <ammaraskar>`)
- :gh:`1726`, [Linux]: :func:`cpu_freq` parsing should use spaces instead of
  tabs on ia64. (patch by :user:`Michał Górny <mgorny>`)
- :gh:`1760`, [Linux]: :meth:`Process.rlimit` does not handle long long type
  properly.
- :gh:`1766`, [macOS]: :exc:`NoSuchProcess` may be raised instead of
  :exc:`ZombieProcess`.

5.7.0 — 2020-02-18
^^^^^^^^^^^^^^^^^^

**New platforms**

- :gh:`1637`, [SunOS]: add partial support for old SunOS 5.10 Update 0 to 3.
- :gh:`1686`, [Windows]: added support for PyPy on Windows.

**API changes**

- :gh:`1648`, [Linux]: :func:`sensors_temperatures` looks into an additional
  ``/sys/device/`` directory for additional data. (patch by
  :user:`Javad Karabi <karabijavad>`)
- :gh:`1677`, [Windows]: :meth:`Process.exe` will succeed for all process PIDs
  (instead of raising :exc:`AccessDenied`).
- :gh:`1693`, [Windows]: :func:`boot_time`, :meth:`Process.create_time` and
  :func:`users`'s login time now have 1 micro second precision (before the
  precision was of 1 second).

**Performance**

- :gh:`1679`, [Windows]: :func:`net_connections` and
  :meth:`Process.connections` are **10% faster**.

**Internals**

- :gh:`1671`, [FreeBSD]: add CI testing/service for FreeBSD (Cirrus CI).
- :gh:`1682`, [PyPy]: added CI / test integration for PyPy via Travis.

**Dropped support**

- :gh:`1652`, [Windows], :label:`breaking`: dropped support for Windows XP and
  Windows Server
  2003. Minimum supported Windows version now is Windows Vista.

**Bug fixes**

- :gh:`1646`, [FreeBSD], :label:`critical`: many :class:`Process` methods may
  cause a segfault due to a backward incompatible change in a C type on FreeBSD
  12.0.
- :gh:`1695`, [Linux], :label:`build-fail`: could not compile on kernels <=
  2.6.13 due to ``PSUTIL_HAS_IOPRIO`` not being defined. (patch by
  :user:`Anselm Kruis <akruis>`)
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
  extra fields added to recent kernels. (patch by
  :user:`Mike Hommey <glandium>`)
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
  (patch by Riccardo Schirone)
- :gh:`1619`, [OpenBSD], :label:`build-fail`: compilation fails due to C syntax
  error. (patch by :user:`Nathan Houghton <n1000>`)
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
  better pip integration. (patch by :user:`Bernát Gábor <gaborbernat>`)

**Bug fixes**

- :gh:`1126`, [Linux], :label:`critical`: :meth:`Process.cpu_affinity`
  segfaults on CentOS 5 / manylinux. :meth:`Process.cpu_affinity` support for
  CentOS 5 was removed.
- :gh:`1528`, [AIX], :label:`build-fail`: compilation error on AIX 7.2 due to
  32 vs 64 bit differences. (patch by :user:`Arnon Yaari <wiggin15>`)
- :gh:`1606`, [SunOS], :label:`build-fail`: compilation fails on SunOS 5.10.
  (patch by vser1)
- :gh:`875`, [Windows]: :meth:`Process.cmdline`, :meth:`Process.environ` or
  :meth:`Process.cwd` may occasionally fail with ``ERROR_PARTIAL_COPY`` which
  now gets translated to :exc:`AccessDenied`.
- :gh:`1535`: :field:`type` and :field:`family` fields returned by
  :func:`net_connections` are not always turned into enums.
- :gh:`1536`, [NetBSD]: :meth:`Process.cmdline` erroneously raise
  :exc:`ZombieProcess` error if cmdline has non encodable chars.
- :gh:`1546`: usage percent may be rounded to 0 on Python 2.
- :gh:`1552`, [Windows]: :func:`getloadavg` math for calculating 5 and 15 mins
  values is incorrect.
- :gh:`1568`, [Linux]: use CC compiler env var if defined.
- :gh:`1570`, [Windows]: ``NtWow64*`` syscalls fail to raise the proper error
  code
- :gh:`1585`, [macOS]: avoid calling ``close()`` (in C) on possible negative
  integers. (patch by :user:`Athos Ribeiro <athos-ribeiro>`)

5.6.3 — 2019-06-11
^^^^^^^^^^^^^^^^^^

**New APIs**

- :gh:`1494`, [AIX]: added support for :meth:`Process.environ`. (patch by
  :user:`Arnon Yaari <wiggin15>`)

**Bug fixes**

- :gh:`1276`, [AIX]: can't get whole :meth:`Process.cmdline`. (patch by
  :user:`Arnon Yaari <wiggin15>`)
- :gh:`1501`, [Windows]: :meth:`Process.cmdline` and :meth:`Process.exe` raise
  unhandled "WinError 1168 element not found" exceptions for "Registry" and
  "Memory Compression" pseudo processes on Windows 10.
- :gh:`1526`, [NetBSD]: :meth:`Process.cmdline` could raise :exc:`MemoryError`.
  (patch by :user:`Kamil Rytarowski <krytarowski>`)

5.6.2 — 2019-04-26
^^^^^^^^^^^^^^^^^^

**New APIs**

- :gh:`604`, [Windows]: add new :func:`getloadavg`, returning system load
  average calculation, including on Windows (emulated). (patch by
  :user:`Ammar Askar <ammaraskar>`)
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
- :gh:`1462`, [Linux]: (tests) make tests invariant to ``LANG`` setting (patch
  by Benjamin Drung)
- :gh:`1463`: :src:`scripts/cpu_distribution.py` was broken.

**Bug fixes**

- :gh:`1480`, [Windows], :label:`critical`: :func:`cpu_count` with
  ``logical=False`` could cause a crash due to fixed read violation. (patch by
  Samer Masterson)
- :gh:`1491`, [SunOS], :label:`memleak`: :func:`net_if_addrs`: use ``free()``
  against ``ifap`` struct on error. (patch by Agnewee)
- :gh:`1223`, [Windows]: :func:`boot_time` may return incorrect value on
  Windows XP.
- :gh:`1456`, [Linux]: :func:`cpu_freq` returns ``None`` instead of 0.0 when
  :field:`min` and :field:`max` fields can't be determined. (patch by
  :user:`Alex Manuskin <amanusk>`)
- :gh:`1470`, [Linux]: :func:`disk_partitions`: fix corner case when
  ``/etc/mtab`` doesn't exist. (patch by
  :user:`Cedric Lamoriniere <clamoriniere>`)
- :gh:`1471`, [SunOS]: :meth:`Process.name` and :meth:`Process.cmdline` can
  return :exc:`SystemError`. (patch by :user:`Daniel Beer <dbeer1>`)
- :gh:`1472`, [Linux]: :func:`cpu_freq` does not return all CPUs on
  Raspberry-pi 3.
- :gh:`1474`: fix formatting of ``psutil.tests()`` which mimics ``ps aux``
  output.
- :gh:`1475`, [Windows]: :attr:`OSError.winerror` attribute wasn't properly
  checked resulting in ``WindowsError(ERROR_ACCESS_DENIED)`` being raised
  instead of :exc:`AccessDenied`.
- :gh:`1477`, [Windows]: wrong or absent error handling for private
  ``NTSTATUS`` Windows APIs. Different process methods were affected by this.
- :gh:`1486`, [AIX], [SunOS]: :exc:`AttributeError` when interacting with
  :class:`Process` methods involved into :meth:`Process.oneshot` context.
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
  (patch by :user:`Arnon Yaari <wiggin15>`)

5.6.0 — 2019-03-05
^^^^^^^^^^^^^^^^^^

**New APIs**

- :gh:`1433`: new :meth:`Process.parents` method.  (idea by Ghislain Le Meur)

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
  to ``NtQueryInformationProcess`` on ``ERROR_ACCESS_DENIED``. (patch by
  EccoTheFlintstone)

**Bug fixes**

- :gh:`1408`, [AIX], :label:`build-fail`: psutil won't compile on AIX 7.1 due
  to missing header. (patch by :user:`Arnon Yaari <wiggin15>`)
- :gh:`1394`, [Windows]: :meth:`Process.exe` returns "[Error 0] The operation
  completed successfully" when Python process runs in "Virtual Secure Mode".
- :gh:`1402`: psutil exceptions' ``repr()`` show the internal private module
  path.

5.5.0 — 2019-01-23
^^^^^^^^^^^^^^^^^^

**New APIs**

- :gh:`1350`, [FreeBSD]: added support for :func:`sensors_temperatures`. (patch
  by Alex Manuskin)
- :gh:`1352`, [FreeBSD]: added support for :func:`cpu_freq`. (patch by
  :user:`Alex Manuskin <amanusk>`)

**Bug fixes**

- :gh:`1111`: :meth:`Process.oneshot` is now thread safe.
- :gh:`1354`, [Linux]: :func:`disk_io_counters` fails on Linux kernel 4.18+.
- :gh:`1357`, [Linux]: :meth:`Process.memory_maps` and
  :meth:`Process.io_counters` methods are no longer exposed if not supported by
  the kernel.
- :gh:`1368`, [Windows]: fix :meth:`Process.ionice` mismatch. (patch by
  EccoTheFlintstone)
- :gh:`1370`, [Windows]: improper usage of ``CloseHandle()`` may lead to
  override the original error code when raising an exception.
- :gh:`1373`: incorrect handling of cache in :meth:`Process.oneshot` context
  causes :class:`Process` instances to return incorrect results.
- :gh:`1376`, [Windows]: ``OpenProcess`` now uses
  ``PROCESS_QUERY_LIMITED_INFORMATION`` where possible, reducing
  :exc:`AccessDenied` for system processes.
- :gh:`1376`, [Windows]: check if variable is ``NULL`` before ``free()`` ing
  it. (patch by :user:`EccoTheFlintstone <EccoTheFlintstone>`)

5.4.8 — 2018-10-30
^^^^^^^^^^^^^^^^^^

**API changes**

- :gh:`1197`, [Linux]: :func:`cpu_freq` falls back to :proc:`/proc/cpuinfo` if
  ``/sys/devices/system/cpu/*`` is not available.
- :gh:`1310`, [Linux]: :func:`sensors_temperatures` falls back to
  ``/sys/class/thermal`` if ``/sys/class/hwmon`` is not available (e.g.
  Raspberry Pi). (patch by :user:`Alex Manuskin <amanusk>`)

**Build and packaging**

- :gh:`1320`, [POSIX]: better compilation support when using g++ instead of
  GCC. (patch by :user:`Jaime Fullaondo <truthbk>`)

**Bug fixes**

- :gh:`715`: do not print exception on import time in case :func:`cpu_times`
  fails.
- :gh:`1004`, [Linux]: :meth:`Process.io_counters` may raise :exc:`ValueError`.
- :gh:`1277`, [macOS]: available and used memory (:func:`virtual_memory`)
  metrics are not accurate.
- :gh:`1294`, [Windows]: :meth:`Process.connections` may sometimes fail with
  intermittent ``0xC0000001``. (patch by
  :user:`Sylvain Duchesne <sylvainduchesne>`)
- :gh:`1307`, [Linux]: :func:`disk_partitions` does not honour
  :data:`PROCFS_PATH`.
- :gh:`1320`, [AIX]: system CPU times (:func:`cpu_times`) were being reported
  with ticks unit as opposed to seconds. (patch by
  :user:`Jaime Fullaondo <truthbk>`)
- :gh:`1332`, [macOS]: psutil debug messages are erroneously printed all the
  time. (patch by :user:`Ilya Yanok <yanok>`)
- :gh:`1346`, [SunOS]: :func:`net_connections` returns an empty list. (patch by
  Oleksii Shevchuk)

5.4.7 — 2018-08-14
^^^^^^^^^^^^^^^^^^

**New APIs**

- :gh:`1309`, [Linux]: added :data:`STATUS_PARKED` constant for
  :meth:`Process.status`.

**API changes**

- :gh:`1286`, [macOS]: :data:`OSX` constant is now deprecated in favor of new
  :data:`MACOS`.
- :gh:`1321`, [Linux]: :func:`disk_io_counters` falls back to ``/sys/block`` if
  :proc:`/proc/diskstats` is not available. (patch by
  :user:`Lawrence Ye <LEAFERx>`)

**Bug fixes**

- :gh:`1209`, [macOS]: :meth:`Process.memory_maps` may fail with ``EINVAL`` due
  to poor ``task_for_pid()`` syscall. :exc:`AccessDenied` is now raised
  instead.
- :gh:`1278`, [macOS]: :meth:`Process.threads` incorrectly return microseconds
  instead of seconds. (patch by :user:`Nikhil Marathe <nikhilm>`)
- :gh:`1279`, [Linux], [macOS], [BSD]: :func:`net_if_stats` may return
  ``ENODEV``.
- :gh:`1294`, [Windows]: :meth:`Process.connections` may sometime fail with
  :exc:`MemoryError`. (patch by :user:`sylvainduchesne`)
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
  ``GetTokenInformation`` or ``LookupAccountSidW``). (patch by
  :user:`Jean-Luc Migot <jmigot-tehtris>`)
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
  :func:`virtual_memory`. (patch by :user:`Maxime Mouial <hush-hush>`)

**API changes**

- :gh:`771`, [Windows], :label:`breaking`: :func:`cpu_count` with
  ``logical=False`` on Windows XP and Vista is no longer supported and returns
  ``None``.

**Bug fixes**

- :gh:`1194`, [SunOS], :label:`critical`: fix double ``free()`` in
  :meth:`Process.cpu_num`. (patch by Georg Sauthoff)
- :gh:`694`, [SunOS]: :meth:`Process.cmdline` could be truncated at the 15th
  character when reading it from ``/proc``. An extra effort is made by reading
  it from process address space first. (patch by
  :user:`Georg Sauthoff <gsauthof>`)
- :gh:`771`, [Windows]: :func:`cpu_count` (both logical and cores) return a
  wrong (smaller) number on systems using process groups (> 64 cores).
- :gh:`771`, [Windows]: :func:`cpu_times` with ``percpu=True`` return fewer
  CPUs on systems using process groups (> 64 cores).
- :gh:`771`, [Windows]: :func:`cpu_stats` and :func:`cpu_freq` may return
  incorrect results on systems using process groups (> 64 cores).
- :gh:`1193`, [SunOS]: return uid/gid from ``/proc/pid/psinfo`` if there aren't
  enough permissions for ``/proc/pid/cred``. (patch by
  :user:`Georg Sauthoff <gsauthof>`)
- :gh:`1194`, [SunOS]: return nice value from ``psinfo`` as ``getpriority()``
  doesn't support real-time processes. (patch by
  :user:`Georg Sauthoff <gsauthof>`)
- :gh:`1194`, [SunOS]: fix undefined behavior related to strict-aliasing rules
  and warnings. (patch by :user:`Georg Sauthoff <gsauthof>`)
- :gh:`1210`, [Linux]: :func:`cpu_percent` steal time may remain stuck at 100%
  due to Linux erroneously reporting a decreased steal time between calls.
  (patch by :user:`Arnon Yaari <wiggin15>`)
- :gh:`1216`, [Windows]: fix compatibility with Python 2.6 (patch by
  :user:`Dan Vinakovsky <hexaclock>`)
- :gh:`1222`, [Linux]: :meth:`Process.memory_full_info` was erroneously summing
  "Swap:" and "SwapPss:". Same for "Pss:" and "SwapPss". Not anymore.
- :gh:`1224`, [Windows]: :meth:`Process.wait` may erroneously raise
  :exc:`TimeoutExpired`.
- :gh:`1238`, [Linux]: :func:`sensors_battery` may return ``None`` in case
  battery is not listed as "BAT0" under ``/sys/class/power_supply``.
- :gh:`1240`, [Windows]: :func:`cpu_times` float loses accuracy in a long
  running system. (patch by :user:`stswandering <stswandering>`)
- :gh:`1245`, [Linux]: :func:`sensors_temperatures` may fail with
  :exc:`IOError` "no such file".
- :gh:`1255`, [FreeBSD]: :func:`swap_memory` stats were erroneously represented
  in KB. (patch by :user:`Denis Krienbühl <href>`)

5.4.3 — 2018-01-01
^^^^^^^^^^^^^^^^^^

**API changes**

- :gh:`775`, [Windows]: :func:`disk_partitions` return mount points.

**Bug fixes**

- :gh:`1190`, [macOS]: :func:`pids` may return ``False`` on macOS.

5.4.2 — 2017-12-07
^^^^^^^^^^^^^^^^^^

**New APIs**

- :gh:`1173`: add :envvar:`PSUTIL_DEBUG` environment variable to print debug
  messages on stderr.
- :gh:`1177`, [macOS]: added support for :func:`sensors_battery`. (patch by
  Arnon Yaari)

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
  (patch by :user:`janderbrain <janderbrain>`)
- :gh:`1179`, [Linux]: :meth:`Process.cmdline` can now split args for processes
  that overwrite :proc:`/proc/pid/cmdline` with spaces instead of null bytes.
- :gh:`1181`, [macOS]: :meth:`Process.memory_maps` may raise ``ENOENT``.
- :gh:`1187`, [macOS]: :func:`pids` does not return PID 0 on recent macOS
  versions.

5.4.1 — 2017-11-08
^^^^^^^^^^^^^^^^^^

**New APIs**

- :gh:`1164`, [AIX]: add support for :meth:`Process.num_ctx_switches`. (patch
  by Arnon Yaari)

**Internals**

- :gh:`1151`: ``python -m psutil.tests`` fail.

**Dropped support**

- :gh:`1053`, :label:`breaking`: drop Python 3.3 support (psutil still works
  but it's no longer tested).

**Bug fixes**

- :gh:`1154`, [AIX], :label:`build-fail`: psutil won't compile on AIX 6.1.0.
  (patch by Arnon Yaari)
- :gh:`1150`, [Windows]: when a process is terminated now the exit code is set
  to ``SIGTERM`` instead of ``0``. (patch by :user:`Akos Kiss <akosthekiss>`)
- :gh:`1167`, [Windows]: :func:`net_io_counters` packets count now include also
  non-unicast packets. (patch by :user:`Matthew Long <matray>`)

5.4.0 — 2017-10-12
^^^^^^^^^^^^^^^^^^

**New platforms**

- :gh:`1123`, [AIX]: added support for AIX platform. (patch by
  :user:`Arnon Yaari <wiggin15>`)

**Bug fixes**

- :gh:`1127`, [macOS], :label:`cve`, :label:`critical`:
  :meth:`Process.open_files` could decref a stale Python object, corrupting
  memory, when the inspected process exited or hit an error mid-iteration.
  (patch by :user:`Jakub Bacic <jakub-bacic>`)
- :gh:`1133`, [Windows], :label:`build-fail`: can't compile on newer versions
  of Visual Studio 2017 15.4. (patch by :user:`Max Bélanger <maxbelanger>`)
- :gh:`1138`, [Linux], :label:`build-fail`: can't compile on CentOS 5.0 and
  RedHat 5.0. (patch by Prodesire)
- :gh:`1009`, [Linux]: :func:`sensors_temperatures` may crash with
  :exc:`IOError`.
- :gh:`1012`, [Windows]: :func:`disk_io_counters` :field:`read_time` and
  :field:`write_time` were expressed in tens of micro seconds instead of
  milliseconds.
- :gh:`1129`, [Linux]: :func:`sensors_fans` may crash with :exc:`IOError`.
  (patch by :user:`Sebastian Saip <ssaip>`)
- :gh:`1131`, [SunOS]: fix compilation warnings. (patch by
  :user:`Arnon Yaari <wiggin15>`)

5.3.1 — 2017-09-10
^^^^^^^^^^^^^^^^^^

**Build and packaging**

- :gh:`1120`, [Windows], :label:`breaking`: ``.exe`` files are no longer
  uploaded on PyPI as per PEP-527. Only wheels are provided.

**Documentation**

- :gh:`1124`: documentation moved to http://psutil.readthedocs.io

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
- :gh:`1091`, [SunOS]: implemented :meth:`Process.environ`. (patch by
  :user:`Oleksii Shevchuk <alxchk>`)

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
  being set for real (instead of ``-1``). (patch by
  :user:`Gleb Smirnoff <glebius>`)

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
  (patch by :user:`Gleb Smirnoff <glebius>`)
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
- :gh:`1048`, [Windows]: :func:`users`'s :field:`host` field report an invalid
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
- :gh:`1077`, [SunOS]: :func:`net_if_addrs` shows garbage addresses on SunOS
  5.10. (patch by :user:`Oleksii Shevchuk <alxchk>`)
- :gh:`1077`, [SunOS]: :func:`net_connections` does not work on SunOS 5.10.
  (patch by :user:`Oleksii Shevchuk <alxchk>`)
- :gh:`1079`, [FreeBSD]: :func:`net_connections` didn't list locally connected
  sockets. (patch by :user:`Gleb Smirnoff <glebius>`)
- :gh:`1085`: :func:`cpu_count` return value is now checked and forced to
  ``None`` if <= 1.
- :gh:`1087`: :meth:`Process.cpu_percent` guard against :func:`cpu_count`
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
  Solaris versions. (patch by :user:`Danek Duvall <dhduvall>`)
- :gh:`1004`, [Linux]: :meth:`Process.io_counters` may raise :exc:`ValueError`.
- :gh:`1006`, [Linux]: :func:`cpu_freq` may return ``None`` on some Linux
  versions does not support the function. Let's not make the function available
  instead.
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

- :gh:`974`, [Linux]: Add :func:`sensors_fans` function. (patch by
  :user:`Nicolas Hennion <nicolargo>`)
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
  badly decoded character on Python 3.
- :gh:`965`, [Linux]: :func:`disk_io_counters` may miscalculate sector size and
  report the wrong number of bytes read and written.
- :gh:`966`, [Linux]: :func:`sensors_battery` may fail with
  :exc:`FileNotFoundError`.
- :gh:`966`, [Linux]: :func:`sensors_battery` :field:`power_plugged` may lie.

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
- :gh:`936`, [Windows], :label:`build-fail`: fix compilation error on VS 2013
  (patch by :user:`Max Bélanger <maxbelanger>`).
- :gh:`811`, [Windows]: provide a more meaningful error message if trying to
  use psutil on unsupported Windows XP.
- :gh:`940`, [Linux]: :func:`cpu_percent` and :func:`cpu_times_percent` was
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
- :gh:`798`, [Windows]: :meth:`Process.open_files` returns and empty list on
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
- :gh:`908`, [macOS], [BSD]: different process methods could errounesuly mask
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
  which gets attached to the :class:`Process` instance.

4.1.0 — 2016-03-12
^^^^^^^^^^^^^^^^^^

**New APIs**

- :gh:`777`, [Linux]: :meth:`Process.open_files` on Linux return 3 new fields:
  :field:`position`, :field:`mode` and :field:`flags`.
- :gh:`779`: :meth:`Process.cpu_times` returns two new fields,
  :field:`children_user` and :field:`children_system` (always set to 0 on macOS
  and Windows).
- :gh:`789`, [Windows]: :func:`cpu_times` return two new fields:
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
  :exc:`NoSuchProcess`. (patch by :user:`wxwright`)
- :gh:`786`: :func:`net_if_addrs` may report incomplete MAC addresses.
- :gh:`788`, [NetBSD]: :func:`virtual_memory` :field:`buffers` and
  :field:`shared` values were set to 0.

4.0.0 — 2016-02-17
^^^^^^^^^^^^^^^^^^

**New APIs**

- :gh:`523`, [Linux], [FreeBSD]: :func:`disk_io_counters` return a new
  :field:`busy_time` field.
- :gh:`732`: :meth:`Process.environ`. (patch by
  :user:`Frank Benkstein <fbenkstein>`)
- :gh:`753`, [Linux], [macOS], [Windows]: process :term:`USS` and :term:`PSS`
  (Linux) "real" memory stats. (patch by :user:`Eric Rahm <EricRahm>`)
- :gh:`755`: :meth:`Process.memory_percent` ``memtype`` parameter.
- :gh:`760`: expose OS constants (:data:`LINUX`, :data:`OSX`, etc.)
- :gh:`756`, [Linux]: :func:`disk_io_counters` return 2 new fields:
  :field:`read_merged_count` and :field:`write_merged_count`.

**Build and packaging**

- :gh:`660`, [Windows]: make.bat is smarter in finding alternative VS install
  locations. (patch by :user:`mpderbec`)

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

- :gh:`557`, [NetBSD]: added NetBSD support. (contributed by Ryo Onodera and
  Thomas Klausner)

**API changes**

- :gh:`718`: :func:`process_iter` is now thread safe.

**Performance**

- :gh:`708`, [Linux]: :func:`net_connections` and :meth:`Process.connections`
  on Python 2 can be up to **3x faster** in case of many connections. Also
  :meth:`Process.memory_maps` is slightly faster.

**Bug fixes**

- :gh:`715`, :label:`critical`: don't crash at import time if :func:`cpu_times`
  fail for some reason.
- :gh:`714`, [OpenBSD]: :func:`virtual_memory` :field:`cached` value was always
  set to 0.
- :gh:`717`, [Linux]: :meth:`Process.open_files` fails if deleted files still
  visible.
- :gh:`722`, [Linux]: :func:`swap_memory` no longer crashes if :field:`sin` /
  :field:`sout` can't be determined due to missing :proc:`/proc/vmstat`.
- :gh:`724`, [FreeBSD]: :func:`virtual_memory` :field:`total` is slightly
  incorrect.

3.3.0 — 2015-11-25
^^^^^^^^^^^^^^^^^^

**New APIs**

- :gh:`558`, [Linux]: exposed :data:`PROCFS_PATH` constant to change the
  default location of ``/proc`` filesystem.

**New platforms**

- :gh:`615`, [OpenBSD]: added OpenBSD support.  (contributed by Landry Breuil)

**Bug fixes**

- :gh:`692`, [POSIX]: :meth:`Process.name` is no longer cached as it may
  change.

3.2.2 — 2015-10-04
^^^^^^^^^^^^^^^^^^

**Bug fixes**

- :gh:`610`, [SunOS], :label:`build-fail`: fix build and tests on Solaris 10
- :gh:`678`, [Linux], :label:`build-fail`: can't install psutil due to bug in
  setup.py.
- :gh:`688`, [Windows], :label:`build-fail`: compilation fails with MSVC 2015,
  Python 3.5. (patch by Mike Sarahan)
- :gh:`690`, [Windows], :label:`build-fail`: can't compile with MSVC 2015,
  which enforces the C++11 rule forbidding duplicate values in an unscoped
  enum.
- :gh:`517`, [SunOS]: :func:`net_io_counters` failed to detect network
  interfaces correctly on Solaris 10
- :gh:`541`, [FreeBSD]: :func:`disk_io_counters` r/w times were expressed in
  seconds instead of milliseconds. (patch by :user:`dasumin <denis-sumin>`)
- :gh:`623`, [Linux]: process or system connections raises :exc:`ValueError` if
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

- :gh:`648`, [macOS]: CI test integration. (patch by
  :user:`Jeff Tang <mrjefftang>`)

**Bug fixes**

- :gh:`670`, [Windows], :label:`critical`: segfault of :func:`net_if_addrs` in
  case of non-ASCII NIC names. (patch by :user:`sk6249 <sk6249>`)
- :gh:`659`, [Linux], :label:`build-fail`: compilation error on Suse 10. (patch
  by :user:`maozguttman`)
- :gh:`664`, [Linux], :label:`build-fail`: compilation error on Alpine Linux.
  (patch by :user:`Bart van Kleef <bkleef>`)
- :gh:`672`, [Windows], :label:`build-fail`: compilation fails if using Windows
  SDK v8.0. (patch by Steven Winfield)
- :gh:`513`, [Linux]: fixed integer overflow for :data:`RLIM_INFINITY`
- :gh:`641`, [Windows]: fixed many compilation warnings. (patch by
  :user:`Jeff Tang <mrjefftang>`)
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
  (patch by :user:`spacewander <spacewander>`)
- :gh:`645`, [Linux]: :func:`cpu_times_percent` may produce negative results.
- :gh:`656`: ``from psutil import *`` does not work.

3.1.0 — 2015-07-15
^^^^^^^^^^^^^^^^^^

**API changes**

- :gh:`534`, [Linux]: :func:`disk_partitions` added support for ZFS
  filesystems.

**Documentation**

- :gh:`647`: new dev guide:
  https://github.com/giampaolo/psutil/blob/master/docs/devguide.rst

**Internals**

- :gh:`646`, [Windows]: continuous tests integration for Windows with
  https://ci.appveyor.com/project/giampaolo/psutil.
- :gh:`651`: continuous code quality test integration with scrutinizer-ci.com

**Bug fixes**

- :gh:`340`, [Windows], :label:`critical`: :meth:`Process.open_files` no longer
  hangs (uses a thread with timeout). (patch by :user:`Jeff Tang <mrjefftang>`)
- :gh:`627`, [Windows]: :meth:`Process.name` no longer raises
  :exc:`AccessDenied` for pids owned by another user.
- :gh:`636`, [Windows]: :meth:`Process.memory_info` raise :exc:`AccessDenied`.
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

- :gh:`581`: add ``.gitignore``. (patch by :user:`Gabi Davar <mindw>`)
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
- :gh:`611`, [SunOS]: :func:`net_io_counters` has send and received swapped
- :gh:`614`, [Linux]:: :func:`cpu_count` with ``logical=False`` return the
  number of sockets instead of cores.
- :gh:`618`, [SunOS]: swap tests fail on Solaris when run as normal user.
- :gh:`628`, [Linux]: :meth:`Process.name` truncates string in case it contains
  spaces or parentheses.

2.2.1 — 2015-02-02
^^^^^^^^^^^^^^^^^^

**Bug fixes**

- :gh:`572`, [Linux]: fix "ValueError: ambiguous inode with multiple PIDs
  references" for :meth:`Process.connections`. (patch by
  :user:`Bruno Binet <bbinet>`)

2.2.0 — 2015-01-06
^^^^^^^^^^^^^^^^^^

**New APIs**

- :gh:`569`, [FreeBSD]: add support for :meth:`Process.cpu_affinity` on
  FreeBSD.

**Internals**

- :gh:`553`: add :src:`scripts/pstree.py`.
- :gh:`568`: add :src:`scripts/pidof.py`.

**Dropped support**

- :gh:`521`, :label:`breaking`: drop support for Python 2.4 and 2.5.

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
  sockets. (patch by :user:`spacewander <spacewander>`)
- :gh:`564`: C extension version mismatch is now detected at import time.
- :gh:`565`, [Windows]: use proper encoding for :meth:`Process.username` and
  :func:`users`. (patch by :user:`Sylvain Mouquet <sylvainmouquet>`)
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
- :gh:`492`: use ``tox`` to run tests on multiple Python versions. (patch by
  msabramo)
- :gh:`511`: add :src:`scripts/ps.py`.

**Bug fixes**

- :gh:`340`, [Windows], :label:`critical`: :meth:`Process.open_files` no longer
  hangs. (patch by Jeff Tang)
- :gh:`501`, [Windows]: :func:`disk_io_counters` may return negative values.
- :gh:`503`, [Linux]: in rare conditions :meth:`Process.exe`,
  :meth:`Process.open_files` and :meth:`Process.connections` can raise
  ``OSError(ESRCH)`` instead of :exc:`NoSuchProcess`.
- :gh:`504`, [Linux]: can't build RPM packages via setup.py
- :gh:`506`, [Linux]: Python 2.4 support was broken.
- :gh:`522`, [Linux]: :meth:`Process.cpu_affinity` might return ``EINVAL``.
  (patch by :user:`David Daeschler <ddaeschler>`)
- :gh:`529`, [Windows]: :meth:`Process.exe` may raise unhandled
  :exc:`WindowsError` exception for PIDs 0 and 4. (patch by
  :user:`Jeff Tang <mrjefftang>`)
- :gh:`530`, [Linux]: :func:`disk_io_counters` may crash on old Linux distros
  (< 2.6.5) (patch by :user:`Yaolong Huang <airekans>`)
- :gh:`533`, [Linux]: :meth:`Process.memory_maps` may raise :exc:`TypeError` on
  old Linux distros.

2.1.1 — 2014-04-30
^^^^^^^^^^^^^^^^^^

**Bug fixes**

- :gh:`446`, [Windows]: fix encoding error when using :func:`net_io_counters`
  on Python 3. (patch by :user:`Szigeti Gabor Niif <gszigeti>`)
- :gh:`460`, [Windows]: :func:`net_io_counters` wraps after 4G.
- :gh:`497`, [Linux]: :func:`net_connections` exceptions. (patch by
  :user:`Alexander Grothe <agrethe>`)

2.1.0 — 2014-04-08
^^^^^^^^^^^^^^^^^^

**New APIs**

- :gh:`387`: system-wide open connections a-la ``netstat`` (add
  :func:`net_connections`).

**Bug fixes**

- :gh:`421`, [SunOS], :label:`build-fail`: psutil does not compile on SunOS
  5.10. (patch by Naveed Roudsari)
- :gh:`489`, [Linux]: :func:`disk_partitions` return an empty list.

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

- ``psutil.*`` module level constants have being replaced by functions:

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
  into methods. This is the only case which there are no aliases. Assuming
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

- :gh:`477`: :meth:`Process.cpu_percent` is about **30% faster**. (suggested by
  crusaderky)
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
  hangs. (patch by jtang@vahna.net)
- :gh:`448`, [Windows], :label:`memleak`: :meth:`Process.children` and
  :meth:`Process.ppid` memory leak (patch by Ulrich Klank).
- :gh:`193`: :class:`Popen` constructor can throw an exception if the spawned
  process terminates quickly.
- :gh:`443`, [Linux]: fix a potential overflow issue for
  :meth:`Process.cpu_affinity` (set) on systems with more than 64 CPUs.
- :gh:`457`, [POSIX]: :func:`pid_exists` always returns ``True`` for PID 0.
- :gh:`461`: named tuples are not pickle-able.
- :gh:`466`, [Linux]: :meth:`Process.exe` improper null bytes handling. (patch
  by Gautam Singh)
- :gh:`470`: :func:`wait_procs` might not wait.  (patch by :user:`crusaderky`)
- :gh:`471`, [Windows]: :meth:`Process.exe` improper unicode handling. (patch
  by alex@mroja.net)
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
  version of Linux because of missing :manpage:`prlimit(2)` syscall.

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
- :gh:`430`, [Linux]: :meth:`Process.io_counters` report wrong number of r/w
  syscalls.
- :gh:`435`, [Linux]: :func:`net_io_counters` might report erreneous NIC names.
- :gh:`436`, [Linux]: :func:`net_io_counters` reports a wrong ``dropin`` value.

1.0.1 — 2013-07-12
^^^^^^^^^^^^^^^^^^

**Bug fixes**

- :gh:`405`: :func:`net_io_counters` ``pernic=True`` no longer works as
  intended in 1.0.0.

1.0.0 — 2013-07-10
^^^^^^^^^^^^^^^^^^

**New platforms**

- :gh:`18`, [SunOS]: add Solaris support (yay!)  (thanks Justin Venus)

**API changes**

- :gh:`367`: :meth:`Process.connections` :field:`status` is no longer a string
  but a constant object (``psutil.CONN_*``).
- :meth:`Process.connections` :field:`local_address` and
  :field:`remote_address` fields renamed to :field:`laddr` and :field:`raddr`.
- psutil.network_io_counters() renamed to :func:`net_io_counters`.

**Internals**

- :gh:`380`: test suite exits with non-zero on failure. (patch by floppymaster)
- :gh:`391`: introduce unittest2 facilities and provide workarounds if
  unittest2 is not installed (Python < 2.7).

**Bug fixes**

- :gh:`404`, [Linux], :label:`build-fail`: ``sched_*affinity()`` are implicitly
  declared. (patch by Arfrever)
- :gh:`374`, [Windows]: negative memory usage reported if process uses a lot of
  memory.
- :gh:`379`, [Linux]: :meth:`Process.memory_maps` may raise :exc:`ValueError`.
- :gh:`394`, [macOS]: :term:`mapped memory` regions of
  :meth:`Process.memory_maps` report incorrect file name.

0.7.1 — 2013-05-03
^^^^^^^^^^^^^^^^^^

**Bug fixes**

- :gh:`325`, [BSD]: :func:`virtual_memory` can raise :exc:`SystemError`. (patch
  by :user:`Jan Beich <jbeich>`)
- :gh:`370`, [BSD]: :meth:`Process.connections` requires root. (patch by
  :user:`John Baldwin <bsdjhb>`)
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
- :gh:`333`, [macOS], :label:`memleak`: leak of Mach ports (patch by
  :user:`rsesek`)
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
  parameters were reporting microseconds not milliseconds. (patch by
  :user:`Gregory Szorc <indygreg>`)
- :gh:`331`: :meth:`Process.cmdline` is no longer cached after first access as
  it may change.
- :gh:`337`, [Linux]: :class:`Process` methods not working because of a poor
  ``/proc`` implementation will raise :exc:`NotImplementedError` rather than
  :exc:`RuntimeError` and :meth:`Process.as_dict` will not blow up. (patch by
  Curtin1060)
- :gh:`338`, [Linux]: :func:`disk_io_counters` fails to find some disks.
- :gh:`344`, [FreeBSD]: :func:`swap_memory` might return incorrect results due
  to ``kvm_open(3)`` not being called. (patch by
  :user:`Jean Sebastien <JeanSebTr>`)
- :gh:`351`, [Windows]: if psutil is compiled with MinGW32 (provided installers
  for py2.4 and py2.5 are) :func:`disk_io_counters` will fail. (Patch by
  m.malycha)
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
- ``psutil.phymem_usage()`` is deprecated (use :func:`virtual_memory`)
- ``psutil.virtmem_usage()`` is deprecated (use :func:`swap_memory`)
- [Linux]: ``psutil.phymem_buffers()`` is deprecated (use
  :func:`virtual_memory`)
- [Linux]: ``psutil.cached_phymem()`` is deprecated (use
  :func:`virtual_memory`)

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
- :gh:`260`: add :meth:`Process.memory_maps`. (Windows patch by :user:`wj32`,
  macOS patch by :user:`Jeremy Whitlock <whitlockjc>`)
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

**Dropped support**

- :gh:`257`, [Windows], :label:`breaking`: removed Windows 2000 support.

**Bug fixes**

- :gh:`240`, [macOS], :label:`critical`: incorrect use of ``free()`` for
  :meth:`Process.connections`.
- :gh:`193`: :class:`Popen` constructor can throw an exception if the spawned
  process terminates quickly.
- :gh:`244`, [POSIX]: :meth:`Process.wait` can hog CPU resources if called
  against a process which is not our children.
- :gh:`248`, [Linux]: :func:`net_io_counters` might return erroneous NIC names.
- :gh:`252`, [Windows]: :meth:`Process.cwd` erroneously raise
  :exc:`NoSuchProcess` for processes owned by another user. It now raises
  :exc:`AccessDenied` instead.
- :gh:`266`, [Windows]: ``psutil.get_pid_list()`` only shows 1024 processes.
  (patch by :user:`amoser`)
- :gh:`267`, [macOS]: :meth:`Process.connections` returns wrong remote address.
  (Patch by Amoser)
- :gh:`272`, [Linux]: :meth:`Process.open_files` potential race condition can
  lead to unexpected :exc:`NoSuchProcess` exception. Also, we can get incorrect
  reports of not absolutized path names.
- :gh:`275`, [Linux]: :meth:`Process.io_counters` erroneously raise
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

- :gh:`150`: add :func:`net_io_counters` (macOS and Windows patch by
  :user:`Jeremy Whitlock <whitlockjc>`)
- :gh:`154`, [FreeBSD]: add support for :meth:`Process.cwd`.
- :gh:`206`: add :func:`disk_io_counters`). (macOS and Windows patch by
  :user:`Jeremy Whitlock <whitlockjc>`)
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

- :gh:`179`: setuptools is now used in setup.py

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
  non-blocking mode. (patch by :user:`Philip Roberts <latentflip>`)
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

- :gh:`83`, [macOS]:  :meth:`Process.cmdline` is empty on macOS 64-bit.
- :gh:`130`, [Linux]: a race condition can cause :exc:`IOError` exception be
  raised on if process disappears between ``open()`` and the subsequent
  ``read()`` call.
- :gh:`145`, [Windows]: :exc:`WindowsError` was raised instead of
  :exc:`AccessDenied` when using :meth:`Process.resume` or
  :meth:`Process.suspend`.
- :gh:`146`, [Linux]: :meth:`Process.exe` property can raise :exc:`TypeError`
  if path contains NULL bytes.
- :gh:`151`, [Linux]: :meth:`Process.exe` and :meth:`Process.cwd` for PID 0
  return inconsistent data.

0.2.0 — 2010-11-13
^^^^^^^^^^^^^^^^^^

**New APIs**

- :gh:`79`: add :meth:`Process.open_files`.
- :gh:`88`: total system physical cached memory.
- :gh:`88`: total system physical memory :term:`buffers` used by the kernel.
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

**New platforms**

- :gh:`107`, [Windows]: add support for Windows 64 bit. (patch by cjgohlke)
- :gh:`117`, [Windows]: added support for Windows 2000.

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
- :meth:`Process.cpu_percent` and :func:`cpu_percent` no longer returns
  immediately by default (see :gh:`123`).

**Performance**

- :gh:`114`, [Windows]: :meth:`Process.username` rewritten in C (no longer uses
  WMI, much faster, pywin32 no longer required). (patch by :user:`wj32`)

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

**New APIs**

- :gh:`14`: :meth:`Process.username`.
- :gh:`51`, [Linux], [Windows]: add :meth:`Process.cwd`.
- :gh:`71`: add :meth:`Process.suspend` and :meth:`Process.resume`.

**New platforms**

- :gh:`61`, [FreeBSD]: added support for FreeBSD 64 bit.
- :gh:`75`: Python 3 support.

**Performance**

- :gh:`59`: :meth:`Process.is_running` is now **10 times faster**.

**Bug fixes**

- :gh:`49`, [FreeBSD], :label:`memleak`: possible memory leak due to missing
  ``free()`` on error condition in ``getcmdpath()``.
- :gh:`62`, [Windows], :label:`memleak`: :meth:`Process.cwd` leaked a string
  object on every call.
- :gh:`36`: :meth:`Process.cpu_times` and :meth:`Process.memory_info` functions
  succeeded. also for dead processes while a :exc:`NoSuchProcess` exception is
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
- :gh:`43`: Total system virtual memory.
- :gh:`46`: Total system physical memory.
- :gh:`44`: Total system used/free virtual and physical memory.

**Bug fixes**

- :gh:`36`, [Windows]: :exc:`NoSuchProcess` not raised when accessing timing
  methods.
- :gh:`40`, [FreeBSD], [macOS]: fix ``test_get_cpu_times`` failures.
- :gh:`42`, [Windows]: :meth:`Process.memory_percent` raises
  :exc:`AccessDenied`.

0.1.1 — 2009-03-06
^^^^^^^^^^^^^^^^^^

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

**New platforms**

- :gh:`4`, [FreeBSD]: support for all functions of psutil.

**API changes**

- :gh:`12`, :gh:`15`: :exc:`NoSuchProcess` exception now raised when creating
  an object for a nonexistent process, or when retrieving information about a
  process that has gone away.
- :class:`Process` objects can now also be compared with == operator for
  equality (PID, name, command line are compared).

**Bug fixes**

- :gh:`16`, [Windows]: Special case for "System Idle Process" (PID 0) which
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
