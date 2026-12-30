// Functions of shared/formcomponents/BGSSkinForm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <stddef.h>
#include "BaseFormComponent.h"

// @f4 0x1401471d0  shared/formcomponents/BGSSkinForm.cpp:25
extern void* BGSSkinForm_vftable[];

void** BGSSkinForm_ctor(void** apThis)
{
	apThis[1] = 0;
	*apThis = BGSSkinForm_vftable;
	return apThis;
}

// @f4 0x1401471f0  shared/formcomponents/BGSSkinForm.cpp:32
struct Self {
    long long unk00;
    long long field08;
};

// src: reasoned — clear a qword field at offset 8
void BGSSkinForm_InitializeDataComponent(Self* self)
{
    self->field08 = 0;
}

// @f4 0x140147200  shared/formcomponents/BGSSkinForm.cpp:44
// Does nothing (an empty override or callback).
void BGSSkinForm_ClearDataComponent()
{
}

// @f4 0x140147210  shared/formcomponents/BGSSkinForm.cpp:73
class BGSSkinForm:public BaseFormComponent{public:void* skin;void CopyComponent(BaseFormComponent*);};void BGSSkinForm::CopyComponent(BaseFormComponent* value){BGSSkinForm* other=dynamic_cast<BGSSkinForm*>(value);if(other)skin=other->skin;}

// @f4 0x140147260  shared/formcomponents/BGSSkinForm.cpp:123
namespace ns_BGSSkinForm_InitComponent {
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESForm_AddCompileIndex(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);
typedef uint64_t (*MemberCallback_73)(uint64_t);

extern unsigned char TESObjectARMO_RTTI_Type_Descriptor[];
extern unsigned char TESForm_RTTI_Type_Descriptor[];

void BGSSkinForm_InitComponent(uint64_t self, uint64_t apOwner)
{
    uint32_t outputValue1;
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    if (!(value101 == 0)) {
        const uint32_t value231 = *reinterpret_cast<const uint32_t*>(self + 0x8);
        outputValue1 = value231;
        const uint64_t callResult361 = TESForm_GetFile(apOwner, (static_cast<uint32_t>(apOwner) | 0xffffffffu));
        TESForm_AddCompileIndex(reinterpret_cast<uintptr_t>(&outputValue1), callResult361);
        const uint32_t value541 = outputValue1;
        const uint64_t callResult581 = TESForm_GetFormByNumericID(value541);
        const uint64_t callResult901 = RTDynamicCast(callResult581, 0, reinterpret_cast<uintptr_t>(TESForm_RTTI_Type_Descriptor), reinterpret_cast<uintptr_t>(TESObjectARMO_RTTI_Type_Descriptor), 0);
        *reinterpret_cast<uint64_t*>(self + 0x8) = callResult901;
        if (!(callResult901 != 0)) {
            if (!(apOwner == 0)) {
                const uint64_t value1091 = *reinterpret_cast<const uint64_t*>(apOwner);
                (*reinterpret_cast<const MemberCallback_73*>(value1091 + 0x1c8))(apOwner);
            }
        }
    }
}
}   // namespace ns_BGSSkinForm_InitComponent

// @f4 0x140147320  shared/formcomponents/BGSSkinForm.cpp:51
extern "C" void* BGSSkinForm_RTTI_Type_Descriptor;
extern "C" void* TESForm_RTTI_Type_Descriptor;
extern "C" void* RTDynamicCast(void* obj, void* type, void* srcType, void* dstType, int flag);

extern "C" void* BGSSkinForm_QFormSkin(void* self)
{
    void* result = RTDynamicCast(self, nullptr, &TESForm_RTTI_Type_Descriptor, &BGSSkinForm_RTTI_Type_Descriptor, 0);
    if (result != nullptr) {
        return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(result) + 8);
    }
    return nullptr;
}

// @f4 0x140147360  shared/formcomponents/BGSSkinForm.cpp:164
namespace ns_BGSSkinForm_GetFormSkinEditorID {
class TESForm;
extern "C" void* RTDynamicCast(void* obj, void* typeInfo, void* srcTypeInfo, void* targetTypeInfo, int32_t isReference);
extern "C" void* BGSSkinForm_RTTI_Type_Descriptor;
extern "C" void* TESForm_RTTI_Type_Descriptor;
extern "C" uint8_t str_empty;

extern "C" void* BGSSkinForm_GetFormSkinEditorID(TESForm* apForm)
{
    void* result = RTDynamicCast(apForm, nullptr, &TESForm_RTTI_Type_Descriptor, &BGSSkinForm_RTTI_Type_Descriptor, 0);
    if (result != nullptr) {
        void* inner = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(result) + 8);
        if (inner != nullptr) {
            void** vtable = *reinterpret_cast<void***>(inner);
            typedef void* (*Func)(void*);
            return reinterpret_cast<Func>(vtable[0x1D0 / 8])(inner);
        }
    }
    return &str_empty;
}
}   // namespace ns_BGSSkinForm_GetFormSkinEditorID

// @f4 0x1401473c0
#pragma push_macro("BaseFormComponent_DESTRUCTOR_DECLARED")
namespace ns_BGSSkinForm_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BaseFormComponent_DESTRUCTOR_DECLARED
#define BaseFormComponent_DESTRUCTOR_DECLARED
class BaseFormComponent {
public:
    virtual ~BaseFormComponent() {}
};
#endif

BaseFormComponent* BGSSkinForm_scalar_deleting_dtor(BaseFormComponent* object, unsigned int flags)
{
    object->BaseFormComponent::~BaseFormComponent();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BGSSkinForm_scalar_deleting_dtor
#pragma pop_macro("BaseFormComponent_DESTRUCTOR_DECLARED")
