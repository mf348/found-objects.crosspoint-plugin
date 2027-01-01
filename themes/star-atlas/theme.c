// Star Atlas: a black engraved plate of the northern sky. Recent books are the labelled stars of one
// constellation; the menu is the set of small diagrams such plates carry in their corners.
#define THEME_BOOKS 4
#include "theme.h"
#include "art.h"

#define PLATE_Y 38
#define CX (W / 2)
#define CY 410
#define LABEL_GAP 30

// The constellation, in reading order: star centre, the label's side, its width and its offset down,
// and the band of sky that a tap counts for. Labels keep clear of the lines between the stars.
typedef struct { short x, y; signed char side; short w; signed char dy; short top, h; } Place;
static const Place place[THEME_BOOKS] = {
    {142, 296, 1, 186, -2, 256, 80}, {94, 378, 1, 290, 0, 336, 78}, {120, 454, 1, 262, -12, 414, 78}, {322, 526, -1, 164, 20, 492, 80}};

// The five margin diagrams: centre x, top y.
static const short diagramX[MENU_N] = {100, 372, 82, 236, 390}, diagramY[MENU_N] = {62, 62, 656, 656, 656};
#define OX ((W - 474) / 2)  // the tables are drawn for the 474 x 788 a Picco leaves apps: this keeps them centred
#define OY (i > 1 && H < 788 ? -8 : 0)  // and this lifts the lower diagrams clear of the border on shorter ones
static int first;  // the place of book 0: a short list sits mid-chart

static void art(int x, int y, int n, const unsigned char *bits, int color) {
  dsn_bitmap(x, y, n, n, bits, (n + 7) / 8 * n, n, n, DSN_BITMAP_BW, DSN_BITMAP_CENTER, color, 0);
}

static void layout(void) {
  first = bookCount == 1;
  for (int i = 0; i < bookCount; i++) zone_book(CX - 194, place[first + i].top, 388, place[first + i].h, i);
  for (int i = 0; i < MENU_N; i++) zone_dest(OX + diagramX[i] - 78, diagramY[i] + OY - 14, 156, 134, menuDest[i]);
}

// One line of a label, on a patch cut out of the engraving.
static void label_line(const Place *p, int y, const char *s, int len, int font, int bold, int on) {
  const int lh = dsn_line_height(font);
  int w = (int)(dsn_measure_text(s, len, font, bold) >> 16) + 2;
  if (w > p->w) w = p->w;
  const int x = OX + (p->side > 0 ? p->x + LABEL_GAP : p->x - LABEL_GAP - w);
  dsn_fill(x - 5, y, w + 10, lh, on ? DSN_WHITE : DSN_BLACK);
  dsn_text_box(x, y, w, lh, s, len, font, p->side > 0 ? DSN_ALIGN_LEFT : DSN_ALIGN_RIGHT, 1, bold | (on ? 0 : DSN_TEXT_INVERTED));
}

// The current book is lettered larger, with how far it has been read.
static void label(int i) {
  const Book *b = &books[i];
  const Place *p = &place[first + i];
  const int font = i ? DSN_FONT_SMALL : DSN_FONT_BODY, lh = i ? LH_SMALL : LH_BODY, pct = !i && b->percent >= 0;
  const int n = wrap(b->title, p->w, 2, font, DSN_TEXT_BOLD);
  int y = p->y + p->dy - (n * lh + (pct ? LH_SMALL : 0)) / 2;
  for (int l = 0; l < n; l++, y += lh) label_line(p, y, lineAt[l], lineLen[l], font, DSN_TEXT_BOLD, sel == i);
  if (pct) {
    char t[8];
    percent_text(t, b->percent);
    label_line(p, y, t, slen(t), DSN_FONT_SMALL, 0, sel == i);
  }
}

static void paint(void) {
  draw_battery();
  dsn_fill(6, PLATE_Y, W - 12, H - PLATE_Y - 6, DSN_BLACK);
  dsn_stroke(11, PLATE_Y + 5, W - 22, H - PLATE_Y - 16, DSN_WHITE, 2, 0, 0);
  dsn_stroke(15, PLATE_Y + 9, W - 30, H - PLATE_Y - 24, DSN_WHITE, 1, 0, 0);
  dsn_fill_round(CX - 226, CY - 226, 452, 452, DSN_BLACK, 226, DSN_CORNERS_ALL);
  art(CX - CHART_N / 2, CY - CHART_N / 2, CHART_N, chartBits, DSN_WHITE);

  for (int i = 0; i < bookCount; i++) label(i);
  for (int i = 0; i + 1 < bookCount; i++) {
    const Place *a = &place[first + i], *b = a + 1;
    dsn_line(OX + a->x, a->y, OX + b->x, b->y, 3, DSN_WHITE);
  }
  for (int i = 0; i < bookCount; i++) {
    const Place *p = &place[first + i];
    const int n = starN[i], r = n / 2 + 4;
    dsn_fill_round(OX + p->x - r, p->y - r, 2 * r, 2 * r, DSN_BLACK, r, DSN_CORNERS_ALL);
    art(OX + p->x - n / 2, p->y - n / 2, n, starBits[i], DSN_WHITE);
  }
  if (!bookCount) {
    const int w = text_width("No recent books", DSN_FONT_BODY, DSN_TEXT_BOLD) + 24;
    dsn_fill(CX - w / 2, CY - LH_BODY, w, 2 * LH_BODY, DSN_BLACK);
    text(CX - w / 2, CY - LH_BODY, w, 2 * LH_BODY, "No recent books", DSN_FONT_BODY, DSN_ALIGN_CENTER, 1, DSN_TEXT_BOLD | DSN_TEXT_INVERTED);
  }

  for (int i = 0; i < MENU_N; i++) {
    const int on = sel == i + bookCount, y = diagramY[i] + OY + DIAGRAM_N + 6;
    const int w = text_width(menuLabel[i], DSN_FONT_BODY, DSN_TEXT_BOLD) + 16;
    art(OX + diagramX[i] - DIAGRAM_N / 2, diagramY[i] + OY, DIAGRAM_N, diagramBits[i], DSN_WHITE);
    if (on) dsn_fill(OX + diagramX[i] - w / 2, y - 2, w, LH_BODY + 4, DSN_WHITE);
    text(OX + diagramX[i] - w / 2, y, w, LH_BODY, menuLabel[i], DSN_FONT_BODY, DSN_ALIGN_CENTER, 1, DSN_TEXT_BOLD | (on ? 0 : DSN_TEXT_INVERTED));
  }
}
