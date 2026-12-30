// src: PC_PDB_2019 0x141d09da0 (function name, parameters and local names)
#include "f4_common.h"
#include "MemoryManager.h"
#include <d3d11.h>
#include <dxgi.h>
#include <windows.h>
#include <new>

// src: PC_PDB_2019 0x1400030d0 (the global allocation over the memory manager, with its parameter)
inline void* operator new(unsigned __int64 aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// Stand-in types. The kit ships MemoryManager; the pool, cache and renderer
// types below follow the PDB layouts.

// src: PDB 1.10.155 (enumeration, the enumerator used)
enum MEM_CONTEXT
{
    MC_RENDER_SYSTEM = 0x18
};

// src: PDB 1.10.155 (global etMemContextS): the thread's memory context.
extern __declspec(thread) int etMemContextS;

// src: PC_PDB_2019 0x1400078e0 (the constructor, with its parameters); src: PDB 1.10.155 (class, size 0x4, the member)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(etMemContextS);
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

struct HWND__;
struct HINSTANCE__;
struct HICON__;
struct ID3D11ShaderResourceView;

class BSSmallBlockAllocator;

// src: PDB 1.10.155 (class BSNonReentrantSpinLock, size 0x4, the member)
class BSNonReentrantSpinLock
{
public:
    BSNonReentrantSpinLock() : uiLock(0) {}

    unsigned int uiLock;
};

namespace BSSmallBlockAllocatorUtil
{
    struct Pool;

    // src: PDB 1.10.155 (class UserPoolBase, size 0x38, the members, the constructor with its parameters)
    class UserPoolBase
    {
    public:
        UserPoolBase(BSSmallBlockAllocator* apOwner, unsigned __int64 aElemSize, unsigned int aInitialReserve);

        virtual ~UserPoolBase();

        unsigned char unknown008[0x20];
        BSSmallBlockAllocator* pOwner;
        unsigned int InitialReserve;
        unsigned int BatchModeEnableCount;
    };

    // src: PDB 1.10.155 (class template ExternalAllocHelper, the ResourceCacheAllocator base)
    template <class TAllocator>
    struct ExternalAllocHelper : TAllocator
    {
        void* ExternalAlloc(Pool& arPool);
        bool ExternalDealloc(void* apPtr, Pool& arPool);
    };

    // src: PDB 1.10.155 (class template TLockingUserPool, size 0x40, the lock member, the constructor with its parameters)
    template <unsigned int ElementSize, class TAllocator, class TLock>
    class TLockingUserPool : public UserPoolBase, private ExternalAllocHelper<TAllocator>
    {
    public:
        TLockingUserPool(BSSmallBlockAllocator* apOwner, unsigned int aInitialReserve)
            : UserPoolBase(apOwner, ElementSize, aInitialReserve)
        {
        }
        virtual ~TLockingUserPool();

        void* Allocate();

    private:
        TLock MyLock;
    };
}

// src: PDB 1.10.155 (class BSD3DResourceCreator, size 0x99180, the constructor)
class BSD3DResourceCreator
{
public:
    BSD3DResourceCreator();

    unsigned char unknown000[0x99180];
};

namespace BSGraphics
{
    // src: PDB 1.10.155 (struct ResourceCacheAllocator, size 0x1)
    struct ResourceCacheAllocator
    {
        static void* Allocate(unsigned __int64 aSize);
        static void Deallocate(void* apPtr);
    };

    // src: PDB 1.10.155 (class TriShape, size 0x20)
    class TriShape
    {
    public:
        unsigned char unknown000[0x20];
    };
    // src: PDB 1.10.155 (class DynamicTriShape, size 0x28)
    class DynamicTriShape
    {
    public:
        unsigned char unknown000[0x28];
    };
    // src: PDB 1.10.155 (class LineShape, size 0x20)
    class LineShape
    {
    public:
        unsigned char unknown000[0x20];
    };
    // src: PDB 1.10.155 (class DynamicLineShape, size 0x30)
    class DynamicLineShape
    {
    public:
        unsigned char unknown000[0x30];
    };
    // src: PDB 1.10.155 (class TriShapeDataAccess, size 0x38)
    class TriShapeDataAccess
    {
    public:
        unsigned char unknown000[0x38];
    };

    // MemoryManager::pSmallBlockAllocator (src: PDB 1.10.155): the small-block allocator that owns the caches' pools, a field of
    // the memory manager instance that the shared map names no symbol for, so it is read through its placeholder.
    extern BSSmallBlockAllocator* cbuffer_1072;

    // src: PDB 1.10.155 (class template ResourceCache, size 0x48, the members, Init with its parameter)
    template <class T>
    class ResourceCache
    {
    public:
        void Init(unsigned int auiSize)
        {
            if (!pAlloc)
            {
                // The pool's allocator is MemoryManager::QSmallBlockAllocator() (src: PDB 1.10.155), inlined in the game: it calls
                // MemoryManager::Instance() first, then reads the instance's pSmallBlockAllocator. The kit's MemoryManager declares neither,
                // so the call and the read are written apart (as a separate statement before the new, the target DIFFERS).
                pAlloc = new (cAllocInstanceBuffer) BSSmallBlockAllocatorUtil::TLockingUserPool<sizeof(T), ResourceCacheAllocator, BSNonReentrantSpinLock>((MemoryManager::Instance(), cbuffer_1072), auiSize);
            }
        }

        char cAllocInstanceBuffer[64];
        BSSmallBlockAllocatorUtil::TLockingUserPool<sizeof(T), ResourceCacheAllocator, BSNonReentrantSpinLock>* pAlloc;
    };

    enum AlphaBlendMode
    {
        ALPHA_BLEND_MODE_DISABLED = 0,
        ALPHA_BLEND_MODE_SRCALPHA_INVSRCALPHA = 1,
        ALPHA_BLEND_MODE_SRCALPHA_ONE = 2,
        ALPHA_BLEND_MODE_DEST_ZERO = 3,
        ALPHA_BLEND_MODE_ONE_INVSRCALPHA = 4,
        ALPHA_BLEND_MODE_ONE_ONE = 5,
        ALPHA_BLEND_MODE_WEAPON_BLOOD = 6,
        ALPHA_BLEND_MODE_COUNT = 7,
        ALPHA_BLEND_MODE_DEFAULT = 0
    };
    enum AlphaBlendAlphaToCoverage
    {
        ALPHA_BLEND_ALPHA_TO_COVERAGE_DISABLED = 0,
        ALPHA_BLEND_ALPHA_TO_COVERAGE_ENABLED = 1,
        ALPHA_BLEND_ALPHA_TO_COVERAGE_COUNT = 2,
        ALPHA_BLEND_ALPHA_TO_COVERAGE_DEFAULT = 0
    };
    enum AlphaBlendWriteMode
    {
        ALPHA_BLEND_WRITE_MODE_DISABLED = 0,
        ALPHA_BLEND_WRITE_MODE_RGB = 1,
        ALPHA_BLEND_WRITE_MODE_RGBA = 2,
        ALPHA_BLEND_WRITE_MODE_RG = 3,
        ALPHA_BLEND_WRITE_MODE_BA = 4,
        ALPHA_BLEND_WRITE_MODE_R = 5,
        ALPHA_BLEND_WRITE_MODE_G = 6,
        ALPHA_BLEND_WRITE_MODE_B = 7,
        ALPHA_BLEND_WRITE_MODE_A = 8,
        ALPHA_BLEND_WRITE_MODE_A_TARGET0 = 9,
        ALPHA_BLEND_WRITE_MODE_A_TARGET1 = 10,
        ALPHA_BLEND_WRITE_MODE_A_TARGET2 = 11,
        ALPHA_BLEND_WRITE_MODE_A_TARGET3 = 12,
        ALPHA_BLEND_WRITE_MODE_COUNT = 13,
        ALPHA_BLEND_WRITE_MODE_DEFAULT = 1
    };
    enum DepthStencilDepthMode
    {
        DEPTH_STENCIL_DEPTH_MODE_DISABLED = 0,
        DEPTH_STENCIL_DEPTH_MODE_TEST = 1,
        DEPTH_STENCIL_DEPTH_MODE_WRITE = 2,
        DEPTH_STENCIL_DEPTH_MODE_TEST_WRITE = 3,
        DEPTH_STENCIL_DEPTH_MODE_TESTEQUAL = 4,
        DEPTH_STENCIL_DEPTH_MODE_TESTGREATEREQUAL = 5,
        DEPTH_STENCIL_DEPTH_MODE_TESTGREATER = 6,
        DEPTH_STENCIL_DEPTH_MODE_COUNT = 7,
        DEPTH_STENCIL_DEPTH_MODE_DEFAULT = 3
    };
    enum DepthStencilStencilMode
    {
        DEPTH_STENCIL_STENCIL_MODE_DISABLED = 0,
        DEPTH_STENCIL_STENCIL_MODE_ENABLED_ALWAYS_REPLACE = 1,
        DEPTH_STENCIL_STENCIL_MODE_COUNT = 0x27,
        DEPTH_STENCIL_STENCIL_MODE_DEFAULT = 0
    };
    enum DepthStencilExtraMode
    {
        DEPTH_STENCIL_EX_DISABLED = 0,
        DEPTH_STENCIL_EX_DFLIGHT_STEP0 = 1,
        DEPTH_STENCIL_EX_DFLIGHT_STEP1 = 2,
        DEPTH_STENCIL_EX_COUNT = 15
    };
    enum RasterStateFillMode
    {
        RASTER_STATE_FILL_MODE_SOLID = 0,
        RASTER_STATE_FILL_MODE_WIREFRAME = 1,
        RASTER_STATE_FILL_MODE_COUNT = 2,
        RASTER_STATE_FILL_MODE_DEFAULT = 0
    };
    enum RasterStateCullMode
    {
        RASTER_STATE_CULL_MODE_NONE = 0,
        RASTER_STATE_CULL_MODE_BACK = 1,
        RASTER_STATE_CULL_MODE_FRONT = 2,
        RASTER_STATE_CULL_MODE_COUNT = 3,
        RASTER_STATE_CULL_MODE_DEFAULT = 1
    };
    enum RasterStateDepthBiasMode
    {
        RASTER_STATE_DEPTHBIAS_MODE_NONE = 0,
        RASTER_STATE_DEPTHBIAS_MODE_ONE = 1,
        RASTER_STATE_DEPTHBIAS_MODE_COUNT = 9,
        RASTER_STATE_DEPTHBIAS_MODE_DEFAULT = 0
    };
    enum RasterStateScissorMode
    {
        RASTER_STATE_SCISSOR_MODE_DISABLED = 0,
        RASTER_STATE_SCISSOR_MODE_ENABLED = 1,
        RASTER_STATE_SCISSOR_MODE_COUNT = 2,
        RASTER_STATE_SCISSOR_MODE_DEFAULT = 0
    };
    enum TextureAddressMode
    {
        TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T = 0,
        TEXTURE_ADDRESS_MODE_CLAMP_S_WRAP_T = 1,
        TEXTURE_ADDRESS_MODE_WRAP_S_CLAMP_T = 2,
        TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T = 3,
        TEXTURE_ADDRESS_MODE_COUNT = 4,
        TEXTURE_ADDRESS_MODE_DEFAULT = 0
    };
    enum TextureFilterMode
    {
        TEXTURE_FILTER_MODE_NEAREST = 0,
        TEXTURE_FILTER_MODE_BILERP = 1,
        TEXTURE_FILTER_MODE_TRILERP = 2,
        TEXTURE_FILTER_MODE_ANISO = 3,
        TEXTURE_FILTER_MODE_COMP_BILERP = 4,
        TEXTURE_FILTER_MODE_COUNT = 5,
        TEXTURE_FILTER_MODE_DEFAULT = 3
    };

    // src: PDB 1.10.155 (struct RendererShadowState, size 0x910, the members used at their offsets)
    struct RendererShadowState
    {
        int uiDirty;
        int uiVSTextureDirty;
        int uiVSTextureStateDirty;
        int uiDSTextureDirty;
        int uiDSTextureStateDirty;
        int uiPSTextureDirty;
        int uiPSTextureStateDirty;
        int uiCSTextureDirty;
        int uiCSTextureStateDirty;
        int uiCSUAVDirty;
        bool bReadOnlyDepth;
        bool bReadOnlyStencil;
        bool UsesVertexIndexBuffer;
        unsigned char unknown02b;
        int iRenderTargets[8];
        int iDepthStencil;
        int iDepthStencilSlice;
        int iCubeMapRenderTarget;
        int iCubeMapRenderTargetView;
        int eSetRenderTargetMode[8];
        int eSetDepthStencilMode;
        int eSetCubeMapRenderTargetMode;
        int CurrentRenderTargetIndex;
        int CurrentDepthStencilTargetIndex;
        int CurrentCubeMapRenderTargetIndex;
        D3D11_VIEWPORT ViewPort;
        DepthStencilDepthMode eDepthStencilDepthMode;
        DepthStencilStencilMode eDepthStencilStencilMode;
        DepthStencilExtraMode eDepthStencilExMode;
        unsigned int uiStencilRef;
        RasterStateFillMode eRasterStateFillMode;
        RasterStateCullMode eRasterStateCullMode;
        RasterStateDepthBiasMode eRasterStateDepthBiasMode;
        RasterStateScissorMode eRasterStateScissorMode;
        AlphaBlendMode eAlphaBlendMode;
        AlphaBlendAlphaToCoverage eAlphaBlendAlphaToCoverage;
        AlphaBlendWriteMode eAlphaBlendWriteMode;
        bool bAlphaTestEnabled;
        unsigned char unknown0d5[0x3];
        float fAlphaTestRef;
        int eVSTextureAddressMode[16];
        int eVSTextureFilterMode[16];
        unsigned char unknown15c[4];
        ID3D11ShaderResourceView* pVSTexture[16];
        unsigned int uiVSTextureMinLodMode[16];
        int eDSTextureAddressMode[16];
        int eDSTextureFilterMode[16];
        ID3D11ShaderResourceView* pDSTexture[16];
        unsigned int uiDSTextureMinLodMode[16];
        TextureAddressMode ePSTextureAddressMode[16];
        TextureFilterMode ePSTextureFilterMode[16];
        ID3D11ShaderResourceView* pPSTexture[16];
        unsigned char unknown460[0x4b0];
    };

    // src: PDB 1.10.155 (class Context, size 0x2ff0, the shadow-state member)
    class Context
    {
    public:
        unsigned char unknown000[0x1b70];
        RendererShadowState ShadowState;
        RendererShadowState LastDrawCallShadowState;
        unsigned char unknown2480[0x260];
    };

    // src: PDB 1.10.155 (struct RendererWindow, size 0x50, the members)
    struct RendererWindow
    {
        HWND__* hWnd;
        int iWindowX;
        int iWindowY;
        long uiWindowWidth;
        long uiWindowHeight;
        void* pSwapChain;
        unsigned char unknown020[0x30];
    };

    // src: PDB 1.10.155 (struct RenderTarget, size 0x30, the members)
    struct RenderTarget
    {
        ID3D11Texture2D* pTexture;
        ID3D11Texture2D* pCopyTexture;
        ID3D11RenderTargetView* pRTView;
        ID3D11ShaderResourceView* pSRView;
        ID3D11ShaderResourceView* pCopySRView;
        ID3D11UnorderedAccessView* pUAView;
    };

    // src: PDB 1.10.155 (struct DepthStencilTarget, size 0x98, the members)
    struct DepthStencilTarget
    {
        ID3D11Texture2D* pTexture;
        ID3D11DepthStencilView* pDSView[4];
        ID3D11DepthStencilView* pDSViewReadOnlyDepth[4];
        ID3D11DepthStencilView* pDSViewReadOnlyStencil[4];
        ID3D11DepthStencilView* pDSViewReadOnlyDepthStencil[4];
        ID3D11ShaderResourceView* pSRViewDepth;
        ID3D11ShaderResourceView* pSRViewStencil;
    };

    // src: PDB 1.10.155 (struct CubeMapRenderTarget, size 0x40, the members)
    struct CubeMapRenderTarget
    {
        ID3D11Texture2D* pTexture;
        ID3D11RenderTargetView* pRTView[6];
        ID3D11ShaderResourceView* pSRView;
    };

    // src: PDB 1.10.155 (struct RendererData, size 0x25c0, the members)
    struct RendererData
    {
        RendererShadowState* pShadowState;
        BSD3DResourceCreator* D3DResourceCreator;
        unsigned int uiAdapter;
        DXGI_RATIONAL DesiredRefreshRate;
        DXGI_RATIONAL ActualRefreshRate;
        DXGI_MODE_SCALING ScaleMode;
        DXGI_MODE_SCANLINE_ORDER ScanlineMode;
        int bFullScreen;
        bool bAppFullScreen;
        bool bBorderlessWindow;
        bool bVSync;
        bool bInitialized;
        bool bRequestWindowSizeChange;
        unsigned int uiNewWidth;
        unsigned int uiNewHeight;
        unsigned int uiPresentInterval;
        unsigned char unknown044[0x4];
        ID3D11Device* pDevice;
        ID3D11DeviceContext* pContext;
        RendererWindow RenderWindowA[32];
        RenderTarget pRenderTargetsA[101];
        DepthStencilTarget pDepthStencilTargetsA[13];
        CubeMapRenderTarget pCubeMapRenderTargetsA[2];
        unsigned char unknown2580[0x28];
        const char* pClassName;
        HINSTANCE__* hInstance;
        bool bNVAPIEnabled;
        unsigned char unknown25b9[0x7];
    };

    // src: PDB 1.10.155 (struct RendererInitOSData, size 0x30, the members)
    struct RendererInitOSData
    {
        HWND__* hWnd;
        HINSTANCE__* hInstance;
        __int64 (__stdcall* pWndProc)(HWND__*, unsigned int, unsigned __int64, __int64);
        HICON__* hIcon;
        const char* pClassName;
        unsigned int uiAdapter;
        int bCreateSwapChainRenderTarget;
    };

    // src: PDB 1.10.155 (struct ApplicationWindowProperties, size 0x1c, the members)
    struct ApplicationWindowProperties
    {
        unsigned int uiWidth;
        unsigned int uiHeight;
        int iX;
        int iY;
        unsigned int uiRefreshRate;
        bool bFullScreen;
        bool bBorderlessWindow;
        bool bVSync;
        unsigned int uiPresentInterval;
    };

    // src: PDB 1.10.155 (struct RendererInitReturn, size 0x8, the member)
    struct RendererInitReturn
    {
        HWND__* hwnd;
    };

    // src: PDB 1.10.155 (class State, size 0x3c0, the members used at their offsets)
    class State
    {
    public:
        unsigned char unknown000[0x74];
        unsigned int uiMultiSample;
        unsigned int uiBackBufferWidth;
        unsigned int uiBackBufferHeight;
        unsigned int uiScreenWidth;
        unsigned int uiScreenHeight;
        unsigned char unknown088[0x338];
    };

    // src: PDB 1.10.155 (class Renderer, size 0x25d0, the members, Init with its parameters)
    class Renderer
    {
    public:
        void Init(const RendererInitOSData& aOSData, const ApplicationWindowProperties& aFBData, RendererInitReturn& aOut);
        void AlphaBlendStateSetMode(AlphaBlendMode aeMode);
        void AlphaBlendStateSetAlphaToCoverage(AlphaBlendAlphaToCoverage aeMode);
        void AlphaBlendStateSetWriteMode(AlphaBlendWriteMode aeMode);
        void DepthStencilStateSetDepthMode(DepthStencilDepthMode aeMode);
        void DepthStencilStateSetStencilMode(DepthStencilStencilMode aeMode, unsigned int auiRef);
        void RasterStateSetFillMode(RasterStateFillMode aeMode);
        void RasterStateSetCullMode(RasterStateCullMode aeMode);
        void RasterStateSetDepthBias(RasterStateDepthBiasMode aeMode);
        void RasterStateSetScissorMode(RasterStateScissorMode aeMode);

        bool bSkipNextPresent;
        unsigned char unknown001[0x7];
        void (*ResetRenderTargets)();
        RendererData Data;
    };

    void InitWindows(const RendererInitOSData& aOSData);
    void InitD3D(const RendererInitOSData& aOSData);
    void InitOcclusionQueries();
    void InitEventQueries();
    void InitImagespaceLUT();

    // The renderer state of this thread's context, else of the default context.
    __forceinline RendererShadowState& GetRendererShadowState();
}

// BSGraphics::pCurContext (src: PDB 1.10.155)
extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;
// BSGraphics::pDefaultContext (src: PDB 1.10.155)
extern BSGraphics::Context* BSGraphics_pDefaultContext;
// BSGraphics::pData (src: PDB 1.10.155)
extern BSGraphics::RendererData* BSGraphics_pData;
// BSGraphics::pUCodeBuffer (src: PDB 1.10.155)
extern char* BSGraphics_pUCodeBuffer;
// BSGraphics::gState (src: PDB 1.10.155)
extern BSGraphics::State BSGraphics_gState;
// BSGraphics::bShaderCache's value (src: PDB 1.10.155)
extern bool BSGraphics_bShaderCache_uValue_str;

// BSGraphics::TriShapeCache (src: PDB 1.10.155)
extern BSGraphics::ResourceCache<BSGraphics::TriShape> BSGraphics_TriShapeCache;
// BSGraphics::DynamicTriShapeCache (src: PDB 1.10.155)
extern BSGraphics::ResourceCache<BSGraphics::DynamicTriShape> BSGraphics_DynamicTriShapeCache;
// BSGraphics::LineShapeCache (src: PDB 1.10.155)
extern BSGraphics::ResourceCache<BSGraphics::LineShape> BSGraphics_LineShapeCache;
// BSGraphics::DynamicLineShapeCache (src: PDB 1.10.155)
extern BSGraphics::ResourceCache<BSGraphics::DynamicLineShape> BSGraphics_DynamicLineShapeCache;
// BSGraphics::TriShapeDataAccessCache (src: PDB 1.10.155)
extern BSGraphics::ResourceCache<BSGraphics::TriShapeDataAccess> BSGraphics_TriShapeDataAccessCache;

namespace BSGraphics
{
    // src: PDB 1.10.155 0x1401e0690 (GetRendererShadowState)
    __forceinline RendererShadowState& GetRendererShadowState()
    {
        return BSGraphics_pCurContext ? BSGraphics_pCurContext->ShadowState : BSGraphics_pDefaultContext->ShadowState;
    }

    // src: PC_PDB_2019 0x141d1e9c0 (AlphaBlendStateSetMode, with its parameter)
    inline void Renderer::AlphaBlendStateSetMode(AlphaBlendMode aeMode)
    {
        RendererShadowState& rShadowState = GetRendererShadowState();
        if (rShadowState.eAlphaBlendMode != aeMode)
        {
            rShadowState.eAlphaBlendMode = aeMode;
            rShadowState.uiDirty |= 0x10;
        }
    }

    // src: PDB 1.10.155 0x141d1e970 (AlphaBlendStateSetAlphaToCoverage, with its parameter)
    inline void Renderer::AlphaBlendStateSetAlphaToCoverage(AlphaBlendAlphaToCoverage aeMode)
    {
        RendererShadowState& rShadowState = GetRendererShadowState();
        if (rShadowState.eAlphaBlendAlphaToCoverage != aeMode)
        {
            rShadowState.eAlphaBlendAlphaToCoverage = aeMode;
            rShadowState.uiDirty |= 0x10;
        }
    }

    // src: PC_PDB_2019 0x1401e0320 (AlphaBlendStateSetWriteMode, with its parameter)
    inline void Renderer::AlphaBlendStateSetWriteMode(AlphaBlendWriteMode aeMode)
    {
        RendererShadowState& rShadowState = GetRendererShadowState();
        if (rShadowState.eAlphaBlendWriteMode != aeMode)
        {
            rShadowState.eAlphaBlendWriteMode = aeMode;
            rShadowState.uiDirty |= 0x10;
        }
    }

    // src: PC_PDB_2019 0x1401e05d0 (DepthStencilStateSetDepthMode, with its parameter)
    inline void Renderer::DepthStencilStateSetDepthMode(DepthStencilDepthMode aeMode)
    {
        RendererShadowState& rShadowState = GetRendererShadowState();
        if (rShadowState.eDepthStencilDepthMode != aeMode)
        {
            rShadowState.eDepthStencilDepthMode = aeMode;
            rShadowState.uiDirty |= 0x4;
        }
    }

    // src: PDB 1.10.155 0x1401ed080 (DepthStencilStateSetStencilMode, with its parameters)
    inline void Renderer::DepthStencilStateSetStencilMode(DepthStencilStencilMode aeMode, unsigned int auiRef)
    {
        RendererShadowState& rShadowState = GetRendererShadowState();
        if (rShadowState.eDepthStencilStencilMode != aeMode || rShadowState.uiStencilRef != auiRef)
        {
            rShadowState.eDepthStencilStencilMode = aeMode;
            rShadowState.uiStencilRef = auiRef;
            rShadowState.uiDirty |= 0x4;
        }
    }

    // src: PC_PDB_2019 0x141d20860 (RasterStateSetFillMode, with its parameter)
    inline void Renderer::RasterStateSetFillMode(RasterStateFillMode aeMode)
    {
        RendererShadowState& rShadowState = GetRendererShadowState();
        if (rShadowState.eRasterStateFillMode != aeMode)
        {
            rShadowState.eRasterStateFillMode = aeMode;
            rShadowState.uiDirty |= 0x8;
        }
    }

    // src: PC_PDB_2019 0x141d20810 (RasterStateSetCullMode, with its parameter)
    inline void Renderer::RasterStateSetCullMode(RasterStateCullMode aeMode)
    {
        RendererShadowState& rShadowState = GetRendererShadowState();
        if (rShadowState.eRasterStateCullMode != aeMode)
        {
            rShadowState.eRasterStateCullMode = aeMode;
            rShadowState.uiDirty |= 0x8;
        }
    }

    // src: PDB 1.10.155 0x1401e0b30 (RasterStateSetDepthBias, with its parameter)
    inline void Renderer::RasterStateSetDepthBias(RasterStateDepthBiasMode aeMode)
    {
        RendererShadowState& rShadowState = GetRendererShadowState();
        if (rShadowState.eRasterStateDepthBiasMode != aeMode)
        {
            rShadowState.eRasterStateDepthBiasMode = aeMode;
            rShadowState.uiDirty |= 0x8;
        }
    }

    // src: PC_PDB_2019 0x141d208b0 (RasterStateSetScissorMode, with its parameter)
    inline void Renderer::RasterStateSetScissorMode(RasterStateScissorMode aeMode)
    {
        RendererShadowState& rShadowState = GetRendererShadowState();
        if (rShadowState.eRasterStateScissorMode != aeMode)
        {
            rShadowState.eRasterStateScissorMode = aeMode;
            rShadowState.uiDirty |= 0x8;
        }
    }

    void Renderer::Init(const RendererInitOSData& aOSData, const ApplicationWindowProperties& aFBData, RendererInitReturn& aOut)
    {
        AutoMemContext tempMemContext22(MC_RENDER_SYSTEM, false, __FILE__, __LINE__);

        BSGraphics_pUCodeBuffer = static_cast<char*>(MemoryManager::Instance().Allocate(0x408800, 0, false));

        BSGraphics_gState.uiBackBufferWidth = aFBData.uiWidth;
        BSGraphics_gState.uiBackBufferHeight = aFBData.uiHeight;
        BSGraphics_gState.uiScreenWidth = aFBData.uiWidth;
        BSGraphics_gState.uiScreenHeight = aFBData.uiHeight;

        BSGraphics_pData->bAppFullScreen = aFBData.bFullScreen;
        BSGraphics_pData->bBorderlessWindow = aFBData.bBorderlessWindow;
        BSGraphics_pData->bVSync = aFBData.bVSync;
        BSGraphics_pData->RenderWindowA[0].iWindowX = aFBData.iX;
        BSGraphics_pData->RenderWindowA[0].iWindowY = aFBData.iY;
        BSGraphics_pData->uiAdapter = aOSData.uiAdapter;
        BSGraphics_pData->DesiredRefreshRate.Numerator = aFBData.uiRefreshRate;
        BSGraphics_pData->DesiredRefreshRate.Denominator = 1;

        InitWindows(aOSData);
        InitD3D(aOSData);
        InitOcclusionQueries();
        InitEventQueries();

        BSGraphics_TriShapeCache.Init(0x3000);
        BSGraphics_DynamicTriShapeCache.Init(0x400);
        BSGraphics_LineShapeCache.Init(0);
        BSGraphics_DynamicLineShapeCache.Init(0);
        BSGraphics_TriShapeDataAccessCache.Init(0x400);

        AlphaBlendStateSetMode(ALPHA_BLEND_MODE_DEFAULT);
        AlphaBlendStateSetAlphaToCoverage(ALPHA_BLEND_ALPHA_TO_COVERAGE_DEFAULT);
        AlphaBlendStateSetWriteMode(ALPHA_BLEND_WRITE_MODE_DEFAULT);
        DepthStencilStateSetDepthMode(DEPTH_STENCIL_DEPTH_MODE_DEFAULT);
        DepthStencilStateSetStencilMode(DEPTH_STENCIL_STENCIL_MODE_DEFAULT, 0xff);
        RasterStateSetFillMode(RASTER_STATE_FILL_MODE_DEFAULT);
        RasterStateSetCullMode(RASTER_STATE_CULL_MODE_DEFAULT);
        RasterStateSetDepthBias(RASTER_STATE_DEPTHBIAS_MODE_DEFAULT);
        RasterStateSetScissorMode(RASTER_STATE_SCISSOR_MODE_DEFAULT);
        for (unsigned int uiIndex = 0; uiIndex < 16; ++uiIndex)
        {
            RendererShadowState& rShadowState = GetRendererShadowState(); // Q14: the shadow state fetched once per iteration, kept for the bytes (the PDB lists no such local; direct getter calls make the target DIFFER)
            if (rShadowState.ePSTextureAddressMode[uiIndex] != TEXTURE_ADDRESS_MODE_DEFAULT)
            {
                rShadowState.ePSTextureAddressMode[uiIndex] = TEXTURE_ADDRESS_MODE_DEFAULT;
                rShadowState.uiPSTextureStateDirty |= 1 << uiIndex;
            }
            if (rShadowState.ePSTextureFilterMode[uiIndex] != TEXTURE_FILTER_MODE_DEFAULT)
            {
                rShadowState.ePSTextureFilterMode[uiIndex] = TEXTURE_FILTER_MODE_DEFAULT;
                rShadowState.uiPSTextureStateDirty |= 1 << uiIndex;
            }
            {
                RendererShadowState& rTextureShadowState = GetRendererShadowState(); // Q14: a second fetch for the texture clear, kept for the bytes (the PDB lists no such local; merging it into the first reference, or calling the getter directly, makes the target DIFFER)
                if (rTextureShadowState.pPSTexture[uiIndex])
                {
                    rTextureShadowState.pPSTexture[uiIndex] = 0;
                    rTextureShadowState.uiPSTextureDirty |= 1 << uiIndex;
                }
            }
        }

        Data.D3DResourceCreator = new BSD3DResourceCreator();
        Data.bInitialized = true;
        aOut.hwnd = Data.RenderWindowA[0].hWnd;

        if (BSGraphics_bShaderCache_uValue_str)
            CreateDirectoryA("Data/ShaderCache", 0);

        InitImagespaceLUT();
    }
}
