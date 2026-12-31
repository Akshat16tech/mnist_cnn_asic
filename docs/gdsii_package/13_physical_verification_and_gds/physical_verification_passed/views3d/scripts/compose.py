# Side panel and header for the 3D renders (PIL, DejaVu fonts).
from PIL import Image, ImageDraw, ImageFont
from stack import STACK, TECH

F = "/usr/share/fonts/truetype/dejavu/"
BG = (27, 29, 34)


def font(sz, bold=False, mono=False):
    n = "DejaVuSansMono" if mono else "DejaVuSans"
    if bold:
        n += "-Bold"
    return ImageFont.truetype(F + n + ".ttf", sz)


def hexrgb(h):
    return tuple(int(h[i:i + 2], 16) for i in (1, 3, 5))


def compose(raw_png, out_png, title, sub, foot, shown, notes=(), highlight=()):
    im = Image.open(raw_png).convert("RGB")
    w, h = im.size
    PW, HH, FH = 560, 92, 70
    can = Image.new("RGB", (w + PW, h + HH + FH), BG)
    can.paste(im, (0, HH))
    d = ImageDraw.Draw(can)
    d.text((24, 16), title, font=font(30, True), fill=(240, 240, 240))
    d.text((24, 56), sub, font=font(21), fill=(200, 200, 200))
    x, y = w + 24, HH + 10
    d.text((x, y), "Layer   z bottom   thickness (um)", font=font(18, True, True), fill=(220, 220, 220))
    y += 34
    for ln, z0, t, col, line, st in STACK:
        on = ln in shown
        c = hexrgb(col) if on else (80, 80, 80)
        d.rectangle([x, y + 3, x + 18, y + 21], fill=c)
        tc = (235, 235, 235) if on else (95, 95, 95)
        if ln in highlight:
            tc = (255, 230, 120)
        d.text((x + 28, y), "%-6s  %7.4f   %6.4f" % (ln, z0, t), font=font(18, False, True), fill=tc)
        y += 30
    y += 16
    for n in notes:
        for part in n.split("\n"):
            d.text((x, y), part, font=font(17), fill=(200, 200, 200))
            y += 25
        y += 8
    fy = HH + h + 10
    for part in foot.split("\n"):
        d.text((24, fy), part, font=font(16), fill=(170, 170, 170))
        fy += 24
    can.save(out_png, optimize=True)
