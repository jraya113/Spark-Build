#!/usr/bin/env python3
"""Draws the logo, the icons and the side picture of the Windows installer of Spark Build as SVG files.

The gold, the blue, the letters and the spark are those of Spark Designer and Spark Vault, from scripts/make_logo.py of
the submodule. The symbol of Spark Build is the front of a house with a spark in it. Change this script, not the files.
With --all it also makes the .ico and .bmp files for Windows, which needs PySide6 and Pillow.
"""
import importlib.util
import pathlib
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
SPARK3D = ROOT / "external" / "SPARK3D" / "scripts" / "make_logo.py"

spec = importlib.util.spec_from_file_location("make_logo", SPARK3D)
family = importlib.util.module_from_spec(spec)
spec.loader.exec_module(family)

# The name of each program stands in letters of the family. B is the only one that the others do not have.
family.LETTERS["B"] = (74, "M11 49 V11 H40 C52 11 59 18 59 30 C59 42 52 49 40 49 H11 H42 C56 49 63 57 63 69 C63 81 56 89 42 89 H11 Z", "")


def name():
    return family.name_of("BUILD", {"B": 15, "U": 15, "I": 15, "L": 7})


def house(small=False):
    """The front of a house in thick lines, with a spark in the middle, as the cube of Spark Designer has one at its
    corner. Its middle is at 0. For small icons the lines are thicker, and the spark has four rays."""
    edge = 104 if small else 74
    lines = "M-240 -115 V304 H240 V-115 M-356 -15 L0 -336 L356 -15"
    spark = (family.filled(family.rays((0, 76), [195] * 4, 64), "#ffffff", 22) if small
             else family.filled(family.rays((0, 76), [195, 73, 115, 73] * 4, 37), "#ffffff", 10))
    return "".join(f'<path d="{lines}" fill="none" stroke="{color}" stroke-width="{width}" stroke-linecap="round" stroke-linejoin="round"/>'
                   for color, width in ((family.EDGE, edge + 26), ("url(#house)", edge))) + spark


HOUSE_GOLD = family.gradient("house", family.GOLD, -372, 356)


def picture(width, height, body, definitions, background=""):
    return (f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {width:g} {height:g}" width="{width:g}" height="{height:g}">'
            f'<defs>{definitions}</defs>{background}{body}</svg>\n')


def gradients(height):
    """The gold of the letters, and the blue behind them."""
    return family.gradient("gold", family.GOLD, 0, 100) + family.gradient("blue", family.BLUE, 0, height)


def logo():
    body, width = name()
    mx, my = 36, 30
    w, h = width + 2 * mx + 6, round(family.LINE + 100 + 2 * my)
    return picture(w, h, f'<g transform="translate({mx} {my})">{body}</g>', gradients(h),
                   f'<rect width="{w:g}" height="{h}" rx="18" fill="url(#blue)"/>')


def icon(small=False):
    fill = family.SMALL_BLUE if small else "url(#blue)"
    return picture(1024, 1024, f'<g transform="translate(512 512)">{house(small)}</g>',
                   HOUSE_GOLD + family.gradient("blue", family.BLUE, 0, 1024), f'<rect width="1024" height="1024" rx="184" fill="{fill}"/>')


def android_layer():
    """The upper layer of the Android icon. Launchers may cut off all but the middle 66 of its 108 units."""
    return picture(108, 108, f'<g transform="translate(54 54) scale(0.073)">{house()}</g>', HOUSE_GOLD)


def setup_side():
    """The picture on the left of the Windows installer: the symbol above, the name below."""
    body, width = name()
    lines = "".join(f'<path d="M-20 {y} L164 {y - 106} L348 {y} M-20 {y - 106} L164 {y} L348 {y - 106}"/>' for y in (520, 560, 600, 640))
    return picture(328, 628, f'<g stroke="#4a6fe0" stroke-width="2" fill="none">{lines}</g>'
                   f'<g transform="translate(164 156) scale(0.3)">{house()}</g>'
                   f'<g transform="translate(44 316) scale({240 / width:.4f})">{body}</g>', gradients(628) + HOUSE_GOLD,
                   '<rect width="328" height="628" fill="url(#blue)"/>')


def startup_symbol():
    return picture(860, 860, f'<g transform="translate(430 430)">{house()}</g>', HOUSE_GOLD)


def startup_name():
    body, width = name()
    return picture(width + 6, family.LINE + 106, f'<g transform="translate(3 3)">{body}</g>', family.gradient("gold", family.GOLD, 0, 100))


FILES = {
    "app/icons/logo.svg": logo(),
    "app/icons/icon.svg": icon(),
    "app/icons/icon-small.svg": icon(small=True),
    "scripts/startup_pictures/symbol.svg": startup_symbol(),
    "scripts/startup_pictures/name.svg": startup_name(),
    "packaging/icon.svg": icon(),
    "packaging/android-icon.svg": android_layer(),
    "packaging/windows/setup-side.svg": setup_side(),
}


def pixels(path, width, height):
    """A drawing as a picture of Pillow."""
    import io

    from PIL import Image
    from PySide6.QtCore import QBuffer, QByteArray
    from PySide6.QtGui import QImage, QPainter
    from PySide6.QtSvg import QSvgRenderer

    image = QImage(width, height, QImage.Format.Format_ARGB32)
    image.fill(0)
    painter = QPainter(image)
    QSvgRenderer(str(path)).render(painter)
    painter.end()
    data = QByteArray()
    buffer = QBuffer(data)
    buffer.open(QBuffer.OpenModeFlag.WriteOnly)
    image.save(buffer, "PNG")
    return Image.open(io.BytesIO(data.data())).convert("RGBA")


def for_windows():
    # As in the app, the small drawing serves the small sizes.
    sizes = (16, 20, 24, 32, 40, 48, 64, 128, 256)
    images = [pixels(ROOT / f"app/icons/{'icon-small' if s < 56 else 'icon'}.svg", s, s) for s in sizes]
    images[-1].save(ROOT / "packaging/icon.ico", sizes=[(s, s) for s in sizes], append_images=images[:-1])
    pixels(ROOT / "packaging/windows/setup-side.svg", 328, 628).convert("RGB").save(ROOT / "packaging/windows/setup-side.bmp")
    pixels(ROOT / "packaging/android-icon.svg", 432, 432).save(ROOT / "android/res/mipmap-xxxhdpi/ic_launcher_foreground.png")


if __name__ == "__main__":
    for name, svg in FILES.items():
        (ROOT / name).write_text(svg, encoding="utf-8", newline="\n")
    if "--all" in sys.argv[1:]:
        for_windows()
