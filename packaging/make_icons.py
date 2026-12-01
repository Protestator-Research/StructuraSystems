#!/usr/bin/env python3
"""Creates the application icons (.ico, .icns, PNG sizes) from one PNG source (needs Pillow).

Usage: make_icons.py <source.png> <output-directory>

Files written to the output directory:
    StructuraSystems.ico        Windows (16 - 256 px)
    StructuraSystems.icns       macOS
    structurasystems-<N>.png    Linux / AppImage / DEB (N = 16 ... 512)
"""
import os
import sys

SIZES_ICO = [(16, 16), (24, 24), (32, 32), (48, 48), (64, 64), (128, 128), (256, 256)]
SIZES_PNG = [16, 24, 32, 48, 64, 128, 256, 512]


def main(argv):
    if len(argv) != 3:
        print(__doc__, file=sys.stderr)
        return 2

    try:
        from PIL import Image
    except ImportError:
        print("Pillow is not installed (pip install pillow)", file=sys.stderr)
        return 1

    source, output = argv[1], argv[2]
    if not os.path.isfile(source):
        print("icon source not found: " + source, file=sys.stderr)
        return 1
    os.makedirs(output, exist_ok=True)

    image = Image.open(source).convert("RGBA")
    if image.size != (512, 512):
        image = image.resize((512, 512), Image.LANCZOS)

    image.save(os.path.join(output, "StructuraSystems.ico"), format="ICO", sizes=SIZES_ICO)
    image.save(os.path.join(output, "StructuraSystems.icns"), format="ICNS")
    for size in SIZES_PNG:
        image.resize((size, size), Image.LANCZOS).save(os.path.join(output, "structurasystems-%d.png" % size))

    print("icons written to " + output)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
