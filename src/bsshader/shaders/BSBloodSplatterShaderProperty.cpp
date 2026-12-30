// Functions of bsshader/shaders/BSBloodSplatterShaderProperty in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <stdint.h>
#include "NiRefObject.h"
#include "BSTArray.h"
#include "NiPointer.h"
#include "enums/BSGraphics.h"

// @f4 0x1428326d0  bsshader/shaders/BSBloodSplatterShaderProperty.cpp:67
namespace ns_BSBloodSplatterShaderProperty_CopyMembers {
class NiCloningProcess;


class NiSourceTexture : public NiRefObject {
};


class BSShaderProperty {
public:
    void CopyMembers(BSShaderProperty* apDest, NiCloningProcess& arProcess);
    unsigned char pad00[0x70];
};

class BSBloodSplatterShaderProperty : public BSShaderProperty {
public:
    void CopyMembers(BSBloodSplatterShaderProperty* apDest, NiCloningProcess& arProcess);

    NiPointer<NiSourceTexture> spBloodTextures[3];
    uint32_t uiTextureType;
};

// src: PC_PDB_2019 0x1428326d0
void BSBloodSplatterShaderProperty::CopyMembers(BSBloodSplatterShaderProperty* pDest, NiCloningProcess& arCloneData)
{
    BSShaderProperty::CopyMembers(pDest, arCloneData);
    for (int i = 0; i < 3; ++i)
        pDest->spBloodTextures[i] = spBloodTextures[i];
    pDest->uiTextureType = uiTextureType;
}
}   // namespace ns_BSBloodSplatterShaderProperty_CopyMembers

// @f4 0x142832760  bsshader/shaders/BSBloodSplatterShaderProperty.cpp:84
namespace ns_BSBloodSplatterShaderProperty_ctor {
struct BSBloodSplatterShaderProperty
{
	void** pVtable;
	char pad08[0x68];
	unsigned __int64 u70;
	unsigned __int64 u78;
	unsigned __int64 u80;
	unsigned int eTextureClampMode;
	char pad8c[0x4];
	unsigned __int64 pfFadeAlpha;
};
extern void* BSBloodSplatterShaderProperty_vftable[];
void BSShaderProperty_ctor(BSBloodSplatterShaderProperty* apThis);

BSBloodSplatterShaderProperty* BSBloodSplatterShaderProperty_ctor(BSBloodSplatterShaderProperty* apThis)
{
	BSShaderProperty_ctor(apThis);
	apThis->pVtable = BSBloodSplatterShaderProperty_vftable;
	apThis->u70 = 0;
	apThis->u78 = 0;
	apThis->u80 = 0;
	apThis->eTextureClampMode = BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T;
	apThis->pfFadeAlpha = 0;
	return apThis;
}
}   // namespace ns_BSBloodSplatterShaderProperty_ctor

// @f4 0x142832850  bsshader/shaders/BSBloodSplatterShaderProperty.cpp:105
class BSBloodSplatterShaderProperty;

unsigned int BSBloodSplatterShaderProperty_QShader(const BSBloodSplatterShaderProperty*)
{
    return 9u;
}

// @f4 0x142832860  bsshader/shaders/BSBloodSplatterShaderProperty.cpp:120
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
extern BSShader* BSBloodSplatterShader_pInstance;  // the blood-splatter shader

void BSShaderProperty_RenderPassArray_Clear(BloodSplatterPassList* list);  // RenderPassArray::Clear
BloodSplatterRenderPass* BSShaderProperty_RenderPassArray_Add(BloodSplatterPassList* list, BSShader* shader, void* property, void* geometry,
                                       uint32_t technique, bool unk, void* light0, void* light1, void* light2, void* light3);  // RenderPassArray::EmplacePass

// src: RTTI (.?AVBSBloodSplatterShaderProperty@@, a BSShaderProperty); fields from this function
struct BloodSplatterShaderPropertyView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    uint32_t unk28;
    uint32_t lastRenderPassState;     // 2C
    void* unk30;
    BloodSplatterPassList renderPasses;  // 38
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;                      // 80 (when set, the pass uses technique 1)
};

// src: modding community (BSShaderProperty::GetRenderPasses(geometry, renderMode, accumulator), slot 43) and RTTI.
// Rebuilds the single blood-splatter pass when the render mode changed, then returns the pass list.
BloodSplatterPassList* GetRenderPasses(BloodSplatterShaderPropertyView* property, void* geometry, uint32_t renderMode, void* accumulator)
{
    uint32_t state = renderMode << 8;
    if (property->lastRenderPassState != state) {
        BSShaderProperty_RenderPassArray_Clear(&property->renderPasses);
        BloodSplatterRenderPass* pass = BSShaderProperty_RenderPassArray_Add(&property->renderPasses, BSBloodSplatterShader_pInstance, property, geometry,
                                                      property->unk80 != 0, false, 0, 0, 0, 0);
        pass->passGroup = 0x13;
        property->lastRenderPassState = state;
    }
    return &property->renderPasses;
}

// @f4 0x142832910  bsshader/shaders/BSBloodSplatterShaderProperty.cpp:158
namespace ns_BSBloodSplatterShaderProperty_ForEachTexture {
struct BloodSplatterTexture;

struct ForEachVisitor {
    virtual void Slot0();
    virtual int Visit(BloodSplatterTexture* texture);
};

struct BSBloodSplatterShaderProperty {
    char unknown[0x70];
    BloodSplatterTexture* textures[3];

    int ForEachTexture(ForEachVisitor* visitor);
};

int BSBloodSplatterShaderProperty::ForEachTexture(ForEachVisitor* arVisitor)
{
    unsigned index = 0;
    BloodSplatterTexture* const* texture = textures;
    int result;
    do {
        result = arVisitor->Visit(*texture);
        if (result <= 0) {
            break;
        }
        ++index;
        ++texture;
    } while (index < 3);
    return result;
}
}   // namespace ns_BSBloodSplatterShaderProperty_ForEachTexture

// @f4 0x142832970  bsshader/shaders/BSBloodSplatterShaderProperty.cpp:179
uint64_t BSShaderManager_GetTexture(uint64_t, uint8_t, uint64_t, uint32_t, uint8_t, uint8_t);

void BSBloodSplatterShaderProperty_LoadTexture(uint64_t self, uint64_t auiIndex, uint64_t apFilename)
{
    BSShaderManager_GetTexture(apFilename, 1, (self + 0x70) + (static_cast<uint64_t>(static_cast<uint32_t>(auiIndex)) * 8), 0, 0, 0);
}

// @f4 0x1428329b0  bsshader/shaders/BSBloodSplatterShaderProperty.cpp:190
namespace ns_BSBloodSplatterShaderProperty_SetFadeSourceRecurse {
struct Type;extern Type BSBloodSplatterShaderProperty_ms_RTTI;struct Object;struct Node;
struct Property{virtual void slot0();virtual void DeleteThis();virtual Type* GetType();unsigned long long unk008; unsigned long long unk010; unsigned long long unk018; unsigned long long unk020; unsigned long long unk028; unsigned long long unk030; unsigned long long unk038; unsigned long long unk040; unsigned long long unk048; unsigned long long unk050; unsigned long long unk058; unsigned long long unk060; unsigned long long unk068; unsigned long long unk070; unsigned long long unk078; unsigned long long unk080; unsigned long long unk088;void* value;};
struct Object{virtual void slot0();virtual void DeleteThis();virtual Type* GetType();virtual void slot3();virtual Node* AsNode();virtual void IsSwitchNode();virtual void IsFadeNode();virtual void IsMultiBoundNode();virtual Object* AsGeometry();unsigned long long unk008; unsigned long long unk010; unsigned long long unk018; unsigned long long unk020; unsigned long long unk028; unsigned long long unk030; unsigned long long unk038; unsigned long long unk040; unsigned long long unk048; unsigned long long unk050; unsigned long long unk058; unsigned long long unk060; unsigned long long unk068; unsigned long long unk070; unsigned long long unk078; unsigned long long unk080; unsigned long long unk088; unsigned long long unk090; unsigned long long unk098; unsigned long long unk0a0; unsigned long long unk0a8; unsigned long long unk0b0; unsigned long long unk0b8; unsigned long long unk0c0; unsigned long long unk0c8; unsigned long long unk0d0; unsigned long long unk0d8; unsigned long long unk0e0; unsigned long long unk0e8; unsigned long long unk0f0; unsigned long long unk0f8; unsigned long long unk100; unsigned long long unk108; unsigned long long unk110; unsigned long long unk118; unsigned long long unk120; unsigned long long unk128; unsigned long long unk130;Property* property;};
struct Node{unsigned long long unk000; unsigned long long unk008; unsigned long long unk010; unsigned long long unk018; unsigned long long unk020; unsigned long long unk028; unsigned long long unk030; unsigned long long unk038; unsigned long long unk040; unsigned long long unk048; unsigned long long unk050; unsigned long long unk058; unsigned long long unk060; unsigned long long unk068; unsigned long long unk070; unsigned long long unk078; unsigned long long unk080; unsigned long long unk088; unsigned long long unk090; unsigned long long unk098; unsigned long long unk0a0; unsigned long long unk0a8; unsigned long long unk0b0; unsigned long long unk0b8; unsigned long long unk0c0; unsigned long long unk0c8; unsigned long long unk0d0; unsigned long long unk0d8; unsigned long long unk0e0; unsigned long long unk0e8; unsigned long long unk0f0; unsigned long long unk0f8; unsigned long long unk100; unsigned long long unk108; unsigned long long unk110; unsigned long long unk118; unsigned long long unk120;Object** children;unsigned short capacity,count;};
void BSBloodSplatterShaderProperty_SetFadeSourceRecurse(Object* apObject,void* apfAlphaSource){
 if(!apObject)return;
 if(apObject->AsGeometry()){
  Property* property=apObject->property;
  if(property&&property->GetType()==&BSBloodSplatterShaderProperty_ms_RTTI)property->value=apfAlphaSource;
 }else{
  Node* node=apObject->AsNode();
  if(node){unsigned count=node->count;for(unsigned i=0;i<count;++i){Object* child=node->children[i];if(child)BSBloodSplatterShaderProperty_SetFadeSourceRecurse(child,apfAlphaSource);}}
 }
}
}   // namespace ns_BSBloodSplatterShaderProperty_SetFadeSourceRecurse

// @f4 0x142832a80
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSBloodSplatterShaderProperty_dtor(void*, int);

void* BSBloodSplatterShaderProperty_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSBloodSplatterShaderProperty_dtor(apArg1, apArg2);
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

// @f4 0x142832ae0  bsshader/shaders/BSBloodSplatterShaderProperty.h:46
struct UnkObject {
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    void* unk70;
};

void* BSBloodSplatterShaderProperty_GetBaseTexture(UnkObject* self) {
    return self->unk70;
}

// @f4 0x142832af0  bsshader/shaders/BSBloodSplatterShaderProperty.h:32
namespace ns_BSBloodSplatterShaderProperty_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSBloodSplatterShaderProperty_ms_RTTI;

class BSBloodSplatterShaderProperty {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSBloodSplatterShaderProperty::GetRTTI() const
{
    return &BSBloodSplatterShaderProperty_ms_RTTI;
}
}   // namespace ns_BSBloodSplatterShaderProperty_GetRTTI

// @f4 0x142832b00  bsshader/shaders/BSBloodSplatterShaderProperty.h:83
namespace ns_BSBloodSplatterShaderProperty_QTexture {
class NiTexture;
struct BSBloodSplatterShaderProperty
{
    void* BSBloodSplatterShaderProperty_QTexture(uint32_t index) const;

    uint8_t unk00[0x70];
    void* items[1]; // 0x70
};

// Returns the item at the index.
void* BSBloodSplatterShaderProperty::BSBloodSplatterShaderProperty_QTexture(uint32_t auiIndex) const
{
    return items[auiIndex];
}
}   // namespace ns_BSBloodSplatterShaderProperty_QTexture

// @f4 0x142832b10  bsshader/shaders/BSBloodSplatterShaderProperty.h:99
struct Obj {
    char m_pad_0x0[0x90];
    void* m_value;
};

void BSBloodSplatterShaderProperty_SetAlphaSource(Obj* self, void* v) { self->m_value = v; }

// @f4 0x142b4bca0  bsshader/shaders/BSBloodSplatterShaderProperty.cpp:22
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSBloodSplatterShaderProperty_ms_RTTI;
extern TypeInfo BSShaderProperty_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSBloodSplatterShaderProperty type by name.  src: STRING "BSBloodSplatterShaderProperty"
void init_BSBloodSplatterShaderProperty_ms_RTTI()
{
    NiRTTI_ctor(&BSBloodSplatterShaderProperty_ms_RTTI, "BSBloodSplatterShaderProperty", &BSShaderProperty_ms_RTTI);
}
