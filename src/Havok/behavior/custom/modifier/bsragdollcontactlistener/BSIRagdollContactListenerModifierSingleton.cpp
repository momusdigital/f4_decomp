// Functions of Havok/behavior/custom/modifier/bsragdollcontactlistener/BSIRagdollContactListenerModifierSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "shared/DispatchObject.h"

// @f4 0x141739930  Havok/behavior/custom/modifier/bsragdollcontactlistener/BSIRagdollContactListenerModifierSingleton.cpp:31
namespace ns_BSIRagdollContactListenerModifierSingleton_ModifyListenerAttachment {
class BSIRagdollContactListenerModifierSingleton {
public:
    virtual void Slot00();
    virtual void ModifyListenerAttachmentImpl(void* a, void* b, bool flag);
    virtual bool ShouldBodiesCollideImpl(unsigned int a, unsigned int b);
};

extern BSIRagdollContactListenerModifierSingleton* BSIRagdollContactListenerModifierSingleton_pInstanceS;

// src: reasoned; forwards to slot 1 of the global listener when there is one. Name unknown.
void BSIRagdollContactListenerModifierSingleton_ModifyListenerAttachment(void* arContext, void* arListener, bool abAttach)
{
    BSIRagdollContactListenerModifierSingleton* listener = BSIRagdollContactListenerModifierSingleton_pInstanceS;
    if (listener) {
        listener->ModifyListenerAttachmentImpl(arContext, arListener, abAttach);
    }
}
}   // namespace ns_BSIRagdollContactListenerModifierSingleton_ModifyListenerAttachment

// @f4 0x141739960  Havok/behavior/custom/modifier/bsragdollcontactlistener/BSIRagdollContactListenerModifierSingleton.cpp:41
namespace ns_BSIRagdollContactListenerModifierSingleton_ShouldBodiesCollide {
struct BSIRagdollContactListenerModifierSingleton
{
    virtual void unknown000();
    virtual void ModifyListenerAttachmentImpl();
    virtual bool ShouldBodiesCollideImpl(uint32_t first, uint32_t second);
};

extern BSIRagdollContactListenerModifierSingleton* BSIRagdollContactListenerModifierSingleton_pInstanceS;

bool BSIRagdollContactListenerModifierSingleton_ShouldBodiesCollide(uint32_t uiCollisionFilerInfoA, uint32_t uiCollisionFilerInfoB)
{
    BSIRagdollContactListenerModifierSingleton* object = BSIRagdollContactListenerModifierSingleton_pInstanceS;
    return object == NULL || object->ShouldBodiesCollideImpl(uiCollisionFilerInfoA, uiCollisionFilerInfoB);
}
}   // namespace ns_BSIRagdollContactListenerModifierSingleton_ShouldBodiesCollide

// @f4 0x1417399a0  Havok/behavior/custom/modifier/bsragdollcontactlistener/BSIRagdollContactListenerModifierSingleton.cpp:23
extern const char BSIRagdollContactListenerModifierSingleton_vftable[];

DispatchObject* BSIRagdollContactListenerModifierSingleton_ctor(DispatchObject* self)
{
    self->dispatch = BSIRagdollContactListenerModifierSingleton_vftable;
    return self;
}

// @f4 0x1417399c0  Havok/behavior/custom/modifier/bsragdollcontactlistener/BSIRagdollContactListenerModifierSingleton.cpp:26
namespace ns_BSIRagdollContactListenerModifierSingleton_dtor {
struct BSIRagdollContactListenerModifierSingleton {
    char* vptr;               // 0x00
};

// src: reasoned - constructor/destructor step that installs a vtable
extern "C" char BSIRagdollContactListenerModifierSingleton_vftable;

void BSIRagdollContactListenerModifierSingleton_dtor(BSIRagdollContactListenerModifierSingleton* self)
{
    self->vptr = &BSIRagdollContactListenerModifierSingleton_vftable;
}
}   // namespace ns_BSIRagdollContactListenerModifierSingleton_dtor

// @f4 0x1417399d0
void BSIRagdollContactListenerModifierSingleton_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* BSIRagdollContactListenerModifierSingleton_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSIRagdollContactListenerModifierSingleton_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
