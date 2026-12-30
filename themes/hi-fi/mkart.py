# The spun-aluminium selector knob and the walnut end cheek as 1-bit dithered bitmaps (1 = ink).
import math, random, sys
from PIL import Image
random.seed(7)
def emit(out, name, im):
    im = im.convert("1")  # Floyd-Steinberg
    bits = bytes(b ^ 255 for b in im.tobytes())
    out.write(f"#define {name}_W {im.width}\n#define {name}_H {im.height}\n")
    out.write(f"static const unsigned char {name}[] = {{{','.join(map(str, bits))}}};\n")
N = 176; c = (N - 1) / 2
ring = [random.uniform(-.10, .10) for _ in range(N)]
knob = Image.new("L", (N, N), 255)
for y in range(N):
    for x in range(N):
        dx, dy = x - c, y - c; r = math.hypot(dx, dy); a = math.atan2(dy, dx)
        if r > 87: continue
        if r > 85: v = 0
        elif r > 70: v = 1 if math.sin(a * 60) > .1 else 0        # knurled grip
        elif r > 67: v = 0
        else: v = .74 + .34 * math.cos(2 * (a + .9)) + .10 * math.cos(4 * (a + .5)) + ring[int(r)]  # turned face
        knob.putpixel((x, y), int(255 * min(1, max(0, v))))
CW, CH = 24, 752
wood = Image.new("L", (CW, CH))
for y in range(CH):
    for x in range(CW):
        g = x + 5 * math.sin(y / 61) + 3 * math.sin(y / 23 + 1)
        v = .34 + .26 * math.sin(g * 1.25) + .10 * math.sin(g * 3.1 + y / 90)
        wood.putpixel((x, y), int(255 * min(1, max(0, v))))
with open(sys.argv[1], "w") as out:
    emit(out, "knob", knob); emit(out, "wood", wood)
