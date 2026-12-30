// Functions of shared/formcomponents/TESWeightForm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <atomic>
#include "BSTArray.h"
#include "shared/ManagedObject.h"
#include "shared/PolymorphicObject.h"
#include "BaseFormComponent.h"

// @f4 0x14016a140  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESWeightForm_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESWeightForm_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESWeightForm_lambda_3917b636_operator_call

// @f4 0x14016a190  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESWeightForm_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESWeightForm_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_TESWeightForm_lambda_4b841932_operator_call

// @f4 0x14016a1e0  shared/formcomponents/TESWeightForm.cpp:41
extern void* TESWeightForm_vftable[];

void** TESWeightForm_ctor(void** apThis)
{
	*reinterpret_cast<unsigned int*>(apThis + 1) = 0;
	*apThis = TESWeightForm_vftable;
	return apThis;
}

// @f4 0x14016a200  shared/formcomponents/TESWeightForm.cpp:47
namespace ns_TESWeightForm_dtor {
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
}   // namespace ns_TESWeightForm_dtor

// @f4 0x14016a220  shared/formcomponents/TESWeightForm.cpp:55
struct ObjectWithValue8 {
  void *unk00;
  uint32_t value08;
};

void TESWeightForm_InitializeDataComponent(ObjectWithValue8 *object) { object->value08 = 0; }

// @f4 0x14016a230  shared/formcomponents/TESWeightForm.cpp:63
// Does nothing (an empty override or callback).
void TESWeightForm_ClearDataComponent()
{
}

// @f4 0x14016a240  shared/formcomponents/TESWeightForm.cpp:70
namespace ns_TESWeightForm_CopyComponent {
// src: RTTI (AlchemyItem virtual slot 6).


class TESWeightForm : public BaseFormComponent {
public:
    float weight;
};

class AlchemyItem {
public:
    void* component;
    float weight;

    void CopyWeightFromComponent(BaseFormComponent* component);
};

void AlchemyItem::CopyWeightFromComponent(BaseFormComponent* apCopyFC) {
    TESWeightForm* weightForm = dynamic_cast<TESWeightForm*>(apCopyFC);
    if (weightForm) {
        weight = weightForm->weight;
    }
}
}   // namespace ns_TESWeightForm_CopyComponent

// @f4 0x14016a440  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESWeightForm_lambda_ce05d4b2_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESWeightForm_lambda_ce05d4b2_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESWeightForm_lambda_ce05d4b2_operator_call

// @f4 0x14016a4c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESWeightForm_lambda_72edbe0f_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESWeightForm_lambda_72edbe0f_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESWeightForm_lambda_72edbe0f_operator_call

// @f4 0x14016a540  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESWeightForm_lambda_64e2d200_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESWeightForm_lambda_64e2d200_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESWeightForm_lambda_64e2d200_operator_call

// @f4 0x14016a5d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESWeightForm_lambda_6f6b1856_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESWeightForm_lambda_6f6b1856_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESWeightForm_lambda_6f6b1856_operator_call

// @f4 0x14016a5f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESWeightForm_lambda_6f6b1856_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TESWeightForm_lambda_6f6b1856_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESWeightForm_lambda_6f6b1856_helper_func_cdecl

// @f4 0x14016a620  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESWeightForm_lambda_51419b00_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESWeightForm_lambda_51419b00_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_TESWeightForm_lambda_51419b00_operator_call

// @f4 0x14016a670  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESWeightForm_lambda_51419b00_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESWeightForm_lambda_51419b00_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_TESWeightForm_lambda_51419b00_helper_func_cdecl

// @f4 0x14016a6f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESWeightForm_lambda_c2496134_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESWeightForm_lambda_c2496134_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_TESWeightForm_lambda_c2496134_operator_call

// @f4 0x14016a740  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESWeightForm_lambda_c2496134_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESWeightForm_lambda_c2496134_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_TESWeightForm_lambda_c2496134_helper_func_cdecl

// @f4 0x14016a7a0
namespace ns_TESWeightForm_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BaseFormComponent_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* TESWeightForm_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_TESWeightForm_scalar_deleting_dtor

// @f4 0x1429acef0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESWeightForm {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESWeightForm();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESWeightForm() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESWeightForm);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESWeightForm

// @f4 0x1429acf20  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESWeightForm(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429acf30  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESWeightForm {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESWeightForm;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESWeightForm(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESWeightForm);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESWeightForm

// @f4 0x1429acf40  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESWeightForm {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESWeightForm;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESWeightForm(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESWeightForm);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESWeightForm

// @f4 0x1429acf50  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESWeightForm {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESWeightForm;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESWeightForm(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESWeightForm);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESWeightForm

// @f4 0x1429acf60  bscore/bscoremath.h:47
extern float DEG_1_TESWeightForm;
extern float DEG_15_TESWeightForm;

// Derives one global setting from another at startup.
void init_DEG_15_TESWeightForm()
{
    DEG_15_TESWeightForm = DEG_1_TESWeightForm * 15.0f;
}

// @f4 0x1429acf80  bscore/bscoremath.h:44
namespace ns_init_DEG_1_TESWeightForm {
extern float DEG_TO_RAD_TESWeightForm;
extern float DEG_1_TESWeightForm;

void init_DEG_1_TESWeightForm()
{
    DEG_1_TESWeightForm = DEG_TO_RAD_TESWeightForm;
}
}   // namespace ns_init_DEG_1_TESWeightForm

// @f4 0x1429acfa0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESWeightForm[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESWeightForm()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESWeightForm, 0);
}

// @f4 0x1429acfb0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESWeightForm {
extern float fHk2BSScaleSC_TESWeightForm;
extern float fBS2HkScaleSC_TESWeightForm;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_TESWeightForm()
{
    fBS2HkScaleSC_TESWeightForm = 1.0f / fHk2BSScaleSC_TESWeightForm;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESWeightForm

// @f4 0x1429acfd0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESWeightForm {
extern float DEG_15_TESWeightForm;
extern float fMaxAngleToConsiderForwardC_TESWeightForm;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESWeightForm()
{
    fMaxAngleToConsiderForwardC_TESWeightForm = DEG_15_TESWeightForm;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESWeightForm

// @f4 0x1429acff0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_TESWeightForm {
extern float DEG_1_TESWeightForm;
extern float fSmallAngleS_TESWeightForm;

void init_Movement_Constants_fSmallAngleS_TESWeightForm()
{
    fSmallAngleS_TESWeightForm = DEG_1_TESWeightForm;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESWeightForm

// @f4 0x1429ad010  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESWeightForm {
extern float DEG_1_TESWeightForm;
extern float fSmallAngleSpeedS_TESWeightForm;

void init_Movement_Constants_fSmallAngleSpeedS_TESWeightForm()
{
    fSmallAngleSpeedS_TESWeightForm = DEG_1_TESWeightForm;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESWeightForm

// @f4 0x1429ad030  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESWeightForm {
extern "C" float fBS2HkScaleSC_TESWeightForm;
extern "C" float vBS2HkScaleSC_TESWeightForm;
extern "C" float vBS2HkScaleSC_m128_f32_1_TESWeightForm;
extern "C" float vBS2HkScaleSC_m128_f32_2_TESWeightForm;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_TESWeightForm()
{
    float v = fBS2HkScaleSC_TESWeightForm;
    vBS2HkScaleSC_TESWeightForm = v;
    vBS2HkScaleSC_m128_f32_1_TESWeightForm = v;
    vBS2HkScaleSC_m128_f32_2_TESWeightForm = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESWeightForm

// @f4 0x1429ad060  bshavok/bhkconvert.h:55
extern "C" float fHk2BSScaleSC_TESWeightForm;
extern "C" float vHk2BSScaleSC_TESWeightForm;
extern "C" float vHk2BSScaleSC_m128_f32_1_TESWeightForm;
extern "C" float vHk2BSScaleSC_m128_f32_2_TESWeightForm;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_TESWeightForm()
{
    float v = fHk2BSScaleSC_TESWeightForm;
    vHk2BSScaleSC_TESWeightForm = v;
    vHk2BSScaleSC_m128_f32_1_TESWeightForm = v;
    vHk2BSScaleSC_m128_f32_2_TESWeightForm = v;
}

// @f4 0x142b584f0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESWeightForm {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot {
    BSHandleRefObject* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + objectHandleSlotCount;
    do {
        BSHandleRefObject* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESWeightForm

// @f4 0x142b58550
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESWeightForm {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESWeightForm()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESWeightForm

// @f4 0x142b58560
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESWeightForm {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESWeightForm()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESWeightForm

// @f4 0x142b58570
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESWeightForm {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESWeightForm()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESWeightForm
