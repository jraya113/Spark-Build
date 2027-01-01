#!/usr/bin/env python3
"""Draws the logo, the icons and the side picture of the Windows installer of Spark Build as SVG files.

The gold, the blue, the letters and the sparks are those of SPARK3D and Spark Vault, from scripts/make_logo.py of the
submodule. The symbol of Spark Build is a house whose window is a burst of sparks. Change this script, not the files.
With --all it also makes the .ico and .bmp files for Windows, which needs PySide6 and Pillow.
"""
import importlib.util
import pathlib
import random
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
SPARK3D = ROOT / "external" / "SPARK3D" / "scripts" / "make_logo.py"

spec = importlib.util.spec_from_file_location("make_logo", SPARK3D)
family = importlib.util.module_from_spec(spec)
spec.loader.exec_module(family)

GOLD_LINE = 'fill="none" stroke="url(#gold)"'
STROKE = family.STROKE

# The letters that the other logos do not have: (advance, thick lines, straight ends)
LETTERS = {
    "B": (75, "M40 50 A19.5 19.5 0 0 0 40 11 H11 V89 H43 A19.5 19.5 0 0 0 43 50 Z M11 50 H43", []),
    "U": (72, "M11 0 V59 A25 30 0 0 0 61 59 V0", [(11, 0, 0, -1), (61, 0, 0, -1)]),
    "I": (22, "M11 0 V100", [(11, 0, 0, -1), (11, 100, 0, 1)]),
    "L": (57, "M11 0 V89 H57", [(11, 0, 0, -1), (57, 89, 1, 0)]),
    "D": (80, "M11 11 H30 A39 39 0 0 1 30 89 H11 Z", []),
}
GAP = 13


def letter(name):
    """The dark edge and the gold of a letter, and how wide it is."""
    if name in LETTERS:
        advance, line, ends = LETTERS[name]
        shape, gap = "", GAP
    else:
        advance, line, shape = family.LETTERS[name]
        ends, gap = family.ENDS.get(name, []), family.GAPS[name]
    back = front = ""
    if line:
        back += f'<path d="{line}" fill="none" stroke="{family.EDGE}" stroke-width="{STROKE + 5}"/>'
        front += f'<path d="{line}" {GOLD_LINE} stroke-width="{STROKE}"/>'
    for x, y, dx, dy in ends:
        back += f'<path d="M{x} {y} L{x + 2.5 * dx:.2f} {y + 2.5 * dy:.2f}" stroke="{family.EDGE}" stroke-width="{STROKE + 5}"/>'
    if shape:
        back += f'<path d="{shape}" fill="{family.EDGE}" stroke="{family.EDGE}" stroke-width="5" fill-rule="evenodd"/>'
        front += f'<path d="{shape}" fill="url(#gold)" fill-rule="evenodd"/>'
    return back, front, advance + gap


def word(text):
    x, back, front = 0, [], []
    for name in text:
        if name == " ":
            x += 26
            continue
        dark, gold, advance = letter(name)
        back.append(f'<g transform="translate({x} 0)">{dark}</g>')
        front.append(f'<g transform="translate({x} 0)">{gold}</g>')
        x += advance
    return "".join(back) + "".join(front), x - GAP


def house(small=False):
    """200 units wide around its middle."""
    chance, line = random.Random(4), 17 if small else 11
    walls = "M-72 -14 V88 H72 V-14"
    roof = "M-98 8 L0 -84 L98 8"
    chimney = "M50 -76 V-46"
    out = ""
    for path in (walls, chimney, roof):
        out += f'<path d="{path}" fill="none" stroke="{family.EDGE}" stroke-width="{line + 6}" stroke-linecap="round" stroke-linejoin="round"/>'
    for path in (walls, chimney, roof):
        out += f'<path d="{path}" {GOLD_LINE} stroke-width="{line}" stroke-linecap="round" stroke-linejoin="round"/>'
    if small:
        return out + family.filled(family.star(0, 26, 50), "#ffffff")
    # The lines of a floor plan behind the sparks
    out += f'<path d="M-72 52 H-34 M34 52 H72 M0 88 V70" {GOLD_LINE} stroke-width="5" stroke-linecap="round"/>'
    out += family.filled(family.polygon(family.small_burst((0, 24), 46, 24, 0.2, chance)), "#ffe27a", 3)
    out += family.filled(family.polygon(family.small_burst((0, 24), 25, 12, 0.25, chance)), "#ffffff")
    # Sparks that fly from the gable, as from the edge of the 3D
    flying = []
    for x, y, size in ((-62, -66, 9), (-34, -92, 6), (-88, -36, 5), (80, -62, 7), (30, -98, 5)):
        flying.append(family.star(x, y, size))
    return out + f'<path d="{" ".join(flying)}" fill="#ffe27a"/>'


def picture(width, height, body, definitions, background=""):
    return (f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {width:g} {height:g}" width="{width:g}" height="{height:g}">'
            f'<defs>{definitions}</defs>{background}{body}</svg>\n')


def logo():
    """The house, and the name in the letters of SPARK3D."""
    body, width = word("SPARK BUILD")
    mx, my, symbol = 36, 32, 132
    w, h = width + symbol + 2 * mx, 100 + 2 * my
    definitions = family.gradient("gold", family.GOLD, 0, 100) + family.gradient("blue", family.BLUE, 0, h) + family.around_middle(family.GOLD).replace('"gold"', '"house"')
    drawn = (f'<g transform="translate({mx + 50} {h / 2}) scale(0.6)">{house().replace("#gold", "#house")}</g>'
             f'<g transform="translate({mx + symbol} {my})">{body}</g>')
    return picture(w, h, drawn, definitions, f'<rect width="{w:g}" height="{h}" rx="18" fill="url(#blue)"/>')


def icon(small=False):
    fill = family.SMALL_BLUE if small else "url(#blue)"
    return picture(1024, 1024, f'<g transform="translate(512 512) scale({4.25 if small else 4})">{house(small)}</g>',
                   family.around_middle(family.GOLD) + family.gradient("blue", family.BLUE, 0, 1024), f'<rect width="1024" height="1024" rx="184" fill="{fill}"/>')


def android_layer():
    """The upper layer of the Android icon. Launchers may cut off all but the middle 66 of its 108 units."""
    return picture(108, 108, f'<g transform="translate(54 54) scale(0.27)">{house()}</g>', family.around_middle(family.GOLD))


def setup_side():
    """The picture on the left of the Windows installer: the symbol above, the name below."""
    spark, width = word("SPARK")
    build, build_width = word("BUILD")
    lines = "".join(f'<path d="M-20 {y} L164 {y - 106} L348 {y} M-20 {y - 106} L164 {y} L348 {y - 106}"/>' for y in (520, 560, 600, 640))
    scale = 260 / max(width, build_width)
    body = (f'<g stroke="#4a6fe0" stroke-width="2" fill="none">{lines}</g>'
            f'<g transform="translate(164 175) scale(1.2)">{house().replace("#gold", "#house")}</g>'
            f'<g transform="translate({164 - width * scale / 2:.2f} 335) scale({scale:.4f})">{spark}</g>'
            f'<g transform="translate({164 - build_width * scale / 2:.2f} 420) scale({scale:.4f})">{build}</g>')
    definitions = (family.gradient("gold", family.GOLD, 0, 100) + family.gradient("blue", family.BLUE, 0, 628)
                   + family.around_middle(family.GOLD).replace('"gold"', '"house"'))
    return picture(328, 628, body, definitions, '<rect width="328" height="628" fill="url(#blue)"/>')


FILES = {
    "app/icons/logo.svg": logo(),
    "app/icons/icon.svg": icon(),
    "app/icons/icon-small.svg": icon(small=True),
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
