# Flag Tutorial: itch.io page

Paste-ready. Placeholders: `{YOUTUBE_URL}` (optional).
Page: https://rgbguy.itch.io/flag-tutorial. The field-by-field order is in `CHECKLIST.md`.

## Fields

| Field | Value |
| --- | --- |
| Title | Flag Tutorial |
| Tagline | Build a waving game flag step by step: points, mesh, texture and a sine wave. |
| Kind / Classification | Downloadable · Games |
| Release status | Released |
| Pricing | $0 or donate |
| Upload | `FlagTutorial-windows-x64.zip`, tick **Windows** (delete the old `Flag.7z`) |
| Genre | Educational |
| Tags | educational, gamedev, tutorial, opengl, graphics, math, flag, simulation, sandbox, imgui |
| AI disclosure | your call: see `CHECKLIST.md` row 12 |
| Inputs | Keyboard, Mouse |
| Average session | A few minutes |
| Languages | English |
| Made with | C++, OpenGL, Dear ImGui |
| Trailer | `{YOUTUBE_URL}` |

## Description (paste into the HTML view)

```html
<h2>How do games wave a flag?</h2>

<p>Many game flags aren't cloth simulations at all. They're a flat grid of points pushed back and
forth by a sine wave. Flag Tutorial lets you build one yourself, one step at a time, and see every
piece.</p>

<h3>Build it in 5 steps</h3>
<ol>
  <li><strong>Points.</strong> It starts as a 10 x 10 grid. Raise Grid X / Y Count to make it denser.</li>
  <li><strong>Wave.</strong> With Enable Flag Wave on, every point moves with z = A sin(kx + wt). Set
  Rotate Y to -35 to see the wave from the side.</li>
  <li><strong>Mesh.</strong> Connect Mesh joins neighbouring points into quads.</li>
  <li><strong>Texture.</strong> Enable Texture wraps the flag image over the quads. Press X for the
  wireframe.</li>
  <li><strong>Pole.</strong> Anchor Left Edge and Anchor To Rod pin one edge to a pole, and the wave
  grows toward the free end, like a real flag.</li>
</ol>

<h3>What the sliders do</h3>
<ul>
  <li><strong>Amplitude (A)</strong>: how far the cloth moves</li>
  <li><strong>Wave Number (k)</strong>: how many ripples fit across the flag</li>
  <li><strong>Omega (w)</strong>: how fast the ripples run away from the pole</li>
  <li><strong>Grid count, spacing, translate, rotate, colours</strong>: size, resolution and looks</li>
</ul>

<h3>Controls</h3>
<ul>
  <li><strong>F</strong>: fullscreen</li>
  <li><strong>X</strong>: wireframe on / off</li>
  <li><strong>Esc</strong>: quit</li>
</ul>
<p>Everything else is in the Flag panel. Drag a number to change it, or Ctrl + click to type one.</p>

<h3>Why it matters for games</h3>
<p>Games often do exactly this in a vertex shader: the flag goes to the GPU once as a flat grid,
and every frame each vertex is pushed by a sine wave. It's cheap and looks convincing. Here the
same maths runs on the CPU with OpenGL's fixed-function pipeline, so the code stays short. The
source is on GitHub: <a href="https://github.com/rgbguy/flag-ffp">github.com/rgbguy/flag-ffp</a>.</p>

<p>One small .exe (3.7 MB), C++ and OpenGL, no engine. Windows 10 or 11 (64-bit) and any graphics
card with OpenGL.</p>

<p><small>UI: Dear ImGui by Omar Cornut (MIT licence). More from rgbguy at
<a href="https://rgbguy.in">rgbguy.in</a>.</small></p>
```

## Download & install instructions

```
No install, no extra libraries.

1. Unzip into a normal folder (Desktop, Downloads) and run FlagTutorial.exe.
2. If Windows says "Windows protected your PC": More info > Run anyway (it's an unsigned indie app).

Needs Windows 10 or 11 (64-bit) and a graphics driver with OpenGL.

It writes Log.txt and imgui.ini (where you left the panel) next to the exe, so don't run it from
Program Files.
Quit: Esc.
Uninstall: delete the folder.
```

## Screenshots, in upload order (captions for alt text)

1. `screenshots/flag.gif`: "Points, then a mesh, then a texture, all moved by one sine wave."
2. `screenshots/points.png`: "A 30 x 20 grid of points pushed by z = A sin(kx + wt)."
3. `screenshots/wireframe.png`: "Connect Mesh joins the points into quads."
4. `screenshots/textured.png`: "Texture on and pinned to a pole: the wave grows toward the free end."
