// Functions of crt/src/crtexe in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <excpt.h>
#include <intrin.h>

// @f4 0x142936ec0  VC/crt_bld/self_64_amd64/crt/src/crtexe.c:204
namespace ns_pre_c_init {
struct IMAGE_DATA_DIRECTORY
{
    uint32_t VirtualAddress;
    uint32_t Size;
};

struct IMAGE_NT_HEADERS64
{
    uint32_t Signature;
    uint8_t FileHeader[0x14];
    uint16_t Magic;
    uint8_t unk1a[0x84 - 0x1a];
    uint32_t NumberOfRvaAndSizes;
    IMAGE_DATA_DIRECTORY DataDirectory[16];
};

struct IMAGE_DOS_HEADER
{
    uint16_t e_magic;
    uint8_t unk02[0x3c - 0x02];
    int32_t e_lfanew;
};

typedef void (__cdecl* _PVFV)(void);

extern "C" IMAGE_DOS_HEADER __ImageBase;
extern "C" __declspec(dllimport) void __cdecl __set_app_type(int at);
extern "C" __declspec(dllimport) void* __stdcall EncodePointer(void* ptr);
extern "C" __declspec(dllimport) void __cdecl __setusermatherr(int (__cdecl* pf)(void*));
extern "C" __declspec(dllimport) int __cdecl _configthreadlocale(int flag);
extern "C" __declspec(dllimport) int _fmode;
extern "C" __declspec(dllimport) int _commode;

extern int managedapp;       // managedapp
extern _PVFV* onexitbegin_2;    // __onexitbegin
extern _PVFV* onexitend_2;    // __onexitend
extern int fmode;       // the image's _fmode setting
extern int commode;       // the image's _commode setting
extern int defaultmatherr;       // __defaultmatherr
extern int globallocalestatus;       // __globallocalestatus

void RTC_Initialize();           // _RTC_Initialize
void setargv();           // _setargv
int __cdecl matherr(void* pexcept);   // _matherr

static int check_managed_app()
{
    IMAGE_DOS_HEADER* pDOSHeader;
    IMAGE_NT_HEADERS64* pPEHeader;

    pDOSHeader = &__ImageBase;
    if (pDOSHeader->e_magic != 0x5A4D)
        return 0;

    pPEHeader = (IMAGE_NT_HEADERS64*)((uint8_t*)pDOSHeader + pDOSHeader->e_lfanew);
    if (pPEHeader->Signature != 0x00004550)
        return 0;

    if (pPEHeader->Magic != 0x20b)
        return 0;

    if (pPEHeader->NumberOfRvaAndSizes <= 14)
        return 0;

    return pPEHeader->DataDirectory[14].VirtualAddress != 0;
}

// src: reasoned name unknown; kept as the placeholder (the CRT's pre_c_init from crtexe.c)
int pre_c_init()
{
    managedapp = check_managed_app();
    __set_app_type(2);
    onexitbegin_2 = onexitend_2 = (_PVFV*)EncodePointer((_PVFV*)(-1));
    _fmode = fmode;
    _commode = commode;
    RTC_Initialize();
    setargv();
    if (!defaultmatherr)
        __setusermatherr(matherr);
    if (globallocalestatus == -1)
    {
        _configthreadlocale(-1);
    }
    return 0;
}
}   // namespace ns_pre_c_init

// @f4 0x142937014  VC/crt_bld/self_64_amd64/crt/src/crtexe.c:384
namespace ns_tmainCRTStartup {
typedef void (__cdecl* _PVFV)(void);
typedef int (__cdecl* _PIFV)(void);
typedef void (__stdcall* PIMAGE_TLS_CALLBACK_142937014)(void* DllHandle, unsigned long Reason, void* Reserved);

struct NT_TIB_142937014
{
    void* ExceptionList;
    void* StackBase;
};

struct HINSTANCE_142937014;
struct EXCEPTION_POINTERS_142937014;

enum NativeStartupState_142937014
{
    __uninitialized = 0,
    __initializing = 1,
    __initialized = 2
};

extern "C" unsigned short __cdecl __crtGetShowWindowMode();
extern "C" void __cdecl _amsg_exit(int rterrnum);
extern "C" int __cdecl _initterm_e(_PIFV* pfbegin, _PIFV* pfend);
extern "C" void __cdecl _initterm(_PVFV* pfbegin, _PVFV* pfend);
extern "C" int __cdecl _IsNonwritableInCurrentImage(unsigned char* pTarget);
extern "C" int __stdcall WinMain(HINSTANCE_142937014* hInstance, HINSTANCE_142937014* hPrevInstance, char* lpCmdLine, int nShowCmd);
extern "C" int __cdecl _XcptFilter(unsigned long xcptnum, EXCEPTION_POINTERS_142937014* pxcptinfoptrs);
extern "C" __declspec(dllimport) int __cdecl _ismbblead(unsigned int c);
extern "C" __declspec(dllimport) __declspec(noreturn) void __cdecl exit(int code);
extern "C" __declspec(dllimport) __declspec(noreturn) void __cdecl _exit(int code);
extern "C" __declspec(dllimport) void __cdecl _cexit();
extern "C" __declspec(dllimport) char* _acmdln;
extern "C" char __ImageBase;

extern void* native_startup_lock;                               // __native_startup_lock
extern volatile NativeStartupState_142937014 native_startup_state;       // __native_startup_state
extern int has_cctor;                                 // has_cctor
extern int mainret;                                 // mainret
extern int managedapp;                                 // managedapp
extern PIMAGE_TLS_CALLBACK_142937014 dyn_tls_init_callback;       // __dyn_tls_init_callback
extern _PIFV xi_a[];                             // __xi_a
extern _PIFV xi_z[];                             // __xi_z
extern _PVFV xc_a[];                             // __xc_a
extern _PVFV xc_z[];                             // __xc_z

// src: reasoned name unknown; kept as the placeholder (the CRT's __tmainCRTStartup for a WinMain image, crtexe.c)
int tmainCRTStartup()
{
    unsigned char* lpszCommandLine;
    int inDoubleQuote = 0;
    unsigned short showWindowMode;

    showWindowMode = __crtGetShowWindowMode();

    __try
    {
        void* lock_free = 0;
        void* fiberid = ((NT_TIB_142937014*)__readgsqword(0x30))->StackBase;
        int nested = 0;
        while ((lock_free = _InterlockedCompareExchangePointer(&native_startup_lock, fiberid, 0)) != 0)
        {
            if (lock_free == fiberid)
            {
                nested = 1;
                break;
            }
        }

        if (native_startup_state == __initializing)
        {
            _amsg_exit(31);
        }
        else if (native_startup_state == __uninitialized)
        {
            native_startup_state = __initializing;
            if (_initterm_e(xi_a, xi_z) != 0)
            {
                return 255;
            }
        }
        else
        {
            has_cctor = 1;
        }

        if (native_startup_state == __initializing)
        {
            _initterm(xc_a, xc_z);
            native_startup_state = __initialized;
        }

        if (!nested)
        {
            _InterlockedExchangePointer(&native_startup_lock, 0);
        }

        if (dyn_tls_init_callback != 0 && _IsNonwritableInCurrentImage((unsigned char*)&dyn_tls_init_callback))
        {
            dyn_tls_init_callback(0, 2, 0);
        }

        lpszCommandLine = (unsigned char*)_acmdln;

        while (*lpszCommandLine > ' ' || (*lpszCommandLine && inDoubleQuote))
        {
            if (*lpszCommandLine == '"')
                inDoubleQuote = !inDoubleQuote;
            if (_ismbblead(*lpszCommandLine))
            {
                if (lpszCommandLine)
                {
                    lpszCommandLine++;
                }
            }
            ++lpszCommandLine;
        }

        while (*lpszCommandLine && (*lpszCommandLine <= ' '))
        {
            lpszCommandLine++;
        }

        mainret = WinMain((HINSTANCE_142937014*)&__ImageBase, 0, (char*)lpszCommandLine, showWindowMode);

        if (!managedapp)
            exit(mainret);

        if (has_cctor == 0)
            _cexit();
    }
    __except (_XcptFilter(GetExceptionCode(), (EXCEPTION_POINTERS_142937014*)GetExceptionInformation()))
    {
        mainret = GetExceptionCode();
        if (!managedapp)
            _exit(mainret);
        if (has_cctor == 0)
            _cexit();
    }
    return mainret;
}
}   // namespace ns_tmainCRTStartup
