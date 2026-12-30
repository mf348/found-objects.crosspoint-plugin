# mktype.py <font.ttf> <out.h>: coupon words, large digits, the pass heading and an aircraft as 1-bit bitmaps.
from PIL import Image, ImageDraw, ImageFont
import sys
o = open(sys.argv[2], "w")
o.write("typedef struct { short w, h; const unsigned char *bits; } Art;\n")
def emit(name, im):
    o.write(f"static const unsigned char {name}_bits[] = {{{','.join(map(str, im.tobytes()))}}};\n")
    return f"{{{im.width},{im.height},{name}_bits}}"
def word(name, s, size, h, base):
    f = ImageFont.truetype(sys.argv[1], size)
    im = Image.new("1", (int(f.getlength(s)) + 2, h)); ImageDraw.Draw(im).text((0, base), s, font=f, fill=1, anchor="ls")
    return emit(name, im)
lines = [("Browse", "Files"), ("Library",), ("Plugins",), ("File", "Transfer"), ("Settings",)]
rows = [[word(f"w{i}_{j}", s, 28, 38, 28) for j, s in enumerate(l)] for i, l in enumerate(lines)]
o.write("static const Art couponWord[5][2] = {%s};\n" % ",".join("{" + ",".join(r) + "}" for r in rows))
o.write("static const Art digit[11] = {%s};\n" % ",".join(word(f"d{i}", c, 34, 28, 26) for i, c in enumerate("0123456789%")))
o.write("static const Art heading = %s;\n" % word("hd", "BOARDING PASS", 25, 22, 20))
S = 8  # aircraft from above, nose right, drawn large then reduced
im = Image.new("L", (46 * S, 44 * S)); d = ImageDraw.Draw(im)
p = lambda *xy: [(x * S, y * S) for x, y in xy]
d.rounded_rectangle([3 * S, 18.5 * S, 45 * S, 25.5 * S], radius=3.5 * S, fill=255)
for m in (lambda y: y, lambda y: 44 - y):
    d.polygon(p((29, m(20)), (17, m(1)), (12, m(1)), (18, m(20))), fill=255)
    d.polygon(p((11, m(20)), (5, m(11)), (1, m(11)), (4, m(20))), fill=255)
o.write("static const Art plane = %s;\n" % emit("pl", im.resize((46, 44), Image.LANCZOS).point(lambda v: 255 * (v > 127)).convert("1")))
