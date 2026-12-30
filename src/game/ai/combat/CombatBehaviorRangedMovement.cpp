// Functions of game/ai/combat/CombatBehaviorRangedMovement in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <float.h>
#include <stdint.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <cstdint>
#include "ActorState.h"
#include "NiObject.h"
#include <windows.h>
#include <emmintrin.h>
#include "shared/BGSSaveGameBuffer.h"
#include "shared/BehaviorThread.h"
#include "shared/Blob.h"
#include "shared/ChildLink.h"
#include "shared/CombatBehaviorAction.h"
#include "shared/CombatBehaviorStackFrame.h"
#include "shared/DispatchObject.h"
#include "shared/EntryManager.h"
#include "shared/FixedString.h"
#include "shared/HandleOwner.h"
#include "shared/LocationPoint.h"
#include "shared/ManagedObject.h"
#include "shared/Member28_Object.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/Params.h"
#include "shared/PathSource.h"
#include "shared/PopStackObject.h"
#include "shared/RefCounted.h"
#include "NiPointer.h"
#include "Actor.h"
#include "AITimer.h"
#include "shared/CombatBehaviorStack.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "shared/CombatBehaviorExpression.h"
#include "shared/CombatState.h"
#include "fields/CombatBehaviorThread.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "types/CombatBehaviorTreeNode.h"
#include "types/CombatBehavior.h"
#include "types/CombatBehaviorContextRangedMovement.h"
#include "types/CombatBehaviorMovementIdle.h"
#include "types/BGSLoadFormBuffer.h"
#include "enums/BSContainer.h"

// @f4 0x14118b020  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* CombatBehaviorRangedMovement_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x14118b040  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool CombatBehaviorRangedMovement_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::CombatBehaviorRangedMovement_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x14118b080  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* CombatBehaviorRangedMovement_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x14118b090  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorRangedMovement_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorRangedMovement_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorRangedMovement_lambda_3917b636_operator_call

// @f4 0x14118b0e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorRangedMovement_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool CombatBehaviorRangedMovement_lambda_4b841932_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_CombatBehaviorRangedMovement_lambda_4b841932_operator_call

// @f4 0x14118b130  game/ai/combat/CombatBehaviorRangedMovement.cpp:159
namespace ns_CombatBehaviorContextRangedMovement_ctor {
struct CombatBehaviorContextRangedMovement
{
	unsigned __int64 spAimController;
};
void CombatStaticBlackboard_ctor_CombatBehaviorContextRangedMovement(CombatBehaviorContextRangedMovement* apThis);

CombatBehaviorContextRangedMovement* CombatBehaviorContextRangedMovement_ctor(CombatBehaviorContextRangedMovement* apThis)
{
	CombatStaticBlackboard_ctor_CombatBehaviorContextRangedMovement(apThis);
	apThis->spAimController = 0;
	return apThis;
}
}   // namespace ns_CombatBehaviorContextRangedMovement_ctor

// @f4 0x14118b160  game/ai/combat/CombatBehaviorRangedMovement.cpp:164
namespace ns_CombatBehaviorContextRangedMovement_dtor {
class CombatTrackTargetAimController {
public:
    virtual void V00();
    virtual void DeleteThis();
    int32_t m_uiRefCount;
};

class Listener {
public:
    virtual void V00();
    virtual void GetObjectSize();
    virtual void V02();
    virtual void V03();
    virtual void Apply(void* target);

    uint64_t Name_pData;
    uint32_t offset;
};

struct SingletonArray {
    Listener** data;
    uint64_t capacity;
    uint32_t size;
};

SingletonArray* GetSingletonArray();

class CombatBehaviorContextRangedMovement {
public:
    CombatTrackTargetAimController* owner;
    ~CombatBehaviorContextRangedMovement();
};

// src: PC_PDB_2019 0x14118b160
CombatBehaviorContextRangedMovement::~CombatBehaviorContextRangedMovement()
{
    CombatBehaviorContextRangedMovement* self = this;
    CombatTrackTargetAimController* old = self->owner;
    if (old) {
        uint32_t remaining = _InterlockedDecrement((long*)&old->m_uiRefCount);
        if (remaining == 0)
            old->DeleteThis();
    }
    SingletonArray* array = GetSingletonArray();
    uint32_t count = array->size;
    if (count) {
        uint32_t i = 0;
        while (i < array->size) {
            {
                Listener* l = array->data[i];
                l->Apply((uint8_t*)self + l->offset);
                ++i;
            }
        }
    }
}
}   // namespace ns_CombatBehaviorContextRangedMovement_dtor

// @f4 0x14118b510  game/ai/combat/CombatBehaviorRangedMovement.cpp:209
namespace ns_CombatBehaviorContextRangedMovement_SaveGame {
struct CombatBehaviorContextRangedMovement;

struct CombatBehaviorContextRangedMovement
{
	unsigned __int64 spAimController;
    void SaveGame(unsigned __int64 auiArg1);
};

void CombatStaticBlackboard_SaveGame_CombatBehaviorContextRangedMovement();
void CombatObjectT_Save_CombatObject(unsigned __int64, unsigned __int64);

void CombatBehaviorContextRangedMovement::SaveGame(unsigned __int64 apSaveGameBuffer)
{
	CombatStaticBlackboard_SaveGame_CombatBehaviorContextRangedMovement();
	CombatObjectT_Save_CombatObject(apSaveGameBuffer, spAimController);
}
}   // namespace ns_CombatBehaviorContextRangedMovement_SaveGame

// @f4 0x14118b540  game/ai/combat/CombatBehaviorRangedMovement.cpp:219
namespace ns_CombatBehaviorContextRangedMovement_LoadGame {


struct LoadSource;

NiRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(LoadSource* a_source);

class CombatBehaviorContextRangedMovement;

void CombatStaticBlackboard_LoadGame_CombatBehaviorContextRangedMovement(CombatBehaviorContextRangedMovement* a_object, LoadSource* a_source);

// Loads the first part through CombatStaticBlackboard_LoadGame_CombatBehaviorContextRangedMovement, then the object pointer at +0 from the source.
class CombatBehaviorContextRangedMovement
{
public:
	void CombatBehaviorContextRangedMovement_LoadGame(LoadSource* a_source);

	NiPointer<NiRefObject> m_object;  // 00
};

void CombatBehaviorContextRangedMovement::CombatBehaviorContextRangedMovement_LoadGame(LoadSource* apLoadGameBuffer)
{
	CombatStaticBlackboard_LoadGame_CombatBehaviorContextRangedMovement(this, apLoadGameBuffer);
	m_object = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorContextRangedMovement_LoadGame

// @f4 0x14118be10  game/ai/combat/CombatBehaviorRangedMovement.cpp:303
namespace ns_CombatBehaviorStrafe_Update {
// Updates the node (virtual slot 5), then, unless its state (+0x14) is one of 1..4 and CombatBehavior_CheckTargetChanged disagrees,
// signals the thread's current context (thread-local at +0x8f0, CombatBehaviorThread_Ascend). Real names unknown.

struct ThreadContext;
void CombatBehaviorThread_Ascend(ThreadContext* context);

// The thread's current context object (a field of the thread-local block).
extern __declspec(thread) ThreadContext* CombatBehaviorController_pCurrentThread;

class CombatPath
{
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Update();   // slot 5

    char unk08[0x14 - 0x08];
    uint32_t eState;   // 14
};

struct Runner
{
    void Step();
    bool CombatBehavior_CheckTargetChanged();

    CombatPath* node;   // 00
};

void Runner::Step()
{
    node->Update();
    if (node->eState - 1 > 3 || CombatBehavior_CheckTargetChanged())
        CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorStrafe_Update

// @f4 0x14118be70  game/ai/combat/CombatBehaviorRangedMovement.cpp:312
namespace ns_CombatBehaviorStrafe_Exit {
extern "C" unsigned tls_index;  // _tls_index

struct Actor;
struct CombatPath;

// A pointer handle: its 32-bit bits live at offset zero.  // src: reasoned
struct ActorHandle
{
    unsigned iBits;
};

// The handle plus its cached smart pointer and the original target.
// src: reasoned
struct CombatHandlePtr
{
    Actor* spObject;
    Actor* pObject;
    Actor* savedAttacker;
    unsigned handleBits;
};

extern "C" unsigned char BSUntypedPointerHandle_21_5_hNull[];  // hNull handle bits  // src: PDB 1.10.155

extern "C" void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(ActorHandle* handle, CombatHandlePtr* result);
extern "C" void CombatController_ClearStance(void* controller);
extern "C" float CombatAIFormulas_CalcStrafeDelayTime(Actor* actor);
extern "C" float AITimer_fTimer;
extern "C" unsigned StrafeRestrictionTimer_uiOffset;

// The refcounted subobject embedded in Actor; slot 1 is DeleteThis.
// src: PDB 1.10.155
struct NiRefObject
{
    virtual void destroying() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount;
};

struct Actor
{
    char pad0[0x20];
    NiRefObject handleRefObject;
};

// src: PDB 1.10.155
struct CombatController
{
    char pad0[0x68];
    unsigned hAttacker;
    char pad6C[0x178 - 0x6C];
    Actor* spCachedAttacker;
};

struct CombatBehaviorController
{
    char pad0[0x68];
    CombatController* pContact;
};

// src: PDB 1.10.155
struct CombatTimerEntry
{
    unsigned pad0;
    unsigned pad4;
    unsigned offset;
    unsigned padC;
};

union EntryStorage
{
    CombatTimerEntry* external;
    CombatTimerEntry inlineEntries[1];
};

// src: PDB 1.10.155
struct CombatTimerArray
{
    void* base;
    char pad8[8];
    unsigned flags;
    char pad14[4];
    EntryStorage storage;
};

// src: PDB 1.10.155
struct ThreadCombatState
{
    char pad0[0x128];
    CombatTimerArray* timerArray;
    unsigned timerIndex;
    char pad134[0x14];
    unsigned stateFlag;
    char pad14C[0xC];
    CombatBehaviorController* pController;
};

extern "C" __declspec(thread) ThreadCombatState* CombatBehaviorController_pCurrentThread;

// src: PDB 1.10.155 (AITimer value written to the restriction timer)
struct TimerValue
{
    float fTimer;
    float fTargetTime;
};

// CombatBehaviorStrafe::Exit  // src: PC_PDB_2019 0x14118be70
struct CombatBehaviorStrafe
{
    void Exit();
};

void CombatBehaviorStrafe::Exit()
{
    CombatController_ClearStance(CombatBehaviorController_pCurrentThread->pController->pContact);

    CombatController* contact = CombatBehaviorController_pCurrentThread->pController->pContact;
    unsigned rawBits = contact->hAttacker;

    ActorHandle bitsHandle;
    bitsHandle.iBits = rawBits;
    Actor* attacker = contact->spCachedAttacker;

    ActorHandle* selected = (ActorHandle*)BSUntypedPointerHandle_21_5_hNull;
    if (attacker == nullptr)
        selected = &bitsHandle;
    unsigned iBits = selected->iBits;

    CombatHandlePtr spattacker;
    spattacker.savedAttacker = attacker;
    spattacker.spObject = nullptr;
    ActorHandle* handle = (ActorHandle*)&spattacker.handleBits;
    handle->iBits = iBits;

    Actor* heldActor = nullptr;
    Actor* current = attacker;

    if (iBits != 0)
    {
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(handle, &spattacker);
        heldActor = spattacker.spObject;
        current = heldActor;
        spattacker.pObject = heldActor;
    }
    else
    {
        spattacker.pObject = current;
    }

    if (current != nullptr && CombatBehaviorController_pCurrentThread->stateFlag != 1)
    {
        float delay = CombatAIFormulas_CalcStrafeDelayTime(current);
        ThreadCombatState* state = CombatBehaviorController_pCurrentThread;
        CombatTimerArray* timers = state->timerArray;

        CombatTimerEntry* entries;
        if (timers->flags & 0x80000000u)
            entries = timers->storage.inlineEntries;
        else
            entries = timers->storage.external;

        unsigned targetOffset = entries[state->timerIndex].offset;

        TimerValue value;
        value.fTimer = AITimer_fTimer;
        value.fTargetTime = delay;
        unsigned char* destination = (unsigned char*)timers->base + StrafeRestrictionTimer_uiOffset + targetOffset;
        *(__int64*)destination = *(__int64*)&value;
    }

    if (heldActor != nullptr)
    {
        NiRefObject* ref = &heldActor->handleRefObject;
        if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
}
}   // namespace ns_CombatBehaviorStrafe_Exit

// @f4 0x14118bfe0  game/ai/combat/CombatBehaviorRangedMovement.cpp:334
namespace ns_CombatBehaviorStrafe_LoadGame {
extern "C" long _InterlockedIncrement(long* addend);
extern "C" long _InterlockedDecrement(long* addend);

struct CombatPath
{
    virtual void unknown000();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct CombatBehaviorStrafe
{
    CombatPath* spPath;
    void LoadGame(void* source);
};

CombatPath* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* source);

void CombatBehaviorStrafe::LoadGame(void* apLoadGameBuffer)
{
    CombatPath* newObject = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    CombatPath* oldObject = spPath;
    if (oldObject == newObject)
        return;
    if (newObject != NULL)
        _InterlockedIncrement(&newObject->m_uiRefCount);
    spPath = newObject;
    if (oldObject != NULL)
    {
        if (_InterlockedDecrement(&oldObject->m_uiRefCount) == 0)
            oldObject->DeleteThis();
    }
}
}   // namespace ns_CombatBehaviorStrafe_LoadGame

// @f4 0x14118c6a0  game/ai/combat/CombatBehaviorRangedMovement.cpp:490
namespace ns_CombatBehaviorMaintainOptimalRange_Enter {
// One entry of the thread's context stack (names are guesses).
struct CombatBehaviorContextEntry
{
    void* pNode;          // +00 meaning unknown
    uint32_t uiOffset;    // +08 offset of the context in the stack buffer
};

// The thread's context stack: one buffer that holds the contexts, and the entries that locate them.
// Names are guesses; the entry array keeps a small local buffer (flag in the top bit of its capacity).
class CombatBehaviorContextStack
{
public:
    char* pBuffer;                       // +00
    uint64_t uiUnknown08;                // meaning unknown
    uint32_t uiEntryCapacity;            // +10 top bit set: entries are in the local buffer
    uint32_t uiUnknown14;                // meaning unknown
    union
    {
        CombatBehaviorContextEntry* pHeapEntries;      // +18
        CombatBehaviorContextEntry kLocalEntries[1];   // +18
    };

    const CombatBehaviorContextEntry* GetEntries() const
    {
        return (uiEntryCapacity & 0x80000000) ? kLocalEntries : pHeapEntries;
    }

    template <class T>
    T* GetAt(uint32_t auiIndex) const
    {
        return (T*)(pBuffer + GetEntries()[auiIndex].uiOffset);
    }
};

// The current context: the stack that holds it and its entry index (names are guesses).
struct ObjectPtr
{
    CombatBehaviorContextStack* pStack;  // +00
    uint32_t uiIndex;                    // +08

    template <class T>
    T* Get() const
    {
        return pStack->GetAt<T>(uiIndex);
    }
};

class CombatBehaviorThread
{
public:
    uint64_t uiUnknown0;  // meaning unknown
    uint64_t uiUnknown8;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
    uint64_t uiUnknown38;  // meaning unknown
    uint64_t uiUnknown40;  // meaning unknown
    uint64_t uiUnknown48;  // meaning unknown
    uint64_t uiUnknown50;  // meaning unknown
    uint64_t uiUnknown58;  // meaning unknown
    uint64_t uiUnknown60;  // meaning unknown
    uint64_t uiUnknown68;  // meaning unknown
    uint64_t uiUnknown70;  // meaning unknown
    uint64_t uiUnknown78;  // meaning unknown
    uint64_t uiUnknown80;  // meaning unknown
    uint64_t uiUnknown88;  // meaning unknown
    uint64_t uiUnknown90;  // meaning unknown
    uint64_t uiUnknown98;  // meaning unknown
    uint64_t uiUnknownA0;  // meaning unknown
    uint64_t uiUnknownA8;  // meaning unknown
    uint64_t uiUnknownB0;  // meaning unknown
    uint64_t uiUnknownB8;  // meaning unknown
    uint64_t uiUnknownC0;  // meaning unknown
    uint64_t uiUnknownC8;  // meaning unknown
    uint64_t uiUnknownD0;  // meaning unknown
    uint64_t uiUnknownD8;  // meaning unknown
    uint64_t uiUnknownE0;  // meaning unknown
    uint64_t uiUnknownE8;  // meaning unknown
    uint64_t uiUnknownF0;  // meaning unknown
    uint64_t uiUnknownF8;  // meaning unknown
    uint64_t uiUnknown100;  // meaning unknown
    uint64_t uiUnknown108;  // meaning unknown
    uint64_t uiUnknown110;  // meaning unknown
    uint64_t uiUnknown118;  // meaning unknown
    uint64_t uiUnknown120;  // meaning unknown
    ObjectPtr kContext;              // +128

    void Ascend();
    void SetFailed(bool abValue);

    template <class T>
    T* GetCurrentContext() const
    {
        ObjectPtr kRef = kContext;
        return kRef.Get<T>();
    }
};

// The behavior thread that is updating on this thread (name is a guess).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// Current AI time in seconds (name is a guess).
extern float AITimer_fTimer;

// Offset of the path timer inside the ranged movement context (name is a guess).
extern uint32_t MaintainOptimalRangeRestrictionTimer_uiOffset;

// A countdown measured on the AI clock (member names are guesses).
class AITimer
{
public:
    float fStartTime;  // +00
    float fDuration;   // +04

    void Start(float afDuration)
    {
        fStartTime = AITimer_fTimer;
        fDuration = afDuration;
    }

    void Stop()
    {
        fStartTime = -FLT_MAX;
        fDuration = -FLT_MAX;
    }

    bool IsStarted() const
    {
        return fDuration > -FLT_MAX;
    }

    bool IsExpired() const
    {
        return AITimer_fTimer - fStartTime >= fDuration;
    }
};


template <class Context, class Action>
class CombatBehaviorContextChild
{
public:
    Context* GetContext() const
    {
        return CombatBehaviorController_pCurrentThread->GetCurrentContext<Context>();
    }
};

template <class Context>
class CombatBehaviorContextAction : public CombatBehaviorContextChild<Context, CombatBehaviorAction>
{
};

class CombatPath;

class CombatBehaviorMaintainOptimalRange : public CombatBehaviorContextAction<CombatBehaviorContextRangedMovement>
{
public:
    NiPointer<CombatPath> spPath;  // +00
    AITimer CheckPathTimer;        // +08
    NiPoint3 TargetLocation;       // +10

    void Enter();

protected:
    bool CreatePath();
};

// src: PC_PDB_2019 0x14118c6a0
void CombatBehaviorMaintainOptimalRange::Enter()
{
    const AITimer* pTimer = (const AITimer*)((char*)GetContext() + MaintainOptimalRangeRestrictionTimer_uiOffset);
    if (pTimer->IsExpired() && CreatePath())
        return;

    CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
    pThread->SetFailed(true);
    pThread->Ascend();
}
}   // namespace ns_CombatBehaviorMaintainOptimalRange_Enter

// @f4 0x14118cc40  game/ai/combat/CombatBehaviorRangedMovement.cpp:755
namespace ns_CombatBehaviorMaintainOptimalRange_SaveGame {
uint64_t AITimer_SaveGame(uint64_t);
uint64_t CombatObjectT_Save_CombatObject(uint64_t, uint64_t);
uint64_t BGSSaveGameBuffer_ExpandBuffer(uint64_t, uint32_t);

uint64_t CombatBehaviorMaintainOptimalRange_SaveGame(uint64_t self, uint64_t apSaveGameBuffer)
{
    AITimer_SaveGame((self + 8));
    const uint64_t value411 = *reinterpret_cast<const uint64_t*>(self);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, value411);
    const float value521 = *reinterpret_cast<const float*>(self + 0x10);
    const float value571 = *reinterpret_cast<const float*>(self + 0x14);
    const float value621 = *reinterpret_cast<const float*>(self + 0x18);
    const uint32_t value681 = *reinterpret_cast<const uint32_t*>(apSaveGameBuffer + 0x14);
    const uint32_t value741 = *reinterpret_cast<const uint32_t*>(apSaveGameBuffer + 0x10);
    if (!((value681 + 12) <= value741)) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, (value681 + 12));
    }
    const uint32_t value891 = *reinterpret_cast<const uint32_t*>(apSaveGameBuffer + 0x14);
    const uint64_t value921 = *reinterpret_cast<const uint64_t*>(apSaveGameBuffer + 0x8);
    *reinterpret_cast<float*>((static_cast<uint64_t>(value891) + value921)) = value521;
    *reinterpret_cast<float*>((static_cast<uint64_t>(value891) + value921) + 0x4) = value571;
    *reinterpret_cast<float*>((static_cast<uint64_t>(value891) + value921) + 0x8) = value621;
    *reinterpret_cast<uint32_t*>(apSaveGameBuffer + 0x14) = (value681 + 12);
    return (static_cast<uint64_t>(value891) + value921);
}
}   // namespace ns_CombatBehaviorMaintainOptimalRange_SaveGame

// @f4 0x14118cce0  game/ai/combat/CombatBehaviorRangedMovement.cpp:767
namespace ns_CombatBehaviorMaintainOptimalRange_LoadGame {
class BGSLoadFormBuffer;




NiRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* a_source);
void AITimer_LoadGame(AITimer* a_member, void* a_source);
void BGSLoadGameBuffer_LoadDataEndian(void* a_source, void* a_buffer, unsigned int a_size, unsigned int a_elementSize);

// A reference-counted pointer at +0, a member at +8 and a point at +0x10, all set from one source by CombatBehaviorMaintainOptimalRange_LoadGame.
struct CombatBehaviorMaintainOptimalRange
{
	NiPointer<NiRefObject> m_pointer;  // 00
	AITimer               CheckPathTimer;   // 08
	NiPoint3               m_point;    // 10

	void CombatBehaviorMaintainOptimalRange_LoadGame(BGSLoadFormBuffer* a_source);
};

void CombatBehaviorMaintainOptimalRange::CombatBehaviorMaintainOptimalRange_LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
	AITimer_LoadGame(&CheckPathTimer, apLoadGameBuffer);
	m_pointer = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &m_point, 12, 4);
}
}   // namespace ns_CombatBehaviorMaintainOptimalRange_LoadGame

// @f4 0x14118e3f0  game/ai/combat/CombatBehaviorRangedMovement.cpp:856
namespace ns_CombatBehaviorAcquireOptimalRange_SaveGame {
class BGSSaveFormBuffer;
class CombatBehaviorAcquireOptimalRange;
void AITimer_SaveGame(void*, void*);
void CombatObjectT_Save_CombatObject(void*, void*);

void CombatBehaviorAcquireOptimalRange_SaveGame(void* apArg1, void* apSaveGameBuffer)
{
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, *reinterpret_cast<void**>(apArg1));
    AITimer_SaveGame(reinterpret_cast<uint8_t*>(apArg1) + 8, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorAcquireOptimalRange_SaveGame

// @f4 0x14118e430  game/ai/combat/CombatBehaviorRangedMovement.cpp:866
namespace ns_CombatBehaviorAcquireOptimalRange_LoadGame {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void IncRefCount() { _InterlockedIncrement(&m_refCount); }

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
	NiPointer& operator=(T* a_object)
	{
		T* old = m_object;
		if (old != a_object) {
			if (a_object) {
				a_object->IncRefCount();
			}
			m_object = a_object;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}

	T* m_object;
};


NiRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* a_source);
void AITimer_LoadGame(AITimer* a_member, void* a_source);

// A reference-counted pointer at +0 and a member at +8, both set from one source by CombatBehaviorAcquireOptimalRange_LoadGame.
struct CombatBehaviorAcquireOptimalRange
{
	NiPointer<NiRefObject> m_pointer;  // 00
	AITimer               CheckPathTimer;   // 08

	void CombatBehaviorAcquireOptimalRange_LoadGame(BGSLoadFormBuffer* a_source);
};

void CombatBehaviorAcquireOptimalRange::CombatBehaviorAcquireOptimalRange_LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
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
	AITimer_LoadGame(&CheckPathTimer, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorAcquireOptimalRange_LoadGame

// @f4 0x14118ecd0  game/ai/combat/CombatBehaviorRangedMovement.cpp:962
namespace ns_CombatBehaviorAdjustRange_Update {
// Notifies the object, then, unless its state (1-4) is rejected by the per-state check, has the thread's current context handle
// the update.

class CombatPath
{
public:
	virtual void Unk00();
	virtual void DeleteThis();
	virtual void GetObjectType();
	virtual void SaveGame();
	virtual void LoadGame();
	virtual void Notify();  // slot 5

	uint64_t unk08;   // 08
	uint32_t hActor;   // 10
	uint32_t state;   // 14
};

struct ThreadContext
{
	void CombatBehaviorThread_Ascend();
};

extern __declspec(thread) ThreadContext* CombatBehaviorController_pCurrentThread;  // the thread's context

struct CombatBehaviorAdjustRange
{
	bool CombatBehavior_CheckTargetChanged(uint32_t a_index);  // checks state index 0-3
	void CombatBehaviorAdjustRange_Update();

	CombatPath* object;  // 00
};

void CombatBehaviorAdjustRange::CombatBehaviorAdjustRange_Update()
{
	object->Notify();
	uint32_t index = object->state - 1;
	if (index > 3 || CombatBehavior_CheckTargetChanged(index))
		CombatBehaviorController_pCurrentThread->CombatBehaviorThread_Ascend();
}
}   // namespace ns_CombatBehaviorAdjustRange_Update

// @f4 0x14118ed30  game/ai/combat/CombatBehaviorRangedMovement.cpp:971
namespace ns_CombatBehaviorAdjustRange_Exit {
extern "C" unsigned tls_index;  // _tls_index

struct Actor;
struct CombatPath;

// A pointer handle: its 32-bit bits live at offset zero.  // src: reasoned
struct ActorHandle
{
    unsigned iBits;
};

// The handle plus its cached smart pointer and the original target.
// src: reasoned
struct CombatHandlePtr
{
    Actor* spObject;
    Actor* pObject;
    Actor* savedAttacker;
    unsigned handleBits;
};

extern "C" unsigned char BSUntypedPointerHandle_21_5_hNull[];  // hNull handle bits  // src: PDB 1.10.155

extern "C" void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(ActorHandle* handle, CombatHandlePtr* result);
extern "C" void CombatController_ClearStance(void* controller);
extern "C" float CombatAIFormulas_CalcAdjustRangeDelayTime(Actor* actor);
extern "C" float AITimer_fTimer;
extern "C" unsigned MaintainOptimalRangeRestrictionTimer_uiOffset;

// The refcounted subobject embedded in Actor; slot 1 is DeleteThis.
// src: PDB 1.10.155
struct NiRefObject
{
    virtual void destroying() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount;
};

struct Actor
{
    char pad0[0x20];
    NiRefObject handleRefObject;
};

// src: PDB 1.10.155
struct CombatController
{
    char pad0[0x68];
    unsigned hAttacker;
    char pad6C[0x178 - 0x6C];
    Actor* spCachedAttacker;
};

struct CombatBehaviorController
{
    char pad0[0x68];
    CombatController* pContact;
};

// src: PDB 1.10.155
struct CombatTimerEntry
{
    unsigned pad0;
    unsigned pad4;
    unsigned offset;
    unsigned padC;
};

union EntryStorage
{
    CombatTimerEntry* external;
    CombatTimerEntry inlineEntries[1];
};

// src: PDB 1.10.155
struct CombatTimerArray
{
    void* base;
    char pad8[8];
    unsigned flags;
    char pad14[4];
    EntryStorage storage;
};

// src: PDB 1.10.155
struct ThreadCombatState
{
    char pad0[0x128];
    CombatTimerArray* timerArray;
    unsigned timerIndex;
    char pad134[0x14];
    unsigned stateFlag;
    char pad14C[0xC];
    CombatBehaviorController* pController;
};

extern "C" __declspec(thread) ThreadCombatState* CombatBehaviorController_pCurrentThread;

// src: PDB 1.10.155 (AITimer value written to the restriction timer)
struct TimerValue
{
    float fTimer;
    float fTargetTime;
};

// CombatBehaviorAdjustRange::Exit  // src: PC_PDB_2019 0x14118ed30
struct CombatBehaviorAdjustRange
{
    void Exit();
};

void CombatBehaviorAdjustRange::Exit()
{
    CombatController_ClearStance(CombatBehaviorController_pCurrentThread->pController->pContact);

    CombatController* contact = CombatBehaviorController_pCurrentThread->pController->pContact;
    unsigned rawBits = contact->hAttacker;

    ActorHandle bitsHandle;
    bitsHandle.iBits = rawBits;
    Actor* attacker = contact->spCachedAttacker;

    ActorHandle* selected = (ActorHandle*)BSUntypedPointerHandle_21_5_hNull;
    if (attacker == nullptr)
        selected = &bitsHandle;
    unsigned iBits = selected->iBits;

    CombatHandlePtr spattacker;
    spattacker.savedAttacker = attacker;
    spattacker.spObject = nullptr;
    ActorHandle* handle = (ActorHandle*)&spattacker.handleBits;
    handle->iBits = iBits;

    Actor* heldActor = nullptr;
    Actor* current = attacker;

    if (iBits != 0)
    {
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(handle, &spattacker);
        heldActor = spattacker.spObject;
        current = heldActor;
        spattacker.pObject = heldActor;
    }
    else
    {
        spattacker.pObject = current;
    }

    if (current != nullptr && CombatBehaviorController_pCurrentThread->stateFlag != 1)
    {
        float delay = CombatAIFormulas_CalcAdjustRangeDelayTime(current);
        ThreadCombatState* state = CombatBehaviorController_pCurrentThread;
        CombatTimerArray* timers = state->timerArray;

        CombatTimerEntry* entries;
        if (timers->flags & 0x80000000u)
            entries = timers->storage.inlineEntries;
        else
            entries = timers->storage.external;

        unsigned targetOffset = entries[state->timerIndex].offset;

        TimerValue value;
        value.fTimer = AITimer_fTimer;
        value.fTargetTime = delay;
        unsigned char* destination = (unsigned char*)timers->base + MaintainOptimalRangeRestrictionTimer_uiOffset + targetOffset;
        *(__int64*)destination = *(__int64*)&value;
    }

    if (heldActor != nullptr)
    {
        NiRefObject* ref = &heldActor->handleRefObject;
        if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
}
}   // namespace ns_CombatBehaviorAdjustRange_Exit

// @f4 0x14118eea0  game/ai/combat/CombatBehaviorRangedMovement.cpp:993
namespace ns_CombatBehaviorAdjustRange_LoadGame {
extern "C" long _InterlockedIncrement(long* addend);
extern "C" long _InterlockedDecrement(long* addend);

struct CombatPath
{
    virtual void unknown000();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct CombatBehaviorAdjustRange
{
    CombatPath* spPath;
    void LoadGame(void* source);
};

CombatPath* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* source);

void CombatBehaviorAdjustRange::LoadGame(void* apLoadGameBuffer)
{
    CombatPath* newObject = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    CombatPath* oldObject = spPath;
    if (oldObject == newObject)
        return;
    if (newObject != NULL)
        _InterlockedIncrement(&newObject->m_uiRefCount);
    spPath = newObject;
    if (oldObject != NULL)
    {
        if (_InterlockedDecrement(&oldObject->m_uiRefCount) == 0)
            oldObject->DeleteThis();
    }
}
}   // namespace ns_CombatBehaviorAdjustRange_LoadGame

// @f4 0x14118ef30  game/ai/combat/CombatPathingRequest.h:70
namespace ns_CombatBehaviorRangedMovement_lambda_d2b1512f_operator_call {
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

uint32_t CombatBehaviorRangedMovement_lambda_d2b1512f_operator_call(NodeRef* a_this, Node* arShape)
{
    if ((arShape->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->type][a_this->node->type](arShape, a_this->node) != (bool)(arShape->flags & 1))
    {
        return BSContainer::Continue;
    }
    return BSContainer::Stop;
}
}   // namespace ns_CombatBehaviorRangedMovement_lambda_d2b1512f_operator_call

// @f4 0x14118efa0  game/ai/combat/CombatPathingRequest.h:71
namespace ns_CombatBehaviorRangedMovement_lambda_e522cdb2_operator_call {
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

uint32_t CombatBehaviorRangedMovement_lambda_e522cdb2_operator_call(NodeRef* a_this, Node* arShape)
{
    if ((arShape->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->type][a_this->node->type](arShape, a_this->node) != (bool)(arShape->flags & 1))
    {
        return BSContainer::Continue;
    }
    return BSContainer::Stop;
}
}   // namespace ns_CombatBehaviorRangedMovement_lambda_e522cdb2_operator_call

// @f4 0x14118f010  game/ai/combat/CombatPathingRequest.h:72
namespace ns_CombatBehaviorRangedMovement_lambda_3290223c_operator_call {

typedef bool (*CombatBehaviorRangedMovement_lambda_3290223c_operator_call_Test)(unsigned char* item, unsigned char* other);

extern CombatBehaviorRangedMovement_lambda_3290223c_operator_call_Test** CombatMathUtilities_pCheckIntersectionFunctionArray;

int CombatBehaviorRangedMovement_lambda_3290223c_operator_call(unsigned char** owner, unsigned char* arShape)
{
    if (arShape[3] & 0x80)
    {
        unsigned char* other = *owner;
        bool result = CombatMathUtilities_pCheckIntersectionFunctionArray[arShape[2]][other[2]](arShape, other);
        if (result != (unsigned char)(arShape[3] & 1))
            return BSContainer::Stop;
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatBehaviorRangedMovement_lambda_3290223c_operator_call

// @f4 0x141190170  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorRangedMovement_lambda_9990e427_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool CombatBehaviorRangedMovement_lambda_9990e427_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_CombatBehaviorRangedMovement_lambda_9990e427_operator_call

// @f4 0x1411901f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorRangedMovement_lambda_dc7de07a_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorRangedMovement_lambda_dc7de07a_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorRangedMovement_lambda_dc7de07a_operator_call

// @f4 0x141190280  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorRangedMovement_lambda_0625b9c9_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatBehaviorRangedMovement_lambda_0625b9c9_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatBehaviorRangedMovement_lambda_0625b9c9_operator_call

// @f4 0x1411902a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorRangedMovement_lambda_0625b9c9_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool CombatBehaviorRangedMovement_lambda_0625b9c9_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatBehaviorRangedMovement_lambda_0625b9c9_helper_func_cdecl

// @f4 0x1411902f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorRangedMovement_lambda_36dc13d7_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorRangedMovement_lambda_36dc13d7_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatBehaviorRangedMovement_lambda_36dc13d7_operator_call

// @f4 0x141190340  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorRangedMovement_lambda_36dc13d7_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorRangedMovement_lambda_36dc13d7_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_CombatBehaviorRangedMovement_lambda_36dc13d7_helper_func_cdecl

// @f4 0x1411903e0  game/ai/combat/CombatSharedPath.inl:260
namespace ns_CombatBehaviorRangedMovement_lambda_07bf5ba0_operator_call {
struct Reference;

struct NiRefObject {
    virtual void unk00();
    virtual void DeleteThis();

    void Release()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

struct LocalReference {
    uint64_t field00; uint64_t DeleteThis; uint64_t unk10; uint64_t unk18;
    NiRefObject handleRef;
};

struct Params {
    uint64_t field00; uint64_t field08; uint64_t field10; uint64_t field18; uint64_t field20; uint64_t field28; uint64_t field30; uint64_t field38; uint64_t field40; uint64_t field48; uint64_t field50; uint64_t field58; uint64_t field60; uint64_t field68; uint64_t field70;
    PathSource* source;
    uint64_t field80; uint64_t field88; uint64_t field90; uint64_t field98; uint64_t fieldA0; uint64_t fieldA8; uint64_t fieldB0; uint64_t fieldB8; uint64_t fieldC0;
    float radius;
};

struct Filter {
    Params* params;
};

struct __declspec(align(16)) ReferenceHolder {
    LocalReference* pointer;
};
void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const uint32_t*,Reference**);
float CombatUtilities_CalculateDistanceSquared_NiPoint3(Reference*,const void*);

static inline const void* PointsOrNull(const PathSource* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius(const Filter* self, LocalReference* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared_NiPoint3((Reference*)reference, PointsOrNull(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x1411903e0
int CombatBehaviorRangedMovement_lambda_07bf5ba0_operator_call(Filter* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder sppartner;
    sppartner.pointer = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&target, (Reference**)&sppartner.pointer);

    LocalReference* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return BSContainer::Continue;
}
}   // namespace ns_CombatBehaviorRangedMovement_lambda_07bf5ba0_operator_call

// @f4 0x1411904b0  game/ai/combat/CombatSharedPath.inl:260
namespace ns_CombatBehaviorRangedMovement_lambda_2614a4ee_operator_call {
struct Reference;

struct NiRefObject {
    virtual void unk00();
    virtual void DeleteThis();

    void Release()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

struct LocalReference {
    uint64_t field00; uint64_t DeleteThis; uint64_t unk10; uint64_t unk18;
    NiRefObject handleRef;
};

struct Filter {
    Params* params;
};

struct __declspec(align(16)) ReferenceHolder {
    LocalReference* pointer;
};
void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const uint32_t*,Reference**);
float CombatUtilities_CalculateDistanceSquared_NiPoint3(Reference*,const void*);

static inline const void* PointsOrNull(const PathSource* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius(const Filter* self, LocalReference* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared_NiPoint3((Reference*)reference, PointsOrNull(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x1411904b0
int CombatBehaviorRangedMovement_lambda_2614a4ee_operator_call(Filter* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder sppartner;
    sppartner.pointer = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&target, (Reference**)&sppartner.pointer);

    LocalReference* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return BSContainer::Continue;
}
}   // namespace ns_CombatBehaviorRangedMovement_lambda_2614a4ee_operator_call

// @f4 0x1411905a0  game/ai/combat/CombatBehavior.h:113
namespace ns_CombatBehaviorComposite_ctor_CombatBehaviorExpression {
extern "C" void* CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(void* self);
extern "C" void CombatBehaviorIdle_ctor(void* self, float value);

struct Cls {
    uint8_t unk00[8];
    float unk08;
    float unk0c;
};

extern "C" Cls* CombatBehaviorComposite_ctor_CombatBehaviorExpression(Cls* self, void** arArg)
{
    void* r = CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(reinterpret_cast<uint8_t*>(arArg) + 8);
    float value = reinterpret_cast<float (*)(void*)>(*arArg)(r);
    CombatBehaviorIdle_ctor(self, value);
    self->unk08 = -3.4028234663852886e38f;
    self->unk0c = -3.4028234663852886e38f;
    return self;
}
}   // namespace ns_CombatBehaviorComposite_ctor_CombatBehaviorExpression

// @f4 0x1411905f0  game/ai/combat/CombatBehaviorExpression.h:63
namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorRangedMovement {
// src: reasoned layout from this function: the found object (the part tested at +0x128)
struct TestedPartObject {
    uint8_t unk000[0x128];
    uint8_t part[8];   // 128
};

// src: reasoned layout from this function: an object holding a test callback first
struct PartNegatedOwner {
    bool (*test)(void* part);   // 00
};

TestedPartObject* CombatBehaviorController_GetCurrentAttacker(PartNegatedOwner* owner);   // finds the object

// src: the function's name is not known. Returns 1 when the owner's callback fails for the found object's +0x128
// part (or null), else 0.
uint32_t CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorRangedMovement(PartNegatedOwner* owner)
{
    TestedPartObject* object = CombatBehaviorController_GetCurrentAttacker(owner);
    return owner->test(object ? object->part : 0) ? 0 : 1;
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorRangedMovement

// @f4 0x141190630  game/ai/combat/CombatBehaviorExpression.h:50
namespace ns_CombatBehaviorUnaryExpression_operator_cast_unsigned_int_unsigned_int_ActorState {
// src: reasoned layout from this function: the found object (the part tested at +0x128)
struct TestedPartObject {
    uint8_t unk000[0x128];
    uint8_t part[8];   // 128
};

// src: reasoned layout from this function: an object holding a test callback first
struct PartNegatedOwner {
    bool (*test)(void* part);   // 00
};

TestedPartObject* CombatBehaviorController_GetCurrentAttacker(PartNegatedOwner* owner);   // finds the object

// src: the function's name is not known. Returns 1 when the owner's callback fails for the found object's +0x128
// part (or null), else 0.
uint32_t CombatBehaviorUnaryExpression_operator_cast_unsigned_int_unsigned_int_ActorState(PartNegatedOwner* owner)
{
    TestedPartObject* object = CombatBehaviorController_GetCurrentAttacker(owner);
    return owner->test(object ? object->part : 0) ? 0 : 1;
}
}   // namespace ns_CombatBehaviorUnaryExpression_operator_cast_unsigned_int_unsigned_int_ActorState

// @f4 0x141190710  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_CombatBehaviorContextRangedMovement {
// BSTArray<void*, BSTArrayHeapAllocator>.
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase
{
    void** items() const { return static_cast<void**>(data); }

    uint32_t BSTArray_Add_CombatBehaviorContextRangedMovement(void* item);
};

// push_back: grows the array by one slot and stores the pointer in it; returns the index or 0xffffffff.
uint32_t PointerArray::BSTArray_Add_CombatBehaviorContextRangedMovement(void* aP0)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != (uint32_t)-1)
        new (&items()[index]) void*(aP0);
    return index;
}
}   // namespace ns_BSTArray_Add_CombatBehaviorContextRangedMovement

// @f4 0x141190770  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_NiPoint3_80 {
// src: PC_PDB_2019 0x141190770


template <class T, class U>
struct BSTTuple
{
    BSTTuple(T aFirst, U aSecond) : first(aFirst), second(aSecond) {}

    T first;
    U second;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity : 31;    // 0x00
    uint32_t local : 1;        // 0x00

    union
    {
        void* heap;            // 0x08
        char stack[N];         // 0x08
    };

    uint32_t GetCapacity() const { return capacity; }
    void* GetData() { return local ? stack : heap; }
};

template <class T, class Allocator>
class BSTArray
{
public:
    template <class U, class V>
    unsigned int Add(U aP0, V aP1)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.GetCapacity(), sizeof(T));
        if (index != uint32_t(-1))
        {
            T value(aP0, aP1);
            T* pEntry = static_cast<T*>(allocator.GetData()) + index;
            if (pEntry)
            {
                new (pEntry) T(value);
            }
        }
        return index;
    }

    Allocator allocator;    // 0x00
    BSTArrayBase base;      // 0x58
};

typedef BSTTuple<NiPoint3, float> PointFloatPair;
typedef BSTArray<PointFloatPair, BSTSmallArrayHeapAllocator<80>> PointFloatArray;

template unsigned int PointFloatArray::Add<NiPoint3, float>(NiPoint3 aFirst, float aSecond);
}   // namespace ns_BSTArray_Add_NiPoint3_80

// @f4 0x1411908c0  game/ai/combat/CombatBlackboard.inl:725
namespace ns_CombatBehaviorStaticBlackboardBase_AddMember_CombatBehaviorContextRangedMovement {
void CombatStaticBlackboardMemberArray_AddMember_CombatBehaviorContextRangedMovement(void*, void*, uint32_t);
void* BSTSingletonImplicit_QInstance_CombatBehaviorContextRangedMovement(void*);

void CombatBehaviorStaticBlackboardBase_AddMember_CombatBehaviorContextRangedMovement(void* apMember)
{
    CombatStaticBlackboardMemberArray_AddMember_CombatBehaviorContextRangedMovement(BSTSingletonImplicit_QInstance_CombatBehaviorContextRangedMovement(apMember), apMember, 8);
}
}   // namespace ns_CombatBehaviorStaticBlackboardBase_AddMember_CombatBehaviorContextRangedMovement

// @f4 0x1411908f0  game/ai/combat/CombatBlackboard.inl:541
namespace ns_CombatStaticBlackboardMemberArray_AddMember_CombatBehaviorContextRangedMovement {
struct Object;
struct Arg1;
struct Elem2_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
	char pad14[0x4];
	unsigned int u18;
};

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
};

struct Elem2_0
{
	Arg1* p0;
};

void CombatStaticBlackboardMemberArray_AddMember_CombatBehaviorContextRangedMovement(Object* apThis, Arg1* apMember, unsigned int auiOffset)
{
	unsigned int v0 = apThis->u18 + (unsigned int)auiOffset;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	apMember->u10 = (v0 + 3) & 0xfffffffc;
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, apThis->k0.capacity, 8);
	Elem2_0* v3;
	v3 = (Elem2_0*)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_0* data2 = (Elem2_0*)(apThis->k0.data);
	Elem2_0* v2 = (Elem2_0*)&data2[(unsigned __int64)((unsigned int)r0)];
	if (v2)
	{
	v2->p0 = apMember;
	}
	v3 = data2;
	}
	apThis->u18 = apThis->u18 + ((((v0 + 3) & 0xfffffffc) - v0) + 8);
}
}   // namespace ns_CombatStaticBlackboardMemberArray_AddMember_CombatBehaviorContextRangedMovement

// @f4 0x141190980  game/ai/combat/CombatBehaviorTree.h:72
namespace ns_CombatBehaviorTree_AddValueNode_CombatBehaviorUnaryExpression_ActorState {
void CombatBehaviorTree_AddValueNodeT_CombatBehaviorUnaryExpression_ActorState(void* apThis);

void* CombatBehaviorTree_AddValueNode_CombatBehaviorUnaryExpression_ActorState(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT_CombatBehaviorUnaryExpression_ActorState(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorTree_AddValueNode_CombatBehaviorUnaryExpression_ActorState

// @f4 0x1411909a0  game/ai/combat/CombatBehaviorTree.h:75
void CombatBehaviorTree_AddValueNodeT_CombatBehaviorFunc2_CombatBehaviorTarget(void* apThis);

void* CombatBehaviorTree_AddValueNodeF_CombatBehaviorFunc2(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT_CombatBehaviorFunc2_CombatBehaviorTarget(apThis);
	return apThis;
}

// @f4 0x1411909c0  game/ai/combat/CombatBehaviorTree.inl:86
namespace ns_CombatBehaviorTree_AddValueNodeT_CombatBehaviorUnaryExpression_ActorState {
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
extern char CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorUnaryExpression_ActorState;

void MemoryManager_UpdateInitState(Allocator* allocator, int* guard);
void* MemoryManager_Allocate(Allocator* allocator, size_t size, uint32_t alignment, bool flag);
void CombatBehaviorTreeNode_ctor(Node* node);
FixedString* BSFixedString_ctor_char(FixedString* string, const char* text);
void BSFixedString_operator_assign_2(FixedString* target, FixedString* source);
void BSFixedString_dtor(FixedString* string);
int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);
void CombatBehaviorTree_AddNode(void* result, const char* text, Node* node);

// Builds a node, registers the name on the owner and hands the node to the result.
void* CombatBehaviorTree_AddValueNodeT_CombatBehaviorUnaryExpression_ActorState(void* result, const char* apName, void** arValue, Owner* apNode)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Node* memory = static_cast<Node*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x38, 0, false));
    Node* node;
    if (memory) {
        CombatBehaviorTreeNode_ctor(memory);
        memory->vtable = &CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorUnaryExpression_ActorState;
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
}   // namespace ns_CombatBehaviorTree_AddValueNodeT_CombatBehaviorUnaryExpression_ActorState

// @f4 0x141190bb0  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorCrouch {
struct CombatBehaviorStack;

void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* stack, uint32_t size);

// Four running maxima, starting at the lowest float.
struct MaxValues
{
    float values[4];

    MaxValues()
    {
        values[0] = -FLT_MAX;
        values[1] = -FLT_MAX;
        values[2] = -FLT_MAX;
        values[3] = -FLT_MAX;
    }
};

// Where a value lives on the stack.
struct StackRef
{
    CombatBehaviorStack* stack;
    uint32_t offset;

    StackRef(CombatBehaviorStack* stack, uint32_t offset) : stack(stack), offset(offset) {}
};

// Byte stack the behavior tree keeps its values on.
struct CombatBehaviorStack
{
    uint8_t* data;      // 0x00
    uint32_t capacity;  // 0x08
    uint32_t top;       // 0x0c

    StackRef Allocate();
};

// Pushes a fresh set of maxima and returns where it lives.
StackRef CombatBehaviorStack::Allocate()
{
    uint32_t newTop = top + sizeof(MaxValues);
    CombatBehaviorStack_CheckBuffer(this, newTop);
    uint32_t offset = top;
    StackRef ref(this, offset);
    top = newTop;
    new (data + offset) MaxValues();
    return ref;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorCrouch

// @f4 0x141190c20  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorMovementIdle_CombatBehaviorCheckRangedTarget {
uint64_t CombatBehaviorStack_CheckBuffer(uint64_t, uint32_t);
uint64_t CombatBehaviorIdle_ctor(uint64_t, float);

extern float real_3e800000;

uint64_t CombatBehaviorStack_Allocate_CombatBehaviorMovementIdle_CombatBehaviorCheckRangedTarget(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    CombatBehaviorStack_CheckBuffer(arg1, (value1 + 16));
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (value1 + 16);
    *reinterpret_cast<uint64_t*>(arg2) = arg1;
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value3;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1);
    if ((static_cast<uint64_t>(value3) + value7) == 0) {
        return arg2;
    }
    const float value8 = real_3e800000;
    CombatBehaviorIdle_ctor((static_cast<uint64_t>(value3) + value7), value8);
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0x8) = 0xff7fffffu;
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0xc) = 0xff7fffffu;
    return arg2;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorMovementIdle_CombatBehaviorCheckRangedTarget

// @f4 0x141190c90  game/ai/combat/CombatBehaviorStack.inl:86
namespace ns_CombatBehaviorStack_Allocate_Actor_CombatBehaviorTree {
// Appends a 16-byte record to the byte buffer: makes room (CombatBehaviorStack_CheckBuffer), returns a reference (buffer, offset) to
// the new record and constructs it in place from the getter's current value (the getter's function applied to its
// argument's CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor result; CombatBehaviorIdle_ctor initialises the record from it) with both limits at the lowest
// float. Real names unknown.

struct GetterArgument
{
    void* CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor() const;
};

struct Getter
{
    float operator()() const { return function(argument.CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor()); }

    float (*function)(void* object);   // 00
    GetterArgument argument;  // 08
};

struct Record
{
    void Init(const Getter& getter)
    {
        CombatBehaviorIdle_ctor(getter());
        lower = -3.402823466e+38f;
        upper = -3.402823466e+38f;
    }

    void CombatBehaviorIdle_ctor(float value);

    void* unk00;   // 00
    float lower;   // 08
    float upper;   // 0c
};

struct ByteBuffer;

struct RecordRef
{
    ByteBuffer* buffer;   // 00
    uint32_t offset;               // 08
};

struct ByteBuffer
{
    RecordRef Append(const Getter& getter);
    void CombatBehaviorStack_CheckBuffer(uint32_t size);   // reserves `size` bytes

    char* data;         // 00
    uint32_t unk08;     // 08
    uint32_t size;      // 0c
};

RecordRef ByteBuffer::Append(const Getter& arData1)
{
    uint32_t newSize = size + sizeof(Record);
    CombatBehaviorStack_CheckBuffer(newSize);
    uint32_t offset = size;
    size = newSize;
    RecordRef ref;
    ref.buffer = this;
    ref.offset = offset;
    Record* record = (Record*)(data + offset);
    if (record)
        record->Init(arData1);
    return ref;
}
}   // namespace ns_CombatBehaviorStack_Allocate_Actor_CombatBehaviorTree

// @f4 0x141190d10  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorAcquireOptimalRange {
// A 16-byte record: a pointer, then two floats that start at the lowest float.
struct RangeRecord
{
	void* unk00;
	float unk08;
	float unk0C;

	RangeRecord() : unk00(0), unk08(-3.402823466e+38F), unk0C(-3.402823466e+38F) {}
};

struct CombatBehaviorStack;

// Where a record lies in a buffer: the buffer and the byte offset.
struct RecordHandle
{
	CombatBehaviorStack* buffer;
	uint32_t offset;
};

// A growable byte buffer.
struct CombatBehaviorStack
{
	char* pBuffer;      // 00
	uint32_t uiBufferSize;
	uint32_t uiSize;   // 0C

	RecordHandle CombatBehaviorStack_Allocate_CombatBehaviorAcquireOptimalRange();
};

void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* a_buffer, uint32_t a_size);

// Adds a record at the end of the buffer (grown first) and returns where it lies.
RecordHandle CombatBehaviorStack::CombatBehaviorStack_Allocate_CombatBehaviorAcquireOptimalRange()
{
	uint32_t newSize = uiSize + sizeof(RangeRecord);
	CombatBehaviorStack_CheckBuffer(this, newSize);
	RecordHandle handle;
	handle.buffer = this;
	handle.offset = uiSize;
	uiSize = newSize;
	new (pBuffer + handle.offset) RangeRecord();
	return handle;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorAcquireOptimalRange

// @f4 0x141190d70  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorAdjustRange {
struct CombatBehaviorStack;
void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* buffer, uint32_t required);

struct CommandReference
{
    void* object;

    CommandReference() : object(0) {}
};

struct CommandOffset
{
    CombatBehaviorStack* buffer;
    uint32_t offset;

    CommandOffset(CombatBehaviorStack* owner, uint32_t start) : buffer(owner), offset(start) {}
};

struct CombatBehaviorStack
{
    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;

    CommandOffset CombatBehaviorStack_Allocate_CombatBehaviorAdjustRange();
};

CommandOffset CombatBehaviorStack::CombatBehaviorStack_Allocate_CombatBehaviorAdjustRange()
{
    const uint32_t newSize = uiSize + sizeof(CommandReference);
    CombatBehaviorStack_CheckBuffer(this, newSize);
    const uint32_t offset = uiSize;
    CommandOffset command(this, offset);
    const size_t start = offset;
    uiSize = newSize;
    new (pBuffer + start) CommandReference();
    return command;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorAdjustRange

// @f4 0x141190dc0  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorChangeResourcePriority {
struct BufferEntry
{
    void* unk00;
    uint64_t unk08;

    BufferEntry() : unk00(0) {}
};

struct CombatBehaviorStack;

struct BufferRef
{
    CombatBehaviorStack* buffer;
    uint32_t offset;
};

struct CombatBehaviorStack
{
    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;

    void CombatBehaviorStack_CheckBuffer(uint32_t required);
    BufferRef CombatBehaviorStack_Allocate_CombatBehaviorChangeResourcePriority();
};

// Appends an empty entry to the buffer and returns its location.
BufferRef CombatBehaviorStack::CombatBehaviorStack_Allocate_CombatBehaviorChangeResourcePriority()
{
    uint32_t newSize = uiSize + static_cast<uint32_t>(sizeof(BufferEntry));
    CombatBehaviorStack_CheckBuffer(newSize);
    BufferRef ref;
    ref.buffer = this;
    ref.offset = uiSize;
    uiSize = newSize;
    new (pBuffer + ref.offset) BufferEntry();
    return ref;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorChangeResourcePriority

// @f4 0x141190e10  game/ai/combat/CombatBehaviorStack.inl:99
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorChangeResourcePriority_BSFixedString {
// Appends a 16-byte record to the byte buffer: makes room (CombatBehaviorStack_CheckBuffer), returns a reference (buffer, offset) to
// the new record and constructs it in place from `source` and `value` (CombatBehaviorChangeResourcePriority_ctor, skipped for a null address
// like a placement new). Real names unknown.

struct Source;

struct Record
{
    void CombatBehaviorChangeResourcePriority_ctor(Source* source, uint32_t value);   // constructor

    char data[0x10];
};

struct ByteBuffer;

struct RecordRef
{
    ByteBuffer* buffer;   // 00
    uint32_t offset;               // 08
};

struct ByteBuffer
{
    RecordRef Append(Source* source, const uint32_t& value);
    void CombatBehaviorStack_CheckBuffer(uint32_t size);   // reserves `size` bytes

    char* data;         // 00
    uint32_t unk08;     // 08
    uint32_t size;      // 0c
};

RecordRef ByteBuffer::Append(Source* arData1, const uint32_t& arData2)
{
    uint32_t newSize = size + sizeof(Record);
    CombatBehaviorStack_CheckBuffer(newSize);
    RecordRef ref;
    ref.buffer = this;
    ref.offset = size;
    size = newSize;
    Record* record = (Record*)(data + ref.offset);
    if (record)
        record->CombatBehaviorChangeResourcePriority_ctor(arData1, arData2);
    return ref;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorChangeResourcePriority_BSFixedString

// @f4 0x141190e80  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorContextRangedMovement {
uint64_t BSTSingletonImplicit_QInstance_CombatBehaviorContextRangedMovement();
uint64_t CombatBehaviorStack_CheckBuffer(uint64_t, uint32_t);
uint64_t CombatStaticBlackboard_ctor_CombatBehaviorContextRangedMovement(uint64_t);

uint64_t CombatBehaviorStack_Allocate_CombatBehaviorContextRangedMovement(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = BSTSingletonImplicit_QInstance_CombatBehaviorContextRangedMovement();
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x18);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    CombatBehaviorStack_CheckBuffer(arg1, (((((value2 + 3) & 0xfffffffcu) + 8) & 0xfffffffcu) + value3));
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (((((value2 + 3) & 0xfffffffcu) + 8) & 0xfffffffcu) + value3);
    *reinterpret_cast<uint64_t*>(arg2) = arg1;
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value5;
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg1);
    if ((static_cast<uint64_t>(value5) + value9) == 0) {
        return arg2;
    }
    CombatStaticBlackboard_ctor_CombatBehaviorContextRangedMovement((static_cast<uint64_t>(value5) + value9));
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value5) + value9)) = 0;
    return arg2;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorContextRangedMovement

// @f4 0x141190ef0  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorMaintainOptimalRange {
struct RecordBuffer;

// Where a record lies in a buffer: the buffer and the byte offset.
struct RecordHandle
{
	RecordBuffer* buffer;
	uint32_t offset;
};

// A growable byte buffer.
struct RecordBuffer
{
	char* data;      // 00
	uint32_t unk08;
	uint32_t size;   // 0C

	RecordHandle CombatBehaviorStack_Allocate_CombatBehaviorAcquireOptimalRange();
};

void CombatBehaviorStack_CheckBuffer(RecordBuffer* a_buffer, uint32_t a_size);

// A 32-byte record: a pointer and two floats that start at the lowest float, then two words the constructor leaves.
struct WideRangeRecord
{
	void* unk00;
	float unk08;
	float unk0C;
	uint64_t unk10;
	uint64_t unk18;

	WideRangeRecord() : unk00(0), unk08(-3.402823466e+38F), unk0C(-3.402823466e+38F) {}
};

// The buffer as this routine uses it: the shared RecordBuffer with the routine that adds a 32-byte record.
struct CombatBehaviorStack : RecordBuffer
{
	RecordHandle CombatBehaviorStack_Allocate_CombatBehaviorMaintainOptimalRange();
};

// Adds a 32-byte record at the end of the buffer (grown first) and returns where it lies.
RecordHandle CombatBehaviorStack::CombatBehaviorStack_Allocate_CombatBehaviorMaintainOptimalRange()
{
	uint32_t newSize = size + sizeof(WideRangeRecord);
	CombatBehaviorStack_CheckBuffer(this, newSize);
	RecordHandle handle;
	handle.buffer = this;
	handle.offset = size;
	size = newSize;
	new (data + handle.offset) WideRangeRecord();
	return handle;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorMaintainOptimalRange

// @f4 0x141190f50  game/ai/combat/CombatBehaviorStack.inl:74
struct Elem8 { uint64_t unk00_64; };

struct Iter {
    void* arr;
    uint32_t off;
    Iter(void* a, uint32_t o) : arr(a), off(o) {}
};

struct Arr {
    uint8_t* data;
    uint32_t cap;
    uint32_t sizeBytes;

    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);
    Iter CombatBehaviorStack_Allocate_CombatBehaviorStrafe();
};

// src: reasoned name (reserve 8 bytes, append element, return iterator)
Iter Arr::CombatBehaviorStack_Allocate_CombatBehaviorStrafe() {
    uint32_t newSize = sizeBytes + 8;
    CombatBehaviorStack_CheckBuffer(newSize);
    uint32_t oldSize = sizeBytes;
    Iter it(this, oldSize);
    sizeBytes = newSize;
    Elem8* p = reinterpret_cast<Elem8*>(data + oldSize);
    if (p) {
        p->unk00_64 = 0;
    }
    return it;
}

// @f4 0x141190fa0  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_NiPoint3_80 {
// src: PC_PDB_2019 0x141190fa0


template <class T1, class T2>
struct BSTTuple {
	T1 first;
	T2 second;
};

// The heap block of a small array: up to N bytes are kept inside the object (the top bit of the capacity word says so),
// more go to the heap.  src: RTTI (class key); the layout is the one of the matched 0x14124fd50
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
	uint32_t capacity : 31;
	uint32_t local : 1;
	union {
		void* heap;
		char inlineData[N];
	} data;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	T& operator[](uint32_t aiIndex)
	{
		T* pData = Allocator::local ? reinterpret_cast<T*>(Allocator::data.inlineData) : static_cast<T*>(Allocator::data.heap);
		return pData[aiIndex];
	}
};

namespace BSTArrayInternal {
	void SwapElements(void* apFirst, void* apSecond, void* apTemp, uint32_t aiSize);
}

namespace TupleUtils {
	template <class T1, class T2>
	struct SecondObjectSortingFunctor {
		int operator()(const BSTTuple<T1, T2>& arLeft, const BSTTuple<T1, T2>& arRight) const
		{
			if (arLeft.second <= arRight.second)
				return 0;
			return 1;
		}
	};
}

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
	unsigned int uiLow = aiLowIndex;
	unsigned int uiHigh = aiHighIndex;
	T kTemp;
	T& kPivot = arArray[aiLowIndex];

	while (uiLow < uiHigh) {
		while (uiLow < uiHigh && arFunctor(arArray[uiHigh], kPivot) > 0)
			--uiHigh;
		while (uiLow < uiHigh && arFunctor(arArray[uiLow], kPivot) <= 0)
			++uiLow;
		if (uiLow < uiHigh)
			BSTArrayInternal::SwapElements(&arArray[uiLow], &arArray[uiHigh], &kTemp, sizeof(T));
	}
	BSTArrayInternal::SwapElements(&arArray[aiLowIndex], &arArray[uiHigh], &kTemp, sizeof(T));
	return uiHigh;
}

template unsigned int ArrayPartitionRecursive<BSTTuple<NiPoint3, float>, TupleUtils::SecondObjectSortingFunctor<NiPoint3, float>, BSTSmallArrayHeapAllocator<80> >(BSTArray<BSTTuple<NiPoint3, float>, BSTSmallArrayHeapAllocator<80> >&, const TupleUtils::SecondObjectSortingFunctor<NiPoint3, float>&, unsigned int, unsigned int);
}   // namespace ns_ArrayPartitionRecursive_NiPoint3_80

// @f4 0x141191160  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_NiPoint3_80 {
class SortCompareA;

// src: reasoned name. A sorted array whose 32-bit count is at +0x58.
struct SortedArray70 {
    char unk00[0x58];
    uint32_t count;  // 58
};

uint32_t ArrayPartitionRecursive_NiPoint3_80(SortedArray70* array, SortCompareA* compare, uint32_t low, uint32_t high);  // partitions

// src: reasoned name (one instance of a quicksort template). Sorts [low, high]: partitions, sorts the lower part
// recursively and continues with the upper part in place.
void ArrayQuickSortRecursive_NiPoint3_80(SortedArray70* arArray, SortCompareA* arFunctor, uint32_t aiLowIndex, uint32_t aiHighIndex)
{
    while (aiLowIndex < aiHighIndex) {
        uint32_t pivot = ArrayPartitionRecursive_NiPoint3_80(arArray, arFunctor, aiLowIndex, aiHighIndex);
        if (pivot > 0) {
            ArrayQuickSortRecursive_NiPoint3_80(arArray, arFunctor, aiLowIndex, pivot - 1);
        }
        if (pivot >= arArray->count - 1) {
            break;
        }
        aiLowIndex = pivot + 1;
    }
}
}   // namespace ns_ArrayQuickSortRecursive_NiPoint3_80

// @f4 0x1411911f0  game/ai/combat/CombatUtilities.h:209
namespace ns_CombatUtilities_CheckDistance_CombatHandlePtrProxy {
// Handle-counted object base found inside every reference.
class BSHandleRefObject {
public:
	virtual void Unused();
	virtual void DeleteThis();
	volatile long refCount;

	void DecRef()
	{
		if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
			DeleteThis();
	}
};

class TESFileArray;
class TESObjectREFR {
public:
	void* vftable;
	TESFileArray* SourceFiles_pArray;
	void* field10;
	void* field18;
	BSHandleRefObject handleRef;
};

class Actor : public TESObjectREFR {};

template <class T> class NiPointer {
public:
	T* m_pObject;
	operator T*() const { return m_pObject; }
};

template <int A, int B> class BSUntypedPointerHandle {
public:
	unsigned int handle;
};



template <class T, class M> class BSPointerHandleManagerInterface {
public:
	static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ah, NiPointer<T>& aOut) throw();
};

template <class T> class CombatHandlePtrProxy {
public:
	T* pObject;
	BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;

	struct Slot {
		NiPointer<T> held;
		T* ptr;
	};
	void Resolve(Slot& slot) const
	{
		slot.held.m_pObject = 0;
		if (hObject.handle) {
			BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(hObject, slot.held);
			slot.ptr = slot.held.m_pObject;
			if (slot.held.m_pObject)
				slot.held.m_pObject->handleRef.DecRef();
		} else {
			slot.ptr = pObject;
		}
	}
	T* ResolveScratch(Slot& slot) const
	{
		T* result;
		slot.held.m_pObject = 0;
		if (hObject.handle) {
			BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(hObject, slot.held);
			slot.ptr = slot.held.m_pObject;
			result = slot.held.m_pObject;
			if (result) {
				result->handleRef.DecRef();
				result = slot.ptr;
			}
		} else {
			result = pObject;
		}
		return result;
	}
};

class CombatUtilities {
public:
	struct CheckDistanceProxy {
		float distanceSquared;
		int flags;
	};
	static float CalculateDistanceSquared(const TESObjectREFR* a, const TESObjectREFR* b);
	template <class A, class B> static CheckDistanceProxy CheckDistance(const A& arArg1, const B& arArg2);
};

// src: PC_PDB_2019 0x1411911f0
template <>
CombatUtilities::CheckDistanceProxy CombatUtilities::CheckDistance<CombatHandlePtrProxy<Actor>, CombatHandlePtrProxy<Actor> >(
	const CombatHandlePtrProxy<Actor>& arArg1, const CombatHandlePtrProxy<Actor>& arArg2)
{
	struct {
		CombatHandlePtrProxy<Actor>::Slot first;
		CombatHandlePtrProxy<Actor>::Slot second;
	} slots;
	arArg2.Resolve(slots.second);
	Actor* first = arArg1.ResolveScratch(slots.first);
	CheckDistanceProxy result;
	result.distanceSquared = CalculateDistanceSquared(first, slots.second.ptr);
	result.flags = 0;
	return result;
}
}   // namespace ns_CombatUtilities_CheckDistance_CombatHandlePtrProxy

// @f4 0x1411912d0  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_07bf5ba0 {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};

struct Actor {
  char form[0x20];
  BSHandleRefObject handleRef;
};

extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const unsigned &handle, Actor *&reference);

struct HandleList;
struct HandleIterator {
  unsigned *entry;
  HandleIterator(HandleList &list, unsigned index);
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const {
    return entry != other.entry;
  }
};

struct HandleList {
  BSTArrayHeapAllocator storage;
  unsigned *entries() const { return static_cast<unsigned *>(storage.data); }
  BSTArrayBase count;
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.entries() + index;
}

enum VisitAction { Stop, Continue };

struct SearchRegion {
  char bounds[0x90];
  BSTArrayHeapAllocator points;
  BSTArrayBase pointCount;
  LocationPoint *begin() const {
    return !pointCount.size ? 0 : static_cast<LocationPoint *>(points.data);
  }
};
struct ProximityQuery {
  char request[0x78];
  SearchRegion *region;
  char settings[0x48];
  float radius;
};
extern float CombatUtilities_CalculateDistanceSquared_NiPoint3(Actor *, LocationPoint *);
// A lookup retains the actor until the visitor releases the reference.
struct ResolvedActor {
  Actor *retained;
  Actor *actor;
  explicit ResolvedActor(unsigned handle) : retained(0) {
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, retained);
    actor = retained;
  }
  Actor *get() const { return actor; }
};
struct ProximityVisitor {
  ProximityQuery *query;
  bool outside(Actor *actor) const {
    float distance = CombatUtilities_CalculateDistanceSquared_NiPoint3(actor, query->region->begin());
    return distance > query->radius * query->radius;
  }
  VisitAction operator()(unsigned entry, bool &remove) const {
    ResolvedActor owner(entry);
    Actor *actor = owner.get();
    remove = !actor || outside(actor);
    if (actor)
      actor->handleRef.release();
    return Continue;
  }
};
// src: actor handle lookup, squared-distance test and array removal.
void BSTArray_ConditionalRemove_lambda_07bf5ba0(HandleList &list, const ProximityVisitor &aFunctor,
                   bool abRemoveFast) {
  VisitAction action = Continue;
  HandleIterator curr(list, 0u);
  while (curr != HandleIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = aFunctor(*curr.entry, remove);
    if (remove) {
      if (abRemoveFast) {
        unsigned index = static_cast<unsigned>(curr.entry - list.entries());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.entries(), index, source, moved,
                             sizeof(unsigned));
        --list.count.size;
        curr = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(curr.entry - list.entries());
        if (list.count.size == 1) {
          if (list.entries())
            list.count.size = 0;
        } else {
          unsigned remaining = list.count.size - index - 1;
          list.count.MoveItems(list.entries(), index, index + 1, remaining,
                               sizeof(unsigned));
          --list.count.size;
        }
        curr = HandleIterator(list, index);
      }
    } else {
      ++curr.entry;
    }
  }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_07bf5ba0

// @f4 0x1411914e0  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_2614a4ee {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};

struct Actor {
  char form[0x20];
  BSHandleRefObject handleRef;
};

extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const unsigned &handle, Actor *&reference);

struct HandleList;
struct HandleIterator {
  unsigned *entry;
  HandleIterator(HandleList &list, unsigned index);
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const {
    return entry != other.entry;
  }
};

struct HandleList {
  BSTArrayHeapAllocator storage;
  unsigned *entries() const { return static_cast<unsigned *>(storage.data); }
  BSTArrayBase count;
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.entries() + index;
}

enum VisitAction { Stop, Continue };

struct SearchRegion {
  char bounds[0x90];
  BSTArrayHeapAllocator points;
  BSTArrayBase pointCount;
  LocationPoint *begin() const {
    return !pointCount.size ? 0 : static_cast<LocationPoint *>(points.data);
  }
};
struct ProximityQuery {
  char request[0x40];
  SearchRegion *region;
  char settings[0x48];
  float radius;
};
extern float CombatUtilities_CalculateDistanceSquared_NiPoint3(Actor *, LocationPoint *);
// A lookup retains the actor until the visitor releases the reference.
struct ResolvedActor {
  Actor *retained;
  Actor *actor;
  explicit ResolvedActor(unsigned handle) : retained(0) {
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, retained);
    actor = retained;
  }
  Actor *get() const { return actor; }
};
struct ProximityVisitor {
  ProximityQuery *query;
  bool outside(Actor *actor) const {
    float distance = CombatUtilities_CalculateDistanceSquared_NiPoint3(actor, query->region->begin());
    return distance > query->radius * query->radius;
  }
  VisitAction operator()(unsigned entry, bool &remove) const {
    ResolvedActor owner(entry);
    Actor *actor = owner.get();
    remove = !actor || outside(actor);
    if (actor)
      actor->handleRef.release();
    return Continue;
  }
};
// src: actor handle lookup, squared-distance test and array removal.
void BSTArray_ConditionalRemove_lambda_2614a4ee(HandleList &list, const ProximityVisitor &aFunctor,
                   bool abRemoveFast) {
  VisitAction action = Continue;
  HandleIterator curr(list, 0u);
  while (curr != HandleIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = aFunctor(*curr.entry, remove);
    if (remove) {
      if (abRemoveFast) {
        unsigned index = static_cast<unsigned>(curr.entry - list.entries());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.entries(), index, source, moved,
                             sizeof(unsigned));
        --list.count.size;
        curr = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(curr.entry - list.entries());
        if (list.count.size == 1) {
          if (list.entries())
            list.count.size = 0;
        } else {
          unsigned remaining = list.count.size - index - 1;
          list.count.MoveItems(list.entries(), index, index + 1, remaining,
                               sizeof(unsigned));
          --list.count.size;
        }
        curr = HandleIterator(list, index);
      }
    } else {
      ++curr.entry;
    }
  }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_2614a4ee

// @f4 0x1411916f0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_96_ConstructItems_NiPoint3 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
};

template<unsigned N>
class BSTSmallArrayHeapAllocator {
    unsigned capacityAndLocalFlag;
    union {
        void* heapStorage;
        unsigned char localStorage[N];
    };
protected:
    void* QBuffer() {
        return (capacityAndLocalFlag & 0x80000000u) ? localStorage : heapStorage;
    }
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
    template <class P>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template <> template <>
// src: PC_PDB_2019 0x1411916f0
void BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<96>>::ConstructItems<const NiPoint3&>(unsigned aiStartIndex, unsigned aiCount, const NiPoint3& aP0)
{
    NiPoint3* next = static_cast<NiPoint3*>(QBuffer()) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) NiPoint3(aP0);
}
}   // namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_96_ConstructItems_NiPoint3

// @f4 0x141191820  bscore/BSTArray.inl:1366
namespace ns_BSTArray_ConstructItems_NiPoint3_80 {
template<unsigned N> class BSTSmallArrayHeapAllocator {
    unsigned uiAllocSize : 31;
    unsigned uiUsingInternalBuffer : 1;
    union {
        void* heap;
        unsigned char local[N];
    } Buffer;
public:
    void* GetBuffer() { return uiUsingInternalBuffer ? Buffer.local : Buffer.heap; }
};

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
};

template<class A, class B> struct BSTTuple {
    A first;
    B second;
    BSTTuple(const A& a, const B& b) : first(a), second(b) {}
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class A, class B>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, A aP0, B aP1);
};

template<class T, class Allocator>
template<class A, class B>
// src: PC_PDB_2019 0x141191820
void BSTArray<T, Allocator>::ConstructItems(unsigned aiStartIndex, unsigned aiCount, A aP0, B aP1)
{
    T* next = static_cast<T*>(this->GetBuffer()) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) T(aP0, aP1);
}

template void BSTArray<BSTTuple<NiPoint3, float>, BSTSmallArrayHeapAllocator<80>>::ConstructItems(
    unsigned, unsigned, NiPoint3, float);
}   // namespace ns_BSTArray_ConstructItems_NiPoint3_80

// @f4 0x141191950  game/ai/combat/CombatBehaviorTree.inl:178
namespace ns_CombatBehaviorTree_CreateConditionalNode_CombatBehaviorContextRangedMovement {
// Heap that node allocations come from, and its initialisation flag.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextRangedMovement;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint32_t size, uint32_t alignment, bool clear);
void CombatBehaviorTreeNode_ctor(void* node);

// Node with a vtable, a 64-bit value and a flag byte, 0x38 bytes.
struct TreeNode {
    void* vtable;
    void* RefCount;
    void* pNative;
    void* pRenderer;
    void* pParent;
    uint64_t value;
    bool flag;
};

static inline void* AllocateFromHeap(uint32_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// Allocates a node, constructs its base, and stores the flag and a copy of the source value.
TreeNode* CombatBehaviorTree_CreateConditionalNode_CombatBehaviorContextRangedMovement(const uint64_t* arCondition, bool abFail)
{
    TreeNode* node = static_cast<TreeNode*>(AllocateFromHeap(0x38));
    if (node != 0) {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextRangedMovement;
        node->value = *arCondition;
        node->flag = abFail;
        return node;
    }
    return 0;
}
}   // namespace ns_CombatBehaviorTree_CreateConditionalNode_CombatBehaviorContextRangedMovement

// @f4 0x1411919e0  game/ai/combat/CombatBehaviorTree.inl:186
namespace ns_CombatBehaviorTree_CreateContext_CombatBehaviorContextRangedMovement {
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

// src: RTTI
class CombatBehaviorContextRangedMovement;

// src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeCreateContextNode();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node that creates the combat context)
template <class Context>
CombatBehaviorTreeNode* CombatBehaviorTreeCreateContextNode<Context>::Create()
{
    return new CombatBehaviorTreeCreateContextNode<Context>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeCreateContextNode<CombatBehaviorContextRangedMovement>::Create();
}   // namespace ns_CombatBehaviorTree_CreateContext_CombatBehaviorContextRangedMovement

// @f4 0x141191a60  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorCrouch {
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
class CombatBehaviorCrouch;
// src: RTTI
class CombatBehaviorCheckRangedTarget;
// src: RTTI
template <class First, class Second>
class CombatBehaviorComposite;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorComposite<CombatBehaviorCrouch, CombatBehaviorCheckRangedTarget> >::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorCrouch

// @f4 0x141191ad0  game/ai/combat/CombatBehaviorTree.inl:109
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorMovementIdle_CombatBehaviorCheckRangedTarget {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// Stand-in for CombatBehaviorTreeCreateContextNodeBase (src: RTTI); its default constructor is CombatBehaviorTreeNode_ctor.
class CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor
{
public:
    CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor() throw();
    virtual ~CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* memory);

    char pad08[0x28 - 0x8];
};


class CombatBehaviorCheckRangedTarget;
namespace CombatBehaviorTree { class CombatBehaviorAttacker; }

template <class A, class B> class CombatBehaviorComposite;
template <class F, class C> class CombatBehaviorFunc1 { public: F function; uint64_t extra; };

template <class Composite, class Expression>
class CombatBehaviorTreeNodeObject1 : public CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor
{
public:
    CombatBehaviorTreeNodeObject1(const Expression& e) : expression(e) {}
    virtual ~CombatBehaviorTreeNodeObject1();
    Expression expression;
};

typedef CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorCheckRangedTarget> Comp;
typedef CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor*), CombatBehaviorTree::CombatBehaviorAttacker> > Expr;

CombatBehaviorTreeNodeObject1<Comp, Expr>* CombatBehaviorTree_CreateObject_CombatBehaviorCheckRangedTarget(const Expr* arData1)
{
    return new CombatBehaviorTreeNodeObject1<Comp, Expr>(*arData1);
}
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorMovementIdle_CombatBehaviorCheckRangedTarget

// @f4 0x141191b60  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorAcquireOptimalRange {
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

class CombatBehaviorAcquireOptimalRange;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorAcquireOptimalRange>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorAcquireOptimalRange

// @f4 0x141191bd0  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorAdjustRange {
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

class CombatBehaviorAdjustRange;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorAdjustRange>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorAdjustRange

// @f4 0x141191c40  game/ai/combat/CombatBehaviorTree.inl:119
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorChangeResourcePriority {
extern uint8_t CombatBehaviorTreeNodeObject2_vftable_CombatBehaviorChangeResourcePriority[];
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatBehaviorTreeNode_ctor(uint64_t);
uint64_t MemoryManager_Allocate(uint64_t, uint32_t, uint64_t, uint64_t);
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void BSFixedString_ctor_2(uint64_t, uint64_t);

uint64_t * CombatBehaviorTree_CreateObject_CombatBehaviorChangeResourcePriority(uint64_t arData1,uint32_t *arData2)
{
  uint64_t *value1;

  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)((uint64_t)&MemoryManager_Instance_uiinitFence));
  }
  value1 = (uint64_t *)MemoryManager_Allocate((uint64_t)(MemoryManager_Instance_cbuffer), (uint32_t)(0x38), (uint64_t)(0), (uint64_t)(0));
  if (value1 != (uint64_t *)0x0) {
    CombatBehaviorTreeNode_ctor((uint64_t)(value1));
    *value1 = (uint64_t)CombatBehaviorTreeNodeObject2_vftable_CombatBehaviorChangeResourcePriority;
    BSFixedString_ctor_2((uint64_t)(value1 + 5), (uint64_t)(arData1));
    *(uint32_t *)(value1 + 6) = *arData2;
    return value1;
  }
  return (uint64_t *)0x0;
}
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorChangeResourcePriority

// @f4 0x141191ce0  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorMaintainOptimalRange {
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

class CombatBehaviorMaintainOptimalRange;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorMaintainOptimalRange>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorMaintainOptimalRange

// @f4 0x141191d50  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorStrafe {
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

class CombatBehaviorStrafe;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorStrafe>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorStrafe

// @f4 0x141191de0  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorAcquireOptimalRange {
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
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorAcquireOptimalRange

// @f4 0x141191e10  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorAdjustRange {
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
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorAdjustRange

// @f4 0x141191e40  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorChangeResourcePriority {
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
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorChangeResourcePriority

// @f4 0x141191e70  game/ai/combat/CombatBehaviorStack.inl:138
struct StackEntry
{
	uint8_t  unk00[0x18];
	uint32_t dataSize;  // 18
};

struct StackRecord
{
	void CombatBehaviorContextRangedMovement_dtor();  // destroy the record in place
};

// src: reasoned - pops the top record off a byte stack (records are 8-byte headers plus 4-aligned data).
struct RecordStack
{
	StackEntry* BSTSingletonImplicit_QInstance_CombatBehaviorContextRangedMovement();  // top entry
	void CombatBehaviorStack_Deallocate_CombatBehaviorContextRangedMovement();

	uint8_t* data;    // 00
	uint32_t unk08;   // 08
	uint32_t offset;  // 0C
};

void RecordStack::CombatBehaviorStack_Deallocate_CombatBehaviorContextRangedMovement()
{
	uint32_t size = ((BSTSingletonImplicit_QInstance_CombatBehaviorContextRangedMovement()->dataSize + 3) & ~3u) + 8;
	reinterpret_cast<StackRecord*>(data + (offset - size))->CombatBehaviorContextRangedMovement_dtor();
	offset -= (size + 3) & ~3u;
}

// @f4 0x141191eb0  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorMaintainOptimalRange {
class NiRefObject
{
public:
    virtual void v00();
    virtual void DeleteThis();          // 0x08

    volatile long refCount;             // 0x08 (overlapping: the second field after the vptr)
};

struct Item
{
    ~Item()
    {
        NiRefObject* p = object;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            p->DeleteThis();
    }
    NiRefObject* object;        // 0x00
    char pad08[0x18];
};

struct CombatBehaviorStack
{
    char* pBuffer;                         // 0x00
    char pad08[4];
    uint32_t uiSize;                      // 0x0c

    void CombatBehaviorStack_Deallocate_CombatBehaviorMaintainOptimalRange();
};

void CombatBehaviorStack::CombatBehaviorStack_Deallocate_CombatBehaviorMaintainOptimalRange()
{
    Item* item = (Item*)(pBuffer + (uiSize - 0x20));
    item->~Item();
    uiSize -= 0x20;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorMaintainOptimalRange

// @f4 0x141191ee0  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorStrafe {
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
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorStrafe

// @f4 0x141191f10  bscore/bstarrayalg.h:197
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindWordKeyAt8Stride18FromIndex(const BSTArrayHeapAllocator* entries, const uint16_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint16_t* data = static_cast<const uint16_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 12 + 4] == *key) {
            result = i;
        }
    }
    return result;
}

// @f4 0x141191f60  bscore/bstarrayalg.h:197
namespace ns_Find_lambda_900d899a {
// Element of the lookup array: a 16-bit key at 0x08 in a 24-byte record.
struct LookupEntry
{
    uint64_t unk00;
    uint16_t key;
    uint64_t unk10;
};

// Dynamic array of LookupEntry: heap block at 0x00, element count at 0x10.
class LookupEntryArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

// Returns the index of the first element at or after start whose key equals
// *value, or -1 when no element matches.
int Find_lambda_900d899a(LookupEntryArray* arArray, const uint16_t* arValue, uint32_t aiStartIndex)
{
    int found = -1;
    for (uint32_t i = aiStartIndex; i < arArray->size; ++i)
    {
        if (found != -1)
            break;
        if (static_cast<LookupEntry*>(arArray->data)[i].key == *arValue)
            found = static_cast<int>(i);
    }
    return found;
}
}   // namespace ns_Find_lambda_900d899a

// @f4 0x141191fb0  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_3290223c {
namespace BSContainer {
// What a for-each functor tells the loop.  src: modding community (Buffout 4 PDB)
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

namespace CombatMathUtilities {

// A shape the combat code tests against: a type and flags, then the shape data.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned (0xA0 bytes, type at +2, flags at +3)
struct GenericShape {
    uint8_t pad00[2];
    uint8_t type;
    uint8_t inverted : 1;  // src: reasoned (the test passes when the result differs from this bit)
    uint8_t flagBits : 6;
    uint8_t disabled : 1;  // src: reasoned (skipped shapes have the top bit set)
    uint8_t pad04[0x9C];
};

// Tests one shape against another (one function for each pair of shape types).  src: reasoned
typedef bool (*ShapeTestFunction)(const GenericShape& a, const GenericShape& b);

}

// The shape test functions, indexed by the two shape types.  src: reasoned (a table of tables)
extern CombatMathUtilities::ShapeTestFunction** CombatMathUtilities_pCheckIntersectionFunctionArray;

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? localData : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

template <class T, class Allocator>
class BSTArray;

// _lambda_3290223cd5ff946312795df45d89ae39_: stops at the first flagged shape whose test result differs from its inverted bit (its type has no name in C++).
struct ShapeTest3290223cd5ff946312795df45d89ae39 {
    const CombatMathUtilities::GenericShape& other;

    BSContainer::ForEachResult operator()(const CombatMathUtilities::GenericShape& shape) const
    {
        if (!shape.disabled) {
            return BSContainer::kContinue;
        }
        bool hit = CombatMathUtilities_pCheckIntersectionFunctionArray[shape.type][other.type](shape, other);
        if (hit == shape.inverted) {
            return BSContainer::kContinue;
        }
        return BSContainer::kStop;
    }
};

// BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>
template <>
class BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> > : public BSTSmallArrayHeapAllocator<320> {
public:
    typedef CombatMathUtilities::GenericShape* iterator;

    iterator begin() { return size == 0 ? 0 : static_cast<iterator>(GetData()); }
    iterator end() { return size == 0 ? 0 : static_cast<iterator>(GetData()) + size; }

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_3290223cd5ff946312795df45d89ae39_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult BSTArray_ForEach_lambda_3290223c(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::BSTArray_ForEach_lambda_3290223c<ShapeTest3290223cd5ff946312795df45d89ae39>(ShapeTest3290223cd5ff946312795df45d89ae39& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    iterator it = begin();
    iterator last = end();
    for (; it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_3290223c

// @f4 0x141192080  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_e522cdb2 {
struct ConditionTarget
{
    uint16_t unk00;
    uint8_t kind;
};

struct ConditionEntry
{
    uint16_t unk00;
    uint8_t kind;
    uint8_t flags;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
};

typedef bool (*ConditionTest)(const ConditionEntry* entry, const ConditionTarget* target);

extern ConditionTest** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct ConditionList
{
    uint32_t capacity;
    uint32_t unk04;
    union
    {
        ConditionEntry* heap;
        ConditionEntry local[2];
    };
    uint32_t size;

    ConditionEntry* GetData() { return (capacity & 0x80000000) ? local : heap; }
    ConditionEntry* begin() { return size == 0 ? 0 : GetData(); }
    ConditionEntry* end() { return size == 0 ? 0 : GetData() + size; }

    int BSTArray_ForEach_lambda_e522cdb2(const ConditionTarget* const* target);
};

int ConditionList::BSTArray_ForEach_lambda_e522cdb2(const ConditionTarget* const* functor)
{
    int result = 1;
    for (ConditionEntry& entry : *this)
    {
        if (!(entry.flags & 0x80))
        {
            const ConditionTarget* current = *functor;
            uint32_t passed = CombatMathUtilities_pCheckIntersectionFunctionArray[entry.kind][current->kind](&entry, current);
            if (static_cast<uint8_t>(passed) == static_cast<uint8_t>(entry.flags & 1))
            {
                result = 0;
                break;
            }
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_e522cdb2

// @f4 0x141192340  game/ai/combat/CombatBehaviorStack.h:97
namespace ns_CombatBehaviorStack_GetObjectSize_CombatBehaviorContextRangedMovement {
struct UnkStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct* BSTSingletonImplicit_QInstance_CombatBehaviorContextRangedMovement();

extern "C" uint32_t CombatBehaviorStack_GetObjectSize_CombatBehaviorContextRangedMovement()
{
    UnkStruct* ptr = BSTSingletonImplicit_QInstance_CombatBehaviorContextRangedMovement();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 8;
    return val;
}
}   // namespace ns_CombatBehaviorStack_GetObjectSize_CombatBehaviorContextRangedMovement

// @f4 0x141192360  game/ai/combat/CombatBehaviorStack.h:50
namespace ns_CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextRangedMovement {
struct UnkStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct* BSTSingletonImplicit_QInstance_CombatBehaviorContextRangedMovement();

extern "C" uint32_t CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextRangedMovement()
{
    UnkStruct* ptr = BSTSingletonImplicit_QInstance_CombatBehaviorContextRangedMovement();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 8;
    return val;
}
}   // namespace ns_CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextRangedMovement

// @f4 0x1411923c0  bscore/bstarrayalg.inl:99
namespace ns_QuickSort_NiPoint3_80 {
extern "C" uint32_t ArrayPartitionRecursive_NiPoint3_80(void* self, void* a, uint32_t b, uint32_t c);
extern "C" void ArrayQuickSortRecursive_NiPoint3_80(void* self, void* a, uint32_t b, uint32_t c);

struct Cls {
    uint8_t unk00[0x58];
    uint32_t unk58;
};

extern "C" void QuickSort_NiPoint3_80(Cls* arArray, void* arFunctor)
{
    uint32_t esi = arArray->unk58;
    if (esi <= 1) {
        return;
    }
    uint32_t esi2 = esi - 1;
    if (esi2 == 0) {
        return;
    }
    uint32_t edi = ArrayPartitionRecursive_NiPoint3_80(arArray, arFunctor, 0, esi2);
    if (edi != 0) {
        ArrayQuickSortRecursive_NiPoint3_80(arArray, arFunctor, 0, edi - 1);
    }
    if (edi < arArray->unk58 - 1) {
        ArrayQuickSortRecursive_NiPoint3_80(arArray, arFunctor, edi + 1, esi2);
    }
}
}   // namespace ns_QuickSort_NiPoint3_80

// @f4 0x141192480  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTTuple_NiPoint3_float_BSTSmallArrayHeapAllocator_80_ctor {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// A count, then a member at +0x58.  src: reasoned name
struct Holder {
    uint32_t count;
    char unknown004[0x54];
    Member member;

    Holder* BSTArray_BSTTuple_NiPoint3_float_BSTSmallArrayHeapAllocator_80_ctor();
};

void BSTArrayBase_ctor(Member* member);

// Starts the count at 2147483648 and constructs the member.
Holder* Holder::BSTArray_BSTTuple_NiPoint3_float_BSTSmallArrayHeapAllocator_80_ctor()
{
    count = 2147483648;
    BSTArrayBase_ctor(&member);
    return this;
}
}   // namespace ns_BSTArray_BSTTuple_NiPoint3_float_BSTSmallArrayHeapAllocator_80_ctor

// @f4 0x1411924b0  bscore/BSTArray.inl:43
namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_96_ctor {
extern "C" {
    void BSTArrayBase_ctor(void* param);
}

struct TargetObject {
    uint32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint32_t unk_field_8;
    uint32_t unk_field_9;
};

void* BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_96_ctor(TargetObject* self) {
    self->unk_field_0 = 0x80000000;
    BSTArrayBase_ctor((uint8_t*)self + 0x68);
    return self;
}
}   // namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_96_ctor

// @f4 0x141192510  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_BSTTuple_NiPoint3_float_5_ctor {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// A count, then a member at +0x58.  src: reasoned name
struct Holder {
    uint32_t count;
    char unknown004[0x54];
    Member member;

    Holder* BSTSmallArray_BSTTuple_NiPoint3_float_5_ctor();
};

void BSTArrayBase_ctor(Member* member);

// Starts the count at 2147483648 and constructs the member.
Holder* Holder::BSTSmallArray_BSTTuple_NiPoint3_float_5_ctor()
{
    count = 2147483648;
    BSTArrayBase_ctor(&member);
    return this;
}
}   // namespace ns_BSTSmallArray_BSTTuple_NiPoint3_float_5_ctor

// @f4 0x141192540  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_NiPoint3_8_ctor {
extern "C" {
    void BSTArrayBase_ctor(void* param);
}

struct TargetObject {
    uint32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint32_t unk_field_8;
    uint32_t unk_field_9;
};

void* BSTSmallArray_NiPoint3_8_ctor(TargetObject* self) {
    self->unk_field_0 = 0x80000000;
    BSTArrayBase_ctor((uint8_t*)self + 0x68);
    return self;
}
}   // namespace ns_BSTSmallArray_NiPoint3_8_ctor

// @f4 0x1411925a0  game/ai/combat/CombatBehavior.h:112
namespace ns_CombatBehaviorComposite_ctor_CombatBehaviorCheckRangedTarget {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	unsigned int uc;
};

void CombatBehaviorIdle_ctor(Object*, float);

Object* CombatBehaviorComposite_ctor_CombatBehaviorCheckRangedTarget(Object* apThis)
{
	CombatBehaviorIdle_ctor(apThis, 0.25f);
	apThis->u8 = 0xff7fffff;
	apThis->uc = 0xff7fffff;
	return apThis;
}
}   // namespace ns_CombatBehaviorComposite_ctor_CombatBehaviorCheckRangedTarget

// @f4 0x1411925d0
namespace ns_CombatBehaviorContext_CombatBehaviorContextRangedMovement_ctor {
void CombatStaticBlackboard_ctor_CombatBehaviorContextRangedMovement(void* apThis);

void* CombatBehaviorContext_CombatBehaviorContextRangedMovement_ctor(void* apThis)
{
	CombatStaticBlackboard_ctor_CombatBehaviorContextRangedMovement(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextRangedMovement_ctor

// @f4 0x141192620
namespace ns_CombatBehaviorStaticBlackboard_ctor_CombatBehaviorContextRangedMovement {
void CombatStaticBlackboard_ctor_CombatBehaviorContextRangedMovement(void* apThis);

void* CombatBehaviorStaticBlackboard_ctor_CombatBehaviorContextRangedMovement(void* apThis)
{
	CombatStaticBlackboard_ctor_CombatBehaviorContextRangedMovement(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorStaticBlackboard_ctor_CombatBehaviorContextRangedMovement

// @f4 0x141192640  game/ai/combat/CombatBehaviorTreeNode.h:224
namespace ns_CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorContextRangedMovement {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned char u30;
};

struct Arg1
{
	unsigned __int64 u0;
};

extern void* CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextRangedMovement[];
void CombatBehaviorTreeNode_ctor();

Object* CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorContextRangedMovement(Object* apThis, Arg1* arCondition, unsigned char abFail)
{
	CombatBehaviorTreeNode_ctor();
	apThis->pVtable = CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextRangedMovement;
	apThis->u28 = arCondition->u0;
	apThis->u30 = (unsigned char)((unsigned char)abFail);
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorContextRangedMovement

// @f4 0x141192690
namespace ns_CombatBehaviorTreeCreateContextNode_ctor_CombatBehaviorContextRangedMovement {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeCreateContextNode_vftable_CombatBehaviorContextRangedMovement[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeCreateContextNode_ctor_CombatBehaviorContextRangedMovement();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeCreateContextNode_ctor_CombatBehaviorContextRangedMovement()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeCreateContextNode_vftable_CombatBehaviorContextRangedMovement;
    return this;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_ctor_CombatBehaviorContextRangedMovement

// @f4 0x1411926c0  game/ai/combat/CombatBehaviorTreeNode.h:110
namespace ns_CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorCheckRangedTarget {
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
extern void* CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorCheckRangedTarget[];

Object* CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorComposite(Object* apThis, Source* arData1)
{
	CombatBehaviorTreeNode_ctor(apThis, arData1);
	apThis->pVtable = CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorCheckRangedTarget;
	apThis->u28 = arData1->u0;
	apThis->u30 = arData1->u8;
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorCheckRangedTarget

// @f4 0x141192700  game/ai/combat/CombatBehaviorTreeNode.h:122
namespace ns_CombatBehaviorTreeNodeObject2_ctor_CombatBehaviorChangeResourcePriority {
uint64_t CombatBehaviorTreeNode_ctor();
uint64_t BSFixedString_ctor_2(uint64_t, uint64_t);

extern unsigned char CombatBehaviorTreeNodeObject2_vftable_CombatBehaviorChangeResourcePriority[];

uint64_t CombatBehaviorTreeNodeObject2_ctor_CombatBehaviorChangeResourcePriority(uint64_t self, uint64_t arData1, uint64_t arData2)
{
    CombatBehaviorTreeNode_ctor();
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(CombatBehaviorTreeNodeObject2_vftable_CombatBehaviorChangeResourcePriority);
    BSFixedString_ctor_2(self + 0x28, arData1);
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arData2);
    *reinterpret_cast<uint32_t*>(self + 0x30) = value4;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObject2_ctor_CombatBehaviorChangeResourcePriority

// @f4 0x141192750
namespace ns_CombatBehaviorTreeNodeObject_ctor_CombatBehaviorComposite {
extern const char CombatBehaviorTreeNodeObject_vftable_CombatBehaviorComposite[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObject_ctor_CombatBehaviorComposite(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObject_vftable_CombatBehaviorComposite;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_ctor_CombatBehaviorComposite

// @f4 0x141192780
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorAcquireOptimalRange_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObject_CombatBehaviorAcquireOptimalRange_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_CombatBehaviorAcquireOptimalRange_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_CombatBehaviorAcquireOptimalRange_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObject_CombatBehaviorAcquireOptimalRange_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorAcquireOptimalRange_ctor

// @f4 0x1411927b0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorAdjustRange_ctor {
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorAdjustRange_vftable[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObject_CombatBehaviorAdjustRange_ctor(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObject_CombatBehaviorAdjustRange_vftable;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorAdjustRange_ctor

// @f4 0x1411927e0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorMaintainOptimalRange_ctor {
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorMaintainOptimalRange_vftable[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObject_CombatBehaviorMaintainOptimalRange_ctor(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObject_CombatBehaviorMaintainOptimalRange_vftable;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorMaintainOptimalRange_ctor

// @f4 0x141192810
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorStrafe_ctor {
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorStrafe_vftable[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObject_CombatBehaviorStrafe_ctor(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObject_CombatBehaviorStrafe_vftable;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorStrafe_ctor

// @f4 0x141192840
namespace ns_CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorCrouch {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorCrouch[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorCrouch();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorCrouch()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorCrouch;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorCrouch

// @f4 0x141192870
namespace ns_CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorMovementIdle_CombatBehaviorCheckRangedTarget {
extern const char CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorMovementIdle_CombatBehaviorCheckRangedTarget[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorMovementIdle_CombatBehaviorCheckRangedTarget(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorMovementIdle_CombatBehaviorCheckRangedTarget;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorMovementIdle_CombatBehaviorCheckRangedTarget

// @f4 0x1411928a0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireOptimalRange_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorAcquireOptimalRange[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireOptimalRange_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireOptimalRange_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorAcquireOptimalRange;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireOptimalRange_ctor

// @f4 0x1411928d0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdjustRange_ctor {
extern const char CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdjustRange_vftable[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdjustRange_ctor(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdjustRange_vftable;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdjustRange_ctor

// @f4 0x141192900
namespace ns_CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorChangeResourcePriority {
extern const char CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorChangeResourcePriority[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorChangeResourcePriority(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorChangeResourcePriority;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorChangeResourcePriority

// @f4 0x141192930
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMaintainOptimalRange_ctor {
extern const char CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorMaintainOptimalRange[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObjectBase_CombatBehaviorMaintainOptimalRange_ctor(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorMaintainOptimalRange;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMaintainOptimalRange_ctor

// @f4 0x141192960
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorStrafe_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_CombatBehaviorStrafe_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_CombatBehaviorStrafe_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_CombatBehaviorStrafe_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_CombatBehaviorStrafe_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorStrafe_ctor

// @f4 0x141192990  game/ai/combat/CombatBehaviorTreeNode.h:281
namespace ns_CombatBehaviorTreeValueNodeT_ctor_CombatBehaviorUnaryExpression_ActorState {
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
extern const void* const CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorUnaryExpression_ActorState[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorUnaryExpression@V?$CombatBehaviorMemberFunc@VActor@@P8ActorState@@EBA_NXZ@@UOpNot@@@@@@@@6B@
LocalCombatBehaviorTreeValueNodeT* ConstructCombatBehaviorTreeValueNodeT(LocalCombatBehaviorTreeValueNodeT* object, const CombatBehaviorExpressionMemberFunc8& arValue, void* apNode)
{
    CombatBehaviorTreeNode_ctor(object);
    object->value = apNode;
    object->vtable = CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorUnaryExpression_ActorState;
    object->expression = arValue;
    return object;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_ctor_CombatBehaviorUnaryExpression_ActorState

// @f4 0x1411929e0  game/ai/combat/CombatBehaviorTreeNode.h:281
namespace ns_CombatBehaviorTreeValueNodeT_ctor_CombatBehaviorFunc2_CombatBehaviorTarget {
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
extern const void* const CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorFunc2_CombatBehaviorTarget[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@MV?$CombatBehaviorExpression@V?$CombatBehaviorFunc2@P6AMPEAVActor@@0@ZVCombatBehaviorAttacker@CombatBehaviorTree@@VCombatBehaviorTarget@3@@@@@@@6B@
LocalCombatBehaviorTreeValueNodeT* ConstructCombatBehaviorTreeValueNodeT(LocalCombatBehaviorTreeValueNodeT* object, const CombatBehaviorExpressionMemberFunc16& arValue, void* apNode)
{
    CombatBehaviorTreeNode_ctor(object);
    object->value = apNode;
    object->vtable = CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorFunc2_CombatBehaviorTarget;
    object->expression = arValue;
    return object;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_ctor_CombatBehaviorFunc2_CombatBehaviorTarget

// @f4 0x141192a40  game/ai/combat/CombatBlackboard.inl:580
namespace ns_CombatStaticBlackboard_ctor_CombatBehaviorContextRangedMovement {
// src: reasoned name. One field of a data layout: it constructs its part of the block (virtual slot 3).
class LayoutField {
public:
    virtual void Unk00();
    virtual void GetObjectSize();
    virtual void Unk02();
    virtual void Construct(void* part);  // 03 (reasoned name)

    char unk08[8];
    uint32_t offset;  // 10
};

// src: reasoned name. A data layout: its fields and the size of the block they describe.
struct DataLayout {
    LayoutField** fields;  // 00
    uint32_t capacity;     // 08
    char unk0C[4];
    uint32_t count;        // 10
    char unk14[4];
    uint32_t size;         // 18
};

// src: reasoned name. An object whose data block at +0x8 is described by a layout.
struct LayoutData8 {
    char unk00[0x8];
    char block[1];  // 8
};

DataLayout* BSTSingletonImplicit_QInstance_CombatBehaviorContextRangedMovement();  // the layout of the block

// src: reasoned name (one instance of a template). Clears the block and lets every field of the layout construct
// its part; returns the object.
LayoutData8* CombatStaticBlackboard_ctor_CombatBehaviorContextRangedMovement(LayoutData8* object)
{
    DataLayout* layout = BSTSingletonImplicit_QInstance_CombatBehaviorContextRangedMovement();
    if (layout->count) {
        memset(object->block, 0, layout->size);
        for (uint32_t i = 0; i < layout->count; ++i) {
            LayoutField* field = layout->fields[i];
            field->Construct(reinterpret_cast<char*>(object) + field->offset);
        }
    }
    return object;
}
}   // namespace ns_CombatStaticBlackboard_ctor_CombatBehaviorContextRangedMovement

// @f4 0x141192ac0  game/ai/combat/CombatBlackboard.inl:526
namespace ns_CombatStaticBlackboardMember_ctor_CombatBehaviorContextRangedMovement {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned int u10;
};

extern void* CombatStaticBlackboardMember_vftable_CombatBehaviorContextRangedMovement[];
void CombatBlackboardMemberBase_ctor();
unsigned __int64 BSTSingletonImplicit_QInstance_CombatBehaviorContextRangedMovement();
void CombatStaticBlackboardMemberArray_AddMember_CombatBehaviorContextRangedMovement(unsigned __int64, Object*, unsigned int);

Object* CombatStaticBlackboardMember_ctor_CombatBehaviorContextRangedMovement(Object* apThis)
{
	CombatBlackboardMemberBase_ctor();
	apThis->pVtable = CombatStaticBlackboardMember_vftable_CombatBehaviorContextRangedMovement;
	apThis->u10 = 0;
	unsigned __int64 combatBehaviorContextRangedMovement = BSTSingletonImplicit_QInstance_CombatBehaviorContextRangedMovement();
	CombatStaticBlackboardMemberArray_AddMember_CombatBehaviorContextRangedMovement(combatBehaviorContextRangedMovement, apThis, 8);
	return apThis;
}
}   // namespace ns_CombatStaticBlackboardMember_ctor_CombatBehaviorContextRangedMovement

// @f4 0x141192b00
namespace ns_CombatStaticBlackboardMemberArray_ctor_CombatBehaviorContextRangedMovement {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* CombatStaticBlackboardMemberArray_ctor_CombatBehaviorContextRangedMovement(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_CombatStaticBlackboardMemberArray_ctor_CombatBehaviorContextRangedMovement

// @f4 0x141192c00  game/ai/combat/CombatBehaviorRangedMovement.cpp:104
namespace ns_CombatBehaviorTreeRangedMovement_ctor {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeRangedMovement {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeRangedMovement (src: RTTI)
extern const void* const CombatBehaviorTreeRangedMovement_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);

// src: RTTI + STRING "RangedMovement": constructor of CombatBehaviorTreeRangedMovement
CombatBehaviorTreeRangedMovement* ConstructCombatBehaviorTreeRangedMovement(CombatBehaviorTreeRangedMovement* tree)
{
    CombatBehaviorTree_ctor(tree, "RangedMovement");
    tree->vtable = CombatBehaviorTreeRangedMovement_vftable;
    return tree;
}
}   // namespace ns_CombatBehaviorTreeRangedMovement_ctor

// @f4 0x141192c30  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTTuple_NiPoint3_float_BSTSmallArrayHeapAllocator_80_dtor {
// BSTArray_BSTTuple_NiPoint3_float_BSTSmallArrayHeapAllocator_80_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTArray_BSTTuple_NiPoint3_float_BSTSmallArrayHeapAllocator_80_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 58
};

void SmallArray::BSTArray_BSTTuple_NiPoint3_float_BSTSmallArrayHeapAllocator_80_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_BSTTuple_NiPoint3_float_BSTSmallArrayHeapAllocator_80_dtor

// @f4 0x141192c70  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_96_dtor {
// The count and storage core of a small-array allocator with an inline buffer.  src: PDB 1.10.155
struct BSTSmallArrayHeapAllocatorCore {
    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    union {
        NiPoint3 InternalBuffer[8];
        void* pExternal;
    } Buffer;
};

// A small array: the allocator followed by the element count.  src: PDB 1.10.155
struct BSTSmallArrayExtendedBuffer {
    BSTSmallArrayHeapAllocatorCore Core;
    BSTArrayBase Base;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(BSTSmallArrayHeapAllocatorCore* pCore);
void BSTArrayBase_dtor(BSTArrayBase* pBase);

// BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<96> >::~BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<96> >  // src: PDB 1.10.155
void BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_96_dtor(BSTSmallArrayExtendedBuffer* pThis)
{
    void* pBuffer;
    if (pThis->Core.uiUsingInternalBuffer)
        pBuffer = pThis->Core.Buffer.InternalBuffer;
    else
        pBuffer = pThis->Core.Buffer.pExternal;
    if (pBuffer != nullptr)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(&pThis->Core);
        pThis->Base.size = 0;
    }
    BSTArrayBase_dtor(&pThis->Base);
}
}   // namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_96_dtor

// @f4 0x141192cd0
namespace ns_BSTSmallArray_BSTTuple_NiPoint3_float_5_dtor {
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(void*);
extern void BSTArrayBase_dtor(void*);

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    uint32_t f00;           // +0x00 tag bits
    char pad1[4];           // Q4 debt (0x04-0x07)
    void* f08;              // +0x08 link
    char pad2[0x48];        // Q4 debt (0x10-0x57)
    uint32_t f58;           // +0x58

    void BSTSmallArray_BSTTuple_NiPoint3_float_5_dtor();
};

void Cls::BSTSmallArray_BSTTuple_NiPoint3_float_5_dtor()
{
    void* p = (f00 & 0x80000000u) ? (void*)&f08 : f08;
    if (p) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        f58 = 0;
    }
    BSTArrayBase_dtor(&f58);
}
}   // namespace ns_BSTSmallArray_BSTTuple_NiPoint3_float_5_dtor

// @f4 0x141192d10
namespace ns_BSTSmallArray_NiPoint3_8_dtor {
// BSTSmallArray_NiPoint3_8_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTSmallArray_NiPoint3_8_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 68
};

void SmallArray::BSTSmallArray_NiPoint3_8_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_NiPoint3_8_dtor

// @f4 0x141192d50
namespace ns_CombatBehaviorContext_CombatBehaviorContextRangedMovement_dtor {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

PointerArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextRangedMovement(void* object);

void CombatBehaviorContext_CombatBehaviorContextRangedMovement_dtor(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance_CombatBehaviorContextRangedMovement(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextRangedMovement_dtor

// @f4 0x141192db0
namespace ns_CombatBehaviorStaticBlackboard_dtor_CombatBehaviorContextRangedMovement {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

PointerArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextRangedMovement(void* object);

void CombatBehaviorStaticBlackboard_dtor_CombatBehaviorContextRangedMovement(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance_CombatBehaviorContextRangedMovement(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace ns_CombatBehaviorStaticBlackboard_dtor_CombatBehaviorContextRangedMovement

// @f4 0x141192e40
namespace ns_CombatBehaviorTreeNodeObject2_dtor_CombatBehaviorChangeResourcePriority {
struct Object {
    uint8_t pad0[0x28];
    uintptr_t vtable;
};

void BSFixedString_dtor(Object* obj);
void CombatBehaviorTreeNode_dtor(Object* obj);

void CombatBehaviorTreeNodeObject2_dtor_CombatBehaviorChangeResourcePriority(Object* obj)
{
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 0x28));
    CombatBehaviorTreeNode_dtor(obj);
}
}   // namespace ns_CombatBehaviorTreeNodeObject2_dtor_CombatBehaviorChangeResourcePriority

// @f4 0x141192f40  game/ai/combat/CombatBlackboard.inl:601
namespace ns_CombatStaticBlackboard_dtor_CombatBehaviorContextRangedMovement {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

PointerArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextRangedMovement(void* object);

void CombatStaticBlackboard_dtor_CombatBehaviorContextRangedMovement(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance_CombatBehaviorContextRangedMovement(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace ns_CombatStaticBlackboard_dtor_CombatBehaviorContextRangedMovement

// @f4 0x141192fb0
namespace ns_CombatStaticBlackboardMemberArray_dtor_CombatBehaviorContextRangedMovement {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void CombatStaticBlackboardMemberArray_dtor_CombatBehaviorContextRangedMovement();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::CombatStaticBlackboardMemberArray_dtor_CombatBehaviorContextRangedMovement()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_CombatStaticBlackboardMemberArray_dtor_CombatBehaviorContextRangedMovement

// @f4 0x141193130
namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_80 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTArrayBase_IAllocatorFunctor_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_80(void** self, uint32_t flags) {
    *self = BSTArrayBase_IAllocatorFunctor_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_80

// @f4 0x141193180
namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorContextRangedMovement {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorContextRangedMovement;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T> class CombatBehaviorTreeConditionalNode;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextRangedMovement, bool (CombatBehaviorContextRangedMovement::*)()>>>* object);  // CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextRangedMovement, bool (CombatBehaviorContextRangedMovement::*)()>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextRangedMovement, bool (CombatBehaviorContextRangedMovement::*)()>>>'s vtable, .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextRangedMovement@@P81@EAA_NXZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextRangedMovement, bool (CombatBehaviorContextRangedMovement::*)()>>>* object, unsigned int flags)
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
}   // namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorContextRangedMovement

// @f4 0x1411931e0
namespace ns_CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorContextRangedMovement {
struct ManagedObject;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void CombatBehaviorTreeNode_dtor(ManagedObject* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

ManagedObject* CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorContextRangedMovement(ManagedObject* object, uint32_t flags)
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
}   // namespace ns_CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorContextRangedMovement

// @f4 0x141193240
namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorCheckRangedTarget {
struct MemoryManager;
struct CombatBehaviorNode;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void CombatBehaviorTreeNode_dtor(CombatBehaviorNode* node);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

CombatBehaviorNode* CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorComposite(CombatBehaviorNode* node, uint32_t flags)
{
    CombatBehaviorTreeNode_dtor(node);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
    }
    return node;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorCheckRangedTarget

// @f4 0x1411932a0
namespace ns_CombatBehaviorTreeNodeObject2_scalar_deleting_dtor_CombatBehaviorChangeResourcePriority {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSFixedString_dtor(void* ptr);
void CombatBehaviorTreeNode_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* CombatBehaviorTreeNodeObject2_scalar_deleting_dtor_CombatBehaviorChangeResourcePriority(uint8_t* self, uint32_t flags) {
    BSFixedString_dtor(self + 40);
    CombatBehaviorTreeNode_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObject2_scalar_deleting_dtor_CombatBehaviorChangeResourcePriority

// @f4 0x141193310
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorComposite {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorCheckRangedTarget;

class CombatBehaviorCrouch;

template <class T0, class T1> class CombatBehaviorComposite;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorComposite<CombatBehaviorCrouch, CombatBehaviorCheckRangedTarget>>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorComposite<CombatBehaviorCrouch, CombatBehaviorCheckRangedTarget>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorComposite<CombatBehaviorCrouch, CombatBehaviorCheckRangedTarget>>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@V?$CombatBehaviorComposite@VCombatBehaviorCrouch@@VCombatBehaviorCheckRangedTarget@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorComposite<CombatBehaviorCrouch, CombatBehaviorCheckRangedTarget>>* object, unsigned int flags)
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
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorComposite

// @f4 0x141193370
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorAcquireOptimalRange {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorAcquireOptimalRange;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorAcquireOptimalRange>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorAcquireOptimalRange>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorAcquireOptimalRange>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorAcquireOptimalRange@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorAcquireOptimalRange>* object, unsigned int flags)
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
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorAcquireOptimalRange

// @f4 0x1411933d0
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorAdjustRange {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorAdjustRange;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorAdjustRange>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorAdjustRange>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorAdjustRange>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorAdjustRange@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorAdjustRange>* object, unsigned int flags)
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
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorAdjustRange

// @f4 0x141193430
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorMaintainOptimalRange {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorMaintainOptimalRange;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorMaintainOptimalRange>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorMaintainOptimalRange>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorMaintainOptimalRange>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorMaintainOptimalRange@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorMaintainOptimalRange>* object, unsigned int flags)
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
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorMaintainOptimalRange

// @f4 0x141193490
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorStrafe_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorStrafe;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorStrafe>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorStrafe>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorStrafe>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorStrafe@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorStrafe>* object, unsigned int flags)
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
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorStrafe_scalar_deleting_dtor

// @f4 0x1411934f0
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorCrouch {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorCheckRangedTarget;

class CombatBehaviorCrouch;

template <class T0, class T1> class CombatBehaviorComposite;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorCrouch, CombatBehaviorCheckRangedTarget>>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorCrouch, CombatBehaviorCheckRangedTarget>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorCrouch, CombatBehaviorCheckRangedTarget>>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@V?$CombatBehaviorComposite@VCombatBehaviorCrouch@@VCombatBehaviorCheckRangedTarget@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorCrouch, CombatBehaviorCheckRangedTarget>>* object, unsigned int flags)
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorCrouch

// @f4 0x141193550
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorRangedMovement {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorCheckRangedTarget;

class CombatBehaviorMovementIdle;

template <class T0, class T1> class CombatBehaviorComposite;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorCheckRangedTarget>>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorCheckRangedTarget>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorCheckRangedTarget>>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@V?$CombatBehaviorComposite@VCombatBehaviorMovementIdle@@VCombatBehaviorCheckRangedTarget@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorCheckRangedTarget>>* object, unsigned int flags)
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorRangedMovement

// @f4 0x1411935b0
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorAcquireOptimalRange {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorAcquireOptimalRange;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireOptimalRange>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireOptimalRange>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireOptimalRange>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorAcquireOptimalRange@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireOptimalRange>* object, unsigned int flags)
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorAcquireOptimalRange

// @f4 0x141193610
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorAdjustRange {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorAdjustRange;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAdjustRange>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorAdjustRange>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAdjustRange>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorAdjustRange@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAdjustRange>* object, unsigned int flags)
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorAdjustRange

// @f4 0x141193670
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorChangeResourcePriority {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorChangeResourcePriority;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeResourcePriority>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeResourcePriority>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeResourcePriority>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorChangeResourcePriority@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeResourcePriority>* object, unsigned int flags)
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorChangeResourcePriority

// @f4 0x1411936d0
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorMaintainOptimalRange {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorMaintainOptimalRange;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorMaintainOptimalRange>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorMaintainOptimalRange>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorMaintainOptimalRange>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorMaintainOptimalRange@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorMaintainOptimalRange>* object, unsigned int flags)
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorMaintainOptimalRange

// @f4 0x141193730
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorStrafe {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorStrafe;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorStrafe>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorStrafe>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorStrafe>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorStrafe@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorStrafe>* object, unsigned int flags)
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorStrafe

// @f4 0x141193790
namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorUnaryExpression_ActorState {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

class ActorState;

struct OpNot;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeValueNodeT;

template <class T0, class T1> class CombatBehaviorUnaryExpression;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>, OpNot>>>* object);  // CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>, OpNot>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>, OpNot>>>'s vtable, .?AV?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorUnaryExpression@V?$CombatBehaviorMemberFunc@VActor@@P8ActorState@@EBA_NXZ@@UOpNot@@@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<Actor, bool (ActorState::*)() const>, OpNot>>>* object, unsigned int flags)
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
}   // namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorUnaryExpression_ActorState

// @f4 0x1411937f0
namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorFunc2_CombatBehaviorTarget {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorFunc2_CombatBehaviorTarget(void* apArg1, int apArg2)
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
}   // namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorFunc2_CombatBehaviorTarget

// @f4 0x141193850
namespace ns_CombatStaticBlackboardMember_scalar_deleting_dtor_CombatBehaviorContextRangedMovement {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class AITimer;

class CombatBehaviorContextBase;

class CombatBehaviorContextRangedMovement;

template <class T0, class T1> class CombatBehaviorStaticBlackboardBase;

template <class T0, class T1> class CombatStaticBlackboardMember;

void CombatBlackboardMemberBase_dtor(CombatStaticBlackboardMember<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement, CombatBehaviorContextBase>, AITimer>* object);  // CombatStaticBlackboardMember<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement, CombatBehaviorContextBase>, AITimer>'s destructor

// src: RTTI (slot 0 of CombatStaticBlackboardMember<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement, CombatBehaviorContextBase>, AITimer>'s vtable, .?AV?$CombatStaticBlackboardMember@V?$CombatBehaviorStaticBlackboardBase@VCombatBehaviorContextRangedMovement@@VCombatBehaviorContextBase@@@@VAITimer@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatStaticBlackboardMember<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextRangedMovement, CombatBehaviorContextBase>, AITimer>* object, unsigned int flags)
{
    CombatBlackboardMemberBase_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatStaticBlackboardMember_scalar_deleting_dtor_CombatBehaviorContextRangedMovement

// @f4 0x1411938b0
namespace ns_CombatBehaviorAcquireOptimalRange_scalar_deleting_dtor {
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

void* CombatBehaviorAcquireOptimalRange_scalar_deleting_dtor(void** self, uint32_t flags) {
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
}   // namespace ns_CombatBehaviorAcquireOptimalRange_scalar_deleting_dtor

// @f4 0x141193920
namespace ns_CombatBehaviorAdjustRange_scalar_deleting_dtor {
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

void* CombatBehaviorAdjustRange_scalar_deleting_dtor(void** self, uint32_t flags) {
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
}   // namespace ns_CombatBehaviorAdjustRange_scalar_deleting_dtor

// @f4 0x141193990
namespace ns_CombatBehaviorChangeResourcePriority_scalar_deleting_dtor {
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

void* CombatBehaviorChangeResourcePriority_scalar_deleting_dtor(void** self, uint32_t flags) {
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
}   // namespace ns_CombatBehaviorChangeResourcePriority_scalar_deleting_dtor

// @f4 0x141193a00
namespace ns_CombatBehaviorContextRangedMovement_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorContextRangedMovement_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorContextRangedMovement_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorContextRangedMovement_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorContextRangedMovement_scalar_deleting_dtor

// @f4 0x141193a60
namespace ns_CombatBehaviorMaintainOptimalRange_scalar_deleting_dtor {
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

void* CombatBehaviorMaintainOptimalRange_scalar_deleting_dtor(void** self, uint32_t flags) {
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
}   // namespace ns_CombatBehaviorMaintainOptimalRange_scalar_deleting_dtor

// @f4 0x141193ad0
namespace ns_CombatBehaviorStrafe_scalar_deleting_dtor {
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

void* CombatBehaviorStrafe_scalar_deleting_dtor(void** self, uint32_t flags) {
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
}   // namespace ns_CombatBehaviorStrafe_scalar_deleting_dtor

// @f4 0x141193b40  game/ai/combat/CombatBehavior.inl:39
namespace ns_CombatBehaviorComposite_Abort_CombatBehaviorCrouch {
struct Context
{
    char pad00[0x14c];
    int32_t state;          // 0x14c
};

extern __declspec(thread) Context* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(Context* context);

void CombatBehaviorComposite_Abort_CombatBehaviorCrouch()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
    if (CombatBehaviorController_pCurrentThread->state == 1)
        CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorComposite_Abort_CombatBehaviorCrouch

// @f4 0x141193b90  game/ai/combat/CombatBehavior.inl:39
namespace ns_CombatBehaviorComposite_Abort_CombatBehaviorMovementIdle_CombatBehaviorCheckRangedTarget {
// CombatBehaviorComposite_Abort_CombatBehaviorMovementIdle_CombatBehaviorCheckRangedTarget: runs CombatBehaviorThread_Ascend on the thread's current context, and once more when that context's state at
// +0x14C is 1. The context is a thread-local placeholder global; its type is a private stand-in.

struct ThreadContext
{
    uint8_t unknown000[0x14C];
    int32_t state;
};

extern __declspec(thread) ThreadContext* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(ThreadContext* context);

void CombatBehaviorComposite_Abort_CombatBehaviorMovementIdle_CombatBehaviorCheckRangedTarget()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
    if (CombatBehaviorController_pCurrentThread->state == 1)
        CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorComposite_Abort_CombatBehaviorMovementIdle_CombatBehaviorCheckRangedTarget

// @f4 0x141193be0  game/ai/combat/CombatBehaviorContext.inl:23
namespace ns_CombatBehaviorContext_CombatBehaviorContextRangedMovement_Abort {
// Abort for the ranged-movement combat behavior context.

class CombatBehaviorContextRangedMovement;

template <class T>
class CombatBehaviorContext
{
public:
    void Abort();
    void Fail();

    uint8_t unk000[0x148];
    uint32_t state;                 // 0x148
    uint8_t unk14c[4];
    uint32_t flags;                 // 0x150
    uint8_t unk154[0xc];
    CombatBehaviorContext* target;  // 0x160
};

static inline bool IsAbortFlagSet(uint32_t flags)
{
    return ((flags >> 3) & 1) != 0;
}

extern __declspec(thread) CombatBehaviorContext<CombatBehaviorContextRangedMovement>* CombatBehaviorController_pCurrentThread;

// src: PDB 1.10.155
void CombatBehaviorContext<CombatBehaviorContextRangedMovement>::Abort()
{
    CombatBehaviorContext* context = CombatBehaviorController_pCurrentThread;
    if (context->state == 2)
    {
        uint32_t flags = context->flags;
        if (IsAbortFlagSet(flags))
        {
            CombatBehaviorContext* other = context->target;
            if (other == 0 || other->state != 2)
            {
                context->state = 0;
                context->flags = flags & ~0x8u;
            }
        }
    }
    Fail();
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextRangedMovement_Abort

// @f4 0x141193c50  game/ai/combat/CombatBehaviorTreeNode.inl:287
namespace ns_CombatBehaviorTreeCreateContextNode_Abort_CombatBehaviorContextRangedMovement {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorContext_CombatBehaviorContextRangedMovement_Abort(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeCreateContextNode_Abort_CombatBehaviorContextRangedMovement(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeCreateContextNode_Abort_CombatBehaviorContextRangedMovement(BehaviorThread* apThread)
{
    CombatBehaviorContext_CombatBehaviorContextRangedMovement_Abort(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_Abort_CombatBehaviorContextRangedMovement

// @f4 0x141193c60  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorCrouch {
// CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorCrouch: runs CombatBehaviorThread_Ascend on the thread's current context, and once more when that context's state at
// +0x14C is 1. The context is a thread-local placeholder global; its type is a private stand-in.

struct ThreadContext
{
    uint8_t unknown000[0x14C];
    int32_t state;
};

extern __declspec(thread) ThreadContext* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(ThreadContext* context);

void CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorCrouch()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
    if (CombatBehaviorController_pCurrentThread->state == 1)
        CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorCrouch

// @f4 0x141193cb0  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorMovementIdle_CombatBehaviorCheckRangedTarget {
// CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorMovementIdle_CombatBehaviorCheckRangedTarget: runs CombatBehaviorThread_Ascend on the thread's current context, and once more when that context's state at
// +0x14C is 1. The context is a thread-local placeholder global; its type is a private stand-in.

struct ThreadContext
{
    uint8_t unknown000[0x14C];
    int32_t state;
};

extern __declspec(thread) ThreadContext* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(ThreadContext* context);

void CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorMovementIdle_CombatBehaviorCheckRangedTarget()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
    if (CombatBehaviorController_pCurrentThread->state == 1)
        CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorMovementIdle_CombatBehaviorCheckRangedTarget

// @f4 0x141193d00  game/ai/combat/CombatBehaviorTreeNode.inl:48
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorAcquireOptimalRange;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireOptimalRange>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireOptimalRange>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}

// @f4 0x141193d30  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdjustRange_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorAdjustRange;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAdjustRange>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAdjustRange>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdjustRange_Abort

// @f4 0x141193d60  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorChangeResourcePriority {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorChangeResourcePriority;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeResourcePriority>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeResourcePriority>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorChangeResourcePriority

// @f4 0x141193d90  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorMaintainOptimalRange {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorMaintainOptimalRange;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorMaintainOptimalRange>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorMaintainOptimalRange>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorMaintainOptimalRange

// @f4 0x141193dc0  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorStrafe_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorStrafe;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorStrafe>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorStrafe>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorStrafe_Abort

// @f4 0x141193df0  bscore/BSTArray.inl:584
namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_96_Add {
struct Functor {
    void* m_o0;
    void* m_o8;
};


struct Obj {
    uint32_t m_o0;
    uint8_t m_o4[0x4];
    NiPoint3* m_o8;
    uint8_t m_o10[0x58];
    uint8_t m_o68;
};

extern void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_96_vftable;
extern uint32_t BSTArrayBase_AddUninitialized(void*, void*, uint32_t, uint32_t);

uint32_t BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_96_Add(Obj* self, NiPoint3* aValue) {
    Functor functor;
    functor.m_o0 = &BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_96_vftable;
    functor.m_o8 = self;
    uint32_t idx = BSTArrayBase_AddUninitialized(&self->m_o68, &functor, self->m_o0 & 0x7FFFFFFF, 0xc);
    if (idx != 0xFFFFFFFF) {
        NiPoint3* base = (self->m_o0 & 0x80000000)
            ? reinterpret_cast<NiPoint3*>(&self->m_o8)
            : self->m_o8;
        NiPoint3* dst = &base[idx];
        if (dst) {
            dst->x = aValue->x;
            dst->y = aValue->y;
            dst->z = aValue->z;
        }
    }
    return idx;
}
}   // namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_96_Add

// @f4 0x141193e80  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_NiPoint3_80 {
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
class Array : public BSTSmallArrayHeapAllocator<0x50>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_NiPoint3_80();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_NiPoint3_80()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x50> > functor(this);
    return AddUninitialized(functor, oldCapacity, 16);
}
}   // namespace ns_BSTArray_AddUninitialized_NiPoint3_80

// @f4 0x141193ec0  bscore/BSTArray.inl:731
namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_96_AddUninitialized {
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
class Array : public BSTSmallArrayHeapAllocator<0x60>, public BSTArrayBase {
public:
    uint32_t BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_96_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_96_AddUninitialized()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x60> > functor(this);
    return AddUninitialized(functor, oldCapacity, 12);
}
}   // namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_96_AddUninitialized

// @f4 0x141193f00  bscore/BSTArray.h:838
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_80_Allocate {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_80_Allocate(Obj* self, int auiSize, int auiElemSize) { BSTSmallArrayHeapAllocatorCore_Allocate(self->m_value, auiSize, auiElemSize, 80); }
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_80_Allocate

// @f4 0x141193f10  bscore/BSTSmallArray.inl:36
namespace ns_BSTSmallArrayHeapAllocator_80_Allocate {
void BSTSmallArrayHeapAllocatorCore_Allocate(void*, void*, void*, int);

void BSTSmallArrayHeapAllocator_80_Allocate(void* apArg1, void* auiMinNewSize, void* auiElemSize)
{
    BSTSmallArrayHeapAllocatorCore_Allocate(apArg1, auiMinNewSize, auiElemSize, 0x50);
}
}   // namespace ns_BSTSmallArrayHeapAllocator_80_Allocate

// @f4 0x141193f20  game/ai/combat/CombatBlackboard.inl:697
namespace ns_CombatBehaviorStaticBlackboardBase_AllocateBuffer_CombatBehaviorContextRangedMovement {
struct Obj {
    char m_pad_0[0x8];
    char m_arr[1];
};

extern "C" void memset_2(void*, int, int);
void CombatBehaviorStaticBlackboardBase_AllocateBuffer_CombatBehaviorContextRangedMovement(Obj* self, int auiSize) { memset_2(self->m_arr, 0, auiSize); }
}   // namespace ns_CombatBehaviorStaticBlackboardBase_AllocateBuffer_CombatBehaviorContextRangedMovement

// @f4 0x141193f50  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTTuple_NiPoint3_float_BSTSmallArrayHeapAllocator_80_Clear {
// The block of a BSTSmallArray: up to N bytes stored inline, else on the heap.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    void* GetData() { return (capacity & 0x80000000) ? local : heap; }

    uint32_t capacity;          // 0x00: high bit set = stored inline
    union
    {
        void* heap;
        char local[N];
    };                          // 0x08
};

class SmallArray : public BSTSmallArrayHeapAllocator<0x50>
{
public:
    void BSTSmallArrayHeapAllocatorCore_Deallocate();       // allocator Deallocate
    void BSTArray_BSTTuple_NiPoint3_float_BSTSmallArrayHeapAllocator_80_Clear(bool freeMemory);

    BSTArrayBase base;          // 0x58
};

// Empties the array, optionally freeing its heap block.
void SmallArray::BSTArray_BSTTuple_NiPoint3_float_BSTSmallArrayHeapAllocator_80_Clear(bool abFreeMemory)
{
    if (GetData())
    {
        if (abFreeMemory)
            BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_BSTTuple_NiPoint3_float_BSTSmallArrayHeapAllocator_80_Clear

// @f4 0x141193f90  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_96_Clear {
// BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_96_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
};

struct SmallArray {
    void BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_96_Clear(bool a_freeMemory);

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 68
};

void SmallArray::BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_96_Clear(bool abFreeMemory)
{
    if (allocator.Data()) {
        if (abFreeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_96_Clear

// @f4 0x141193fd0  bscore/BSTArray.h:847
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_80_Deallocate {
class PinnedArrayAllocator;
void BSTSmallArrayHeapAllocatorCore_Deallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_80_Deallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_80_Deallocate()
{
    BSTSmallArrayHeapAllocatorCore_Deallocate(allocator);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_80_Deallocate

// @f4 0x141193fe0  bscore/BSTSmallArray.inl:59
namespace ns_BSTSmallArrayHeapAllocator_80_Deallocate {
void BSTSmallArrayHeapAllocatorCore_Deallocate();

void BSTSmallArrayHeapAllocator_80_Deallocate(void)
{
    BSTSmallArrayHeapAllocatorCore_Deallocate();
    return;
}
}   // namespace ns_BSTSmallArrayHeapAllocator_80_Deallocate

// @f4 0x141193ff0  game/ai/combat/CombatBlackboard.inl:706
// Does nothing (an empty override or callback).
void CombatBehaviorStaticBlackboardBase_DeallocateBuffer_CombatBehaviorContextRangedMovement()
{
}

// @f4 0x141194000  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_NiPoint3_80()
{
}

// @f4 0x141194010  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_96_DestructItems()
{
}

// @f4 0x141194020  game/ai/combat/CombatBehavior.inl:17
namespace ns_CombatBehaviorComposite_Enter_CombatBehaviorCrouch {
extern "C" __declspec(thread) void* CombatBehaviorController_pCurrentThread;

extern float fCombatCheckRangedTargetInitialUpdateTime_uValue_str;
extern float AITimer_fTimer;

// Stand-ins (Q5 flagged until include/ has the classes).
struct Tgt141194020 {
    char pad[0x14c];        // Q4 debt
    int f14c;               // +0x14c
};

class Cls141194020 {
public:
    void* u00;              // +0x00
    float f08;              // +0x08
    float f0c;              // +0x0c

    void CombatBehaviorComposite_Enter_CombatBehaviorCrouch();
};

extern void CombatBehaviorCrouch_Enter(Cls141194020*);

void Cls141194020::CombatBehaviorComposite_Enter_CombatBehaviorCrouch()
{
    CombatBehaviorCrouch_Enter(this);
    Tgt141194020* v = (Tgt141194020*)CombatBehaviorController_pCurrentThread;
    if (v->f14c == 1) {
        float b = fCombatCheckRangedTargetInitialUpdateTime_uValue_str;
        float a = AITimer_fTimer;
        f08 = a;
        f0c = b;
    }
}
}   // namespace ns_CombatBehaviorComposite_Enter_CombatBehaviorCrouch

// @f4 0x141194080  game/ai/combat/CombatBehavior.inl:17
namespace ns_CombatBehaviorComposite_Enter_CombatBehaviorMovementIdle_CombatBehaviorCheckRangedTarget {
extern "C" __declspec(thread) void* CombatBehaviorController_pCurrentThread;

extern float fCombatCheckRangedTargetInitialUpdateTime_uValue_str;
extern float AITimer_fTimer;

// Stand-ins (Q5 flagged until include/ has the classes).
struct Tgt141194080 {
    char pad[0x14c];        // Q4 debt
    int f14c;               // +0x14c
};

class Cls141194080 {
public:
    void* u00;              // +0x00
    float f08;              // +0x08
    float f0c;              // +0x0c

    void CombatBehaviorComposite_Enter_CombatBehaviorMovementIdle_CombatBehaviorCheckRangedTarget();
};

extern void CombatBehaviorMovementIdle_Enter(Cls141194080*);

void Cls141194080::CombatBehaviorComposite_Enter_CombatBehaviorMovementIdle_CombatBehaviorCheckRangedTarget()
{
    CombatBehaviorMovementIdle_Enter(this);
    Tgt141194080* v = (Tgt141194080*)CombatBehaviorController_pCurrentThread;
    if (v->f14c == 1) {
        float b = fCombatCheckRangedTargetInitialUpdateTime_uValue_str;
        float a = AITimer_fTimer;
        f08 = a;
        f0c = b;
    }
}
}   // namespace ns_CombatBehaviorComposite_Enter_CombatBehaviorMovementIdle_CombatBehaviorCheckRangedTarget

// @f4 0x1411940e0  game/ai/combat/CombatBehaviorTreeNode.inl:214
namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorContextRangedMovement {
typedef uint64_t code_t(...);


extern __declspec(thread) uint8_t CombatBehaviorController_pCurrentThread;
void CombatBehaviorThread_Ascend(int64_t a1);
void CombatBehaviorThread_Descend_uint(int64_t a1,uint32_t a2);

void CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorContextRangedMovement(int64_t self,int64_t apThread)
{
  int64_t l1;
  int64_t *pl2;
  char c3;
  int64_t *pl4;

  l1 = *(int64_t *) ((int64_t)&CombatBehaviorController_pCurrentThread);
  pl2 = *(int64_t **)(l1 + 0x128);
  pl4 = pl2 + 3;
  if ((*(uint32_t *)(pl2 + 2) & 0x80000000) == 0) {
    pl4 = (int64_t *)(*(int64_t **)(l1 + 0x128))[3];
  }
  c3 = (char)((**(code_t **)(self + 0x28)) ((uint64_t)*(uint32_t *)(pl4 + (uint64_t)*(uint32_t *)(l1 + 0x130) * 2 + 1) + *(*(int64_t **)(l1 + 0x128))));
  if (c3 != '\0') {
    CombatBehaviorThread_Descend_uint(apThread,0);
    return;
  }
  if (*(char *)(self + 0x30) != '\0') {
    *(uint32_t *)&((fields::CombatBehaviorThread *)apThread)->eStatus = 1;
  }
  CombatBehaviorThread_Ascend(apThread);
  return;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorContextRangedMovement

// @f4 0x141194260  game/ai/combat/CombatBehaviorTreeNode.inl:107
namespace ns_CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorCheckRangedTarget {
typedef float (*Callback)(__int64);
extern float fCombatCheckRangedTargetInitialUpdateTime_uValue_str;
extern float AITimer_fTimer;
extern __declspec(thread) __int64 CombatBehaviorController_pCurrentThread;
void CombatBehaviorStack_CheckBuffer(__int64, int);
void CombatBehaviorIdle_ctor(__int64, float);
__int64 CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(__int64);
void CombatBehaviorMovementIdle_Enter(__int64);

void CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorCheckRangedTarget(__int64 obj, __int64 apThread)
{
    float f;
    unsigned int value = (unsigned int)*(int *)&((fields::CombatBehaviorThread *)apThread)->Stack_uiSize + 16;
    CombatBehaviorStack_CheckBuffer(apThread, value);
    unsigned int value2 = *(int *)&((fields::CombatBehaviorThread *)apThread)->Stack_uiSize;
    *(int *)&((fields::CombatBehaviorThread *)apThread)->Stack_uiSize = value;
    __int64 ptr = value2 + *(__int64*)apThread;
    if (ptr != 0) {
        CombatBehaviorIdle_ctor(ptr, ((Callback)*(__int64*)(obj + 0x28))(CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(obj + 48)));
        *(int*)(ptr + 8) = -8388609;
        *(int*)(ptr + 0xc) = -8388609;
    }
    __int64 ptr2 = (unsigned int)*(int *)&((fields::CombatBehaviorThread *)apThread)->uiStackPosition + *(__int64*)apThread;
    CombatBehaviorMovementIdle_Enter(ptr2);
    if (*(int*)(CombatBehaviorController_pCurrentThread + 0x14c) == 1) {
        f = fCombatCheckRangedTargetInitialUpdateTime_uValue_str;
        *(float*)(ptr2 + 8) = AITimer_fTimer;
        *(float*)(ptr2 + 0xc) = f;
    }
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorCheckRangedTarget

// @f4 0x141194320  game/ai/combat/CombatBehaviorTreeNode.inl:119
namespace ns_CombatBehaviorTreeNodeObject2_Enter_CombatBehaviorChangeResourcePriority {
struct CombatBehaviorThread;
struct Object;

struct CombatBehaviorThread
{
	unsigned __int64 Stack_pBuffer;
	char pad08[0x4];
	unsigned int Stack_uiSize;
	char pad10[0x110];
	unsigned int uiStackPosition;
};

struct Object
{
	char pad00[0x28];
	Member28_Object k28;
	unsigned int u30;
};

void CombatBehaviorStack_CheckBuffer(CombatBehaviorThread*, unsigned int);
void CombatBehaviorChangeResourcePriority_ctor(unsigned __int64, void*, unsigned int);
void CombatBehaviorChangeResourcePriority_Enter(unsigned __int64);

void CombatBehaviorTreeNodeObject2_Enter_CombatBehaviorChangeResourcePriority(Object* apThis, CombatBehaviorThread* apThread)
{
	unsigned int v0 = apThread->Stack_uiSize + 0x10;
	CombatBehaviorStack_CheckBuffer(apThread, v0);
	unsigned int v1 = apThread->Stack_uiSize;
	apThread->Stack_uiSize = v0;
	unsigned __int64 v2 = (unsigned __int64)v1 + apThread->Stack_pBuffer;
	if ((v2))
	{
	CombatBehaviorChangeResourcePriority_ctor(v2, &apThis->k28, apThis->u30);
	}
	CombatBehaviorChangeResourcePriority_Enter((unsigned __int64)apThread->uiStackPosition + apThread->Stack_pBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObject2_Enter_CombatBehaviorChangeResourcePriority

// @f4 0x141194380  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_Enter_CombatBehaviorComposite {
// Pushes a fresh limits record (all four values at the lowest float) on the buffer, prepares the buffer's current
// frame (+0x120 offset; CombatBehaviorCrouch_Enter) and, when the thread's context (thread-local at +0x8f0) is in mode 1 (+0x14c),
// gives the frame the default values AITimer_fTimer and fCombatCheckRangedTargetInitialUpdateTime_uValue_str. The owning object (`this`) isn't used. Real
// names unknown.

extern const float AITimer_fTimer;
extern const float fCombatCheckRangedTargetInitialUpdateTime_uValue_str;

struct Context141194380
{
    char unk000[0x14c];
    uint32_t mode;   // 14c
};

extern __declspec(thread) Context141194380* CombatBehaviorController_pCurrentThread;   // the thread's current context

struct Limits141194380
{
    Limits141194380()
    {
        values[0] = -3.402823466e+38f;
        values[1] = -3.402823466e+38f;
        values[2] = -3.402823466e+38f;
        values[3] = -3.402823466e+38f;
    }

    float values[4];
};

struct Frame141194380
{
    void CombatBehaviorCrouch_Enter();

    char unk00[0x08];
    float first;    // 08
    float second;   // 0c
};

struct CombatBehaviorThread
{
    void CombatBehaviorStack_CheckBuffer(uint32_t size);   // reserves `size` bytes

    template <class T>
    void PushNew()
    {
        uint32_t newSize = size + sizeof(T);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        new (Stack_pBuffer + offset) T();
    }

    Frame141194380* GetFrame() { return (Frame141194380*)(Stack_pBuffer + uiStackPosition); }

    char* Stack_pBuffer;             // 000
    uint32_t Stack_uiBufferSize;         // 008
    uint32_t size;          // 00c
    char unk010[0x120 - 0x10];
    uint32_t uiStackPosition;   // 120
};

struct Node141194380
{
    void Enter(CombatBehaviorThread* buffer);
};

void Node141194380::Enter(CombatBehaviorThread* apThread)
{
    apThread->PushNew<Limits141194380>();
    Frame141194380* frame = apThread->GetFrame();
    frame->CombatBehaviorCrouch_Enter();
    if (CombatBehaviorController_pCurrentThread->mode == 1) {
        float second = fCombatCheckRangedTargetInitialUpdateTime_uValue_str;
        frame->first = AITimer_fTimer;
        frame->second = second;
    }
}
}   // namespace ns_CombatBehaviorTreeNodeObject_Enter_CombatBehaviorComposite

// @f4 0x141194420  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorAcquireOptimalRange_Enter {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorAcquireOptimalRange_Enter(void* ptr);

struct Cls_141194420 {
    void* unk00;
    uint8_t unk08[0x4];
    uint32_t unk0c;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObject_CombatBehaviorAcquireOptimalRange_Enter(Cls_141194420* self, Cls_141194420* apThread)
{
    uint32_t ebx = apThread->unk0c + 0x10;
    CombatBehaviorStack_CheckBuffer(apThread, ebx);
    uint32_t ecx = apThread->unk0c;
    apThread->unk0c = ebx;
    uint8_t* rcx = static_cast<uint8_t*>(apThread->unk00) + ecx;
    if (rcx != nullptr) {
        *reinterpret_cast<uint64_t*>(rcx) = 0;
        *reinterpret_cast<uint32_t*>(rcx + 8) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(rcx + 0xc) = 0xff7fffff;
    }
    uint32_t ecx2 = apThread->unk120;
    void* ptr = static_cast<uint8_t*>(apThread->unk00) + ecx2;
    CombatBehaviorAcquireOptimalRange_Enter(ptr);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorAcquireOptimalRange_Enter

// @f4 0x141194480  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorAdjustRange_Enter {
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
class CombatBehaviorAdjustRange {
public:
    // The data it keeps on the behavior stack (8 bytes).  src: reasoned
    struct Context {
        // src: reasoned (the values the game stores, in its order)
        Context()
        {
            value00 = 0;
        }

        uint64_t value00;
    };

    // CombatBehaviorAdjustRange::Enter  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorAdjustRange_Enter();
};

// A behavior tree node that runs a T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Pushes T's data and enters the current T.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorAdjustRange>::Enter(CombatBehaviorThread* apThread)
{
    apThread->stack.Allocate<CombatBehaviorAdjustRange::Context>();
    apThread->GetObject<CombatBehaviorAdjustRange>()->CombatBehaviorAdjustRange_Enter();
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorAdjustRange_Enter

// @f4 0x1411944d0  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorMaintainOptimalRange_Enter {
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
class CombatBehaviorMaintainOptimalRange {
public:
    // The data it keeps on the behavior stack (32 bytes).  src: reasoned
    struct Context {
        // src: reasoned (the values the game stores, in its order)
        Context()
        {
            value00 = 0;
            value08 = -3.402823466e+38f;
            value0C = -3.402823466e+38f;
        }

        uint64_t value00;
        float value08;
        float value0C;
        uint8_t pad10[0x10];
    };

    // CombatBehaviorMaintainOptimalRange::Enter  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorMaintainOptimalRange_Enter();
};

// A behavior tree node that runs a T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Pushes T's data and enters the current T.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorMaintainOptimalRange>::Enter(CombatBehaviorThread* apThread)
{
    apThread->stack.Allocate<CombatBehaviorMaintainOptimalRange::Context>();
    apThread->GetObject<CombatBehaviorMaintainOptimalRange>()->CombatBehaviorMaintainOptimalRange_Enter();
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorMaintainOptimalRange_Enter

// @f4 0x141194530  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorStrafe_Enter {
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
class CombatBehaviorStrafe {
public:
    // The data it keeps on the behavior stack (8 bytes).  src: reasoned
    struct Context {
        // src: reasoned (the values the game stores, in its order)
        Context()
        {
            value00 = 0;
        }

        uint64_t value00;
    };

    // CombatBehaviorStrafe::Enter  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStrafe_Enter();
};

// A behavior tree node that runs a T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Pushes T's data and enters the current T.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorStrafe>::Enter(CombatBehaviorThread* apThread)
{
    apThread->stack.Allocate<CombatBehaviorStrafe::Context>();
    apThread->GetObject<CombatBehaviorStrafe>()->CombatBehaviorStrafe_Enter();
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorStrafe_Enter

// @f4 0x141194580  game/ai/combat/CombatBehaviorTreeNode.inl:332
namespace ns_CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorContextRangedMovement {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        // The object, or none when the pointer has no stack.  src: reasoned
        template <class T>
        T* Get() const { return stack ? reinterpret_cast<T*>(stack->buffer + offset) : 0; }

        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Puts a copy of value on top of the stack.  src: reasoned
    template <class T>
    void Push(const T& value)
    {
        uint32_t newSize = size + sizeof(T);
        CombatBehaviorStack_CheckBuffer(newSize);
        T* slot = reinterpret_cast<T*>(buffer + size);
        size = newSize;
        *slot = value;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorTreeNode;
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_uint(uint32_t child);

    CombatBehaviorStack stack;
    uint8_t pad010[0x108];
    uint32_t lastObjectOffset;  // src: reasoned (the new context is the object at this offset minus one)
    uint8_t pad11c[0xC];
    CombatBehaviorStack::ObjectPtr context;
    CombatBehaviorTreeNode* activeNode;  // src: reasoned (compared before and after the context's Enter)
    uint8_t pad140[0x8];
    uint32_t state;  // src: reasoned (1: do not descend)
};

// The context CombatBehaviorContextRangedMovement behaviors run in.  src: RTTI
class CombatBehaviorContextRangedMovement {
public:
    // CombatBehaviorContextRangedMovement::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorContextRangedMovement_Enter();
    void Enter() { CombatBehaviorContextRangedMovement_Enter(); }
    // Nothing to do here for this context.  src: reasoned
    void Update() {}
};

// A tree node that makes a new context for its children.  src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode {
public:
    void EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object);
};

// Saves the thread's context and makes the newest stack object the context. The context starts; unless that changed
// the thread's node, it updates once and the thread enters the first child.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextRangedMovement>::EnterContext(CombatBehaviorThread* apThread, CombatBehaviorStack::ObjectPtr apContextPtr)
{
    apThread->stack.Push(apThread->context);
    CombatBehaviorStack::ObjectPtr newContext = { &apThread->stack, apThread->lastObjectOffset - 1 };
    apThread->context = newContext;
    void* node = apThread->activeNode;
    CombatBehaviorContextRangedMovement* context = apContextPtr.Get<CombatBehaviorContextRangedMovement>();
    context->Enter();
    if (node == apThread->activeNode) {
        context->Update();
        if (apThread->state != 1) {
            apThread->CombatBehaviorThread_Descend_uint(0);
        }
    }
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorContextRangedMovement

// @f4 0x141194650  game/ai/combat/CombatBehaviorTreeNode.inl:297
namespace ns_CombatBehaviorTreeCreateContextNode_Exit_CombatBehaviorContextRangedMovement {
class CombatBehaviorStack
{
public:
    class ObjectPtr
    {
    public:
        template <class T> T* Get() const { return pStack->GetData<T>(uiIndex); }

        CombatBehaviorStack* pStack;
        uint32_t uiIndex;
    };

    CombatBehaviorStackFrame* GetFrames() { return bLocal ? kLocal : pHeap; }
    template <class T> T* GetData(uint32_t uiFrame) { return (T*)(pDataBuffer + GetFrames()[uiFrame].uiDataOffset); }

    template <class T> T Pop()
    {
        uint32_t uiNewSize = uiSize - sizeof(T);
        T* pTop = (T*)(pDataBuffer + uiNewSize);
        T kResult = *pTop;
        uiSize -= sizeof(T);
        return kResult;
    }

    template <class T> void Deallocate()
    {
        uint32_t uiObjectSize = T::GetStackSize();
        T* pObject = (T*)(pDataBuffer + (uiSize - uiObjectSize));
        pObject->~T();
        uiSize -= (uiObjectSize + 3) & ~3u;
    }

    char* pDataBuffer;
    uint32_t uiCapacity;
    uint32_t uiSize;
    uint32_t uiFrameCapacity : 31;
    uint32_t bLocal : 1;
    uint32_t unk14;
    union
    {
        CombatBehaviorStackFrame* pHeap;
        CombatBehaviorStackFrame kLocal[1];
    };
};


class CombatController
{
public:
    void CombatController_ClearStance(); // CombatController::ClearStance (pack callee_names)

    uint8_t pad00[0x48];
    CombatState* pState;
};

class CombatBehaviorController
{
public:
    uint8_t pad00[0x68];
    CombatController* pCombatController;
};

class CombatBehaviorThread
{
public:
    CombatBehaviorStack::ObjectPtr GetCurrentObject() const { return ContextPtr; }

    CombatBehaviorStack Stack;
    uint8_t pad28[0x100];
    CombatBehaviorStack::ObjectPtr ContextPtr;
    uint8_t pad138[0x20];
    CombatBehaviorController* pController;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

struct SingletonArray_141195790
{
    uint8_t pad00[0x18];
    uint32_t uiSize;
};

SingletonArray_141195790* GetSingletonArray_141195790();

class CombatBehaviorContextRangedMovement
{
public:
    ~CombatBehaviorContextRangedMovement();

    static uint32_t GetStackSize() { return ((GetSingletonArray_141195790()->uiSize + 3) & ~3u) + sizeof(CombatBehaviorContextRangedMovement); }

    void Exit()
    {
        CombatBehaviorController_pCurrentThread->pController->pCombatController->CombatController_ClearStance();
    }

    uint8_t pad00[0x8];
};

class CombatBehaviorTreeNode
{
public:
    virtual ~CombatBehaviorTreeNode();
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

template <class T>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeNode
{
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

template <class T>
void CombatBehaviorTreeCreateContextNode<T>::Exit(CombatBehaviorThread* apThread) const
{
    CombatBehaviorStack::ObjectPtr kPrevious = apThread->Stack.Pop<CombatBehaviorStack::ObjectPtr>();
    apThread->GetCurrentObject().Get<T>()->Exit();
    apThread->Stack.Deallocate<T>();
    apThread->ContextPtr = kPrevious;
}

// src: PC_PDB_2019 0x141194650
template class CombatBehaviorTreeCreateContextNode<CombatBehaviorContextRangedMovement>;
}   // namespace ns_CombatBehaviorTreeCreateContextNode_Exit_CombatBehaviorContextRangedMovement

// @f4 0x141194700  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorCrouch {
struct CombatBehaviorThread
{
    uint64_t Stack_pBuffer;
    uint8_t unknown008[0x4];
    uint32_t Stack_uiSize;
    uint8_t unknown010[0x110];
    uint32_t uiStackPosition;
};

void CombatBehaviorCrouch_Exit(uint64_t value);

void CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorCrouch(uint64_t context, CombatBehaviorThread* apThread)
{
    CombatBehaviorCrouch_Exit(apThread->uiStackPosition + apThread->Stack_pBuffer);
    apThread->Stack_uiSize -= 0x10;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorCrouch

// @f4 0x141194730  game/ai/combat/CombatBehaviorTreeNode.inl:25
// Virtual slot 3 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<
// CombatBehaviorMovementIdle, CombatBehaviorCheckRangedTarget>>, the composite
// that waits at an idle position and then checks a ranged target. The slot has
// no name in the symbol table, so it keeps its address-based name here.
// src: RTTI
class CombatBehaviorTreeNodeObjectBase_CombatBehaviorComposite_MovementIdle_CheckRangedTarget
{
public:
    // The behavior object this slot decrements: its vtable pointer, a 32-bit
    // word at 0x8 and the 32-bit word at 0xC that this slot reduces.
    struct BehaviorObject
    {
        int field_08;
        int field_0C;
        virtual int virtual_0();
    };

    void CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorMovementIdle(BehaviorObject *object);
};

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorComposite_MovementIdle_CheckRangedTarget::CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorMovementIdle(BehaviorObject *object)
{
    object->field_0C -= 0x10;
}

// @f4 0x141194740  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireOptimalRange_Exit {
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
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireOptimalRange_Exit(void* owner, CombatBehaviorThread* apThread)
{
    reinterpret_cast<PopStackElement16*>(apThread->Stack_pBuffer + static_cast<uint32_t>(apThread->Stack_uiSize - static_cast<uint32_t>(sizeof(PopStackElement16))))->~PopStackElement16();
    apThread->Stack_uiSize -= sizeof(PopStackElement16);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireOptimalRange_Exit

// @f4 0x141194780  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdjustRange_Exit {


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
class CombatBehaviorAdjustRange {
public:
    // The data it keeps on the behavior stack (8 bytes).  src: reasoned
    struct Context {
        NiPointer<NiRefObject> object00;
    };

    // CombatBehaviorAdjustRange::Exit  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorAdjustRange_Exit();
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void Exit(CombatBehaviorThread* thread);
};

// Leaves the current T and pops its data.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorAdjustRange>::Exit(CombatBehaviorThread* apThread)
{
    apThread->GetObject<CombatBehaviorAdjustRange>()->CombatBehaviorAdjustRange_Exit();
    CombatBehaviorStack& stack = apThread->stack;
    const uint32_t popped = (sizeof(CombatBehaviorAdjustRange::Context) + 3) & ~3u;
    CombatBehaviorAdjustRange::Context* context = reinterpret_cast<CombatBehaviorAdjustRange::Context*>(stack.buffer + (stack.size - popped));
    context->~Context();
    stack.size -= popped;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdjustRange_Exit

// @f4 0x1411947c0  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorChangeResourcePriority {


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
class CombatBehaviorChangeResourcePriority {
public:
    // The data it keeps on the behavior stack (16 bytes).  src: reasoned
    struct Context {
        NiPointer<NiRefObject> object00;
        uint8_t pad08[0x8];
    };

    // CombatBehaviorChangeResourcePriority::Exit  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorChangeResourcePriority_Exit();
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void Exit(CombatBehaviorThread* thread);
};

// Leaves the current T and pops its data.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeResourcePriority>::Exit(CombatBehaviorThread* apThread)
{
    apThread->GetObject<CombatBehaviorChangeResourcePriority>()->CombatBehaviorChangeResourcePriority_Exit();
    CombatBehaviorStack& stack = apThread->stack;
    const uint32_t popped = (sizeof(CombatBehaviorChangeResourcePriority::Context) + 3) & ~3u;
    CombatBehaviorChangeResourcePriority::Context* context = reinterpret_cast<CombatBehaviorChangeResourcePriority::Context*>(stack.buffer + (stack.size - popped));
    context->~Context();
    stack.size -= popped;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorChangeResourcePriority

// @f4 0x141194800  game/ai/combat/CombatBehaviorTreeNode.inl:25
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class RefCountedStackObject {
public:
    virtual ~RefCountedStackObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: reasoned name. A byte stack of fixed-size entries: the block and the byte offset past the top entry.
struct EntryByteStackTop {
    char* data;      // 00
    uint32_t unk08;  // 08
    uint32_t top;    // 0C  byte offset past the top entry
};

// src: reasoned name. A stack entry whose first field holds a reference to an object; destroying it releases that
// reference.
struct ObjectStackEntry {
    ~ObjectStackEntry()
    {
        RefCountedStackObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            held->DeleteThis();
        }
    }

    RefCountedStackObject* object;  // 00
};

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Destroys the top
// 0x20-byte entry, which releases the object it holds, then pops it.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorMaintainOptimalRange_Exit(void* owner, EntryByteStackTop* stack)
{
    reinterpret_cast<ObjectStackEntry*>(stack->data + (stack->top - 0x20))->~ObjectStackEntry();
    stack->top -= 0x20;
}

// @f4 0x141194840  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorStrafe_Exit {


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
class CombatBehaviorStrafe {
public:
    // The data it keeps on the behavior stack (8 bytes).  src: reasoned
    struct Context {
        NiPointer<NiRefObject> object00;
    };

    // CombatBehaviorStrafe::Exit  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStrafe_Exit();
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void Exit(CombatBehaviorThread* thread);
};

// Leaves the current T and pops its data.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorStrafe>::Exit(CombatBehaviorThread* apThread)
{
    apThread->GetObject<CombatBehaviorStrafe>()->CombatBehaviorStrafe_Exit();
    CombatBehaviorStack& stack = apThread->stack;
    const uint32_t popped = (sizeof(CombatBehaviorStrafe::Context) + 3) & ~3u;
    CombatBehaviorStrafe::Context* context = reinterpret_cast<CombatBehaviorStrafe::Context*>(stack.buffer + (stack.size - popped));
    context->~Context();
    stack.size -= popped;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorStrafe_Exit

// @f4 0x141194880  game/ai/combat/CombatBehaviorContext.inl:35
namespace ns_CombatBehaviorContext_CombatBehaviorContextRangedMovement_Fail {
struct ScrapStackEntry_141194880
{
    void* data;            // 00
    unsigned int offset;   // 08
    unsigned int pad0C;    // 0C
};

struct ScrapStackEntryArray_141194880
{
    unsigned int capacity;        // 00, high bit set while the entries are stored locally
    unsigned int pad04;           // 04
    union
    {
        ScrapStackEntry_141194880* heap;
        ScrapStackEntry_141194880 local[16];
    } storage;                    // 08
    unsigned int size;            // 108

    ScrapStackEntry_141194880* GetData() { return (capacity & 0x80000000) ? storage.local : storage.heap; }
    ScrapStackEntry_141194880& operator[](unsigned int i) { return GetData()[i]; }
};

struct CombatBehaviorThread
{
    char* Stack_pBuffer;                   // 000
    unsigned long long unk08;     // 008
    ScrapStackEntryArray_141194880 StackFrameArray; // 010
};

__declspec(thread) extern CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_SetFailed(CombatBehaviorThread* stack, bool flag);
void CombatBehaviorThread_Ascend(CombatBehaviorThread* stack);
void CombatBehaviorThread_Abort(CombatBehaviorThread* stack);

void CombatBehaviorContext_CombatBehaviorContextRangedMovement_Fail(void* address)
{
    CombatBehaviorThread* stack = CombatBehaviorController_pCurrentThread;
    unsigned int index = stack->StackFrameArray.size - 1;
    if (stack->Stack_pBuffer + stack->StackFrameArray[index].offset == address)
    {
        CombatBehaviorThread_SetFailed(stack, true);
        CombatBehaviorThread_Ascend(stack);
    }
    else
    {
        CombatBehaviorThread_Abort(stack);
    }
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextRangedMovement_Fail

// @f4 0x1411948f0  game/ai/combat/CombatBlackboard.inl:568
namespace ns_CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorContextRangedMovement {
struct Entry;

struct EntryArray
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase base;
};

bool FindCombatBlackboardMember(Entry* entry, void* key);

Entry* CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorContextRangedMovement(EntryArray* array, void* arName)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t count = array->base.size;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
        Entry** entries = static_cast<Entry**>(array->storage.data);
        if (FindCombatBlackboardMember(entries[i], arName)) {
            found = i;
        }
    }
    return found != 0xFFFFFFFF ? static_cast<Entry**>(array->storage.data)[found] : 0;
}
}   // namespace ns_CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorContextRangedMovement

// @f4 0x1411949b0  game/ai/combat/CombatBehaviorTreeNode.h:231
namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorContextRangedMovement {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextRangedMovement;
extern unsigned char CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextRangedMovement[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextRangedMovement();

void* CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorContextRangedMovement()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextRangedMovement & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextRangedMovement = CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextRangedMovement | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextRangedMovement, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextRangedMovement);
    }
    return CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextRangedMovement;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorContextRangedMovement

// @f4 0x141194a10  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorCrouch {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCrouch;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCrouch[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCrouch();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorCrouch()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCrouch & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCrouch = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCrouch | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCrouch, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCrouch);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCrouch;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorCrouch

// @f4 0x141194a70  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorComposite {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_2;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorComposite_CombatBehaviorCheckRangedTarget[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorComposite_CombatBehaviorCheckRangedTarget();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorComposite()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_2 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_2 = CombatBehaviorTreeNodeObjectBase_local_static_guard_2 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorComposite_CombatBehaviorCheckRangedTarget, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorComposite_CombatBehaviorCheckRangedTarget);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorComposite_CombatBehaviorCheckRangedTarget;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorComposite

// @f4 0x141194ad0  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorAcquireOptimalRange {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAcquireOptimalRange;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireOptimalRange[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireOptimalRange();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorAcquireOptimalRange()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAcquireOptimalRange & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAcquireOptimalRange = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAcquireOptimalRange | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireOptimalRange, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireOptimalRange);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireOptimalRange;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorAcquireOptimalRange

// @f4 0x141194b30  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdjustRange_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAdjustRange;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAdjustRange[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAdjustRange();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdjustRange_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAdjustRange & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAdjustRange = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAdjustRange | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAdjustRange, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAdjustRange);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAdjustRange;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdjustRange_GetClassType

// @f4 0x141194b90  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorChangeResourcePriority {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorChangeResourcePriority;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeResourcePriority[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeResourcePriority();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorChangeResourcePriority()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorChangeResourcePriority & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorChangeResourcePriority = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorChangeResourcePriority | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeResourcePriority, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeResourcePriority);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeResourcePriority;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorChangeResourcePriority

// @f4 0x141194bf0  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorMaintainOptimalRange {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorMaintainOptimalRange;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMaintainOptimalRange[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMaintainOptimalRange();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorMaintainOptimalRange()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorMaintainOptimalRange & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorMaintainOptimalRange = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorMaintainOptimalRange | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMaintainOptimalRange, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMaintainOptimalRange);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMaintainOptimalRange;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorMaintainOptimalRange

// @f4 0x141194c50  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorStrafe_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorStrafe;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorStrafe_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorStrafe();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorStrafe_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorStrafe & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorStrafe = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorStrafe | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorStrafe_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorStrafe);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorStrafe_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorStrafe_GetClassType

// @f4 0x141194d00  game/ai/combat/CombatBehaviorContext.inl:16
namespace ns_CombatBehaviorContextChild_GetContext_CombatBehaviorContextRangedMovement {
struct ScopedOffsetEntry
{
    void* owner;
    uint32_t offset;
};

struct ScopedOffsetTable
{
    char* base;
    uint64_t unk08;
    uint32_t sizeAndFlags;
    uint32_t unk14;
    ScopedOffsetEntry* entries;
};

struct ScopedOffsetContext
{
    char unk000[0x128];
    ScopedOffsetTable* table;
    uint64_t index;
};

extern __declspec(thread) ScopedOffsetContext* CombatBehaviorController_pCurrentThread;

// src: reasoned name (returns the current thread's entry address within its offset table)
char* GetThreadScopedEntryAddress()
{
    ScopedOffsetContext* context = CombatBehaviorController_pCurrentThread;
    ScopedOffsetTable* table = context->table;
    uint64_t index = context->index;
    ScopedOffsetEntry* entries;
    if (table->sizeAndFlags & 0x80000000)
        entries = (ScopedOffsetEntry*)&table->entries;
    else
        entries = table->entries;
    return table->base + entries[(uint32_t)index].offset;
}
}   // namespace ns_CombatBehaviorContextChild_GetContext_CombatBehaviorContextRangedMovement

// @f4 0x141194d50  game/ai/combat/CombatBlackboard.inl:733
namespace ns_CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorContextRangedMovement {
struct Object
{
    uint8_t pad0[0x18];
    int field;
};

Object* BSTSingletonImplicit_QInstance_CombatBehaviorContextRangedMovement();

int CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorContextRangedMovement()
{
    Object* obj = BSTSingletonImplicit_QInstance_CombatBehaviorContextRangedMovement();
    return obj->field;
}
}   // namespace ns_CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorContextRangedMovement

// @f4 0x141194d70  game/ai/combat/CombatBehaviorContext.inl:67
namespace ns_CombatBehaviorContext_GetObjectExtraSize_CombatBehaviorContextRangedMovement {
struct UnkStruct_1410d8d10 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_1410d8d10* BSTSingletonImplicit_QInstance_CombatBehaviorContextRangedMovement();

extern "C" uint32_t CombatBehaviorContext_GetObjectExtraSize_CombatBehaviorContextRangedMovement()
{
    UnkStruct_1410d8d10* ptr = BSTSingletonImplicit_QInstance_CombatBehaviorContextRangedMovement();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    return val;
}
}   // namespace ns_CombatBehaviorContext_GetObjectExtraSize_CombatBehaviorContextRangedMovement

// @f4 0x141194d90  game/ai/combat/CombatBehaviorTreeNode.h:230
namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorContextRangedMovement {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextRangedMovement;
extern unsigned char CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextRangedMovement[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextRangedMovement();

void* CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorContextRangedMovement()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextRangedMovement & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextRangedMovement = CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextRangedMovement | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextRangedMovement, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextRangedMovement);
    }
    return CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextRangedMovement;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorContextRangedMovement

// @f4 0x141194df0  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorCrouch {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCrouch;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCrouch[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCrouch();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorCrouch()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCrouch & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCrouch = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCrouch | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCrouch, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCrouch);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCrouch;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorCrouch

// @f4 0x141194e50  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorMovementIdle_CombatBehaviorCheckRangedTarget {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_2;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorComposite_CombatBehaviorCheckRangedTarget[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorComposite_CombatBehaviorCheckRangedTarget();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorMovementIdle_CombatBehaviorCheckRangedTarget()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_2 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_2 = CombatBehaviorTreeNodeObjectBase_local_static_guard_2 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorComposite_CombatBehaviorCheckRangedTarget, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorComposite_CombatBehaviorCheckRangedTarget);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorComposite_CombatBehaviorCheckRangedTarget;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorMovementIdle_CombatBehaviorCheckRangedTarget

// @f4 0x141194eb0  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorAcquireOptimalRange {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAcquireOptimalRange;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireOptimalRange[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireOptimalRange();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorAcquireOptimalRange()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAcquireOptimalRange & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAcquireOptimalRange = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAcquireOptimalRange | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireOptimalRange, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireOptimalRange);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireOptimalRange;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorAcquireOptimalRange

// @f4 0x141194f10  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdjustRange_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAdjustRange;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAdjustRange[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAdjustRange();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdjustRange_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAdjustRange & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAdjustRange = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAdjustRange | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAdjustRange, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAdjustRange);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAdjustRange;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdjustRange_GetType

// @f4 0x141194f70  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorChangeResourcePriority {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorChangeResourcePriority;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeResourcePriority[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeResourcePriority();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorChangeResourcePriority()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorChangeResourcePriority & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorChangeResourcePriority = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorChangeResourcePriority | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeResourcePriority, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeResourcePriority);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeResourcePriority;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorChangeResourcePriority

// @f4 0x141194fd0  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorMaintainOptimalRange {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorMaintainOptimalRange;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMaintainOptimalRange[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMaintainOptimalRange();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorMaintainOptimalRange()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorMaintainOptimalRange & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorMaintainOptimalRange = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorMaintainOptimalRange | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMaintainOptimalRange, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMaintainOptimalRange);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMaintainOptimalRange;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorMaintainOptimalRange

// @f4 0x141195030  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorStrafe_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorStrafe;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorStrafe_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorStrafe();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorStrafe_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorStrafe & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorStrafe = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorStrafe | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorStrafe_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorStrafe);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorStrafe_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorStrafe_GetType

// @f4 0x141195090  game/ai/combat/CombatBehaviorTreeNode.h:283
namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorUnaryExpression_ActorState {
// The first part of the actor.
class ActorFirstPart {
public:
    virtual ~ActorFirstPart();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
};



// The actor the behavior tree is running for.
Actor* CombatBehaviorController_GetCurrentAttacker();

// A behavior tree node whose value is the opposite of what a state question answers.
// src: RTTI (CombatBehaviorTreeValueNodeT over a negated ActorState member function)
struct NegatedStateNode {
    typedef bool (ActorState::*StateQuestion)() const;

    uint32_t CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorUnaryExpression_ActorState();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    StateQuestion question;
};

// Asks the running actor's state the question and answers 1 when it says no, 0 when it says yes.
uint32_t NegatedStateNode::CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorUnaryExpression_ActorState()
{
    return !(CombatBehaviorController_GetCurrentAttacker()->*question)();
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorUnaryExpression_ActorState

// @f4 0x1411950d0  game/ai/combat/CombatBehaviorTreeNode.h:283
namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorFunc2_CombatBehaviorTarget {
uint64_t CombatBehaviorTree_CombatBehaviorTarget_operator_cast_Actor(uint64_t);
uint64_t CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(uint64_t);
typedef uint64_t (*HelperCallback_36)(uint64_t, uint64_t);

void CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorFunc2_CombatBehaviorTarget(uint64_t self)
{
    const uint64_t callResult1 = CombatBehaviorTree_CombatBehaviorTarget_operator_cast_Actor((self + 0x39));
    const uint64_t callResult2 = CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(self + 0x38);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x30);
    reinterpret_cast<HelperCallback_36>(value3)(callResult2, callResult1);
    return;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorFunc2_CombatBehaviorTarget

// @f4 0x141195110  game/ai/ActorState.h:70
// Selector of the "Wait To Draw Weapon" node: the weapon state is 1 or 2 (the weapon is not drawn yet).
bool ActorState_IsDrawingWeapon(const ActorState* actorState)
{
    return actorState->nWeaponState == 1 || actorState->nWeaponState == 2;
}

// @f4 0x141195130  game/ai/combat/CombatBehavior.inl:68
namespace ns_CombatBehaviorComposite_LoadGame_CombatBehaviorCrouch {
void AITimer_LoadGame(NiObject* object, void* arg);

void CombatBehaviorComposite_LoadGame_CombatBehaviorCrouch(NiObject* object, void* apLoadGameBuffer)
{
    AITimer_LoadGame(object, apLoadGameBuffer);
    AITimer_LoadGame(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object) + 8), apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorComposite_LoadGame_CombatBehaviorCrouch

// @f4 0x141195160  game/ai/combat/CombatBehavior.inl:68
extern "C" {
    void CombatBehaviorIdle_LoadGame(void* param);
    void AITimer_LoadGame(void* param1, void* param2);
}

void CombatBehaviorComposite_LoadGame_CombatBehaviorMovementIdle_CombatBehaviorCheckRangedTarget(void* param, void* apLoadGameBuffer) {
    CombatBehaviorIdle_LoadGame(param);
    AITimer_LoadGame((uint8_t*)param + 8, apLoadGameBuffer);
}

// @f4 0x1411952a0  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorCrouch {
void CombatBehaviorStack_CheckBuffer(void* object, int value);
void AITimer_LoadGame(uint8_t* destination, void* source);

struct Element
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
    uint32_t unknown00c;
};

struct CombatBehaviorThread
{
    uint8_t* Stack_pBuffer;
    uint8_t unknown008[4];
    uint32_t Stack_uiSize;
    uint8_t unknown010[0x110];
    uint32_t uiStackPosition;
};

void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorCrouch(void* context, CombatBehaviorThread* apThread, void* apLoadGameBuffer)
{
    uint32_t nextOffset = apThread->Stack_uiSize + 0x10;
    CombatBehaviorStack_CheckBuffer(apThread, nextOffset);
    uint32_t currentOffset = apThread->Stack_uiSize;
    apThread->Stack_uiSize = nextOffset;
    Element* element = (Element*)(apThread->Stack_pBuffer + currentOffset);
    if (element != nullptr)
    {
        element->unknown000 = 0xff7fffff;
        element->unknown004 = 0xff7fffff;
        element->unknown008 = 0xff7fffff;
        element->unknown00c = 0xff7fffff;
    }
    uint32_t finalOffset = apThread->uiStackPosition;
    uint8_t* destination = apThread->Stack_pBuffer + finalOffset;
    AITimer_LoadGame(destination, apLoadGameBuffer);
    AITimer_LoadGame(destination + 8, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorCrouch

// @f4 0x1411953a0  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorAcquireOptimalRange {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* self);
extern "C" void AITimer_LoadGame(void* self, void* other);

struct Cls {
    uint8_t unk00[0xc];
    uint32_t unk0c;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorAcquireOptimalRange(Cls* self, void* apThread, void* apLoadGameBuffer)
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorAcquireOptimalRange

// @f4 0x141195440  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdjustRange_LoadGame {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* self);

struct Cls {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdjustRange_LoadGame(Cls* self, Cls* obj, void* apLoadGameBuffer)
{
    uint32_t ebx = obj->unk0c + 8;
    CombatBehaviorStack_CheckBuffer(obj, ebx);
    uint32_t old = obj->unk0c;
    obj->unk0c = ebx;
    uint8_t* rcx = static_cast<uint8_t*>(obj->unk00) + old;
    if (rcx != nullptr) {
        *reinterpret_cast<void**>(rcx) = nullptr;
    }
    uint8_t* rbx = static_cast<uint8_t*>(obj->unk00) + obj->unk120;
    void* rax = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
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
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdjustRange_LoadGame

// @f4 0x141195520  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorMaintainOptimalRange {
struct NiRefObject
{
    virtual void Slot00();
    virtual void Destroy();
    uint32_t m_uiRefCount;
};

// Record appended to the block's data area.
struct Record
{
    void* link;
    float low;
    float high;
};

// Entry reached through an offset held in the block.
struct Entry
{
    NiRefObject* object;
    uint64_t unk08;
    uint64_t unk10;
};

struct CombatBehaviorThread
{
    uint8_t* Stack_pBuffer;
    uint32_t Stack_uiBufferSize;
    uint32_t Stack_uiSize;
    uint64_t unk010;
    uint64_t StackFrameArray_ExtendedBuffer_Core_Buffer;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint32_t uiStackPosition;
};

struct Source;

void CombatBehaviorStack_CheckBuffer(CombatBehaviorThread* block, uint32_t size);
void AITimer_LoadGame(void* target, Source* source);
NiRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(Source* source);
void BGSLoadGameBuffer_LoadDataEndian(Source* source, void* target, uint32_t size, uint32_t count);

void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorMaintainOptimalRange(void* unused, CombatBehaviorThread* block, Source* apLoadGameBuffer)
{
    uint32_t newSize = block->Stack_uiSize + 0x20;
    CombatBehaviorStack_CheckBuffer(block, newSize);
    uint32_t oldSize = block->Stack_uiSize;
    block->Stack_uiSize = newSize;
    Record* record = (Record*)(block->Stack_pBuffer + oldSize);
    if (record)
    {
        record->link = 0;
        record->low = -3.402823466e+38f;
        record->high = -3.402823466e+38f;
    }
    Entry* entry = (Entry*)(block->Stack_pBuffer + block->uiStackPosition);
    AITimer_LoadGame(&entry->unk08, apLoadGameBuffer);
    NiRefObject* object = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    NiRefObject* old = entry->object;
    if (old != object)
    {
        if (object)
            _InterlockedIncrement((long*)&object->m_uiRefCount);
        entry->object = object;
        if (old)
        {
            uint32_t remaining = _InterlockedDecrement((long*)&old->m_uiRefCount);
            if (remaining == 0)
                old->Destroy();
        }
    }
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &entry->unk10, 12, 4);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorMaintainOptimalRange

// @f4 0x1411955d0  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorStrafe_LoadGame {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* self);

struct Cls {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_CombatBehaviorStrafe_LoadGame(Cls* self, Cls* obj, void* apLoadGameBuffer)
{
    uint32_t ebx = obj->unk0c + 8;
    CombatBehaviorStack_CheckBuffer(obj, ebx);
    uint32_t old = obj->unk0c;
    obj->unk0c = ebx;
    uint8_t* rcx = static_cast<uint8_t*>(obj->unk00) + old;
    if (rcx != nullptr) {
        *reinterpret_cast<void**>(rcx) = nullptr;
    }
    uint8_t* rbx = static_cast<uint8_t*>(obj->unk00) + obj->unk120;
    void* rax = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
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
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorStrafe_LoadGame

// @f4 0x141195650  game/ai/combat/CombatBlackboard.inl:644
namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorContextRangedMovement {
// addr: 0x140886780
// src: reasoned name

extern "C" {
void* BSTSingletonImplicit_QInstance_CombatBehaviorContextRangedMovement(void*);
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void*);
void BSFixedString_ctor(void*);
void BGSLoadGameBuffer_LoadStringA_BSFixedString(void*, void*);
bool FindCombatBlackboardMember(void*, void*);
void BSFixedString_dtor(void*);
}

static inline bool cmpslot(void** data, uint64_t off, void* local) { return FindCombatBlackboardMember(*(void**)((char*)data+off), local); }
struct ShapeList {
    void** data;
    char pad[8];
    uint32_t count;
};

struct ShapeOwner {
    char pad[0x24];
    uint32_t value;
};

struct Context {
    void CombatStaticBlackboard_LoadGame_CombatBehaviorContextRangedMovement(void* arg2);
};

void Context::CombatStaticBlackboard_LoadGame_CombatBehaviorContextRangedMovement(void* apLoadGameBuffer)
{
    void* arg1 = this;
    uint64_t memberName;
    ShapeList* list = (ShapeList*)BSTSingletonImplicit_QInstance_CombatBehaviorContextRangedMovement(arg1);
    uint32_t num = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    if (num == 0) return;

    uint64_t count = num;
    do {
        BSFixedString_ctor(&memberName);
        BGSLoadGameBuffer_LoadStringA_BSFixedString(apLoadGameBuffer, &memberName);

        uint32_t n = list->count;
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < n && index == 0xffffffff; ++i) {
            if (cmpslot(list->data, (uint64_t)i*8, &memberName))
                index = i;
        }

        void* item;
        if (index != 0xffffffff)
            item = *(void**)((char*)list->data + (uint64_t)index*8);
        else
            item = nullptr;

        uint32_t newVal = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
        uint32_t oldVal = ((ShapeOwner*)apLoadGameBuffer)->value;
        if (item) {
            void** vt = *(void***)item;
            uintptr_t off = *(uint32_t*)((char*)item + 0x10) + (uintptr_t)arg1;
            ((void(*)(void*, void*, uintptr_t))vt[7])(item, apLoadGameBuffer, off);
        }
        uint32_t total = oldVal + newVal;
        if (((ShapeOwner*)apLoadGameBuffer)->value < total)
            ((ShapeOwner*)apLoadGameBuffer)->value = total;

        BSFixedString_dtor(&memberName);
    } while (--count != 0);
}
}   // namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorContextRangedMovement

// @f4 0x141195790  bscore/bstsingleton.h:412
namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorContextRangedMovement {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSTSingletonImplicit_instance_CombatBehaviorContextRangedMovement();

// BSTArray<T> with the heap allocator.  src: shared header layout
struct SingletonArray {
    SingletonArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// one-time initialization state: 0 = not started, 1 = in progress, 2 = done; shared between threads.  src: reasoned
extern volatile long BSTSingletonImplicit_initBarrier_CombatBehaviorContextRangedMovement;
extern uint32_t BSTSingletonImplicit_local_static_guard_CombatBehaviorContextRangedMovement;
extern SingletonArray BSTSingletonImplicit_instance_CombatBehaviorContextRangedMovement;

// src: reasoned name (thread-safe accessor of a function-static BSTArray singleton)
SingletonArray* GetSingletonArray()
{
    long state = BSTSingletonImplicit_initBarrier_CombatBehaviorContextRangedMovement;
    if (state != 2) {
        state = _InterlockedCompareExchange(&BSTSingletonImplicit_initBarrier_CombatBehaviorContextRangedMovement, 1, 0);
        if (state == 1) {
            uint32_t spins = 0;
            do {
                Sleep(spins < 10000 ? (++spins, 0) : 1);
                state = BSTSingletonImplicit_initBarrier_CombatBehaviorContextRangedMovement;
            } while (state == 1);
        }
    }
    if (!(BSTSingletonImplicit_local_static_guard_CombatBehaviorContextRangedMovement & 1)) {
        BSTSingletonImplicit_local_static_guard_CombatBehaviorContextRangedMovement |= 1;
        BSTSingletonImplicit_instance_CombatBehaviorContextRangedMovement.SingletonArray::SingletonArray();
        atexit_atonexit(atexit_BSTSingletonImplicit_instance_CombatBehaviorContextRangedMovement);
    }
    if (state == 0) {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_CombatBehaviorContextRangedMovement = 2;
    }
    return &BSTSingletonImplicit_instance_CombatBehaviorContextRangedMovement;
}
}   // namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorContextRangedMovement

// @f4 0x1411958c0  bscore/BSTSmallArray.inl:50
// Forwards to BSTSmallArrayHeapAllocatorCore_Reallocate with the fixed size 0x50 as the last argument.

void* BSTSmallArrayHeapAllocatorCore_Reallocate(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, uint32_t a_arg5, uint32_t a_arg6,
                    uint32_t a_size);

void* BSTSmallArrayHeapAllocator_80_Reallocate(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, uint32_t a_arg5, uint32_t a_arg6)
{
	return BSTSmallArrayHeapAllocatorCore_Reallocate(a_arg1, a_arg2, a_arg3, a_arg4, a_arg5, a_arg6, 0x50);
}

// @f4 0x1411958f0  game/ai/combat/CombatBehavior.inl:59
namespace ns_CombatBehaviorComposite_SaveGame_CombatBehaviorCrouch {
struct BGSSaveFormBuffer;


// The two timers a combat behavior composite saves.  // src: PDB 1.10.155
struct CombatBehaviorTimers
{
    AITimer CrouchTimer;
    AITimer UpdateTimer;
};

void AITimer_SaveGame(AITimer* apTimer, BGSSaveFormBuffer* apSaveGameBuffer);

// SaveGame of CombatBehaviorComposite<CombatBehaviorCrouch, CombatBehaviorCheckRangedTarget>.  // src: PDB 1.10.155
void CombatBehaviorComposite_SaveGame_CombatBehaviorCrouch(CombatBehaviorTimers* apThis, BGSSaveFormBuffer* apSaveGameBuffer)
{
    AITimer_SaveGame(&apThis->CrouchTimer, apSaveGameBuffer);
    AITimer_SaveGame(&apThis->UpdateTimer, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorComposite_SaveGame_CombatBehaviorCrouch

// @f4 0x141195920  game/ai/combat/CombatBehavior.inl:59
extern "C" {
    void CombatBehaviorIdle_SaveGame(void* param);
    void AITimer_SaveGame(void* param1, void* param2);
}

void CombatBehaviorComposite_SaveGame_CombatBehaviorMovementIdle_CombatBehaviorCheckRangedTarget(void* param, void* apSaveGameBuffer) {
    CombatBehaviorIdle_SaveGame(param);
    AITimer_SaveGame((uint8_t*)param + 8, apSaveGameBuffer);
}

// @f4 0x141195960  game/ai/combat/CombatBehaviorTreeNode.inl:357
namespace ns_CombatBehaviorTreeCreateContextNode_SaveGame_CombatBehaviorContextRangedMovement {
struct CombatObject;
struct ArchiveWriter;
struct ObjectSerializer;

struct SerializedEntry
{
    CombatObject* object;
};

struct SerializationContext
{
    unsigned char* objectData;
    unsigned char contextState[0x118];
    uint32_t entryOffset;
};

void CombatStaticBlackboard_SaveGame_CombatBehaviorContextRangedMovement(SerializedEntry* entry, ArchiveWriter* archive);
void CombatObjectT_Save_CombatObject(ArchiveWriter* archive, CombatObject* object);

void CombatBehaviorTreeCreateContextNode_SaveGame_CombatBehaviorContextRangedMovement(ObjectSerializer*, const SerializationContext* apThread, ArchiveWriter* apSaveGameBuffer)
{
    SerializedEntry* entry = reinterpret_cast<SerializedEntry*>(apThread->objectData + apThread->entryOffset);
    CombatStaticBlackboard_SaveGame_CombatBehaviorContextRangedMovement(entry, apSaveGameBuffer);
    return CombatObjectT_Save_CombatObject(apSaveGameBuffer, entry->object);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_SaveGame_CombatBehaviorContextRangedMovement

// @f4 0x1411959a0  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorCrouch {
void AITimer_SaveGame(void* apThis, void* apArg);

void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorCrouch(void* apThis, char* apThread, void* apSaveGameBuffer)
{
	char* pValue = *reinterpret_cast<char**>(apThread) + *reinterpret_cast<unsigned int*>(apThread + 0x120);
	AITimer_SaveGame(pValue, apSaveGameBuffer);
	AITimer_SaveGame(pValue + 8, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorCrouch

// @f4 0x1411959e0  game/ai/combat/CombatBehaviorTreeNode.inl:59
uint64_t CombatBehaviorIdle_SaveGame(uint64_t, uint64_t);
uint64_t AITimer_SaveGame(uint64_t, uint64_t);

uint64_t CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorMovementIdle_CombatBehaviorCheckRangedTarget(uint64_t self, uint64_t apThread, uint64_t apSaveGameBuffer)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(apThread + 0x120);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(apThread);
    CombatBehaviorIdle_SaveGame((static_cast<uint64_t>(value1) + value2), apSaveGameBuffer);
    return AITimer_SaveGame((static_cast<uint64_t>(value1) + value2) + 0x8, apSaveGameBuffer);
}

// @f4 0x141195a20  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorAcquireOptimalRange {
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
class CombatBehaviorAcquireOptimalRange {
public:
    CombatObject* combatObject00;
    AITimer aiTimer08;
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer);
};

// Saves the current CombatBehaviorAcquireOptimalRange's state.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireOptimalRange>::SaveGame(CombatBehaviorThread* apThread, BGSSaveFormBuffer* apSaveGameBuffer)
{
    CombatBehaviorAcquireOptimalRange* object = apThread->GetObject<CombatBehaviorAcquireOptimalRange>();
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::CombatObjectT_Save_CombatObject(apSaveGameBuffer, object->combatObject00);
    object->aiTimer08.AITimer_SaveGame(apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorAcquireOptimalRange

// @f4 0x141195a60  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdjustRange_SaveGame {
void CombatObjectT_Save_CombatObject(void* apA, void* apB);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdjustRange_SaveGame(void* apUnused, char* apThread, void* apSaveGameBuffer)
{
	CombatObjectT_Save_CombatObject(apSaveGameBuffer, *reinterpret_cast<void**>(*reinterpret_cast<char**>(apThread) + *reinterpret_cast<unsigned int*>(apThread + 0x120)));
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdjustRange_SaveGame

// @f4 0x141195a80  game/ai/combat/CombatBehaviorTreeNode.inl:59
// Table that holds a base pointer and a 32-bit element index at 0x120.
struct LookupSource
{
    void* unk000;   // 0x000
    void* unk008;   // 0x008
    void* unk010;   // 0x010
    void* unk018;   // 0x018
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
    uint32_t unk120;   // 0x120
};

// Consumes one element of the table together with the caller's argument.
void CombatBehaviorChangeResourcePriority_SaveGame(void* element, void* arg);

// Resolves the source's element and forwards it.
void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorChangeResourcePriority(void* unused, LookupSource* source, void* arg)
{
    CombatBehaviorChangeResourcePriority_SaveGame(static_cast<char*>(source->unk000) + source->unk120, arg);
}

// @f4 0x141195aa0  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorMaintainOptimalRange {
struct Context;
struct Arg;

void CombatBehaviorMaintainOptimalRange_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorMaintainOptimalRange(Context* context, Blob* apThread, Arg* apSaveGameBuffer)
{
    CombatBehaviorMaintainOptimalRange_SaveGame(apThread->base + apThread->offset, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorMaintainOptimalRange

// @f4 0x141195ac0  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorStrafe_SaveGame {
void CombatObjectT_Save_CombatObject(void* apA, void* apB);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorStrafe_SaveGame(void* apUnused, char* apThread, void* apSaveGameBuffer)
{
	CombatObjectT_Save_CombatObject(apSaveGameBuffer, *reinterpret_cast<void**>(*reinterpret_cast<char**>(apThread) + *reinterpret_cast<unsigned int*>(apThread + 0x120)));
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorStrafe_SaveGame

// @f4 0x141195ae0  game/ai/combat/CombatBlackboard.inl:623
namespace ns_CombatStaticBlackboard_SaveGame_CombatBehaviorContextRangedMovement {
struct BGSSaveGameBuffer {
    uint8_t field_00[0x14];
    uint32_t iBufferPosition;
};

struct Entry;

struct EntryVtable {
    void* slots_00[6];
    void (*write)(Entry* entry, BGSSaveGameBuffer* stream, uintptr_t base);
};

struct Entry {
    EntryVtable* vtable;
    uint8_t field_08[8];
    uint32_t offset;
};

struct EntryList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry** begin() { return static_cast<Entry**>(allocator.data); }
};

struct Owner;

EntryList* BSTSingletonImplicit_QInstance_CombatBehaviorContextRangedMovement(Owner* owner);
void* BSFixedString_QString(void* object);
void BGSSaveGameBuffer_SaveString(BGSSaveGameBuffer* stream, void* value, int flag);
uint32_t BGSSaveGameBuffer_StartVariableSizedValue(BGSSaveGameBuffer* stream);
void BGSSaveGameBuffer_SaveVariableSizedValue(BGSSaveGameBuffer* stream, uint32_t count);
void BGSSaveGameBuffer_SaveVariableSizedValue_2(BGSSaveGameBuffer* stream, uint32_t size, uint32_t mark);

// Writes every entry of the owner's list to a stream, bracketed by its element count.
void CombatStaticBlackboard_SaveGame_CombatBehaviorContextRangedMovement(Owner* owner, BGSSaveGameBuffer* apSaveGameBuffer)
{
    EntryList* list = BSTSingletonImplicit_QInstance_CombatBehaviorContextRangedMovement(owner);
    BGSSaveGameBuffer_SaveVariableSizedValue(apSaveGameBuffer, list->base.size);
    for (uint32_t index = 0; index < list->base.size; ++index) {
        Entry* entry = list->begin()[index];
        BGSSaveGameBuffer_SaveString(apSaveGameBuffer, BSFixedString_QString(&entry->field_08), 0);
        uint32_t mark = BGSSaveGameBuffer_StartVariableSizedValue(apSaveGameBuffer);
        uint32_t start = apSaveGameBuffer->iBufferPosition;
        entry->vtable->write(entry, apSaveGameBuffer, entry->offset + reinterpret_cast<uintptr_t>(owner));
        BGSSaveGameBuffer_SaveVariableSizedValue_2(apSaveGameBuffer, apSaveGameBuffer->iBufferPosition - start, mark);
    }
}
}   // namespace ns_CombatStaticBlackboard_SaveGame_CombatBehaviorContextRangedMovement

// @f4 0x141195ba0  bscore/BSTArray.inl:1300
namespace ns_BSTArray_BSTTuple_NiPoint3_float_BSTSmallArrayHeapAllocator_80_Swap {
// 16-byte element of the small array.
struct PairEntry {
    void* first;
    void* second;
};

void BSTArrayInternal_SwapElements(void* a, void* b, void* temp, uint32_t size);

// Small array whose first element lives inline while bit 31 of capacity is set.
struct SmallPairArray {
    uint32_t capacity;   // 0x00
    uint32_t pad04;
    union {
        PairEntry* heap;
        PairEntry local[1];
    };   // 0x08

    uint32_t IsLocal() const { return capacity >> 31; }
    PairEntry* GetData() { return IsLocal() ? local : heap; }

    void BSTArray_BSTTuple_NiPoint3_float_BSTSmallArrayHeapAllocator_80_Swap(uint32_t a, uint32_t b);
};

// Swaps two elements through a temporary.
void SmallPairArray::BSTArray_BSTTuple_NiPoint3_float_BSTSmallArrayHeapAllocator_80_Swap(uint32_t aiIndex1, uint32_t aiIndex2)
{
    PairEntry temp;
    BSTArrayInternal_SwapElements(&GetData()[aiIndex1], &GetData()[aiIndex2], &temp, sizeof(PairEntry));
}
}   // namespace ns_BSTArray_BSTTuple_NiPoint3_float_BSTSmallArrayHeapAllocator_80_Swap

// @f4 0x141195bf0  bscore/BSTArray.inl:1231
namespace ns_BSTArrayInternal_SwapItems_BSTTuple_NiPoint3_float_16_Swap {
struct Arg;

// The helper's scratch space.  src: reasoned name
struct Scratch {
    void* value;
    void* extra;
};

void BSTArrayInternal_SwapElements(Arg* a, Arg* b, Scratch* scratch, uint32_t count);

// Forwards both arguments with scratch space and a fixed count.
void BSTArrayInternal_SwapItems_BSTTuple_NiPoint3_float_16_Swap(Arg* apItem1, Arg* apItem2)
{
    Scratch tempBuffer;
    BSTArrayInternal_SwapElements(apItem1, apItem2, &tempBuffer, 16);
}
}   // namespace ns_BSTArrayInternal_SwapItems_BSTTuple_NiPoint3_float_16_Swap

// @f4 0x141195c10  game/ai/combat/CombatBehavior.inl:28
namespace ns_CombatBehaviorComposite_Update_CombatBehaviorCrouch {
extern "C" float AITimer_fTimer; // AITimer::fTimer // src: PDB 1.10.155

struct CombatBehaviorCheckRangedTarget // src: PDB 1.10.155
{
    char _data; // incomplete type, at least 1 byte
};

// src: PDB 1.10.155
struct CombatBehaviorThread
{
    char pad0[0x14C];
    unsigned int stateFlag; // offset 0x14C
};

// The per-thread combat behavior thread pointer.  // src: PDB 1.10.155
extern "C" __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

extern "C" void __fastcall CombatBehaviorThread_Ascend(CombatBehaviorThread* pThread); // Ascend // src: PDB 1.10.155
extern "C" void __fastcall CombatBehaviorCheckRangedTarget_Update(CombatBehaviorCheckRangedTarget* pCheckRangedTarget); // Update // src: PDB 1.10.155

// CombatBehaviorComposite<CombatBehaviorCrouch,CombatBehaviorCheckRangedTarget> // src: PDB 1.10.155
struct CombatBehaviorComposite_Crouch_CheckRangedTarget
{
    float fStartTime; // offset 0x0 // src: PDB 1.10.155 (CrouchTimer.fStartTime)
    float fTargetTime; // offset 0x4 // src: PDB 1.10.155 (CrouchTimer.fTargetTime)
    CombatBehaviorCheckRangedTarget CombatBehaviorCheckRangedTarget; // offset 0x8 // src: PDB 1.10.155
};

void __fastcall CombatBehaviorComposite_Update_CombatBehaviorCrouch(CombatBehaviorComposite_Crouch_CheckRangedTarget* pComposite) // src: PDB 1.10.155
{
    if ((AITimer_fTimer - pComposite->fStartTime) >= pComposite->fTargetTime)
    {
        CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
    }
    if (CombatBehaviorController_pCurrentThread->stateFlag == 1)
    {
        CombatBehaviorCheckRangedTarget_Update(&pComposite->CombatBehaviorCheckRangedTarget);
    }
}
}   // namespace ns_CombatBehaviorComposite_Update_CombatBehaviorCrouch

// @f4 0x141195c90  game/ai/combat/CombatBehavior.inl:28
namespace ns_CombatBehaviorComposite_Update_CombatBehaviorMovementIdle_CombatBehaviorCheckRangedTarget {
extern __declspec(thread) uint32_t CombatBehaviorController_pCurrentThread;
extern void CombatBehaviorIdle_Update(void);
extern void CombatBehaviorCheckRangedTarget_Update(uint64_t);

void CombatBehaviorComposite_Update_CombatBehaviorMovementIdle_CombatBehaviorCheckRangedTarget(int64_t self)
{

  CombatBehaviorIdle_Update();
  if (*(int *)(*(int64_t *)
                &CombatBehaviorController_pCurrentThread + 0x14c) == 1) {
    CombatBehaviorCheckRangedTarget_Update((uint64_t)(self + 8));
    return;
  }
  return;
}
}   // namespace ns_CombatBehaviorComposite_Update_CombatBehaviorMovementIdle_CombatBehaviorCheckRangedTarget

// @f4 0x141195cf0  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorCrouch {
struct CombatBehaviorThread {
    unsigned __int64 Stack_pBuffer;
    char m_pad_0x8[0x118];
    unsigned uiStackPosition;
};

extern "C" void CombatBehaviorComposite_Update_CombatBehaviorCrouch(unsigned __int64, CombatBehaviorThread*);
void CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorCrouch(int, CombatBehaviorThread* apThread) { CombatBehaviorComposite_Update_CombatBehaviorCrouch(apThread->uiStackPosition + apThread->Stack_pBuffer, apThread); }
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorCrouch

// @f4 0x141195d00  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorMovementIdle_CombatBehaviorCheckRangedTarget {
// CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorMovementIdle_CombatBehaviorCheckRangedTarget: 80 bytes, ?$CombatBehaviorTreeNodeObjectBase@V?$CombatBehaviorComposite@VCombatBehaviorMovementIdle@@VCombatBehaviorCheckRangedTarget@@, virtual function slot 4.
// src: RTTI

// Stand-in for the combat behavior context passed in the second argument.
// Its fields are only known by offset here; the shared headers do not define it yet.
struct CombatBehaviorContext
{
    char* nodeBase;                 // +0x000
    __int64 field008;               // +0x008
    __int64 field010;               // +0x010
    __int64 field018;               // +0x018
    __int64 field020;               // +0x020
    __int64 field028;               // +0x028
    __int64 field030;               // +0x030
    __int64 field038;               // +0x038
    __int64 field040;               // +0x040
    __int64 field048;               // +0x048
    __int64 field050;               // +0x050
    __int64 field058;               // +0x058
    __int64 field060;               // +0x060
    __int64 field068;               // +0x068
    __int64 field070;               // +0x070
    __int64 field078;               // +0x078
    __int64 field080;               // +0x080
    __int64 field088;               // +0x088
    __int64 field090;               // +0x090
    __int64 field098;               // +0x098
    __int64 field0a0;               // +0x0a0
    __int64 field0a8;               // +0x0a8
    __int64 field0b0;               // +0x0b0
    __int64 field0b8;               // +0x0b8
    __int64 field0c0;               // +0x0c0
    __int64 field0c8;               // +0x0c8
    __int64 field0d0;               // +0x0d0
    __int64 field0d8;               // +0x0d8
    __int64 field0e0;               // +0x0e0
    __int64 field0e8;               // +0x0e8
    __int64 field0f0;               // +0x0f0
    __int64 field0f8;               // +0x0f8
    __int64 field100;               // +0x100
    __int64 field108;               // +0x108
    __int64 field110;               // +0x110
    __int64 field118;               // +0x118
    unsigned int nodeOffset;        // +0x120
};

// Stand-in for the thread-local combat data referenced by this node.
struct CombatThreadData
{
    __int64 field000;               // +0x000
    __int64 field008;               // +0x008
    __int64 field010;               // +0x010
    __int64 field018;               // +0x018
    __int64 field020;               // +0x020
    __int64 field028;               // +0x028
    __int64 field030;               // +0x030
    __int64 field038;               // +0x038
    __int64 field040;               // +0x040
    __int64 field048;               // +0x048
    __int64 field050;               // +0x050
    __int64 field058;               // +0x058
    __int64 field060;               // +0x060
    __int64 field068;               // +0x068
    __int64 field070;               // +0x070
    __int64 field078;               // +0x078
    __int64 field080;               // +0x080
    __int64 field088;               // +0x088
    __int64 field090;               // +0x090
    __int64 field098;               // +0x098
    __int64 field0a0;               // +0x0a0
    __int64 field0a8;               // +0x0a8
    __int64 field0b0;               // +0x0b0
    __int64 field0b8;               // +0x0b8
    __int64 field0c0;               // +0x0c0
    __int64 field0c8;               // +0x0c8
    __int64 field0d0;               // +0x0d0
    __int64 field0d8;               // +0x0d8
    __int64 field0e0;               // +0x0e0
    __int64 field0e8;               // +0x0e8
    __int64 field0f0;               // +0x0f0
    __int64 field0f8;               // +0x0f8
    __int64 field100;               // +0x100
    __int64 field108;               // +0x108
    __int64 field110;               // +0x110
    __int64 field118;               // +0x118
    __int64 field120;               // +0x120
    __int64 field128;               // +0x128
    __int64 field130;               // +0x130
    __int64 field138;               // +0x138
    __int64 field140;               // +0x140
    unsigned int field148;          // +0x148
    unsigned int combatPhase;       // +0x14c
};

void CombatBehaviorIdle_Update(char* node);
void CombatBehaviorCheckRangedTarget_Update(char* child);

extern __declspec(thread) CombatThreadData* CombatBehaviorController_pCurrentThread;

void CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorMovementIdle_CombatBehaviorCheckRangedTarget(void* /* self */, CombatBehaviorContext* apThread)
{
    char* node = apThread->nodeBase + apThread->nodeOffset;
    CombatBehaviorIdle_Update(node);
    if (CombatBehaviorController_pCurrentThread->combatPhase == 1)
        CombatBehaviorCheckRangedTarget_Update(node + 8);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorMovementIdle_CombatBehaviorCheckRangedTarget

// @f4 0x141195d50  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorAcquireOptimalRange {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorAcquireOptimalRange_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorAcquireOptimalRange(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorAcquireOptimalRange(BehaviorThread* apThread)
{
    CombatBehaviorAcquireOptimalRange_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorAcquireOptimalRange

// @f4 0x141195d60  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdjustRange_Update {
struct CombatBehaviorThread;

// The behavior thread that is running on this system thread.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// What the range behavior drives.
class CombatPath {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Update();

    uint64_t unk08;
    uint32_t hActor;
    int32_t eState;
};

// The state of the adjust-range behavior on a thread's stack.  src: RTTI (name of the owning node's object)
struct CombatBehaviorAdjustRange {
    bool CombatBehavior_CheckTargetChanged();

    // Updates the target; the behavior ends once the target has left its four working states or the check passes.
    void Update()
    {
        target->Update();
        switch (target->eState) {
        case 1:
        case 2:
        case 3:
        case 4:
            if (!CombatBehavior_CheckTargetChanged()) {
                return;
            }
            break;
        }
        CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
    }

    CombatPath* target;
};

// A behavior thread: a byte stack of behavior objects and the offset of the current one.
struct CombatBehaviorThread {
    template <class Type>
    Type* GetCurrentObject()
    {
        return reinterpret_cast<Type*>(buffer + current);
    }

    char* buffer;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint32_t current;
};

// The tree node that runs the adjust-range behavior.
struct CombatBehaviorTreeNodeObjectBase {
    void Update(CombatBehaviorThread* thread);
};

// Updates the behavior object that is current on the thread.
void CombatBehaviorTreeNodeObjectBase::Update(CombatBehaviorThread* thread)
{
    thread->GetCurrentObject<CombatBehaviorAdjustRange>()->Update();
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdjustRange_Update

// @f4 0x141195dc0  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorChangeResourcePriority {
struct CombatBehaviorThread;

class CombatBehaviorSequenceNode;

// src: reasoned name. The behavior thread this OS thread is running, a thread
// local whose slot sits at 0x8f0.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// Moves a behavior thread to the current node's parent node.
void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// Slot 5 of the node's vtable: the node is done, so the running behavior thread
// goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorChangeResourcePriority(CombatBehaviorSequenceNode* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorChangeResourcePriority

// @f4 0x141195df0  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorMaintainOptimalRange {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorMaintainOptimalRange_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorMaintainOptimalRange(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorMaintainOptimalRange(BehaviorThread* apThread)
{
    CombatBehaviorMaintainOptimalRange_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorMaintainOptimalRange

// @f4 0x141195e00  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorStrafe_Update {
// src: PC_PDB_2019 0x141195e00
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorStrafe>::Update: runs the strafe behaviour that sits on top of the
// thread's object stack. The behaviour updates its movement request and ascends the current thread when the request
// is no longer in one of its running states (1-4) or the combat target changed.

class CombatBehaviorThread;

// the movement request a strafe behaviour drives (reasoned name; only what this function needs)
class CombatMovementRequest
{
public:
    virtual ~CombatMovementRequest();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Update();   // 28

    char unk08[0x14 - 0x08];
    int eStatus;   // 14
};


class CombatBehaviorStrafe : public CombatBehavior
{
public:
    void Update();

    CombatMovementRequest* pRequest;   // 00
};


class CombatBehaviorThread
{
public:
    void Ascend();

    template <class T>
    T* GetCurrentObject() { return (T*)(Stack.pBuffer + uiStackPosition); }

    CombatBehaviorStack Stack;   // 000
    char unk010[0x120 - 0x10];
    unsigned int uiStackPosition;   // 120
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;   // the thread being run

inline void CombatBehaviorStrafe::Update()
{
    pRequest->Update();
    int status = pRequest->eStatus;
    if (status < 1 || status > 4 || CheckTargetChanged()) {
        CombatBehaviorController_pCurrentThread->Ascend();
    }
}


template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode
{
public:
    virtual void Update(CombatBehaviorThread* apThread) const;
};

template <class T>
void CombatBehaviorTreeNodeObjectBase<T>::Update(CombatBehaviorThread* apThread) const
{
    apThread->GetCurrentObject<T>()->Update();
}

template class CombatBehaviorTreeNodeObjectBase<CombatBehaviorStrafe>;
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorStrafe_Update

// @f4 0x141195e60  game/ai/combat/CombatBehaviorTreeNode.inl:271
namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorContextRangedMovement {
extern __declspec(thread) void* volatile CombatBehaviorController_pCurrentThread;
void CreateContextNode_RangedMovement_SyncThreadSlot() { CombatBehaviorController_pCurrentThread = CombatBehaviorController_pCurrentThread; }
}   // namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorContextRangedMovement

// @f4 0x141195e90  game/ai/combat/CombatBehaviorTreeNode.inl:231
namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorContextRangedMovement {

struct Object {
    uint64_t unk00;  // 00

    bool CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorContextRangedMovement(const CombatBehaviorTreeNode* a_other);
};

bool Object::CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorContextRangedMovement(const CombatBehaviorTreeNode* apNode)
{
    return apNode->uiChildCount == 1;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorContextRangedMovement

// @f4 0x141195ea0  game/ai/combat/CombatBehaviorTreeNode.inl:319
namespace ns_CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorContextRangedMovement {

struct Object {
    uint64_t unk00;  // 00

    bool CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorContextRangedMovement(const CombatBehaviorTreeNode* a_other);
};

bool Object::CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorContextRangedMovement(const CombatBehaviorTreeNode* apNode)
{
    return apNode->uiChildCount == 1;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorContextRangedMovement

// @f4 0x141195eb0  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorCrouch {
class CombatBehaviorCheckRangedTarget;

class CombatBehaviorCrouch;

template <class T0, class T1> class CombatBehaviorComposite;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorCrouch, CombatBehaviorCheckRangedTarget>>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorCrouch(CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorCrouch, CombatBehaviorCheckRangedTarget>>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorCrouch

// @f4 0x141195ec0  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorMovementIdle_CombatBehaviorCheckRangedTarget {
class CombatBehaviorCheckRangedTarget;

class CombatBehaviorMovementIdle;

template <class T0, class T1> class CombatBehaviorComposite;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorCheckRangedTarget>>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorMovementIdle_CombatBehaviorCheckRangedTarget(CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorCheckRangedTarget>>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorMovementIdle_CombatBehaviorCheckRangedTarget

// @f4 0x141195ed0  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorAcquireOptimalRange {
class CombatBehaviorAcquireOptimalRange;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireOptimalRange>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorAcquireOptimalRange(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireOptimalRange>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorAcquireOptimalRange

// @f4 0x141195ee0  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdjustRange_Validate {
class CombatBehaviorAdjustRange;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAdjustRange>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdjustRange_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAdjustRange>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdjustRange_Validate

// @f4 0x141195ef0  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorChangeResourcePriority {
class CombatBehaviorChangeResourcePriority;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorBranch_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 1

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeResourcePriority>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 1.
bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorChangeResourcePriority(CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeResourcePriority>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorBranch_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorChangeResourcePriority

// @f4 0x141195f00  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorMaintainOptimalRange {
class CombatBehaviorMaintainOptimalRange;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorMaintainOptimalRange>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorMaintainOptimalRange(CombatBehaviorTreeNodeObjectBase<CombatBehaviorMaintainOptimalRange>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorMaintainOptimalRange

// @f4 0x141195f10  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorStrafe_Validate {
class CombatBehaviorStrafe;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorStrafe>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorStrafe_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorStrafe>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorStrafe_Validate

// @f4 0x142abf060  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorRangedMovement {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorRangedMovement();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorRangedMovement() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorRangedMovement);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorRangedMovement

// @f4 0x142abf090  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorRangedMovement()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142abf0a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorRangedMovement {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorRangedMovement();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorRangedMovement()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorRangedMovement);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorRangedMovement

// @f4 0x142abf0b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorRangedMovement {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorRangedMovement();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorRangedMovement()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorRangedMovement);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorRangedMovement

// @f4 0x142abf0c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorRangedMovement {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorRangedMovement();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorRangedMovement()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorRangedMovement);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorRangedMovement

// @f4 0x142abf0d0  game/ai/combat/CombatBehaviorRangedMovement.cpp:352
namespace ns_init_CrouchRestrictionTimer {
extern void* CrouchRestrictionTimer;
extern uint32_t CrouchRestrictionTimer_uiOffset;
extern unsigned char CombatStaticBlackboardMember_vftable_CombatBehaviorContextRangedMovement[];

void CombatBlackboardMemberBase_ctor(void* member, const char* name);
void atexit_CrouchRestrictionTimer();
void atexit_atonexit(void (*destroy)());

struct SingletonArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase members;
    uint32_t alignment;
    uint32_t storageSize;
};

SingletonArray* GetSingletonArray();

static inline void RegisterBlackboardMember(SingletonArray* owner, void** timer,
                                             uint32_t& offset)
{
    const uint32_t needed = owner->storageSize + 8;
    const uint32_t aligned = (needed + 3) & ~3u;
    offset = aligned;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&owner->allocator);
    const uint32_t index = owner->members.AddUninitialized(functor, owner->allocator.capacity, 8);
    if (index != static_cast<uint32_t>(-1))
    {
        void*** entries = static_cast<void***>(owner->allocator.data);
        void*** entry = entries + index;
        if (entry != nullptr)
            *entry = timer;
    }
    owner->storageSize += (aligned - needed) + 8;
}

// src: PC_PDB_2019 0x142abf0d0
void InitCrouchRestrictionTimer()
{
    void** timer = &CrouchRestrictionTimer;
    CombatBlackboardMemberBase_ctor(timer, "CrouchRestrictionTimer");
    CrouchRestrictionTimer_uiOffset = 0;
    CrouchRestrictionTimer = CombatStaticBlackboardMember_vftable_CombatBehaviorContextRangedMovement;

    RegisterBlackboardMember(GetSingletonArray(), timer, CrouchRestrictionTimer_uiOffset);
    atexit_atonexit(atexit_CrouchRestrictionTimer);
}
}   // namespace ns_init_CrouchRestrictionTimer

// @f4 0x142abf1a0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_CombatBehaviorRangedMovement {
extern float DEG_1_CombatBehaviorRangedMovement;
extern float DEG_15_CombatBehaviorRangedMovement;

// Derives one global setting from another at startup.
void init_DEG_15_CombatBehaviorRangedMovement()
{
    DEG_15_CombatBehaviorRangedMovement = DEG_1_CombatBehaviorRangedMovement * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatBehaviorRangedMovement

// @f4 0x142abf1c0  bscore/bscoremath.h:56
namespace ns_init_DEG_180_CombatBehaviorRangedMovement {
extern float DEG_1_CombatBehaviorRangedMovement;
extern float DEG_180_CombatBehaviorRangedMovement;

// Derives one global setting from another at startup.
void init_DEG_180_CombatBehaviorRangedMovement()
{
    DEG_180_CombatBehaviorRangedMovement = DEG_1_CombatBehaviorRangedMovement * 180.0f;
}
}   // namespace ns_init_DEG_180_CombatBehaviorRangedMovement

// @f4 0x142abf1e0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CombatBehaviorRangedMovement {
extern float DEG_TO_RAD_CombatBehaviorRangedMovement;
extern float DEG_1_CombatBehaviorRangedMovement;

void init_DEG_1_CombatBehaviorRangedMovement()
{
    DEG_1_CombatBehaviorRangedMovement = DEG_TO_RAD_CombatBehaviorRangedMovement;
}
}   // namespace ns_init_DEG_1_CombatBehaviorRangedMovement

// @f4 0x142abf200  bscore/bscoremath.h:58
namespace ns_init_DEG_360_CombatBehaviorRangedMovement {
extern float DEG_1_CombatBehaviorRangedMovement;
extern float DEG_360_CombatBehaviorRangedMovement;

// Derives one global setting from another at startup.
void init_DEG_360_CombatBehaviorRangedMovement()
{
    DEG_360_CombatBehaviorRangedMovement = DEG_1_CombatBehaviorRangedMovement * 360.0f;
}
}   // namespace ns_init_DEG_360_CombatBehaviorRangedMovement

// @f4 0x142abf220  bscore/bscoremath.h:50
namespace ns_init_DEG_60_CombatBehaviorRangedMovement {
extern float DEG_1_CombatBehaviorRangedMovement;
extern float DEG_60_CombatBehaviorRangedMovement;

// Derives one global setting from another at startup.
void init_DEG_60_CombatBehaviorRangedMovement()
{
    DEG_60_CombatBehaviorRangedMovement = DEG_1_CombatBehaviorRangedMovement * 60.0f;
}
}   // namespace ns_init_DEG_60_CombatBehaviorRangedMovement

// @f4 0x142abf240  bscore/bscoremath.h:52
namespace ns_init_DEG_90_CombatBehaviorRangedMovement {
extern float DEG_1_CombatBehaviorRangedMovement;
extern float DEG_90_CombatBehaviorRangedMovement;

// Derives one global setting from another at startup.
void init_DEG_90_CombatBehaviorRangedMovement()
{
    DEG_90_CombatBehaviorRangedMovement = DEG_1_CombatBehaviorRangedMovement * 90.0f;
}
}   // namespace ns_init_DEG_90_CombatBehaviorRangedMovement

// @f4 0x142abf260  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatBehaviorRangedMovement[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorRangedMovement()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatBehaviorRangedMovement, 0);
}

// @f4 0x142abf270  game/ai/combat/CombatBehaviorRangedMovement.cpp:486
namespace ns_init_MaintainOptimalRangeRestrictionTimer {
extern void* MaintainOptimalRangeRestrictionTimer;
extern uint32_t MaintainOptimalRangeRestrictionTimer_uiOffset;
extern unsigned char CombatStaticBlackboardMember_vftable_CombatBehaviorContextRangedMovement[];

void CombatBlackboardMemberBase_ctor(void* member, const char* name);
void atexit_MaintainOptimalRangeRestrictionTimer();
void atexit_atonexit(void (*destroy)());

struct OptimalRangeBlackboardMembers
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase members;
    uint32_t alignment;
    uint32_t storageSize;
};

OptimalRangeBlackboardMembers* BSTSingletonImplicit_QInstance_CombatBehaviorContextRangedMovement();

static inline void RegisterOptimalRangeTimer(OptimalRangeBlackboardMembers* owner,
                                              void** timer, uint32_t& offset)
{
    const uint32_t needed = owner->storageSize + 8;
    const uint32_t aligned = (needed + 3) & ~3u;
    offset = aligned;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&owner->allocator);
    const uint32_t index = owner->members.AddUninitialized(functor, owner->allocator.capacity, 8);
    if (index != static_cast<uint32_t>(-1))
    {
        void*** entries = static_cast<void***>(owner->allocator.data);
        void*** entry = entries + index;
        if (entry != nullptr)
            *entry = timer;
    }
    owner->storageSize += (aligned - needed) + 8;
}

// src: PC_PDB_2019 0x142abf270
void InitMaintainOptimalRangeRestrictionTimer()
{
    void** timer = &MaintainOptimalRangeRestrictionTimer;
    CombatBlackboardMemberBase_ctor(timer, "MaintainOptimalRangeRestrictionTimer");
    MaintainOptimalRangeRestrictionTimer_uiOffset = 0;
    MaintainOptimalRangeRestrictionTimer = CombatStaticBlackboardMember_vftable_CombatBehaviorContextRangedMovement;

    RegisterOptimalRangeTimer(BSTSingletonImplicit_QInstance_CombatBehaviorContextRangedMovement(), timer, MaintainOptimalRangeRestrictionTimer_uiOffset);
    atexit_atonexit(atexit_MaintainOptimalRangeRestrictionTimer);
}
}   // namespace ns_init_MaintainOptimalRangeRestrictionTimer

// @f4 0x142abf340  game/ai/combat/CombatBehaviorRangedMovement.cpp:155
namespace ns_init_RangedMovementTree {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeRangedMovement {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeRangedMovement RangedMovementTree;
// vtable of CombatBehaviorTreeRangedMovement (src: RTTI)
extern const void* const CombatBehaviorTreeRangedMovement_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void atexit_RangedMovementTree();
int atexit_atonexit(void (*func)());

// src: RTTI + STRING "RangedMovement": dynamic initializer of the global CombatBehaviorTreeRangedMovement
void InitCombatBehaviorTreeRangedMovement()
{
    CombatBehaviorTree_ctor(&RangedMovementTree, "RangedMovement");
    RangedMovementTree.vtable = CombatBehaviorTreeRangedMovement_vftable;
    atexit_atonexit(atexit_RangedMovementTree);
}
}   // namespace ns_init_RangedMovementTree

// @f4 0x142abf380  game/ai/combat/CombatBehaviorRangedMovement.cpp:226
namespace ns_init_StrafeRestrictionTimer {
extern void* StrafeRestrictionTimer;
extern uint32_t StrafeRestrictionTimer_uiOffset;
extern unsigned char CombatStaticBlackboardMember_vftable_CombatBehaviorContextRangedMovement[];

void CombatBlackboardMemberBase_ctor(void* member, const char* name);
void atexit_StrafeRestrictionTimer();
void atexit_atonexit(void (*destroy)());

struct SingletonArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase members;
    uint32_t alignment;
    uint32_t storageSize;
};

SingletonArray* GetSingletonArray();

static inline void RegisterStrafeTimer(SingletonArray* owner, void** timer,
                                      uint32_t& offset)
{
    const uint32_t needed = owner->storageSize + 8;
    const uint32_t aligned = (needed + 3) & ~3u;
    offset = aligned;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&owner->allocator);
    const uint32_t index = owner->members.AddUninitialized(functor, owner->allocator.capacity, 8);
    if (index != static_cast<uint32_t>(-1))
    {
        void*** entries = static_cast<void***>(owner->allocator.data);
        void*** entry = entries + index;
        if (entry != nullptr)
            *entry = timer;
    }
    owner->storageSize += (aligned - needed) + 8;
}

// src: PC_PDB_2019 0x142abf380
void InitStrafeRestrictionTimer()
{
    void** timer = &StrafeRestrictionTimer;
    CombatBlackboardMemberBase_ctor(timer, "StrafeRestrictionTimer");
    StrafeRestrictionTimer_uiOffset = 0;
    StrafeRestrictionTimer = CombatStaticBlackboardMember_vftable_CombatBehaviorContextRangedMovement;

    RegisterStrafeTimer(GetSingletonArray(), timer, StrafeRestrictionTimer_uiOffset);
    atexit_atonexit(atexit_StrafeRestrictionTimer);
}
}   // namespace ns_init_StrafeRestrictionTimer

// @f4 0x142abf450  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorRangedMovement {
extern float fHk2BSScaleSC_CombatBehaviorRangedMovement;
extern float fBS2HkScaleSC_CombatBehaviorRangedMovement;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatBehaviorRangedMovement()
{
    fBS2HkScaleSC_CombatBehaviorRangedMovement = 1.0f / fHk2BSScaleSC_CombatBehaviorRangedMovement;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorRangedMovement

// @f4 0x142abf470  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorRangedMovement {
extern float DEG_15_CombatBehaviorRangedMovement;
extern float fMaxAngleToConsiderForwardC_CombatBehaviorRangedMovement;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorRangedMovement()
{
    fMaxAngleToConsiderForwardC_CombatBehaviorRangedMovement = DEG_15_CombatBehaviorRangedMovement;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorRangedMovement

// @f4 0x142abf490  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorRangedMovement {
extern float DEG_1_CombatBehaviorRangedMovement;
extern float fSmallAngleS_CombatBehaviorRangedMovement;

void init_Movement_Constants_fSmallAngleS_CombatBehaviorRangedMovement()
{
    fSmallAngleS_CombatBehaviorRangedMovement = DEG_1_CombatBehaviorRangedMovement;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorRangedMovement

// @f4 0x142abf4b0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorRangedMovement {
extern float DEG_1_CombatBehaviorRangedMovement;
extern float fSmallAngleSpeedS_CombatBehaviorRangedMovement;

void init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorRangedMovement()
{
    fSmallAngleSpeedS_CombatBehaviorRangedMovement = DEG_1_CombatBehaviorRangedMovement;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorRangedMovement

// @f4 0x142abf4d0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorRangedMovement {
extern float fBS2HkScaleSC_CombatBehaviorRangedMovement;
extern float vBS2HkScaleSC_CombatBehaviorRangedMovement;
extern float vBS2HkScaleSC_m128_f32_1_CombatBehaviorRangedMovement;
extern float vBS2HkScaleSC_m128_f32_2_CombatBehaviorRangedMovement;

void init_bhkConvert_vBS2HkScaleSC_CombatBehaviorRangedMovement()
{
	vBS2HkScaleSC_CombatBehaviorRangedMovement = fBS2HkScaleSC_CombatBehaviorRangedMovement;
	vBS2HkScaleSC_m128_f32_1_CombatBehaviorRangedMovement = fBS2HkScaleSC_CombatBehaviorRangedMovement;
	vBS2HkScaleSC_m128_f32_2_CombatBehaviorRangedMovement = fBS2HkScaleSC_CombatBehaviorRangedMovement;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorRangedMovement

// @f4 0x142abf500  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorRangedMovement {
struct AxisValues
{
    float x;
    float y;
    float z;
};

extern float fHk2BSScaleSC_CombatBehaviorRangedMovement;
extern AxisValues vHk2BSScaleSC_CombatBehaviorRangedMovement;

void init_bhkConvert_vHk2BSScaleSC_CombatBehaviorRangedMovement()
{
    const float value = fHk2BSScaleSC_CombatBehaviorRangedMovement;
    vHk2BSScaleSC_CombatBehaviorRangedMovement.x = value;
    vHk2BSScaleSC_CombatBehaviorRangedMovement.y = value;
    vHk2BSScaleSC_CombatBehaviorRangedMovement.z = value;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorRangedMovement

// @f4 0x142becf70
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

// @f4 0x142becfd0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorRangedMovement()
{
}

// @f4 0x142becfe0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorRangedMovement {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorRangedMovement()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorRangedMovement

// @f4 0x142becff0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorRangedMovement {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorRangedMovement()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorRangedMovement

// @f4 0x142bed000
namespace ns_atexit_CrouchRestrictionTimer {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CrouchRestrictionTimer;
void CombatBlackboardMemberBase_dtor(void *object);

void atexit_CrouchRestrictionTimer() { CombatBlackboardMemberBase_dtor(&CrouchRestrictionTimer); }
}   // namespace ns_atexit_CrouchRestrictionTimer

// @f4 0x142bed010
namespace ns_atexit_MaintainOptimalRangeRestrictionTimer {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MaintainOptimalRangeRestrictionTimer;
void CombatBlackboardMemberBase_dtor(void *object);

void atexit_MaintainOptimalRangeRestrictionTimer() { CombatBlackboardMemberBase_dtor(&MaintainOptimalRangeRestrictionTimer); }
}   // namespace ns_atexit_MaintainOptimalRangeRestrictionTimer

// @f4 0x142bed020
namespace ns_atexit_RangedMovementTree {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RangedMovementTree;
void CombatBehaviorTree_dtor(void *object);

void atexit_RangedMovementTree() { CombatBehaviorTree_dtor(&RangedMovementTree); }
}   // namespace ns_atexit_RangedMovementTree

// @f4 0x142bed030
namespace ns_atexit_StrafeRestrictionTimer {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char StrafeRestrictionTimer;
void CombatBlackboardMemberBase_dtor(void *object);

void atexit_StrafeRestrictionTimer() { CombatBlackboardMemberBase_dtor(&StrafeRestrictionTimer); }
}   // namespace ns_atexit_StrafeRestrictionTimer

// @f4 0x142bed040
namespace ns_atexit_BSTSingletonImplicit_instance_CombatBehaviorContextRangedMovement {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray BSTSingletonImplicit_instance_CombatBehaviorContextRangedMovement;
void BSTArray_DestructItems_CombatStaticBlackboardMemberBase(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_BSTSingletonImplicit_instance_CombatBehaviorContextRangedMovement()
{
    if (BSTSingletonImplicit_instance_CombatBehaviorContextRangedMovement.heap.data) {
        BSTArray_DestructItems_CombatStaticBlackboardMemberBase(&BSTSingletonImplicit_instance_CombatBehaviorContextRangedMovement, 0, BSTSingletonImplicit_instance_CombatBehaviorContextRangedMovement.base.size);
        BSTSingletonImplicit_instance_CombatBehaviorContextRangedMovement.heap.Deallocate();
        BSTSingletonImplicit_instance_CombatBehaviorContextRangedMovement.base.size = 0;
    }
    BSTArrayBase_dtor(&BSTSingletonImplicit_instance_CombatBehaviorContextRangedMovement.base);
    BSTArrayHeapAllocator_dtor(&BSTSingletonImplicit_instance_CombatBehaviorContextRangedMovement.heap);
}
}   // namespace ns_atexit_BSTSingletonImplicit_instance_CombatBehaviorContextRangedMovement

// @f4 0x142bed0a0
namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextRangedMovement {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextRangedMovement;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextRangedMovement() { BSFixedString_dtor(&CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextRangedMovement); }
}   // namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextRangedMovement

// @f4 0x142bed0b0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCrouch {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCrouch;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCrouch() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCrouch); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCrouch

// @f4 0x142bed0c0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorComposite_CombatBehaviorCheckRangedTarget {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorComposite_CombatBehaviorCheckRangedTarget;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorComposite_CombatBehaviorCheckRangedTarget() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorComposite_CombatBehaviorCheckRangedTarget); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorComposite_CombatBehaviorCheckRangedTarget

// @f4 0x142bed0d0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireOptimalRange {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireOptimalRange;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireOptimalRange() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireOptimalRange); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireOptimalRange

// @f4 0x142bed0e0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAdjustRange {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAdjustRange;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAdjustRange() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAdjustRange); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAdjustRange

// @f4 0x142bed0f0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeResourcePriority {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeResourcePriority;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeResourcePriority() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeResourcePriority); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeResourcePriority

// @f4 0x142bed100
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMaintainOptimalRange {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMaintainOptimalRange;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMaintainOptimalRange() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMaintainOptimalRange); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMaintainOptimalRange

// @f4 0x142bed110
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorStrafe {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorStrafe_GetClassType_type;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorStrafe() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_CombatBehaviorStrafe_GetClassType_type); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorStrafe
