// Transit: a metro map. Line 1 is the current book, built as far as you have read; the menu is a branch
// line of five stations; the end of line 1 is the interchange for the next three books. No covers.
#define THEME_BOOKS 4
#include "theme.h"
#include "type.h"

#define TOP_Y 216    // line 1, horizontal part
#define X0 46        // its first station, and the menu branch
#define X1 (W - 30)  // line 1, vertical part
#define BEND 56      // size of a 45 degree bend
#define ROW 64       // one line of another book
#define LAST_Y 760   // the lowest line
#define GAP 22       // between parallel lines

static int others, endY, step, firstY;

static void layout(void) {
  others = bookCount > 1 ? bookCount - 1 : 0;
  endY = others ? LAST_Y - others * ROW - 38 : 746;
  step = (endY - TOP_Y - 14) / MENU_N;
  firstY = TOP_Y + 6 + step;
  if (bookCount) zone_book(0, 40, W, TOP_Y + 24 - 40, 0);
  for (int i = 0; i < MENU_N; i++) zone_dest(0, firstY + i * step - step / 2, X1 - 50, step, menuDest[i]);
  for (int i = 0; i < others; i++) zone_book(0, LAST_Y - (others - 1 - i) * ROW - 42, W, ROW, i + 1);
}

static void disc(int x, int y, int r, int color) { dsn_fill_round(x - r, y - r, 2 * r, 2 * r, color, r, DSN_CORNERS_ALL); }

// One leg, horizontal, vertical or at 45 degrees, with round ends.
static void leg(int x0, int y0, int x1, int y1, int r, int color) {
  disc(x0, y0, r, color);
  disc(x1, y1, r, color);
  const int dx = x1 - x0, dy = y1 - y0;
  if (!dy) dsn_fill(dx > 0 ? x0 : x1, y0 - r, dx > 0 ? dx : -dx, 2 * r, color);
  else if (!dx) dsn_fill(x0 - r, dy > 0 ? y0 : y1, 2 * r, dy > 0 ? dy : -dy, color);
  else for (int i = 1, n = dx > 0 ? dx : -dx; i < n; i++) disc(x0 + (dx > 0 ? i : -i), y0 + (dy > 0 ? i : -i), r, color);
}

// Line 1 by distance; a diagonal pixel counts 1.4.
#define FLAT (X1 - BEND - X0)
#define DIAG (BEND * 7 / 5)
static int length(void) { return FLAT + DIAG + endY - TOP_Y - BEND; }
static void at(int d, int *x, int *y) {
  *x = X1; *y = TOP_Y + BEND + d - FLAT - DIAG;
  if (d <= FLAT) { *x = X0 + d; *y = TOP_Y; }
  else if (d < FLAT + DIAG) { *x = X0 + FLAT + (d - FLAT) * 5 / 7; *y = TOP_Y + (d - FLAT) * 5 / 7; }
}
static void run(int d, int r, int color) {
  int x, y;
  at(d, &x, &y);
  leg(X0, TOP_Y, d < FLAT ? x : X0 + FLAT, TOP_Y, r, color);
  if (d > FLAT) leg(X0 + FLAT, TOP_Y, d < FLAT + DIAG ? x : X1, d < FLAT + DIAG ? y : TOP_Y + BEND, r, color);
  if (d > FLAT + DIAG) leg(X1, TOP_Y + BEND, X1, y, r, color);
}

static void bullet(int x, int y, int n, int on) {
  char t[4];
  number(t, n);
  disc(x, y, 18, DSN_BLACK);
  if (!on) disc(x, y, 15, DSN_WHITE);
  text(x - 18, y - LH_BODY / 2, 36, LH_BODY, t, DSN_FONT_BODY, DSN_ALIGN_CENTER, 1, DSN_TEXT_BOLD | (on ? DSN_TEXT_INVERTED : 0));
}

static void river(void) {
  const int y = firstY + step * 5 / 2, x = W / 2 - 1;
  const int up = 70;
  leg(-20, y, x, y, 13, DSN_LIGHT_GRAY);
  leg(x, y, x + up, y - up, 13, DSN_LIGHT_GRAY);
  leg(x + up, y - up, W + 20, y - up, 13, DSN_LIGHT_GRAY);
}

// Another book: its line leaves the interchange, turns left and ends at its number, the title above it.
static void other(int i) {
  const int y = LAST_Y - (others - 1 - i) * ROW, x = X1 - (others - 1 - i) * GAP, b = 30, on = sel == 1 + MENU_N + i;
  static const unsigned char outer[] = {7, 7, 7}, inner[] = {4, 4, 2}, core[] = {DSN_DARK_GRAY, DSN_WHITE, DSN_WHITE};
  for (int pass = 0; pass < 2; pass++) {
    const int r = pass ? inner[i] : outer[i], c = pass ? core[i] : DSN_BLACK;
    leg(x, endY, x, y - b, r, c);
    leg(x, y - b, x - b, y, r, c);
    leg(x - b, y, X0, y, r, c);
  }
  if (i == 1) for (int k = X0 + 30; k < x - b; k += 20) dsn_fill(k, y - 5, 10, 10, DSN_BLACK);
  if (i == 1) for (int k = endY + 24; k < y - b - 6; k += 20) dsn_fill(x - 5, k, 10, 10, DSN_BLACK);
  const int tx = X0 + 26, room = X1 - (others - 1) * GAP - 14 - tx;
  int font = DSN_FONT_BODY;  // one size for all the lines: the small one if any title needs it
  for (int k = 1; k <= others; k++) if (text_width(books[k].title, DSN_FONT_BODY, DSN_TEXT_BOLD) + 2 > room) font = DSN_FONT_SMALL;
  int tw = text_width(books[i + 1].title, font, DSN_TEXT_BOLD) + 2;
  if (tw > room) tw = room;
  if (on) dsn_fill(tx - 8, y - 12 - LH_BODY, tw + 16, LH_BODY + 2, DSN_BLACK);
  text(tx, y - 11 - LH_BODY, tw, LH_BODY, books[i + 1].title, font, DSN_ALIGN_LEFT, 1, DSN_TEXT_BOLD | (on ? DSN_TEXT_INVERTED : 0));
  bullet(X0, y, i + 2, on);
}

static void paint(void) {
  river();
  draw_battery();
  for (int i = 0; i < others; i++) other(i);

  // the menu branch
  leg(X0, TOP_Y, X0, firstY + 4 * step, 8, DSN_BLACK);
  leg(X0, TOP_Y, X0, firstY + 4 * step, 5, DSN_LIGHT_GRAY);

  // line 1: solid where read, open where not
  const int pct = bookCount ? books[0].percent : -1, len = length(), done = pct > 0 ? len * pct / 100 : 0;
  int x, y;
  for (int k = 1; k < 10; k++) {  // a stop every tenth of the book
    at(len * k / 10, &x, &y);
    if (x == X1) dsn_fill(X1 - 19, y - 3, 19, 6, DSN_BLACK);
    else if (y == TOP_Y) dsn_fill(x - 3, TOP_Y, 6, 19, DSN_BLACK);
  }
  run(len, 10, DSN_BLACK);
  run(len, 6, DSN_WHITE);
  if (done) run(done, 10, DSN_BLACK);

  // the end of the line, shared with the other books
  const int cx = X1 - (others ? others - 1 : 0) * GAP;
  dsn_fill_round(cx - 17, endY - 17, X1 - cx + 34, 34, DSN_BLACK, 17, DSN_CORNERS_ALL);
  dsn_fill_round(cx - 12, endY - 12, X1 - cx + 24, 24, DSN_WHITE, 12, DSN_CORNERS_ALL);
  disc(X0, TOP_Y, 17, DSN_BLACK);
  disc(X0, TOP_Y, 12, DSN_WHITE);

  if (pct >= 0) {  // you are here
    char p[8];
    percent_text(p, pct);
    at(done, &x, &y);
    disc(x, y, 19, DSN_BLACK);
    disc(x, y, 15, DSN_WHITE);
    disc(x, y, 9, DSN_BLACK);
    const int pw = text_width(p, DSN_FONT_BODY, DSN_TEXT_BOLD) + 20, ph = LH_BODY + 4;
    const int low = others > 1 && y > endY - 40;  // clear of the interchange
    const int side = x == X1 && !low;  // on the vertical part the plate sits to the left
    int px = x - pw / 2, py = y - 28 - ph;
    if (low) px = x - 18 - pw;
    if (side) px = x - 30 - pw, py = y - ph / 2;
    else if (!low) dsn_triangle(x - 8, py + ph - 1, x + 8, py + ph - 1, x, py + ph + 8, DSN_BLACK);
    if (side) dsn_triangle(px + pw - 1, y - 8, px + pw - 1, y + 8, px + pw + 8, y, DSN_BLACK);
    if (px < 8) px = 8;
    dsn_fill(px, py, pw, ph, DSN_BLACK);
    text(px, py + 2, pw, LH_BODY, p, DSN_FONT_BODY, DSN_ALIGN_CENTER, 1, DSN_TEXT_BOLD | DSN_TEXT_INVERTED);
  }

  if (bookCount) {
    const int on = sel == 0, tx = X0 + 32;
    bullet(X0, 66, 1, 1);
    if (on) { disc(X0, 66, 23, DSN_BLACK); disc(X0, 66, 20, DSN_WHITE); bullet(X0, 66, 1, 1); }
    const int ty = text_lines(tx, 66 - LH_BODY / 2, W - tx - 20, books[0].title, DSN_FONT_BODY, DSN_ALIGN_LEFT, 2, DSN_TEXT_BOLD, 0);
    text(tx, ty + 2, W - tx - 20, LH_SMALL, books[0].author, DSN_FONT_SMALL, DSN_ALIGN_LEFT, 1, 0);
    if (on) dsn_fill(tx, ty + LH_SMALL + 6, W - tx - 20, 4, DSN_BLACK);
  } else {
    text(28, 66 - LH_BODY / 2, W - 56, LH_BODY, "No open book", DSN_FONT_BODY, DSN_ALIGN_LEFT, 1, DSN_TEXT_BOLD);
  }

  for (int i = 0; i < MENU_N; i++) {
    const int sy = firstY + i * step, on = sel == i + (bookCount > 0), lx = X0 + 36;
    disc(X0, sy, 15, DSN_BLACK);
    disc(X0, sy, on ? 5 : 10, DSN_WHITE);
    if (on) dsn_fill(lx - 10, sy - 22, typeW[i] + 20, 44, DSN_BLACK);
    dsn_bitmap(lx, sy - 18, typeW[i], TYPE_H, typeBits[i], (typeW[i] + 7) / 8 * TYPE_H, typeW[i], TYPE_H, DSN_BITMAP_BW, DSN_BITMAP_CENTER, on ? DSN_WHITE : DSN_BLACK, 0);
  }
}
