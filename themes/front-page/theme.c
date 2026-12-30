// Front Page: the current book leads under a headline, other recent books run down the right-hand
// column, and the menu is the section index along the foot of the page.
#define THEME_BOOKS 4
#define THEME_COVERS 1
#define THEME_COVER_H 370
#include "theme.h"
#include "art.h"

#define M 14
#define MAST_Y 38
#define HEAD_Y 126
#define HEAD_H 96
#define BODY_Y 231
#define COVER_W 246
#define RAIL_X (M + COVER_W + 21)
#define RAIL_W (W - M - RAIL_X)
#define INDEX_Y 676
#define BODY_H (INDEX_Y - 12 - BODY_Y)
#define SEC_W ((W - 2 * M) / MENU_N)

static int storyY(int i) { return BODY_Y + (i - 1) * BODY_H / (bookCount - 1); }

static void layout(void) {
  if (bookCount) zone_book(0, HEAD_Y, bookCount > 1 ? RAIL_X - 10 : W, INDEX_Y - HEAD_Y, 0);
  for (int i = 1; i < bookCount; i++) zone_book(RAIL_X - 10, storyY(i), W - RAIL_X + 10, BODY_H / (bookCount - 1), i);
  for (int i = 0; i < MENU_N; i++) zone_dest(M + i * SEC_W, INDEX_Y, SEC_W, H - INDEX_Y, menuDest[i]);
  if (bookCount > 1) zone_book(RAIL_X - 10, HEAD_Y, W - RAIL_X + 10, BODY_Y - HEAD_Y, 0);  // the headline runs across
}

static void art(int x, int y, int w, int h, const unsigned char *d, int color) {
  dsn_bitmap(x, y, w, h, d, (w + 7) / 8 * h, w, h, DSN_BITMAP_BW, DSN_BITMAP_CENTER, color, 0);
}

static int headLines;  // a three-line headline leaves no room for the author, who then moves under the picture

static void headline(void) {
  const Book *b = &books[0];
  const int on = sel == 0, ink = on ? DSN_TEXT_INVERTED : 0, w = W - 2 * M - 16;
  if (on) dsn_fill(M, HEAD_Y, W - 2 * M, HEAD_H, DSN_BLACK);
  headLines = wrap(b->title, w, 3, DSN_FONT_TITLE, DSN_TEXT_BOLD);
  const int y = HEAD_Y + (HEAD_H - headLines * LH_TITLE - (headLines < 3 ? LH_SMALL : 0)) / 2;
  const int by = text_lines(M + 8, y, w, b->title, DSN_FONT_TITLE, DSN_ALIGN_CENTER, 3, DSN_TEXT_BOLD | ink, 0);
  if (headLines < 3) text(M + 8, by, w, LH_SMALL, b->author, DSN_FONT_SMALL, DSN_ALIGN_CENTER, 1, ink);
}

static void picture(int x) {
  const Book *b = &books[0];
  if (!draw_cover(0, x, BODY_Y, COVER_W, THEME_COVER_H)) {
    dsn_fill(x, BODY_Y, COVER_W, THEME_COVER_H, DSN_LIGHT_GRAY);
    dsn_fill(x + 24, BODY_Y + 120, COVER_W - 48, 150, DSN_WHITE);
    text(x + 34, BODY_Y + 120, COVER_W - 68, 150, b->title, DSN_FONT_BODY, DSN_ALIGN_CENTER, 4, DSN_TEXT_BOLD);
  }
  dsn_stroke(x, BODY_Y, COVER_W, THEME_COVER_H, DSN_BLACK, 1, 0, 0);
  int y = BODY_Y + THEME_COVER_H + 6;
  if (headLines == 3) {
    text(x, y, COVER_W, LH_SMALL, b->author, DSN_FONT_SMALL, DSN_ALIGN_LEFT, 1, DSN_TEXT_BOLD);
    y += LH_SMALL;
  }
  if (b->percent >= 0) {
    char t[24] = "Continued at ";
    percent_text(t + 13, b->percent);
    text(x, y, COVER_W, LH_SMALL, t, DSN_FONT_SMALL, DSN_ALIGN_LEFT, 1, 0);
  }
}

static void story(int i) {
  const int h = BODY_H / (bookCount - 1), y = storyY(i), on = sel == i, ink = on ? DSN_TEXT_INVERTED : 0;
  if (i > 1) dsn_fill(RAIL_X, y, RAIL_W, 1, DSN_BLACK);
  const int top = i > 1 ? y + 6 : y, room = y + h - 6 - top;
  int max = (room - LH_SMALL - 4) / LH_BODY;
  if (max > 5) max = 5;
  const int lines = wrap(books[i].title, RAIL_W, max, DSN_FONT_BODY, DSN_TEXT_BOLD);
  if (on) dsn_fill(RAIL_X - 5, top, RAIL_W + 10, lines * LH_BODY + LH_SMALL + 8, DSN_BLACK);
  const int by = text_lines(RAIL_X, top + 2, RAIL_W, books[i].title, DSN_FONT_BODY, DSN_ALIGN_LEFT, max, DSN_TEXT_BOLD | ink, 0);
  text(RAIL_X, by, RAIL_W, LH_SMALL, books[i].author, DSN_FONT_SMALL, DSN_ALIGN_LEFT, 1, ink);
}

static void paint(void) {
  static int was;
  const int alias = bookCount + MENU_N;  // the headline's second zone is for taps only: keys pass over it
  if (sel == alias) sel = was == 0 ? alias - 1 : 0;
  was = sel;

  draw_battery();
  art((W - mast_W) / 2, MAST_Y, mast_W, mast_H, mast, DSN_BLACK);
  dsn_fill(M, 116, W - 2 * M, 4, DSN_BLACK);
  dsn_fill(M, 122, W - 2 * M, 1, DSN_BLACK);
  if (bookCount) {
    headline();
    dsn_fill(M, HEAD_Y + HEAD_H, W - 2 * M, 1, DSN_BLACK);
    if (bookCount == 1) {
      const int x = (W - COVER_W) / 2;
      picture(x);
      dsn_fill(x - 12, BODY_Y, 1, BODY_H, DSN_BLACK);
      dsn_fill(x + COVER_W + 11, BODY_Y, 1, BODY_H, DSN_BLACK);
    } else {
      picture(M);
      dsn_fill(RAIL_X - 11, BODY_Y, 1, BODY_H, DSN_BLACK);
      for (int i = 1; i < bookCount; i++) story(i);
    }
  } else {  // a page with nothing set in it yet: columns and a headline
    art((W - none_W) / 2, HEAD_Y + 20, none_W, none_H, none, DSN_BLACK);
    dsn_fill(M, HEAD_Y + HEAD_H, W - 2 * M, 1, DSN_BLACK);
    for (int i = 1; i < 4; i++) dsn_fill(M + i * (W - 2 * M) / 4, BODY_Y, 1, BODY_H, DSN_BLACK);
  }
  dsn_fill(M, INDEX_Y - 6, W - 2 * M, 1, DSN_BLACK);
  dsn_fill(M, INDEX_Y - 3, W - 2 * M, 3, DSN_BLACK);
  for (int i = 0; i < MENU_N; i++) {
    const int x = M + i * SEC_W, y = INDEX_Y + 10, h = 92, on = sel == bookCount + i;
    if (on) dsn_fill(x + 2, y, SEC_W - 3, h, DSN_BLACK);
    if (i) dsn_fill(x, y, 1, h, DSN_BLACK);
    art(x + (SEC_W - sec0_W) / 2, y + (h - sec0_H) / 2, sec0_W, sec0_H, sec[i], on ? DSN_WHITE : DSN_BLACK);
  }
}
