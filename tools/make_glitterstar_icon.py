"""Draw the Project Glitterstar sticker-comet icon and write a Windows ICO."""
from pathlib import Path
from PIL import Image, ImageDraw, ImageFilter
import math

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "assets" / "Project_Glitterstar.ico"
BASE = 512


def bezier(p0, p1, p2, p3, steps=100):
    pts = []
    for i in range(steps + 1):
        t = i / steps
        u = 1 - t
        pts.append((round(u**3*p0[0] + 3*u*u*t*p1[0] + 3*u*t*t*p2[0] + t**3*p3[0]),
                    round(u**3*p0[1] + 3*u*u*t*p1[1] + 3*u*t*t*p2[1] + t**3*p3[1])))
    return pts


def star(cx, cy, outer, inner, count=5, rotation=-math.pi / 2):
    pts = []
    for i in range(count * 2):
        r = outer if i % 2 == 0 else inner
        a = rotation + i * math.pi / count
        pts.append((round(cx + math.cos(a) * r), round(cy + math.sin(a) * r)))
    return pts


def render(size):
    scale = 3
    n = BASE * scale
    im = Image.new("RGBA", (n, n), (0, 0, 0, 0))
    # Midnight blue enamel tile with a paper-cut white edge.
    tile = Image.new("RGBA", (n, n), (0, 0, 0, 0))
    d = ImageDraw.Draw(tile)
    box = (22*scale, 22*scale, 490*scale, 490*scale)
    d.rounded_rectangle(box, radius=102*scale, fill=(255, 255, 255, 255))
    d.rounded_rectangle((34*scale, 34*scale, 478*scale, 478*scale), radius=92*scale, fill=(25, 32, 76, 255))
    grad = Image.new("RGBA", (n, n), (0, 0, 0, 0))
    gp = grad.load()
    for y in range(n):
        for x in range(n):
            t = min(1, max(0, (x + y * 0.72) / (n * 1.72)))
            gp[x, y] = (int(41 + 20*t), int(55 + 6*t), int(120 + 40*t), 255)
    mask = Image.new("L", (n, n), 0)
    ImageDraw.Draw(mask).rounded_rectangle((34*scale, 34*scale, 478*scale, 478*scale), radius=92*scale, fill=255)
    im.alpha_composite(tile)
    grad.putalpha(mask)
    im.alpha_composite(grad)
    d = ImageDraw.Draw(im)
    # Comet wake: white die-cut edge, scarlet sticker ribbon, golden inner gleam.
    wake = bezier((108*scale, 401*scale), (175*scale, 390*scale), (187*scale, 302*scale), (309*scale, 235*scale))
    d.line(wake, fill=(255, 255, 255, 255), width=118*scale, joint="curve")
    d.line(wake, fill=(209, 44, 83, 255), width=96*scale, joint="curve")
    d.line(wake, fill=(255, 137, 64, 255), width=58*scale, joint="curve")
    d.line(bezier((112*scale, 379*scale), (171*scale, 368*scale), (194*scale, 300*scale), (294*scale, 246*scale)),
           fill=(255, 224, 117, 255), width=14*scale, joint="curve")
    # Comet star with a thick cut-paper outline and warm gold facets.
    points = star(336*scale, 185*scale, 132*scale, 63*scale)
    d.polygon(points, fill=(255, 255, 255, 255))
    d.line(points + [points[0]], fill=(18, 28, 67, 255), width=12*scale, joint="curve")
    core = star(336*scale, 185*scale, 118*scale, 56*scale)
    d.polygon(core, fill=(255, 209, 66, 255))
    d.line(core + [core[0]], fill=(255, 245, 170, 255), width=5*scale, joint="curve")
    # Amber facet and the red Royal Sticker jewel at the center.
    d.polygon([(336*scale, 74*scale), (358*scale, 158*scale), (336*scale, 185*scale), (313*scale, 158*scale)], fill=(255, 239, 144, 255))
    d.polygon([(336*scale, 170*scale), (359*scale, 194*scale), (336*scale, 220*scale), (313*scale, 194*scale)],
              fill=(198, 38, 70, 255), outline=(255, 250, 220, 255))
    # Small paper glints around the shooting star.
    d.polygon([(97*scale, 231*scale), (111*scale, 260*scale), (140*scale, 273*scale), (111*scale, 286*scale), (97*scale, 315*scale), (83*scale, 286*scale), (54*scale, 273*scale), (83*scale, 260*scale)], fill=(255, 241, 173, 255))
    d.polygon([(404*scale, 335*scale), (413*scale, 354*scale), (433*scale, 363*scale), (413*scale, 372*scale), (404*scale, 391*scale), (395*scale, 372*scale), (376*scale, 363*scale), (395*scale, 354*scale)], fill=(255, 255, 255, 235))
    # Soft glossy highlight, then antialias to the target resolution.
    small = im.resize((size, size), Image.Resampling.LANCZOS)
    return small


if __name__ == "__main__":
    OUT.parent.mkdir(parents=True, exist_ok=True)
    sizes = [16, 24, 32, 48, 64, 128, 256]
    images = [render(s) for s in sizes]
    images[-1].save(OUT, format="ICO", sizes=[(s, s) for s in sizes], append_images=images[:-1])
    print(OUT)
