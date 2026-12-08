# Shortcuts for various development tasks.
#
# - To use this on Windows install Git For Windows first, then launch a Git
#   Bash Shell.
# - Everything runs from .venv, which `make venv` creates. It's also a
#   dependency of `build` and `install-pydeps-*`. To use a specific Python
#   version create it with: `make venv PYTHON=python3.13`.
# - To append an argument to a command use ARGS, e.g: `make test ARGS="-k
#   some_test`.
# - Needs GNU make >= 4.0 (`gmake` on BSD).

# Configurable
PYTHON = python3
ARGS =
STAGED =

PYTHON_ENV_VARS = PYTHONWARNINGS=always PYTHONUNBUFFERED=1 PSUTIL_DEBUG=1 PSUTIL_TESTING=1 PSUTIL_WERROR=1 PYTEST_DISABLE_PLUGIN_AUTOLOAD=1
SUDO = $(if $(filter $(OS),Windows_NT),,sudo -E)
DPRINT = ~/.dprint/bin/dprint
DPRINT_FILES = '*.md' '*.json' '*.jsonc' '*.yml' '*.yaml' '*.js' '*.css' '*.sh' '.clang-format'
INSTALL_PYDEPS = PYTHON=$(PYTHON) ./scripts/internal/install-pydeps.sh

# put .venv first in PATH
export VIRTUAL_ENV := $(CURDIR)/.venv
ifeq ($(OS),Windows_NT)
export PATH := $(VIRTUAL_ENV)/Scripts;$(PATH)
else
export PATH := $(VIRTUAL_ENV)/bin:$(PATH)
endif

# Refuse to run Python targets without .venv, else they'd silently use
# the system python3. These goals create it, or don't need it.
_NO_VENV_GOALS = venv build clean help install-sysdeps install-sysdeps-test install-pydeps-% ci-install ci-test ci-lint ci-check-dist
ifeq ($(wildcard .venv),)
ifneq ($(filter-out $(_NO_VENV_GOALS),$(or $(MAKECMDGOALS),help)),)
$(error .venv is missing, run `make venv` or `make install-pydeps-dev` first)
endif
endif

# `make` called with no args is like `make help`
.DEFAULT_GOAL := help
.PHONY: build test venv

# install git hook (skipped in worktrees, where .git is a file)
_ := $(shell test -d .git && mkdir -p .git/hooks/ && ln -sf ../../scripts/internal/git_pre_commit.sh .git/hooks/pre-commit && chmod +x .git/hooks/pre-commit)

# ===================================================================
# Install
# ===================================================================

clean:  ## Remove all build files.
	@find . -name .git -prune -o \( \
		-type d -name __pycache__ \
		-o -type f -name '*.bak' \
		-o -type f -name '*.orig' \
		-o -type f -name '*.pyc' \
		-o -type f -name '*.pyd' \
		-o -type f -name '*.pyo' \
		-o -type f -name '*.rej' \
		-o -type f -name '*.so' \
		-o -type f -name '*~' \
		-o -name '*@psutil-*' \
	\) -prune -exec rm -rfv {} +
	@rm -rfv \
		*.core \
		*.egg-info \
		*\@psutil-* \
		.coverage \
		.failed-tests.txt \
		.pytest_cache \
		.ruff_cache/ \
		.tests \
		build/ \
		dist/ \
		docs/_build/ \
		htmlcov/ \
		pytest-cache-files* \
		wheelhouse

.venv:
	$(INSTALL_PYDEPS) --group build

venv: .venv  ## Create .venv if missing.

build: venv  ## Compile (in parallel) without installing.
	@# "build_ext -i" copies compiled *.so files in ./psutil directory in order
	@# to allow "import psutil" when using the interactive interpreter from
	@# within  this directory.
	$(PYTHON_ENV_VARS) $(PYTHON) setup.py build_ext --inplace
	$(PYTHON_ENV_VARS) $(PYTHON) -c "import psutil"  # make sure it actually worked

install-sysdeps:  ## Install system deps needed to compile psutil.
	./scripts/internal/install-sysdeps.sh

install-sysdeps-test:  ## Install CLI tools needed to run unit tests.
	./scripts/internal/install-sysdeps.sh --test-only

# ---

install-pydeps-build: venv  ## Install python deps necessary to compile psutil.
	$(INSTALL_PYDEPS) --group build

# The groups which need psutil also install it (editable). Else psleak
# pulls it from PyPI.
install-pydeps-test: venv  ## Install python deps necessary to run unit tests.
	$(PYTHON_ENV_VARS) $(INSTALL_PYDEPS) --group test --editable .

install-pydeps-lint: venv  ## Install python deps necessary to run linters.
	$(INSTALL_PYDEPS) --group lint

install-pydeps-docs: venv  ## Install python deps necessary to build the doc.
	$(PYTHON_ENV_VARS) $(INSTALL_PYDEPS) --group docs --editable .

install-pydeps-dev: venv  ## Install python deps meant for local development.
	$(PYTHON_ENV_VARS) $(INSTALL_PYDEPS) --group dev --editable .

# ===================================================================
# Tests
# ===================================================================

# - cache dir on Windows often causes "Permission denied" errors
# - drop instafail on CI: conftest.py already repeats failures at the end,
#   and instafail is only useful while developing locally
_PYTEST_EXTRA = `{ if [ "$$OS" = "Windows_NT" ]; then printf '%s ' '-o cache_dir=/tmp/pytest-psutil-cache'; fi; if [ -n "$$CI" ]; then printf '%s ' '-p no:instafail'; fi; }`

RUN_TEST = $(PYTHON_ENV_VARS) $(PYTHON) -m pytest --durations=5 $(_PYTEST_EXTRA)
RUN_TEST_MEMLEAKS = PYTHONMALLOC=malloc $(RUN_TEST) -k test_memleaks.py

# --- main

test:  ## Run all tests (except memleak tests).
	# To run a specific test do `make test ARGS=tests/test_process.py::TestProcessIdentity::test_cmdline`
	$(RUN_TEST) $(ARGS)

test-parallel:  ## Run all tests (except memleak tests) in parallel.
	$(RUN_TEST) -n auto --dist loadgroup -m 'not isolated' $(ARGS)
	$(RUN_TEST) -m isolated $(ARGS)

test-memleaks:  ## Run memory leak tests.
	$(RUN_TEST_MEMLEAKS) $(ARGS)

test-memleaks-parallel:  ## Run memory leak tests in parallel.
	$(RUN_TEST_MEMLEAKS) -n auto $(ARGS)

# --- individual

test-process:  ## Run process-related tests.
	$(RUN_TEST) -k "test_process.py or test_proc or test_pid or Process or pids or pid_exists" $(ARGS)

test-process-all:  ## Run tests which iterate over all process PIDs.
	$(RUN_TEST) -k test_process_all.py $(ARGS)

test-system:  ## Run system-related API tests.
	$(RUN_TEST) -k "test_system.py or test_sys or System or disk or sensors or net_io_counters or net_if_addrs or net_if_stats or users or pids or win_service_ or boot_time" $(ARGS)

test-misc:  ## Run miscellaneous tests.
	$(RUN_TEST) -k "test_misc.py or Misc" $(ARGS)

test-scripts:  ## Run scripts tests.
	$(RUN_TEST) -k test_scripts.py $(ARGS)

test-testutils:  ## Run test utils tests.
	$(RUN_TEST) -k test_testutils.py $(ARGS)

test-unicode:  ## Test APIs dealing with strings.
	$(RUN_TEST) -k test_unicode.py $(ARGS)

test-contracts:  ## APIs sanity tests.
	$(RUN_TEST) -k test_contracts.py $(ARGS)

test-docs:  ## Run doc sanity tests (outside testpaths, run on demand).
	$(MAKE) -C docs test ARGS="$(ARGS)"

test-bots:  ## Run GitHub bot tests (outside testpaths, run on demand).
	$(PYTHON) -m pytest -o addopts="" .github/workflows/tests/ $(ARGS)

test-type-hints:  ## Test type hints
	$(RUN_TEST) -k test_type_hints.py $(ARGS)

test-connections:  ## Test psutil.net_connections() and Process.net_connections().
	$(RUN_TEST) -k "test_connections.py or net_" $(ARGS)

test-heap:  ## Test psutil.heap_*() APIs.
	$(RUN_TEST) -k "test_heap.py or heap_" $(ARGS)

test-posix:  ## POSIX specific tests.
	$(RUN_TEST) -k "test_posix.py or posix_ or Posix" $(ARGS)

test-platform:  ## Run specific platform tests only.
	$(RUN_TEST) -k test_`$(PYTHON) -c 'import psutil; print([x.lower() for x in ("LINUX", "BSD", "MACOS", "SUNOS", "WINDOWS", "AIX") if getattr(psutil, x)][0].replace("macos", "osx"))'`.py $(ARGS)

# --- special

test-sudo:  ## Run tests requiring root privileges.
	# Use unittest runner because pytest may not be installed as root.
	@# env PATH: sudo resets PATH (secure_path), even with -E.
	$(SUDO) env PATH="$$PATH" $(PYTHON_ENV_VARS) $(PYTHON) -m unittest -v tests.test_sudo

test-last-failed:  ## Re-run tests which failed on last run
	$(RUN_TEST) --last-failed $(ARGS)

coverage:  ## Run test coverage.
	rm -rf .coverage htmlcov
	$(PYTHON_ENV_VARS) $(PYTHON) -m coverage run -m pytest $(ARGS)
	$(PYTHON) -m coverage report
	@echo "writing results to htmlcov/index.html"
	$(PYTHON) -m coverage html
	$(PYTHON) -m webbrowser -t htmlcov/index.html

# ===================================================================
# Linters
# ===================================================================

# Usage: $(call _ls,'*.c' '*.h'). List the tracked files matching the
# given glob(s), quoted for xargs. With STAGED=1 (set by the git hook)
# list only the staged ones, minus deletions.
_git_files = git $(if $(STAGED),diff --cached --name-only --diff-filter=d,ls-files)
_ls = $(_git_files) -- $(1) | sed 's/.*/"&"/'

ruff:  ## Run ruff linter.
	@$(call _ls,'*.py') | xargs -r $(PYTHON) -m ruff check --output-format=concise

black:  ## Run black formatter.
	@$(call _ls,'*.py') | xargs -r $(PYTHON) -m black --check --safe

lint-c:  ## Run C linter.
	@$(call _ls,'*.c' '*.h') | xargs -r -P0 -I{} clang-format --dry-run --Werror {}

dprint:  ## Run linter for .md / .json / .yml / .js / .css / .sh files.
	@$(call _ls,$(DPRINT_FILES)) | xargs -r $(DPRINT) check --allow-no-files

lint-rst:  ## Run linter for .rst files.
	@$(call _ls,'*.rst') | xargs -r $(PYTHON) scripts/internal/docs/rst_unused_targets.py
	@$(call _ls,'*.rst') | xargs -r sphinx-lint --enable all --disable line-too-long
	@$(call _ls,'*.rst') | xargs -r rstwrap --check

lint-toml:  ## Run linter for pyproject.toml.
	@$(call _ls,'*.toml') | xargs -r toml-sort --check

lint-sh:  ## Run linter for .sh files.
	@$(call _ls,'*.sh') | xargs -r shellcheck -f gcc

lint-manifest:  ## Check that MANIFEST.in is up to date.
	@$(PYTHON) scripts/internal/generate_manifest.py | diff -q - MANIFEST.in > /dev/null || \
		{ echo "MANIFEST.in is outdated. Run 'make generate-manifest'."; exit 1; }

lint-all:  ## Run all linters in parallel
	$(MAKE) -j \
		black \
		ruff \
		lint-c \
		dprint \
		lint-rst \
		lint-toml \
		lint-sh \
		lint-manifest

# --- not mandatory linters (just run from time to time)

pylint:  ## Python pylint
	@$(call _ls,'*.py') | xargs -r $(PYTHON) -m pylint --rcfile=pyproject.toml --jobs=0 $(ARGS)

vulture:  ## Find unused code
	@$(call _ls,'*.py') | xargs -r $(PYTHON) -m vulture $(ARGS)

# ===================================================================
# Fixers
# ===================================================================

fix-black:  ## Reformat python code with black.
	@$(call _ls,'*.py') | xargs -r $(PYTHON) -m black

fix-ruff:  ## Fix ruff errors.
	@$(call _ls,'*.py') | xargs -r $(PYTHON) -m ruff check --fix --output-format=concise $(ARGS)

fix-c:  ## Reformat C code with clang-format.
	@$(call _ls,'*.c' '*.h') | xargs -r -P0 -I{} clang-format -i {}  # parallel exec

fix-toml:  ## Fix pyproject.toml
	@$(call _ls,'*.toml') | xargs -r toml-sort

fix-rst:  ## Re-wrap .rst files.
	@$(call _ls,'*.rst') | xargs -r rstwrap

fix-dprint:  ## Reformat .md / .json / .yml / .js / .css / .sh files.
	@$(call _ls,$(DPRINT_FILES)) | xargs -r $(DPRINT) fmt --allow-no-files

fix-all:  ## Run all code fixers.
	$(MAKE) fix-ruff
	$(MAKE) fix-black
	$(MAKE) fix-c
	$(MAKE) fix-rst
	$(MAKE) fix-toml
	$(MAKE) fix-dprint

# ===================================================================
# CI jobs
# ===================================================================

ci-lint:  ## Run all linters on GitHub CI.
	$(MAKE) install-pydeps-lint
	test -x $(DPRINT) || curl -fsSL https://dprint.dev/install.sh | sh
	$(DPRINT) --version
	clang-format --version
	shellcheck --version
	$(MAKE) lint-all

ci-install:  ## Install deps and build on GitHub CI.
	$(MAKE) install-sysdeps
	$(MAKE) install-pydeps-test
	$(MAKE) print-sysinfo
	# Warm pywin32's gen_py cache: concurrent first imports of wmi in
	# the pytest workers corrupt it (EOFError from gencache).
	if [ "$$OS" = "Windows_NT" ]; then $(PYTHON) -c "import wmi"; fi

ci-test:  ## Run tests on GitHub CI.
	$(MAKE) ci-install
	$(MAKE) test-parallel

ci-check-dist: venv  ## Run all sanity checks re. to the package distribution.
	$(INSTALL_PYDEPS) setuptools virtualenv twine check-manifest validate-pyproject[all] abi3audit
	$(MAKE) create-sdist
	mv wheelhouse/* dist/
	$(MAKE) check-dist
	$(PYTHON) scripts/internal/print/dist.py --check

# ===================================================================
# Distribution
# ===================================================================

# --- create

generate-manifest:  ## Generates MANIFEST.in file.
	$(PYTHON) scripts/internal/generate_manifest.py > MANIFEST.in

create-sdist:  ## Create tar.gz source distribution.
	$(MAKE) generate-manifest
	$(PYTHON_ENV_VARS) $(PYTHON) setup.py sdist

create-wheels:  ## Create .whl files
	$(PYTHON_ENV_VARS) $(PYTHON) setup.py bdist_wheel

download-wheels:  ## Download latest wheels hosted on github.
	$(PYTHON) scripts/internal/download_wheels.py --tokenfile=~/.github.api.key
	$(MAKE) print-dist

create-dist:  ## Create .tar.gz + .whl distribution.
	$(MAKE) create-sdist
	$(MAKE) download-wheels

# --- check

check-manifest:  ## Check sanity of MANIFEST.in file.
	$(PYTHON) -m check_manifest -v

check-pyproject:  ## Check sanity of pyproject.toml file.
	$(PYTHON) -m validate_pyproject -v pyproject.toml

check-sdist:  ## Check sanity of source distribution.
	$(PYTHON_ENV_VARS) $(PYTHON) -m virtualenv --clear --no-wheel --quiet build/venv
	$(PYTHON_ENV_VARS) build/venv/bin/python -m pip install -v --isolated --quiet dist/*.tar.gz
	$(PYTHON_ENV_VARS) build/venv/bin/python -c "import os; os.chdir('build/venv'); import psutil"
	$(PYTHON) -m twine check --strict dist/*.tar.gz

check-wheels:  ## Check sanity of wheels.
	$(PYTHON) -m abi3audit --verbose --strict dist/*-abi3-*.whl
	$(PYTHON) -m twine check --strict dist/*.whl

check-dist:  ## Run all sanity checks re. to the package distribution.
	$(MAKE) -j \
		check-manifest \
		check-pyproject \
		check-sdist \
		check-wheels

# --- release

pre-release:  ## Check if we're ready to produce a new release.
	$(MAKE) clean
	$(MAKE) create-dist
	$(MAKE) check-dist
	$(MAKE) install-pydeps-dev
	@$(PYTHON) -c \
		"import requests, sys; \
		from packaging.version import parse; \
		from psutil import __version__; \
		res = requests.get('https://pypi.org/pypi/psutil/json', timeout=5); \
		versions = sorted(res.json()['releases'], key=parse, reverse=True); \
		sys.exit('version %r already exists on PYPI' % __version__) if __version__ in versions else 0"
	@ver=$$($(PYTHON) -c "from psutil import __version__; print(__version__)"); \
		grep -q "$$ver" docs/changelog.rst || { echo "ERR: version $$ver not found in docs/changelog.rst"; exit 1; }; \
		grep -q "$$ver" docs/timeline.rst || { echo "ERR: version $$ver not found in docs/timeline.rst"; exit 1; }
	$(MAKE) print-hashes
	$(MAKE) print-dist

release:  ## Upload a new release.
	$(PYTHON) -m twine upload dist/*.tar.gz
	$(PYTHON) -m twine upload dist/*.whl
	$(MAKE) git-tag-release

git-tag-release:  ## Git-tag a new release.
	git tag -a v`$(PYTHON) -c "import setup; print(setup.get_version())"` -m `git rev-list HEAD --count`:`git rev-parse --short HEAD`
	git push --follow-tags

# ===================================================================
# Printers
# ===================================================================

print-announce:  ## Print announce of new release.
	@$(PYTHON) scripts/internal/print/announce.py

print-access-denied: ## Print AD exceptions
	$(PYTHON) scripts/internal/print/access_denied.py

print-api-speed:  ## Benchmark all API calls
	$(PYTHON) scripts/internal/print/api_speed.py $(ARGS)

print-downloads:  ## Print PYPI download statistics
	$(PYTHON) scripts/internal/print/downloads.py

print-hashes:  ## Prints hashes of files in dist/ directory
	$(PYTHON) scripts/internal/print/hashes.py

print-sysinfo:  ## Prints system info
	$(PYTHON) scripts/internal/print/sysinfo.py

print-dist:  ## Print downloaded wheels / tar.gz
	$(PYTHON) scripts/internal/print/dist.py

# ===================================================================
# Misc
# ===================================================================

grep-todos:  ## Look for TODOs in the source files.
	git grep -EIn "TODO|FIXME|XXX"

bench-oneshot:  ## Benchmarks for oneshot() ctx manager (see #799).
	$(PYTHON) scripts/internal/bench_oneshot.py

bench-oneshot-2:  ## Same as above but using perf module (more precise).
	$(PYTHON) scripts/internal/bench_oneshot_2.py

find-broken-links:  ## Look for broken links in source files (except docs/).
	git ls-files | grep -v '^docs/' | xargs $(PYTHON) -Wa scripts/internal/find_broken_links.py

_CI_JOBS = $(patsubst .github/workflows/%.yml,%,$(shell grep -l workflow_dispatch .github/workflows/*.yml))

ci-run:  ## Manually run a CI workflow, e.g. `make ci-run JOB=bsd`
	@echo "$(_CI_JOBS)" | tr ' ' '\n' | grep -qx "$(JOB)" || { echo "Usage: make ci-run JOB=<$$(echo $(_CI_JOBS) | tr ' ' '|')>"; exit 1; }
	gh workflow run $(JOB).yml --ref $$(git rev-parse --abbrev-ref HEAD)

help: ## Display callable targets.
	@awk -F':.*?## ' '/^[a-zA-Z0-9_.-]+:.*?## / {printf "\033[36m%-24s\033[0m %s\n", $$1, $$2}' Makefile | sort
