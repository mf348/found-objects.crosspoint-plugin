// Boarding Pass: the current book is the trip; the menu is a strip of five coupons past the perforation.
#define THEME_BOOKS 1
#define THEME_COVER_H 232
#include "theme.h"
#include "type.h"

#define L 10           // ticket edges
#define R (W - 10)
#define T 42
#define B (H - 10)
#define PERF (W - 172) // main perforation
#define BAND 46
#define PAD 16
#define COVER_W 152
#define COVER_Y (T + BAND + 16)

static int couponH;

static void layout(void) {
  couponH = (B - T - BAND) / MENU_N;
  if (bookCount) zone_book(0, T, PERF, B - T, 0);
  for (int i = 0; i < MENU_N; i++) zone_dest(PERF, T + BAND + i * couponH, W - PERF, couponH, menuDest[i]);
}

static void art(int x, int y, const Art *a, int color) {
  dsn_bitmap(x, y, a->w, a->h, a->bits, (a->w + 7) / 8 * a->h, a->w, a->h, DSN_BITMAP_BW, DSN_BITMAP_CENTER, color, 0);
}
static void disc(int x, int y, int r, int color) { dsn_fill_round(x - r, y - r, 2 * r, 2 * r, color, r, DSN_CORNERS_ALL); }

static int big_number(int x, int y, int v) {
  char t[8];
  percent_text(t, v);
  for (int i = 0; t[i]; i++) {
    const Art *a = &digit[t[i] == '%' ? 10 : t[i] - '0'];
    art(x, y, a, DSN_BLACK);
    x += a->w - 1;
  }
  return x;
}

static void label(int x, int y, int w, const char *s) { text(x, y, w, LH_SMALL, s, DSN_FONT_SMALL, DSN_ALIGN_LEFT, 1, 0); }

static void pass(void) {
  const int x = L + PAD, w = PERF - PAD - 6 - x, fx = x + COVER_W + 12, end = COVER_Y + THEME_COVER_H;
  const Book *b = bookCount ? &books[0] : 0;
  art(x, T + (BAND - heading.h) / 2, &heading, DSN_WHITE);
  if (b) draw_cover_or_binding(0, x, COVER_Y, COVER_W, THEME_COVER_H);
  else dsn_fill(x, COVER_Y, COVER_W, THEME_COVER_H, DSN_WHITE);
  dsn_stroke(x, COVER_Y, COVER_W, THEME_COVER_H, DSN_BLACK, 2, 0, 0);
  const int pct = b ? b->percent : -1;
  if (pct >= 0) {
    label(fx, COVER_Y - 4, PERF - fx - 6, "Read");
    big_number(fx, COVER_Y + LH_SMALL, pct);
    label(fx, COVER_Y + 84, PERF - fx - 6, "Left");
    big_number(fx, COVER_Y + 88 + LH_SMALL, 100 - pct);
  }
  // the route, with the aircraft as far along as the reader
  const int ry = end + 40, x0 = x + 8, x1 = x + w - 8;
  for (int k = x0 + 14; k < x1 - 10; k += 12) dsn_fill(k, ry - 1, 6, 3, DSN_BLACK);
  const int nose = x0 + 12, px = nose + (x1 - 12 - plane.w - nose) * pct / 100;
  if (pct >= 0) dsn_fill(x0, ry - 3, px - x0, 6, DSN_BLACK);
  disc(x0, ry, 8, DSN_BLACK);
  disc(x1, ry, 8, DSN_BLACK);
  disc(x1, ry, 4, DSN_WHITE);
  if (pct >= 0) {
    dsn_fill(px, ry - 8, plane.w + 4, 16, DSN_WHITE);
    art(px, ry - plane.h / 2, &plane, DSN_BLACK);
  }
  int y = ry + 34;
  if (!b) {
    text(x + 8, COVER_Y, COVER_W - 16, THEME_COVER_H, "No open book", DSN_FONT_BODY, DSN_ALIGN_CENTER, 2, DSN_TEXT_BOLD);
    for (int i = 0; i < 2; i++, y += 72) {  // a blank pass
      label(x, y, w, i ? "Author" : "Title");
      dsn_fill(x, y + 54, w, 2, DSN_BLACK);
    }
    return;
  }
  label(x, y, w, "Title");
  y = text_lines(x, y + LH_SMALL, w, b->title, DSN_FONT_BODY, DSN_ALIGN_LEFT, 4, DSN_TEXT_BOLD, 0) + 8;
  if (b->author[0]) {
    label(x, y, w, "Author");
    y = text_lines(x, y + LH_SMALL, w, b->author, DSN_FONT_BODY, DSN_ALIGN_LEFT, 1, DSN_TEXT_BOLD, 0);
  }
  // barcode, different for every book
  const int by = y + 18 > B - 126 ? y + 18 : B - 126;
  unsigned h = hash(b->path);
  for (int k = x; k < x + w - 6;) {
    h = h * 1664525u + 1013904223u;
    const int bar = 2 + (int)(h >> 29) % 3 * 2, gap = 2 + (int)(h >> 25 & 3);
    dsn_fill(k, by, bar, B - 18 - by, DSN_BLACK);
    k += bar + gap;
  }
}

static void paint(void) {
  draw_battery();
  dsn_fill(L, T, R - L, BAND, DSN_BLACK);
  dsn_stroke(L, T, R - L, B - T, DSN_BLACK, 3, 0, 0);
  if (bookCount && sel == 0) dsn_stroke(L, T, PERF - L - 8, B - T, DSN_BLACK, 8, 0, 0);
  pass();
  for (int i = 0; i < MENU_N; i++) {
    const int y = T + BAND + i * couponH, on = sel == i + bookCount, bottom = i == MENU_N - 1 ? B : y + couponH;
    if (on) dsn_fill(PERF, i ? y : y + 3, R - PERF, bottom - (i ? y : y + 3), DSN_BLACK);
    const int n = couponWord[i][1].w ? 2 : 1;
    for (int j = 0; j < n; j++) art(PERF + 20, y + (couponH - n * 34) / 2 + j * 34, &couponWord[i][j], on ? DSN_WHITE : DSN_BLACK);
  }
  for (int i = 1; i < MENU_N; i++)
    for (int k = PERF + 12; k < R - 6; k += 12) dsn_fill(k, T + BAND + i * couponH - 1, 6, 3, DSN_BLACK);
  // punched holes and the two notches where the strip tears off
  for (int y = T + 22; y < B - 16; y += 14) { disc(PERF, y, 5, DSN_WHITE); disc(PERF, y, 3, DSN_BLACK); }
  for (int e = 0; e < 2; e++) {
    const int y = e ? B : T;
    disc(PERF, y, 15, DSN_BLACK);
    disc(PERF, y, 12, DSN_WHITE);
    dsn_fill(PERF - 16, e ? B : T - 16, 32, 16, DSN_WHITE);
  }
}
