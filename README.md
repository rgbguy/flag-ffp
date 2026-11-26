# Flag Tutorial

Build a waving game flag step by step: points, mesh, texture and a sine wave.
C++ · Win32 · OpenGL fixed-function pipeline · Dear ImGui

![Points, then mesh, then texture, all waving](screenshots/flag.gif)

**Download for Windows:** [rgbguy.itch.io/flag-tutorial](https://rgbguy.itch.io/flag-tutorial)

| Points | Mesh | Texture |
|---|---|---|
| ![Grid of points waving](screenshots/points.png) | ![Wireframe mesh](screenshots/wireframe.png) | ![Textured flag on a pole](screenshots/textured.png) |

## How a game flag waves

Many game flags aren't cloth simulations. They're a flat grid of vertices pushed back and forth by a sine wave:

```
z = A · sin(k·x + ω·t)
```

`A` is how far the cloth moves, `k` is how many ripples fit across it, and `ω` is how fast they travel. With **Anchor Left Edge** and **Anchor To Rod** both on, the amplitude is scaled by the distance from the pole (`A · x / width`), so the edge at the pole stays still and the free end flaps the most. Games often do the same thing in a vertex shader. Here it runs on the CPU with immediate-mode OpenGL, so the whole idea fits in two short functions (`drawGrid2D` and `drawGridMesh2D` in `Window.cpp`).

## Try it in 5 steps

1. **Points.** It starts as a 10 × 10 grid. Raise **Grid X / Y Count** to make it denser.
2. **Wave.** With **Enable Flag Wave** on, every point moves in z. Set Mesh Transform → **Rotate** Y to −35 to see the wave from the side.
3. **Mesh.** Click **Connect Mesh** to join neighbouring points into quads.
4. **Texture.** Tick **Enable Texture** to wrap the image over the quads. Press **X** to see the wireframe.
5. **Pole.** Tick **Anchor Left Edge** and **Anchor To Rod** for a flag fixed to a pole.

## Controls

| Key | Action |
|---|---|
| `F` | Fullscreen on / off |
| `X` | Wireframe on / off |
| `Esc` | Quit |

Everything else is in the **Flag** panel: background colour, grid size, spacing, point size and colour, translate and rotate, points or mesh, texture on or off, and the wave settings. Drag a number to change it, or Ctrl + click to type a value.

## Build from source

You need Windows and Visual Studio 2022 with the **Desktop development with C++** workload (Visual Studio, not VS Code).

1. Open **x64 Native Tools Command Prompt for VS 2022** from the Start menu.
2. `cd` into this folder.
3. Run `run.bat`. It deletes the old build, compiles everything with `cl.exe`, links `Window.exe` and starts it.

The flag image is compiled into the exe as a resource. To use a different one, change the bitmap in `Window.rc` (`IDBITMAP_SMILEY BITMAP "rgbguy_flag.bmp"`) to any 24-bit `.bmp` and rebuild.

If you just want the app, download it from [itch.io](https://rgbguy.itch.io/flag-tutorial).

## Files

| File | What it is |
|---|---|
| `Window.cpp` | Win32 window, OpenGL setup, the grid and wave, the ImGui panel |
| `Window.h`, `Window.rc`, `rgbguy.ico`, `*.bmp` | Resource IDs, resource script, app icon, flag images |
| `imgui*.cpp`, `imgui*.h`, `imstb_*.h` | [Dear ImGui](https://github.com/ocornut/imgui) with the Win32 + OpenGL2 backends |
| `run.bat` | Build-and-run script |
| `itch/` | itch.io page kit: `page.md` (paste-ready text), `CHECKLIST.md`, cover, banner, background |
| `release/` | `README.txt` and `THIRD_PARTY_LICENSES.txt` that go in the download zip |

## Credits

Made by [RGBguy](https://rgbguy.in). UI by [Dear ImGui](https://github.com/ocornut/imgui) (Omar Cornut, MIT licence).
