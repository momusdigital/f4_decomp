#include "f4_common.h"

typedef struct HWND__ *HWND;
typedef struct HINSTANCE__ *HINSTANCE;
typedef struct HICON__ *HICON;
typedef struct HBRUSH__ *HBRUSH;
typedef struct HMENU__ *HMENU;
typedef unsigned long DWORD;
typedef intptr_t (__stdcall *WNDPROC)(HWND, unsigned, uintptr_t, intptr_t);
struct WNDCLASSA {
    unsigned style;
    WNDPROC lpfnWndProc;
    int cbClsExtra, cbWndExtra;
    HINSTANCE hInstance;
    HICON hIcon, hCursor;
    HBRUSH hbrBackground;
    const char *lpszMenuName, *lpszClassName;
};
struct RECT { long left, top, right, bottom; };
enum { CS_VREDRAW = 1, CS_HREDRAW = 2, BLACK_BRUSH = 4, SM_CXSCREEN = 0,
    SM_CYSCREEN = 1, SW_SHOW = 5, SWP_NOSIZE = 1, WS_CAPTION = 0xc00000 };
const DWORD WS_POPUP = 0x80000000UL;
#define HWND_TOPMOST ((HWND)(intptr_t)-1)
extern "C" {
    __declspec(dllimport) void *__stdcall GetStockObject(int);
    __declspec(dllimport) unsigned short __stdcall RegisterClassA(const WNDCLASSA *);
    __declspec(dllimport) int __stdcall GetSystemMetrics(int);
    __declspec(dllimport) int __stdcall SetRect(RECT *, int, int, int, int);
    __declspec(dllimport) int __stdcall AdjustWindowRect(RECT *, DWORD, int);
    __declspec(dllimport) HWND __stdcall CreateWindowExA(DWORD, const char *, const char *, DWORD,
        int, int, int, int, HWND, HMENU, HINSTANCE, void *);
    __declspec(dllimport) int __stdcall ShowWindow(HWND, int);
    __declspec(dllimport) int __stdcall SetForegroundWindow(HWND);
    __declspec(dllimport) HWND __stdcall SetFocus(HWND);
    __declspec(dllimport) int __stdcall SetWindowPos(HWND, HWND, int, int, int, int, unsigned);
}

namespace BSGraphics {
struct RendererInitOSData {
    HWND hWnd;
    HINSTANCE hInstance;
    WNDPROC pWndProc;
    HICON hIcon;
    const char *pClassName;
    unsigned uiAdapter;
    int bCreateSwapChainRenderTarget;
};
struct RendererWindow {
    HWND hWnd;
    int iWindowX, iWindowY;
    long uiWindowWidth, uiWindowHeight;
    void *pSwapChain;
    char SwapChainRenderTarget[48];
};
struct RendererData {
    char adapterAndRefresh[0x2c];
    int bFullScreen;
    bool bAppFullScreen, bBorderlessWindow;
    char deviceAndContext[0x58 - 0x32];
    RendererWindow RenderWindowA[32];
    char renderTargetsAndLock[0x25a8 - 0xa58];
    const char *pClassName;
    HINSTANCE hInstance;
};
}
extern BSGraphics::RendererData *BSGraphics_pData;
extern bool BSGraphics_bMaximizeWindow_uValue_str, BSGraphics_bTopMostWindow_uValue_str;
extern int BSGraphics_gState_uiScreenWidth, BSGraphics_gState_uiScreenHeight;

namespace BSGraphics {
// src: PC_PDB_2019 0x141d17e10
void InitWindows(const RendererInitOSData &aOSData) {
    BSGraphics_pData->hInstance = aOSData.hInstance;
    BSGraphics_pData->pClassName = aOSData.pClassName;
    WNDCLASSA wndClass;
    wndClass.style = CS_HREDRAW | CS_VREDRAW;
    wndClass.lpfnWndProc = aOSData.pWndProc;
    wndClass.cbClsExtra = 0;
    wndClass.cbWndExtra = 0;
    wndClass.hInstance = aOSData.hInstance;
    wndClass.hIcon = aOSData.hIcon;
    wndClass.hCursor = 0;
    wndClass.hbrBackground = static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH));
    wndClass.lpszMenuName = 0;
    wndClass.lpszClassName = aOSData.pClassName;
    RegisterClassA(&wndClass);

    int width = BSGraphics_gState_uiScreenWidth;
    int height = BSGraphics_gState_uiScreenHeight;
    if (BSGraphics_bMaximizeWindow_uValue_str) {
        width = GetSystemMetrics(SM_CXSCREEN);
        height = GetSystemMetrics(SM_CYSCREEN);
    }
    DWORD style = BSGraphics_pData->bFullScreen ? WS_POPUP : (BSGraphics_pData->bBorderlessWindow ? WS_POPUP : WS_CAPTION);
    RECT rc;
    SetRect(&rc, 0, 0, width, height);
    AdjustWindowRect(&rc, style, 0);
    BSGraphics_pData->RenderWindowA[0].uiWindowWidth = rc.right - rc.left;
    BSGraphics_pData->RenderWindowA[0].uiWindowHeight = rc.bottom - rc.top;
    if (aOSData.hWnd) {
        BSGraphics_pData->RenderWindowA[0].hWnd = aOSData.hWnd;
    } else {
        HINSTANCE instance = aOSData.hInstance;
        int windowHeight = BSGraphics_pData->RenderWindowA[0].uiWindowHeight;
        int windowWidth = BSGraphics_pData->RenderWindowA[0].uiWindowWidth;
        int y = BSGraphics_pData->RenderWindowA[0].iWindowY;
        int x = BSGraphics_pData->RenderWindowA[0].iWindowX;
        const char *name = aOSData.pClassName;
        BSGraphics_pData->RenderWindowA[0].hWnd = CreateWindowExA(
            0, name, name, style, x, y, windowWidth, windowHeight, 0, 0, instance, 0);
    }
    ShowWindow(BSGraphics_pData->RenderWindowA[0].hWnd, SW_SHOW);
    SetForegroundWindow(BSGraphics_pData->RenderWindowA[0].hWnd);
    SetFocus(BSGraphics_pData->RenderWindowA[0].hWnd);
    if (BSGraphics_bTopMostWindow_uValue_str)
        SetWindowPos(BSGraphics_pData->RenderWindowA[0].hWnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOSIZE);
}
}
