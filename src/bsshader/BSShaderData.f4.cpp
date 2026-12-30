// Functions of bsshader/BSShaderData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <new>
#include "shared/NiColor.h"
#include "types/BSShaderMaterial.h"
#include "types/BSShaderProperty.h"
#include "types/BSEffectShaderProperty.h"

// @f4 0x1427bdcc0  bsshader/BSShaderData.cpp:732
namespace ns_BSShaderData_AddAlphaProperty {
// The engine's thread-local memory context.
extern __declspec(thread) uint32_t etMemContextS;

// Selects a memory context for the current thread and restores the previous one on scope exit.  src: reasoned name
struct AllocatorContext {
    AllocatorContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~AllocatorContext() { etMemContextS = saved; }

    uint32_t saved;
};

// The engine heap.  src: PC_PDB_2019 0x141b0efd0 (class of Allocate)
class MemoryManager {
public:
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// src: RTTI
class NiObjectNET {
public:
    virtual ~NiObjectNET();

    uint64_t unk08;
    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;

protected:
    // src: PC_PDB_2019 0x141b97f10
    NiObjectNET();
};

// src: RTTI
class NiProperty : public NiObjectNET {
public:
    virtual ~NiProperty();
};

// Bit flags of a Gamebryo object.  src: PC_PDB_2019 0x141bab400 (NiBinaryStreamSave<NiTFlags<unsigned short, NiProperty>>)
template <class T, class Owner>
class NiTFlags {
public:
    NiTFlags() : flags(0) {}

    void SetBit(bool value, T mask)
    {
        if (value) {
            flags |= mask;
        } else {
            flags &= ~mask;
        }
    }

    void SetField(T value, T mask, T position) { flags = (flags & ~mask) | (value << position); }

    T flags;
};

// src: RTTI
class NiAlphaProperty : public NiProperty {
public:
    enum AlphaFunction {
        ALPHA_ONE,
        ALPHA_ZERO,
        ALPHA_SRCCOLOR,
        ALPHA_INVSRCCOLOR,
        ALPHA_DESTCOLOR,
        ALPHA_INVDESTCOLOR,
        ALPHA_SRCALPHA,
        ALPHA_INVSRCALPHA,
        ALPHA_DESTALPHA,
        ALPHA_INVDESTALPHA,
        ALPHA_SRCALPHASAT
    };

    enum TestFunction {
        TEST_ALWAYS,
        TEST_LESS,
        TEST_EQUAL,
        TEST_LESSEQUAL,
        TEST_GREATER,
        TEST_NOTEQUAL,
        TEST_GREATEREQUAL,
        TEST_NEVER
    };

    // src: PC_PDB_2019 0x1401d11c0
    NiAlphaProperty()
    {
        flags.flags = 0xEC;
        alphaTestRef = 0;
    }
    virtual ~NiAlphaProperty();

    // src: PC_PDB_2019 0x1401d1d20
    void SetAlphaBlending(bool blending) { flags.SetBit(blending, 0x1); }

    // src: PC_PDB_2019 0x1401d1ec0
    void SetSrcBlendMode(AlphaFunction mode) { flags.SetField(mode, 0x1E, 1); }

    // src: reasoned name (pairs with SetSrcBlendMode)
    void SetDestBlendMode(AlphaFunction mode) { flags.SetField(mode, 0x1E0, 5); }

    // src: reasoned name
    void SetAlphaTesting(bool testing) { flags.SetBit(testing, 0x200); }

    // src: reasoned name
    void SetTestMode(TestFunction mode) { flags.SetField(mode, 0x1C00, 10); }

    // src: reasoned name
    void SetTestRef(uint8_t ref) { alphaTestRef = ref; }

    // src: reasoned name
    void SetNoSorter(bool noSorter) { flags.SetBit(noSorter, 0x8000); }

    NiTFlags<uint16_t, NiProperty> flags;
    uint8_t alphaTestRef;
};

// src: RTTI
class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty(NiAlphaProperty* property);
};

// The object at +0x140 of BSShaderData that also receives the alpha property.  src: reasoned name
class BSNiAlphaPropertyTestRefController {
public:
    virtual ~BSNiAlphaPropertyTestRefController();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void Start();
    virtual void Stop();
    virtual void Update();
    virtual void SetAlphaProperty(NiAlphaProperty* property);
};

// src: PC_PDB_2019 0x1427bdcc0 (class of AddAlphaProperty)
class BSShaderData {
public:
    // src: PC_PDB_2019 0x1427bdcc0
    void AddAlphaProperty(NiAVObject* object);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t rootMaterialPath_pData;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t materialPath_pData;
    bool alphaBlending;
    NiAlphaProperty::AlphaFunction srcBlendMode;
    NiAlphaProperty::AlphaFunction destBlendMode;
    bool alphaTesting;
    NiAlphaProperty::TestFunction testMode;
    uint8_t alphaTestRef;
    bool noSorter;
    uint16_t unk8E;
    uint32_t unk90;
    uint32_t unk94;
    uint32_t unk98;
    bool bUniqueAlphaProperty;
    uint8_t bEffectLightingEnabled;
    uint16_t unk9E;
    uint32_t unkA0;
    uint32_t unkA4;
    uint64_t unkA8;
    uint64_t unkB0;
    uint8_t bAnisoLighting;
    uint8_t bZBufferWrite;
    uint8_t bZBufferTest;
    bool bRefraction;
    uint32_t fRefractionPower;
    uint64_t unkC0;
    uint64_t pLightingFloatControllerA_pBuffer;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t pLightingUShortControllerA_pBuffer;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t pLightingColorControllerA_pBuffer;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t pEffectFloatControllerA_pBuffer;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t pEffectColorControllerA_pBuffer;
    uint64_t unk130;
    uint64_t unk138;
    BSNiAlphaPropertyTestRefController* pAlphaRefTestController;
};

// src: PC_PDB_2019 0x1427bdcc0
void BSShaderData::AddAlphaProperty(NiAVObject* apTarget)
{
    AllocatorContext context(0x1C);
    if ((alphaBlending || alphaTesting) && !bRefraction) {
        NiAlphaProperty* alpha = new (MemoryManager::Instance().Allocate(sizeof(NiAlphaProperty), 0, false)) NiAlphaProperty;
        alpha->SetAlphaBlending(alphaBlending);
        alpha->SetSrcBlendMode(srcBlendMode);
        alpha->SetDestBlendMode(destBlendMode);
        alpha->SetAlphaTesting(alphaTesting);
        alpha->SetTestRef(alphaTestRef);
        alpha->SetTestMode(testMode);
        if (bUniqueAlphaProperty) {
            alpha->flags.SetBit(true, 0x4000);
        }
        alpha->SetNoSorter(noSorter);
        if (pAlphaRefTestController) {
            pAlphaRefTestController->SetAlphaProperty(alpha);
        }
        apTarget->AttachProperty(alpha);
    }
}
}   // namespace ns_BSShaderData_AddAlphaProperty

// @f4 0x1427bdea0  bsshader/BSShaderData.cpp:289
namespace ns_BSShaderData_GetShaderProperty {
// Creates the shader property that matches the shader data's type.

// The thread's current memory context (allocations are filed under it).
extern __declspec(thread) uint32_t etMemContextS;

// Files the thread's allocations under one memory context for the life of the object.  src: reasoned name
struct ScopedMemoryContext {
    explicit ScopedMemoryContext(uint32_t context) { previous = etMemContextS; etMemContextS = context; }
    ~ScopedMemoryContext() { etMemContextS = previous; }

    uint32_t previous;
};

// The engine heap.  src: PC_PDB_2019 (MemoryManager)
class MemoryManager {
public:
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// src: PC_PDB_2019 (class name)
class BSShaderProperty {
};

// src: PC_PDB_2019 (class name)
class BSLightingShaderProperty : public BSShaderProperty {
public:
    // src: PC_PDB_2019 0x1427cc880
    BSLightingShaderProperty();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
    uint64_t unk28;
    uint64_t ulFlags;
    uint64_t kRenderPassList_pPassList;
    uint64_t kDebugRenderPassList_pPassList;
    uint64_t pFadeNode;
    uint64_t pEffectData;
    uint64_t pMaterial;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t pDepthRenderPass;
    uint64_t kForwardPassList_pPassList;
    uint64_t pEmitColor;
    uint64_t rootName_pData;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
};

// src: PC_PDB_2019 (class name)
class BSWaterShaderProperty : public BSShaderProperty {
public:
    // src: PC_PDB_2019 0x142831a00
    BSWaterShaderProperty();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
    uint64_t unk28;
    uint64_t ulFlags;
    uint64_t kRenderPassList_pPassList;
    uint64_t kDebugRenderPassList_pPassList;
    uint64_t pFadeNode;
    uint64_t pEffectData;
    uint64_t pMaterial;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t kSimpleRenderPassArray_pPassList;
    uint64_t kRainOcclusionMapRenderPassList_pPassList;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t kLightData_lLightList_pBuffer;
    uint64_t unkB0;
    uint64_t unkB8;
};

// src: PC_PDB_2019 (class name)
class BSEffectShaderProperty : public BSShaderProperty {
public:
    // src: PC_PDB_2019 0x1427caac0
    BSEffectShaderProperty();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
    uint64_t unk28;
    uint64_t ulFlags;
    uint64_t kRenderPassList_pPassList;
    uint64_t kDebugRenderPassList_pPassList;
    uint64_t pFadeNode;
    uint64_t pEffectData;
    uint64_t pMaterial;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t pEnvCubeEmitter;
    uint64_t pExternalEmitColor;
    uint64_t unk80;
};

// src: PC_PDB_2019 (class name)
class BSSkyShaderProperty : public BSShaderProperty {
public:
    // src: PC_PDB_2019 0x14287c260
    BSSkyShaderProperty();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
    uint64_t unk28;
    uint64_t ulFlags;
    uint64_t kRenderPassList_pPassList;
    uint64_t kDebugRenderPassList_pPassList;
    uint64_t pFadeNode;
    uint64_t pEffectData;
    uint64_t pMaterial;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t TextureFilename_pData;
    uint64_t unkA0;
    uint64_t unkA8;
};

// src: PC_PDB_2019 (class name)
class BSGrassShaderProperty : public BSShaderProperty {
public:
    // src: PC_PDB_2019 0x1428256b0
    BSGrassShaderProperty();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
    uint64_t unk28;
    uint64_t ulFlags;
    uint64_t kRenderPassList_pPassList;
    uint64_t kDebugRenderPassList_pPassList;
    uint64_t pFadeNode;
    uint64_t pEffectData;
    uint64_t pMaterial;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t kForwardPassList_pPassList;
    uint64_t pEmitColor;
    uint64_t rootName_pData;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t TextureFilename_pData;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t pDepthRenderPass;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t kLightData_lLightList_pBuffer;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t kDepthRenderPassList_pPassList;
};

// src: PC_PDB_2019 (class name)
class BSShaderData {
public:
    // src: PC_PDB_2019 0x1427bdea0
    BSShaderProperty* GetShaderProperty();

    uint32_t uiRefCount;
    uint32_t shaderType;  // src: reasoned name
};

// src: PC_PDB_2019 0x1427bdea0
BSShaderProperty* BSShaderData::GetShaderProperty()
{
    ScopedMemoryContext context(0x1C);
    BSShaderProperty* property = 0;
    switch (shaderType) {
    case 0:
        property = new (MemoryManager::Instance().Allocate(sizeof(BSLightingShaderProperty), 0, false)) BSLightingShaderProperty;
        break;
    case 1:
        property = new (MemoryManager::Instance().Allocate(sizeof(BSWaterShaderProperty), 0, false)) BSWaterShaderProperty;
        break;
    case 2:
        property = new (MemoryManager::Instance().Allocate(sizeof(BSEffectShaderProperty), 0, false)) BSEffectShaderProperty;
        break;
    case 3:
        property = new (MemoryManager::Instance().Allocate(sizeof(BSSkyShaderProperty), 0, false)) BSSkyShaderProperty;
        break;
    case 4:
        property = new (MemoryManager::Instance().Allocate(sizeof(BSGrassShaderProperty), 0, false)) BSGrassShaderProperty;
        break;
    }
    return property;
}
}   // namespace ns_BSShaderData_GetShaderProperty

// @f4 0x1427be4d0  bsshader/BSShaderData.cpp:596
namespace ns_BSShaderData_SetupDataEffectMaterial {
class BSFixedString {
public:
    BSFixedString& operator=(const char* apString);
    const char* pString;
};


class NiColorA {
public:
    float r, g, b, a;
    NiColorA(float fR, float fG, float fB, float fA) : r(fR), g(fG), b(fB), a(fA) {}
};


class BSEffectShaderMaterial : public BSShaderMaterial {
public:
    BSEffectShaderMaterial();
    virtual ~BSEffectShaderMaterial();

    float fFalloffStartAngle;
    float fFalloffStopAngle;
    float fFalloffStartOpacity;
    float fFalloffStopOpacity;
    NiColorA kBaseColor;
    char textureState[0x28];
    float fSoftFalloffDepth;
    float fBaseColorScale;
    BSFixedString strSourceTexture;
    BSFixedString strGreyscaleTexture;
    BSFixedString strEnvMapTexture;
    BSFixedString strNormalTexture;
    BSFixedString strEnvMapMaskTexture;
    float fEnvironmentMappingMaskScale;
    unsigned char ucEffectFlags;
    unsigned char ucLightingInfluence;
    unsigned char ucEnvmapMinLOD;
};

class BSTextureSet {
public:
    virtual ~BSTextureSet();
    virtual void DeleteThis(); virtual void GetRTTI(); virtual void Unk03(); virtual void Unk04(); virtual void IsSwitchNode();
    virtual void IsFadeNode(); virtual void IsMultiBoundNode(); virtual void IsGeometry(); virtual void IsTriStrips(); virtual void IsTriShape();
    virtual void IsDynamicTriShape(); virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape(); virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape(); virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom(); virtual void IsLight();
    virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody(); virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject();
    virtual void CreateClone(); virtual void LoadBinary(); virtual void LinkObject(); virtual void RegisterStreamables(); virtual void SaveBinary();
    virtual void IsEqual(); virtual void ProcessClone(); virtual void PostLinkObject(); virtual void StreamCanSkip(); virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize(); virtual void GetGroup(); virtual void SetGroup(); virtual void IsNiControllerManager(); virtual void GetTextureFilenameFS();
    virtual const char* GetTexturePath(unsigned int auiIndex);
};


class BSShaderData {
public:
    unsigned int uiRefCount;
    char pad004[0x18];
    NiColor EmittanceColor;
    float fEmittanceColorScale;
    float fLightingInfluence;
    unsigned char ucEnvmapMinLOD;
    char pad031[0x2f];
    float fAlpha;
    char pad064[0x11c];
    float fEnvironmentMappingMaskScale;
    char pad184[0x10];
    float fFalloffStartAngle;
    float fFalloffStopAngle;
    float fFalloffStartOpacity;
    float fFalloffStopOpacity;
    char pad1a4[4];
    float fSoftFalloffDepth;
    char pad1ac[0x24];
    BSTextureSet* pTextureSet;
    unsigned char ucEffectFlags;

    void SetupDataEffectMaterial(BSEffectShaderProperty* apShaderProp);
};

// src: PC_PDB_2019 0x1427be4d0
void BSShaderData::SetupDataEffectMaterial(BSEffectShaderProperty* apShaderProp) {
    BSEffectShaderMaterial mat;
    if (pTextureSet) {
        mat.strSourceTexture = pTextureSet->GetTexturePath(0);
        mat.strGreyscaleTexture = pTextureSet->GetTexturePath(1);
        mat.strEnvMapTexture = pTextureSet->GetTexturePath(2);
        mat.strEnvMapMaskTexture = pTextureSet->GetTexturePath(3);
        mat.strNormalTexture = pTextureSet->GetTexturePath(4);
        mat.ucEffectFlags = ucEffectFlags;
    }
    mat.fFalloffStartAngle = fFalloffStartAngle;
    mat.fFalloffStopAngle = fFalloffStopAngle;
    mat.fFalloffStartOpacity = fFalloffStartOpacity;
    mat.fFalloffStopOpacity = fFalloffStopOpacity;
    NiColorA basecolor(EmittanceColor.r, EmittanceColor.g, EmittanceColor.b, fAlpha);
    mat.kBaseColor = basecolor;
    mat.fBaseColorScale = fEmittanceColorScale;
    mat.ucLightingInfluence = static_cast<unsigned char>(fLightingInfluence * 255.0f);
    mat.ucEnvmapMinLOD = ucEnvmapMinLOD;
    mat.fSoftFalloffDepth = fSoftFalloffDepth;
    mat.fEnvironmentMappingMaskScale = fEnvironmentMappingMaskScale;
    apShaderProp->SetMaterial(&mat, true);
}
}   // namespace ns_BSShaderData_SetupDataEffectMaterial
