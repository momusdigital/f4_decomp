// Functions of game/ai/detection/ActorKnowledge in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "intrin.h"
#include <emmintrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include <float.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/Collector.h"
#include "shared/Form.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "shared/RefBase.h"
#include "MemoryManager.h"
#include "types/DetectionListener.h"
#include "AITimeStamp.h"
#include "types/ActorKnowledge.h"
#include "enums/BSContainer.h"

// @f4 0x140f5d120  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ActorKnowledge_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool ActorKnowledge_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_ActorKnowledge_lambda_3917b636_operator_call

// @f4 0x140f5d170  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ActorKnowledge_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ActorKnowledge_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_ActorKnowledge_lambda_4b841932_operator_call

// @f4 0x140f5d1d0  game/ai/AIProcess.h:1380
namespace ns_ActorKnowledge_lambda_22f64589_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int ActorKnowledge_lambda_22f64589_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_ActorKnowledge_lambda_22f64589_operator_call

// @f4 0x140f5d200  game/ai/AIProcess.h:1395
namespace ns_ActorKnowledge_lambda_76f81561_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int ActorKnowledge_lambda_76f81561_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_ActorKnowledge_lambda_76f81561_operator_call

// @f4 0x140f5d560  game/ai/detection/ActorKnowledge.cpp:92
namespace ns_ActorKnowledge_RemoveDetectionListener {
// The refcounted object stored in the array.  src: reasoned name
class DetectionListener
{
public:
    virtual void Slot0();                          // 0x00
    virtual void DeleteThis();                          // 0x08
    virtual void DetectionUpdated();                          // 0x10
    virtual void DetectionListenerAdded();                          // 0x18
    virtual void OnRemoved(void* pOwner);          // 0x20
};

// The pointer array (BSTArray layout).  src: reasoned name
struct RefArray
{
    DetectionListener** m_ppData;  // 0x00
    uint32_t m_uiCapacity; // 0x08
    uint32_t m_auUnk00C;   // 0x0c
    uint32_t m_uiSize;     // 0x10
};

// The owner of the array and its lock.  src: reasoned name
struct ActorKnowledge
{
    uint8_t m_auUnk000[0x30];
    RefArray ListenerArray;     // 0x30
    uint8_t m_auUnk048[0x08];
    BSSpinLock m_kLock;    // 0x50
    void RemoveDetectionListener(DetectionListener* pObject);
};

extern "C" void BSSpinLock_Lock(BSSpinLock* pLock, uint32_t uiFlags);
extern "C" void BSTArray_NiPointer_DetectionListener_BSTArrayHeapAllocator_RemoveFast_uint(RefArray* pArray, uint32_t uiIndex, uint32_t uiCount);

static __forceinline void Unlock(BSSpinLock* pLock)
{
    uint32_t uiOldCount = pLock->lockCount;
    uint32_t uiNewCount = uiOldCount - 1;
    if (uiNewCount == 0)
    {
        pLock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&pLock->lockCount, uiNewCount, uiOldCount);
    }
    else
    {
        _InterlockedDecrement((long*)&pLock->lockCount);
    }
}

struct LockRef
{
    BSSpinLock* m_pLock;
};

void ActorKnowledge::RemoveDetectionListener(DetectionListener* apListener)
{
    {
        LockRef kLock = { &m_kLock };
        BSSpinLock_Lock(kLock.m_pLock, 0);
        RefArray* pArray = &ListenerArray;
        uint32_t uiIndex = 0xFFFFFFFF;
        for (uint32_t i = 0; i < pArray->m_uiSize && uiIndex == 0xFFFFFFFF; ++i)
        {
            if (pArray->m_ppData[i] == apListener)
                uiIndex = i;
        }
        if (uiIndex != 0xFFFFFFFF)
        {
            apListener->OnRemoved(this);
            BSTArray_NiPointer_DetectionListener_BSTArrayHeapAllocator_RemoveFast_uint(pArray, uiIndex, 1);
        }
        if (kLock.m_pLock != NULL)
            Unlock(kLock.m_pLock);
    }
}
}   // namespace ns_ActorKnowledge_RemoveDetectionListener

// @f4 0x140f5d770  game/ai/detection/ActorKnowledge.cpp:143
extern float AITimer_fTimer;

struct Timestamp
{
    float seconds;
};

struct TimedTarget
{
    uint8_t unk00[0x48];
    Timestamp expiry;
};

struct TimedOwner
{
    uint8_t unk00[0x28];
    TimedTarget* target;

    bool ActorKnowledge_CheckUpdateDetectionState();
};

bool TimedOwner::ActorKnowledge_CheckUpdateDetectionState()
{
    if (target)
    {
        Timestamp t = target->expiry;
        if (!(AITimer_fTimer - t.seconds > 0.0f))
            return false;
    }
    return true;
}

// @f4 0x140f5d7b0  game/ai/detection/ActorKnowledge.cpp:151
namespace ns_ActorKnowledge_UpdateDetectionState {
extern "C" void ActorKnowledge_QueueDetectionListenerUpdate(void* self);
extern "C" float real_ff7fffff;

struct DetectionState {
    void** vtable;
    volatile long refCount;
};

struct ActorKnowledge {
    uint8_t unk00[0x28];
    DetectionState* spDetectionState;
    uint8_t unk30[0x10];
    uint32_t ListenerArray_iSize;
    uint8_t unk44[8];
    uint32_t fDetectionQueuedTimeStamp;
};

extern "C" void ActorKnowledge_UpdateDetectionState(ActorKnowledge* self, DetectionState* apState)
{
    DetectionState* old = self->spDetectionState;
    if (old != apState) {
        if (apState != nullptr) {
            _InterlockedIncrement(&apState->refCount);
        }
        self->spDetectionState = apState;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                reinterpret_cast<void(*)(DetectionState*)>(old->vtable[1])(old);
            }
        }
    }
    float f = real_ff7fffff;
    self->fDetectionQueuedTimeStamp = *reinterpret_cast<uint32_t*>(&f);
    if (self->ListenerArray_iSize != 0) {
        ActorKnowledge_QueueDetectionListenerUpdate(self);
    }
}
}   // namespace ns_ActorKnowledge_UpdateDetectionState

// @f4 0x140f5d820  game/ai/detection/ActorKnowledge.cpp:162
namespace ns_ActorKnowledge_SetDetectionState {
// An intrusively reference-counted object: the vtable sits at offset zero and
// the reference count follows it. Releasing the last reference disposes it.
struct DetectionState {
    virtual void Unk0() = 0;
    virtual void Dispose() = 0;

    volatile long refCount;
};

// Owner of a counted pointer. The pointer lives at 0x28; 0x40 gates a refresh.
struct ActorKnowledge {
    char pad00[0x28];
    DetectionState* spDetectionState;
    char pad30[0x40 - 0x28 - sizeof(DetectionState*)];
    int ListenerArray_iSize;
    char pad44[0x48 - 0x40 - sizeof(int)];
    void SetDetectionState(DetectionState* newValue);
};

void ActorKnowledge_QueueDetectionListenerUpdate(ActorKnowledge* owner);

// Replaces the owned reference, disposing the old object when its last
// reference goes away, and refreshes the owner when requested.
void ActorKnowledge::SetDetectionState(DetectionState* apState)
{
    DetectionState* oldValue = spDetectionState;
    if (oldValue != apState) {
        if (apState) {
            _InterlockedIncrement(&apState->refCount);
        }
        spDetectionState = apState;
        if (oldValue) {
            if (_InterlockedDecrement(&oldValue->refCount) == 0) {
                oldValue->Dispose();
            }
        }
    }
    if (ListenerArray_iSize) {
        ActorKnowledge_QueueDetectionListenerUpdate(this);
    }
}
}   // namespace ns_ActorKnowledge_SetDetectionState

// @f4 0x140f5d870  game/ai/detection/ActorKnowledge.cpp:171
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class CountedObject {
public:
    virtual ~CountedObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: reasoned name. An object holding a counted reference at +0x28.
struct HolderAt18 {
    char unk00[0x28];
    CountedObject* object;  // 28
};

// src: reasoned name (a reset, written out). Forgets the reference at +0x28 and releases it.
void ActorKnowledge_ClearDetectionState(HolderAt18* holder)
{
    CountedObject* held = holder->object;
    if (held) {
        holder->object = 0;
        if (_InterlockedDecrement(&held->refCount) == 0) {
            held->DeleteThis();
        }
    }
}

// @f4 0x140f5d9e0  game/ai/detection/ActorKnowledge.cpp:336
namespace ns_ActorKnowledge_LoadGame {
struct SaveStream;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

void BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(SaveStream* stream, uint32_t* formID);
void BGSLoadGameBuffer_LoadDataEndian(SaveStream* stream, void* data, uint32_t size, uint32_t elementSize);
void AITimeStamp_LoadGame(AITimeStamp* state, SaveStream* stream);

// Allocates memory from the game heap, setting the heap up first if needed.
inline void* GameHeapAllocate(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// Reference-counted engine object (NiRefObject: count at 0x08, slot 1 deletes it).
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 0x08
};

// Optional sub-record (0x58 bytes, game heap).
struct DetectionState : NiRefObject
{
    uint8_t pad10[0x58 - 0x10];
};

DetectionState* DetectionState_ctor(DetectionState* memory);
void DetectionState_LoadGame(DetectionState* record, SaveStream* stream);

// Counted pointer (NiPointer).
template <class T>
struct NiPointer
{
    T* object;

    NiPointer& operator=(T* newObject)
    {
        T* oldObject = object;
        if (oldObject != newObject)
        {
            if (newObject)
                _InterlockedIncrement(&newObject->refCount);
            object = newObject;
            if (oldObject && !_InterlockedDecrement(&oldObject->refCount))
                oldObject->DeleteThis();
        }
        return *this;
    }
};

// A record restored from a save game.
struct ActorKnowledge
{
    uint8_t pad00[0x10];
    uint32_t hOwner;              // 0x10
    uint32_t hTarget;             // 0x14
    uint8_t pad18[0x28 - 0x18];
    NiPointer<DetectionState> sub;      // 0x28
    uint8_t pad30[0x48 - 0x30];
    uint32_t iFlags;                // 0x48
    AITimeStamp fDetectionQueuedTimeStamp;             // 0x4c

    void ActorKnowledge_LoadGame(SaveStream* stream);
};

// Loads the record's ids, value and state, then the optional sub-record.
void ActorKnowledge::ActorKnowledge_LoadGame(SaveStream* apLoadGameBuffer)
{
    BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(apLoadGameBuffer, &hOwner);
    BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(apLoadGameBuffer, &hTarget);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &iFlags, 4, 4);
    AITimeStamp_LoadGame(&fDetectionQueuedTimeStamp, apLoadGameBuffer);
    bool bdetectionState = false;
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &bdetectionState, 1, 1);
    if (bdetectionState)
    {
        DetectionState* memory = (DetectionState*)GameHeapAllocate(sizeof(DetectionState));
        sub = memory ? DetectionState_ctor(memory) : 0;
        DetectionState_LoadGame(sub.object, apLoadGameBuffer);
    }
}
}   // namespace ns_ActorKnowledge_LoadGame

// @f4 0x140f5de00  game/ai/detection/ActorKnowledge.cpp:225
struct Arg {
    void* p;
};

extern void* pDetectionManager;

bool DetectionManager_QueueDetectionRequest(void*, Arg, uint32_t);

bool ActorKnowledge_QueueDetectionRequest(Arg a, uint32_t b)
{
    return DetectionManager_QueueDetectionRequest(pDetectionManager, a, b);
}

// @f4 0x140f5e030  game/ai/detection/ActorKnowledge.cpp:285
namespace ns_ActorKnowledge_QueueDetectionListenerUpdate {
extern uint32_t ActorKnowledge_QueuedDetectionListenerLock;
extern long ActorKnowledge_QueuedDetectionListenerLock_uiLockCount;
extern uint64_t* ActorKnowledge_QueuedDetectionListenerArray;
extern uint32_t ActorKnowledge_QueuedDetectionListenerArray_iAllocSize;
extern uint32_t ActorKnowledge_QueuedDetectionListenerArray_iSize;
extern void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;

extern void BSSpinLock_Lock(void* a1, const char* a2);
extern uint32_t BSTArrayBase_AddUninitialized(void* a1, void* a2, uint32_t a3, uint32_t a4);

struct BSTArrayAllocatorFunctor {
    void* vftable;
    void* m_allocator;
};

void ActorKnowledge_QueueDetectionListenerUpdate(uint64_t apKnowledge) {
    BSSpinLock_Lock(&ActorKnowledge_QueuedDetectionListenerLock, 0);
    uint32_t size = ActorKnowledge_QueuedDetectionListenerArray_iSize;
    uint32_t found = 0xFFFFFFFF;
    uint32_t i = 0;
    if (size != 0) {
        uint64_t* data = ActorKnowledge_QueuedDetectionListenerArray;
        do {
            if (found != 0xFFFFFFFF) {
                break;
            }
            if (*data == apKnowledge) {
                found = i;
            }
            ++i;
            ++data;
        } while (i < size);
        if (found != 0xFFFFFFFF) {
            goto unlock;
        }
    }
    {
        BSTArrayAllocatorFunctor functor;
        functor.vftable = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.m_allocator = &ActorKnowledge_QueuedDetectionListenerArray;
        uint32_t idx = BSTArrayBase_AddUninitialized(&ActorKnowledge_QueuedDetectionListenerArray_iSize, &functor, ActorKnowledge_QueuedDetectionListenerArray_iAllocSize, 8);
        if (idx != 0xFFFFFFFF) {
            uint64_t* dst = ActorKnowledge_QueuedDetectionListenerArray + idx;
            if (dst) {
                *dst = apKnowledge;
                if (apKnowledge) {
                    _InterlockedIncrement((long*)(apKnowledge + 8));
                }
            }
        }
    }
unlock:
    long lockCount = ActorKnowledge_QueuedDetectionListenerLock_uiLockCount;
    if (lockCount - 1 == 0) {
        ActorKnowledge_QueuedDetectionListenerLock = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&ActorKnowledge_QueuedDetectionListenerLock_uiLockCount, 0, lockCount);
    } else {
        _InterlockedDecrement(&ActorKnowledge_QueuedDetectionListenerLock_uiLockCount);
    }
}
}   // namespace ns_ActorKnowledge_QueueDetectionListenerUpdate

// @f4 0x140f5e140  game/ai/detection/ActorKnowledge.cpp:118
struct Cls {
    void* unk00;
    uint8_t* unk08;
    void* unk10;
    int* unk18;
};

extern "C" int ActorKnowledge_lambda_9a28fc3d_operator_call(Cls* self, void** splistener, uint8_t* abRemove)
{
    void* rcx = *splistener;
    void* rax = self->unk00;
    void** r9 = *reinterpret_cast<void***>(rcx);
    void* rdx = *reinterpret_cast<void**>(rax);
    int eax = reinterpret_cast<int(*)(void*, void*)>(r9[2])(rcx, rdx);
    if (eax != 0 && *self->unk08 == 0) {
        int* rcx2 = self->unk18;
        if (eax > *rcx2) {
            *rcx2 = eax;
        }
    } else {
        void* rcx3 = *splistener;
        void* rdx3 = self->unk10;
        void** rax3 = *reinterpret_cast<void***>(rcx3);
        reinterpret_cast<void(*)(void*, void*)>(rax3[4])(rcx3, rdx3);
        *abRemove = 1;
    }
    return 1;
}

// @f4 0x140f5e1c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ActorKnowledge_lambda_d59aa836_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool ActorKnowledge_lambda_d59aa836_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_ActorKnowledge_lambda_d59aa836_operator_call

// @f4 0x140f5e240  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ActorKnowledge_lambda_17705738_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool ActorKnowledge_lambda_17705738_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_ActorKnowledge_lambda_17705738_operator_call

// @f4 0x140f5e2d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ActorKnowledge_lambda_583890d7_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool ActorKnowledge_lambda_583890d7_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_ActorKnowledge_lambda_583890d7_operator_call

// @f4 0x140f5e2f0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool ActorKnowledge_lambda_583890d7_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}

// @f4 0x140f5e340  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ActorKnowledge_lambda_0271a65b_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ActorKnowledge_lambda_0271a65b_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_ActorKnowledge_lambda_0271a65b_operator_call

// @f4 0x140f5e390  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ActorKnowledge_lambda_0271a65b_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ActorKnowledge_lambda_0271a65b_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_ActorKnowledge_lambda_0271a65b_helper_func_cdecl

// @f4 0x140f5e430  game/ai/AIProcess.h:1441
namespace ns_ActorKnowledge_lambda_1bc1e0fb_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int ActorKnowledge_lambda_1bc1e0fb_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_ActorKnowledge_lambda_1bc1e0fb_operator_call

// @f4 0x140f5e470  game/ai/AIProcess.h:1453
namespace ns_ActorKnowledge_lambda_a1a85ba5_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int ActorKnowledge_lambda_a1a85ba5_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_ActorKnowledge_lambda_a1a85ba5_operator_call

// @f4 0x140f5e4b0  game/ai/AIProcess.h:1441
namespace ns_ActorKnowledge_lambda_d55cf89d_operator_call {

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t ActorKnowledge_lambda_d55cf89d_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_ActorKnowledge_lambda_d55cf89d_operator_call

// @f4 0x140f5e4e0  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_ActorKnowledge {

struct RefPointer {
    RefPointer(ActorKnowledge* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->m_uiRefCount));
        }
    }
    ActorKnowledge* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_Add_ActorKnowledge(RefArray* array, ActorKnowledge* aP0)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(aP0);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_ActorKnowledge

// @f4 0x140f5e550  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_DetectionListener {
struct DetectionListener { // src: PDB 1.10.155
    char pad[8];
    volatile long refCount; // +8 m_uiRefCount
};

// BSTArray<NiPointer<DetectionListener>,BSTArrayHeapAllocator> // src: PDB 1.10.155
struct DetectionListenerArray {
    DetectionListener** buffer; // +0x00 pBuffer
    unsigned int allocSize;     // +0x08 iAllocSize
    unsigned int pad;           // +0x0c
    char base;                  // +0x10 BSTArrayBase
};

// The allocator functor passed to BSTArrayBase::AddUninitialized. // src: PDB 1.10.155
struct DetectionListenerAllocatorFunctor {
    const void* vftable;
    DetectionListenerArray* owner;
};

extern const unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[]; // allocator functor vftable

// BSTArrayBase::AddUninitialized  // src: PDB 1.10.155
extern unsigned int BSTArrayBase_AddUninitialized(void* base, void* functor, unsigned int allocSize, unsigned int elemSize);

// BSTArray<NiPointer<DetectionListener>,BSTArrayHeapAllocator>::Add<DetectionListener *>  // src: PDB 1.10.155
unsigned int BSTArray_Add_DetectionListener(DetectionListenerArray* array, DetectionListener* aP0)
{
    DetectionListenerAllocatorFunctor functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.owner = array;
    unsigned int index = BSTArrayBase_AddUninitialized(&array->base, &functor, array->allocSize, 8u);
    if (index != 0xFFFFFFFFu) {
        DetectionListener** slot = &array->buffer[index];
        if (slot != nullptr) {
            *slot = aP0;
            if (aP0 != nullptr)
                _InterlockedIncrement(&aP0->refCount);
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_DetectionListener

// @f4 0x140f5e7b0  bscore/bstarrayalg.h:197
namespace ns_Find_ActorKnowledge {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_ActorKnowledge(Arr* arArray, void* arValue, uint32_t aiStartIndex)
{
    int result = -1;
    uint32_t count = arArray->count;
    for (uint32_t i = aiStartIndex; i < count && result == -1; ++i) {
        if (((void**)arArray->data)[i] == *(void**)arValue)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_ActorKnowledge

// @f4 0x140f5e800  bscore/bstarrayalg.h:197
namespace ns_Find_DetectionListener {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_DetectionListener(Arr* arArray, void* arValue, uint32_t aiStartIndex)
{
    int result = -1;
    uint32_t count = arArray->count;
    for (uint32_t i = aiStartIndex; i < count && result == -1; ++i) {
        if (((void**)arArray->data)[i] == *(void**)arValue)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_DetectionListener

// @f4 0x140f5e850  bscore/bstarrayalg.h:220
namespace ns_Find_NiPointer_DetectionListener_BSTArrayHeapAllocator_DetectionListener {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_NiPointer_DetectionListener_BSTArrayHeapAllocator_DetectionListener(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_NiPointer_DetectionListener_BSTArrayHeapAllocator_DetectionListener

// @f4 0x140f5e8a0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_ActorKnowledge {
struct PointerArray
{
    void** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    bool IsInArray_ActorKnowledge(void* const& value) const;
};

bool PointerArray::IsInArray_ActorKnowledge(void* const& arValue) const
{
    int32_t foundIndex = -1;
    uint32_t index = 0;
    if (count)
    {
        size_t byteOffset = 0;
        do
        {
            if (foundIndex != -1)
                break;
            const uint8_t* data = reinterpret_cast<const uint8_t*>(entries);
            if (*reinterpret_cast<void* const*>(data + byteOffset) == arValue)
                foundIndex = index;
            ++index;
            byteOffset += sizeof(void*);
        } while (index < count);
    }
    return foundIndex != -1;
}
}   // namespace ns_IsInArray_ActorKnowledge

// @f4 0x140f5e900  bscore/bstarrayalg.h:310
namespace ns_IsInArray_NiPointer_ActorKnowledge_BSTArrayHeapAllocator_ActorKnowledge {
// Private type for IsInArray_NiPointer_ActorKnowledge_BSTArrayHeapAllocator_ActorKnowledge (shared headers do not define it yet — Q5 debt).
struct PointerArray {
    void** items;              // 0x000
    char pad0008[8];
    unsigned int count;        // 0x010
};

// True when one of the array's entries equals the referenced candidate;
// reports the first index in found.
bool IsInArray_NiPointer_ActorKnowledge_BSTArrayHeapAllocator_ActorKnowledge(PointerArray* arArray, void* const* arValue)
{
    int found = -1;

    for (unsigned int i = 0; i < arArray->count; ++i) {
        if (found != -1) {
            break;
        }
        if (arArray->items[i] == *arValue) {
            found = i;
        }
    }

    return found != -1;
}
}   // namespace ns_IsInArray_NiPointer_ActorKnowledge_BSTArrayHeapAllocator_ActorKnowledge

// @f4 0x140f5e960  bscore/bstarrayalg.h:305
namespace ns_IsInArray_NiPointer_DetectionListener_ArrayEqualFunctor {
// The same machine code as IsInArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>,BSTArrayHeapAllocator,BSTEventSink<MovementMessageUpdateRequestImmediate>*>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator>&,BSTEventSink<MovementMessageUpdateRequestImmediate>*&,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>&) (0x14001d910); the declarations below are named after that copy's types.

struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTEventSink<MovementMessageUpdateRequestImmediate>*>: tells whether two items are the same.
struct BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor {
    bool operator()(const BSTEventSinkMovementMessageUpdateRequestImmediate* a, const BSTEventSinkMovementMessageUpdateRequestImmediate* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_NiPointer_DetectionListener_ArrayEqualFunctor(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& arArray, BSTEventSinkMovementMessageUpdateRequestImmediate*& arValue, BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_NiPointer_DetectionListener_ArrayEqualFunctor

// @f4 0x140f5e9c0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_NiPointer_DetectionListener {
// The same machine code as IsInArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>,BSTArrayHeapAllocator,BSTEventSink<MovementMessageUpdateRequestImmediate>*>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator>&,BSTEventSink<MovementMessageUpdateRequestImmediate>*&,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>&) (0x14001d910); the declarations below are named after that copy's types.

struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTEventSink<MovementMessageUpdateRequestImmediate>*>: tells whether two items are the same.
struct BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor {
    bool operator()(const BSTEventSinkMovementMessageUpdateRequestImmediate* a, const BSTEventSinkMovementMessageUpdateRequestImmediate* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_NiPointer_DetectionListener(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& arArray, BSTEventSinkMovementMessageUpdateRequestImmediate*& arValue, BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_NiPointer_DetectionListener

// @f4 0x140f5ea20  bscore/BSTArray.inl:43
namespace ns_BSTArray_NiPointer_ActorKnowledge_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NiPointer_ActorKnowledge_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NiPointer_ActorKnowledge_BSTArrayHeapAllocator_ctor

// @f4 0x140f5ea40  bscore/BSTArray.inl:43
namespace ns_BSTArray_NiPointer_DetectionListener_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NiPointer_DetectionListener_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NiPointer_DetectionListener_BSTArrayHeapAllocator_ctor

// @f4 0x140f5ead0  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPointer_ActorKnowledge_BSTArrayHeapAllocator_dtor {
struct Elem { RefBase* obj; };

struct ScrapArr {
    Elem* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_NiPointer_ActorKnowledge_BSTArrayHeapAllocator_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr::BSTArray_NiPointer_ActorKnowledge_BSTArrayHeapAllocator_dtor() {
    Elem* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace ns_BSTArray_NiPointer_ActorKnowledge_BSTArrayHeapAllocator_dtor

// @f4 0x140f5eb40  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPointer_DetectionListener_BSTArrayHeapAllocator_dtor {
struct Elem { RefBase* obj; };

struct ScrapArr {
    Elem* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_NiPointer_DetectionListener_BSTArrayHeapAllocator_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr::BSTArray_NiPointer_DetectionListener_BSTArrayHeapAllocator_dtor() {
    Elem* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace ns_BSTArray_NiPointer_DetectionListener_BSTArrayHeapAllocator_dtor

// @f4 0x140f5ebf0
namespace ns_ActorKnowledge_dtor {
extern "C" void BSTArray_NiPointer_DetectionListener_BSTArrayHeapAllocator_dtor(void* self);
extern "C" void* NiRefObject_vftable;
extern "C" volatile long NiRefObject_ms_uiObjects;

struct NiRefObject {
    void* vtable;
    volatile long refCount;
};

struct ActorKnowledge {
    void* vtable;
    uint8_t unk08[0x20];
    NiRefObject* spDetectionState;
    uint8_t unk30[0x30];
};

extern "C" void ActorKnowledge_dtor(ActorKnowledge* self)
{
    BSTArray_NiPointer_DetectionListener_BSTArrayHeapAllocator_dtor(reinterpret_cast<uint8_t*>(self) + 0x30);
    NiRefObject* ref = self->spDetectionState;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(ref);
            reinterpret_cast<void(*)(void*)>(vt[1])(ref);
        }
    }
    self->vtable = &NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
}
}   // namespace ns_ActorKnowledge_dtor

// @f4 0x140f5ec40  gamebryo/corelibs/nimain/nismartpointer.h:155
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_DetectionState_operator_assign_ActorKnowledge(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}

// @f4 0x140f5ed30
namespace ns_NiPointer_ActorKnowledge_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* NiPointer_ActorKnowledge_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_NiPointer_ActorKnowledge_scalar_deleting_dtor

// @f4 0x140f5eda0
namespace ns_NiPointer_DetectionListener_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* NiPointer_DetectionListener_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_NiPointer_DetectionListener_scalar_deleting_dtor

// @f4 0x140f5ee10
namespace ns_ActorKnowledge_scalar_deleting_dtor {
struct ActorKnowledge;
struct DetectionState;

struct ActorKnowledge
{
    void* m0; // +0x0
    uint8_t pad8[0x20];
    DetectionState* spDetectionState; // +0x28
    unsigned char m30; // +0x30
};

struct DetectionState
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern int NiRefObject_ms_uiObjects;
extern unsigned char NiRefObject_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BSTArray_NiPointer_DetectionListener_BSTArrayHeapAllocator_dtor(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* ActorKnowledge_scalar_deleting_dtor(ActorKnowledge* apArg1, int apArg2)
{
    BSTArray_NiPointer_DetectionListener_BSTArrayHeapAllocator_dtor(&apArg1->m30, apArg2);
    if (apArg1->spDetectionState != 0)
    {
        DetectionState* value2 = apArg1->spDetectionState;
        if (_InterlockedDecrement((long*)&apArg1->spDetectionState->m_uiRefCount) == 0)
        {
            value2->DeleteThis();
        }
    }
    apArg1->m0 = NiRefObject_vftable;
    _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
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
}   // namespace ns_ActorKnowledge_scalar_deleting_dtor

// @f4 0x140f5eea0  bscore/BSTArray.inl:731
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_NiPointer_ActorKnowledge_BSTArrayHeapAllocator_AddUninitialized(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}

// @f4 0x140f5eee0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_DetectionListener {
struct NiPointerDetectionListener;  // NiPointer<DetectionListener>

// BSTArray<NiPointer<DetectionListener>, BSTArrayHeapAllocator>
struct NiPointerDetectionListenerArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerDetectionListenerArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<DetectionListener>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_DetectionListener

// @f4 0x140f5ef20  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiPointer_ActorKnowledge_BSTArrayHeapAllocator_Clear {
struct Elem8 {
    RefBase* obj;
};
struct Elem16 {
    RefBase* obj;
    uint64_t unk08;
};

struct ScrapArr {
    Elem8* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_NiPointer_ActorKnowledge_BSTArrayHeapAllocator_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr::BSTArray_NiPointer_ActorKnowledge_BSTArrayHeapAllocator_Clear(bool abFreeMemory) {
    Elem8* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (abFreeMemory) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NiPointer_ActorKnowledge_BSTArrayHeapAllocator_Clear

// @f4 0x140f5efa0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiPointer_DetectionListener_BSTArrayHeapAllocator_Clear {
struct Elem8 {
    RefBase* obj;
};
struct Elem16 {
    RefBase* obj;
    uint64_t unk08;
};

struct ScrapArr {
    Elem8* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_NiPointer_DetectionListener_BSTArrayHeapAllocator_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr::BSTArray_NiPointer_DetectionListener_BSTArrayHeapAllocator_Clear(bool abFreeMemory) {
    Elem8* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (abFreeMemory) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NiPointer_DetectionListener_BSTArrayHeapAllocator_Clear

// @f4 0x140f5f020  bscore/BSTArray.inl:1452
namespace ns_BSTArray_NiPointer_ActorKnowledge_BSTArrayHeapAllocator_DestructItems {
// Object with an intrusive reference count at 0x08.
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;  // 0x08

    void DecRef()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }
};

// Array of counted pointers.
struct RefArray
{
    NiRefObject** items;
};

// Drops the references held by count entries starting at first.
void BSTArray_NiPointer_ActorKnowledge_BSTArrayHeapAllocator_DestructItems(RefArray* array, uint32_t aiStartIndex, uint32_t aiCount)
{
    NiRefObject** item = &array->items[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i, ++item) {
        if (*item)
            (*item)->DecRef();
    }
}
}   // namespace ns_BSTArray_NiPointer_ActorKnowledge_BSTArrayHeapAllocator_DestructItems

// @f4 0x140f5f070  bscore/BSTArray.inl:1452
namespace ns_BSTArray_NiPointer_DetectionListener_BSTArrayHeapAllocator_DestructItems {
struct NiRefObject
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long m_uiRefCount;
};

void BSTArray_NiPointer_DetectionListener_BSTArrayHeapAllocator_DestructItems(NiRefObject*** apThis, unsigned int aiStartIndex, unsigned int aiCount)
{
	NiRefObject** ppEntry = *apThis + aiStartIndex;
	for (unsigned int i = 0; i < aiCount; ++i)
	{
		NiRefObject* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->m_uiRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace ns_BSTArray_NiPointer_DetectionListener_BSTArrayHeapAllocator_DestructItems

// @f4 0x140f5f0f0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_NiPointer_DetectionListener_BSTArrayHeapAllocator_MoveItems {
struct NiPointerDetectionListener;  // NiPointer<DetectionListener>

// BSTArray<NiPointer<DetectionListener>, BSTArrayHeapAllocator>
struct NiPointerDetectionListenerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerDetectionListenerArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 8  /* sizeof(NiPointer<DetectionListener>) */);
}
}   // namespace ns_BSTArray_NiPointer_DetectionListener_BSTArrayHeapAllocator_MoveItems

// @f4 0x140f5f140  bscore/BSTArray.inl:1040
namespace ns_BSTArray_NiPointer_DetectionListener_BSTArrayHeapAllocator_Remove {



// BSTArray<NiPointer<DetectionListener>, BSTArrayHeapAllocator>
struct NiPointerDetectionListenerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Remove(uint32_t index, uint32_t count);  // BSTArray::Remove  // src: modding community (Buffout 4 PDB)
};

// src: PC_PDB_2019 0x140f5f140
// Removes count items from index: releases them and closes the gap (removing them all just empties the array).
void NiPointerDetectionListenerArray::Remove(uint32_t aiIndex, uint32_t aiHowMany)
{
    if (aiHowMany == size) {
        if (data) {
            NiPointer<DetectionListener>* items = (NiPointer<DetectionListener>*)data;
            uint32_t total = size;
            for (uint32_t i = 0; i < total; i++) {
                items[i].~NiPointer<DetectionListener>();
            }
            size = 0;
        }
    } else {
        NiPointer<DetectionListener>* items = (NiPointer<DetectionListener>*)data + aiIndex;
        for (uint32_t i = 0; i < aiHowMany; i++) {
            items[i].~NiPointer<DetectionListener>();
        }
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(NiPointer<DetectionListener>));
        size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_NiPointer_DetectionListener_BSTArrayHeapAllocator_Remove

// @f4 0x140f5f220  bscore/BSTArray.inl:1076
namespace ns_BSTArray_NiPointer_DetectionListener_BSTArrayHeapAllocator_RemoveAt {
class DetectionListener;


// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x140f5f220
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> aWhere)
{
    uint32_t index = IndexOf(aWhere);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<NiPointer<DetectionListener> > BSTArray<NiPointer<DetectionListener>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<NiPointer<DetectionListener> >);
}   // namespace ns_BSTArray_NiPointer_DetectionListener_BSTArrayHeapAllocator_RemoveAt

// @f4 0x140f5f290  bscore/BSTArray.inl:1121
class BSIntrusiveRefCounted {
public:
    virtual ~BSIntrusiveRefCounted();
    virtual void DeleteThis();

    volatile long refCount;
};

struct SmartPtr {
    ~SmartPtr()
    {
        BSIntrusiveRefCounted* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            object->DeleteThis();
        }
    }

    BSIntrusiveRefCounted* ptr;
};

struct Iterator {
    Iterator(SmartPtr* p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    SmartPtr* ptr;
};

struct SmartPtrArray {
    Iterator BSTArray_NiPointer_DetectionListener_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    SmartPtr* Data() { return static_cast<SmartPtr*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator SmartPtrArray::BSTArray_NiPointer_DetectionListener_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    Data()[index].~SmartPtr();
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(SmartPtr));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}

// @f4 0x140f5f350  bscore/BSTArray.inl:1146
namespace ns_BSTArray_NiPointer_DetectionListener_BSTArrayHeapAllocator_RemoveFast_uint {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A BSTArray of counted pointers.
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
	void BSTArray_NiPointer_DetectionListener_BSTArrayHeapAllocator_RemoveFast_uint(uint32_t a_index, uint32_t a_count);
};

// Removes a_count elements from a_index: releases them, then moves the last elements of the array into the gap.
void PointerArray::BSTArray_NiPointer_DetectionListener_BSTArrayHeapAllocator_RemoveFast_uint(uint32_t aiIndex, uint32_t aiHowMany)
{
	uint32_t tail = size - aiIndex - aiHowMany;
	uint32_t moveCount = tail < aiHowMany ? tail : aiHowMany;
	NiPointer<NiRefObject>* items = static_cast<NiPointer<NiRefObject>*>(data) + aiIndex;
	for (uint32_t i = 0; i < aiHowMany; ++i)
		items[i].Release();
	MoveItems(data, aiIndex, size - moveCount, moveCount, sizeof(NiPointer<NiRefObject>));
	size -= aiHowMany;
}
}   // namespace ns_BSTArray_NiPointer_DetectionListener_BSTArrayHeapAllocator_RemoveFast_uint

// @f4 0x142ab2680  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorKnowledge {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorKnowledge();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorKnowledge() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorKnowledge);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorKnowledge

// @f4 0x142ab26b0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ActorKnowledge()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142ab26c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorKnowledge {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorKnowledge();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorKnowledge()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorKnowledge);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorKnowledge

// @f4 0x142ab26d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorKnowledge {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorKnowledge();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorKnowledge()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorKnowledge);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorKnowledge

// @f4 0x142ab26e0  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ActorKnowledge();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ActorKnowledge()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ActorKnowledge);
}

// @f4 0x142ab26f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorKnowledge {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorKnowledge();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorKnowledge()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorKnowledge);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorKnowledge

// @f4 0x142ab2700  game/ai/detection/ActorKnowledge.cpp:25
namespace ns_init_ActorKnowledge_QueuedDetectionListenerArray {
extern unsigned char ActorKnowledge_QueuedDetectionListenerArray[];
extern unsigned char ActorKnowledge_QueuedDetectionListenerArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_ActorKnowledge_QueuedDetectionListenerArray();

void init_ActorKnowledge_QueuedDetectionListenerArray()
{
    BSTArrayHeapAllocator_ctor(ActorKnowledge_QueuedDetectionListenerArray);
    BSTArrayBase_ctor(ActorKnowledge_QueuedDetectionListenerArray_iSize);
    atexit_atonexit(atexit_ActorKnowledge_QueuedDetectionListenerArray);
}
}   // namespace ns_init_ActorKnowledge_QueuedDetectionListenerArray

// @f4 0x142ab2730  game/ai/detection/ActorKnowledge.cpp:24
namespace ns_init_ActorKnowledge_QueuedDetectionListenerLock {
extern uint32_t ActorKnowledge_QueuedDetectionListenerLock_uiLockCount;

void init_ActorKnowledge_QueuedDetectionListenerLock()
{
    ActorKnowledge_QueuedDetectionListenerLock_uiLockCount = 0;
}
}   // namespace ns_init_ActorKnowledge_QueuedDetectionListenerLock

// @f4 0x142ab2740  bscore/bscoremath.h:47
namespace ns_init_DEG_15_ActorKnowledge {
extern float DEG_1_ActorKnowledge;
extern float DEG_15_ActorKnowledge;

// Derives one global setting from another at startup.
void init_DEG_15_ActorKnowledge()
{
    DEG_15_ActorKnowledge = DEG_1_ActorKnowledge * 15.0f;
}
}   // namespace ns_init_DEG_15_ActorKnowledge

// @f4 0x142ab2760  bscore/bscoremath.h:44
namespace ns_init_DEG_1_ActorKnowledge {
extern float DEG_TO_RAD_ActorKnowledge;
extern float DEG_1_ActorKnowledge;

void init_DEG_1_ActorKnowledge()
{
    DEG_1_ActorKnowledge = DEG_TO_RAD_ActorKnowledge;
}
}   // namespace ns_init_DEG_1_ActorKnowledge

// @f4 0x142ab2780  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_ActorKnowledge[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_ActorKnowledge()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_ActorKnowledge, 0);
}

// @f4 0x142ab2790  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_ActorKnowledge {
extern float fHk2BSScaleSC_ActorKnowledge;
extern float fBS2HkScaleSC_ActorKnowledge;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_ActorKnowledge()
{
    fBS2HkScaleSC_ActorKnowledge = 1.0f / fHk2BSScaleSC_ActorKnowledge;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_ActorKnowledge

// @f4 0x142ab27b0  bspathfinding/MovementDefines.h:247
extern float DEG_15_ActorKnowledge;
extern float fMaxAngleToConsiderForwardC_ActorKnowledge;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_ActorKnowledge()
{
    fMaxAngleToConsiderForwardC_ActorKnowledge = DEG_15_ActorKnowledge;
}

// @f4 0x142ab27d0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ActorKnowledge {
extern float DEG_15_ActorKnowledge;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_ActorKnowledge;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ActorKnowledge()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_ActorKnowledge = DEG_15_ActorKnowledge;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ActorKnowledge

// @f4 0x142ab27f0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_ActorKnowledge {
extern float DEG_1_ActorKnowledge;
extern float fSmallAngleS_ActorKnowledge;

void init_Movement_Constants_fSmallAngleS_ActorKnowledge()
{
    fSmallAngleS_ActorKnowledge = DEG_1_ActorKnowledge;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_ActorKnowledge

// @f4 0x142ab2810  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ActorKnowledge {
extern float DEG_1_ActorKnowledge;
extern float fSmallAngleSpeedS_ActorKnowledge;

void init_Movement_Constants_fSmallAngleSpeedS_ActorKnowledge()
{
    fSmallAngleSpeedS_ActorKnowledge = DEG_1_ActorKnowledge;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ActorKnowledge

// @f4 0x142ab2830  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_ActorKnowledge {
extern float fBS2HkScaleSC_ActorKnowledge;
extern float vBS2HkScaleSC_ActorKnowledge;
extern float vBS2HkScaleSC_m128_f32_1_ActorKnowledge;
extern float vBS2HkScaleSC_m128_f32_2_ActorKnowledge;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_ActorKnowledge()
{
    vBS2HkScaleSC_ActorKnowledge = fBS2HkScaleSC_ActorKnowledge;
    vBS2HkScaleSC_m128_f32_1_ActorKnowledge = fBS2HkScaleSC_ActorKnowledge;
    vBS2HkScaleSC_m128_f32_2_ActorKnowledge = fBS2HkScaleSC_ActorKnowledge;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_ActorKnowledge

// @f4 0x142ab2860  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_ActorKnowledge {
extern float fHk2BSScaleSC_ActorKnowledge;
extern float vHk2BSScaleSC_ActorKnowledge;
extern float vHk2BSScaleSC_m128_f32_1_ActorKnowledge;
extern float vHk2BSScaleSC_m128_f32_2_ActorKnowledge;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_ActorKnowledge()
{
    vHk2BSScaleSC_ActorKnowledge = fHk2BSScaleSC_ActorKnowledge;
    vHk2BSScaleSC_m128_f32_1_ActorKnowledge = fHk2BSScaleSC_ActorKnowledge;
    vHk2BSScaleSC_m128_f32_2_ActorKnowledge = fHk2BSScaleSC_ActorKnowledge;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_ActorKnowledge

// @f4 0x142be6c20
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorKnowledge {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorKnowledge()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorKnowledge

// @f4 0x142be6c80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorKnowledge {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorKnowledge()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorKnowledge

// @f4 0x142be6c90
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorKnowledge()
{
}

// @f4 0x142be6ca0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ActorKnowledge {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ActorKnowledge()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ActorKnowledge

// @f4 0x142be6cb0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorKnowledge {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorKnowledge()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorKnowledge

// @f4 0x142be6cc0
namespace ns_atexit_ActorKnowledge_QueuedDetectionListenerArray {
struct Object;
struct NiRefObject;

struct Object
{
    NiRefObject* m0; // +0x0
};

struct NiRefObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


extern int ActorKnowledge_QueuedDetectionListenerArray_iSize;
extern void* ActorKnowledge_QueuedDetectionListenerArray;
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);

void atexit_ActorKnowledge_QueuedDetectionListenerArray()
{
    Object* value7 = (Object*)ActorKnowledge_QueuedDetectionListenerArray;
    if (ActorKnowledge_QueuedDetectionListenerArray != 0)
    {
        Object* value6 = (Object*)ActorKnowledge_QueuedDetectionListenerArray;
        if (ActorKnowledge_QueuedDetectionListenerArray_iSize != 0)
        {
            void* value = ActorKnowledge_QueuedDetectionListenerArray;
            int value2 = ActorKnowledge_QueuedDetectionListenerArray_iSize;
            Object* cur = (Object*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m0 != 0)
                {
                    NiRefObject* value5 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m_uiRefCount);
                    if (count0 == 0)
                    {
                        value5->DeleteThis();
                    }
                }
                cur = (Object*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(&ActorKnowledge_QueuedDetectionListenerArray);
        ActorKnowledge_QueuedDetectionListenerArray_iSize = 0;
        value7 = value6;
    }
    BSTArrayBase_dtor(&ActorKnowledge_QueuedDetectionListenerArray_iSize);
    BSTArrayHeapAllocator_dtor(&ActorKnowledge_QueuedDetectionListenerArray);
}
}   // namespace ns_atexit_ActorKnowledge_QueuedDetectionListenerArray
