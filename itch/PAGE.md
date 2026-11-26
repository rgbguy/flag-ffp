# itch.io page kit: Flag Tutorial

Page: https://rgbguy.itch.io/flag-tutorial

Everything below goes into **Edit project** or **Edit theme** on itch.io. To keep the formatting, open this file on GitHub (rendered), select the description, then copy and paste it into the itch editor. Headings, lists and tables carry over.

## 1. Images

| itch field | File | Size |
|---|---|---|
| Cover image (Edit project, right column) | `itch/cover.png` | 630 × 500 (itch's recommended size) |
| Banner (Edit theme → Images → Banner) | `itch/banner.png` | 960 × 300, transparent: it has no box of its own and melts into the page background |
| Background image (Edit theme → Images → Background, repeat) | `itch/background.png` | 512 × 512 tile, the same one as your profile |
| Screenshots (Edit project, right column), in this order | `screenshots/flag.gif`, `screenshots/points.png`, `screenshots/wireframe.png`, `screenshots/textured.png` | 1920 × 1080 stills; the GIF is 520 × 292, 2.3 MB |
| Download (Uploads) | `itch/FlagTutorial-Windows.zip` (not in git, made locally) | Replaces `Flag.7z`. New build: the flag now shows your mascot and "RGB GUY", the window title is "rgbguy's Flag Tutorial", and the icon is your gamepad logo |

These replace the two current screenshots. itch recommends 3 to 5, a GIF counts as one, and the first screenshot is the one shown in pop-ups on browse pages.
Once you upload the banner, it replaces the page title, so you don't need both.

## 2. Short description or tagline

> Build a waving game flag step by step: points, mesh, texture and a sine wave.

## 3. Description (copy from here down to section 4)

---

## How do games wave a flag?

Many game flags aren't cloth simulations at all. They're a flat grid of points pushed back and forth by a sine wave. This small app lets you build one yourself, one step at a time, and see every piece.

## Try it in 5 steps

1. **Points.** It starts as a 10 × 10 grid of points. Raise **Grid X / Y Count** to make it denser.
2. **Wave.** With **Enable Flag Wave** on, every point moves with **z = A · sin(k·x + ω·t)**. Turn the grid (Mesh Transform → **Rotate**, Y = −35) to see the wave from the side.
3. **Mesh.** Click **Connect Mesh** to join neighbouring points into quads.
4. **Texture.** Tick **Enable Texture** to wrap an image over the quads. Press **X** to see the wireframe.
5. **Pole.** Tick **Anchor Left Edge** and **Anchor To Rod**. The edge at the pole stays still and the wave grows toward the free end, like a real flag.

## What the sliders do

| Slider | What it changes |
|---|---|
| Amplitude (A) | How far the cloth moves |
| Wave Number (k) | How many ripples fit across the flag |
| Omega (ω) | How fast the ripples travel away from the pole |
| Grid X / Y Count, Grid Spacing | Resolution and size of the cloth |
| Translate / Rotate | Move and turn the flag to look at it from any angle |
| Background, Grid Color, Point Size | Looks |

## Controls

| Key | Action |
|---|---|
| **F** | Fullscreen on / off |
| **X** | Wireframe on / off |
| **Esc** | Quit |

Use the mouse on the **Flag** panel. Drag the Translate / Rotate numbers to change them, or Ctrl + click any field to type a value.

## Why it matters for games

Games often do exactly this in a vertex shader: the flag is sent to the GPU once as a flat grid, and every frame each vertex is pushed by a sine wave (often a few of them mixed together). It's cheap and looks convincing. This demo does the same maths on the CPU with OpenGL's fixed-function pipeline, so the code stays short and easy to read.

## System requirements

- Windows 10 or 11 (64-bit)
- Any graphics card with OpenGL. It uses the classic fixed-function pipeline, so even old integrated GPUs work.

## Install

1. Download and extract into a normal folder (Desktop, Downloads). Not inside Program Files.
2. Run the `.exe`.
3. If Windows shows "Windows protected your PC", click **More info → Run anyway**. The app isn't code-signed.

The app writes a small `Log.txt` next to the exe, which is why the folder must be writable.

## Source code

Open source on GitHub: **https://github.com/rgbguy/flag-ffp**
C++ · Win32 · OpenGL (fixed-function) · Dear ImGui

## Credits

Made by **RGBguy**, more at [rgbguy.in](https://rgbguy.in).
UI by [Dear ImGui](https://github.com/ocornut/imgui) (Omar Cornut, MIT licence).

---

## 4. Metadata (Edit project)

| Field | Value |
|---|---|
| Kind of project | Downloadable |
| Classification | Games, with Genre **Educational** (or Tools, to sit next to Spirograph Maker) |
| Release status | Released |
| Pricing | Free (or "$0 or donate" if you'd like tips) |
| Upload | Upload `itch/FlagTutorial-Windows.zip`, tick **Windows**, and delete the old `Flag.7z` (Windows 10 can't open `.7z` without 7-Zip) |
| Tags (max 10) | `educational`, `gamedev`, `tutorial`, `opengl`, `graphics`, `math`, `flag`, `simulation`, `cpp`, `imgui` |
| Made with | C++, OpenGL, Dear ImGui |
| Inputs | Keyboard, Mouse |
| Languages | English |
| Average session | A few minutes |
| Links | Source code: https://github.com/rgbguy/flag-ffp · Homepage: https://rgbguy.in |
| AI disclosure | Your call, based on how the app was made. The cover, banner and screenshots are renders from the app itself, not AI images. |
| Trailer (optional) | A YouTube link to a short of the app adds a "Watch trailer" button on browse pages |

## 5. Theme (Edit theme)

| Setting | Value |
|---|---|
| BG | `#0B0D16` (your profile's base colour) |
| Background image | `itch/background.png`, repeat |
| BG2 | `#0B0D16`, BG2 alpha about 80% (More options). The tile shows faintly through the column, and the transparent banner sits on it with no edge. |
| Text | `#EEF1F8` |
| Link / Buttons | `#FFD240` (the title yellow) |
| Header font / Body font | Inter (Google Fonts) |
| Screenshots | Sidebar |
