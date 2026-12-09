#!/bin/sh

# Install Python deps into .venv, creating it with $PYTHON if missing.
# Uses uv (installing it if missing) on Linux, macOS and Windows, and
# pip elsewhere (BSD, AIX, SunOS), since uv ships no binary for them.
# Also falls back to pip if uv can't be installed (e.g. Linux ppc64).
# NOTE: this script MUST be kept compatible with the `sh` shell.

set -e

if [ -z "$PYTHON" ]; then
    PYTHON=python3
fi

if [ -z "$VENV" ]; then
    VENV=.venv
fi

UV=uv

# --- uv

install_uv() {
    if command -v uv > /dev/null 2>&1; then
        return
    fi

    UV=$HOME/.local/bin/uv
    if [ ! -x "$UV" ]; then
        echo "installing uv"
        curl -LsSf https://astral.sh/uv/install.sh |
            env UV_INSTALL_DIR="$HOME/.local/bin" UV_NO_MODIFY_PATH=1 sh
    fi
    if [ ! -x "$UV" ]; then
        return 1 # fail
    fi
}

uv_install() {
    if [ ! -d "$VENV" ]; then
        # Else uv may pick one of its own managed Pythons.
        "$UV" venv --seed --python "$PYTHON" --python-preference only-system "$VENV"
    fi
    echo "installing $* via uv"
    "$UV" pip install --python "$VENV" --upgrade "$@"
}

# --- pip

pip_install() {
    if [ ! -d "$VENV" ]; then
        echo "creating $VENV"
        "$PYTHON" -m venv "$VENV"
    fi

    if [ -d "$VENV/Scripts" ]; then
        VENV_PYTHON=$VENV/Scripts/python # Windows
    else
        VENV_PYTHON=$VENV/bin/python
    fi

    # --group needs pip >= 25.1
    "$VENV_PYTHON" "$(dirname "$0")/install_pip.py"
    echo "installing $* via pip"
    "$VENV_PYTHON" -m pip install \
        --upgrade \
        --upgrade-strategy eager \
        "$@"
}

main() {
    if [ $# -eq 0 ]; then
        echo "usage: $0 <pkg>" >&2
        exit 1
    fi

    case "$(uname -s)" in
        Linux | Darwin | MINGW* | MSYS* | CYGWIN*)
            if install_uv; then
                uv_install "$@"
            else
                echo "$0: can't install uv, using pip" >&2
                pip_install "$@"
            fi
            ;;
        *)
            pip_install "$@"
            ;;
    esac
}

main "$@"
