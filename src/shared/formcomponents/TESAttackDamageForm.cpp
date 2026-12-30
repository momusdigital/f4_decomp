// Functions of shared/formcomponents/TESAttackDamageForm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "BaseFormComponent.h"
#include "types/TESAttackDamageForm.h"

// @f4 0x14014d290  shared/formcomponents/TESAttackDamageForm.cpp:35
struct Self14014d290 {
    void* f000;
    unsigned short value;
};

// src: reasoned - clears the word at 0x8
void TESAttackDamageForm_InitializeDataComponent(Self14014d290* self)
{
    self->value = 0;
}

// @f4 0x14014d2a0  shared/formcomponents/TESAttackDamageForm.cpp:43
// Does nothing (an empty override or callback).
void TESAttackDamageForm_ClearDataComponent()
{
}

// @f4 0x14014d2b0  shared/formcomponents/TESAttackDamageForm.cpp:50
// Copies the attack damage value of another attack damage component.
// Written from the game's code with CommonLibF4's names.


// Private stand-ins until include/ has the types.




void TESAttackDamageForm::CopyComponent(BaseFormComponent* copy)
{
    TESAttackDamageForm* other = dynamic_cast<TESAttackDamageForm*>(copy);
    if (other)
        usAttackDamage = other->usAttackDamage;
}

// @f4 0x14014d2f0
#pragma push_macro("BaseFormComponent_DESTRUCTOR_DECLARED")
namespace ns_TESAttackDamageForm_scalar_deleting_dtor {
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

BaseFormComponent* TESAttackDamageForm_scalar_deleting_dtor(BaseFormComponent* object, unsigned int flags)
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
}   // namespace ns_TESAttackDamageForm_scalar_deleting_dtor
#pragma pop_macro("BaseFormComponent_DESTRUCTOR_DECLARED")
