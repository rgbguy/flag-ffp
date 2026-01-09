/*
 *   Copyright (c) 2025 
 *   All rights reserved.
 */
// win32 headers
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>

// OpenGl related headers
#include <gl/GL.h>

// Custom headers
#include "Window.h"
#include "math.h"
// OpenGl related headers
#include <gl/GLU.h>

//================================IMGUI==============================================
#include "imgui.h"
#include "imgui_impl_opengl2.h"
#include "imgui_impl_win32.h"

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

static bool show_demo_window = false;
static ImVec4 clear_color = ImVec4(0.0f, 0.0f, 0.0f, 1.00f);
static bool g_ImGuiInitialized = false;  // GLOBAL
static float textureSlider = 1.0f; //slider value for texture panning demo
static int counter = 1; //counter for texture uv scale

void IMGUI_initialize();
void IMGUI_display();
void IMGUI_uninitialize();
//===================================================================================

static bool showGridPoints = true;
static bool showGridMesh   = false;
static bool enableTexture = true;
static bool showWireframe = false;

//================ GRID PARAMETERS ===================
static int gridCountX = 10;
static int gridCountY = 10;
static float gridSpacing = 0.2f;
static float gridPointSize = 5.0f;
static ImVec4 gridColor = ImVec4(1.0f, 1.0f, 0.0f, 1.0f);

static float meshTranslate[3] = { 0.0f, 0.0f, 0.0f }; // x, y, z
static float meshRotate[3]    = { 0.0f, 0.0f, 0.0f }; // degrees: x, y, z
static bool anchorLeftEdge = false;
static bool anchorToRod = false;

//====================================================

//================ FLAG WAVE PARAMETERS ===================
static bool enableFlagWave = true;

static float flagAmplitude = 0.2f;   // A
static float flagK = 4.0f;           // k
static float flagOmega = -2.0f;       // ω
static float flagTime = 0.0f;        // t
//=========================================================

// OpenGl related libraries
#pragma comment(lib, "opengl32.lib")
#pragma comment(lib, "glu32.lib")

// Macros
#define WIN_WIDTH 800
#define WIN_HEIGHT 600


// Global function declarations
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

// Global variable declarations

// Active window related variables
BOOL gbActiveWindow = FALSE;

// Exit key press related
BOOL gbEscapeKeyIsPressed = FALSE;

// Variables related to full screen
BOOL gbFullScreen = FALSE;
HWND ghwnd = NULL;
DWORD dwStyle;
WINDOWPLACEMENT wpPrev;

// Variables related to file I/O
char gszLogFileName[] = "Log.txt";
FILE *gpFile = NULL;

// OpenGl related global variables
HDC ghdc = NULL;
HGLRC ghrc = NULL;

GLuint texture_smiley;

// Entry-point function
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpszCmdLine, int iCmdShow)
{
    // Fucntion declaration
    int initialize(void);
    void display(void);
    void update(void);
    void unintialize(void);

    // Variable declarations
    WNDCLASSEX wndclass;
    HWND hwnd;
    MSG msg;
    TCHAR szAppName[] = TEXT("RTR6");
    BOOL bDone = FALSE;

    // code
    
    // Create log file
    gpFile = fopen(gszLogFileName, "w");
    if (gpFile == NULL)
    {
        MessageBox(NULL, TEXT("Log file creation failed!"), TEXT("Error!"), MB_OK);
        exit(0);
    }
    else
    {
        fprintf(gpFile, "Program started successfully \n");
    }

    // Window class initialization
    wndclass.cbSize = sizeof(WNDCLASSEX);
    wndclass.style = CS_HREDRAW | CS_VREDRAW | CS_OWNDC; // DC -> Device context. Keep in fixed memory.
    wndclass.cbClsExtra = 0;
    wndclass.cbWndExtra = 0;
    wndclass.lpfnWndProc = WndProc;
    wndclass.hInstance = hInstance;
    wndclass.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);
    wndclass.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(MYICON));
    wndclass.hCursor = LoadCursor(NULL, IDC_ARROW);
    wndclass.lpszClassName = szAppName;
    wndclass.lpszMenuName = NULL;
    wndclass.hIconSm = LoadIcon(hInstance, MAKEINTRESOURCE(MYICON));

    // Registration of Window class
    RegisterClassEx(&wndclass);

    // Find screen center coordinates
    int screenWidth = GetSystemMetrics(SM_CXSCREEN);
    int screenHeight = GetSystemMetrics(SM_CYSCREEN);

    // Create Window
    hwnd = CreateWindowEx(WS_EX_APPWINDOW,
                        szAppName,
                        TEXT("Sagar Kalbande - Smiley"),
                        WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN | WS_CLIPSIBLINGS | WS_VISIBLE,
                        screenWidth/2 - WIN_WIDTH/2,
                        screenHeight/2 - WIN_HEIGHT/2,
                        WIN_WIDTH,
                        WIN_HEIGHT,
                        NULL,
                        NULL,
                        hInstance,
                        NULL);

    ghwnd = hwnd;

    // Show window
    ShowWindow(hwnd, iCmdShow);

    // Paint background of window
    UpdateWindow(hwnd);

    // Initialize
    int result = initialize();

    if (result != 0)
    {
        fprintf(gpFile, "initiaize() failed \n");
        DestroyWindow(hwnd);
        hwnd = NULL;
    }
    else
    {
        fprintf(gpFile, "initialize() completed successfully \n");
    }

    // Set this window as foreground and active window
    SetForegroundWindow(hwnd);
    SetFocus(hwnd);

    // Game loop
    while (bDone == FALSE)
    {
        if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) // GetMessage would only render when some message/input is called
        {
            if (msg.message == WM_QUIT)
            {
                bDone = TRUE;
            }
            else
            {
                TranslateMessage(&msg);
                DispatchMessage(&msg);
            }
        }
        else
        {
            if (gbActiveWindow == TRUE)
            {
                if (gbEscapeKeyIsPressed == TRUE)
                {
                    bDone = TRUE;
                }

                // Render
                display();

                // Update
                update();
            }
        }
    }

    // Uninitialize
    unintialize();

    return((int)msg.wParam);
}

// Callback function
LRESULT CALLBACK WndProc(HWND hwnd, UINT iMsg, WPARAM wParam, LPARAM lParam) // wPARAM 16 bit -> internally WORD - UINT - unsigned int (c) divided in HIBYTE/LOBYTE each 8 bit. Simlarly LPARAM (32 bit) -> LOWORD and HWORD 
{
    // functin prototype
    void toggleFullscreen(void);
    void resize(int, int);
    void unintialize(void);
//================================IMGUI==============================================
    ImGui_ImplWin32_WndProcHandler(hwnd, iMsg, wParam, lParam);
//===================================================================================

    // code
    switch(iMsg)
    {
        case WM_CREATE: // Essentially awake function
            ZeroMemory((void*)&wpPrev, sizeof(WINDOWPLACEMENT)); 
            wpPrev.length = sizeof(WINDOWPLACEMENT);
            break;
        case WM_SETFOCUS:
            gbActiveWindow = TRUE;
            break;
        case WM_KILLFOCUS:
            //gbActiveWindow = FALSE;
        case WM_ERASEBKGND:
            return(0);
        case WM_SIZE: //lParam -> LOWORD contains width, HIWORD contains height
            resize(LOWORD(lParam), HIWORD(lParam));
            break;
        case WM_KEYDOWN:
            switch (wParam)
            {
                case VK_ESCAPE:
                    gbEscapeKeyIsPressed = TRUE;
                    break;
                default:
                    break;
            }
            break;
        case WM_CHAR:
            switch (wParam)
            {
                case 'F':
                case 'f':
                    if (gbFullScreen == FALSE)
                    {
                        toggleFullscreen();
                        gbFullScreen = TRUE;
                    }
                    else
                    {
                        toggleFullscreen();
                        gbFullScreen = FALSE;
                    }
                    break;
                case 'x':
                case 'X':
                    showWireframe = !showWireframe;
                    break;
                default:
                    break;
            }
            break;
        case WM_CLOSE:
            unintialize();
            break;
        case WM_DESTROY:
            PostQuitMessage(0);
            break;
        default:
            break;
    }

    return(DefWindowProc(hwnd, iMsg, wParam, lParam));
}

void toggleFullscreen(void)
{
    // Variable decalrations // Stub function - function with no body
    MONITORINFO mi;

    // code
    if (gbFullScreen == FALSE)
    {
        dwStyle = GetWindowLong(ghwnd, GWL_STYLE);
        if (dwStyle & WS_OVERLAPPEDWINDOW)
        {
            ZeroMemory((void*)&mi, sizeof(MONITORINFO));
            mi.cbSize = sizeof(MONITORINFO);

            if (GetWindowPlacement(ghwnd, &wpPrev) && GetMonitorInfo(MonitorFromWindow(ghwnd, MONITORINFOF_PRIMARY), &mi))
            {
                SetWindowLong(ghwnd, GWL_STYLE, dwStyle & ~WS_OVERLAPPEDWINDOW);
                SetWindowPos(ghwnd, HWND_TOP, mi.rcMonitor.left, mi.rcMonitor.top, mi.rcMonitor.right - mi.rcMonitor.left, mi.rcMonitor.bottom - mi.rcMonitor.top, SWP_NOZORDER | SWP_FRAMECHANGED);
            }
        }
        //ShowCursor(FALSE);
    }
    else
    {
        SetWindowPlacement(ghwnd, &wpPrev);
        SetWindowLong(ghwnd, GWL_STYLE, dwStyle | WS_OVERLAPPEDWINDOW);
        SetWindowPos(ghwnd, HWND_TOP, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOOWNERZORDER | SWP_NOZORDER | SWP_FRAMECHANGED);
        //ShowCursor(TRUE);
    }
}

int initialize(void)
{
    // Function declaration
    void printGLInfo(void);
    BOOL loadGLTexture(GLuint* texture, TCHAR imageResourceID[]);
    void resize(int, int);

    // Variable declaration
    PIXELFORMATDESCRIPTOR pfd; // How the info should be sent from GPU to monitor
    int iPixelFormatIndex = 0;

    // code

    // PixelFormatDescriptor initialization // Can also use memset
    ZeroMemory((void*)&pfd, sizeof(PIXELFORMATDESCRIPTOR));

    pfd.nSize = sizeof(PIXELFORMATDESCRIPTOR);
    pfd.nVersion = 1;
    pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
    pfd.iPixelType = PFD_TYPE_RGBA;
    pfd.cColorBits = 32;
    pfd.cRedBits = 8;
    pfd.cGreenBits = 8;
    pfd.cBlueBits = 8;
    pfd.cAlphaBits = 8;
    pfd.cDepthBits = 32;

    // Get dc
    ghdc = GetDC(ghwnd);

    if (ghdc == NULL)
    {
        fprintf(gpFile, "GetDC function failed! \n");
        return(-1);
    }

    // Get matching pixel format index using hdc and pfd
    iPixelFormatIndex = ChoosePixelFormat(ghdc, &pfd);

    if (iPixelFormatIndex == 0)
    {
        fprintf(gpFile, "ChoosePixelFormat function failed! \n");
        return(-2);
    }

    // Select the pixelformat of found index
    if (SetPixelFormat(ghdc, iPixelFormatIndex, &pfd) == FALSE)
    {
        fprintf(gpFile, "SetPixelFormat function failed! \n");
        return(-3);
    }

    // Create rendering context using hdc, pfd and chosen pixel format
    ghrc = wglCreateContext(ghdc);

    if (ghrc == NULL)
    {
        fprintf(gpFile, "wglCreateContext function failed! \n");
        return(-4);
    }

    // Make this rendering context as current context
    if (wglMakeCurrent(ghdc, ghrc) == FALSE)
    {
        fprintf(gpFile, "wglMakeCurrent function failed! \n");
        return(-5);
    }

    printGLInfo();

    // From here onwards OpenGl code starts
    // depth related code
    glShadeModel(GL_SMOOTH);
    glClearDepth(1.0f); // clear the depth value
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);
    glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);
    
    if(loadGLTexture(&texture_smiley, MAKEINTRESOURCE(IDBITMAP_SMILEY)) == FALSE)
    {
        fprintf(gpFile, "loadGLTexture texture_smiley failed");
        return (-7);
    }
    glEnable(GL_TEXTURE_2D);

    // Tell Opengl to chose the color to clear the screen
    glClearColor(clear_color.x, clear_color.y, clear_color.z, 1.0f);

    //warmup resize
    resize(WIN_WIDTH, WIN_HEIGHT);

//================================IMGUI==============================================
    IMGUI_initialize();
//===================================================================================

    g_ImGuiInitialized = true;
    return(0);
}

float time = 0;
void display(void)
{
    void drawGrid2D();
    void drawGridMesh2D();

    glPointSize(gridPointSize); 
    if (showWireframe)
    {
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    }
    else
    {
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    }

    glClearColor(clear_color.x, clear_color.y, clear_color.z, 1.0f);

    // Clear OpenGl buffers
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // code
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // Camera transform
    glTranslatef(0.0f, 0.0f, -3.0f);

    // Mesh transform (order matters!)
    glTranslatef(meshTranslate[0], meshTranslate[1], meshTranslate[2]);
    glRotatef(meshRotate[0], 1.0f, 0.0f, 0.0f); // X
    glRotatef(meshRotate[1], 0.0f, 1.0f, 0.0f); // Y
    glRotatef(meshRotate[2], 0.0f, 0.0f, 1.0f); // Z


    // Disable texture for grid
    if (showGridMesh)
    {
        drawGridMesh2D();
    }
    else if (showGridPoints)
    {
        glDisable(GL_TEXTURE_2D);
        drawGrid2D();
    }



//================================IMGUI==============================================
    IMGUI_display();
//================================IMGUI==============================================
    // Swap the buffers
    SwapBuffers(ghdc);
}

void update(void)
{
    flagTime += 0.015f;
}

void printGLInfo(void)
{
    // code

    // Print OpenGl information
    fprintf(gpFile, "OPENGL INFORMATION \n");
    fprintf(gpFile, "****************** \n");
    fprintf(gpFile, "OpenGl Vendor : %s \n", glGetString(GL_VENDOR));
    fprintf(gpFile, "OpenGl Renderer : %s \n", glGetString(GL_RENDERER));
    fprintf(gpFile, "OpenGl Version : %s \n", glGetString(GL_VERSION));
    fprintf(gpFile, "****************** \n");
}

void resize(int width, int height)
{
    // code

    // If height becomes zero, then make height 1
    if (height <= 0)
    {
        height = 1;
    }

    // Set viewport
    glViewport(0, 0, (GLsizei)width, (GLsizei)height);

    //set matrix projection mode
    glMatrixMode(GL_PROJECTION);

    //set to indentity matrix
    glLoadIdentity(); //jya matrix la select kela latest, tyala identity kar

    //do perspective projection
    gluPerspective(45.0f, (GLfloat)width/(GLfloat)height, 0.1f, 100.0f);

}

void unintialize(void)
{
    // Fucntion declaration
    void toggleFullscreen(void);


    // If fullscreen restore to normal before exiting
    if (gbFullScreen == TRUE)
    {
        toggleFullscreen();
        gbFullScreen = FALSE;
    }

    // Make hdc as current context by releasing renderic context as current context
    if (wglGetCurrentContext() == ghrc)
    {
        wglMakeCurrent(NULL, NULL);
    }

    // Delete the rendering context
    if (ghrc)
    {
        wglDeleteContext(ghrc);
    }
    ghrc = NULL;

    // Release the dc
    if (ghdc)
    {
        ReleaseDC(ghwnd, ghdc);
    }
    ghrc = NULL;

    // Destroy window
    if (ghwnd)
    {
        DestroyWindow(ghwnd);
    }
    ghwnd = NULL;

    if (texture_smiley)
    {
        glDeleteTextures(1, &texture_smiley);
        texture_smiley = 0;
    }
    

    // Close the file
    if (gpFile)
    {
        fprintf(gpFile, "Program terminated successfully \n");
        fclose(gpFile);
        gpFile = NULL;
    }

//================================IMGUI==============================================
    IMGUI_uninitialize();
//===================================================================================

}


BOOL loadGLTexture(GLuint* texture, TCHAR imageResourceID[])
{
    //variable declarations
    HBITMAP hBitmap = NULL;
    BITMAP bmp;

    BOOL bResult = FALSE;

    //code
    //load the bitmap as image
    hBitmap = (HBITMAP)LoadImage(GetModuleHandle(NULL), imageResourceID, IMAGE_BITMAP, 0, 0, LR_CREATEDIBSECTION);

    if(hBitmap)
    {
        bResult = TRUE;

        //get bitmap structure from the loaded bitmap image
        GetObject(hBitmap, sizeof(BITMAP), &bmp);

        //generate OPENGL texture object
        glGenTextures(1, texture);

        //bind to the newly creature empty structure object
        glBindTexture(GL_TEXTURE_2D, *texture);

        //unpack the image in memory for faster loading
        glPixelStorei(GL_UNPACK_ALIGNMENT, 4); //4 stands for rgba

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);

        gluBuild2DMipmaps(GL_TEXTURE_2D, 3, bmp.bmWidth, bmp.bmHeight, GL_BGR_EXT, GL_UNSIGNED_BYTE, bmp.bmBits);
        glBindTexture(GL_TEXTURE_2D, 0);
        DeleteObject(hBitmap);
        hBitmap = NULL;
    }

    return bResult;
}


//================================IMGUI==============================================

void IMGUI_initialize()
{
    // Setup Dear ImGui context
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;   // Enable Keyboard Controls
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;    // Enable Gamepad Controls

    // Setup Dear ImGui style
    ImGui::StyleColorsDark();
    //ImGui::StyleColorsClassic();

    // Setup Platform/Renderer backends
    ImGui_ImplWin32_InitForOpenGL(ghwnd);
    ImGui_ImplOpenGL2_Init();
}

void IMGUI_display()
{
    ImGuiIO& io = ImGui::GetIO();

    // Start the Dear ImGui frame
    ImGui_ImplOpenGL2_NewFrame();
    ImGui_ImplWin32_NewFrame();
    ImGui::NewFrame();
    // 1. Show the big demo window (Most of the sample code is in ImGui::ShowDemoWindow()! You can browse its code to learn more about Dear ImGui!).
    if (show_demo_window)
        ImGui::ShowDemoWindow(&show_demo_window);
    // 2. Show a simple window that we create ourselves. We use a Begin/End pair to create a named window.
    {
        ImGui::Begin("Flag");

        ImGui::Separator();
        ImGui::Text("Clear Color");
        ImGui::ColorEdit4("Background", (float*)&clear_color);

        ImGui::Separator(); ImGui::Text("2D Grid Controls");
        ImGui::SliderInt("Grid X Count", &gridCountX, 1, 100);
        ImGui::SliderInt("Grid Y Count", &gridCountY, 1, 100);
        ImGui::SliderFloat("Grid Spacing", &gridSpacing, 0.05f, 1.0f);
        ImGui::SliderFloat("Point Size", &gridPointSize, 1.0f, 10.0f);
        ImGui::ColorEdit4("Grid Color", (float*)&gridColor);

        ImGui::Separator();
        ImGui::Text("Mesh Transform");

        // Translation
        ImGui::DragFloat3("Translate", meshTranslate, 0.01f);

        // Rotation (degrees)
        ImGui::DragFloat3("Rotate", meshRotate, 1.0f);


        ImGui::Separator();
        ImGui::Text("Grid Render Mode");
        ImGui::Separator();
        ImGui::Text("Mesh Options");
        ImGui::Checkbox("Enable Texture", &enableTexture);
        if (ImGui::Button("Show Points"))
        {
            showGridPoints = true;
            showGridMesh = false;
        }
        ImGui::SameLine();
        if (ImGui::Button("Connect Mesh"))
        {
            showGridPoints = false;
            showGridMesh = true;
        }

        ImGui::Separator();
        ImGui::Text("Flag Wave Controls");
        ImGui::Checkbox("Enable Flag Wave", &enableFlagWave);
        ImGui::SliderFloat("Amplitude", &flagAmplitude, 0.0f, 1.0f);
        ImGui::SliderFloat("Wave Number (k)", &flagK, 0.1f, 20.0f);
        ImGui::SliderFloat("Omega (Speed)", &flagOmega, -10.0f, -0.2f);

        ImGui::Checkbox("Anchor Left Edge (Pole)", &anchorLeftEdge);
        ImGui::Checkbox("Anchor To Rod (Amplitude Falloff)", &anchorToRod);

        ImGui::End();
    }
    // Rendering
    ImGui::Render();
    ImGui_ImplOpenGL2_RenderDrawData(ImGui::GetDrawData());
}

void IMGUI_uninitialize()
{
    if (g_ImGuiInitialized)
    {
        ImGui_ImplOpenGL2_Shutdown();
        ImGui_ImplWin32_Shutdown();
        ImGui::DestroyContext();
        g_ImGuiInitialized = false;
    }
}

void drawGrid2D()
{
    glColor4f(gridColor.x, gridColor.y, gridColor.z, 1.0f);
    float startX = anchorLeftEdge ? 0.0f
        : -(gridCountX - 1) * gridSpacing * 0.5f;

    float startY = -(gridCountY - 1) * gridSpacing * 0.5f;

    float width = (gridCountX - 1) * gridSpacing;

    glBegin(GL_POINTS);

    for (int y = 0; y < gridCountY; y++)
    {
        for (int x = 0; x < gridCountX; x++)
        {
            float px = startX + x * gridSpacing;
            float py = startY + y * gridSpacing;
            float z  = 0.0f;

            if (enableFlagWave)
            {
                float amp = flagAmplitude;

                if (anchorToRod && anchorLeftEdge)
                {
                    float falloff = px / width; // 0 at pole → 1 at free end
                    falloff = fmaxf(0.0f, fminf(falloff, 1.0f));
                    amp *= falloff;
                }

                z = amp * sinf(flagK * px + flagOmega * flagTime);
            }

            glVertex3f(px, py, z);
        }
    }

    glEnd();
}

void drawGridMesh2D()
{
    if (enableTexture)
    {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, texture_smiley);
        glColor4f(1.0, 1.0, 1.0, 1.0f);
    }
    else
    {
        glDisable(GL_TEXTURE_2D);
        glColor4f(gridColor.x, gridColor.y, gridColor.z, 1.0f);
    }

    float startX = anchorLeftEdge ? 0.0f
        : -(gridCountX - 1) * gridSpacing * 0.5f;

    float startY = -(gridCountY - 1) * gridSpacing * 0.5f;

    float width = (gridCountX - 1) * gridSpacing;
    float t = flagTime;

    auto computeZ = [&](float px)
    {
        if (!enableFlagWave)
            return 0.0f;

        float amp = flagAmplitude;

        if (anchorToRod && anchorLeftEdge)
        {
            float falloff = px / width;
            falloff = fmaxf(0.0f, fminf(falloff, 1.0f));
            amp *= falloff;
        }

        return amp * sinf(flagK * px + flagOmega * t);
    };

    glBegin(GL_QUADS);

    for (int y = 0; y < gridCountY - 1; y++)
    {
        for (int x = 0; x < gridCountX - 1; x++)
        {
            float x0 = startX + x * gridSpacing;
            float y0 = startY + y * gridSpacing;
            float x1 = startX + (x + 1) * gridSpacing;
            float y1 = startY + (y + 1) * gridSpacing;

            float u0 = (float)x / (gridCountX - 1);
            float v0 = (float)y / (gridCountY - 1);
            float u1 = (float)(x + 1) / (gridCountX - 1);
            float v1 = (float)(y + 1) / (gridCountY - 1);

            float z00 = computeZ(x0);
            float z10 = computeZ(x1);
            float z01 = computeZ(x0);
            float z11 = computeZ(x1);

            glTexCoord2f(u0, v1); glVertex3f(x0, y1, z01);
            glTexCoord2f(u1, v1); glVertex3f(x1, y1, z11);
            glTexCoord2f(u1, v0); glVertex3f(x1, y0, z10);
            glTexCoord2f(u0, v0); glVertex3f(x0, y0, z00);
        }
    }

    glEnd();

    glBindTexture(GL_TEXTURE_2D, 0);
}


