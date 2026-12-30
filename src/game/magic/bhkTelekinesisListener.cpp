// Functions of game/magic/bhkTelekinesisListener in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include <Windows.h>
#include <stdint.h>
#include <intrin.h>
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"
#include "types/hknpEventHandlerInput.h"
#include "types/hknpEvent.h"
#include "shared/hkSignal.h"
#include "types/bhkNPCollisionObject.h"
#include "types/hknpEventType.h"

// @f4 0x140c56ac0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_bhkTelekinesisListener_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool bhkTelekinesisListener_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_bhkTelekinesisListener_lambda_3917b636_operator_call

// @f4 0x140c56b10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_bhkTelekinesisListener_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool bhkTelekinesisListener_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_bhkTelekinesisListener_lambda_4b841932_operator_call

// @f4 0x140c56b60  game/magic/bhkTelekinesisListener.cpp:30
namespace ns_bhkTelekinesisListener_SubscribeForContacts {
extern unsigned char bhkTelekinesisListener_onContactImpulseEvent_address[];
extern unsigned char str_bhkTelekinesisListener[];
extern __declspec(thread) unsigned char bhkAutoWorldMark_UseEmptyMarks;
void hkSignal2_subscribe_hknpEventHandlerInput_hknpEvent(__int64, __int64, __int64);
__int64 hknpWorld_getEventSignal_hknpBodyId(__int64, int, int);
void hknpBSWorld_markForWrite(__int64);
void hknpBSWorld_unmarkForWrite(__int64);
void hknpBSWorld_unmarkForRead(__int64);
__int64 bhkNPCollisionObject_GetBodyId(__int64, __int64);
__int64 bhkNPCollisionObject_AccessWorld();

void bhkTelekinesisListener_SubscribeForContacts(__int64 apColObj)
{
    __int64 accessWorld;
    __int64 value3;
    __int64 value4;
    unsigned int value5;
    __int64 value6;
    __int64 value7;
    accessWorld = bhkNPCollisionObject_AccessWorld();
    value3 = accessWorld;
    if (accessWorld != 0) {
        value4 = accessWorld;
        value5 = 1;
        if (bhkAutoWorldMark_UseEmptyMarks == 0) {
            hknpBSWorld_markForWrite(value4);
        } else {
            value4 = 0;
            value5 = (unsigned int)value4 + 2;
        }
        hkSignal2_subscribe_hknpEventHandlerInput_hknpEvent(hknpWorld_getEventSignal_hknpBodyId(value3, hknpEventType::CONTACT_IMPULSE, (unsigned int)*(int*)bhkNPCollisionObject_GetBodyId(apColObj, (__int64)&value7)), (__int64)bhkTelekinesisListener_onContactImpulseEvent_address, (__int64)str_bhkTelekinesisListener);
        if (value4 != 0) {
            value6 = value4;
            if (value5 == 0) {
                hknpBSWorld_unmarkForRead(value6);
                goto done;
            }
            hknpBSWorld_unmarkForWrite(value6);
        }
        done:;
    }
}
}   // namespace ns_bhkTelekinesisListener_SubscribeForContacts

// @f4 0x140c56c30  game/magic/bhkTelekinesisListener.cpp:39
namespace ns_bhkTelekinesisListener_UnsubscribeForContacts {


// src: Havok (hknpEventType)
struct hknpEventType
{
    enum Enum
    {
        CONTACT_IMPULSE = 3
    };
};



// src: Havok (hknpEventSignal: hkSignal2<const hknpEventHandlerInput&, const hknpEvent&>)
struct hknpEventSignal : public hkSignal
{
    typedef void (*Callback)(const hknpEventHandlerInput&, const hknpEvent&);

    hkBool unsubscribe(Callback callback) { return unsubscribeInternal(0, &callback, sizeof(callback)); }
};

// src: Havok (hknpWorld)
class hknpWorld
{
public:
    hknpEventSignal& getEventSignal(hknpEventType::Enum type, hknpBodyId bodyId);
};

// src: PC_PDB_2019 (hknpBSWorld)
class hknpBSWorld : public hknpWorld
{
};

void hknpBSWorld_markForWrite(hknpBSWorld* apWorld) throw();  // hknpBSWorld::markForWrite
void hknpBSWorld_unmarkForWrite(hknpBSWorld* apWorld) throw();  // hknpBSWorld::unmarkForWrite
void hknpBSWorld_unmarkForRead(hknpBSWorld* apWorld) throw();  // hknpBSWorld::unmarkForRead

// Set while this thread is inside the Havok step, so the world is not marked again.
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// Marks a world for writing for the lifetime of the object, unless this thread is inside the Havok step.  Reasoned name.
struct bhkWorldWriteScope
{
    enum Mode
    {
        MODE_READ = 0,
        MODE_WRITE = 1,
        MODE_NONE = 2
    };

    bhkWorldWriteScope(hknpBSWorld* apWorld) : pWorld(apWorld), eMode(MODE_WRITE)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (pWorld)
                hknpBSWorld_markForWrite(pWorld);
        }
        else
        {
            pWorld = 0;
            eMode = MODE_NONE;
        }
    }

    ~bhkWorldWriteScope()
    {
        if (pWorld)
        {
            if (eMode == MODE_READ)
                hknpBSWorld_unmarkForRead(pWorld);
            else
                hknpBSWorld_unmarkForWrite(pWorld);
        }
    }

    hknpBSWorld* pWorld;
    int eMode;
};


hknpBSWorld* bhkNPCollisionObject_AccessWorld(bhkNPCollisionObject* apColObj) throw();  // bhkNPCollisionObject::AccessWorld (src: PC_PDB_2019)

namespace bhkTelekinesisListener
{
    void onContactImpulseEvent(const hknpEventHandlerInput& arInput, const hknpEvent& arEvent);
    void UnsubscribeForContacts(bhkNPCollisionObject* apColObj) throw();
}

// src: PC_PDB_2019 0x140c56c30
// Stops listening for the contact impulses of the collision object's body.
void bhkTelekinesisListener::UnsubscribeForContacts(bhkNPCollisionObject* apColObj) throw()
{
    hknpBSWorld* pWorld = bhkNPCollisionObject_AccessWorld(apColObj);
    if (pWorld)
    {
        bhkWorldWriteScope kLock(pWorld);
        hknpEventSignal& kSignal = pWorld->getEventSignal(hknpEventType::CONTACT_IMPULSE, apColObj->GetBodyId());
        kSignal.unsubscribe(onContactImpulseEvent);
    }
}
}   // namespace ns_bhkTelekinesisListener_UnsubscribeForContacts

// @f4 0x140c56d10  game/magic/bhkTelekinesisListener.cpp:48
struct RefCounted {
    virtual void vf0();
    virtual void DeleteThis();
    volatile long refCount;
};

struct Form {
    char pad[0x20];
    RefCounted ref;
};

struct Link {
    char pad[16];
    void* owner;
    void* GetOwner() const { return owner; }
};

struct Entry {
    char pad[0x88];
    Link* link;
};

struct Table {
    char pad[0x20];
    Entry* entries;
    char pad28[0x668];
    char lock[8];
};

struct Selector {
    Table* table;
    char pad[0x18];
    int side;
};

struct IdPair {
    char pad[8];
    int ids[2];
};

void hknpThreadSafetyCheck_acquireReadAccess(void* lock);
void hknpThreadSafetyCheck_releaseReadAccess(void* lock);
Form* TESObjectREFR_FindReferenceFor3D(void* owner);

void bhkTelekinesisListener_onContactImpulseEvent(Selector* selector, IdPair* pair)
{
    if (pair->ids[0] == 0x7FFFFFFF || pair->ids[1] == 0x7FFFFFFF)
        return;
    Table* table = selector->table;
    unsigned int which = 1 - selector->side;
    __int64 id = pair->ids[which];
    hknpThreadSafetyCheck_acquireReadAccess(table->lock);
    Entry* entry = &table->entries[id];
    hknpThreadSafetyCheck_releaseReadAccess(table->lock);
    Link* link = entry->link;
    void* owner = link ? link->GetOwner() : 0;
    if (owner) {
        Form* form = TESObjectREFR_FindReferenceFor3D(owner);
        if (form) {
            _InterlockedIncrement(&form->ref.refCount);
            RefCounted* ref = &form->ref;
            if ((_InterlockedDecrement(&ref->refCount) & 0x3FF) == 0)
                ref->DeleteThis();
        }
    }
}

// @f4 0x140c56de0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_bhkTelekinesisListener_lambda_76432766_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool bhkTelekinesisListener_lambda_76432766_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_bhkTelekinesisListener_lambda_76432766_operator_call

// @f4 0x140c56e60  bsmain/BSQueuedResourceCollection.h:216
namespace ns_bhkTelekinesisListener_lambda_87c73fc5_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool bhkTelekinesisListener_lambda_87c73fc5_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_bhkTelekinesisListener_lambda_87c73fc5_operator_call

// @f4 0x140c56ef0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_bhkTelekinesisListener_lambda_2492ca07_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool bhkTelekinesisListener_lambda_2492ca07_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_bhkTelekinesisListener_lambda_2492ca07_operator_call

// @f4 0x140c56f10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_bhkTelekinesisListener_lambda_2492ca07_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool bhkTelekinesisListener_lambda_2492ca07_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_bhkTelekinesisListener_lambda_2492ca07_helper_func_cdecl

// @f4 0x140c56f60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_bhkTelekinesisListener_lambda_b5208c86_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool bhkTelekinesisListener_lambda_b5208c86_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_bhkTelekinesisListener_lambda_b5208c86_operator_call

// @f4 0x140c56fb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_bhkTelekinesisListener_lambda_b5208c86_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool bhkTelekinesisListener_lambda_b5208c86_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_bhkTelekinesisListener_lambda_b5208c86_helper_func_cdecl

// @f4 0x142a94740  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_bhkTelekinesisListener {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_bhkTelekinesisListener();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_bhkTelekinesisListener() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_bhkTelekinesisListener);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_bhkTelekinesisListener

// @f4 0x142a94770  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_bhkTelekinesisListener()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a94780  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_bhkTelekinesisListener {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_bhkTelekinesisListener();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_bhkTelekinesisListener()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_bhkTelekinesisListener);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_bhkTelekinesisListener

// @f4 0x142a94790  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_bhkTelekinesisListener {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_bhkTelekinesisListener();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_bhkTelekinesisListener()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_bhkTelekinesisListener);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_bhkTelekinesisListener

// @f4 0x142a947a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_bhkTelekinesisListener {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_bhkTelekinesisListener();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_bhkTelekinesisListener()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_bhkTelekinesisListener);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_bhkTelekinesisListener

// @f4 0x142a947b0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_bhkTelekinesisListener {
extern float DEG_1_bhkTelekinesisListener;
extern float real_41700000;
extern float DEG_15_bhkTelekinesisListener;

void init_DEG_15_bhkTelekinesisListener()
{
	DEG_15_bhkTelekinesisListener = real_41700000 * DEG_1_bhkTelekinesisListener;
}
}   // namespace ns_init_DEG_15_bhkTelekinesisListener

// @f4 0x142a947d0  bscore/bscoremath.h:44
extern float DEG_TO_RAD_bhkTelekinesisListener;
extern float DEG_1_bhkTelekinesisListener;

void init_DEG_1_bhkTelekinesisListener()
{
    DEG_1_bhkTelekinesisListener = DEG_TO_RAD_bhkTelekinesisListener;
}

// @f4 0x142a947f0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_bhkTelekinesisListener[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_bhkTelekinesisListener()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_bhkTelekinesisListener, 0);
}

// @f4 0x142a94800  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkTelekinesisListener {
extern float fHk2BSScaleSC_bhkTelekinesisListener;
extern float fBS2HkScaleSC_bhkTelekinesisListener;

float init_bhkConvert_fBS2HkScaleSC_bhkTelekinesisListener()
{
    fBS2HkScaleSC_bhkTelekinesisListener = 1.0f / fHk2BSScaleSC_bhkTelekinesisListener;
    return 1.0f / fHk2BSScaleSC_bhkTelekinesisListener;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkTelekinesisListener

// @f4 0x142a94820  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_bhkTelekinesisListener {
extern float DEG_15_bhkTelekinesisListener;
extern float fMaxAngleToConsiderForwardC_bhkTelekinesisListener;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_bhkTelekinesisListener()
{
    fMaxAngleToConsiderForwardC_bhkTelekinesisListener = DEG_15_bhkTelekinesisListener;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_bhkTelekinesisListener

// @f4 0x142a94840  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_bhkTelekinesisListener {
extern float DEG_1_bhkTelekinesisListener;
extern float fSmallAngleS_bhkTelekinesisListener;

void init_Movement_Constants_fSmallAngleS_bhkTelekinesisListener()
{
    fSmallAngleS_bhkTelekinesisListener = DEG_1_bhkTelekinesisListener;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_bhkTelekinesisListener

// @f4 0x142a94860  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_bhkTelekinesisListener {
extern float DEG_1_bhkTelekinesisListener;
extern float fSmallAngleSpeedS_bhkTelekinesisListener;

void init_Movement_Constants_fSmallAngleSpeedS_bhkTelekinesisListener()
{
    fSmallAngleSpeedS_bhkTelekinesisListener = DEG_1_bhkTelekinesisListener;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_bhkTelekinesisListener

// @f4 0x142a94880  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkTelekinesisListener {
extern float fBS2HkScaleSC_bhkTelekinesisListener;
extern float vBS2HkScaleSC_bhkTelekinesisListener;
extern float vBS2HkScaleSC_m128_f32_1_bhkTelekinesisListener;
extern float vBS2HkScaleSC_m128_f32_2_bhkTelekinesisListener;

void init_bhkConvert_vBS2HkScaleSC_bhkTelekinesisListener()
{
	vBS2HkScaleSC_bhkTelekinesisListener = fBS2HkScaleSC_bhkTelekinesisListener;
	vBS2HkScaleSC_m128_f32_1_bhkTelekinesisListener = fBS2HkScaleSC_bhkTelekinesisListener;
	vBS2HkScaleSC_m128_f32_2_bhkTelekinesisListener = fBS2HkScaleSC_bhkTelekinesisListener;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkTelekinesisListener

// @f4 0x142a948b0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_bhkTelekinesisListener {
extern float fHk2BSScaleSC_bhkTelekinesisListener;
extern float vHk2BSScaleSC_bhkTelekinesisListener;
extern float vHk2BSScaleSC_m128_f32_1_bhkTelekinesisListener;
extern float vHk2BSScaleSC_m128_f32_2_bhkTelekinesisListener;

void init_bhkConvert_vHk2BSScaleSC_bhkTelekinesisListener()
{
	vHk2BSScaleSC_bhkTelekinesisListener = fHk2BSScaleSC_bhkTelekinesisListener;
	vHk2BSScaleSC_m128_f32_1_bhkTelekinesisListener = fHk2BSScaleSC_bhkTelekinesisListener;
	vHk2BSScaleSC_m128_f32_2_bhkTelekinesisListener = fHk2BSScaleSC_bhkTelekinesisListener;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_bhkTelekinesisListener

// @f4 0x142bd4980
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142bd49e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_bhkTelekinesisListener {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_bhkTelekinesisListener()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_bhkTelekinesisListener

// @f4 0x142bd49f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_bhkTelekinesisListener {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_bhkTelekinesisListener()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_bhkTelekinesisListener

// @f4 0x142bd4a00
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_bhkTelekinesisListener {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_bhkTelekinesisListener()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_bhkTelekinesisListener
