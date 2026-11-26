# Flag Tutorial on itch.io: field-by-field checklist

Copy comes from `page.md`; images are in `itch/` and `screenshots/`. Status: **[x]** ready,
**[~]** decision or placeholder, **[ ]** missing. The page already exists, so this is
**Edit project** on https://rgbguy.itch.io/flag-tutorial.

## A. Edit project (main edit page)

| # | Field | Enter / upload | Status |
| --- | --- | --- | --- |
| 1 | Title | `Flag Tutorial` | [x] |
| 2 | Project URL | `rgbguy.itch.io/flag-tutorial` (keep) | [x] |
| 3 | Short description or tagline | page.md, Fields: Tagline | [x] |
| 4 | Classification | Games (or Tools, to sit next to Spirograph Maker) | [x] |
| 5 | Kind of project | Downloadable | [x] |
| 6 | Release status | Released | [x] |
| 7 | Pricing | $0 or donate, same as Wreckspace (suggested donation e.g. $2) | [x] |
| 8 | Uploads | `itch/FlagTutorial-windows-x64.zip` (FlagTutorial.exe + README.txt + THIRD_PARTY_LICENSES.txt). Tick **Windows** only. Delete the old `Flag.7z`. New build: the rgbguy flag, the title "rgbguy's Flag Tutorial", the gamepad logo icon | [x] made locally, not in git |
| 9 | Details: Description | page.md, Description (HTML view) | [x] |
| 10 | Genre | Educational | [x] |
| 11 | Tags (max 10) | page.md, Fields: Tags | [x] |
| 12 | Generative AI disclosure | **[~] Your call.** Tick **Code** if AI helped write the app (Wreckspace ticked Code). The page copy in page.md was drafted by Claude: rewrite it in your words, or tick **Text & Dialog** too. The cover, banner and screenshots are renders from the app's own code; the flag texture was drawn with your own `mascot.js` and Inter, not an image model | [~] |
| 13 | App store links | leave empty | [x] |
| 14 | Custom noun | leave empty | [x] |
| 15 | Download & install instructions | page.md, Download & install instructions | [x] |
| 16 | Community | Comments | [x] |
| 17 | Visibility & access | Public (it already is) | [x] |
| 18 | Cover image | `itch/cover.png` (630 x 500, shown at about 315 x 250 in browse grids) | [x] |
| 19 | Gameplay video or trailer | YouTube URL, if you make a short of it. Adds "Watch trailer" to browse cards | [~] optional |
| 20 | Screenshots | page.md, Screenshots (GIF first). Delete the two old ones (they show the old flag) | [x] |

## B. Metadata ("More information")

| Field | Value | Status |
| --- | --- | --- |
| Inputs | Keyboard, Mouse | [x] |
| Accessibility | none | [x] |
| Average session | A few minutes | [x] |
| Languages | English | [x] |
| Multiplayer | none | [x] |
| Made with / Engine & tools | C++, OpenGL, Dear ImGui | [x] |
| Mature content | no | [x] |
| Links | Source: https://github.com/rgbguy/flag-ffp · Homepage: https://rgbguy.in | [x] |

## C. Edit theme

The page column is 960 px wide; the banner is made for it. On project pages the banner sits inside
the column, so it is transparent and blends into the column and background, like your profile banner.

| Setting | Value / file | Status |
| --- | --- | --- |
| Layout > Screenshots | Sidebar | [x] |
| Banner (replaces the title) | `itch/banner.png` (960 x 300, transparent) | [x] |
| Background image | `itch/background.png` (your profile tile, 512 x 512), **repeat** | [x] |
| BG colour | `#0B0D16` | [x] |
| BG2 colour (content column) | `#0B0D16`, BG2 alpha about 0.8 | [x] |
| Text colour | `#EEF1F8` | [x] |
| Link / button colour | `#FFD240` (the title yellow) | [x] |
| Header font / Body font | Inter (the brand font) | [x] |
| Custom CSS | not needed | [x] |

## D. After publishing

- [ ] Check the page logged out / in an incognito window.
- [ ] Download the zip on another PC and test the SmartScreen path.

## E. Images

| File | Size | Use |
| --- | --- | --- |
| `itch/cover.png` | 630 x 500 | Cover |
| `itch/banner.png` | 960 x 300, transparent | Banner |
| `itch/background.png` | 512 x 512 tile | Background image, repeat |
| `screenshots/flag.gif` | 520 x 292, 2.3 MB | Screenshot 1 |
| `screenshots/points.png`, `wireframe.png`, `textured.png` | 1920 x 1080 | Screenshots 2-4 |
