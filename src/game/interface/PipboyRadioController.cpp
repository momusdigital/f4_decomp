// Functions of game/interface/PipboyRadioController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stddef.h>
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"

// @f4 0x140c3f210  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyRadioController_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool PipboyRadioController_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboyRadioController_lambda_3917b636_operator_call

// @f4 0x140c3f260  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyRadioController_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool PipboyRadioController_lambda_4b841932_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_PipboyRadioController_lambda_4b841932_operator_call

// @f4 0x140c3f2b0  game/interface/PipboyRadioController.cpp:25
struct Object
{
    Object* PipboyRadioController_ctor();

    uint32_t value; // 0x00
};

// Constructor: sets the field at 0x0 to 0x7f7fffff.
Object* Object::PipboyRadioController_ctor()
{
    value = 0x7f7fffff;
    return this;
}

// @f4 0x140c3f550  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool PipboyRadioController_lambda_c63597fd_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x140c3f5d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyRadioController_lambda_404784f5_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool PipboyRadioController_lambda_404784f5_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboyRadioController_lambda_404784f5_operator_call

// @f4 0x140c3f660  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PipboyRadioController_lambda_bd5b5b1f_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}

// @f4 0x140c3f680  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyRadioController_lambda_bd5b5b1f_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool PipboyRadioController_lambda_bd5b5b1f_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PipboyRadioController_lambda_bd5b5b1f_helper_func_cdecl

// @f4 0x140c3f6d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyRadioController_lambda_c0234534_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool PipboyRadioController_lambda_c0234534_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_PipboyRadioController_lambda_c0234534_operator_call

// @f4 0x140c3f720  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyRadioController_lambda_c0234534_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x142a92ad0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyRadioController {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyRadioController();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyRadioController() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyRadioController);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyRadioController

// @f4 0x142a92b00  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PipboyRadioController()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a92b10  bsresource/BSResourceEntryDB.h:534
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}

// @f4 0x142a92b60  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyRadioController();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyRadioController()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyRadioController);
}

// @f4 0x142a92b70  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyRadioController {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyRadioController();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyRadioController()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyRadioController);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyRadioController

// @f4 0x142a92b80  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyRadioController();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyRadioController()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyRadioController);
}

// @f4 0x142a92b90  bscore/bscoremath.h:47
namespace ns_init_DEG_15_PipboyRadioController {
extern float DEG_1_PipboyRadioController;
extern float real_41700000;
extern float DEG_15_PipboyRadioController;

void init_DEG_15_PipboyRadioController()
{
	DEG_15_PipboyRadioController = real_41700000 * DEG_1_PipboyRadioController;
}
}   // namespace ns_init_DEG_15_PipboyRadioController

// @f4 0x142a92bb0  bscore/bscoremath.h:44
extern float DEG_TO_RAD_PipboyRadioController;
extern float DEG_1_PipboyRadioController;

void init_DEG_1_PipboyRadioController()
{
    DEG_1_PipboyRadioController = DEG_TO_RAD_PipboyRadioController;
}

// @f4 0x142a92bd0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_PipboyRadioController[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PipboyRadioController()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_PipboyRadioController, 0);
}

// @f4 0x142a92be0  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_PipboyRadioController;
extern float fBS2HkScaleSC_PipboyRadioController;

float init_bhkConvert_fBS2HkScaleSC_PipboyRadioController()
{
    fBS2HkScaleSC_PipboyRadioController = 1.0f / fHk2BSScaleSC_PipboyRadioController;
    return 1.0f / fHk2BSScaleSC_PipboyRadioController;
}

// @f4 0x142a92c00  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyRadioController {
extern float DEG_15_PipboyRadioController;
extern float fMaxAngleToConsiderForwardC_PipboyRadioController;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyRadioController()
{
    fMaxAngleToConsiderForwardC_PipboyRadioController = DEG_15_PipboyRadioController;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyRadioController

// @f4 0x142a92d00  bspathfinding/MovementDefines.h:205
extern float DEG_1_PipboyRadioController;
extern float fSmallAngleS_PipboyRadioController;

void init_Movement_Constants_fSmallAngleS_PipboyRadioController()
{
    fSmallAngleS_PipboyRadioController = DEG_1_PipboyRadioController;
}

// @f4 0x142a92d20  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyRadioController {
extern float DEG_1_PipboyRadioController;
extern float fSmallAngleSpeedS_PipboyRadioController;

void init_Movement_Constants_fSmallAngleSpeedS_PipboyRadioController()
{
    fSmallAngleSpeedS_PipboyRadioController = DEG_1_PipboyRadioController;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyRadioController

// @f4 0x142a92d40  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_PipboyRadioController;
extern float vBS2HkScaleSC_PipboyRadioController;
extern float vBS2HkScaleSC_m128_f32_1_PipboyRadioController;
extern float vBS2HkScaleSC_m128_f32_2_PipboyRadioController;

void init_bhkConvert_vBS2HkScaleSC_PipboyRadioController()
{
	vBS2HkScaleSC_PipboyRadioController = fBS2HkScaleSC_PipboyRadioController;
	vBS2HkScaleSC_m128_f32_1_PipboyRadioController = fBS2HkScaleSC_PipboyRadioController;
	vBS2HkScaleSC_m128_f32_2_PipboyRadioController = fBS2HkScaleSC_PipboyRadioController;
}

// @f4 0x142a92d70  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboyRadioController {
extern float fHk2BSScaleSC_PipboyRadioController;
extern float vHk2BSScaleSC_PipboyRadioController;
extern float vHk2BSScaleSC_m128_f32_1_PipboyRadioController;
extern float vHk2BSScaleSC_m128_f32_2_PipboyRadioController;

void init_bhkConvert_vHk2BSScaleSC_PipboyRadioController()
{
	vHk2BSScaleSC_PipboyRadioController = fHk2BSScaleSC_PipboyRadioController;
	vHk2BSScaleSC_m128_f32_1_PipboyRadioController = fHk2BSScaleSC_PipboyRadioController;
	vHk2BSScaleSC_m128_f32_2_PipboyRadioController = fHk2BSScaleSC_PipboyRadioController;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboyRadioController

// @f4 0x142bd3f80
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyRadioController {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long references;
};

struct ReferenceSlot
{
    NiRefObject* object;
    uint64_t handleState;
};

const int32_t slotCount = 1 << 21;
const long referenceCountMask = 0x3ff;
extern ReferenceSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[slotCount];

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyRadioController()
{
    int32_t index = slotCount - 1;
    ReferenceSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + slotCount;
    do
    {
        NiRefObject* object = (--slot)->object;
        if (object && ((_InterlockedExchangeAdd(&object->references, -1) - 1) & referenceCountMask) == 0)
            object->DeleteThis();
    } while (--index >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyRadioController

// @f4 0x142bd3fe0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyRadioController()
{
}

// @f4 0x142bd3ff0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyRadioController {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyRadioController()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyRadioController

// @f4 0x142bd4000
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyRadioController()
{
}

// @f4 0x142bd4090
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strRadioTuneVar;
void BSFixedString_dtor(void *object);

void atexit_PipboyRadioController_SetRadioStation_strRadioTuneVar() { BSFixedString_dtor(&strRadioTuneVar); }
