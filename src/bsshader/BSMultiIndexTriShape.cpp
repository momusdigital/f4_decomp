// Functions of bsshader/BSMultiIndexTriShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>
#include "types/BSFadeNode.h"

// @f4 0x1428bde10  bsshader/BSMultiIndexTriShape.cpp:40
namespace ns_BSMultiIndexTriShape_CopyMembers {
struct BSMultiIndexTriShape;
struct Pool;
extern Pool BSGraphics_gRenderer;

void BSTriShape_CopyMembers(BSMultiIndexTriShape* self, BSMultiIndexTriShape* dest);
void BSGraphics_Renderer_IncRef_IndexBuffer(Pool* pool, void* handle);
void BSGraphics_Renderer_DecRef_IndexBuffer(Pool* pool, void* handle);

struct BSMultiIndexTriShape
{
    char pad00[0x170];
    void* pAltIndexBuffer;               // 0x170
    char pad178[0x54];
    uint32_t fMaterialParams_r;
    uint32_t fMaterialParams_g;
    uint32_t fMaterialParams_b;
    uint32_t fMaterialParams_a;

    void BSMultiIndexTriShape_CopyMembers(BSMultiIndexTriShape* dest);
};

void BSMultiIndexTriShape::BSMultiIndexTriShape_CopyMembers(BSMultiIndexTriShape* pkDest)
{
    BSTriShape_CopyMembers(this, pkDest);
    if (pkDest->pAltIndexBuffer)
        BSGraphics_Renderer_DecRef_IndexBuffer(&BSGraphics_gRenderer, pkDest->pAltIndexBuffer);
    if (pAltIndexBuffer)
        BSGraphics_Renderer_IncRef_IndexBuffer(&BSGraphics_gRenderer, pAltIndexBuffer);
    pkDest->pAltIndexBuffer = pAltIndexBuffer;
    pkDest->fMaterialParams_r = fMaterialParams_r;
    pkDest->fMaterialParams_g = fMaterialParams_g;
    pkDest->fMaterialParams_b = fMaterialParams_b;
    pkDest->fMaterialParams_a = fMaterialParams_a;
}
}   // namespace ns_BSMultiIndexTriShape_CopyMembers

// @f4 0x1428be020  bsshader/BSMultiIndexTriShape.cpp:94
namespace ns_BSMultiIndexTriShape_ctor {
// src: PC_PDB_2019 0x1428be020 (declaration types; members are read and written at byte offsets)

extern uint8_t BSMultiIndexTriShape_vftable[];
void BSTriShape_ctor(uint8_t*);

uint64_t BSMultiIndexTriShape_ctor(uint64_t self)
{
    uint64_t t0;
    int32_t interlockedDecrement;
    BSTriShape_ctor((uint8_t*)self);
    *(uint64_t*)((uint8_t*)(uint8_t*)self) = (uint64_t)BSMultiIndexTriShape_vftable;
    *(uint64_t*)((uint8_t*)(uint8_t*)self + 0x170) = (uint64_t)0;
    *(uint32_t*)((uint8_t*)(uint8_t*)self + 0x178) = 0;
    ((uint64_t*)((uint8_t*)(uint8_t*)self + 0x1c0))[0] = (uint64_t)0;
    *(uint8_t*)((uint8_t*)(uint8_t*)self + 0x1c8) = (uint8_t)0x0;
    *(uint64_t*)((uint8_t*)(uint8_t*)self + 0x1cc) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)(uint8_t*)self + 0x1d4) = (uint64_t)0;
    ((uint64_t*)((uint8_t*)(uint8_t*)self + 0x1dc))[0] = (uint64_t)0;
    t0 = *(uint64_t*)((uint8_t*)(uint8_t*)self + 0x1c0);
    if ((t0 != (uint64_t)0)) {
        *(uint64_t*)((uint8_t*)(uint8_t*)self + 0x1c0) = (uint64_t)0;
        interlockedDecrement = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t0 + 0x8));
        if ((interlockedDecrement == 0)) {
            ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t0) + 0x8))();
        }
    }
    *(uint8_t*)((uint8_t*)(uint8_t*)self + 0x158) = (uint8_t)0x7;
    return self;
}
}   // namespace ns_BSMultiIndexTriShape_ctor

// @f4 0x1428be0a0  bsshader/BSMultiIndexTriShape.cpp:107
namespace ns_BSMultiIndexTriShape_dtor {
extern "C" void* BSMultiIndexTriShape_vftable;
extern "C" char BSGraphics_gRenderer;
extern "C" void BSGraphics_Renderer_DecRef_IndexBuffer(void* a, void* b);
extern "C" void BSTriShape_dtor(void* self);

struct BSShaderProperty {
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;
};

struct BSMultiIndexTriShape {
    void* vtable;
    uint8_t unk08[0x168];
    void* pAltIndexBuffer;
    uint8_t unk178[0x48];
    BSShaderProperty* spAdditionalShaderProperty;
};

extern "C" void BSMultiIndexTriShape_dtor(BSMultiIndexTriShape* self)
{
    void* p = self->pAltIndexBuffer;
    self->vtable = &BSMultiIndexTriShape_vftable;
    if (p != nullptr) {
        BSGraphics_Renderer_DecRef_IndexBuffer(&BSGraphics_gRenderer, p);
        self->pAltIndexBuffer = nullptr;
    }
    BSShaderProperty* ref = self->spAdditionalShaderProperty;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            ref->DeleteThis();
        }
    }
    BSTriShape_dtor(self);
}
}   // namespace ns_BSMultiIndexTriShape_dtor

// @f4 0x1428be110  bsshader/BSMultiIndexTriShape.cpp:184
namespace ns_BSMultiIndexTriShape_AddAdditionalTriList {
struct Pool { char pad[8]; };
extern Pool BSGraphics_gRenderer;
void BSGraphics_Renderer_IncRef_IndexBuffer(Pool* pool, void* obj);
void BSGraphics_Renderer_DecRef_IndexBuffer(Pool* pool, void* obj);

struct BSMultiIndexTriShape {
    char pad[0x170];
    void* pAltIndexBuffer;
    uint32_t uiAltPrimCount;
    void AddAdditionalTriList(uint32_t value, void* object);
};

void BSMultiIndexTriShape::AddAdditionalTriList(uint32_t aiPrimitiveCount, void* apIndexBuffer)
{
    if (pAltIndexBuffer)
        BSGraphics_Renderer_DecRef_IndexBuffer(&BSGraphics_gRenderer, pAltIndexBuffer);
    BSGraphics_Renderer_IncRef_IndexBuffer(&BSGraphics_gRenderer, apIndexBuffer);
    uiAltPrimCount = aiPrimitiveCount;
    pAltIndexBuffer = apIndexBuffer;
}
}   // namespace ns_BSMultiIndexTriShape_AddAdditionalTriList

// @f4 0x1428be180  bsshader/BSMultiIndexTriShape.cpp:122
namespace ns_BSMultiIndexTriShape_RemoveAdditionalTriList {
extern char BSGraphics_gRenderer[];
struct BSMultiIndexTriShape {
    char pad00[0x170];
    void* pAltIndexBuffer;  // 170
    void RemoveAdditionalTriList();
};
void BSGraphics_Renderer_DecRef_IndexBuffer(void* table, void* entry);

// Removes the object's entry (+0x170) from the table at 0x1461e0900 and clears it.
void BSMultiIndexTriShape::RemoveAdditionalTriList()
{
    if (pAltIndexBuffer) {
        BSGraphics_Renderer_DecRef_IndexBuffer(BSGraphics_gRenderer, pAltIndexBuffer);
        pAltIndexBuffer = 0;
    }
}
}   // namespace ns_BSMultiIndexTriShape_RemoveAdditionalTriList

// @f4 0x1428be1c0  bsshader/BSMultiIndexTriShape.cpp:136
namespace ns_BSMultiIndexTriShape_CloneAdditionalShaderProperty {
struct BSShaderProperty;
struct BSLightingShaderProperty;
struct BSMultiIndexTriShape;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct NiRefObject;
struct Object9;

struct BSShaderProperty
{
    virtual void vf0();
    virtual void DeleteThis();
    virtual void* GetRTTI(BSShaderProperty*);
};

struct BSLightingShaderProperty
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void* vf42(void*);
    int m8; // +0x8
    uint8_t padc[0x4c];
    Object6* m58; // +0x58
};

struct BSMultiIndexTriShape
{
    uint8_t pad0[0x138];
    Object4* m138; // +0x138
    uint8_t pad140[0x80];
    Object9* spAdditionalShaderProperty; // +0x1c0
    void CloneAdditionalShaderProperty(BSShaderProperty* apArg2);
};

struct Object4
{
    virtual void vf0();
    virtual void DeleteThis();
    virtual void* GetRTTI();
    uint8_t pad8[0x28];
    unsigned __int64 m30; // +0x30
    uint8_t pad38[0x20];
    Object5* m58; // +0x58
};

struct Object5
{
    uint8_t pad0[0x50];
    Object7* m50; // +0x50
};

struct Object6
{
    uint8_t pad0[0x50];
    NiRefObject* m50; // +0x50
};

struct Object7
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis(void*);
    int m_uiRefCount; // +0x8
};

struct Object9
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};


extern unsigned char BSLightingShaderProperty_ms_RTTI[];
BSLightingShaderProperty* NiObject_Clone(BSShaderProperty*);
void* BSShaderProperty_SetFlag(BSLightingShaderProperty*, int, bool);
void* BSShaderProperty_SetMaterial(BSLightingShaderProperty*, void*, unsigned char);

void BSMultiIndexTriShape::CloneAdditionalShaderProperty(BSShaderProperty* apArg2)
{
    if (apArg2 != 0)
    {
        void* result = apArg2->GetRTTI(apArg2);
        void* value16 = apArg2;
        if (result == BSLightingShaderProperty_ms_RTTI)
        {
            BSLightingShaderProperty* result2 = NiObject_Clone(apArg2);
            BSShaderProperty_SetMaterial(result2, result2->m58, 1);
            void* value12 = apArg2;
            if (m138 != 0)
            {
                void* result4 = m138->GetRTTI();
                void* value11 = apArg2;
                if (result4 == BSLightingShaderProperty_ms_RTTI)
                {
                    Object4* value5 = m138;
                    BSShaderProperty_SetFlag(result2, 0x25, ((unsigned __int64)(m138->m30 & 0x2000000000) > 0));
                    if (value5->m58->m50 != 0 && result2->m58->m50 != (void*)value5->m58->m50)
                    {
                        Object6* value7 = result2->m58;
                        void* value8 = value5->m58->m50;
                        NiRefObject* value9 = result2->m58->m50;
                        _InterlockedIncrement((long*)&value5->m58->m50->m8);
                        value7->m50 = (NiRefObject*)value8;
                        if (value9 != 0)
                        {
                            long count0 = _InterlockedDecrement((long*)&value9->m_uiRefCount);
                            if (count0 == 0)
                            {
                                value9->DeleteThis(value8);
                            }
                        }
                    }
                    value11 = value5;
                }
                value12 = value11;
            }
            result2->vf42(this);
            if (spAdditionalShaderProperty != (void*)result2)
            {
                Object9* value14 = spAdditionalShaderProperty;
                _InterlockedIncrement((long*)&result2->m8);
                spAdditionalShaderProperty = (Object9*)result2;
                if (value14 != 0)
                {
                    if (_InterlockedDecrement((long*)&value14->m_uiRefCount) == 0)
                    {
                        value14->DeleteThis();
                    }
                }
            }
            value16 = value12;
        }
    }
}
}   // namespace ns_BSMultiIndexTriShape_CloneAdditionalShaderProperty

// @f4 0x1428be2e0  bsshader/BSMultiIndexTriShape.cpp:114
namespace ns_BSMultiIndexTriShape_IsMultiIndexTriShape {
class BSMultiIndexTriShape;

BSMultiIndexTriShape* BSMultiIndexTriShape_IsMultiIndexTriShape(BSMultiIndexTriShape* self)
{
    return self;
}
}   // namespace ns_BSMultiIndexTriShape_IsMultiIndexTriShape

// @f4 0x1428be2f0  bsshader/BSMultiIndexTriShape.cpp:203
namespace ns_BSMultiIndexTriShape_SetAdditionalShaderProperty {
// A reference-counted object that frees itself.  src: reasoned name
struct BSShaderProperty {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x1c0.  src: reasoned name
struct BSMultiIndexTriShape {
    char unknown000[0x1c0];
    BSShaderProperty* spAdditionalShaderProperty;

    void BSMultiIndexTriShape_SetAdditionalShaderProperty(BSShaderProperty* other);
};

// Takes a reference to the new object and releases the old one.
void BSMultiIndexTriShape::BSMultiIndexTriShape_SetAdditionalShaderProperty(BSShaderProperty* apProperty)
{
    BSShaderProperty* old = spAdditionalShaderProperty;
    if (old != apProperty) {
        if (apProperty)
            _InterlockedIncrement(&apProperty->refCount);
        spAdditionalShaderProperty = apProperty;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace ns_BSMultiIndexTriShape_SetAdditionalShaderProperty

// @f4 0x1428be330  bsshader/BSMultiIndexTriShape.cpp:211
namespace ns_BSMultiIndexTriShape_SetFadeNode {
// The part's setting at +0x48.  src: reasoned name
struct BSShaderProperty {
    char unknown000[0x48];
    void* setting;
};

// An object with an optional part at +0x1c0.  src: reasoned name
struct BSMultiIndexTriShape {
    char unknown000[0x1c0];
    BSShaderProperty* spAdditionalShaderProperty;

    void BSMultiIndexTriShape_SetFadeNode(BSFadeNode* value);
};

// Sets the part's setting, if there is a part.
void BSMultiIndexTriShape::BSMultiIndexTriShape_SetFadeNode(BSFadeNode* apFadeNode)
{
    if (spAdditionalShaderProperty)
        spAdditionalShaderProperty->setting = apFadeNode;
}
}   // namespace ns_BSMultiIndexTriShape_SetFadeNode

// @f4 0x1428be350  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BSMultiIndexTriShape_lambda_5712a090_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1428be360  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool BSMultiIndexTriShape_lambda_5712a090_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x1428be3f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSMultiIndexTriShape_lambda_201c0a4f_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BSMultiIndexTriShape_lambda_201c0a4f_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_BSMultiIndexTriShape_lambda_201c0a4f_operator_call

// @f4 0x1428be410  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSMultiIndexTriShape_lambda_201c0a4f_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool BSMultiIndexTriShape_lambda_201c0a4f_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
	return true;
}
}   // namespace ns_BSMultiIndexTriShape_lambda_201c0a4f_helper_func_cdecl

// @f4 0x1428be470  gamebryo/corelibs/nimain/nismartpointer.h:155
struct RefCounted
{
    virtual ~RefCounted();
    virtual void DeleteThis();
    long references;
};

struct ResourcePointer
{
    RefCounted* resource;

    ResourcePointer& NiPointer_BSShaderProperty_operator_assign(RefCounted* replacement);
};

ResourcePointer& ResourcePointer::NiPointer_BSShaderProperty_operator_assign(RefCounted* replacement)
{
    RefCounted* previous = resource;
    if (previous != replacement)
    {
        if (replacement)
            _InterlockedIncrement(&replacement->references);
        resource = replacement;
        if (previous && _InterlockedDecrement(&previous->references) == 0)
            previous->DeleteThis();
    }
    return *this;
}

// @f4 0x1428be4b0
namespace ns_BSMultiIndexTriShape_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;struct Allocator{void MemoryManager_UpdateInitState(int*);void MemoryManager_Deallocate(void*,bool);};extern Allocator MemoryManager_Instance_cbuffer;extern void* BSMultiIndexTriShape_vftable[];struct Manager{void BSGraphics_Renderer_DecRef_IndexBuffer(void*);};extern Manager BSGraphics_gRenderer;struct NiRefObject{virtual void v0();virtual void DeleteThis();long count;};struct BSMultiIndexTriShape{void* vtable;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;void* field120;void* field128;void* field130;void* field138;void* field140;void* field148;void* field150;void* field158;void* field160;void* field168;void* handle;void* field178;void* field180;void* field188;void* field190;void* field198;void* field1a0;void* field1a8;void* field1b0;void* field1b8;NiRefObject* reference;void BSTriShape_dtor();BSMultiIndexTriShape* BSMultiIndexTriShape_scalar_deleting_dtor(unsigned);};BSMultiIndexTriShape* BSMultiIndexTriShape::BSMultiIndexTriShape_scalar_deleting_dtor(unsigned flags){void* h=handle;vtable=BSMultiIndexTriShape_vftable;if(h){BSGraphics_gRenderer.BSGraphics_Renderer_DecRef_IndexBuffer(h);handle=0;}NiRefObject* r=reference;if(r && !_InterlockedDecrement(&r->count))r->DeleteThis();BSTriShape_dtor();if(flags&1){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(this,true);}return this;}
}   // namespace ns_BSMultiIndexTriShape_scalar_deleting_dtor

// @f4 0x1428be560  bsshader/BSMultiIndexTriShape.h:49
namespace ns_BSMultiIndexTriShape_GetRTTI {
class NiRTTI;
class BSMultiIndexTriShape;
extern const NiRTTI BSMultiIndexTriShape_ms_RTTI;

// src: RTTI identifies the receiver of BSMultiIndexTriShape_GetRTTI_2. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSMultiIndexTriShape_GetRTTI(const BSMultiIndexTriShape*)
{
    return &BSMultiIndexTriShape_ms_RTTI;
}
}   // namespace ns_BSMultiIndexTriShape_GetRTTI

// @f4 0x1428be570  gamebryo/corelibs/nimain/nismartpointer.h:82
namespace ns_NiPointer_BSShaderProperty_Release {
// NiPointer_BSShaderProperty_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class BSShaderProperty {
public:
    virtual void Unk00();
    virtual void DeleteThis();  // 08

        volatile long refCount;  // 08
};

struct Object {
    uint64_t unk00;  // 00

    void NiPointer_BSShaderProperty_Release(BSShaderProperty* a_object);
};

void Object::NiPointer_BSShaderProperty_Release(BSShaderProperty* apObject)
{
    if (apObject && _InterlockedDecrement(&apObject->refCount) == 0) {
        apObject->DeleteThis();
    }
}
}   // namespace ns_NiPointer_BSShaderProperty_Release

// @f4 0x1428be590  bsshader/shaders/BSLightingShaderProperty.h:324
class NiTexture {
public:
    virtual void Unk00();
    virtual void DeleteThis();  // slot 1
    volatile long refCount;     // 08
};
struct Data {
    char pad00[0x50];
    NiTexture* object;  // 50
};
struct BSLightingShaderProperty {
    char pad00[0x58];
    Data* pMaterial;  // 58
    void SetNormalTexture(NiTexture* object);
};

// Sets the reference-counted object at +0x50 of the data.
void BSLightingShaderProperty::SetNormalTexture(NiTexture* object)
{
    Data* data = pMaterial;
    NiTexture* old = data->object;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        data->object = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}

// @f4 0x142b4fa40  bsshader/BSMultiIndexTriShape.cpp:32
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSMultiIndexTriShape_ms_RTTI;
extern TypeInfo BSTriShape_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSMultiIndexTriShape type by name.  src: STRING "BSMultiIndexTriShape"
void init_BSMultiIndexTriShape_ms_RTTI()
{
    NiRTTI_ctor(&BSMultiIndexTriShape_ms_RTTI, "BSMultiIndexTriShape", &BSTriShape_ms_RTTI);
}
