// Contact Sheet: 35mm film laid on paper at one scale, 5 px to the mm. Film runs down the page because
// its 24x36 frame is then the shape of a book cover. The menu is a third strip, cut and laid across.
#define THEME_BOOKS 6
#define THEME_COVER_H 180
#include "theme.h"
#include "art.h"

#define STRIP_W 176
#define STRIP_Y 38
#define FRAME_W 120
#define PITCH 192     // one frame: eight sprocket holes, 24 px apart
#define ROWS 3
#define NOTE_Y 618
#define MENU_Y 702
#define MENU_H 92
#define MENU_PITCH (W / MENU_N)

static int stripX(int col) { return col ? W - 44 - STRIP_W : 44; }
static int frameX(int i) { return stripX(i / ROWS) + (STRIP_W - FRAME_W) / 2; }
static int frameY(int i) { return STRIP_Y + i % ROWS * PITCH + (PITCH - THEME_COVER_H) / 2; }

static void layout(void) {
  for (int i = 0; i < bookCount; i++) zone_book(i / ROWS * (W / 2), STRIP_Y + i % ROWS * PITCH, W / 2, PITCH, i);
  for (int i = 0; i < MENU_N; i++) zone_dest(i * MENU_PITCH, MENU_Y - 4, MENU_PITCH, H - MENU_Y + 4, menuDest[i]);
}

static void art(int x, int y, int w, int h, const unsigned char *d, int color) {
  dsn_bitmap(x, y, w, h, d, (w + 7) / 8 * h, w, h, DSN_BITMAP_BW, DSN_BITMAP_CENTER, color, 0);
}

// White wax with a black edge, so it shows on the film, on a pale cover and on the paper.
static void ring(int i) {
  const int x = frameX(i) + (FRAME_W - loop_W) / 2, y = frameY(i) + (THEME_COVER_H - loop_H) / 2;
  for (int k = 0; k < 9; k++) if (k != 4) art(x + (k % 3 - 1) * 2, y + (k / 3 - 1) * 2, loop_W, loop_H, loop, DSN_BLACK);
  art(x, y, loop_W, loop_H, loop, DSN_WHITE);
}

static void frame(int i) {
  const int x = frameX(i), y = frameY(i);
  if (draw_cover(i, x, y, FRAME_W, THEME_COVER_H)) return;
  dsn_fill(x, y, FRAME_W, THEME_COVER_H, DSN_WHITE);
  const int by = text_lines(x + 6, y + 16, FRAME_W - 12, books[i].title, DSN_FONT_SMALL, DSN_ALIGN_LEFT, 4, DSN_TEXT_BOLD, 0);
  text(x + 6, by + 4, FRAME_W - 12, LH_SMALL, books[i].author, DSN_FONT_SMALL, DSN_ALIGN_LEFT, 1, 0);
}

static void paint(void) {
  draw_battery();
  for (int c = 0; c < 2; c++) {
    const int x = stripX(c);
    dsn_fill(x, STRIP_Y, STRIP_W, ROWS * PITCH, DSN_BLACK);
    for (int k = 0; k < ROWS * 8; k++) {
      dsn_fill_round(x + 11, STRIP_Y + k * 24 + 7, 13, 10, DSN_WHITE, 2, DSN_CORNERS_ALL);
      dsn_fill_round(x + STRIP_W - 24, STRIP_Y + k * 24 + 7, 13, 10, DSN_WHITE, 2, DSN_CORNERS_ALL);
    }
    for (int r = 0; r < ROWS; r++) art(x + STRIP_W - 11, STRIP_Y + r * PITCH + 88, num1_W, num1_H, num[c * ROWS + r], DSN_WHITE);
  }
  for (int i = 0; i < bookCount; i++) frame(i);  // frames past the last book stay unexposed: plain black

  const int b = sel < bookCount ? sel : 0;
  if (bookCount) {
    char p[8] = "";
    if (books[b].percent >= 0) percent_text(p, books[b].percent);
    const int pw = p[0] ? text_width(p, DSN_FONT_BODY, DSN_TEXT_BOLD) + 14 : 0;
    const int n = wrap(books[b].title, W - 88 - pw, 2, DSN_FONT_BODY, DSN_TEXT_BOLD);
    const int y = NOTE_Y + (MENU_Y - NOTE_Y - n * 28 - LH_SMALL) / 2;
    text(44, y, W - 88, LH_BODY, p, DSN_FONT_BODY, DSN_ALIGN_RIGHT, 1, DSN_TEXT_BOLD);
    const int by = text_lines(44, y, W - 88 - pw, books[b].title, DSN_FONT_BODY, DSN_ALIGN_LEFT, 2, DSN_TEXT_BOLD, 28);
    text(44, by, W - 88, LH_SMALL, books[b].author, DSN_FONT_SMALL, DSN_ALIGN_LEFT, 1, 0);
  } else {
    text(44, NOTE_Y, W - 88, MENU_Y - NOTE_Y, "No open book", DSN_FONT_BODY, DSN_ALIGN_LEFT, 1, DSN_TEXT_BOLD);
  }

  dsn_fill(0, MENU_Y, W, MENU_H, DSN_BLACK);
  for (int x = 6; x < W; x += 24) {
    dsn_fill_round(x, MENU_Y + 4, 12, 9, DSN_WHITE, 2, DSN_CORNERS_ALL);
    dsn_fill_round(x, MENU_Y + MENU_H - 13, 12, 9, DSN_WHITE, 2, DSN_CORNERS_ALL);
  }
  for (int i = 0; i < MENU_N; i++) {
    const int x = i * MENU_PITCH + 4, on = sel == bookCount + i;  // the focused frame turns negative
    dsn_fill(x, MENU_Y + 17, MENU_PITCH - 8, MENU_H - 34, DSN_WHITE);
    if (on) dsn_fill(x + 1, MENU_Y + 18, MENU_PITCH - 10, MENU_H - 36, DSN_BLACK);
    text_lines(x, MENU_Y + (MENU_H - (i == 0 || i == 3 ? 2 : 1) * LH_SMALL) / 2, MENU_PITCH - 8, menuLabel[i], DSN_FONT_SMALL, DSN_ALIGN_CENTER, 2, DSN_TEXT_BOLD | (on ? DSN_TEXT_INVERTED : 0), 0);
  }

  if (sel < bookCount) ring(sel);
}
