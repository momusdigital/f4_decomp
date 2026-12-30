// Functions of shared/formcomponents/TESEnchantableForm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "TESForm.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "shared/ManagedObject.h"
#include "shared/PolymorphicObject.h"
#include "BaseFormComponent.h"

// @f4 0x140150420  shared/formcomponents/TESEnchantableForm.cpp:28
namespace ns_TESEnchantableForm_ctor {
extern void* TESEnchantableForm_vftable[]; // ??_7TESEnchantableForm@@6B@

class EnchantmentItem;
class TESEnchantableForm {
public:
    TESEnchantableForm* TESEnchantableForm_ctor();

    void**   vtable;      // 0x00
    EnchantmentItem*    enchantment; // 0x08
    uint32_t castingType; // 0x10
};

TESEnchantableForm* TESEnchantableForm::TESEnchantableForm_ctor()
{
    castingType = 3;
    vtable = TESEnchantableForm_vftable;
    memset(&enchantment, 0, 8);
    return this;
}
}   // namespace ns_TESEnchantableForm_ctor

// @f4 0x140150450  shared/formcomponents/TESEnchantableForm.cpp:36
namespace ns_TESEnchantableForm_InitializeDataComponent {
// Sets an enchantable-form component's data to its defaults: no enchantment, casting type 3, no amount.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 FormComponents.h.
class EnchantmentItem;

// src: RTTI (TESEnchantableForm)
class TESEnchantableForm
{
public:
    virtual ~TESEnchantableForm();

    void TESEnchantableForm_InitializeDataComponent();

    EnchantmentItem* formEnchanting;
    uint16_t castingType;
    uint16_t amountOfEnchantment;
};

void TESEnchantableForm::TESEnchantableForm_InitializeDataComponent()
{
    castingType = 3;
    amountOfEnchantment = 0;
    formEnchanting = 0;
}
}   // namespace ns_TESEnchantableForm_InitializeDataComponent

// @f4 0x140150470  shared/formcomponents/TESEnchantableForm.cpp:45
// Does nothing (an empty override or callback).
void TESEnchantableForm_ClearDataComponent()
{
}

// @f4 0x140150480  shared/formcomponents/TESEnchantableForm.cpp:126
namespace ns_TESEnchantableForm_InitComponent {
class EnchantmentItem : public TESForm
{
};
struct FormOperations
{
    void* baseOperations[57];
    void (*ResolveMissingEnchantment)(TESForm* form);
};
struct PluginFile;
struct TESEnchantableForm
{
    void* vtable;
    union
    {
        uintptr_t serializedFormId;
        EnchantmentItem* pFormEnchanting;
    };
};

PluginFile* TESForm_GetFile(TESForm* form, int32_t index);
void TESForm_AddCompileIndex(uint32_t* formId, PluginFile* file);
TESForm* TESForm_GetFormByNumericID(uint32_t formId);
bool EnchantmentItem_IsValidEnchantForObject(EnchantmentItem* enchantment, TESForm* form);

void TESEnchantableForm_InitComponent(TESEnchantableForm* slot, TESForm* apOwner)
{
    if (slot->serializedFormId)
    {
        uint32_t formId = static_cast<uint32_t>(slot->serializedFormId);
        if (apOwner)
        {
            PluginFile* file = TESForm_GetFile(apOwner, -1);
            TESForm_AddCompileIndex(&formId, file);
        }
        slot->pFormEnchanting = dynamic_cast<EnchantmentItem*>(TESForm_GetFormByNumericID(formId));
        if (!slot->pFormEnchanting && apOwner)
        {
            const FormOperations* operations = *reinterpret_cast<const FormOperations* const*>(apOwner);
            operations->ResolveMissingEnchantment(apOwner);
        }
        if (slot->pFormEnchanting && apOwner && !EnchantmentItem_IsValidEnchantForObject(slot->pFormEnchanting, apOwner))
            slot->pFormEnchanting = 0;
    }
}
}   // namespace ns_TESEnchantableForm_InitComponent

// @f4 0x140150540  shared/formcomponents/TESEnchantableForm.cpp:70
namespace ns_TESEnchantableForm_CopyComponent {
// Copies the enchantment, its amount and the casting type of another enchantable-form component, when the other
// component is one.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.


class EnchantmentItem;

// src: RTTI (TESEnchantableForm); its slot and fields after CommonLibF4 FormComponents.h.
class TESEnchantableForm : public BaseFormComponent
{
public:
    virtual int GetCastingType() const;   // slot 07

    void TESEnchantableForm_CopyComponent(BaseFormComponent* copy);

    EnchantmentItem* formEnchanting;
    uint16_t castingType;
    uint16_t amountOfEnchantment;
};

void TESEnchantableForm::TESEnchantableForm_CopyComponent(BaseFormComponent* apCopyFC)
{
    TESEnchantableForm* form = dynamic_cast<TESEnchantableForm*>(apCopyFC);
    if (form)
    {
        formEnchanting = form->formEnchanting;
        amountOfEnchantment = form->amountOfEnchantment;
        castingType = static_cast<uint16_t>(form->GetCastingType());
    }
}
}   // namespace ns_TESEnchantableForm_CopyComponent

// @f4 0x1401505a0  shared/formcomponents/TESEnchantableForm.cpp:173
namespace ns_TESEnchantableForm_GetFormEnchanting {
class ExtraDataList;
class TESForm;
extern "C" void* TESEnchantableForm_RTTI_Type_Descriptor;
extern "C" void* TESForm_RTTI_Type_Descriptor;
extern "C" void* RTDynamicCast(void* obj, void* type, void* srcType, void* targetType, int flags);
extern "C" void* ExtraDataList_GetEnchantment(void* self);

extern "C" void* TESEnchantableForm_GetFormEnchanting(TESForm* apForm, void* apExtra)
{
    void* rbx = nullptr;
    void* rax = RTDynamicCast(apForm, nullptr, &TESForm_RTTI_Type_Descriptor, &TESEnchantableForm_RTTI_Type_Descriptor, 0);
    if (rax != nullptr) {
        rbx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 8);
        if (rbx != nullptr) {
            return rbx;
        }
    }
    if (apExtra != nullptr) {
        return ExtraDataList_GetEnchantment(apExtra);
    }
    return rbx;
}
}   // namespace ns_TESEnchantableForm_GetFormEnchanting

// @f4 0x140150610  shared/formcomponents/TESEnchantableForm.cpp:188
namespace ns_TESEnchantableForm_GetFormBaseCharge {
class ExtraDataList;
class TESForm;
// addr: 0x140150610
// src: RTTI

extern "C" void* __cdecl __RTDynamicCast(void* inptr, long VfDelta, void* SrcType, void* TargetType, int isReference);
extern uint8_t TESForm_RTTI_Type_Descriptor[];
extern uint8_t TESEnchantableForm_RTTI_Type_Descriptor[];

struct EnchantableFormData_140150610 {
    uint8_t unk00[0x12];
    uint16_t enchantmentId;
};

uint16_t ExtraDataList_GetBaseCharge(void* form);

uint16_t TESEnchantableForm_GetFormBaseCharge(TESForm* apForm, void* apExtra)
{
    uint16_t enchantmentId = 0;
    EnchantableFormData_140150610* enchantable =
        (EnchantableFormData_140150610*)__RTDynamicCast(apForm, 0, TESForm_RTTI_Type_Descriptor, TESEnchantableForm_RTTI_Type_Descriptor, 0);
    if (enchantable != 0) {
        enchantmentId = enchantable->enchantmentId;
    }
    if (enchantmentId == 0 && apExtra != 0) {
        return ExtraDataList_GetBaseCharge(apExtra);
    }
    return enchantmentId;
}
}   // namespace ns_TESEnchantableForm_GetFormBaseCharge

// @f4 0x140150690  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESEnchantableForm_lambda_4ec82376_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESEnchantableForm_lambda_4ec82376_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESEnchantableForm_lambda_4ec82376_operator_call

// @f4 0x140150710  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESEnchantableForm_lambda_2421dda6_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x1401507a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESEnchantableForm_lambda_c20a0e6e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool TESEnchantableForm_lambda_c20a0e6e_operator_call(void* context, void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESEnchantableForm_lambda_c20a0e6e_operator_call

// @f4 0x1401507c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESEnchantableForm_lambda_c20a0e6e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TESEnchantableForm_lambda_c20a0e6e_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESEnchantableForm_lambda_c20a0e6e_helper_func_cdecl

// @f4 0x1401507f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESEnchantableForm_lambda_6e8c59af_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESEnchantableForm_lambda_6e8c59af_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESEnchantableForm_lambda_6e8c59af_operator_call

// @f4 0x140150840  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESEnchantableForm_lambda_6e8c59af_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x1401508b0
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BaseFormComponent_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* TESEnchantableForm_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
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

// @f4 0x140150900  shared/formcomponents/TESEnchantableForm.h:46
namespace ns_TESEnchantableForm_GetCastingType {
class TESEnchantableForm {
public:
    uint32_t TESEnchantableForm_GetCastingType() const;
};

uint32_t TESEnchantableForm::TESEnchantableForm_GetCastingType() const
{
    return *reinterpret_cast<const uint16_t*>(reinterpret_cast<const unsigned char*>(this) + 0x10);
}
}   // namespace ns_TESEnchantableForm_GetCastingType

// @f4 0x140150910  shared/formcomponents/TESEnchantableForm.h:67
namespace ns_TESEnchantableForm_QBaseCharge {
struct TESEnchantableForm {
    uint64_t unk00;
    uint64_t pFormEnchanting;
    uint16_t eCastingType;
    uint16_t iAmountofEnchantment;
    unsigned int QBaseCharge();
};

unsigned int TESEnchantableForm::QBaseCharge() {
    return iAmountofEnchantment;
}
}   // namespace ns_TESEnchantableForm_QBaseCharge

// @f4 0x140150920  shared/formcomponents/TESEnchantableForm.h:62
namespace ns_TESEnchantableForm_QBaseEnchanting {
class EnchantmentItem;
struct TESEnchantableForm {
    uint64_t unk00;
    EnchantmentItem* pFormEnchanting;
    EnchantmentItem* QBaseEnchanting();
};

EnchantmentItem* TESEnchantableForm::QBaseEnchanting() {
    return pFormEnchanting;
}
}   // namespace ns_TESEnchantableForm_QBaseEnchanting

// @f4 0x140150930  shared/formcomponents/TESEnchantableForm.h:70
namespace ns_TESEnchantableForm_SetBaseCharge {
struct TESEnchantableForm {
    uint64_t unk00;
    uint64_t pFormEnchanting;
    uint16_t eCastingType;
    uint16_t iAmountofEnchantment;
    void SetBaseCharge(uint16_t value);
};

void TESEnchantableForm::SetBaseCharge(uint16_t ausAmount) {
    iAmountofEnchantment = ausAmount;
}
}   // namespace ns_TESEnchantableForm_SetBaseCharge

// @f4 0x140150940  shared/formcomponents/TESEnchantableForm.h:64
namespace ns_TESEnchantableForm_SetBaseEnchanting {
class EnchantmentItem;
struct TESEnchantableForm {
    uint64_t unk00;
    void* pFormEnchanting;
    void SetBaseEnchanting(EnchantmentItem* value);
};

void TESEnchantableForm::SetBaseEnchanting(EnchantmentItem* apEnch) {
    pFormEnchanting = apEnch;
}
}   // namespace ns_TESEnchantableForm_SetBaseEnchanting

// @f4 0x140150950  shared/formcomponents/TESEnchantableForm.h:43
struct TESEnchantableForm {
    uint64_t unk00;
    uint64_t pFormEnchanting;
    uint16_t eCastingType;
    void SetCastingType(uint16_t value);
};

void TESEnchantableForm::SetCastingType(uint16_t value) {
    eCastingType = value;
}

// @f4 0x1429abdb0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESEnchantableForm {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESEnchantableForm;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESEnchantableForm(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESEnchantableForm);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESEnchantableForm

// @f4 0x1429abdc0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESEnchantableForm {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESEnchantableForm;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESEnchantableForm(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESEnchantableForm);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESEnchantableForm

// @f4 0x142b57b90
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESEnchantableForm()
{
}

// @f4 0x142b57ba0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESEnchantableForm {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESEnchantableForm()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESEnchantableForm
