# Fixed lettering as 1-bit bitmaps (Noto Serif Bold, OFL). mkart.py <font.ttf> <art.h>
from PIL import Image, ImageDraw, ImageFont
import sys
out = open(sys.argv[2], "w")
def line(s, w, h):  # set large, then condensed to w x h
    f = ImageFont.truetype(sys.argv[1], 300)
    b = f.getbbox(s); im = Image.new("L", (b[2] - b[0], b[3] - b[1])); ImageDraw.Draw(im).text((-b[0], -b[1]), s, font=f, fill=255)
    return im.resize((w, h), Image.LANCZOS)
def emit(name, im):
    im = im.point(lambda v: 255 * (v > 120)).convert("1")
    out.write(f"static const unsigned char {name}[] = {{{','.join(map(str, im.tobytes()))}}};\n")
    out.write(f"#define {name}_W {im.width}\n#define {name}_H {im.height}\n")
emit("mast", line("The CrossPoint", 448, 72))
emit("none", line("No open book", 400, 56))
f = ImageFont.truetype(sys.argv[1], 22)
for i, words in enumerate([["Browse", "Files"], ["Library"], ["Plugins"], ["File", "Transfer"], ["Settings"]]):
    im = Image.new("L", (100, 58)); d = ImageDraw.Draw(im); y = 29 - 13 * len(words) + 19
    for w in words: d.text((50, y), w, font=f, fill=255, anchor="ms"); y += 26
    emit(f"sec{i}", im.resize((80, 58), Image.LANCZOS))
out.write("static const unsigned char *const sec[] = {sec0, sec1, sec2, sec3, sec4};\n")
