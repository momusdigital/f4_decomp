// Functions of bsshader/BSShadowDirectionalLight in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIREFOBJECT_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3A.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiMatrix3.h"
#include <new>
#include <math.h>
#include <intrin.h>
#include "Setting.h"
#include "shared/NiFrustum.h"
#include "NiAVObject.h"
#include "NiBound.h"
#include "NiPointer.h"
#include "stddef.h"
#include "types/BSCompoundFrustum.h"
#include "types/BSMultiBoundRoom.h"
#include "types/NiCamera.h"
#include "types/BSPortalGraphEntry.h"

// @f4 0x1428ca1b0  bsshader/BSShadowDirectionalLight.cpp:55
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("NIREFOBJECT_SPECIAL_MEMBERS")
namespace ns_BSShadowDirectionalLight_ctor {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIREFOBJECT_SPECIAL_MEMBERS

template<class T, class Allocator=BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {};
class NiVisibleArray;
class BSShaderAccumulator;
class BSPortalGraphEntry { public: BSPortalGraphEntry(); };
class NiCamera : public NiRefObject { public: NiCamera(); };

struct NiPlane { NiPoint3 normal; float constant; };
struct NiFrustumPlanes { NiPlane planes[6]; unsigned int activePlanes; unsigned int pad64[3]; };
class NiCullingProcess {
public:
    virtual ~NiCullingProcess();
    bool useVirtualAppend;
    NiVisibleArray* visibleSet;
    NiCamera* camera;
    NiFrustum frustum;
    NiFrustumPlanes planes, customCullPlanes;
    bool cameraRelatedUpdates, updateAccumulateFlag, ignorePreprocess, bCustomCullPlanes;
};
class BSCullingProcess : public NiCullingProcess {
public:
    BSCullingProcess(NiVisibleArray*);
    unsigned char roomSharedMap[0x30];
    BSPortalGraphEntry* portalGraphEntry;
    unsigned int cullMode, typeStack[10], CTStackIndex;
    BSCompoundFrustum* compoundFrustum;
    BSShaderAccumulator* accumulator;
    bool recurseToGeometry;
};
class BSGeometryListCullingProcess : public BSCullingProcess {
public:
    BSGeometryListCullingProcess(NiVisibleArray*);
    BSTArray<NiAVObject*> collectedGeometry;
    BSTArray<unsigned int> alphaGroupStartIndices,alphaGroupEndIndices;
    BSTArray<const NiBound*> alphaGroupBounds;
    BSTArray<bool> alphaGroupFlags;
    const NiBound* currentBound;
    unsigned int currentAccumulatorIndex;
};
namespace BSGraphics {
class RenderTargetManager {
public:
    unsigned int QShadowMapArrayDepthStencil();
};
}
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;

class NiLight;
class BSPortal;
class BSPortalGraph;
// src: CommonLibF4 (Fallout 4 Community Shaders), BSLight and shadow map layouts
class NiTexture;
class BSLight : public NiRefObject {
public:
    virtual ~BSLight();
    enum eShape { DIRECTIONAL=1 };
    void SetShape(eShape,float,float,float,float,float,float);
    virtual void SetLight(NiLight*);
    virtual bool IsShadowLight();
    float currentFade, luminance;
    unsigned int cullResult;
    unsigned char unk01C[0x44];
    NiMatrix3 rotation;
    unsigned char unk090[0x10];
    union {
        float angularExponent;
        struct { float center[3], halfExtents[3]; } box;
        struct { float exponent, cosineCutoff; unsigned char unk08[0x10]; } cone;
    };
    NiPointer<NiLight> light;
    void* associationHead;
    void* associationTail;
    unsigned int associationCount;
    void* associationAllocator;
    BSSpinLock associationLock;
    unsigned char unk0E8[8];
    BSTArray<BSMultiBoundRoom*> rooms;
    BSTArray<BSPortal*> portals;
    unsigned char unk120[0x18];
    BSPortalGraph* portalGraph;
    BSCullingProcess* cullingProcess;
    NiPointer<NiAVObject> spotConeGeometry;
    unsigned char unk150[8];
    NiTexture* projectedTexture;
    unsigned char unk160[0x11];
    bool specialList, field172, portalStrict;
    unsigned char bShowDebugTexture;
    bool field175, affectWater, field177, specular, attenuationOnly, zeroRoughness, suppressRim;
    unsigned char unk17C[2];
    bool excludeFromPointLuminance;
    unsigned int shape;
    unsigned char unk184[0xc];
};
class BSShadowLight : public BSLight {
public:
    BSShadowLight();
    virtual void SetShadowMapCount(unsigned int);
    struct ShadowMap {
        float worldToShadow[4][4];
        NiCamera* camera;
        BSShaderAccumulator* accumulator;
        unsigned int depthStencilTarget, arraySlice;
        NiFrustumPlanes clipPlanes;
        float worldUnitsPerTexel;
        int gridQuantizer;
        int viewport[4];
        BSCullingProcess* cullingProcess;
        unsigned char unkE8;
        bool isFirstMap, isLastMap;
    };

    unsigned int shadowMapCount;
    ShadowMap* shadowMapData;
    unsigned int shadowMapDataCapacity;
    unsigned char unk1A4[4];
    unsigned int shadowMapDataSize;
    unsigned char unk1AC[0xc];
    BSTArray<NiPointer<NiAVObject> > shadowCasters;
    float shadowDepthBias;
    unsigned char unk1D4[8];
    bool godrayEmitter;
    float godrayIntensity, godrayNearClip;
    unsigned int godrayGridResolution;
    unsigned char unk1EC[0x14];
};

class BSShadowDirectionalLight : public BSShadowLight {
public:
    BSShadowDirectionalLight(unsigned int aiSplitCount);
    __declspec(align(16)) NiPoint3A kSunVector, kLastSunVector;
    float fSunUpdate;
    __declspec(align(16)) NiPoint3A kLastViewVector, kLastViewPos;
    float fsplits[4];
    NiPoint3 splitbounds[4][2];
    NiPointer<NiCamera> spFullFrustumCamera;
    BSGeometryListCullingProcess* pFullFrustumCullProc;
    bool bClipSpacePlanesReady;
};

static_assert(sizeof(BSGeometryListCullingProcess)==0x228,"geometry list");
static_assert(sizeof(BSShadowLight)==0x200,"shadow light");
static_assert(offsetof(BSCullingProcess, ignorePreprocess)==0x11e,"culling preprocess");
static_assert(offsetof(BSCullingProcess, portalGraphEntry)==0x150,"portal graph");
static_assert(offsetof(BSCullingProcess, recurseToGeometry)==0x198,"geometry recursion");
static_assert(sizeof(BSShadowLight::ShadowMap)==0xf0,"shadow map");
static_assert(offsetof(BSShadowDirectionalLight, fsplits)==0x250,"splits");
static_assert(sizeof(BSShadowDirectionalLight)==0x2e0,"directional light");
extern __declspec(thread) unsigned int etMemContextS;
// The sun-angle cosine is initialized once, on construction of the first light.
static float fCosSunUpdateThreshold = -1.0f;
extern float fSunUpdateThreshold_uValue_str,DEG_TO_RAD_BSShadowDirectionalLight,fShadowBiasScale_uValue_str;
extern NiPoint3 NiPoint3_UNIT_X;
namespace {
inline float clampAngle(float v, const float& low, const float& high) { if (!(v>=low)) v=low; if (v>high) return high; return v; }
class ScopedLightMemory {
public:
    ScopedLightMemory() : previous(etMemContextS) { etMemContextS=27; }
    ~ScopedLightMemory() { etMemContextS=previous; }
private:
    unsigned int previous;
};
}

// src: PC_PDB_2019 0x1428ca1b0
BSShadowDirectionalLight::BSShadowDirectionalLight(unsigned int aiSplitCount) {

    ScopedLightMemory context;
    memset(fsplits,0,sizeof(fsplits));
    if (!(fCosSunUpdateThreshold>=0.0f)) {
        const float degrees=clampAngle(fSunUpdateThreshold_uValue_str,0.0f,90.0f);
        fCosSunUpdateThreshold=cosf(DEG_TO_RAD_BSShadowDirectionalLight*degrees);
    }
    // The partial vtable puts this at slot 4 (GetProjection), not slot 11.
    // Match the direct base call in the original constructor.
    BSShadowLight::SetShadowMapCount(aiSplitCount);
    for(unsigned int i=0;i<shadowMapCount;++i) {
        void* storage=MemoryManager::Instance().Allocate(0x1a0,0,false);
        shadowMapData[i].cullingProcess=storage ? new(storage) BSCullingProcess(0) : 0;
        shadowMapData[i].cullingProcess->ignorePreprocess=true;
        storage=MemoryManager::Instance().Allocate(0x148,0,false);
        shadowMapData[i].cullingProcess->portalGraphEntry=storage ? new(storage) BSPortalGraphEntry : 0;
        shadowMapData[i].isFirstMap=(i==0);
        shadowMapData[i].isLastMap=(i==shadowMapCount-1);
        ShadowMap& map=shadowMapData[i];
        map.depthStencilTarget=BSGraphics_gRenderTargetManager.QShadowMapArrayDepthStencil();
        shadowMapData[i].arraySlice=i;
    }
    fSunUpdate=0.0f;
    kSunVector=-NiPoint3::UNIT_Z;
    kLastSunVector=-NiPoint3::UNIT_Z;
    kLastViewVector=NiPoint3_UNIT_X;
    kLastViewPos=NiPoint3::ZERO;
    void* storage=MemoryManager::Instance().Allocate(0x228,0,false);
    BSGeometryListCullingProcess* cull=storage ? new(storage) BSGeometryListCullingProcess(0) : 0;
    pFullFrustumCullProc=cull;
    cull->recurseToGeometry=false;
    storage=MemoryManager::Instance().Allocate(0x1a0,16,true);
    spFullFrustumCamera=storage ? new(storage) NiCamera : 0;
    shadowDepthBias=fShadowBiasScale_uValue_str*60.0f;
    bClipSpacePlanesReady=false;
    SetShape(DIRECTIONAL,0,0,0,1,1,1);
}

}   // namespace ns_BSShadowDirectionalLight_ctor
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("NIREFOBJECT_SPECIAL_MEMBERS")

// @f4 0x1428ca7d0  bsshader/BSShadowDirectionalLight.cpp:1037
namespace ns_BSShadowDirectionalLight_AccumulateFromLists {
struct NiPlane {
    float normal[3];
    float m_fConstant;
    NiPlane();
};

struct NiFrustumPlanes {
    NiPlane planes[6];
    uint32_t activePlanes;
    uint32_t basePlanes;

    NiFrustumPlanes() : activePlanes(0x3f), basePlanes(0x3f) {}
    void Set(const void* frustum, const void* transform);
};

struct GeometryList_BSTObjectArena_dtor_CullingJob {
    void* head;
    void** tail;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    uint32_t count;

    GeometryList_BSTObjectArena_dtor_CullingJob() : head(0), tail(&head), unk10(0), unk18(0), unk20(0), unk28(0), count(0) {}
    ~GeometryList_BSTObjectArena_dtor_CullingJob();
};

struct PassList_BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_dtor {
    void* head;
    void** tail;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    uint32_t count;
    void* unk38;

    PassList_BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_dtor() : head(0), tail(&head), unk10(0), unk18(0), unk20(0), unk28(0), count(0), unk38(0) {}
    ~PassList_BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_dtor();
};

struct ShadowSceneState;

struct BSShaderAccumulator {
    uint64_t header[12];
    GeometryList_BSTObjectArena_dtor_CullingJob geometry;
    PassList_BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_dtor firstPasses;
    PassList_BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_dtor secondPasses;
    PassList_BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_dtor thirdPasses;
    void* unk158;
    NiCamera* camera;
    bool renderingShadows;
    bool unk169;
    bool unk16a;

    BSShaderAccumulator() : unk158(0), camera(0), renderingShadows(false), unk169(false), unk16a(false) {}
    ~BSShaderAccumulator() { BSCullingGroup_Cleanup(true, true); }

    void BSCullingGroup_StartAdding(NiCamera* camera);
    void BSCullingGroup_SetCamera(NiCamera* camera);
    void BSCullingGroup_SetClipPlanes(const void* planes);
    void BSCullingGroup_Process(bool start);
    void BSCullingGroup_AccumulatePasses(ShadowSceneState* state);
    void BSCullingGroup_Cleanup(bool flush, bool sort);
    void CullingJob_AddGroupToBatch(bool first, bool reuse, ShadowSceneState* state, NiCamera* camera, const void* planes);
};

struct ShadowSceneState {
    uint8_t data00[0x10];
    NiCamera* camera;
};

struct BSGeometryListCullingProcess {
    uint8_t data00[0x18];
    NiCamera* camera;
    uint8_t data20[0x8c];
    uint8_t clipPlanes[0x70];
    bool m_bCameraRelatedUpdates;
    uint8_t data11d[2];
    bool hasClipPlanes;
    uint8_t data120[0x30];
    BSPortalGraphEntry* pPortalGraphEntry;
    uint32_t mode;
    uint8_t data15c[0x2c];
    BSCompoundFrustum* pCompoundFrustum;
};

struct ShadowEntry {
    uint8_t data00[0x40];
    NiCamera* camera;
    ShadowSceneState* state;
    uint8_t data50[0x90];
    BSGeometryListCullingProcess* data;
    uint8_t datae8[8];
};

void BSGeometryListCullingProcess_ClearCollectedGeometry(BSGeometryListCullingProcess* renderer);
bool BSPreCulledObjects_QEnabled();
void BSPreCulledObjects_SetTempDisabled(bool begin, bool flag);
void BSPreCulledObjects_AddToShadowCullingGroup(BSShaderAccumulator* accumulator);
void BSCullingGroup_SetCompoundFrustum(BSShaderAccumulator* accumulator, void* value);
void BSShaderAccumulator_ClearDebugStats(ShadowSceneState* state);
bool CullingJob_QBatchEnabled();
void CullingJob_BeginBatch();
void CullingJob_EndBatch();

static inline uint8_t* NiCameraField(NiCamera* camera, size_t offset)
{
    return reinterpret_cast<uint8_t*>(camera) + offset;
}

struct BSShadowDirectionalLight {
    uint8_t data00[0x173];
    bool bPortalStrict;
    uint8_t data174[0x1c];
    uint32_t uiShadowMapCount;
    ShadowEntry* entries;
    uint8_t data1a0[0x120];
    NiCamera* camera;
    BSGeometryListCullingProcess* renderer;

    void BSShadowDirectionalLight_AccumulateFromLists(BSShaderAccumulator* accumulator);
};

void BSShadowDirectionalLight::BSShadowDirectionalLight_AccumulateFromLists(BSShaderAccumulator* aFullCuller)
{
    BSGeometryListCullingProcess_ClearCollectedGeometry(renderer);
    renderer->mode = bPortalStrict ? 4 : 3;
    renderer->m_bCameraRelatedUpdates = false;
    renderer->pPortalGraphEntry = entries->data->pPortalGraphEntry;
    renderer->pCompoundFrustum = entries->data->pCompoundFrustum;
    renderer->camera = camera;
    if (BSPreCulledObjects_QEnabled()) {
        BSShaderAccumulator kcullgroup;
        kcullgroup.BSCullingGroup_StartAdding(camera);
        BSCullingGroup_SetCompoundFrustum(&kcullgroup, renderer->pCompoundFrustum);
        BSGeometryListCullingProcess* state = renderer;
        if (state->hasClipPlanes)
            kcullgroup.BSCullingGroup_SetClipPlanes(state->clipPlanes);
        BSPreCulledObjects_SetTempDisabled(true, false);
        BSPreCulledObjects_AddToShadowCullingGroup(&kcullgroup);
        for (uint32_t i = 0; i < uiShadowMapCount; ++i) {
            BSShaderAccumulator_ClearDebugStats(entries[i].state);
            NiCamera* entryCamera = entries[i].camera;
            kcullgroup.camera = entryCamera;
            NiFrustumPlanes planes;
            planes.Set(NiCameraField(entryCamera, 0x160), NiCameraField(entryCamera, 0x70));
            kcullgroup.BSCullingGroup_SetClipPlanes(&planes);
            BSGeometryListCullingProcess* data = entries[i].data;
            if (data->hasClipPlanes)
                kcullgroup.BSCullingGroup_SetClipPlanes(data->clipPlanes);
            kcullgroup.BSCullingGroup_Process(false);
            kcullgroup.BSCullingGroup_AccumulatePasses(entries[i].state);
        }
        BSPreCulledObjects_SetTempDisabled(false, false);
    } else {
        aFullCuller->BSCullingGroup_SetCamera(camera);
        BSCullingGroup_SetCompoundFrustum(aFullCuller, renderer->pCompoundFrustum);
        BSGeometryListCullingProcess* state = renderer;
        if (state->hasClipPlanes)
            aFullCuller->BSCullingGroup_SetClipPlanes(state->clipPlanes);
        if (CullingJob_QBatchEnabled()) {
            CullingJob_BeginBatch();
            aFullCuller->CullingJob_AddGroupToBatch(true, false, 0, 0, 0);
            for (uint32_t i = 0; i < uiShadowMapCount; ++i) {
                BSShaderAccumulator_ClearDebugStats(entries[i].state);
                BSGeometryListCullingProcess* data = entries[i].data;
                aFullCuller->CullingJob_AddGroupToBatch(false, true, entries[i].state, entries[i].camera, data->hasClipPlanes ? data->clipPlanes : 0);
            }
            CullingJob_EndBatch();
        } else {
            aFullCuller->BSCullingGroup_Process(true);
            aFullCuller->renderingShadows = true;
            for (uint32_t i = 0; i < uiShadowMapCount; ++i) {
                BSShaderAccumulator_ClearDebugStats(entries[i].state);
                aFullCuller->BSCullingGroup_SetCamera(entries[i].camera);
                entries[i].state->camera = entries[i].camera;
                BSGeometryListCullingProcess* data = entries[i].data;
                if (data->hasClipPlanes)
                    aFullCuller->BSCullingGroup_SetClipPlanes(data->clipPlanes);
                aFullCuller->BSCullingGroup_Process(false);
                aFullCuller->BSCullingGroup_AccumulatePasses(entries[i].state);
            }
            aFullCuller->renderingShadows = false;
        }
    }
}
}   // namespace ns_BSShadowDirectionalLight_AccumulateFromLists

// @f4 0x142c0b8b0
// src: PC_PDB_2019 0x142b4fcc0: fDirShadowDistance. One definition, two functions: its dynamic initializer 0x142b4fcc0 and its atexit
// destructor 0x142c0b8b0.
SettingT<INIPrefSettingCollection> fDirShadowDistance("fDirShadowDistance:Display", 3000.0f);

// @f4 0x142c0b8f0
// src: PC_PDB_2019 0x142b4fd30: fShadowBiasScale. One definition, two functions: its dynamic initializer 0x142b4fd30 and its atexit
// destructor 0x142c0b8f0.
SettingT<INIPrefSettingCollection> fShadowBiasScale("fShadowBiasScale:Display", 1.0f);

// @f4 0x142c0b970
// src: PC_PDB_2019 0x142b4fe10: fSunShadowUpdateTime. One definition, two functions: its dynamic initializer 0x142b4fe10 and its atexit
// destructor 0x142c0b970.
SettingT<INISettingCollection> fSunShadowUpdateTime("fSunShadowUpdateTime:Display", 1.0f);
