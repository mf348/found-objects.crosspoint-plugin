# Menu words as 1-bit bitmaps: apps only get the reader's 12pt UI fonts, and a poster needs larger type.
from PIL import Image, ImageDraw, ImageFont
import glob, sys
f = ImageFont.truetype(sys.argv[1], 34)
out = open(sys.argv[2], "w")
words = ["Browse Files", "Library", "Plugins", "File Transfer", "Settings"]
out.write("#define TYPE_H 46\n")
for i, w in enumerate(words):
    width = int(f.getlength(w)) + 2
    im = Image.new("1", (width, 46)); ImageDraw.Draw(im).text((0, 34), w, font=f, fill=1, anchor="ls")
    out.write(f"static const unsigned char type{i}[] = {{{','.join(map(str, im.tobytes()))}}};\n")
    words[i] = width
out.write("static const unsigned char *const typeBits[] = {type0, type1, type2, type3, type4};\n")
out.write("static const short typeW[] = {%s};\n" % ",".join(map(str, words)))
