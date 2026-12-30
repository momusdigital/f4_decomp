// Functions of shared/camera/CameraShake in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "enums/BSContainer.h"

// @f4 0x14082dae0  bsmain/Setting.h:704
namespace ns_CameraShake_lambda_b4f61d57_operator_call {
class AllTestItem;

// src: reasoned name. The test asked about each item (virtual slot 3).
class AllTestTester {
public:
    virtual void Unk00();
    virtual void Add();
    virtual void Remove();
    virtual bool Test(AllTestItem* item);  // 03 (reasoned name)
};

// src: reasoned name. A visitor that ANDs the tester's answer for every item into a result flag.
struct AllTestVisitor {
    bool* result;           // 00
    AllTestTester* tester;  // 08
};

// src: reasoned name (one instance of a visitor template). ANDs the tester's answer for a non-null item into the
// result and asks for the next item.
uint32_t CameraShake_lambda_b4f61d57_operator_call(AllTestVisitor* visitor, void* unused, AllTestItem* apSetting)
{
    if (apSetting) {
        *visitor->result &= visitor->tester->Test(apSetting);
    }
    return BSContainer::Continue;
}
}   // namespace ns_CameraShake_lambda_b4f61d57_operator_call

// @f4 0x14082db40  bsmain/Setting.h:728
namespace ns_CameraShake_lambda_8070c6ed_operator_call {
class AllTestItem;

// src: reasoned name. The test asked about each item (virtual slot 4).
class AllTestTesterS4 {
public:
    virtual void Unk00();
    virtual void Add();
    virtual void Remove();
    virtual void WriteSetting();
    virtual bool Test(AllTestItem* item);  // 04 (reasoned name)
};

// src: reasoned name. A visitor that ANDs the tester's answer for every item into a result flag.
struct AllTestVisitorS4 {
    bool* result;           // 00
    AllTestTesterS4* tester;  // 08
};

// src: reasoned name (one instance of a visitor template). ANDs the tester's answer for a non-null item into the
// result and asks for the next item.
uint32_t CameraShake_lambda_8070c6ed_operator_call(AllTestVisitorS4* visitor, void* unused, AllTestItem* apSetting)
{
    if (apSetting) {
        *visitor->result &= visitor->tester->Test(apSetting);
    }
    return BSContainer::Continue;
}
}   // namespace ns_CameraShake_lambda_8070c6ed_operator_call

// @f4 0x14082db80  shared/camera/CameraShake.cpp:66
namespace ns_InitCameraShake {
struct LazyStatic;
struct LazyResult;

LazyResult* ShakeData_ctor(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic BSTSingletonSDMOpStaticBuffer_ShakeData_QBuffer_cBuffer;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_ShakeData;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void InitCameraShake()
{
    if (!BSTSingletonSDMBase_pinstanceS_ShakeData) {
        BSTSingletonSDMBase_pinstanceS_ShakeData = ShakeData_ctor(&BSTSingletonSDMOpStaticBuffer_ShakeData_QBuffer_cBuffer);
    }
}
}   // namespace ns_InitCameraShake

// @f4 0x14082dbb0  shared/camera/CameraShake.cpp:72
namespace ns_FreeCameraShake {
extern void* BSTSingletonSDMBase_pinstanceS_ShakeData;
void ShakeData_dtor(void*);

void FreeCameraShake()
{
    if (BSTSingletonSDMBase_pinstanceS_ShakeData != 0)
    {
        ShakeData_dtor(BSTSingletonSDMBase_pinstanceS_ShakeData);
        BSTSingletonSDMBase_pinstanceS_ShakeData = 0;
    }
}
}   // namespace ns_FreeCameraShake

// @f4 0x14082e030  shared/camera/CameraShake.cpp:170
namespace ns_GetCameraShakeMult {
extern float fCameraShakeMult;  // a float setting or constant

// src: reasoned name (one instance of a value getter). Returns the float.
float GetCameraShakeCurrentTime()
{
    return fCameraShakeMult;
}
}   // namespace ns_GetCameraShakeMult

// @f4 0x14082e040  shared/camera/CameraShake.cpp:174
namespace ns_GetCameraShakeCurrentTime {
extern float fCameraShakeCurrentTime;  // a float setting or constant

// src: reasoned name (one instance of a value getter). Returns the float.
float GetCameraShakeCurrentTime()
{
    return fCameraShakeCurrentTime;
}
}   // namespace ns_GetCameraShakeCurrentTime

// @f4 0x14082e050  shared/camera/CameraShake.cpp:179
namespace ns_SetCameraShakeData {
extern float fCameraShakeMult;
extern float fCameraShakeCurrentTime;

void SetCameraShakeData(float afMult, float afCurrentTime)
{
    fCameraShakeMult = afMult;
    fCameraShakeCurrentTime = afCurrentTime;
}
}   // namespace ns_SetCameraShakeData

// @f4 0x14082e070  bsmain/BSQueuedResourceCollection.h:216
// src: reasoned name. A 32-bit handle or value wrapper.
struct Handle32 {
    Handle32& CameraShake_lambda_505546e7_ctor(const Handle32& other);

    uint32_t value;  // 00
};

// Copies the other's value (one instance of the wrapper's assignment).
Handle32& Handle32::CameraShake_lambda_505546e7_ctor(const Handle32& other)
{
    value = other.value;
    return *this;
}

// @f4 0x14082e080  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CameraShake_lambda_505546e7_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool CameraShake_lambda_505546e7_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CameraShake_lambda_505546e7_operator_call

// @f4 0x14082e100  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CameraShake_lambda_28fef05b_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool CameraShake_lambda_28fef05b_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CameraShake_lambda_28fef05b_operator_call

// @f4 0x14082e190  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CameraShake_lambda_41697575_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool CameraShake_lambda_41697575_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CameraShake_lambda_41697575_operator_call

// @f4 0x14082e1b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CameraShake_lambda_41697575_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool CameraShake_lambda_41697575_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CameraShake_lambda_41697575_helper_func_cdecl

// @f4 0x14082e220  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CameraShake_lambda_6e1fb29e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CameraShake_lambda_6e1fb29e_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CameraShake_lambda_6e1fb29e_operator_call

// @f4 0x14082e270  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CameraShake_lambda_6e1fb29e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CameraShake_lambda_6e1fb29e_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_CameraShake_lambda_6e1fb29e_helper_func_cdecl

// @f4 0x14082e4b0
namespace ns_ShakeData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void ShakeData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* ShakeData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ShakeData_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_ShakeData_scalar_deleting_dtor

// @f4 0x14082e530  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_ShakeData_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct LazyStatic;
struct LazyResult;

LazyResult* ShakeData_ctor(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic BSTSingletonSDMOpStaticBuffer_ShakeData_QBuffer_cBuffer;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_ShakeData;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void BSTSingletonSDM_ShakeData_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_ShakeData) {
        BSTSingletonSDMBase_pinstanceS_ShakeData = ShakeData_ctor(&BSTSingletonSDMOpStaticBuffer_ShakeData_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDM_ShakeData_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x14082e560  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_ShakeData {
struct LazyStatic;
struct LazyResult;

LazyResult* ShakeData_ctor(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic BSTSingletonSDMOpStaticBuffer_ShakeData_QBuffer_cBuffer;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_ShakeData;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void BSTSingletonSDMBase_InitSDM_ShakeData()
{
    if (!BSTSingletonSDMBase_pinstanceS_ShakeData) {
        BSTSingletonSDMBase_pinstanceS_ShakeData = ShakeData_ctor(&BSTSingletonSDMOpStaticBuffer_ShakeData_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_ShakeData

// @f4 0x14082e590  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_ShakeData_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_ShakeData;
void ShakeData_dtor(void*);

void BSTSingletonSDM_ShakeData_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_ShakeData != 0)
    {
        ShakeData_dtor(BSTSingletonSDMBase_pinstanceS_ShakeData);
        BSTSingletonSDMBase_pinstanceS_ShakeData = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_ShakeData_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x14082e5c0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_ShakeData {
extern void* BSTSingletonSDMBase_pinstanceS_ShakeData;
void ShakeData_dtor(void*);

void BSTSingletonSDMBase_KillSDM_ShakeData()
{
    if (BSTSingletonSDMBase_pinstanceS_ShakeData != 0)
    {
        ShakeData_dtor(BSTSingletonSDMBase_pinstanceS_ShakeData);
        BSTSingletonSDMBase_pinstanceS_ShakeData = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_ShakeData

// @f4 0x142a6d060  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CameraShake {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CameraShake();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CameraShake() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CameraShake);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CameraShake

// @f4 0x142a6d090  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CameraShake(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a6d0a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CameraShake {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CameraShake;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CameraShake(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CameraShake);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CameraShake

// @f4 0x142a6d0b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CameraShake {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CameraShake;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CameraShake(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CameraShake);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CameraShake

// @f4 0x142a6d0c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CameraShake {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CameraShake;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CameraShake(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CameraShake);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CameraShake

// @f4 0x142a6d0d0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CameraShake[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CameraShake()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CameraShake, 0);
}

// @f4 0x142bc2de0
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

// @f4 0x142bc2e40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CameraShake {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CameraShake()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CameraShake

// @f4 0x142bc2e50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CameraShake {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CameraShake()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CameraShake

// @f4 0x142bc2e60
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CameraShake()
{
}
