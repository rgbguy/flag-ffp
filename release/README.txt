rgbguy's Flag Tutorial
======================

How do games wave a flag? Many game flags aren't cloth simulations: they're a flat grid of points
pushed back and forth by a sine wave. Flag Tutorial lets you build one yourself, one step at a
time, and see every piece.


Running it
----------
No install, no extra libraries. Unzip into a normal folder (Desktop, Downloads) and run
FlagTutorial.exe. It writes Log.txt and imgui.ini (where you left the panel) next to the exe,
so don't run it from Program Files. To remove it, delete the folder.


Build it in 5 steps
-------------------
1. Points.   It starts as a 10 x 10 grid. Raise Grid X / Y Count to make it denser.
2. Wave.     With Enable Flag Wave on, every point moves with z = A sin(k x + w t).
             Set Rotate Y to -35 to see the wave from the side.
3. Mesh.     Connect Mesh joins neighbouring points into quads.
4. Texture.  Enable Texture wraps the flag image over the quads. Press X for the wireframe.
5. Pole.     Anchor Left Edge + Anchor To Rod pin one edge to a pole; the wave grows toward
             the free end, like a real flag.

Amplitude (A) is how far the cloth moves, Wave Number (k) how many ripples fit across it, and
Omega (w) how fast they run away from the pole.


Controls
--------
F             fullscreen on / off
X             wireframe on / off
Esc           quit
Mouse         the Flag panel: grid, colours, translate / rotate, points or mesh, texture, wave.
              Drag a number to change it, or Ctrl + click to type one.


"Windows protected your PC"
---------------------------
Flag Tutorial is a small independent program without a paid code-signing certificate, so Windows
SmartScreen may warn you the first time you start it. Click "More info", then "Run anyway".


Requirements
------------
- Windows 10 or 11, 64-bit.
- A graphics card with OpenGL (it uses the classic fixed-function pipeline, so almost any PC works).


Problems?
---------
If it closes straight away, Log.txt next to the exe says how far it got. The folder must be
writable for the log to be created.


Credits
-------
Made by rgbguy (https://rgbguy.in). Source: https://github.com/rgbguy/flag-ffp
Third-party code (Dear ImGui): see THIRD_PARTY_LICENSES.txt.
