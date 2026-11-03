#!/bin/sh
# Download the build tools into tools/bin/ (git-ignored). Run from the repo root.
#
#   mwcps2-3.0.1-020123   Metrowerks CodeWarrior PS2 3.0.1 (Jan 2002), the compiler the build uses
#   mwcps2-3.0-011126     CodeWarrior PS2 3.0 (Nov 2001), matches identically so far; kept for comparison
#   wibo                  runs the Win32 compiler on Linux/WSL
#   objdiff-cli           diffs and progress reports (the GUI for Windows is optional)
#   asm-differ            interactive per-function diffs (tools/asmdiff.py)
set -e
cd "$(dirname "$0")/bin" 2>/dev/null || { mkdir -p "$(dirname "$0")/bin"; cd "$(dirname "$0")/bin"; }

COMPILERS=https://github.com/decompme/compilers/releases/download/compilers
for v in mwcps2-3.0.1-020123 mwcps2-3.0-011126; do
    if [ ! -f "compilers/$v/mwccps2.exe" ]; then
        mkdir -p "compilers/$v"
        curl -sSL "$COMPILERS/$v.tar.gz" | tar xz -C "compilers/$v"
    fi
done
[ -f wibo ] || curl -sSL -o wibo https://github.com/decompals/wibo/releases/download/1.2.0/wibo-i686
[ -f objdiff-cli ] || curl -sSL -o objdiff-cli https://github.com/encounter/objdiff/releases/download/v3.8.3/objdiff-cli-linux-x86_64
if [ "$1" = "--gui" ] && [ ! -f objdiff.exe ]; then
    curl -sSL -o objdiff.exe https://github.com/encounter/objdiff/releases/download/v3.8.3/objdiff-windows-x86_64.exe
fi
if [ ! -d asm-differ ]; then
    git clone -q https://github.com/simonlindholm/asm-differ asm-differ
    git -C asm-differ checkout -q 0dd09af
fi
chmod +x wibo objdiff-cli
echo "tools ready in tools/bin"
