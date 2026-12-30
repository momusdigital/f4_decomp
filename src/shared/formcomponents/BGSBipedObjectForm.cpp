// Functions of shared/formcomponents/BGSBipedObjectForm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include "BSTArray.h"
#include "shared/ManagedObject.h"
#include "fields/TESForm.h"

// @f4 0x140138930  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSBipedObjectForm_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSBipedObjectForm_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSBipedObjectForm_lambda_3917b636_operator_call

// @f4 0x140138980  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSBipedObjectForm_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSBipedObjectForm_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSBipedObjectForm_lambda_4b841932_operator_call

// @f4 0x1401389d0  shared/formcomponents/BGSBipedObjectForm.cpp:40
namespace ns_BGSBipedObjectForm_ctor {
struct BGSBipedObjectForm
{
	void** pVtable;
	volatile unsigned int u8;
};
extern void* BGSBipedObjectForm_vftable[];

BGSBipedObjectForm* BGSBipedObjectForm_ctor(BGSBipedObjectForm* apThis)
{
	apThis->pVtable = BGSBipedObjectForm_vftable;
	apThis->u8 = 0;
	return apThis;
}
}   // namespace ns_BGSBipedObjectForm_ctor

// @f4 0x1401389f0  shared/formcomponents/BGSBipedObjectForm.cpp:46
namespace ns_BGSBipedObjectForm_dtor {
// Object whose vtable is installed here (src: RTTI BaseFormComponent).
struct BaseFormComponent {
    const void* const* vtable;
};

// vtable of BaseFormComponent (src: RTTI .?AVBaseFormComponent@@)
extern const void* const BaseFormComponent_vftable[];

// src: RTTI (constructor of BaseFormComponent with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBaseFormComponent(BaseFormComponent* object)
{
    object->vtable = BaseFormComponent_vftable;
}
}   // namespace ns_BGSBipedObjectForm_dtor

// @f4 0x140138a10  shared/formcomponents/BGSBipedObjectForm.cpp:57
namespace ns_BGSBipedObjectForm_InitializeDataComponent {
struct BGSBipedObjectForm
{
    void BGSBipedObjectForm_InitializeDataComponent();

    uint8_t unk00[0x8];
    uint32_t bipedModelData; // 0x08
};

// Sets the field at 0x8 to 0.
void BGSBipedObjectForm::BGSBipedObjectForm_InitializeDataComponent()
{
    bipedModelData = 0;
}
}   // namespace ns_BGSBipedObjectForm_InitializeDataComponent

// @f4 0x140138a20  shared/formcomponents/BGSBipedObjectForm.cpp:65
// Does nothing (an empty override or callback).
void BGSBipedObjectForm_ClearDataComponent()
{
}

// @f4 0x140138a30  shared/formcomponents/BGSBipedObjectForm.cpp:81
// Does nothing (an empty override or callback).
void BGSBipedObjectForm_InitComponent()
{
}

// @f4 0x140138a40  shared/formcomponents/BGSBipedObjectForm.cpp:88
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char BGSBipedObjectForm_RTTI_Type_Descriptor[];
extern unsigned char BaseFormComponent_RTTI_Type_Descriptor[];

void BGSBipedObjectForm_CopyComponent(uint64_t self, uint64_t apCopyFC)
{
    const uint64_t callResult1 = RTDynamicCast(apCopyFC, 0, reinterpret_cast<uintptr_t>(BaseFormComponent_RTTI_Type_Descriptor), reinterpret_cast<uintptr_t>(BGSBipedObjectForm_RTTI_Type_Descriptor), 0);
    if (callResult1 == 0) {
        return;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x8);
    *reinterpret_cast<uint32_t*>(self + 0x8) = value2;
    return;
}

// @f4 0x140138a90  shared/formcomponents/BGSBipedObjectForm.cpp:123
// An object with a 32-bit mask at +0x8.
struct MaskHolder
{
	void* unk00;          // 00
	unsigned int m_mask;  // 08

	bool BGSBipedObjectForm_FillsMatchingBipedSlots(const MaskHolder& a_other) const;
};

// True when the two masks share a bit.
bool MaskHolder::BGSBipedObjectForm_FillsMatchingBipedSlots(const MaskHolder& a_other) const
{
	return (m_mask & a_other.m_mask) != 0;
}

// @f4 0x140138aa0  shared/formcomponents/BGSBipedObjectForm.cpp:131
// A 32-bit set at +0x08.  src: reasoned name
struct BitSet {
    char unknown000[8];
    uint32_t bits;

    bool BGSBipedObjectForm_FillsBipedSlot(int bit) const;
};

bool BitSet::BGSBipedObjectForm_FillsBipedSlot(int bit) const
{
    if (bit >= 32)
        return false;
    return (bits & (1 << bit)) ? true : false;
}

// @f4 0x140138ac0  shared/formcomponents/BGSBipedObjectForm.cpp:143
extern "C" void BGSBipedObjectForm_SetFillsBipedSlot(void* rcx, uint32_t edx, uint8_t r8b)
{
    struct TargetStruct {
        uint8_t unk00[0x8];
        uint32_t value;
    };

    TargetStruct* target = (TargetStruct*)rcx;
    uint32_t mask = 1 << edx;

    if (r8b != 0)
    {
        target->value |= mask;
    }
    else
    {
        target->value &= ~mask;
    }
}

// @f4 0x140138af0  shared/formcomponents/BGSBipedObjectForm.cpp:153
// Returns a pointer to a sub-object selected by the type byte. // src: reasoned name

void* SelectSubObject(void* self)
{
    void* result = 0;
    if (self) {
        unsigned int kind = *(unsigned char*)((char*)self + 0x1a);
        switch (kind) {
        case 0x1d:
            result = (char*)self + 0x1e0;
            break;
        case 0x69:
            result = (char*)self + 0x30;
            break;
        }
    }
    return result;
}

// @f4 0x140138b20  shared/formcomponents/BGSBipedObjectForm.cpp:182
// Returns a pointer to a sub-object selected by the type byte. // src: reasoned name

void* BGSBipedObjectForm_GetFormAsBipedObject_2(void* self)
{
    void* result = 0;
    if (self) {
        unsigned int kind = ((fields::TESForm *)self)->cFormType;
        switch (kind) {
        case 0x1d:
            result = (char*)self + 0x1e0;
            break;
        case 0x69:
            result = (char*)self + 0x30;
            break;
        }
    }
    return result;
}

// @f4 0x140138b50  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSBipedObjectForm_lambda_feeadc0a_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x140138b60  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSBipedObjectForm_lambda_feeadc0a_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSBipedObjectForm_lambda_feeadc0a_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSBipedObjectForm_lambda_feeadc0a_operator_call

// @f4 0x140138be0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSBipedObjectForm_lambda_b064ba2f_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSBipedObjectForm_lambda_b064ba2f_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSBipedObjectForm_lambda_b064ba2f_operator_call

// @f4 0x140138c70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSBipedObjectForm_lambda_a73f1771_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSBipedObjectForm_lambda_a73f1771_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSBipedObjectForm_lambda_a73f1771_operator_call

// @f4 0x140138cc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSBipedObjectForm_lambda_a73f1771_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSBipedObjectForm_lambda_a73f1771_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSBipedObjectForm_lambda_a73f1771_helper_func_cdecl

// @f4 0x140138d40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSBipedObjectForm_lambda_dbe5bc55_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSBipedObjectForm_lambda_dbe5bc55_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSBipedObjectForm_lambda_dbe5bc55_operator_call

// @f4 0x140138d60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSBipedObjectForm_lambda_dbe5bc55_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSBipedObjectForm_lambda_dbe5bc55_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSBipedObjectForm_lambda_dbe5bc55_helper_func_cdecl

// @f4 0x140138da0
#pragma push_macro("BaseFormComponent_DESTRUCTOR_DECLARED")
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

BaseFormComponent* BGSBipedObjectForm_scalar_deleting_dtor(BaseFormComponent* object, unsigned int flags)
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
#pragma pop_macro("BaseFormComponent_DESTRUCTOR_DECLARED")

// @f4 0x1429aa7c0  bsmain/bspointerhandlemanager.h:615
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSBipedObjectForm();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSBipedObjectForm() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSBipedObjectForm);
}

// @f4 0x1429aa7f0  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSBipedObjectForm(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429aa800  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSBipedObjectForm {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSBipedObjectForm;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSBipedObjectForm(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSBipedObjectForm);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSBipedObjectForm

// @f4 0x1429aa810  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSBipedObjectForm {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSBipedObjectForm;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSBipedObjectForm(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSBipedObjectForm);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSBipedObjectForm

// @f4 0x1429aa820  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSBipedObjectForm {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSBipedObjectForm;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSBipedObjectForm(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSBipedObjectForm);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSBipedObjectForm

// @f4 0x1429aa830  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSBipedObjectForm {
extern float DEG_1_BGSBipedObjectForm;
extern float DEG_15_BGSBipedObjectForm;

// Derives one global setting from another at startup.
void init_DEG_15_BGSBipedObjectForm()
{
    DEG_15_BGSBipedObjectForm = DEG_1_BGSBipedObjectForm * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSBipedObjectForm

// @f4 0x1429aa850  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSBipedObjectForm {
extern float DEG_TO_RAD_BGSBipedObjectForm;
extern float DEG_1_BGSBipedObjectForm;

void init_DEG_1_BGSBipedObjectForm()
{
    DEG_1_BGSBipedObjectForm = DEG_TO_RAD_BGSBipedObjectForm;
}
}   // namespace ns_init_DEG_1_BGSBipedObjectForm

// @f4 0x1429aa870  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSBipedObjectForm[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSBipedObjectForm()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSBipedObjectForm, 0);
}

// @f4 0x1429aa880  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_BGSBipedObjectForm;
extern float fBS2HkScaleSC_BGSBipedObjectForm;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSBipedObjectForm()
{
    fBS2HkScaleSC_BGSBipedObjectForm = 1.0f / fHk2BSScaleSC_BGSBipedObjectForm;
}

// @f4 0x1429aa8a0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSBipedObjectForm {
extern float DEG_15_BGSBipedObjectForm;
extern float fMaxAngleToConsiderForwardC_BGSBipedObjectForm;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSBipedObjectForm()
{
    fMaxAngleToConsiderForwardC_BGSBipedObjectForm = DEG_15_BGSBipedObjectForm;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSBipedObjectForm

// @f4 0x1429aa8c0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSBipedObjectForm {
extern float DEG_1_BGSBipedObjectForm;
extern float fSmallAngleS_BGSBipedObjectForm;

void init_Movement_Constants_fSmallAngleS_BGSBipedObjectForm()
{
    fSmallAngleS_BGSBipedObjectForm = DEG_1_BGSBipedObjectForm;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSBipedObjectForm

// @f4 0x1429aa8e0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSBipedObjectForm {
extern float DEG_1_BGSBipedObjectForm;
extern float fSmallAngleSpeedS_BGSBipedObjectForm;

void init_Movement_Constants_fSmallAngleSpeedS_BGSBipedObjectForm()
{
    fSmallAngleSpeedS_BGSBipedObjectForm = DEG_1_BGSBipedObjectForm;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSBipedObjectForm

// @f4 0x1429aa900  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSBipedObjectForm {
extern "C" float fBS2HkScaleSC_BGSBipedObjectForm;
extern "C" float vBS2HkScaleSC_BGSBipedObjectForm;
extern "C" float vBS2HkScaleSC_m128_f32_1_BGSBipedObjectForm;
extern "C" float vBS2HkScaleSC_m128_f32_2_BGSBipedObjectForm;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_BGSBipedObjectForm()
{
    float v = fBS2HkScaleSC_BGSBipedObjectForm;
    vBS2HkScaleSC_BGSBipedObjectForm = v;
    vBS2HkScaleSC_m128_f32_1_BGSBipedObjectForm = v;
    vBS2HkScaleSC_m128_f32_2_BGSBipedObjectForm = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSBipedObjectForm

// @f4 0x1429aa930  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSBipedObjectForm {
extern "C" float fHk2BSScaleSC_BGSBipedObjectForm;
extern "C" float vHk2BSScaleSC_BGSBipedObjectForm;
extern "C" float vHk2BSScaleSC_m128_f32_1_BGSBipedObjectForm;
extern "C" float vHk2BSScaleSC_m128_f32_2_BGSBipedObjectForm;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_BGSBipedObjectForm()
{
    float v = fHk2BSScaleSC_BGSBipedObjectForm;
    vHk2BSScaleSC_BGSBipedObjectForm = v;
    vHk2BSScaleSC_m128_f32_1_BGSBipedObjectForm = v;
    vHk2BSScaleSC_m128_f32_2_BGSBipedObjectForm = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSBipedObjectForm

// @f4 0x142b57110
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSBipedObjectForm {
// A refcounted entry: dispatch table in front, the shared count behind it.
struct NiRefObject {
    virtual void v0();
    virtual void Destroy();
    long m_uiRefCount;
};

// One slot of the global entry table: the entry pointer plus its padding.
struct Slot {
    NiRefObject* node;
    void* pad08;
};

// The global entry table; the sweep walks it from the last slot down to the first.
extern Slot BSTSingletonSDMBase_pinstanceS_Pathing;

// Teardown sweep: drops one reference from every table entry and destroys the entries
// whose reference count's low ten bits just reached zero.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSBipedObjectForm() {
    int i = 0x1fffff;
    Slot* it = (Slot*)&BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        NiRefObject* node = (--it)->node;
        if (node != 0) {
            if ((_InterlockedDecrement(&node->m_uiRefCount) & 0x3ff) == 0) {
                node->Destroy();
            }
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSBipedObjectForm

// @f4 0x142b57170
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSBipedObjectForm {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSBipedObjectForm()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSBipedObjectForm

// @f4 0x142b57180
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSBipedObjectForm {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSBipedObjectForm()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSBipedObjectForm

// @f4 0x142b57190
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSBipedObjectForm()
{
}
