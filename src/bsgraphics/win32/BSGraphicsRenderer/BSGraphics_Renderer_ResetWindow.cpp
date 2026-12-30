#include <string.h>
#include "types/DXGI_SAMPLE_DESC.h"
#include "types/DXGI_RATIONAL.h"
enum { SW_SHOWNORMAL = 1, SWP_NOSIZE = 1, SWP_NOMOVE = 2 };

struct HWND__;
typedef HWND__* HWND;
struct RECT { long left, top, right, bottom; };
extern "C" __declspec(dllimport) int __stdcall GetClientRect(HWND, RECT*);
extern "C" __declspec(dllimport) HWND __stdcall GetForegroundWindow();
extern "C" __declspec(dllimport) int __stdcall IsIconic(HWND);
extern "C" __declspec(dllimport) int __stdcall ShowWindow(HWND, int);
extern "C" __declspec(dllimport) int __stdcall SetWindowPos(HWND, HWND, int, int, int, int, unsigned int);

enum DXGI_FORMAT { DXGI_FORMAT_R8G8B8A8_UNORM = 28 };
enum DXGI_MODE_SCALING { DXGI_MODE_SCALING_UNSPECIFIED = 0 };
enum DXGI_MODE_SCANLINE_ORDER { DXGI_MODE_SCANLINE_ORDER_UNSPECIFIED = 0 };
struct DXGI_MODE_DESC {
    unsigned int Width, Height;
    DXGI_RATIONAL RefreshRate;
    DXGI_FORMAT Format;
    DXGI_MODE_SCANLINE_ORDER ScanlineOrdering;
    DXGI_MODE_SCALING Scaling;
};
struct DXGI_SWAP_CHAIN_DESC {
    DXGI_MODE_DESC BufferDesc;
    DXGI_SAMPLE_DESC SampleDesc;
    unsigned int BufferUsage, BufferCount;
    HWND OutputWindow;
    int Windowed, SwapEffect;
    unsigned int Flags;
};
struct IDXGIOutput;
struct IDXGISwapChain {
    virtual long __stdcall QueryInterface(const void*, void**) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall SetPrivateData(const void*, unsigned int, const void*) = 0;
    virtual long __stdcall SetPrivateDataInterface(const void*, const void*) = 0;
    virtual long __stdcall GetPrivateData(const void*, unsigned int*, void*) = 0;
    virtual long __stdcall GetParent(const void*, void**) = 0;
    virtual long __stdcall GetDevice(const void*, void**) = 0;
    virtual long __stdcall Present(unsigned int, unsigned int) = 0;
    virtual long __stdcall GetBuffer(unsigned int, const void*, void**) = 0;
    virtual long __stdcall SetFullscreenState(int, IDXGIOutput*) = 0;
    virtual long __stdcall GetFullscreenState(int*, IDXGIOutput**) = 0;
    virtual long __stdcall GetDesc(DXGI_SWAP_CHAIN_DESC*) = 0;
    virtual long __stdcall ResizeBuffers(unsigned int, unsigned int, unsigned int, DXGI_FORMAT, unsigned int) = 0;
    virtual long __stdcall ResizeTarget(const DXGI_MODE_DESC*) = 0;
};

namespace BSGraphics {
struct RendererWindow {
    HWND hWnd;
    int iWindowX, iWindowY;
    long uiWindowWidth, uiWindowHeight;
    IDXGISwapChain* pSwapChain;
    unsigned char SwapChainRenderTarget[0x30];
};

struct RendererData {
    unsigned char deviceSetup[0x14];
    DXGI_RATIONAL DesiredRefreshRate;
    DXGI_RATIONAL ActualRefreshRate;
    DXGI_MODE_SCALING ScaleMode;
    DXGI_MODE_SCANLINE_ORDER ScanlineMode;
    int bFullScreen;
    bool bAppFullScreen;
    unsigned char windowSettings[0x58 - 0x31];
    RendererWindow RenderWindowA[32];
};

extern RendererData* BSGraphics_pData;

class Renderer {
public:
    void ResetWindow(unsigned int auiIndex);
    bool bSkipNextPresent;
    void (*ResetRenderTargets)();
    RendererData Data;
};

// src: PC_PDB_2019 0x141d0ae90
void Renderer::ResetWindow(unsigned int auiIndex)
{
    RendererWindow& window = Data.RenderWindowA[auiIndex];
    if (!window.pSwapChain)
        return;

    RECT rect;
    GetClientRect(window.hWnd, &rect);

    DXGI_MODE_DESC desc;
    memset(static_cast<void*>(&desc), 0, sizeof(desc));
    desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    desc.Width = rect.right - rect.left;
    desc.Height = rect.bottom - rect.top;
    desc.Scaling = BSGraphics_pData->ScaleMode;
    desc.ScanlineOrdering = BSGraphics_pData->ScanlineMode;

    DXGI_SWAP_CHAIN_DESC curdesc;
    bool bResize = false;
    window.pSwapChain->GetDesc(&curdesc);
    if (desc.Width != curdesc.BufferDesc.Width || desc.Height != curdesc.BufferDesc.Height)
        bResize = true;

    int isFullScreen = 0;
    Data.RenderWindowA[0].pSwapChain->GetFullscreenState(&isFullScreen, 0);
    HWND hForeground = GetForegroundWindow();
    if (Data.bAppFullScreen && !isFullScreen && hForeground == Data.RenderWindowA[0].hWnd) {
        window.pSwapChain->SetFullscreenState(1, 0);
        bResize = true;
    }
    if (bResize)
        window.pSwapChain->ResizeTarget(&desc);

    if (!IsIconic(window.hWnd))
        ShowWindow(window.hWnd, SW_SHOWNORMAL);
    if (!Data.bAppFullScreen) {
        HWND notTopmost = reinterpret_cast<HWND>(-2);
        SetWindowPos(window.hWnd, notTopmost, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
    }
}
}
