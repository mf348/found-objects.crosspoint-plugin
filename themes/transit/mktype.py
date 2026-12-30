# mktype.py <font.ttf> <out.h>: station names as 1-bit bitmaps (apps only get the reader's 12pt fonts).
from PIL import Image, ImageDraw, ImageFont
import sys
f = ImageFont.truetype(sys.argv[1], 27)
words = ["Browse Files", "Library", "Plugins", "File Transfer", "Settings"]
o = open(sys.argv[2], "w")
o.write("#define TYPE_H 36\n")
ws = []
for i, w in enumerate(words):
    n = int(f.getlength(w)) + 2
    im = Image.new("1", (n, 36)); ImageDraw.Draw(im).text((0, 27), w, font=f, fill=1, anchor="ls")
    o.write(f"static const unsigned char type{i}[] = {{{','.join(map(str, im.tobytes()))}}};\n"); ws.append(n)
o.write("static const unsigned char *const typeBits[] = {type0, type1, type2, type3, type4};\n")
o.write("static const short typeW[] = {%s};\n" % ",".join(map(str, ws)))
