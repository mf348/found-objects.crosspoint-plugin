# Found Objects

Eleven home screens for [CrossPoint](https://github.com/crosspoint-reader/crosspoint-reader) e-readers, each built from a real thing. No custom firmware.

![Eleven home screens: a cassette deck, a metro map, a boarding pass, a star chart, a stereo receiver, a bookshelf, a newspaper, film strips, a blueprint, a library card and a poster](docs/hero.png)

<sub>Drawn by CrossPoint in its simulator, with sample books and sample progress.</sub>

| | |
|---|---|
| **Mixtape** | Your book is a cassette. The tape winds from one reel to the other as you read. |
| **Transit** | A metro map. Your book is the line, the menu is its stops, and other recent books branch off. |
| **Boarding Pass** | A small plane marks how far you have read. The menu is five tear-off coupons. |
| **Star Atlas** | Recent books form a constellation. The background stars are decoration, not a real sky. |
| **Hi-Fi** | A 1970s receiver. Progress is the needle on the dial, and a knob points at the menu. |
| **Bookshelf** | Your last five books as spines. |
| **Front Page** | A newspaper with your current book as the lead story. |
| **Contact Sheet** | Up to six recent covers as frames on 35mm film. |
| **Blueprint** | Your book drawn and dimensioned: how much is read, how much is left. |
| **Card Catalog** | A ruled library card over a chest of drawers. |
| **Broadside** | A black poster with a large cover and large type. |

## What you need

A CrossPoint build with **Settings > Display > Home Launcher**. That setting arrived [after 2.1.0](https://github.com/crosspoint-reader/crosspoint-reader/pull/4559), so 2.1.0 itself does not have it.

| Reader | Status |
|---|---|
| BOOX Picco | What these were designed on. Checked in the simulator. |
| Xteink X4 | Checked in the simulator, buttons included. No covers (see below). |
| Xteink X3 | Checked in the simulator, buttons included. No covers (see below). |
| Others | Untested. Reports are welcome. |

CrossPoint does not give apps book covers on the X3 and X4, so a plain cloth binding stands in for the cover there. Everything is laid out for portrait. Menu labels are in English.

## Install

**On the reader:** turn on **Settings > Connectivity > Plugins**, open Plugin Hub, and install **Found Objects** from Community Plugins. Open it from Plugins and install the screens you like.

**By hand:** download the zip from [Releases](https://github.com/mf348/found-objects.crosspoint-plugin/releases) and copy the folders you want into `/.crosspoint/plugins/` on the SD card.

Then choose one under **Settings > Display > Home Launcher**.

**To get the normal home screen back,** hold Back for one second. On a touch reader, press and hold the top left corner.

A launcher changes the home screen only. Settings, lists and the reading page keep CrossPoint's own look. The screens make no network requests and collect nothing.

## Make your own

Each screen is one small C file on top of [`common/theme.h`](common/theme.h), which handles books, covers, taps and buttons. You write two functions: `layout()` says where things can be tapped, and `paint()` draws. [`themes/card-catalog/theme.c`](themes/card-catalog/theme.c) is a good one to copy.

You need a [dessen](https://github.com/Free-Ink/dessen) checkout, at the version your firmware uses, and a RISC-V GCC. PlatformIO's `toolchain-riscv32-esp` works.

```sh
make DESSEN=../dessen RISCV=riscv32-esp-elf-   # builds dist/
make catalog                                   # updates the list the reader shows
make check
```

New screens and fixes are welcome. Please include a screenshot, and check the empty state and a very long title.

## Credits

Built on [dessen](https://github.com/Free-Ink/dessen), CrossPoint's app runtime. Large lettering is drawn from [Noto](https://fonts.google.com/noto) (SIL Open Font License). Made with [Claude Code](https://claude.com/claude-code).

Unofficial: not made or endorsed by the CrossPoint team. [MIT](LICENSE).

Its companion, [Lights Out](https://github.com/mf348/lights-out.crosspoint-plugin), has ten matching sleep screens.
