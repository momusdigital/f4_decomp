// Functions of shared/formcomponents/TESHealthForm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include "BSTArray.h"
#include "shared/PolymorphicObject.h"
#include "TESForm.h"
#include "BaseFormComponent.h"
#include "types/TBO_InstanceData.h"

// @f4 0x14015ac40  shared/formcomponents/TESHealthForm.cpp:41
struct Object
{
    void TESHealthForm_InitializeDataComponent();

    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Sets the field at 0x8 to 0x64.
void Object::TESHealthForm_InitializeDataComponent()
{
    value = 0x64;
}

// @f4 0x14015ac50  shared/formcomponents/TESHealthForm.cpp:49
// Does nothing (an empty override or callback).
void TESHealthForm_ClearDataComponent()
{
}

// @f4 0x14015ac60  shared/formcomponents/TESHealthForm.cpp:56
// Copies the health of another health component.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.



// src: RTTI (TESHealthForm), health after CommonLibF4 FormComponents.h
class TESHealthForm : public BaseFormComponent
{
public:
    void InitializeDataComponent();
    void ClearDataComponent();
    void CopyComponent(BaseFormComponent* copy);   // src: CommonLibF4 FormComponents.h (BaseFormComponent slot 06; vtable from the f4decomp symbol map)

    uint32_t health;   // 08
};

void TESHealthForm::CopyComponent(BaseFormComponent* copy)
{
    TESHealthForm* other = dynamic_cast<TESHealthForm*>(copy);
    if (other)
        health = other->health;
}

// @f4 0x14015acb0  shared/formcomponents/TESHealthForm.cpp:92
namespace ns_TESHealthForm_GetFormHealth {
// src: RTTI
class TESForm {
public:
    virtual ~TESForm();

    uint8_t unk08[0x12];
    uint8_t formType;  // +0x1a

    uint32_t GetFormType() const { return formType; }
};

// src: RTTI
class TESHealthForm {
public:
    virtual ~TESHealthForm();

    uint32_t health;  // +0x08
};

// src: RTTI
class TESObjectARMO : public TESForm {
public:
    uint8_t unk020[0x29c - 0x20];
    uint32_t health;  // +0x29c
};

// src: RTTI
class TESAmmo : public TESForm {
public:
    uint8_t unk020[0x168 - 0x20];
    uint32_t health;  // +0x168
};


uint32_t TESHealthForm_GetFormHealth(TESForm* apForm, TBO_InstanceData* apData) {
    uint32_t health = apData ? apData->GetHealth() : 0;
    if (!health && apForm) {
        switch (apForm->GetFormType()) {
        case 0x1d:  // ARMO
            health = static_cast<TESObjectARMO*>(apForm)->health;
            break;
        case 0x2c:  // AMMO
            health = static_cast<TESAmmo*>(apForm)->health;
            break;
        default: {
            TESHealthForm* healthForm = dynamic_cast<TESHealthForm*>(apForm);
            if (healthForm)
                health = healthForm->health;
        }
        }
    }
    return health;
}
}   // namespace ns_TESHealthForm_GetFormHealth

// @f4 0x14015ad70  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESHealthForm_lambda_fdc99547_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x14015ae00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESHealthForm_lambda_3eceb5c6_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool TESHealthForm_lambda_3eceb5c6_operator_call(void* context, void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESHealthForm_lambda_3eceb5c6_operator_call

// @f4 0x14015ae20  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TESHealthForm_lambda_3eceb5c6_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}

// @f4 0x14015ae50
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BaseFormComponent_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* TESHealthForm_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BaseFormComponent_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}

// @f4 0x1429ac160  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_TESHealthForm;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_TESHealthForm(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_TESHealthForm);
}

// @f4 0x142b57d80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESHealthForm {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESHealthForm()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESHealthForm
