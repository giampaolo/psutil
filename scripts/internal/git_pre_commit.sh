#!/bin/sh

# Git pre-commit hook: lint the staged files.

# The Makefile needs GNU make, which is gmake on BSD.
if command -v gmake > /dev/null 2>&1; then
    exec gmake -s lint-all STAGED=1
else
    exec make -s lint-all STAGED=1
fi
