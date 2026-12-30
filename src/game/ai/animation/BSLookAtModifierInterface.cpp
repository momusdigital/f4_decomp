// Functions of game/ai/animation/BSLookAtModifierInterface in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <windows.h>
#include <stdint.h>
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"

// @f4 0x140834840  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSLookAtModifierInterface_lambda_3917b636_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool BSLookAtModifierInterface_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_BSLookAtModifierInterface_lambda_3917b636_operator_call

// @f4 0x140834890  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSLookAtModifierInterface_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSLookAtModifierInterface_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BSLookAtModifierInterface_lambda_4b841932_operator_call

// @f4 0x1408348e0  game/ai/animation/BSLookAtModifierInterface.cpp:179
namespace ns_BSLookAtModifierInterface_ctor {
extern "C" void BSILookAtModifierSingleton_ctor(void* self);
extern "C" void* BSLookAtModifierInterface_vftable;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSLookAtModifierInterface;

struct BSLookAtModifierInterface {
    void* vtable;
    uint64_t unk08;
};

extern "C" BSLookAtModifierInterface* BSLookAtModifierInterface_ctor(BSLookAtModifierInterface* self)
{
    BSILookAtModifierSingleton_ctor(self);
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 8;
    if (p != nullptr) {
        BSTSingletonSDMBase_pinstanceS_BSLookAtModifierInterface = p - 8;
    } else {
        BSTSingletonSDMBase_pinstanceS_BSLookAtModifierInterface = nullptr;
    }
    self->vtable = &BSLookAtModifierInterface_vftable;
    return self;
}
}   // namespace ns_BSLookAtModifierInterface_ctor

// @f4 0x140834960  game/ai/animation/BSLookAtModifierInterface.cpp:194
extern "C" bool Actor_GetLookAt(void* self);
extern "C" float* Actor_GetLookAtLocation(void* self);

struct Cls_b {
    void* unk00;
    void* unk08;
};

struct Cls_c {
    uint8_t unk00[0x1a];
    uint8_t unk1a;
    uint8_t unk1b[0x300 - 0x1b];
    void* unk300;
    uint8_t unk308[0x380 - 0x308];
    void* unk380;
};

extern "C" void BSLookAtModifierInterface_GetTargetInfoImpl(Cls_c* self, Cls_b* b, uint8_t* outFlag, float* outVec)
{
    *outFlag = 0;
    void* rax = b->unk08;
    if (rax == nullptr) {
        rax = b->unk00;
        rax = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x80);
        if (rax == nullptr) {
            return;
        }
    }
    void* rbx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x30);
    if (rbx == nullptr) {
        return;
    }
    rbx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 0x380);
    if (rbx == nullptr) {
        return;
    }
    Cls_c* c = static_cast<Cls_c*>(rbx);
    if (c->unk1a != 0x41) {
        return;
    }
    if (c->unk300 == nullptr) {
        return;
    }
    bool r = Actor_GetLookAt(c);
    *outFlag = r;
    float* v = Actor_GetLookAtLocation(c);
    float x = v[0];
    float y = v[1];
    float z = v[2];
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(outVec) + 0xc) = 0;
    outVec[0] = x;
    outVec[1] = y;
    outVec[2] = z;
}

// @f4 0x140834a10  game/ai/animation/BSLookAtModifierInterface.cpp:290
void BGSAnimationSystemUtils_TransformTargetLocationToCharacterWorldSpaceHelper(void*, void*, void*);

void BSLookAtModifierInterface_TransformTargetLocationToCharacterWorldSpaceImpl(void* apArg1, void* apArg2, void* apArg3)
{
    BGSAnimationSystemUtils_TransformTargetLocationToCharacterWorldSpaceHelper(apArg2, apArg3, apArg3);
}

// @f4 0x140834a30  bsmain/BSQueuedResourceCollection.h:216
// src: reasoned name. A 32-bit handle or value wrapper.
struct Handle32 {
    Handle32& BSLookAtModifierInterface_lambda_4fe12740_ctor(const Handle32& other);

    uint32_t value;  // 00
};

// Copies the other's value (one instance of the wrapper's assignment).
Handle32& Handle32::BSLookAtModifierInterface_lambda_4fe12740_ctor(const Handle32& other)
{
    value = other.value;
    return *this;
}

// @f4 0x140834a40  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSLookAtModifierInterface_lambda_4fe12740_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool BSLookAtModifierInterface_lambda_4fe12740_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_BSLookAtModifierInterface_lambda_4fe12740_operator_call

// @f4 0x140834ac0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSLookAtModifierInterface_lambda_58c3b6b2_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool BSLookAtModifierInterface_lambda_58c3b6b2_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_BSLookAtModifierInterface_lambda_58c3b6b2_operator_call

// @f4 0x140834b50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSLookAtModifierInterface_lambda_ed700779_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSLookAtModifierInterface_lambda_ed700779_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BSLookAtModifierInterface_lambda_ed700779_operator_call

// @f4 0x140834ba0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSLookAtModifierInterface_lambda_ed700779_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSLookAtModifierInterface_lambda_ed700779_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BSLookAtModifierInterface_lambda_ed700779_helper_func_cdecl

// @f4 0x140834c20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSLookAtModifierInterface_lambda_30aa7e06_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BSLookAtModifierInterface_lambda_30aa7e06_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BSLookAtModifierInterface_lambda_30aa7e06_operator_call

// @f4 0x140834c40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSLookAtModifierInterface_lambda_30aa7e06_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BSLookAtModifierInterface_lambda_30aa7e06_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BSLookAtModifierInterface_lambda_30aa7e06_helper_func_cdecl

// @f4 0x140834d10
namespace ns_BSLookAtModifierInterface_scalar_deleting_dtor {
// BSLookAtModifierInterface // src: PDB 1.10.155
struct BSLookAtModifierInterface
{
    const void **__vftable;
};

extern const void *BSLookAtModifierInterface_vftable[]; // vtable
extern BSLookAtModifierInterface *BSTSingletonSDMBase_pinstanceS_BSLookAtModifierInterface; // singleton instance ptr
extern unsigned char MemoryManager_Instance_cbuffer[]; // MemoryManager buffer
extern unsigned int MemoryManager_Instance_uiinitFence; // MemoryManager init fence

// Callees
void BSILookAtModifierSingleton_dtor(BSLookAtModifierInterface *thisPtr); // BSILookAtModifierSingleton::~BSILookAtModifierSingleton
void MemoryManager_UpdateInitState(unsigned char *buffer, unsigned int *fence); // MemoryManager::UpdateInitState
void MemoryManager_Deallocate(unsigned char *buffer, BSLookAtModifierInterface *ptr, int zero); // MemoryManager::Deallocate

// Scalar deleting destructor for BSLookAtModifierInterface // src: PDB 1.10.155
BSLookAtModifierInterface *BSLookAtModifierInterface_scalar_deleting_dtor(BSLookAtModifierInterface *thisPtr, int flags)
{
    thisPtr->__vftable = BSLookAtModifierInterface_vftable;
    BSTSingletonSDMBase_pinstanceS_BSLookAtModifierInterface = nullptr;
    BSILookAtModifierSingleton_dtor(thisPtr);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, thisPtr, 0);
    }
    return thisPtr;
}
}   // namespace ns_BSLookAtModifierInterface_scalar_deleting_dtor

// @f4 0x142a6e300  bsmain/bspointerhandlemanager.h:615
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSLookAtModifierInterface();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSLookAtModifierInterface() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSLookAtModifierInterface);
}

// @f4 0x142a6e330  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BSLookAtModifierInterface(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a6e340  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSLookAtModifierInterface {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSLookAtModifierInterface;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSLookAtModifierInterface(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSLookAtModifierInterface);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSLookAtModifierInterface

// @f4 0x142a6e350  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSLookAtModifierInterface {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSLookAtModifierInterface;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSLookAtModifierInterface(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSLookAtModifierInterface);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSLookAtModifierInterface

// @f4 0x142a6e360  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSLookAtModifierInterface;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSLookAtModifierInterface(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSLookAtModifierInterface);
}

// @f4 0x142a6e370  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BSLookAtModifierInterface {
extern float DEG_1_BSLookAtModifierInterface;
extern float DEG_15_BSLookAtModifierInterface;

// Derives one global setting from another at startup.
void init_DEG_15_BSLookAtModifierInterface()
{
    DEG_15_BSLookAtModifierInterface = DEG_1_BSLookAtModifierInterface * 15.0f;
}
}   // namespace ns_init_DEG_15_BSLookAtModifierInterface

// @f4 0x142a6e390  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BSLookAtModifierInterface {
extern float DEG_TO_RAD_BSLookAtModifierInterface;
extern float DEG_1_BSLookAtModifierInterface;

void init_DEG_1_BSLookAtModifierInterface()
{
    DEG_1_BSLookAtModifierInterface = DEG_TO_RAD_BSLookAtModifierInterface;
}
}   // namespace ns_init_DEG_1_BSLookAtModifierInterface

// @f4 0x142a6e3b0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BSLookAtModifierInterface[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSLookAtModifierInterface()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BSLookAtModifierInterface, 0);
}

// @f4 0x142a6e3c0  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_BSLookAtModifierInterface;
extern float fBS2HkScaleSC_BSLookAtModifierInterface;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BSLookAtModifierInterface()
{
    fBS2HkScaleSC_BSLookAtModifierInterface = 1.0f / fHk2BSScaleSC_BSLookAtModifierInterface;
}

// @f4 0x142a6e3e0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSLookAtModifierInterface {
extern float DEG_15_BSLookAtModifierInterface;
extern float fMaxAngleToConsiderForwardC_BSLookAtModifierInterface;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BSLookAtModifierInterface()
{
    fMaxAngleToConsiderForwardC_BSLookAtModifierInterface = DEG_15_BSLookAtModifierInterface;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSLookAtModifierInterface

// @f4 0x142a6e400  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BSLookAtModifierInterface {
extern float DEG_1_BSLookAtModifierInterface;
extern float fSmallAngleS_BSLookAtModifierInterface;

void init_Movement_Constants_fSmallAngleS_BSLookAtModifierInterface()
{
    fSmallAngleS_BSLookAtModifierInterface = DEG_1_BSLookAtModifierInterface;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BSLookAtModifierInterface

// @f4 0x142a6e420  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSLookAtModifierInterface {
extern float DEG_1_BSLookAtModifierInterface;
extern float fSmallAngleSpeedS_BSLookAtModifierInterface;

void init_Movement_Constants_fSmallAngleSpeedS_BSLookAtModifierInterface()
{
    fSmallAngleSpeedS_BSLookAtModifierInterface = DEG_1_BSLookAtModifierInterface;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSLookAtModifierInterface

// @f4 0x142a6e440  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_BSLookAtModifierInterface;
extern float vBS2HkScaleSC_BSLookAtModifierInterface;
extern float vBS2HkScaleSC_m128_f32_1_BSLookAtModifierInterface;
extern float vBS2HkScaleSC_m128_f32_2_BSLookAtModifierInterface;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_BSLookAtModifierInterface()
{
    vBS2HkScaleSC_BSLookAtModifierInterface = fBS2HkScaleSC_BSLookAtModifierInterface;
    vBS2HkScaleSC_m128_f32_1_BSLookAtModifierInterface = fBS2HkScaleSC_BSLookAtModifierInterface;
    vBS2HkScaleSC_m128_f32_2_BSLookAtModifierInterface = fBS2HkScaleSC_BSLookAtModifierInterface;
}

// @f4 0x142a6e470  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BSLookAtModifierInterface {
extern float fHk2BSScaleSC_BSLookAtModifierInterface;
extern float vHk2BSScaleSC_BSLookAtModifierInterface;
extern float vHk2BSScaleSC_m128_f32_1_BSLookAtModifierInterface;
extern float vHk2BSScaleSC_m128_f32_2_BSLookAtModifierInterface;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_BSLookAtModifierInterface()
{
    vHk2BSScaleSC_BSLookAtModifierInterface = fHk2BSScaleSC_BSLookAtModifierInterface;
    vHk2BSScaleSC_m128_f32_1_BSLookAtModifierInterface = fHk2BSScaleSC_BSLookAtModifierInterface;
    vHk2BSScaleSC_m128_f32_2_BSLookAtModifierInterface = fHk2BSScaleSC_BSLookAtModifierInterface;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BSLookAtModifierInterface

// @f4 0x142bc3610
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

// @f4 0x142bc3670
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSLookAtModifierInterface {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSLookAtModifierInterface()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSLookAtModifierInterface

// @f4 0x142bc3680
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSLookAtModifierInterface()
{
}

// @f4 0x142bc3690
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSLookAtModifierInterface {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSLookAtModifierInterface()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSLookAtModifierInterface
