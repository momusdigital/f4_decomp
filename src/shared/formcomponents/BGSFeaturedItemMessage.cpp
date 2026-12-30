// Functions of shared/formcomponents/BGSFeaturedItemMessage in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "TESForm.h"
#include <typeinfo>
#include "types/BGSMessage.h"

// @f4 0x140049b10  shared/formcomponents/BGSFeaturedItemMessage.cpp:25
namespace ns_BGSFeaturedItemMessage_ctor {
class BGSFeaturedItemMessage {
public:
    virtual ~BGSFeaturedItemMessage() {}
    uint64_t pFeaturedItemMessage;
    BGSFeaturedItemMessage();
};

BGSFeaturedItemMessage::BGSFeaturedItemMessage() : pFeaturedItemMessage(0) {}

BGSFeaturedItemMessage* BGSFeaturedItemMessage_ctor(BGSFeaturedItemMessage* self)
{
    self->BGSFeaturedItemMessage::BGSFeaturedItemMessage();
    return self;
}
}   // namespace ns_BGSFeaturedItemMessage_ctor

// @f4 0x140049b30  shared/formcomponents/BGSFeaturedItemMessage.cpp:31
namespace ns_BGSFeaturedItemMessage_dtor {
class BaseFormComponent {
public:
    virtual ~BaseFormComponent() {}
    uint64_t unk08;
    BaseFormComponent();
};

BaseFormComponent::BaseFormComponent() : unk08(0) {}

void BGSFeaturedItemMessage_dtor(BaseFormComponent* self)
{
    self->BaseFormComponent::BaseFormComponent();
}
}   // namespace ns_BGSFeaturedItemMessage_dtor

// @f4 0x140049b50  shared/formcomponents/BGSFeaturedItemMessage.cpp:37
void BGSFeaturedItemMessage_InitializeDataComponent(void* rcx)
{
    *(uintptr_t*)((uintptr_t)rcx + 8) = 0;
}

// @f4 0x140049b60  shared/formcomponents/BGSFeaturedItemMessage.cpp:43
void BGSFeaturedItemMessage_ClearDataComponent(void* rcx)
{
    *(uintptr_t*)((uintptr_t)rcx + 8) = 0;
}

// @f4 0x140049b70  shared/formcomponents/BGSFeaturedItemMessage.cpp:51
namespace ns_BGSFeaturedItemMessage_CopyComponent {
struct BSTArrayBase {
    uint32_t size;
    uint64_t unk08;
};

void BGSFeaturedItemMessage_CopyComponent(BSTArrayBase* dest, BSTArrayBase* apCopyFC)
{
    if (apCopyFC != 0)
        dest->unk08 = apCopyFC->unk08;
}
}   // namespace ns_BGSFeaturedItemMessage_CopyComponent

// @f4 0x140049b90  shared/formcomponents/BGSFeaturedItemMessage.cpp:60
namespace ns_BGSFeaturedItemMessage_InitComponent {
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESForm_AddCompileIndex(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char BGSMessage_RTTI_Type_Descriptor[];
extern unsigned char TESForm_RTTI_Type_Descriptor[];

void BGSFeaturedItemMessage_InitComponent(uint64_t self, uint64_t apOwner)
{
    uint32_t outputValue1;
    const uint32_t value61 = *reinterpret_cast<const uint32_t*>(self + 0x8);
    outputValue1 = value61;
    if (!(value61 == 0)) {
        if (!(apOwner == 0)) {
            const uint64_t callResult341 = TESForm_GetFile(apOwner, (static_cast<uint32_t>(apOwner) | 0xffffffffu));
            TESForm_AddCompileIndex(reinterpret_cast<uintptr_t>(&outputValue1), callResult341);
            const uint32_t value521 = outputValue1;
            const uint64_t callResult561 = TESForm_GetFormByNumericID(value521);
            const uint64_t callResult881 = RTDynamicCast(callResult561, 0, reinterpret_cast<uintptr_t>(TESForm_RTTI_Type_Descriptor), reinterpret_cast<uintptr_t>(BGSMessage_RTTI_Type_Descriptor), 0);
            *reinterpret_cast<uint64_t*>(self + 0x8) = callResult881;
        }
    }
}
}   // namespace ns_BGSFeaturedItemMessage_InitComponent

// @f4 0x140049c00  shared/formcomponents/BGSFeaturedItemMessage.cpp:73
extern "C" void* __RTDynamicCast(void* p, long off, void* src, void* dst, int flags);
extern "C" char BGSFeaturedItemMessage_RTTI_Type_Descriptor;
extern "C" char TESForm_RTTI_Type_Descriptor;

void* BGSFeaturedItemMessage_GetFeaturedItemMessage(void* p)
{
    void* r = __RTDynamicCast(p, 0, &TESForm_RTTI_Type_Descriptor, &BGSFeaturedItemMessage_RTTI_Type_Descriptor, 0);
    if (r) return *(void**)((char*)r + 8);
    return nullptr;
}

// @f4 0x140049c60  shared/formcomponents/TESForm.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSMessage_DEFINED")
namespace ns_TESForm_InitItemTT_BGSMessage_TESForm_DefaultFormIDResolver_BGSMessage {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSMessage_DEFINED
#define F4_FORM_REFERENCE_BGSMessage_DEFINED
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_BGSMessage_TESForm_DefaultFormIDResolver_BGSMessage(FormReference<BGSMessage>& apData, uint32_t& auiID, TESForm* apOwner)
{
    bool resolved = true;
    auiID = apData.id;
    if (auiID && apOwner) {
        TESForm_AddCompileIndex(auiID, TESForm_GetFile(apOwner, -1));
        TESForm* form = TESForm_GetFormByNumericID(auiID);
        apData.form = dynamic_cast<BGSMessage*>(form);
        resolved = apData.form != 0;
    }
    return resolved;
}
}   // namespace ns_TESForm_InitItemTT_BGSMessage_TESForm_DefaultFormIDResolver_BGSMessage
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSMessage_DEFINED")

// @f4 0x140049ce0  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_BGSMessage_operator_call {
extern "C" void* TESForm_GetFormByNumericID(int x);
extern "C" void* __RTDynamicCast(void* p, long off, void* src, void* dst, int flags);
extern "C" char BGSMessage_RTTI_Type_Descriptor;
extern "C" char TESForm_RTTI_Type_Descriptor;

void* TESForm_DefaultFormIDResolver_BGSMessage_operator_call(void* dummy, int* auiID)
{
    void* p = TESForm_GetFormByNumericID(*auiID);
    return __RTDynamicCast(p, 0, &TESForm_RTTI_Type_Descriptor, &BGSMessage_RTTI_Type_Descriptor, 0);
}
}   // namespace ns_TESForm_DefaultFormIDResolver_BGSMessage_operator_call

// @f4 0x140049d10
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BaseFormComponent_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BGSFeaturedItemMessage_scalar_deleting_dtor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m8 = 0;
    apArg1->m0 = BaseFormComponent_vftable;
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
