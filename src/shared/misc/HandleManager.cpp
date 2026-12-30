// Functions of shared/misc/HandleManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include "shared/ManagedObject.h"
#include "BSReadWriteLock.h"
#include "BSHandleRefObject.h"
#include "shared/HandleEntry.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "shared/HandleManager.h"

// @f4 0x1401d4bf0  shared/misc/HandleManager.cpp:30

void BSPointerHandleManager_BSUntypedPointerHandle_21_5_KillSDM();

void HandleManager::KillSDM(void)
{
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_KillSDM();
    return;
}


// @f4 0x1401d4c00  shared/misc/HandleManager.cpp:43
namespace ns_HandleManager_WarnForUndestroyedHandles {


class TESFileArray;


struct HandleEntry {
    uint32_t flags;
    uint32_t unk04;
    BSHandleRefObject* object;
};

extern BSReadWriteLock BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[0x200000];

// Visits every live reference in the handle table under the read lock.
void HandleManager_WarnForUndestroyedHandles()
{
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock.LockForRead();
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries;
    for (int i = 0; i < 0x200000; ++i) {
        const HandleEntry& e = *entry;
        if (e.flags & 0x4000000) {
            BSHandleRefObject* object = e.object;
            if (object) {
                TESObjectREFR* ref = reinterpret_cast<TESObjectREFR*>(reinterpret_cast<uint8_t*>(object) - 0x20);
                if (ref) {
                    ref->GetFormEditorID();
                }
            }
        }
        ++entry;
    }
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock.UnlockRead();
}
}   // namespace ns_HandleManager_WarnForUndestroyedHandles

// @f4 0x1401d4c80  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HandleManager_lambda_7be5bd62_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool HandleManager_lambda_7be5bd62_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_HandleManager_lambda_7be5bd62_operator_call

// @f4 0x1401d4d00  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HandleManager_lambda_e741fc29_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool HandleManager_lambda_e741fc29_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_HandleManager_lambda_e741fc29_operator_call

// @f4 0x1401d4d90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HandleManager_lambda_cacb699c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HandleManager_lambda_cacb699c_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_HandleManager_lambda_cacb699c_operator_call

// @f4 0x1401d4de0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HandleManager_lambda_cacb699c_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HandleManager_lambda_cacb699c_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_HandleManager_lambda_cacb699c_helper_func_cdecl

// @f4 0x1401d4e60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HandleManager_lambda_a06b38bf_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool HandleManager_lambda_a06b38bf_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HandleManager_lambda_a06b38bf_operator_call

// @f4 0x1401d4e80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HandleManager_lambda_a06b38bf_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool HandleManager_lambda_a06b38bf_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HandleManager_lambda_a06b38bf_helper_func_cdecl

// @f4 0x1401d4ed0  bsmain/bspointerhandlemanager.h:144
namespace ns_BSPointerHandleManager_BSUntypedPointerHandle_21_5_KillSDM {
extern "C" void BSReadWriteLock_LockForWrite(void*);
extern "C" void BSReadWriteLock_UnlockWrite(void*);

struct NiRefObject {
    virtual void Unused();
    virtual void Delete();
    volatile long m_refCount;
};

struct HandleEntry {
    unsigned int m_flags;
    unsigned int m_pad;
    NiRefObject* m_pObject;
};

struct HalfEntry {
    unsigned int m_flags;
    unsigned int m_pad;
};

extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
extern int BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead;
extern volatile unsigned int BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListTail;
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// addr: 0x1401d4ed0
// src: Fallout PC_PDB_2019 0x1401d4ed0
void BSPointerHandleManager_BSUntypedPointerHandle_21_5_KillSDM()
{
    BSReadWriteLock_LockForWrite(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);

    for (unsigned int i = 0; i < 0x200000; ++i) {
        HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[i];
        if (entry.m_flags & 0x4000000) {
            NiRefObject* pObject = entry.m_pObject;
            pObject->m_refCount &= 0x3ff;
            NiRefObject* pObject2 = entry.m_pObject;
            if (pObject2 != 0) {
                entry.m_pObject = 0;
                long now = _InterlockedDecrement(&pObject2->m_refCount);
                if ((now & 0x3ff) == 0)
                    pObject2->Delete();
            }

            unsigned int next = BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListTail;
            entry.m_flags &= 0xfbffffff;
            if (next == 0xffffffff) {
                BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead = (int)i;
            } else {
                unsigned long long n = BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListTail;
                HalfEntry* p = (HalfEntry*)BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries;
                p[n * 2].m_flags = (p[n * 2].m_flags & 0xffe00000) | (i & 0x1fffff);
            }
            entry.m_flags = (entry.m_flags & 0xffe00000) | (i & 0x1fffff);
            BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListTail = i;
        }
    }

    BSReadWriteLock_UnlockWrite(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_BSPointerHandleManager_BSUntypedPointerHandle_21_5_KillSDM

// @f4 0x1429b2390  bsmain/bspointerhandlemanager.h:615


extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries();
int atexit_atonexit(void (*func)());

// Clears the object pointer of every handle entry and schedules the table's release at exit.
void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries()
{
    int remaining = 0x1fffff;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject;
    do
    {
        entry->object = 0;
        ++entry;
    } while (--remaining >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries);
}

// @f4 0x1429b23c0  bsmain/bspointerhandlemanager.h:614
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock

// @f4 0x1429b23d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HandleManager {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HandleManager;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HandleManager(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HandleManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HandleManager

// @f4 0x1429b23e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HandleManager {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HandleManager;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HandleManager(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HandleManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HandleManager

// @f4 0x1429b23f0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_HandleManager[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_HandleManager()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_HandleManager, 0);
}

// @f4 0x142b5aa30
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries

// @f4 0x142b5aa90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HandleManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HandleManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HandleManager

// @f4 0x142b5aaa0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HandleManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HandleManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HandleManager
