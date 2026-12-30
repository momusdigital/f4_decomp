// Functions of game/ai/movement/MovementPlannerAgentWarp in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include "shared/CreatorObject.h"
#include "shared/EntryManager.h"
#include "shared/FactoryBase.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/TwoPointers.h"
#include "Setting.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "shared/MovementAgent.h"
#include "shared/BSTDerivedCreator.h"
#include "types/BSPathingRequest.h"
#include "types/BSPathingAvoidNode.h"
#include "BSIntrusiveRefCounted.h"
#include "types/BSActorPathingMessageQueue.h"
#include "shared/IMovementControllerRegisterInterface.h"
#include "shared/IBSTCreator.h"

// @f4 0x140f3c9d0  bsmain/BSModelDB.h:365
TwoPointers* MovementPlannerAgentWarp_lambda_3763db3e_ctor(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}

// @f4 0x140f3c9f0  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool MovementPlannerAgentWarp_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::MovementPlannerAgentWarp_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x140f3ca30  bsmain/BSQueuedResourceCollection.h:216
// MovementPlannerAgentWarp_lambda_3917b636_ctor: copy dword from arg2 to arg1, return arg1.
// src: reasoned â€” load/store/return-this shape (L42).
struct Self { int value; };
Self* MovementPlannerAgentWarp_lambda_3917b636_ctor(Self* self, Self* other) {
    self->value = other->value;
    return self;
}

// @f4 0x140f3ca40  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MovementPlannerAgentWarp_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool MovementPlannerAgentWarp_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_MovementPlannerAgentWarp_lambda_3917b636_operator_call

// @f4 0x140f3ca90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MovementPlannerAgentWarp_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool MovementPlannerAgentWarp_lambda_4b841932_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_MovementPlannerAgentWarp_lambda_4b841932_operator_call

// @f4 0x140f3cc70  game/ai/movement/MovementPlannerAgentWarp.cpp:86
namespace ns_MovementPlannerAgentWarp_dtor {
extern "C" void BSActorPathingMessageQueue_scalar_deleting_dtor(void* self, int flag);
extern "C" void BSPathingLocation_dtor(void* self);
extern "C" void IMovementInterface_dtor(void* self);
extern "C" void MovementPlannerAgent_dtor(void* self);
extern "C" uint8_t IMovementSetWarp_TypeString[];
extern "C" uint8_t MovementPlannerAgentWarp_vftable_MovementAgent[];
extern "C" uint8_t MovementPlannerAgentWarp_vftable_IMovementPlannerAgent[];
extern "C" uint8_t MovementPlannerAgentWarp_vftable[];
extern "C" uint8_t IMovementSetWarp_vftable[];

struct MovementPlannerAgentWarp {
    void* vtbl00;
    uint8_t unk08[0x10];
    void* vtbl18;
    void* vtbl20;
    uint8_t unk28[0x70];
    BSActorPathingMessageQueue* spBackwardPathQueue;
    BSActorPathingMessageQueue* spForwardPathQueue;
    IMovementControllerRegisterInterface* pRegisterInterface;
};

struct RefCounted {
    volatile long refCount;
};

extern "C" void MovementPlannerAgentWarp_dtor(MovementPlannerAgentWarp* self)
{
    self->vtbl00 = MovementPlannerAgentWarp_vftable_MovementAgent;
    self->vtbl18 = MovementPlannerAgentWarp_vftable_IMovementPlannerAgent;
    self->vtbl20 = MovementPlannerAgentWarp_vftable;

    void* p = self->pRegisterInterface;
    if (p != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[4])(p, IMovementSetWarp_TypeString);
        self->pRegisterInterface = nullptr;
    }

    void* pa0 = self->spForwardPathQueue;
    if (pa0 != nullptr) {
        RefCounted* rc = reinterpret_cast<RefCounted*>(pa0);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            BSActorPathingMessageQueue_scalar_deleting_dtor(pa0, 1);
        }
    }

    void* p98 = self->spBackwardPathQueue;
    if (p98 != nullptr) {
        RefCounted* rc = reinterpret_cast<RefCounted*>(p98);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            BSActorPathingMessageQueue_scalar_deleting_dtor(p98, 1);
        }
    }

    BSPathingLocation_dtor(reinterpret_cast<uint8_t*>(self) + 0x58);
    BSPathingLocation_dtor(reinterpret_cast<uint8_t*>(self) + 0x28);

    self->vtbl20 = IMovementSetWarp_vftable;
    IMovementInterface_dtor(reinterpret_cast<uint8_t*>(self) + 0x20);

    MovementPlannerAgent_dtor(self);
}
}   // namespace ns_MovementPlannerAgentWarp_dtor

// @f4 0x140f3cd40  game/ai/movement/MovementPlannerAgentWarp.cpp:129
namespace ns_MovementPlannerAgentWarp_RegisterWithController {
class MovementPlannerArbiter;

extern const void* IMovementSetWarp_TypeString;  // an interface id

struct IMovementControllerRegisterInterface {
    virtual void Unused0();
    virtual void Find(const void* const* id, void* result);
};

// src: RTTI (slot 4 of MovementPlannerArbiter's vtable); the function's name is not known. Keeps the registry it is given at +0xa8 and
// asks it (its second virtual function) for the interface IMovementSetWarp_TypeString, stored at +0x20.
void MovementPlannerAgentWarp_RegisterWithController(MovementPlannerArbiter* object, IMovementControllerRegisterInterface& arRegisterInterface)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<IMovementControllerRegisterInterface**>(bytes + 0xa8) = &arRegisterInterface;
    arRegisterInterface.Find(&IMovementSetWarp_TypeString, bytes + 0x20);
}
}   // namespace ns_MovementPlannerAgentWarp_RegisterWithController

// @f4 0x140f3cd70  game/ai/movement/MovementPlannerAgentWarp.cpp:140
namespace ns_MovementPlannerAgentWarp_UnregisterWithController {
class MovementPlannerArbiter;

extern const void* IMovementSetWarp_TypeString;

struct IMovementControllerRegisterInterface {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Remove(const void* const* id);
};

// src: RTTI (slot 12 of MovementPlannerArbiter's vtable); the function's name is not known. Withdraws the interface IMovementSetWarp_TypeString from the
// registry kept at +0xa8 (its fifth virtual function) and forgets the registry.
void MovementPlannerAgentWarp_UnregisterWithController(MovementPlannerArbiter* object)
{
    IMovementControllerRegisterInterface*& registry = *reinterpret_cast<IMovementControllerRegisterInterface**>(reinterpret_cast<char*>(object) + 0xa8);
    if (registry) {
        registry->Remove(&IMovementSetWarp_TypeString);
        registry = 0;
    }
}
}   // namespace ns_MovementPlannerAgentWarp_UnregisterWithController

// @f4 0x140f3cdb0  game/ai/movement/MovementPlannerAgentWarp.cpp:151
namespace ns_MovementPlannerAgentWarp_Init {
// Init: MovementPlannerAgentWarp, virtual function slot 7. Resolves the controlled
// object by form ID; when it exists, caches it as an actor (null if it is not one) and records
// whether that actor fails the movement check.


class TESForm
{
public:
    unsigned char pad00[0x1a];
    uint8_t formType;
};

TESForm* TESForm_GetFormByNumericID(uint32_t a_formID);
bool Actor_CanWarpOnPathFailure(Actor* a_actor);

class MovementAgent
{
public:
    virtual void Unk_00();
    virtual uint32_t GetFormID();
};

class MovementPlannerAgentWarp
{
public:
    virtual void Unk_00();

    void Init();

    void* unk08;
    MovementAgent* agent;
    unsigned char pad18[0x78];
    Actor* actor;
    unsigned char pad98[0x29];
    bool cannotMove;
};

void MovementPlannerAgentWarp::Init()
{
    TESForm* form = TESForm_GetFormByNumericID(agent->GetFormID());
    if (form) {
        Actor* found = form->formType == 0x41 ? reinterpret_cast<Actor*>(form) : 0;
        actor = found;
        cannotMove = !Actor_CanWarpOnPathFailure(found);
    }
}
}   // namespace ns_MovementPlannerAgentWarp_Init

// @f4 0x140f3ce00  game/ai/movement/MovementPlannerAgentWarp.cpp:165
void MovementPlannerAgentWarp_Kill(void* self)
{
    *reinterpret_cast<uint64_t*>(static_cast<unsigned char*>(self) + 0x90) = 0;
}

// @f4 0x140f3ce20  game/ai/movement/MovementPlannerAgentWarp.cpp:94
namespace ns_MovementPlannerAgentWarp_GetAgentType {
extern int S19_MovementPlannerAgentWarp;
extern unsigned char typeString_MovementPlannerAgentWarp[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementPlannerAgentWarp_QClassAgentType_typeString();

void* MovementPlannerAgentWarp_GetAgentType()
{
    if ((S19_MovementPlannerAgentWarp & 1) == 0)
    {
        S19_MovementPlannerAgentWarp = S19_MovementPlannerAgentWarp | 1;
        BSFixedString_ctor_char(typeString_MovementPlannerAgentWarp, "FailSafe Warp");
        atexit_atonexit(atexit_MovementPlannerAgentWarp_QClassAgentType_typeString);
    }
    return typeString_MovementPlannerAgentWarp;
}
}   // namespace ns_MovementPlannerAgentWarp_GetAgentType

// @f4 0x140f3ce80  game/ai/movement/MovementPlannerAgentWarp.cpp:102
namespace ns_MovementPlannerAgentWarp_QClassAgentType {
extern int S19_MovementPlannerAgentWarp;
extern unsigned char typeString_MovementPlannerAgentWarp[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementPlannerAgentWarp_QClassAgentType_typeString();

void* MovementPlannerAgentWarp_QClassAgentType()
{
    if ((S19_MovementPlannerAgentWarp & 1) == 0)
    {
        S19_MovementPlannerAgentWarp = S19_MovementPlannerAgentWarp | 1;
        BSFixedString_ctor_char(typeString_MovementPlannerAgentWarp, "FailSafe Warp");
        atexit_atonexit(atexit_MovementPlannerAgentWarp_QClassAgentType_typeString);
    }
    return typeString_MovementPlannerAgentWarp;
}
}   // namespace ns_MovementPlannerAgentWarp_QClassAgentType

// @f4 0x140f3cee0  game/ai/movement/MovementPlannerAgentWarp.cpp:111
unsigned char MovementPlannerAgentWarp_GetAgentSaveType()
{
    return 0x8b;
}

// @f4 0x140f3cef0  game/ai/movement/MovementPlannerAgentWarp.cpp:119
// MovementPlannerAgentWarp_QClassAgentSaveType: returns the constant 139 in an 8-bit result.
unsigned char MovementPlannerAgentWarp_QClassAgentSaveType()
{
	return 139;
}

// @f4 0x140f3d7d0  game/ai/movement/MovementPlannerAgentWarp.cpp:388
namespace ns_MovementPlannerAgentWarp_UpdateLargeDelta {
class MovementPlannerAgentWarp;

// src: RTTI (slot 3 of MovementPlannerAgentWarp's vtable); the function's name is not known. It does nothing (an empty virtual function).
void MovementPlannerAgentWarp_UpdateLargeDelta(MovementPlannerAgentWarp* object)
{
}
}   // namespace ns_MovementPlannerAgentWarp_UpdateLargeDelta

// @f4 0x140f3da50  game/ai/movement/MovementPlannerAgentWarp.cpp:585
namespace ns_MovementPlannerAgentWarp_OnNewPath {
// BSSpinLock::Lock  // src: PDB 1.10.155
extern void BSSpinLock_Lock(BSSpinLock* apLock, const char* apId);

// PathingRequestStopMoving::GetClassType  // src: PDB 1.10.155
extern unsigned int PathingRequestStopMoving_GetClassType(void);


// BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>  // src: PDB 1.10.155
struct PathingRequestPtr
{
    BSPathingRequest* pPtr; // 0x00
};

// MovementPlannerAgentWarp  // src: PDB 1.10.155
class MovementPlannerAgentWarp
{
public:
    char pad0[0x90];
    int eState;                      // 0x90
    unsigned int uiPathFailureCount; // 0x94
    BSSpinLock Lock;                 // 0x98

    // OnNewPath  // src: PDB 1.10.155
    void OnNewPath(const PathingRequestPtr* aspRequest);
};

// Holds the warp agent's spin lock for the duration of the call.
struct LockHolder
{
    BSSpinLock* lock;
    LockHolder(MovementPlannerAgentWarp* self) : lock(&self->Lock) {}
};

// MovementPlannerAgentWarp::OnNewPath  // src: PDB 1.10.155
void MovementPlannerAgentWarp::OnNewPath(const PathingRequestPtr* aspRequest)
{
    LockHolder holder(this);
    BSSpinLock_Lock(holder.lock, nullptr);

    unsigned int requestType = aspRequest->pPtr->GetType();
    if (requestType != PathingRequestStopMoving_GetClassType() && this->eState == 3)
        this->eState = 4;

    if (holder.lock != nullptr)
    {
        long lockCount = (long)holder.lock->lockCount;
        long last = lockCount - 1;
        if (last == 0)
        {
            holder.lock->owningThread = (unsigned)last;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&holder.lock->lockCount, last, lockCount);
        }
        else
        {
            _InterlockedDecrement((long*)&holder.lock->lockCount);
        }
    }
}
}   // namespace ns_MovementPlannerAgentWarp_OnNewPath

// @f4 0x140f3dae0  game/ai/movement/MovementPlannerAgentWarp.cpp:599
namespace ns_MovementPlannerAgentWarp_OnPathComplete {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// The spin lock released by hand; the last release of the owning thread clears the owner first.
inline void ReleaseWarpLock(BSSpinLock* lock) throw()
{
    if (lock) {
        uint32_t count = lock->lockCount;
        uint32_t remaining = count - 1;
        if (remaining == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
}

// src: reasoned layout from this function: an object whose slot 1 gives a 32-bit kind
class BSPathingRequest {
public:
    virtual void v00();
    virtual uint32_t GetKind();
};

// src: reasoned layout from this function: the event, its source first
struct WarpEvent {
    BSPathingRequest* source;
};

uint32_t PathingRequestStopMoving_GetClassType();  // the kind this agent waits for

// src: RTTI (.?AVMovementPlannerAgentWarp@@); fields from this function
class MovementPlannerAgentWarp {
public:
    virtual void v00();
    virtual void GetAgentType();
    virtual void GetAgentSaveType();
    virtual void GetPipelineStageInterface();
    virtual void RegisterWithController();
    virtual void GetDebugRenderingInterface();
    virtual void Activate();

    uint8_t unk08[0x90];
    BSSpinLock lock;   // 98
};

// src: reasoned (the lock held for the function, released by hand)
struct WarpLockHolder {
    BSSpinLock* lock;
};

// src: RTTI (slot 3 of MovementPlannerAgentWarp's vtable); the function's name is not known. Under the lock at
// +0x98, calls slot 6 when the event's source kind differs from PathingRequestStopMoving_GetClassType's.
void MovementPlannerAgentWarp_OnPathComplete(MovementPlannerAgentWarp* agent, WarpEvent* aspRequest)
{
    WarpLockHolder holder;
    holder.lock = &agent->lock;
    BSSpinLock_Lock(holder.lock, 0);
    if (aspRequest->source->GetKind() != PathingRequestStopMoving_GetClassType()) {
        agent->Activate();
    }
    ReleaseWarpLock(holder.lock);
}
}   // namespace ns_MovementPlannerAgentWarp_OnPathComplete

// @f4 0x140f3db70  game/ai/movement/MovementPlannerAgentWarp.cpp:612
void MovementPlannerAgentWarp_OnCommandModeTravel(void* self)
{
    *reinterpret_cast<uint32_t*>(static_cast<unsigned char*>(self) + 0x94) = 0;
}

// @f4 0x140f3db90  game/ai/movement/MovementPlannerAgentWarp.cpp:621
// src: reasoned layout from this function: the save stream's virtual writers (slot 1 a float, 4 and 11 a 32-bit value)
class WarpSaveStream {
public:
    virtual void v00();
    virtual void WriteFloat(float value);
    virtual void v02();
    virtual void v03();
    virtual void WriteUInt32(uint32_t value);
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void WriteID(uint32_t value);
};

// src: reasoned layout from this function: the warp target, its ID at +0x14
struct WarpTarget {
    uint8_t unk00[0x14];
    uint32_t id;   // 14
};

// src: RTTI (.?AVMovementPlannerAgentWarp@@); fields from this function
struct MovementPlannerAgentWarpView {
    uint8_t unk00[0x28];
    uint8_t unk28[0x30];    // 28 (a saved location)
    uint8_t unk58[0x30];    // 58 (a saved location)
    float unk88;            // 88
    uint32_t unk8C;
    WarpTarget* target;     // 90
    uint8_t unk98[0x18];
    uint32_t unkB0;         // B0
    uint32_t unkB4;         // B4
};

void BSPathingLocation_Write(void* location, WarpSaveStream* stream);  // saves a location

// src: RTTI (slot 11 of MovementPlannerAgentWarp's vtable); the function's name is not known. Saves the locations at
// +0x28 and +0x58, the float at +0x88, the target's ID (0 without one) and the values at +0xB0 and +0xB4.
void MovementPlannerAgentWarp_SaveGame(MovementPlannerAgentWarpView* agent, WarpSaveStream* stream)
{
    BSPathingLocation_Write(agent->unk28, stream);
    BSPathingLocation_Write(agent->unk58, stream);
    stream->WriteFloat(agent->unk88);
    stream->WriteID(agent->target ? agent->target->id : 0);
    stream->WriteUInt32(agent->unkB0);
    stream->WriteUInt32(agent->unkB4);
}

// @f4 0x140f3dc20  game/ai/movement/MovementPlannerAgentWarp.cpp:634
namespace ns_MovementPlannerAgentWarp_LoadGame {
struct EffectTransform;

struct BSPathingStreamRead
{
    const void* const* dispatch;

    void ReadFloat(float& value)
    {
        typedef void (*Read)(BSPathingStreamRead*, float*);
        reinterpret_cast<Read>(dispatch[1])(this, &value);
    }

    void ReadWord(uint32_t& value)
    {
        typedef void (*Read)(BSPathingStreamRead*, uint32_t*);
        reinterpret_cast<Read>(dispatch[4])(this, &value);
    }

    void ReadFormId(uint32_t& id)
    {
        typedef void (*Read)(BSPathingStreamRead*, uint32_t*);
        reinterpret_cast<Read>(dispatch[12])(this, &id);
    }
};

struct Form
{
    void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t id;
    uint16_t loadState;
    uint8_t type;
};

Form* TESForm_GetFormByNumericID(uint32_t id);
bool Actor_CanWarpOnPathFailure(Form* actor);
void BSPathingLocation_Read(EffectTransform* transform, BSPathingStreamRead* buffer);

struct MovementPlannerAgentWarp
{
    template <class T>
    T& FieldAt(size_t offset)
    {
        return *reinterpret_cast<T*>(reinterpret_cast<char*>(this) + offset);
    }

    void LoadBase(BSPathingStreamRead* buffer)
    {
        struct BaseState
        {
            const void* const* dispatch;
        };
        BaseState& base = FieldAt<BaseState>(0x20);
        typedef void (*Load)(BaseState*, BSPathingStreamRead*);
        reinterpret_cast<Load>(base.dispatch[6])(&base, buffer);
    }
};

void MovementPlannerAgentWarp_LoadGame(MovementPlannerAgentWarp* state, BSPathingStreamRead& buffer)
{
    state->LoadBase(&buffer);
    BSPathingLocation_Read(&state->FieldAt<EffectTransform>(0x28), &buffer);
    BSPathingLocation_Read(&state->FieldAt<EffectTransform>(0x58), &buffer);
    buffer.ReadFloat(state->FieldAt<float>(0x88));

    uint32_t actorId;
    buffer.ReadFormId(actorId);
    Form* actor = TESForm_GetFormByNumericID(actorId);
    state->FieldAt<Form*>(0x90) = actor ? (actor->type == 0x41 ? actor : 0) : 0;

    uint32_t mode;
    buffer.ReadWord(mode);
    state->FieldAt<uint32_t>(0xb0) = mode;
    buffer.ReadWord(state->FieldAt<uint32_t>(0xb4));

    Form* owner = state->FieldAt<Form*>(0x90);
    if (owner)
        state->FieldAt<bool>(0xc1) = !Actor_CanWarpOnPathFailure(owner);
    if (state->FieldAt<uint32_t>(0xb0) == 2)
        state->FieldAt<uint32_t>(0xb0) = 1;
}
}   // namespace ns_MovementPlannerAgentWarp_LoadGame

// @f4 0x140f3e300  game/ai/movement/MovementPlannerAgentWarp.cpp:480
namespace ns_MovementPlannerAgentWarp_BuildForwardRequest {
class BSIntrusiveRefCounted
{
public:
    volatile long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer& operator=(T* apPtr)
    {
        if (apPtr)
            _InterlockedIncrement(&apPtr->uiRefCount);
        T* pOld = pPtr;
        if (pOld != apPtr)
        {
            pPtr = apPtr;
            apPtr = pOld;
        }
        if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0)
            delete apPtr;
        return *this;
    }
    T* operator->() const { return pPtr; }
    T* get() const { return pPtr; }

    T* pPtr;
};


template <class T, class Allocator>
class BSTArrayRefCounted
{
public:
    void DecRefCount();
};

struct BSPathingRestrictions
{
    BSTArrayRefCounted<BSPathingAvoidNode, BSTArrayHeapAllocator>* pAvoidNodes;   // +00
};

struct BSPathingSearchParameters
{
    char pad00[0x10];
};

struct BSPathingActorAttributes
{
    float fUnk00;                     // +00
    char pad04[0x1c - 0x04];
    char cUnk1C;                      // +1C
};

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
    virtual unsigned int GetType() const;
    virtual void CopyInto(BSPathingRequest* apRequest) const;   // name is a guess

    char pad10[0x98 - 0x10];
    BSPathingRestrictions Restrictions;            // +98
    char padA0[0xb0 - 0xa0];
    BSPathingSearchParameters SearchParameters;    // +B0
    BSPathingActorAttributes ActorAttributes;      // +C0
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}


template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

template <class Key, class Creator, unsigned int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    struct Entry
    {
        Key Key;
        Creator* pValue;
        Entry* pNext;
    };

    __forceinline Entry* Find(Key aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, aKey, 0);
        Entry* pResult = 0;
        if (pEntries)
        {
            Entry* pEntry = &pEntries[uiCRC & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->Key == aKey)
                    {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    char pad00[0xc];
    unsigned int uiCapacity;          // +0C
    char pad10[0x18 - 0x10];
    Entry* pSentinel;                 // +18
    char pad20[0x620 - 0x20];
    Entry* pEntries;                  // +620
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<BSPathingRequest>, 64, BSTSingletonImplicit> PathingRequestFactory;

extern "C" const float fWarpRequestActorRadiusSC_uValue_str;

class MovementPlannerAgentWarp
{
private:
    bool BuildForwardRequest(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspOutRequest, const BSPathingRequest& arPreviousRequest);
};

// src: PC_PDB_2019 0x140f3e300
bool MovementPlannerAgentWarp::BuildForwardRequest(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspOutRequest, const BSPathingRequest& arPreviousRequest)
{
    const unsigned int uiType = arPreviousRequest.GetType();
    BSPathingRequest* pRequest = 0;
    const PathingRequestFactory::Entry* pEntry = BSTSingletonImplicit<PathingRequestFactory>::QInstance().Find(uiType);
    if (pEntry)
    {
        const IBSTCreator<BSPathingRequest>* pCreator = pEntry->pValue;
        if (pCreator)
            pRequest = pCreator->Create();
    }
    aspOutRequest = pRequest;

    const bool bResult = aspOutRequest.get() != 0;
    if (bResult)
    {
        arPreviousRequest.CopyInto(aspOutRequest.get());
        BSTArrayRefCounted<BSPathingAvoidNode, BSTArrayHeapAllocator>*& rpAvoidNodes = aspOutRequest->Restrictions.pAvoidNodes;
        if (rpAvoidNodes)
        {
            BSTArrayRefCounted<BSPathingAvoidNode, BSTArrayHeapAllocator>* pAvoidNodes = rpAvoidNodes;
            rpAvoidNodes = 0;
            pAvoidNodes->DecRefCount();
        }
        aspOutRequest->ActorAttributes.fUnk00 = fWarpRequestActorRadiusSC_uValue_str;
        aspOutRequest->ActorAttributes.cUnk1C = 11;
    }
    return bResult;
}
}   // namespace ns_MovementPlannerAgentWarp_BuildForwardRequest

// @f4 0x140f3e450  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MovementPlannerAgentWarp_lambda_df918afb_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool MovementPlannerAgentWarp_lambda_df918afb_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_MovementPlannerAgentWarp_lambda_df918afb_operator_call

// @f4 0x140f3e4d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MovementPlannerAgentWarp_lambda_c02cab9e_operator_call {
// MovementPlannerAgentWarp_lambda_c02cab9e_operator_call: visitor body. Registers each visited item under the visitor's ID in the
// global table. Returns false.

struct RegistryTable
{
    void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* a_item, unsigned int a_id);
};

struct GlobalRegistry
{
    unsigned char pad000[0x200];
    RegistryTable table;
};

extern GlobalRegistry* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

struct RegisterItemsVisitor
{
    bool MovementPlannerAgentWarp_lambda_c02cab9e_operator_call(void** a_item);

    unsigned int id;
};

bool RegisterItemsVisitor::MovementPlannerAgentWarp_lambda_c02cab9e_operator_call(void** aHandle)
{
    void* item = *aHandle;
    if (item) {
        BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table.BSResource_Streamer_RescheduleEntry_BSAnimationDBData(item, id);
    }
    return false;
}
}   // namespace ns_MovementPlannerAgentWarp_lambda_c02cab9e_operator_call

// @f4 0x140f3e560  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MovementPlannerAgentWarp_lambda_2b1331f6_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool MovementPlannerAgentWarp_lambda_2b1331f6_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_MovementPlannerAgentWarp_lambda_2b1331f6_operator_call

// @f4 0x140f3e580  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MovementPlannerAgentWarp_lambda_2b1331f6_helper_func_cdecl {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

// Forces an entry into the static tri-shape database. // src: PDB 1.10.155
extern "C" void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(unsigned __int64 aSingleton, void* aHandle);

// src: PDB 1.10.155  <lambda_2b1331f66542bc670ec6de51c5a9399c>::<helper_func_cdecl>
char MovementPlannerAgentWarp_lambda_2b1331f6_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return 1;
}
}   // namespace ns_MovementPlannerAgentWarp_lambda_2b1331f6_helper_func_cdecl

// @f4 0x140f3e5d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MovementPlannerAgentWarp_lambda_e0d9fdf6_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MovementPlannerAgentWarp_lambda_e0d9fdf6_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_MovementPlannerAgentWarp_lambda_e0d9fdf6_operator_call

// @f4 0x140f3e620  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MovementPlannerAgentWarp_lambda_e0d9fdf6_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MovementPlannerAgentWarp_lambda_e0d9fdf6_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_MovementPlannerAgentWarp_lambda_e0d9fdf6_helper_func_cdecl

// @f4 0x140f3e6a0  bscore/BSTArray.inl:665
namespace ns_BSTArray_Add_AVOID_NODE_TYPE {
struct Object;
struct NiPoint3;
struct Elem2_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct NiPoint3
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

struct Elem2_0
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	char pad0c[0xc];
	float f18;
	float f1c;
	unsigned int u20;
};

unsigned int BSTArray_Add_AVOID_NODE_TYPE(Object* apThis, NiPoint3* aP0, float aP1, float aP2, unsigned int aP3)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm38(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm38, capacity2, 0x24);
	unsigned int v1 = (unsigned int)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_0* v2 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	v2->u0 = aP0->u0;
	v2->u4 = aP0->u4;
	v2->u8 = aP0->u8;
	v2->f18 = aP1;
	v2->f1c = aP2;
	v2->u20 = (unsigned int)aP3;
	}
	}
	return v1;
}
}   // namespace ns_BSTArray_Add_AVOID_NODE_TYPE

// @f4 0x140f3e750  bscore/BSTArray.inl:1394
namespace ns_BSTArray_ConstructItems_AVOID_NODE_TYPE {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
};

class BSPathingAvoidNode {
public:
    enum AVOID_NODE_TYPE : int;
private:
    NiPoint3 Point1, Point2;
    float fRadius, fCost;
    AVOID_NODE_TYPE eType;
public:
    BSPathingAvoidNode(const NiPoint3& point, float radius, float cost, AVOID_NODE_TYPE type)
        : Point1(point), fRadius(radius), fCost(cost), eType(type) {}
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1, class P2, class P3>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0 aP0, P1 aP1, P2 aP2, P3 aP3);
};

template<> template<>
// src: PC_PDB_2019 0x140f3e750
void BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::ConstructItems<const NiPoint3&, float, float, BSPathingAvoidNode::AVOID_NODE_TYPE>(
    unsigned aiStartIndex, unsigned aiCount, const NiPoint3& aP0, float aP1, float aP2, BSPathingAvoidNode::AVOID_NODE_TYPE aP3)
{
    BSPathingAvoidNode* next = static_cast<BSPathingAvoidNode*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSPathingAvoidNode(aP0, aP1, aP2, aP3);
}
}   // namespace ns_BSTArray_ConstructItems_AVOID_NODE_TYPE

// @f4 0x140f3e8b0  bspathfinding/bspathingstream.h:142
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* BSPathingStreamRead_ReadEnum_MovementPlannerAgentWarp_STATE(Source* source, uint32_t* value)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *value = result;
    return status;
}

// @f4 0x140f3e8e0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_MovementPlannerAgentWarp {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementPlannerAgentWarp;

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
    bool BSTScatterTableBase_SetAtImpl_MovementAgent(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_MovementAgent();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<MovementAgent>* creator = this;
        BSTSingletonImplicit_QInstance_MovementAgent()->creators.BSTScatterTableBase_SetAtImpl_MovementAgent(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementPlannerAgentWarp, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementPlannerAgentWarp, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementPlannerAgentWarp

// @f4 0x140f3e930  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_MovementPlannerAgentWarp {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementPlannerAgentWarp;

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
    bool BSTScatterTableBase_SetAtImpl_MovementAgent(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_MovementAgent();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    BSTSingletonImplicit_QInstance_MovementAgent()->creators.BSTScatterTableBase_SetAtImpl_MovementAgent(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementPlannerAgentWarp

// @f4 0x140f3e980  bspathfinding/MovementAgent.h:166
namespace ns_AutoRegisterMovementAgentCreator_MovementPlannerAgentWarp_ctor {
// Vtables stored into the object during construction.
extern void* AutoRegisterFactory_vftable_MovementPlannerAgentWarp;
extern void* AutoRegisterMovementAgentCreator_MovementPlannerAgentWarp_vftable;

FactoryBase* BSTSingletonImplicit_QInstance_MovementAgent(CreatorObject* object);
void BSTScatterTableBase_SetAtImpl_MovementAgent(void* subobject, void* manager, CreatorObject** owner);
void MovementAgent_RegisterSaveType(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* AutoRegisterMovementAgentCreator_MovementPlannerAgentWarp_ctor(CreatorObject* object, void* arIdentifier, bool aucSaveType)
{
    object->vtable = &AutoRegisterFactory_vftable_MovementPlannerAgentWarp;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_MovementAgent(object);
    BSTScatterTableBase_SetAtImpl_MovementAgent(&base->field_08, arIdentifier, &self);
    object->vtable = &AutoRegisterMovementAgentCreator_MovementPlannerAgentWarp_vftable;
    MovementAgent_RegisterSaveType(aucSaveType, arIdentifier);
    return object;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_MovementPlannerAgentWarp_ctor

// @f4 0x140f3eac0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementPlannerAgentWarp {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSFixedString;

class MovementAgent;

class MovementPlannerAgentWarp;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementPlannerAgentWarp@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementPlannerAgentWarp@@VMovementAgent@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMovementPlannerAgentWarp@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<MovementPlannerAgentWarp, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<MovementPlannerAgentWarp, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<MovementPlannerAgentWarp, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<MovementPlannerAgentWarp, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementPlannerAgentWarp

// @f4 0x140f3eb10
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementPlannerAgentWarp {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSFixedString;

class MovementAgent;

class MovementPlannerAgentWarp;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementPlannerAgentWarp@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementPlannerAgentWarp@@VMovementAgent@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementPlannerAgentWarp

// @f4 0x140f3eb60
namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementPlannerAgentWarp {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSFixedString;

class MovementAgent;

class MovementPlannerAgentWarp;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class T> struct AutoRegisterMovementAgentCreator;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementPlannerAgentWarp@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementPlannerAgentWarp@@VMovementAgent@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMovementPlannerAgentWarp@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<MovementPlannerAgentWarp, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AU?$AutoRegisterMovementAgentCreator@VMovementPlannerAgentWarp@@@@)
template <>
struct AutoRegisterMovementAgentCreator<MovementPlannerAgentWarp> : public AutoRegisterCreator<MovementPlannerAgentWarp, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> {
public:
    virtual ~AutoRegisterMovementAgentCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterMovementAgentCreator<MovementPlannerAgentWarp>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterMovementAgentCreator<MovementPlannerAgentWarp>* object, unsigned int flags)
{
    object->AutoRegisterMovementAgentCreator<MovementPlannerAgentWarp>::~AutoRegisterMovementAgentCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementPlannerAgentWarp

// @f4 0x140f3ebb0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementPlannerAgentWarp {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MovementAgent;

class MovementPlannerAgentWarp;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementPlannerAgentWarp@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>* object, unsigned int flags)
{
    object->BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementPlannerAgentWarp

// @f4 0x140f3ec00
namespace ns_IMovementSetWarp_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IMovementInterface_dtor(void* object);

// src: RTTI (IMovementSetWarp, vtable slot 0 is its scalar deleting destructor)
class IMovementSetWarp
{
public:
	virtual ~IMovementSetWarp() { IMovementInterface_dtor(this); }

	void* IMovementSetWarp_scalar_deleting_dtor(unsigned int flags);
};

void* IMovementSetWarp::IMovementSetWarp_scalar_deleting_dtor(unsigned int flags)
{
	this->IMovementSetWarp::~IMovementSetWarp();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_IMovementSetWarp_scalar_deleting_dtor

// @f4 0x140f3ec60
namespace ns_MovementPlannerAgentWarp_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MovementPlannerAgentWarp;

void MovementPlannerAgentWarp_dtor(MovementPlannerAgentWarp* object);  // MovementPlannerAgentWarp's destructor

// src: RTTI (slot 0 of MovementPlannerAgentWarp's vtable, .?AVMovementPlannerAgentWarp@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(MovementPlannerAgentWarp* object, unsigned int flags)
{
    MovementPlannerAgentWarp_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_MovementPlannerAgentWarp_scalar_deleting_dtor

// @f4 0x140f3ecc0  game/ai/movement/MovementPlannerAgentWarp.h:123
namespace ns_MovementPlannerAgentWarp_AllowPlayerDialogueWarping {
struct MovementPlannerAgentWarp {
    char m_pad[0xa0];
    unsigned char m_value;
};

void MovementPlannerAgentWarp_AllowPlayerDialogueWarping(MovementPlannerAgentWarp* self, bool aValue) { self->m_value = aValue; }
}   // namespace ns_MovementPlannerAgentWarp_AllowPlayerDialogueWarping

// @f4 0x140f3ecd0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_MovementPlannerAgentWarp_MovementAgent_Create {
class MemoryManager;
class MovementPlannerAgentWarp;
class MovementAgent;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern MovementPlannerAgentWarp* MovementPlannerAgentWarp_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent> {
public:
    virtual ~BSTDerivedCreator();
    virtual MovementPlannerAgentWarp* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
MovementPlannerAgentWarp* BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0xc8;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return MovementPlannerAgentWarp_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_MovementPlannerAgentWarp_MovementAgent_Create

// @f4 0x140f3ed20  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_MovementPlannerAgentWarp_MovementAgent_Destroy {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MovementPlannerAgentWarp;




// src: RTTI (slot 2 of BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>* creator, MovementAgent* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_MovementPlannerAgentWarp_MovementAgent_Destroy

// @f4 0x140f3ed40  bspathfinding/BSPathingSolution.h:548
// src: PC_PDB_2019 BSVirtualPathingNode
class BSVirtualPathingNode
{
public:
    unsigned __int64 data[7];
};

struct NodeArray
{
    unsigned int capacity;
    union
    {
        BSVirtualPathingNode* heap;
        char local[2 * sizeof(BSVirtualPathingNode)];
    } storage;
    unsigned int size;

    const BSVirtualPathingNode* QBuffer() const
    {
        return (capacity & 0x80000000) ? reinterpret_cast<const BSVirtualPathingNode*>(storage.local) : storage.heap;
    }

    const BSVirtualPathingNode& operator[](unsigned int index) const { return QBuffer()[index]; }
};

// src: RTTI
class BSPathingSolution
{
public:
    unsigned int refCount;
    NodeArray VirtualPathingNodes;
    int iFirstLoadedVirtualNodeIndex;
    int iLastLoadedVirtualNodeIndex;

    const BSVirtualPathingNode* GetLastLoadedVirtualNode() const;
};

// src: PC_PDB_2019 0x140f3ed40
const BSVirtualPathingNode* BSPathingSolution::GetLastLoadedVirtualNode() const
{
    if (iFirstLoadedVirtualNodeIndex >= 0)
        return &VirtualPathingNodes[iFirstLoadedVirtualNodeIndex];
    return 0;
}

// @f4 0x140f3ed70  bspathfinding/BSPathingSolution.h:555
struct Elem {
    char data[0x38];
};

#pragma pack(push, 4)
struct Holder {
    char pad0[8];
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    uint32_t pad1;
    union {
        char inlineData[0x7c];
        Elem* external;
    };
    uint32_t index;

    Elem* Current()
    {
        Elem* result = 0;
        if ((int32_t)index >= 0) {
            Elem* base;
            if (isLocal) {
                base = (Elem*)inlineData;
            } else {
                base = external;
            }
            result = &base[index];
        }
        return result;
    }
};

#pragma pack(pop)

Elem* BSPathingSolution_GetLastLoadedVirtualNode(Holder* self)
{
    return self->Current();
}

// @f4 0x140f3eda0  bspathfinding/BSVirtualPathingNode.h:114
void* BSVirtualPathingNode_GetLocation_MovementPlannerAgentWarp(void* value)
{
    return value;
}

// @f4 0x140f3edb0  bspathfinding/BSPathingActorAttributes.h:191
namespace ns_BSPathingActorAttributes_QAllowWarpOnConsecutiveFailure {
struct BSPathingActorAttributes
{
    uint32_t BSPathingActorAttributes_QAllowWarpOnConsecutiveFailure() const;

    uint8_t unk00[0x18];
    uint32_t unkBits : 10; // 0x18
    uint32_t flag : 1;    // bit 10
};

// Returns flag bit 10.
uint32_t BSPathingActorAttributes::BSPathingActorAttributes_QAllowWarpOnConsecutiveFailure() const
{
    return flag;
}
}   // namespace ns_BSPathingActorAttributes_QAllowWarpOnConsecutiveFailure

// @f4 0x140f3edc0  bspathfinding/BSPathingRequest.h:324
namespace ns_BSPathingRequest_QAllowWarpOnConsecutiveFailure {
struct BSPathingRequest {
    char m_pad_0x0[0xd8];
    unsigned ActorAttributes_uiData;
    unsigned QAllowWarpOnConsecutiveFailure();
};

unsigned BSPathingRequest::QAllowWarpOnConsecutiveFailure() { return (ActorAttributes_uiData >> 10) & 1; }
}   // namespace ns_BSPathingRequest_QAllowWarpOnConsecutiveFailure

// @f4 0x142aaf880  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementPlannerAgentWarp {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementPlannerAgentWarp();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementPlannerAgentWarp() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementPlannerAgentWarp);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementPlannerAgentWarp

// @f4 0x142aaf8b0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_MovementPlannerAgentWarp()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142aaf8c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementPlannerAgentWarp {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementPlannerAgentWarp();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementPlannerAgentWarp()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementPlannerAgentWarp);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementPlannerAgentWarp

// @f4 0x142aaf8d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementPlannerAgentWarp {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementPlannerAgentWarp();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementPlannerAgentWarp()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementPlannerAgentWarp);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementPlannerAgentWarp

// @f4 0x142aaf8e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MovementPlannerAgentWarp {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MovementPlannerAgentWarp();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MovementPlannerAgentWarp()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MovementPlannerAgentWarp);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MovementPlannerAgentWarp

// @f4 0x142aaf8f0  game/ai/movement/MovementPlannerAgentWarp.cpp:44
namespace ns_init_IMovementSetWarp_TypeString {
class BSFixedString;

extern BSFixedString IMovementSetWarp_TypeString;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_IMovementSetWarp_TypeString();

// src: The initializer's string literal supplies the name.
void InitializeIMovementSetWarpFixedString()
{
    BSFixedString_ctor_char(&IMovementSetWarp_TypeString, "IMovementSetWarp");
    atexit_atonexit(atexit_IMovementSetWarp_TypeString);
}
}   // namespace ns_init_IMovementSetWarp_TypeString

// @f4 0x142aaf920  bscore/bscoremath.h:47
namespace ns_init_DEG_15_MovementPlannerAgentWarp {
extern float DEG_1_MovementPlannerAgentWarp;
extern float real_41700000;
extern float DEG_15_MovementPlannerAgentWarp;

void init_DEG_15_MovementPlannerAgentWarp()
{
	DEG_15_MovementPlannerAgentWarp = real_41700000 * DEG_1_MovementPlannerAgentWarp;
}
}   // namespace ns_init_DEG_15_MovementPlannerAgentWarp

// @f4 0x142aaf940  bscore/bscoremath.h:44
namespace ns_init_DEG_1_MovementPlannerAgentWarp {
extern float DEG_TO_RAD_MovementPlannerAgentWarp;
extern float DEG_1_MovementPlannerAgentWarp;

void init_DEG_1_MovementPlannerAgentWarp()
{
    DEG_1_MovementPlannerAgentWarp = DEG_TO_RAD_MovementPlannerAgentWarp;
}
}   // namespace ns_init_DEG_1_MovementPlannerAgentWarp

// @f4 0x142aaf960  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_MovementPlannerAgentWarp[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_MovementPlannerAgentWarp()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_MovementPlannerAgentWarp, 0);
}

// @f4 0x142aafa90  game/ai/movement/MovementPlannerAgentWarp.cpp:50
namespace ns_init_bWarpOnConsecutiveFailuresSC {
// dynamic initializer for 'bWarpOnConsecutiveFailuresSC'  // src: PDB 1.10.155

extern unsigned int tls_index;            // thread-local guard index
extern __declspec(thread) int etMemContextS;  // dynamic-initialization guard
extern void* SettingT_INISettingCollection_pCollection;                   // INISettingCollection instance
extern unsigned char bWarpOnConsecutiveFailuresSC[];         // bWarpOnConsecutiveFailuresSC

void SettingT_INISettingCollection_InitCollection();                 // initialize the settings collection
__int64 atexit_atonexit(__int64);       // register an atexit callback
void atexit_bWarpOnConsecutiveFailuresSC();                 // atexit destructor for the setting

typedef void (*AddSettingFn)(void* collection, void* setting);

__int64 init_bWarpOnConsecutiveFailuresSC()
{
    int savedGuard = etMemContextS;
    etMemContextS = 99;

    SettingT_INISettingCollection_InitCollection();
    void* collection = SettingT_INISettingCollection_pCollection;
    AddSettingFn* vtable = *(AddSettingFn**)collection;
    vtable[1](collection, bWarpOnConsecutiveFailuresSC);

    __int64 destructor = (__int64)&atexit_bWarpOnConsecutiveFailuresSC;
    etMemContextS = savedGuard;
    return atexit_atonexit(destructor);
}
}   // namespace ns_init_bWarpOnConsecutiveFailuresSC

// @f4 0x142aafaf0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_MovementPlannerAgentWarp {
extern float fHk2BSScaleSC_MovementPlannerAgentWarp;
extern float fBS2HkScaleSC_MovementPlannerAgentWarp;

void init_bhkConvert_fBS2HkScaleSC_MovementPlannerAgentWarp()
{
    fBS2HkScaleSC_MovementPlannerAgentWarp = 1.0f / fHk2BSScaleSC_MovementPlannerAgentWarp;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_MovementPlannerAgentWarp

// @f4 0x142aafb10  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementPlannerAgentWarp {
extern float DEG_15_MovementPlannerAgentWarp;
extern float fMaxAngleToConsiderForwardC_MovementPlannerAgentWarp;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementPlannerAgentWarp()
{
    fMaxAngleToConsiderForwardC_MovementPlannerAgentWarp = DEG_15_MovementPlannerAgentWarp;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementPlannerAgentWarp

// @f4 0x142aafba0  bspathfinding/MovementDefines.h:205
extern float DEG_1_MovementPlannerAgentWarp;
extern float fSmallAngleS_MovementPlannerAgentWarp;

void init_Movement_Constants_fSmallAngleS_MovementPlannerAgentWarp()
{
    fSmallAngleS_MovementPlannerAgentWarp = DEG_1_MovementPlannerAgentWarp;
}

// @f4 0x142aafbc0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementPlannerAgentWarp {
extern float DEG_1_MovementPlannerAgentWarp;
extern float fSmallAngleSpeedS_MovementPlannerAgentWarp;

void init_Movement_Constants_fSmallAngleSpeedS_MovementPlannerAgentWarp()
{
    fSmallAngleSpeedS_MovementPlannerAgentWarp = DEG_1_MovementPlannerAgentWarp;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementPlannerAgentWarp

// @f4 0x142aafd30  game/ai/movement/MovementPlannerAgentWarp.cpp:51
namespace ns_init_iWarpMaxPathFailureCountSC {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting iWarpMaxPathFailureCountSC;   // INISetting "iWarpMaxPathFailureCount:Pathfinding"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_iWarpMaxPathFailureCountSC();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iWarpMaxPathFailureCount:Pathfinding": registers it with the INISettingCollection.
// src: STRING "iWarpMaxPathFailureCount:Pathfinding" (the key of the setting at iWarpMaxPathFailureCountSC)
void InitINISetting_iWarpMaxPathFailureCount_Pathfinding()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&iWarpMaxPathFailureCountSC);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_iWarpMaxPathFailureCountSC);
}
}   // namespace ns_init_iWarpMaxPathFailureCountSC

// @f4 0x142aafd90  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_MovementPlannerAgentWarp {
extern float fBS2HkScaleSC_MovementPlannerAgentWarp;
extern float vBS2HkScaleSC_MovementPlannerAgentWarp;
extern float vBS2HkScaleSC_m128_f32_1_MovementPlannerAgentWarp;
extern float vBS2HkScaleSC_m128_f32_2_MovementPlannerAgentWarp;

void init_bhkConvert_vBS2HkScaleSC_MovementPlannerAgentWarp()
{
	vBS2HkScaleSC_MovementPlannerAgentWarp = fBS2HkScaleSC_MovementPlannerAgentWarp;
	vBS2HkScaleSC_m128_f32_1_MovementPlannerAgentWarp = fBS2HkScaleSC_MovementPlannerAgentWarp;
	vBS2HkScaleSC_m128_f32_2_MovementPlannerAgentWarp = fBS2HkScaleSC_MovementPlannerAgentWarp;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_MovementPlannerAgentWarp

// @f4 0x142aafdc0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_MovementPlannerAgentWarp {
extern float fHk2BSScaleSC_MovementPlannerAgentWarp;
extern float vHk2BSScaleSC_MovementPlannerAgentWarp;
extern float vHk2BSScaleSC_m128_f32_1_MovementPlannerAgentWarp;
extern float vHk2BSScaleSC_m128_f32_2_MovementPlannerAgentWarp;

void init_bhkConvert_vHk2BSScaleSC_MovementPlannerAgentWarp()
{
	vHk2BSScaleSC_MovementPlannerAgentWarp = fHk2BSScaleSC_MovementPlannerAgentWarp;
	vHk2BSScaleSC_m128_f32_1_MovementPlannerAgentWarp = fHk2BSScaleSC_MovementPlannerAgentWarp;
	vHk2BSScaleSC_m128_f32_2_MovementPlannerAgentWarp = fHk2BSScaleSC_MovementPlannerAgentWarp;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_MovementPlannerAgentWarp

// @f4 0x142be54e0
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

// @f4 0x142be5540
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementPlannerAgentWarp {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementPlannerAgentWarp()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementPlannerAgentWarp

// @f4 0x142be5550
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementPlannerAgentWarp {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementPlannerAgentWarp()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementPlannerAgentWarp

// @f4 0x142be5560
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MovementPlannerAgentWarp {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MovementPlannerAgentWarp()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MovementPlannerAgentWarp

// @f4 0x142be5570
namespace ns_atexit_IMovementSetWarp_TypeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementSetWarp_TypeString;
void BSFixedString_dtor(void *object);

void atexit_IMovementSetWarp_TypeString() { BSFixedString_dtor(&IMovementSetWarp_TypeString); }
}   // namespace ns_atexit_IMovementSetWarp_TypeString

// @f4 0x142be5580
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementAgent_vftable;
extern void* autoRegisterMovementPathManagerAgentFailSafeWarp;

void atexit_autoRegisterMovementPathManagerAgentFailSafeWarp()
{
    autoRegisterMovementPathManagerAgentFailSafeWarp = &IBSTCreator_MovementAgent_vftable;
}

// @f4 0x142be5590
namespace ns_atexit_bWarpOnConsecutiveFailuresSC {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bWarpOnConsecutiveFailuresSC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bWarpOnConsecutiveFailures:Pathfinding" (the key of the setting at bWarpOnConsecutiveFailuresSC)
void DestroyINISetting_bWarpOnConsecutiveFailures_Pathfinding()
{
	bWarpOnConsecutiveFailuresSC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bWarpOnConsecutiveFailuresSC));
	Setting_dtor(&bWarpOnConsecutiveFailuresSC);
}
}   // namespace ns_atexit_bWarpOnConsecutiveFailuresSC

// @f4 0x142be55d0
namespace ns_atexit_fMinFailureDistanceSC {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fMinFailureDistanceSC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fMinFailureDistance:Pathfinding" (the key of the setting at fMinFailureDistanceSC)
void DestroyINISetting_fMinFailureDistance_Pathfinding()
{
	fMinFailureDistanceSC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fMinFailureDistanceSC));
	Setting_dtor(&fMinFailureDistanceSC);
}
}   // namespace ns_atexit_fMinFailureDistanceSC

// @f4 0x142be5610
namespace ns_atexit_fWarpMaxTimeSC {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fWarpMaxTimeSC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fWarpMaxTime:Pathfinding" (the key of the setting at fWarpMaxTimeSC)
void DestroyINISetting_fWarpMaxTime_Pathfinding()
{
	fWarpMaxTimeSC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fWarpMaxTimeSC));
	Setting_dtor(&fWarpMaxTimeSC);
}
}   // namespace ns_atexit_fWarpMaxTimeSC

// @f4 0x142be5650
namespace ns_atexit_fWarpPathOffsetSC {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fWarpPathOffsetSC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fWarpPathOffset:Pathfinding" (the key of the setting at fWarpPathOffsetSC)
void DestroyINISetting_fWarpPathOffset_Pathfinding()
{
	fWarpPathOffsetSC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fWarpPathOffsetSC));
	Setting_dtor(&fWarpPathOffsetSC);
}
}   // namespace ns_atexit_fWarpPathOffsetSC

// @f4 0x142be5690
namespace ns_atexit_fWarpRequestActorRadiusSC {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fWarpRequestActorRadiusSC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fWarpRequestActorRadius:Pathfinding" (the key of the setting at fWarpRequestActorRadiusSC)
void DestroyINISetting_fWarpRequestActorRadius_Pathfinding()
{
	fWarpRequestActorRadiusSC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fWarpRequestActorRadiusSC));
	Setting_dtor(&fWarpRequestActorRadiusSC);
}
}   // namespace ns_atexit_fWarpRequestActorRadiusSC

// @f4 0x142be56d0


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* iWarpMaxPathFailureCountSC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "iWarpMaxPathFailureCount:Pathfinding" (the key of the setting at iWarpMaxPathFailureCountSC)
void DestroyINISetting_iWarpMaxPathFailureCount_Pathfinding()
{
	iWarpMaxPathFailureCountSC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&iWarpMaxPathFailureCountSC));
	Setting_dtor(&iWarpMaxPathFailureCountSC);
}

// @f4 0x142be5710
namespace ns_atexit_MovementPlannerAgentWarp_QClassAgentType_typeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_MovementPlannerAgentWarp;
void BSFixedString_dtor(void *object);

void atexit_MovementPlannerAgentWarp_QClassAgentType_typeString() { BSFixedString_dtor(&typeString_MovementPlannerAgentWarp); }
}   // namespace ns_atexit_MovementPlannerAgentWarp_QClassAgentType_typeString
