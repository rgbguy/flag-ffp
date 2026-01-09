@echo off
del *.exe
del *.obj
del Log.txt

:: Now compiling everything as C++ properly
cl.exe /c /EHsc /std:c++17 ^
    Window.cpp ^
    imgui.cpp ^
    imgui_draw.cpp ^
    imgui_widgets.cpp ^
    imgui_tables.cpp ^
    imgui_demo.cpp ^
    imgui_impl_opengl2.cpp ^
    imgui_impl_win32.cpp

rc.exe Window.rc

link.exe Window.obj imgui.obj imgui_demo.obj imgui_draw.obj imgui_widgets.obj imgui_tables.obj ^
    imgui_impl_opengl2.obj imgui_impl_win32.obj Window.res ^
    User32.lib GDI32.lib OpenGL32.lib /SUBSYSTEM:WINDOWS /OUT:Window.exe

Window.exe
