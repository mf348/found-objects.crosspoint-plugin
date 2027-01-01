// Mixtape: the current book as a clear cassette in a deck, its tape wound to where the reader stopped.
// The menu is the deck's five piano keys; the other recent books are cassette cases stacked on top.
#define THEME_BOOKS 4
#include "theme.h"
#include "hand.h"

#define DECK_Y 222
#define TAPE_X ((W - TAPE_W) / 2)
#define TAPE_Y 238
#define TAPE_W 432
#define TAPE_H 272
#define LABEL_H 92
#define HUB_Y (TAPE_Y + 170)
#define HUB_DX 93      // from the middle to each hub
#define PACK_FULL 86   // radius of a full reel, and of a bare hub
#define PACK_BARE 42
#define CASE_H 56
#define KEY_Y 578
#define KEY_H 208
#define KEY_STEP ((W - 12) / MENU_N)

// --- handwriting: capitals in marker. Titles it cannot write whole use the reader's font instead. ---
typedef struct { const unsigned char *bits; const unsigned short *at; const unsigned char *w; int h, gap, space; } Hand;
static const Hand big = {handBigBits, handBigAt, handBigW, HAND_BIG_H, 1, 11};
static const Hand little = {handSmallBits, handSmallAt, handSmallW, HAND_SMALL_H, 1, 8};
static char note[256];

static int glyph(char c) {
  for (int i = 0; handChars[i]; i++) if (handChars[i] == c) return i;
  return -1;
}
// Copies a title into note[] as capitals. Returns 0 if it holds a character the hand has no letter for.
static int write_up(const char *s) {
  int n = 0;
  for (const unsigned char *p = (const unsigned char *)s; *p; p++) {
    char c = (char)*p;
    if (p[0] == 0xE2 && p[1] == 0x80 && p[2]) {  // curly quotes and dashes
      const int q = p[2];
      c = q == 0x98 || q == 0x99 ? '\'' : q == 0x9C || q == 0x9D ? '"' : q >= 0x90 && q <= 0x95 ? '-' : 0;
      p += 2;
    }
    if (c >= 'a' && c <= 'z') c -= 32;
    if (n >= (int)sizeof note - 1 || (c != ' ' && glyph(c) < 0)) return 0;
    note[n++] = c;
  }
  note[n] = 0;
  return n;
}
static int hand_width(const Hand *f, const char *s, int len) {
  int w = 0;
  for (int i = 0; i < len; i++) w += s[i] == ' ' ? f->space : f->w[glyph(s[i])] + f->gap;
  return w;
}
static void hand_line(const Hand *f, int x, int y, const char *s, int len, int color) {
  for (int i = 0; i < len; i++) {
    if (s[i] == ' ') { x += f->space; continue; }
    const int g = glyph(s[i]), w = f->w[g];
    const int wobble = f == &big ? (int)((unsigned)(s[i] * 7 + i * 5) % 3) - 1 : 0;
    dsn_bitmap(x, y + wobble, w, f->h, f->bits + f->at[g], (w + 7) / 8 * f->h, w, f->h, DSN_BITMAP_BW, DSN_BITMAP_CENTER, color, 0);
    x += w + f->gap;
  }
}
// Writes note[] in at most `max` lines of w px, `step` apart. With draw 0 it only says whether all of it fits.
static int hand_text(const Hand *f, int x, int y, int w, int max, int step, int color, int draw) {
  const char *s = note;
  for (int l = 0; *s; l++, y += step) {
    if (l == max) return 0;
    int fit = 0, i = 0;
    while (s[i]) {
      while (s[i] == ' ') i++;
      while (s[i] && s[i] != ' ') i++;
      if (hand_width(f, s, i) > w) break;
      fit = i;
    }
    const int cut = !fit || (l == max - 1 && s[fit]);
    if (cut) {
      if (!draw) return 0;
      const int dots = hand_width(f, "...", 3);
      fit = 0;
      while (s[fit] && hand_width(f, s, fit + 1) + dots <= w) fit++;
      while (fit && s[fit - 1] == ' ') fit--;
      hand_line(f, x + hand_width(f, s, fit), y, "...", 3, color);
    }
    if (draw) hand_line(f, x, y, s, fit, color);
    if (cut) return 0;
    s += fit;
    while (*s == ' ') s++;
  }
  return 1;
}

static int cases(void) { return bookCount > 1 ? bookCount - 1 : 0; }
static int case_y(int i) { return DECK_Y - (cases() - i + 1) * CASE_H; }  // book i, 1 or more, newest on top

static void layout(void) {
  if (bookCount) zone_book(0, DECK_Y, W, 300, 0);
  for (int i = 1; i < bookCount; i++) zone_book(0, case_y(i), W, CASE_H, i);
  for (int i = 0; i < MENU_N; i++) zone_dest(6 + i * KEY_STEP, KEY_Y - 8, KEY_STEP, H - KEY_Y + 8, menuDest[i]);
}

static void disc(int x, int y, int r, int color) { dsn_fill_round(x - r, y - r, 2 * r, 2 * r, color, r, DSN_CORNERS_ALL); }

static void tape_case(int i) {
  const unsigned h = hash(books[i].path);
  const int on = sel == i, x = 22 + (int)(h % 5) * 4, y = case_y(i), w = W - 60, hh = CASE_H - 2;
  const int paper = on ? DSN_BLACK : DSN_WHITE, ink = on ? DSN_WHITE : DSN_BLACK;
  dsn_fill(x, y, w, hh, DSN_WHITE);
  dsn_stroke(x, y, w, hh, DSN_BLACK, 2, 3, DSN_CORNERS_ALL);
  dsn_fill(x + 7, y + 6, w - 14, hh - 12, paper);  // the card inside the clear case
  dsn_stroke(x + 7, y + 6, w - 14, hh - 12, DSN_BLACK, 1, 0, 0);
  const int band = i % 3;
  if (band == 0) dsn_fill(x + 7, y + 6, 30, hh - 12, DSN_DARK_GRAY);
  else if (band == 1) dsn_fill(x + 7, y + 6, 30, hh - 12, ink);
  else for (int k = 0; k < 4; k++) dsn_fill(x + 7, y + 11 + k * 9, 30, 5, ink);
  const int tx = x + 48, tw = w - 48 - 18;
  if (write_up(books[i].title)) hand_text(&little, tx, y + (hh - little.h) / 2 + 1, tw, 1, 0, ink, 1);
  else text(tx, y, tw, hh, books[i].title, DSN_FONT_SMALL, DSN_ALIGN_LEFT, 1, DSN_TEXT_BOLD | (on ? DSN_TEXT_INVERTED : 0));
}

static int root(int v) {
  int r = 0;
  while ((r + 1) * (r + 1) <= v) r++;
  return r;
}

// The radius of a reel holding `wound` percent of the tape: the areas add up, as they do on the real thing.
static int pack(int wound) {
  const int bare = PACK_BARE * PACK_BARE;
  return root(bare + (PACK_FULL * PACK_FULL - bare) * wound / 100);
}

static void reel(int x, int r) {
  disc(x, HUB_Y, r, DSN_BLACK);
  dsn_bitmap(x - HUB_N / 2, HUB_Y - HUB_N / 2, HUB_N, HUB_N, hubBits, sizeof hubBits, HUB_N, HUB_N, DSN_BITMAP_BW, DSN_BITMAP_CENTER, DSN_WHITE, 0);
}

static void screw(int x, int y) {
  disc(x, y, 7, DSN_WHITE);
  dsn_stroke(x - 7, y - 7, 14, 14, DSN_BLACK, 2, 7, DSN_CORNERS_ALL);
  dsn_line(x - 3, y - 3, x + 3, y + 3, 2, DSN_BLACK);
  dsn_line(x - 3, y + 3, x + 3, y - 3, 2, DSN_BLACK);
}

static void cassette(const Book *b) {
  const int read = b->percent > 0 ? b->percent : 0, bottom = TAPE_Y + TAPE_H, mid = TAPE_X + TAPE_W / 2;
  if (sel == 0) dsn_stroke(TAPE_X - 9, TAPE_Y - 9, TAPE_W + 18, TAPE_H + 18, DSN_WHITE, 4, 14, DSN_CORNERS_ALL);
  dsn_fill_round(TAPE_X, TAPE_Y, TAPE_W, TAPE_H, DSN_WHITE, 10, DSN_CORNERS_ALL);
  // The tape's run: off one reel, round the corner rollers, along the bottom edge, on to the other.
  const int rx = 26, ry = bottom - 24, left = pack(100 - read), right = pack(read);
  dsn_line(mid - HUB_DX - left + 2, HUB_Y + 6, TAPE_X + rx - 7, ry, 2, DSN_BLACK);
  dsn_line(mid + HUB_DX + right - 2, HUB_Y + 6, TAPE_X + TAPE_W - rx + 7, ry, 2, DSN_BLACK);
  dsn_line(TAPE_X + rx, ry + 8, TAPE_X + TAPE_W - rx, ry + 8, 2, DSN_BLACK);
  reel(mid - HUB_DX, left);
  reel(mid + HUB_DX, right);
  for (int s = 0; s < 2; s++) {
    const int x = s ? TAPE_X + TAPE_W - rx : TAPE_X + rx;
    disc(x, ry, 8, DSN_WHITE);
    dsn_stroke(x - 8, ry - 8, 16, 16, DSN_BLACK, 2, 8, DSN_CORNERS_ALL);
  }
  // The thick lower edge, with its capstan and locating holes.
  const int ey = bottom - 46;
  for (int k = 0; k < 2; k++) {
    const int in = k * 3, c = k ? DSN_WHITE : DSN_BLACK, x0 = mid - 142 + in, x1 = mid + 142 - in, t = ey + in, e = bottom;
    dsn_triangle(x0, e, x0 + 14, t, x0 + 14, e, c);
    dsn_triangle(x1, e, x1 - 14, t, x1 - 14, e, c);
    dsn_fill(x0 + 14, t, x1 - x0 - 28, e - t, c);
  }
  disc(mid - 100, bottom - 20, 8, DSN_BLACK);
  disc(mid + 100, bottom - 20, 8, DSN_BLACK);
  dsn_fill(mid - 56, bottom - 26, 12, 12, DSN_BLACK);
  dsn_fill(mid + 44, bottom - 26, 12, 12, DSN_BLACK);
  screw(mid, bottom - 22);

  // The paper label.
  const int lx = TAPE_X + 14, ly = TAPE_Y + 14, lw = TAPE_W - 28;
  dsn_fill(lx, ly, lw, LABEL_H, DSN_WHITE);
  dsn_stroke(lx, ly, lw, LABEL_H, DSN_BLACK, 2, 4, DSN_CORNERS_ALL);
  dsn_fill(lx, ly + LABEL_H - 8, lw, 8, DSN_BLACK);
  dsn_fill(lx + 10, ly + 10, 30, 32, DSN_BLACK);
  const Hand *f = &big;
  const int a = glyph('A');
  dsn_bitmap(lx + 25 - f->w[a] / 2, ly + 10, f->w[a], f->h, f->bits + f->at[a], (f->w[a] + 7) / 8 * f->h, f->w[a], f->h, DSN_BITMAP_BW, DSN_BITMAP_CENTER, DSN_WHITE, 0);
  const int tx = lx + 52, tw = lw - 52 - 12;
  dsn_fill(tx, ly + 41, tw, 1, DSN_BLACK);
  dsn_fill(tx, ly + 77, tw, 1, DSN_BLACK);
  if (write_up(b->title)) {
    if (!hand_text(&big, 0, 0, tw, 2, 0, 0, 0)) f = &little;
    // Both sizes stand on the ruled lines.
    hand_text(f, tx + 2, ly + (f == &big ? 6 : 15), tw - 2, 2, 36, DSN_BLACK, 1);
  } else {
    text_lines(tx, ly + 40 - LH_BODY, tw, b->title, DSN_FONT_BODY, DSN_ALIGN_LEFT, 2, DSN_TEXT_BOLD, 36);
  }
}

static void paint(void) {
  draw_battery();
  if (!cases()) {  // nothing on top of the deck: its carrying handle shows
    dsn_stroke(92, 128, W - 184, 140, DSN_BLACK, 16, 26, DSN_CORNERS_ALL);
    dsn_fill_round(150, 120, W - 300, 32, DSN_BLACK, 12, DSN_CORNERS_ALL);
    for (int i = 0; i < 12; i++) dsn_fill(166 + i * 13, 126, 3, 20, DSN_WHITE);
  }
  for (int i = 1; i < bookCount; i++) tape_case(i);
  dsn_fill_round(4, DECK_Y, W - 8, H - DECK_Y - 4, DSN_BLACK, 14, DSN_CORNERS_ALL);

  if (bookCount) {
    cassette(&books[0]);
  } else {  // the empty well and its two spindles
    dsn_stroke(TAPE_X, TAPE_Y, TAPE_W, TAPE_H, DSN_WHITE, 2, 10, DSN_CORNERS_ALL);
    text(TAPE_X, TAPE_Y + 30, TAPE_W, 40, "No recent books", DSN_FONT_BODY, DSN_ALIGN_CENTER, 1, DSN_TEXT_BOLD | DSN_TEXT_INVERTED);
    for (int s = -1; s <= 1; s += 2) {
      const int x = W / 2 + s * HUB_DX;
      disc(x, HUB_Y, 20, DSN_WHITE);
      disc(x, HUB_Y, 15, DSN_BLACK);
      disc(x, HUB_Y, 9, DSN_WHITE);
      dsn_fill(x - 2, HUB_Y - 18, 4, 36, DSN_WHITE);
    }
  }
  if (bookCount && books[0].percent >= 0) {  // the tape counter
    int v = books[0].percent;
    const int cx = W / 2 - 58, cy = 527;
    for (int d = 2; d >= 0; d--, v /= 10) {
      char t[2] = {(char)('0' + v % 10), 0};
      dsn_fill(cx + d * 28, cy, 26, 36, DSN_WHITE);
      text(cx + d * 28, cy, 26, 36, t, DSN_FONT_BODY, DSN_ALIGN_CENTER, 1, DSN_TEXT_BOLD);
    }
    text(cx + 92, cy, 30, 36, "%", DSN_FONT_BODY, DSN_ALIGN_LEFT, 1, DSN_TEXT_BOLD | DSN_TEXT_INVERTED);
  }
  for (int i = 0; i < MENU_N; i++) {
    const int on = sel == i + bookCount, x = 8 + i * KEY_STEP, w = KEY_STEP - 4, drop = on ? 18 : 0;
    const int y = KEY_Y + drop, h = KEY_H - drop, ink = on ? DSN_WHITE : DSN_BLACK;
    dsn_fill_round(x, y, w, h, DSN_WHITE, 5, DSN_CORNERS_ALL);
    if (on) dsn_fill_round(x + 3, y + 3, w - 6, h - 6, DSN_BLACK, 3, DSN_CORNERS_ALL);  // pressed down
    else {  // standing proud: its front face shows
      dsn_fill(x, y + h - 40, w, 2, DSN_BLACK);
      dsn_fill_round(x + 2, y + h - 36, w - 4, 34, DSN_LIGHT_GRAY, 4, 12);
    }
    for (int k = 0; k < 4; k++) dsn_fill(x + 16, y + 16 + k * 8, w - 32, 3, ink);  // finger grip
    text(x + 2, y + 52, w - 4, h - 52 - 40 + drop, menuLabel[i], DSN_FONT_SMALL, DSN_ALIGN_CENTER, 2, on ? DSN_TEXT_INVERTED : 0);
  }
}
