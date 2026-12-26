// src/f4staging/f4blk_140ae0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"

// @f4 0x140ae8780
namespace f4m_140ae8780 {
class NiAVObject;
class NiCamera;
class NiDirectionalLight;
class BSGeometry;
class BSShaderAccumulator;
class ShadowSceneNode;

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
private:
    T* m_pObject;
};

namespace BSStringPool
{
    struct Entry;
}

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;  // name is a guess
    uint32_t uiLockCount;     // name is a guess
};

template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin() { return size == 0 ? 0 : static_cast<T*>(Allocator::data); }
    T* end() { return size == 0 ? 0 : static_cast<T*>(Allocator::data) + size; }
};

template <unsigned Alignment>
class BSTAlignedHeapArrayAllocator
{
public:
    class Allocator;
};

template <unsigned Alignment>
class BSTAlignedHeapArrayAllocator<Alignment>::Allocator
{
public:
    void* data;
    uint32_t capacity;
};

template <class T>
class NiRect
{
public:
    T fLeft;    // field names are guesses
    T fRight;
    T fTop;
    T fBottom;
};

class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;
};

struct UIShaderColors
{
    NiRect<float> kMaskRect;   // part of the quad, relative to it (guess)
    NiColorA kColor;           // name is a guess
    uint32_t uiUnknown20;      // meaning unknown
    uint32_t uiUnknown24;      // meaning unknown
    uint32_t uiUnknown28;      // meaning unknown
    uint32_t uiUnknown2C;      // meaning unknown
    uint32_t uiUnknown30;      // meaning unknown
    uint32_t uiFlags;          // bit 0 in use, bit 2 mirrored (guesses)
};

struct __declspec(align(16)) UIShaderFXInfo
{
    NiRect<float> kRect;       // name is a guess
    UIShaderColors kColors;    // name is a guess
};

// Layout read from OldScreenEffectControl's constructor and Update; the field names are guesses.
class OldScreenEffectControl
{
public:
    float fOffsetX;              // +0x00
    float fOffsetY;              // +0x04
    float fFlashOutput;          // +0x08
    float fIntensity;            // +0x0C
    float fScrollPos;            // +0x10
    float fScrollSpeed;          // +0x14
    float fNoiseAmplitude;       // +0x18
    float fNoiseFrequency;       // +0x1C
    float fOffTimeMin;           // +0x20
    float fOffTimeMax;           // +0x24
    float fOnTimeMin;            // +0x28
    float fOnTimeMax;            // +0x2C
    float fOnNoiseFrequency;     // +0x30
    float fOnNoiseOffset;        // +0x34
    float fScrollDelayMin;       // +0x38
    float fScrollDelayMax;       // +0x3C
    bool bEnabled;               // +0x40
    float fFlash;                // +0x44
    float fFlashDecayRate;       // +0x48
    float fWobbleTime;           // +0x4C
    float fScrollDelay;          // +0x50
    float fToggleTimer;          // +0x54
    float fRollPos;              // +0x58
    float fWobbleAmplitude;      // +0x5C
    float fWobbleDuration;       // +0x60
    float fRollSpeed;            // +0x64
    float fTime;                 // +0x68
    bool bOn;                    // +0x6C
};

namespace BSGraphics
{
    // Only the value this function passes is known; the names are guesses.
    enum SetRenderTargetMode
    {
        SRTM_DEFAULT = 3
    };

    enum ClearDepthStencilTarget
    {
        CLEAR_DEPTH_STENCIL_TARGET_ALL = 3
    };

    class RenderTargetManager
    {
    public:
        void AcquireDepthStencil(int aiTarget);
        void ReleaseDepthStencil(int aiTarget);
        void SetCurrentRenderTarget(int aiIndex, int aiTarget, SetRenderTargetMode aeMode);
        void SetCurrentDepthStencilTarget(int aiTarget, SetRenderTargetMode aeMode, int aiSlice, bool abReadOnly);
        void SetCurrentViewportDefault();
    };

    class Renderer
    {
    public:
        void Flush();
        void ClearColor();
        void ClearDepthStencil(ClearDepthStencilTarget aeTarget);
    };
}

class UI;

namespace Interface3D
{
    // Only the values this function tests are known; the names are guesses.
    enum BackgroundMode
    {
        BGMODE_SOLID_COLOR = 2
    };

    enum PostEffect
    {
        POSTFX_FORWARD_A = 2,
        POSTFX_FORWARD_B = 3
    };

    enum HighlightEffect {};
    enum OffscreenMenuSize {};
    enum ScreenMode {};
    enum OffscreenMenuBlendMode {};
}

enum UI_DEPTH_PRIORITY {};

namespace Interface3D
{
    class Renderer
    {
    public:
        struct LightParams;

    private:
        void RenderMain(unsigned int auiDestTarget);
        void DrawModel(NiAVObject* apModel, ShadowSceneNode* apSSN, NiCamera* apCamera, unsigned int auiDestTarget,
                       bool abClearRenderTarget, bool abClearDepthStencil, bool abNotPostAA);
        void DrawModelForward(NiAVObject* apModel, ShadowSceneNode* apSSN, NiCamera* apCamera, unsigned int auiDestTarget);

        BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator> ColorFXInfosA;       // +0x00
        BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator> BackgroundFXInfosA;  // +0x18
        BSReadWriteLock CachedQuadsLock;                     // +0x30
        NiColorA ClearColor;                                 // +0x38
        float OpacityAlpha;                                  // +0x48
        bool bEnabled;                                       // +0x4C
        bool _Offscreen3DEnabled;                            // +0x4D
        bool bHideScreenWhenDisabled;                        // +0x4E
        bool bUsePremultAlpha;                               // +0x4F
        bool bClearRenderTarget;                             // +0x50
        bool bClearDepthStencilMainScreen;                   // +0x51
        bool bClearDepthStencilOffscreen;                    // +0x52
        bool bPostAA;                                        // +0x53
        bool bUseFullPremultAlpha;                           // +0x54
        bool AlwaysRenderWhenEnabled;                        // +0x55
        bool bDefRenderMainScreen;                           // +0x56
        bool EnableAO;                                       // +0x57
        bool UseLongRangeCamera;                             // +0x58
        bool NeedsLightSetup;                                // +0x59
        bool NeedsLightSetupOffscreen;                       // +0x5A
        BackgroundMode bgmode;                               // +0x5C
        PostEffect postfx;                                   // +0x60
        HighlightEffect highlightfx;                         // +0x64
        OffscreenMenuSize omsize;                            // +0x68
        ScreenMode screenmode;                               // +0x6C
        OffscreenMenuBlendMode eMenuBlend;                   // +0x70
        UI_DEPTH_PRIORITY eDepth;                            // +0x74
        NiPointer<NiAVObject> spWorldAttachedElementRoot;    // +0x78
        NiPointer<NiAVObject> spScreenAttachedElementRoot;   // +0x80
        NiPointer<NiAVObject> spOffscreenElement;            // +0x88
        BSTArray<NiPointer<BSGeometry>, BSTArrayHeapAllocator> spDisplayGeometryA;   // +0x90
        NiAVObject* pElementRequiringFullVieport;            // +0xA8
        NiAVObject* pHighlightedElement;                     // +0xB0
        bool bHighlightOffscreen;                            // +0xB8
        OldScreenEffectControl pipfx;                        // +0xBC
        OldScreenEffectControl vatsfx;                       // +0x12C
        NiPointer<BSShaderAccumulator> spAccum;              // +0x1A0
        NiPointer<NiCamera> spCamera_PipboyAspect;           // +0x1A8
        NiPointer<NiCamera> spCamera_NativeAspect;           // +0x1B0
        NiPointer<NiCamera> spCamera_NativeAspect_LongRange; // +0x1B8
        int iCustomRenderTarget;                             // +0x1C0
        int iCustomSwapTarget;                               // +0x1C4
        BSTArray<LightParams, BSTArrayHeapAllocator> MainLightsA;        // +0x1C8
        BSTArray<LightParams, BSTArrayHeapAllocator> OffscreenLightsA;   // +0x1E0
        float fMenuDiffuseIntensity;                         // +0x1F8
        float fMenuEmitIntensity;                            // +0x1FC
        float fMenuDiffuseIntensityWA;                       // +0x200
        float fMenuEmitIntensityWA;                          // +0x204
        BSFixedString strName;                               // +0x208
        BSFixedString strScreenGeomName;                     // +0x210
        BSFixedString strScreenMaterialName;                 // +0x218
        BSFixedString strMaskedGeomName;                     // +0x220
        BSFixedString strMaskedMaterialName;                 // +0x228
        NiDirectionalLight* pDirectionalLight;               // +0x230
        NiPointer<ShadowSceneNode> spScreenSSN;              // +0x238
        NiPointer<ShadowSceneNode> spOffscreenSSN;           // +0x240
    };
}

struct UIMaskQuad
{
    float fLeft;    // field names are guesses
    float fTop;
    float fRight;
    float fBottom;
};

// A global block of shader state; its real name and most of its fields are unknown.
struct ShaderStateGlobals
{
    ShadowSceneNode* pShadowSceneNode;   // +0x00 (guess, from other functions)
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    float fTimerValues[5];         // +0x28 filled by BSShaderManager::UpdateTimers
    float fAccumulatedTime;        // +0x3C UpdateTimers adds fTimerValues[1] (guess)
    int iTimerValue4;              // +0x40 (int)fTimerValues[4] (guess)
    float fLoadedRangeCenterX;     // +0x44 set by BSShaderManager::SetLoadedRange (guess)
    float fLoadedRangeCenterY;     // +0x48 (guess)
    float fLoadedRangeHalfWidth;   // +0x4C (guess)
    float fLoadedRangeHalfHeight;  // +0x50 (guess)
    bool bInterior;                // +0x54 set by BSShaderManager::SetInterior
    uint32_t uiUnknown58;  // meaning unknown
    uint32_t uiUnknown5C;  // meaning unknown
    uint32_t uiUnknown60;  // meaning unknown
    uint32_t uiUnknown64;  // meaning unknown
    uint32_t uiUnknown68;  // meaning unknown
    uint32_t uiUnknown6C;  // meaning unknown
    float fMenuEmitIntensity;      // +0x70 (guess)
    float fMenuDiffuseIntensity;   // +0x74 (guess)
    uint32_t uiUnknown78;  // meaning unknown
    uint32_t uiUnknown7C;  // meaning unknown
    uint32_t uiUnknown80;  // meaning unknown
    uint32_t uiUnknown84;  // meaning unknown
    uint32_t uiUnknown88;  // meaning unknown
    float fFadeStartDistance;      // +0x8C read by the lighting shader (guess)
    float fFadeEndDistance;        // +0x90 (guess)
    uint32_t uiUnknown94;  // meaning unknown
    uint32_t uiUnknown98;  // meaning unknown
    uint32_t uiUnknown9C;  // meaning unknown
    uint32_t uiUnknownA0;  // meaning unknown
    uint32_t uiUnknownA4;  // meaning unknown
    uint32_t uiUnknownA8;  // meaning unknown
    uint32_t uiUnknownAC;  // meaning unknown
    uint32_t uiUnknownB0;  // meaning unknown
    uint32_t uiUnknownB4;  // meaning unknown
    uint32_t uiUnknownB8;  // meaning unknown
    uint32_t uiUnknownBC;  // meaning unknown
    NiColorA kDirectionalAmbient[4];       // +0xC0 set by BSShaderManager::SetDirectionalAmbientColors (guess)
    NiColorA kLocalDirectionalAmbient[4];  // +0x100 set by BSShaderManager::SetLocalDirectionalAmbientColors (guess)
    NiColorA kAmbientColor140;     // +0x140 set with the ambient colors, meaning unknown
    bool bAmbientFlag;             // +0x150 set with the ambient colors, meaning unknown
    uint32_t uiUnknown154;  // meaning unknown
    uint32_t uiUnknown158;  // meaning unknown
    uint32_t uiUnknown15C;  // meaning unknown
    uint32_t uiUnknown160;  // meaning unknown
    uint32_t uiUnknown164;  // meaning unknown
    uint32_t uiUnknown168;  // meaning unknown
    uint32_t uiUnknown16C;  // meaning unknown
    uint32_t uiUnknown170;  // meaning unknown
    uint32_t uiUnknown174;  // meaning unknown
    uint32_t uiUnknown178;  // meaning unknown
    uint32_t uiUnknown17C;  // meaning unknown
    uint32_t uiUnknown180;  // meaning unknown
    uint32_t uiUnknown184;  // meaning unknown
    uint32_t uiUnknown188;  // meaning unknown
    float fAccumulatedTime2;       // +0x18C UpdateTimers adds fTimerValues[1] (guess)
    uint32_t uiUnknown190;  // meaning unknown
    uint32_t uiUnknown194;  // meaning unknown
    uint32_t uiUnknown198;  // meaning unknown
    uint32_t uiUnknown19C;  // meaning unknown
    uint32_t uiUnknown1A0;  // meaning unknown
    uint32_t uiUnknown1A4;  // meaning unknown
    uint32_t uiUnknown1A8;  // meaning unknown
    uint32_t uiUnknown1AC;  // meaning unknown
    uint32_t uiUnknown1B0;  // meaning unknown
    uint32_t uiUnknown1B4;  // meaning unknown
    uint32_t uiUnknown1B8;  // meaning unknown
    uint32_t uiUnknown1BC;  // meaning unknown
    float fUIMaskQuadCount;        // +0x1C0 (guess)
    float fUIMaskEdgeSharpness;    // +0x1C4 (guess)
    float fUIPostAA;               // +0x1C8 1 when the renderer draws after AA (guess)
    float fUIOpacityAlpha;         // +0x1CC (guess)
    UIMaskQuad kUIMaskQuads[16];   // +0x1D0 (guess)
    NiColorA kUIMaskColors[16];    // +0x2D0 (guess)
};

extern ShaderStateGlobals DAT_146721b70;
extern BSGraphics::RenderTargetManager DAT_14384fd30;  // the render target manager instance
extern BSGraphics::Renderer DAT_1461e0900;             // the BSGraphics::Renderer instance
extern UI* DAT_1458d0898;                              // UI::pinstanceS
extern SettingT<INISettingCollection> DAT_14377c760;   // the INI setting fUIMaskRectEdgeSharpness:Interface (unbound in the map)

bool FUN_142043870(UI* apUI, const BSFixedString& arName);   // UI::CustomRenderHasMenus

// src: PC_PDB_2019 0x140ae8780
void Interface3D::Renderer::RenderMain(unsigned int auiDestTarget)
{
    if (spScreenAttachedElementRoot)
    {
        DAT_14384fd30.AcquireDepthStencil(3);

        unsigned int uiQuadCount = 0;
        if (strMaskedGeomName.QLength() || strMaskedMaterialName.QLength())
        {
            BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLock(CachedQuadsLock);
            for (UIShaderFXInfo* pInfo = BackgroundFXInfosA.begin(), *pEnd = BackgroundFXInfosA.end(); pInfo != pEnd; ++pInfo)
            {
                if (pInfo->kColors.uiFlags & 1)
                {
                    float fWidth = pInfo->kRect.fRight - pInfo->kRect.fLeft;
                    float fHeight = pInfo->kRect.fBottom - pInfo->kRect.fTop;
                    UIMaskQuad kQuad;
                    kQuad.fLeft = pInfo->kRect.fLeft + fWidth * pInfo->kColors.kMaskRect.fLeft;
                    kQuad.fTop = pInfo->kRect.fTop + fHeight * pInfo->kColors.kMaskRect.fTop;
                    kQuad.fRight = pInfo->kRect.fLeft + fWidth * pInfo->kColors.kMaskRect.fRight;
                    kQuad.fBottom = pInfo->kRect.fTop + fHeight * pInfo->kColors.kMaskRect.fBottom;
                    DAT_146721b70.kUIMaskQuads[uiQuadCount] = kQuad;
                    DAT_146721b70.kUIMaskColors[uiQuadCount] = pInfo->kColors.kColor;
                    if ((bool)((pInfo->kColors.uiFlags >> 2) & 1))
                        DAT_146721b70.kUIMaskQuads[uiQuadCount].fLeft = -DAT_146721b70.kUIMaskQuads[uiQuadCount].fLeft;
                    ++uiQuadCount;
                }
                if (uiQuadCount == 16)
                    break;
            }
        }

        DAT_146721b70.fUIMaskQuadCount = (float)uiQuadCount;
        DAT_146721b70.fUIMaskEdgeSharpness = DAT_14377c760.uValue.f;
        DAT_146721b70.fUIPostAA = bPostAA ? 1.0f : 0.0f;
        DAT_146721b70.fUIOpacityAlpha = OpacityAlpha;

        DAT_14384fd30.SetCurrentRenderTarget(0, auiDestTarget, BSGraphics::SRTM_DEFAULT);
        DAT_14384fd30.SetCurrentViewportDefault();
        switch (postfx)
        {
        case POSTFX_FORWARD_A:
        case POSTFX_FORWARD_B:
            DAT_14384fd30.SetCurrentDepthStencilTarget(0, BSGraphics::SRTM_DEFAULT, 0, false);
            break;
        default:
            DAT_14384fd30.SetCurrentDepthStencilTarget(1, BSGraphics::SRTM_DEFAULT, 0, false);
            if (bClearDepthStencilMainScreen)
                DAT_1461e0900.ClearDepthStencil(BSGraphics::CLEAR_DEPTH_STENCIL_TARGET_ALL);
            break;
        }
        if (bgmode == BGMODE_SOLID_COLOR)
            DAT_1461e0900.ClearColor();
        DAT_1461e0900.Flush();

        DAT_146721b70.fMenuDiffuseIntensity = fMenuDiffuseIntensity;
        DAT_146721b70.fMenuEmitIntensity = fMenuEmitIntensity;

        switch (postfx)
        {
        case POSTFX_FORWARD_A:
        case POSTFX_FORWARD_B:
            if (!bDefRenderMainScreen)
            {
                if (AlwaysRenderWhenEnabled
                    || (_Offscreen3DEnabled && (spOffscreenElement || (pHighlightedElement && bHighlightOffscreen)))
                    || FUN_142043870(DAT_1458d0898, strName))
                {
                    NiCamera* pCamera;
                    if (auiDestTarget == 60 || auiDestTarget == 61)
                        pCamera = spCamera_PipboyAspect;
                    else
                        pCamera = UseLongRangeCamera ? spCamera_NativeAspect_LongRange : spCamera_NativeAspect;
                    DrawModelForward(spScreenAttachedElementRoot, spScreenSSN, pCamera, auiDestTarget);
                }
                break;
            }
            // the main screen pass falls back to the normal draw
        default:
            {
                NiCamera* pCamera;
                if (auiDestTarget == 60 || auiDestTarget == 61)
                    pCamera = spCamera_PipboyAspect;
                else
                    pCamera = UseLongRangeCamera ? spCamera_NativeAspect_LongRange : spCamera_NativeAspect;
                DrawModel(spScreenAttachedElementRoot, spScreenSSN, pCamera, auiDestTarget, !bDefRenderMainScreen,
                          bClearDepthStencilMainScreen, !bPostAA);
            }
            break;
        }

        DAT_14384fd30.ReleaseDepthStencil(3);
    }
}
}   // namespace f4m_140ae8780

// @f4 0x140ae8b60
namespace f4m_140ae8b60 {
class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();
};

extern BSReadWriteLock DAT_145a66b50;
extern char DAT_145a66b58;
extern unsigned int DAT_145a66b68;

extern "C" unsigned int FUN_140aeab40(void* apArray, bool* apLess, unsigned int auiFirst, unsigned int auiLast);
extern "C" void FUN_140aeac30(void* apArray, bool* apLess, unsigned int auiFirst, unsigned int auiLast);

namespace Interface3D {
class Renderer {
public:
    static void PresortRenderers();
};
}

// src: PC_PDB_2019 0x140ae8b60
void Interface3D::Renderer::PresortRenderers()
{
    DAT_145a66b50.LockForWrite();
    {
        bool bLess;
        memset(&bLess, 0, sizeof bLess);
        unsigned int uiCount = DAT_145a66b68;
        if (uiCount > 1) {
            unsigned int uiLast = uiCount - 1;
            if (uiLast != 0) {
                unsigned int uiPivot = FUN_140aeab40(&DAT_145a66b58, &bLess, 0, uiLast);
                if (uiPivot != 0) {
                    FUN_140aeac30(&DAT_145a66b58, &bLess, 0, uiPivot - 1);
                }
                if (uiPivot < DAT_145a66b68 - 1) {
                    FUN_140aeac30(&DAT_145a66b58, &bLess, uiPivot + 1, uiLast);
                }
            }
        }
    }
    DAT_145a66b50.UnlockWrite();
}
}   // namespace f4m_140ae8b60
