// Bookshelf: the five latest books as spines on a shelf. No covers, so it opens at once.
#define THEME_BOOKS 5
#include "theme.h"

#define M 20
#define BOARD_Y 376
#define MENU_Y 404
#define ROW_H 60
#define ROW_STEP 68
#define BAND 26

static int slot;

static void layout(void) {
  slot = (W - 2 * M) / THEME_BOOKS;
  for (int i = 0; i < bookCount; i++) zone_book(M + i * slot, 50, slot, BOARD_Y - 50, i);
  for (int i = 0; i < MENU_N; i++) zone_dest(M, MENU_Y + i * ROW_STEP, W - 2 * M, ROW_STEP, menuDest[i]);
}

static void spine(int i, int style, unsigned h) {
  const int height = 256 + (int)((h >> 8) % 5) * 9, thin = (int)((h >> 16) % 3) * 3, lift = sel == i ? 16 : 0;
  const int x = M + i * slot + thin / 2, w = slot - 2 - thin, y = BOARD_Y - height - lift, tail = y + height - BAND;
  int ink = 0;
  if (style == 0) {  // black cloth, ruled bands
    dsn_fill(x, y, w, height, DSN_BLACK);
    dsn_fill(x, y + 12, w, 2, DSN_WHITE);
    dsn_fill(x, y + 18, w, 2, DSN_WHITE);
    dsn_fill(x, tail + 6, w, 2, DSN_WHITE);
    dsn_fill(x, tail + 12, w, 2, DSN_WHITE);
    ink = DSN_TEXT_INVERTED;
  } else if (style == 1) {  // paper wrapper, solid caps
    dsn_fill(x, y, w, height, DSN_WHITE);
    dsn_stroke(x, y, w, height, DSN_BLACK, 2, 0, 0);
    dsn_fill(x, y, w, 16, DSN_BLACK);
    dsn_fill(x, tail + 10, w, 16, DSN_BLACK);
  } else {  // grey cloth, pasted label
    dsn_fill(x, y, w, height, style == 2 ? DSN_LIGHT_GRAY : DSN_DARK_GRAY);
    dsn_stroke(x, y, w, height, DSN_BLACK, 2, 0, 0);
    dsn_fill(x + 7, y + BAND - 4, w - 14, height - 2 * BAND + 8, DSN_WHITE);
    dsn_stroke(x + 7, y + BAND - 4, w - 14, height - 2 * BAND + 8, DSN_BLACK, 1, 0, 0);
  }
  const int len = height - 2 * BAND - 8, ty = y + BAND + 4;
  const int two = text_width(books[i].title, DSN_FONT_BODY, DSN_TEXT_BOLD) > len;
  const int aw = !two && books[i].author[0] ? LH_SMALL : 0, tw = two ? 2 * LH_BODY : LH_BODY;
  const int tx = x + (w - tw - aw) / 2;
  text_spine(tx, ty, tw, len, books[i].title, DSN_FONT_BODY, 2, DSN_TEXT_BOLD | ink);
  if (aw) text_spine(tx + tw, ty, aw, len, books[i].author, DSN_FONT_SMALL, 1, ink);
  if (lift) dsn_fill(x + 6, BOARD_Y - lift + 4, w - 12, lift - 4, DSN_DARK_GRAY);
}

static void paint(void) {
  draw_battery();
  int last = -1;
  for (int i = 0; i < bookCount; i++) {
    const unsigned h = hash(books[i].path);
    int style = (int)(h % 4);
    if (style == last) style = (style + 1) % 4;
    spine(i, last = style, h);
  }
  if (!bookCount) {
    text(M, 210, W - 2 * M, LH_BODY, "An empty shelf", DSN_FONT_BODY, DSN_ALIGN_CENTER, 1, DSN_TEXT_BOLD);
  } else if (bookCount < THEME_BOOKS) {
    const int x = M + bookCount * slot + 4;
    dsn_fill(x, BOARD_Y - 110, 6, 110, DSN_BLACK);
    dsn_fill(x, BOARD_Y - 6, 54, 6, DSN_BLACK);
  }
  dsn_fill(0, BOARD_Y, W, 10, DSN_BLACK);
  dsn_fill(0, BOARD_Y + 10, W, 8, DSN_LIGHT_GRAY);
  for (int i = 0; i < MENU_N; i++) {
    const int y = MENU_Y + i * ROW_STEP, on = sel == i + bookCount, edge = on ? 6 : 3;
    if (on) dsn_fill(M, y, W - 2 * M, ROW_H, DSN_LIGHT_GRAY);
    text(M + 12, y + (ROW_H - LH_BODY) / 2, W - 2 * M - 24, LH_BODY, menuLabel[i], DSN_FONT_BODY, DSN_ALIGN_LEFT, 1, DSN_TEXT_BOLD);
    dsn_fill(M, y + ROW_H - edge, W - 2 * M, edge, DSN_BLACK);
  }
}
