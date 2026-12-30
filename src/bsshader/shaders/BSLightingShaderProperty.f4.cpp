// Functions of bsshader/shaders/BSLightingShaderProperty in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "Setting.h"
#include "types/BSRenderPass.h"
#include "shared/NiColor.h"
#include "types/BSGeometry.h"
#include "types/BSLight.h"
#include "shared/BSShader.h"
#include "types/BSShaderProperty.h"
#include "types/BSUtilityShader.h"
#include "types/BSFadeNode.h"

// @f4 0x1427cc180  bsshader/shaders/BSLightingShaderProperty.cpp:696
namespace ns_BSLightingShaderProperty_CreateClone {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;


enum MEM_CONTEXT : int
{
    kLighting = 0x1c
};

extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext()
    {
        etMemContextS = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};

class NiCloningProcess;

class BSLightingShaderProperty : public NiObject
{
public:
    __declspec(nothrow) BSLightingShaderProperty();
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    void CopyMembers(BSLightingShaderProperty* clone, NiCloningProcess& arCloneData);

private:
    char shaderData[0xd8];
};

// src: PC_PDB_2019 0x1427cc180
NiObject* BSLightingShaderProperty::CreateClone(NiCloningProcess& arCloneData)
{
    AutoMemContext context(kLighting);
    BSLightingShaderProperty* clone = new BSLightingShaderProperty;
    CopyMembers(clone, arCloneData);
    return clone;
}
}   // namespace ns_BSLightingShaderProperty_CreateClone

// @f4 0x1427cc9f0  bsshader/shaders/BSLightingShaderProperty.cpp:530
namespace ns_BSLightingShaderProperty_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

struct BSFixedString
{
    ~BSFixedString();

    const char* data;
};

void BSRenderPass_dtor(BSRenderPass* pass);
void BSRenderPass_operator_delete(BSRenderPass* pass, size_t size);

// Holds a list of render passes; its destructor is BSShaderProperty_RenderPassArray_Clear.
struct RenderPassArray
{
    ~RenderPassArray();

    BSRenderPass* pPassList;
};

// src: RTTI (BSShaderProperty is the base of BSLightingShaderProperty); its destructor is BSShaderProperty_dtor.
class BSShaderProperty_dtor_
{
public:
    virtual ~BSShaderProperty_dtor_();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t flags;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
};

// src: RTTI
class BSLightingShaderProperty : public BSShaderProperty_dtor_
{
public:
    virtual ~BSLightingShaderProperty();

    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    RenderPassArray passLists[3];
    BSRenderPass* depthPass;
    RenderPassArray passList;
    NiColor* ownedData;
    BSFixedString rootName;
};

BSLightingShaderProperty::~BSLightingShaderProperty()
{
    if ((flags & 0x400000) > 0) {
        void* data = ownedData;
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(data, false);
    }
    BSRenderPass* pass = depthPass;
    if (pass) {
        BSRenderPass_dtor(pass);
        BSRenderPass_operator_delete(pass, 0x58);
    }
}
}   // namespace ns_BSLightingShaderProperty_dtor

// @f4 0x1427cf290  bsshader/shaders/BSLightingShaderProperty.cpp:2517
namespace ns_BSLightingShaderProperty_GetRenderPasses_LocalMap {
class BSShaderAccumulator;
// The allocation context of the current thread.  src: reasoned
extern __declspec(thread) int32_t etMemContextS;

extern const float real_3f800000;
extern uint8_t BSGraphics_gRenderer;
extern void* BSUtilityShader_pInstance;

// Switches the thread's allocation context for one scope.  src: reasoned
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    int32_t saved;
};

// A property attached to the geometry.
struct GeometryProperty {
    bool GetFlag(uint32_t bit) const { return (flags >> bit) & 1; }

    uint8_t unknown00[0x28];
    uint16_t flags;
};

// The geometry being drawn.
struct BSGeometry {
    uint8_t unknown000[0x130];
    GeometryProperty* property;
};


// The material of the shader property.
struct LightingMaterial {
    uint8_t unknown00[0x80];
    float alpha;
};

// One render pass.
struct BSRenderPass {
    void* pCommandBuffer;
    uint8_t unknown08[0x44];
    uint8_t eAccumulationHint;
};

// The list of render passes a property builds.
struct RenderPassArray {
    void* pPassList;
};

void BSShaderProperty_RenderPassArray_Clear(RenderPassArray* passes);
BSRenderPass* BSShaderProperty_RenderPassArray_Add(RenderPassArray* passes, void* shader, void* property, BSGeometry* geometry, uint32_t technique,
                          uint8_t hint, void* light0, void* light1, void* light2, void* light3);
void BSGraphics_Renderer_CleanupCommandBuffer(void* renderer, void* commands);
void operator_delete_array(void* commands);
void* BSUtilityShader_CreateCommandBuffer(void* shader, BSRenderPass* pass);

typedef uint32_t (*GetTechniqueCall)(void* property);

// A lighting shader property.  src: RTTI (BSLightingShaderProperty)
struct BSLightingShaderProperty {
    RenderPassArray* GetRenderPasses_LocalMap(BSGeometry* geometry, uint32_t renderMode, BSShaderAccumulator* accumulator);

    void** vtable;
    uint8_t unknown08[0x24];
    uint32_t lastRenderState;
    uint64_t flags;
    RenderPassArray passes;
    uint64_t kDebugRenderPassList_pPassList;
    BSFadeNode* fadeNode;
    uint64_t pEffectData;
    LightingMaterial* material;
};

// Builds the property's render pass for one render mode, or returns none when the object is hidden.
RenderPassArray* BSLightingShaderProperty::GetRenderPasses_LocalMap(BSGeometry* apGeom, uint32_t auiRenderMode, BSShaderAccumulator* accumulator)
{
    MemoryContextScope context(28);
    RenderPassArray* result = 0;
    GeometryProperty* property = apGeom->property;
    float fade = fadeNode->fCurrentFade * material->alpha;
    if (!(flags & 0x8002) && !(property && (property->flags & 1)) && fade >= real_3f800000) {
        uint32_t state = auiRenderMode << 8;
        if (lastRenderState != state) {
            lastRenderState = state;
            BSShaderProperty_RenderPassArray_Clear(&passes);
            uint32_t technique = reinterpret_cast<GetTechniqueCall>(vtable[0x1e8 / 8])(this);
            if (property && property->GetFlag(9)) {
                technique |= 0x80;
            }
            if (auiRenderMode != 0x25 && (flags & 0x4000)) {
                technique |= 0x80000;
            } else {
                technique |= 0x2000000;
            }
            BSRenderPass* pass = BSShaderProperty_RenderPassArray_Add(&passes, BSUtilityShader_pInstance, this, apGeom, technique, 0, 0, 0, 0, 0);
            pass->eAccumulationHint = 0;
            if (pass->pCommandBuffer) {
                BSGraphics_Renderer_CleanupCommandBuffer(&BSGraphics_gRenderer, pass->pCommandBuffer);
                operator_delete_array(pass->pCommandBuffer);
            }
            pass->pCommandBuffer = BSUtilityShader_CreateCommandBuffer(BSUtilityShader_pInstance, pass);
        }
        result = &passes;
    }
    return result;
}
}   // namespace ns_BSLightingShaderProperty_GetRenderPasses_LocalMap

// @f4 0x1427cf430  bsshader/shaders/BSLightingShaderProperty.cpp:2886
namespace ns_BSLightingShaderProperty_GetRenderDepthPass {
class BSLightingShaderProperty;
namespace BSGraphics {
class Renderer;
}
namespace BSGraphics {
class Renderer {
public:
    void CleanupCommandBuffer(char *);
};
}
class BSLightingShaderProperty {
public:
    virtual BSRenderPass * GetRenderDepthPass(BSGeometry * apGeom);
};

extern uint8_t BSGraphics_gRenderer;
extern uint8_t * BSUtilityShader_pInstance;
extern __declspec(thread) uint32_t etMemContextS;
void operator_delete_array(uint8_t *);

uint64_t BSRenderPass_ctor_BSShader(uint8_t *, uint8_t *, uint8_t *, uint8_t *, uint32_t, uint8_t, uint8_t * *);

uint8_t * BSRenderPass_operator_new(uint64_t);

inline bool bit_9(uint32_t f) { return (f >> 9) & 1; }

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x1427cf430
BSRenderPass * BSLightingShaderProperty::GetRenderDepthPass(BSGeometry * apGeom)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apGeom;
    uint64_t v2;
    uint8_t *this_00;
    uint8_t *v3;
    uint8_t *v4;
    uint32_t v5;

    v3 = (uint8_t *)0x0;
    MemoryContextScope ctx0(0x1c);
    v2 = *(uint64_t *)(self + 0x30);
    if ((((v2 & 0x8000) <= 0) && ((v2 & 4) <= 0)) && ((v2 & 0x100000000) > 0)) {
        v5 = 0x2002;
        if ((v2 & 0x1000) <= 0) {
            v5 = 0x201a;
        }
        if ((v2 & 2) > 0) {
            v5 = v5 | 4;
        }
        if ((v2 & 0x2000000000) > 0) {
            v5 = v5 | 1;
        }
        if ((*(int64_t *)(a1 + 0x130) != 0) && (bit_9(*(uint16_t *)(*(int64_t *)(a1 + 0x130) + 0x28)))) {
            v5 = v5 | 0x80;
        }
        if (((v2 & 0x4000) > 0) || ((v2 & 0x400000000000) > 0)) {
            v5 = v5 | 0x20;
        }
        if ((v2 & 0x20000) > 0) {
            v5 = v5 | 0x40;
        }
        if (((v2 & 0x2000000000000000) > 0) && ((v2 & 0x1000000000000000) <= 0)) {
            v5 = v5 | 0x4000000;
        }
        if (((v2 & 0x2000000000000000) != 0) && ((v2 & 0x1000000000000000) > 0)) {
            v5 = v5 | 0x40000000;
        }
        if ((v2 & 0x400000000) > 0) {
            v5 = v5 | 0x8000000;
        }
        if (*(uint8_t **)(self + 0xa8) == (uint8_t *)0x0) {
            this_00 = BSRenderPass_operator_new(0x58);
            *(uint8_t **)(self + 0xa8) = (this_00 != (uint8_t *)0x0 ? (uint8_t *) BSRenderPass_ctor_BSShader(this_00,BSUtilityShader_pInstance,self,a1,v5,'\0', (uint8_t **)0x0) : v3);
        }
        else {
            ((BSRenderPass *)(*(uint8_t **)(self + 0xa8)))->Set((BSShader *)(BSUtilityShader_pInstance), (BSShaderProperty *)(self), (BSGeometry *)(a1), v5, '\0', (BSLight **)((uint8_t **)0x0));
        }
        if ((char *)**(uint64_t **)(self + 0xa8) != (char *)0x0) {
            ((BSGraphics::Renderer *)((uint8_t *)&BSGraphics_gRenderer))->CleanupCommandBuffer((char *)**(uint64_t **)(self + 0xa8));
            operator_delete_array((uint8_t *)**(uint64_t **)(self + 0xa8));
        }
        v4 = ((uint8_t *)(((BSUtilityShader *)(BSUtilityShader_pInstance))->CreateCommandBuffer((BSRenderPass *)(*(uint8_t **)(self + 0xa8)))));
        **(uint64_t **)(self + 0xa8) = (uint64_t)(v4);
        v3 = *(uint8_t **)(self + 0xa8);
    }
    return (BSRenderPass *)(v3);
}
}   // namespace ns_BSLightingShaderProperty_GetRenderDepthPass

// @f4 0x1427cf640  bsshader/shaders/BSLightingShaderProperty.cpp:2476
namespace ns_BSLightingShaderProperty_CreateVatsMaskRenderPass {
// Thread's memory-context id.
extern __declspec(thread) int32_t etMemContextS;

// Sets the thread's memory context for the scope.
struct MemoryContextScope
{
    explicit MemoryContextScope(int32_t aiContext) : iPrevious(etMemContextS) { etMemContextS = aiContext; }
    ~MemoryContextScope() { etMemContextS = iPrevious; }
    int32_t iPrevious;
};


class NiAlphaProperty
{
public:
    bool GetAlphaTesting() const { return ((usFlags >> 9) & 1) != 0; }

    uint64_t unk0;
    uint64_t unk8;
    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
    uint16_t usFlags;  // 28
};

class BSGeometry
{
public:
    uint64_t unk0;
    uint64_t unk8;
    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
    uint64_t m_pkParent;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t m_spCollisionObject_m_pObject;
    uint64_t m_uFlags_Flags;
    uint64_t uiUserData;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    NiAlphaProperty* spProperties[2];  // 130
};

class BSShaderProperty
{
public:
    virtual ~BSShaderProperty();

    uint64_t unk8;
    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
    uint64_t unk28;
    uint64_t Flags;  // 30
};

class BSInstanceGroupPass;
class BSRenderPass
{
public:
    static void* operator new(size_t uiSize);
    BSRenderPass(BSShader* apShader, BSShaderProperty* apShaderProperty, BSGeometry* apGeometry, uint32_t auiPassEnum,
        uint8_t ausNumLights, BSLight** appSceneLights);

    char* pCommandBuffer;                  // 00
    BSShader* pShader;                     // 08
    BSShaderProperty* pShaderProperty;     // 10
    BSGeometry* pGeometry;                 // 18
    BSInstanceGroupPass* pInstanceGroupPass;              // 20
    void* pDebrisInstanceGroupPass;        // 28
    BSLight** ppSceneLights;               // 30
    BSRenderPass* pNext;                   // 38
    BSRenderPass* pPassGroupNext;          // 40
    uint32_t uiPassEnum;                   // 48
    uint8_t eAccumulationHint;             // 4c
    uint8_t ucExtraParam;                  // 4d
    uint8_t ucLODMode;                     // 4e
    bool bFirstPerson;                     // 4f
    uint8_t ucNumLights;                   // 50
};

class BSLightingShaderProperty : public BSShaderProperty
{
public:
    virtual BSRenderPass* CreateVatsMaskRenderPass(BSGeometry* apGeom);
};

extern BSShader* BSUtilityShader_pInstance;

// src: PC_PDB_2019 0x1427cf640
BSRenderPass* BSLightingShaderProperty::CreateVatsMaskRenderPass(BSGeometry* apGeom)
{
    MemoryContextScope kContext(0x1c);
    uint64_t uiFlags = Flags;
    if ((uiFlags & 0x8000) > 0 || (uiFlags & 4) > 0)
        return 0;
    uint32_t uiPassEnum = (uiFlags & 0x1000) <= 0 ? 0x100001a : 0x1000002;
    if ((uiFlags & 2) > 0)
        uiPassEnum |= 4;
    if ((uiFlags & 0x2000000000ULL) > 0)
        uiPassEnum |= 1;
    NiAlphaProperty* pAlpha = apGeom->spProperties[0];
    if (pAlpha && pAlpha->GetAlphaTesting())
        uiPassEnum |= 0x80;
    if ((uiFlags & 0x4000) > 0 || (uiFlags & 0x400000000000ULL) > 0)
        uiPassEnum |= 0x20;
    if ((uiFlags & 0x20000) > 0)
        uiPassEnum |= 0x40;
    if ((uiFlags & 0x2000000000000000ULL) > 0 && (uiFlags & 0x1000000000000000ULL) <= 0)
        uiPassEnum |= 0x4000000;
    if ((uiFlags & 0x2000000000000000ULL) && (uiFlags & 0x1000000000000000ULL) > 0)
        uiPassEnum |= 0x40000000;
    if ((uiFlags & 0x400000000ULL) > 0)
        uiPassEnum |= 0x8000000;
    return new BSRenderPass(BSUtilityShader_pInstance, this, apGeom, uiPassEnum | 8, 0, 0);
}
}   // namespace ns_BSLightingShaderProperty_CreateVatsMaskRenderPass

// @f4 0x142b49cd0  bsshader/shaders/BSLightingShaderProperty.cpp:64
namespace ns_init_bScreenSpaceReflections {
// src: PC_PDB_2019 0x142b49cd0: bScreenSpaceReflections. One definition, two functions: its dynamic initializer 0x142b49cd0 and its atexit
// destructor 0x142c08070.
SettingT<INIPrefSettingCollection> bScreenSpaceReflections("bScreenSpaceReflections:LightingShader", true);
}   // namespace ns_init_bScreenSpaceReflections

// @f4 0x142b49d30  bsshader/shaders/BSLightingShaderProperty.cpp:65
namespace ns_init_bScreenSpaceSubsurfaceScattering {
// src: PC_PDB_2019 0x142b49d30: bScreenSpaceSubsurfaceScattering. One definition, two functions: its dynamic initializer 0x142b49d30 and its atexit
// destructor 0x142c080b0.
SettingT<INIPrefSettingCollection> bScreenSpaceSubsurfaceScattering("bScreenSpaceSubsurfaceScattering:LightingShader", true);
}   // namespace ns_init_bScreenSpaceSubsurfaceScattering

// @f4 0x142c08070
namespace ns_atexit_bScreenSpaceReflections {
// src: PC_PDB_2019 0x142b49cd0: bScreenSpaceReflections. One definition, two functions: its dynamic initializer 0x142b49cd0 and its atexit
// destructor 0x142c08070.
SettingT<INIPrefSettingCollection> bScreenSpaceReflections("bScreenSpaceReflections:LightingShader", true);
}   // namespace ns_atexit_bScreenSpaceReflections

// @f4 0x142c080b0
// src: PC_PDB_2019 0x142b49d30: bScreenSpaceSubsurfaceScattering. One definition, two functions: its dynamic initializer 0x142b49d30 and its atexit
// destructor 0x142c080b0.
SettingT<INIPrefSettingCollection> bScreenSpaceSubsurfaceScattering("bScreenSpaceSubsurfaceScattering:LightingShader", true);

// @f4 0x142c080f0
// src: PC_PDB_2019 0x142b49d90: fDefaultDecalLODFadeEnd. One definition, two functions: its dynamic initializer 0x142b49d90 and its atexit
// destructor 0x142c080f0.
SettingT<INISettingCollection> fDefaultDecalLODFadeEnd("fDecalLODFadeEnd:LightingShader", 0.06f);

// @f4 0x142c08130
// src: PC_PDB_2019 0x142b49e00: fDefaultDecalLODFadeStart. One definition, two functions: its dynamic initializer 0x142b49e00 and its atexit
// destructor 0x142c08130.
SettingT<INISettingCollection> fDefaultDecalLODFadeStart("fDecalLODFadeStart:LightingShader", 0.05f);

// @f4 0x142c08170
// src: PC_PDB_2019 0x142b49e70: fDefaultEnvmapLODFadeEnd. One definition, two functions: its dynamic initializer 0x142b49e70 and its atexit
// destructor 0x142c08170.
SettingT<INISettingCollection> fDefaultEnvmapLODFadeEnd("fEnvmapLODFadeEnd:LightingShader", 0.1f);

// @f4 0x142c081b0
// src: PC_PDB_2019 0x142b49ee0: fDefaultEnvmapLODFadeStart. One definition, two functions: its dynamic initializer 0x142b49ee0 and its atexit
// destructor 0x142c081b0.
SettingT<INISettingCollection> fDefaultEnvmapLODFadeStart("fEnvmapLODFadeStart:LightingShader", 0.09f);

// @f4 0x142c081f0
// src: PC_PDB_2019 0x142b49f50: fDefaultEyeEnvmapLODEnd. One definition, two functions: its dynamic initializer 0x142b49f50 and its atexit
// destructor 0x142c081f0.
SettingT<INISettingCollection> fDefaultEyeEnvmapLODEnd("fEyeEnvmapLODEnd:LightingShader", 0.05f);

// @f4 0x142c08230
// src: PC_PDB_2019 0x142b49fc0: fDefaultRefractionLODFadeEnd. One definition, two functions: its dynamic initializer 0x142b49fc0 and its atexit
// destructor 0x142c08230.
SettingT<INISettingCollection> fDefaultRefractionLODFadeEnd("fRefractionLODFadeEnd:LightingShader", 0.03f);

// @f4 0x142c08270
// src: PC_PDB_2019 0x142b4a030: fDefaultRefractionLODFadeStart. One definition, two functions: its dynamic initializer 0x142b4a030 and its atexit
// destructor 0x142c08270.
SettingT<INISettingCollection> fDefaultRefractionLODFadeStart("fRefractionLODFadeStart:LightingShader", 0.025f);

// @f4 0x142c082b0
// src: PC_PDB_2019 0x142b4a0a0: fDefaultSpecularLODFadeEnd. One definition, two functions: its dynamic initializer 0x142b4a0a0 and its atexit
// destructor 0x142c082b0.
SettingT<INISettingCollection> fDefaultSpecularLODFadeEnd("fSpecularLODFadeEnd:LightingShader", 0.1f);

// @f4 0x142c082f0
// src: PC_PDB_2019 0x142b4a110: fDefaultSpecularLODFadeStart. One definition, two functions: its dynamic initializer 0x142b4a110 and its atexit
// destructor 0x142c082f0.
SettingT<INISettingCollection> fDefaultSpecularLODFadeStart("fSpecularLODFadeStart:LightingShader", 0.09f);

// @f4 0x142c08330
// src: PC_PDB_2019 0x142b4a180: fDrySpeed. One definition, two functions: its dynamic initializer 0x142b4a180 and its atexit
// destructor 0x142c08330.
SettingT<INISettingCollection> fDrySpeed("fDrySpeed:LightingShader", 0.02f);

// @f4 0x142c08370
// src: PC_PDB_2019 0x142b4a1f0: fHairPrimSpecPow. One definition, two functions: its dynamic initializer 0x142b4a1f0 and its atexit
// destructor 0x142c08370.
SettingT<INISettingCollection> fHairPrimSpecPow("fHairPrimSpecPow:HairLighting", 125.0f);

// @f4 0x142c083b0
// src: PC_PDB_2019 0x142b4a260: fHairPrimSpecScale. One definition, two functions: its dynamic initializer 0x142b4a260 and its atexit
// destructor 0x142c083b0.
SettingT<INISettingCollection> fHairPrimSpecScale("fHairPrimSpecScale:HairLighting", 0.02f);

// @f4 0x142c083f0
// src: PC_PDB_2019 0x142b4a2d0: fHairPrimSpecShift. One definition, two functions: its dynamic initializer 0x142b4a2d0 and its atexit
// destructor 0x142c083f0.
SettingT<INISettingCollection> fHairPrimSpecShift("fHairPrimSpecShift:HairLighting", 0.36f);

// @f4 0x142c08430
// src: PC_PDB_2019 0x142b4a340: fHairSecSpecPow. One definition, two functions: its dynamic initializer 0x142b4a340 and its atexit
// destructor 0x142c08430.
SettingT<INISettingCollection> fHairSecSpecPow("fHairSecSpecPow:HairLighting", 160.0f);

// @f4 0x142c08470
// src: PC_PDB_2019 0x142b4a3b0: fHairSecSpecScale. One definition, two functions: its dynamic initializer 0x142b4a3b0 and its atexit
// destructor 0x142c08470.
SettingT<INISettingCollection> fHairSecSpecScale("fHairSecSpecScale:HairLighting", 1.2f);

// @f4 0x142c084b0
// src: PC_PDB_2019 0x142b4a420: fHairSecSpecShift. One definition, two functions: its dynamic initializer 0x142b4a420 and its atexit
// destructor 0x142c084b0.
SettingT<INISettingCollection> fHairSecSpecShift("fHairSecSpecShift:HairLighting", -0.4f);

// @f4 0x142c084f0
// src: PC_PDB_2019 0x142b4a490: fWetSpeed. One definition, two functions: its dynamic initializer 0x142b4a490 and its atexit
// destructor 0x142c084f0.
SettingT<INISettingCollection> fWetSpeed("fWetSpeed:LightingShader", 0.03f);
