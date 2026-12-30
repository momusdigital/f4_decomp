// Functions of bsshader/BSShaderManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <math.h>
#include <string.h>
#include <new>
#include "NiRefObject.h"
#include <utility>
#include "Setting.h"
#include "NiAVObject.h"
#include "types/BSPortalGraph.h"

// @f4 0x1427d4f90  bsshader/BSShaderManager.cpp:383
namespace ns_BSShaderManager_Initialize {
// Renderer start-up: loads the shader package, builds the shader sets, fills the
// shader callback tables and makes the eye cube map and the gore test texture set.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern __declspec(thread) int etMemContextS;
void MemoryManager_UpdateInitState(MemoryManager*, int*);

static inline void* HeapAllocate(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
}

struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
    uint32_t DecRefCount()
    {
        uint32_t count = _InterlockedDecrement((long*)&m_uiRefCount);
        if (count == 0) DeleteThis();
        return count;
    }
};

static inline void Assign(NiRefObject*& slot, NiRefObject* const& value)
{
    NiRefObject* previous = slot;
    if (previous != value) {
        if (value) _InterlockedIncrement((long*)&value->m_uiRefCount);
        slot = value;
        if (previous) previous->DecRefCount();
    }
}

struct ShaderStream {
    void* file;
    void* buffer;
    bool open;
    const char* name;
};

extern bool BSShaderManager_bInitialized;
extern unsigned BSShaderManager_uiGlobalShaderVersion;
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
void BSIStream_ctor_char(ShaderStream*, const char*, void*, bool);
void BSIStream_dtor(ShaderStream*);
void BSShader_Load(NiRefObject*, ShaderStream*);
NiRefObject* BSBloodSplatterShader_ctor(void*);
NiRefObject* BSDistantTreeShader_ctor(void*);
NiRefObject* BSParticleShader_ctor(void*);
NiRefObject* BSSkyShader_ctor(void*);
NiRefObject* BSEffectShader_ctor(void*);
NiRefObject* BSLightingShader_ctor(void*);
NiRefObject* BSUtilityShader_ctor(void*);
NiRefObject* BSWaterShader_ctor(void*);
NiRefObject* BSDFPrePassShader_ctor(void*);
NiRefObject* BSDFLightShader_ctor(void*);
NiRefObject* BSDFCompositeShader_ctor(void*);
NiRefObject* BSFaceCustomizationShader_ctor(void*);
extern NiRefObject* BSShaderManager_pspShader_9_m_pObject;
extern NiRefObject* BSShaderManager_pspShader_2_m_pObject;
extern NiRefObject* BSShaderManager_pspShader_3_m_pObject;
extern NiRefObject* BSShaderManager_pspShader_7_m_pObject;
extern NiRefObject* BSShaderManager_pspShader;
extern NiRefObject* BSShaderManager_pspShader_8_m_pObject;
extern NiRefObject* BSShaderManager_pspShader_1_m_pObject;
extern NiRefObject* BSShaderManager_pspShader_10_m_pObject;
extern NiRefObject* BSShaderManager_pspShader_4_m_pObject;
extern NiRefObject* BSShaderManager_pspShader_5_m_pObject;
extern NiRefObject* BSShaderManager_pspShader_6_m_pObject;
extern NiRefObject* BSShaderManager_pspShader_11_m_pObject;
void BSDFTiledLighting_InitSDM(ShaderStream*);
void BSDFDecals_Compute_InitSDM(ShaderStream*);
void BSMeshCombinerComputeShader_InitSDM(ShaderStream*);
void BSDismemberCompute_InitSDM(ShaderStream*);
void BSSkinnedDecalCompute_InitSDM(ShaderStream*);

struct EffectState { void* vtable; bool enabled; };
struct EffectList { uint8_t header[0x88]; EffectState* fxaa; };
struct ShaderManager { void* vtable; void* device; void* renderer; EffectList* effects; };
ShaderManager* ImageSpaceManager_ctor(void*);
extern ShaderManager* ImageSpaceManager_pInstance;
extern ShaderStream* BSImagespaceShader_pLoadStream;

struct Renderer;
extern Renderer BSGraphics_gRenderer;
extern Renderer BSGraphics_gState;
void BSGraphics_Renderer_LoadZPrePassShader(Renderer*, ShaderStream*);
void BSGraphics_State_CreateDefaultTextures(Renderer*);
extern const char* sAntiAliasing_uValue_str;
extern int BSGraphics_gState_TaaState;
extern int iShadowMapResolution_uValue_str;
extern int BSShadowLight_uiPrimaryResolution;
extern bool bScreenSpaceReflections_uValue_str;
extern bool bScreenSpaceSubsurfaceScattering_uValue_str;
extern bool BSShaderManager_St_ScreenSpaceReflectionsEnabled;
extern bool BSShaderManager_St_ScreenSpaceSubsurfaceScatteringEnabled;
void BSShaderManager_RegisterStreamables();
void BSBatchRenderer_InitSDM();
void UpdateMeshLODFadeSettings();
void BSLightingShaderProperty_InitINISettings();
void BSLightingShaderMaterialLandscape_InitINISettings();
void BSLight_InitSDM();

typedef void (*ShaderCallback)();
extern ShaderCallback BSShaderAccumulator_pRegisterObjectFunc[40];
extern ShaderCallback BSShaderAccumulator_pFinishAccumulatingFunc[40];
extern "C" void BSShaderAccumulator_RegisterObject_Frozen();
void BSShaderAccumulator_RegisterObject_ScreenSplatter();
void BSShaderAccumulator_RegisterObject_LocalMap();
void BSShaderAccumulator_RegisterObject_ShadowMapOrMask();
void BSShaderAccumulator_RegisterObject_LODOnly();
void BSShaderAccumulator_RegisterObject_VatsMask();
void BSShaderAccumulator_RegisterObject_Standard();
void BSShaderAccumulator_RegisterObject_VatsQuery();
void BSShaderAccumulator_FinishAccumulating_Standard();
void BSShaderAccumulator_RegisterObject_OcclusionMap();
void BSShaderAccumulator_FinishAccumulating_VatsMask();
extern "C" void BSShaderAccumulator_FinishAccumulating_ScreenSplatter();
void BSShaderAccumulator_FinishAccumulating_ShadowMapOrMask();
void BSShaderAccumulator_FinishAccumulating_LODOnly();
void BSShaderAccumulator_FinishAccumulating_VatsMaskDebug();
void BSShaderAccumulator_FinishAccumulating_VatsQuery();
void BSShaderAccumulator_FinishAccumulating_OcclusionMap();

extern float fShadowDistance_uValue_str;
extern float BSShadowLight_fFadeDistance;
extern float BSShadowLight_fFadeDistanceSquared;
extern float fDirShadowDistance_uValue_str;
extern float BSShadowLight_fDirShadowDistance;
extern float BSShadowLight_fDepthBiasScale;
extern float BSShadowLight_fSecondSplitBiasScale;
extern float fBlendSplitDirShadow_uValue_str;
extern float BSShadowLight_fSunShadowBlend;
extern float BSTreeNode_fLeafAnimDampenDistStart_uValue_str;
extern float BSTreeNode_fLeafAnimDampenDistEnd_uValue_str;
extern float BSShaderManager_St_fLeafAnimDampenDistStartSPU;
extern float BSShaderManager_St_fLeafAnimDampenDistEndSPU;
int NiTexture_QLoadLevel();
void BSTextureDB_Demand(const char*, NiRefObject**, bool, bool, int, bool, bool, bool);
extern NiRefObject* BSGraphics_gState_pDefaultReflectionCubeMap_m_pObject;

// One texture file name of a texture set.
struct BSFixedString {
    BSFixedString();
    const char* pData;
};

// The texture set base (NiObject + texture lookups).
class BSTextureSet_NiObject_ctor {
public:
    BSTextureSet_NiObject_ctor();
    virtual ~BSTextureSet_NiObject_ctor();
    virtual void DeleteThis();
    virtual void* GetRTTI();
    virtual void* IsNode();
    virtual void* IsSwitchNode();
    virtual void* IsFadeNode();
    virtual void* IsMultiBoundNode();
    virtual void* IsGeometry();
    virtual void* IsTriStrips();
    virtual void* IsTriShape();
    virtual void* IsDynamicTriShape();
    virtual void* IsSegmentedTriShape();
    virtual void* IsSubIndexTriShape();
    virtual void* IsNiGeometry();
    virtual void* IsNiTriBasedGeometry();
    virtual void* IsNiTriShape();
    virtual void* IsParticlesGeom();
    virtual void* IsParticleSystem();
    virtual void* IsLinesGeom();
    virtual void* IsLight();
    virtual void* IsBhkNiCollisionObject();
    virtual void* IsBhkBlendCollisionObject();
    virtual void* IsBhkRigidBody();
    virtual void* IsBhkLimitedHingeConstraint();
    virtual void* IsBhkNPCollisionObject();
    virtual void* IsAccumulator();
    virtual void* CreateClone(void* cloning);
    virtual void LoadBinary(void* stream);
    virtual void LinkObject(void* stream);
    virtual bool RegisterStreamables(void* stream);
    virtual void SaveBinary(void* stream);
    virtual bool IsEqual(void* object);
    virtual void ProcessClone(void* cloning);
    virtual void PostLinkObject(void* stream);
    virtual bool StreamCanSkip();
    virtual void* GetStreamableRTTI();
    virtual uint32_t GetBlockAllocationSize();
    virtual void* GetGroup();
    virtual void SetGroup(void* group);
    virtual void* IsNiControllerManager();
    virtual void AddViewerStrings(void* strings);
    virtual const void* GetTextureFilenameFS(int type);
    virtual const char* GetTextureFilename(int type);
    virtual void GetTexture(int type, void* texture, bool srgb);
    virtual void SetTextureFilename(int type, const char* name);
    long refCount;
};

// src: RTTI (vtable ??_7BSShaderTextureSet@@6B@)
class BSShaderTextureSet : public BSTextureSet_NiObject_ctor {
public:
    BSShaderTextureSet() {}
    BSFixedString textures[10];
};

extern BSTArrayHeapAllocator BSShaderManager_DismembermentTextureArray;
extern BSTArrayBase BSShaderManager_DismembermentTextureArray_iSize;

struct AllocationContext {
    int previous;
    void Enter(int context) { previous = etMemContextS; etMemContextS = context; }
    void Leave() { etMemContextS = previous; }
};

class BSShaderManager {
public:
    static void Initialize();
};

// src: PC_PDB_2019 0x1427d4f90
void BSShaderManager::Initialize()
{
    AllocationContext scope;
    scope.Enter(26);
    if (!BSShaderManager_bInitialized) {
        char pcfilename[260];
        FormatTextBuffer(pcfilename, sizeof(pcfilename), "SHADERSFX/Shaders%03u.fxp", BSShaderManager_uiGlobalShaderVersion);
        ShaderStream inStream;
        BSIStream_ctor_char(&inStream, pcfilename, 0, true);
        void* storage;
        storage = HeapAllocate(0x120);
        Assign(BSShaderManager_pspShader_9_m_pObject, storage ? BSBloodSplatterShader_ctor(storage) : 0);
        storage = HeapAllocate(0x120);
        Assign(BSShaderManager_pspShader_2_m_pObject, storage ? BSDistantTreeShader_ctor(storage) : 0);
        storage = HeapAllocate(0x120);
        Assign(BSShaderManager_pspShader_3_m_pObject, storage ? BSParticleShader_ctor(storage) : 0);
        storage = HeapAllocate(0x120);
        Assign(BSShaderManager_pspShader_7_m_pObject, storage ? BSSkyShader_ctor(storage) : 0);
        storage = HeapAllocate(0x120);
        Assign(BSShaderManager_pspShader, storage ? BSEffectShader_ctor(storage) : 0);
        storage = HeapAllocate(0x158);
        Assign(BSShaderManager_pspShader_8_m_pObject, storage ? BSLightingShader_ctor(storage) : 0);
        storage = HeapAllocate(0x120);
        Assign(BSShaderManager_pspShader_1_m_pObject, storage ? BSUtilityShader_ctor(storage) : 0);
        storage = HeapAllocate(0x120);
        Assign(BSShaderManager_pspShader_10_m_pObject, storage ? BSWaterShader_ctor(storage) : 0);
        storage = HeapAllocate(0x120);
        Assign(BSShaderManager_pspShader_4_m_pObject, storage ? BSDFPrePassShader_ctor(storage) : 0);
        storage = HeapAllocate(0x140);
        Assign(BSShaderManager_pspShader_5_m_pObject, storage ? BSDFLightShader_ctor(storage) : 0);
        storage = HeapAllocate(0x128);
        Assign(BSShaderManager_pspShader_6_m_pObject, storage ? BSDFCompositeShader_ctor(storage) : 0);
        storage = HeapAllocate(0x128);
        Assign(BSShaderManager_pspShader_11_m_pObject, storage ? BSFaceCustomizationShader_ctor(storage) : 0);
        BSShader_Load(BSShaderManager_pspShader_9_m_pObject, &inStream);
        BSShader_Load(BSShaderManager_pspShader_2_m_pObject, &inStream);
        BSShader_Load(BSShaderManager_pspShader_3_m_pObject, &inStream);
        BSShader_Load(BSShaderManager_pspShader_7_m_pObject, &inStream);
        BSShader_Load(BSShaderManager_pspShader, &inStream);
        BSShader_Load(BSShaderManager_pspShader_8_m_pObject, &inStream);
        BSShader_Load(BSShaderManager_pspShader_1_m_pObject, &inStream);
        BSShader_Load(BSShaderManager_pspShader_10_m_pObject, &inStream);
        BSShader_Load(BSShaderManager_pspShader_4_m_pObject, &inStream);
        BSShader_Load(BSShaderManager_pspShader_5_m_pObject, &inStream);
        BSShader_Load(BSShaderManager_pspShader_6_m_pObject, &inStream);
        BSShader_Load(BSShaderManager_pspShader_11_m_pObject, &inStream);
        BSDFTiledLighting_InitSDM(&inStream);
        BSDFDecals_Compute_InitSDM(&inStream);
        BSMeshCombinerComputeShader_InitSDM(&inStream);
        AllocationContext shaderContext;
        shaderContext.Enter(31);
        BSImagespaceShader_pLoadStream = &inStream;
        storage = HeapAllocate(0x1b8);
        ImageSpaceManager_pInstance = storage ? ImageSpaceManager_ctor(storage) : 0;
        shaderContext.Leave();
        BSGraphics_Renderer_LoadZPrePassShader(&BSGraphics_gRenderer, &inStream);
        BSDismemberCompute_InitSDM(&inStream);
        BSSkinnedDecalCompute_InitSDM(&inStream);
        BSShaderManager_RegisterStreamables();
        ImageSpaceManager_pInstance->effects->fxaa->enabled = _stricmp(sAntiAliasing_uValue_str, "fxaa") == 0;
        BSGraphics_gState_TaaState = _stricmp(sAntiAliasing_uValue_str, "taa") == 0;
        BSShaderManager_bInitialized = true;
        BSShadowLight_uiPrimaryResolution = iShadowMapResolution_uValue_str;
        BSShaderManager_St_ScreenSpaceReflectionsEnabled = bScreenSpaceReflections_uValue_str;
        BSShaderManager_St_ScreenSpaceSubsurfaceScatteringEnabled = bScreenSpaceSubsurfaceScattering_uValue_str;
        BSIStream_dtor(&inStream);
    }
    for (unsigned index = 0; index < 39; ++index) BSShaderAccumulator_pFinishAccumulatingFunc[index] = 0;
    for (unsigned index = 0; index < 39; ++index) BSShaderAccumulator_pRegisterObjectFunc[index] = BSShaderAccumulator_RegisterObject_Standard;
    BSShaderAccumulator_pRegisterObjectFunc[19] = BSShaderAccumulator_RegisterObject_Frozen;
    BSShaderAccumulator_pRegisterObjectFunc[20] = BSShaderAccumulator_RegisterObject_ScreenSplatter;
    BSShaderAccumulator_pRegisterObjectFunc[18] = BSShaderAccumulator_RegisterObject_LocalMap;
    BSShaderAccumulator_pRegisterObjectFunc[13] = BSShaderAccumulator_RegisterObject_ShadowMapOrMask;
    BSShaderAccumulator_pRegisterObjectFunc[15] = BSShaderAccumulator_RegisterObject_ShadowMapOrMask;
    BSShaderAccumulator_pRegisterObjectFunc[16] = BSShaderAccumulator_RegisterObject_ShadowMapOrMask;
    BSShaderAccumulator_pRegisterObjectFunc[17] = BSShaderAccumulator_RegisterObject_ShadowMapOrMask;
    BSShaderAccumulator_pRegisterObjectFunc[37] = BSShaderAccumulator_RegisterObject_LocalMap;
    BSShaderAccumulator_pRegisterObjectFunc[21] = BSShaderAccumulator_RegisterObject_LODOnly;
    BSShaderAccumulator_pRegisterObjectFunc[22] = BSShaderAccumulator_RegisterObject_LODOnly;
    BSShaderAccumulator_pRegisterObjectFunc[33] = BSShaderAccumulator_RegisterObject_VatsMask;
    BSShaderAccumulator_pRegisterObjectFunc[34] = BSShaderAccumulator_RegisterObject_VatsMask;
    BSShaderAccumulator_pRegisterObjectFunc[35] = BSShaderAccumulator_RegisterObject_VatsMask;
    BSShaderAccumulator_pRegisterObjectFunc[0] = BSShaderAccumulator_RegisterObject_Standard;
    BSShaderAccumulator_pRegisterObjectFunc[36] = BSShaderAccumulator_RegisterObject_VatsQuery;
    BSShaderAccumulator_pFinishAccumulatingFunc[0] = BSShaderAccumulator_FinishAccumulating_Standard;
    BSShaderAccumulator_pRegisterObjectFunc[14] = BSShaderAccumulator_RegisterObject_OcclusionMap;
    BSShaderAccumulator_pFinishAccumulatingFunc[33] = BSShaderAccumulator_FinishAccumulating_VatsMask;
    BSShaderAccumulator_pFinishAccumulatingFunc[20] = BSShaderAccumulator_FinishAccumulating_ScreenSplatter;
    BSShaderAccumulator_pFinishAccumulatingFunc[35] = BSShaderAccumulator_FinishAccumulating_VatsMask;
    BSShaderAccumulator_pFinishAccumulatingFunc[13] = BSShaderAccumulator_FinishAccumulating_ShadowMapOrMask;
    BSShaderAccumulator_pFinishAccumulatingFunc[15] = BSShaderAccumulator_FinishAccumulating_ShadowMapOrMask;
    BSShaderAccumulator_pFinishAccumulatingFunc[16] = BSShaderAccumulator_FinishAccumulating_ShadowMapOrMask;
    BSShaderAccumulator_pFinishAccumulatingFunc[17] = BSShaderAccumulator_FinishAccumulating_ShadowMapOrMask;
    BSShaderAccumulator_pRegisterObjectFunc[39] = BSShaderAccumulator_RegisterObject_Standard;
    BSShaderAccumulator_pFinishAccumulatingFunc[21] = BSShaderAccumulator_FinishAccumulating_LODOnly;
    BSShaderAccumulator_pFinishAccumulatingFunc[22] = BSShaderAccumulator_FinishAccumulating_LODOnly;
    BSShaderAccumulator_pFinishAccumulatingFunc[34] = BSShaderAccumulator_FinishAccumulating_VatsMaskDebug;
    BSShaderAccumulator_pFinishAccumulatingFunc[39] = BSShaderAccumulator_FinishAccumulating_Standard;
    BSShaderAccumulator_pFinishAccumulatingFunc[36] = BSShaderAccumulator_FinishAccumulating_VatsQuery;
    BSShaderAccumulator_pFinishAccumulatingFunc[14] = BSShaderAccumulator_FinishAccumulating_OcclusionMap;
    BSBatchRenderer_InitSDM();
    UpdateMeshLODFadeSettings();
    BSLightingShaderProperty_InitINISettings();
    BSLightingShaderMaterialLandscape_InitINISettings();
    BSLight_InitSDM();
    BSShadowLight_fFadeDistance = fShadowDistance_uValue_str;
    BSShadowLight_fFadeDistanceSquared = powf(fShadowDistance_uValue_str, 2.0f);
    BSShadowLight_fDirShadowDistance = fDirShadowDistance_uValue_str > 1000.0f ? fDirShadowDistance_uValue_str : 1000.0f;
    BSShadowLight_fDepthBiasScale = 1.0f;
    BSShadowLight_fSecondSplitBiasScale = 1.0f;
    BSShadowLight_fSunShadowBlend = !(fBlendSplitDirShadow_uValue_str >= 0.0f) ? 0.0f : fBlendSplitDirShadow_uValue_str;
    BSShaderManager_St_fLeafAnimDampenDistStartSPU = BSTreeNode_fLeafAnimDampenDistStart_uValue_str;
    BSShaderManager_St_fLeafAnimDampenDistEndSPU = BSTreeNode_fLeafAnimDampenDistEnd_uValue_str;
    BSGraphics_State_CreateDefaultTextures(&BSGraphics_gState);
    NiRefObject* eye = 0;
    BSTextureDB_Demand("Textures\\Shared\\Cubemaps\\EyeCubeMap.dds", &eye, true, true, NiTexture_QLoadLevel(), false, true, false);
    if (!eye && BSGraphics_gState_pDefaultReflectionCubeMap_m_pObject) {
        NiRefObject* fallback = BSGraphics_gState_pDefaultReflectionCubeMap_m_pObject;
        _InterlockedIncrement((long*)&fallback->m_uiRefCount);
        eye = fallback;
    }
    Assign(BSGraphics_gState_pDefaultReflectionCubeMap_m_pObject, eye);
    NiRefObject* retained = eye;
    BSShaderTextureSet* textures;
    void* block = HeapAllocate(sizeof(BSShaderTextureSet));
    if (block) {
        textures = new (block) BSShaderTextureSet;
    } else {
        textures = 0;
    }
    char pfullfilename[260];
    strcpy_s(pfullfilename, sizeof(pfullfilename), "Data\\Textures\\Effects\\TestMeatcapGore01_d.dds");
    textures->SetTextureFilename(0, pfullfilename);
    strcpy_s(pfullfilename, sizeof(pfullfilename), "Data\\Textures\\Effects\\TestMeatcapGore01_n.dds");
    textures->SetTextureFilename(1, pfullfilename);
    strcpy_s(pfullfilename, sizeof(pfullfilename), "Data\\Textures\\Effects\\TestMeatcapGore01_h.dds");
    textures->SetTextureFilename(3, pfullfilename);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&BSShaderManager_DismembermentTextureArray);
    uint32_t index = BSShaderManager_DismembermentTextureArray_iSize.AddUninitialized(allocator, BSShaderManager_DismembermentTextureArray.capacity, sizeof(BSShaderTextureSet*));
    if (index != (uint32_t)-1) {
        BSShaderTextureSet** slot = static_cast<BSShaderTextureSet**>(BSShaderManager_DismembermentTextureArray.data) + index;
        if (slot) *slot = textures;
    }
    if (retained && !_InterlockedDecrement((long*)&retained->m_uiRefCount)) eye->DeleteThis();
    scope.Leave();
}
}   // namespace ns_BSShaderManager_Initialize

// @f4 0x1427d61f0  bsshader/BSShaderManager.cpp:958
namespace ns_BSShaderManager_GetTexture {
class NiTexture : public NiRefObject
{
public:
    static unsigned int QLoadLevel();
};

template<class T> class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(const NiPointer& other)
    {
        if (m_pObject != other.m_pObject)
        {
            T* old = m_pObject;
            T* next = other.m_pObject;
            if (next)
                next->IncRefCount();
            m_pObject = next;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;
};

namespace BSResource { enum ErrorCode : int; }
namespace BSTextureDB
{
    BSResource::ErrorCode Demand(const char*, NiPointer<NiTexture>&, bool, bool, unsigned int, bool, bool, bool);
    bool GetTexture(const char*, NiPointer<NiTexture>&);
}

extern NiPointer<NiTexture> BSGraphics_gState_pDefaultReflectionCubeMap_m_pObject, BSGraphics_gState_pDefaultTextureNormalMap_m_pObject, BSGraphics_gState_pDefaultTextureDiffuseMap_m_pObject;

class BSShaderManager
{
public:
    static void GetTexture(const char*, bool, NiPointer<NiTexture>&, bool, bool, bool);
};

// src: PC_PDB_2019 0x1427d61f0
void BSShaderManager::GetTexture(const char* apFilename, bool abCheckHardDrive, NiPointer<NiTexture>& aspTexture,
                                 bool abCubeMap, bool abSRGB, bool abAllowDegrade)
{
    NiPointer<NiTexture> sptex;
    if (apFilename && *apFilename)
    {
        if (*apFilename == '\b')
        {
            if (strncmp(apFilename, "\bERR", 4) == 0)
                sptex = abSRGB ? BSGraphics_gState_pDefaultTextureDiffuseMap_m_pObject : BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;
            else if (strncmp(apFilename, "\bNOR", 4) == 0)
                sptex = abSRGB ? BSGraphics_gState_pDefaultTextureDiffuseMap_m_pObject : BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;
        }
        else if (abCheckHardDrive)
            BSTextureDB::Demand(apFilename, sptex, abCheckHardDrive, abCubeMap,
                                NiTexture::QLoadLevel(), false, abSRGB, abAllowDegrade);
        else
            BSTextureDB::GetTexture(apFilename, sptex);
    }
    if (!sptex.m_pObject)
    {
        if (abCubeMap)
            sptex = BSGraphics_gState_pDefaultReflectionCubeMap_m_pObject;
        else
            sptex = abSRGB ? BSGraphics_gState_pDefaultTextureDiffuseMap_m_pObject : BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;
    }

    std::swap(aspTexture.m_pObject, sptex.m_pObject);
}
}   // namespace ns_BSShaderManager_GetTexture

// @f4 0x1427d7170  bsshader/BSShaderManager.cpp:1318
namespace ns_BSShaderManager_StartMapForInstancing {

class BSInstanceGroup : public NiAVObject {
public:
    void RemoveAll();
};


struct InstanceMapContext {
    char unknown[0x238];
    BSPortalGraph* portalGraph;
};

template<class T> class NiPointer {
public:
    NiPointer(const NiPointer& other) : ptr(other.ptr) { if (ptr) ptr->IncRefCount(); }
    ~NiPointer() { if (ptr) ptr->DecRefCount(); }
    T* get() const { return ptr; }
private:
    T* ptr;
};

typedef NiPointer<BSInstanceGroup> InstanceGroupPtr;
struct InstanceGroups : BSTArrayHeapAllocator, BSTArrayBase {
    InstanceGroupPtr* items() { return static_cast<InstanceGroupPtr*>(data); }
    void clear() {
        InstanceGroupPtr* item = items();
        if (item) {
            if (size) {
                size_t left = size;
                do {
                    item->~InstanceGroupPtr();
                    ++item;
                } while (--left);
            }
            Deallocate();
            size = 0;
        }
    }
};

extern InstanceGroups BSShaderManager_InstanceGroups;
extern InstanceMapContext* BSShaderManager_St;
extern bool binstancing;

class BSShaderManager {
public:
    static bool StartMapForInstancing();
};

// src: PC_PDB_2019 0x1427d7170
bool BSShaderManager::StartMapForInstancing()
{
    if (binstancing) {
        for (unsigned int i = 0; i < BSShaderManager_InstanceGroups.size; ++i) {
            InstanceGroupPtr group = BSShaderManager_InstanceGroups.items()[i];
            if (group.get()) {
                group.get()->RemoveAll();
                BSShaderManager_St->portalGraph->DetachAlwaysRenderChild(group.get());
            }
        }
        BSShaderManager_InstanceGroups.clear();
        binstancing = false;
        return false;
    }
    binstancing = true;
    return true;
}
}   // namespace ns_BSShaderManager_StartMapForInstancing

// @f4 0x142b4af50  bsshader/BSShaderManager.cpp:122
namespace ns_init_bDo30VFog {
// src: PC_PDB_2019 0x142b4af50: bDo30VFog. One definition, two functions: its dynamic initializer 0x142b4af50 and its atexit
// destructor 0x142c08be0.
SettingT<INISettingCollection> bDo30VFog("bDo30VFog:Display", true);
}   // namespace ns_init_bDo30VFog

// @f4 0x142b4afb0  bsshader/BSShaderManager.cpp:125
namespace ns_init_bDoTestHDR {
// src: PC_PDB_2019 0x142b4afb0: bDoTestHDR. One definition, two functions: its dynamic initializer 0x142b4afb0 and its atexit
// destructor 0x142c08c20.
SettingT<INISettingCollection> bDoTestHDR("bDoTestHDR:Display", false);
}   // namespace ns_init_bDoTestHDR

// @f4 0x142b4b010  bsshader/BSShaderManager.cpp:123
namespace ns_init_bImageSpace {
// src: PC_PDB_2019 0x142b4b010: bImageSpace. One definition, two functions: its dynamic initializer 0x142b4b010 and its atexit
// destructor 0x142c08c60.
SettingT<INISettingCollection> bImageSpace("bImageSpaceEffects:Display", true);
}   // namespace ns_init_bImageSpace

// @f4 0x142b4b220  bsshader/BSShaderManager.cpp:128
// src: PC_PDB_2019 0x142b4b220: sAntiAliasing. One definition, two functions: its dynamic initializer 0x142b4b220 and its atexit
// destructor 0x142c08da0.
SettingT<INIPrefSettingCollection> sAntiAliasing("sAntiAliasing:Display", "TAA");

// @f4 0x142c08be0
namespace ns_atexit_bDo30VFog {
// src: PC_PDB_2019 0x142b4af50: bDo30VFog. One definition, two functions: its dynamic initializer 0x142b4af50 and its atexit
// destructor 0x142c08be0.
SettingT<INISettingCollection> bDo30VFog("bDo30VFog:Display", true);
}   // namespace ns_atexit_bDo30VFog

// @f4 0x142c08c20
namespace ns_atexit_bDoTestHDR {
// src: PC_PDB_2019 0x142b4afb0: bDoTestHDR. One definition, two functions: its dynamic initializer 0x142b4afb0 and its atexit
// destructor 0x142c08c20.
SettingT<INISettingCollection> bDoTestHDR("bDoTestHDR:Display", false);
}   // namespace ns_atexit_bDoTestHDR

// @f4 0x142c08c60
namespace ns_atexit_bImageSpace {
// src: PC_PDB_2019 0x142b4b010: bImageSpace. One definition, two functions: its dynamic initializer 0x142b4b010 and its atexit
// destructor 0x142c08c60.
SettingT<INISettingCollection> bImageSpace("bImageSpaceEffects:Display", true);
}   // namespace ns_atexit_bImageSpace

// @f4 0x142c08ca0
// src: PC_PDB_2019 0x142b4b070: fMipBias. One definition, two functions: its dynamic initializer 0x142b4b070 and its atexit
// destructor 0x142c08ca0.
SettingT<INISettingCollection> fMipBias("fMipBias:Display", 0.0f);

// @f4 0x142c08ce0
// src: PC_PDB_2019 0x142b4b0e0: fTessFactorMaxDistanceScale. One definition, two functions: its dynamic initializer 0x142b4b0e0 and its atexit
// destructor 0x142c08ce0.
SettingT<INIPrefSettingCollection> fTessFactorMaxDistanceScale("fTessFactorMaxDistanceScale:Display", 500.0f);

// @f4 0x142c08d20
// src: PC_PDB_2019 0x142b4b150: fTessFactorMinDistanceScale. One definition, two functions: its dynamic initializer 0x142b4b150 and its atexit
// destructor 0x142c08d20.
SettingT<INIPrefSettingCollection> fTessFactorMinDistanceScale("fTessFactorMaxDistanceScale:Display", 100.0f);

// @f4 0x142c08da0
namespace ns_atexit_sAntiAliasing {
// src: PC_PDB_2019 0x142b4b220: sAntiAliasing. One definition, two functions: its dynamic initializer 0x142b4b220 and its atexit
// destructor 0x142c08da0.
SettingT<INIPrefSettingCollection> sAntiAliasing("sAntiAliasing:Display", "TAA");
}   // namespace ns_atexit_sAntiAliasing
