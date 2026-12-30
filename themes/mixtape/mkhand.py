# Marker handwriting (original letterforms, drawn here as pen strokes) at two sizes, and the tape hub,
# as 1-bit bitmaps. usage: mkhand.py <hand.h> [specimen.png]
import math, sys
from PIL import Image, ImageDraw
SS = 6
# y 0 is cap height, 10 the baseline. ~ marks a stroke drawn as a smooth curve.
G = {
"A": "0,10.2 1.6,5 3.3,-.2 5,5 6.6,10|1.2,6.8 5.9,6.3",
"B": "0.4,0.2 .7,10|~-.2,.5 3,-.2 5,1.6 3.6,4 .8,4.7|~.8,4.7 4.4,4.7 6,7 4.4,9.6 .3,10.1",
"C": "~6,1.6 4.2,-.2 1.4,1.6 .1,5.2 1.3,9 3.7,10.2 6.2,8.6",
"D": "0.5,0 .6,10|~-.3,.2 3.4,.4 6,3 5.8,7 3.4,9.6 .2,10.2",
"E": "5.4,.2 .4,.4 .5,10 5.8,9.7|.6,5 4.6,4.7",
"F": "5.8,0 .4,.5 .6,10.4|.6,5 4.6,4.6",
"G": "~6,1.6 4.2,-.2 1.4,1.6 .1,5.2 1.3,9 3.7,10.2 6,8.6 6.2,6|3.4,6 7,5.8",
"H": "0.4,0 .6,10.2|6,-.3 5.9,10|.5,5.2 6,4.7",
"I": "0.8,0 .9,10",
"J": "~4.4,0 4.6,5 4.2,8.8 2.4,10.2 .2,8.4|2,.2 6.4,-.2",
"K": "0.5,0 .6,10.2|5.6,0 .7,5.8|2.1,4.7 6.2,10.2",
"L": "0.6,-.2 .5,10 5.6,9.6",
"M": "0,10.2 1,0 4,6.8 7,-.2 8.2,10",
"N": "0.3,10.2 .5,0 5.8,9.8 6,-.4",
"O": "~3.6,-.1 1.2,1.4 .1,5 1.2,8.9 3.6,10.1 6,8.7 6.9,5 5.8,1.3 3.2,-.1",
"P": "0.6,10.4 .5,0|~-.2,.5 3.4,-.2 5.7,2 4.6,5 .7,6",
"Q": "~3.6,-.1 1.2,1.4 .1,5 1.2,8.9 3.6,10.1 6,8.7 6.9,5 5.8,1.3 3.2,-.1|4.2,7.4 7.2,11",
"R": "0.6,10.2 .5,0|~-.2,.5 3.4,-.2 5.5,1.9 4.4,4.6 .7,5.4|2.6,5.2 6.2,10.2",
"S": "~5.5,1.3 3.6,-.2 1,.9 .9,3.4 3.2,4.8 5.4,6.6 4.9,9.2 2.6,10.2 0,8.8",
"T": "-.2,.5 6.6,0|3.2,.3 3.4,10.3",
"U": "~0.4,0 .2,5 .8,8.8 3,10.1 5.2,8.8 5.9,5 5.9,-.2",
"V": "0,0 3.1,10.1 6.2,-.3",
"W": "0,0 1.9,10 4.3,3 6.5,10 8.8,-.3",
"X": "0.2,0 5.9,10.2|5.8,-.2 0,10.1",
"Y": "0,0 3,5|6,-.3 1.9,10.4",
"Z": "0.3,.4 5.7,0 .1,9.9 6.2,9.6",
"0": "~3,0 .9,1.6 .1,5 .9,8.7 3,10 5,8.5 5.7,5 4.9,1.4 2.8,0",
"1": "0,2.2 2,0 2.1,10",
"2": "~0.2,2.2 1.6,.2 4,.2 5,2.4 3.6,5.6 .1,9.9|.1,9.9 5.8,9.6",
"3": "~0.3,1.2 2.6,-.1 4.8,1.6 4,4 1.8,4.8|~1.8,4.8 4.8,5.4 5.2,8.2 3,10.1 0,9",
"4": "3.7,0 0,6.6 6,6.3|4.3,3.6 4.3,10.2",
"5": "5.2,.1 1,.3 .6,4.4|~.6,4.4 3.4,3.8 5.4,6.2 4.4,9.2 2.2,10.1 0,9",
"6": "~4.6,0 1.8,2.4 .2,6 .9,9.2 3,10.1 5.1,8.6 4.6,5.9 2.4,5.2 .5,7",
"7": "0,.4 5.6,.1 1.9,10.2",
"8": "~2.9,4.6 .8,3 1.2,.8 3,0 4.8,1 4.6,3.2 2.6,4.8 .4,6.6 .6,9.2 2.9,10.1 5.2,9 5.2,6.6 2.9,4.6",
"9": "~5,2.6 3.4,0 1,.8 .3,3.2 1.8,5.2 4,4.6 5,2.6|5.1,1.6 4.2,10.2",
".": "0.4,9.7 .7,10", ",": "0.9,9.4 .1,11.8", "'": "0.6,-.3 .3,2.6", '"': "0.5,-.3 .3,2.6|2.6,-.4 2.4,2.5",
":": "0.5,3.8 .7,4.1|0.5,9.4 .7,9.7", ";": "0.8,3.8 1,4.1|0.9,9.2 .1,11.6", "-": "0,5.5 3.6,5.2",
"!": "0.7,-.3 .5,6.8|.5,9.7 .7,10", "?": "~0,1.8 1.8,-.1 4.2,.8 4,3.4 2,5 1.9,7|1.8,9.7 2,10",
"&": "~6.4,9.9 3.4,6.6 1.3,2.6 2.2,.2 4,.8 3.4,3.4 .8,6 .3,8.6 2.2,10.1 4.8,8.6 6.3,5.6",
"(": "~2.4,-.8 .6,2 .2,5.4 .8,8.6 2.6,11.2", ")": "~0.2,-.8 2,2 2.4,5.4 1.8,8.6 0,11.2",
"/": "4.4,-.4 0,10.8", "+": "0,5.6 5,5.3|2.4,3 2.6,8", "#": "2,1 1,9.4|4.8,.8 3.8,9.2|0,3.6 6.2,3.3|-.2,6.9 5.8,6.6",
}
def curve(p):
    q, out = [p[0]] + p + [p[-1]], []
    for i in range(1, len(q) - 2):
        a, b, c, d = q[i - 1:i + 3]
        for k in range(12):
            t = k / 12
            out.append(tuple(.5 * (2 * b[j] + (c[j] - a[j]) * t + (2 * a[j] - 5 * b[j] + 4 * c[j] - d[j]) * t * t + (3 * b[j] - a[j] - 3 * c[j] + d[j]) * t ** 3) for j in (0, 1)))
    return out + [p[-1]]
def glyph(spec, cap, pen, aspect=.92, slant=.09):
    lines = []
    for st in spec.split("|"):
        sm = st[0] == "~"
        p = [tuple(map(float, q.split(","))) for q in st.lstrip("~").split()]
        p = curve(p) if sm else p
        lines.append([((x * aspect + (10 - y) * slant) * cap / 10, (y + 1) * cap / 10) for x, y in p])
    x0 = min(x for l in lines for x, _ in l); x1 = max(x for l in lines for x, _ in l)
    w = math.ceil(x1 - x0 + pen + 1); h = math.ceil(cap * 1.32 + pen)
    im = Image.new("L", (w * SS, h * SS)); d = ImageDraw.Draw(im); r = pen * SS / 2
    for l in lines:
        l = [((x - x0 + pen / 2 + .5) * SS, (y + pen / 2) * SS) for x, y in l]
        d.line(l, fill=255, width=round(2 * r))
        for x, y in l: d.ellipse([x - r, y - r, x + r, y + r], fill=255)
    return im.resize((w, h), Image.BOX).point(lambda v: 255 if v > 118 else 0).convert("1")

out = open(sys.argv[1], "w")
chars = "".join(sorted(G))
out.write('static const char handChars[] = "%s";\n' % chars.replace("\\", "\\\\").replace('"', '\\"'))
arr = lambda n, t, v: out.write(f"static const {t} {n}[] = {{{','.join(map(str, v))}}};\n")
spec = Image.new("1", (900, 260), 1); sy = 8
for name, cap, pen in (("Big", 25, 3.6), ("Small", 17, 2.5)):
    data, at, ws, sx = b"", [], [], 8
    for c in chars:
        g = glyph(G[c], cap, pen); at.append(len(data)); ws.append(g.width); data += g.tobytes(); h = g.height
        if sx + g.width > 890: sx = 8; sy += h + 4
        spec.paste(0, (sx, sy), g); sx += g.width + 3
    sy += h + 10
    out.write(f"#define HAND_{name.upper()}_H {h}\n")
    arr(f"hand{name}Bits", "unsigned char", data); arr(f"hand{name}At", "unsigned short", at); arr(f"hand{name}W", "unsigned char", ws)
if len(sys.argv) > 2: spec.save(sys.argv[2])

# the hub: a plastic ring with six drive teeth, round the deck's three-pronged spindle
N = 80; c = N / 2 * SS
im = Image.new("L", (N * SS, N * SS)); d = ImageDraw.Draw(im)
def disc(r, f): d.ellipse([c - r * SS, c - r * SS, c + r * SS, c + r * SS], fill=f)
def bar(a, r0, r1, w, f):
    a = math.radians(a); u, v = math.cos(a), math.sin(a); w /= 2
    d.polygon([(c + (r * u - s * w * v) * SS, c + (r * v + s * w * u) * SS) for r, s in ((r0, 1), (r1, 1), (r1, -1), (r0, -1))], fill=f)
disc(39, 255); disc(36.5, 0); disc(34.5, 255); disc(22, 0)
for i in range(6): bar(i * 60 + 12, 15, 25, 6, 255)
disc(9, 255)
for i in range(3): bar(i * 120 + 42, 0, 14, 5, 255)
disc(3.5, 0)
out.write(f"#define HUB_N {N}\n"); arr("hubBits", "unsigned char", im.resize((N, N), Image.BOX).point(lambda v: 255 if v > 127 else 0).convert("1").tobytes())
