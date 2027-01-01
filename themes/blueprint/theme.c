// Blueprint: white lines on a dark ground. The book is drawn in two views, front and edge;
// a chain dimension under the cover gives the part read and the part left, and the read
// pages are hatched in the edge view. The title block holds the book's name and the menu.
#define THEME_BOOKS 1
#define THEME_COVER_H 304
#include "theme.h"

#define SX 6             // the sheet, inside its unexposed white margin
#define SY 42
#define SW (W - 2 * SX)
#define SH (H - SY - 6)
#define BAND 24          // border zones
#define FX (SX + BAND)   // the drawing frame
#define FY (SY + BAND)
#define FW (W - 2 * FX)
#define FB (H - 6 - 10)  // its bottom
#define TB_Y 508         // title block
#define NAME_H 128
#define ROW_H ((FB - TB_Y - NAME_H) / 2)
#define OX ((W - 474) / 2)  // drawn for the 474 px a Picco leaves apps; wider screens share out the rest
#define CX (78 + OX)     // front view
#define CY 98
#define CW 204
#define EX (336 + OX)    // edge view
#define EW 84

// The menu cells, as drawn for a frame 414 px wide.
static const short cellX[MENU_N] = {0, 230, 0, 110, 284};
static const short cellW[MENU_N] = {230, 0, 110, 174, 0};  // 0: to the frame

static int cell_y(int i) { return TB_Y + NAME_H + (i >= 2 ? ROW_H : 0); }
static int cell_x(int i) { return cellX[i] * FW / 414; }
static int cell_w(int i) { return (cellW[i] ? (cellX[i] + cellW[i]) * FW / 414 : FW) - cell_x(i); }

static void layout(void) {
  if (bookCount) zone_book(0, SY, W, TB_Y + NAME_H - SY, 0);
  for (int i = 0; i < MENU_N; i++) zone_dest(FX + cell_x(i), cell_y(i), cell_w(i), ROW_H, menuDest[i]);
}

static void hline(int x, int y, int w) { dsn_fill(x, y, w, 1, DSN_WHITE); }
static void vline(int x, int y, int h) { dsn_fill(x, y, 1, h, DSN_WHITE); }
// Dash pattern: long, gap, short, gap (a centre line), or even dashes when s is 0.
static void dashes(int x, int y, int len, int vertical, int l, int s) {
  for (int p = 0, k = 0; p < len; k++) {
    int d = s && (k & 1) ? s : l;
    if (d > len - p) d = len - p;
    if (vertical) vline(x, y + p, d); else hline(x + p, y, d);
    p += d + 5;
  }
}
static void arrow(int x, int y, int dir) { dsn_triangle(x, y, x - dir * 11, y - 4, x - dir * 11, y + 4, DSN_WHITE); }

// A dimension from x0 to x1, its value below the line. Arrows go outside when it is narrow.
static void dimension(int x0, int x1, int y, int v, const char *what) {
  char t[16];
  percent_text(t, v);
  int n = slen(t);
  t[n++] = ' ';
  do t[n++] = *what; while (*what++);
  const int in = x1 - x0 >= 28;
  hline(x0 - (in ? 0 : 20), y, x1 - x0 + (in ? 0 : 40));
  arrow(x0, y, in ? -1 : 1);
  arrow(x1, y, in ? 1 : -1);
  text((x0 + x1) / 2 - 60, y + 9, 121, LH_SMALL, t, DSN_FONT_SMALL, DSN_ALIGN_CENTER, 1, DSN_TEXT_BOLD | DSN_TEXT_INVERTED);
}

static void border(void) {
  dsn_fill(SX, SY, SW, SH, DSN_BLACK);
  dsn_stroke(FX, FY, FW, FB - FY, DSN_WHITE, 3, 0, 0);
  char t[2] = {0, 0};
  for (int i = 0; i < 4; i++) {
    const int x = FX + FW * i / 4, y = FY + (FB - FY) * i / 4, zw = FW / 4, zh = (FB - FY) / 4;
    if (i) {
      vline(x, SY, BAND);
      hline(SX, y, BAND);
      hline(FX + FW, y, BAND);
    }
    t[0] = (char)('4' - i);
    text(x, SY + (BAND - LH_SMALL) / 2, zw, LH_SMALL, t, DSN_FONT_SMALL, DSN_ALIGN_CENTER, 1, DSN_TEXT_INVERTED);
    t[0] = (char)('D' - i);
    text(SX, y + (zh - LH_SMALL) / 2, BAND, LH_SMALL, t, DSN_FONT_SMALL, DSN_ALIGN_CENTER, 1, DSN_TEXT_INVERTED);
    text(FX + FW, y + (zh - LH_SMALL) / 2, BAND, LH_SMALL, t, DSN_FONT_SMALL, DSN_ALIGN_CENTER, 1, DSN_TEXT_INVERTED);
  }
}

static void views(void) {
  const int ch = THEME_COVER_H, pct = bookCount ? books[0].percent : -1;
  dashes(CX + CW / 2, CY - 22, ch + 44, 1, 22, 5);  // centre lines
  dashes(CX - 22, CY + ch / 2, CW + 44, 0, 22, 5);
  if (!bookCount) {  // phantom outline: the part is not there
    dashes(CX, CY, CW, 0, 14, 0); dashes(CX, CY + ch, CW, 0, 14, 0);
    dashes(CX, CY, ch, 1, 14, 0); dashes(CX + CW, CY, ch, 1, 14, 0);
    dashes(EX, CY, EW, 0, 14, 0); dashes(EX, CY + ch, EW, 0, 14, 0);
    dashes(EX, CY, ch, 1, 14, 0); dashes(EX + EW, CY, ch, 1, 14, 0);
    return;
  }
  dashes(CX + CW + 8, CY, EX - CX - CW - 14, 0, 7, 0);  // projection between the views
  dashes(CX + CW + 8, CY + ch - 1, EX - CX - CW - 14, 0, 7, 0);
  if (!draw_cover(0, CX, CY, CW, ch)) {
    dsn_fill(CX, CY, CW, ch, DSN_BLACK);
    dsn_line(CX, CY, CX + CW, CY + ch, 1, DSN_WHITE);
    dsn_line(CX + CW, CY, CX, CY + ch, 1, DSN_WHITE);
  }
  dsn_stroke(CX - 3, CY - 3, CW + 6, ch + 6, DSN_WHITE, 3, 0, 0);
  // edge view: two boards and the page block, set back from them
  const int px = EX + 8, pw = EW - 16, py = CY + 7, ph = ch - 14, read = pct > 0 ? pw * pct / 100 : 0;
  dsn_fill(EX, CY - 3, 6, ch + 6, DSN_WHITE);
  dsn_fill(EX + EW - 6, CY - 3, 6, ch + 6, DSN_WHITE);
  dsn_stroke(EX + 5, py, EW - 10, ph, DSN_WHITE, 1, 0, 0);
  for (int x = px + 4; x < px + pw; x += 6) if (x > px + read) vline(x, py, ph);
  if (read) {
    dsn_set_clip(px - 2, py, read + 2, ph);
    for (int y = py; y < py + ph + pw; y += 10) dsn_line(px - 2, y, px - 2 + pw, y - pw, 1, DSN_WHITE);
    dsn_set_clip(0, 0, -1, 0);
    dsn_fill(px + read, py, 2, ph, DSN_WHITE);
  }
  if (pct < 0) return;
  const int y = CY + ch + 42, x = CX + CW * pct / 100;
  vline(CX, CY + ch + 8, 41);
  vline(CX + CW, CY + ch + 8, 41);
  vline(x, CY + ch + 8, 41);
  if (pct > 0) dimension(CX, x, y, pct, "read");
  if (pct < 100) dimension(x, CX + CW, y, 100 - pct, "left");
}

static void title_block(void) {
  const int on = bookCount && sel == 0;
  dsn_fill(FX, TB_Y, FW, FB - TB_Y, DSN_BLACK);
  dsn_stroke(FX, TB_Y, FW, FB - TB_Y, DSN_WHITE, 3, 0, 0);
  if (on) dsn_fill(FX, TB_Y, FW, NAME_H, DSN_WHITE);
  const int inv = on ? 0 : DSN_TEXT_INVERTED, tx = FX + 14, tw = FW - 28;
  if (bookCount) {
    const int n = wrap(books[0].title, tw, 3, DSN_FONT_BODY, DSN_TEXT_BOLD), hh = n * LH_BODY + 4 + LH_SMALL;
    const int y = text_lines(tx, TB_Y + (NAME_H - hh) / 2, tw, books[0].title, DSN_FONT_BODY, DSN_ALIGN_LEFT, 3, DSN_TEXT_BOLD | inv, 0);
    text(tx, y + 4, tw, LH_SMALL, books[0].author, DSN_FONT_SMALL, DSN_ALIGN_LEFT, 1, inv);
  } else {
    text(tx, TB_Y, tw, NAME_H, "No open book", DSN_FONT_BODY, DSN_ALIGN_LEFT, 1, DSN_TEXT_BOLD | inv);
  }
  for (int i = 0; i < MENU_N; i++) {
    const int x = FX + cell_x(i), y = cell_y(i), w = cell_w(i), f = sel == i + bookCount;
    dsn_stroke(x, y, w, ROW_H, DSN_WHITE, 2, 0, 0);
    if (f) dsn_fill(x, y, w, ROW_H, DSN_WHITE);
    text(x + 14, y, w - 16, ROW_H, menuLabel[i], DSN_FONT_BODY, DSN_ALIGN_LEFT, 1, f ? 0 : DSN_TEXT_INVERTED);
  }
}

static void paint(void) {
  draw_battery();
  border();
  views();
  title_block();
}
