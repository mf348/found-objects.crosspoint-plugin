// Card Catalog: the current book on a ruled index card, the menu as library drawers.
#define THEME_BOOKS 1
#define THEME_COVER_H 226
#include "theme.h"

#define M 20
#define CARD_Y 60
#define CARD_H 290
#define COVER_W 136
#define DRAWER_Y 366
#define DRAWER_H 72
#define DRAWER_STEP 80

static void layout(void) {
  if (bookCount) zone_book(M, CARD_Y, W - 2 * M, CARD_H, 0);
  for (int i = 0; i < MENU_N; i++) zone_dest(M, DRAWER_Y + i * DRAWER_STEP, W - 2 * M, DRAWER_STEP, menuDest[i]);
}

static void card(void) {
  const int w = W - 2 * M;
  for (int b = 2; b >= 1; b--) {
    dsn_fill(M + b * 6, CARD_Y - b * 5, w - b * 12, 10, DSN_WHITE);
    dsn_stroke(M + b * 6, CARD_Y - b * 5, w - b * 12, 10, DSN_BLACK, 1, 0, 0);
  }
  dsn_fill(M, CARD_Y, w, CARD_H, DSN_WHITE);
  dsn_stroke(M, CARD_Y, w, CARD_H, DSN_BLACK, bookCount && sel == 0 ? 5 : 2, 0, 0);
  dsn_fill_round(W / 2 - 10, CARD_Y + CARD_H - 32, 20, 20, DSN_BLACK, 10, DSN_CORNERS_ALL);  // the rod hole
  if (!bookCount) {
    text(M + 20, CARD_Y + 100, w - 40, 2 * LH_BODY, "No open book", DSN_FONT_BODY, DSN_ALIGN_CENTER, 2, DSN_TEXT_BOLD);
    return;
  }
  const Book *b = &books[0];
  const int cx = M + 14, cy = CARD_Y + 14;
  draw_cover_or_binding(0, cx, cy, COVER_W, THEME_COVER_H);
  dsn_stroke(cx, cy, COVER_W, THEME_COVER_H, DSN_BLACK, 1, 0, 0);
  const int tx = cx + COVER_W + 16, tw = M + w - 14 - tx, step = LH_BODY + 3, rules = THEME_COVER_H / step;
  text(tx, cy + step - LH_SMALL - 1, tw, LH_SMALL, b->author, DSN_FONT_SMALL, DSN_ALIGN_LEFT, 1, 0);
  for (int i = 1; i <= rules; i++) dsn_fill(tx, cy + i * step, tw, i == 1 ? 2 : 1, i == 1 ? DSN_BLACK : DSN_DARK_GRAY);
  text_lines(tx, cy + step + 3, tw, b->title, DSN_FONT_BODY, DSN_ALIGN_LEFT, rules - 1, DSN_TEXT_BOLD, step);
  if (b->percent >= 0) {
    char p[8];
    percent_text(p, b->percent);
    const int pw = text_width(p, DSN_FONT_BODY, DSN_TEXT_BOLD) + 24, ph = LH_BODY + 6;
    const int px = tx + tw - pw, py = CARD_Y + CARD_H - 12 - ph;
    dsn_stroke(px, py, pw, ph, DSN_BLACK, 2, 0, 0);
    text(px, py + 3, pw, LH_BODY, p, DSN_FONT_BODY, DSN_ALIGN_CENTER, 1, DSN_TEXT_BOLD);
  }
}

static void paint(void) {
  draw_battery();
  card();
  const int w = W - 2 * M;
  for (int i = 0; i < MENU_N; i++) {
    const int y = DRAWER_Y + i * DRAWER_STEP, on = sel == i + bookCount;
    dsn_fill(M, y, w, DRAWER_H, on ? DSN_BLACK : DSN_LIGHT_GRAY);
    dsn_stroke(M, y, w, DRAWER_H, DSN_BLACK, 2, 0, 0);
    dsn_fill(M + 14, y + 14, w - 128, DRAWER_H - 28, DSN_WHITE);
    dsn_stroke(M + 14, y + 14, w - 128, DRAWER_H - 28, DSN_BLACK, 3, 0, 0);
    text(M + 28, y + (DRAWER_H - LH_BODY) / 2, w - 156, LH_BODY, menuLabel[i], DSN_FONT_BODY, DSN_ALIGN_LEFT, 1, 0);
    dsn_fill_round(M + w - 93, y + 23, 72, 26, on ? DSN_WHITE : DSN_BLACK, 13, 3);  // cup pull
  }
}
