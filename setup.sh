#!/bin/sh
set -eu

cd "$(dirname "$0")"
platform=$(uname -s)

if [ "$platform" = Darwin ] && ! xcode-select -p >/dev/null 2>&1; then
    echo "Opening Apple's Command Line Tools installer for Clang and Make."
    xcode-select --install
    echo "Click Install, finish the installation, then run ./setup.sh again." >&2
    exit 1
fi

if ! command -v make >/dev/null || ! command -v clang++ >/dev/null ||
    ! printf '#include <vector>\n' | clang++ @compile_flags.txt -x c++ -fsyntax-only -; then
    if [ "$platform" != Linux ] || ! command -v apt-get >/dev/null; then
        echo "Missing C++20 tools on $platform. Install or update clang++, C++ headers and Make, then rerun ./setup.sh." >&2
        exit 1
    fi

    if [ "$(id -u)" = 0 ]; then
        set -- apt-get
    elif command -v sudo >/dev/null; then
        set -- sudo apt-get
    else
        echo "Ask an administrator to install clang and build-essential, then rerun ./setup.sh." >&2
        exit 1
    fi

    echo "Installing Clang and build-essential for Make and the C++ standard library."
    "$@" update
    "$@" install clang build-essential
fi

echo "Rebuilding Day 00 and checking the warm-up."
make -B build test DAY=day00
echo "Setup complete. Run make run to try the sample."
