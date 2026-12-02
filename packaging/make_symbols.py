#!/usr/bin/env python3
"""Renders the Material Symbols SVGs to white 192 px PNGs and writes the Qt resource file (needs rsvg-convert).

Usage: make_symbols.py

Reads  stucturasystems/icons/symbols/svg/*.svg
Writes stucturasystems/icons/symbols/png/<name>.png   (white glyph, transparent background, 192x192)
       stucturasystems/icons/Symbols.qrc              (prefix /symbols, aliases name.png, name@2x.png, name@3x.png)

The glyphs are tinted at run time (IconImage / icon.color), so only the alpha channel matters.
All three aliases point at the same file: Qt only decodes a PNG at device-pixel-ratio > 1 when an @Nx
sibling exists, otherwise it decodes at 1x and upscales. With the aliases and an explicit sourceSize
Qt always downscales from 192 px.
"""
import os
import shutil
import subprocess
import sys

PIXELS = 192
ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
ICONS = os.path.join(ROOT, "stucturasystems", "icons")
SVG_DIR = os.path.join(ICONS, "symbols", "svg")
PNG_DIR = os.path.join(ICONS, "symbols", "png")
QRC = os.path.join(ICONS, "Symbols.qrc")


def main(argv):
    if len(argv) != 1:
        print(__doc__, file=sys.stderr)
        return 2

    tool = shutil.which("rsvg-convert")
    if tool is None:
        print("rsvg-convert is not installed (librsvg, e.g. 'apt install librsvg2-bin')", file=sys.stderr)
        return 1
    if not os.path.isdir(SVG_DIR):
        print("SVG directory not found: " + SVG_DIR, file=sys.stderr)
        return 1

    names = sorted(f[:-4] for f in os.listdir(SVG_DIR) if f.endswith(".svg"))
    if not names:
        print("no SVG files in " + SVG_DIR, file=sys.stderr)
        return 1
    os.makedirs(PNG_DIR, exist_ok=True)

    for name in names:
        with open(os.path.join(SVG_DIR, name + ".svg"), encoding="utf-8") as handle:
            svg = handle.read()
        # The sources carry no fill attribute (black by default); set white on the root element.
        svg = svg.replace("<svg ", '<svg fill="#ffffff" ', 1)
        target = os.path.join(PNG_DIR, name + ".png")
        result = subprocess.run([tool, "-w", str(PIXELS), "-h", str(PIXELS), "-f", "png", "-o", target],
                                input=svg.encode("utf-8"), capture_output=True)
        if result.returncode != 0:
            print("rendering %s failed: %s" % (name, result.stderr.decode(errors="replace")), file=sys.stderr)
            return 1

    lines = ["<RCC>", '    <qresource prefix="/symbols">']
    for name in names:
        for alias in (name + ".png", name + "@2x.png", name + "@3x.png"):
            lines.append('        <file alias="%s">symbols/png/%s.png</file>' % (alias, name))
    lines += ["    </qresource>", "</RCC>", ""]
    with open(QRC, "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines))

    print("%d symbols rendered to %s, %s written" % (len(names), PNG_DIR, QRC))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
