// Functions of game/ai/combat/CombatBehaviorFlight in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MagicTarget.h"
#include "AITimer.h"
#include "BSReadWriteLock.h"
#include <stdint.h>
#include <intrin.h>
#include "NiRefObject.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include "TESForm.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <type_traits>
#include <new>
#include <float.h>
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <atomic>
#include <string.h>
#include "shared/BGSSaveGameBuffer.h"
#include "shared/BehaviorThread.h"
#include "shared/Collector.h"
#include "shared/CombatBehaviorAction.h"
#include "shared/CombatObjectBase.h"
#include "shared/ConstructedObject.h"
#include "shared/DispatchObject.h"
#include "shared/EntryFilter.h"
#include "shared/EntryManager.h"
#include "shared/FixedString.h"
#include "shared/HandleOwner.h"
#include "shared/InitializedOwner.h"
#include "shared/InstancePool.h"
#include "shared/ManagedObject.h"
#include "shared/PoolState.h"
#include "shared/PopStackObject.h"
#include "shared/RefCounted.h"
#include "shared/Registrant.h"
#include "IMovementInterface.h"
#include "IMovementState.h"
#include "ActorState.h"
#include "Actor.h"
#include "shared/CombatBehaviorStack.h"
#include "BSHandleRefObject.h"
#include "shared/Tail.h"
#include "NiPointer.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "shared/CombatInventory.h"
#include "shared/CombatState.h"
#include "shared/CombatViewController.h"
#include "BSFixedString.h"
#include "shared/Form.h"
#include "BSTArray_inst.h"
#include "fields/CombatBehaviorThread.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "types/CombatGroup.h"
#include "types/CombatBlackboard.h"
#include "types/TESCombatStyle.h"
#include "types/CombatBehaviorTreeNode.h"
#include "types/ScrapHeap.h"
#include "types/CombatBehaviorPerchAttack.h"
#include "enums/BSContainer.h"
#include "types/CombatBehaviorThread.h"

// @f4 0x14114e930  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* CombatBehaviorFlight_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x14114e950  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool CombatBehaviorFlight_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::CombatBehaviorFlight_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x14114e990  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* CombatBehaviorFlight_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x14114e9a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorFlight_lambda_3917b636_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool CombatBehaviorFlight_lambda_3917b636_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiNode((char*)BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_CombatBehaviorFlight_lambda_3917b636_operator_call

// @f4 0x14114e9f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorFlight_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool CombatBehaviorFlight_lambda_4b841932_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_CombatBehaviorFlight_lambda_4b841932_operator_call

// @f4 0x14114efc0  game/ai/combat/CombatBehaviorFlight.cpp:211
namespace ns_CombatBehaviorDiveBomb_Update {
// The per-thread combat context.  src: reasoned name
struct CombatContext;
extern __declspec(thread) CombatContext* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_SetFailed(CombatContext* context, bool flag);
void CombatBehaviorThread_Ascend(CombatContext* context);

// A combat state machine; state 6 ends it, 1..4 are running.  src: reasoned name
class CombatPath {
public:
    virtual void Unknown00();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Update();

    char unknown008[0xc];
    int32_t eState;

    bool IsDone() const { return eState == 6; }
    bool IsRunning() const { return eState >= 1 && eState <= 4; }
};

// src: reasoned name
struct CombatBehaviorDiveBomb {
    CombatPath* task;

    void CombatBehaviorDiveBomb_Update();
};

// Updates the task, then refreshes the thread's combat context unless it is still running.
void CombatBehaviorDiveBomb::CombatBehaviorDiveBomb_Update()
{
    task->Update();
    if (task->IsDone()) {
        CombatContext* context = CombatBehaviorController_pCurrentThread;
        CombatBehaviorThread_SetFailed(context, true);
        CombatBehaviorThread_Ascend(context);
    } else if (!task->IsRunning()) {
        CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
    }
}
}   // namespace ns_CombatBehaviorDiveBomb_Update

// @f4 0x14114f070  game/ai/combat/CombatBehaviorFlight.cpp:232
namespace ns_CombatBehaviorDiveBomb_LoadGame {
// src: reasoned — BSAutoQueuedResource-style shared-pointer assignment (lock inc/dec + virtual release slot 1)
struct BGSLoadFormBuffer {
    virtual void slot0() {}
    virtual void GetVersion() {}
    volatile long ref;   // +0x08
};

struct CombatBehaviorDiveBomb {
    BGSLoadFormBuffer* spPath;       // +0x00
    void LoadGame(BGSLoadFormBuffer* p);
};

extern "C" BGSLoadFormBuffer* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(BGSLoadFormBuffer*);

void CombatBehaviorDiveBomb::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    BGSLoadFormBuffer* np = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    BGSLoadFormBuffer* old = spPath;
    if (old == np) return;
    if (np) _InterlockedIncrement(&np->ref);
    spPath = np;
    if (old) {
        if (_InterlockedDecrement(&old->ref) == 0)
            old->GetVersion();
    }
}
}   // namespace ns_CombatBehaviorDiveBomb_LoadGame

// @f4 0x14114fe60  game/ai/combat/CombatBehaviorFlight.cpp:410
namespace ns_CombatBehaviorHover_Exit {
class Actor;

struct ActorHandle
{
    uint32_t uiHandle;
};


class Actor
{
public:
    uint64_t m_vtable;
    uint64_t m_kBase08;
    uint64_t m_kBase10;
    uint64_t m_kBase18;
    BSHandleRefObject m_kRefObject;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

extern "C" float real_ff7fffff;
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;
extern "C" bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle* apHandle, NiPointer<Actor>* apOut);
extern "C" void Actor_RequestStopHover(Actor* apActor);

struct CachedActorRef
{
    Actor* pCached;
    ActorHandle hActor;
};

struct CombatActorSmartPtr
{
    NiPointer<Actor> spActor;
    Actor* pActor;
    CachedActorRef kRef;
};

class CombatController
{
public:
    uint64_t m_kField00; uint64_t m_kField08; uint64_t m_kField10; uint64_t m_kField18;
    uint64_t m_kField20; uint64_t m_kField28; uint64_t m_kField30; uint64_t m_kField38;
    uint64_t m_kField40; uint64_t m_kField48; uint64_t m_kField50; uint64_t m_kField58;
    uint64_t m_kField60;
    uint32_t m_hAttacker;
    uint32_t m_hTarget;
    uint64_t m_kField70; uint64_t m_kField78; uint64_t m_kField80; uint64_t m_kField88;
    uint64_t m_kField90; uint64_t m_kField98; uint64_t m_kFieldA0; uint64_t m_kFieldA8;
    uint64_t m_kFieldB0; uint64_t m_kFieldB8; uint64_t m_kFieldC0; uint64_t m_kFieldC8;
    uint64_t m_kFieldD0; uint64_t m_kFieldD8; uint64_t m_kFieldE0; uint64_t m_kFieldE8;
    uint64_t m_kFieldF0; uint64_t m_kFieldF8; uint64_t m_kField100; uint64_t m_kField108;
    uint64_t m_kField110; uint64_t m_kField118; uint64_t m_kField120; uint64_t m_kField128;
    uint64_t m_kField130; uint64_t m_kField138; uint64_t m_kField140; uint64_t m_kField148;
    uint64_t m_kField150; uint64_t m_kField158; uint64_t m_kField160; uint64_t m_kField168;
    uint64_t m_kField170;
    Actor* m_pCachedAttacker;
};

class CombatBehaviorController
{
public:
    uint64_t m_kField00; uint64_t m_kField08; uint64_t m_kField10; uint64_t m_kField18;
    uint64_t m_kField20; uint64_t m_kField28; uint64_t m_kField30; uint64_t m_kField38;
    uint64_t m_kField40; uint64_t m_kField48; uint64_t m_kField50; uint64_t m_kField58;
    uint64_t pDefaultThread;
    CombatController* pCombatController;
};

class CombatBehaviorThread
{
public:
    uint64_t m_kField00; uint64_t m_kField08; uint64_t m_kField10; uint64_t m_kField18;
    uint64_t m_kField20; uint64_t m_kField28; uint64_t m_kField30; uint64_t m_kField38;
    uint64_t m_kField40; uint64_t m_kField48; uint64_t m_kField50; uint64_t m_kField58;
    uint64_t m_kField60; uint64_t m_kField68; uint64_t m_kField70; uint64_t m_kField78;
    uint64_t m_kField80; uint64_t m_kField88; uint64_t m_kField90; uint64_t m_kField98;
    uint64_t m_kFieldA0; uint64_t m_kFieldA8; uint64_t m_kFieldB0; uint64_t m_kFieldB8;
    uint64_t m_kFieldC0; uint64_t m_kFieldC8; uint64_t m_kFieldD0; uint64_t m_kFieldD8;
    uint64_t m_kFieldE0; uint64_t m_kFieldE8; uint64_t m_kFieldF0; uint64_t m_kFieldF8;
    uint64_t m_kField100; uint64_t m_kField108; uint64_t m_kField110; uint64_t m_kField118;
    uint64_t m_kField120; uint64_t m_kField128; uint64_t m_kField130; uint64_t m_kField138;
    uint64_t m_kField140; uint64_t m_kField148; uint64_t m_kField150;
    CombatBehaviorController* m_pContext;
};

extern "C" __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

struct AITimer
{
    float fStartTime;
    float fEndTime;
};

class CombatPath;
class CombatTrackTargetAimController;
class CombatBehaviorHover
{
public:
    void Exit();

    CombatPath* m_pPath;
    CombatTrackTargetAimController* m_pAimController;
    AITimer m_kHoverTimer;
    AITimer m_kStrafeTimer;
};

// src: PC_PDB_2019 0x14114fe60
void CombatBehaviorHover::Exit()
{
    if (real_ff7fffff >= m_kHoverTimer.fEndTime)
        return;

    CombatController* pController = CombatBehaviorController_pCurrentThread->m_pContext->pCombatController;
    uint32_t uiHandle = pController->m_hAttacker;
    Actor* pCachedAttacker = pController->m_pCachedAttacker;

    const uint32_t* pHandleSource = pCachedAttacker != 0 ? &BSUntypedPointerHandle_21_5_hNull : &uiHandle;

    CombatActorSmartPtr spattacker;
    spattacker.kRef.pCached = pCachedAttacker;
    uint32_t uiResolvedHandle = *pHandleSource;
    Actor* pSmartActor = 0;
    spattacker.spActor.m_pObject = pSmartActor;
    spattacker.kRef.hActor.uiHandle = uiResolvedHandle;

    Actor* pAttacker = pCachedAttacker;
    if (uiResolvedHandle != 0)
    {
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&spattacker.kRef.hActor, &spattacker.spActor);
        pSmartActor = spattacker.spActor.m_pObject;
        pAttacker = pSmartActor;
        spattacker.pActor = pSmartActor;
    }
    else
    {
        spattacker.pActor = pAttacker;
    }

    if (pAttacker != 0)
        Actor_RequestStopHover(pAttacker);

    if (pSmartActor != 0)
        pSmartActor->m_kRefObject.DecRefCount();
}
}   // namespace ns_CombatBehaviorHover_Exit

// @f4 0x14114ff40  game/ai/combat/CombatBehaviorFlight.cpp:422
namespace ns_CombatBehaviorHover_SaveGame {
struct CombatBehaviorHover_SaveGame_Stream;

void CombatObjectT_Save_CombatObject(CombatBehaviorHover_SaveGame_Stream* stream, void* form); // writes a form reference

struct AITimer
{
    void AITimer_SaveGame(CombatBehaviorHover_SaveGame_Stream* stream); // writes the value
    uint64_t data;
};

// Reasoned: two form references and two values, written in order.
class CombatPath;
class CombatTrackTargetAimController;
struct CombatBehaviorHover
{
    CombatPath*               spPath;  // 0x00
    CombatTrackTargetAimController*               spAimController; // 0x08
    AITimer third;  // 0x10
    AITimer fourth; // 0x18

    void CombatBehaviorHover_SaveGame(CombatBehaviorHover_SaveGame_Stream* stream);
};

void CombatBehaviorHover::CombatBehaviorHover_SaveGame(CombatBehaviorHover_SaveGame_Stream* apSaveGameBuffer)
{
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, spPath);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, spAimController);
    third.AITimer_SaveGame(apSaveGameBuffer);
    fourth.AITimer_SaveGame(apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorHover_SaveGame

// @f4 0x14114ff90  game/ai/combat/CombatBehaviorFlight.cpp:434
namespace ns_CombatBehaviorHover_LoadGame {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class NiRefObject
{
public:
    virtual ~NiRefObject() throw();
    virtual void DeleteThis() throw();
    long m_uiRefCount;                  // 0x08
};

struct Source;
NiRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(Source* source) throw();
void AITimer_LoadGame(void* target, Source* source) throw();

struct CombatBehaviorHover
{
    void CombatBehaviorHover_LoadGame(Source* source);

    NiRefObject* spPath;     // 0x00
    NiRefObject* spAimController;    // 0x08
    char partA[8];                  // 0x10
    char partB[8];                  // 0x18
};

void CombatBehaviorHover::CombatBehaviorHover_LoadGame(Source* apLoadGameBuffer)
{
    NiRefObject* a = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    NiRefObject* old = spPath;
    if (old != a)
    {
        if (a)
            _InterlockedIncrement(&a->m_uiRefCount);
        spPath = a;
        if (old && AtomicDecrement(&old->m_uiRefCount) == 0)
            old->DeleteThis();
    }
    NiRefObject* b = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    old = spAimController;
    if (old != b)
    {
        if (b)
            _InterlockedIncrement(&b->m_uiRefCount);
        spAimController = b;
        if (old && AtomicDecrement(&old->m_uiRefCount) == 0)
            old->DeleteThis();
    }
    AITimer_LoadGame(partA, apLoadGameBuffer);
    AITimer_LoadGame(partB, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorHover_LoadGame

// @f4 0x141150320  game/ai/combat/CombatBehaviorFlight.cpp:494
namespace ns_CombatBehaviorOrbit_SaveGame {
class BGSSaveFormBuffer;
class CombatBehaviorOrbit;
void AITimer_SaveGame(void*, void*);
void CombatObjectT_Save_CombatObject(void*, void*);

void CombatBehaviorOrbit_SaveGame(void* apArg1, void* apSaveGameBuffer)
{
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, *reinterpret_cast<void**>(apArg1));
    AITimer_SaveGame(reinterpret_cast<uint8_t*>(apArg1) + 8, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorOrbit_SaveGame

// @f4 0x141150360  game/ai/combat/CombatBehaviorFlight.cpp:504
namespace ns_CombatBehaviorOrbit_LoadGame {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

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


NiRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* a_source);
void AITimer_LoadGame(AITimer* a_member, void* a_source);

// A reference-counted pointer at +0 and a member at +8, both set from one source by CombatBehaviorOrbit_LoadGame.
struct CombatBehaviorOrbit
{
	NiPointer<NiRefObject> m_pointer;  // 00
	AITimer               OrbitTimer;   // 08

	void CombatBehaviorOrbit_LoadGame(BGSLoadFormBuffer* a_source);
};

void CombatBehaviorOrbit::CombatBehaviorOrbit_LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
	NiRefObject* object = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
	NiRefObject* old = m_pointer.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_pointer.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	AITimer_LoadGame(&OrbitTimer, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorOrbit_LoadGame

// @f4 0x141150c10  game/ai/combat/CombatBehaviorFlight.cpp:630
namespace ns_CombatBehaviorGroundAttack_SaveGame {
class BGSSaveFormBuffer;
class CombatBehaviorGroundAttack;
void AITimer_SaveGame(void*, void*);
void CombatObjectT_Save_CombatObject(void*, void*);

void CombatBehaviorGroundAttack_SaveGame(void* apArg1, void* apSaveGameBuffer)
{
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, *reinterpret_cast<void**>(apArg1));
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(apArg1) + 8));
    AITimer_SaveGame(reinterpret_cast<uint8_t*>(apArg1) + 0x10, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorGroundAttack_SaveGame

// @f4 0x141150c60  game/ai/combat/CombatBehaviorFlight.cpp:641
namespace ns_CombatBehaviorGroundAttack_LoadGame {
// An object shared through a reference count; the count sits at +8 and the second virtual function destroys it.
class NiRefObject {
public:
    virtual void Unk00() throw();
    virtual void Destroy() throw();

    void AddReference() throw() { _InterlockedIncrement(&refCount); }
    void RemoveReference() throw()
    {
        long count = _InterlockedDecrement(&refCount);
        if (IsZero(count)) {
            Destroy();
        }
    }

    volatile long refCount;

private:
    static bool IsZero(const long& count) throw() { return count == 0; }
};

// Holds one reference to a SharedObject.
struct SharedHandle {
    void Assign(NiRefObject* other) throw()
    {
        NiRefObject* previous = object;
        if (previous != other) {
            if (other) {
                other->AddReference();
            }
            object = other;
            if (previous) {
                previous->RemoveReference();
            }
        }
    }

    NiRefObject* object;
};

struct Source;


NiRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(Source* source) throw();
void AITimer_LoadGame(Tail* tail, Source* source) throw();

struct CombatBehaviorGroundAttack {
    void CombatBehaviorGroundAttack_LoadGame(Source* source) throw();

    SharedHandle first;
    SharedHandle second;
    Tail tail;
};

// Takes the two shared objects of the source and then lets the tail part copy the rest.
void CombatBehaviorGroundAttack::CombatBehaviorGroundAttack_LoadGame(Source* apLoadGameBuffer) throw()
{
    first.Assign(CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer));
    second.Assign(CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer));
    AITimer_LoadGame(&tail, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorGroundAttack_LoadGame

// @f4 0x141151200  game/ai/combat/CombatBehaviorFlight.cpp:941
namespace ns_CombatBehaviorLand_SaveGame {
extern "C" void CombatObjectT_Save_CombatObject(void* self, void* value);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t size);

class CombatPath;
class CombatDisableActionController;
struct CombatBehaviorLand {
    CombatPath* spPath;
    CombatDisableActionController* spDisableActionController;
    float fDistance;
};

struct BGSSaveFormBuffer {
    uint64_t unk00;
    void* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

extern "C" void CombatBehaviorLand_SaveGame(const CombatBehaviorLand* self, BGSSaveFormBuffer* apSaveGameBuffer)
{
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, self->spPath);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, self->spDisableActionController);
    float value = self->fDistance;
    uint32_t newSize = apSaveGameBuffer->iBufferPosition + 4;
    if (newSize > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newSize);
    }
    *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(apSaveGameBuffer->Buffer) + apSaveGameBuffer->iBufferPosition) = value;
    apSaveGameBuffer->iBufferPosition = newSize;
}
}   // namespace ns_CombatBehaviorLand_SaveGame

// @f4 0x141151270  game/ai/combat/CombatBehaviorFlight.cpp:952
namespace ns_CombatBehaviorLand_LoadGame {





// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath : public CombatObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatDisableActionController)
class CombatDisableActionController : public CombatObject {
};

// A flight action that counts how many of its kind are running.  src: PC_PDB_2019 CombatBehaviorTrackedFlightAction
template <class T>
class CombatBehaviorTrackedFlightAction : public CombatBehaviorAction {
};

// Lands a flying actor.  src: PC_PDB_2019 CombatBehaviorLand
class CombatBehaviorLand : public CombatBehaviorTrackedFlightAction<CombatBehaviorLand> {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiPointer<CombatPath> spPath;
    NiPointer<CombatDisableActionController> spDisableActionController;
    float fDistance;
};

// Reads the path, the disable-action controller and the distance from a save game.  src: PC_PDB_2019 0x141151270
void CombatBehaviorLand::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    spPath = static_cast<CombatPath*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    spDisableActionController = static_cast<CombatDisableActionController*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    apLoadGameBuffer->LoadDataEndian(&fDistance, 4, 4);
}
}   // namespace ns_CombatBehaviorLand_LoadGame

// @f4 0x141151310  game/ai/combat/CombatBehaviorFlight.cpp:932
namespace ns_CombatBehaviorLand_CheckDistance {
struct Cls {
    uint8_t unk00[0x10];
    float f10;
    uint8_t unk14[0xbc];
    __m128 v0d0;
};

extern "C" bool CombatBehaviorLand_CheckDistance(Cls* self, Cls* apLandMarker, float* arPoint)
{
    float x = arPoint[0];
    float y = arPoint[1];
    float z = arPoint[2];
    __m128 p;
    p.m128_f32[0] = x;
    p.m128_f32[1] = y;
    p.m128_f32[2] = z;
    __m128 diff = _mm_sub_ps(apLandMarker->v0d0, p);
    p.m128_f32[3] = 0.0f;
    float f102 = self->f10 * self->f10;
    float dx = diff.m128_f32[0];
    float dy = diff.m128_f32[1];
    float sum = dx * dx + dy * dy;
    return f102 > sum;
}
}   // namespace ns_CombatBehaviorLand_CheckDistance

// @f4 0x141151750  game/ai/combat/CombatBehaviorFlight.cpp:676
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorPerchAttack_Enter {
#define BSSCRAPARRAY_SPECIAL_MEMBERS


// src: PC_PDB_2019 NiPointer<T>
template <class T>
class NiPointer
{
public:
    explicit NiPointer(T* object = 0) : m_pObject(object) {}

    void Release()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;

private:
    NiPointer(NiPointer&);
};




// src: PC_PDB_2019 BSUntypedPointerHandle<21,5>
template <unsigned int FREE_LIST_BITS, unsigned int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() { }
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) { }
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arHandle)
    {
        iBits = arHandle.iBits;
        return *this;
    }

    unsigned int iBits;
};


typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;


template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;

    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
                                NiPointer<T>& arspOut);
};

// src: PC_PDB_2019 BSPointerHandleSmartPointer<M>: the handle
// manager's own smart pointer, the element type of the collected perch list.
template <class M>
class BSPointerHandleSmartPointer
{
public:
    typename M::ObjectType* m_pObject;
};

typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >
    ObjectRefSmartPointer;

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

// src: PC_PDB_2019 CombatFlagsT<T>
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) { }

    T Flags;
};

// src: reasoned name for the scatter table headers used by the combat and reference maps.
class ScatterTableStorageBase
{
public:
    unsigned int uiFilled;          // +0x00
    unsigned int uiCapacity;        // +0x04
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* pEntries;                 // +0x20
};

class ScatterTableStorage
{
public:
    void* pBuffer;                        // +0x00
    ScatterTableStorageBase Base;       // +0x08
};

// src: PC_PDB_2019 BSTArrayConstIterator
template <class T>
class BSTArrayConstIterator
{
public:
    explicit BSTArrayConstIterator(const T* item) : item(item) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& other) : item(other.item) {}
    BSTArrayConstIterator& operator++() { ++item; return *this; }
    bool operator!=(const BSTArrayConstIterator& other) const { return item != other.item; }
    const T& operator*() const { return *item; }

private:
    const T* item;
};

void BSTArrayBase_ctor(BSTArrayBase* base);

template <class T, class A>
class BSTArray : public A, public BSTArrayBase
{
public:
    BSTArray() { BSTArrayBase_ctor(this); }

    unsigned int QSize() const { return this->size; }

    BSTArrayConstIterator<T> begin() const
    {
        const T* first = QItems();
        if (size == 0)
            first = 0;
        return BSTArrayConstIterator<T>(first);
    }

    BSTArrayConstIterator<T> end() const
    {
        const T* last = 0;
        if (size != 0)
            last = QItems() + size;
        return BSTArrayConstIterator<T>(last);
    }

    template <class Visitor>
    void ForEach(const Visitor& visit) const
    {
        VisitRange(begin(), visit);
    }

    template <class Visitor>
    void VisitRange(BSTArrayConstIterator<T> first, const Visitor& visit) const
    {
        const BSTArrayConstIterator<T> last = end();
        for (; first != last; ++first)
        {
            if (visit(*first) != 1)
                return;
        }
    }

    T* QItems() { return static_cast<T*>(this->QBuffer()); }
    const T* QItems() const { return static_cast<const T*>(this->data); }

    T& QItemAt(size_t anOffset)
    {
        return *reinterpret_cast<T*>(anOffset + static_cast<char*>(this->QBuffer()));
    }
};

class CombatObject;
class CombatPath;
class CombatDisableActionController;
class CombatAimController;
class CombatArea;
class CombatTargetSelector;
class CombatBehaviorController;

// src: PC_PDB_2019 CombatController
class CombatController
{
public:
    uint64_t unk000;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    uint64_t unk020;
    uint64_t Map_pTable;
    uint64_t unk030;
    uint64_t unk038;
    CombatGroup* pCombatGroup;                       // +0x040
    CombatState* pCombatState;                       // +0x048
    CombatInventory* pCombatInventory;               // +0x050
    CombatBlackboard* pCombatBlackboard;             // +0x058
    CombatBehaviorController* pBehaviorController;   // +0x060
    ActorHandle hAttacker;                           // +0x068
    ActorHandle hTarget;                             // +0x06c
    ActorHandle hLastTarget;                         // +0x070
    unsigned int eCurrentStance;                     // +0x074
    unsigned int eDesiredStance;                     // +0x078
    unsigned int unk07c;
    TESCombatStyle* pCurrentCombatStyle;             // +0x080
    AITimer UpdateTimer;                             // +0x088
    float fLowMovementDelta;                         // +0x090
    unsigned int unk094;
    BSTArray<NiPointer<CombatAimController>, BSTArrayHeapAllocator> AimControllerArray;                  // +0x098
    CombatAimController* pActiveAimController;       // +0x0b0
    CombatAimController* pCurrentAimController;      // +0x0b8
    BSTArray<NiPointer<CombatViewController>, BSTArrayHeapAllocator> ViewControllerArray;                 // +0x0c0
    CombatViewController* pActiveViewController;     // +0x0d8
    BSTArray<NiPointer<CombatArea>, BSTArrayHeapAllocator> CombatAreaArray;                     // +0x0e0
    CombatArea* pActiveCombatArea;                   // +0x0f8
    BSTArray<NiPointer<CombatTargetSelector>, BSTArrayHeapAllocator> TargetSelectorArray;                 // +0x100
    NiPointer<CombatTargetSelector> spDefaultTargetSelector;   // +0x118
    CombatTargetSelector* pActiveTargetSelector;     // +0x120
    BSTArray<NiPointer<CombatObject>, BSTArrayHeapAllocator> CombatObjectArray;                   // +0x128
    ScatterTableStorage BehaviorTreeMap;                     // +0x140
    unsigned int uiCacheCount;                       // +0x170
    unsigned int unk174;
    NiPointer<Actor> spCachedAttacker;               // +0x178
    NiPointer<Actor> spCachedTarget;                 // +0x180
    bool bFirstUpdate;                               // +0x188
    bool bStopCombat;                                // +0x189
    bool bStoppingCombat;                            // +0x18a
    bool bPaused;                                    // +0x18b
    bool bInactive;                                  // +0x18c
};


// src: PC_PDB_2019 BSTTuple<T1,T2>
template <class T1, class T2>
class BSTTuple
{
public:
    T1 First;
    T2 Second;
};

// The small array's block: its own storage while the capacity fits, a heap block after that.
template <class T, unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    unsigned int uiCapacity : 31;
    unsigned int bLocal : 1;
    unsigned int uiPad;
    union
    {
        T* pHeap;
        char aLocal[N * sizeof(T)];
    };
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, N>
{
public:
    unsigned int uiSize;
};


// src: PC_PDB_2019 CombatBehaviorThread
class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };

    static CombatBehaviorThread* GetCurrentThread();

    void SetFailed(bool abFailed);      // 0x1410c7fd0
    void Ascend();                      // 0x1410c7be0

    CombatBehaviorStack Stack;                                                      // +0x000
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>
        StackFrameArray;                                                            // +0x010
    unsigned int uiStackPosition;                                                   // +0x120
    unsigned int unk124;
    ObjectPtr ContextPtr;                                                           // +0x128
    const CombatBehaviorTreeNode* pCurrentNode;                                     // +0x138
    const CombatBehaviorTreeNode* pPreviousNode;                                    // +0x140
    int eStatus;                                                                    // +0x148
    int eState;                                                                     // +0x14c
    CombatFlagsT<int> Flags;                                                        // +0x150
    unsigned int uiThreadID;                                                        // +0x154
    CombatBehaviorController* pController;                                          // +0x158
    CombatBehaviorThread* pParentThread;                                            // +0x160
    BSTSmallArray<CombatBehaviorThread*, 4> ChildThreadArray;                       // +0x168
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

inline CombatBehaviorThread* CombatBehaviorThread::GetCurrentThread()
{
    return CombatBehaviorController_pCurrentThread;
}

// src: PC_PDB_2019 CombatBehaviorController
class CombatBehaviorController
{
public:
    ScatterTableStorage ResourceMap;                     // +0x000
    BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator> ThreadArray;                     // +0x030
    BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator> CurrentThreadStack;              // +0x048
    CombatBehaviorThread* pDefaultThread;        // +0x060
    CombatController* pCombatController;         // +0x068
    unsigned int uiNextThreadID;                 // +0x070
};

// An actor named by the combat controller: its cached pointer, and the handle to resolve when
// there is none.
// src: reasoned name for the cached actor and its fallback handle.
struct CombatActorRef
{
    Actor* pActor;
    ActorHandle hActor;
};

// An actor held for the length of a behaviour step: the smart pointer that keeps a resolved actor
// alive, and the pointer to use (the resolved one, or the controller's cached one).
template <class T>
class CombatHandlePtrProxy
{
public:
    explicit CombatHandlePtrProxy(const CombatActorRef& actor) : spActor(0)
    {
        if (actor.hActor.iBits)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(actor.hActor, spActor);
            pActor = spActor.m_pObject;
        }
        else
        {
            pActor = actor.pActor;
        }
    }

    NiPointer<T> spActor;
    T* pActor;
};

// src: PC_PDB_2019 CombatBehaviorAccessors
class CombatBehaviorAccessors
{
public:
    static CombatController* GetCombatController()
    {
        return CombatBehaviorThread::GetCurrentThread()->pController->pCombatController;
    }

    // src: PC_PDB_2019 0x140870280
    static void Fail()
    {
        CombatBehaviorThread* const pThread = CombatBehaviorThread::GetCurrentThread();
        pThread->SetFailed(true);
        pThread->Ascend();
    }
};


struct FindPerchFunctor;

// src: PC_PDB_2019 0x1411567e0
void BSTScatterTableBase_ForEachImpl_FindPerchFunctor(const ScatterTableStorageBase* apTable, FindPerchFunctor& arFunctor);

// src: PC_PDB_2019 LoadedReferenceMap
class LoadedReferenceMap
{
public:
    // src: PC_PDB_2019 0x141156730 (LoadedReferenceMap::ForEach<FindPerchFunctor>)
    void ForEach(FindPerchFunctor& arFunctor) const
    {
        BSReadWriteLock* lock = &Lock;
        lock->LockForRead();
        BSTScatterTableBase_ForEachImpl_FindPerchFunctor(&ReferenceMap.Base, arFunctor);
        if (lock)
            lock->UnlockRead();
    }

    mutable BSReadWriteLock Lock;        // +0x00
    ScatterTableStorage ReferenceMap;  // +0x08
};

// src: PC_PDB_2019 BGSLoadedReferenceCollection
class BGSLoadedReferenceCollection
{
public:
    LoadedReferenceMap ItemsMap;                  // +0x000
    LoadedReferenceMap WeaponsMap;                // +0x038
    LoadedReferenceMap AmmoMap;                   // +0x070
    LoadedReferenceMap ContainersMap;             // +0x0a8
    LoadedReferenceMap ActorsMap;                 // +0x0e0
    LoadedReferenceMap AttractionMap;             // +0x118
    LoadedReferenceMap TeleportDoorMap;           // +0x150
    LoadedReferenceMap FurnitureMap;              // +0x188
    LoadedReferenceMap IdleMarkerMap;             // +0x1c0
    LoadedReferenceMap MovableStaticsMap;         // +0x1f8
    LoadedReferenceMap HeadtrackTargetsMap;       // +0x230
    LoadedReferenceMap PoweredItemsMap;           // +0x268
    LoadedReferenceMap DestructibleObjectsMap;    // +0x2a0
};

extern BGSLoadedReferenceCollection* pLoadedReferenceCollection;

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

void BSTArray_dtor_BSPointerHandleSmartPointer(BSTArray<ObjectRefSmartPointer, BSScrapArrayAllocator>* array);

// src: PC_PDB_2019 FindPerchFunctor
struct FindPerchFunctor
{
    BSScrapArray<ObjectRefSmartPointer> PerchArray;
};

namespace BSTArrayInternal
{
    template <class Manager>
    void SwapElements(BSPointerHandleSmartPointer<Manager>& first,
                      BSPointerHandleSmartPointer<Manager>& second)
    {
        typename Manager::ObjectType* saved = first.m_pObject;
        first.m_pObject = second.m_pObject;
        second.m_pObject = saved;
    }
}

namespace BSRandom
{
    unsigned int UnsignedInt(unsigned int auiLimit);     // 0x141b12c80
}

// src: PC_PDB_2019 0x141156bc0
template <class T, class A>
void Shuffle(BSTArray<T, A>& array)
{
    const unsigned int uiPerchCount = array.QSize();
    if (uiPerchCount > 1)
    {
        unsigned int i = uiPerchCount - 1;
        // Q14: Track a pointer-sized index alongside the random bound.
        size_t nPerch = i;
        while (i != 0)
        {
            const unsigned int j = BSRandom::UnsignedInt(i + 1);
            T& perch = array.QItemAt(nPerch * sizeof(T));
            T& swap = array.QItems()[j];
            --nPerch;
            BSTArrayInternal::SwapElements(perch, swap);
            --i;
        }
    }
}

class CombatBehaviorPerchAttack;

// src: PC_PDB_2019 0x1411544f0
class FindPerchClosure;
int CombatBehaviorFlight_lambda_f9eeca40_operator_call(const FindPerchClosure& closure, const ObjectRefSmartPointer& perch);

// src: reasoned name for the perch-search closure.
class FindPerchClosure
{
public:
    FindPerchClosure(CombatBehaviorPerchAttack* behavior, CombatHandlePtrProxy<Actor>& target,
                    CombatInventory*& inventory, CombatHandlePtrProxy<Actor>& attacker)
        : pBehavior(behavior)
    {
        psptarget = &target;
        ppinventory = &inventory;
        pspattacker = &attacker;
    }

    int operator()(const ObjectRefSmartPointer& perch) const
    {
        return CombatBehaviorFlight_lambda_f9eeca40_operator_call(*this, perch);
    }

    CombatHandlePtrProxy<Actor>* psptarget;             // +0x00
    CombatInventory** ppinventory;         // +0x08
    CombatBehaviorPerchAttack* pBehavior;  // +0x10
    CombatHandlePtrProxy<Actor>* pspattacker;           // +0x18
};

// src: PC_PDB_2019 CombatBehaviorPerchAttack
class CombatBehaviorPerchAttack : public CombatBehaviorAction
{
public:
    void Enter();

    NiPointer<CombatPath> spPath;                                       // +0x00
    NiPointer<CombatDisableActionController> spDisableActionController;  // +0x08
    AITimer WaitTimer;                                                  // +0x10
    AITimer CheckTargetTimer;                                           // +0x18
};

// src: PC_PDB_2019 0x141151750
void CombatBehaviorPerchAttack::Enter()
{
    const CombatController* attackerController = CombatBehaviorAccessors::GetCombatController();
    // Q14: Copy the handles before selecting the cached actor.
    const ActorHandle hattacker = attackerController->hAttacker;
    CombatActorRef attacker;
    attacker.pActor = attackerController->spCachedAttacker.m_pObject;
    attacker.hActor = attacker.pActor ? BSUntypedPointerHandle_21_5_hNull : hattacker;
    CombatHandlePtrProxy<Actor> spattacker(attacker);

    const CombatController* targetController = CombatBehaviorAccessors::GetCombatController();
    const ActorHandle htarget = targetController->hTarget;
    CombatActorRef target;
    target.pActor = targetController->spCachedTarget.m_pObject;
    target.hActor = target.pActor ? BSUntypedPointerHandle_21_5_hNull : htarget;
    CombatHandlePtrProxy<Actor> sptarget(target);

    FindPerchFunctor findPerchFunctor;
    pLoadedReferenceCollection->FurnitureMap.ForEach(findPerchFunctor);

    const unsigned int uiPerchCount = findPerchFunctor.PerchArray.QSize();
    if (uiPerchCount != 0)
    {
        Shuffle(findPerchFunctor.PerchArray);

        CombatInventory* pinventory =
            CombatBehaviorAccessors::GetCombatController()->pCombatInventory;
        findPerchFunctor.PerchArray.ForEach(FindPerchClosure(this, sptarget, pinventory, spattacker));
    }

    if (!spPath.m_pObject)
        CombatBehaviorAccessors::Fail();

    BSTArray_dtor_BSPointerHandleSmartPointer(&findPerchFunctor.PerchArray);
    sptarget.spActor.Release();
    spattacker.spActor.Release();
}
}   // namespace ns_CombatBehaviorPerchAttack_Enter
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")

// @f4 0x141151e90  game/ai/combat/CombatBehaviorFlight.cpp:822
namespace ns_CombatBehaviorPerchAttack_SaveGame {
struct SaveWriter;
struct ExtraData;

struct CombatBehaviorPerchAttack
{
    ExtraData* spPath;
    ExtraData* spDisableActionController;
    void* WaitTimer;
    void* CheckTargetTimer;
    void SaveGame(SaveWriter* writer);
};

void CombatObjectT_Save_CombatObject(SaveWriter* writer, ExtraData* extraData);
void AITimer_SaveGame(void** transform, SaveWriter* writer);

void CombatBehaviorPerchAttack::SaveGame(SaveWriter* apSaveGameBuffer)
{
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, spPath);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, spDisableActionController);
    AITimer_SaveGame(&WaitTimer, apSaveGameBuffer);
    return AITimer_SaveGame(&CheckTargetTimer, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorPerchAttack_SaveGame

// @f4 0x141151ee0  game/ai/combat/CombatBehaviorFlight.cpp:834
namespace ns_CombatBehaviorPerchAttack_LoadGame {





// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath : public CombatObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatDisableActionController)
class CombatDisableActionController : public CombatObject {
};


// Attacks from a perch.  src: PC_PDB_2019 CombatBehaviorPerchAttack
class CombatBehaviorPerchAttack : public CombatBehaviorAction {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiPointer<CombatPath> spPath;
    NiPointer<CombatDisableActionController> spDisableActionController;
    AITimer WaitTimer;
    AITimer CheckTargetTimer;
};

// Reads the path, the disable-action controller and both timers from a save game.  src: PC_PDB_2019 0x141151ee0
void CombatBehaviorPerchAttack::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    spPath = static_cast<CombatPath*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    spDisableActionController = static_cast<CombatDisableActionController*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    WaitTimer.LoadGame(apLoadGameBuffer);
    CheckTargetTimer.LoadGame(apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorPerchAttack_LoadGame

// @f4 0x141151f80  game/ai/combat/CombatBehaviorFlight.cpp:797
namespace ns_CombatBehaviorPerchAttack_CheckTargetAngle {
// CombatBehaviorPerchAttack_CheckTargetAngle: is the target within the allowed heading cone of the actor.


struct Actor
{
    char pad00[0xc8];
    float heading;          // 0xc8
    char pad0cc[4];
    __m128 position;        // 0xd0
};

float NiPoint3_GetZAngleFromVector(NiPoint3* v);
float GetAngleDelta_BGSProcedureActivate(float a, float b);

extern float fCombatPerchMaxTargetAngle_uValue_str;
extern float DEG_1_CombatBehaviorFlight;

bool CombatBehaviorPerchAttack_CheckTargetAngle(const CombatBehaviorPerchAttack* context, Actor* apPerch, Actor* apTarget)
{
    __m128 d = _mm_sub_ps(apTarget->position, apPerch->position);
    NiPoint3 perchTargetVec;
    perchTargetVec.x = _mm_cvtss_f32(d);
    perchTargetVec.y = _mm_cvtss_f32(_mm_shuffle_ps(d, d, 0x55));
    perchTargetVec.z = _mm_cvtss_f32(_mm_shuffle_ps(d, d, 0xaa));
    float diff = GetAngleDelta_BGSProcedureActivate(apPerch->heading, NiPoint3_GetZAngleFromVector(&perchTargetVec));
    return (diff < 0.0f ? -diff : diff) < DEG_1_CombatBehaviorFlight * fCombatPerchMaxTargetAngle_uValue_str;
}
}   // namespace ns_CombatBehaviorPerchAttack_CheckTargetAngle

// @f4 0x141152560  game/ai/combat/CombatBehaviorFlight.cpp:1068
namespace ns_CombatBehaviorFlyingAttack_SaveGame {
uint64_t CombatObjectT_Save_CombatObject(uint64_t, uint64_t);
uint64_t AITimer_SaveGame(uint64_t, uint64_t);
uint64_t BGSSaveGameBuffer_ExpandBuffer(uint64_t, uint32_t);

uint64_t CombatBehaviorFlyingAttack_SaveGame(uint64_t self, uint64_t apSaveGameBuffer)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(self);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, value131);
    const uint64_t value431 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, value431);
    const uint64_t value551 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, value551);
    AITimer_SaveGame(self + 0x24, apSaveGameBuffer);
    const float value791 = *reinterpret_cast<const float*>(self + 0x18);
    const float value841 = *reinterpret_cast<const float*>(self + 0x1c);
    const float value891 = *reinterpret_cast<const float*>(self + 0x20);
    const uint32_t value951 = *reinterpret_cast<const uint32_t*>(apSaveGameBuffer + 0x14);
    const uint32_t value1011 = *reinterpret_cast<const uint32_t*>(apSaveGameBuffer + 0x10);
    if (!((value951 + 12) <= value1011)) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, (value951 + 12));
    }
    const uint32_t value1161 = *reinterpret_cast<const uint32_t*>(apSaveGameBuffer + 0x14);
    const uint64_t value1191 = *reinterpret_cast<const uint64_t*>(apSaveGameBuffer + 0x8);
    *reinterpret_cast<float*>((static_cast<uint64_t>(value1161) + value1191)) = value791;
    *reinterpret_cast<float*>((static_cast<uint64_t>(value1161) + value1191) + 0x4) = value841;
    *reinterpret_cast<float*>((static_cast<uint64_t>(value1161) + value1191) + 0x8) = value891;
    *reinterpret_cast<uint32_t*>(apSaveGameBuffer + 0x14) = (value951 + 12);
    return (static_cast<uint64_t>(value1161) + value1191);
}
}   // namespace ns_CombatBehaviorFlyingAttack_SaveGame

// @f4 0x141152610  game/ai/combat/CombatBehaviorFlight.cpp:1082
namespace ns_CombatBehaviorFlyingAttack_LoadGame {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


// Intrusively reference-counted object (count at +8, DeleteThis in slot 1).
class NiRefObject
{
public:
    virtual void Unk00();
    virtual void DeleteThis();      // 0x08

    void IncRef() { _InterlockedIncrement((long*)&m_uiRefCount); }
    void DecRef()
    {
        if (AtomicDecrement((long*)&m_uiRefCount) == 0)
            DeleteThis();
    }

    uint32_t m_uiRefCount;              // 0x08
};

template <class T>
class SmartPointer
{
public:
    SmartPointer& operator=(T* const& object)
    {
        T* old = pointer;
        if (old != object)
        {
            if (object)
                object->IncRef();
            pointer = object;
            if (old)
                old->DecRef();
        }
        return *this;
    }

    T* pointer;
};

struct SaveStream;

NiRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(SaveStream* stream);       // reads a saved object reference
void AITimer_LoadGame(void* value, SaveStream* stream);
void BGSLoadGameBuffer_LoadDataEndian(SaveStream* stream, void* buffer, uint32_t size, uint32_t elementSize);

struct CombatBehaviorFlyingAttack
{
    void CombatBehaviorFlyingAttack_LoadGame(SaveStream* stream);

    SmartPointer<NiRefObject> first;     // 0x00
    SmartPointer<NiRefObject> second;    // 0x08
    SmartPointer<NiRefObject> third;     // 0x10
    float position[3];                                      // 0x18
    char value24[0x4];                                      // 0x24
};

// Loads the three object references, the 0x24 value and the position from the save stream.
void CombatBehaviorFlyingAttack::CombatBehaviorFlyingAttack_LoadGame(SaveStream* apLoadGameBuffer)
{
    first = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    second = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    third = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    AITimer_LoadGame(value24, apLoadGameBuffer);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, position, sizeof(position), sizeof(float));
}
}   // namespace ns_CombatBehaviorFlyingAttack_LoadGame

// @f4 0x1411529d0  game/ai/combat/CombatBehaviorFlight.cpp:1130
namespace ns_CombatBehaviorOrbitDistant_Update {
// The thread-local holder slot at .tls offset 0x8f0.  src: data in the executable
extern "C" { extern __declspec(thread) void* CombatBehaviorController_pCurrentThread; }

// The queue advance.  src: traced callee
extern "C" void CombatBehaviorThread_Ascend(void* p);

// The object's virtual table; slot 5 is the reset.  src: reasoned name
struct VTable {
    void* m_pad000[5];
    void (*m_pMethod5)(void* self);   // +0x28
};

// The object.  src: reasoned name
struct Obj {
    VTable* m_pVTable;    // +0x00
    uint8_t m_pad008[0xc];
    uint32_t m_uField14;  // +0x14
};

// Resets the object and advances the queue outside the fast range.  src: reasoned name
void CombatBehaviorOrbitDistant_Update(Obj** self)
{
    (*self)->m_pVTable->m_pMethod5(*self);

    uint32_t n = (*self)->m_uField14;
    if (n - 1 > 3)
        CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorOrbitDistant_Update

// @f4 0x141152a50  game/ai/combat/CombatBehaviorFlight.cpp:1147
namespace ns_CombatBehaviorOrbitDistant_LoadGame {
// src: reasoned — BSAutoQueuedResource-style shared-pointer assignment (lock inc/dec + virtual release slot 1)
struct BGSLoadFormBuffer {
    virtual void slot0() {}
    virtual void GetVersion() {}
    volatile long ref;   // +0x08
};

struct CombatBehaviorOrbitDistant {
    BGSLoadFormBuffer* spPath;       // +0x00
    void LoadGame(BGSLoadFormBuffer* p);
};

extern "C" BGSLoadFormBuffer* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(BGSLoadFormBuffer*);

void CombatBehaviorOrbitDistant::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    BGSLoadFormBuffer* np = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    BGSLoadFormBuffer* old = spPath;
    if (old == np) return;
    if (np) _InterlockedIncrement(&np->ref);
    spPath = np;
    if (old) {
        if (_InterlockedDecrement(&old->ref) == 0)
            old->GetVersion();
    }
}
}   // namespace ns_CombatBehaviorOrbitDistant_LoadGame

// @f4 0x141152ae0  game/ai/combat/CombatPathingRequest.h:70
namespace ns_CombatBehaviorFlight_lambda_ffee55dc_operator_call {
struct Node
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node* a_node, Node* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef
{
    Node* node;
};

uint32_t CombatBehaviorFlight_lambda_ffee55dc_operator_call(NodeRef* a_this, Node* arShape)
{
    if ((arShape->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->type][a_this->node->type](arShape, a_this->node) != (bool)(arShape->flags & 1))
    {
        return BSContainer::Continue;
    }
    return BSContainer::Stop;
}
}   // namespace ns_CombatBehaviorFlight_lambda_ffee55dc_operator_call

// @f4 0x141152b50  game/ai/combat/CombatPathingRequest.h:71
namespace ns_CombatBehaviorFlight_lambda_35338c23_operator_call {
struct Node
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node* a_node, Node* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef
{
    Node* node;
};

uint32_t CombatBehaviorFlight_lambda_35338c23_operator_call(NodeRef* a_this, Node* arShape)
{
    if ((arShape->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->type][a_this->node->type](arShape, a_this->node) != (bool)(arShape->flags & 1))
    {
        return BSContainer::Continue;
    }
    return BSContainer::Stop;
}
}   // namespace ns_CombatBehaviorFlight_lambda_35338c23_operator_call

// @f4 0x141152bc0  game/ai/combat/CombatPathingRequest.h:72
namespace ns_CombatBehaviorFlight_lambda_56b90079_operator_call {
struct Node {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*PredFn)(Node*, Node*);
extern PredFn** CombatMathUtilities_pCheckIntersectionFunctionArray;

// src: reasoned name (evaluate node predicate via 2D dispatch table)
int CombatBehaviorFlight_lambda_56b90079_operator_call(Node** a, Node* arShape) {
    if ((arShape->flags & 0x80) != 0) {
        Node* n = *a;
        if (CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->type][n->type](arShape, n) != ((arShape->flags & 1) != 0)) {
            return false;
        }
    }
    return true;
}
}   // namespace ns_CombatBehaviorFlight_lambda_56b90079_operator_call

// @f4 0x141152c30  game/ai/AIProcess.h:1380
namespace ns_CombatBehaviorFlight_lambda_d2a81b93_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int CombatBehaviorFlight_lambda_d2a81b93_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_CombatBehaviorFlight_lambda_d2a81b93_operator_call

// @f4 0x141152c60  game/ai/AIProcess.h:1395
namespace ns_CombatBehaviorFlight_lambda_661123d3_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int CombatBehaviorFlight_lambda_661123d3_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_CombatBehaviorFlight_lambda_661123d3_operator_call

// @f4 0x141154380  game/ai/combat/CombatBehaviorFlight.cpp:67
namespace ns_CanAttackTarget {
struct Actor;
struct Localm28;

struct Actor
{
	char pad00[0x328];
	unsigned __int64 pCombatController;
};

struct Localm28
{
	char pad00[0x20];
};

unsigned __int64 TESObjectREFR_GetWorldLocation(unsigned __int64, void*);
void CombatController_CheckMovement_BGSWorldLocation(unsigned __int64, unsigned __int64, float);

void CanAttackTarget(Actor* apAttacker, unsigned __int64 apTarget)
{
	Localm28 kLocalm28;
	unsigned __int64 u3282 = apAttacker->pCombatController;
	unsigned __int64 worldLocation = TESObjectREFR_GetWorldLocation(apTarget, &kLocalm28);
	CombatController_CheckMovement_BGSWorldLocation(u3282, worldLocation, 0.0f);
}
}   // namespace ns_CanAttackTarget

// @f4 0x1411543c0  game/ai/combat/CombatBehaviorFlight.cpp:70
extern uint32_t Actor_CanFly(void);

bool ShouldAttackerTakeOff(int64_t apAttacker)
{
  char canFly;
  uint32_t value2;
  uint64_t value3;

  canFly = Actor_CanFly();
  if (canFly != '\0') {
    value2 = *(uint32_t *)(apAttacker + 0x130) >> 0xe & 7;
    value3 = 0;
    if ((value2 == 0) || (value2 == 5)) goto finish;
  }
  value2 = *(uint32_t *)(apAttacker + 0x130) & 0x1c000;
  value3 = (uint64_t)value2;
  if (value2 != 0xc000) {
    return 0;
  }
finish:
  return 1;
}

// @f4 0x141154410  game/ai/combat/CombatBehaviorFlight.cpp:170
namespace ns_DiveBombPathController_SaveGame {
class DiveBombSaveBuffer;

// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: its BSHandleRefObject base at +0x20)
struct DiveBombReference {
    uint8_t unk00[0x20];
    NiRefObject handleRef;  // 20
};

// src: modding community (an NiPointer to a reference, filled by the handle lookup)
struct DiveBombReferencePointer {
    DiveBombReference* object;
};

// src: modding community (the reference's handle reference released)
inline void ReleaseDiveBombReference(DiveBombReference* reference) throw()
{
    if (reference) {
        NiRefObject* ref = &reference->handleRef;
        if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
            ref->DeleteThis();
        }
    }
}

bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const uint32_t& handle, DiveBombReferencePointer& reference) throw();     // looks the handle up (modding community: LookupREFRByHandle)
void BGSSaveGameBuffer_SaveFormID_TESForm(DiveBombSaveBuffer* buffer, void* form, uint32_t flags) throw();   // saves a form as its ID

// src: RTTI (.?AVDiveBombPathController@@); fields from this function
struct DiveBombPathController {
    uint8_t unk00[0x18];
    uint32_t hTarget;   // 18 (the target's handle)
};

void CombatPathController_SaveGame(DiveBombPathController* controller, DiveBombSaveBuffer* buffer) throw();  // the base controller's save

// src: RTTI (slot 3 of DiveBombPathController's vtable); the function's name is not known. Saves the base
// controller, then the reference its target handle at +0x18 resolves to.
void DiveBombPathController_SaveGame(DiveBombPathController* controller, DiveBombSaveBuffer* apSaveGameBuffer)
{
    CombatPathController_SaveGame(controller, apSaveGameBuffer);
    uint32_t handle = controller->hTarget;
    DiveBombReferencePointer pointer;
    pointer.object = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, pointer);
    DiveBombReference* reference = pointer.object;
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, reference, 0);
    ReleaseDiveBombReference(reference);
}
}   // namespace ns_DiveBombPathController_SaveGame

// @f4 0x141154490  game/ai/combat/CombatBehaviorFlight.cpp:179
namespace ns_DiveBombPathController_LoadGame {
class BGSLoadGameBuffer;
class DiveBombPathController;
extern "C" {
    void CombatPathController_LoadGame(void* param1);
    void BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(void* param1, void* param2);
}

void DiveBombPathController_LoadGame(DiveBombPathController* self, BGSLoadGameBuffer* apLoadGameBuffer) {
    void* param_rbx = self;
    void* param_rdi = apLoadGameBuffer;

    CombatPathController_LoadGame(param_rbx);

    void* arg_rdx = (uint8_t*)param_rbx + 0x18;
    void* arg_rcx = param_rdi;

    BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(arg_rcx, arg_rdx);
}
}   // namespace ns_DiveBombPathController_LoadGame

// @f4 0x1411544f0  game/ai/combat/CombatBehaviorFlight.cpp:691
namespace ns_CombatBehaviorFlight_lambda_f9eeca40_operator_call {
class Actor;
class CombatDisableActionController;
class CombatPath;
class NiAVObject;
class TESObjectREFR;

class NiAVObject {
public:
    std::aligned_storage<0xa0, 8>::type sceneObjectData;
    NiPoint3 worldTranslate;
};

class TESObjectREFR {
public:
    struct VirtualFunctions {
        std::aligned_storage<0x460, 8>::type precedingFunctions;
        NiAVObject* (*Get3D)(const TESObjectREFR* reference);
    };

    const VirtualFunctions* virtualFunctions;
    std::aligned_storage<0xc8, 8>::type referenceData;
    NiPoint3 location;
};

template <class T>
class NiPointer {
public:
    T* pointer;
};

class Actor : public TESObjectREFR {
public:
    bool ReserveFurniture(TESObjectREFR* furniture);
    void ClearFurniture();
};

// src: PC_PDB_2019 0x1411d91a0 (CombatPath::Start).
class CombatPath {
public:
    struct VirtualFunctions {
        std::aligned_storage<0x38, 8>::type precedingFunctions;
        void (*Start)(CombatPath* path);
    };

    const VirtualFunctions* virtualFunctions;
};

// src: PC_PDB_2019 0x14116f990.
class CombatDisableActionController {
public:
    explicit CombatDisableActionController(Actor* actor);

private:
    std::aligned_storage<0x18, 8>::type controllerData;
};

// src: reasoned names for the perch search result and its captured inputs.
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

struct CombatActorContext {
    void* combatController;
    Actor* actor;
};

struct PerchSearchData {
    std::aligned_storage<0x1b0, 8>::type searchData;
    float maxPerchDistance;
};

extern float AITimer_fTimer;

struct AITimer {
    void Start(float seconds)
    {
        const float now = AITimer_fTimer;
        fTargetTime = seconds;
        fStartTime = now;
    }

    float fStartTime;
    float fTargetTime;
};

class CombatBehaviorPerchAttack {
public:
    NiPointer<CombatPath> landingPath;
    NiPointer<CombatDisableActionController> disableActionController;
    std::aligned_storage<8, 8>::type attackState;
    AITimer attackTimer;
};

struct PerchSearch {
    CombatActorContext* targetContext;
    PerchSearchData** searchData;
    CombatBehaviorPerchAttack* behavior;
    CombatActorContext* flightContext;
};

class CombatUtilities {
public:
    static bool CalculateLOS(Actor* viewer, TESObjectREFR* target, const NiPoint3& from,
                             const NiPoint3& to, int collisionFilter);
};

enum LANDING_TYPE { kPerch };

template <class T>
class CombatFlagsT {
public:
    T bits;
};

class CombatPathUtilities {
public:
    static CombatPath* CreateLandingPath(Actor* actor, TESObjectREFR* perch, LANDING_TYPE type,
                                         CombatFlagsT<int64_t> flags);
};

extern const BSFixedString FixedStrings_strPerchFireNode;

void* AllocateDefaultAlignedBytes(size_t size);
extern "C" float CombatUtilities_CalculateDistanceSquared_TESObjectREFR(const TESObjectREFR* target, const TESObjectREFR* perch,
                              const PerchSearchData* searchData);
extern "C" bool CombatBehaviorPerchAttack_CheckTargetAngle(const CombatBehaviorPerchAttack* behavior, TESObjectREFR* perch,
                             Actor* target);
extern "C" CombatDisableActionController* CombatDisableActionController_ctor(CombatDisableActionController* controller,
                                                      Actor* actor);
extern "C" CombatPath* CombatPathUtilities_CreateLandingPath(Actor* actor, TESObjectREFR* perch, LANDING_TYPE type,
                                   CombatFlagsT<int64_t> flags);
extern "C" NiAVObject* BSUtilities_GetObjectByName(NiAVObject* root, const BSFixedString& name,
                                    bool searchChildren, bool searchRoot);
extern "C" void NiPointer_CombatPath_operator_assign_CombatBehaviorChargingMovement_2(NiPointer<CombatPath>* destination, CombatPath* path);
extern "C" void NiPointer_CombatDisableActionController_operator_assign(NiPointer<CombatDisableActionController>* destination,
                             CombatDisableActionController* controller);

// src: PC_PDB_2019 0x1411544f0
BSContainer::ForEachResult CombatBehaviorFlight_lambda_f9eeca40_operator_call(const PerchSearch* search, const NiPointer<TESObjectREFR>& aspPerch)
{
    BSContainer::ForEachResult result;
    {
        if (!aspPerch.pointer->virtualFunctions->Get3D(aspPerch.pointer))
            goto nextPerch;

        PerchSearchData* searchData = *search->searchData;
        float maxDistance = searchData->maxPerchDistance;
        Actor* target = search->targetContext->actor;
        if (CombatUtilities_CalculateDistanceSquared_TESObjectREFR(target, aspPerch.pointer, searchData) >= maxDistance * maxDistance)
            goto nextPerch;

        target = search->targetContext->actor;
        if (!CombatBehaviorPerchAttack_CheckTargetAngle(search->behavior, aspPerch.pointer, target))
            goto nextPerch;

        Actor* actor = search->flightContext->actor;
        if (!actor->ReserveFurniture(aspPerch.pointer))
            goto nextPerch;

        NiAVObject* root = aspPerch.pointer->virtualFunctions->Get3D(aspPerch.pointer);
        NiAVObject* marker = BSUtilities_GetObjectByName(root, FixedStrings_strPerchFireNode, true, true);
        if (!marker || !CombatUtilities::CalculateLOS(nullptr, search->targetContext->actor,
                                                       marker->worldTranslate,
                                                       search->targetContext->actor->location, -1)) {
            search->flightContext->actor->ClearFurniture();
            goto nextPerch;
        }

        actor = search->flightContext->actor;
        CombatFlagsT<int64_t> landingFlags = {5};
        CombatPath* path = CombatPathUtilities_CreateLandingPath(actor, aspPerch.pointer, kPerch, landingFlags);
        NiPointer_CombatPath_operator_assign_CombatBehaviorChargingMovement_2(&search->behavior->landingPath, path);

        CombatPath* landingPath = search->behavior->landingPath.pointer;
        landingPath->virtualFunctions->Start(landingPath);

        CombatDisableActionController* controller =
            static_cast<CombatDisableActionController*>(AllocateDefaultAlignedBytes(sizeof(CombatDisableActionController)));
        if (controller) {
            Actor* controllerActor = search->flightContext->actor;
            controller = CombatDisableActionController_ctor(controller, controllerActor);
        }
        NiPointer_CombatDisableActionController_operator_assign(&search->behavior->disableActionController, controller);

        result = BSContainer::kStop;
        search->behavior->attackTimer.Start(1.0f);
        goto done;
    }
nextPerch:
    result = BSContainer::kContinue;
done:
    return result;
}
}   // namespace ns_CombatBehaviorFlight_lambda_f9eeca40_operator_call

// @f4 0x141154690  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorFlight_lambda_46eda8fe_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool CombatBehaviorFlight_lambda_46eda8fe_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_CombatBehaviorFlight_lambda_46eda8fe_operator_call

// @f4 0x141154710  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorFlight_lambda_fa1ca58c_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorFlight_lambda_fa1ca58c_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorFlight_lambda_fa1ca58c_operator_call

// @f4 0x1411547a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorFlight_lambda_245dccc9_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatBehaviorFlight_lambda_245dccc9_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatBehaviorFlight_lambda_245dccc9_operator_call

// @f4 0x1411547c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorFlight_lambda_245dccc9_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* ctx, void* arg);
// Forwards the argument to the global handler.
bool CombatBehaviorFlight_lambda_245dccc9_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatBehaviorFlight_lambda_245dccc9_helper_func_cdecl

// @f4 0x141154810  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorFlight_lambda_ec2cd596_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorFlight_lambda_ec2cd596_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatBehaviorFlight_lambda_ec2cd596_operator_call

// @f4 0x141154860  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorFlight_lambda_ec2cd596_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorFlight_lambda_ec2cd596_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_CombatBehaviorFlight_lambda_ec2cd596_helper_func_cdecl

// @f4 0x141154940  game/ai/AIProcess.h:1441
namespace ns_CombatBehaviorFlight_lambda_aff1d933_operator_call {
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* receiver, const void* const* entry);

int CombatBehaviorFlight_lambda_aff1d933_operator_call(const EntryFilter* self, const void* const* arEquippedItem)
{
    const void* incoming = *arEquippedItem;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*self->receiver, arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatBehaviorFlight_lambda_aff1d933_operator_call

// @f4 0x141154980  game/ai/AIProcess.h:1453
namespace ns_CombatBehaviorFlight_lambda_878ac925_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int CombatBehaviorFlight_lambda_878ac925_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_CombatBehaviorFlight_lambda_878ac925_operator_call

// @f4 0x1411549c0  game/ai/AIProcess.h:1441
namespace ns_CombatBehaviorFlight_lambda_c7f2d1e8_operator_call {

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

uint32_t CombatBehaviorFlight_lambda_c7f2d1e8_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_CombatBehaviorFlight_lambda_c7f2d1e8_operator_call

// @f4 0x141154a30  game/ai/combat/CombatBehaviorExpression.h:67
namespace ns_CombatBehaviorExpression_operator_eq_Actor {
class Actor;
class ActorState {};
enum FLY_STATE : int;
struct OpEquals;

template <class Object, class Member>
class CombatBehaviorMemberFunc
{
public:
    Member function;
};

template <class Left, class Right, class Operation>
class CombatBehaviorBinaryExpression
{
public:
    Left left;
    Right right;

    CombatBehaviorBinaryExpression(const Left& left, const Right& right)
        : left(left), right(right)
    {}
};

template <class Value>
class CombatBehaviorExpression
{
public:
    Value value;

    explicit CombatBehaviorExpression(const Value& value) : value(value) {}

    template <class Right>
    CombatBehaviorExpression<CombatBehaviorBinaryExpression<Value, Right, OpEquals> >
    operator==(const Right& arValue1);
};

typedef CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const> FlyMember;
typedef CombatBehaviorExpression<FlyMember> FlyExpression;
typedef CombatBehaviorBinaryExpression<FlyMember, FLY_STATE, OpEquals> FlyComparison;
typedef CombatBehaviorExpression<FlyComparison> FlyEquality;

// src: PC_PDB_2019 0x141154a30
template <>
template <>
FlyEquality FlyExpression::operator==<FLY_STATE>(const FLY_STATE& arValue1)
{
    return FlyEquality(FlyComparison(value, arValue1));
}
}   // namespace ns_CombatBehaviorExpression_operator_eq_Actor

// @f4 0x141154a60  game/ai/combat/CombatBehaviorExpression.h:37
namespace ns_CombatBehaviorBinaryExpression_operator_cast_unsigned_int_unsigned_int_FLY_STATE_OpEquals {
// src: reasoned layout from this function: the found object (the part tested at +0x128)
struct TestedPartObject {
    uint8_t unk000[0x128];
    uint8_t part[8];   // 128
};

// src: reasoned layout from this function: a value callback first, the expected value at +8
struct PartValueOwner {
    int32_t (*value)(void* part);   // 00
    int32_t expected;               // 08
};

TestedPartObject* CombatBehaviorController_GetCurrentAttacker(PartValueOwner* owner);   // finds the object

// src: the function's name is not known. Returns 1 when the owner's callback, for the found object's +0x128 part (or
// null), gives the expected value, else 0.
uint32_t CombatBehaviorBinaryExpression_operator_cast_unsigned_int_unsigned_int_Actor_FLY_STATE(PartValueOwner* owner)
{
    TestedPartObject* object = CombatBehaviorController_GetCurrentAttacker(owner);
    return owner->value(object ? object->part : 0) == owner->expected;
}
}   // namespace ns_CombatBehaviorBinaryExpression_operator_cast_unsigned_int_unsigned_int_FLY_STATE_OpEquals

// @f4 0x141154aa0  game/ai/combat/CombatBehaviorExpression.h:63
namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_FLY_STATE_OpEquals {
// src: reasoned layout from this function: the found object (the part tested at +0x128)
struct TestedPartObject {
    uint8_t unk000[0x128];
    uint8_t part[8];   // 128
};

// src: reasoned layout from this function: a value callback first, the expected value at +8
struct PartValueOwner {
    int32_t (*value)(void* part);   // 00
    int32_t expected;               // 08
};

TestedPartObject* CombatBehaviorController_GetCurrentAttacker(PartValueOwner* owner);   // finds the object

// src: the function's name is not known. Returns 1 when the owner's callback, for the found object's +0x128 part (or
// null), gives the expected value, else 0.
uint32_t CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_FLY_STATE_OpEquals(PartValueOwner* owner)
{
    TestedPartObject* object = CombatBehaviorController_GetCurrentAttacker(owner);
    return owner->value(object ? object->part : 0) == owner->expected;
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_FLY_STATE_OpEquals

// @f4 0x141154ae0  game/ai/combat/CombatBehaviorExpression.h:63
namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_Actor_bool {
// Returns the base pointer for the current data.  src: reasoned name
extern "C" void* CombatBehaviorController_GetCurrentAttacker(void* self);

// A callback table: the callback at 0x00 and a signed byte offset at 0x08.  src: reasoned name
struct CallbackSlot {
    bool (*callback)(void* object);  // 0x00
    int32_t offset;                  // 0x08
};

// Invokes the slot's callback on the data at the configured offset.  src: reasoned name
int InvokeAtOffset(CallbackSlot* self)
{
    char* base = (char*)CombatBehaviorController_GetCurrentAttacker(self);
    return self->callback(base + self->offset);
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_Actor_bool

// @f4 0x141154b00  game/ai/combat/CombatBehaviorExpression.h:63
namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_Actor_ActorState {
// src: reasoned layout from this function: the found object (the part tested at +0x128)
struct TestedPartObject {
    uint8_t unk000[0x128];
    uint8_t part[8];   // 128
};

// src: reasoned layout from this function: an object holding a test callback first
struct PartCallbackOwner {
    bool (*test)(void* part);   // 00
};

TestedPartObject* CombatBehaviorController_GetCurrentAttacker(PartCallbackOwner* owner);   // finds the object

// src: the function's name is not known. Returns the owner's callback applied to the found object's +0x128 part, or
// to null when there is no object.
uint32_t CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_Actor_ActorState(PartCallbackOwner* owner)
{
    TestedPartObject* object = CombatBehaviorController_GetCurrentAttacker(owner);
    return owner->test(object ? object->part : 0);
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_Actor_ActorState

// @f4 0x141154b40  game/ai/combat/CombatBehaviorExpression.h:144
namespace ns_CombatBehaviorMemberFunc_operator_cast_unsigned_int_unsigned_int_Actor_bool {
class __multiple_inheritance CombatBehaviorMemberFunc_operator_cast_unsigned_int_unsigned_int_Actor_bool_Target;
typedef bool (CombatBehaviorMemberFunc_operator_cast_unsigned_int_unsigned_int_Actor_bool_Target::*CombatBehaviorMemberFunc_operator_cast_unsigned_int_unsigned_int_Actor_bool_Method)();

struct CombatBehaviorMemberFunc_operator_cast_unsigned_int_unsigned_int_Actor_bool_Call;
CombatBehaviorMemberFunc_operator_cast_unsigned_int_unsigned_int_Actor_bool_Target* CombatBehaviorController_GetCurrentAttacker(CombatBehaviorMemberFunc_operator_cast_unsigned_int_unsigned_int_Actor_bool_Call* call);

// Reasoned: a bound member call; invokes the method on the resolved target.
struct CombatBehaviorMemberFunc_operator_cast_unsigned_int_unsigned_int_Actor_bool_Call
{
    uint32_t CombatBehaviorMemberFunc_operator_cast_unsigned_int_unsigned_int_Actor_bool();

    CombatBehaviorMemberFunc_operator_cast_unsigned_int_unsigned_int_Actor_bool_Method method; // 0x00
};

uint32_t CombatBehaviorMemberFunc_operator_cast_unsigned_int_unsigned_int_Actor_bool_Call::CombatBehaviorMemberFunc_operator_cast_unsigned_int_unsigned_int_Actor_bool()
{
    return (CombatBehaviorController_GetCurrentAttacker(this)->*method)();
}
}   // namespace ns_CombatBehaviorMemberFunc_operator_cast_unsigned_int_unsigned_int_Actor_bool

// @f4 0x141154b60  game/ai/combat/CombatBehaviorExpression.h:144
namespace ns_CombatBehaviorMemberFunc_operator_cast_unsigned_int_unsigned_int_ActorState {
// src: reasoned layout from this function: the found object (the part tested at +0x128)
struct TestedPartObject {
    uint8_t unk000[0x128];
    uint8_t part[8];   // 128
};

// src: reasoned layout from this function: an object holding a test callback first
struct PartCallbackOwner {
    bool (*test)(void* part);   // 00
};

TestedPartObject* CombatBehaviorController_GetCurrentAttacker(PartCallbackOwner* owner);   // finds the object

// src: the function's name is not known. Returns the owner's callback applied to the found object's +0x128 part, or
// to null when there is no object.
uint32_t CombatBehaviorMemberFunc_operator_cast_unsigned_int_unsigned_int_ActorState(PartCallbackOwner* owner)
{
    TestedPartObject* object = CombatBehaviorController_GetCurrentAttacker(owner);
    return owner->test(object ? object->part : 0);
}
}   // namespace ns_CombatBehaviorMemberFunc_operator_cast_unsigned_int_unsigned_int_ActorState

// @f4 0x141154ba0  game/ai/combat/CombatBehaviorExpression.h:144
namespace ns_CombatBehaviorMemberFunc_operator_cast_enum_FLY_STATE_enum_FLY_STATE {
struct Dispatcher
{
    uint8_t unknown000[0x128];
    uint8_t unknown128;
};

Dispatcher* CombatBehaviorController_GetCurrentAttacker();

struct Object
{
    void (*callback)(void* argument);
};

void CombatBehaviorMemberFunc_operator_cast_enum_FLY_STATE_enum_FLY_STATE(Object* object)
{
    Dispatcher* dispatcher = CombatBehaviorController_GetCurrentAttacker();
    if (dispatcher != NULL)
        object->callback(&dispatcher->unknown128);
    else
        object->callback(NULL);
}
}   // namespace ns_CombatBehaviorMemberFunc_operator_cast_enum_FLY_STATE_enum_FLY_STATE

// @f4 0x141154be0  game/ai/combat/CombatBehaviorExpression.h:37
namespace ns_CombatBehaviorBinaryExpression_operator_cast_bool_bool_Actor {
// src: reasoned layout from this function: the found object (the part tested at +0x128)
struct TestedPartObject {
    uint8_t unk000[0x128];
    uint8_t part[8];   // 128
};

// src: reasoned layout from this function: a value callback first, the expected value at +8
struct PartValueOwner {
    int32_t (*value)(void* part);   // 00
    int32_t expected;               // 08
};

TestedPartObject* CombatBehaviorController_GetCurrentAttacker(PartValueOwner* owner);   // finds the object

// src: the function's name is not known. Says whether the owner's callback, for the found object's +0x128 part (or
// null), gives the expected value.
bool CombatBehaviorBinaryExpression_operator_cast_bool_bool_Actor(PartValueOwner* owner)
{
    TestedPartObject* object = CombatBehaviorController_GetCurrentAttacker(owner);
    return owner->value(object ? object->part : 0) == owner->expected;
}
}   // namespace ns_CombatBehaviorBinaryExpression_operator_cast_bool_bool_Actor

// @f4 0x141154c20  game/ai/combat/CombatBehaviorExpression.h:63
namespace ns_CombatBehaviorExpression_operator_cast_bool_bool_FLY_STATE {
// src: reasoned layout from this function: the found object (the part tested at +0x128)
struct TestedPartObject {
    uint8_t unk000[0x128];
    uint8_t part[8];   // 128
};

// src: reasoned layout from this function: a value callback first, the expected value at +8
struct PartValueOwner {
    int32_t (*value)(void* part);   // 00
    int32_t expected;               // 08
};

TestedPartObject* CombatBehaviorController_GetCurrentAttacker(PartValueOwner* owner);   // finds the object

// src: the function's name is not known. Says whether the owner's callback, for the found object's +0x128 part (or
// null), gives the expected value.
bool CombatBehaviorExpression_operator_cast_bool_bool_FLY_STATE(PartValueOwner* owner)
{
    TestedPartObject* object = CombatBehaviorController_GetCurrentAttacker(owner);
    return owner->value(object ? object->part : 0) == owner->expected;
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_bool_bool_FLY_STATE

// @f4 0x141154c60  game/ai/combat/CombatBehaviorExpression.h:63
namespace ns_CombatBehaviorExpression_operator_cast_bool_bool_CombatBehaviorUnaryExpression_CombatBehaviorFunc2 {
struct Cmp {
    bool (*pred)(void*, void*);
    char left;
    char right;
};

void* CombatBehaviorTree_CombatBehaviorTarget_operator_cast_Actor(void* p);
void* CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(void* p);

bool CombatBehaviorExpression_operator_cast_bool_bool_CombatBehaviorUnaryExpression_CombatBehaviorFunc2(Cmp* self) {
    void* r = CombatBehaviorTree_CombatBehaviorTarget_operator_cast_Actor(&self->right);
    void* l = CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(&self->left);
    return !self->pred(l, r);
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_bool_bool_CombatBehaviorUnaryExpression_CombatBehaviorFunc2

// @f4 0x141154ca0  game/ai/combat/CombatBehaviorExpression.h:113
namespace ns_CombatBehaviorFunc2_operator_cast_bool_bool {
void* CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(void* p);
void* CombatBehaviorTree_CombatBehaviorTarget_operator_cast_Actor(void* p);

typedef void (*Callback)(void* a, void* b);

struct Thunk
{
    Callback fn;
    uint8_t byte8;
    uint8_t byte9;
};

void CombatBehaviorFunc2_operator_cast_bool_bool(Thunk* self)
{
    void* b = CombatBehaviorTree_CombatBehaviorTarget_operator_cast_Actor(&self->byte9);
    void* a = CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(&self->byte8);
    self->fn(a, b);
}
}   // namespace ns_CombatBehaviorFunc2_operator_cast_bool_bool

// @f4 0x141154ce0  game/ai/combat/CombatBehaviorExpression.h:50
namespace ns_CombatBehaviorUnaryExpression_operator_cast_bool_bool_CombatBehaviorFunc2 {
void* CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(const void* selector);
void* CombatBehaviorTree_CombatBehaviorTarget_operator_cast_Actor(const void* selector);

// A negated binary predicate over two selected values.
struct Predicate
{
    bool CombatBehaviorUnaryExpression_operator_cast_bool_bool_CombatBehaviorFunc2();

    bool (*test)(void* a, void* b); // 0x00
    uint8_t first;                  // 0x08
    uint8_t second;                 // 0x09
};

bool Predicate::CombatBehaviorUnaryExpression_operator_cast_bool_bool_CombatBehaviorFunc2()
{
    return !test(CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(&first), CombatBehaviorTree_CombatBehaviorTarget_operator_cast_Actor(&second));
}
}   // namespace ns_CombatBehaviorUnaryExpression_operator_cast_bool_bool_CombatBehaviorFunc2

// @f4 0x141154ee0  game/ai/combat/CombatBehaviorTree.inl:15
namespace ns_CombatBehaviorTree_AddCondition {
// src: the import's mangled name
class MemoryManager
{
public:
    void* Allocate(uint64_t size, uint32_t alignment, bool aligned);
    static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t      MemoryManager_Instance_uiinitFence; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// ??_7?$CombatBehaviorTreeNodeCondition@V?$CombatBehaviorExpression@V?$CombatBehaviorBinaryExpression@V?$CombatBehaviorMemberFunc@VActor@@P8ActorState@@EBA?AW4FLY_STATE@@XZ@@W4FLY_STATE@@UOpEquals@@@@@@@@6B@
extern void* CombatBehaviorTreeNodeCondition_vftable[];

// The condition's expression: an actor-state member function compared with a fly state (16 bytes).
struct CombatBehaviorTree_AddCondition_Expression
{
    uint64_t data[2];
};

// src: RTTI (CombatBehaviorTreeNodeCondition<... ActorState::GetFlyState() == FLY_STATE ...>)
struct CombatBehaviorTree_AddCondition_ConditionNode
{
    CombatBehaviorTree_AddCondition_ConditionNode* CombatBehaviorTreeNode_ctor(); // CombatBehaviorTreeNode constructor

    CombatBehaviorTree_AddCondition_ConditionNode* Construct(const CombatBehaviorTree_AddCondition_Expression& e)
    {
        CombatBehaviorTreeNode_ctor();
        vtable = CombatBehaviorTreeNodeCondition_vftable;
        expression = e;
        return this;
    }

    void**                   vtable;     // 0x00
    uint8_t                  unk08[0x20];
    CombatBehaviorTree_AddCondition_Expression expression; // 0x28
};

// Reasoned: the tree builder; adding a condition node returns the builder.
struct CombatBehaviorTree_AddCondition_Builder
{
    void                   CombatBehaviorTree_AddNode(void* parent, CombatBehaviorTree_AddCondition_ConditionNode* node);
    CombatBehaviorTree_AddCondition_Builder* CombatBehaviorTree_AddCondition(void* parent, const CombatBehaviorTree_AddCondition_Expression& expression);
};

CombatBehaviorTree_AddCondition_Builder* CombatBehaviorTree_AddCondition_Builder::CombatBehaviorTree_AddCondition(void* apName, const CombatBehaviorTree_AddCondition_Expression& arCondition)
{
    void* memory = MemoryManager::GetSingleton().Allocate(sizeof(CombatBehaviorTree_AddCondition_ConditionNode), 0, false);
    CombatBehaviorTree_AddCondition_ConditionNode* node =
        memory ? static_cast<CombatBehaviorTree_AddCondition_ConditionNode*>(memory)->Construct(arCondition) : NULL;
    CombatBehaviorTree_AddNode(apName, node);
    return this;
}
}   // namespace ns_CombatBehaviorTree_AddCondition

// @f4 0x1411551a0  game/ai/combat/CombatBehaviorTree.h:72
void CombatBehaviorTree_AddValueNodeT_FLY_STATE_OpEquals(void* apThis);

void* CombatBehaviorTree_AddValueNode_FLY_STATE_OpEquals(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT_FLY_STATE_OpEquals(apThis);
	return apThis;
}

// @f4 0x1411551c0  game/ai/combat/CombatBehaviorTree.h:72
void CombatBehaviorTree_AddValueNodeT_Actor_bool(void* apThis);

void* CombatBehaviorTree_AddValueNode_Actor_bool(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT_Actor_bool(apThis);
	return apThis;
}

// @f4 0x1411551e0  game/ai/combat/CombatBehaviorTree.h:72
namespace ns_CombatBehaviorTree_AddValueNode_Actor_ActorState {
void CombatBehaviorTree_AddValueNodeT_Actor_ActorState(void* apThis);

void* CombatBehaviorTree_AddValueNode_Actor_ActorState(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT_Actor_ActorState(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorTree_AddValueNode_Actor_ActorState

// @f4 0x141155400  game/ai/combat/CombatBehaviorTree.inl:86
namespace ns_CombatBehaviorTree_AddValueNodeT_Actor_ActorState {
struct Allocator {
    uint32_t state;
};

struct Node {
    void* vtable;
    char field_08[0x20];
    void* field_28;
    void* field_30;
};

struct Owner {
    char field_00[8];
    FixedString field_08;
};

extern Allocator MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char CombatBehaviorTreeValueNodeT_vftable_Actor_ActorState;

void MemoryManager_UpdateInitState(Allocator* allocator, int* guard);
void* MemoryManager_Allocate(Allocator* allocator, size_t size, uint32_t alignment, bool flag);
void CombatBehaviorTreeNode_ctor(Node* node);
FixedString* BSFixedString_ctor_char(FixedString* string, const char* text);
void BSFixedString_operator_assign_2(FixedString* target, FixedString* source);
void BSFixedString_dtor(FixedString* string);
int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);
void CombatBehaviorTree_AddNode(void* result, const char* text, Node* node);

// Builds a node, registers the name on the owner and hands the node to the result.
void* CombatBehaviorTree_AddValueNodeT_Actor_ActorState(void* result, const char* apName, void** arValue, Owner* apNode)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Node* memory = static_cast<Node*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x38, 0, false));
    Node* node;
    if (memory) {
        CombatBehaviorTreeNode_ctor(memory);
        memory->vtable = &CombatBehaviorTreeValueNodeT_vftable_Actor_ActorState;
        memory->field_28 = apNode;
        memory->field_30 = *arValue;
        node = memory;
    } else {
        node = 0;
    }
    FixedString string;
    BSFixedString_operator_assign_2(&apNode->field_08, BSFixedString_ctor_char(&string, apName));
    BSFixedString_dtor(&string);
    char pname[0x104];
    BSsprintf_char_uint64(pname, 0x104, "ValueNode - %s", apName);
    CombatBehaviorTree_AddNode(result, pname, node);
    return result;
}
}   // namespace ns_CombatBehaviorTree_AddValueNodeT_Actor_ActorState

// @f4 0x1411554f0  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_WeightedRandomChildSelector {
struct CombatBehaviorStack;
struct Arg1;
struct Blob2;

struct Arg1;

struct CombatBehaviorStack
{
	Arg1 CombatBehaviorStack_Allocate_WeightedRandomChildSelector();
	unsigned __int64 pBuffer;
	char pad08[0x4];
	unsigned int uiSize;
};

struct Arg1
{
	Arg1(CombatBehaviorStack* apStack, unsigned int auiOffset) : p0(apStack), u8(auiOffset) {}
	CombatBehaviorStack* p0;
	unsigned int u8;
};

struct Blob2
{
	char pad00[0x4];
	unsigned int u4;
	unsigned int u8;
};

void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack*, unsigned int);

Arg1 CombatBehaviorStack::CombatBehaviorStack_Allocate_WeightedRandomChildSelector()
{
	unsigned int v0 = this->uiSize + 0xc;
	CombatBehaviorStack_CheckBuffer(this, v0);
	unsigned int v1 = this->uiSize;
	Arg1 kResult(this, v1);
	this->uiSize = (unsigned int)v0;
	Blob2* v2 = (Blob2*)(this->pBuffer + (unsigned __int64)v1);
	if (v2)
	{
	v2->u4 = 0;
	v2->u8 = 0xffffffff;
	}
	return kResult;
}
}   // namespace ns_CombatBehaviorStack_Allocate_WeightedRandomChildSelector

// @f4 0x141155550  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorDiveBomb {
struct Elem8 { uint64_t unk00_64; };

struct Iter {
    void* arr;
    uint32_t off;
    Iter(void* a, uint32_t o) : arr(a), off(o) {}
};

struct CombatBehaviorStack {
    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;

    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);
    Iter CombatBehaviorStack_Allocate_CombatBehaviorDiveBomb();
};

// src: reasoned name (reserve 8 bytes, append element, return iterator)
Iter CombatBehaviorStack::CombatBehaviorStack_Allocate_CombatBehaviorDiveBomb() {
    uint32_t newSize = uiSize + 8;
    CombatBehaviorStack_CheckBuffer(newSize);
    uint32_t oldSize = uiSize;
    Iter it(this, oldSize);
    uiSize = newSize;
    Elem8* p = reinterpret_cast<Elem8*>(pBuffer + oldSize);
    if (p) {
        p->unk00_64 = 0;
    }
    return it;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorDiveBomb

// @f4 0x1411555a0  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorFlyingAttack {
// Appends a 0x30-byte record to the byte buffer: makes room (CombatBehaviorStack_CheckBuffer), returns a reference (buffer, offset) to
// the new record and constructs it in place (no pointers, the point from the global NiPoint3_ZERO, both limits at
// the lowest float). Real names unknown.

// src: modding community (NiPoint3)
struct NiPoint3
{
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

extern NiPoint3 NiPoint3_ZERO;


struct Record
{
    Record() : first(0), second(0), third(0), point(NiPoint3_ZERO), lower(-3.402823466e+38f),
                        upper(-3.402823466e+38f)
    {
    }

    void* first;      // 00
    void* second;     // 08
    void* third;      // 10
    NiPoint3 point;   // 18
    float lower;      // 24
    float upper;      // 28
};

struct ByteBuffer;

struct RecordRef
{
    ByteBuffer* buffer;   // 00
    uint32_t offset;               // 08
};

struct ByteBuffer
{
    RecordRef Append();
    void CombatBehaviorStack_CheckBuffer(uint32_t size);   // reserves `size` bytes

    char* data;         // 00
    uint32_t unk08;     // 08
    uint32_t size;      // 0c
};

RecordRef ByteBuffer::Append()
{
    uint32_t newSize = size + sizeof(Record);
    CombatBehaviorStack_CheckBuffer(newSize);
    RecordRef ref;
    ref.buffer = this;
    ref.offset = size;
    size = newSize;
    new (data + ref.offset) Record();
    return ref;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorFlyingAttack

// @f4 0x141155630  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorGroundAttack {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    template <class T>
    ObjectPtr Allocate();

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_uint(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return (stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// A time in the combat code; it starts as never.  src: reasoned
struct CombatTime {
    CombatTime() : time(-FLT_MAX) {}

    float time;
};

// A pointer that starts empty.  src: reasoned
struct CombatPointer {
    CombatPointer() : object(0) {}

    void* object;
};

// How many ground attack behaviors exist.  src: reasoned (counted up by the constructor)
extern uint32_t CombatBehaviorTrackedFlightAction_uiActiveCount;

// A behavior that attacks from the ground.  src: RTTI (name); layout src: reasoned
// Counts the objects of a behavior type.  src: reasoned (the count goes up before the fields are set)
struct CombatBehaviorGroundAttackCounter {
    CombatBehaviorGroundAttackCounter() { ++CombatBehaviorTrackedFlightAction_uiActiveCount; }
};

class CombatBehaviorGroundAttack : public CombatBehaviorGroundAttackCounter {
public:
    CombatBehaviorGroundAttack() : time1(-FLT_MAX), time2(-FLT_MAX) {}

    // CombatBehaviorGroundAttack::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorGroundAttack_Enter();
    void Enter() { CombatBehaviorGroundAttack_Enter(); }

    CombatPointer first;
    CombatPointer second;
    float time1;
    float time2;
};

// Makes room for a CombatBehaviorGroundAttack on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorGroundAttack>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorGroundAttack) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorGroundAttack;
    return object;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorGroundAttack

// @f4 0x1411556a0  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorHover {
struct CombatBehaviorStack;
struct Object2;
struct Object3;

struct CombatBehaviorStack
{
    void* pBuffer; // +0x0
    uint8_t pad8[0x4];
    int uiSize; // +0xc
    void* CombatBehaviorStack_Allocate_CombatBehaviorHover(Object2* apArg2);
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned int m10; // +0x10
    unsigned int m14; // +0x14
    unsigned int m18; // +0x18
    unsigned int m1c; // +0x1c
};

extern int CombatBehaviorTrackedFlightAction_CombatBehaviorHover_uiActiveCount;
void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack*, int);

void* CombatBehaviorStack::CombatBehaviorStack_Allocate_CombatBehaviorHover(Object2* __restrict apArg2)
{
    int value = this->uiSize + 0x20;
    CombatBehaviorStack_CheckBuffer(this, this->uiSize + 0x20);
    int value2 = this->uiSize;
    apArg2->m0 = this;
    apArg2->m8 = value2;
    this->uiSize = value;
    if (((uint8_t*)this->pBuffer + ((unsigned __int64)(unsigned int)value2)) != 0)
    {
        Object3* value3 = (Object3*)((uint8_t*)this->pBuffer + ((unsigned __int64)(unsigned int)value2));
        ++CombatBehaviorTrackedFlightAction_CombatBehaviorHover_uiActiveCount;
        value3->m10 = 0xff7fffff;
        value3->m14 = 0xff7fffff;
        (&value3->m0)[0] = 0;
        value3->m18 = 0xff7fffff;
        value3->m8 = 0;
        value3->m1c = 0xff7fffff;
    }
    return apArg2;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorHover

// @f4 0x141155720  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorLand {
extern uint32_t CombatBehaviorTrackedFlightAction_CombatBehaviorLand_uiActiveCount;

// A 24-byte block: two cleared pointers and a distance starting at FLT_MAX; counts how many were built.
struct DistanceBlock {
    DistanceBlock() {
        ++CombatBehaviorTrackedFlightAction_CombatBehaviorLand_uiActiveCount;
        distance = 3.402823466e+38F;
        first = 0;
        second = 0;
    }

    void* first;
    void* second;
    float distance;
    uint32_t unk14;
};

struct CombatBehaviorStack;

struct BlockRef {
    CombatBehaviorStack* buffer;
    uint32_t offset;
};

struct CombatBehaviorStack {
    char* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;

    BlockRef CombatBehaviorStack_Allocate_CombatBehaviorLand();
};

void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* buffer, uint32_t size);

// Appends a fresh 24-byte block and returns a reference to it.
BlockRef CombatBehaviorStack::CombatBehaviorStack_Allocate_CombatBehaviorLand() {
    uint32_t newUsed = uiSize + sizeof(DistanceBlock);
    CombatBehaviorStack_CheckBuffer(this, newUsed);
    BlockRef ref;
    ref.buffer = this;
    ref.offset = uiSize;
    uiSize = newUsed;
    new (pBuffer + ref.offset) DistanceBlock();
    return ref;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorLand

// @f4 0x141155780  game/ai/combat/CombatBehaviorStack.inl:86
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorLand_float {
struct CombatBehaviorStack;
struct Arg1;
struct Arg2;
struct Blob3;

struct Arg1;

struct CombatBehaviorStack
{
	Arg1 CombatBehaviorStack_Allocate_CombatBehaviorLand_float(Arg2* apArg2);
	unsigned __int64 pBuffer;
	char pad08[0x4];
	unsigned int uiSize;
};

struct Arg1
{
	Arg1(CombatBehaviorStack* apStack, unsigned int auiOffset) : p0(apStack), u8(auiOffset) {}
	CombatBehaviorStack* p0;
	unsigned int u8;
};

struct Arg2
{
	float f0;
};


extern unsigned int CombatBehaviorTrackedFlightAction_CombatBehaviorLand_uiActiveCount;
void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack*, unsigned int);

inline void* operator new(unsigned __int64, void* apWhere) { return apWhere; }
inline void operator delete(void*, void*) {}

struct Inner_Blob3
{
	Inner_Blob3() { ++CombatBehaviorTrackedFlightAction_CombatBehaviorLand_uiActiveCount; u0 = 0; }
	unsigned __int64 u0;
};

struct Blob3
{
	Blob3(float a2) { u8 = 0; f10 = a2; }
	Inner_Blob3 kInner;
	unsigned __int64 u8;
	float f10;
};

Arg1 CombatBehaviorStack::CombatBehaviorStack_Allocate_CombatBehaviorLand_float(Arg2* arData1)
{
	unsigned int v0 = this->uiSize + 0x18;
	CombatBehaviorStack_CheckBuffer(this, v0);
	unsigned int v1 = this->uiSize;
	Arg1 kResult(this, v1);
	this->uiSize = (unsigned int)v0;
	Blob3* v2 = (Blob3*)(this->pBuffer + (unsigned __int64)v1);
	if (v2)
	{
		float v3 = arData1->f0;
		new (v2) Blob3(v3);
	}
	return kResult;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorLand_float

// @f4 0x1411557f0  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorLandNearby {
// Number of entries created so far.
extern int32_t CombatBehaviorTrackedFlightAction_CombatBehaviorLand_uiActiveCount;

// 24-byte buffer entry: two empty pointers and an unset (maximum) distance.
struct BufferEntry {
    void* first;
    void* second;
    float distance;

    BufferEntry() {
        ++CombatBehaviorTrackedFlightAction_CombatBehaviorLand_uiActiveCount;
        first = 0;
        second = 0;
        distance = FLT_MAX;
    }
};

struct CombatBehaviorStack;

// Position of an entry inside a byte buffer.
struct BufferRef {
    CombatBehaviorStack* buffer;
    uint32_t offset;
};

// Growable byte buffer.
struct CombatBehaviorStack {
    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;

    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);
    BufferRef CombatBehaviorStack_Allocate_CombatBehaviorLandNearby();
};

// Appends a default-constructed entry and returns where it lives.
BufferRef CombatBehaviorStack::CombatBehaviorStack_Allocate_CombatBehaviorLandNearby() {
    uint32_t newSize = uiSize + sizeof(BufferEntry);
    CombatBehaviorStack_CheckBuffer(newSize);
    BufferRef ref;
    ref.buffer = this;
    ref.offset = uiSize;
    uiSize = newSize;
    new (pBuffer + ref.offset) BufferEntry();
    return ref;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorLandNearby

// @f4 0x141155850  game/ai/combat/CombatBehaviorStack.inl:86
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorLandNearby_float {
extern uint32_t CombatBehaviorTrackedFlightAction_CombatBehaviorLand_uiActiveCount;

struct CombatBehaviorStack;

extern void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* stack, uint32_t requiredSize);

struct CombatBehaviorBase {
    CombatBehaviorBase() {
        ++CombatBehaviorTrackedFlightAction_CombatBehaviorLand_uiActiveCount;
        memset(this, 0, sizeof(*this));
    }

    uint64_t unk00;
    uint64_t unk08;
};

struct CombatBehaviorFloatEntry : CombatBehaviorBase {
    CombatBehaviorFloatEntry(float inValue) {
        value = inValue;
    }

    float value;
};

struct CombatBehaviorStackObjectPtr {
    CombatBehaviorStack* stack;
    uint32_t offset;
};

struct CombatBehaviorStack {
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;

    CombatBehaviorStackObjectPtr PushFloatEntry(const float& value);
};

// src: reasoned
CombatBehaviorStackObjectPtr CombatBehaviorStack::PushFloatEntry(const float& arData1) {
    uint32_t newSize = size + static_cast<uint32_t>(sizeof(CombatBehaviorFloatEntry));
    CombatBehaviorStack_CheckBuffer(this, newSize);

    uint32_t oldOffset = size;
    CombatBehaviorStackObjectPtr result;
    result.stack = this;
    result.offset = oldOffset;
    size = newSize;

    new (data + oldOffset) CombatBehaviorFloatEntry(arData1);
    return result;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorLandNearby_float

// @f4 0x1411558c0  game/ai/combat/CombatBehaviorStack.inl:74
// An offset into a RangeStream.
struct RangeStreamRef {
    struct RangeStream* stream;
    uint32_t offset;
};

// A float range initialised to an empty (inverted) interval.
struct RangeStreamEntry {
    RangeStreamEntry() : link(0), min(-3.402823466e+38f), max(-3.402823466e+38f) {}

    void* link;
    float min;
    float max;
};

// A growable byte stream that hands out offsets into its storage.
struct RangeStream {
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);
    RangeStreamRef AppendEntry();

    char* data;
    uint32_t capacity;
    uint32_t size;
};

// src: reasoned name (appends a 16-byte range entry to the stream and returns a reference to it)
RangeStreamRef RangeStream::AppendEntry()
{
    uint32_t newSize = size + sizeof(RangeStreamEntry);
    CombatBehaviorStack_CheckBuffer(newSize);
    RangeStreamRef ref;
    ref.stream = this;
    ref.offset = size;
    size = newSize;
    new (data + ref.offset) RangeStreamEntry;
    return ref;
}

// @f4 0x141155920  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorOrbitDistant {
struct Elem8 { uint64_t unk00_64; };

struct Iter {
    void* arr;
    uint32_t off;
    Iter(void* a, uint32_t o) : arr(a), off(o) {}
};

struct CombatBehaviorStack {
    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;

    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);
    Iter CombatBehaviorStack_Allocate_CombatBehaviorOrbitDistant();
};

// src: reasoned name (reserve 8 bytes, append element, return iterator)
Iter CombatBehaviorStack::CombatBehaviorStack_Allocate_CombatBehaviorOrbitDistant() {
    uint32_t newSize = uiSize + 8;
    CombatBehaviorStack_CheckBuffer(newSize);
    uint32_t oldSize = uiSize;
    Iter it(this, oldSize);
    uiSize = newSize;
    Elem8* p = reinterpret_cast<Elem8*>(pBuffer + oldSize);
    if (p) {
        p->unk00_64 = 0;
    }
    return it;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorOrbitDistant

// @f4 0x141155970  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorPerchAttack {
// Appends a 32-byte record to the byte buffer: makes room (CombatBehaviorStack_CheckBuffer), returns a reference (buffer, offset) to
// the new record and constructs it in place (no pointers, all four values at the lowest float; skipped for a null
// address like a placement new). Real names unknown.


struct Record
{
    Record()
    {
        for (int i = 0; i < 2; ++i) {
            values[i][0] = -3.402823466e+38f;
            values[i][1] = -3.402823466e+38f;
            pointers[i] = 0;
        }
    }

    void* pointers[2];    // 00
    float values[2][2];   // 10
};

struct ByteBuffer;

struct RecordRef
{
    ByteBuffer* buffer;   // 00
    uint32_t offset;               // 08
};

struct ByteBuffer
{
    RecordRef Append();
    void CombatBehaviorStack_CheckBuffer(uint32_t size);   // reserves `size` bytes

    char* data;         // 00
    uint32_t unk08;     // 08
    uint32_t size;      // 0c
};

RecordRef ByteBuffer::Append()
{
    uint32_t newSize = size + sizeof(Record);
    CombatBehaviorStack_CheckBuffer(newSize);
    RecordRef ref;
    ref.buffer = this;
    ref.offset = size;
    size = newSize;
    new (data + ref.offset) Record();
    return ref;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorPerchAttack

// @f4 0x1411559e0  game/ai/combat/CombatBehaviorStack.inl:86
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorRepeat_FLAGS {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    template <class T, class A1>
    ObjectPtr Allocate(A1& a1);

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_uint(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return (stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// A set of flags.  src: reasoned
struct CombatFlags {
    CombatFlags(uint32_t value) : value(value) {}

    uint32_t value;
};

// A behavior that repeats its child.  src: RTTI (name); layout src: reasoned
class CombatBehaviorRepeat {
public:
    // How a repeat behavior repeats.  src: modding community (Buffout 4 PDB, name)
    enum FLAGS {
    };

    CombatBehaviorRepeat(FLAGS flags) : flags(flags), delay(0.001f), startTime(-FLT_MAX), endTime(-FLT_MAX) {}

    // Starts the behavior.  src: reasoned
    void Enter()
    {

    }

    CombatFlags flags;
    float delay;
    float startTime;
    float endTime;
};

// Makes room for a CombatBehaviorRepeat on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorRepeat, CombatBehaviorRepeat::FLAGS>(CombatBehaviorRepeat::FLAGS& a1)
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorRepeat) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorRepeat(a1);
    return object;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorRepeat_FLAGS

// @f4 0x141155a60  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorTakeoff {
// A growable buffer with its used size at +0x0c.  src: reasoned name
struct Buffer {
    char unknown000[0xc];
    uint32_t size;
};

// Where a reserved field lives.  src: reasoned name
struct Cursor {
    Buffer* buffer;
    uint32_t offset;
};

void CombatBehaviorStack_CheckBuffer(Buffer* buffer, uint32_t size);

// Reserves four bytes at the end and returns where they are.
Cursor* CombatBehaviorStack_Allocate_CombatBehaviorTakeoff(Buffer* buffer, Cursor* out)
{
    uint32_t newSize = buffer->size + 4;
    CombatBehaviorStack_CheckBuffer(buffer, newSize);
    uint32_t offset = buffer->size;
    out->buffer = buffer;
    out->offset = offset;
    buffer->size = newSize;
    return out;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorTakeoff

// @f4 0x141155ab0  game/ai/combat/CombatBehaviorExpression.h:22
namespace ns_OpEquals_Apply_uint_Actor {




enum FLY_STATE : int;

template <class Object, class Member>
class CombatBehaviorMemberFunc;

class CombatBehaviorController {
protected:
    static Actor* GetCurrentAttacker();

    template <class Object, class Member>
    friend class CombatBehaviorMemberFunc;
};

template <class Object, class Member>
class CombatBehaviorMemberFunc {
public:
    FLY_STATE operator()() const
    {
        const Object* object = CombatBehaviorController::GetCurrentAttacker();
        return (object->*function)();
    }

private:
    Member function;
};

struct OpEquals {
    template <class Result, class Left, class Right>
    static bool Apply(const Left& left, const Right& right);
};

typedef CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const> FlyMember;

// src: PC_PDB_2019 0x141155ab0
template <>
bool OpEquals::Apply<unsigned, FlyMember, FLY_STATE>(const FlyMember& left, const FLY_STATE& right)
{
    return left() == right;
}
}   // namespace ns_OpEquals_Apply_uint_Actor

// @f4 0x141155b00  game/ai/combat/CombatBehaviorExpression.h:22
namespace ns_OpEquals_Apply_bool_Actor {
struct Data
{
    uint8_t unk000[0x128];
    uint8_t value[8]; // 0x128
};

struct Object;
Data* CombatBehaviorController_GetCurrentAttacker(Object* object, const int32_t* key);

// A predicate: compares a computed value against the key.
struct Object
{
    bool OpEquals_Apply(const int32_t* key);

    int32_t (*compute)(void* value); // 0x00
};

bool Object::OpEquals_Apply(const int32_t* arValue2)
{
    Data* data = CombatBehaviorController_GetCurrentAttacker(this, arValue2);
    return compute(data ? data->value : NULL) == *arValue2;
}
}   // namespace ns_OpEquals_Apply_bool_Actor

// @f4 0x141155b50  game/ai/combat/CombatUtilities.h:210
// src: reasoned layout from this function: the returned value (a float and a cleared dword)
struct FloatResult {
    float value;      // 00
    uint32_t extra;   // 04

    FloatResult(float v) throw() : value(v), extra(0) {}
};

// src: reasoned layout from this function: the second argument (the queried object at +8)
struct FloatResultSubject {
    uint8_t unk00[8];
    void* object;   // 08
};

float CombatUtilities_CalculateDistanceSquared_NiPoint3(void* object, void* key);   // the value

// src: the function's name is not known. Returns CombatUtilities_CalculateDistanceSquared_NiPoint3(the subject's +8 object, key) with a cleared second dword.
FloatResult CombatUtilities_CheckXYDistance_CombatHandlePtr_Actor_NiPoint3(FloatResultSubject* subject, void* key)
{
    return FloatResult(CombatUtilities_CalculateDistanceSquared_NiPoint3(subject->object, key));
}

// @f4 0x141155b80  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BSPathingGoal_BSScrapArrayAllocator {
class ScrapHeap;

class BSPathingLocation;
extern void BSPathingLocation_ctor_2(BSPathingLocation* destination, const BSPathingLocation& source) throw();

class BSNavmeshInfo;
class BSPathingCell;
class BSPathingLocation {
public:
    BSPathingLocation(const BSPathingLocation& other) { BSPathingLocation_ctor_2(this, other); }
private:
    float position[3];
    BSNavmeshInfo* world;
    void* cell;
    BSPathingCell* navmesh;
    unsigned short triangle;
    unsigned char locationType, flags;
};


class BSPathingGoal {
    NiPoint3 position;
    float radius;
    BSPathingLocation Location;
    float tangent, tolerance, weight;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<class T, class Allocator>
template<class P>
// src: PC_PDB_2019 0x141155b80
void BSTArray<T, Allocator>::ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0) {
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) T(aP0);
}

template void BSTArray<BSPathingGoal, BSScrapArrayAllocator>::ConstructItems<const BSPathingGoal&>(
    unsigned, unsigned, const BSPathingGoal&);
}   // namespace ns_BSTArray_ConstructItems_BSPathingGoal_BSScrapArrayAllocator

// @f4 0x141155cc0  game/ai/combat/CombatBehaviorTree.inl:178
namespace ns_CombatBehaviorTree_CreateConditionalNode_FLY_STATE {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// The condition a node tests: a function and its target.  src: reasoned name
struct NodeExpression {
    void* function;
    void* target;
};

// The behaviour tree's node base.  src: reasoned name
struct NodeBase {
    void** vtable;
    char unknown008[0x20];
};

void CombatBehaviorTreeNode_ctor(NodeBase* node) throw();

// The conditional node's vtable.  src: RTTI CombatBehaviorTreeConditionalNode
extern void* CombatBehaviorTreeConditionalNode_vftable_FLY_STATE[];

// A node that runs when its expression holds (or fails, when negated).  src: RTTI CombatBehaviorTreeConditionalNode
struct ConditionalNode : NodeBase {
    ConditionalNode(const NodeExpression& condition, bool negated)
    {
        CombatBehaviorTreeNode_ctor(this);
        vtable = CombatBehaviorTreeConditionalNode_vftable_FLY_STATE;
        expression = condition;
        negate = negated;
    }

    NodeExpression expression;
    bool negate;
};

// Creates a conditional node for the expression.
ConditionalNode* CombatBehaviorTree_CreateConditionalNode_FLY_STATE(const NodeExpression* arCondition, bool abFail)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ConditionalNode), 0, false);
    return memory ? new (memory) ConditionalNode(*arCondition, abFail) : nullptr;
}
}   // namespace ns_CombatBehaviorTree_CreateConditionalNode_FLY_STATE

// @f4 0x141155d60  game/ai/combat/CombatBehaviorTree.inl:178
namespace ns_CombatBehaviorTree_CreateConditionalNode_CombatBehaviorUnaryExpression_CombatBehaviorFunc2 {
class HeapManager;

extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void* MemoryManager_Allocate(HeapManager* heap, size_t size, uint32_t alignment, bool aligned);

extern const void* CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorUnaryExpression_CombatBehaviorFunc2[];

// Unary NOT over a two-actor predicate (attacker, target).
struct CombatBehaviorExpression
{
    const void* function;
    const void* argument;
};

struct CombatBehaviorTreeConditionalNode
{
    const void* const* vtable;
    const void* name;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    CombatBehaviorExpression expression;
    bool negate;
};

void* CombatBehaviorTreeNode_ctor(CombatBehaviorTreeConditionalNode* node);

CombatBehaviorTreeConditionalNode* CombatBehaviorTree_CreateConditionalNode_CombatBehaviorUnaryExpression_CombatBehaviorFunc2(const CombatBehaviorExpression& arCondition, bool abFail)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CombatBehaviorTreeConditionalNode* node =
        static_cast<CombatBehaviorTreeConditionalNode*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x40, 0, false));
    if (node)
    {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorUnaryExpression_CombatBehaviorFunc2;
        node->expression = arCondition;
        node->negate = abFail;
        return node;
    }
    return 0;
}
}   // namespace ns_CombatBehaviorTree_CreateConditionalNode_CombatBehaviorUnaryExpression_CombatBehaviorFunc2

// @f4 0x141155e00  game/ai/combat/CombatBehaviorTree.inl:287
struct Pair {
    void* first;
    uint64_t second;
};

// CombatBehaviorTree_CreateExpression_bool_CombatBehaviorTarget: returns a pair holding the given pointer, copied from a local.  src: reasoned name (placeholder kept)
Pair* CombatBehaviorTree_CreateExpression_bool_CombatBehaviorTarget(Pair* result, void* first)
{
    Pair local;
    local.first = first;
    *result = local;
    return result;
}

// @f4 0x141155e40  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_WeightedRandomChildSelector {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

// src: RTTI
class WeightedRandomChildSelector;
// src: RTTI
template <class Selector>
class CombatBehaviorFallbackSelector;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorFallbackSelector<WeightedRandomChildSelector> >::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_WeightedRandomChildSelector

// @f4 0x141155eb0  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorDiveBomb {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorDiveBomb;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorDiveBomb>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorDiveBomb

// @f4 0x141155f20  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorFlyingAttack {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorFlyingAttack;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorFlyingAttack>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorFlyingAttack

// @f4 0x141155f90  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorGroundAttack {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorGroundAttack;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorGroundAttack>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorGroundAttack

// @f4 0x141156000  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorHover {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorHover;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorHover>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorHover

// @f4 0x141156070  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorLand {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorLand;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorLand>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorLand

// @f4 0x1411560e0  game/ai/combat/CombatBehaviorTree.inl:109
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorLand_float {
struct MemoryManager;
class CombatBehaviorLand;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

void CombatBehaviorTreeNode_ctor(void* node) throw();

class __declspec(novtable) CombatBehaviorNodeBase
{
public:
    virtual ~CombatBehaviorNodeBase() {}
    uint8_t header[0x20];
    CombatBehaviorNodeBase() throw() { CombatBehaviorTreeNode_ctor(this); }
};

template <class Owner, class Expression>
class CombatBehaviorTreeNodeObject1 : public CombatBehaviorNodeBase
{
public:
    Expression expression;
    CombatBehaviorTreeNodeObject1(const Expression& source) throw() : expression(source) {}
    virtual ~CombatBehaviorTreeNodeObject1() {}
};

typedef CombatBehaviorTreeNodeObject1<CombatBehaviorLand, float> LandNode;

// Allocates a land behavior node holding the given value.
void* CombatBehaviorTree_CreateObject_CombatBehaviorLand_float(const float* arData1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(LandNode), 0, false);
    return memory ? new (memory) LandNode(*arData1) : 0;
}
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorLand_float

// @f4 0x141156160  game/ai/combat/CombatBehaviorTree.inl:109
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorLandNearby_float {
// CombatBehaviorTree_CreateObject_CombatBehaviorLandNearby_float: creates a CombatBehaviorTreeNodeObject1<CombatBehaviorLandNearby, float> from
// the small-block pool holding the given float argument.

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void* MemoryManager_Allocate(InstancePool* a_pool, unsigned long long a_size, unsigned int a_alignment, bool a_aligned);

class CombatBehaviorLandNearby;

template <class Behavior, class Arg>
class CombatBehaviorTreeNodeObject1
{
public:
    virtual ~CombatBehaviorTreeNodeObject1() {}

    void CombatBehaviorTreeNode_ctor();

    unsigned char pad08[0x20];
    Arg argument;
};

typedef CombatBehaviorTreeNodeObject1<CombatBehaviorLandNearby, float> LandNearbyNode;

struct LandNearbyArgs
{
    LandNearbyNode* CombatBehaviorTree_CreateObject_CombatBehaviorLandNearby_float();

    float distance;
};

LandNearbyNode* LandNearbyArgs::CombatBehaviorTree_CreateObject_CombatBehaviorLandNearby_float()
{
    if (MemoryManager_Instance_uiinitFence.state != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    LandNearbyNode* node = static_cast<LandNearbyNode*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x30, 0, false));
    if (node) {
        node->CombatBehaviorTreeNode_ctor();
        node->LandNearbyNode::~CombatBehaviorTreeNodeObject1();
        node->argument = distance;
        return node;
    }
    return 0;
}
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorLandNearby_float

// @f4 0x1411561e0  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorOrbit {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorOrbit;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorOrbit>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorOrbit

// @f4 0x141156250  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorOrbitDistant {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorOrbitDistant;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorOrbitDistant>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorOrbitDistant

// @f4 0x1411562c0  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorPerchAttack {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorPerchAttack;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorPerchAttack>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorPerchAttack

// @f4 0x141156330  game/ai/combat/CombatBehaviorTree.inl:109
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorRepeat_FLAGS {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
// Vtable of CombatBehaviorTreeNodeObject1<CombatBehaviorIdle, float>.
extern char CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorRepeat;

// A behaviour-tree node: its vtable and the value copied from the caller.
struct CombatBehaviorTreeNode {
    const void* vtable;
    uint8_t gap_08[0x20];
    uint32_t value;
};

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint32_t size, uint32_t alignment, bool aligned);
void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNode* node);

// Allocates a 0x30-byte node, runs the base initialiser on it, installs the node's vtable and copies a value.
CombatBehaviorTreeNode* CombatBehaviorTree_CreateObject_CombatBehaviorRepeat_FLAGS(const uint32_t* arData1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    CombatBehaviorTreeNode* node = static_cast<CombatBehaviorTreeNode*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x30, 0, false));
    if (node != 0)
    {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorRepeat;
        node->value = *arData1;
        return node;
    }

    return 0;
}
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorRepeat_FLAGS

// @f4 0x1411563b0  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorTakeoff {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorTakeoff;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorTakeoff>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorTakeoff

// @f4 0x141156430  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorDiveBomb {
// CombatBehaviorStack_Deallocate_CombatBehaviorDiveBomb: pops the top 8-byte entry off a byte stack, releasing the reference it holds.

struct NiRefObject
{
    virtual void Unk_00();
    virtual void DeleteThis();

    long m_uiRefCount;
};

struct StackEntry
{
    ~StackEntry()
    {
        NiRefObject* held = ref;
        if (held && _InterlockedDecrement(&held->m_uiRefCount) == 0) {
            held->DeleteThis();
        }
    }

    NiRefObject* ref;
};

struct CombatBehaviorStack
{
    void CombatBehaviorStack_Deallocate_CombatBehaviorDiveBomb();

    char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiSize;
};

void CombatBehaviorStack::CombatBehaviorStack_Deallocate_CombatBehaviorDiveBomb()
{
    StackEntry* entry = reinterpret_cast<StackEntry*>(pBuffer + (uiSize - 0x8));
    entry->~StackEntry();
    uiSize -= 0x8;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorDiveBomb

// @f4 0x1411564d0  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorGroundAttack {
// A reference-counted object.  The first virtual slot is unused here; the
// engine's DeleteThis is the second slot, which is what the listing calls.
class NiRefObject {
public:
    virtual void AddRef();
    virtual void DeleteThis();
    uint32_t m_uiRefCount;
};

// One 24-byte record held at the end of the byte-sized stack.
struct Entry {
    NiRefObject* first;
    NiRefObject* second;
    void* payload;
};

// A stack of records whose used size is kept in bytes at +0xc.
struct CombatBehaviorStack {
    Entry* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
    void Deallocate();
};

extern uint32_t CombatBehaviorTrackedFlightAction_uiActiveCount;

static inline void ReleaseObject(NiRefObject* object)
{
    if (object) {
        long count = _InterlockedDecrement((long*)&object->m_uiRefCount);
        if (count == 0)
            object->DeleteThis();
    }
}

void CombatBehaviorStack::Deallocate()
{
    Entry* entry = (Entry*)((char*)pBuffer + (uiSize - 0x18));
    ReleaseObject(entry->second);
    ReleaseObject(entry->first);
    --CombatBehaviorTrackedFlightAction_uiActiveCount;
    uiSize -= 0x18;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorGroundAttack

// @f4 0x141156530  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorHover {
struct CombatBehaviorStack;
struct Object2;
struct NiRefObject;
struct Object4;

struct CombatBehaviorStack
{
    void* pBuffer; // +0x0
    uint8_t pad8[0x4];
    int uiSize; // +0xc
    void Deallocate();
};

struct Object2
{
    Object4* m0; // +0x0
    NiRefObject* m8; // +0x8
};

struct NiRefObject
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int CombatBehaviorTrackedFlightAction_CombatBehaviorHover_uiActiveCount;

void CombatBehaviorStack::Deallocate()
{
    Object2* sub = (Object2*)((uint8_t*)pBuffer + ((unsigned __int64)(unsigned int)(uiSize - 0x20)));
    if (sub->m8 != 0)
    {
        NiRefObject* value2 = sub->m8;
        long count0 = _InterlockedDecrement((long*)&sub->m8->m8);
        if (count0 == 0)
        {
            value2->vf1();
        }
    }
    if (sub->m0 != 0)
    {
        Object4* value3 = sub->m0;
        if (_InterlockedDecrement((long*)&sub->m0->m8) == 0)
        {
            value3->vf1();
        }
    }
    --CombatBehaviorTrackedFlightAction_CombatBehaviorHover_uiActiveCount;
    uiSize += -0x20;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorHover

// @f4 0x141156590  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorLand {
// A reference-counted object.  The first virtual slot is unused here; the
// engine's DeleteThis is the second slot, which is what the listing calls.
class NiRefObject {
public:
    virtual void AddRef();
    virtual void DeleteThis();
    uint32_t m_uiRefCount;
};

// One 24-byte record held at the end of the byte-sized stack.
struct Entry {
    NiRefObject* first;
    NiRefObject* second;
    void* payload;
};

// A stack of records whose used size is kept in bytes at +0xc.
struct CombatBehaviorStack {
    Entry* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
    void Deallocate();
};

extern uint32_t CombatBehaviorTrackedFlightAction_CombatBehaviorLand_uiActiveCount;

static inline void ReleaseObject(NiRefObject* object)
{
    if (object) {
        long count = _InterlockedDecrement((long*)&object->m_uiRefCount);
        if (count == 0)
            object->DeleteThis();
    }
}

void CombatBehaviorStack::Deallocate()
{
    Entry* entry = (Entry*)((char*)pBuffer + (uiSize - 0x18));
    ReleaseObject(entry->second);
    ReleaseObject(entry->first);
    --CombatBehaviorTrackedFlightAction_CombatBehaviorLand_uiActiveCount;
    uiSize -= 0x18;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorLand

// @f4 0x1411565f0  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorLandNearby {
// A reference-counted object.  The first virtual slot is unused here; the
// engine's DeleteThis is the second slot, which is what the listing calls.
class NiRefObject {
public:
    virtual void AddRef();
    virtual void DeleteThis();
    uint32_t m_uiRefCount;
};

// One 24-byte record held at the end of the byte-sized stack.
struct Entry {
    NiRefObject* first;
    NiRefObject* second;
    void* payload;
};

// A stack of records whose used size is kept in bytes at +0xc.
struct CombatBehaviorStack {
    Entry* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
    void Deallocate();
};

extern uint32_t CombatBehaviorTrackedFlightAction_CombatBehaviorLand_uiActiveCount;

static inline void ReleaseObject(NiRefObject* object)
{
    if (object) {
        long count = _InterlockedDecrement((long*)&object->m_uiRefCount);
        if (count == 0)
            object->DeleteThis();
    }
}

void CombatBehaviorStack::Deallocate()
{
    Entry* entry = (Entry*)((char*)pBuffer + (uiSize - 0x18));
    ReleaseObject(entry->second);
    ReleaseObject(entry->first);
    --CombatBehaviorTrackedFlightAction_CombatBehaviorLand_uiActiveCount;
    uiSize -= 0x18;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorLandNearby

// @f4 0x141156650  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorOrbit {
// src: reasoned layout from this function: a 16-byte stack element, a reference-counted pointer first
struct PopStackElement16 {
    PopStackObject* object;  // 00
    uint8_t unk08[8];

    ~PopStackElement16() throw()
    {
        PopStackObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeleteThis();
        }
    }
};

// src: reasoned layout from this function: a byte stack (data, capacity, used size)
struct CombatBehaviorStack {
    uint8_t* pBuffer;       // 00
    uint32_t uiBufferSize;   // 08
    uint32_t uiSize;       // 0C
    void Deallocate();
};

// src: the function's name is not known. Pops the stack's last 16-byte element: releases its pointer and shrinks the
// size.
void CombatBehaviorStack::Deallocate()
{
    reinterpret_cast<PopStackElement16*>(pBuffer + static_cast<uint32_t>(uiSize - static_cast<uint32_t>(sizeof(PopStackElement16))))->~PopStackElement16();
    uiSize -= sizeof(PopStackElement16);
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorOrbit

// @f4 0x141156680  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorOrbitDistant {
// src: reasoned layout from this function: a 8-byte stack element, a reference-counted pointer first
struct PopStackElement8 {
    PopStackObject* object;  // 00

    ~PopStackElement8() throw()
    {
        PopStackObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeleteThis();
        }
    }
};

// src: reasoned layout from this function: a byte stack (data, capacity, used size)
struct CombatBehaviorStack {
    uint8_t* pBuffer;       // 00
    uint32_t uiBufferSize;   // 08
    uint32_t uiSize;       // 0C
    void Deallocate();
};

// src: the function's name is not known. Pops the stack's last 8-byte element: releases its pointer and shrinks the
// size.
void CombatBehaviorStack::Deallocate()
{
    reinterpret_cast<PopStackElement8*>(pBuffer + static_cast<uint32_t>(uiSize - static_cast<uint32_t>(sizeof(PopStackElement8))))->~PopStackElement8();
    uiSize -= sizeof(PopStackElement8);
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorOrbitDistant

// @f4 0x141156730  shared/tesforms/world/BGSLoadedReferenceCollection.h:57
namespace ns_LoadedReferenceMap_ForEach_FindPerchFunctor {
void BSReadWriteLock_LockForRead(void*);
void BSTScatterTableBase_ForEachImpl_FindPerchFunctor(void*, void*);
void BSReadWriteLock_UnlockRead(void*);

void LoadedReferenceMap_ForEach_FindPerchFunctor(void* apArg1, void* arFunctor)
{
    BSReadWriteLock_LockForRead(apArg1);
    BSTScatterTableBase_ForEachImpl_FindPerchFunctor((uint8_t*)apArg1 + 0x10, arFunctor);
    if (apArg1 != 0)
    {
        BSReadWriteLock_UnlockRead(apArg1);
    }
}
}   // namespace ns_LoadedReferenceMap_ForEach_FindPerchFunctor

// @f4 0x141156770  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_f9eeca40 {
int CombatBehaviorFlight_lambda_f9eeca40_operator_call(void* visitor, void** item);

struct ItemList
{
    void* unknown00;            // 0x00
    void** data;                // 0x08
    uint32_t capacity;          // 0x10
    uint32_t pad14;
    uint32_t size;              // 0x18

    void** begin() { return size == 0 ? 0 : data; }
    void** end() { return size == 0 ? 0 : data + size; }
};

// Visits every item; stops at the first result other than 1 and returns it.
int BSTArray_ForEach_lambda_f9eeca40(ItemList* list, void* functor)
{
    void** it = list->begin();
    void** last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = CombatBehaviorFlight_lambda_f9eeca40_operator_call(functor, it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_f9eeca40

// @f4 0x1411567e0  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_FindPerchFunctor {
// BSTScatterTableBase_ForEachImpl_FindPerchFunctor: hands every entry of a scatter table (a 32-bit key and a reference handle) to the visitor
// (FindPerchFunctor_operator_call), stopping early when it answers anything but 1 (go on). The handle goes by value, so the call gets
// a copy. The table, its iterator and the handle are private stand-ins in own words (BSTScatterTable in CommonLibF4
// BSTHashMap.h, the handle after CommonLibF4 BSPointerHandle.h) until include/ has them.

// A reference handle, copied through its copy constructor.
class ReferenceHandle
{
public:
    ReferenceHandle(const ReferenceHandle& other) : _handle(other._handle) {}

    uint32_t _handle;
};

// True while an iterator is inside the entry array on an unused entry.
template <class Entry>
inline bool IsEmptySlot(const Entry* entry, const Entry* end)
{
    return entry < end && entry->next == 0;
}

class FindPerchFunctor
{
public:
    uint32_t FindPerchFunctor_operator_call(uint32_t key, ReferenceHandle value) const;
};

class ScatterTable
{
public:
    struct Entry
    {
        uint32_t key;
        ReferenceHandle value;
        Entry* next;
    };

    struct Iterator
    {
        Iterator& operator++()
        {
            do
                ++entry;
            while (entry < last && !entry->next);
            return *this;
        }

        Entry* entry;
        Entry* last;
    };

    Iterator begin() const
    {
        Iterator it = { 0, 0 };
        if (entries)
        {
            it.entry = entries;
            it.last = entries + capacity;
            while (IsEmptySlot(it.entry, it.last))
                ++it.entry;
        }
        return it;
    }

    Iterator end() const
    {
        Iterator it = { 0, 0 };
        if (entries)
        {
            it.entry = entries + capacity;
            it.last = entries + capacity;
        }
        return it;
    }

    void BSTScatterTableBase_ForEachImpl_FindPerchFunctor(const FindPerchFunctor& visitor) const;

    uint8_t unknown000[0x4];
    uint32_t capacity;
    uint8_t unknown008[0x18];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_ForEachImpl_FindPerchFunctor(const FindPerchFunctor& aFunctor) const
{
    Iterator it = begin();
    Iterator last = end();
    uint32_t result = 1;
    for (; it.entry != last.entry && result == 1; ++it)
        result = aFunctor.FindPerchFunctor_operator_call(it.entry->key, it.entry->value);
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_FindPerchFunctor

// @f4 0x141156b80  game/ai/combat/CombatObject.h:47
namespace ns_CombatObjectT_Load_CombatTargetSelectorFixed {
struct NiRefObject
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long m_uiRefCount;
};

NiRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* apThis);

void CombatObjectT_Load_CombatTargetSelectorFixed(void* apLoadGameBuffer, NiRefObject** arspCombatObject)
{
	NiRefObject* pNew = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
	NiRefObject* pOld = *arspCombatObject;
	if (pOld != pNew)
	{
		if (pNew)
			_InterlockedIncrement(&pNew->m_uiRefCount);
		*arspCombatObject = pNew;
		if (pOld && !_InterlockedDecrement(&pOld->m_uiRefCount))
			pOld->DeleteThis();
	}
}
}   // namespace ns_CombatObjectT_Load_CombatTargetSelectorFixed

// @f4 0x141156bc0  bscore/bstarrayalg.inl:471
namespace ns_Shuffle {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class TESIdleForm;

// The scrap-heap allocator a BSScrapArray draws its block from.  src: CommonLibF4
class BSScrapArrayAllocator
{
public:
    ScrapHeap* pHeap;      // 00
    void* pBuffer;         // 08
    uint32_t uiCapacity;   // 10
    uint32_t uiReserved;   // 14
};

// The engine's dynamic array.  src: CommonLibF4
template <class T, class Allocator>
class BSTArray
{
public:
    Allocator _allocator;   // 00
    uint32_t uiSize;        // 18
};

namespace BSRandom
{
    uint32_t UnsignedInt(uint32_t auiRange);
}

// Draws the array's items into a random order: every item from the top down trades places
// with one drawn from the items at or below it.
// src: PC_PDB_2019 0x141156bc0
template <class T, class Allocator>
void Shuffle(BSTArray<T, Allocator>& arArray)
{
    uint32_t uiSize = arArray.uiSize;
    if (uiSize > 1)
    {
        for (uint32_t i = uiSize - 1; i > 0; --i)
        {
            uint32_t j = BSRandom::UnsignedInt(i + 1);
            T* pBuffer = static_cast<T*>(arArray._allocator.pBuffer);
            T* pItem = pBuffer + i;
            T* pOther = pBuffer + j;
            T tTemp = *pItem;
            *pItem = *pOther;
            *pOther = tTemp;
        }
    }
}

template void Shuffle<const TESIdleForm*, BSScrapArrayAllocator>(
    BSTArray<const TESIdleForm*, BSScrapArrayAllocator>& arArray);
}   // namespace ns_Shuffle

// @f4 0x141156c20  bscore/bstarrayalg.inl:471
namespace ns_Shuffle_NiPoint3_BSScrapArrayAllocator {
namespace BSRandom { uint32_t UnsignedInt(uint32_t aMax); }
namespace BSTArrayInternal { void SwapElements(void* a, void* b, void* temp, uint32_t size); }


template <class T, class A>
class BSTArray : public A
{
public:
    BSTArrayBase base;
    T* begin() { return this->data; }
    uint32_t size() const { return base.size; }
    void Swap(uint32_t i, uint32_t j)
    {
        T temp;
        BSTArrayInternal::SwapElements((char*)this->data + i * sizeof(T), (char*)this->data + j * sizeof(T), &temp, sizeof(T));
    }
};

template <class T, class A>
void Shuffle(BSTArray<T, A>& arArray)
{
    uint32_t count = arArray.size();
    if (count > 1)
    {
        for (uint32_t i = count - 1; 0 < i; --i)
        {
            uint32_t j = BSRandom::UnsignedInt(i + 1);
            arArray.Swap(i, j);
        }
    }
}

template void Shuffle<NiPoint3, BSScrapArrayAllocator>(BSTArray<NiPoint3, BSScrapArrayAllocator>&);
}   // namespace ns_Shuffle_NiPoint3_BSScrapArrayAllocator

// @f4 0x141156c90  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_DiveBombPathController_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_DiveBombPathController;
extern char AutoRegisterCombatObject_DiveBombPathController_vftable;
extern unsigned int DiveBombPathController_GetClassType_uiclassType;
extern unsigned int DiveBombPathController_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_DiveBombPathController_ctor(Registrant* object)
{
    if ((DiveBombPathController_GetClassType_local_static_guard & 1) == 0) {
        DiveBombPathController_GetClassType_local_static_guard |= 1;
        DiveBombPathController_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("DiveBombPathController");
    }
    unsigned int handle;
    unsigned int id = DiveBombPathController_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_DiveBombPathController;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_DiveBombPathController_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_DiveBombPathController_ctor

// @f4 0x141156d80  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_DiveBombPathController {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class DiveBombPathController;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<DiveBombPathController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<DiveBombPathController, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<DiveBombPathController, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<DiveBombPathController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<DiveBombPathController, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<DiveBombPathController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_DiveBombPathController

// @f4 0x141156dd0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_DiveBombPathController {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class DiveBombPathController;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<DiveBombPathController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_DiveBombPathController

// @f4 0x141156e20  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_BSPathingGoal_ctor {
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSScrapArray_BSPathingGoal_ctor(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSScrapArray_BSPathingGoal_ctor

// @f4 0x141156e50  bscore/BSTArray.inl:43
namespace ns_BSTArray_Actor_BSTSmallArrayHeapAllocator_1024_ctor {
void BSTArrayBase_ctor(void*);

void* BSTArray_Actor_BSTSmallArrayHeapAllocator_1024_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x408);
    return apArg1;
}
}   // namespace ns_BSTArray_Actor_BSTSmallArrayHeapAllocator_1024_ctor

// @f4 0x141156e80  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSPathingGoal_BSScrapArrayAllocator_ctor {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSTArray_BSPathingGoal_BSScrapArrayAllocator_ctor(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSPathingGoal_BSScrapArrayAllocator_ctor

// @f4 0x141156ec0  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_Actor_128_ctor {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_Actor_128_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x408);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_Actor_128_ctor

// @f4 0x141157000  game/ai/combat/CombatBehaviorTreeNode.h:224
namespace ns_CombatBehaviorTreeConditionalNode_ctor_FLY_STATE {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned char u38;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

extern void* CombatBehaviorTreeConditionalNode_vftable_FLY_STATE[];
void CombatBehaviorTreeNode_ctor();

Object* CombatBehaviorTreeConditionalNode_ctor_FLY_STATE(Object* apThis, Arg1* arCondition, unsigned char abFail)
{
	CombatBehaviorTreeNode_ctor();
	apThis->pVtable = CombatBehaviorTreeConditionalNode_vftable_FLY_STATE;
	apThis->u28 = arCondition->u0;
	apThis->u30 = arCondition->u8;
	apThis->u38 = (unsigned char)((unsigned char)abFail);
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_ctor_FLY_STATE

// @f4 0x141157050  game/ai/combat/CombatBehaviorTreeNode.h:224
namespace ns_CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorUnaryExpression_CombatBehaviorFunc2 {
// The unary "not" expression over a two-actor function (two pointer-sized words).
struct NotExpression {
    const void* function;
    const void* arguments;
};

// A behaviour-tree node that runs its children while its expression holds.
struct ConditionalNode {
    const void* const* vtable;
    void* name;
    void* unk10;
    void* unk18;
    uint32_t unk20;
    NotExpression expression;
    bool flag;

    ConditionalNode* CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorUnaryExpression_CombatBehaviorFunc2(const NotExpression& condition, bool value);
};

// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<...,OpNot>>> vtable.  src: RTTI
extern const void* CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorUnaryExpression_CombatBehaviorFunc2[];

ConditionalNode* CombatBehaviorTreeNode_ctor(ConditionalNode* node);

// Builds the node: base node construction, then its own vtable, expression and flag.
ConditionalNode* ConditionalNode::CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorUnaryExpression_CombatBehaviorFunc2(const NotExpression& arCondition, bool abFail)
{
    CombatBehaviorTreeNode_ctor(this);
    vtable = CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorUnaryExpression_CombatBehaviorFunc2;
    expression = arCondition;
    flag = abFail;
    return this;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorUnaryExpression_CombatBehaviorFunc2

// @f4 0x1411570a0  game/ai/combat/CombatBehaviorTreeNode.h:164
namespace ns_CombatBehaviorTreeNodeCondition_ctor {
struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned __int64 u30;
};

struct Source
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

void CombatBehaviorTreeNode_ctor(Object* apThis, Source* apOther);
extern void* CombatBehaviorTreeNodeCondition_vftable[];

Object* CombatBehaviorTreeNodeCondition_ctor(Object* apThis, Source* arCondition)
{
	CombatBehaviorTreeNode_ctor(apThis, arCondition);
	apThis->pVtable = CombatBehaviorTreeNodeCondition_vftable;
	apThis->u28 = arCondition->u0;
	apThis->u30 = arCondition->u8;
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeNodeCondition_ctor

// @f4 0x1411570e0  game/ai/combat/CombatBehaviorTreeNode.h:110
namespace ns_CombatBehaviorTreeNodeObject1_CombatBehaviorLand_float_ctor {
// CombatBehaviorTreeNodeObject1<T, float>: a behavior tree node object holding one float argument.  src: RTTI CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float>
struct CombatBehaviorTreeNodeObject1_CombatBehaviorLand_float {
    const void* const* vtable;
    uint8_t node[0x20];
    float arg1;
};

// vtable of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (src: RTTI)
extern const void* const CombatBehaviorTreeNodeObject1_CombatBehaviorLand_float_vftable[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (base node, own vtable, the float argument)
CombatBehaviorTreeNodeObject1_CombatBehaviorLand_float* ConstructCombatBehaviorTreeNodeObject1_CombatBehaviorLand_float(CombatBehaviorTreeNodeObject1_CombatBehaviorLand_float* object, const float& arData1)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = CombatBehaviorTreeNodeObject1_CombatBehaviorLand_float_vftable;
    object->arg1 = arData1;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_CombatBehaviorLand_float_ctor

// @f4 0x141157120  game/ai/combat/CombatBehaviorTreeNode.h:110
namespace ns_CombatBehaviorTreeNodeObject1_CombatBehaviorLandNearby_float_ctor {
// CombatBehaviorTreeNodeObject1<T, float>: a behavior tree node object holding one float argument.  src: RTTI CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float>
struct CombatBehaviorTreeNodeObject1_CombatBehaviorLandNearby_float {
    const void* const* vtable;
    uint8_t node[0x20];
    float arg1;
};

// vtable of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (src: RTTI)
extern const void* const CombatBehaviorTreeNodeObject1_CombatBehaviorLandNearby_float_vftable[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (base node, own vtable, the float argument)
CombatBehaviorTreeNodeObject1_CombatBehaviorLandNearby_float* ConstructCombatBehaviorTreeNodeObject1_CombatBehaviorLandNearby_float(CombatBehaviorTreeNodeObject1_CombatBehaviorLandNearby_float* object, const float& arData1)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = CombatBehaviorTreeNodeObject1_CombatBehaviorLandNearby_float_vftable;
    object->arg1 = arData1;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_CombatBehaviorLandNearby_float_ctor

// @f4 0x141157160  game/ai/combat/CombatBehaviorTreeNode.h:110
namespace ns_CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorRepeat {
// CombatBehaviorTreeNodeObject1<T, float>: a behavior tree node object holding one float argument.  src: RTTI CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float>
struct CombatBehaviorTreeNodeObject1_CombatBehaviorRepeat_CombatBehaviorRepeatFLAGS {
    const void* const* vtable;
    uint8_t node[0x20];
    float arg1;
};

// vtable of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (src: RTTI)
extern const void* const CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorRepeat[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (base node, own vtable, the float argument)
CombatBehaviorTreeNodeObject1_CombatBehaviorRepeat_CombatBehaviorRepeatFLAGS* ConstructCombatBehaviorTreeNodeObject1_CombatBehaviorRepeat_CombatBehaviorRepeatFLAGS(CombatBehaviorTreeNodeObject1_CombatBehaviorRepeat_CombatBehaviorRepeatFLAGS* object, const float& arData1)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorRepeat;
    object->arg1 = arData1;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorRepeat

// @f4 0x1411571a0
namespace ns_CombatBehaviorTreeNodeObject_ctor_WeightedRandomChildSelector {
// Base constructor of the object.
void CombatBehaviorTreeNode_ctor(ConstructedObject* object);

extern const char CombatBehaviorTreeNodeObject_vftable_WeightedRandomChildSelector;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* CombatBehaviorTreeNodeObject_ctor_WeightedRandomChildSelector(ConstructedObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObject_vftable_WeightedRandomChildSelector;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_ctor_WeightedRandomChildSelector

// @f4 0x1411571d0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorDiveBomb_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObject_CombatBehaviorDiveBomb_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_CombatBehaviorDiveBomb_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_CombatBehaviorDiveBomb_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObject_CombatBehaviorDiveBomb_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorDiveBomb_ctor

// @f4 0x141157200
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFlyingAttack_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObject_CombatBehaviorFlyingAttack_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_CombatBehaviorFlyingAttack_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_CombatBehaviorFlyingAttack_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObject_CombatBehaviorFlyingAttack_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFlyingAttack_ctor

// @f4 0x141157230
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorGroundAttack_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObject_CombatBehaviorGroundAttack_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_CombatBehaviorGroundAttack_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_CombatBehaviorGroundAttack_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObject_CombatBehaviorGroundAttack_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorGroundAttack_ctor

// @f4 0x141157260
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorHover_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObject_CombatBehaviorHover_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_CombatBehaviorHover_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_CombatBehaviorHover_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObject_CombatBehaviorHover_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorHover_ctor

// @f4 0x141157290
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorLand_ctor {
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorLand_vftable[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObject_CombatBehaviorLand_ctor(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObject_CombatBehaviorLand_vftable;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorLand_ctor

// @f4 0x1411572c0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorOrbit_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObject_CombatBehaviorOrbit_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_CombatBehaviorOrbit_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_CombatBehaviorOrbit_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObject_CombatBehaviorOrbit_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorOrbit_ctor

// @f4 0x1411572f0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorOrbitDistant_ctor {
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorOrbitDistant_vftable[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObject_CombatBehaviorOrbitDistant_ctor(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObject_CombatBehaviorOrbitDistant_vftable;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorOrbitDistant_ctor

// @f4 0x141157320
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorPerchAttack_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObject_CombatBehaviorPerchAttack_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_CombatBehaviorPerchAttack_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_CombatBehaviorPerchAttack_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObject_CombatBehaviorPerchAttack_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorPerchAttack_ctor

// @f4 0x141157350
extern "C" {
void CombatBehaviorTreeNode_ctor(void* self);
extern const unsigned char CombatBehaviorTreeNodeObject_CombatBehaviorTakeoff_vftable[];
}

// CombatBehaviorTreeNodeObject<CombatBehaviorTakeoff>  // src: PDB 1.10.155
struct CombatBehaviorTakeoffNode
{
    const unsigned char* vftable; // __vftable

    CombatBehaviorTakeoffNode* CombatBehaviorTreeNodeObject_CombatBehaviorTakeoff_ctor(); // src: PDB 1.10.155
};

CombatBehaviorTakeoffNode* CombatBehaviorTakeoffNode::CombatBehaviorTreeNodeObject_CombatBehaviorTakeoff_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObject_CombatBehaviorTakeoff_vftable;
    return this;
}

// @f4 0x141157380
namespace ns_CombatBehaviorTreeNodeObjectBase_ctor_WeightedRandomChildSelector {
extern const char CombatBehaviorTreeNodeObjectBase_vftable_WeightedRandomChildSelector[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObjectBase_ctor_WeightedRandomChildSelector(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObjectBase_vftable_WeightedRandomChildSelector;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_ctor_WeightedRandomChildSelector

// @f4 0x1411573b0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorDiveBomb_ctor {
extern const char CombatBehaviorTreeNodeObjectBase_CombatBehaviorDiveBomb_vftable[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObjectBase_CombatBehaviorDiveBomb_ctor(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObjectBase_CombatBehaviorDiveBomb_vftable;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorDiveBomb_ctor

// @f4 0x1411573e0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlyingAttack_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlyingAttack_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlyingAttack_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlyingAttack_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlyingAttack_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlyingAttack_ctor

// @f4 0x141157410
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGroundAttack_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_CombatBehaviorGroundAttack_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_CombatBehaviorGroundAttack_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_CombatBehaviorGroundAttack_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_CombatBehaviorGroundAttack_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGroundAttack_ctor

// @f4 0x141157440
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorHover_ctor {
extern const char CombatBehaviorTreeNodeObjectBase_CombatBehaviorHover_vftable[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObjectBase_CombatBehaviorHover_ctor(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObjectBase_CombatBehaviorHover_vftable;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorHover_ctor

// @f4 0x141157470
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLand_ctor {
extern const char CombatBehaviorTreeNodeObjectBase_CombatBehaviorLand_vftable[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObjectBase_CombatBehaviorLand_ctor(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObjectBase_CombatBehaviorLand_vftable;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLand_ctor

// @f4 0x1411574a0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLandNearby_ctor {
extern const char CombatBehaviorTreeNodeObjectBase_CombatBehaviorLandNearby_vftable[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObjectBase_CombatBehaviorLandNearby_ctor(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObjectBase_CombatBehaviorLandNearby_vftable;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLandNearby_ctor

// @f4 0x1411574d0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbit_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbit_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbit_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbit_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbit_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbit_ctor

// @f4 0x141157500
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbitDistant_ctor {
extern const void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbitDistant_vftable[];

// Stands in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbitDistant> (class name from its RTTI vtable).
struct CombatBehaviorTreeNodeObjectBaseOrbitDistant
{
    const void* const* vtable;

    CombatBehaviorTreeNodeObjectBaseOrbitDistant* CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbitDistant_ctor();
};

void CombatBehaviorTreeNode_ctor(void* node);

CombatBehaviorTreeNodeObjectBaseOrbitDistant* CombatBehaviorTreeNodeObjectBaseOrbitDistant::CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbitDistant_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vtable = CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbitDistant_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbitDistant_ctor

// @f4 0x141157530
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPerchAttack_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_CombatBehaviorPerchAttack_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_CombatBehaviorPerchAttack_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_CombatBehaviorPerchAttack_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_CombatBehaviorPerchAttack_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPerchAttack_ctor

// @f4 0x141157560
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorTakeoff_ctor {
extern const char CombatBehaviorTreeNodeObjectBase_CombatBehaviorTakeoff_vftable[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObjectBase_CombatBehaviorTakeoff_ctor(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObjectBase_CombatBehaviorTakeoff_vftable;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorTakeoff_ctor

// @f4 0x141157590  game/ai/combat/CombatBehaviorTreeNode.h:281
namespace ns_CombatBehaviorTreeValueNodeT_ctor_FLY_STATE_OpEquals {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc16 {
    void* function;
    uintptr_t adjustor;
};
struct LocalCombatBehaviorTreeValueNodeT {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc16 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const CombatBehaviorTreeValueNodeT_vftable_FLY_STATE_OpEquals[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorBinaryExpression@V?$CombatBehaviorMemberFunc@VActor@@P8ActorState@@EBA?AW4FLY_STATE@@XZ@@W4FLY_STATE@@UOpEquals@@@@@@@@6B@
LocalCombatBehaviorTreeValueNodeT* ConstructCombatBehaviorTreeValueNodeT(LocalCombatBehaviorTreeValueNodeT* object, const CombatBehaviorExpressionMemberFunc16& arValue, void* apNode)
{
    CombatBehaviorTreeNode_ctor(object);
    object->value = apNode;
    object->vtable = CombatBehaviorTreeValueNodeT_vftable_FLY_STATE_OpEquals;
    object->expression = arValue;
    return object;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_ctor_FLY_STATE_OpEquals

// @f4 0x1411575e0  game/ai/combat/CombatBehaviorTreeNode.h:281
namespace ns_CombatBehaviorTreeValueNodeT_ctor_Actor_bool {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc16 {
    void* function;
    uintptr_t adjustor;
};
struct LocalCombatBehaviorTreeValueNodeT {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc16 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const CombatBehaviorTreeValueNodeT_vftable_Actor_bool[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VActor@@P81@EBA_NXZ@@@@@@6B@
LocalCombatBehaviorTreeValueNodeT* ConstructCombatBehaviorTreeValueNodeT(LocalCombatBehaviorTreeValueNodeT* object, const CombatBehaviorExpressionMemberFunc16& arValue, void* apNode)
{
    CombatBehaviorTreeNode_ctor(object);
    object->value = apNode;
    object->vtable = CombatBehaviorTreeValueNodeT_vftable_Actor_bool;
    object->expression = arValue;
    return object;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_ctor_Actor_bool

// @f4 0x141157630  game/ai/combat/CombatBehaviorTreeNode.h:281
namespace ns_CombatBehaviorTreeValueNodeT_ctor_Actor_ActorState {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc8 {
    void* function;
};
struct LocalCombatBehaviorTreeValueNodeT {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc8 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const CombatBehaviorTreeValueNodeT_vftable_Actor_ActorState[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VActor@@P8ActorState@@EBA_NXZ@@@@@@6B@
LocalCombatBehaviorTreeValueNodeT* ConstructCombatBehaviorTreeValueNodeT(LocalCombatBehaviorTreeValueNodeT* object, const CombatBehaviorExpressionMemberFunc8& arValue, void* apNode)
{
    CombatBehaviorTreeNode_ctor(object);
    object->value = apNode;
    object->vtable = CombatBehaviorTreeValueNodeT_vftable_Actor_ActorState;
    object->expression = arValue;
    return object;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_ctor_Actor_ActorState

// @f4 0x141157830  game/ai/combat/CombatBehaviorFlight.cpp:62
namespace ns_CombatBehaviorTreeFlight_ctor {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeFlight {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeFlight (src: RTTI)
extern const void* const CombatBehaviorTreeFlight_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);

// src: RTTI + STRING "Flight": constructor of CombatBehaviorTreeFlight
CombatBehaviorTreeFlight* ConstructCombatBehaviorTreeFlight(CombatBehaviorTreeFlight* tree)
{
    CombatBehaviorTree_ctor(tree, "Flight");
    tree->vtable = CombatBehaviorTreeFlight_vftable;
    return tree;
}
}   // namespace ns_CombatBehaviorTreeFlight_ctor

// @f4 0x1411578c0  game/ai/combat/CombatBehaviorFlight.cpp:526
namespace ns_FindLandingAvoidActorsFunctor_ctor {
struct FindLandingAvoidActorsFunctor;

struct Member408_Object
{
	char data[0x8];
};

struct FindLandingAvoidActorsFunctor
{
	unsigned int u0;
	char pad04[0x404];
	Member408_Object k408;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_ProcessLists;
void BSTArrayBase_ctor(void*);
void ProcessLists_ForHighProcessArray_FindLandingAvoidActorsFunctor(unsigned __int64, FindLandingAvoidActorsFunctor*);

FindLandingAvoidActorsFunctor* FindLandingAvoidActorsFunctor_ctor(FindLandingAvoidActorsFunctor* apThis)
{
	apThis->u0 = 0x80000000;
	BSTArrayBase_ctor(&apThis->k408);
	ProcessLists_ForHighProcessArray_FindLandingAvoidActorsFunctor(BSTSingletonSDMBase_pinstanceS_ProcessLists, apThis);
	return apThis;
}
}   // namespace ns_FindLandingAvoidActorsFunctor_ctor

// @f4 0x141157900
namespace ns_FindPerchFunctor_ctor {
void BSTArrayBase_ctor(void* child);

InitializedOwner* FindPerchFunctor_ctor(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_FindPerchFunctor_ctor

// @f4 0x141157970
namespace ns_BSScrapArray_BSPathingGoal_dtor {
extern "C" void __fastcall BSScrapArrayAllocator_Deallocate(void* arr);
extern "C" void __fastcall BSTArrayBase_dtor(void* base);

extern "C" void __fastcall BSPathingLocation_dtor(void* p);

struct Elem {
    uint8_t pad0[0x10];
    void* name;
    uint8_t tail[0x38];
};

struct Arr {
    uint64_t pad0;
    Elem* data;
    uint32_t cap;
    uint32_t pad14;
    uint32_t size;

    // src: reasoned name
    void Clear();
};

void Arr::Clear() {
    Elem* p = data;
    if (p) {
        uint32_t n = size;
        for (uint32_t i = 0; i < n; ++i) {
            BSPathingLocation_dtor(&p[i].name);
        }
        BSScrapArrayAllocator_Deallocate(this);
        size = 0;
    }
    BSTArrayBase_dtor(&size);
}
}   // namespace ns_BSScrapArray_BSPathingGoal_dtor

// @f4 0x1411579d0  bscore/BSTArray.inl:155
namespace ns_BSTArray_Actor_BSTSmallArrayHeapAllocator_1024_dtor {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint8_t unknown010[0x3f8];
    uint32_t value;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* value);

void BSTArray_Actor_BSTSmallArrayHeapAllocator_1024_dtor(Object* object)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(object);
        object->value = 0;
    }
    BSTArrayBase_dtor(&object->value);
}
}   // namespace ns_BSTArray_Actor_BSTSmallArrayHeapAllocator_1024_dtor

// @f4 0x141157a10  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSPathingGoal_BSScrapArrayAllocator_dtor {
extern "C" void __fastcall BSScrapArrayAllocator_Deallocate(void* arr);
extern "C" void __fastcall BSTArrayBase_dtor(void* base);

extern "C" void __fastcall BSPathingLocation_dtor(void* p);

struct Elem {
    uint8_t pad0[0x10];
    void* name;
    uint8_t tail[0x38];
};

struct Arr {
    uint64_t pad0;
    Elem* data;
    uint32_t cap;
    uint32_t pad14;
    uint32_t size;

    // src: reasoned name
    void Clear();
};

void Arr::Clear() {
    Elem* p = data;
    if (p) {
        uint32_t n = size;
        for (uint32_t i = 0; i < n; ++i) {
            BSPathingLocation_dtor(&p[i].name);
        }
        BSScrapArrayAllocator_Deallocate(this);
        size = 0;
    }
    BSTArrayBase_dtor(&size);
}
}   // namespace ns_BSTArray_BSPathingGoal_BSScrapArrayAllocator_dtor

// @f4 0x141157a80
namespace ns_BSTSmallArray_Actor_128_dtor {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint8_t unknown010[0x3f8];
    uint32_t value;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* value);

void BSTSmallArray_Actor_128_dtor(Object* object)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(object);
        object->value = 0;
    }
    BSTArrayBase_dtor(&object->value);
}
}   // namespace ns_BSTSmallArray_Actor_128_dtor

// @f4 0x141157d10
namespace ns_CombatBehaviorFlyingAttack_dtor {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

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

// Three reference-counted pointers; CombatBehaviorFlyingAttack_dtor releases them last to first.
struct CombatBehaviorFlyingAttack
{
	NiPointer<NiRefObject> m_first;  // 00
	NiPointer<NiRefObject> m_second;  // 08
	NiPointer<NiRefObject> m_third;  // 10

	void CombatBehaviorFlyingAttack_dtor();
};

void CombatBehaviorFlyingAttack::CombatBehaviorFlyingAttack_dtor()
{
	m_third.Release();
	m_second.Release();
	m_first.Release();
}
}   // namespace ns_CombatBehaviorFlyingAttack_dtor

// @f4 0x141157d70
namespace ns_CombatBehaviorGroundAttack_dtor {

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

extern int CombatBehaviorTrackedFlightAction_uiActiveCount;

// Two reference-counted pointers; CombatBehaviorGroundAttack_dtor releases both, the second first, then counts one instance down.
struct CombatBehaviorGroundAttack
{
	NiPointer<NiRefObject> m_first;   // 00
	NiPointer<NiRefObject> m_second;  // 08

	void CombatBehaviorGroundAttack_dtor();
};

void CombatBehaviorGroundAttack::CombatBehaviorGroundAttack_dtor()
{
	m_second.Release();
	m_first.Release();
	--CombatBehaviorTrackedFlightAction_uiActiveCount;
}
}   // namespace ns_CombatBehaviorGroundAttack_dtor

// @f4 0x141157dc0
namespace ns_CombatBehaviorHover_dtor {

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

extern int CombatBehaviorTrackedFlightAction_CombatBehaviorHover_uiActiveCount;

// Two reference-counted pointers; CombatBehaviorHover_dtor releases both, the second first, then counts one instance down.
struct CombatBehaviorHover
{
	NiPointer<NiRefObject> m_first;   // 00
	NiPointer<NiRefObject> m_second;  // 08

	void CombatBehaviorHover_dtor();
};

void CombatBehaviorHover::CombatBehaviorHover_dtor()
{
	m_second.Release();
	m_first.Release();
	--CombatBehaviorTrackedFlightAction_CombatBehaviorHover_uiActiveCount;
}
}   // namespace ns_CombatBehaviorHover_dtor

// @f4 0x141157e10
namespace ns_CombatBehaviorLand_dtor {
extern unsigned CombatBehaviorTrackedFlightAction_CombatBehaviorLand_uiActiveCount;  // CombatBehaviorTrackedFlightAction<CombatBehaviorLand>::uiActiveCount  // src: PDB 1.10.155

// src: PDB 1.10.155
struct NiRefObject {
    virtual void dtr_NiRefObject();  // vtable slot 0
    virtual void DeleteThis();       // vtable slot 1
    volatile long m_uiRefCount;      // offset 8
};

// src: PDB 1.10.155
struct CombatBehaviorLand {
    NiRefObject* spPath;                    // offset 0: NiPointer<CombatPath>
    NiRefObject* spDisableActionController; // offset 8: NiPointer<CombatDisableActionController>
    float fDistance;                        // offset 0x10

    // CombatBehaviorLand::~CombatBehaviorLand  // src: PDB 1.10.155
    void CombatBehaviorLand_dtor();
};

void CombatBehaviorLand::CombatBehaviorLand_dtor()
{
    NiRefObject* object;
    long remaining;

    object = spDisableActionController;
    if (object != nullptr)
    {
        remaining = _InterlockedDecrement(&object->m_uiRefCount);
        if (remaining == 0)
            object->DeleteThis();
    }

    object = spPath;
    if (object != nullptr)
    {
        remaining = _InterlockedDecrement(&object->m_uiRefCount);
        if (remaining == 0)
            object->DeleteThis();
    }

    --CombatBehaviorTrackedFlightAction_CombatBehaviorLand_uiActiveCount;
}
}   // namespace ns_CombatBehaviorLand_dtor

// @f4 0x141157e60
namespace ns_CombatBehaviorLandNearby_dtor {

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

extern int CombatBehaviorTrackedFlightAction_CombatBehaviorLand_uiActiveCount;

// Two reference-counted pointers; CombatBehaviorLandNearby_dtor releases both, the second first, then counts one instance down.
struct CombatBehaviorLandNearby
{
	NiPointer<NiRefObject> m_first;   // 00
	NiPointer<NiRefObject> m_second;  // 08

	void CombatBehaviorLandNearby_dtor();
};

void CombatBehaviorLandNearby::CombatBehaviorLandNearby_dtor()
{
	m_second.Release();
	m_first.Release();
	--CombatBehaviorTrackedFlightAction_CombatBehaviorLand_uiActiveCount;
}
}   // namespace ns_CombatBehaviorLandNearby_dtor

// @f4 0x141157ef0
namespace ns_CombatBehaviorPerchAttack_dtor {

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

// Two reference-counted pointers; CombatBehaviorPerchAttack_dtor releases both, the second first.
struct CombatBehaviorPerchAttack
{
	NiPointer<NiRefObject> m_first;   // 00
	NiPointer<NiRefObject> m_second;  // 08

	void CombatBehaviorPerchAttack_dtor();
};

void CombatBehaviorPerchAttack::CombatBehaviorPerchAttack_dtor()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace ns_CombatBehaviorPerchAttack_dtor

// @f4 0x141157f50
namespace ns_DiveBombPathController_dtor {
extern "C" long _InterlockedDecrement(long* value);

struct CombatPathController
{
    virtual void unknown000();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct DiveBombPathController
{
    uint8_t unknown000[0x10];
    CombatPathController* spNextController;
};

void CombatObjectBase_dtor(DiveBombPathController* object);

void DiveBombPathController_dtor(DiveBombPathController* object)
{
    CombatPathController* refCounted = object->spNextController;
    if (refCounted != NULL && _InterlockedDecrement(&refCounted->m_uiRefCount) == 0)
        refCounted->DeleteThis();
    CombatObjectBase_dtor(object);
}
}   // namespace ns_DiveBombPathController_dtor

// @f4 0x141157f80
namespace ns_FindLandingAvoidActorsFunctor_dtor {
// The object's first sub-object is a string-like value: the top flag bit says
// the value is stored inline at offset 8, otherwise offset 8 holds a pointer
// to it.  A no-op base sub-object sits at 0x408.
struct FindLandingAvoidActorsFunctor
{
    uint32_t flags;              // 0x00
    unsigned char pad04[4];
    void* Array_ExtendedBuffer_Core_Buffer;                 // 0x08 (or inline storage)
    unsigned char pad10[0x3F8];
    uint32_t Array_iSize;              // 0x408
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(FindLandingAvoidActorsFunctor* self);
extern "C" void BSTArrayBase_dtor(uint32_t* state);

// Releases the stored value, marks the object unused and runs the final
// no-op base destructor.
extern "C" void FindLandingAvoidActorsFunctor_dtor(FindLandingAvoidActorsFunctor* self)
{
    void* stored = (self->flags & 0x80000000) ? (void*)&self->Array_ExtendedBuffer_Core_Buffer : self->Array_ExtendedBuffer_Core_Buffer;
    if (stored)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(self);
        self->Array_iSize = 0;
    }
    BSTArrayBase_dtor(&self->Array_iSize);
}
}   // namespace ns_FindLandingAvoidActorsFunctor_dtor

// @f4 0x141157fd0  gamebryo/corelibs/nimain/nismartpointer.h:155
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
RefCell42a* NiPointer_CombatTargetSelectorFixed_operator_assign(RefCell42a* self, RefCounted42a* next)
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

// @f4 0x141158110  game/ai/combat/CombatBehaviorFlight.cpp:669
namespace ns_FindPerchFunctor_operator_call {
extern uint8_t BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void*, void*);
unsigned char TESObjectREFR_IsPerch(void*);
int BSTArrayBase_AddUninitialized(void*, void*, int, int);

struct RefObj {
    virtual void vf0();
    virtual void vf1();
    uint8_t pad8[0x20];
    uint32_t refCount;
};

struct Functor {
    void* vtbl;
    void* owner;
};

struct FindPerchFunctor {
    uint8_t pad0[0x8];
    void* data;
    uint32_t capacity;
    uint32_t size;
    uint8_t alloc;
};

struct RefHolder {
    RefObj* ptr;
};

int FindPerchFunctor_operator_call(FindPerchFunctor* thisPtr, uint32_t index, RefHolder* ahRef)
{
    RefHolder spref;
    spref.ptr = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ahRef, &spref);
    RefObj* sprefPtr = spref.ptr;
    if (sprefPtr != 0)
    {
        if (TESObjectREFR_IsPerch(sprefPtr) != 0)
        {
            Functor functor;
            functor.vtbl = &BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[0];
            functor.owner = thisPtr;
            uint32_t newIndex = BSTArrayBase_AddUninitialized(&thisPtr->alloc, &functor, thisPtr->capacity, 8);
            if (newIndex != 0xffffffff)
            {
                uint32_t offsetIndex = newIndex;
                RefObj** dest = (RefObj**)thisPtr->data + offsetIndex;
                if (dest != 0)
                {
                    *dest = sprefPtr;
                    _InterlockedIncrement((long*)&sprefPtr->refCount);
                    sprefPtr = spref.ptr;
                    *dest = sprefPtr;
                }
            }
        }
        RefObj* ref = sprefPtr;
        RefObj* sub = (RefObj*)((uint8_t*)ref + 0x20);
        long oldCount = _InterlockedExchangeAdd((long*)((uint8_t*)sub + 8), -1);
        if (((oldCount - 1) & 0x3ff) == 0)
        {
            void** vt = *(void***)sub;
            ((void (__fastcall *)(RefObj*))vt[1])(sub);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_FindPerchFunctor_operator_call

// @f4 0x1411581c0
namespace ns_AutoRegisterCombatObject_DiveBombPathController_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class DiveBombPathController;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VDiveBombPathController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<DiveBombPathController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VDiveBombPathController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<DiveBombPathController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<DiveBombPathController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VDiveBombPathController@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<DiveBombPathController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<DiveBombPathController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VDiveBombPathController@@@@)
template <>
class AutoRegisterCombatObject<DiveBombPathController> : public AutoRegisterCreator<DiveBombPathController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<DiveBombPathController>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<DiveBombPathController>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<DiveBombPathController>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_DiveBombPathController_scalar_deleting_dtor

// @f4 0x141158210
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_DiveBombPathController {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class DiveBombPathController;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VDiveBombPathController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<DiveBombPathController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VDiveBombPathController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<DiveBombPathController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<DiveBombPathController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VDiveBombPathController@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<DiveBombPathController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<DiveBombPathController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<DiveBombPathController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<DiveBombPathController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<DiveBombPathController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_DiveBombPathController

// @f4 0x141158260
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_DiveBombPathController {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class DiveBombPathController;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VDiveBombPathController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<DiveBombPathController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VDiveBombPathController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<DiveBombPathController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<DiveBombPathController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<DiveBombPathController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<DiveBombPathController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<DiveBombPathController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_DiveBombPathController

// @f4 0x1411582b0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_DiveBombPathController {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class DiveBombPathController;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VDiveBombPathController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<DiveBombPathController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<DiveBombPathController, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<DiveBombPathController, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<DiveBombPathController, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_DiveBombPathController

// @f4 0x141158300
namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_FLY_STATE {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class ActorState;

enum FLY_STATE : int;

struct OpEquals;

template <class T0, class T1, class T2> class CombatBehaviorBinaryExpression;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T> class CombatBehaviorTreeConditionalNode;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>* object);  // CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>'s vtable, .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorBinaryExpression@V?$CombatBehaviorMemberFunc@VActor@@P8ActorState@@EBA?AW4FLY_STATE@@XZ@@W4FLY_STATE@@UOpEquals@@@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_FLY_STATE

// @f4 0x141158360
namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorUnaryExpression_CombatBehaviorFunc2 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorUnaryExpression(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorUnaryExpression_CombatBehaviorFunc2

// @f4 0x1411583c0
namespace ns_CombatBehaviorTreeNodeCondition_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class ActorState;

enum FLY_STATE : int;

struct OpEquals;

template <class T0, class T1, class T2> class CombatBehaviorBinaryExpression;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T> class CombatBehaviorTreeNodeCondition;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeCondition<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>* object);  // CombatBehaviorTreeNodeCondition<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeCondition<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>'s vtable, .?AV?$CombatBehaviorTreeNodeCondition@V?$CombatBehaviorExpression@V?$CombatBehaviorBinaryExpression@V?$CombatBehaviorMemberFunc@VActor@@P8ActorState@@EBA?AW4FLY_STATE@@XZ@@W4FLY_STATE@@UOpEquals@@@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeCondition<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeCondition_scalar_deleting_dtor

// @f4 0x141158420
namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorLand {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorLand;

template <class T0, class T1> class CombatBehaviorTreeNodeObject1;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject1<CombatBehaviorLand, float>* object);  // CombatBehaviorTreeNodeObject1<CombatBehaviorLand, float>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject1<CombatBehaviorLand, float>'s vtable, .?AV?$CombatBehaviorTreeNodeObject1@VCombatBehaviorLand@@M@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject1<CombatBehaviorLand, float>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorLand

// @f4 0x141158480
namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorLandNearby {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorLandNearby;

template <class T0, class T1> class CombatBehaviorTreeNodeObject1;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject1<CombatBehaviorLandNearby, float>* object);  // CombatBehaviorTreeNodeObject1<CombatBehaviorLandNearby, float>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject1<CombatBehaviorLandNearby, float>'s vtable, .?AV?$CombatBehaviorTreeNodeObject1@VCombatBehaviorLandNearby@@M@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject1<CombatBehaviorLandNearby, float>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorLandNearby

// @f4 0x1411584e0
namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_FLAGS {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorRepeat(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_FLAGS

// @f4 0x141158540
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_WeightedRandomChildSelector {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class WeightedRandomChildSelector;

template <class T> class CombatBehaviorFallbackSelector;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@V?$CombatBehaviorFallbackSelector@VWeightedRandomChildSelector@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_WeightedRandomChildSelector

// @f4 0x1411585a0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorDiveBomb_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorDiveBomb;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorDiveBomb>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorDiveBomb>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorDiveBomb>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorDiveBomb@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorDiveBomb>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorDiveBomb_scalar_deleting_dtor

// @f4 0x141158600
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorFlyingAttack {
struct BehaviorNode;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void CombatBehaviorTreeNode_dtor(BehaviorNode* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

BehaviorNode* CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorFlyingAttack(BehaviorNode* object, uint32_t flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorFlyingAttack

// @f4 0x141158660
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorGroundAttack {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorGroundAttack;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorGroundAttack>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorGroundAttack>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorGroundAttack>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorGroundAttack@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorGroundAttack>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorGroundAttack

// @f4 0x1411586c0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorHover_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorHover;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorHover>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorHover>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorHover>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorHover@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorHover>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorHover_scalar_deleting_dtor

// @f4 0x141158720
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorLand_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorLand;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorLand>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorLand>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorLand>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorLand@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorLand>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorLand_scalar_deleting_dtor

// @f4 0x141158780
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorOrbit_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorOrbit;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorOrbit>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorOrbit>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorOrbit>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorOrbit@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorOrbit>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorOrbit_scalar_deleting_dtor

// @f4 0x1411587e0
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorOrbitDistant {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorOrbitDistant;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorOrbitDistant>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorOrbitDistant>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorOrbitDistant>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorOrbitDistant@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorOrbitDistant>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorOrbitDistant

// @f4 0x141158840
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorPerchAttack {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorPerchAttack;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorPerchAttack>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorPerchAttack>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorPerchAttack>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorPerchAttack@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorPerchAttack>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorPerchAttack

// @f4 0x1411588a0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorTakeoff_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorTakeoff;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorTakeoff>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorTakeoff>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorTakeoff>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorTakeoff@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorTakeoff>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorTakeoff_scalar_deleting_dtor

// @f4 0x141158900
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_WeightedRandomChildSelector {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class WeightedRandomChildSelector;

template <class T> class CombatBehaviorFallbackSelector;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@V?$CombatBehaviorFallbackSelector@VWeightedRandomChildSelector@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_WeightedRandomChildSelector

// @f4 0x141158960
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorDiveBomb {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorDiveBomb;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorDiveBomb>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorDiveBomb>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorDiveBomb>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorDiveBomb@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorDiveBomb>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorDiveBomb

// @f4 0x1411589c0
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorFlyingAttack {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorFlyingAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlyingAttack>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlyingAttack>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlyingAttack>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorFlyingAttack@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlyingAttack>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorFlyingAttack

// @f4 0x141158a20
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorGroundAttack {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorGroundAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorGroundAttack@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorGroundAttack

// @f4 0x141158a80
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorHover {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorHover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorHover>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorHover>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorHover>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorHover@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorHover>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorHover

// @f4 0x141158ae0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLand_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorLand;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorLand>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorLand>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorLand>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorLand@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorLand>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLand_scalar_deleting_dtor

// @f4 0x141158b40
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorLandNearby {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorLandNearby;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorLandNearby>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorLandNearby>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorLandNearby>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorLandNearby@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorLandNearby>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorLandNearby

// @f4 0x141158ba0
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorOrbit {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorOrbit;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbit>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbit>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbit>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorOrbit@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbit>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorOrbit

// @f4 0x141158c00
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorOrbitDistant {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorOrbitDistant;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbitDistant>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbitDistant>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbitDistant>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorOrbitDistant@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbitDistant>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorOrbitDistant

// @f4 0x141158c60
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorPerchAttack {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorPerchAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPerchAttack>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorPerchAttack>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorPerchAttack>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorPerchAttack@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPerchAttack>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorPerchAttack

// @f4 0x141158cc0
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorTakeoff {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorTakeoff;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorTakeoff>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorTakeoff>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorTakeoff>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorTakeoff@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorTakeoff>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorTakeoff

// @f4 0x141158d20
namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_FLY_STATE_OpEquals {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class ActorState;

enum FLY_STATE : int;

struct OpEquals;

template <class T0, class T1, class T2> class CombatBehaviorBinaryExpression;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeValueNodeT;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>* object);  // CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>'s vtable, .?AV?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorBinaryExpression@V?$CombatBehaviorMemberFunc@VActor@@P8ActorState@@EBA?AW4FLY_STATE@@XZ@@W4FLY_STATE@@UOpEquals@@@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const>, FLY_STATE, OpEquals>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_FLY_STATE_OpEquals

// @f4 0x141158d80
namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_Actor_bool {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeValueNodeT;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>>>* object);  // CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VActor@@P81@EBA_NXZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_Actor_bool

// @f4 0x141158de0
namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_Actor_ActorState {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class ActorState;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeValueNodeT;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>>>* object);  // CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VActor@@P8ActorState@@EBA_NXZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_Actor_ActorState

// @f4 0x141158e40
namespace ns_CombatBehaviorDiveBomb_scalar_deleting_dtor {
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

void* CombatBehaviorDiveBomb_scalar_deleting_dtor(void** self, uint32_t flags) {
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
}   // namespace ns_CombatBehaviorDiveBomb_scalar_deleting_dtor

// @f4 0x141158eb0
namespace ns_CombatBehaviorFlyingAttack_scalar_deleting_dtor {
struct CombatBehaviorFlyingAttack;
struct CombatDisableActionController;
struct CombatTargetSelectorFixed;
struct CombatPath;

struct CombatBehaviorFlyingAttack
{
    CombatPath* spPath_m_pObject; // +0x0
    CombatTargetSelectorFixed* spTargetSelector_m_pObject; // +0x8
    CombatDisableActionController* spDisableActionController_m_pObject; // +0x10
};

struct CombatDisableActionController
{
    virtual void vf0();
    virtual void DeleteThis(int);
    int m_uiRefCount; // +0x8
};

struct CombatTargetSelectorFixed
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};

struct CombatPath
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorFlyingAttack_scalar_deleting_dtor(CombatBehaviorFlyingAttack* apArg1, int apArg2)
{
    if (apArg1->spDisableActionController_m_pObject != 0)
    {
        CombatDisableActionController* value = apArg1->spDisableActionController_m_pObject;
        long count0 = _InterlockedDecrement((long*)&apArg1->spDisableActionController_m_pObject->m_uiRefCount);
        if (count0 == 0)
        {
            value->DeleteThis(apArg2);
        }
    }
    if (apArg1->spTargetSelector_m_pObject != 0)
    {
        CombatTargetSelectorFixed* value2 = apArg1->spTargetSelector_m_pObject;
        if (_InterlockedDecrement((long*)&apArg1->spTargetSelector_m_pObject->m_uiRefCount) == 0)
        {
            value2->DeleteThis();
        }
    }
    if (apArg1->spPath_m_pObject != 0)
    {
        CombatPath* value3 = apArg1->spPath_m_pObject;
        if (_InterlockedDecrement((long*)&apArg1->spPath_m_pObject->m_uiRefCount) == 0)
        {
            value3->DeleteThis();
        }
    }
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
}   // namespace ns_CombatBehaviorFlyingAttack_scalar_deleting_dtor

// @f4 0x141158f50
namespace ns_CombatBehaviorGroundAttack_scalar_deleting_dtor {
struct CombatBehaviorGroundAttack;
struct CombatDisableActionController;
struct CombatPath;

struct CombatBehaviorGroundAttack
{
    CombatPath* spPath_m_pObject; // +0x0
    CombatDisableActionController* spDisableActionController_m_pObject; // +0x8
};

struct CombatDisableActionController
{
    virtual void vf0();
    virtual void DeleteThis(int);
    int m_uiRefCount; // +0x8
};

struct CombatPath
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern int CombatBehaviorTrackedFlightAction_uiActiveCount;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorGroundAttack_scalar_deleting_dtor(CombatBehaviorGroundAttack* apArg1, int apArg2)
{
    if (apArg1->spDisableActionController_m_pObject != 0)
    {
        CombatDisableActionController* value = apArg1->spDisableActionController_m_pObject;
        long count0 = _InterlockedDecrement((long*)&apArg1->spDisableActionController_m_pObject->m_uiRefCount);
        if (count0 == 0)
        {
            value->DeleteThis(apArg2);
        }
    }
    if (apArg1->spPath_m_pObject != 0)
    {
        CombatPath* value2 = apArg1->spPath_m_pObject;
        if (_InterlockedDecrement((long*)&apArg1->spPath_m_pObject->m_uiRefCount) == 0)
        {
            value2->DeleteThis();
        }
    }
    --CombatBehaviorTrackedFlightAction_uiActiveCount;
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
}   // namespace ns_CombatBehaviorGroundAttack_scalar_deleting_dtor

// @f4 0x141158fe0
namespace ns_CombatBehaviorHover_scalar_deleting_dtor {
struct CombatBehaviorHover;
struct CombatTrackTargetAimController;
struct CombatPath;

struct CombatBehaviorHover
{
    CombatPath* spPath_m_pObject; // +0x0
    CombatTrackTargetAimController* spAimController_m_pObject; // +0x8
};

struct CombatTrackTargetAimController
{
    virtual void vf0();
    virtual void DeleteThis(int);
    int m_uiRefCount; // +0x8
};

struct CombatPath
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern int CombatBehaviorTrackedFlightAction_CombatBehaviorHover_uiActiveCount;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorHover_scalar_deleting_dtor(CombatBehaviorHover* apArg1, int apArg2)
{
    if (apArg1->spAimController_m_pObject != 0)
    {
        CombatTrackTargetAimController* value = apArg1->spAimController_m_pObject;
        long count0 = _InterlockedDecrement((long*)&apArg1->spAimController_m_pObject->m_uiRefCount);
        if (count0 == 0)
        {
            value->DeleteThis(apArg2);
        }
    }
    if (apArg1->spPath_m_pObject != 0)
    {
        CombatPath* value2 = apArg1->spPath_m_pObject;
        if (_InterlockedDecrement((long*)&apArg1->spPath_m_pObject->m_uiRefCount) == 0)
        {
            value2->DeleteThis();
        }
    }
    --CombatBehaviorTrackedFlightAction_CombatBehaviorHover_uiActiveCount;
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
}   // namespace ns_CombatBehaviorHover_scalar_deleting_dtor

// @f4 0x141159070
namespace ns_CombatBehaviorLand_scalar_deleting_dtor {
struct CombatBehaviorLand;
struct CombatDisableActionController;
struct CombatPath;

struct CombatBehaviorLand
{
    CombatPath* spPath_m_pObject; // +0x0
    CombatDisableActionController* spDisableActionController_m_pObject; // +0x8
};

struct CombatDisableActionController
{
    virtual void vf0();
    virtual void DeleteThis(int);
    int m_uiRefCount; // +0x8
};

struct CombatPath
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern int CombatBehaviorTrackedFlightAction_CombatBehaviorLand_uiActiveCount;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorLand_scalar_deleting_dtor(CombatBehaviorLand* apArg1, int apArg2)
{
    if (apArg1->spDisableActionController_m_pObject != 0)
    {
        CombatDisableActionController* value = apArg1->spDisableActionController_m_pObject;
        long count0 = _InterlockedDecrement((long*)&apArg1->spDisableActionController_m_pObject->m_uiRefCount);
        if (count0 == 0)
        {
            value->DeleteThis(apArg2);
        }
    }
    if (apArg1->spPath_m_pObject != 0)
    {
        CombatPath* value2 = apArg1->spPath_m_pObject;
        if (_InterlockedDecrement((long*)&apArg1->spPath_m_pObject->m_uiRefCount) == 0)
        {
            value2->DeleteThis();
        }
    }
    --CombatBehaviorTrackedFlightAction_CombatBehaviorLand_uiActiveCount;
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
}   // namespace ns_CombatBehaviorLand_scalar_deleting_dtor

// @f4 0x141159100
namespace ns_CombatBehaviorLandNearby_scalar_deleting_dtor {
struct CombatBehaviorLandNearby;
struct CombatDisableActionController;
struct CombatPath;

struct CombatBehaviorLandNearby
{
    CombatPath* spPath_m_pObject; // +0x0
    CombatDisableActionController* spDisableActionController_m_pObject; // +0x8
};

struct CombatDisableActionController
{
    virtual void vf0();
    virtual void DeleteThis(int);
    int m_uiRefCount; // +0x8
};

struct CombatPath
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern int CombatBehaviorTrackedFlightAction_CombatBehaviorLand_uiActiveCount;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorLandNearby_scalar_deleting_dtor(CombatBehaviorLandNearby* apArg1, int apArg2)
{
    if (apArg1->spDisableActionController_m_pObject != 0)
    {
        CombatDisableActionController* value = apArg1->spDisableActionController_m_pObject;
        long count0 = _InterlockedDecrement((long*)&apArg1->spDisableActionController_m_pObject->m_uiRefCount);
        if (count0 == 0)
        {
            value->DeleteThis(apArg2);
        }
    }
    if (apArg1->spPath_m_pObject != 0)
    {
        CombatPath* value2 = apArg1->spPath_m_pObject;
        if (_InterlockedDecrement((long*)&apArg1->spPath_m_pObject->m_uiRefCount) == 0)
        {
            value2->DeleteThis();
        }
    }
    --CombatBehaviorTrackedFlightAction_CombatBehaviorLand_uiActiveCount;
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
}   // namespace ns_CombatBehaviorLandNearby_scalar_deleting_dtor

// @f4 0x141159190
namespace ns_CombatBehaviorOrbit_scalar_deleting_dtor {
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

void* CombatBehaviorOrbit_scalar_deleting_dtor(void** self, uint32_t flags) {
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
}   // namespace ns_CombatBehaviorOrbit_scalar_deleting_dtor

// @f4 0x141159200
namespace ns_CombatBehaviorOrbitDistant_scalar_deleting_dtor {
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

void* CombatBehaviorOrbitDistant_scalar_deleting_dtor(void** self, uint32_t flags) {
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
}   // namespace ns_CombatBehaviorOrbitDistant_scalar_deleting_dtor

// @f4 0x141159270
namespace ns_CombatBehaviorPerchAttack_scalar_deleting_dtor {
struct CombatBehaviorPerchAttack;
struct CombatDisableActionController;
struct CombatPath;

struct CombatBehaviorPerchAttack
{
    CombatPath* spPath_m_pObject; // +0x0
    CombatDisableActionController* spDisableActionController_m_pObject; // +0x8
};

struct CombatDisableActionController
{
    virtual void vf0();
    virtual void DeleteThis(int);
    int m_uiRefCount; // +0x8
};

struct CombatPath
{
    virtual void vf0();
    virtual void vf1();
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorPerchAttack_scalar_deleting_dtor(CombatBehaviorPerchAttack* apArg1, int apArg2)
{
    if (apArg1->spDisableActionController_m_pObject != 0)
    {
        CombatDisableActionController* value = apArg1->spDisableActionController_m_pObject;
        long count0 = _InterlockedDecrement((long*)&apArg1->spDisableActionController_m_pObject->m_uiRefCount);
        if (count0 == 0)
        {
            value->DeleteThis(apArg2);
        }
    }
    if (apArg1->spPath_m_pObject != 0)
    {
        CombatPath* value2 = apArg1->spPath_m_pObject;
        if (_InterlockedDecrement((long*)&apArg1->spPath_m_pObject->m_uiRefCount) == 0)
        {
            value2->vf1();
        }
    }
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
}   // namespace ns_CombatBehaviorPerchAttack_scalar_deleting_dtor

// @f4 0x141159300
namespace ns_DiveBombPathController_scalar_deleting_dtor {
// A reference-counted engine object: virtual table at +0x00, count at +0x08.
// src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refCount;  // +0x08
};

// A pointer that holds one reference to its object.  src: RTTI (NiPointer)
struct NiPointer {
    NiRefObject* object;  // +0x00
};

// The combat path controller this destructor belongs to.  src: RTTI (DiveBombPathController)
struct DiveBombPathController : NiRefObject {
    NiPointer member;  // +0x10
};

extern "C" unsigned char MemoryManager_Instance_cbuffer[];
extern "C" int32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* heap, int32_t* state);
extern "C" void MemoryManager_Deallocate(void* heap, void* block, int32_t mode);
extern "C" void CombatObjectBase_dtor(NiRefObject* object);

// Releases the controller's member, runs the base destructor and, when asked,
// returns the block to the engine heap.  src: RTTI (DiveBombPathController vtable)
void* ScalarDeletingDestructor(DiveBombPathController* self, unsigned int flags)
{
    NiRefObject* object = self->member.object;
    if (object != NULL && _InterlockedDecrement(&object->refCount) == 0)
        object->DeleteThis();
    CombatObjectBase_dtor(self);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_DiveBombPathController_scalar_deleting_dtor

// @f4 0x141159370  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_WeightedRandomChildSelector {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class WeightedRandomChildSelector;

template <class T> class CombatBehaviorFallbackSelector;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_WeightedRandomChildSelector

// @f4 0x1411593a0  game/ai/combat/CombatBehaviorTreeNode.inl:48
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorDiveBomb;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorDiveBomb>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorDiveBomb>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}

// @f4 0x1411593d0  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlyingAttack_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorFlyingAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlyingAttack>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlyingAttack>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlyingAttack_Abort

// @f4 0x141159400  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGroundAttack_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorGroundAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGroundAttack_Abort

// @f4 0x141159430  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorHover_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorHover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorHover>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorHover>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorHover_Abort

// @f4 0x141159460  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLand_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorLand;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorLand>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorLand>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLand_Abort

// @f4 0x141159490  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLandNearby_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorLandNearby;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorLandNearby>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorLandNearby>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLandNearby_Abort

// @f4 0x1411594c0  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbit_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorOrbit;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbit>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbit>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbit_Abort

// @f4 0x1411594f0  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbitDistant_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorOrbitDistant;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbitDistant>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbitDistant>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbitDistant_Abort

// @f4 0x141159520  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPerchAttack_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorPerchAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorPerchAttack>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPerchAttack>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPerchAttack_Abort

// @f4 0x141159550  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorTakeoff_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorTakeoff;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorTakeoff>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorTakeoff>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorTakeoff_Abort

// @f4 0x141159580  gamebryo/corelibs/nimain/nismartpointer.h:72
namespace ns_NiPointer_CombatTargetSelectorFixed_Acquire {
extern "C" long _InterlockedIncrement(long* addend);

struct CombatTargetSelectorFixed
{
    uint8_t unknown000[8];
    long m_uiRefCount;
};

CombatTargetSelectorFixed* NiPointer_CombatTargetSelectorFixed_Acquire(void* context, CombatTargetSelectorFixed* apObject)
{
    if (apObject != NULL)
        _InterlockedIncrement(&apObject->m_uiRefCount);
    return apObject;
}
}   // namespace ns_NiPointer_CombatTargetSelectorFixed_Acquire

// @f4 0x141159660  bscore/BSTArray.inl:731
namespace ns_BSTArray_Actor_BSTSmallArrayHeapAllocator_1024_AddUninitialized {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x400>, public BSTArrayBase {
public:
    uint32_t BSTArray_Actor_BSTSmallArrayHeapAllocator_1024_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_Actor_BSTSmallArrayHeapAllocator_1024_AddUninitialized()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x400> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace ns_BSTArray_Actor_BSTSmallArrayHeapAllocator_1024_AddUninitialized

// @f4 0x1411596a0  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSPathingGoal_BSScrapArrayAllocator_AddUninitialized {
struct BSPathingGoal;  // BSPathingGoal
class ScrapHeap;

// BSTArray<BSPathingGoal, BSScrapArrayAllocator>
struct BSPathingGoalArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPathingGoalArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 80  /* sizeof(BSPathingGoal) */);
}
}   // namespace ns_BSTArray_BSPathingGoal_BSScrapArrayAllocator_AddUninitialized

// @f4 0x1411596e0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Actor_BSTSmallArrayHeapAllocator_1024_Clear {
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* self);

struct BSTArray_TESFaction_BSTSmallArrayHeapAllocator_1024_Clear_Struct {
    uint32_t flags;
    uint32_t unk04;
    void* data;
    uint8_t unk10[0x3F8];
    uint32_t unk408;
};

extern "C" void BSTArray_Actor_BSTSmallArrayHeapAllocator_1024_Clear(BSTArray_TESFaction_BSTSmallArrayHeapAllocator_1024_Clear_Struct* self, uint8_t abFreeMemory)
{
    void* ptr;
    if ((self->flags & 0x80000000U) != 0) {
        ptr = (reinterpret_cast<uint8_t*>(self) + 8);
    } else {
        ptr = self->data;
    }
    if (ptr != nullptr) {
        if (abFreeMemory != 0) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(self);
        }
        self->unk408 = 0;
    }
}
}   // namespace ns_BSTArray_Actor_BSTSmallArrayHeapAllocator_1024_Clear

// @f4 0x141159720  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSPathingGoal_BSScrapArrayAllocator_Clear {
void BSPathingLocation_dtor(uint64_t);
void BSScrapArrayAllocator_Deallocate(uint64_t);

void BSTArray_BSPathingGoal_BSScrapArrayAllocator_Clear(int64_t self,char abFreeMemory)

{
  int64_t value1;
  uint64_t value2;

  if (*(int64_t *)(self + 8) != 0) {
    if (*(uint32_t *)(self + 0x18) != 0) {
      value1 = *(int64_t *)(self + 8) + 0x10;
      value2 = (uint64_t)*(uint32_t *)(self + 0x18);
      do {
        BSPathingLocation_dtor((uint64_t)(value1));
        value1 = value1 + 0x50;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (abFreeMemory != '\0') {
      BSScrapArrayAllocator_Deallocate((uint64_t)(self));
    }
    *(uint32_t *)(self + 0x18) = 0;
  }
  return;
}
}   // namespace ns_BSTArray_BSPathingGoal_BSScrapArrayAllocator_Clear

// @f4 0x141159790  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_DiveBombPathController_CombatObjectBase_Create {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);


// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// How many NiRefObjects exist.  src: reasoned (.data)
extern long volatile NiRefObject_ms_uiObjects;

// An object with a reference count.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    uint32_t refCount;
};

// The base of the combat AI objects.  src: modding community (Buffout 4 PDB, name)
class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

// A counted pointer to a NiRefObject.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <class T>
struct NiPointer {
    NiPointer() : object(0) {}

    T* object;
};

// A number that starts at zero.  src: reasoned
struct Counter {
    Counter() : value(0) {}

    uint32_t value;
};

// A time that starts at the lowest float.  src: reasoned
struct Timestamp {
    Timestamp() : value(-3.402823466e+38f) {}

    float value;
};

// The base of this kind of combat object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class CombatPathController : public CombatObjectBase {
public:
    CombatPathController() {}
    virtual ~CombatPathController();

    NiPointer<void> path;
};

// Steers a flying actor into a dive.  src: RTTI (vtable name); layout src: reasoned
class DiveBombPathController : public CombatPathController {
public:
    DiveBombPathController()
    {
    }
    ~DiveBombPathController();

    Counter state;
};

// Allocates and constructs a new DiveBombPathController.  src: modding community (Buffout 4 PDB)
template <>
CombatObjectBase* BSTDerivedCreator<DiveBombPathController, CombatObjectBase>::Create()
{
    void* memory = GetMemoryManager().MemoryManager_Allocate(0x20, 0, false);  // sizeof(DiveBombPathController)
    return memory ? new (memory) DiveBombPathController : 0;
}
}   // namespace ns_BSTDerivedCreator_DiveBombPathController_CombatObjectBase_Create

// @f4 0x141159800  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_DiveBombPathController_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141159820  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_Actor_BSTSmallArrayHeapAllocator_1024_DestructItems()
{
}

// @f4 0x141159830  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BSPathingGoal_BSScrapArrayAllocator_DestructItems {
class ScrapHeap;

struct BSPathingLocation;
extern void BSPathingLocation_dtor(BSPathingLocation* location);

struct BSPathingLocation {
    float position[3];
    unsigned char locationData[36];
    ~BSPathingLocation() { BSPathingLocation_dtor(this); }
};

class BSPathingGoal {
    unsigned char goalData[16];
    BSPathingLocation location;
    unsigned char remainingData[16];
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <>
// src: PC_PDB_2019 0x141159830
void BSTArray<BSPathingGoal, BSScrapArrayAllocator>::DestructItems(
    unsigned int aiStartIndex, unsigned int aiCount)
{
    BSPathingGoal* first = static_cast<BSPathingGoal*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        first[i].~BSPathingGoal();
}
}   // namespace ns_BSTArray_BSPathingGoal_BSScrapArrayAllocator_DestructItems

// @f4 0x141159880  game/ai/combat/CombatBehaviorFlowControl.inl:79
namespace ns_CombatBehaviorFallbackSelector_WeightedRandomChildSelector_Enter {

// src: PDB 1.10.155
class CombatBehaviorTreeNode;
struct CombatBehaviorThread
{
    CombatBehaviorStack Stack;          // 0x000
    char pad010[0x110];                 // 0x010 - stack frame array
    unsigned int uiStackPosition;       // 0x120
    char pad124[0x14];                  // 0x124
    CombatBehaviorTreeNode* pCurrentNode;                 // 0x138
};

// src: PDB 1.10.155
struct WeightedRandomChildSelector
{
    char pad0[4];
};

// src: PDB 1.10.155
struct CombatBehaviorFallbackSelector
{
    char pad0[4];                          // 0x00
    WeightedRandomChildSelector selector;  // 0x04
    unsigned int uiCurrentChild;           // 0x08
};

// The current combat behavior thread.  // src: PDB 1.10.155
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// WeightedRandomChildSelector::SelectChild (src: PDB 1.10.155)
extern "C" int __fastcall WeightedRandomChildSelector_SelectChild(void* selector, void* currentNode, unsigned int index);

// CombatBehaviorThread::SetFailed (src: PDB 1.10.155)
extern "C" void __fastcall CombatBehaviorThread_SetFailed(CombatBehaviorThread* thread, bool failed);

// CombatBehaviorThread::Ascend (src: PDB 1.10.155)
extern "C" void __fastcall CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// CombatBehaviorThread::Descend (src: PDB 1.10.155)
extern "C" void __fastcall CombatBehaviorThread_Descend_uint(CombatBehaviorThread* thread, int childIndex);

// CombatBehaviorFallbackSelector<WeightedRandomChildSelector>::Enter  // src: PDB 1.10.155
void __fastcall CombatBehaviorFallbackSelector_WeightedRandomChildSelector_Enter(CombatBehaviorFallbackSelector* thisptr)
{
    CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;
    void* currentNode = thread->pCurrentNode;
    unsigned int child = WeightedRandomChildSelector_SelectChild(&thisptr->selector, currentNode, thisptr->uiCurrentChild);
    thisptr->uiCurrentChild = child;

    if (child != -1)
    {
        CombatBehaviorThread_Descend_uint(CombatBehaviorController_pCurrentThread, child);
    }
    else
    {
        CombatBehaviorThread_SetFailed(CombatBehaviorController_pCurrentThread, true);
        CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
    }
}
}   // namespace ns_CombatBehaviorFallbackSelector_WeightedRandomChildSelector_Enter

// @f4 0x141159900  game/ai/combat/CombatBehaviorTreeNode.inl:214
namespace ns_CombatBehaviorTreeConditionalNode_Enter_FLY_STATE {
extern "C" void* CombatBehaviorController_GetCurrentAttacker(void* self);
extern "C" void CombatBehaviorThread_Descend_uint(void* self, int flag);
extern "C" void CombatBehaviorThread_Ascend(void* self);

struct Cls_141159900 {
    uint8_t unk00[0x28];
    int (__fastcall* unk28)(void*);
    uint8_t unk30[8];
    uint8_t unk38;
};

struct CombatBehaviorThread {
    uint8_t unk00[0x148];
    int eStatus;
};

extern "C" void CombatBehaviorTreeConditionalNode_Enter_FLY_STATE(Cls_141159900* self, CombatBehaviorThread* apThread)
{
    void* rax = CombatBehaviorController_GetCurrentAttacker(self);
    void* rcx;
    if (rax != nullptr) {
        rcx = reinterpret_cast<uint8_t*>(rax) + 0x128;
    } else {
        rcx = nullptr;
    }
    int result = self->unk28(rcx);
    if (result == *reinterpret_cast<int*>(self->unk30)) {
        CombatBehaviorThread_Descend_uint(apThread, 0);
        return;
    }
    if (self->unk38 != 0) {
        apThread->eStatus = ::CombatBehaviorThread::FAILED;
    }
    CombatBehaviorThread_Ascend(apThread);
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Enter_FLY_STATE

// @f4 0x141159970  game/ai/combat/CombatBehaviorTreeNode.inl:214
namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorUnaryExpression_CombatBehaviorFunc2 {
extern "C" void* CombatBehaviorTree_CombatBehaviorTarget_operator_cast_Actor(void* self);
extern "C" void* CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(void* self);
extern "C" void CombatBehaviorThread_Descend_uint(void* self, int flag);
extern "C" void CombatBehaviorThread_Ascend(void* self);

struct Cls_141159970 {
    uint8_t unk00[0x28];
    bool (*unk28)(void*, void*);
    uint8_t unk30[8];
    uint8_t unk38;
};

extern "C" void CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorUnaryExpression_CombatBehaviorFunc2(Cls_141159970* self, void* apThread)
{
    void* rbx = CombatBehaviorTree_CombatBehaviorTarget_operator_cast_Actor(&self->unk30[1]);
    void* rax = CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(&self->unk30[0]);
    if (!self->unk28(rax, rbx)) {
        CombatBehaviorThread_Descend_uint(apThread, 0);
        return;
    }
    if (self->unk38 != 0) {
        *reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(apThread) + 0x148) = 1;
    }
    CombatBehaviorThread_Ascend(apThread);
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorUnaryExpression_CombatBehaviorFunc2

// @f4 0x1411599f0  game/ai/combat/CombatBehaviorTreeNode.inl:155
namespace ns_CombatBehaviorTreeNodeCondition_Enter {
struct CombatTarget {
    void CombatBehaviorThread_Ascend();

    uint8_t unk00[0x148];
    uint32_t dirty;
};

struct CombatGroup {
    uint8_t unk00[0x128];
    uint8_t members[8];
};

struct CombatWatcher {
    CombatGroup* CombatBehaviorController_GetCurrentAttacker();
    void CombatBehaviorTreeNodeCondition_Enter(CombatTarget* target);

    uint8_t unk00[0x28];
    int32_t (*getState)(void* members);
    int32_t lastState;
};

// Marks the target dirty when the group state changed, then updates it.
void CombatWatcher::CombatBehaviorTreeNodeCondition_Enter(CombatTarget* apThread) {
    CombatGroup* group = CombatBehaviorController_GetCurrentAttacker();
    if (getState(group ? group->members : 0) != lastState) {
        apThread->dirty = 1;
    }
    apThread->CombatBehaviorThread_Ascend();
}
}   // namespace ns_CombatBehaviorTreeNodeCondition_Enter

// @f4 0x141159a40  game/ai/combat/CombatBehaviorTreeNode.inl:107
namespace ns_CombatBehaviorTreeNodeObject1_CombatBehaviorLand_float_Enter {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorLand_Enter(void* self);
extern "C" uint32_t CombatBehaviorTrackedFlightAction_CombatBehaviorLand_uiActiveCount;

struct CombatBehaviorThread {
    uint64_t Stack_pBuffer;
    uint32_t Stack_uiBufferSize;
    uint32_t Stack_uiSize;
    uint8_t unk10[0x110];
    uint32_t uiStackPosition;
};

struct Target_141159a40 {
    uint8_t unk00[0x28];
    float unk28;
};

struct Entry_141159a40 {
    uint64_t unk00;
    uint64_t unk08;
    float unk10;
};

extern "C" void CombatBehaviorTreeNodeObject1_CombatBehaviorLand_float_Enter(Target_141159a40* self, CombatBehaviorThread* apThread)
{
    uint32_t newOffset = apThread->Stack_uiSize + 0x18;
    CombatBehaviorStack_CheckBuffer(apThread, newOffset);
    uint32_t oldOffset = apThread->Stack_uiSize;
    apThread->Stack_uiSize = newOffset;
    Entry_141159a40* entry = (Entry_141159a40*)(apThread->Stack_pBuffer + oldOffset);
    if (entry != nullptr) {
        float value = self->unk28;
        ++CombatBehaviorTrackedFlightAction_CombatBehaviorLand_uiActiveCount;
        entry->unk00 = 0;
        entry->unk08 = 0;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        entry->unk10 = value;
    }
    void* tail = (uint8_t*)apThread->Stack_pBuffer + apThread->uiStackPosition;
    CombatBehaviorLand_Enter(tail);
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_CombatBehaviorLand_float_Enter

// @f4 0x141159ab0  game/ai/combat/CombatBehaviorTreeNode.inl:107
namespace ns_CombatBehaviorTreeNodeObject1_CombatBehaviorLandNearby_float_Enter {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorLandNearby_Enter(void* self);
extern "C" uint32_t CombatBehaviorTrackedFlightAction_CombatBehaviorLand_uiActiveCount;

struct CombatBehaviorThread {
    uint64_t Stack_pBuffer;
    uint32_t Stack_uiBufferSize;
    uint32_t Stack_uiSize;
    uint8_t unk10[0x110];
    uint32_t uiStackPosition;
};

struct Target_141159a40 {
    uint8_t unk00[0x28];
    float unk28;
};

struct Entry_141159a40 {
    uint64_t unk00;
    uint64_t unk08;
    float unk10;
};

extern "C" void CombatBehaviorTreeNodeObject1_CombatBehaviorLandNearby_float_Enter(Target_141159a40* self, CombatBehaviorThread* apThread)
{
    uint32_t newOffset = apThread->Stack_uiSize + 0x18;
    CombatBehaviorStack_CheckBuffer(apThread, newOffset);
    uint32_t oldOffset = apThread->Stack_uiSize;
    apThread->Stack_uiSize = newOffset;
    Entry_141159a40* entry = (Entry_141159a40*)(apThread->Stack_pBuffer + oldOffset);
    if (entry != nullptr) {
        float value = self->unk28;
        ++CombatBehaviorTrackedFlightAction_CombatBehaviorLand_uiActiveCount;
        entry->unk00 = 0;
        entry->unk08 = 0;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        entry->unk10 = value;
    }
    void* tail = (uint8_t*)apThread->Stack_pBuffer + apThread->uiStackPosition;
    CombatBehaviorLandNearby_Enter(tail);
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_CombatBehaviorLandNearby_float_Enter

// @f4 0x141159b20  game/ai/combat/CombatBehaviorTreeNode.inl:107
namespace ns_CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorRepeat {
extern __declspec(thread) uint32_t CombatBehaviorController_pCurrentThread;
extern void CombatBehaviorStack_CheckBuffer(uint64_t, uint32_t);
extern void CombatBehaviorThread_Descend_uint(uint64_t, uint64_t);

void CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorRepeat(int64_t self,int64_t *apThread)
{
  uint32_t stack_uiSize;
  uint32_t *value2;
  int value3;

  value3 = *(int *)&((fields::CombatBehaviorThread *)apThread)->Stack_uiSize + 0x10;
  CombatBehaviorStack_CheckBuffer((uint64_t)(apThread), (uint32_t)(value3));
  stack_uiSize = ((fields::CombatBehaviorThread *)apThread)->Stack_uiSize;
  *(int *)&((fields::CombatBehaviorThread *)apThread)->Stack_uiSize = value3;
  value2 = (uint32_t *)((uint64_t)stack_uiSize + *apThread);
  if (value2 != (uint32_t *)0x0) {
    *value2 = *(uint32_t *)(self + 0x28);
    value2[1] = 0x3a83126f;
    value2[2] = 0xff7fffff;
    value2[3] = 0xff7fffff;
  }
  CombatBehaviorThread_Descend_uint((uint64_t)(*(uint64_t *)
                 &CombatBehaviorController_pCurrentThread), (uint64_t)(0));
  return;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorRepeat

// @f4 0x141159ba0  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_Enter_WeightedRandomChildSelector {
extern "C" {
void CombatBehaviorStack_CheckBuffer(void* buffer, uint32_t byteCount);
void CombatBehaviorFallbackSelector_WeightedRandomChildSelector_Enter(void* record);
}

// A growable work buffer with a write cursor and a cached secondary index.
struct CombatBehaviorThread {
    void* Stack_pBuffer;        // 0x000
    uint32_t Stack_uiBufferSize; // 0x008
    uint32_t Stack_uiSize;    // 0x00c
    uint64_t unk010;  // 0x010
    uint64_t StackFrameArray_ExtendedBuffer_Core_Buffer;  // 0x018
    uint64_t unk020;  // 0x020
    uint64_t unk028;  // 0x028
    uint64_t unk030;  // 0x030
    uint64_t unk038;  // 0x038
    uint64_t unk040;  // 0x040
    uint64_t unk048;  // 0x048
    uint64_t unk050;  // 0x050
    uint64_t unk058;  // 0x058
    uint64_t unk060;  // 0x060
    uint64_t unk068;  // 0x068
    uint64_t unk070;  // 0x070
    uint64_t unk078;  // 0x078
    uint64_t unk080;  // 0x080
    uint64_t unk088;  // 0x088
    uint64_t unk090;  // 0x090
    uint64_t unk098;  // 0x098
    uint64_t unk0A0;  // 0x0a0
    uint64_t unk0A8;  // 0x0a8
    uint64_t unk0B0;  // 0x0b0
    uint64_t unk0B8;  // 0x0b8
    uint64_t unk0C0;  // 0x0c0
    uint64_t unk0C8;  // 0x0c8
    uint64_t unk0D0;  // 0x0d0
    uint64_t unk0D8;  // 0x0d8
    uint64_t unk0E0;  // 0x0e0
    uint64_t unk0E8;  // 0x0e8
    uint64_t unk0F0;  // 0x0f0
    uint64_t unk0F8;  // 0x0f8
    uint64_t unk100;  // 0x100
    uint64_t unk108;  // 0x108
    uint64_t unk110;  // 0x110
    uint64_t unk118;  // 0x118
    uint32_t uiStackPosition; // 0x120
};

// Reserves a 12-byte record, initializes it, then hands the secondary record to the next stage.
void CombatBehaviorTreeNodeObject_Enter_WeightedRandomChildSelector(void* self, CombatBehaviorThread* apThread)
{
    const uint32_t newCount = apThread->Stack_uiSize + 0xC;
    CombatBehaviorStack_CheckBuffer(apThread, newCount);

    const uint32_t oldCount = apThread->Stack_uiSize;
    apThread->Stack_uiSize = newCount;

    void* record = reinterpret_cast<char*>(apThread->Stack_pBuffer) + oldCount;
    if (record) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(record) + 4) = 0;
        *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(record) + 8) = 0xFFFFFFFFu;
    }

    void* tail = reinterpret_cast<char*>(apThread->Stack_pBuffer) + apThread->uiStackPosition;
    CombatBehaviorFallbackSelector_WeightedRandomChildSelector_Enter(tail);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_Enter_WeightedRandomChildSelector

// @f4 0x141159bf0  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorDiveBomb_Enter {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorDiveBomb_Enter(void* self);

struct CombatBehaviorThread {
    uint8_t* Stack_pBuffer;
    uint32_t Stack_uiBufferSize;
    uint32_t Stack_uiSize;
    uint8_t unk10[0x110];
    uint32_t uiStackPosition;
};

extern "C" void CombatBehaviorTreeNodeObject_CombatBehaviorDiveBomb_Enter(void* unused_rcx, CombatBehaviorThread* apThread)
{
    uint32_t newSize = apThread->Stack_uiSize + 8;
    CombatBehaviorStack_CheckBuffer(apThread, newSize);
    uint32_t oldSize = apThread->Stack_uiSize;
    apThread->Stack_uiSize = newSize;
    uint8_t* slot = apThread->Stack_pBuffer + oldSize;
    if (slot != nullptr) {
        *reinterpret_cast<uint64_t*>(slot) = 0;
    }
    void* tail = apThread->Stack_pBuffer + apThread->uiStackPosition;
    CombatBehaviorDiveBomb_Enter(tail);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorDiveBomb_Enter

// @f4 0x141159c40  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFlyingAttack_Enter {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Makes room for bytes (rounded up to 4) on top of the stack; returns where they start.  src: reasoned
    void* Allocate(uint32_t bytes)
    {
        uint32_t newSize = size + ((bytes + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return buffer + offset;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_uint(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// A time in the combat code; it starts as never.  src: reasoned
struct CombatTime {
    CombatTime() : time(-FLT_MAX) {}

    float time;
};

// A point in 3D space.  src: modding community (Buffout 4 PDB)
struct NiPoint3 {
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

// The zero point.  src: reasoned (.data, copied into new behaviors)
extern NiPoint3 NiPoint3_ZERO;

// A behavior that attacks while flying.  src: RTTI (name); layout src: reasoned (0x30 bytes)
class CombatPath;
class CombatTargetSelectorFixed;
class CombatDisableActionController;
class CombatBehaviorFlyingAttack {
public:
    CombatBehaviorFlyingAttack() : first(0), second(0), third(0), targetPoint(NiPoint3_ZERO), startTime(-FLT_MAX), endTime(-FLT_MAX) {}

    // The behavior's Enter (the PDB has no name at this address).  src: reasoned
    void CombatBehaviorFlyingAttack_Enter();
    void Enter() { CombatBehaviorFlyingAttack_Enter(); }

    CombatPath* first;  // src: reasoned (three pointers, cleared)
    CombatTargetSelectorFixed* second;
    CombatDisableActionController* third;
    NiPoint3 targetPoint;  // src: reasoned (starts at the zero point)
    float startTime;  // src: reasoned (-FLT_MAX: never)
    float endTime;
    uint32_t unset2c;  // src: reasoned (not set by the constructor)
};

// A tree node that keeps a behavior object on the thread's stack.  src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Enters the node: makes its behavior object on top of the thread's stack and starts it.  src: modding community
// (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorFlyingAttack>::Enter(CombatBehaviorThread* thread)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorFlyingAttack))) CombatBehaviorFlyingAttack;
    thread->GetObject<CombatBehaviorFlyingAttack>()->Enter();
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFlyingAttack_Enter

// @f4 0x141159cd0  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorGroundAttack_Enter {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Makes room for bytes (rounded up to 4) on top of the stack; returns where they start.  src: reasoned
    void* Allocate(uint32_t bytes)
    {
        uint32_t newSize = size + ((bytes + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return buffer + offset;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_uint(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// A time in the combat code; it starts as never.  src: reasoned
struct CombatTime {
    CombatTime() : time(-FLT_MAX) {}

    float time;
};

// A pointer that starts empty.  src: reasoned
struct CombatPointer {
    CombatPointer() : object(0) {}

    void* object;
};

// How many ground attack behaviors exist.  src: reasoned (counted up by the constructor)
extern uint32_t CombatBehaviorTrackedFlightAction_uiActiveCount;

// A behavior that attacks from the ground.  src: RTTI (name); layout src: reasoned
// Counts the objects of a behavior type.  src: reasoned (the count goes up before the fields are set)
struct CombatBehaviorGroundAttackCounter {
    CombatBehaviorGroundAttackCounter() { ++CombatBehaviorTrackedFlightAction_uiActiveCount; }
};

class CombatBehaviorGroundAttack : public CombatBehaviorGroundAttackCounter {
public:
    CombatBehaviorGroundAttack() : time1(-FLT_MAX), time2(-FLT_MAX) {}

    // CombatBehaviorGroundAttack::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorGroundAttack_Enter();
    void Enter() { CombatBehaviorGroundAttack_Enter(); }

    CombatPointer first;
    CombatPointer second;
    float time1;
    float time2;
};

// A tree node that keeps a behavior object on the thread's stack.  src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Enters the node: makes its behavior object on top of the thread's stack and starts it.  src: modding community
// (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorGroundAttack>::Enter(CombatBehaviorThread* thread)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorGroundAttack))) CombatBehaviorGroundAttack;
    thread->GetObject<CombatBehaviorGroundAttack>()->Enter();
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorGroundAttack_Enter

// @f4 0x141159d30  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorHover_Enter {
extern int CombatBehaviorTrackedFlightAction_CombatBehaviorHover_uiActiveCount;           // CombatBehaviorHover instance counter

struct CombatBehaviorStack {
    void CheckBuffer(unsigned int uiSize) throw();

    char* pData;                // 0x00
    uint32_t pad08;
    uint32_t uiTop;             // 0x0c
};

class CombatBehaviorThread {
public:
    CombatBehaviorStack Stack;  // 0x00
    char pad10[0x120 - 0x10];
    uint32_t uiStackPosition;   // 0x120
};

struct CombatBehaviorCounted {
    CombatBehaviorCounted() throw() { ++CombatBehaviorTrackedFlightAction_CombatBehaviorHover_uiActiveCount; }
};

struct AITimer
{
    AITimer() throw() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) {}
    float fStartTime;
    float fTargetTime;
};

struct ZeroPtr_141159d30 { ZeroPtr_141159d30() throw() : p(0) {} void* p; };

class CombatBehaviorHover : public CombatBehaviorCounted {
public:
    void Enter() throw();

    ZeroPtr_141159d30 pA;
    ZeroPtr_141159d30 pB;
    AITimer TimerA;
    AITimer TimerB;
};


template <class Node>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNode {
public:
    virtual void Enter(CombatBehaviorThread* apThread) const;
};

// src: PC_PDB_2019 0x141159d30
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorHover>::Enter(CombatBehaviorThread* apThread) const
{
    uint32_t top = apThread->Stack.uiTop + sizeof(CombatBehaviorHover);
    apThread->Stack.CheckBuffer(top);
    uint32_t offset = apThread->Stack.uiTop;
    apThread->Stack.uiTop = top;
    new (apThread->Stack.pData + offset) CombatBehaviorHover();
    ((CombatBehaviorHover*)(apThread->Stack.pData + apThread->uiStackPosition))->Enter();
}

template class CombatBehaviorTreeNodeObject<CombatBehaviorHover>;
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorHover_Enter

// @f4 0x141159da0  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorLand_Enter {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorLand_Enter(void* self);
extern "C" int CombatBehaviorTrackedFlightAction_CombatBehaviorLand_uiActiveCount;

struct Cls_141159da0 {
    void* data;
    uint8_t unk08[0x4];
    uint32_t count;
    uint8_t unk10[0x110];
    uint32_t f120;
};

extern "C" void CombatBehaviorTreeNodeObject_CombatBehaviorLand_Enter(Cls_141159da0* self, Cls_141159da0* apThread)
{
    uint32_t ebx = apThread->count + 0x18;
    CombatBehaviorStack_CheckBuffer(apThread, ebx);
    uint32_t ecx = apThread->count;
    apThread->count = ebx;
    uint8_t* rcx = static_cast<uint8_t*>(apThread->data) + ecx;
    if (rcx != nullptr) {
        ++CombatBehaviorTrackedFlightAction_CombatBehaviorLand_uiActiveCount;
        *reinterpret_cast<uint32_t*>(rcx + 0x10) = 0x7f7fffff;
        *reinterpret_cast<uint64_t*>(rcx) = 0;
        *reinterpret_cast<uint64_t*>(rcx + 8) = 0;
    }
    uint32_t ecx2 = apThread->f120;
    uint8_t* rcx2 = static_cast<uint8_t*>(apThread->data) + ecx2;
    CombatBehaviorLand_Enter(rcx2);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorLand_Enter

// @f4 0x141159e00  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorOrbit_Enter {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorOrbit_Enter(void* self);

struct CombatBehaviorTreeNodeObject_CombatBehaviorFallbackToRanged_Enter_Struct
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10[0x22];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObject_CombatBehaviorOrbit_Enter(CombatBehaviorTreeNodeObject_CombatBehaviorFallbackToRanged_Enter_Struct* self, CombatBehaviorTreeNodeObject_CombatBehaviorFallbackToRanged_Enter_Struct* apThread)
{
    uint32_t newSize = apThread->unk0c + 0x10;
    CombatBehaviorStack_CheckBuffer(apThread, newSize);
    uint32_t oldSize = apThread->unk0c;
    apThread->unk0c = newSize;
    uint8_t* slot = reinterpret_cast<uint8_t*>(apThread->unk00) + oldSize;
    if (slot != nullptr)
    {
        *reinterpret_cast<uint64_t*>(slot) = 0;
        *reinterpret_cast<uint32_t*>(slot + 8) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(slot + 0xc) = 0xff7fffff;
    }
    uint32_t offset = apThread->unk120;
    void* target = reinterpret_cast<uint8_t*>(apThread->unk00) + offset;
    CombatBehaviorOrbit_Enter(target);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorOrbit_Enter

// @f4 0x141159e60  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorOrbitDistant_Enter {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorOrbitDistant_Enter(void* self);

struct CombatBehaviorThread {
    uint8_t* Stack_pBuffer;
    uint32_t Stack_uiBufferSize;
    uint32_t Stack_uiSize;
    uint8_t unk10[0x110];
    uint32_t uiStackPosition;
};

extern "C" void CombatBehaviorTreeNodeObject_CombatBehaviorOrbitDistant_Enter(void* unused_rcx, CombatBehaviorThread* apThread)
{
    uint32_t newSize = apThread->Stack_uiSize + 8;
    CombatBehaviorStack_CheckBuffer(apThread, newSize);
    uint32_t oldSize = apThread->Stack_uiSize;
    apThread->Stack_uiSize = newSize;
    uint8_t* slot = apThread->Stack_pBuffer + oldSize;
    if (slot != nullptr) {
        *reinterpret_cast<uint64_t*>(slot) = 0;
    }
    void* tail = apThread->Stack_pBuffer + apThread->uiStackPosition;
    CombatBehaviorOrbitDistant_Enter(tail);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorOrbitDistant_Enter

// @f4 0x141159eb0  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorPerchAttack_Enter {
// Grows the buffer to the requested size.  src: traced callee
extern "C" void CombatBehaviorStack_CheckBuffer(void* buffer, uint32_t size);

// Initialises the sub-object at the end of the data.  src: traced callee
extern "C" void CombatBehaviorPerchAttack_Enter(void* subObject);

// The 0x20-byte element appended to the buffer.  src: reasoned name
struct FloatQuad {
    uint64_t word0;  // 0x00
    uint64_t word8;  // 0x08
    float min10;     // 0x10
    float min14;     // 0x14
    float min18;     // 0x18
    float min1c;     // 0x1c
};

// The growable buffer: the data block at 0 and the size at 0x0c, with a
// sub-object offset at 0x120.  src: reasoned name
struct FloatBuffer {
    void* data;             // 0x000
    uint8_t pad08[0x04];    // 0x008
    uint32_t size;          // 0x00c
    uint8_t pad10[0x110];   // 0x010
    uint32_t subOffset;     // 0x120
};

// Appends a default element and returns the sub-object behind the data.
// src: reasoned name
void FloatBuffer_Append(void* unused, FloatBuffer* apThread)
{
    uint32_t newSize = apThread->size;
    newSize += 0x20;
    CombatBehaviorStack_CheckBuffer(apThread, newSize);

    uint32_t offset = apThread->size;
    apThread->size = newSize;

    FloatQuad* element = (FloatQuad*)((char*)apThread->data + offset);
    if (element != NULL) {
        element->min10 = -3.402823466e38f;
        element->min14 = -3.402823466e38f;
        uint64_t& word0 = element->word0;
        word0 = 0;
        element->min18 = -3.402823466e38f;
        element->min1c = -3.402823466e38f;
        element->word8 = 0;
    }

    CombatBehaviorPerchAttack_Enter((char*)apThread->data + apThread->subOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorPerchAttack_Enter

// @f4 0x141159f20  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorTakeoff_Enter {
inline void* operator new(size_t, void* where) throw() { return where; }
inline void operator delete(void*, void*) throw() {}

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);

    // Pushes a new T (its size rounded up to 4 bytes).  src: reasoned
    template <class T>
    T* Allocate()
    {
        uint32_t newSize = size + ((sizeof(T) + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return new (buffer + offset) T;
    }

    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorTakeoff {
public:
    // The data it keeps on the behavior stack (4 bytes).  src: reasoned
    struct Context {
    };

    // CombatBehaviorTakeoff::Enter  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorTakeoff_Enter();
};

// A behavior tree node that runs a T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Pushes T's data and enters the current T.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorTakeoff>::Enter(CombatBehaviorThread* apThread)
{
    apThread->stack.Allocate<CombatBehaviorTakeoff::Context>();
    apThread->GetObject<CombatBehaviorTakeoff>()->CombatBehaviorTakeoff_Enter();
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorTakeoff_Enter

// @f4 0x141159f60  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_WeightedRandomChildSelector {
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<WeightedRandomChildSelector>>,
// virtual slot 3 (RTTI). Subtracts 0xC from the int at offset 0xC of its argument.
struct CombatBehaviorThread
{
	int unk00;
	int unk04;
	int Stack_uiBufferSize;
	int Stack_uiSize;
};

class CombatBehaviorTreeNodeObjectBase
{
public:
	void CombatBehaviorTreeNodeObjectBase_Exit_WeightedRandomChildSelector(CombatBehaviorThread* state);
};

void CombatBehaviorTreeNodeObjectBase::CombatBehaviorTreeNodeObjectBase_Exit_WeightedRandomChildSelector(CombatBehaviorThread* apThread)
{
	apThread->Stack_uiSize += -12;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_WeightedRandomChildSelector

// @f4 0x141159f70  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorDiveBomb_Exit {
// src: reasoned layout from this function: a 8-byte stack element, a reference-counted pointer first
struct PopStackElement8 {
    PopStackObject* object;  // 00

    ~PopStackElement8() throw()
    {
        PopStackObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeleteThis();
        }
    }
};

// src: reasoned layout from this function: a byte stack (data, capacity, used size)
struct CombatBehaviorThread {
    uint8_t* Stack_pBuffer;       // 00
    uint32_t Stack_uiBufferSize;   // 08
    uint32_t Stack_uiSize;       // 0C
};

// src: the function's name is not known. Pops the stack's last 8-byte element: releases its pointer and shrinks the
// size.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorDiveBomb_Exit(void* owner, CombatBehaviorThread* apThread)
{
    reinterpret_cast<PopStackElement8*>(apThread->Stack_pBuffer + static_cast<uint32_t>(apThread->Stack_uiSize - static_cast<uint32_t>(sizeof(PopStackElement8))))->~PopStackElement8();
    apThread->Stack_uiSize -= sizeof(PopStackElement8);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorDiveBomb_Exit

// @f4 0x141159fb0  game/ai/combat/CombatBehaviorTreeNode.inl:25
extern void CombatBehaviorStack_Deallocate_CombatBehaviorFlyingAttack(void* value);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlyingAttack_Exit(void*, void* value)
{
    CombatBehaviorStack_Deallocate_CombatBehaviorFlyingAttack(value);
}

// @f4 0x141159fc0  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGroundAttack_Exit {
extern int32_t CombatBehaviorTrackedFlightAction_uiActiveCount;

struct NiRefObject {
    virtual void Dummy0();
    virtual void DeleteThis();
    long m_uiRefCount;

    void DecRef() {
        long count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0) {
            DeleteThis();
        }
    }
};

struct StackEntry {
    NiRefObject* first;
    NiRefObject* second;
    uint64_t extra;
};

struct CombatBehaviorThread {
    uint8_t* Stack_pBuffer;
    uint32_t Stack_uiBufferSize;
    uint32_t Stack_uiSize;
};

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorGroundAttack_Exit(void* self, CombatBehaviorThread* apThread) {
    uint32_t newOffset = apThread->Stack_uiSize - sizeof(StackEntry);
    StackEntry* entry = reinterpret_cast<StackEntry*>(apThread->Stack_pBuffer + newOffset);
    if (entry->second) {
        entry->second->DecRef();
    }
    if (entry->first) {
        entry->first->DecRef();
    }
    --CombatBehaviorTrackedFlightAction_uiActiveCount;
    apThread->Stack_uiSize -= sizeof(StackEntry);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGroundAttack_Exit

// @f4 0x14115a020  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorHover_Exit {
struct NiRefObject {
    virtual void Unk00();
    virtual void Destroy();
    uint32_t m_uiRefCount;
};

struct Element {
    NiRefObject* first;   // 00
    NiRefObject* second;  // 08
    void* unk10;
    void* unk18;
};

struct CombatBehaviorThread {
    uint8_t* Stack_pBuffer;     // 00
    uint32_t Stack_uiBufferSize;
    uint32_t Stack_uiSize;     // 0c
    void* unk010;
    void* StackFrameArray_ExtendedBuffer_Core_Buffer;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0a0;
    void* unk0a8;
    void* unk0b0;
    void* unk0b8;
    void* unk0c0;
    void* unk0c8;
    void* unk0d0;
    void* unk0d8;
    void* unk0e0;
    void* unk0e8;
    void* unk0f0;
    void* unk0f8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    uint32_t uiStackPosition;   // 120
};

extern int32_t CombatBehaviorTrackedFlightAction_CombatBehaviorHover_uiActiveCount;
void CombatBehaviorHover_Exit(void* item) throw();

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorHover_Exit(void* unused, CombatBehaviorThread* stack)
{
    CombatBehaviorHover_Exit(stack->Stack_pBuffer + stack->uiStackPosition);
    Element* e = (Element*)(stack->Stack_pBuffer + (stack->Stack_uiSize - 0x20));
    NiRefObject* second = e->second;
    if (second) {
        uint32_t remaining = _InterlockedDecrement((long*)&second->m_uiRefCount);
        if (remaining == 0)
            second->Destroy();
    }
    NiRefObject* first = e->first;
    if (first) {
        uint32_t remaining = _InterlockedDecrement((long*)&first->m_uiRefCount);
        if (remaining == 0)
            first->Destroy();
    }
    --CombatBehaviorTrackedFlightAction_CombatBehaviorHover_uiActiveCount;
    stack->Stack_uiSize -= 0x20;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorHover_Exit

// @f4 0x14115a090  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLand_Exit {
extern int32_t CombatBehaviorTrackedFlightAction_CombatBehaviorLand_uiActiveCount;

struct NiRefObject {
    virtual void Dummy0();
    virtual void DeleteThis();
    long m_uiRefCount;

    void DecRef() {
        long count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0) {
            DeleteThis();
        }
    }
};

struct StackEntry {
    NiRefObject* first;
    NiRefObject* second;
    uint64_t extra;
};

struct CombatBehaviorThread {
    uint8_t* Stack_pBuffer;
    uint32_t Stack_uiBufferSize;
    uint32_t Stack_uiSize;
};

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorLand_Exit(void* self, CombatBehaviorThread* apThread) {
    uint32_t newOffset = apThread->Stack_uiSize - sizeof(StackEntry);
    StackEntry* entry = reinterpret_cast<StackEntry*>(apThread->Stack_pBuffer + newOffset);
    if (entry->second) {
        entry->second->DecRef();
    }
    if (entry->first) {
        entry->first->DecRef();
    }
    --CombatBehaviorTrackedFlightAction_CombatBehaviorLand_uiActiveCount;
    apThread->Stack_uiSize -= sizeof(StackEntry);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLand_Exit

// @f4 0x14115a0f0  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLandNearby_Exit {
extern int32_t CombatBehaviorTrackedFlightAction_CombatBehaviorLand_uiActiveCount;

struct NiRefObject {
    virtual void Dummy0();
    virtual void DeleteThis();
    long m_uiRefCount;

    void DecRef() {
        long count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0) {
            DeleteThis();
        }
    }
};

struct StackEntry {
    NiRefObject* first;
    NiRefObject* second;
    uint64_t extra;
};

struct CombatBehaviorThread {
    uint8_t* Stack_pBuffer;
    uint32_t Stack_uiBufferSize;
    uint32_t Stack_uiSize;
};

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorLandNearby_Exit(void* self, CombatBehaviorThread* apThread) {
    uint32_t newOffset = apThread->Stack_uiSize - sizeof(StackEntry);
    StackEntry* entry = reinterpret_cast<StackEntry*>(apThread->Stack_pBuffer + newOffset);
    if (entry->second) {
        entry->second->DecRef();
    }
    if (entry->first) {
        entry->first->DecRef();
    }
    --CombatBehaviorTrackedFlightAction_CombatBehaviorLand_uiActiveCount;
    apThread->Stack_uiSize -= sizeof(StackEntry);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLandNearby_Exit

// @f4 0x14115a150  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbit_Exit {
// src: reasoned layout from this function: a 16-byte stack element, a reference-counted pointer first
struct PopStackElement16 {
    PopStackObject* object;  // 00
    uint8_t unk08[8];

    ~PopStackElement16() throw()
    {
        PopStackObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeleteThis();
        }
    }
};

// src: reasoned layout from this function: a byte stack (data, capacity, used size)
struct CombatBehaviorThread {
    uint8_t* Stack_pBuffer;       // 00
    uint32_t Stack_uiBufferSize;   // 08
    uint32_t Stack_uiSize;       // 0C
};

// src: the function's name is not known. Pops the stack's last 16-byte element: releases its pointer and shrinks the
// size.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbit_Exit(void* owner, CombatBehaviorThread* apThread)
{
    reinterpret_cast<PopStackElement16*>(apThread->Stack_pBuffer + static_cast<uint32_t>(apThread->Stack_uiSize - static_cast<uint32_t>(sizeof(PopStackElement16))))->~PopStackElement16();
    apThread->Stack_uiSize -= sizeof(PopStackElement16);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbit_Exit

// @f4 0x14115a190  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbitDistant_Exit {
// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbitDistant>, virtual function slot 3

// Reference-counted object; DeleteThis is the second virtual function.
class NiRefObject
{
public:
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long m_uiRefCount;   // +0x8
};

// Growth stack: byte offsets into one shared allocation.
struct CombatBehaviorThread
{
    char*        Stack_pBuffer;    // +0x0
    int          Stack_uiBufferSize;// +0x8
    unsigned int Stack_uiSize;    // +0xc
};

// Drops the reference-counted object held in the top stack slot, then pops the slot.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbitDistant_Exit(void* self, CombatBehaviorThread& apThread)
{
    NiRefObject** slot = reinterpret_cast<NiRefObject**>(
        apThread.Stack_pBuffer + (apThread.Stack_uiSize - 8));
    if (*slot)
    {
        NiRefObject* obj = *slot;
        if (_InterlockedDecrement(&obj->m_uiRefCount) == 0)
            obj->DeleteThis();
    }
    apThread.Stack_uiSize -= 8;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbitDistant_Exit

// @f4 0x14115a1d0  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPerchAttack_Exit {

template <class T>
struct NiPointer {
    T* ptr;
    ~NiPointer() throw()
    {
        if (ptr)
            ptr->DecRefCount();
    }
};

struct CombatBehaviorPerchAttack {
    NiPointer<NiRefObject> destination;
    NiPointer<NiRefObject> approach;
    unsigned char state[16];

};

struct CombatBehaviorThread {
    char* stack;
    unsigned capacity;
    unsigned size;
    unsigned char stackState[0x110];
    unsigned frameOffset;
};

extern void CombatBehaviorPerchAttack_Exit(CombatBehaviorPerchAttack*);

class CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread*) const = 0;
    const char* Name;
    CombatBehaviorTreeNode* pParent;
    CombatBehaviorTreeNode** pChildArray;
    unsigned uiChildCount;
};

template<class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

template <>
// src: PC_PDB_2019 0x14115a1d0
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorPerchAttack>::Exit(CombatBehaviorThread* apThread) const
{
    CombatBehaviorPerchAttack_Exit(reinterpret_cast<CombatBehaviorPerchAttack*>(apThread->stack + apThread->frameOffset));
    const unsigned size = sizeof(CombatBehaviorPerchAttack);
    CombatBehaviorPerchAttack* frame = reinterpret_cast<CombatBehaviorPerchAttack*>(apThread->stack + (apThread->size - size));
    frame->~CombatBehaviorPerchAttack();
    apThread->size -= size;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPerchAttack_Exit

// @f4 0x14115a240  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorTakeoff_Exit {
class CombatBehaviorTakeoff;

// Value stack used by the combat behavior tree: a base pointer and a byte
// offset into it. Only the offset field is touched here.
struct CombatBehaviorTreeValueStack {
    void* unk00;
    int unk08;
    int unk0C;
};

template <typename T>
class CombatBehaviorTreeNodeObjectBase {
public:
    virtual void CombatBehaviorTreeNodeObjectBase_CombatBehaviorTakeoff_Exit(CombatBehaviorTreeValueStack* stack);
};

// Removes this node's four-byte result from the value stack.
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorTakeoff>::CombatBehaviorTreeNodeObjectBase_CombatBehaviorTakeoff_Exit(CombatBehaviorTreeValueStack* apThread)
{
    apThread->unk0C -= 4;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorTakeoff_Exit

// @f4 0x14115a250  bscore/BSTArray.inl:481
// src: REASONED returns the address of the indexed entry in the referenced array.
const uint32_t* GetDwordArrayEntryAt8StrideC(const uint32_t* const* fields, uint32_t index) {
    return fields[1] + static_cast<size_t>(index) * 3;
}

// @f4 0x14115a260  game/ai/combat/CombatBehaviorTreeNode.h:231
namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_FLY_STATE {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_FLY_STATE;
extern unsigned char CombatBehaviorTreeConditionalNode_type_FLY_STATE[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_FLY_STATE();

void* CombatBehaviorTreeConditionalNode_GetClassType_FLY_STATE()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_FLY_STATE & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_FLY_STATE = CombatBehaviorTreeConditionalNode_local_static_guard_FLY_STATE | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_FLY_STATE, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_FLY_STATE);
    }
    return CombatBehaviorTreeConditionalNode_type_FLY_STATE;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_FLY_STATE

// @f4 0x14115a2c0  game/ai/combat/CombatBehaviorTreeNode.h:231
namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorUnaryExpression_CombatBehaviorFunc2 {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorUnaryExpression_CombatBehaviorFunc2;
extern unsigned char CombatBehaviorTreeConditionalNode_type_CombatBehaviorUnaryExpression_CombatBehaviorFunc2[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorUnaryExpression_CombatBehaviorFunc2();

void* CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorUnaryExpression_CombatBehaviorFunc2()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorUnaryExpression_CombatBehaviorFunc2 & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorUnaryExpression_CombatBehaviorFunc2 = CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorUnaryExpression_CombatBehaviorFunc2 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_CombatBehaviorUnaryExpression_CombatBehaviorFunc2, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorUnaryExpression_CombatBehaviorFunc2);
    }
    return CombatBehaviorTreeConditionalNode_type_CombatBehaviorUnaryExpression_CombatBehaviorFunc2;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorUnaryExpression_CombatBehaviorFunc2

// @f4 0x14115a320  game/ai/combat/CombatBehaviorTreeNode.h:169
namespace ns_CombatBehaviorTreeNodeCondition_GetClassType {
extern int CombatBehaviorTreeNodeCondition_local_static_guard;
extern unsigned char CombatBehaviorTreeNodeCondition_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeCondition_type();

void* CombatBehaviorTreeNodeCondition_GetClassType()
{
    if ((CombatBehaviorTreeNodeCondition_local_static_guard & 1) == 0)
    {
        CombatBehaviorTreeNodeCondition_local_static_guard = CombatBehaviorTreeNodeCondition_local_static_guard | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeCondition_type, "CombatBehaviorTreeNodeCondition");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeCondition_type);
    }
    return CombatBehaviorTreeNodeCondition_type;
}
}   // namespace ns_CombatBehaviorTreeNodeCondition_GetClassType

// @f4 0x14115a380  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_WeightedRandomChildSelector {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_WeightedRandomChildSelector;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_WeightedRandomChildSelector[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_WeightedRandomChildSelector();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_WeightedRandomChildSelector()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_WeightedRandomChildSelector & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_WeightedRandomChildSelector = CombatBehaviorTreeNodeObjectBase_local_static_guard_WeightedRandomChildSelector | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_WeightedRandomChildSelector, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_WeightedRandomChildSelector);
    }
    return CombatBehaviorTreeNodeObjectBase_type_WeightedRandomChildSelector;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_WeightedRandomChildSelector

// @f4 0x14115a3e0  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorDiveBomb_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorDiveBomb;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDiveBomb[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDiveBomb();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorDiveBomb_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorDiveBomb & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorDiveBomb = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorDiveBomb | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDiveBomb, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDiveBomb);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDiveBomb;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorDiveBomb_GetClassType

// @f4 0x14115a440  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlyingAttack_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFlyingAttack;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlyingAttack[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlyingAttack();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlyingAttack_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFlyingAttack & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFlyingAttack = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFlyingAttack | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlyingAttack, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlyingAttack);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlyingAttack;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlyingAttack_GetClassType

// @f4 0x14115a4a0  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGroundAttack_GetClassType {
extern uint32_t CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGroundAttack;
extern FixedString CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGroundAttack;

void BSFixedString_ctor_char(FixedString* string, const char* text);
int atexit_atonexit(void (*function)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGroundAttack();

// The node type name, built on first use and released at exit.
const FixedString* CombatBehaviorTreeNodeObjectBase_CombatBehaviorGroundAttack_GetClassType()
{
    if (!(CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGroundAttack & 1))
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGroundAttack |= 1;
        BSFixedString_ctor_char(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGroundAttack, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGroundAttack);
    }
    return &CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGroundAttack;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGroundAttack_GetClassType

// @f4 0x14115a500  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorHover_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorHover;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorHover_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorHover();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorHover_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorHover & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorHover = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorHover | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorHover_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorHover);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorHover_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorHover_GetClassType

// @f4 0x14115a560  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLand_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorLand;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorLand_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLand();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorLand_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorLand & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorLand = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorLand | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorLand_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLand);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorLand_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLand_GetClassType

// @f4 0x14115a5c0  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLandNearby_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorLandNearby;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLandNearby[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLandNearby();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorLandNearby_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorLandNearby & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorLandNearby = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorLandNearby | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLandNearby, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLandNearby);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLandNearby;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLandNearby_GetClassType

// @f4 0x14115a620  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbit_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorOrbit;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbit_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorOrbit();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbit_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorOrbit & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorOrbit = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorOrbit | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbit_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorOrbit);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbit_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbit_GetClassType

// @f4 0x14115a680  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbitDistant_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorOrbitDistant;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorOrbitDistant[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorOrbitDistant();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbitDistant_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorOrbitDistant & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorOrbitDistant = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorOrbitDistant | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorOrbitDistant, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorOrbitDistant);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorOrbitDistant;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbitDistant_GetClassType

// @f4 0x14115a6e0  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPerchAttack_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorPerchAttack;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorPerchAttack[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorPerchAttack();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorPerchAttack_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorPerchAttack & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorPerchAttack = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorPerchAttack | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorPerchAttack, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorPerchAttack);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorPerchAttack;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPerchAttack_GetClassType

// @f4 0x14115a740  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorTakeoff_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorTakeoff;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorTakeoff_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorTakeoff();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorTakeoff_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorTakeoff & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorTakeoff = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorTakeoff | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorTakeoff_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorTakeoff);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorTakeoff_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorTakeoff_GetClassType

// @f4 0x14115a7a0  game/ai/combat/CombatBehaviorFlight.cpp:160
namespace ns_DiveBombPathController_GetClassType {
extern uint32_t DiveBombPathController_GetClassType_local_static_guard, DiveBombPathController_GetClassType_uiclassType;
extern const char str_DiveBombPathController[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string DiveBombPathController; caches the registered type ID.
uint32_t DiveBombPathController_GetClassType() {
    if (!(DiveBombPathController_GetClassType_local_static_guard & 1)) {
        DiveBombPathController_GetClassType_local_static_guard |= 1;
        return DiveBombPathController_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_DiveBombPathController);
    }
    return DiveBombPathController_GetClassType_uiclassType;
}
}   // namespace ns_DiveBombPathController_GetClassType

// @f4 0x14115a7e0  game/ai/combat/CombatBehaviorFlight.cpp:159
namespace ns_DiveBombPathController_GetObjectType {
extern uint32_t DiveBombPathController_GetClassType_local_static_guard, DiveBombPathController_GetClassType_uiclassType;
extern const char str_DiveBombPathController[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string DiveBombPathController; caches the registered type ID.
uint32_t DiveBombPathController_GetObjectType() {
    if (!(DiveBombPathController_GetClassType_local_static_guard & 1)) {
        DiveBombPathController_GetClassType_local_static_guard |= 1;
        return DiveBombPathController_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_DiveBombPathController);
    }
    return DiveBombPathController_GetClassType_uiclassType;
}
}   // namespace ns_DiveBombPathController_GetObjectType

// @f4 0x14115a820  game/ai/combat/CombatBehaviorTreeNode.h:230
namespace ns_CombatBehaviorTreeConditionalNode_GetType_FLY_STATE {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_FLY_STATE;
extern unsigned char CombatBehaviorTreeConditionalNode_type_FLY_STATE[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_FLY_STATE();

void* CombatBehaviorTreeConditionalNode_GetType_FLY_STATE()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_FLY_STATE & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_FLY_STATE = CombatBehaviorTreeConditionalNode_local_static_guard_FLY_STATE | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_FLY_STATE, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_FLY_STATE);
    }
    return CombatBehaviorTreeConditionalNode_type_FLY_STATE;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetType_FLY_STATE

// @f4 0x14115a880  game/ai/combat/CombatBehaviorTreeNode.h:230
namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorUnaryExpression_CombatBehaviorFunc2 {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorUnaryExpression_CombatBehaviorFunc2;
extern unsigned char CombatBehaviorTreeConditionalNode_type_CombatBehaviorUnaryExpression_CombatBehaviorFunc2[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorUnaryExpression_CombatBehaviorFunc2();

void* CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorUnaryExpression_CombatBehaviorFunc2()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorUnaryExpression_CombatBehaviorFunc2 & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorUnaryExpression_CombatBehaviorFunc2 = CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorUnaryExpression_CombatBehaviorFunc2 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_CombatBehaviorUnaryExpression_CombatBehaviorFunc2, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorUnaryExpression_CombatBehaviorFunc2);
    }
    return CombatBehaviorTreeConditionalNode_type_CombatBehaviorUnaryExpression_CombatBehaviorFunc2;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorUnaryExpression_CombatBehaviorFunc2

// @f4 0x14115a8e0  game/ai/combat/CombatBehaviorTreeNode.h:168
namespace ns_CombatBehaviorTreeNodeCondition_GetType {
class BSFixedString {
public:
    explicit BSFixedString(const char* value) throw();

private:
    const char* data;
};

extern BSFixedString CombatBehaviorTreeNodeCondition_type;
extern uint32_t CombatBehaviorTreeNodeCondition_local_static_guard;

void atexit_CombatBehaviorTreeNodeCondition_type();
int atexit_atonexit(void (*callback)());

// src: string "CombatBehaviorTreeNodeCondition" returned by the node name accessor.
const BSFixedString& GetCombatBehaviorTreeConditionTypeName()
{
    const uint32_t initializationFlags = CombatBehaviorTreeNodeCondition_local_static_guard;
    BSFixedString* name = &CombatBehaviorTreeNodeCondition_type;
    if ((initializationFlags & 1) == 0) {
        CombatBehaviorTreeNodeCondition_local_static_guard = initializationFlags | 1;
        ::new (name) BSFixedString("CombatBehaviorTreeNodeCondition");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeCondition_type);
    }
    return *name;
}
}   // namespace ns_CombatBehaviorTreeNodeCondition_GetType

// @f4 0x14115a940  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_WeightedRandomChildSelector {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_WeightedRandomChildSelector;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_WeightedRandomChildSelector[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_WeightedRandomChildSelector();

void* CombatBehaviorTreeNodeObjectBase_GetType_WeightedRandomChildSelector()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_WeightedRandomChildSelector & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_WeightedRandomChildSelector = CombatBehaviorTreeNodeObjectBase_local_static_guard_WeightedRandomChildSelector | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_WeightedRandomChildSelector, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_WeightedRandomChildSelector);
    }
    return CombatBehaviorTreeNodeObjectBase_type_WeightedRandomChildSelector;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_WeightedRandomChildSelector

// @f4 0x14115a9a0  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorDiveBomb_GetType {
struct FixedString;
extern FixedString CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDiveBomb;
extern uint32_t CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorDiveBomb;

void BSFixedString_ctor_char(FixedString* string, const char* text);
int atexit_atonexit(void (*cleanup)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDiveBomb();

const FixedString* CombatBehaviorTreeNodeObjectBase_CombatBehaviorDiveBomb_GetType()
{
    if (!(CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorDiveBomb & 1))
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorDiveBomb |= 1;
        FixedString* name = &CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDiveBomb;
        BSFixedString_ctor_char(name, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDiveBomb);
    }
    return &CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDiveBomb;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorDiveBomb_GetType

// @f4 0x14115aa00  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlyingAttack_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFlyingAttack;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlyingAttack[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlyingAttack();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlyingAttack_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFlyingAttack & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFlyingAttack = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFlyingAttack | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlyingAttack, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlyingAttack);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlyingAttack;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlyingAttack_GetType

// @f4 0x14115aa60  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGroundAttack_GetType {

extern FixedString CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGroundAttack;
extern uint32_t CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGroundAttack;

FixedString* BSFixedString_ctor_char(FixedString* destination, const char* text);
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGroundAttack();
int atexit_atonexit(void (*cleanup)());

const FixedString* CombatBehaviorTreeNodeObjectBase_CombatBehaviorGroundAttack_GetType()
{
    const uint32_t initialized = 1;
    if (!(CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGroundAttack & initialized))
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGroundAttack |= initialized;
        BSFixedString_ctor_char(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGroundAttack, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGroundAttack);
    }
    return &CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGroundAttack;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGroundAttack_GetType

// @f4 0x14115aac0  game/ai/combat/CombatBehaviorTreeNode.h:91
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorHover;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorHover_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorHover();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorHover_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorHover & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorHover = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorHover | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorHover_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorHover);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorHover_GetClassType_type;
}

// @f4 0x14115ab20  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLand_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorLand;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorLand_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLand();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorLand_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorLand & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorLand = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorLand | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorLand_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLand);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorLand_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLand_GetType

// @f4 0x14115ab80  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLandNearby_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorLandNearby;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLandNearby[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLandNearby();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorLandNearby_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorLandNearby & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorLandNearby = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorLandNearby | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLandNearby, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLandNearby);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLandNearby;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLandNearby_GetType

// @f4 0x14115abe0  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbit_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorOrbit;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbit_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorOrbit();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbit_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorOrbit & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorOrbit = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorOrbit | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbit_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorOrbit);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbit_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbit_GetType

// @f4 0x14115ac40  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbitDistant_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorOrbitDistant;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorOrbitDistant[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorOrbitDistant();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbitDistant_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorOrbitDistant & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorOrbitDistant = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorOrbitDistant | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorOrbitDistant, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorOrbitDistant);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorOrbitDistant;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbitDistant_GetType

// @f4 0x14115aca0  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPerchAttack_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorPerchAttack;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorPerchAttack[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorPerchAttack();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorPerchAttack_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorPerchAttack & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorPerchAttack = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorPerchAttack | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorPerchAttack, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorPerchAttack);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorPerchAttack;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPerchAttack_GetType

// @f4 0x14115ad00  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorTakeoff_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorTakeoff;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorTakeoff_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorTakeoff();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorTakeoff_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorTakeoff & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorTakeoff = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorTakeoff | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorTakeoff_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorTakeoff);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorTakeoff_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorTakeoff_GetType

// @f4 0x14115ad60  game/ai/combat/CombatBehaviorTreeNode.h:283
namespace ns_CombatBehaviorTreeValueNodeT_GetValue_FLY_STATE_OpEquals {
extern "C" void* CombatBehaviorController_GetCurrentAttacker(void* self);

struct Cls_14115ad60 {
    uint8_t unk00[0x30];
    uint32_t (__fastcall* callback)(void*);
    uint32_t expected;
};

extern "C" uint32_t CombatBehaviorTreeValueNodeT_GetValue_FLY_STATE(Cls_14115ad60* self)
{
    void* result = CombatBehaviorController_GetCurrentAttacker(self);
    void* arg = result ? reinterpret_cast<uint8_t*>(result) + 0x128 : nullptr;
    uint32_t value = self->callback(arg);
    uint32_t flag = (value == self->expected) ? 1U : 0U;
    return flag;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_GetValue_FLY_STATE_OpEquals

// @f4 0x14115ada0  game/ai/combat/CombatBehaviorTreeNode.h:283
namespace ns_CombatBehaviorTreeValueNodeT_GetValue_Actor_bool {
class __multiple_inheritance CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorMemberFunc_Actor_Target;
typedef bool (CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorMemberFunc_Actor_Target::*CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorMemberFunc_Actor_Method)();

struct CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorMemberFunc_Actor_Call;
CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorMemberFunc_Actor_Target* CombatBehaviorController_GetCurrentAttacker(CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorMemberFunc_Actor_Call* call);

// Reasoned: a bound member call; invokes the method on the resolved target.
struct CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorMemberFunc_Actor_Call
{
    uint32_t CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorMemberFunc_Actor();

    uint8_t unk00[0x30];
    CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorMemberFunc_Actor_Method method; // 0x30
};

uint32_t CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorMemberFunc_Actor_Call::CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorMemberFunc_Actor()
{
    return (CombatBehaviorController_GetCurrentAttacker(this)->*method)();
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_GetValue_Actor_bool

// @f4 0x14115add0  game/ai/combat/CombatBehaviorTreeNode.h:283
namespace ns_CombatBehaviorTreeValueNodeT_GetValue_Actor_ActorState {
uint64_t CombatBehaviorController_GetCurrentAttacker();
typedef uint64_t (*MemberCallback14115add0_28)(uint32_t);
typedef uint64_t (*MemberCallback14115add0_1a)(uint64_t);

uint32_t CombatBehaviorTreeValueNodeT_GetValue_Actor_ActorState(uint64_t self)
{
    const uint64_t callResult91 = CombatBehaviorController_GetCurrentAttacker();
    if (!(callResult91 == 0)) {
        const uint64_t callResult261 = (*reinterpret_cast<const MemberCallback14115add0_1a*>(self + 0x30))(callResult91 + 0x128);
        return static_cast<uint32_t>(static_cast<uint8_t>(callResult261));
    } else {
        const uint64_t callResult401 = (*reinterpret_cast<const MemberCallback14115add0_28*>(self + 0x30))(0);
        return static_cast<uint32_t>(static_cast<uint8_t>(callResult401));
    }
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_GetValue_Actor_ActorState

// @f4 0x14115ae10  game/ai/combat/CombatBehaviorFlowControl.inl:124
namespace ns_CombatBehaviorFallbackSelector_WeightedRandomChildSelector_LoadGame {
extern "C" void WeightedRandomChildSelector_LoadGame(void* self);
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* dst, void* src, uint32_t size, uint32_t count);

extern "C" void CombatBehaviorFallbackSelector_WeightedRandomChildSelector_LoadGame(void* self, void* apLoadGameBuffer)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    WeightedRandomChildSelector_LoadGame(p + 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, p + 8, 4, 4);
}
}   // namespace ns_CombatBehaviorFallbackSelector_WeightedRandomChildSelector_LoadGame

// @f4 0x14115ae50  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_WeightedRandomChildSelector {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void WeightedRandomChildSelector_LoadGame(void* dst, void* src);
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* dst, void* src, uint32_t size, uint32_t align);

struct Buffer_14115ae50 {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_LoadGame_WeightedRandomChildSelector(Buffer_14115ae50* self, Buffer_14115ae50* apThread, void* apLoadGameBuffer)
{
    uint32_t newSize = apThread->size + 0xc;
    CombatBehaviorStack_CheckBuffer(apThread, newSize);
    uint32_t oldSize = apThread->size;
    apThread->size = newSize;
    uint8_t* slot = apThread->data + oldSize;
    if (slot != nullptr) {
        *(uint32_t*)(slot + 4) = 0;
        *(uint32_t*)(slot + 8) = 0xFFFFFFFF;
    }
    uint8_t* entry = apThread->data + apThread->unk120;
    WeightedRandomChildSelector_LoadGame(entry + 4, apLoadGameBuffer);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, entry + 8, 4, 4);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_WeightedRandomChildSelector

// @f4 0x14115aed0  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorDiveBomb_LoadGame {
extern "C" {
    void CombatBehaviorStack_CheckBuffer(void* aStack, unsigned int aNewSize);
    void* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* apLoadGameBuffer);
}


class CombatBehaviorThread {
public:
    CombatBehaviorStack Stack;  // 0x00
    char pad[0x110];            // 0x10
    unsigned int uiStackPosition; // 0x120
};

struct CombatObject;

struct CombatObjectVTable {
    void* reserved;
    void (*DeleteThis)(CombatObject* self);
};

struct CombatObject {
    CombatObjectVTable* vtable;   // 0x00
    volatile long m_uiRefCount;   // 0x08
};

class CombatBehaviorDiveBomb;
class BGSLoadFormBuffer;

template <class T>
struct CombatBehaviorTreeNodeObjectBase {
    virtual void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const;
};

// CombatBehaviorTreeNodeObjectBase<CombatBehaviorDiveBomb>::LoadGame  // src: PC_PDB_2019 0x14115aed0
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorDiveBomb>::LoadGame(
    CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const
{
    unsigned int newSize = apThread->Stack.uiSize + 8;
    CombatBehaviorStack_CheckBuffer(&apThread->Stack, newSize);

    unsigned int oldSize = apThread->Stack.uiSize;
    apThread->Stack.uiSize = newSize;
    unsigned char* newSlot = apThread->Stack.pBuffer + oldSize;
    if (newSlot != nullptr)
        *(unsigned __int64*)newSlot = 0;

    CombatObject** frameSlot = (CombatObject**)(apThread->Stack.pBuffer + apThread->uiStackPosition);
    CombatObject* loaded = (CombatObject*)CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    CombatObject* previous = *frameSlot;
    if (previous != loaded) {
        if (loaded != nullptr)
            _InterlockedIncrement(&loaded->m_uiRefCount);
        *frameSlot = loaded;
        if (previous != nullptr) {
            long oldRefCount = _InterlockedDecrement(&previous->m_uiRefCount);
            if (oldRefCount == 0)
                previous->vtable->DeleteThis(previous);
        }
    }
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorDiveBomb_LoadGame

// @f4 0x14115af50  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlyingAttack_LoadGame {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

struct Range_14115af50
{
    float lo;
    float hi;
    Range_14115af50() throw() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {}
};

struct Block_14115af50
{
    uint64_t a;
    uint64_t b;
    uint64_t c;
    float x;
    float y;
    float z;
    Range_14115af50 range;
    float pad;
    Block_14115af50() throw() : a(0), b(0), c(0), x(NiPoint3_ZERO), y(NiPoint3_ZERO_y), z(NiPoint3_ZERO_z) {}
};

struct CombatBehaviorThread
{
    char* Stack_pBuffer;
    char pad08[4];
    uint32_t Stack_uiSize;
    char pad10[0x120 - 0x10];
    uint32_t uiStackPosition;
};

void CombatBehaviorStack_CheckBuffer(CombatBehaviorThread* buffer, uint32_t size);
void CombatBehaviorFlyingAttack_LoadGame(void* where, void* arg);

class CombatBehaviorFlyingAttack_14115af50
{
public:
    virtual void Dummy0();
    virtual void Dummy1();
    virtual void Dummy2();
    virtual void Dummy3();
    virtual void Dummy4();
    virtual void Dummy5();
    virtual void Dummy6();
    virtual void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlyingAttack_LoadGame(CombatBehaviorThread* buffer, void* arg);
};

void CombatBehaviorFlyingAttack_14115af50::CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlyingAttack_LoadGame(CombatBehaviorThread* apThread, void* apLoadGameBuffer)
{
    uint32_t newUsed = apThread->Stack_uiSize + sizeof(Block_14115af50);
    CombatBehaviorStack_CheckBuffer(apThread, newUsed);
    uint32_t oldUsed = apThread->Stack_uiSize;
    apThread->Stack_uiSize = newUsed;
    Block_14115af50* block = (Block_14115af50*)(apThread->Stack_pBuffer + oldUsed);
    if (block)
        new (block) Block_14115af50();
    CombatBehaviorFlyingAttack_LoadGame(apThread->Stack_pBuffer + apThread->uiStackPosition, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlyingAttack_LoadGame

// @f4 0x14115aff0  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGroundAttack_LoadGame {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Makes room for bytes (rounded up to 4) on top of the stack; returns where they start.  src: reasoned
    void* Allocate(uint32_t bytes)
    {
        uint32_t newSize = size + ((bytes + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return buffer + offset;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// A buffer a saved game is read from.  src: RTTI
class BGSLoadFormBuffer;

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_uint(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// A time in the combat code; it starts as never.  src: reasoned
struct CombatTime {
    CombatTime() : time(-FLT_MAX) {}

    float time;
};

// A pointer that starts empty.  src: reasoned
struct CombatPointer {
    CombatPointer() : object(0) {}

    void* object;
};

// How many ground attack behaviors exist.  src: reasoned (counted up by the constructor)
extern uint32_t CombatBehaviorTrackedFlightAction_uiActiveCount;

// A behavior that attacks from the ground.  src: RTTI (name); layout src: reasoned
// Counts the objects of a behavior type.  src: reasoned (the count goes up before the fields are set)
struct CombatBehaviorGroundAttackCounter {
    CombatBehaviorGroundAttackCounter() { ++CombatBehaviorTrackedFlightAction_uiActiveCount; }
};

class CombatBehaviorGroundAttack : public CombatBehaviorGroundAttackCounter {
public:
    CombatBehaviorGroundAttack() : time1(-FLT_MAX), time2(-FLT_MAX) {}

    // CombatBehaviorGroundAttack::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorGroundAttack_Enter();
    void Enter() { CombatBehaviorGroundAttack_Enter(); }
    // CombatBehaviorGroundAttack::LoadGame(BGSLoadFormBuffer*)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorGroundAttack_LoadGame(BGSLoadFormBuffer* buffer);
    void LoadGame(BGSLoadFormBuffer* buffer) { CombatBehaviorGroundAttack_LoadGame(buffer); }

    CombatPointer first;
    CombatPointer second;
    float time1;
    float time2;
};

// The part of a behavior tree node that keeps its behavior object on the thread's stack.  src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObjectBase {
public:
    void LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer);
};

// Loads the node: makes its behavior object on top of the thread's stack and lets it read its saved state.
// src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>::LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorGroundAttack))) CombatBehaviorGroundAttack;
    thread->GetObject<CombatBehaviorGroundAttack>()->LoadGame(buffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGroundAttack_LoadGame

// @f4 0x14115b0e0  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLand_LoadGame {
extern uint32_t CombatBehaviorTrackedFlightAction_CombatBehaviorLand_uiActiveCount;   // live behavior count

struct CombatBehaviorCounted
{
    CombatBehaviorCounted() throw() { ++CombatBehaviorTrackedFlightAction_CombatBehaviorLand_uiActiveCount; }
};

// src: RTTI (CombatBehaviorTreeNodeObjectBase<CombatBehaviorLand>, virtual slot 7)
class CombatPath;
class CombatDisableActionController;
class CombatBehaviorLand : public CombatBehaviorCounted
{
public:
    CombatBehaviorLand() throw() : target(0), path(0), distance(3.402823466e+38F) {}

    CombatPath* target;          // 0x00
    CombatDisableActionController* path;            // 0x08
    float distance;        // 0x10
};

struct CombatBehaviorThread
{
    char* Stack_pBuffer;            // 0x000
    uint32_t Stack_uiBufferSize;
    uint32_t Stack_uiSize;          // 0x00C
    char pad010[0x120 - 0x10];
    uint32_t uiStackPosition;        // 0x120
};

void CombatBehaviorStack_CheckBuffer(CombatBehaviorThread* stack, uint32_t size);
void CombatBehaviorLand_LoadGame(void* frame, void* argument);

// Pushes a new CombatBehaviorLand onto the behavior stack and continues with CombatBehaviorLand_LoadGame on the current frame.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorLand_LoadGame(void* node, CombatBehaviorThread* apThread, void* apLoadGameBuffer)
{
    uint32_t top = apThread->Stack_uiSize + sizeof(CombatBehaviorLand);
    CombatBehaviorStack_CheckBuffer(apThread, top);
    uint32_t offset = apThread->Stack_uiSize;
    apThread->Stack_uiSize = top;
    new (apThread->Stack_pBuffer + offset) CombatBehaviorLand;
    CombatBehaviorLand_LoadGame(apThread->Stack_pBuffer + apThread->uiStackPosition, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLand_LoadGame

// @f4 0x14115b150  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLandNearby_LoadGame {
void CombatBehaviorStack_CheckBuffer(void* object, int value);
void CombatBehaviorLand_LoadGame(void* pointer, void* context);

extern uint32_t CombatBehaviorTrackedFlightAction_CombatBehaviorLand_uiActiveCount;

struct Element
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint32_t unknown010;
};

struct CombatBehaviorThread
{
    uint8_t* Stack_pBuffer;
    uint8_t unknown008[4];
    uint32_t Stack_uiSize;
    uint8_t unknown010[0x110];
    uint32_t uiStackPosition;
};

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorLandNearby_LoadGame(void* context, CombatBehaviorThread* apThread, void* apLoadGameBuffer)
{
    uint32_t nextOffset = apThread->Stack_uiSize + 0x18;
    CombatBehaviorStack_CheckBuffer(apThread, nextOffset);
    uint32_t currentOffset = apThread->Stack_uiSize;
    apThread->Stack_uiSize = nextOffset;
    Element* element = (Element*)(apThread->Stack_pBuffer + currentOffset);
    if (element != nullptr)
    {
        ++CombatBehaviorTrackedFlightAction_CombatBehaviorLand_uiActiveCount;
        element->unknown010 = 0x7f7fffff;
        element->unknown000 = 0;
        element->unknown008 = 0;
    }
    CombatBehaviorLand_LoadGame(apThread->Stack_pBuffer + apThread->uiStackPosition, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLandNearby_LoadGame

// @f4 0x14115b1c0  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbit_LoadGame {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* self);
extern "C" void AITimer_LoadGame(void* self, void* other);

struct Cls {
    uint8_t unk00[0xc];
    uint32_t unk0c;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbit_LoadGame(Cls* self, void* apThread, void* apLoadGameBuffer)
{
    uint32_t ebx = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(apThread) + 0xc);
    void* rdi = apThread;
    void* rsi = apLoadGameBuffer;
    ebx += 0x10;
    CombatBehaviorStack_CheckBuffer(rdi, ebx);
    uint32_t ecx = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rdi) + 0xc);
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rdi) + 0xc) = ebx;
    uint8_t* rcx = reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(rdi)) + ecx;
    if (rcx != nullptr) {
        *reinterpret_cast<void**>(rcx) = nullptr;
        *reinterpret_cast<uint32_t*>(rcx + 8) = 0xff7fffffU;
        *reinterpret_cast<uint32_t*>(rcx + 0xc) = 0xff7fffffU;
    }
    uint32_t ebx2 = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rdi) + 0x120);
    void* rbx = reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(rdi)) + ebx2;
    void* rax = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(rsi);
    void* rcx2 = *reinterpret_cast<void**>(rbx);
    if (rcx2 != rax) {
        if (rax != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted*>(rax)->refCount);
        }
        *reinterpret_cast<void**>(rbx) = rax;
        if (rcx2 != nullptr) {
            long v = _InterlockedDecrement(&reinterpret_cast<RefCounted*>(rcx2)->refCount);
            if (v == 0) {
                void** vtbl = *reinterpret_cast<void***>(rcx2);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rcx2);
            }
        }
    }
    AITimer_LoadGame(reinterpret_cast<uint8_t*>(rbx) + 8, rsi);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbit_LoadGame

// @f4 0x14115b2e0  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPerchAttack_LoadGame {
struct CombatBehaviorThread;
void CombatBehaviorStack_CheckBuffer(CombatBehaviorThread* arena, uint32_t requiredSize);

struct CombatBehaviorThread
{
    uint8_t* Stack_pBuffer;
    uint32_t Stack_uiBufferSize;
    uint32_t Stack_uiSize;

    void* Reserve(uint32_t size)
    {
        const uint32_t newSize = Stack_uiSize + size;
        CombatBehaviorStack_CheckBuffer(this, newSize);
        const uint32_t offset = Stack_uiSize;
        Stack_uiSize = newSize;
        return Stack_pBuffer + offset;
    }

    void* GetPerchAttackState() const
    {
        const size_t perchAttackOffsetSlot = 0x120;
        const uint8_t* fields = reinterpret_cast<const uint8_t*>(this);
        return Stack_pBuffer + *reinterpret_cast<const uint32_t*>(fields + perchAttackOffsetSlot);
    }
};

struct PerchAttackData
{
    void* candidate;
    void* target;
    float candidateScore;
    float candidateDistance;
    float targetScore;
    float targetDistance;

    PerchAttackData() throw()
    {
        candidateScore = -FLT_MAX;
        candidateDistance = -FLT_MAX;
        memset(&candidate, 0, sizeof(candidate));
        targetScore = -FLT_MAX;
        targetDistance = -FLT_MAX;
        memset(&target, 0, sizeof(target));
    }
};

struct PerchAttackNode
{
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorPerchAttack_LoadGame(CombatBehaviorThread* arena, const void* context);
};

void CombatBehaviorPerchAttack_LoadGame(void* state, const void* context);

void PerchAttackNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorPerchAttack_LoadGame(CombatBehaviorThread* apThread, const void* apLoadGameBuffer)
{
    new (apThread->Reserve(sizeof(PerchAttackData))) PerchAttackData;
    CombatBehaviorPerchAttack_LoadGame(apThread->GetPerchAttackState(), apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPerchAttack_LoadGame

// @f4 0x14115b360  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorTakeoff_LoadGame {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorTakeoff_LoadGame(void* apArg1, void* apThread)
{
    int offset = *(int *)&((fields::CombatBehaviorThread *)apThread)->Stack_uiSize;
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apThread, offset);
    *(int *)&((fields::CombatBehaviorThread *)apThread)->Stack_uiSize = offset;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorTakeoff_LoadGame

// @f4 0x14115b3f0  game/ai/combat/CombatBehaviorFlowControl.inl:113
namespace ns_CombatBehaviorFallbackSelector_WeightedRandomChildSelector_SaveGame {
class BGSSaveFormBuffer
{
public:
    char pad00[8];
    uint8_t* Buffer;              // 0x08
    uint32_t iBufferSize;          // 0x10
    uint32_t iBufferPosition;              // 0x14
};

struct Entry
{
    char pad00[4];
    char base[4];               // 0x04
    uint32_t value;             // 0x08

    void CombatBehaviorFallbackSelector_WeightedRandomChildSelector_SaveGame(BGSSaveFormBuffer* writer);
};

void BGSSaveGameBuffer_ExpandBuffer(BGSSaveFormBuffer* writer, uint32_t newCapacity);
void WeightedRandomChildSelector_SaveGame(void* base, BGSSaveFormBuffer* writer);

// Serializes the embedded base, then appends the value dword.
void Entry::CombatBehaviorFallbackSelector_WeightedRandomChildSelector_SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    WeightedRandomChildSelector_SaveGame(base, apSaveGameBuffer);
    uint32_t v = value;
    uint32_t newSize = apSaveGameBuffer->iBufferPosition + 4;
    if (newSize > apSaveGameBuffer->iBufferSize)
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newSize);
    *(uint32_t*)(apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition) = v;
    apSaveGameBuffer->iBufferPosition = newSize;
}
}   // namespace ns_CombatBehaviorFallbackSelector_WeightedRandomChildSelector_SaveGame

// @f4 0x14115b450  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_WeightedRandomChildSelector {
extern "C" void WeightedRandomChildSelector_SaveGame(void* self, void* src);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

struct Cls {
    uint8_t unk00[0x08];
    void* data;
    uint32_t unk10;
    uint32_t size;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_SaveGame_WeightedRandomChildSelector(void* self, Cls* apThread, Cls* apSaveGameBuffer)
{
    uint32_t offset = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(apThread) + 0x120);
    uint8_t* base = static_cast<uint8_t*>(*reinterpret_cast<void**>(apThread)) + offset;
    WeightedRandomChildSelector_SaveGame(base + 4, apSaveGameBuffer);
    uint32_t value = *reinterpret_cast<uint32_t*>(base + 8);
    uint32_t newSize = apSaveGameBuffer->size + 4;
    if (newSize > apSaveGameBuffer->unk10) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newSize);
    }
    uint32_t pos = apSaveGameBuffer->size;
    *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(apSaveGameBuffer->data) + pos) = value;
    apSaveGameBuffer->size = newSize;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_WeightedRandomChildSelector

// @f4 0x14115b4b0  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorDiveBomb_SaveGame {
void CombatObjectT_Save_CombatObject(void* apA, void* apB);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorDiveBomb_SaveGame(void* apUnused, char* apThread, void* apSaveGameBuffer)
{
	CombatObjectT_Save_CombatObject(apSaveGameBuffer, *reinterpret_cast<void**>(*reinterpret_cast<char**>(apThread) + *reinterpret_cast<unsigned int*>(apThread + 0x120)));
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorDiveBomb_SaveGame

// @f4 0x14115b4d0  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlyingAttack_SaveGame {
// Table that holds a base pointer and a 32-bit element index at 0x120.
struct CombatBehaviorThread
{
    void* Stack_pBuffer;   // 0x000
    void* unk008;   // 0x008
    void* unk010;   // 0x010
    void* StackFrameArray_ExtendedBuffer_Core_Buffer;   // 0x018
    void* unk020;   // 0x020
    void* unk028;   // 0x028
    void* unk030;   // 0x030
    void* unk038;   // 0x038
    void* unk040;   // 0x040
    void* unk048;   // 0x048
    void* unk050;   // 0x050
    void* unk058;   // 0x058
    void* unk060;   // 0x060
    void* unk068;   // 0x068
    void* unk070;   // 0x070
    void* unk078;   // 0x078
    void* unk080;   // 0x080
    void* unk088;   // 0x088
    void* unk090;   // 0x090
    void* unk098;   // 0x098
    void* unk0a0;   // 0x0a0
    void* unk0a8;   // 0x0a8
    void* unk0b0;   // 0x0b0
    void* unk0b8;   // 0x0b8
    void* unk0c0;   // 0x0c0
    void* unk0c8;   // 0x0c8
    void* unk0d0;   // 0x0d0
    void* unk0d8;   // 0x0d8
    void* unk0e0;   // 0x0e0
    void* unk0e8;   // 0x0e8
    void* unk0f0;   // 0x0f0
    void* unk0f8;   // 0x0f8
    void* unk100;   // 0x100
    void* unk108;   // 0x108
    void* unk110;   // 0x110
    void* unk118;   // 0x118
    uint32_t uiStackPosition;   // 0x120
};

// Consumes one element of the table together with the caller's argument.
void CombatBehaviorFlyingAttack_SaveGame(void* element, void* arg);

// Resolves the source's element and forwards it.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlyingAttack_SaveGame(void* unused, CombatBehaviorThread* apThread, void* apSaveGameBuffer)
{
    CombatBehaviorFlyingAttack_SaveGame(static_cast<char*>(apThread->Stack_pBuffer) + apThread->uiStackPosition, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlyingAttack_SaveGame

// @f4 0x14115b4f0  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGroundAttack_SaveGame {
extern "C" void CombatObjectT_Save_CombatObject(void* self, void* value);
extern "C" void AITimer_SaveGame(void* self, void* value);

extern "C" void CombatBehaviorTreeNodeObjectBase_CombatBehaviorGroundAttack_SaveGame(uint8_t* self, uint8_t* apThread, void* apSaveGameBuffer)
{
    uint64_t offset = *reinterpret_cast<uint32_t*>(apThread + 0x120);
    uint8_t* base = reinterpret_cast<uint8_t*>(offset + *reinterpret_cast<uint64_t*>(apThread));
    void* value = *reinterpret_cast<void**>(base);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, value);
    void* value2 = *reinterpret_cast<void**>(base + 8);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, value2);
    AITimer_SaveGame(base + 0x10, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGroundAttack_SaveGame

// @f4 0x14115b540  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorHover_SaveGame {
struct SaveBuffer;
struct SavedObject;

// Saved timer state.
struct SavedTimer
{
    uint64_t data;
};

void CombatObjectT_Save_CombatObject(SaveBuffer* buffer, SavedObject* object);
void AITimer_SaveGame(SavedTimer* timer, SaveBuffer* buffer);

// Per-node data of the hover behavior.
struct HoverBehaviorData
{
    SavedObject* first;
    SavedObject* second;  // 0x08
    SavedTimer timer0;    // 0x10
    SavedTimer timer1;    // 0x18
};

// Behavior tree execution stack: node data lives at base + offset.
struct CombatBehaviorThread
{
    uint8_t* Stack_pBuffer;
    uint8_t pad08[0x118];
    uint32_t uiStackPosition;  // 0x120
};

// CombatBehaviorTreeNodeObjectBase<CombatBehaviorHover>.
struct HoverNodeObject
{
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorHover_SaveGame(CombatBehaviorThread* stack, SaveBuffer* buffer);
};

// Saves the node's data from the stack.
void HoverNodeObject::CombatBehaviorTreeNodeObjectBase_CombatBehaviorHover_SaveGame(CombatBehaviorThread* apThread, SaveBuffer* apSaveGameBuffer)
{
    HoverBehaviorData* data = (HoverBehaviorData*)(apThread->Stack_pBuffer + apThread->uiStackPosition);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, data->first);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, data->second);
    AITimer_SaveGame(&data->timer0, apSaveGameBuffer);
    AITimer_SaveGame(&data->timer1, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorHover_SaveGame

// @f4 0x14115b590  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLand_SaveGame {
// CombatBehaviorTreeNodeObjectBase_CombatBehaviorLand_SaveGame: writes a record of the owner's data block (at the offset the owner keeps at +0x120) to a byte writer:
// its two 8-byte values through CombatObjectT_Save_CombatObject, then its float, growing the writer (BGSSaveGameBuffer_ExpandBuffer) when it is full. The
// first argument is not used. The owner, the record and the writer are private stand-ins in own words.

struct BGSSaveFormBuffer
{
    void BGSSaveGameBuffer_ExpandBuffer(uint32_t size);   // makes room for the given size

    void WriteFloat(float value)
    {
        uint32_t newSize = iBufferPosition + sizeof(float);
        if (newSize > iBufferSize)
            BGSSaveGameBuffer_ExpandBuffer(newSize);
        *reinterpret_cast<float*>(Buffer + iBufferPosition) = value;
        iBufferPosition = newSize;
    }

    uint8_t unknown000[0x8];
    uint8_t* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

void CombatObjectT_Save_CombatObject(BGSSaveFormBuffer* writer, void* value);   // writes an 8-byte value

struct SavedRecord
{
    void* first;
    void* second;
    float value;
};

struct CombatBehaviorThread
{
    uint8_t* Stack_pBuffer;
    uint8_t unknown008[0x118];
    uint32_t uiStackPosition;
};

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorLand_SaveGame(void* context, CombatBehaviorThread* apThread, BGSSaveFormBuffer* apSaveGameBuffer)
{
    SavedRecord* record = reinterpret_cast<SavedRecord*>(apThread->Stack_pBuffer + apThread->uiStackPosition);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, record->first);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, record->second);
    apSaveGameBuffer->WriteFloat(record->value);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLand_SaveGame

// @f4 0x14115b600  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLandNearby_SaveGame {
// CombatBehaviorTreeNodeObjectBase_CombatBehaviorLandNearby_SaveGame: writes a record of the owner's data block (at the offset the owner keeps at +0x120) to a byte writer:
// its two 8-byte values through CombatObjectT_Save_CombatObject, then its float, growing the writer (BGSSaveGameBuffer_ExpandBuffer) when it is full. The
// first argument is not used. The owner, the record and the writer are private stand-ins in own words.

struct BGSSaveFormBuffer
{
    void BGSSaveGameBuffer_ExpandBuffer(uint32_t size);   // makes room for the given size

    void WriteFloat(float value)
    {
        uint32_t newSize = iBufferPosition + sizeof(float);
        if (newSize > iBufferSize)
            BGSSaveGameBuffer_ExpandBuffer(newSize);
        *reinterpret_cast<float*>(Buffer + iBufferPosition) = value;
        iBufferPosition = newSize;
    }

    uint8_t unknown000[0x8];
    uint8_t* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

void CombatObjectT_Save_CombatObject(BGSSaveFormBuffer* writer, void* value);   // writes an 8-byte value

struct SavedRecord
{
    void* first;
    void* second;
    float value;
};

struct CombatBehaviorThread
{
    uint8_t* Stack_pBuffer;
    uint8_t unknown008[0x118];
    uint32_t uiStackPosition;
};

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorLandNearby_SaveGame(void* context, CombatBehaviorThread* apThread, BGSSaveFormBuffer* apSaveGameBuffer)
{
    SavedRecord* record = reinterpret_cast<SavedRecord*>(apThread->Stack_pBuffer + apThread->uiStackPosition);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, record->first);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, record->second);
    apSaveGameBuffer->WriteFloat(record->value);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLandNearby_SaveGame

// @f4 0x14115b670  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbit_SaveGame {
struct ByteWriter;

struct CombatBehaviorThread
{
    char* Stack_pBuffer;                 // 0x00
    char pad08[0x118];
    uint32_t uiStackPosition;            // 0x120
};

struct Member
{
    void* ref;                  // 0x00
    char data[8];               // 0x08
};

void CombatObjectT_Save_CombatObject(ByteWriter* writer, void* ptr);
void AITimer_SaveGame(void* data, ByteWriter* writer);

class CombatBehaviorOrbit
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbit_SaveGame(CombatBehaviorThread* ctx, ByteWriter* writer);   // slot 6
};

void CombatBehaviorOrbit::CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbit_SaveGame(CombatBehaviorThread* apThread, ByteWriter* apSaveGameBuffer)
{
    Member* m = (Member*)(apThread->Stack_pBuffer + apThread->uiStackPosition);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, m->ref);
    AITimer_SaveGame(m->data, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbit_SaveGame

// @f4 0x14115b6b0  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbitDistant_SaveGame {
void CombatObjectT_Save_CombatObject(void* apA, void* apB);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbitDistant_SaveGame(void* apUnused, char* apThread, void* apSaveGameBuffer)
{
	CombatObjectT_Save_CombatObject(apSaveGameBuffer, *reinterpret_cast<void**>(*reinterpret_cast<char**>(apThread) + *reinterpret_cast<unsigned int*>(apThread + 0x120)));
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbitDistant_SaveGame

// @f4 0x14115b6d0  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPerchAttack_SaveGame {
// A save buffer for one form.  src: RTTI
class BGSSaveFormBuffer : public BGSSaveGameBuffer {
};

// src: RTTI (class key)

// class key unknown (no RTTI)
class AITimer {
public:
    // AITimer::SaveGame  // src: modding community (Buffout 4 PDB)
    void AITimer_SaveGame(BGSSaveGameBuffer* buffer);

    uint8_t data[0x8];  // src: reasoned (the gap to the next field)
};

// src: RTTI (class key)
class CombatObject;
// class key unknown (no RTTI)

// Saves and loads combat objects by id.  src: modding community (Buffout 4 PDB)
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT;

template <>
class CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
public:
    // CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Save  // src: modding community (Buffout 4 PDB)
    static void CombatObjectT_Save_CombatObject(BGSSaveGameBuffer* buffer, CombatObject* object);
};

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorPerchAttack {
public:
    CombatObject* combatObject00;
    CombatObject* combatObject08;
    AITimer aiTimer10;
    AITimer aiTimer18;
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer);
};

// Saves the current CombatBehaviorPerchAttack's state.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorPerchAttack>::SaveGame(CombatBehaviorThread* apThread, BGSSaveFormBuffer* apSaveGameBuffer)
{
    CombatBehaviorPerchAttack* object = apThread->GetObject<CombatBehaviorPerchAttack>();
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::CombatObjectT_Save_CombatObject(apSaveGameBuffer, object->combatObject00);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::CombatObjectT_Save_CombatObject(apSaveGameBuffer, object->combatObject08);
    object->aiTimer10.AITimer_SaveGame(apSaveGameBuffer);
    object->aiTimer18.AITimer_SaveGame(apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPerchAttack_SaveGame

// @f4 0x14115b720  game/ai/combat/CombatBehaviorTreeNode.inl:59
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorTakeoff_SaveGame()
{
}

// @f4 0x14115b730  bscore/BSTArray.inl:1300
struct PointerArray {
    void* unk00;
    void** data;
};

void BSTArray_Swap_BSPointerHandleSmartPointer(PointerArray* array, uint32_t firstIndex, uint32_t secondIndex)
{
    void** items = array->data;

    void** firstSlot = &items[firstIndex];
    void** secondSlot = &items[secondIndex];

    void* firstValue = *firstSlot;
    void* secondValue = *secondSlot;

    *firstSlot = secondValue;
    *secondSlot = firstValue;
}

// @f4 0x14115b750  bscore/BSTArray.inl:1300
extern "C" void BSTArrayInternal_SwapElements(void* dest, void* src, void* tmp, uint32_t size);

extern "C" void BSTArray_NiPoint3_BSScrapArrayAllocator_Swap(void* self, uint32_t destIndex, uint32_t srcIndex)
{
    uint8_t* base = *reinterpret_cast<uint8_t**>(reinterpret_cast<uint8_t*>(self) + 8);
    uint8_t tmp[12];
    uint8_t* src = base + static_cast<uint64_t>(srcIndex) * 12;
    uint8_t* dest = base + static_cast<uint64_t>(destIndex) * 12;
    BSTArrayInternal_SwapElements(dest, src, tmp, 12);
}

// @f4 0x14115b7a0  game/ai/combat/CombatBehaviorFlowControl.inl:97
namespace ns_CombatBehaviorFallbackSelector_WeightedRandomChildSelector_Update {
struct ThreadCtx
{
    char pad[0x148];
    int mode;           // 0x148
};

extern __declspec(thread) ThreadCtx* CombatBehaviorController_pCurrentThread;

struct Object;

void CombatBehaviorThread_Ascend(ThreadCtx* context);
void CombatBehaviorThread_SetFailed(ThreadCtx* context, uint32_t flag);
void CombatBehaviorFallbackSelector_WeightedRandomChildSelector_Enter(Object* object);

void CombatBehaviorFallbackSelector_WeightedRandomChildSelector_Update(Object* object)
{
    ThreadCtx* context = CombatBehaviorController_pCurrentThread;
    if (context->mode != 1)
    {
        CombatBehaviorThread_Ascend(context);
    }
    else
    {
        CombatBehaviorThread_SetFailed(context, 0);
        CombatBehaviorFallbackSelector_WeightedRandomChildSelector_Enter(object);
    }
}
}   // namespace ns_CombatBehaviorFallbackSelector_WeightedRandomChildSelector_Update

// @f4 0x14115b7f0  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_WeightedRandomChildSelector {
// CombatBehaviorTreeNodeObjectBase_Update_WeightedRandomChildSelector: looks at the record at a byte buffer's current offset: when the thread's current context is in state
// 1 it runs CombatBehaviorThread_SetFailed on the context and hands the record to CombatBehaviorFallbackSelector_WeightedRandomChildSelector_Enter, otherwise it runs CombatBehaviorThread_Ascend on
// the context. The context is a thread-local placeholder global; the buffer, the context and the caller are private
// stand-ins in own words.

struct ThreadContext
{
    uint8_t unknown000[0x148];
    int32_t state;
};

extern __declspec(thread) ThreadContext* CombatBehaviorController_pCurrentThread;

struct CombatBehaviorThread
{
    uint8_t* Stack_pBuffer;
    uint8_t unknown008[0x118];
    uint32_t uiStackPosition;
};

void CombatBehaviorThread_SetFailed(ThreadContext* context, bool flag);
void CombatBehaviorThread_Ascend(ThreadContext* context);
void CombatBehaviorFallbackSelector_WeightedRandomChildSelector_Enter(void* record);

struct RecordVisitor
{
    void CombatBehaviorTreeNodeObjectBase_Update_WeightedRandomChildSelector(CombatBehaviorThread* buffer);
};

void RecordVisitor::CombatBehaviorTreeNodeObjectBase_Update_WeightedRandomChildSelector(CombatBehaviorThread* apThread)
{
    void* record = apThread->Stack_pBuffer + apThread->uiStackPosition;
    ThreadContext* context = CombatBehaviorController_pCurrentThread;
    if (context->state != 1)
    {
        CombatBehaviorThread_Ascend(context);
    }
    else
    {
        CombatBehaviorThread_SetFailed(context, false);
        CombatBehaviorFallbackSelector_WeightedRandomChildSelector_Enter(record);
    }
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_WeightedRandomChildSelector

// @f4 0x14115b850  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorDiveBomb_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorDiveBomb_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorDiveBomb_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorDiveBomb_Update(BehaviorThread* apThread)
{
    CombatBehaviorDiveBomb_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorDiveBomb_Update

// @f4 0x14115b860  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlyingAttack_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorFlyingAttack_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlyingAttack_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlyingAttack_Update(BehaviorThread* apThread)
{
    CombatBehaviorFlyingAttack_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlyingAttack_Update

// @f4 0x14115b870  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGroundAttack_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorGroundAttack_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorGroundAttack_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorGroundAttack_Update(BehaviorThread* apThread)
{
    CombatBehaviorGroundAttack_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGroundAttack_Update

// @f4 0x14115b880  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorHover_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorHover_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorHover_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorHover_Update(BehaviorThread* apThread)
{
    CombatBehaviorHover_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorHover_Update

// @f4 0x14115b890  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLand_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorLand_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorLand_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorLand_Update(BehaviorThread* apThread)
{
    CombatBehaviorLand_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLand_Update

// @f4 0x14115b8a0  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLandNearby_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorLand_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorLandNearby_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorLandNearby_Update(BehaviorThread* apThread)
{
    CombatBehaviorLand_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLandNearby_Update

// @f4 0x14115b8b0  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbit_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorOrbit_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbit_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbit_Update(BehaviorThread* apThread)
{
    CombatBehaviorOrbit_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbit_Update

// @f4 0x14115b8c0  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbitDistant_Update {
class CombatBehaviorPursueTarget {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Update();

    uint8_t unknown08[0xc];
    uint32_t state;
};

// The behavior thread's node-object storage: each running node's object lives at an offset from the base.
struct CombatBehaviorThread {
    char* objectBase;
    uint8_t unknown008[0x118];
    uint32_t objectOffset;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread; // current combat behavior thread

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

class CombatBehaviorPursueTargetNode {
public:
    void UpdateObject(CombatBehaviorThread* thread);
};

// src: RTTI (CombatBehaviorTreeNodeObjectBase<CombatBehaviorPursueTarget> vtable slot 4); reasoned name
void CombatBehaviorPursueTargetNode::UpdateObject(CombatBehaviorThread* apThread)
{
    CombatBehaviorPursueTarget** slot =
        reinterpret_cast<CombatBehaviorPursueTarget**>(apThread->objectBase + apThread->objectOffset);
    (*slot)->Update();
    if ((*slot)->state - 1 > 3)
        CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbitDistant_Update

// @f4 0x14115b920  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPerchAttack_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorPerchAttack_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorPerchAttack_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorPerchAttack_Update(BehaviorThread* apThread)
{
    CombatBehaviorPerchAttack_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPerchAttack_Update

// @f4 0x14115b930  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorTakeoff_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorTakeoff_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorTakeoff_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorTakeoff_Update(BehaviorThread* apThread)
{
    CombatBehaviorTakeoff_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorTakeoff_Update

// @f4 0x14115b940  game/ai/combat/CombatBehaviorFlight.cpp:142
namespace ns_DiveBombPathController_Update {
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long refCount;

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

class TESObjectREFR
{
public:
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    BSHandleRefObject handleRefObject;  // 20
};

struct RefPointer
{
    TESObjectREFR* object;
    uint64_t unk08;
};

void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const uint32_t& handle, RefPointer& out);

// src: PDB 1.10.155
class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* from, const TESObjectREFR* to);
};

extern float fCombatDiveBombSlowDownDistance_uValue_str;

class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void Unk08();
    virtual void Unk09();
    virtual void GetPathDistance();
    virtual void CheckFinalPathSegment();
    virtual void CalculatePathLocation();
    virtual void Unk13();
    virtual void SetState(uint32_t state);

    uint64_t unk08;
    uint32_t actorHandle;   // 10
};

// src: PDB 1.10.155
class DiveBombPathController
{
public:
    virtual ~DiveBombPathController();

    uint64_t unk08;
    uint64_t spNextController_m_pObject;
    uint32_t targetHandle;  // 18

    virtual void Update(CombatPath* path);
};

// src: PDB 1.10.155
void DiveBombPathController::Update(CombatPath* path)
{
    uint32_t actorHandle = path->actorHandle;
    RefPointer spactor;
    spactor.object = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(actorHandle, spactor);
    uint32_t target = targetHandle;
    RefPointer sptarget;
    sptarget.object = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(target, sptarget);
    TESObjectREFR* actorObject = spactor.object;
    TESObjectREFR* targetObject = sptarget.object;
    if (actorObject && targetObject)
    {
        uint32_t state = 5;
        float distance = CombatUtilities::CalculateDistanceSquared(actorObject, targetObject);
        if (fCombatDiveBombSlowDownDistance_uValue_str * fCombatDiveBombSlowDownDistance_uValue_str > distance)
            state = 1;
        path->SetState(state);
    }
    if (targetObject)
    {
        targetObject->handleRefObject.DecRefHandle();
        actorObject = spactor.object;
    }
    if (actorObject)
        actorObject->handleRefObject.DecRefHandle();
}
}   // namespace ns_DiveBombPathController_Update

// @f4 0x14115ba30  game/ai/combat/CombatBehaviorFlowControl.inl:65
namespace ns_CombatBehaviorChildSelector_WeightedRandomChildSelector_Validate {
bool CombatBehaviorNode_Validate(void* apThis);
bool WeightedRandomChildSelector_Validate(void* apThis);

bool CombatBehaviorChildSelector_WeightedRandomChildSelector_Validate(void* apNode)
{
	bool bA = CombatBehaviorNode_Validate(apNode);
	if (!WeightedRandomChildSelector_Validate(apNode))
		bA = false;
	return bA;
}
}   // namespace ns_CombatBehaviorChildSelector_WeightedRandomChildSelector_Validate

// @f4 0x14115ba70  game/ai/combat/CombatBehaviorFlowControl.h:73
namespace ns_CombatBehaviorFallbackSelector_WeightedRandomChildSelector_Validate {
bool CombatBehaviorNode_Validate(void* apThis);
bool WeightedRandomChildSelector_Validate(void* apThis);

bool CombatBehaviorFallbackSelector_WeightedRandomChildSelector_Validate(void* apNode)
{
	bool bA = CombatBehaviorNode_Validate(apNode);
	if (!WeightedRandomChildSelector_Validate(apNode))
		bA = false;
	return bA;
}
}   // namespace ns_CombatBehaviorFallbackSelector_WeightedRandomChildSelector_Validate

// @f4 0x14115bab0  game/ai/combat/CombatBehaviorTreeNode.inl:231
namespace ns_CombatBehaviorTreeConditionalNode_Validate_FLY_STATE {

struct Object {
    uint64_t unk00;  // 00

    bool CombatBehaviorTreeConditionalNode_Validate_FLY_STATE(const CombatBehaviorTreeNode* a_other);
};

bool Object::CombatBehaviorTreeConditionalNode_Validate_FLY_STATE(const CombatBehaviorTreeNode* apNode)
{
    return apNode->uiChildCount == 1;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Validate_FLY_STATE

// @f4 0x14115bac0  game/ai/combat/CombatBehaviorTreeNode.inl:231
namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorUnaryExpression_CombatBehaviorFunc2 {

struct Object
{
    bool CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorUnaryExpression_CombatBehaviorFunc2(const CombatBehaviorTreeNode* other) const;
};

// Whether the other object is in state 1.
bool Object::CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorUnaryExpression_CombatBehaviorFunc2(const CombatBehaviorTreeNode* apNode) const
{
    return apNode->uiChildCount == 1;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorUnaryExpression_CombatBehaviorFunc2

// @f4 0x14115bad0  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_WeightedRandomChildSelector {
// CombatBehaviorTreeNodeObjectBase_Validate_WeightedRandomChildSelector: a filter's test of an object: true when both CombatBehaviorNode_Validate and WeightedRandomChildSelector_Validate accept it (both are
// always asked). The filter's own fields are not used. The filter and the object are private stand-ins in own words.

struct TestedObject;

bool CombatBehaviorNode_Validate(TestedObject* object);
bool WeightedRandomChildSelector_Validate(TestedObject* object);

struct ObjectFilter
{
    bool CombatBehaviorTreeNodeObjectBase_Validate_WeightedRandomChildSelector(TestedObject* object);
};

bool ObjectFilter::CombatBehaviorTreeNodeObjectBase_Validate_WeightedRandomChildSelector(TestedObject* apNode)
{
    bool accepted = CombatBehaviorNode_Validate(apNode);
    if (!WeightedRandomChildSelector_Validate(apNode))
        accepted = false;
    return accepted;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_WeightedRandomChildSelector

// @f4 0x14115bb10  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorDiveBomb_Validate {
class CombatBehaviorDiveBomb;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorDiveBomb>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorDiveBomb_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorDiveBomb>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorDiveBomb_Validate

// @f4 0x14115bb20  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlyingAttack_Validate {
class CombatBehaviorFlyingAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlyingAttack>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlyingAttack_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlyingAttack>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlyingAttack_Validate

// @f4 0x14115bb30  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGroundAttack_Validate {
class CombatBehaviorGroundAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorGroundAttack_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGroundAttack_Validate

// @f4 0x14115bb40  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorHover_Validate {
class CombatBehaviorHover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorHover>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorHover_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorHover>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorHover_Validate

// @f4 0x14115bb50  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLand_Validate {
class CombatBehaviorLand;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorLand>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorLand_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorLand>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLand_Validate

// @f4 0x14115bb60  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLandNearby_Validate {
class CombatBehaviorLandNearby;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorLandNearby>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorLandNearby_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorLandNearby>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLandNearby_Validate

// @f4 0x14115bb70  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbit_Validate {
class CombatBehaviorOrbit;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbit>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbit_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbit>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbit_Validate

// @f4 0x14115bb80  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbitDistant_Validate {
class CombatBehaviorOrbitDistant;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbitDistant>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbitDistant_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbitDistant>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbitDistant_Validate

// @f4 0x14115bb90  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPerchAttack_Validate {
class CombatBehaviorPerchAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorPerchAttack>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorPerchAttack_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPerchAttack>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPerchAttack_Validate

// @f4 0x14115bba0  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorTakeoff_Validate {
class CombatBehaviorTakeoff;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorTakeoff>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorTakeoff_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorTakeoff>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorTakeoff_Validate

// @f4 0x142abde10  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorFlight {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorFlight();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorFlight() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorFlight);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorFlight

// @f4 0x142abde40  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorFlight()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142abde50  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorFlight {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorFlight();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorFlight()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorFlight);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorFlight

// @f4 0x142abde60  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_CombatBehaviorFlight {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_CombatBehaviorFlight();

void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_CombatBehaviorFlight()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_CombatBehaviorFlight);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_CombatBehaviorFlight

// @f4 0x142abde70  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorFlight {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorFlight();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorFlight()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorFlight);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorFlight

// @f4 0x142abde80  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorFlight {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorFlight();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorFlight()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorFlight);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorFlight

// @f4 0x142abde90  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_CombatBehaviorFlight();

void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_CombatBehaviorFlight()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_CombatBehaviorFlight);
}

// @f4 0x142abdea0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorFlight {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorFlight();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorFlight()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorFlight);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorFlight

// @f4 0x142abdeb0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_CombatBehaviorFlight {
extern float DEG_1_CombatBehaviorFlight;
extern float DEG_15_CombatBehaviorFlight;

// Derives one global setting from another at startup.
void init_DEG_15_CombatBehaviorFlight()
{
    DEG_15_CombatBehaviorFlight = DEG_1_CombatBehaviorFlight * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatBehaviorFlight

// @f4 0x142abded0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CombatBehaviorFlight {
extern float DEG_TO_RAD_CombatBehaviorFlight;
extern float DEG_1_CombatBehaviorFlight;

void init_DEG_1_CombatBehaviorFlight()
{
    DEG_1_CombatBehaviorFlight = DEG_TO_RAD_CombatBehaviorFlight;
}
}   // namespace ns_init_DEG_1_CombatBehaviorFlight

// @f4 0x142abdef0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatBehaviorFlight[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorFlight()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatBehaviorFlight, 0);
}

// @f4 0x142abdf00  game/ai/combat/CombatBehaviorFlight.cpp:115
namespace ns_init_FlightTree {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeFlight {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeFlight FlightTree;
// vtable of CombatBehaviorTreeFlight (src: RTTI)
extern const void* const CombatBehaviorTreeFlight_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void atexit_FlightTree();
int atexit_atonexit(void (*func)());

// src: RTTI + STRING "Flight": dynamic initializer of the global CombatBehaviorTreeFlight
void InitCombatBehaviorTreeFlight()
{
    CombatBehaviorTree_ctor(&FlightTree, "Flight");
    FlightTree.vtable = CombatBehaviorTreeFlight_vftable;
    atexit_atonexit(atexit_FlightTree);
}
}   // namespace ns_init_FlightTree

// @f4 0x142abdf40  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorFlight {
extern float fHk2BSScaleSC_CombatBehaviorFlight;
extern float fBS2HkScaleSC_CombatBehaviorFlight;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatBehaviorFlight()
{
    fBS2HkScaleSC_CombatBehaviorFlight = 1.0f / fHk2BSScaleSC_CombatBehaviorFlight;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorFlight

// @f4 0x142abdf60  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorFlight {
extern float DEG_15_CombatBehaviorFlight;
extern float fMaxAngleToConsiderForwardC_CombatBehaviorFlight;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorFlight()
{
    fMaxAngleToConsiderForwardC_CombatBehaviorFlight = DEG_15_CombatBehaviorFlight;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorFlight

// @f4 0x142abdf80  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatBehaviorFlight {
extern float DEG_15_CombatBehaviorFlight;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatBehaviorFlight;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatBehaviorFlight()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatBehaviorFlight = DEG_15_CombatBehaviorFlight;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatBehaviorFlight

// @f4 0x142abdfa0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorFlight {
extern float DEG_1_CombatBehaviorFlight;
extern float fSmallAngleS_CombatBehaviorFlight;

void init_Movement_Constants_fSmallAngleS_CombatBehaviorFlight()
{
    fSmallAngleS_CombatBehaviorFlight = DEG_1_CombatBehaviorFlight;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorFlight

// @f4 0x142abdfc0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorFlight {
extern float DEG_1_CombatBehaviorFlight;
extern float fSmallAngleSpeedS_CombatBehaviorFlight;

void init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorFlight()
{
    fSmallAngleSpeedS_CombatBehaviorFlight = DEG_1_CombatBehaviorFlight;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorFlight

// @f4 0x142abdfe0  game/ai/combat/CombatBehaviorFlight.cpp:165
namespace ns_init_registerDiveBombPathController {
struct GlobalObject;
extern GlobalObject registerDiveBombPathController;
void AutoRegisterCombatObject_DiveBombPathController_ctor(GlobalObject* object);
void atexit_registerDiveBombPathController();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerDiveBombPathController()
{
    AutoRegisterCombatObject_DiveBombPathController_ctor(&registerDiveBombPathController);
    return atexit_atonexit(atexit_registerDiveBombPathController);
}
}   // namespace ns_init_registerDiveBombPathController

// @f4 0x142abe000  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorFlight {
extern float fBS2HkScaleSC_CombatBehaviorFlight;
extern float vBS2HkScaleSC_CombatBehaviorFlight;
extern float vBS2HkScaleSC_m128_f32_1_CombatBehaviorFlight;
extern float vBS2HkScaleSC_m128_f32_2_CombatBehaviorFlight;

void init_bhkConvert_vBS2HkScaleSC_CombatBehaviorFlight()
{
	vBS2HkScaleSC_CombatBehaviorFlight = fBS2HkScaleSC_CombatBehaviorFlight;
	vBS2HkScaleSC_m128_f32_1_CombatBehaviorFlight = fBS2HkScaleSC_CombatBehaviorFlight;
	vBS2HkScaleSC_m128_f32_2_CombatBehaviorFlight = fBS2HkScaleSC_CombatBehaviorFlight;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorFlight

// @f4 0x142abe030  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorFlight {
extern float fHk2BSScaleSC_CombatBehaviorFlight;
extern float vHk2BSScaleSC_CombatBehaviorFlight;
extern float vHk2BSScaleSC_m128_f32_1_CombatBehaviorFlight;
extern float vHk2BSScaleSC_m128_f32_2_CombatBehaviorFlight;

void init_bhkConvert_vHk2BSScaleSC_CombatBehaviorFlight()
{
	vHk2BSScaleSC_CombatBehaviorFlight = fHk2BSScaleSC_CombatBehaviorFlight;
	vHk2BSScaleSC_m128_f32_1_CombatBehaviorFlight = fHk2BSScaleSC_CombatBehaviorFlight;
	vHk2BSScaleSC_m128_f32_2_CombatBehaviorFlight = fHk2BSScaleSC_CombatBehaviorFlight;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorFlight

// @f4 0x142bec660
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorFlight {
// src: modding community (handle reference count: low 10 bits count references)
struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();

    volatile long refCount; // 0x08
};

// One entry of the handle table.
struct HandleEntry
{
    ~HandleEntry()
    {
        BSHandleRefObject* released = object;
        if (released && ((_InterlockedExchangeAdd(&released->refCount, -1) - 1) & 0x3FF) == 0)
        {
            released->DeleteThis();
        }
    }

    BSHandleRefObject* object; // 0x00
    uint64_t           unk08;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// Static destructor: releases every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorFlight()
{
    int32_t i = 0x1FFFFF;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    do
    {
        --entry;
        entry->~HandleEntry();
    } while (--i >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorFlight

// @f4 0x142bec6c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorFlight {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorFlight()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorFlight

// @f4 0x142bec6d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_CombatBehaviorFlight {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_CombatBehaviorFlight()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_CombatBehaviorFlight

// @f4 0x142bec6e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorFlight {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorFlight()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorFlight

// @f4 0x142bec6f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorFlight {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorFlight()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorFlight

// @f4 0x142bec700
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_CombatBehaviorFlight {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_CombatBehaviorFlight()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_CombatBehaviorFlight

// @f4 0x142bec710
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorFlight {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorFlight()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorFlight

// @f4 0x142bec720
namespace ns_atexit_FlightTree {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FlightTree;
void CombatBehaviorTree_dtor(void *object);

void atexit_FlightTree() { CombatBehaviorTree_dtor(&FlightTree); }
}   // namespace ns_atexit_FlightTree

// @f4 0x142bec730
namespace ns_atexit_registerDiveBombPathController {
extern void* IBSTCreator_CombatObjectBase_vftable[]; // ??_7?$IBSTCreator@VCombatObjectBase@@@@6B@

// src: RTTI (IBSTCreator<CombatObjectBase>: only the vtable)
struct IBSTCreator_CombatObjectBase
{
    void** vtable;
};

extern IBSTCreator_CombatObjectBase registerDiveBombPathController; // the creator object

// Static initialiser of the CombatObjectBase creator: installs its vtable.
void atexit_registerDiveBombPathController()
{
    registerDiveBombPathController.vtable = IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerDiveBombPathController

// @f4 0x142bec740
namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_FLY_STATE {
// src: reasoned name (thin dispatch thunk: passes a static object's address
// to a start-up routine and lets it return straight to the caller)
extern unsigned char CombatBehaviorTreeConditionalNode_type_FLY_STATE[];
void BSFixedString_dtor(void* object);

void atexit_CombatBehaviorTreeConditionalNode_type_FLY_STATE()
{
    BSFixedString_dtor(CombatBehaviorTreeConditionalNode_type_FLY_STATE);
}
}   // namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_FLY_STATE

// @f4 0x142bec750
namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorUnaryExpression_CombatBehaviorFunc2 {
// src: reasoned name (thin dispatch thunk: passes a static object's address
// to a start-up routine and lets it return straight to the caller)
void BSFixedString_dtor(void*);
extern unsigned char CombatBehaviorTreeConditionalNode_type_CombatBehaviorUnaryExpression_CombatBehaviorFunc2;

void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorUnaryExpression_CombatBehaviorFunc2()
{
    BSFixedString_dtor(&CombatBehaviorTreeConditionalNode_type_CombatBehaviorUnaryExpression_CombatBehaviorFunc2);
}
}   // namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorUnaryExpression_CombatBehaviorFunc2

// @f4 0x142bec760
namespace ns_atexit_CombatBehaviorTreeNodeCondition_type {
void BSFixedString_dtor(void* object);
extern char CombatBehaviorTreeNodeCondition_type;

void atexit_CombatBehaviorTreeNodeCondition_type()
{
    BSFixedString_dtor(&CombatBehaviorTreeNodeCondition_type);
}
}   // namespace ns_atexit_CombatBehaviorTreeNodeCondition_type

// @f4 0x142bec770
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_WeightedRandomChildSelector {
void BSFixedString_dtor(void* object);
extern char CombatBehaviorTreeNodeObjectBase_type_WeightedRandomChildSelector;

void atexit_CombatBehaviorTreeNodeObjectBase_type_WeightedRandomChildSelector()
{
    BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_WeightedRandomChildSelector);
}
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_WeightedRandomChildSelector

// @f4 0x142bec780
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDiveBomb {
void BSFixedString_dtor(void* object);
extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDiveBomb;

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDiveBomb()
{
    BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDiveBomb);
}
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDiveBomb

// @f4 0x142bec790
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlyingAttack {
extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlyingAttack;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlyingAttack() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlyingAttack); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlyingAttack

// @f4 0x142bec7a0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGroundAttack {
void BSFixedString_dtor(void* object);
extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGroundAttack;

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGroundAttack()
{
    BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGroundAttack);
}
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGroundAttack

// @f4 0x142bec7b0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorHover {
void BSFixedString_dtor(void* object);
extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorHover_GetClassType_type;

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorHover()
{
    BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_CombatBehaviorHover_GetClassType_type);
}
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorHover

// @f4 0x142bec7c0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLand {
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorLand_GetClassType_type[];
void BSFixedString_dtor(void*);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLand()
{
    BSFixedString_dtor(CombatBehaviorTreeNodeObjectBase_CombatBehaviorLand_GetClassType_type);
}
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLand

// @f4 0x142bec7d0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLandNearby {
void BSFixedString_dtor(void* object);
extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLandNearby;

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLandNearby()
{
    BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLandNearby);
}
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLandNearby

// @f4 0x142bec7e0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorOrbit {
void BSFixedString_dtor(void* object);
extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbit_GetClassType_type;

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorOrbit()
{
    BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_CombatBehaviorOrbit_GetClassType_type);
}
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorOrbit

// @f4 0x142bec7f0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorOrbitDistant {
void BSFixedString_dtor(void* object);
extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorOrbitDistant;

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorOrbitDistant()
{
    BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorOrbitDistant);
}
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorOrbitDistant

// @f4 0x142bec800
void BSFixedString_dtor(void* object);
extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorPerchAttack;

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorPerchAttack()
{
    BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorPerchAttack);
}

// @f4 0x142bec810
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorTakeoff {
void BSFixedString_dtor(void* object);
extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorTakeoff_GetClassType_type;

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorTakeoff()
{
    BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_CombatBehaviorTakeoff_GetClassType_type);
}
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorTakeoff

// @f4 0x142bec820
namespace ns_atexit_CombatBehaviorTreeValueNode_type_uint_CombatBehaviorFlight {
void BSFixedString_dtor(void* object);
extern char CombatBehaviorTreeValueNode_unsigned_int_GetClassType_type;

void atexit_CombatBehaviorTreeValueNode_type_uint_CombatBehaviorFlight()
{
    BSFixedString_dtor(&CombatBehaviorTreeValueNode_unsigned_int_GetClassType_type);
}
}   // namespace ns_atexit_CombatBehaviorTreeValueNode_type_uint_CombatBehaviorFlight

// @f4 0x142bec830
namespace ns_atexit_CombatBehaviorTreeValueNode_type_float_CombatBehaviorFlight {
void BSFixedString_dtor(void* object);
extern char CombatBehaviorTreeValueNode_float_GetClassType_type;

void atexit_CombatBehaviorTreeValueNode_type_float_CombatBehaviorFlight()
{
    BSFixedString_dtor(&CombatBehaviorTreeValueNode_float_GetClassType_type);
}
}   // namespace ns_atexit_CombatBehaviorTreeValueNode_type_float_CombatBehaviorFlight
