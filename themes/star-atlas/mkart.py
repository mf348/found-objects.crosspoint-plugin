# Engraved art for the Star Atlas as 1-bit bitmaps (set bits print white on the black plate):
# a real north polar sky chart, the book stars by magnitude, and the five margin diagrams.
# usage: mkart.py <NotoSerif-Bold.ttf> <art.h>
import math, random, sys
from PIL import Image, ImageDraw, ImageFont
S = 4
random.seed(7)
N, C, OUT, IN = 448, 224, 222, 197
SKY = 194  # radius of the sky; its rim is declination -20
STARS = """2.53,89.3,2.0;18.62,38.8,0;5.28,46,.1;14.26,19.2,0;20.69,45.3,1.2;19.85,8.9,.8;5.92,7.4,.5;5.24,-8.2,.1;5.42,6.3,1.6;5.8,-9.7,2.1
5.68,-1.9,1.8;5.6,-1.2,1.7;5.53,-.3,2.2;6.75,-16.7,-1.5;7.65,5.2,.4;7.76,28,1.1;7.58,31.9,1.6;10.14,12,1.4;13.42,-11.2,1;4.6,16.5,.9
11.06,61.8,1.8;11.03,56.4,2.4;11.9,53.7,2.4;12.26,57,3.3;12.9,56,1.8;13.4,54.9,2.2;13.79,49.3,1.9;.68,56.5,2.2;.15,59.1,2.3;.95,60.7,2.5
1.43,60.2,2.7;1.91,63.7,3.4;.14,29.1,2.1;1.16,35.6,2.1;2.07,42.3,2.1;23.08,15.2,2.5;23.06,28.1,2.4;.22,15.2,2.8;21.74,9.9,2.4;2.12,23.5,2
3.41,49.9,1.8;3.14,41,2.1;3.79,24.1,2.9;5.44,28.6,1.7;5.99,44.9,1.9;6.63,16.4,1.9;11.82,14.6,2.1;10.33,19.8,2.1;9.46,-8.7,2;12.93,38.3,2.9
14.75,27.1,2.4;15.58,26.7,2.2;16.5,21.5,2.8;17.58,12.6,2.1;17.94,51.5,2.2;17.51,52.3,2.8;14.07,64.4,3.7;14.85,74.2,2.1;15.35,71.8,3;20.37,40.3,2.2
20.77,34,2.5;19.51,28,3.1;19.75,45.1,2.9;21.31,62.6,2.5;18.98,32.7,3.2;18.83,33.4,3.5;19.77,10.6,2.7;6.38,-18,2;15.28,-9.4,2.6;.73,-18,2
3.04,4.1,2.5;1.91,20.8,2.6;15.74,6.4,2.6;13.04,11,2.8;12.69,-1.4,2.7;6.38,22.5,2.9;21.53,-5.6,2.9;22.1,-.3,2.9;21.78,-16.1,2.9"""

def polar(r, deg, c=C):
    a = math.radians(deg)
    return c + r * math.cos(a), c - r * math.sin(a)
def sky(ra_deg, dec):
    return polar((90 - dec) / 110 * SKY, ra_deg - 90)
def big(n): 
    im = Image.new("L", (n * S, n * S)); return im, ImageDraw.Draw(im)
def small(im, n):
    return im.resize((n, n), Image.BOX).point(lambda v: 255 if v > 120 else 0).convert("1")
def sc(pts): return [(x * S, y * S) for x, y in pts]
def disc(d, x, y, r, fill=255): d.ellipse([(x - r) * S, (y - r) * S, (x + r) * S, (y + r) * S], fill=fill)
def circ(d, x, y, r, w, fill=255):
    d.ellipse([(x - r) * S, (y - r) * S, (x + r) * S, (y + r) * S], outline=fill, width=int(w * S))
def rays(d, x, y, n, ro, ri, fill=255, turn=90):
    p = []
    for i in range(2 * n):
        a = math.radians(turn + i * 180 / n); r = ri if i & 1 else ro
        p.append((x + r * math.cos(a), y - r * math.sin(a)))
    d.polygon(sc(p), fill=fill)

def chart():
    im, d = big(N)
    circ(d, C, C, OUT, 1.5)
    circ(d, C, C, OUT - 7, 1)
    for i in range(0, 360, 5):  # the degree scale: 5 degree bars, alternately filled
        if i // 5 % 2:
            d.polygon(sc([polar(OUT, i), polar(OUT, i + 2.5), polar(OUT, i + 5), polar(OUT - 7, i + 5), polar(OUT - 7, i + 2.5), polar(OUT - 7, i)]), fill=255)
    circ(d, C, C, IN, 2)
    out = small(im, N); px = out.load()
    roman = "XXIV I II III IV V VI VII VIII IX X XI XII XIII XIV XV XVI XVII XVIII XIX XX XXI XXII XXIII".split()
    f = ImageFont.truetype(sys.argv[1], 12 * S)
    for h, t in enumerate(roman):
        w = int(f.getlength(t)) + 8
        g = Image.new("L", (w, 16 * S)); ImageDraw.Draw(g).text((w / 2, 8 * S), t, font=f, fill=255, anchor="mm")
        deg = h * 15 - 90
        g = g.rotate(deg - 90, expand=True, resample=Image.BICUBIC)
        x, y = polar((IN + OUT - 7) / 2 + .5, deg)
        g = g.resize((g.width // S, g.height // S), Image.BOX).point(lambda v: 255 if v > 110 else 0).convert("1")
        out.paste(1, (round(x - g.width / 2), round(y - g.height / 2)), g)
    def dot(x, y):
        x, y = round(x), round(y)
        if math.hypot(x - C, y - C) < IN - 3: px[x, y] = 255
    # graticule: declination circles every 30 degrees, hour lines every two hours
    for dec in (60, 30, 0):
        r = (90 - dec) / 110 * SKY; n = int(2 * math.pi * r / (3 if dec == 0 else 5))
        for i in range(n): dot(*polar(r, i * 360 / n))
    for h in range(0, 24, 2):
        r = 20
        while r < SKY: dot(*polar(r, h * 15 + 90)); r += 5
    e = math.radians(23.44)
    for i in range(1440):  # the ecliptic, dashed
        if i % 24 < 16:
            l = math.radians(i / 4)
            x, y = sky(math.degrees(math.atan2(math.cos(e) * math.sin(l), math.cos(l))), math.degrees(math.asin(math.sin(e) * math.sin(l))))
            dot(x, y)
    # the Milky Way, stippled about the galactic equator
    ag, dg, l0 = math.radians(192.86), math.radians(27.13), math.radians(122.93)
    used = []
    for _ in range(9000):
        l, b = math.radians(random.uniform(0, 360)), math.radians(random.gauss(0, 5.5))
        dec = math.asin(math.sin(b) * math.sin(dg) + math.cos(b) * math.cos(dg) * math.cos(l0 - l))
        ra = ag + math.atan2(math.cos(b) * math.sin(l0 - l), math.sin(b) * math.cos(dg) - math.cos(b) * math.sin(dg) * math.cos(l0 - l))
        x, y = sky(math.degrees(ra), math.degrees(dec))
        if math.degrees(dec) < -19 or any(abs(x - u) < 3.2 and abs(y - v) < 3.2 for u, v in used): continue
        used.append((x, y)); dot(x, y)
        if len(used) > 1500: break
    im, d = big(N)
    for s in STARS.replace("\n", ";").split(";"):
        ra, dec, mag = map(float, s.split(","))
        x, y = sky(ra * 15, dec); disc(d, x, y, max(1.1, 3.1 - .6 * mag))
    out.paste(1, (0, 0), small(im, N))
    return out

def bookstar(n, kind):
    im, d = big(n); c = n / 2
    if kind == 0:
        rays(d, c, c, 8, c * .66, c * .3, turn=112.5); rays(d, c, c, 4, c, c * .22); disc(d, c, c, c * .3, 0); disc(d, c, c, c * .16)
    else:
        rays(d, c, c, kind, c, c * .36)
    return small(im, n)

R = 76
def diagram(k):
    im, d = big(R); c = R / 2
    if k == 0:    # the Sun
        for i in range(16):
            a = i * 22.5
            if i % 2 == 0: d.polygon(sc([polar(37, a, c), polar(20, a + 9, c), polar(20, a - 9, c)]), fill=255)
            else: d.line(sc([polar(21, a, c), polar(32, a, c)]), fill=255, width=2 * S)
        disc(d, c, c, 18, 0); circ(d, c, c, 17, 2); disc(d, c, c, 11)
    elif k == 1:  # the nested spheres
        for r, a in ((13, 200), (21, 70), (29, 320), (36, 150)):
            circ(d, c, c, r, 1.4); x, y = polar(r - .7, a, c); disc(d, x, y, 5, 0); disc(d, x, y, 3.4)
        rays(d, c, c, 8, 9, 4)
    elif k == 2:  # Jupiter and its moons
        disc(d, c, c, 19)
        for y, w in ((-9, 2), (-3, 3), (5, 2), (10, 1.5)):
            d.rectangle([(c - 19) * S, (c + y) * S, (c + 19) * S, (c + y + w) * S], fill=0)
        circ(d, c, c, 19, 2)
        for x, y, r in ((5, -3, 2.2), (13, 4, 2.6), (64, -4, 3), (72, 2, 2)): disc(d, x, c + y, r)
    elif k == 3:  # a comet
        hx, hy = 20, 56
        for a, l, w in ((29, 46, 2), (37, 58, 2.2), (45, 68, 2.6), (53, 58, 2.2), (61, 46, 2)):
            x, y = hx + l * math.cos(math.radians(a)), hy - l * math.sin(math.radians(a))
            d.line(sc([(hx, hy), (x, y)]), fill=255, width=int(w * S))
        disc(d, hx, hy, 15, 0); rays(d, hx, hy, 8, 14, 7, turn=45); disc(d, hx, hy, 5, 0); disc(d, hx, hy, 2.6)
    else:         # an astrolabe's graduated dial and rule
        circ(d, c, c, 37, 1.5); circ(d, c, c, 28, 1.5)
        for i in range(36):
            d.line(sc([polar(37, i * 10, c), polar(28 if i % 3 == 0 else 32, i * 10, c)]), fill=255, width=int(1.3 * S))
        for a in (60, 240):
            d.polygon(sc([polar(34, a, c), polar(5, a + 90, c), polar(5, a - 90, c)]), fill=0)
            d.polygon(sc([polar(31, a, c), polar(4, a + 90, c), polar(4, a - 90, c)]), fill=255)
        disc(d, c, c, 6); disc(d, c, c, 2.5, 0)
    return small(im, R)

out = open(sys.argv[2], "w")
def emit(name, im): out.write(f"static const unsigned char {name}[] = {{{','.join(map(str, im.tobytes()))}}};\n")
out.write(f"#define CHART_N {N}\n#define DIAGRAM_N {R}\n")
emit("chartBits", chart())
sizes = [(48, 0), (34, 8), (32, 6), (28, 5)]
for i, (n, k) in enumerate(sizes): emit(f"star{i}", bookstar(n, k))
for k in range(5): emit(f"diagram{k}", diagram(k))
out.write("static const unsigned char *const starBits[] = {star0, star1, star2, star3};\n")
out.write("static const unsigned char starN[] = {%s};\n" % ",".join(str(n) for n, _ in sizes))
out.write("static const unsigned char *const diagramBits[] = {diagram0, diagram1, diagram2, diagram3, diagram4};\n")
