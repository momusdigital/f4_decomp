#include <stdlib.h>
#include <string.h>
#include "types/Main.h"
#include "types/BSInputDeviceManager.h"

// Win32 declarations (no platform SDK header is available to this unit)
struct HWND__;
typedef HWND__* HWND;
struct HRAWINPUT__;
typedef HRAWINPUT__* HRAWINPUT;
typedef unsigned int UINT;
typedef unsigned long DWORD;
typedef unsigned short WORD;
typedef wchar_t WCHAR;

struct RAWINPUTDEVICE {
    unsigned short usUsagePage;
    unsigned short usUsage;
    DWORD dwFlags;
    HWND hwndTarget;
};
struct tagRAWINPUTHEADER {
    DWORD dwType;
    DWORD dwSize;
    void* hDevice;
    unsigned __int64 wParam;
};
struct tagRAWINPUT {
    tagRAWINPUTHEADER header;
    unsigned char data[0x28];
};
typedef tagRAWINPUT RAWINPUT;
struct WINDOWPOS {
    HWND hwnd;
    HWND hwndInsertAfter;
    int x;
    int y;
    int cx;
    int cy;
    UINT flags;
};

extern "C" {
__declspec(dllimport) int __stdcall RegisterRawInputDevices(const RAWINPUTDEVICE* pRawInputDevices, UINT uiNumDevices, UINT cbSize);
__declspec(dllimport) __int64 __stdcall DefWindowProcA(HWND hWnd, UINT Msg, unsigned __int64 wParam, __int64 lParam);
__declspec(dllimport) int __stdcall ShowCursor(int bShow);
__declspec(dllimport) int __stdcall WritePrivateProfileStringA(const char* lpAppName, const char* lpKeyName, const char* lpString, const char* lpFileName);
__declspec(dllimport) UINT __stdcall GetRawInputData(HRAWINPUT hRawInput, UINT uiCommand, void* pData, UINT* pcbSize, UINT cbSizeHeader);
__declspec(dllimport) int __stdcall GetKeyboardLayoutNameA(char* pwszKLID);
__declspec(dllimport) int __stdcall GetLocaleInfoA(DWORD Locale, DWORD LCType, char* lpLCData, int cchData);
__declspec(dllimport) int __stdcall MultiByteToWideChar(UINT CodePage, DWORD dwFlags, const char* lpMultiByteStr, int cbMultiByte, WCHAR* lpWideCharStr, int cchWideChar);
}

enum {
    WM_CREATE = 0x0001,
    WM_DESTROY = 0x0002,
    WM_ACTIVATE = 0x0006,
    WM_SETCURSOR = 0x0020,
    WM_WINDOWPOSCHANGED = 0x0047,
    WM_NCACTIVATE = 0x0086,
    WM_INPUT = 0x00ff,
    WM_CHAR = 0x0102,
    WM_SYSKEYUP = 0x0105,
    WM_SYSCOMMAND = 0x0112,
    WM_MOUSEMOVE = 0x0200,
    WM_IME_SETCONTEXT = 0x0281,
    WA_INACTIVE = 0,
    WA_ACTIVE = 1,
    WA_CLICKACTIVE = 2,
    HTCLIENT = 1,
    SC_SCREENSAVE = 0xf140,
    SC_MONITORPOWER = 0xf170,
    RID_INPUT = 0x10000003,
    RIM_TYPEMOUSE = 0,
    RIM_TYPEKEYBOARD = 1,
    KL_NAMELENGTH = 9,
    LOCALE_IDEFAULTANSICODEPAGE = 0x1004,
    MB_ERR_INVALID_CHARS = 8,
    MAX_PATH = 260
};
inline WORD LOWORD(unsigned __int64 aValue) { return static_cast<WORD>(aValue & 0xffff); }
inline WORD HIWORD(unsigned __int64 aValue) { return static_cast<WORD>((aValue >> 16) & 0xffff); }

void* operator new[](size_t aSize);
void operator delete[](void* apPtr);

extern Main* appMain;
extern void* spcameraPath;
extern bool needsupdate;

namespace BSGraphics {
class Renderer {
public:
    void SetWindowActiveState(bool abActive);
    void SetWindowPosition(unsigned int auiIndex, int aiX, int aiY);
};
}
extern BSGraphics::Renderer BSGraphics_gRenderer;
extern void BSGraphics_Renderer_ResizeWindow0(BSGraphics::Renderer* self, unsigned int auiWidth, unsigned int auiHeight);

class BSPCMouseDevice {
public:
    void ProcessWinPCRawInput(const tagRAWINPUT* apInputData);
    void ProcessWinPCStandardInput(unsigned __int64 awParam, __int64 alParam);
};
class BSPCKeyboardDevice {
public:
    void ProcessWinPCRawInput(const tagRAWINPUT* apInputData);
    void ProcessWinPCCharInput(unsigned __int64 awParam, __int64 alParam);
};
extern BSPCMouseDevice* BSInputDeviceManager_QMouse(BSInputDeviceManager* self);
extern BSPCKeyboardDevice* BSInputDeviceManager_QKeyboard(BSInputDeviceManager* self);
extern bool BSInputDeviceManager_IsGamepadConnected(const BSInputDeviceManager* self);
extern BSInputDeviceManager* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;

extern int BSsprintf_char_uint64(char* apDest, unsigned __int64 auiSize, const char* apFormat, ...);

extern bool RecordRawInputFlag;
extern bool bBackgroundMouse_G_uValue_str;
extern bool cursorShown;
extern char BSUtilities_pPersonalPath[];
extern const char* pAppCustomININame;
extern RAWINPUT dataA;

// src: PC_PDB_2019 0x140d40190
__int64 WinProc(HWND ahWnd, unsigned int aiMsg, unsigned __int64 awParam, __int64 alParam)
{
    switch (aiMsg) {
    case WM_CREATE: {
        RAWINPUTDEVICE Rid[2];
        Rid[0].usUsagePage = 1;
        Rid[0].usUsage = 6;
        Rid[0].dwFlags = 0;
        Rid[0].hwndTarget = ahWnd;
        Rid[1].usUsagePage = 1;
        Rid[1].usUsage = 2;
        Rid[1].dwFlags = 0;
        Rid[1].hwndTarget = ahWnd;
        RegisterRawInputDevices(Rid, 2, sizeof(RAWINPUTDEVICE));
        break;
    }
    case WM_ACTIVATE:
        switch (LOWORD(awParam)) {
        case WA_ACTIVE:
        case WA_CLICKACTIVE:
            if (!HIWORD(awParam) && appMain)
                appMain->SetActive(true);
            BSGraphics_gRenderer.SetWindowActiveState(true);
            break;
        case WA_INACTIVE:
            if (appMain && appMain->bGameActive && !spcameraPath)
                appMain->SetActive(false);
            BSGraphics_gRenderer.SetWindowActiveState(false);
            break;
        }
        return 0;
    case WM_NCACTIVATE:
        if (!awParam)
            needsupdate = true;
        break;
    case WM_SETCURSOR:
        if (BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager) {
            __int64 result = DefWindowProcA(ahWnd, aiMsg, awParam, alParam);
            if (!result) {
                bool bShowCursor = false;
                if (bBackgroundMouse_G_uValue_str)
                    bShowCursor = LOWORD(alParam) != HTCLIENT;
                if (bShowCursor) {
                    if (!cursorShown) {
                        ShowCursor(1);
                        cursorShown = true;
                    }
                } else if (cursorShown) {
                    while (ShowCursor(0) > 0)
                        ;
                    cursorShown = false;
                }
            }
            return result;
        }
        break;
    case WM_WINDOWPOSCHANGED: {
        WINDOWPOS* pPos = reinterpret_cast<WINDOWPOS*>(alParam);
        BSGraphics_gRenderer.SetWindowPosition(0, pPos->x, pPos->y);
        BSGraphics_Renderer_ResizeWindow0(&BSGraphics_gRenderer, pPos->cx, pPos->cy);
        if (appMain && appMain->bGameActive && !appMain->bQuitGame) {
            char pmessage[MAX_PATH];
            char piniPath[MAX_PATH];
            strcpy_s(piniPath, MAX_PATH, BSUtilities_pPersonalPath);
            strcat_s(piniPath, MAX_PATH, pAppCustomININame);
            BSsprintf_char_uint64(pmessage, MAX_PATH, "%d", pPos->x);
            WritePrivateProfileStringA("Display", "iLocation X", pmessage, piniPath);
            BSsprintf_char_uint64(pmessage, MAX_PATH, "%d", pPos->y);
            WritePrivateProfileStringA("Display", "iLocation Y", pmessage, piniPath);
        }
        return 0;
    }
    case WM_DESTROY:
        if (appMain)
            appMain->bQuitGame = true;
        break;
    case WM_INPUT:
        if (RecordRawInputFlag && BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager) {
            UINT dwSize = 0;
            RAWINPUT* pInput = &dataA;
            GetRawInputData(reinterpret_cast<HRAWINPUT>(alParam), RID_INPUT, 0, &dwSize, sizeof(tagRAWINPUTHEADER));
            if (dwSize > 0x100)
                pInput = reinterpret_cast<RAWINPUT*>(new char[dwSize]);
            else
                dwSize = 0x100;
            GetRawInputData(reinterpret_cast<HRAWINPUT>(alParam), RID_INPUT, &dataA, &dwSize, sizeof(tagRAWINPUTHEADER));
            if (dataA.header.dwType == RIM_TYPEMOUSE)
                BSInputDeviceManager_QMouse(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager)->ProcessWinPCRawInput(&dataA);
            else if (dataA.header.dwType == RIM_TYPEKEYBOARD)
                BSInputDeviceManager_QKeyboard(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager)->ProcessWinPCRawInput(&dataA);
            if (dwSize > 0x100)
                delete[] pInput;
            return 0;
        }
        break;
    case WM_IME_SETCONTEXT:
        return DefWindowProcA(ahWnd, aiMsg, awParam, 0);
    case WM_MOUSEMOVE:
        if (RecordRawInputFlag && BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager) {
            BSInputDeviceManager_QMouse(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager)->ProcessWinPCStandardInput(awParam, alParam);
            return 0;
        }
        break;
    case WM_SYSCOMMAND:
        if (BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager && BSInputDeviceManager_IsGamepadConnected(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager)) {
            switch (LOWORD(awParam)) {
            case SC_SCREENSAVE:
            case SC_MONITORPOWER:
                return 0;
            }
        }
        break;
    case WM_CHAR:
        if (RecordRawInputFlag && BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager) {
            WCHAR ucs2[9];
            char klid[KL_NAMELENGTH];
            char* lastchar = &klid[KL_NAMELENGTH - 1];
            memset(ucs2, 0, sizeof(ucs2));
            if (GetKeyboardLayoutNameA(klid)) {
                char localeinfo[9];
                GetLocaleInfoA(static_cast<WORD>(strtol(klid, &lastchar, 16)), LOCALE_IDEFAULTANSICODEPAGE, localeinfo, 9);
                int iCodePage = atoi(localeinfo);
                char ansi = static_cast<char>(awParam);
                MultiByteToWideChar(iCodePage, MB_ERR_INVALID_CHARS, &ansi, 1, ucs2, 9);
                awParam = ucs2[0];
            }
            BSInputDeviceManager_QKeyboard(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager)->ProcessWinPCCharInput(awParam, alParam);
            return 0;
        }
        break;
    case WM_SYSKEYUP:
        return 0;
    }
    return DefWindowProcA(ahWnd, aiMsg, awParam, alParam);
}
