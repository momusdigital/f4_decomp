// Functions of bsshader/shaders/BSWaterShaderProperty in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiBound.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include <stdint.h>
#include "NiObject.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "NiPoint4.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "NiPointer.h"
#include "shared/BSShader.h"
#include "NiObjectNET.h"
#include "NiAVObject.h"
#include "Setting.h"
#include "fields/BSWaterShaderProperty.h"
#include "types/NiStream.h"
#include "types/BSLight.h"
#include "types/BSGeometry.h"
#include "types/BSShaderMaterial.h"
#include "types/BSFadeNode.h"
#include "types/BSEffectShaderData.h"
#include "shared/NiBinaryStream.h"
#include "types/ShadowSceneNode.h"
#include "types/BSRenderPass.h"

// @f4 0x1428316e0  bsshader/shaders/BSWaterShaderProperty.cpp:195
namespace ns_BSWaterShaderProperty_CreateClone {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

// src: RTTI for the class; reasoned names for shader state and clone fields.
class NiTimeController;
class NiExtraDataContainer;
class BSFadeNode;
class BSEffectShaderData;
class BSShaderMaterial;
class BSWaterShaderProperty {
public:
    void* virtualTable;
    uint32_t referenceCount;
    uint32_t objectFlags;
    const char* name;
    NiTimeController* controller;
    NiExtraDataContainer* extraData;
    uint16_t extraDataCount;
    uint16_t extraDataCapacity;
    uint32_t shadeFlags;
    uint64_t shaderFlags;
    uint64_t shaderFeatures;
    float alpha;
    uint32_t renderFlags;
    BSFadeNode* effectData;
    BSEffectShaderData* material;
    BSShaderMaterial* renderPasses;
    void* debugRenderPasses;
    uint32_t renderPassState;
    uint32_t shaderType;
    uint32_t waterFlags;
    uint32_t waterType;

    BSWaterShaderProperty* CreateClone(void* cloneContext);
};

extern BSWaterShaderProperty* BSWaterShaderProperty_ctor(void* storage);
extern void BSShaderProperty_CopyMembers(BSWaterShaderProperty* source,
                         BSWaterShaderProperty* destination, void* cloneContext);

// src: reasoned name, allocates and copies a water shader property.
BSWaterShaderProperty* BSWaterShaderProperty::CreateClone(void* arCloneData)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* storage = MemoryManager_Instance_cbuffer.Allocate(0xc0, 0, false);
    BSWaterShaderProperty* clone = storage ? BSWaterShaderProperty_ctor(storage) : 0;
    BSShaderProperty_CopyMembers(this, clone, arCloneData);
    clone->waterFlags = waterFlags;
    clone->waterType = waterType;
    return clone;
}
}   // namespace ns_BSWaterShaderProperty_CreateClone

// @f4 0x142831770  bsshader/shaders/BSWaterShaderProperty.cpp:206
namespace ns_BSWaterShaderProperty_CopyMembers {
struct BSWaterShaderProperty {
    char pad00[0x70];
    uint32_t a;  // 70
    uint32_t b;  // 74
    void CopyMembers(BSWaterShaderProperty* other);
};
void BSShaderProperty_CopyMembers(BSWaterShaderProperty* object, BSWaterShaderProperty* other);

// Copies through BSShaderProperty_CopyMembers, then the two values at +0x70.
void BSWaterShaderProperty::CopyMembers(BSWaterShaderProperty* pDest)
{
    BSShaderProperty_CopyMembers(this, pDest);
    pDest->a = a;
    pDest->b = b;
}
}   // namespace ns_BSWaterShaderProperty_CopyMembers

// @f4 0x1428317b0  bsshader/shaders/BSWaterShaderProperty.cpp:36
namespace ns_BSWaterShaderProperty_LoadBinary {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void* ScrapHeap_Allocate(void* heap, uint32_t size, uint32_t align);
extern "C" void* BSWaterShaderMaterial_ctor(void* mem);
extern "C" void BSShaderProperty_SetMaterial(void* self, uint32_t a, uint32_t b);
extern "C" void BSShaderProperty_LoadBinary_BSShaderMaterial(void* self, void* a, void* b);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct BSWaterShaderProperty {
    uint8_t unk00[0x58];
    void* unk58;
    uint8_t unk60[0x10];
    uint8_t unk70[0x10];
};


extern "C" void BSWaterShaderProperty_LoadBinary(BSWaterShaderProperty* self, NiStream& kStream)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    void* mem = ScrapHeap_Allocate(heap, 0x168, 8);
    void* obj;
    if (mem != nullptr) {
        obj = BSWaterShaderMaterial_ctor(mem);
    } else {
        obj = nullptr;
    }
    BSShaderProperty_SetMaterial(self, 0, 0);
    self->unk58 = obj;
    BSShaderProperty_LoadBinary_BSShaderMaterial(self, &kStream, obj);
    void* rbx = kStream.m_pkIstr;
    void** vtbl = *reinterpret_cast<void***>(rbx);
    uint64_t r = reinterpret_cast<uint64_t(*)(void*, void*, uint32_t)>(vtbl[5])(rbx, &self->unk70, 4);
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(rbx) + 8) += r;
}
}   // namespace ns_BSWaterShaderProperty_LoadBinary

// @f4 0x142831870  bsshader/shaders/BSWaterShaderProperty.cpp:55
namespace ns_BSWaterShaderProperty_LinkObject {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void BSShaderProperty_LinkObject();
void BSShaderProperty_SetMaterial(uint64_t, uint64_t, uint64_t);
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
uint64_t MemoryManager_GetThreadScrapHeap(uint64_t);
void ScrapHeap_Deallocate(uint64_t, uint64_t);

void BSWaterShaderProperty_LinkObject(int64_t self)

{
  uint64_t *pMaterial2;
  uint64_t threadScrapHeap;

  BSShaderProperty_LinkObject();
  pMaterial2 = *(uint64_t * *)&((fields::BSWaterShaderProperty *)self)->pMaterial;
  *(uint64_t *)&((fields::BSWaterShaderProperty *)self)->pMaterial = 0;
  BSShaderProperty_SetMaterial((uint64_t)(self),(uint64_t)(pMaterial2),(uint64_t)(0));
  if (pMaterial2 != (uint64_t *)0x0) {
    (*reinterpret_cast<const StoredCallback1*>(*pMaterial2))((uint64_t)(pMaterial2), (uint64_t)(0));
    if (MemoryManager_Instance_uiinitFence != 2) {
      MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
    }
    threadScrapHeap = MemoryManager_GetThreadScrapHeap((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)));
    ScrapHeap_Deallocate((uint64_t)(threadScrapHeap),(uint64_t)(pMaterial2));
  }
  return;
}
}   // namespace ns_BSWaterShaderProperty_LinkObject

// @f4 0x1428318f0  bsshader/shaders/BSWaterShaderProperty.cpp:76
// src: PC_PDB_2019 0x1428318f0

class BSWaterShaderProperty
{
public:
    virtual bool RegisterStreamables(NiStream& kStream);
};

extern bool BSShaderProperty_RegisterStreamables(BSWaterShaderProperty* property, NiStream& kStream);

// src: PC_PDB_2019 0x1428318f0
bool BSWaterShaderProperty::RegisterStreamables(NiStream& kStream)
{
    return BSShaderProperty_RegisterStreamables(this, kStream);
}

// @f4 0x142831900  bsshader/shaders/BSWaterShaderProperty.cpp:85
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t position;
};

// The file's stream sits at +0x3a0.  src: reasoned name
struct File {
    char unknown000[0x3a0];
    Stream* stream;
};

// A record with a 4-byte field at +0x70.  src: reasoned name
struct Record {
    char unknown000[0x70];
    uint32_t value;

    void BSWaterShaderProperty_SaveBinary(File* file);
};

void BSShaderProperty_SaveBinary(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::BSWaterShaderProperty_SaveBinary(File* file)
{
    BSShaderProperty_SaveBinary(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 4);
}

// @f4 0x142831950  bsshader/shaders/BSWaterShaderProperty.cpp:96
namespace ns_BSWaterShaderProperty_IsEqual {
class BSWaterShaderProperty;

bool BSWaterShaderProperty_IsEqual(const BSWaterShaderProperty*)
{
    return false;
}
}   // namespace ns_BSWaterShaderProperty_IsEqual

// @f4 0x142831960  bsshader/shaders/BSWaterShaderProperty.cpp:28
namespace ns_BSWaterShaderProperty_CreateObject {
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* BSWaterShaderProperty_ctor(void* obj);
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);

struct AutoTag {
    uint32_t prev;

    AutoTag(uint32_t v)
    {
        prev = etMemContextS;
        etMemContextS = v;
    }

    ~AutoTag()
    {
        etMemContextS = prev;
    }
};

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

// Allocates and constructs a 0xc0-byte object under TLS tag 0x3b.
// src: reasoned name
void* AllocWithTag()
{
    AutoTag guard(0x3b);
    void* obj = MemoryManager_Allocate(GetMemMgr(), 0xc0, 0, false);
    if (obj) {
        return BSWaterShaderProperty_ctor(obj);
    }
    return 0;
}
}   // namespace ns_BSWaterShaderProperty_CreateObject

// @f4 0x1428319f0  bsshader/shaders/BSWaterShaderProperty.cpp:101
void NiObjectNET_PostLinkObject();

void BSWaterShaderProperty_PostLinkObject(void)
{
    NiObjectNET_PostLinkObject();
    return;
}

// @f4 0x142831a80  bsshader/shaders/BSWaterShaderProperty.cpp:122
namespace ns_BSWaterShaderProperty_dtor {
struct RenderPassArray {
    uint64_t unk00;
};

void BSShaderProperty_RenderPassArray_Clear(RenderPassArray* handle) throw();
void BSTArrayBase_dtor(uint32_t* size) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();

struct WaterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Release() throw()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(&size);
        BSTArrayHeapAllocator_dtor(this);
    }
};

class BSShaderProperty_dtor_ {
public:
    virtual ~BSShaderProperty_dtor_() throw();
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
};

// src: RTTI (class name)
class BSWaterShaderProperty : public BSShaderProperty_dtor_ {
public:
    virtual ~BSWaterShaderProperty() throw();
    RenderPassArray first;
    RenderPassArray second;
    uint64_t unk98;
    uint64_t unkA0;
    WaterArray array;
};

BSWaterShaderProperty::~BSWaterShaderProperty() throw()
{
    array.Release();
    BSShaderProperty_RenderPassArray_Clear(&second);
    BSShaderProperty_RenderPassArray_Clear(&first);
}
}   // namespace ns_BSWaterShaderProperty_dtor

// @f4 0x142831b00  bsshader/shaders/BSWaterShaderProperty.cpp:130
namespace ns_BSWaterShaderProperty_QShader {
class BSWaterShaderProperty;

unsigned int BSWaterShaderProperty_QShader(const BSWaterShaderProperty*)
{
    return 10u;
}
}   // namespace ns_BSWaterShaderProperty_QShader

// @f4 0x142831b10  bsshader/shaders/BSWaterShaderProperty.cpp:285
namespace ns_BSWaterShaderProperty_GetRenderPasses {
// BSWaterShaderProperty, virtual function slot 43 (src: RTTI owner).
// Builds the water render pass list for one geometry and render mode.


struct BSRenderPass
{
    uint8_t pad00[0x4c];
    uint8_t passGroup;  // 4c

    void SetLights(uint8_t numLights, BSLight** lights);
};

struct BSShaderPropertyLightData
{
    uint32_t pad00;
    uint32_t lightCount;  // 04
    uint32_t frame;       // 08
};

struct BSFadeNode
{
    uint8_t pad000[0x140];
    BSShaderPropertyLightData kLightData;  // 140

    BSShaderPropertyLightData* GetLightData() { return this ? &kLightData : 0; }
};

struct WaterParams
{
    uint8_t pad000[0x162];
    uint8_t reflections;  // 162
};

struct BSShaderAccumulator
{
    uint8_t pad000[0x558];
    ShadowSceneNode* pActiveShadowSceneNode;  // 558
};

struct RenderPassArray
{
    BSRenderPass* head;
};

struct BSWaterShaderProperty
{
    uint8_t pad00[0x2c];
    uint32_t lastKey;            // 2c
    uint8_t pad30[0x08];
    RenderPassArray passes;     // 38
    uint8_t pad40[0x08];
    BSFadeNode* lightOwner;  // 48
    uint8_t pad50[0x08];
    WaterParams* params;         // 58
    uint32_t lightFrame;         // 60
    uint8_t pad64[0x0c];
    uint32_t flags;              // 70

    RenderPassArray* GetRenderPasses(BSGeometry* geometry, unsigned int renderMode, BSShaderAccumulator* accumulator);
};

extern uint8_t BSWaterShaderProperty_bEnabled;
extern uint8_t BSShaderAccumulator_bSimpleWaterMode;
extern bool BSWaterShader_bUnderWater;
extern uint8_t BSShaderManager_St_bInterior;
extern uint8_t BSShaderManager_St_ScreenSpaceReflectionsEnabled;
extern void* BSShaderManager_St_spClipVolumeGeom_m_pObject;
extern void* BSWaterShader_pInstance;

RenderPassArray* BSWaterShaderProperty_GetSimpleRenderPassArray(BSWaterShaderProperty* self, void* geometry, int renderMode, BSShaderAccumulator* accumulator);
uint64_t BSGeometry_GetVertexDesc(void* geometry);
void BSShaderProperty_ClearRenderPasses(BSWaterShaderProperty* self);
BSRenderPass* BSShaderProperty_RenderPassArray_Add(RenderPassArray* list, void* shader, BSWaterShaderProperty* property, void* geometry,
    uint32_t technique, uint8_t a5, void* a6, void* a7, void* a8, void* a9);
uint32_t BSShaderPropertyLightData_GetNumberofShadowLights(BSShaderPropertyLightData* data, BSWaterShaderProperty* property);
uint32_t BSShaderPropertyLightData_GetNumberofActiveLights(BSShaderPropertyLightData* data);
uint32_t BSShaderPropertyLightData_CreateActiveLightList(BSShaderPropertyLightData* data, BSLight** lights, uint32_t maxLights, void* context, uint8_t a4);

RenderPassArray* BSWaterShaderProperty::GetRenderPasses(BSGeometry* apGeom, unsigned int auiRenderMode, BSShaderAccumulator* apAccumulator)
{
    if (!BSWaterShaderProperty_bEnabled)
        return 0;
    if ((uint32_t)(auiRenderMode - 13) <= 4)
        return 0;
    if (BSShaderAccumulator_bSimpleWaterMode)
        return BSWaterShaderProperty_GetSimpleRenderPassArray(this, apGeom, auiRenderMode, apAccumulator);

    uint32_t f = flags;
    bool b20 = (f & 0x20) > 0;
    bool b40 = (f & 0x40) > 0;
    bool b80 = (f & 0x80) > 0;
    bool b04 = (f & 4) > 0;
    bool b02 = (f & 2) > 0;
    bool b01 = (f & 1) > 0;
    bool b200 = (f & 0x200) > 0;
    bool b100 = (f & 0x100) > 0;
    bool either = b100 | b200;
    bool hasF00 = (BSGeometry_GetVertexDesc(apGeom) & 0xf00) != 0;

    if (BSWaterShader_bUnderWater != b20)
    {
        BSShaderProperty_ClearRenderPasses(this);
        b20 = BSWaterShader_bUnderWater;
        if (b20)
            flags |= 0x20;
        else
            flags &= ~0x20u;
    }

    BSShaderPropertyLightData* data = lightOwner->GetLightData();
    uint32_t key = (auiRenderMode << 8) | (data ? data->lightCount : 0);
    if (!((passes.head && lightOwner->GetLightData()->frame < lightFrame && !(lightOwner->GetLightData()->lightCount > 0) && lastKey == key)))
    {
    lastKey = key;
    BSShaderProperty_ClearRenderPasses(this);

    uint32_t technique = 0;
    if (either)
        technique = 1;
    if (b01 || hasF00)
        technique |= 2;
    if (b40)
        technique |= 4;
    if (b80)
        technique |= 8;
    if (BSShaderManager_St_bInterior)
        technique |= 0x20;
    if (b01)
        technique |= 0x40;
    if (b200)
        technique |= 0x80;
    if (b20)
        technique |= 0x1800;
    else if (b04)
        technique |= 0x10;
    if (BSShaderManager_St_ScreenSpaceReflectionsEnabled && params && params->reflections)
        technique |= 0x200;
    uint32_t high = 0;
    if (b02)
    {
        technique = 0;
        if (b40)
        {
            technique = 4;
            if (BSShaderManager_St_ScreenSpaceReflectionsEnabled && params && params->reflections)
                technique = 0x204;
        }
        high = 8;
        if (BSShaderManager_St_spClipVolumeGeom_m_pObject)
            technique |= 0x400;
    }
    BSShaderProperty_RenderPassArray_Add(&passes, BSWaterShader_pInstance, this, apGeom, (high << 13) | technique, 0, 0, 0, 0, 0);

    if (BSShaderManager_St_ScreenSpaceReflectionsEnabled && !b20 && params && params->reflections)
    {
        uint32_t t;
        if (b02)
            t = 0x10200;
        else
            t = b01 ? 0x242 : 0x200;
        BSRenderPass* pass = BSShaderProperty_RenderPassArray_Add(&passes, BSWaterShader_pInstance, this, apGeom, t, 0, 0, 0, 0, 0);
        pass->passGroup = (b01 ? 1 : 0) + 14;
    }

    if (!b02)
    {
        uint32_t t;
        if (!b01)
        {
            t = 0x18000;
            if (either)
                t = 0x18001;
            if (b20)
                t |= 0x1000;
            t |= 0x10;
            BSRenderPass* pass = BSShaderProperty_RenderPassArray_Add(&passes, BSWaterShader_pInstance, this, apGeom, t, 0, 0, 0, 0, 0);
            pass->passGroup = 13;
            pass = BSShaderProperty_RenderPassArray_Add(&passes, BSWaterShader_pInstance, this, apGeom, 0x800, 0, 0, 0, 0, 0);
            pass->passGroup = 29;
            t = 0x12000;
        }
        else
            t = 0x14040;
        BSRenderPass* pass = BSShaderProperty_RenderPassArray_Add(&passes, BSWaterShader_pInstance, this, apGeom, t, 0, 0, 0, 0, 0);
        pass->passGroup = (b01 ? 0 : 1) + 27;
    }

    BSShaderPropertyLightData* lights = lightOwner->GetLightData();
    if (BSShaderPropertyLightData_GetNumberofShadowLights(lightOwner->GetLightData(), this) + BSShaderPropertyLightData_GetNumberofActiveLights(lights) != 0 && !b20)
    {
        BSLight* pplights[7];
        uint32_t count = BSShaderPropertyLightData_CreateActiveLightList(lightOwner->GetLightData(), pplights, 7, apAccumulator->pActiveShadowSceneNode, 0);
        uint32_t t = 0;
        if (either)
            t = 1;
        t |= 2;
        uint32_t n = count - 1;
        if (n > 7)
            n = 7;
        t |= n << 13;
        if (b01)
            t |= 0x40;
        BSRenderPass* pass = BSShaderProperty_RenderPassArray_Add(&passes, BSWaterShader_pInstance, this, apGeom, t, 0, 0, 0, 0, 0);
        pass->SetLights((uint8_t)count, pplights);
    }
    }
    return &passes;
}
}   // namespace ns_BSWaterShaderProperty_GetRenderPasses

// @f4 0x142832030  bsshader/shaders/BSWaterShaderProperty.cpp:515
namespace ns_BSWaterShaderProperty_GetRenderPasses_ShadowMapOrMask {
// src: modding community (BSRenderPass: its pass-group byte at +0x4C)
struct BloodSplatterRenderPass {
    uint8_t unk00[0x4c];
    uint8_t passGroup;  // 4C
};

// src: modding community (BSShaderProperty::RenderPassArray, the property's render-pass list)
struct BloodSplatterPassList {
    void* head;  // 00
};

class BSShader;
extern BSShader* BSWaterShader_pInstance;  // the water shader

void BSShaderProperty_RenderPassArray_Clear(BloodSplatterPassList* list);  // RenderPassArray::Clear
BloodSplatterRenderPass* BSShaderProperty_RenderPassArray_Add(BloodSplatterPassList* list, BSShader* shader, void* property, void* geometry,
                                       uint32_t technique, bool unk, void* light0, void* light1, void* light2, void* light3);  // RenderPassArray::EmplacePass

// src: reasoned layout from this function: a render pass, its technique at +0x48
struct WaterRenderPassView {
    uint8_t unk00[0x48];
    uint32_t technique;  // 48
};

extern bool BSWaterShaderProperty_bEnabled;  // water depth passes enabled

// src: RTTI (.?AVBSWaterShaderProperty@@, a BSShaderProperty); fields from this function
struct WaterShaderPropertyView {
    void* vtable;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    BloodSplatterPassList depthPasses;  // 90
};

// src: modding community (BSShaderProperty::GetDepthPasses(geometry, renderMode, accumulator), slot 44) and RTTI.
// For render mode 14 (with water depth passes enabled) keeps one pass of technique 0x10800 for the water shader and
// returns the list; other modes have none.
BloodSplatterPassList* GetDepthPasses(WaterShaderPropertyView* property, void* apGeom, uint32_t auiRenderMode, void* apAccumulator)
{
    if (auiRenderMode != 0xe || !BSWaterShaderProperty_bEnabled) {
        return 0;
    }
    WaterRenderPassView* first = static_cast<WaterRenderPassView*>(property->depthPasses.head);
    if (first && first->technique != 0x10800) {
        BSShaderProperty_RenderPassArray_Clear(&property->depthPasses);
    }
    if (!property->depthPasses.head) {
        BSShaderProperty_RenderPassArray_Add(&property->depthPasses, BSWaterShader_pInstance, property, apGeom, 0x10800, false, 0, 0, 0, 0);
    }
    return &property->depthPasses;
}
}   // namespace ns_BSWaterShaderProperty_GetRenderPasses_ShadowMapOrMask

// @f4 0x1428320f0  bsshader/shaders/BSWaterShaderProperty.cpp:550
namespace ns_BSWaterShaderProperty_GetRenderPasses_LocalMap {
extern char BSWaterShaderProperty_bEnabled;
extern void* BSWaterShader_pInstance;



struct BSWaterShaderProperty
{
    char pad00[0x88];
    BSRenderPass* kSimpleRenderPassArray;   // 0x88
};

void BSShaderProperty_RenderPassArray_Clear(BSRenderPass** slot, BSGeometry* geometry);
void BSShaderProperty_RenderPassArray_Add(BSRenderPass** slot, void* a, void* owner, BSGeometry* geometry, uint32_t key, bool b, void* c, void* d, void* e, void* f);

BSRenderPass** BSWaterShaderProperty_GetRenderPasses_LocalMap(BSWaterShaderProperty* self, BSGeometry* apGeom)
{
    if (!BSWaterShaderProperty_bEnabled)
        return 0;
    uint32_t key = 0;
    if ((uint8_t)(apGeom->uiVertexDesc >> 22) & 0x3c)
        key = 1;
    key |= 0x10002;
    if (self->kSimpleRenderPassArray && self->kSimpleRenderPassArray->uiPassEnum != key)
        BSShaderProperty_RenderPassArray_Clear(&self->kSimpleRenderPassArray, apGeom);
    if (!self->kSimpleRenderPassArray)
        BSShaderProperty_RenderPassArray_Add(&self->kSimpleRenderPassArray, BSWaterShader_pInstance, self, apGeom, key, false, 0, 0, 0, 0);
    return &self->kSimpleRenderPassArray;
}
}   // namespace ns_BSWaterShaderProperty_GetRenderPasses_LocalMap

// @f4 0x1428321d0  bsshader/shaders/BSWaterShaderProperty.cpp:220
namespace ns_BSWaterShaderProperty_GetDebugRenderPasses {
// src: PC_PDB_2019 0x1428321d0


struct TextureHeader {
    unsigned int uiBits0;
    unsigned int uiBits1;
};

struct Texture {
    void* pSRView;
    void* pTexture2D;
    void* pUAView;
    void* pStreamData;
    void* pRequestEventToWait;
    TextureHeader Header;
    unsigned int PendingRequests;
    unsigned int uiRefCount;
    unsigned int uiCreationFrame;
    unsigned char uiMinLOD;
    unsigned char uiDegradeLevel;
};

class NiTexture : public NiRefObject {
public:
    void* m_kName;
    unsigned int uiFlags;
    NiTexture* m_pkPrev;
    NiTexture* m_pkNext;
    void* spStream;
    Texture* pRendererTexture;
};


class BSShaderProperty;


class BSInstanceGroupPass;
class BSRenderPass {
public:
    char* pCommandBuffer;
    BSShader* pShader;
    BSShaderProperty* pShaderProperty;
    BSGeometry* pGeometry;
    BSInstanceGroupPass* pInstanceGroupPass;
    void* pDebrisInstanceGroupPass;
    BSLight** ppSceneLights;
    BSRenderPass* pNext;
    BSRenderPass* pPassGroupNext;
    unsigned int uiPassEnum;
    unsigned char eAccumulationHint;
    unsigned char ucExtraParam;
};


class BSWaterShaderMaterial : public BSShaderMaterial {
public:
    NiTexture* spStaticReflectionMap;
    NiTexture* spNormalMap01;
};

class BSShaderProperty : public NiObjectNET {
public:
    float fAlpha;
    int iLastRenderPassState;
    unsigned __int64 ulFlags;
    class RenderPassArray {
    public:
        BSRenderPass* pPassList;
        BSRenderPass* Add(BSShader* apShader, BSShaderProperty* apProperty, BSGeometry* apGeom, unsigned int auiPassEnum, unsigned char aucExtra, BSLight* apLight0, BSLight* apLight1, BSLight* apLight2, BSLight* apLight3);
    };
    RenderPassArray kRenderPassList;
    RenderPassArray kDebugRenderPassList;
    BSFadeNode* pFadeNode;
    BSEffectShaderData* pEffectData;
    BSShaderMaterial* pMaterial;
    unsigned int uiLastAccumTime;
    float fLODFade;
    unsigned int ClearRenderPassesLock;
};

extern BSShader* BSUtilityShader_pInstance;
extern int BSShaderManager_St_usDebugMode;

class BSWaterShaderProperty : public BSShaderProperty {
public:
    unsigned int uiWaterFlags;
    BSShaderProperty::RenderPassArray* GetDebugRenderPasses(BSGeometry* apGeom);
};

BSShaderProperty::RenderPassArray* BSWaterShaderProperty::GetDebugRenderPasses(BSGeometry* apGeom) {
    if ((uiWaterFlags & 2) > 0) {
        return 0;
    }
    unsigned int passEnum = 10;
    if ((uiWaterFlags & 0x100) > 0 || (uiWaterFlags & 0x200) > 0 || ((unsigned char)(apGeom->uiVertexDesc >> 22) & 0x3c) != 0) {
        passEnum = 11;
    }
    if (!kDebugRenderPassList.pPassList) {
        kDebugRenderPassList.Add(0, 0, 0, 0, 0, 0, 0, 0, 0);
    }
    BSRenderPass* pass = kDebugRenderPassList.pPassList;
    if (pass->pShader != BSUtilityShader_pInstance) {
        pass->pShader = BSUtilityShader_pInstance;
        pass->pShaderProperty = this;
        pass->uiPassEnum = passEnum | 0x20000;
        pass->pGeometry = apGeom;
        if (BSShaderManager_St_usDebugMode == 7) {
            pass->ucExtraParam = 0xff;
            NiTexture* tex = ((BSWaterShaderMaterial*)pMaterial)->spNormalMap01;
            if (tex) {
                NiPointer<NiTexture> ref(tex);
                pass->ucExtraParam = (int)((float)ref->pRendererTexture->uiDegradeLevel * 0.5f * 255.0f);
            }
        } else {
            pass->ucExtraParam = 0x80;
        }
    }
    return &kDebugRenderPassList;
}
}   // namespace ns_BSWaterShaderProperty_GetDebugRenderPasses

// @f4 0x142832300  bsshader/shaders/BSWaterShaderProperty.cpp:580
namespace ns_BSWaterShaderProperty_ForEachTexture {
struct TextureResource;

template <class T>
struct Ptr {
    T* object;
    operator T*() const { return object; }
    T* get() const { return object; }
};

class ForEachVisitor {
public:
    virtual void UnusedSlot0();
    virtual int Visit(TextureResource* texture);
};

struct WaterTextureSet {
    char reserved[0x40];
    Ptr<TextureResource> textures[3];
    TextureResource* Get(int i) const { return textures[i]; }
};

struct BSWaterShaderProperty {
    char reserved[0x58];
    WaterTextureSet* textureSet;
    WaterTextureSet* GetTextureSet() const { return textureSet; }
};
int BSWaterShaderProperty_ForEachTexture(BSWaterShaderProperty* property, ForEachVisitor* arVisitor)
{
    int result = 1;
    if (property->textureSet)
    {
        result = arVisitor->Visit(property->textureSet->textures[0]);
        if (result <= 0)
            return result;
        result = arVisitor->Visit(property->textureSet->textures[1]);
        if (result <= 0)
            return result;
        result = arVisitor->Visit(property->textureSet->textures[2]);
    }
    return result;
}
}   // namespace ns_BSWaterShaderProperty_ForEachTexture

// @f4 0x142832370  bsshader/shaders/BSWaterShaderProperty.cpp:611
namespace ns_BSWaterShaderProperty_GetSimpleRenderPassArray {
// BSWaterShaderProperty helper: builds the single simple water pass when the simple-water
// setting is on (tail callee of the slot 43 render pass builder).

struct BSRenderPass
{
    uint8_t pad00[0x48];
    uint32_t technique;  // 48
};

struct RenderPassArray
{
    BSRenderPass* pPassList;
};


struct BSWaterShaderProperty
{
    uint8_t pad00[0x70];
    uint32_t uiWaterFlags;               // 70
    uint8_t pad74[0x14];
    RenderPassArray kSimpleRenderPassArray;      // 88
    RenderPassArray* GetSimpleRenderPassArray(BSGeometry* geometry, int renderMode, void* accumulator);
};

extern void* BSWaterShader_pInstance;

void BSShaderProperty_RenderPassArray_Clear(RenderPassArray* list);
BSRenderPass* BSShaderProperty_RenderPassArray_Add(RenderPassArray* list, void* shader, BSWaterShaderProperty* property, BSGeometry* geometry,
    uint32_t technique, uint8_t a5, void* a6, void* a7, void* a8, void* a9);

RenderPassArray*BSWaterShaderProperty::GetSimpleRenderPassArray(BSGeometry* apGeometry, int renderMode, void* accumulator)
{
    uint32_t technique = 0;
    if ((uint8_t)(apGeometry->uiVertexDesc >> 22) & 0x3c)
        technique = 1;
    technique |= 0x10002;
    uint32_t f = uiWaterFlags;
    if ((f & 0x40) > 0)
        technique |= 4;
    if ((f & 0x2000) > 0)
        technique |= 0x100;
    RenderPassArray* list = &kSimpleRenderPassArray;
    BSRenderPass* head = list->pPassList;
    if (head && head->technique != technique)
        BSShaderProperty_RenderPassArray_Clear(list);
    if (!list->pPassList)
        BSShaderProperty_RenderPassArray_Add(list, BSWaterShader_pInstance, this, apGeometry, technique, 0, 0, 0, 0, 0);
    return list;
}
}   // namespace ns_BSWaterShaderProperty_GetSimpleRenderPassArray

// @f4 0x142832440  bsshader/shaders/BSWaterShaderProperty.cpp:636
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

void BSWaterShaderProperty_ClearUnusedMaterialValues(uint64_t self)
{
    const uint8_t value101 = *reinterpret_cast<const uint8_t*>(self + 0x70);
    const uint64_t value141 = *reinterpret_cast<const uint64_t*>(self + 0x58);
    if (!((value101 & 0x40) > 0)) {
        const uint64_t value231 = *reinterpret_cast<const uint64_t*>(value141 + 0x38);
        if (!(value231 == 0)) {
            *reinterpret_cast<uint64_t*>(value141 + 0x38) = 0;
            const uint32_t atomicValue401 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value231)->value));
            if (!(atomicValue401 != 0)) {
                const uint64_t value461 = *reinterpret_cast<const uint64_t*>(value231);
                reinterpret_cast<DispatchInterface_31*>(value231)->Invoke();
            }
        }
    }
    const uint32_t value521 = *reinterpret_cast<const uint32_t*>(self + 0x70);
    if (!((value521 & 0x1000) > 0)) {
        *reinterpret_cast<uint8_t*>(value141 + 0x160) = 0;
    }
}

// @f4 0x1428324c0  bsshader/shaders/BSWaterShaderProperty.cpp:654
namespace ns_BSWaterShaderProperty_DoClearRenderPasses {
struct BSWaterShaderProperty;

struct RenderPassArray
{
	char data[0x8];
};

struct Member90_Object
{
	char data[0x8];
};

struct BSWaterShaderProperty
{
	char pad00[0x88];
	RenderPassArray kSimpleRenderPassArray;
	Member90_Object kRainOcclusionMapRenderPassList;
};

void BSShaderProperty_RenderPassArray_Clear(void*);

void BSWaterShaderProperty_DoClearRenderPasses(BSWaterShaderProperty* apThis)
{
	BSShaderProperty_RenderPassArray_Clear(&apThis->kSimpleRenderPassArray);
	BSShaderProperty_RenderPassArray_Clear(&apThis->kRainOcclusionMapRenderPassList);
}
}   // namespace ns_BSWaterShaderProperty_DoClearRenderPasses

// @f4 0x1428324f0  bsshader/shaders/BSWaterShaderProperty.cpp:28
// Same code as 0x14019c020 (matched). Original name unknown.
void BSWaterShaderProperty_CreateObject();

void CreateNS_BSWaterShaderProperty_Create(void)
{
    BSWaterShaderProperty_CreateObject();
    return;
}

// @f4 0x142832500
namespace ns_BSWaterShaderProperty_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSWaterShaderProperty_dtor(void*, int);

void* BSWaterShaderProperty_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSWaterShaderProperty_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSWaterShaderProperty_scalar_deleting_dtor

// @f4 0x142832560  bsshader/shaders/BSWaterShaderProperty.h:149
namespace ns_BSWaterShaderProperty_GetMaterialType {
class BSWaterShaderProperty;

unsigned int BSWaterShaderProperty_GetMaterialType(const BSWaterShaderProperty*)
{
    return 3u;
}
}   // namespace ns_BSWaterShaderProperty_GetMaterialType

// @f4 0x142832570  bsshader/shaders/BSWaterShaderCommon.h:96
// A level clamped to at most 7, shifted into bits 13-15.
unsigned int BSWaterShaderUniqueFeatures_GetNumSpecularLightsMask(unsigned int a_level)
{
	if (a_level > 7)
		a_level = 7;
	return a_level << 13;
}

// @f4 0x142832580  bsshader/shaders/BSWaterShaderProperty.h:39
namespace ns_BSWaterShaderProperty_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSWaterShaderProperty_ms_RTTI;

class BSWaterShaderProperty {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSWaterShaderProperty::GetRTTI() const
{
    return &BSWaterShaderProperty_ms_RTTI;
}
}   // namespace ns_BSWaterShaderProperty_GetRTTI

// @f4 0x142832590  bsshader/shaders/BSWaterShaderCommon.h:87
// src: reasoned - transforms the argument
unsigned int BSWaterShaderUniqueFeatures_GetUniqueFeatureMask(unsigned int value)
{
    return value << 13;
}

// @f4 0x1428325a0  bsshader/shaders/BSWaterShaderMaterial.h:66
class NiTexture;
struct BSWaterShaderMaterial {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t spStaticReflectionMap;
    NiTexture* spNormalMap01;
    NiTexture* QNormalTexture01();
};

NiTexture* BSWaterShaderMaterial::QNormalTexture01() {
    return spNormalMap01;
}

// @f4 0x1428325b0  bsshader/shaders/BSWaterShaderProperty.h:131
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x162.  src: reasoned name
struct Part {
    char unknown000[0x162];
    bool flag;
};

// An object with an optional part at +0x58.  src: reasoned name
struct Owner {
    char unknown000[0x58];
    Part* part;

    bool BSWaterShaderProperty_QSSREnabled() const;
};

// The part's value, or the default when there is no part.
bool Owner::BSWaterShaderProperty_QSSREnabled() const
{
    return part ? part->flag : false;
}

// @f4 0x1428325d0  bsshader/shaders/BSWaterShaderProperty.h:123
namespace ns_BSWaterShaderProperty_QWaterShaderMaterial {
class BSWaterShaderMaterial;
class BSShaderMaterial;
struct BSWaterShaderProperty {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_kName;
    uint64_t m_spControllers;
    uint64_t pExtra;
    uint64_t unk28;
    uint64_t ulFlags;
    uint64_t kRenderPassList;
    uint64_t kDebugRenderPassList;
    uint64_t pFadeNode;
    uint64_t pEffectData;
    BSShaderMaterial* pMaterial;
    void* QWaterShaderMaterial();
};

void* BSWaterShaderProperty::QWaterShaderMaterial() {
    return pMaterial;
}
}   // namespace ns_BSWaterShaderProperty_QWaterShaderMaterial

// @f4 0x142b4bbe0  bsshader/shaders/BSWaterShaderProperty.cpp:21
extern int NiColorA_WHITE;
extern int NiColorA_WHITE_g;
extern int NiColorA_WHITE_b;
extern int NiColorA_WHITE_a;
extern int BSWaterShaderProperty_WaterColorMult;
extern int BSWaterShaderProperty_WaterColorMult_g;
extern int BSWaterShaderProperty_WaterColorMult_b;
extern int BSWaterShaderProperty_WaterColorMult_a;

int init_BSWaterShaderProperty_WaterColorMult()
{
    BSWaterShaderProperty_WaterColorMult = NiColorA_WHITE;
    BSWaterShaderProperty_WaterColorMult_g = NiColorA_WHITE_g;
    BSWaterShaderProperty_WaterColorMult_b = NiColorA_WHITE_b;
    BSWaterShaderProperty_WaterColorMult_a = NiColorA_WHITE_a;
    return NiColorA_WHITE_a;
}

// @f4 0x142b4bc20  bsshader/shaders/BSWaterShaderProperty.cpp:23
namespace ns_init_BSWaterShaderProperty_bForceLowDetailWater {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BSWaterShaderProperty_bForceLowDetailWater;   // INISetting "bForceLowDetailWater:Water"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BSWaterShaderProperty_bForceLowDetailWater();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bForceLowDetailWater:Water": registers it with the INISettingCollection.
// src: STRING "bForceLowDetailWater:Water" (the key of the setting at BSWaterShaderProperty_bForceLowDetailWater)
void InitINISetting_bForceLowDetailWater_Water()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BSWaterShaderProperty_bForceLowDetailWater);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_BSWaterShaderProperty_bForceLowDetailWater);
}
}   // namespace ns_init_BSWaterShaderProperty_bForceLowDetailWater

// @f4 0x142b4bc80  bsshader/shaders/BSWaterShaderProperty.cpp:106
namespace ns_init_BSWaterShaderProperty_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSWaterShaderProperty_ms_RTTI;
extern TypeInfo BSShaderProperty_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSWaterShaderProperty type by name.  src: STRING "BSWaterShaderProperty"
void init_BSWaterShaderProperty_ms_RTTI()
{
    NiRTTI_ctor(&BSWaterShaderProperty_ms_RTTI, "BSWaterShaderProperty", &BSShaderProperty_ms_RTTI);
}
}   // namespace ns_init_BSWaterShaderProperty_ms_RTTI

// @f4 0x142c093b0


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* BSWaterShaderProperty_bForceLowDetailWater;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bForceLowDetailWater:Water" (the key of the setting at BSWaterShaderProperty_bForceLowDetailWater)
void DestroyINISetting_bForceLowDetailWater_Water()
{
	BSWaterShaderProperty_bForceLowDetailWater = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&BSWaterShaderProperty_bForceLowDetailWater));
	Setting_dtor(&BSWaterShaderProperty_bForceLowDetailWater);
}
