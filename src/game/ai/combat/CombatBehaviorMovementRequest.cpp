// Functions of game/ai/combat/CombatBehaviorMovementRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiRefObject.h"
#include <new>
#include <string.h>
#include "MemoryManager.h"
#include <windows.h>
#include <emmintrin.h>
#include "shared/BSTSmallArrayHeapAllocatorCore.h"
#include "shared/BehaviorThread.h"
#include "shared/ChildLink.h"
#include "shared/CombatBehaviorBranch.h"
#include "shared/CombatBehaviorExpression.h"
#include "shared/CountedRefHolder.h"
#include "shared/CountedRefObject.h"
#include "shared/DeletableObject.h"
#include "shared/EntryManager.h"
#include "shared/EventObjectHandle.h"
#include "shared/ManagedObject.h"
#include "shared/Member28_Object.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnedRef.h"
#include "shared/PolymorphicObject.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "shared/ThreadStateOwner.h"
#include "shared/VtableObject.h"
#include "Actor.h"
#include "shared/CombatBehaviorStack.h"
#include "NiPointer.h"
#include "shared/BGSSaveGameBuffer.h"
#include "BSPointerHandle.h"
#include "shared/FixedString.h"
#include "shared/CombatBlackboardMemberBase.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "shared/CombatObjectBase.h"
#include "shared/CombatPtr.h"
#include "shared/CombatBehaviorContextBase.h"
#include "shared/CombatBehaviorStaticBlackboardBase.h"
#include "BSTSingletonImplicit.h"
#include "fields/CombatMovementRequestFollowActor.h"
#include "types/CombatBehaviorTreeNode.h"
#include "types/CombatBehaviorThread.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/CombatObjectSharedSaveLoadManager.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "types/CombatBlackboardFlag.h"
#include "types/CombatBlackboard.h"
#include "types/CombatBehaviorTreeCreateContextNodeBase.h"
#include "types/CombatBehaviorContextFlee.h"
#include "types/CombatDelegateBase.h"
#include "types/AutoSetCurrentCombatBehaviorThread.h"
#include "types/CombatBehaviorAccessors.h"
#include "enums/BSContainer.h"

// @f4 0x140882380  bsmain/BSModelDB.h:365
namespace ns_CombatBehaviorMovementRequest_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* CombatBehaviorMovementRequest_lambda_3763db3e_ctor(PairB220* self, void* _ArHandle, void* _Pres)
{
    self->first = _ArHandle;
    self->second = _Pres;
    return self;
}
}   // namespace ns_CombatBehaviorMovementRequest_lambda_3763db3e_ctor

// @f4 0x1408823a0  bsmain/BSModelDB.h:365
namespace ns_CombatBehaviorMovementRequest_lambda_3763db3e_operator_call {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool CombatBehaviorMovementRequest_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::CombatBehaviorMovementRequest_lambda_3763db3e_operator_call(void **arEntry)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*arEntry == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = arEntry;

    return *this->slot == 0;
}
}   // namespace ns_CombatBehaviorMovementRequest_lambda_3763db3e_operator_call

// @f4 0x1408823e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorMovementRequest_lambda_3917b636_ctor {
// src: reasoned name. A 32-bit handle or value wrapper.
struct Handle32 {
    Handle32& CombatBehaviorMovementRequest_lambda_3917b636_ctor(const Handle32& other);

    uint32_t value;  // 00
};

// Copies the other's value (one instance of the wrapper's assignment).
Handle32& Handle32::CombatBehaviorMovementRequest_lambda_3917b636_ctor(const Handle32& _AeNewPriority)
{
    value = _AeNewPriority.value;
    return *this;
}
}   // namespace ns_CombatBehaviorMovementRequest_lambda_3917b636_ctor

// @f4 0x1408823f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorMovementRequest_lambda_3917b636_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool CombatBehaviorMovementRequest_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CombatBehaviorMovementRequest_lambda_3917b636_operator_call

// @f4 0x140882440  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorMovementRequest_lambda_4b841932_operator_call {
// A reference-counted engine object: the heap block, the count and the state
// bits packed above them.  src: reasoned name
struct RefObject {
    void* data;               // 0x00
    int32_t count;            // 0x08
    volatile uint32_t flags;  // 0x0c
};

extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
extern "C" void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* manager, RefObject* object);

// Returns the object to the manager when its state is ready.
// src: reasoned name (state transition and manager hand-off)
bool CombatObject_ReturnToManager(void* unused, RefObject** aHandle)
{
    RefObject* object = *aHandle;
    unsigned char* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t state = object->flags & 0x70000000;
    if ((state + 0xf0000000) & 0xefffffff)
        return true;
    BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, object);
    (void)object->flags;
    return true;
}
}   // namespace ns_CombatBehaviorMovementRequest_lambda_4b841932_operator_call

// @f4 0x1408824a0  game/ai/combat/CombatBehaviorMovementRequest.cpp:66
namespace ns_CombatBehaviorContextMovementRequest_SetRequest {
// CombatBehaviorContextMovementRequest::SetRequest: a new request of no higher priority than an active one is
// marked as superseded; otherwise the current request is finished and replaced.
// src: symbol map (?SetRequest@CombatBehaviorContextMovementRequest@@QEAAXPEAVCombatMovementRequest@@@Z)

class CombatMovementRequest
{
public:
    virtual void v00();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Start();
    virtual void Update();
    virtual void Finish();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }

    // The state lives in the top three bits of the flags, the priority in the two below.
    int32_t GetState() const { return (flags >> 29) & 7; }
    void SetState(int32_t state)
    {
        flags &= 0x1fffffff;
        flags |= state << 29;
    }
    int32_t GetPriority() const { return flags & 0x18000000; }
    bool IsDone() const { return GetState() == 2 || GetState() == 3; }

    long refCount;
    uint32_t unk0c;
    int32_t flags;
};

class CombatBehaviorContextMovementRequest
{
public:
    void SetRequest(CombatMovementRequest* apRequest);

    CombatMovementRequest* spRequest;
};

void CombatBehaviorContextMovementRequest::SetRequest(CombatMovementRequest* apRequest)
{
    if (apRequest && spRequest && spRequest->GetState() == 1 && spRequest->GetPriority() >= apRequest->GetPriority())
    {
        apRequest->SetState(3);
        return;
    }
    if (spRequest)
    {
        spRequest->SetState(spRequest->IsDone() ? spRequest->GetState() : 3);
        spRequest->Finish();
    }
    CombatMovementRequest* old = spRequest;
    if (old != apRequest)
    {
        if (apRequest)
            apRequest->IncRefCount();
        spRequest = apRequest;
        if (old)
            old->DecRefCount();
    }
}
}   // namespace ns_CombatBehaviorContextMovementRequest_SetRequest

// @f4 0x140882570  game/ai/combat/CombatBehaviorMovementRequest.cpp:85
namespace ns_CombatBehaviorContextMovementRequest_SaveGame {
struct SaveBuffer;
struct CombatState
{
    Actor* owner;

    void CombatBehaviorContextMovementRequest_SaveGame(SaveBuffer* buffer);
};

void CombatStaticBlackboard_SaveGame_CombatBehaviorContextMovementRequest(CombatState* state, SaveBuffer* buffer);
void CombatObjectT_Save_CombatSharedObject(SaveBuffer* buffer, Actor* actor);

void CombatState::CombatBehaviorContextMovementRequest_SaveGame(SaveBuffer* apSaveGameBuffer)
{
    CombatStaticBlackboard_SaveGame_CombatBehaviorContextMovementRequest(this, apSaveGameBuffer);
    return CombatObjectT_Save_CombatSharedObject(apSaveGameBuffer, owner);
}
}   // namespace ns_CombatBehaviorContextMovementRequest_SaveGame

// @f4 0x1408825a0  game/ai/combat/CombatBehaviorMovementRequest.cpp:94
namespace ns_CombatBehaviorContextMovementRequest_LoadGame {
class BGSLoadFormBuffer;
// A reference-counted object whose second virtual slot releases it.  src: reasoned name
struct CombatMovementRequest {
    virtual void slot0();
    virtual void Release();   // +0x08
    int32_t m_uiRefCount;         // +0x08
};

// The owner holding one reference-counted slot.  src: reasoned name
struct CombatBehaviorContextMovementRequest {
    CombatMovementRequest* spRequest;       // +0x00
    void LoadGame(BGSLoadFormBuffer* arg);
};

extern "C" void CombatStaticBlackboard_LoadGame_CombatBehaviorContextMovementRequest(CombatBehaviorContextMovementRequest* self);
extern "C" void* CombatObjectT_Load_CombatSharedObject_CombatObjectSharedSaveLoadManager(void* arg);

// Rebinds the owner's reference-counted object.  src: reasoned name
void CombatBehaviorContextMovementRequest::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    CombatStaticBlackboard_LoadGame_CombatBehaviorContextMovementRequest(this);

    CombatMovementRequest* object = (CombatMovementRequest*)CombatObjectT_Load_CombatSharedObject_CombatObjectSharedSaveLoadManager(apLoadGameBuffer);
    CombatMovementRequest* previous = spRequest;
    if (previous != object) {
        if (object != NULL)
            _InterlockedIncrement((long*)&object->m_uiRefCount);

        spRequest = object;

        if (previous != NULL) {
            long count = _InterlockedDecrement((long*)&previous->m_uiRefCount);
            if (count == 0)
                previous->Release();
        }
    }
}
}   // namespace ns_CombatBehaviorContextMovementRequest_LoadGame

// @f4 0x140882600  game/ai/combat/CombatBehaviorMovementRequest.cpp:103
namespace ns_CombatBehaviorWaitForMovementRequest_ProcessEvent {


// A BSTTuple<const CombatBehaviorTreeNode*, unsigned int>: a node and the stack position of its object.
// src: PC_PDB_2019 BSTTuple
struct Unknown_FrameTuple {
    const CombatBehaviorTreeNode* first;
    uint32_t second;
};

// A BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>.  src: PC_PDB_2019 BSTSmallArray
class Unknown_FrameArray {
public:
    Unknown_FrameTuple* Data() { return (allocator.capacityAndFlag & 0x80000000) ? local : heap; }

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        Unknown_FrameTuple* heap;
        Unknown_FrameTuple local[16];
    };
    BSTArrayBase base;
};

// A thread running a combat behavior tree.  src: PC_PDB_2019 CombatBehaviorThread
class CombatBehaviorThread {
public:
    // The thread and stack frame of a behavior object.  src: PC_PDB_2019 CombatBehaviorThread::ObjectPtr
    class ObjectPtr {
    public:
        template <class T>
        T* Get() const
        {
            return reinterpret_cast<T*>(pThread->Stack.pBuffer + pThread->StackFrameArray.Data()[uiStackIndex].second);
        }

        CombatBehaviorThread* pThread;
        uint32_t uiStackIndex;
    };

    void Resume();  // src: PC_PDB_2019 0x1410c7de0

    ObjectPtr GetContextPtr() const { return ContextPtr; }

    CombatBehaviorStack Stack;
    Unknown_FrameArray StackFrameArray;
    uint32_t uiStackPosition;
    ObjectPtr ContextPtr;
};

// The behavior thread of the current OS thread.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// Combat behavior flags.  src: PC_PDB_2019 (CombatFlagsT<int>)
struct Unknown_Flags {
    bool IsSet(int flag) const { return ((static_cast<uint32_t>(value) >> flag) & 1) != 0; }
    void Clear(int flag) { value &= ~(1 << flag); }

    int value;
};

class CombatMovementRequest;


// Sent when a movement request is made.  src: PC_PDB_2019 (CombatMovementRequestEvent)
class CombatMovementRequestEvent {
public:
    NiPointer<CombatMovementRequest> spRequest;
};

// The behavior context that keeps the current movement request.  src: PC_PDB_2019 (CombatBehaviorContextMovementRequest)
class CombatBehaviorContextMovementRequest {
public:
    void SetRequest(CombatMovementRequest* apRequest);
};

// Waits for a movement request and hands it to the movement request context.
// src: PC_PDB_2019 (CombatBehaviorWaitForMovementRequest)
class CombatBehaviorWaitForMovementRequest {
public:
    void ProcessEvent(const CombatMovementRequestEvent& arEvent);

    uint32_t unk00;
    Unknown_Flags Flags;
};

// If the behavior is waiting, stops waiting and resumes the behavior thread; then hands the request to the context.
// src: PC_PDB_2019 0x140882600
void CombatBehaviorWaitForMovementRequest::ProcessEvent(const CombatMovementRequestEvent& arEvent)
{
    if (Flags.IsSet(2)) {
        Flags.Clear(2);
        CombatBehaviorController_pCurrentThread->Resume();
    }
    CombatBehaviorController_pCurrentThread->GetContextPtr().Get<CombatBehaviorContextMovementRequest>()->SetRequest(arEvent.spRequest);
}
}   // namespace ns_CombatBehaviorWaitForMovementRequest_ProcessEvent

// @f4 0x1408826a0  game/ai/combat/CombatBehaviorMovementRequest.cpp:112
namespace ns_CombatBehaviorMovementRequest_Enter {

// src: PC_PDB_2019 (CombatMovementRequest: a counted object; its status in the top three bits of the flags at 10)
class CombatMovementRequest : public NiRefObject
{
public:
    // src: reasoned names (the request's state)
    enum STATUS
    {
        STATUS_COMPLETE = 2,
        STATUS_FAILED = 3,
        STATUS_STARTED = 4
    };

    virtual void GetObjectType() = 0;
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Start();   // 28  src: reasoned name (starts the request)

    // src: reasoned name (the status bits)
    STATUS GetStatus() const { return static_cast<STATUS>((iFlags >> 29) & 7); }
    // src: reasoned name (the request has finished, either way)
    bool IsFinished() const { return GetStatus() == STATUS_COMPLETE || GetStatus() == STATUS_FAILED; }

    int iFlags;   // 10
};

// One context on the behavior thread's stack: its offset in the stack's buffer at 0x8 (16 bytes).
struct CombatBehaviorStackEntry
{
    void* pBehavior;
    unsigned int uiOffset;
    unsigned int uiPad0C;
};

// The behavior thread's context stack: a buffer, and a small array of entries (local while bit 31 of the size is set).
struct CombatBehaviorStack
{
    char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiPad0C;
    unsigned int uiEntryAllocSize;
    unsigned int uiPad14;
    union
    {
        CombatBehaviorStackEntry* pEntries;
        CombatBehaviorStackEntry kLocalEntries[1];
    };

    template <class T>
    T* GetContext(unsigned int auiIndex) const
    {
        const CombatBehaviorStackEntry* pArray = (uiEntryAllocSize & 0x80000000) ? kLocalEntries : pEntries;
        return reinterpret_cast<T*>(pBuffer + pArray[auiIndex].uiOffset);
    }
};

// src: PC_PDB_2019 (CombatBehaviorThread: the context stack at 0x128, the current index at 0x130)
class CombatBehaviorThread
{
public:
    template <class T>
    T* GetCurrentContext() const { return pStack->GetContext<T>(uiStackIndex); }
    void SetFailed(bool abFailed);
    void Ascend();

    char cThreadData[0x128];
    CombatBehaviorStack* pStack;            // 0x128
    unsigned int uiStackIndex;              // 0x130
};

// src: reasoned name (the combat behavior thread running on this thread)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// src: PC_PDB_2019 (CombatBehaviorMovementRequest)
class CombatBehaviorMovementRequest
{
public:
    void Enter();

    NiPointer<CombatMovementRequest> spRequest;   // 00
};

// src: PC_PDB_2019 0x1408826a0
void CombatBehaviorMovementRequest::Enter()
{
    spRequest = *CombatBehaviorController_pCurrentThread->GetCurrentContext<NiPointer<CombatMovementRequest> >();
    if (spRequest && !spRequest->IsFinished()) {
        if (spRequest->GetStatus() != CombatMovementRequest::STATUS_STARTED)
            spRequest->Start();
    } else {
        const bool bFailed = spRequest && spRequest->GetStatus() == CombatMovementRequest::STATUS_FAILED;
        CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
        pThread->SetFailed(bFailed);
        pThread->Ascend();
    }
}
}   // namespace ns_CombatBehaviorMovementRequest_Enter

// @f4 0x140882790  game/ai/combat/CombatBehaviorMovementRequest.cpp:129
namespace ns_CombatBehaviorMovementRequest_Update {
// src: PC_PDB_2019 0x140882790

class CombatBehaviorThread;
class CombatMovementRequest;

class CombatMovementRequest : public NiRefObject
{
public:
    enum STATE
    {
        STATE_NONE = 0,
        STATE_RUNNING = 1,
        STATE_SUCCEEDED = 2,
        STATE_FAILED = 3,
        STATE_ABORTED = 4
    };

    virtual void GetObjectType() = 0;   // slot 2 (+0x10)
    virtual void SaveGame();            // slot 3 (+0x18)
    virtual void LoadGame();            // slot 4 (+0x20)
    virtual void Start();               // slot 5 (+0x28)
    virtual void Update();              // slot 6 (+0x30)
    virtual void Stop();                // slot 7 (+0x38)

    int32_t iFlags;                     // +0x10: priority in bits 27..28, state in bits 29..31

    int32_t GetState() const { return (iFlags >> 29) & 7; }
    bool IsFinished() const { return static_cast<uint32_t>(GetState() - STATE_SUCCEEDED) <= 1; }
};

struct CombatBehaviorStackEntry882790
{
    void* pNode;                        // +0x00
    uint32_t uiContextOffset;           // +0x08
    uint32_t unk0C;                     // +0x0C
};

struct CombatBehaviorNodeAlloc882790
{
    uint32_t uiCapacity : 31;           // +0x00
    uint32_t bLocal : 1;                // +0x00 (bit 31)
    uint32_t unk04;                     // +0x04
    union                               // +0x08
    {
        CombatBehaviorStackEntry882790 aLocal[16];
        CombatBehaviorStackEntry882790* pHeap;
    };

    CombatBehaviorStackEntry882790* QBuffer()
    {
        if (bLocal)
            return aLocal;
        return pHeap;
    }
};

struct ObjectPtr
{
    CombatBehaviorThread* pThread;      // +0x00
    uint32_t uiIndex;                   // +0x08
};

class CombatBehaviorThread
{
public:
    void* pBuffer;                          // +0x00
    uint32_t uiCapacity;                    // +0x08
    uint32_t uiTop;                         // +0x0C
    CombatBehaviorNodeAlloc882790 nodes;    // +0x10
    uint32_t uiDepth;                       // +0x118
    uint32_t unk11C;                        // +0x11C
    uint32_t uiSavedIndex;                  // +0x120
    uint32_t unk124;                        // +0x124
    ObjectPtr context; // +0x128

    void Ascend();
    void Restart();
    void SetFailed(bool bFailed);
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorContextMovementRequest
{
public:
    CombatMovementRequest* spRequest;   // +0x00
};

template <class T>
class CombatBehaviorContextAction
{
public:
    T* GetContext() const
    {
        ObjectPtr ref = CombatBehaviorController_pCurrentThread->context;
        uint32_t uiOffset = ref.pThread->nodes.QBuffer()[ref.uiIndex].uiContextOffset;
        return reinterpret_cast<T*>(static_cast<char*>(ref.pThread->pBuffer) + uiOffset);
    }
};

class CombatBehaviorMovementRequest : public CombatBehaviorContextAction<CombatBehaviorContextMovementRequest>
{
public:
    CombatMovementRequest* spRequest;   // +0x00
    void Update();
};

// src: PC_PDB_2019 0x140882790
void CombatBehaviorMovementRequest::Update()
{
    if (!spRequest->IsFinished())
        spRequest->Update();

    CombatMovementRequest* pRequest = spRequest;
    if (!pRequest->IsFinished())
        return;

    if (GetContext()->spRequest && GetContext()->spRequest != pRequest)
    {
        CombatBehaviorController_pCurrentThread->Restart();
    }
    else
    {
        CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
        // Q14: reading via spRequest keeps the state reload after the context check
        pThread->SetFailed(spRequest->GetState() == CombatMovementRequest::STATE_FAILED);
        pThread->Ascend();
    }
}
}   // namespace ns_CombatBehaviorMovementRequest_Update

// @f4 0x140882880  game/ai/combat/CombatBehaviorMovementRequest.cpp:147
namespace ns_CombatBehaviorMovementRequest_Exit {
// addr: 0x140882880
// src: reasoned from PC_PDB_2019 0x140882880 (CombatBehaviorMovementRequest::Exit)

class CombatMovementRequest {
public:
    void* pad00[2];
    int iFlags;
};

class LocalCombatBehaviorContextMovementRequest;
class CombatBehaviorMovementRequest;

// CombatBehaviorContextChild<CombatBehaviorContextMovementRequest, CombatBehaviorAction>::GetContext
LocalCombatBehaviorContextMovementRequest* CombatBehaviorContextChild_GetContext_CombatBehaviorContextMovementRequest(const CombatBehaviorMovementRequest* apThis);
// CombatBehaviorContextMovementRequest::ClearRequest
bool CombatBehaviorContextMovementRequest_ClearRequest(LocalCombatBehaviorContextMovementRequest* apThis);

struct CombatBehaviorStackEntry {
    void* pData;
    unsigned int uiOffset;
};

struct CombatBehaviorStack {
    char* pBase;
    void* pad08;
    unsigned int uiFlags;
    unsigned int pad14;
    union {
        CombatBehaviorStackEntry* pEntries;
        CombatBehaviorStackEntry kEntries[1];
    };
    CombatBehaviorStackEntry* GetEntries() { return (uiFlags & 0x80000000) ? kEntries : pEntries; }
};

struct ObjectPtr {
    CombatBehaviorStack* pStack;
    unsigned int uiIndex;
};

struct CombatBehaviorThread {
    char pad000[0x128];
    ObjectPtr kCurrent;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorMovementRequest {
public:
    CombatMovementRequest* spRequest;
    void CombatBehaviorMovementRequest_Exit();
};

void CombatBehaviorMovementRequest::CombatBehaviorMovementRequest_Exit()
{
    CombatMovementRequest* pRequest = spRequest;
    if (pRequest && ((pRequest->iFlags >> 29) & 7) != 1) {
        CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
        ObjectPtr kRef = pThread->kCurrent;
        if (*(CombatMovementRequest**)(kRef.pStack->pBase + kRef.pStack->GetEntries()[kRef.uiIndex].uiOffset) == pRequest) {
            CombatBehaviorContextMovementRequest_ClearRequest(CombatBehaviorContextChild_GetContext_CombatBehaviorContextMovementRequest(this));
        }
    }
}
}   // namespace ns_CombatBehaviorMovementRequest_Exit

// @f4 0x140882930  game/ai/combat/CombatBehaviorMovementRequest.cpp:176
namespace ns_CombatBehaviorMovementRequest_LoadGame {

// The behavior thread of the current OS thread.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;


// src: PC_PDB_2019 (CombatSharedObject)
class CombatSharedObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatMovementRequest)
class CombatMovementRequest : public CombatSharedObject {
};

// src: PC_PDB_2019 (CombatObjectSharedSaveLoadManager)

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// The behavior context action base of a movement request.  src: PC_PDB_2019 (CombatBehaviorContextAction<CombatBehaviorContextMovementRequest>)
class Unknown_ContextAction {
};

// A behavior that keeps a combat movement request.  src: PC_PDB_2019 CombatBehaviorMovementRequest
class CombatBehaviorMovementRequest : public Unknown_ContextAction {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiPointer<CombatMovementRequest> spRequest;
};

// Reads the movement request from a save game; without one the behavior thread stops.  src: PC_PDB_2019 0x140882930
void CombatBehaviorMovementRequest::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    spRequest = static_cast<CombatMovementRequest*>(CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    if (!spRequest) {
        CombatBehaviorController_pCurrentThread->Abort();
    }
}
}   // namespace ns_CombatBehaviorMovementRequest_LoadGame

// @f4 0x1408829a0  game/ai/combat/CombatBehaviorMovementRequest.cpp:190
namespace ns_CombatMovementRequest_SaveGame {
class SharedArgument;
class InnerPart;

// src: reasoned name. An object whose base part and inner part at +0x10 both receive the same argument.
class CombatMovementRequest {
public:
    void CombatObjectT_SaveGame_CombatSharedObject(SharedArgument* argument);  // hands the argument to the base part
    void CombatMovementRequest_SaveGame(SharedArgument* argument);

    char unk00[0x10];
    char inner[1];  // 10
};

void CombatFlagsT_int_SaveGame(void* inner, SharedArgument* argument);  // hands the argument to the inner part

// Gives the argument to the base part, then to the inner part at +0x10.
void CombatMovementRequest::CombatMovementRequest_SaveGame(SharedArgument* apSaveGameBuffer)
{
    CombatObjectT_SaveGame_CombatSharedObject(apSaveGameBuffer);
    CombatFlagsT_int_SaveGame(inner, apSaveGameBuffer);
}
}   // namespace ns_CombatMovementRequest_SaveGame

// @f4 0x1408829e0  game/ai/combat/CombatBehaviorMovementRequest.cpp:199
namespace ns_CombatMovementRequest_LoadGame {
// CombatMovementRequest_LoadGame: hands the argument to the object itself, then to its member at +0x10.
// src: reasoned (name unknown)

struct Arg;

struct Member {
    uint64_t unk00;  // 00

    void CombatFlagsT_int_LoadGame(Arg* a_arg);
};

struct CombatMovementRequest {
    uint64_t         unk00;   // 00
    uint64_t         unk08;   // 08
    Member member;  // 10

    void CombatObjectT_LoadGame_CombatSharedObject(Arg* a_arg);
    void CombatMovementRequest_LoadGame(Arg* a_arg);
};

void CombatMovementRequest::CombatMovementRequest_LoadGame(Arg* apLoadGameBuffer)
{
    CombatObjectT_LoadGame_CombatSharedObject(apLoadGameBuffer);
    member.CombatFlagsT_int_LoadGame(apLoadGameBuffer);
}
}   // namespace ns_CombatMovementRequest_LoadGame

// @f4 0x140882a60  game/ai/combat/CombatBehaviorMovementRequest.cpp:215
namespace ns_CombatMovementRequestFollowActor_ctor_CombatBehaviorMovementRequest {
extern uint8_t NiRefObject_vftable[];
extern uint8_t CombatMovementRequestFollowActor_vftable[];
extern uint32_t NiRefObject_ms_uiObjects;

uint64_t *
CombatMovementRequestFollowActor_ctor_CombatBehaviorMovementRequest(uint64_t *self,uint32_t *ahActor,uint32_t *ahTarget,float afDistance,
             int aePriority)

{
  *self = (uint64_t)NiRefObject_vftable;
  *(uint32_t *)(self + 1) = 0;
  _InterlockedIncrement((long *)(&NiRefObject_ms_uiObjects));
  *(int *)(self + 2) = aePriority << 0x1b;
  *self = (uint64_t)CombatMovementRequestFollowActor_vftable;
  self[3] = 0;
  *(uint32_t *)(self + 4) = *ahActor;
  ((fields::CombatMovementRequestFollowActor *)self)->hTarget_iBits = *ahTarget;
  *(float *)(self + 5) = afDistance;
  return self;
}
}   // namespace ns_CombatMovementRequestFollowActor_ctor_CombatBehaviorMovementRequest

// @f4 0x140882ab0  game/ai/combat/CombatBehaviorMovementRequest.cpp:224
namespace ns_CombatMovementRequestFollowActor_ctor_CombatPath {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

extern unsigned char NiRefObject_vftable[];
extern volatile long NiRefObject_ms_uiObjects;
extern unsigned char CombatMovementRequestFollowActor_vftable[];

uint64_t CombatMovementRequestFollowActor_ctor_CombatPath(uint64_t self, uint64_t ahActor, uint64_t ahTarget, float afDistance, uint64_t apPath, uint64_t aePriority)
{
    *reinterpret_cast<uint32_t*>(self + 0x8) = 0;
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(NiRefObject_vftable);
    _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    *reinterpret_cast<uint32_t*>(self + 0x10) = (static_cast<uint32_t>(aePriority) << 0x1b);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(CombatMovementRequestFollowActor_vftable);
    *reinterpret_cast<uint64_t*>(self + 0x18) = apPath;
    if (apPath == 0) {
        const uint32_t value7 = *reinterpret_cast<const uint32_t*>(ahActor);
        *reinterpret_cast<uint32_t*>(self + 0x20) = value7;
        const uint32_t value9 = *reinterpret_cast<const uint32_t*>(ahTarget);
        *reinterpret_cast<uint32_t*>(self + 0x24) = value9;
        *reinterpret_cast<float*>(self + 0x28) = afDistance;
        return self;
    }
    _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(apPath)->value);
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(ahActor);
    *reinterpret_cast<uint32_t*>(self + 0x20) = value8;
    const uint32_t value10 = *reinterpret_cast<const uint32_t*>(ahTarget);
    *reinterpret_cast<uint32_t*>(self + 0x24) = value10;
    *reinterpret_cast<float*>(self + 0x28) = afDistance;
    return self;
}
}   // namespace ns_CombatMovementRequestFollowActor_ctor_CombatPath

// @f4 0x140882d70  game/ai/combat/CombatBehaviorMovementRequest.cpp:263
namespace ns_CombatMovementRequestFollowActor_Clear {
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class CombatPath {
public:
    virtual ~CombatPath();
    virtual void DeleteThis();

    long m_uiRefCount;  // 08
};

// src: reasoned name. An object holding a counted reference at +0x18.
struct CombatMovementRequestFollowActor {
    char unk00[0x18];
    CombatPath* spPath;  // 18
};

// src: reasoned name (a reset, written out). Forgets the reference at +0x18 and releases it.
void CombatMovementRequestFollowActor_Clear(CombatMovementRequestFollowActor* holder)
{
    CombatPath* held = holder->spPath;
    if (held) {
        holder->spPath = 0;
        if (_InterlockedDecrement(&held->m_uiRefCount) == 0) {
            held->DeleteThis();
        }
    }
}
}   // namespace ns_CombatMovementRequestFollowActor_Clear

// @f4 0x140882da0  game/ai/combat/CombatBehaviorMovementRequest.cpp:282
namespace ns_CombatMovementRequestFollowActor_SaveGame {
class BGSSaveGameBuffer;
class CombatPath;

struct BSPointerHandleBits {
    uint32_t bits;
};

struct NiPointerActor {
    Actor* ptr;
};

struct NiPointerActorWide {
    Actor* ptr;
    uint8_t padding[8];
};

struct NiRefObject {
    virtual void Destroy() = 0;     // vtable slot 0
    virtual void DeleteThis() = 0;  // vtable slot 1
    uint32_t refCount;              // 0x08
};

class BGSSaveGameBuffer {
public:
    void* vftable;             // 0x00
    void* Buffer;              // 0x08
    uint32_t iBufferSize;      // 0x10
    uint32_t iBufferPosition;  // 0x14
};

class CombatMovementRequestFollowActor {
public:
    void* vftable;       // 0x00
    uint8_t padding0[8]; // 0x08
    int Flags;           // 0x10
    uint8_t padding1[4]; // 0x14
    CombatPath* spPath;  // 0x18
    uint32_t hActor;     // 0x20
    uint32_t hTarget;    // 0x24
    float fDistance;     // 0x28

    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;  // src: PC_PDB_2019 0x140882da0
};

void CombatObjectT_SaveGame_CombatSharedObject(void* self, BGSSaveGameBuffer* buffer);
void CombatFlagsT_int_SaveGame(const void* flags, BGSSaveGameBuffer* buffer);
void CombatObjectT_Save_CombatObject(BGSSaveGameBuffer* buffer, void* object);
void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const BSPointerHandleBits* handle, NiPointerActor* out);
void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const BSPointerHandleBits* handle, NiPointerActorWide* out);
void BGSSaveGameBuffer_SaveFormID_TESForm(BGSSaveGameBuffer* buffer, const Actor* form, unsigned int flags);
void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* buffer, unsigned int size);

void CombatMovementRequestFollowActor::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    union {
        Actor* actorPtr;
        uint32_t position;
    } scratch;

    CombatObjectT_SaveGame_CombatSharedObject((void*)this, apSaveGameBuffer);
    CombatFlagsT_int_SaveGame(&Flags, apSaveGameBuffer);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, spPath);

    BSPointerHandleBits handleActor;
    handleActor.bits = hActor;
    NiPointerActor actorOut;
    actorOut.ptr = nullptr;

    uint32_t reserved;
    if (&reserved == nullptr) {
        return;
    }

    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&handleActor, &actorOut);
    scratch.actorPtr = actorOut.ptr;
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, scratch.actorPtr, 0);
    if (scratch.actorPtr) {
        NiRefObject* refObject = (NiRefObject*)((char*)scratch.actorPtr + 0x20);
        if ((_InterlockedDecrement((long*)&refObject->refCount) & 0x3ff) == 0) {
            refObject->DeleteThis();
        }
    }

    BSPointerHandleBits handleTarget;
    handleTarget.bits = hTarget;
    NiPointerActorWide targetOut;
    targetOut.ptr = nullptr;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&handleTarget, &targetOut);
    scratch.actorPtr = targetOut.ptr;
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, scratch.actorPtr, 0);
    if (scratch.actorPtr) {
        NiRefObject* refObject = (NiRefObject*)((char*)scratch.actorPtr + 0x20);
        if ((_InterlockedDecrement((long*)&refObject->refCount) & 0x3ff) == 0) {
            refObject->DeleteThis();
        }
    }

    float distance = fDistance;
    scratch.position = apSaveGameBuffer->iBufferPosition + 4;
    if (scratch.position > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, scratch.position);
    }
    *(float*)((char*)apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition) = distance;
    apSaveGameBuffer->iBufferPosition = scratch.position;
}
}   // namespace ns_CombatMovementRequestFollowActor_SaveGame

// @f4 0x140882ec0  game/ai/combat/CombatBehaviorMovementRequest.cpp:295
namespace ns_CombatMovementRequestFollowActor_LoadGame {
// An untyped handle to a reference.  src: PC_PDB_2019 BSUntypedPointerHandle
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t iHandle;
};


// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
public:
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiEndianSize);

    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& arHandle);
};


// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public NiRefObject {
public:
    virtual void LoadGame(LoadBuffer* apLoadGameBuffer);

    static Object* Load(LoadBuffer* apLoadGameBuffer);

    // CombatObjectT::LoadGame, called directly.  src: PC_PDB_2019 0x14108b4d0
    void CombatObjectT_LoadGame_CombatSharedObject(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)

// src: PC_PDB_2019 (CombatObjectSharedSaveLoadManager)

// src: PC_PDB_2019 (CombatObject)
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath : public CombatObject {
};

// src: PC_PDB_2019 (CombatSharedObject)
class CombatSharedObject : public CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
};

// A set of combat flags.  src: PC_PDB_2019 CombatFlagsT
template <class T>
class CombatFlagsT {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    T Flags;
};

// A request to move in combat.  src: PC_PDB_2019 CombatMovementRequest
class CombatMovementRequest : public CombatSharedObject {
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatObjectT_LoadGame_CombatSharedObject(apLoadGameBuffer);
        Flags.LoadGame(apLoadGameBuffer);
    }

    CombatFlagsT<int> Flags;
};

// A request to follow an actor.  src: PC_PDB_2019 CombatMovementRequestFollowActor
class CombatMovementRequestFollowActor : public CombatMovementRequest {
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    NiPointer<CombatPath> spPath;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
    float fDistance;
};

// Reads the request, its path, the two actors and the distance from a save game.  src: PC_PDB_2019 0x140882ec0
void CombatMovementRequestFollowActor::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    CombatMovementRequest::LoadGame(apLoadGameBuffer);
    spPath = static_cast<CombatPath*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    apLoadGameBuffer->LoadFormID(hActor);
    apLoadGameBuffer->LoadFormID(hTarget);
    apLoadGameBuffer->LoadDataEndian(&fDistance, sizeof(fDistance), sizeof(fDistance));
}
}   // namespace ns_CombatMovementRequestFollowActor_LoadGame

// @f4 0x140882f50  game/ai/combat/CombatBehaviorMovementRequest.cpp:25
namespace ns_CombatMovementRequestFollowActor_GetObjectType {
extern uint32_t CombatMovementRequestFollowActor_GetClassType_local_static_guard;
extern const char str_CombatMovementRequestFollowActor[];
extern uint32_t CombatMovementRequestFollowActor_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatMovementRequestFollowActor_GetObjectType()
{
    if ((CombatMovementRequestFollowActor_GetClassType_local_static_guard & 1) == 0) {
        CombatMovementRequestFollowActor_GetClassType_local_static_guard |= 1;
        CombatMovementRequestFollowActor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatMovementRequestFollowActor);
    }
    return CombatMovementRequestFollowActor_GetClassType_uiclassType;
}
}   // namespace ns_CombatMovementRequestFollowActor_GetObjectType

// @f4 0x140882fd0  game/ai/combat/CombatPathingRequest.h:70
namespace ns_CombatBehaviorMovementRequest_lambda_86ccd29d_operator_call {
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

uint32_t CombatBehaviorMovementRequest_lambda_86ccd29d_operator_call(NodeRef* a_this, Node* arShape)
{
    if ((arShape->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->type][a_this->node->type](arShape, a_this->node) != (bool)(arShape->flags & 1))
    {
        return BSContainer::Continue;
    }
    return BSContainer::Stop;
}
}   // namespace ns_CombatBehaviorMovementRequest_lambda_86ccd29d_operator_call

// @f4 0x140883040  game/ai/combat/CombatPathingRequest.h:71
namespace ns_CombatBehaviorMovementRequest_lambda_e1edc553_operator_call {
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

uint32_t CombatBehaviorMovementRequest_lambda_e1edc553_operator_call(NodeRef* a_this, Node* arShape)
{
    if ((arShape->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->type][a_this->node->type](arShape, a_this->node) != (bool)(arShape->flags & 1))
    {
        return BSContainer::Continue;
    }
    return BSContainer::Stop;
}
}   // namespace ns_CombatBehaviorMovementRequest_lambda_e1edc553_operator_call

// @f4 0x1408830b0  game/ai/combat/CombatPathingRequest.h:72
namespace ns_CombatBehaviorMovementRequest_lambda_845e2f59_operator_call {
// src: reasoned name. A collision pair handler (the dispatch tables hold one per pair of shape types).
typedef void (*CollisionPairHandler)();

extern CollisionPairHandler** CombatMathUtilities_pCheckIntersectionFunctionArray;  // a collision pair dispatch table, indexed by the two shape types

// src: reasoned name. The head of a collision shape: its type index at +2 and flags at +3.
struct CollisionShapeHeader {
    uint16_t unk00;  // 00
    uint8_t type;    // 02
    uint8_t flags;   // 03
};

// src: reasoned name. A query holding the shape tested against.
struct CollisionPairQuery {
    CollisionShapeHeader* other;  // 00
};

// Looks up the pair handler for the two shape types and asks it about the pair.
inline bool Handle(CollisionShapeHeader* shape, CollisionShapeHeader* other)
{
    return reinterpret_cast<bool (*)(CollisionShapeHeader*, CollisionShapeHeader*)>(
        CombatMathUtilities_pCheckIntersectionFunctionArray[shape->type][other->type])(shape, other);
}

// src: reasoned name (one instance of a collision filter template). 1 unless the shape takes part (flag 0x80) and the pair handler disagrees with its expected answer (flag bit 0).
uint32_t CombatBehaviorMovementRequest_lambda_845e2f59_operator_call(CollisionPairQuery* query, CollisionShapeHeader* arShape)
{
    if (arShape->flags & 0x80) {
        if (Handle(arShape, query->other) != (arShape->flags & 1)) {
            return BSContainer::Stop;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatBehaviorMovementRequest_lambda_845e2f59_operator_call

// @f4 0x140883110  game/ai/combat/CombatBehaviorMovementRequest.cpp:38
namespace ns_CombatBehaviorTreeMovementRequest_Initialize {
struct BehaviorTree;
struct TreeNode {
    const void* dispatch;
    FixedString name;
    TreeNode* parent;
    TreeNode** children;
    uint32_t count, capacity;
};
struct TreeBranch : BSTArrayHeapAllocator, BSTArrayBase {
    void Release();
};
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);
void BSTArrayBase_dtor(BSTArrayBase*);
inline void TreeBranch::Release() {
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void* MemoryManager_Allocate(MemoryManager*, size_t, uint32_t, bool);
void CombatBehaviorTreeNode_ctor(TreeNode*);
TreeBranch* CombatBehaviorTree_AddNode(TreeBranch*, const char*, TreeNode*);
TreeBranch* CombatBehaviorTree_TreeBuilder_operator_comma(TreeBranch*, TreeBranch*);
TreeBranch* CombatBehaviorTree_TreeBuilder_operator_index(TreeBranch*, TreeBranch*);
TreeNode* CombatBehaviorTree_TreeBuilder_GetNode(TreeBranch*);
void CombatBehaviorTreeNode_AddChild(TreeNode*, TreeNode*);
void CombatBehaviorTree_CreateTree(BehaviorTree*, TreeNode*);
FixedString* BSFixedString_ctor_char(FixedString*, const char*);
void BSFixedString_operator_assign_2(FixedString*, const FixedString*);
void BSFixedString_dtor(FixedString*);
int FormatTextBuffer(char*, size_t, const char*, ...);

template<class T>
inline T* AllocateNode() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return static_cast<T*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(T), 0, false));
}


extern const char CombatBehaviorTreeNodeObject_CombatBehaviorMovementRequest_vftable;
extern const char CombatBehaviorTreeNodeObject2_vftable_CombatBehaviorAcquireResource;
extern const char CombatBehaviorTreeNodeEvaluateFunction_vftable_CombatBehaviorContextMovementRequest;
extern const char CombatBehaviorTreeConditionalNode_vftable_CombatBlackboard;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorSequence_vftable;
extern const char CombatBehaviorTreeNodeObject_vftable_CombatBehaviorWaitForMovementRequest;
extern const char CombatBehaviorTreeCreateContextNode_vftable_CombatBehaviorContextMovementRequest;
struct MovementContext;
struct Blackboard;
struct Flag;
bool CombatBehaviorContextMovementRequest_ClearRequest(MovementContext*);
bool CombatBlackboard_CheckFlag(const Blackboard*, const Flag*);
extern Flag CombatBlackboardDisableMovementRequestFlag;
extern FixedString CombatMovementResource;
void BSFixedString_ctor_2(FixedString*,const FixedString*);
struct ResourceNode : TreeNode { FixedString resource; unsigned priority; };
struct EvaluateNode : TreeNode { bool (*evaluate)(MovementContext*); };
struct Expression { bool (*test)(const Blackboard*,const Flag*); const Flag* flag; };
struct ConditionNode : TreeNode { Expression predicate; bool inverted; };

void CombatBehaviorTreeMovementRequest_Initialize(BehaviorTree* tree) {
    TreeNode* movement;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_CombatBehaviorMovementRequest_vftable;
        movement=storage;
    } else {
        movement=0;
    }
    ResourceNode* resource;
    if (ResourceNode* storage=AllocateNode<ResourceNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject2_vftable_CombatBehaviorAcquireResource;
        BSFixedString_ctor_2(&storage->resource,&CombatMovementResource);
        storage->priority=5;
        resource=storage;
    } else {
        resource=0;
    }
    EvaluateNode* evaluate;
    if (EvaluateNode* storage=AllocateNode<EvaluateNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeEvaluateFunction_vftable_CombatBehaviorContextMovementRequest;
        storage->evaluate=CombatBehaviorContextMovementRequest_ClearRequest;
        evaluate=storage;
    } else {
        evaluate=0;
    }
    Expression predicate={CombatBlackboard_CheckFlag,&CombatBlackboardDisableMovementRequestFlag};
    ConditionNode* condition;
    if (ConditionNode* storage=AllocateNode<ConditionNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeConditionalNode_vftable_CombatBlackboard;
        storage->predicate=predicate;
        storage->inverted=false;
        condition=storage;
    } else {
        condition=0;
    }

    char label[260];
    FormatTextBuffer(label,sizeof(label),"ConditionalNode - %s","Check Movement Request Disabled");
    FixedString text;
    BSFixedString_operator_assign_2(&condition->name,BSFixedString_ctor_char(&text,label));
    BSFixedString_dtor(&text);
    CombatBehaviorTreeNode_AddChild(condition,evaluate);
    TreeBranch checked;
    CombatBehaviorTree_AddNode(&checked,"Check Movement Request Disabled",evaluate);
    TreeNode* sequence;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_CombatBehaviorSequence_vftable;
        sequence=storage;
    } else {
        sequence=0;
    }
    TreeNode* wait;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_vftable_CombatBehaviorWaitForMovementRequest;
        wait=storage;
    } else {
        wait=0;
    }
    TreeNode* context;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeCreateContextNode_vftable_CombatBehaviorContextMovementRequest;
        context=storage;
    } else {
        context=0;
    }

    TreeBranch movementBranch,resourceBranch,sequenceBranch,waitBranch,contextBranch;
    TreeBranch* children=CombatBehaviorTree_AddNode(&movementBranch,"Movement Request",movement);
    children=CombatBehaviorTree_TreeBuilder_operator_index(CombatBehaviorTree_AddNode(&resourceBranch,"Acquire Movement Resource",resource),children);
    children=CombatBehaviorTree_TreeBuilder_operator_comma(&checked,children);
    children=CombatBehaviorTree_TreeBuilder_operator_index(CombatBehaviorTree_AddNode(&sequenceBranch,"Acquire Movement Resource Sequence",sequence),children);
    children=CombatBehaviorTree_TreeBuilder_operator_index(CombatBehaviorTree_AddNode(&waitBranch,"Wait For Movement Request",wait),children);
    children=CombatBehaviorTree_TreeBuilder_operator_index(CombatBehaviorTree_AddNode(&contextBranch,"Movement Request Context",context),children);
    CombatBehaviorTree_CreateTree(tree,CombatBehaviorTree_TreeBuilder_GetNode(children));
    contextBranch.Release();
    waitBranch.Release();
    sequenceBranch.Release();
    checked.Release();
    resourceBranch.Release();
    movementBranch.Release();
}
}   // namespace ns_CombatBehaviorTreeMovementRequest_Initialize

// @f4 0x140883600  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorMovementRequest_lambda_c8cafc33_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool CombatBehaviorMovementRequest_lambda_c8cafc33_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CombatBehaviorMovementRequest_lambda_c8cafc33_operator_call

// @f4 0x140883680  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorMovementRequest_lambda_b173648e_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool CombatBehaviorMovementRequest_lambda_b173648e_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CombatBehaviorMovementRequest_lambda_b173648e_operator_call

// @f4 0x140883710  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorMovementRequest_lambda_78739313_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool CombatBehaviorMovementRequest_lambda_78739313_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatBehaviorMovementRequest_lambda_78739313_operator_call

// @f4 0x140883730  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorMovementRequest_lambda_78739313_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool CombatBehaviorMovementRequest_lambda_78739313_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatBehaviorMovementRequest_lambda_78739313_helper_func_cdecl

// @f4 0x140883780  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorMovementRequest_lambda_435c43ed_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool CombatBehaviorMovementRequest_lambda_435c43ed_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_CombatBehaviorMovementRequest_lambda_435c43ed_operator_call

// @f4 0x1408837d0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorMovementRequest_lambda_435c43ed_helper_func_cdecl(ManagedObject* const& object)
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

// @f4 0x140883870  game/ai/combat/CombatBehaviorExpression.h:63
namespace ns_CombatBehaviorExpression_operator_cast_bool_bool_CombatBlackboard {
struct CallbackContext;
struct Callback
{
    void (*invoke)(CallbackContext* context, void* payload);
    void* payload;
};

CallbackContext* CombatBehaviorController_GetCurrentCombatBlackboard();

void CombatBehaviorExpression_operator_cast_bool_bool_CombatBlackboard(const Callback* callback)
{
    CallbackContext* context = CombatBehaviorController_GetCurrentCombatBlackboard();
    return callback->invoke(context, callback->payload);
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_bool_bool_CombatBlackboard

// @f4 0x1408838e0  game/ai/combat/CombatBehaviorExpression.h:157
namespace ns_CombatBehaviorMemberFunc1_operator_cast_bool_bool_CombatBlackboard {
struct Callback {
    void* (*fn)(void*, void*);
    void* arg;
    void* CombatBehaviorMemberFunc1_operator_cast_bool_bool_CombatBlackboard();
};

void* CombatBehaviorController_GetCurrentCombatBlackboard();

void* Callback::CombatBehaviorMemberFunc1_operator_cast_bool_bool_CombatBlackboard()
{
    void* r = CombatBehaviorController_GetCurrentCombatBlackboard();
    return fn(r, arg);
}
}   // namespace ns_CombatBehaviorMemberFunc1_operator_cast_bool_bool_CombatBlackboard

// @f4 0x140883a00  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorAcquireResource {
// class key unknown (no RTTI)
class CombatBehaviorAcquireResource {
public:
    // CombatBehaviorAcquireResource::CombatBehaviorAcquireResource  // src: modding community (Buffout 4 PDB)
    CombatBehaviorAcquireResource* CombatBehaviorAcquireResource_ctor_CombatBehaviorResource();

    uint8_t data[0x18];  // src: reasoned (the size the code reserves)
};

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object sits on the stack.  src: reasoned
    struct Handle {
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);

    template <class T>
    Handle Allocate();

    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// Pushes a new T (its size rounded up to 4 bytes) and returns where it is.  src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::Handle CombatBehaviorStack::Allocate<CombatBehaviorAcquireResource>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorAcquireResource) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    Handle handle;
    handle.stack = this;
    handle.offset = size;
    size = newSize;
    CombatBehaviorAcquireResource* object = reinterpret_cast<CombatBehaviorAcquireResource*>(buffer + handle.offset);
    if (object) {
        object->CombatBehaviorAcquireResource_ctor_CombatBehaviorResource();
    }
    return handle;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorAcquireResource

// @f4 0x140883a50  game/ai/combat/CombatBehaviorStack.inl:99
// Appends a 0x18-byte record to the byte buffer: makes room (CombatBehaviorStack_CheckBuffer), returns a reference (buffer, offset) to
// the new record and constructs it in place from `source` and `value` (CombatBehaviorAcquireResource_ctor_BSFixedString with a trailing 0, skipped for
// a null address like a placement new). Real names unknown.

struct Source;

struct Record
{
    void CombatBehaviorAcquireResource_ctor_BSFixedString(Source* source, uint32_t value, uint32_t flags);   // constructor

    char data[0x18];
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

RecordRef ByteBuffer::Append(Source* source, const uint32_t& value)
{
    uint32_t newSize = size + sizeof(Record);
    CombatBehaviorStack_CheckBuffer(newSize);
    RecordRef ref;
    ref.buffer = this;
    ref.offset = size;
    size = newSize;
    Record* record = (Record*)(data + ref.offset);
    if (record)
        record->CombatBehaviorAcquireResource_ctor_BSFixedString(source, value, 0);
    return ref;
}

// @f4 0x140883ad0  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorContextMovementRequest {
// Stand-in for the descriptor returned by the element-info query.
struct ItemInfo {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t itemSize;
};

// Stand-in for the growable container stored at the first argument.
struct Container {
    void* data;
    uint32_t unk08;
    uint32_t count;
};

struct RangeOut {
    Container* container;
    uint32_t start;
};

ItemInfo* BSTSingletonImplicit_QInstance_CombatBehaviorContextMovementRequest(Container* container);
void CombatBehaviorStack_CheckBuffer(Container* container, uint32_t size);
void CombatStaticBlackboard_ctor_CombatBehaviorContextMovementRequest(void* block);

RangeOut* CombatBehaviorStack_Allocate_CombatBehaviorContextMovementRequest(Container* container, RangeOut* out) {
    ItemInfo* info = BSTSingletonImplicit_QInstance_CombatBehaviorContextMovementRequest(container);
    uint32_t size = (info->itemSize + 3) & ~3u;
    size = (size + 8) & ~3u;
    size += container->count;

    CombatBehaviorStack_CheckBuffer(container, size);

    uint32_t start = container->count;
    container->count = size;

    out->container = container;
    out->start = start;

    void* oldBlock = (char*)container->data + start;
    if (oldBlock) {
        CombatStaticBlackboard_ctor_CombatBehaviorContextMovementRequest(oldBlock);
        *(void**)oldBlock = 0;
    }
    return out;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorContextMovementRequest

// @f4 0x140883b40  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorMovementRequest {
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
    Iter CombatBehaviorStack_Allocate_CombatBehaviorMovementRequest();
};

// src: reasoned name (reserve 8 bytes, append element, return iterator)
Iter CombatBehaviorStack::CombatBehaviorStack_Allocate_CombatBehaviorMovementRequest() {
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
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorMovementRequest

// @f4 0x140883b90  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorWaitForMovementRequest {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorEventSink_ctor_CombatBehaviorWaitForMovementRequest(void* ptr);

struct Cls {
    void* data;
    uint32_t unk08;
    uint32_t offset;
};

struct Out {
    Cls* owner;
    uint32_t offset;
};

extern "C" Out* CombatBehaviorStack_Allocate_CombatBehaviorWaitForMovementRequest(Cls* self, Out* out)
{
    uint32_t newOffset = self->offset + 8;
    CombatBehaviorStack_CheckBuffer(self, newOffset);
    uint32_t oldOffset = self->offset;
    self->offset = newOffset;
    out->owner = self;
    out->offset = oldOffset;
    uint8_t* p = static_cast<uint8_t*>(self->data) + oldOffset;
    if (p != nullptr) {
        CombatBehaviorEventSink_ctor_CombatBehaviorWaitForMovementRequest(p + 1);
        *reinterpret_cast<uint32_t*>(p + 4) = 3;
    }
    return out;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorWaitForMovementRequest

// @f4 0x140883bf0  game/ai/combat/CombatBehaviorTree.inl:178
namespace ns_CombatBehaviorTree_CreateConditionalNode_CombatBlackboard {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// Stand-in for CombatBehaviorTreeCreateContextNodeBase (src: RTTI); its default constructor is CombatBehaviorTreeNode_ctor.
class CombatBehaviorTreeNode
{
public:
    CombatBehaviorTreeNode() throw();
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* memory);

    char pad08[0x28 - 0x8];
};


template <class Context, class Function, class Argument>
class CombatBehaviorMemberFunc1
{
public:
    Function function;
    Argument argument;
};

template <class Expression>
class CombatBehaviorTreeConditionalNode : public CombatBehaviorTreeNode
{
public:
    CombatBehaviorTreeConditionalNode(const Expression& expression, bool negate) throw() : expression(expression), negate(negate) {}
    virtual ~CombatBehaviorTreeConditionalNode();

    Expression expression;   // 0x28
    bool negate;             // 0x38
};

typedef CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatBlackboard, bool (CombatBlackboard::*)(const CombatBlackboardFlag*) const, CombatBlackboardFlag*> > FlagExpression;

// Allocates a conditional node for the flag expression.
CombatBehaviorTreeNode* CombatBehaviorTree_CreateConditionalNode_CombatBlackboard(const FlagExpression* arCondition, bool abFail)
{
    return new CombatBehaviorTreeConditionalNode<FlagExpression>(*arCondition, abFail);
}
}   // namespace ns_CombatBehaviorTree_CreateConditionalNode_CombatBlackboard

// @f4 0x140883c90  game/ai/combat/CombatBehaviorTree.inl:186
namespace ns_CombatBehaviorTree_CreateContext_CombatBehaviorContextMovementRequest {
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
class CombatBehaviorContextMovementRequest;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMovementRequest>::Create();
}   // namespace ns_CombatBehaviorTree_CreateContext_CombatBehaviorContextMovementRequest

// @f4 0x140883d20  game/ai/combat/CombatBehaviorTree.inl:119
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorAcquireResource_BSFixedString_CombatBehaviorResource {
extern uint8_t CombatBehaviorTreeNodeObject2_vftable_CombatBehaviorAcquireResource[];
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void CombatBehaviorTreeNode_ctor(uint64_t);
uint64_t MemoryManager_Allocate(uint64_t, uint32_t, uint64_t, uint64_t);
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void BSFixedString_ctor_2(uint64_t, uint64_t);

uint64_t * CombatBehaviorTree_CreateObject_CombatBehaviorMovementRequest(uint64_t arData1,uint32_t *arData2)
{
  uint64_t *value1;

  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)((uint64_t)&MemoryManager_Instance_uiinitFence));
  }
  value1 = (uint64_t *)MemoryManager_Allocate((uint64_t)(MemoryManager_Instance_cbuffer), (uint32_t)(0x38), (uint64_t)(0), (uint64_t)(0));
  if (value1 != (uint64_t *)0x0) {
    CombatBehaviorTreeNode_ctor((uint64_t)(value1));
    *value1 = (uint64_t)CombatBehaviorTreeNodeObject2_vftable_CombatBehaviorAcquireResource;
    BSFixedString_ctor_2((uint64_t)(value1 + 5), (uint64_t)(arData1));
    *(uint32_t *)(value1 + 6) = *arData2;
    return value1;
  }
  return (uint64_t *)0x0;
}
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorAcquireResource_BSFixedString_CombatBehaviorResource

// @f4 0x140883dc0  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorMovementRequest {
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

class CombatBehaviorMovementRequest;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorMovementRequest>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorMovementRequest

// @f4 0x140883e30  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorWaitForMovementRequest {
struct MemoryManager;
class CombatBehaviorWaitForMovementRequest;
class CombatBehaviorTreeNode;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNode* node) throw();

class __declspec(novtable) CombatBehaviorTreeNode
{
public:
    CombatBehaviorTreeNode() throw() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode() {}

private:
    const char* name;
    CombatBehaviorTreeNode* child;
    CombatBehaviorTreeNode* sibling;
    uint32_t state;
};

template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNode
{
public:
    CombatBehaviorTreeNodeObject() throw() {}
    virtual ~CombatBehaviorTreeNodeObject() {}
};

CombatBehaviorTreeNode* CombatBehaviorTree_CreateObject_CombatBehaviorWaitForMovementRequest()
{
    typedef CombatBehaviorTreeNodeObject<CombatBehaviorWaitForMovementRequest> WaitNode;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(WaitNode), 0, false);
    return memory ? new (memory) WaitNode : 0;
}
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorWaitForMovementRequest

// @f4 0x140883ea0  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorAcquireResource {
// src: reasoned name. A 0x18-byte element of a byte stack; 0x1410c6370 destroys one.
struct StackElement {
    char bytes[0x18];

    void CombatBehaviorAcquireResource_dtor();
};

// src: reasoned name. A byte stack: the block at +0 and the used size in bytes at +0xc.
struct CombatBehaviorStack {
    char* pBuffer;     // 00
    uint32_t uiBufferSize;  // 08
    uint32_t uiSize;   // 0c
    void Deallocate();
};

// src: reasoned name (one instance of a stack pop template). Destroys the top 0x18-byte element and pops it.
void CombatBehaviorStack::Deallocate()
{
    reinterpret_cast<StackElement*>(pBuffer + (uiSize - 0x18))->CombatBehaviorAcquireResource_dtor();
    uiSize -= 0x18;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorAcquireResource

// @f4 0x140883ed0  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorContextMovementRequest {
// Global block allocator returned by the shared accessor.
struct BlockAllocator {
    uint32_t unknown0;
    uint32_t unknown4;
    uint32_t unknown8;
    uint32_t unknownC;
    uint32_t unknown10;
    uint32_t unknown14;
    uint32_t overhead;   // +0x18
};

BlockAllocator* BSTSingletonImplicit_QInstance_CombatBehaviorContextMovementRequest();
void CombatBehaviorContextMovementRequest_dtor(void* block);

// A bump allocator working downwards through its buffer.  src: reasoned name
struct BlockPool {
    char* base;            // +0x0
    uint32_t unknown8;     // +0x8
    uint32_t remaining;    // +0xc

    void Release();
};

void BlockPool::Release()
{
    uint32_t size = ((BSTSingletonImplicit_QInstance_CombatBehaviorContextMovementRequest()->overhead + 3) & ~3u) + 8;
    CombatBehaviorContextMovementRequest_dtor(base + (remaining - size));
    remaining -= (size + 3) & ~3u;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorContextMovementRequest

// @f4 0x140883f10  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorMovementRequest {
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;  // 08
};

// src: reasoned name. A byte stack of fixed-size entries: the block and the byte offset past the top entry.
struct CombatBehaviorStack {
    char* pBuffer;      // 00
    uint32_t uiBufferSize;  // 08
    uint32_t uiSize;    // 0C  byte offset past the top entry
    void Deallocate();
};

// src: reasoned name. A stack entry whose first field holds a reference to an object; destroying it releases that
// reference.
struct ObjectStackEntry {
    ~ObjectStackEntry()
    {
        NiRefObject* held = object;
        if (held && _InterlockedDecrement(&held->m_uiRefCount) == 0) {
            held->DeleteThis();
        }
    }

    NiRefObject* object;  // 00
};

// src: reasoned name (one instance of a template). Destroys the top 0x8-byte entry, which releases the object it
// holds, then pops it.
void CombatBehaviorStack::Deallocate()
{
    reinterpret_cast<ObjectStackEntry*>(pBuffer + (uiSize - 0x8))->~ObjectStackEntry();
    uiSize -= 0x8;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorMovementRequest

// @f4 0x140883f40  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorWaitForMovementRequest {
// src: reasoned name. A byte stack of fixed-size entries: the block and the byte offset past the top entry.
struct CombatBehaviorStack {
    char* pBuffer;      // 00
    uint32_t uiBufferSize;  // 08
    uint32_t uiSize;    // 0C  byte offset past the top entry
    void Deallocate();
};

void CombatBehaviorWaitForMovementRequest_scalar_deleting_dtor(void* entry, uint32_t unk);  // destroys one 0x8-byte entry

// src: reasoned name (one instance of a template). Destroys the top 0x8-byte entry and pops it.
void CombatBehaviorStack::Deallocate()
{
    CombatBehaviorWaitForMovementRequest_scalar_deleting_dtor(pBuffer + (uiSize - 0x8), 0);
    uiSize -= 0x8;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorWaitForMovementRequest

// @f4 0x140883f70  game/ai/combat/CombatBehaviorTree.inl:160
namespace ns_CombatBehaviorTree_EvaluateFunction_CombatBehaviorContextMovementRequest {
struct Node {
    void* vtable;
    uint8_t field_08[0x20];
    uint64_t field_28;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char CombatBehaviorTreeNodeEvaluateFunction_vftable_CombatBehaviorContextMovementRequest;

extern void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool flag);
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void CombatBehaviorTreeNode_ctor(Node* node);

// Allocates and constructs a node holding a copy of the source value.
Node* CombatBehaviorTree_EvaluateFunction_CombatBehaviorContextMovementRequest(uint64_t* arFunction)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Node* node = static_cast<Node*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x30, 0, false));
    if (node != 0) {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &CombatBehaviorTreeNodeEvaluateFunction_vftable_CombatBehaviorContextMovementRequest;
        node->field_28 = *arFunction;
        return node;
    }
    return 0;
}
}   // namespace ns_CombatBehaviorTree_EvaluateFunction_CombatBehaviorContextMovementRequest

// @f4 0x140883ff0  bscore/bstarrayalg.h:197
namespace ns_Find_CombatStaticBlackboardMemberBase {
class CombatStaticBlackboardMemberBase : public CombatBlackboardMemberBase {};

template<class T, class Predicate, class Allocator, class Value>
unsigned Find(const BSTArray<T, Allocator>&, const Value&, unsigned, Predicate&);

typedef bool MemberPredicate(const CombatBlackboardMemberBase*, const BSFixedString&);

template<>
// src: PC_PDB_2019 0x140883ff0
unsigned Find<const CombatStaticBlackboardMemberBase*, MemberPredicate, BSTArrayHeapAllocator, BSFixedString>(
    const BSTArray<const CombatStaticBlackboardMemberBase*, BSTArrayHeapAllocator>& arArray, const BSFixedString& arValue,
    unsigned aiStartIndex, MemberPredicate& arFunctor)
{
    unsigned found = ~0u;
    unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        const CombatStaticBlackboardMemberBase* const* entries = static_cast<const CombatStaticBlackboardMemberBase* const*>(arArray.data);
        if (arFunctor(entries[i], arValue))
            found = i;
    }
    return found;
}
}   // namespace ns_Find_CombatStaticBlackboardMemberBase

// @f4 0x1408841a0  game/ai/combat/CombatBehaviorStack.h:97
namespace ns_CombatBehaviorStack_GetObjectSize_CombatBehaviorContextMovementRequest {
class SizedSource;

// src: reasoned name. A description whose 32-bit size is at +0x18.
struct SizedInfo {
    char unk00[0x18];
    uint32_t size;  // 18
};

SizedInfo* BSTSingletonImplicit_QInstance_CombatBehaviorContextMovementRequest(SizedSource* source);  // the description of the source

// src: reasoned name. Returns the source's size rounded up to a multiple of 4, plus an 8-byte header.
uint32_t CombatBehaviorStack_GetObjectSize_CombatBehaviorContextMovementRequest(SizedSource* source)
{
    return ((BSTSingletonImplicit_QInstance_CombatBehaviorContextMovementRequest(source)->size + 3) & ~3u) + 8;
}
}   // namespace ns_CombatBehaviorStack_GetObjectSize_CombatBehaviorContextMovementRequest

// @f4 0x1408841c0  game/ai/combat/CombatBehaviorStack.h:50
namespace ns_CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextMovementRequest {
struct UnkStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct* BSTSingletonImplicit_QInstance_CombatBehaviorContextMovementRequest();

extern "C" uint32_t CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextMovementRequest()
{
    UnkStruct* ptr = BSTSingletonImplicit_QInstance_CombatBehaviorContextMovementRequest();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 8;
    return val;
}
}   // namespace ns_CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextMovementRequest

// @f4 0x140884220  game/ai/combat/CombatObject.h:47
namespace ns_CombatObjectT_Load_CombatMovementRequest {
CountedRefObject* CombatObjectT_Load_CombatSharedObject_CombatObjectSharedSaveLoadManager(void* owner);  // the owner's object

// src: reasoned name (one instance of a getter-into-NiPointer template). Stores the owner's object into the
// counted reference, taking a reference to it and dropping the old one.
void CombatObjectT_Load_CombatMovementRequest(void* apLoadGameBuffer, CountedRefHolder* arspCombatObject)
{
    CountedRefObject* object = CombatObjectT_Load_CombatSharedObject_CombatObjectSharedSaveLoadManager(apLoadGameBuffer);
    CountedRefObject* old = arspCombatObject->object;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        arspCombatObject->object = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}
}   // namespace ns_CombatObjectT_Load_CombatMovementRequest

// @f4 0x140884280  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatMovementRequestFollowActor_ctor {
struct CombatFactoryRegistration
{
    const void* vtable;
};
struct FactoryEntry
{
    uint32_t key;
    CombatFactoryRegistration* creator;
    FactoryEntry* next;
};

struct FactoryTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    const FactoryEntry* chainEnd;
    FactoryEntry inlineEntries[512];
    FactoryEntry* entries;
};

struct FactoryManager
{
    const void* vtable;
    FactoryTable table;
};

struct FactoryKeyPolicy {};

extern const char AutoRegisterFactory_vftable_CombatMovementRequestFollowActor;
extern const char AutoRegisterCombatObject_CombatMovementRequestFollowActor_vftable;
extern uint32_t CombatMovementRequestFollowActor_GetClassType_uiclassType;
extern uint32_t CombatMovementRequestFollowActor_GetClassType_local_static_guard;

uint32_t CombatObjectBase_GenerateClassType(const char* name);
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryTable* table, FactoryEntry* entries, uint32_t hash,
                   const uint32_t* key, CombatFactoryRegistration* const* creator, const FactoryKeyPolicy* policy);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryTable* table);

__forceinline void RegisterCreator(CombatFactoryRegistration* registration, const uint32_t& key,
                            CombatFactoryRegistration* registrationCreator)
{
    uint32_t keyEntry = key;
    uint32_t hash;
    CombatFactoryRegistration* creator = registrationCreator;
    registration->vtable = &AutoRegisterFactory_vftable_CombatMovementRequestFollowActor;
    FactoryTable* table = &BSTSingletonImplicit_QInstance_CombatObjectBase()->table;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    const uint32_t creatorHash = hash;
    FactoryKeyPolicy policy;
    if (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(table, table->entries, creatorHash, &keyEntry, &creator, &policy))
    {
        do
        {
            BSTScatterTableBase_Rehash_CombatObjectBase_512(table);
        } while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(table, table->entries, creatorHash, &keyEntry, &creator, &policy));
    }
}

CombatFactoryRegistration* AutoRegisterCombatObject_CombatMovementRequestFollowActor_ctor(CombatFactoryRegistration* registration)
{
    uint32_t key;
    if (!(CombatMovementRequestFollowActor_GetClassType_local_static_guard & 1))
    {
        CombatMovementRequestFollowActor_GetClassType_local_static_guard |= 1;
        key = CombatObjectBase_GenerateClassType("CombatMovementRequestFollowActor");
        CombatMovementRequestFollowActor_GetClassType_uiclassType = key;
    }
    else
    {
        key = CombatMovementRequestFollowActor_GetClassType_uiclassType;
    }

    RegisterCreator(registration, key, registration);
    registration->vtable = &AutoRegisterCombatObject_CombatMovementRequestFollowActor_vftable;
    return registration;
}
}   // namespace ns_AutoRegisterCombatObject_CombatMovementRequestFollowActor_ctor

// @f4 0x140884370  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatMovementRequestFollowActor {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMovementRequestFollowActor;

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
class AutoRegisterFactory<BSTDerivedCreator<CombatMovementRequestFollowActor, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatMovementRequestFollowActor, CombatObjectBase > {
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
class AutoRegisterCreator<CombatMovementRequestFollowActor, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatMovementRequestFollowActor, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatMovementRequestFollowActor, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatMovementRequestFollowActor, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatMovementRequestFollowActor

// @f4 0x1408843c0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatMovementRequestFollowActor {
// Registers the CombatMovementRequestFollowActor creator with the combat
// object factory on construction.  src: RTTI (AutoRegisterFactory vftable)

extern "C" char AutoRegisterFactory_vftable_CombatMovementRequestFollowActor[];

extern "C" void* BSTSingletonImplicit_QInstance_CombatObjectBase(void* self);
extern "C" void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* manager, void* key, void** creatorOut);

void* CombatMovementRequestFollowActorFactoryAutoRegisterCtor(void* self, void* aIdentifier)
{
    *(void**)self = &AutoRegisterFactory_vftable_CombatMovementRequestFollowActor;
    void* local = self;
    void* manager = BSTSingletonImplicit_QInstance_CombatObjectBase(self);
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512((void*)((uintptr_t)manager + 8), aIdentifier, &local);
    return self;
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatMovementRequestFollowActor

// @f4 0x140884430
namespace ns_CombatBehaviorContext_CombatBehaviorContextMovementRequest_ctor {
void CombatStaticBlackboard_ctor_CombatBehaviorContextMovementRequest(void* apThis);

void* CombatBehaviorContext_CombatBehaviorContextMovementRequest_ctor(void* apThis)
{
	CombatStaticBlackboard_ctor_CombatBehaviorContextMovementRequest(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextMovementRequest_ctor

// @f4 0x140884450
namespace ns_CombatBehaviorContextChild_ctor {
void CombatBehaviorEventSink_ctor_CombatBehaviorWaitForMovementRequest(char* part);  // sets up the part

// src: reasoned name. An object with a set-up part at +1 and a kind at +4.
struct KindedPart {
    char unk00[4];
    uint32_t kind;  // 04
};

// src: reasoned name (a constructor, written out). Sets up the part, makes the kind 3 and returns the object.
KindedPart* CombatBehaviorContextChild_ctor(KindedPart* object)
{
    CombatBehaviorEventSink_ctor_CombatBehaviorWaitForMovementRequest(reinterpret_cast<char*>(object) + 1);
    object->kind = 3;
    return object;
}
}   // namespace ns_CombatBehaviorContextChild_ctor

// @f4 0x140884480  game/ai/combat/CombatBehaviorFlowControl.inl:336
namespace ns_CombatBehaviorEventSink_ctor_CombatBehaviorWaitForMovementRequest {
struct Target;

struct Manager {
    char field_000[0x68];
    Target* target;
};

struct Context {
    char field_000[0x158];
    Manager* manager;
};


extern __declspec(thread) Context* CombatBehaviorController_pCurrentThread;
extern int CombatEventT_CombatMovementRequestEvent_uiEventID;

void CombatPtr_ctor_CombatBehaviorThread(CombatDelegateBase* request, Context* context, char* item);
void CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorWaitForMovementRequest();
void CombatEventSource_Register(Target* target, int id, CombatDelegateBase* request);

// Builds a request for an item and its context and hands it to the context's target.
char* CombatBehaviorEventSink_ctor_CombatBehaviorWaitForMovementRequest(char* object)
{
    Context* context = CombatBehaviorController_pCurrentThread;
    CombatDelegateBase delegate;
    CombatPtr_ctor_CombatBehaviorThread(&delegate, context, object ? object - 1 : 0);
    delegate.pFunction = CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorWaitForMovementRequest;
    CombatEventSource_Register(context->manager->target, CombatEventT_CombatMovementRequestEvent_uiEventID, &delegate);
    return object;
}
}   // namespace ns_CombatBehaviorEventSink_ctor_CombatBehaviorWaitForMovementRequest

// @f4 0x140884550
namespace ns_CombatBehaviorStaticBlackboard_ctor_CombatBehaviorContextMovementRequest {
void CombatStaticBlackboard_ctor_CombatBehaviorContextMovementRequest(void* apThis);

void* CombatBehaviorStaticBlackboard_ctor_CombatBehaviorContextMovementRequest(void* apThis)
{
	CombatStaticBlackboard_ctor_CombatBehaviorContextMovementRequest(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorStaticBlackboard_ctor_CombatBehaviorContextMovementRequest

// @f4 0x140884570  game/ai/combat/CombatBehaviorTreeNode.h:224
namespace ns_CombatBehaviorTreeConditionalNode_ctor_CombatBlackboard {
extern void* CombatBehaviorTreeConditionalNode_vftable_CombatBlackboard[];  // the vtable of CombatBehaviorTreeConditionalNode<...> (decorated .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc1@VCombatBlackboard@@P81@EBA_NPEBVCombatBlackboardFlag@@@ZPEAV2@@@@@@@) (src: RTTI)

// src: reasoned name. The 2 words copied into the object.
struct CopiedWords2 {
    void* words[2];
};

// src: RTTI (CombatBehaviorTreeConditionalNode<...> (decorated .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc1@VCombatBlackboard@@P81@EBA_NPEBVCombatBlackboardFlag@@@ZPEAV2@@@@@@@)), seen as its vtable, the copied words and the flag.
struct CombatBehaviorTreeConditionalNodeView {
    void** vtable;  // 00
    char unk08[0x20];
    void* copied0;  // 28
    void* copied1;  // 30
    bool flag;  // 38
};

void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeConditionalNodeView* object);  // the base part's constructor

// src: RTTI (CombatBehaviorTreeConditionalNode<...> (decorated .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc1@VCombatBlackboard@@P81@EBA_NPEBVCombatBlackboardFlag@@@ZPEAV2@@@@@@@)'s constructor, written out as a free function). Builds the base part, sets the vtable,
// copies the 2 words and stores the flag; returns the object.
CombatBehaviorTreeConditionalNodeView* CombatBehaviorTreeConditionalNode_ctor_CombatBlackboard(CombatBehaviorTreeConditionalNodeView* object, const CopiedWords2* arCondition, bool abFail)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = CombatBehaviorTreeConditionalNode_vftable_CombatBlackboard;
    object->copied0 = arCondition->words[0];
    object->copied1 = arCondition->words[1];
    object->flag = abFail;
    return object;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_ctor_CombatBlackboard

// @f4 0x1408845c0
namespace ns_CombatBehaviorTreeCreateContextNode_ctor_CombatBehaviorContextMovementRequest {
extern char CombatBehaviorTreeCreateContextNode_vftable_CombatBehaviorContextMovementRequest;

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeCreateContextNode_ctor_CombatBehaviorContextMovementRequest(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeCreateContextNode_vftable_CombatBehaviorContextMovementRequest;
    return object;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_ctor_CombatBehaviorContextMovementRequest

// @f4 0x1408845f0  game/ai/combat/CombatBehaviorTreeNode.h:194
namespace ns_CombatBehaviorTreeNodeEvaluateFunction_ctor_CombatBehaviorContextMovementRequest {
extern void* CombatBehaviorTreeNodeEvaluateFunction_vftable_CombatBehaviorContextMovementRequest[];
void CombatBehaviorTreeNode_ctor(void* apThis);

void** CombatBehaviorTreeNodeEvaluateFunction_ctor_CombatBehaviorContextMovementRequest(void** apThis, void* const* arFunc)
{
	CombatBehaviorTreeNode_ctor(apThis);
	*apThis = CombatBehaviorTreeNodeEvaluateFunction_vftable_CombatBehaviorContextMovementRequest;
	apThis[5] = *arFunc;
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeNodeEvaluateFunction_ctor_CombatBehaviorContextMovementRequest

// @f4 0x140884630  game/ai/combat/CombatBehaviorTreeNode.h:122
namespace ns_CombatBehaviorTreeNodeObject2_ctor_CombatBehaviorAcquireResource {
extern "C" void CombatBehaviorTreeNode_ctor(void* self);
extern "C" void BSFixedString_ctor_2(void* self, void* src);
extern "C" void* CombatBehaviorTreeNodeObject2_vftable_CombatBehaviorAcquireResource;

struct Cls {
    void* vtable;
    uint8_t unk08[0x20];
    uint64_t unk28;
    uint32_t unk30;
};

extern "C" Cls* CombatBehaviorTreeNodeObject2_ctor_CombatBehaviorAcquireResource(Cls* self, void* arData1, uint32_t* arData2)
{
    CombatBehaviorTreeNode_ctor(self);
    self->vtable = &CombatBehaviorTreeNodeObject2_vftable_CombatBehaviorAcquireResource;
    BSFixedString_ctor_2(&self->unk28, arData1);
    self->unk30 = *arData2;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObject2_ctor_CombatBehaviorAcquireResource

// @f4 0x140884680
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorMovementRequest_ctor {
extern char CombatBehaviorTreeNodeObject_CombatBehaviorMovementRequest_vftable;

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObject_CombatBehaviorMovementRequest_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObject_CombatBehaviorMovementRequest_vftable;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorMovementRequest_ctor

// @f4 0x1408846b0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorWaitForMovementRequest_ctor {
extern char CombatBehaviorTreeNodeObject_vftable_CombatBehaviorWaitForMovementRequest;

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObject_CombatBehaviorWaitForMovementRequest_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObject_vftable_CombatBehaviorWaitForMovementRequest;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorWaitForMovementRequest_ctor

// @f4 0x1408846e0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireResource_ctor {
extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireResource_vftable;

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireResource_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireResource_vftable;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireResource_ctor

// @f4 0x140884710
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementRequest_ctor {
class CombatBehaviorMovementRequest;
class CombatBehaviorTreeNode;

CombatBehaviorTreeNode* CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNode* node);

class __declspec(novtable) CombatBehaviorTreeNode
{
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode() {}
};

template <class Behavior>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode
{
public:
    CombatBehaviorTreeNodeObjectBase() {}
    virtual ~CombatBehaviorTreeNodeObjectBase() {}

    CombatBehaviorTreeNodeObjectBase* CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementRequest_ctor()
    {
        this->CombatBehaviorTreeNodeObjectBase::CombatBehaviorTreeNodeObjectBase();
        return this;
    }
};

template class CombatBehaviorTreeNodeObjectBase<CombatBehaviorMovementRequest>;
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementRequest_ctor

// @f4 0x140884740
namespace ns_CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorWaitForMovementRequest {
extern char CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorWaitForMovementRequest;

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorWaitForMovementRequest(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorWaitForMovementRequest;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorWaitForMovementRequest

// @f4 0x140884770  game/ai/combat/CombatBehaviorFlowControl.h:356
namespace ns_CombatBehaviorWaitForEventBase_ctor_CombatBehaviorWaitForMovementRequest {
// src: reasoned name. The part built at +1.
struct BytePart3 {
    char unk[3];
};

void CombatBehaviorEventSink_ctor_CombatBehaviorWaitForMovementRequest(BytePart3* part);  // builds the part

// src: reasoned name. A 32-bit value passed as a struct.
struct WordValue {
    uint32_t value;  // 00
};

// src: reasoned name. A byte, a three-byte part and a 32-bit value.
struct PartAndValue {
    char unk00;        // 00
    BytePart3 part;    // 01
    WordValue value;   // 04
};

// src: reasoned name. Builds the part, then stores the value.
PartAndValue* CombatBehaviorWaitForEventBase_ctor_CombatBehaviorWaitForMovementRequest(PartAndValue* object, WordValue aFlags)
{
    CombatBehaviorEventSink_ctor_CombatBehaviorWaitForMovementRequest(&object->part);
    object->value = aFlags;
    return object;
}
}   // namespace ns_CombatBehaviorWaitForEventBase_ctor_CombatBehaviorWaitForMovementRequest

// @f4 0x1408847a0  game/ai/combat/combatdelegate.h:87
namespace ns_CombatDelegate_void_cdecl_CombatMovementRequestEvent_ctor {
extern "C" {
    void CombatPtr_ctor_CombatBehaviorThread(void* param1);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
    void* unk_field_2;
};

TargetObject* CombatDelegate_void_cdecl_CombatMovementRequestEvent_ctor(TargetObject* self, void* apThread, void* apObject, void* apFunction) {
    void* arg_r9 = apFunction;

    CombatPtr_ctor_CombatBehaviorThread(self);

    self->unk_field_2 = arg_r9;

    return self;
}
}   // namespace ns_CombatDelegate_void_cdecl_CombatMovementRequestEvent_ctor

// @f4 0x140884800  game/ai/combat/CombatBlackboard.inl:580
namespace ns_CombatStaticBlackboard_ctor_CombatBehaviorContextMovementRequest {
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

DataLayout* BSTSingletonImplicit_QInstance_CombatBehaviorContextMovementRequest();  // the layout of the block

// src: reasoned name (one instance of a template). Clears the block and lets every field of the layout construct
// its part; returns the object.
LayoutData8* CombatStaticBlackboard_ctor_CombatBehaviorContextMovementRequest(LayoutData8* object)
{
    DataLayout* layout = BSTSingletonImplicit_QInstance_CombatBehaviorContextMovementRequest();
    if (layout->count) {
        memset(object->block, 0, layout->size);
        for (uint32_t i = 0; i < layout->count; ++i) {
            LayoutField* field = layout->fields[i];
            field->Construct(reinterpret_cast<char*>(object) + field->offset);
        }
    }
    return object;
}
}   // namespace ns_CombatStaticBlackboard_ctor_CombatBehaviorContextMovementRequest

// @f4 0x140884880
namespace ns_CombatStaticBlackboardMemberArray_ctor_CombatBehaviorContextMovementRequest {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* CombatStaticBlackboardMemberArray_ctor_CombatBehaviorContextMovementRequest(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_CombatStaticBlackboardMemberArray_ctor_CombatBehaviorContextMovementRequest

// @f4 0x1408848c0
namespace ns_CombatBehaviorContextMovementRequest_ctor {
void CombatStaticBlackboard_ctor_CombatBehaviorContextMovementRequest(void* object);  // tears the object's contents down

// src: reasoned name. A holder cleared after its contents are torn down.
class CombatMovementRequest;
struct CombatBehaviorContextMovementRequest {
    CombatMovementRequest* spRequest;  // 00
};

// src: reasoned name. Tears the contents down, clears the pointer and returns the holder.
CombatBehaviorContextMovementRequest* CombatBehaviorContextMovementRequest_ctor(CombatBehaviorContextMovementRequest* holder)
{
    CombatStaticBlackboard_ctor_CombatBehaviorContextMovementRequest(holder);
    holder->spRequest = 0;
    return holder;
}
}   // namespace ns_CombatBehaviorContextMovementRequest_ctor

// @f4 0x1408848f0  game/ai/combat/CombatBehaviorMovementRequest.cpp:32
namespace ns_CombatBehaviorTreeMovementRequest_ctor {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeMovementRequest {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeMovementRequest (src: RTTI)
extern const void* const CombatBehaviorTreeMovementRequest_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);

// src: RTTI + STRING "MovementRequest": constructor of CombatBehaviorTreeMovementRequest
CombatBehaviorTreeMovementRequest* ConstructCombatBehaviorTreeMovementRequest(CombatBehaviorTreeMovementRequest* tree)
{
    CombatBehaviorTree_ctor(tree, "MovementRequest");
    tree->vtable = CombatBehaviorTreeMovementRequest_vftable;
    return tree;
}
}   // namespace ns_CombatBehaviorTreeMovementRequest_ctor

// @f4 0x140884920
namespace ns_CombatBehaviorWaitForMovementRequest_ctor {
struct CombatObjectRegistration {};

void CombatBehaviorEventSink_ctor_CombatBehaviorWaitForMovementRequest(CombatObjectRegistration* registration);

struct CombatBehaviorWaitForMovementRequest
{
    bool enabled;
    CombatObjectRegistration registration;
    int32_t Flags;

    CombatBehaviorWaitForMovementRequest* CombatBehaviorWaitForMovementRequest_ctor();
};

CombatBehaviorWaitForMovementRequest* CombatBehaviorWaitForMovementRequest::CombatBehaviorWaitForMovementRequest_ctor()
{
    CombatBehaviorEventSink_ctor_CombatBehaviorWaitForMovementRequest(&registration);
    Flags = 3;
    return this;
}
}   // namespace ns_CombatBehaviorWaitForMovementRequest_ctor

// @f4 0x140884a00
namespace ns_CombatBehaviorContext_CombatBehaviorContextMovementRequest_dtor {
// Runs every registered field handler on this object: each handler gets the address of its field, found at the
// handler's offset from the start of the object.


class FieldHandler
{
public:
    // Slots 0-3 are not used here and their purpose is not known.
    virtual void FirstFunction();
    virtual void SecondFunction();
    virtual void ThirdFunction();
    virtual void FourthFunction();
    virtual void Handle(void* field);

    unsigned char unknown008[8];
    uint32_t offset;
};

// A BSTArray of handler pointers; a private stand-in until include/ has the BSTArray template.
struct HandlerArray
{
    FieldHandler* operator[](uint32_t index) const { return static_cast<FieldHandler**>(allocator.data)[index]; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase items;
};

HandlerArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextMovementRequest();  // the registered handlers

class HandledObject
{
public:
    void CombatBehaviorContext_CombatBehaviorContextMovementRequest_dtor();
};

void HandledObject::CombatBehaviorContext_CombatBehaviorContextMovementRequest_dtor()
{
    HandlerArray* handlers = BSTSingletonImplicit_QInstance_CombatBehaviorContextMovementRequest();
    if (handlers->items.size != 0)
    {
        for (uint32_t index = 0; index < handlers->items.size; ++index)
        {
            FieldHandler* handler = (*handlers)[index];
            handler->Handle(this + handler->offset);
        }
    }
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextMovementRequest_dtor

// @f4 0x140884a60
namespace ns_CombatBehaviorContextChild_dtor {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

// src: reasoned name. The part of the state object holding the owner.
struct ThreadStateView158 {
    char unk000[0x158];
    ThreadStateOwner* owner;  // 158
};

// src: reasoned name. The part of the object before the one the caller holds (0x1 bytes).
struct EventObjectFront1 {
    char unk[0x1];
};

// src: reasoned name. The part of the object the caller holds.
struct EventObjectHeldPart {
    char unk;

    EventObjectHeldPart* Part()
    {
        return this;
    }
};

// src: reasoned name. The object the event is about, reached from the part the caller holds.
struct HeldEventObject1 : public EventObjectFront1, public EventObjectHeldPart {
};

EventObjectHandle* CombatPtr_ctor_CombatBehaviorThread(EventObjectHandle* handle, ThreadState* state, void* object);  // makes the handle
void CombatEventSource_Unregister(EventHandler* handler, uint32_t event, EventObjectHandle* handle);  // sends the event

extern uint32_t CombatEventT_CombatMovementRequestEvent_uiEventID;  // the event's id

// src: reasoned name (one instance of a template). Makes a handle to the whole object with the running thread's state
// and sends the event to that state's event handler.
void CombatBehaviorContextChild_dtor(HeldEventObject1* whole)
{
    EventObjectHeldPart* part = whole->Part();
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    HeldEventObject1* object = static_cast<HeldEventObject1*>(part);
    EventHandler* handler = reinterpret_cast<ThreadStateView158*>(state)->owner->handler;
    EventObjectHandle handle;
    CombatEventSource_Unregister(handler, CombatEventT_CombatMovementRequestEvent_uiEventID, CombatPtr_ctor_CombatBehaviorThread(&handle, state, object));
}
}   // namespace ns_CombatBehaviorContextChild_dtor

// @f4 0x140884ac0  game/ai/combat/CombatBehaviorFlowControl.inl:349
namespace ns_CombatBehaviorEventSink_dtor_CombatBehaviorWaitForMovementRequest {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

// src: reasoned name. The part of the state object holding the owner.
struct ThreadStateView158 {
    char unk000[0x158];
    ThreadStateOwner* owner;  // 158
};

// src: reasoned name. The part of the object before the one the caller holds (0x1 bytes).
struct EventObjectFront1 {
    char unk[0x1];
};

// src: reasoned name. The part of the object the caller holds.
struct EventObjectBack {
    char unk;
};

// src: reasoned name. The object the event is about, reached from the part the caller holds.
struct EventObject1 : public EventObjectFront1, public EventObjectBack {
};

EventObjectHandle* CombatPtr_ctor_CombatBehaviorThread(EventObjectHandle* handle, ThreadState* state, void* object);  // makes the handle
void CombatEventSource_Unregister(EventHandler* handler, uint32_t event, EventObjectHandle* handle);  // sends the event

extern uint32_t CombatEventT_CombatMovementRequestEvent_uiEventID;  // the event's id

// src: reasoned name (one instance of a template). Makes a handle to the whole object with the running thread's state
// and sends the event to that state's event handler.
void CombatBehaviorEventSink_dtor_CombatBehaviorWaitForMovementRequest(EventObjectBack* part)
{
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    EventObject1* object = static_cast<EventObject1*>(part);
    EventHandler* handler = reinterpret_cast<ThreadStateView158*>(state)->owner->handler;
    EventObjectHandle handle;
    CombatEventSource_Unregister(handler, CombatEventT_CombatMovementRequestEvent_uiEventID, CombatPtr_ctor_CombatBehaviorThread(&handle, state, object));
}
}   // namespace ns_CombatBehaviorEventSink_dtor_CombatBehaviorWaitForMovementRequest

// @f4 0x140884b20
namespace ns_CombatBehaviorStaticBlackboard_dtor_CombatBehaviorContextMovementRequest {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

PointerArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextMovementRequest(void* object);

void CombatBehaviorStaticBlackboard_dtor_CombatBehaviorContextMovementRequest(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance_CombatBehaviorContextMovementRequest(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace ns_CombatBehaviorStaticBlackboard_dtor_CombatBehaviorContextMovementRequest

// @f4 0x140884bb0
namespace ns_CombatBehaviorTreeNodeObject2_dtor_CombatBehaviorAcquireResource {
struct Object {
    uint8_t pad0[0x28];
    uintptr_t vtable;
};

void BSFixedString_dtor(Object* obj);
void CombatBehaviorTreeNode_dtor(Object* obj);

void CombatBehaviorTreeNodeObject2_dtor_CombatBehaviorAcquireResource(Object* obj)
{
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 0x28));
    CombatBehaviorTreeNode_dtor(obj);
}
}   // namespace ns_CombatBehaviorTreeNodeObject2_dtor_CombatBehaviorAcquireResource

// @f4 0x140884c20
namespace ns_CombatBehaviorWaitForEventBase_dtor_CombatBehaviorWaitForMovementRequest {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

// src: reasoned name. The part of the state object holding the owner.
struct ThreadStateView158 {
    char unk000[0x158];
    ThreadStateOwner* owner;  // 158
};

// src: reasoned name. The part of the object before the one the caller holds (0x1 bytes).
struct EventObjectFront1 {
    char unk[0x1];
};

// src: reasoned name. The part of the object the caller holds.
struct EventObjectHeldPart {
    char unk;

    EventObjectHeldPart* Part()
    {
        return this;
    }
};

// src: reasoned name. The object the event is about, reached from the part the caller holds.
struct HeldEventObject1 : public EventObjectFront1, public EventObjectHeldPart {
};

EventObjectHandle* CombatPtr_ctor_CombatBehaviorThread(EventObjectHandle* handle, ThreadState* state, void* object);  // makes the handle
void CombatEventSource_Unregister(EventHandler* handler, uint32_t event, EventObjectHandle* handle);  // sends the event

extern uint32_t CombatEventT_CombatMovementRequestEvent_uiEventID;  // the event's id

// src: reasoned name (one instance of a template). Makes a handle to the whole object with the running thread's state
// and sends the event to that state's event handler.
void CombatBehaviorWaitForEventBase_dtor_CombatBehaviorWaitForMovementRequest(HeldEventObject1* whole)
{
    EventObjectHeldPart* part = whole->Part();
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    HeldEventObject1* object = static_cast<HeldEventObject1*>(part);
    EventHandler* handler = reinterpret_cast<ThreadStateView158*>(state)->owner->handler;
    EventObjectHandle handle;
    CombatEventSource_Unregister(handler, CombatEventT_CombatMovementRequestEvent_uiEventID, CombatPtr_ctor_CombatBehaviorThread(&handle, state, object));
}
}   // namespace ns_CombatBehaviorWaitForEventBase_dtor_CombatBehaviorWaitForMovementRequest

// @f4 0x140884c90  game/ai/combat/CombatBlackboard.inl:601
namespace ns_CombatStaticBlackboard_dtor_CombatBehaviorContextMovementRequest {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

PointerArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextMovementRequest(void* object);

void CombatStaticBlackboard_dtor_CombatBehaviorContextMovementRequest(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance_CombatBehaviorContextMovementRequest(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace ns_CombatStaticBlackboard_dtor_CombatBehaviorContextMovementRequest

// @f4 0x140884cf0
namespace ns_CombatStaticBlackboardMemberArray_dtor_CombatBehaviorContextMovementRequest {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void CombatStaticBlackboardMemberArray_dtor_CombatBehaviorContextMovementRequest(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_CombatStaticBlackboardMemberArray_dtor_CombatBehaviorContextMovementRequest

// @f4 0x140884d30
namespace ns_CombatBehaviorContextMovementRequest_dtor {
class CombatMovementRequest {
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

class CombatBehaviorContextMovementRequest {
public:
    CombatMovementRequest* owner;
    ~CombatBehaviorContextMovementRequest();
};

// src: PC_PDB_2019 0x140884d30
CombatBehaviorContextMovementRequest::~CombatBehaviorContextMovementRequest()
{
    CombatBehaviorContextMovementRequest* self = this;
    CombatMovementRequest* old = self->owner;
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
}   // namespace ns_CombatBehaviorContextMovementRequest_dtor

// @f4 0x140884dd0
namespace ns_CombatBehaviorWaitForMovementRequest_dtor {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

// src: reasoned name. The part of the state object holding the owner.
struct ThreadStateView158 {
    char unk000[0x158];
    ThreadStateOwner* owner;  // 158
};

// src: reasoned name. The part of the object before the one the caller holds (0x1 bytes).
struct EventObjectFront1 {
    char unk[0x1];
};

// src: reasoned name. The part of the object the caller holds.
struct EventObjectHeldPart {
    char unk;

    EventObjectHeldPart* Part()
    {
        return this;
    }
};

// src: reasoned name. The object the event is about, reached from the part the caller holds.
struct CombatBehaviorWaitForMovementRequest : public EventObjectFront1, public EventObjectHeldPart {
};

EventObjectHandle* CombatPtr_ctor_CombatBehaviorThread(EventObjectHandle* handle, ThreadState* state, void* object);  // makes the handle
void CombatEventSource_Unregister(EventHandler* handler, uint32_t event, EventObjectHandle* handle);  // sends the event

extern uint32_t CombatEventT_CombatMovementRequestEvent_uiEventID;  // the event's id

// src: reasoned name (one instance of a template). Makes a handle to the whole object with the running thread's state
// and sends the event to that state's event handler.
void CombatBehaviorWaitForMovementRequest_dtor(CombatBehaviorWaitForMovementRequest* whole)
{
    EventObjectHeldPart* part = whole->Part();
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    CombatBehaviorWaitForMovementRequest* object = static_cast<CombatBehaviorWaitForMovementRequest*>(part);
    EventHandler* handler = reinterpret_cast<ThreadStateView158*>(state)->owner->handler;
    EventObjectHandle handle;
    CombatEventSource_Unregister(handler, CombatEventT_CombatMovementRequestEvent_uiEventID, CombatPtr_ctor_CombatBehaviorThread(&handle, state, object));
}
}   // namespace ns_CombatBehaviorWaitForMovementRequest_dtor

// @f4 0x140884e40
namespace ns_CombatMovementRequestFollowActor_dtor {
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class CombatPath {
public:
    virtual ~CombatPath();
    virtual void DeleteThis();

    long m_uiRefCount;  // 08
};

// src: reasoned name. An object that holds a counted reference at +0x18.
struct CombatMovementRequestFollowActor {
    char pad00[0x18];               // 00
    CombatPath* spPath;  // 18
};

void CombatObjectBase_dtor(CombatMovementRequestFollowActor* holder);  // the rest of the teardown

// src: reasoned name (one instance of a teardown, written out as a free function). Releases the reference held at
// +0x18, then hands the object on to 0x14108a530.
void CombatMovementRequestFollowActor_dtor(CombatMovementRequestFollowActor* holder)
{
    CombatPath* held = holder->spPath;
    if (held && _InterlockedDecrement(&held->m_uiRefCount) == 0) {
        held->DeleteThis();
    }
    CombatObjectBase_dtor(holder);
}
}   // namespace ns_CombatMovementRequestFollowActor_dtor

// @f4 0x140884e80  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_CombatMovementRequest_operator_assign_CombatBehaviorMovementRequest(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}

// @f4 0x140884ef0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatMovementRequestFollowActor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_CombatObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCombatObject_scalar_deleting_dtor_CombatMovementRequestFollowActor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_CombatObjectBase_vftable;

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
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatMovementRequestFollowActor

// @f4 0x140884f40
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatMovementRequestFollowActor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_CombatObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCreator_scalar_deleting_dtor_CombatMovementRequestFollowActor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_CombatObjectBase_vftable;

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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatMovementRequestFollowActor

// @f4 0x140884f90
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatMovementRequestFollowActor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_CombatObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_CombatMovementRequestFollowActor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_CombatObjectBase_vftable;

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
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatMovementRequestFollowActor

// @f4 0x140884fe0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatMovementRequestFollowActor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* pool, int* initFlag);
void MemoryManager_Deallocate(MemoryManager* pool, void* block, int flags);


template <class T> class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
    virtual T* Create() = 0;
};

// src: RTTI IBSTCreator<CombatObjectBase> (scalar deleting destructor)
IBSTCreator<CombatObjectBase>* IBSTCreator_CombatObjectBase_ScalarDelete(IBSTCreator<CombatObjectBase>* creator,
                                                                         unsigned int flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatMovementRequestFollowActor

// @f4 0x140885030
namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBlackboard {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBlackboard(void* apArg1, int apArg2)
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
}   // namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBlackboard

// @f4 0x140885090
namespace ns_CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorContextMovementRequest {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorContextMovementRequest(void* apArg1, int apArg2)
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
}   // namespace ns_CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorContextMovementRequest

// @f4 0x1408850f0
namespace ns_CombatBehaviorTreeNodeEvaluateFunction_scalar_deleting_dtor_CombatBehaviorContextMovementRequest {
// Owner per the pack: CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<
// CombatBehaviorMemberFunc<CombatBehaviorContextMovementRequest>>>, virtual slot 0. The
// node's block is handed back to the engine heap when the caller asks for it.

// The engine heap object and its init-state word (2 once ready).
extern unsigned char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void CombatBehaviorTreeNode_dtor(void* a1, int a2);
void MemoryManager_UpdateInitState(unsigned char* heap, int* state);
void MemoryManager_Deallocate(unsigned char* heap, void* block, bool a3);

// Notifies the node's helper first, then releases the block back to the engine heap when
// the caller asks, initializing the heap first if needed; the pointer is returned either way.
void* CombatBehaviorTreeNodeEvaluateFunction_scalar_deleting_dtor_CombatBehaviorContextMovementRequest(void* a1, int freeIt) {
    CombatBehaviorTreeNode_dtor(a1, freeIt);
    if ((freeIt & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, a1, false);
    }
    return a1;
}
}   // namespace ns_CombatBehaviorTreeNodeEvaluateFunction_scalar_deleting_dtor_CombatBehaviorContextMovementRequest

// @f4 0x140885150
namespace ns_CombatBehaviorTreeNodeObject2_scalar_deleting_dtor_CombatBehaviorAcquireResource {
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

void* CombatBehaviorTreeNodeObject2_scalar_deleting_dtor_CombatBehaviorAcquireResource(uint8_t* self, uint32_t flags) {
    BSFixedString_dtor(self + 40);
    CombatBehaviorTreeNode_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObject2_scalar_deleting_dtor_CombatBehaviorAcquireResource

// @f4 0x1408851c0
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorMovementRequest {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorMovementRequest(void* apArg1, int apArg2)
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
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorMovementRequest

// @f4 0x140885220
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorWaitForMovementRequest {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorWaitForMovementRequest(void* apArg1, int apArg2)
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
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorWaitForMovementRequest

// @f4 0x140885280
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorAcquireResource(void* apArg1, int apArg2)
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

// @f4 0x1408852e0
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorMovementRequest {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorMovementRequest(void* apArg1, int apArg2)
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorMovementRequest

// @f4 0x140885340
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorWaitForMovementRequest {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorWaitForMovementRequest(void* apArg1, int apArg2)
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorWaitForMovementRequest

// @f4 0x1408853a0
namespace ns_CombatObjectT_scalar_deleting_dtor_CombatSharedObject {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatObjectBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatObjectT_scalar_deleting_dtor_CombatSharedObject(void* apArg1, int apArg2)
{
    CombatObjectBase_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatObjectT_scalar_deleting_dtor_CombatSharedObject

// @f4 0x140885400
namespace ns_CombatBehaviorAcquireResource_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorAcquireResource_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorAcquireResource_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorAcquireResource_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorAcquireResource_scalar_deleting_dtor

// @f4 0x140885460
namespace ns_CombatBehaviorContextMovementRequest_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorContextMovementRequest_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorContextMovementRequest_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorContextMovementRequest_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorContextMovementRequest_scalar_deleting_dtor

// @f4 0x1408854c0
namespace ns_CombatBehaviorMovementRequest_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one counted reference,
// written out). Drops the reference, deleting the object when it was the last, and returns the holder's memory to
// the engine heap when bit 0 of flags is set.
CountedRefHolder* CombatBehaviorMovementRequest_scalar_deleting_dtor(CountedRefHolder* holder, uint32_t flags)
{
    CountedRefObject* object = holder->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace ns_CombatBehaviorMovementRequest_scalar_deleting_dtor

// @f4 0x140885530
namespace ns_CombatBehaviorWaitForMovementRequest_scalar_deleting_dtor {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern unsigned int CombatEventT_CombatMovementRequestEvent_uiEventID;

class MemoryManager
{
public:
    friend class CombatBehaviorWaitForMovementRequest;
    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

class CombatBehaviorThread;
struct MovementRequestListener;


class CombatEventSource
{
protected:
    friend struct MovementRequestListener;
    void Unregister(unsigned int event, const CombatPtr& listener);
};

struct CombatBehaviorController
{
    unsigned char state[0x68];
    CombatEventSource* pCombatController;
};

class CombatBehaviorThread
{
public:
    unsigned char threadState[0x158];
    CombatBehaviorController* events;
};

struct MovementRequestContext {};
struct MovementRequestListener
{
    ~MovementRequestListener();
};

class CombatBehaviorWaitForMovementRequest : public MovementRequestContext, public MovementRequestListener
{
public:
    void* CombatBehaviorWaitForMovementRequest_scalar_deleting_dtor(unsigned int flags);
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
const CombatPtr& CombatPtr_ctor_CombatBehaviorThread(CombatPtr* listener, CombatBehaviorThread* thread, CombatBehaviorWaitForMovementRequest* behavior);

inline MovementRequestListener::~MovementRequestListener()
{
    CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;
    CombatBehaviorWaitForMovementRequest* behavior = static_cast<CombatBehaviorWaitForMovementRequest*>(this);
    CombatEventSource* source = thread->events->pCombatController;
    CombatPtr listener;
    const CombatPtr& listenerPtr = CombatPtr_ctor_CombatBehaviorThread(&listener, thread, behavior);
    source->Unregister(CombatEventT_CombatMovementRequestEvent_uiEventID, listenerPtr);
}

// src: PC_PDB_2019 0x140885530 (scalar deleting destructor)
void* CombatBehaviorWaitForMovementRequest::CombatBehaviorWaitForMovementRequest_scalar_deleting_dtor(unsigned int flags)
{
    this->~CombatBehaviorWaitForMovementRequest();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_CombatBehaviorWaitForMovementRequest_scalar_deleting_dtor

// @f4 0x1408855e0
namespace ns_CombatMovementRequest_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatObjectBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatMovementRequest_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatObjectBase_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatMovementRequest_scalar_deleting_dtor

// @f4 0x140885640
namespace ns_CombatMovementRequestFollowActor_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: reasoned name. An object that holds a counted reference at +0x18 on top of its base part.
struct CombatMovementRequestFollowActor {
    char base[0x18];          // 00 (destroyed by the base destructor)
    CountedRefObject* spPath;  // 18
};

void CombatObjectBase_dtor(void* object);  // the base part's destructor

// src: reasoned name (the scalar deleting destructor of such an object, written out). Drops the counted
// reference, runs the base destructor, and returns the memory to the engine heap when bit 0 of flags is set.
CombatMovementRequestFollowActor* CombatMovementRequestFollowActor_scalar_deleting_dtor(CombatMovementRequestFollowActor* object, uint32_t flags)
{
    CountedRefObject* member = object->spPath;
    if (member && _InterlockedDecrement(&member->refCount) == 0) {
        member->DeleteThis();
    }
    CombatObjectBase_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatMovementRequestFollowActor_scalar_deleting_dtor

// @f4 0x1408856b0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatObjectBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatSharedObject_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatObjectBase_dtor(apArg1, apArg2);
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

// @f4 0x140885710  game/ai/combat/CombatBehaviorContext.inl:23
namespace ns_CombatBehaviorContext_CombatBehaviorContextMovementRequest_Abort {
struct CombatBehaviorContext;
struct CombatBehaviorContextData
{
    uint8_t behaviorState[0x148];
    int32_t movementState;
    int32_t requestState;
    uint32_t flags;
    uint8_t childLinkState[0xc];
    CombatBehaviorContextData* child;
};

extern __declspec(thread) CombatBehaviorContextData* CombatBehaviorController_pCurrentThread;
void CombatBehaviorContext_CombatBehaviorContextMovementRequest_Fail(CombatBehaviorContext* context);

inline bool HasPendingMovement(uint32_t flags)
{
    return (flags >> 3) & 1;
}

void CombatBehaviorContext_CombatBehaviorContextMovementRequest_Abort(CombatBehaviorContext* context)
{
    CombatBehaviorContextData* active = CombatBehaviorController_pCurrentThread;
    if (active->movementState == 2)
    {
        const uint32_t flags = active->flags;
        if (HasPendingMovement(flags))
        {
            const CombatBehaviorContextData* child = active->child;
            if (!child || child->movementState != 2)
            {
                active->movementState = 0;
                active->flags = flags & ~8u;
            }
        }
    }
    CombatBehaviorContext_CombatBehaviorContextMovementRequest_Fail(context);
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextMovementRequest_Abort

// @f4 0x140885780  game/ai/combat/CombatBehaviorTreeNode.inl:287
namespace ns_CombatBehaviorTreeCreateContextNode_Abort_CombatBehaviorContextMovementRequest {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorContext_CombatBehaviorContextMovementRequest_Abort(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeCreateContextNode_Abort_CombatBehaviorContextMovementRequest(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeCreateContextNode_Abort_CombatBehaviorContextMovementRequest(BehaviorThread* apThread)
{
    CombatBehaviorContext_CombatBehaviorContextMovementRequest_Abort(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_Abort_CombatBehaviorContextMovementRequest

// @f4 0x140885790  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireResource_Abort {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorAcquireResource_Abort(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireResource_Abort(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireResource_Abort(BehaviorThread* apThread)
{
    CombatBehaviorAcquireResource_Abort(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireResource_Abort

// @f4 0x1408857a0  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementRequest_Abort {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementRequest_Abort()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementRequest_Abort

// @f4 0x1408857d0  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorWaitForMovementRequest {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorWaitForMovementRequest()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorWaitForMovementRequest

// @f4 0x140885800  game/savegame/buffers/BGSLoadGameBuffer.h:71
namespace ns_BGSLoadGameBuffer_AdvanceBuffer {
// Struct: stand-in for an unknown 0x28-byte structure with a
// 32-bit field at 0x24.
// BGSLoadGameBuffer_AdvanceBuffer stores the sum of two 32-bit values in that field.

struct BGSLoadGameBuffer
{
    void BGSLoadGameBuffer_AdvanceBuffer(unsigned int a, unsigned int b);

    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int Buffer_uiSize;
    int unk1c;
    int iBufferSize;
    int iBufferPosition;
};

static_assert(offsetof(BGSLoadGameBuffer, iBufferPosition) == 0x24, "");

void BGSLoadGameBuffer::BGSLoadGameBuffer_AdvanceBuffer(unsigned int auiPosition, unsigned int auiNumBytes)
{
    iBufferPosition = auiPosition + auiNumBytes;
}
}   // namespace ns_BGSLoadGameBuffer_AdvanceBuffer

// @f4 0x140885810  game/ai/combat/CombatBlackboard.inl:697
namespace ns_CombatBehaviorStaticBlackboardBase_AllocateBuffer_CombatBehaviorContextMovementRequest {
struct Obj {
    char m_pad_0[0x8];
    char m_arr[1];
};

extern "C" void memset_2(void*, int, int);
void CombatBehaviorStaticBlackboardBase_AllocateBuffer_CombatBehaviorContextMovementRequest(Obj* self, int auiSize) { memset_2(self->m_arr, 0, auiSize); }
}   // namespace ns_CombatBehaviorStaticBlackboardBase_AllocateBuffer_CombatBehaviorContextMovementRequest

// @f4 0x140885820  game/ai/combat/CombatBlackboard.h:124
namespace ns_CombatBlackboard_CheckFlag {

// src: reasoned name. What is tested against the mask.
struct CombatBlackboardFlag {
    char unk00[8];
    uint32_t uiFlag;  // 08
};

// src: reasoned name. Whether the thing has any of the record's mask bits.
bool CombatBlackboard_CheckFlag(const CombatBlackboard* record, const CombatBlackboardFlag* apFlag)
{
    if (apFlag && (apFlag->uiFlag & record->uiFlags) > 0) {
        return true;
    }
    return false;
}
}   // namespace ns_CombatBlackboard_CheckFlag

// @f4 0x140885840  game/ai/combat/CombatBehaviorMovementRequest.h:84
namespace ns_CombatMovementRequest_Clear {
// Does nothing (an empty override or callback).
void CombatMovementRequest_Clear()
{
}
}   // namespace ns_CombatMovementRequest_Clear

// @f4 0x140885850  game/ai/combat/CombatBehaviorMovementRequest.h:41
namespace ns_CombatBehaviorContextMovementRequest_ClearRequest {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x140885850 (declaration types; members are read and written at byte offsets)

struct Vol_10_uint32_t
{
    uint8_t pad0[0x10];
    uint32_t volatile f;
};

bool CombatBehaviorContextMovementRequest_ClearRequest(uint8_t* self)
{
    uint32_t v0;
    uint64_t t0;
    uint64_t t1;
    int32_t interlockedExchangeAdd;
    t0 = *(uint64_t*)(self);
    if ((t0 != (uint64_t)0)) {
        if (((((uint32_t)((int32_t)((Vol_10_uint32_t*)((uint8_t*)(uint8_t*)t0))->f >> (int8_t)0x1d) & 7) - 2) <= 1)) {
            v0 = ((uint32_t)((int32_t)*(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0x10) >> (int8_t)0x1d) & 7);
        } else {
            v0 = 3;
        }
        *(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0x10) = (*(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0x10) & 0x1fffffff);
        *(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0x10) = (*(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0x10) | (v0 << (uint8_t)0x1d));
        ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self)) + 0x38))(*(uint64_t*)(self));
    }
    t1 = *(uint64_t*)(self);
    if ((t1 != (uint64_t)0)) {
        *(uint64_t*)(self) = (uint64_t)0;
        interlockedExchangeAdd = _InterlockedExchangeAdd((long*)((uint8_t*)(uint8_t*)t1 + 0x8), -1);
        if ((((uint32_t)interlockedExchangeAdd - 1) == 0)) {
            ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t1) + 0x8))(t1);
        }
    }
    return false;
}
}   // namespace ns_CombatBehaviorContextMovementRequest_ClearRequest

// @f4 0x1408858d0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatMovementRequestFollowActor {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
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
class CombatMovementRequest : public CombatObjectBase {
public:
    CombatMovementRequest() : flags(0) {}
    virtual ~CombatMovementRequest();

    uint32_t flags;
};

// A combat movement request to follow an actor.  src: RTTI (vtable name); layout src: reasoned
class CombatMovementRequestFollowActor : public CombatMovementRequest {
public:
    CombatMovementRequestFollowActor()
    {
    }
    ~CombatMovementRequestFollowActor();

    NiPointer<void> actor;
    NiPointer<void> path;
    Counter state;
};

// Allocates and constructs a new CombatMovementRequestFollowActor.  src: modding community (Buffout 4 PDB)
template <>
CombatObjectBase* BSTDerivedCreator<CombatMovementRequestFollowActor, CombatObjectBase>::Create()
{
    void* memory = GetMemoryManager().Allocate(0x30, 0, false);  // sizeof(CombatMovementRequestFollowActor)
    return memory ? new (memory) CombatMovementRequestFollowActor : 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatMovementRequestFollowActor

// @f4 0x140885960  bssystem/bstcreatefactory.h:111
// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void BSTDerivedCreator_Destroy_CombatMovementRequestFollowActor(DeletableObject* object) const;
};

void ObjectDeleter::BSTDerivedCreator_Destroy_CombatMovementRequestFollowActor(DeletableObject* object) const
{
    delete object;
}

// @f4 0x140885980  game/ai/combat/CombatBehaviorContext.h:54
namespace ns_CombatBehaviorContext_CombatBehaviorContextMovementRequest_Enter {
// Does nothing (an empty override or callback).
void CombatBehaviorContext_CombatBehaviorContextMovementRequest_Enter()
{
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextMovementRequest_Enter

// @f4 0x140885990  game/ai/combat/CombatBehaviorTreeNode.inl:214
namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBlackboard {
// Stand-in for CombatBehaviorTreeCreateContextNodeBase (src: RTTI); its default constructor is CombatBehaviorTreeNode_ctor.
class CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor
{
public:
    CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor();
    virtual ~CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor();

    char pad08[0x28 - 0x8];
};


struct NodeContext
{
    char pad[0x148];
    int state;
};

CombatBlackboard* CombatBehaviorController_GetCurrentCombatBlackboard();
void CombatBehaviorThread_Descend_uint(NodeContext* ctx, int arg);
void CombatBehaviorThread_Ascend(NodeContext* ctx);

template <class Context, class Function, class Argument>
class CombatBehaviorMemberFunc1
{
public:
    Function function;
    Argument argument;
};

template <class Expression>
class CombatBehaviorTreeConditionalNode : public CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor
{
public:
    CombatBehaviorTreeConditionalNode(const Expression& expression, bool negate);
    virtual ~CombatBehaviorTreeConditionalNode();
    virtual void Slot1();
    virtual void Enter(NodeContext* ctx);

    Expression expression;   // 0x28
    bool negate;             // 0x38
};

typedef CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatBlackboard, bool (CombatBlackboard::*)(const CombatBlackboardFlag*) const, const CombatBlackboardFlag*> > FlagExpression;

template <>
void CombatBehaviorTreeConditionalNode<FlagExpression>::Enter(NodeContext* apThread)
{
    CombatBlackboard* bb = CombatBehaviorController_GetCurrentCombatBlackboard();
    if ((bb->*expression.expression.function)(expression.expression.argument)) {
        CombatBehaviorThread_Descend_uint(apThread, 0);
        return;
    }
    if (negate)
        apThread->state = 1;
    CombatBehaviorThread_Ascend(apThread);
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBlackboard

// @f4 0x140885ab0  game/ai/combat/CombatBehaviorTreeNode.inl:119
namespace ns_CombatBehaviorTreeNodeObject2_Enter_CombatBehaviorAcquireResource {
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
void CombatBehaviorAcquireResource_ctor_BSFixedString(unsigned __int64, void*, unsigned int, unsigned int);
void CombatBehaviorAcquireResource_Enter(unsigned __int64);

void CombatBehaviorTreeNodeObject2_Enter_CombatBehaviorAcquireResource(Object* apThis, CombatBehaviorThread* apThread)
{
	unsigned int v0 = apThread->Stack_uiSize + 0x18;
	CombatBehaviorStack_CheckBuffer(apThread, v0);
	unsigned int v1 = apThread->Stack_uiSize;
	apThread->Stack_uiSize = v0;
	unsigned __int64 v2 = (unsigned __int64)v1 + apThread->Stack_pBuffer;
	if ((v2))
	{
	CombatBehaviorAcquireResource_ctor_BSFixedString(v2, &apThis->k28, apThis->u30, 0);
	}
	CombatBehaviorAcquireResource_Enter((unsigned __int64)apThread->uiStackPosition + apThread->Stack_pBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObject2_Enter_CombatBehaviorAcquireResource

// @f4 0x140885b10  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorMovementRequest_Enter {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorMovementRequest_Enter(void* self);

struct CombatBehaviorThread {
    uint8_t* Stack_pBuffer;
    uint32_t Stack_uiBufferSize;
    uint32_t Stack_uiSize;
    uint8_t unk10[0x110];
    uint32_t uiStackPosition;
};

extern "C" void CombatBehaviorTreeNodeObject_CombatBehaviorMovementRequest_Enter(void* unused_rcx, CombatBehaviorThread* apThread)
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
    CombatBehaviorMovementRequest_Enter(tail);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorMovementRequest_Enter

// @f4 0x140885b60  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorWaitForMovementRequest_Enter {
struct Stream
{
    uint8_t* data;              // 0x00
    char pad08[4];
    uint32_t size;              // 0x0c
    char pad10[0x120 - 0x10];
    uint32_t headerOffset;      // 0x120
};

struct Chunk
{
    char pad00;
    char body[3];               // 0x01
    uint32_t type;              // 0x04
};

struct ThreadCtx
{
    char pad00[0x150];
    uint32_t flags;             // 0x150
};

extern __declspec(thread) ThreadCtx* CombatBehaviorController_pCurrentThread;

void CombatBehaviorStack_CheckBuffer(Stream* stream, uint32_t newSize);
void CombatBehaviorEventSink_ctor_CombatBehaviorWaitForMovementRequest(void* chunk) throw();

class CombatBehaviorWaitForMovementRequest;

template <class Behavior>
class CombatBehaviorTreeNodeObject
{
public:
    virtual void v0() {}
    virtual void v1() {}
    virtual void Enter(Stream* stream);
};

template <class Behavior>
void CombatBehaviorTreeNodeObject<Behavior>::Enter(Stream* apThread)
{
    uint32_t newSize = apThread->size + 8;
    CombatBehaviorStack_CheckBuffer(apThread, newSize);
    uint32_t oldSize = apThread->size;
    apThread->size = newSize;
    Chunk* chunk = (Chunk*)(apThread->data + oldSize);
    if (chunk)
    {
        CombatBehaviorEventSink_ctor_CombatBehaviorWaitForMovementRequest(chunk->body);
        chunk->type = 3;
    }
    *(uint32_t*)(apThread->data + apThread->headerOffset + 4) |= 4;
    CombatBehaviorController_pCurrentThread->flags |= 1;
}

template class CombatBehaviorTreeNodeObject<CombatBehaviorWaitForMovementRequest>;
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorWaitForMovementRequest_Enter

// @f4 0x140885c10  game/ai/combat/CombatBehaviorTreeNode.inl:332
namespace ns_CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorContextMovementRequest {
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

// The context CombatBehaviorContextMovementRequest behaviors run in.  src: RTTI
class CombatBehaviorContextMovementRequest {
public:
    // Nothing to do here for this context.  src: reasoned
    void Enter() {}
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
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMovementRequest>::EnterContext(CombatBehaviorThread* apThread, CombatBehaviorStack::ObjectPtr apContextPtr)
{
    apThread->stack.Push(apThread->context);
    CombatBehaviorStack::ObjectPtr newContext = { &apThread->stack, apThread->lastObjectOffset - 1 };
    apThread->context = newContext;
    void* node = apThread->activeNode;
    CombatBehaviorContextMovementRequest* context = apContextPtr.Get<CombatBehaviorContextMovementRequest>();
    context->Enter();
    if (node == apThread->activeNode) {
        context->Update();
        if (apThread->state != 1) {
            apThread->CombatBehaviorThread_Descend_uint(0);
        }
    }
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorContextMovementRequest

// @f4 0x140885c90  game/ai/combat/CombatBehaviorFlowControl.inl:329
namespace ns_CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorWaitForMovementRequest {
// src: reasoned name. A guard taken on the object's first word for the duration of a call (constructed by
// 0x1409b3c40, released by 0x1409b3c70).

void AutoSetCurrentCombatBehaviorThread_ctor(AutoSetCurrentCombatBehaviorThread* guard, void* target);  // takes the guard
void AutoSetCurrentCombatBehaviorThread_dtor(AutoSetCurrentCombatBehaviorThread* guard);                // releases the guard
void* CombatPtr_GetObjectA(void* owner);                          // the object to call
void CombatBehaviorWaitForMovementRequest_ProcessEvent(void* object, void* argument);                // the call made under the guard

// src: reasoned name. An owner whose first word is guarded during the call.
struct CombatPtr {
    void* pPointer;  // 00
};

// src: reasoned name (one instance of a guarded-call template). Takes the guard on the owner's target, makes the
// call on the owner's object with the argument, then releases the guard.
void CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorWaitForMovementRequest(CombatPtr* owner, void* arEvent)
{
    AutoSetCurrentCombatBehaviorThread guard;
    AutoSetCurrentCombatBehaviorThread_ctor(&guard, owner->pPointer);
    CombatBehaviorWaitForMovementRequest_ProcessEvent(CombatPtr_GetObjectA(owner), arEvent);
    AutoSetCurrentCombatBehaviorThread_dtor(&guard);
}
}   // namespace ns_CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorWaitForMovementRequest

// @f4 0x140885ce0  game/ai/combat/CombatBehaviorTreeNode.inl:297
namespace ns_CombatBehaviorTreeCreateContextNode_Exit_CombatBehaviorContextMovementRequest {

class CombatBehaviorContextMovementRequest
{
public:
    bool ClearRequest();
    ~CombatBehaviorContextMovementRequest();
};

template <class T>
class CombatStaticBlackboardMemberArray
{
public:
    char pad00[0x18];
    uint32_t uiSize;            // 0x18
};


template <class A, class B>
struct BSTTuple
{
    A first;
    B second;
};

class CombatBehaviorStack
{
public:
    template <class T>
    void Pop(T& arValue)
    {
        const T* p = (const T*)(pBuffer + (uint32_t)(uiSize - sizeof(T)));
        arValue = *p;
        uiSize -= sizeof(T);
    }

    template <class T>
    void Deallocate()
    {
        uint32_t size = ((BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<T, CombatBehaviorContextBase> > >::QInstance().uiSize + 3) & ~3u) + 8;
        ((T*)(pBuffer + (uiSize - size)))->~T();
        uiSize -= (size + 3) & ~3u;
    }

    unsigned char* pBuffer;     // 0x00
    uint32_t uiBufferSize;      // 0x08
    uint32_t uiSize;            // 0x0c
};

// BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>
struct LocalStackFrameArray
{
    typedef BSTTuple<const CombatBehaviorTreeNode*, unsigned int> Frame;

    Frame* GetData() const { return (uiCapacity & 0x80000000) ? (Frame*)&pHeap : pHeap; }

    uint32_t uiCapacity;        // 0x00 (flag 0x80000000: local storage)
    uint32_t pad04;
    Frame* pHeap;               // 0x08 (or the first local element)
};

class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        template <class T>
        T* Get() const
        {
            return (T*)(pThread->Stack.pBuffer + pThread->StackFrameArray.GetData()[uiFrame].second);
        }

        CombatBehaviorThread* pThread;  // 0x00
        uint32_t uiFrame;               // 0x08
    };

    CombatBehaviorStack Stack;                  // 0x000
    LocalStackFrameArray StackFrameArray;  // 0x010
    char pad020[0x128 - 0x20];
    ObjectPtr ContextPtr;                       // 0x128
};


template <class Context>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeCreateContextNodeBase
{
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

// src: PC_PDB_2019 0x140885ce0
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMovementRequest>::Exit(CombatBehaviorThread* apThread) const
{
    CombatBehaviorThread::ObjectPtr contextPtr;
    apThread->Stack.Pop(contextPtr);
    apThread->ContextPtr.Get<CombatBehaviorContextMovementRequest>()->ClearRequest();
    apThread->Stack.Deallocate<CombatBehaviorContextMovementRequest>();
    apThread->ContextPtr = contextPtr;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_Exit_CombatBehaviorContextMovementRequest

// @f4 0x140885d90  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireResource_Exit {
// src: reasoned name. A byte stack of fixed-size entries: the block, the byte offset past the top entry, and the
// offset of a marked entry.
struct CombatBehaviorThread {
    char* Stack_pBuffer;           // 000
    uint32_t Stack_uiBufferSize;       // 008
    uint32_t Stack_uiSize;         // 00C  byte offset past the top entry
    char pad010[0x110];   // 010
    uint32_t uiStackPosition;  // 120  byte offset of the marked entry
};

void CombatBehaviorAcquireResource_Exit(void* entry);  // called on the marked entry
void CombatBehaviorAcquireResource_dtor(void* entry);  // destroys one 0x18-byte entry

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Handles the marked
// entry, then destroys the top 0x18-byte entry and pops it.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireResource_Exit(void* owner, CombatBehaviorThread* apThread)
{
    CombatBehaviorAcquireResource_Exit(apThread->Stack_pBuffer + apThread->uiStackPosition);
    CombatBehaviorAcquireResource_dtor(apThread->Stack_pBuffer + (apThread->Stack_uiSize - 0x18));
    apThread->Stack_uiSize -= 0x18;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireResource_Exit

// @f4 0x140885dc0  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementRequest_Exit {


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
class CombatBehaviorMovementRequest {
public:
    // The data it keeps on the behavior stack (8 bytes).  src: reasoned
    struct Context {
        NiPointer<NiRefObject> object00;
    };

    // CombatBehaviorMovementRequest::Exit  // src: modding community (Buffout 4 PDB)
    void Exit();
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void Exit(CombatBehaviorThread* thread);
};

// Leaves the current T and pops its data.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorMovementRequest>::Exit(CombatBehaviorThread* apThread)
{
    apThread->GetObject<CombatBehaviorMovementRequest>()->Exit();
    CombatBehaviorStack& stack = apThread->stack;
    const uint32_t popped = (sizeof(CombatBehaviorMovementRequest::Context) + 3) & ~3u;
    CombatBehaviorMovementRequest::Context* context = reinterpret_cast<CombatBehaviorMovementRequest::Context*>(stack.buffer + (stack.size - popped));
    context->~Context();
    stack.size -= popped;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementRequest_Exit

// @f4 0x140885e00  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorWaitForMovementRequest {
// src: reasoned name. A byte stack of fixed-size entries: the block and the byte offset past the top entry.
struct CombatBehaviorThread {
    char* Stack_pBuffer;      // 00
    uint32_t Stack_uiBufferSize;  // 08
    uint32_t Stack_uiSize;    // 0C  byte offset past the top entry
};

void CombatBehaviorWaitForMovementRequest_scalar_deleting_dtor(void* entry, uint32_t unk);  // destroys one 0x8-byte entry

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Destroys the top 0x8-byte entry and pops it.
void CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorWaitForMovementRequest(void* owner, CombatBehaviorThread* apThread)
{
    CombatBehaviorWaitForMovementRequest_scalar_deleting_dtor(apThread->Stack_pBuffer + (apThread->Stack_uiSize - 0x8), 0);
    apThread->Stack_uiSize -= 0x8;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorWaitForMovementRequest

// @f4 0x140885e30  game/ai/combat/CombatBehaviorContext.inl:35
namespace ns_CombatBehaviorContext_CombatBehaviorContextMovementRequest_Fail {
struct ScrapStackEntry
{
    void* data;            // 00
    unsigned int offset;   // 08
    unsigned int pad0C;    // 0C
};

struct ScrapStackEntryArray
{
    unsigned int capacity;        // 00, high bit set while the entries are stored locally
    unsigned int pad04;           // 04
    union
    {
        ScrapStackEntry* heap;
        ScrapStackEntry local[16];
    } storage;                    // 08
    unsigned int size;            // 108

    ScrapStackEntry* GetData() { return (capacity & 0x80000000) ? storage.local : storage.heap; }
    ScrapStackEntry& operator[](unsigned int i) { return GetData()[i]; }
};

struct CombatBehaviorThread
{
    char* Stack_pBuffer;                   // 000
    unsigned long long unk08;     // 008
    ScrapStackEntryArray StackFrameArray; // 010
};

__declspec(thread) extern CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_SetFailed(CombatBehaviorThread* stack, bool flag);
void CombatBehaviorThread_Ascend(CombatBehaviorThread* stack);
void CombatBehaviorThread_Abort(CombatBehaviorThread* stack);

void CombatBehaviorContext_CombatBehaviorContextMovementRequest_Fail(void* address)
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
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextMovementRequest_Fail

// @f4 0x140885ea0  game/ai/combat/CombatBlackboard.inl:561
namespace ns_FindCombatBlackboardMember {
// src: reasoned name. An object with a pointer at +0x8.
struct CombatBlackboardMemberBase {
    char unk00[0x8];
    void* Name;  // 8
};

// src: reasoned name (one instance of a comparison template). Whether the object's pointer at +0x8 is the one
// the handle holds.
bool FindCombatBlackboardMember(const CombatBlackboardMemberBase* apMember, void* const* arName)
{
    return apMember->Name == *arName;
}
}   // namespace ns_FindCombatBlackboardMember

// @f4 0x140885eb0  game/ai/combat/CombatBlackboard.inl:568
namespace ns_CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorContextMovementRequest {
struct Entry;

struct EntryArray
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase base;
};

bool FindCombatBlackboardMember(Entry* entry, void* key);

Entry* CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorContextMovementRequest(EntryArray* array, void* arName)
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
}   // namespace ns_CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorContextMovementRequest

// @f4 0x140885f30  game/ai/combat/CombatBehavior.h:55

// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

void CombatBehaviorThread_SetFailed(ThreadState* state, bool flag);  // the first step
void CombatBehaviorThread_Ascend(ThreadState* state);  // the second step

// src: reasoned name (one instance of a template). Runs both steps on this thread's state object, the first with
// the flag.
void CombatBehaviorAccessors::Finish(bool flag)
{
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    CombatBehaviorThread_SetFailed(state, flag);
    CombatBehaviorThread_Ascend(state);
}


// @f4 0x140885fb0  game/ai/combat/CombatBehaviorTreeNode.h:231
namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBlackboard {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_CombatBlackboard;
extern unsigned char CombatBehaviorTreeConditionalNode_type_CombatBlackboard[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBlackboard();

void* CombatBehaviorTreeConditionalNode_GetClassType_CombatBlackboard()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_CombatBlackboard & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_CombatBlackboard = CombatBehaviorTreeConditionalNode_local_static_guard_CombatBlackboard | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_CombatBlackboard, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBlackboard);
    }
    return CombatBehaviorTreeConditionalNode_type_CombatBlackboard;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBlackboard

// @f4 0x140886010  game/ai/combat/CombatBehaviorTreeNode.h:199
namespace ns_CombatBehaviorTreeNodeEvaluateFunction_GetClassType_CombatBehaviorContextMovementRequest {
extern int CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_CombatBehaviorContextMovementRequest;
extern unsigned char CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextMovementRequest[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextMovementRequest();

void* CombatBehaviorTreeNodeEvaluateFunction_GetClassType_CombatBehaviorContextMovementRequest()
{
    if ((CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_CombatBehaviorContextMovementRequest & 1) == 0)
    {
        CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_CombatBehaviorContextMovementRequest = CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_CombatBehaviorContextMovementRequest | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextMovementRequest, "CombatBehaviorTreeNodeEvaluateFunction");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextMovementRequest);
    }
    return CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextMovementRequest;
}
}   // namespace ns_CombatBehaviorTreeNodeEvaluateFunction_GetClassType_CombatBehaviorContextMovementRequest

// @f4 0x140886070  game/ai/combat/CombatBehaviorTreeNode.h:92
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAcquireResource;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireResource[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireResource();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorAcquireResource()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAcquireResource & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAcquireResource = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAcquireResource | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireResource, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireResource);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireResource;
}

// @f4 0x1408860d0  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorMovementRequest {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorMovementRequest;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMovementRequest[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMovementRequest();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorMovementRequest()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorMovementRequest & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorMovementRequest = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorMovementRequest | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMovementRequest, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMovementRequest);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMovementRequest;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorMovementRequest

// @f4 0x140886130  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorWaitForMovementRequest {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorWaitForMovementRequest;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWaitForMovementRequest[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWaitForMovementRequest();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorWaitForMovementRequest()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorWaitForMovementRequest & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorWaitForMovementRequest = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorWaitForMovementRequest | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWaitForMovementRequest, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWaitForMovementRequest);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWaitForMovementRequest;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorWaitForMovementRequest

// @f4 0x140886190  game/ai/combat/CombatBehaviorMovementRequest.h:124
namespace ns_CombatMovementRequestFollowActor_GetClassType {
extern uint32_t CombatMovementRequestFollowActor_GetClassType_local_static_guard;
extern const char str_CombatMovementRequestFollowActor[];
extern uint32_t CombatMovementRequestFollowActor_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatMovementRequestFollowActor_GetClassType()
{
    if ((CombatMovementRequestFollowActor_GetClassType_local_static_guard & 1) == 0) {
        CombatMovementRequestFollowActor_GetClassType_local_static_guard |= 1;
        CombatMovementRequestFollowActor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatMovementRequestFollowActor);
    }
    return CombatMovementRequestFollowActor_GetClassType_uiclassType;
}
}   // namespace ns_CombatMovementRequestFollowActor_GetClassType

// @f4 0x140886270  game/ai/combat/CombatBehaviorContext.inl:16
namespace ns_CombatBehaviorContextChild_GetContext_CombatBehaviorContextMovementRequest {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

// src: reasoned name. One entry of a script frame: the data offset at +8.
struct ScriptFrameEntry {
    uint32_t unk00;   // 00
    uint32_t unk04;   // 04
    uint32_t offset;  // 08
    uint32_t unk0C;   // 0C
};

// src: reasoned name. A script frame: its data block, then a small array of entries (inline when the top bit of
// the capacity word is set).
struct ScriptFrame {
    char* data;                  // 00
    char unk08[8];               // 08
    uint32_t capacityAndFlag;    // 10
    uint32_t pad14;              // 14
    union {
        ScriptFrameEntry* heapEntries;    // 18
        ScriptFrameEntry inlineEntries[1];  // 18
    };
};

// src: reasoned name. The part of the state object that tracks the current frame and entry.
struct ThreadStateFrame {
    char unk000[0x128];
    ScriptFrame* frame;   // 128
    uint64_t index;       // 130
};

// src: reasoned name (one instance of a template). The address of the current entry's data in the current frame.
char* CombatBehaviorContextChild_GetContext_CombatBehaviorContextMovementRequest()
{
    ThreadStateFrame* state = reinterpret_cast<ThreadStateFrame*>(CombatBehaviorController_pCurrentThread);
    ScriptFrame* frame = state->frame;
    uint64_t index = state->index;
    ScriptFrameEntry* entries = (frame->capacityAndFlag & 0x80000000) ? frame->inlineEntries : frame->heapEntries;
    return frame->data + entries[static_cast<uint32_t>(index)].offset;
}
}   // namespace ns_CombatBehaviorContextChild_GetContext_CombatBehaviorContextMovementRequest

// @f4 0x1408862c0  game/ai/combat/CombatBlackboard.inl:733
namespace ns_CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorContextMovementRequest {
struct Object
{
    uint8_t pad0[0x18];
    int field;
};

Object* BSTSingletonImplicit_QInstance_CombatBehaviorContextMovementRequest();

int CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorContextMovementRequest()
{
    Object* obj = BSTSingletonImplicit_QInstance_CombatBehaviorContextMovementRequest();
    return obj->field;
}
}   // namespace ns_CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorContextMovementRequest

// @f4 0x1408862e0  game/ai/combat/CombatBehaviorContext.inl:67
namespace ns_CombatBehaviorContext_GetObjectExtraSize_CombatBehaviorContextMovementRequest {
class SizedSource;

// src: reasoned name. A description whose 32-bit size is at +0x18.
struct SizedInfo {
    char unk00[0x18];
    uint32_t size;  // 18
};

SizedInfo* BSTSingletonImplicit_QInstance_CombatBehaviorContextMovementRequest(SizedSource* source);  // the description of the source

// src: reasoned name (one instance of a size getter template). Returns the source's size rounded up to a multiple
// of 4.
uint32_t CombatBehaviorContext_GetObjectExtraSize_CombatBehaviorContextMovementRequest(SizedSource* source)
{
    return (BSTSingletonImplicit_QInstance_CombatBehaviorContextMovementRequest(source)->size + 3) & ~3u;
}
}   // namespace ns_CombatBehaviorContext_GetObjectExtraSize_CombatBehaviorContextMovementRequest

// @f4 0x140886300  game/ai/combat/CombatBehaviorTreeNode.h:230
namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBlackboard {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_CombatBlackboard;
extern unsigned char CombatBehaviorTreeConditionalNode_type_CombatBlackboard[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBlackboard();

void* CombatBehaviorTreeConditionalNode_GetType_CombatBlackboard()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_CombatBlackboard & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_CombatBlackboard = CombatBehaviorTreeConditionalNode_local_static_guard_CombatBlackboard | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_CombatBlackboard, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBlackboard);
    }
    return CombatBehaviorTreeConditionalNode_type_CombatBlackboard;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBlackboard

// @f4 0x140886360  game/ai/combat/CombatBehaviorTreeNode.h:198
namespace ns_CombatBehaviorTreeNodeEvaluateFunction_GetType_CombatBehaviorContextMovementRequest {
extern int CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_CombatBehaviorContextMovementRequest;
extern unsigned char CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextMovementRequest[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextMovementRequest();

void* CombatBehaviorTreeNodeEvaluateFunction_GetType_CombatBehaviorContextMovementRequest()
{
    if ((CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_CombatBehaviorContextMovementRequest & 1) == 0)
    {
        CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_CombatBehaviorContextMovementRequest = CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_CombatBehaviorContextMovementRequest | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextMovementRequest, "CombatBehaviorTreeNodeEvaluateFunction");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextMovementRequest);
    }
    return CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextMovementRequest;
}
}   // namespace ns_CombatBehaviorTreeNodeEvaluateFunction_GetType_CombatBehaviorContextMovementRequest

// @f4 0x1408863c0  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireResource_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAcquireResource;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireResource[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireResource();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireResource_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAcquireResource & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAcquireResource = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAcquireResource | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireResource, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireResource);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireResource;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireResource_GetType

// @f4 0x140886420  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementRequest_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorMovementRequest;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMovementRequest[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMovementRequest();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementRequest_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorMovementRequest & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorMovementRequest = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorMovementRequest | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMovementRequest, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMovementRequest);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMovementRequest;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementRequest_GetType

// @f4 0x140886480  game/ai/combat/CombatBehaviorTreeNode.h:91
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorWaitForMovementRequest;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWaitForMovementRequest[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWaitForMovementRequest();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorWaitForMovementRequest()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorWaitForMovementRequest & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorWaitForMovementRequest = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorWaitForMovementRequest | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWaitForMovementRequest, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWaitForMovementRequest);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWaitForMovementRequest;
}

// @f4 0x1408865f0  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireResource_LoadGame {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorAcquireResource_ctor_CombatBehaviorResource(void* ptr);
extern "C" void CombatBehaviorAcquireResource_LoadGame(void* ptr, void* src);

struct Target {
    uint8_t* base;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t offset120;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireResource_LoadGame(Target* self, Target* apThread, void* apLoadGameBuffer)
{
    uint32_t newSize = apThread->size + 0x18;
    CombatBehaviorStack_CheckBuffer(apThread, newSize);
    uint32_t oldSize = apThread->size;
    apThread->size = newSize;
    void* dst = apThread->base + oldSize;
    if (dst != nullptr) {
        CombatBehaviorAcquireResource_ctor_CombatBehaviorResource(dst);
    }
    void* dst2 = apThread->base + apThread->offset120;
    CombatBehaviorAcquireResource_LoadGame(dst2, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireResource_LoadGame

// @f4 0x140886700  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorWaitForMovementRequest {
void CombatBehaviorStack_CheckBuffer(void* object, int value);
void CombatBehaviorEventSink_ctor_CombatBehaviorWaitForMovementRequest(uint8_t* field);
void CombatFlagsT_int_LoadGame(void* destination, void* source);

struct Element
{
    uint8_t unknown000;
    uint8_t unknown001;
    uint8_t unknown002[2];
    uint32_t unknown004;
};

struct CombatBehaviorThread
{
    uint8_t* Stack_pBuffer;
    uint8_t unknown008[4];
    uint32_t Stack_uiSize;
    uint8_t unknown010[0x110];
    uint32_t uiStackPosition;
};

void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorWaitForMovementRequest(void* context, CombatBehaviorThread* apThread, void* apLoadGameBuffer)
{
    uint32_t nextOffset = apThread->Stack_uiSize + 8;
    CombatBehaviorStack_CheckBuffer(apThread, nextOffset);
    uint32_t currentOffset = apThread->Stack_uiSize;
    apThread->Stack_uiSize = nextOffset;
    Element* element = (Element*)(apThread->Stack_pBuffer + currentOffset);
    if (element != nullptr)
    {
        CombatBehaviorEventSink_ctor_CombatBehaviorWaitForMovementRequest(&element->unknown001);
        element->unknown004 = 3;
    }
    CombatFlagsT_int_LoadGame(apThread->Stack_pBuffer + apThread->uiStackPosition + 4, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorWaitForMovementRequest

// @f4 0x140886780  game/ai/combat/CombatBlackboard.inl:644
namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorContextMovementRequest {
// addr: 0x140886780
// src: reasoned name

extern "C" {
void* BSTSingletonImplicit_QInstance_CombatBehaviorContextMovementRequest(void*);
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
    void CombatStaticBlackboard_LoadGame_CombatBehaviorContextMovementRequest(void* arg2);
};

void Context::CombatStaticBlackboard_LoadGame_CombatBehaviorContextMovementRequest(void* apLoadGameBuffer)
{
    void* arg1 = this;
    uint64_t memberName;
    ShapeList* list = (ShapeList*)BSTSingletonImplicit_QInstance_CombatBehaviorContextMovementRequest(arg1);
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
}   // namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorContextMovementRequest

// @f4 0x140886900  bscore/bstsingleton.h:412
namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorContextMovementRequest {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSTSingletonImplicit_instance_CombatBehaviorContextMovementRequest();

// BSTArray<T> with the heap allocator.  src: shared header layout
struct SingletonArray {
    SingletonArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// one-time initialization state: 0 = not started, 1 = in progress, 2 = done; shared between threads.  src: reasoned
extern volatile long BSTSingletonImplicit_initBarrier_CombatBehaviorContextMovementRequest;
extern uint32_t BSTSingletonImplicit_local_static_guard_CombatBehaviorContextMovementRequest;
extern SingletonArray BSTSingletonImplicit_instance_CombatBehaviorContextMovementRequest;

// src: reasoned name (thread-safe accessor of a function-static BSTArray singleton)
SingletonArray* GetSingletonArray()
{
    long state = BSTSingletonImplicit_initBarrier_CombatBehaviorContextMovementRequest;
    if (state != 2) {
        state = _InterlockedCompareExchange(&BSTSingletonImplicit_initBarrier_CombatBehaviorContextMovementRequest, 1, 0);
        if (state == 1) {
            uint32_t spins = 0;
            do {
                Sleep(spins < 10000 ? (++spins, 0) : 1);
                state = BSTSingletonImplicit_initBarrier_CombatBehaviorContextMovementRequest;
            } while (state == 1);
        }
    }
    if (!(BSTSingletonImplicit_local_static_guard_CombatBehaviorContextMovementRequest & 1)) {
        BSTSingletonImplicit_local_static_guard_CombatBehaviorContextMovementRequest |= 1;
        BSTSingletonImplicit_instance_CombatBehaviorContextMovementRequest.SingletonArray::SingletonArray();
        atexit_atonexit(atexit_BSTSingletonImplicit_instance_CombatBehaviorContextMovementRequest);
    }
    if (state == 0) {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_CombatBehaviorContextMovementRequest = 2;
    }
    return &BSTSingletonImplicit_instance_CombatBehaviorContextMovementRequest;
}
}   // namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorContextMovementRequest

// @f4 0x140886a40  game/ai/combat/CombatBehaviorTreeNode.inl:357
namespace ns_CombatBehaviorTreeCreateContextNode_SaveGame_CombatBehaviorContextMovementRequest {
// src: reasoned name. A byte stack of fixed-size entries: the block, the byte offset past the top entry, and the
// offset of a marked entry.
struct CombatBehaviorThread {
    char* Stack_pBuffer;           // 000
    uint32_t Stack_uiBufferSize;       // 008
    uint32_t Stack_uiSize;         // 00C  byte offset past the top entry
    char pad010[0x110];   // 010
    uint32_t uiStackPosition;  // 120  byte offset of the marked entry
};

void CombatStaticBlackboard_SaveGame_CombatBehaviorContextMovementRequest(void* entry, void* argument);  // works on the entry
void CombatObjectT_Save_CombatSharedObject(void* argument, void* value);  // the follow-up

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Works on the marked
// entry with the argument, then passes the argument and the entry's first word to 0x14108bd10.
void CombatBehaviorTreeCreateContextNode_SaveGame_CombatBehaviorContextMovementRequest(void* owner, CombatBehaviorThread* apThread, void* apSaveGameBuffer)
{
    void** entry = reinterpret_cast<void**>(apThread->Stack_pBuffer + apThread->uiStackPosition);
    CombatStaticBlackboard_SaveGame_CombatBehaviorContextMovementRequest(entry, apSaveGameBuffer);
    CombatObjectT_Save_CombatSharedObject(apSaveGameBuffer, *entry);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_SaveGame_CombatBehaviorContextMovementRequest

// @f4 0x140886a80  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireResource_SaveGame {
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
void CombatBehaviorAcquireResource_SaveGame(void* element, void* arg);

// Resolves the source's element and forwards it.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireResource_SaveGame(void* unused, CombatBehaviorThread* apThread, void* apSaveGameBuffer)
{
    CombatBehaviorAcquireResource_SaveGame(static_cast<char*>(apThread->Stack_pBuffer) + apThread->uiStackPosition, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireResource_SaveGame

// @f4 0x140886aa0  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementRequest_SaveGame {
void CombatObjectT_Save_CombatSharedObject(void* apA, void* apB);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementRequest_SaveGame(void* apUnused, char* apThread, void* apSaveGameBuffer)
{
	CombatObjectT_Save_CombatSharedObject(apSaveGameBuffer, *reinterpret_cast<void**>(*reinterpret_cast<char**>(apThread) + *reinterpret_cast<unsigned int*>(apThread + 0x120)));
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementRequest_SaveGame

// @f4 0x140886ac0  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorWaitForMovementRequest {
// src: reasoned name. A byte stack of fixed-size entries: the block, the byte offset past the top entry, and the
// offset of a marked entry.
struct CombatBehaviorThread {
    char* Stack_pBuffer;           // 000
    uint32_t Stack_uiBufferSize;       // 008
    uint32_t Stack_uiSize;         // 00C  byte offset past the top entry
    char pad010[0x110];   // 010
    uint32_t uiStackPosition;  // 120  byte offset of the marked entry
};

void CombatFlagsT_int_SaveGame(void* entry, void* argument);  // works on the entry with the argument

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Passes the 4 bytes
// after the marked entry's start and the argument to 0x1408ab100.
void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorWaitForMovementRequest(void* owner, CombatBehaviorThread* apThread, void* apSaveGameBuffer)
{
    CombatFlagsT_int_SaveGame(apThread->Stack_pBuffer + (static_cast<uint64_t>(apThread->uiStackPosition) + 4), apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorWaitForMovementRequest

// @f4 0x140886ae0  game/ai/combat/CombatBehaviorFlowControl.inl:405
namespace ns_CombatBehaviorWaitForEventBase_SaveGame_CombatBehaviorWaitForMovementRequest {
struct Object;

struct Object
{
    uint8_t pad0[0x4];
    unsigned char m4; // +0x4
};

void CombatFlagsT_int_SaveGame(void*);

void CombatBehaviorWaitForEventBase_SaveGame_CombatBehaviorWaitForMovementRequest(Object* apArg1)
{
    CombatFlagsT_int_SaveGame(&apArg1->m4);
}
}   // namespace ns_CombatBehaviorWaitForEventBase_SaveGame_CombatBehaviorWaitForMovementRequest

// @f4 0x140886af0  game/ai/combat/CombatBlackboard.inl:623
namespace ns_CombatStaticBlackboard_SaveGame_CombatBehaviorContextMovementRequest {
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

EntryList* BSTSingletonImplicit_QInstance_CombatBehaviorContextMovementRequest(Owner* owner);
void* BSFixedString_QString(void* object);
void BGSSaveGameBuffer_SaveString(BGSSaveGameBuffer* stream, void* value, int flag);
uint32_t BGSSaveGameBuffer_StartVariableSizedValue(BGSSaveGameBuffer* stream);
void BGSSaveGameBuffer_SaveVariableSizedValue(BGSSaveGameBuffer* stream, uint32_t count);
void BGSSaveGameBuffer_SaveVariableSizedValue_2(BGSSaveGameBuffer* stream, uint32_t size, uint32_t mark);

// Writes every entry of the owner's list to a stream, bracketed by its element count.
void CombatStaticBlackboard_SaveGame_CombatBehaviorContextMovementRequest(Owner* owner, BGSSaveGameBuffer* apSaveGameBuffer)
{
    EntryList* list = BSTSingletonImplicit_QInstance_CombatBehaviorContextMovementRequest(owner);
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
}   // namespace ns_CombatStaticBlackboard_SaveGame_CombatBehaviorContextMovementRequest

// @f4 0x140886c00  game/ai/combat/CombatBehaviorMovementRequest.h:82
namespace ns_CombatMovementRequest_Start {
// Does nothing (an empty override or callback).
void CombatMovementRequest_Start()
{
}
}   // namespace ns_CombatMovementRequest_Start

// @f4 0x140886c10  game/ai/combat/CombatBehaviorContext.h:55
namespace ns_CombatBehaviorContext_CombatBehaviorContextMovementRequest_Update {
// Does nothing (an empty override or callback).
void CombatBehaviorContext_CombatBehaviorContextMovementRequest_Update()
{
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextMovementRequest_Update

// @f4 0x140886c20  game/ai/combat/CombatBehaviorTreeNode.inl:181
namespace ns_CombatBehaviorTreeNodeEvaluateFunction_Update_CombatBehaviorContextMovementRequest {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// src: PC_PDB_2019 0x140886c20
// CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextFlee,
// bool (CombatBehaviorContextFlee::*)() const> > >::Update

// The game keeps the active behavior context holder in a thread-local pointer (its .tls offset is 0x8f0).
extern "C" __declspec(thread) void* CombatBehaviorController_pCurrentThread_global;


// One entry of the context table: the low dword pair is unused here, the offset at +8 locates the context.
struct ContextEntry {
    uint64_t unk00;
    uint32_t offset;
    uint32_t unk0C;
};

// The context table: a base address the entry offsets are relative to, a flag word and the entry storage, which is
// either inline at +0x18 or a heap block whose pointer sits there.
struct ContextTable {
    uint8_t* base;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t flags;
    uint32_t unk14;
    union {
        ContextEntry* pHeap;
        ContextEntry inlineEntries[1];
    };
};

// The thread-local holder: the table pointer and the index of the context in use.
struct ContextHolder {
    uint8_t unk00[0x128];
    ContextTable* pTable;
    uint32_t index;
};

// The stored evaluation target of the expression.
template <class TContext, class TFunc>
class CombatBehaviorMemberFunc {
public:
    bool Evaluate(TContext* apContext) const { return (apContext->*pFunc)(); }

    TFunc pFunc;
};

// The expression wrapping the member function call.
template <class TMemberFunc>
class CombatBehaviorExpression {
public:
    template <class TContext>
    bool Evaluate(TContext* apContext) const { return m_MemberFunc.Evaluate(apContext); }

    TMemberFunc m_MemberFunc;
};


template <class TExpression>
class CombatBehaviorTreeNodeEvaluateFunction : public CombatBehaviorTreeNode {
public:
    virtual void Update(CombatBehaviorThread* apThread) const;

    TExpression Expression;
};

template <class TExpression>
void CombatBehaviorTreeNodeEvaluateFunction<TExpression>::Update(CombatBehaviorThread* apThread) const
{
    const CombatBehaviorTreeNode* pCurrentNode = apThread->pCurrentNode;
    ContextHolder* pHolder = static_cast<ContextHolder*>(CombatBehaviorController_pCurrentThread_global);
    uint32_t uiIndex = pHolder->index;
    ContextTable* pTable = pHolder->pTable;
    ContextEntry* pEntries = (pTable->flags & 0x80000000u) ? pTable->inlineEntries : pTable->pHeap;
    CombatBehaviorContextFlee* pContext = reinterpret_cast<CombatBehaviorContextFlee*>(pTable->base + pEntries[uiIndex].offset);
    if (!Expression.Evaluate(pContext))
        apThread->eStatus = 1;
    if (pCurrentNode == apThread->pCurrentNode)
        apThread->Ascend();
}

template class CombatBehaviorTreeNodeEvaluateFunction<
    CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextFlee, bool (CombatBehaviorContextFlee::*)() const> > >;
}   // namespace ns_CombatBehaviorTreeNodeEvaluateFunction_Update_CombatBehaviorContextMovementRequest

// @f4 0x140886cb0  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireResource_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorAcquireResource_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireResource_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireResource_Update(BehaviorThread* apThread)
{
    CombatBehaviorAcquireResource_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireResource_Update

// @f4 0x140886cc0  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementRequest_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorMovementRequest_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementRequest_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementRequest_Update(BehaviorThread* apThread)
{
    CombatBehaviorMovementRequest_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementRequest_Update

// @f4 0x140886cd0  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorWaitForMovementRequest {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorWaitForEventBase_Update_CombatBehaviorWaitForMovementRequest(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorWaitForMovementRequest(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorWaitForMovementRequest(BehaviorThread* apThread)
{
    CombatBehaviorWaitForEventBase_Update_CombatBehaviorWaitForMovementRequest(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorWaitForMovementRequest

// @f4 0x140886ce0  game/ai/combat/CombatBehaviorFlowControl.inl:368
namespace ns_CombatBehaviorWaitForEventBase_Update_CombatBehaviorWaitForMovementRequest {
class CombatMovementRequestEvent;
class CombatBehaviorWaitForMovementRequest;

class CombatBehaviorThread {
public:
    uint8_t unk00[0x148];
    int iStatus;
    uint32_t eState;
    uint32_t uiFlags;
    bool GetAscendingUpdate() const;
    void Ascend();
    void Descend(unsigned int);
    void SetFailed(bool);
    bool IsSucceeded() const { return iStatus == 1; }
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

template <class T>
class CombatFlagsT {
public:
    T flags;
    bool Get0() const { return (flags & 1) != 0; }
    bool Get1() const { return ((flags >> 1) & 1) != 0; }
};

template <class E>
class CombatBehaviorWaitForEvent;

template <class T, class E>
class CombatBehaviorWaitForEventBase : public CombatBehaviorBranch {
public:
    CombatFlagsT<unsigned int> Flags;
    void Update();
};

// src: PC_PDB_2019 0x140886ce0
template <class T, class E>
void CombatBehaviorWaitForEventBase<T, E>::Update()
{
    CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
    if (pThread->GetAscendingUpdate()) {
        const bool bSucc = CombatBehaviorController_pCurrentThread->IsSucceeded(); if ((bSucc && Flags.Get1()) || (!bSucc && Flags.Get0())) {
            CombatBehaviorController_pCurrentThread->SetFailed(false);
            Flags.flags |= 4;
            pThread->uiFlags |= 1;
        } else {
            CombatBehaviorController_pCurrentThread->Ascend();
        }
    } else {
        CombatBehaviorController_pCurrentThread->Descend(0);
    }
}

template void CombatBehaviorWaitForEventBase<CombatBehaviorWaitForMovementRequest, CombatMovementRequestEvent>::Update();
}   // namespace ns_CombatBehaviorWaitForEventBase_Update_CombatBehaviorWaitForMovementRequest

// @f4 0x140886d90  game/ai/combat/CombatBehaviorMovementRequest.h:83
// Does nothing (an empty override or callback).
void CombatMovementRequest_Update()
{
}

// @f4 0x140886da0  game/ai/combat/CombatBehaviorTreeNode.inl:271
namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorContextMovementRequest {
extern __declspec(thread) void* volatile CombatBehaviorController_pCurrentThread;
void CreateContextNode_MovementRequest_SyncThreadSlot() { CombatBehaviorController_pCurrentThread = CombatBehaviorController_pCurrentThread; }
}   // namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorContextMovementRequest

// @f4 0x140886dd0  game/ai/combat/CombatBehaviorTreeNode.inl:231
namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBlackboard {

// src: reasoned name (one instance of a filter functor template). Whether the record's state is 1; the functor
// itself is unused.
struct StateIsOneFilter {
    bool CombatBehaviorTreeConditionalNode_Validate_CombatBlackboard(const CombatBehaviorTreeNode* record) const;
};

bool StateIsOneFilter::CombatBehaviorTreeConditionalNode_Validate_CombatBlackboard(const CombatBehaviorTreeNode* apNode) const
{
    return apNode->uiChildCount == 1;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBlackboard

// @f4 0x140886de0  game/ai/combat/CombatBehaviorTreeNode.inl:319
namespace ns_CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorContextMovementRequest {

// src: reasoned name (one instance of a filter functor template). Whether the record's state is 1; the functor
// itself is unused.
struct StateIsOneFilter {
    bool CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorContextMovementRequest(const CombatBehaviorTreeNode* record) const;
};

bool StateIsOneFilter::CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorContextMovementRequest(const CombatBehaviorTreeNode* apNode) const
{
    return apNode->uiChildCount == 1;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorContextMovementRequest

// @f4 0x140886df0  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireResource_Validate {
extern void CombatBehaviorBranch_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireResource_Validate(void*, void* apNode)
{
    CombatBehaviorBranch_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireResource_Validate

// @f4 0x140886e00  game/ai/combat/CombatBehaviorTreeNode.h:89
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementRequest_Validate(void*, void* value)
{
    CombatBehaviorAction_Validate(value);
}

// @f4 0x140886e10  game/ai/combat/CombatBehaviorTreeNode.h:89
extern void CombatBehaviorBranch_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorWaitForMovementRequest(void*, void* value)
{
    CombatBehaviorBranch_Validate(value);
}

// @f4 0x142a71360  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMovementRequest {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMovementRequest();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMovementRequest() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMovementRequest);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMovementRequest

// @f4 0x142a71390  bsmain/bspointerhandlemanager.h:614
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorMovementRequest {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorMovementRequest()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorMovementRequest

// @f4 0x142a713a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorMovementRequest {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorMovementRequest();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorMovementRequest()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorMovementRequest);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorMovementRequest

// @f4 0x142a713b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorMovementRequest {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorMovementRequest();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorMovementRequest()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorMovementRequest);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorMovementRequest

// @f4 0x142a713c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorMovementRequest {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorMovementRequest();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorMovementRequest()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorMovementRequest);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorMovementRequest

// @f4 0x142a713d0  game/ai/combat/CombatEvent.inl:23
namespace ns_init_CombatEventT_CombatMovementRequestEvent_uiEventID_CombatBehaviorMovementRequest {
extern uint32_t CombatEvent_GenerateEventID_uiEventTypeCounter;
extern uint32_t CombatEventT_CombatMovementRequestEvent_uiEventID;

void init_CombatEventT_CombatMovementRequestEvent_uiEventID_CombatBehaviorMovementRequest()
{
    uint32_t value = CombatEvent_GenerateEventID_uiEventTypeCounter;
    CombatEventT_CombatMovementRequestEvent_uiEventID = value;
    CombatEvent_GenerateEventID_uiEventTypeCounter = value + 1;
}
}   // namespace ns_init_CombatEventT_CombatMovementRequestEvent_uiEventID_CombatBehaviorMovementRequest

// @f4 0x142a713f0  game/ai/combat/CombatBehaviorMovementRequest.cpp:21
namespace ns_init_CombatBlackboardDisableMovementRequestFlag {
extern unsigned char CombatBlackboardDisableMovementRequestFlag[];
void CombatBlackboardFlag_ctor(void*, const char*, int);
void atexit_atonexit(void (*)());
void atexit_CombatBlackboardDisableMovementRequestFlag();

void init_CombatBlackboardDisableMovementRequestFlag()
{
    CombatBlackboardFlag_ctor(CombatBlackboardDisableMovementRequestFlag, "Disable Movement Request", 3);
    atexit_atonexit(atexit_CombatBlackboardDisableMovementRequestFlag);
}
}   // namespace ns_init_CombatBlackboardDisableMovementRequestFlag

// @f4 0x142a71420  bscore/bscoremath.h:47
extern float DEG_1_CombatBehaviorMovementRequest;
extern float real_41700000;
extern float DEG_15_CombatBehaviorMovementRequest;

void init_DEG_15_CombatBehaviorMovementRequest()
{
	DEG_15_CombatBehaviorMovementRequest = real_41700000 * DEG_1_CombatBehaviorMovementRequest;
}

// @f4 0x142a71440  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CombatBehaviorMovementRequest {
extern float DEG_TO_RAD_CombatBehaviorMovementRequest;
extern float DEG_1_CombatBehaviorMovementRequest;

void init_DEG_1_CombatBehaviorMovementRequest()
{
    DEG_1_CombatBehaviorMovementRequest = DEG_TO_RAD_CombatBehaviorMovementRequest;
}
}   // namespace ns_init_DEG_1_CombatBehaviorMovementRequest

// @f4 0x142a71460  bsanimation/BSSubGraphDataTypes.h:71
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorMovementRequest {
extern unsigned char EmptyIdentifierSC_CombatBehaviorMovementRequest[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorMovementRequest()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatBehaviorMovementRequest, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorMovementRequest

// @f4 0x142a71470  game/ai/combat/CombatBehaviorMovementRequest.cpp:55
namespace ns_init_MovementRequestTree {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeMovementRequest {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeMovementRequest MovementRequestTree;
// vtable of CombatBehaviorTreeMovementRequest (src: RTTI)
extern const void* const CombatBehaviorTreeMovementRequest_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void atexit_MovementRequestTree();
int atexit_atonexit(void (*func)());

// src: RTTI + STRING "MovementRequest": dynamic initializer of the global CombatBehaviorTreeMovementRequest
void InitCombatBehaviorTreeMovementRequest()
{
    CombatBehaviorTree_ctor(&MovementRequestTree, "MovementRequest");
    MovementRequestTree.vtable = CombatBehaviorTreeMovementRequest_vftable;
    atexit_atonexit(atexit_MovementRequestTree);
}
}   // namespace ns_init_MovementRequestTree

// @f4 0x142a714b0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorMovementRequest {
extern float fHk2BSScaleSC_CombatBehaviorMovementRequest;
extern float fBS2HkScaleSC_CombatBehaviorMovementRequest;

float init_bhkConvert_fBS2HkScaleSC_CombatBehaviorMovementRequest()
{
    fBS2HkScaleSC_CombatBehaviorMovementRequest = 1.0f / fHk2BSScaleSC_CombatBehaviorMovementRequest;
    return 1.0f / fHk2BSScaleSC_CombatBehaviorMovementRequest;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorMovementRequest

// @f4 0x142a714d0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorMovementRequest {
extern float DEG_15_CombatBehaviorMovementRequest;
extern float fMaxAngleToConsiderForwardC_CombatBehaviorMovementRequest;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorMovementRequest()
{
    fMaxAngleToConsiderForwardC_CombatBehaviorMovementRequest = DEG_15_CombatBehaviorMovementRequest;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorMovementRequest

// @f4 0x142a714f0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorMovementRequest {
extern float DEG_1_CombatBehaviorMovementRequest;
extern float fSmallAngleS_CombatBehaviorMovementRequest;

void init_Movement_Constants_fSmallAngleS_CombatBehaviorMovementRequest()
{
    fSmallAngleS_CombatBehaviorMovementRequest = DEG_1_CombatBehaviorMovementRequest;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorMovementRequest

// @f4 0x142a71510  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorMovementRequest {
extern float DEG_1_CombatBehaviorMovementRequest;
extern float fSmallAngleSpeedS_CombatBehaviorMovementRequest;

void init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorMovementRequest()
{
    fSmallAngleSpeedS_CombatBehaviorMovementRequest = DEG_1_CombatBehaviorMovementRequest;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorMovementRequest

// @f4 0x142a71530  game/ai/combat/CombatBehaviorMovementRequest.cpp:22
namespace ns_init_registerCombatMovementRequestFollowActor {
extern unsigned char registerCombatMovementRequestFollowActor[];
void AutoRegisterCombatObject_CombatMovementRequestFollowActor_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_registerCombatMovementRequestFollowActor();

void init_registerCombatMovementRequestFollowActor()
{
    AutoRegisterCombatObject_CombatMovementRequestFollowActor_ctor(registerCombatMovementRequestFollowActor);
    atexit_atonexit(atexit_registerCombatMovementRequestFollowActor);
}
}   // namespace ns_init_registerCombatMovementRequestFollowActor

// @f4 0x142a71550  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_CombatBehaviorMovementRequest;
extern float vBS2HkScaleSC_CombatBehaviorMovementRequest;
extern float vBS2HkScaleSC_m128_f32_1_CombatBehaviorMovementRequest;
extern float vBS2HkScaleSC_m128_f32_2_CombatBehaviorMovementRequest;

void init_bhkConvert_vBS2HkScaleSC_CombatBehaviorMovementRequest()
{
	vBS2HkScaleSC_CombatBehaviorMovementRequest = fBS2HkScaleSC_CombatBehaviorMovementRequest;
	vBS2HkScaleSC_m128_f32_1_CombatBehaviorMovementRequest = fBS2HkScaleSC_CombatBehaviorMovementRequest;
	vBS2HkScaleSC_m128_f32_2_CombatBehaviorMovementRequest = fBS2HkScaleSC_CombatBehaviorMovementRequest;
}

// @f4 0x142a71580  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorMovementRequest {
extern float fHk2BSScaleSC_CombatBehaviorMovementRequest;
extern float vHk2BSScaleSC_CombatBehaviorMovementRequest;
extern float vHk2BSScaleSC_m128_f32_1_CombatBehaviorMovementRequest;
extern float vHk2BSScaleSC_m128_f32_2_CombatBehaviorMovementRequest;

void init_bhkConvert_vHk2BSScaleSC_CombatBehaviorMovementRequest()
{
	vHk2BSScaleSC_CombatBehaviorMovementRequest = fHk2BSScaleSC_CombatBehaviorMovementRequest;
	vHk2BSScaleSC_m128_f32_1_CombatBehaviorMovementRequest = fHk2BSScaleSC_CombatBehaviorMovementRequest;
	vHk2BSScaleSC_m128_f32_2_CombatBehaviorMovementRequest = fHk2BSScaleSC_CombatBehaviorMovementRequest;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorMovementRequest

// @f4 0x142bc50d0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMovementRequest {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMovementRequest

// @f4 0x142bc5130
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorMovementRequest {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorMovementRequest()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorMovementRequest

// @f4 0x142bc5140
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorMovementRequest {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorMovementRequest()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorMovementRequest

// @f4 0x142bc5150
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorMovementRequest {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorMovementRequest()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorMovementRequest

// @f4 0x142bc5160
namespace ns_atexit_CombatBlackboardDisableMovementRequestFlag {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBlackboardDisableMovementRequestFlag;
void BSFixedString_dtor(void *object);

void atexit_CombatBlackboardDisableMovementRequestFlag() { BSFixedString_dtor(&CombatBlackboardDisableMovementRequestFlag); }
}   // namespace ns_atexit_CombatBlackboardDisableMovementRequestFlag

// @f4 0x142bc5170
namespace ns_atexit_MovementRequestTree {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MovementRequestTree;
void CombatBehaviorTree_dtor(void *object);

void atexit_MovementRequestTree() { CombatBehaviorTree_dtor(&MovementRequestTree); }
}   // namespace ns_atexit_MovementRequestTree

// @f4 0x142bc5180
namespace ns_atexit_BSTSingletonImplicit_instance_CombatBehaviorContextMovementRequest {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray BSTSingletonImplicit_instance_CombatBehaviorContextMovementRequest;
void BSTArray_DestructItems_CombatStaticBlackboardMemberBase(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_BSTSingletonImplicit_instance_CombatBehaviorContextMovementRequest()
{
    if (BSTSingletonImplicit_instance_CombatBehaviorContextMovementRequest.heap.data) {
        BSTArray_DestructItems_CombatStaticBlackboardMemberBase(&BSTSingletonImplicit_instance_CombatBehaviorContextMovementRequest, 0, BSTSingletonImplicit_instance_CombatBehaviorContextMovementRequest.base.size);
        BSTSingletonImplicit_instance_CombatBehaviorContextMovementRequest.heap.Deallocate();
        BSTSingletonImplicit_instance_CombatBehaviorContextMovementRequest.base.size = 0;
    }
    BSTArrayBase_dtor(&BSTSingletonImplicit_instance_CombatBehaviorContextMovementRequest.base);
    BSTArrayHeapAllocator_dtor(&BSTSingletonImplicit_instance_CombatBehaviorContextMovementRequest.heap);
}
}   // namespace ns_atexit_BSTSingletonImplicit_instance_CombatBehaviorContextMovementRequest

// @f4 0x142bc51e0
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatMovementRequestFollowActor;

void atexit_registerCombatMovementRequestFollowActor()
{
    registerCombatMovementRequestFollowActor = &IBSTCreator_CombatObjectBase_vftable;
}

// @f4 0x142bc51f0
namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBlackboard {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeConditionalNode_type_CombatBlackboard;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeConditionalNode_type_CombatBlackboard() { BSFixedString_dtor(&CombatBehaviorTreeConditionalNode_type_CombatBlackboard); }
}   // namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBlackboard

// @f4 0x142bc5200
namespace ns_atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextMovementRequest {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextMovementRequest;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextMovementRequest() { BSFixedString_dtor(&CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextMovementRequest); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextMovementRequest

// @f4 0x142bc5210
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireResource {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireResource;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireResource() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireResource); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquireResource

// @f4 0x142bc5220
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMovementRequest {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMovementRequest;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMovementRequest() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMovementRequest); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMovementRequest

// @f4 0x142bc5230
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWaitForMovementRequest {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWaitForMovementRequest;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWaitForMovementRequest() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWaitForMovementRequest); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWaitForMovementRequest
