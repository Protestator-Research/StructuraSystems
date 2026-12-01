#!/bin/sh
# Launcher of the self-contained StructuraSystems installation.
# The bundled libraries (Qt, ...) live in lib/. Qt plugins are loaded with dlopen() and do not inherit the
# RUNPATH of the executable, so the directory has to be on LD_LIBRARY_PATH.
self="$(readlink -f "$0")"
root="$(dirname "$self")"
export LD_LIBRARY_PATH="$root/lib${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
exec "$root/bin/StructuraSystems" "$@"
