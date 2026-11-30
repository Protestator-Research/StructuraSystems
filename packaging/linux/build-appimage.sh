#!/bin/sh
# Builds an AppImage from an install tree of StructuraSystems (cmake --install ... --prefix <tree>).
#
# Usage: build-appimage.sh <install-tree> <version> [output-directory]
#
# Needs appimagetool (in PATH or given by $APPIMAGETOOL). On machines without FUSE (CI containers) run it with
# APPIMAGE_EXTRACT_AND_RUN=1.
set -eu

if [ $# -lt 2 ]; then
    echo "usage: $0 <install-tree> <version> [output-directory]" >&2
    exit 2
fi

tree="$(cd "$1" && pwd)"
version="$2"
mkdir -p "${3:-.}"
output="$(cd "${3:-.}" && pwd)"
tool="${APPIMAGETOOL:-appimagetool}"
arch="$(uname -m)"

for required in structurasystems bin/StructuraSystems share/applications/structurasystems.desktop; do
    if [ ! -e "$tree/$required" ]; then
        echo "error: $tree/$required not found, is this an install tree of StructuraSystems?" >&2
        exit 1
    fi
done

icon="$tree/share/icons/hicolor/256x256/apps/structurasystems.png"
if [ ! -f "$icon" ]; then
    echo "error: $icon not found: the application icons were not generated at configure time (Python with Pillow and the icon submodule are needed, see README), appimagetool needs an icon." >&2
    exit 1
fi

work="$(mktemp -d)"
trap 'rm -rf "$work"' EXIT
appdir="$work/StructuraSystems.AppDir"
mkdir -p "$appdir/usr"
cp -a "$tree/." "$appdir/usr/"

cat > "$appdir/AppRun" <<'APPRUN'
#!/bin/sh
here="$(dirname "$(readlink -f "$0")")"
exec "$here/usr/structurasystems" "$@"
APPRUN
chmod 755 "$appdir/AppRun"

cp "$tree/share/applications/structurasystems.desktop" "$appdir/structurasystems.desktop"
cp "$icon" "$appdir/structurasystems.png"
cp "$icon" "$appdir/.DirIcon"

result="$output/StructuraSystems-$version-linux-$arch.AppImage"
ARCH="$arch" "$tool" "$appdir" "$result"
echo "created $result"
