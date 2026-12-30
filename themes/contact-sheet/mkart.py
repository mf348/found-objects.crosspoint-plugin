# Hand-drawn art as 1-bit bitmaps. mkart.py <NotoSans-Bold.ttf> <art.h>
#   loop:  a grease-pencil ring for one frame, with a waxy, broken edge
#   num*:  the frame numbers printed along the film's edge, turned to run down the strip
from PIL import Image, ImageDraw, ImageFont, ImageFilter
import math, random, sys
random.seed(7)
out = open(sys.argv[2], "w")
def emit(name, im):
    out.write(f"static const unsigned char {name}[] = {{{','.join(map(str, im.convert('1').tobytes()))}}};\n")
    out.write(f"#define {name}_W {im.width}\n#define {name}_H {im.height}\n")
def ring(w, h, pen, power):
    S = 3; im = Image.new("L", (w * S, h * S)); d = ImageDraw.Draw(im)
    a, b = w / 2 - pen - 3, h / 2 - pen - 3
    N = 900
    for k in range(N):
        t = k / N; ang = -2.1 + t * (2 * math.pi + .42)
        c, s = math.cos(ang), math.sin(ang)
        r = 1 / (abs(c) ** power + abs(s) ** power) ** (1 / power)
        r *= 1.0 - .04 * t + .012 * math.sin(3 * ang + 1) + .008 * math.sin(7 * ang)   # spirals in, never quite closing on itself
        x, y = w / 2 + a * r * c, h / 2 + b * r * s
        p = pen / 2 * (.72 + .28 * math.sin(ang * 1.3 + .6)) * min(1, .4 + 12 * (1 - t), .5 + 12 * t)
        d.ellipse([(x - p) * S, (y - p) * S, (x + p) * S, (y + p) * S], fill=255)
    im = im.resize((w, h), Image.LANCZOS)
    grain = Image.effect_noise((w, h), 70).filter(ImageFilter.GaussianBlur(.8))
    soft = im.filter(ImageFilter.GaussianBlur(1.2))
    px, g, o = soft.load(), grain.load(), Image.new("L", (w, h)); q = o.load()
    for y in range(h):
        for x in range(w): q[x, y] = 255 if px[x, y] > 60 and px[x, y] + (g[x, y] - 128) * 1.6 > 118 else 0
    return o
emit("loop", ring(168, 212, 9, 5))
f = ImageFont.truetype(sys.argv[1], 13)
nums = []
for i in range(1, 7):
    im = Image.new("L", (24, 11)); ImageDraw.Draw(im).text((0, 10), f"{i}", font=f, fill=255, anchor="ls")
    d = ImageDraw.Draw(im); d.polygon([(12, 1), (12, 9), (19, 5)], fill=255)
    emit(f"num{i}", im.point(lambda v: 255 * (v > 110)).rotate(-90, expand=True))
out.write("static const unsigned char *const num[] = {num1, num2, num3, num4, num5, num6};\n")
