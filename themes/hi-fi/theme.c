// Hi-Fi: a 1970s stereo receiver. The needle on the lit dial is your place in the book,
// and the selector knob points at whatever is focused: up at the dial, or at a menu label.
#define THEME_BOOKS 1
#define THEME_COVER_H 216
#include "theme.h"
#include "art.h"

#define TOP 44          // top of the cabinet
#define GX 36           // the black glass
#define GY 66
#define GW (W - 2 * GX)
#define GH 354
#define COVER_W 144
#define KX (W / 2)      // the selector knob
#define KY 604
#define LOW 742         // Plugins has the strip below this

// The menu, clockwise from the dial at 12 o'clock: unit vectors x 1000, 60 degrees apart.
static const short dirX[6] = {0, 866, 866, 0, -866, -866};
static const short dirY[6] = {-1000, -500, 500, 1000, 500, -500};

static void layout(void) {
  if (bookCount) zone_book(0, TOP, W, GY + GH + 8 - TOP, 0);
  const int y0 = GY + GH + 8;
  zone_dest(KX, y0, W - KX, KY - y0, menuDest[0]);
  zone_dest(KX, KY, W - KX, LOW - KY, menuDest[1]);
  zone_dest(0, LOW, W, H - LOW, menuDest[2]);
  zone_dest(0, KY, KX, LOW - KY, menuDest[3]);
  zone_dest(0, y0, KX, KY - y0, menuDest[4]);
}

static void dial(void) {
  const int x0 = GX + 34, x1 = W - GX - 34, len = x1 - x0, y = GY + 50;
  for (int p = 0; p <= 100; p += 2) {
    const int x = x0 + len * p / 100, h = p % 10 ? 9 : 20;
    dsn_fill(x, y, p % 10 ? 1 : 2, h, DSN_WHITE);
    if (p % 20 == 0) {
      char n[8];
      number(n, p);
      text(x - 30, y - 6 - LH_SMALL, 61, LH_SMALL, n, DSN_FONT_SMALL, DSN_ALIGN_CENTER, 1, DSN_TEXT_INVERTED);
    }
  }
  dsn_fill(x0, y + 28, len + 2, 2, DSN_WHITE);
  if (!bookCount || books[0].percent < 0) return;
  const int nx = x0 + len * books[0].percent / 100;
  dsn_fill(nx - 5, y - 2, 12, 58, DSN_BLACK);
  dsn_fill(nx - 2, y - 2, 6, 58, DSN_WHITE);
}

static void glass(void) {
  dsn_fill(GX, GY, GW, GH, DSN_BLACK);
  dial();
  if (!bookCount) {
    text(GX, GY + 200, GW, LH_BODY, "No open book", DSN_FONT_BODY, DSN_ALIGN_CENTER, 1, DSN_TEXT_BOLD | DSN_TEXT_INVERTED);
    return;
  }
  const Book *b = &books[0];
  const int cx = GX + 18, cy = GY + GH - 18 - THEME_COVER_H, tx = cx + COVER_W + 18, tw = GX + GW - 16 - tx;
  draw_cover_or_binding(0, cx, cy, COVER_W, THEME_COVER_H);
  dsn_stroke(cx - 2, cy - 2, COVER_W + 4, THEME_COVER_H + 4, DSN_WHITE, 2, 0, 0);
  const int y = text_lines(tx, cy - 2, tw, b->title, DSN_FONT_BODY, DSN_ALIGN_LEFT, 5, DSN_TEXT_BOLD | DSN_TEXT_INVERTED, 0);
  text_lines(tx, y + 6, tw, b->author, DSN_FONT_SMALL, DSN_ALIGN_LEFT, 1, DSN_TEXT_INVERTED, 0);
  if (b->percent >= 0) {
    char p[8];
    percent_text(p, b->percent);
    text(tx, cy + THEME_COVER_H - LH_BODY + 2, tw, LH_BODY, p, DSN_FONT_BODY, DSN_ALIGN_LEFT, 1, DSN_TEXT_BOLD | DSN_TEXT_INVERTED);
  }
  if (sel == 0) dsn_stroke(GX - 6, GY - 6, GW + 12, GH + 12, DSN_BLACK, 3, 0, 0);
}

// A bar of any slope from a to b along unit vector i, `half` px either side. (dsn_line ignores
// its width on vertical lines.)
static void bar(int i, int a, int b, int half, int color) {
  const int ux = dirX[i], uy = dirY[i], ox = -uy * half / 1000, oy = ux * half / 1000;
  const int ax = KX + ux * a / 1000, ay = KY + uy * a / 1000, bx = KX + ux * b / 1000, by = KY + uy * b / 1000;
  dsn_triangle(ax - ox, ay - oy, ax + ox, ay + oy, bx + ox, by + oy, color);
  dsn_triangle(ax - ox, ay - oy, bx + ox, by + oy, bx - ox, by - oy, color);
}

// The rule is on the side that faces the knob, where the leader line meets it.
static void label(int x, int y, int w, int item, int align, int on, int top) {
  const int h = 40;
  if (on) dsn_fill(x, y, w, h, DSN_BLACK);
  else dsn_fill(x, top ? y : y + h - 2, w, 2, DSN_BLACK);
  text(x + 8, y + (h - LH_BODY) / 2, w - 16, LH_BODY, menuLabel[item], DSN_FONT_BODY, align, 1, DSN_TEXT_BOLD | (on ? DSN_TEXT_INVERTED : 0));
}

static void paint(void) {
  draw_battery();
  dsn_stroke(0, TOP, W, H - TOP, DSN_BLACK, 3, 0, 0);
  for (int s = 0; s < 2; s++) {
    dsn_bitmap(s ? W - wood_W : 0, TOP, wood_W, wood_H, wood, sizeof wood, wood_W, wood_H, DSN_BITMAP_BW, DSN_BITMAP_CENTER, DSN_BLACK, 0);
    dsn_fill(s ? W - wood_W - 2 : wood_W, TOP, 2, H - TOP, DSN_BLACK);
  }
  glass();
  const int pos = bookCount ? sel : sel + 1;  // 0 is the dial
  const int lx = 36, lw = 188, rx = W - lx - lw, up = 462, down = 700;
  label(rx, up, lw, 0, DSN_ALIGN_RIGHT, pos == 1, 0);
  label(rx, down, lw, 1, DSN_ALIGN_RIGHT, pos == 2, 1);
  label(KX - 60, 744, 120, 2, DSN_ALIGN_CENTER, pos == 3, 1);
  label(lx, down, lw, 3, DSN_ALIGN_LEFT, pos == 4, 1);
  label(lx, up, lw, 4, DSN_ALIGN_LEFT, pos == 5, 0);
  for (int i = 0; i < 6; i++)
    if (dirX[i]) {  // out from the detent, then to the label's rule
      const int x = KX + dirX[i] * 116 / 1000, y = KY + dirY[i] * 116 / 1000;
      bar(i, 94, 116, 2, DSN_BLACK);
      if (dirY[i] < 0) dsn_fill(x - 1, up + 40, 2, y - up - 40, DSN_BLACK);
      else dsn_fill(x - 1, y, 2, down - y, DSN_BLACK);
    } else if (i) dsn_fill(KX - 1, KY + 94, 2, 744 - KY - 94, DSN_BLACK);
    else dsn_fill(KX - 1, GY + GH + 6, 2, KY - 94 - GY - GH - 6, DSN_BLACK);
  dsn_bitmap(KX - knob_W / 2, KY - knob_H / 2, knob_W, knob_H, knob, sizeof knob, knob_W, knob_H, DSN_BITMAP_BW, DSN_BITMAP_CENTER, DSN_BLACK, 0);
  bar(pos, 20, 82, 7, DSN_WHITE);
  bar(pos, 20, 82, 4, DSN_BLACK);
}
