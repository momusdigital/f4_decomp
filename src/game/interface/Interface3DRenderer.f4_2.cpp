// Functions of game/interface/Interface3DRenderer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdlib.h>
#include <string.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "NiPointer.h"

// @f4 0x140ae75a0  game/interface/Interface3DRenderer.cpp:309
namespace ns_Interface3D_Renderer_ctor {
class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedString &);
    BSFixedString(const char *);
    ~BSFixedString();
    const char *data;
};
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refCount;
};
template<class T> class NiPointer {
public:
    T *ptr;
    NiPointer() : ptr(0) {}
    T *operator->() const { return ptr; }
    void operator=(T *value) {
        T *old = ptr;
        if (old != value) {
            if (value) _InterlockedIncrement(&value->refCount);
            ptr = value;
            if (old && !_InterlockedDecrement(&old->refCount)) old->DeleteThis();
        }
    }
};
struct NiColorA {
    float r,g,b,a;
    NiColorA(float red, float green, float blue, float alpha) : r(red),g(green),b(blue),a(alpha) {}
};
class NiObjectNET : public NiRefObject {
public:
    void SetName(BSFixedString &&amName);
    void SetName(const char *name) { SetName(BSFixedString(name)); }
};
class NiAVObject : public NiObjectNET {};
class NiCamera : public NiAVObject {};
class NiDirectionalLight;
enum BATCHRENDERER_CREATION_MODE { InterfaceMode = 99 };
class BSShaderAccumulator : public NiRefObject {
public:
    char batching[0x590-sizeof(NiRefObject)];
    BSShaderAccumulator(BATCHRENDERER_CREATION_MODE);
};
class ShadowSceneNode;
extern void BSShaderManager_SetShadowSceneNode(int aiIndex, ShadowSceneNode *apSSN);
class ShadowSceneNode : public NiAVObject {
public:
    char sceneData[0x224-sizeof(NiAVObject)];
    unsigned char index;
    char renderFlags[3];
    bool interfaceNode;
    char remainder[0x330-0x229];
    ShadowSceneNode(unsigned, unsigned);
    void SetIndex(unsigned char i) { index = i; BSShaderManager_SetShadowSceneNode(i, this); }
};
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
class BSTAlignedHeapArrayAllocatorBase {
    void *data;
    unsigned capacity;
public:
    BSTAlignedHeapArrayAllocatorBase();
};
struct HeapArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    HeapArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
};
struct FXArray {
    BSTAlignedHeapArrayAllocatorBase allocator;
    BSTArrayBase base;
    FXArray() { BSTArrayBase_ctor(&base); }
};
struct BSReadWriteLock {
    unsigned writerThread;
    volatile unsigned state;
    BSReadWriteLock();
};
struct OldScreenEffectControl {
    float settings[28];
    OldScreenEffectControl();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
static inline void *Allocate(size_t size, unsigned alignment) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(reinterpret_cast<char *>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, alignment, alignment != 0);
}
extern __declspec(thread) unsigned etMemContextS;
extern unsigned BSGraphics_gRenderTargetManager_pRenderTargetDataA_60_uiWidth, BSGraphics_gRenderTargetManager_pRenderTargetDataA_60_uiHeight, BSGraphics_gRenderTargetManager, BSGraphics_gRenderTargetManager_pRenderTargetDataA_0_uiHeight;
extern float fDefaultFOV_uValue_str, fUICameraFarDistance_uValue_str, fUICameraNearDistance_uValue_str, fLongRangeUICameraFarDistance_uValue_str, fLongRangeUICameraNearDistance_uValue_str;
namespace Interface3D {
class Renderer {
    FXArray ColorFXInfosA;
    FXArray BackgroundFXInfosA;
    BSReadWriteLock CachedQuadsLock;
    NiColorA ClearColor;
    float OpacityAlpha;
    bool bEnabled;
    bool _Offscreen3DEnabled;
    bool bHideScreenWhenDisabled;
    bool bUsePremultAlpha;
    bool bClearRenderTarget;
    bool bClearDepthStencilMainScreen;
    bool bClearDepthStencilOffscreen;
    bool bPostAA;
    bool bUseFullPremultAlpha;
    bool AlwaysRenderWhenEnabled;
    bool bDefRenderMainScreen;
    bool EnableAO;
    bool UseLongRangeCamera;
    bool NeedsLightSetup;
    bool NeedsLightSetupOffscreen;
    int bgmode;
    int postfx;
    int highlightfx;
    int omsize;
    int screenmode;
    int eMenuBlend;
    int eDepth;
    NiPointer<NiAVObject> spWorldAttachedElementRoot;
    NiPointer<NiAVObject> spScreenAttachedElementRoot;
    NiPointer<NiAVObject> spOffscreenElement;
    HeapArray spDisplayGeometryA;
    NiAVObject *pElementRequiringFullVieport;
    NiAVObject *pHighlightedElement;
    bool bHighlightOffscreen;
    OldScreenEffectControl pipfx;
    OldScreenEffectControl vatsfx;
    NiPointer<BSShaderAccumulator> spAccum;
    NiPointer<NiCamera> spCamera_PipboyAspect;
    NiPointer<NiCamera> spCamera_NativeAspect;
    NiPointer<NiCamera> spCamera_NativeAspect_LongRange;
    int iCustomRenderTarget;
    int iCustomSwapTarget;
    HeapArray MainLightsA;
    HeapArray OffscreenLightsA;
    float fMenuDiffuseIntensity;
    float fMenuEmitIntensity;
    float fMenuDiffuseIntensityWA;
    float fMenuEmitIntensityWA;
    BSFixedString strName;
    BSFixedString strScreenGeomName;
    BSFixedString strScreenMaterialName;
    BSFixedString strMaskedGeomName;
    BSFixedString strMaskedMaterialName;
    NiDirectionalLight *pDirectionalLight;
    NiPointer<ShadowSceneNode> spScreenSSN;
    NiPointer<ShadowSceneNode> spOffscreenSSN;


    void Reset();
    NiCamera *SetupCamera(float afFOV, float afAspect, float aNear, float aFar);
    Renderer(const BSFixedString &astrName, float aFOV, bool aAlwaysRenderWhenEnabled);
};

// src: PC_PDB_2019 0x140ae75a0
Renderer::Renderer(const BSFixedString &astrName, float aFOV, bool aAlwaysRenderWhenEnabled)
    : CachedQuadsLock(BSReadWriteLock()), ClearColor(0,0,0,0), OpacityAlpha(1.0f), _Offscreen3DEnabled(true),
      AlwaysRenderWhenEnabled(aAlwaysRenderWhenEnabled), eDepth(0), strName(astrName), pDirectionalLight(0) {
    bEnabled = false;
    Reset();
    etMemContextS = 66;
    void *memory = Allocate(sizeof(BSShaderAccumulator), 0);
    spAccum = memory ? new (memory) BSShaderAccumulator(InterfaceMode) : 0;
    float aspect = static_cast<float>(BSGraphics_gRenderTargetManager_pRenderTargetDataA_60_uiWidth) / BSGraphics_gRenderTargetManager_pRenderTargetDataA_60_uiHeight;
    float nativeAspect = static_cast<float>(BSGraphics_gRenderTargetManager) / BSGraphics_gRenderTargetManager_pRenderTargetDataA_0_uiHeight;
    spCamera_PipboyAspect = SetupCamera(aFOV > 0.0f ? aFOV : fDefaultFOV_uValue_str, aspect, fUICameraNearDistance_uValue_str, fUICameraFarDistance_uValue_str);
    spCamera_PipboyAspect->SetName("UI Camera (Pipboy)");
    spCamera_NativeAspect = SetupCamera(aFOV > 0.0f ? aFOV : fDefaultFOV_uValue_str, nativeAspect, fUICameraNearDistance_uValue_str, fUICameraFarDistance_uValue_str);
    spCamera_NativeAspect->SetName("UI Camera (Native)");
    spCamera_NativeAspect_LongRange = SetupCamera(aFOV > 0.0f ? aFOV : fDefaultFOV_uValue_str, nativeAspect, fLongRangeUICameraNearDistance_uValue_str, fLongRangeUICameraFarDistance_uValue_str);
    spCamera_NativeAspect_LongRange->SetName("UI Camera (Native/Far)");
    bHighlightOffscreen = false;
    memory = Allocate(sizeof(ShadowSceneNode), 16);
    spScreenSSN = memory ? new (memory) ShadowSceneNode(8,8) : 0;
    spScreenSSN->SetName("Interface3D Root");
    spScreenSSN->SetIndex(4);
    spScreenSSN->interfaceNode = true;
    memory = Allocate(sizeof(ShadowSceneNode), 16);
    spOffscreenSSN = memory ? new (memory) ShadowSceneNode(8,8) : 0;
    spOffscreenSSN->SetName("Interface3D Root Offscreen");
    spOffscreenSSN->SetIndex(4);
    spOffscreenSSN->interfaceNode = true;
}
}
}   // namespace ns_Interface3D_Renderer_ctor

// @f4 0x140aeb7f0  bscore/BSTArray.inl:155
namespace ns_BSTArray_Interface3D_Renderer_LightParams_BSTArrayHeapAllocator_dtor {


class Interface3D
{
public:
    class Renderer
    {
    public:
        // An element of the array; its fields are not identified yet.
        struct LightParams
        {
            uint64_t unk00;
            uint64_t unk08;
            uint64_t unk10;
            NiPointer<NiRefObject> unk18;
            NiPointer<NiRefObject> unk20;
        };
    };
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();

    void Clear(bool freeMemory)
    {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            if (freeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }
};

// Destroys every element, frees the block, and destroys the bases.
// src: PC_PDB_2019 0x140aeb7f0
template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
    Clear(true);
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}

template BSTArray<Interface3D::Renderer::LightParams, BSTArrayHeapAllocator>::~BSTArray();
}   // namespace ns_BSTArray_Interface3D_Renderer_LightParams_BSTArrayHeapAllocator_dtor
