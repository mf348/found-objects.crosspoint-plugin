// Broadside: a black poster slab with a large cover, and a menu set in poster type.
#define THEME_BOOKS 1
#define THEME_COVER_H 300
#include "theme.h"
#include "type.h"

#define M 20
#define SLAB_Y 46
#define SLAB_H 372
#define COVER_W (180 + (W - 474) / 2)
#define ROW_Y 426
#define ROW_H 70

static void layout(void) {
  if (bookCount) zone_book(0, SLAB_Y, W, SLAB_H, 0);
  for (int i = 0; i < MENU_N; i++) zone_dest(0, ROW_Y + i * ROW_H, W, ROW_H, menuDest[i]);
}

static void paint(void) {
  draw_battery();
  dsn_fill(0, SLAB_Y, W, SLAB_H, DSN_BLACK);
  if (bookCount) {
    const Book *b = &books[0];
    const int cx = W - M - COVER_W, cy = SLAB_Y + M, tw = cx - 2 * M;
    if (sel == 0) dsn_stroke(6, SLAB_Y + 6, W - 12, SLAB_H - 12, DSN_WHITE, 2, 0, 0);
    dsn_fill(cx - 3, cy - 3, COVER_W + 6, THEME_COVER_H + 6, DSN_WHITE);
    draw_cover_or_binding(0, cx, cy, COVER_W, THEME_COVER_H);
    const int ay = text_lines(M, cy, tw, b->title, DSN_FONT_TITLE, DSN_ALIGN_LEFT, 6, DSN_TEXT_BOLD | DSN_TEXT_INVERTED, 0) + 12;
    dsn_fill(M, ay, 60, 6, DSN_WHITE);
    text_lines(M, ay + 18, tw, b->author, DSN_FONT_SMALL, DSN_ALIGN_LEFT, 2, DSN_TEXT_INVERTED, 0);
    if (b->percent >= 0) {
      char p[8];
      percent_text(p, b->percent);
      text(M, cy + THEME_COVER_H - LH_TITLE, tw, LH_TITLE, p, DSN_FONT_TITLE, DSN_ALIGN_LEFT, 1, DSN_TEXT_BOLD | DSN_TEXT_INVERTED);
      const int by = SLAB_Y + SLAB_H - 28;
      dsn_fill(M, by + 3, W - 2 * M, 2, DSN_WHITE);
      dsn_fill(M, by, (W - 2 * M) * b->percent / 100, 8, DSN_WHITE);
    }
  } else {
    text(M, SLAB_Y + 150, W - 2 * M, LH_TITLE, "No open book", DSN_FONT_TITLE, DSN_ALIGN_CENTER, 1, DSN_TEXT_BOLD | DSN_TEXT_INVERTED);
  }
  for (int i = 0; i < MENU_N; i++) {
    const int y = ROW_Y + i * ROW_H, on = sel == i + bookCount;
    if (on) dsn_fill(0, y, W, ROW_H, DSN_BLACK);
    else if (i + 1 < MENU_N) dsn_fill(M, y + ROW_H - 2, W - 2 * M, 2, DSN_BLACK);
    dsn_bitmap(M, y + (ROW_H - TYPE_H) / 2, typeW[i], TYPE_H, typeBits[i], (typeW[i] + 7) / 8 * TYPE_H, typeW[i], TYPE_H, DSN_BITMAP_BW, DSN_BITMAP_CENTER, on ? DSN_WHITE : DSN_BLACK, 0);
  }
}
