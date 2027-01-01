// Shared plumbing for CrossPoint home-screen themes (dessen "home" apps).
// A theme defines layout() and paint(); the kit supplies books, covers, taps and keys.
//   THEME_BOOKS      how many shelf books to load (1..8)
//   THEME_COVER_H    cover height in px (16..512), or 0 for no covers
//   THEME_COVERS     how many of the books get a cover (default THEME_BOOKS)
#pragma once
#include "dessen.h"

#ifndef THEME_BOOKS
#define THEME_BOOKS 1
#endif
#ifndef THEME_COVER_H
#define THEME_COVER_H 0
#endif
#ifndef THEME_COVERS
#define THEME_COVERS THEME_BOOKS
#endif

typedef struct {
  const char *path, *title, *author;
  int percent;  // 0..100, or -1 for a book not opened yet
} Book;

static int W, H;                  // drawable size, less the bezel: 474x788 on the Picco and X4, 522x780 on the X3
static int LH_SMALL, LH_BODY, LH_TITLE;
static Book books[THEME_BOOKS];
static int bookCount;

// --- things a tap or a key can choose ---
enum { ACT_BOOK, ACT_DEST };
typedef struct { short x, y, w, h; unsigned char act, arg; } Zone;
#define MAX_ZONES 24
static Zone zones[MAX_ZONES];
static int zoneCount, sel;

static void layout(void);          // calls zone_book() / zone_dest(), in focus order
static void paint(void);           // draws everything; zone i is focused when sel == i

static inline void add_zone(int x, int y, int w, int h, int act, int arg) {
  if (zoneCount < MAX_ZONES) zones[zoneCount++] = (Zone){(short)x, (short)y, (short)w, (short)h, (unsigned char)act, (unsigned char)arg};
}
static inline void zone_book(int x, int y, int w, int h, int book) { add_zone(x, y, w, h, ACT_BOOK, book); }
static inline void zone_dest(int x, int y, int w, int h, int dest) { add_zone(x, y, w, h, ACT_DEST, dest); }

// --- the standard menu, in the reader's own order ---
#define MENU_N 5
static const unsigned char menuDest[MENU_N] = {DSN_HOME_FILES, DSN_HOME_LIBRARY, DSN_HOME_PLUGINS, DSN_HOME_TRANSFER, DSN_HOME_SETTINGS};
static const char *const menuLabel[MENU_N] = {"Browse Files", "Library", "Plugins", "File Transfer", "Settings"};

// --- strings and text ---
static inline int slen(const char *s) { int n = 0; while (s[n]) n++; return n; }
static inline void text(int x, int y, int w, int h, const char *s, int font, int align, int lines, int flags) {
  if (s[0] && w > 0 && h > 0) dsn_text_box(x, y, w, h, s, slen(s), font, align, lines, flags);
}
static inline int text_width(const char *s, int font, int flags) { return (int)(dsn_measure_text(s, slen(s), font, flags) >> 16); }
// Splits s into at most `max` lines of at most w px, at spaces. Returns the line count; line i is
// lineAt[i], lineLen[i]. The last line keeps whatever is left, and the reader ends it with "..." if long.
#define WRAP_MAX 8
static const char *lineAt[WRAP_MAX];
static int lineLen[WRAP_MAX];
static int wrap(const char *s, int w, int max, int font, int flags) {
  int n = 0;
  if (max > WRAP_MAX) max = WRAP_MAX;
  while (*s == ' ') s++;
  while (*s && n < max) {
    int fit = 0, i = 0;
    while (s[i]) {
      while (s[i] == ' ') i++;
      while (s[i] && s[i] != ' ') i++;
      if (fit && (int)(dsn_measure_text(s, i, font, flags) >> 16) > w) break;
      fit = i;
    }
    if (n == max - 1) fit = slen(s);
    lineAt[n] = s;
    lineLen[n++] = fit;
    s += fit;
    while (*s == ' ') s++;
  }
  return n;
}
// Top-aligned wrapped text, one line every `step` px (0: the font's line height). Returns the y below it.
// dsn_text_box / text() instead centres its lines vertically in the box.
static int text_lines(int x, int y, int w, const char *s, int font, int align, int max, int flags, int step) {
  const int lh = dsn_line_height(font), n = wrap(s, w, max, font, flags);
  if (!step) step = lh;
  for (int i = 0; i < n; i++, y += step) dsn_text_box(x, y, w, lh, lineAt[i], lineLen[i], font, align, 1, flags);
  return y;
}
// Rotated text reading bottom-to-top, centred in a w x h box; lines run left to right across w.
// (CW90, one line per call, is the only rotation the reader draws.) Returns the line count.
static int text_spine(int x, int y, int w, int h, const char *s, int font, int max, int flags) {
  const int lh = dsn_line_height(font);
  if (max > w / lh) max = w / lh;
  const int n = wrap(s, h, max, font, flags);
  x += (w - n * lh) / 2;
  for (int i = 0; i < n; i++, x += lh) dsn_text_box(x, y, lh, h, lineAt[i], lineLen[i], font, DSN_ALIGN_CENTER, 1, flags | DSN_TEXT_ROT_CW90);
  return n;
}
static inline void number(char *out, int v) {
  char t[12]; int n = 0;
  do t[n++] = (char)('0' + v % 10); while ((v /= 10) > 0);
  while (n) *out++ = t[--n];
  *out = 0;
}
static inline void percent_text(char *out, int v) { number(out, v); int n = slen(out); out[n] = '%'; out[n + 1] = 0; }
static inline unsigned hash(const char *s) { unsigned h = 2166136261u; while (*s) h = (h ^ (unsigned char)*s++) * 16777619u; return h ^ (h >> 15); }

// Battery, top right, in the place every other CrossPoint screen has it.
static inline void draw_battery(void) {
  int v = dsn_battery();
  if (v < 0) return;
  v &= 0xff;
  if (v > 100) return;
  char t[8];
  percent_text(t, v);
  const int bx = W - 22 - 18, by = 15;
  dsn_stroke(bx, by, 16, 11, DSN_BLACK, 1, 0, 0);
  dsn_fill(bx + 16, by + 3, 2, 5, DSN_BLACK);
  dsn_fill(bx + 2, by + 2, 12 * v / 100, 7, DSN_BLACK);
  text(bx - 70, by + 5 - LH_SMALL / 2, 64, LH_SMALL, t, DSN_FONT_SMALL, DSN_ALIGN_RIGHT, 1, 0);
}

// --- covers ---
#if THEME_COVER_H
#define COVER_BYTES (4 + ((THEME_COVER_H + 7) / 8) * THEME_COVER_H)
static unsigned char coverData[THEME_COVERS][COVER_BYTES];
static int coverBytes[THEME_COVERS];
// Fills x,y,w,h with the book's cover, centred and cropped (never rescaled: a dithered
// picture aliases). Returns 0, drawing nothing, while there is no cover to show.
static int draw_cover(int book, int x, int y, int w, int h) {
  if (book >= THEME_COVERS || coverBytes[book] <= 4) return 0;
  const unsigned char *d = coverData[book];
  const int cw = d[0] | d[1] << 8, ch = d[2] | d[3] << 8;
  dsn_fill(x, y, w, h, DSN_WHITE);
  dsn_set_clip(x, y, w, h);
  dsn_bitmap(x + (w - cw) / 2, y + (h - ch) / 2, cw, ch, d + 4, coverBytes[book] - 4, cw, ch, DSN_BITMAP_BW, DSN_BITMAP_CENTER, DSN_BLACK, 0);
  dsn_set_clip(0, 0, -1, 0);
  return 1;
}
#endif

#if THEME_COVER_H
// The cover, or on readers that cannot show one to apps (X3, X4) a plain cloth binding.
static void draw_cover_or_binding(int book, int x, int y, int w, int h) {
  if (draw_cover(book, x, y, w, h)) return;
  const int spine = w / 9, cx = x + (w + spine) / 2, cy = y + h / 2, r = w / 7;
  dsn_fill(x, y, w, h, DSN_LIGHT_GRAY);
  dsn_fill(x, y, spine, h, DSN_BLACK);
  dsn_stroke(x + spine + 8, y + 10, w - spine - 18, h - 20, DSN_BLACK, 2, 0, 0);
  for (int k = 0; k < 2; k++) {
    const int q = k ? r - 6 : r, ink = k ? DSN_WHITE : DSN_BLACK;
    dsn_triangle(cx - q, cy, cx + q, cy, cx, cy - q * 3 / 2, ink);
    dsn_triangle(cx - q, cy, cx + q, cy, cx, cy + q * 3 / 2, ink);
  }
}
#endif

static char shelf[THEME_BOOKS * DSN_SHELF_RECORD_MAX + 1];

static void load_books(void) {
  int n = dsn_recent_shelf(0, THEME_BOOKS, shelf, sizeof shelf - 1);
  if (n < 0) n = dsn_recents(shelf, sizeof shelf - 1);
  if (n <= 0 || n >= (int)sizeof shelf) return;
  shelf[n] = 0;
  char *p = shelf;
  while (*p && bookCount < THEME_BOOKS) {
    char *f[4] = {p, 0, 0, 0};
    int k = 1;
    for (; *p && *p != '\n'; p++)
      if (*p == '\t' && k < 4) { *p = 0; f[k++] = p + 1; }
    if (*p) *p++ = 0;
    if (!f[0][0] || !f[1]) continue;
    int pct = dsn_book_progress(f[0], slen(f[0]));
#ifdef THEME_PREVIEW
    if (pct < 0) pct = (int)(hash(f[0]) % 90) + 5;  // `make PREVIEW=1`, for screenshots: sample progress
#endif
    books[bookCount++] = (Book){f[0], f[1], f[2] ? f[2] : "", pct >= 0 && pct <= 100 ? pct : -1};
  }
}

static void redraw(void) {
  dsn_clear();
  paint();
  dsn_refresh();
}

static void choose(const Zone *z) {
  if (z->act == ACT_BOOK) dsn_open_book(books[z->arg].path, slen(books[z->arg].path));
  else dsn_open_home(z->arg);
}

int main(void) {
  W = dsn_screen_width();
  H = dsn_screen_height();
  LH_SMALL = dsn_line_height(DSN_FONT_SMALL);
  LH_BODY = dsn_line_height(DSN_FONT_BODY);
  LH_TITLE = dsn_line_height(DSN_FONT_TITLE);
  load_books();
  layout();
#if THEME_COVER_H
  // Cached covers load at once, for a single refresh. A first decode is slow, so show the page meanwhile.
  const unsigned start = dsn_time();
  int shown = 0;
  for (int i = 0; i < bookCount && i < THEME_COVERS; i++) {
    if (!shown && dsn_time() - start > 1) { redraw(); shown = 1; }
    coverBytes[i] = dsn_book_cover(books[i].path, slen(books[i].path), THEME_COVER_H, coverData[i], COVER_BYTES);
  }
#endif
  redraw();
  for (;;) {
    const int e = dsn_wait_event();
    switch (DSN_EV_TYPE(e)) {
      case DSN_EV_TAP:
        for (int i = 0; i < zoneCount; i++) {
          const Zone *z = &zones[i];
          const int x = DSN_EV_X(e), y = DSN_EV_Y(e);
          if (x >= z->x && x < z->x + z->w && y >= z->y && y < z->y + z->h) { choose(z); break; }
        }
        break;
      case DSN_EV_NEXT: case DSN_EV_SWIPE_UP:
        if (zoneCount) { sel = (sel + 1) % zoneCount; redraw(); }
        break;
      case DSN_EV_PREV: case DSN_EV_SWIPE_DOWN:
        if (zoneCount) { sel = (sel + zoneCount - 1) % zoneCount; redraw(); }
        break;
      case DSN_EV_CONFIRM:
        if (zoneCount) choose(&zones[sel]);
        break;
    }
  }
}
