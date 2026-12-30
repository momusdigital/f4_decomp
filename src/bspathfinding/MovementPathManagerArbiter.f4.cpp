// Functions of bspathfinding/MovementPathManagerArbiter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSReadWriteLock.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <stdlib.h>
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "NiPoint3.h"
#include "Setting.h"
#include "shared/IMovementQueryPathingState.h"
#include "shared/IMovementPathManagerAgent.h"
#include "shared/IMovementControllerRegisterInterface.h"
#include "shared/BSAutoLockWriteLockPolicy.h"
#include "shared/BSPathingSolution.h"
#include "shared/BSPathingRequest.h"
#include "BSFixedString.h"
#include "IMovementInterface.h"
#include "shared/NoOpPreviousValueFunctor.h"

// @f4 0x1424ff5d0  bspathfinding/MovementPathManagerArbiter.cpp:462
namespace ns_MovementPathManagerArbiter_SetGoal {
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    long uiRefCount;
    char requestData[0xd8 - 12];
    unsigned int actorFlags;
    bool IsValid() const;
    bool IsStaticPath() const { return ((actorFlags >> 11) & 1) != 0; }
    void Release() { if (!_InterlockedDecrement(&uiRefCount)) delete this; }
};
class BSPathingSolution;
extern void BSPathingSolution_dtor(BSPathingSolution*);
class BSPathingSolution {
public:
    long uiRefCount;
    void Release() {
        if (!_InterlockedDecrement(&uiRefCount)) {
            BSPathingSolution_dtor(this);
            MemoryManager::Instance().Deallocate(this, false);
        }
    }
};
class BSActorPathingMessageQueue;
extern void* BSActorPathingMessageQueue_scalar_deleting_dtor(BSActorPathingMessageQueue*, unsigned);
extern void* operator_new(size_t);
class BSActorPathingMessageQueue {
public:
    long uiRefCount;
    char queueStorage[52];
    BSActorPathingMessageQueue();
    static void* operator new(size_t size) { return operator_new(size); }
    void Release() { if (!_InterlockedDecrement(&uiRefCount)) BSActorPathingMessageQueue_scalar_deleting_dtor(this, 1); }
};
template<class T> struct BSTSmartPointerIntrusiveRefCount;
template<class T, template<class> class Policy> class BSTSmartPointer {
public:
    T* pPtr;
    void operator=(T* p) {
        if (p != pPtr) {
            T* old = pPtr;
            if (p) _InterlockedIncrement(&p->uiRefCount);
            pPtr = p;
            if (old) old->Release();
        }
    }
};
typedef BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> RequestPtr;
typedef BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> SolutionPtr;
typedef BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount> QueuePtr;

extern void BSReadWriteLock_LockForWrite(BSReadWriteLock*);
extern void BSReadWriteLock_UnlockWrite(BSReadWriteLock*);
template<class T> struct WriteLockPolicy {
    static void Lock(T& lock) { BSReadWriteLock_LockForWrite(&lock); }
    static void Unlock(T& lock) { BSReadWriteLock_UnlockWrite(&lock); }
};
class BSPathManager {
public:
    bool BuildPath(const RequestPtr&, const QueuePtr&, bool);
};
extern BSPathManager BSPathManager_QInstance_instance;
extern unsigned BSPathManager_QInstance_local_static_guard;
extern void BSPathManager_ctor(BSPathManager*);
extern void atexit_BSPathManager_QInstance_instance();

class MovementArbiter {
public:
    virtual ~MovementArbiter();
    char arbiterState[16];
};
class IMovementSetGoal {
public:
    virtual ~IMovementSetGoal();
    virtual bool SetGoal(const RequestPtr&) = 0;
    virtual void SetCurrentRequest(const RequestPtr&) = 0;
};
class IMovementPathManagerDataTracker {
public:
    virtual ~IMovementPathManagerDataTracker();
    virtual void ProcessAgentUpdate();
    virtual void SetGoal(const RequestPtr&);
};
class MovementPathManagerArbiter : public MovementArbiter, public IMovementSetGoal, public IMovementQueryPathingState {
public:
    virtual bool SetGoal(const RequestPtr&);
    BSTArray<IMovementPathManagerAgent*, BSTArrayHeapAllocator> pAgentsA;
    IMovementControllerRegisterInterface* pRegisterInterface;
    unsigned eState;
    RequestPtr spRequest;
    SolutionPtr spPath;
    QueuePtr spMessageQueue;
    BSReadWriteLock Lock;
    unsigned MyID;
    IMovementPathManagerDataTracker* pDataTracker;
private:
    void SetStaticPathState(bool);
    void ClearPath(bool);
};

// src: symbol map
bool MovementPathManagerArbiter::SetGoal(const RequestPtr& aspRequest) {
    BSAutoLock<BSReadWriteLock, WriteLockPolicy> guard(Lock);
    bool success = false;
    if (aspRequest.pPtr->IsValid()) {
        pDataTracker->SetGoal(aspRequest);
        spPath = 0;
        switch (eState) {
        case 1:
            spMessageQueue = new BSActorPathingMessageQueue;
        case 2:
            if (spRequest.pPtr && spRequest.pPtr->IsStaticPath())
                SetStaticPathState(false);
        case 0:
        case 3:
            spRequest = aspRequest.pPtr;
            SetCurrentRequest(spRequest);
            eState = 1;
            if (!(BSPathManager_QInstance_local_static_guard & 1)) {
                BSPathManager_QInstance_local_static_guard |= 1;
                BSPathManager_ctor(&BSPathManager_QInstance_instance);
                atexit(atexit_BSPathManager_QInstance_instance);
            }
            if (BSPathManager_QInstance_instance.BuildPath(spRequest, spMessageQueue, true))
                success = true;
            else
                ClearPath(true);
            break;
        }
    }
    return success;
}
}   // namespace ns_MovementPathManagerArbiter_SetGoal

// @f4 0x1424ff830  bspathfinding/MovementPathManagerArbiter.cpp:556
namespace ns_MovementPathManagerArbiter_ClearGoal {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);

public:
    void* Allocate(size_t size, unsigned int alignment, bool aligned);

    static inline MemoryManager* GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
};

static inline void* AllocateMemory(size_t size)
{
    return MemoryManager::GetSingleton()->Allocate(size, 0, false);
}



void BSTArrayBase_ctor(BSTArrayBase* base);

struct BSIntrusiveRefCounted
{
    long uiRefCount;

    BSIntrusiveRefCounted() : uiRefCount(0) {}

    void IncRef()
    {
        _InterlockedIncrement(&uiRefCount);
    }

    long DecRef()
    {
        return _InterlockedDecrement(&uiRefCount);
    }
};

struct BSPathingRequest
{
    virtual ~BSPathingRequest();
    long uiRefCount;
};

struct IMovementPathManagerAgent;

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* ptr)
    {
        if (ptr)
        {
            _InterlockedIncrement(&ptr->uiRefCount);
        }
    }

    static void Release(T* ptr)
    {
        if (ptr && _InterlockedDecrement(&ptr->uiRefCount) == 0)
        {
            delete ptr;
        }
    }
};

template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pObject;

    BSTSmartPointer& operator=(T* ptr)
    {
        T* prev = pObject;
        if (ptr != prev)
        {
            if (ptr)
            {
                RefCount<T>::Acquire(ptr);
            }
            pObject = ptr;
            if (prev)
            {
                RefCount<T>::Release(prev);
            }
        }
        return *this;
    }

    void Reset()
    {
        T* prev = pObject;
        if (prev)
        {
            pObject = 0;
            RefCount<T>::Release(prev);
        }
    }
};

struct BSActorPathingMessageQueueLock : BSSpinLock
{
    BSActorPathingMessageQueueLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

struct BSActorPathingMessageSmallArray
{
    uint32_t capacity;
    uint32_t pad04;
    uint64_t storage0;
    uint64_t storage1;
    uint64_t storage2;
    BSTArrayBase base;

    BSActorPathingMessageSmallArray()
        : capacity(0x80000000u)
    {
        BSTArrayBase_ctor(&base);
    }
};

class BSActorPathingMessageQueue;
void BSActorPathingMessageQueue_scalar_deleting_dtor(BSActorPathingMessageQueue* queue, unsigned int flags);

class BSActorPathingMessageQueue : public BSIntrusiveRefCounted
{
public:
    uint32_t pad04;
    BSActorPathingMessageSmallArray messages;
    BSActorPathingMessageQueueLock lock;

    BSActorPathingMessageQueue() {}

    static void* operator new(size_t size)
    {
        return AllocateMemory(size);
    }
};

template <>
struct BSTSmartPointerIntrusiveRefCount<BSActorPathingMessageQueue>
{
    static void Acquire(BSActorPathingMessageQueue* ptr)
    {
        _InterlockedIncrement(&ptr->uiRefCount);
    }

    static void Release(BSActorPathingMessageQueue* ptr)
    {
        if (_InterlockedDecrement(&ptr->uiRefCount) == 0)
        {
            BSActorPathingMessageQueue_scalar_deleting_dtor(ptr, 1);
        }
    }
};

struct IMovementPathManagerDataTracker
{
    virtual void Track0();
    virtual void Track1();
    virtual void SetRequest(const BSTSmartPointer<BSPathingRequest>& request);
};

class MovementArbiter
{
public:
    virtual ~MovementArbiter();
    uint64_t unk08;
    uint64_t pMovementState;
};

class IMovementSetGoal
{
public:
    virtual ~IMovementSetGoal();
    virtual bool SetGoal(const BSTSmartPointer<BSPathingRequest>& request) = 0;
    virtual void SetRequestRestrictions(const BSTSmartPointer<BSPathingRequest>& request) = 0;
    virtual void ClearGoal() = 0;
};

class MovementPathManagerArbiter
    : public MovementArbiter
    , public IMovementSetGoal
    , public IMovementQueryPathingState
{
public:
    enum PATH_MANAGER_STATE
    {
        kState_None = 0,
        kState_Building = 1
    };

    BSTArrayHeapAllocator agentsAlloc;
    BSTArrayBase agentsBase;
    uint32_t pad3C;
    IMovementControllerRegisterInterface* pRegisterInterface;
    PATH_MANAGER_STATE eState;
    uint32_t pad4C;
    BSTSmartPointer<BSPathingRequest> spRequest;
    BSTSmartPointer<BSPathingSolution> spPath;
    BSTSmartPointer<BSActorPathingMessageQueue> spMessageQueue;
    BSReadWriteLock Lock;
    unsigned int MyID;
    uint32_t pad74;
    IMovementPathManagerDataTracker* pDataTracker;

    virtual void ClearGoal();

private:
    void ClearPath(bool clear);
};

// src: PC_PDB_2019 0x1424ff830
void MovementPathManagerArbiter::ClearGoal()
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(Lock);

    if (eState == kState_Building)
    {
        spMessageQueue = new BSActorPathingMessageQueue();
    }

    ClearPath(false);
    spRequest.Reset();
    pDataTracker->SetRequest(spRequest);
}
}   // namespace ns_MovementPathManagerArbiter_ClearGoal

// @f4 0x1424ff960  bspathfinding/MovementPathManagerArbiter.cpp:581
namespace ns_MovementPathManagerArbiter_ForceRepath {

void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForWrite(lock); }
    ~BSAutoWriteLock()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

void* AllocateDefaultAlignedBytes(size_t size);

// A block whose reference count sits at 0x00.
struct BSPathingSolution
{
    long uiRefCount;
};

// A reference-counted object (0x38 bytes) whose count sits at 0x00.
struct BSActorPathingMessageQueue
{
    long uiRefCount;
};

struct UnknownHandle
{
    void* object;
};

void BSPathingSolution_dtor(BSPathingSolution* data);
BSActorPathingMessageQueue* BSActorPathingMessageQueue_ctor(void* memory);
void BSActorPathingMessageQueue_scalar_deleting_dtor(BSActorPathingMessageQueue* shared, uint32_t flags);
void* BSPathManager_QInstance();
bool BSPathManager_BuildPath(void* manager, UnknownHandle* handle, BSActorPathingMessageQueue** shared, bool flag);

class IMovementState
{
public:
    virtual void Unk00();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void MovementPathManagerArbiter_ForceRepath();
    virtual void DoGetEulerAngles();
    virtual void DoGetMovementSpeed();
    virtual void DoGetAnimationSpeed();
    virtual void DoGetCurrentSpeed();
    virtual void DoGetRotationSpeed();
    virtual void DoGetMovementRotation();
    virtual void DoGetCurrentMaxSpeeds();
    virtual void DoGetMovementRadius();
    virtual void DoGetMovementWidth();
    virtual void DoGetMovementLength();
    virtual void DoGetMovementHeight();
    virtual void DoGetMovementPitch();
    virtual void DoGetLookingHeight();
    virtual void DoGetPathingRadius();
    virtual void DoMakeDefaultMovementParameters();
    virtual void DoGetDefaultMovementParameters();
    virtual void DoGetFlightAngleGain();
    virtual void DoGetCharacterState();
    virtual void DoGetUseVelocityObstacles();
    virtual void DoGetCollisionFilter();
    virtual void DoCanRotate();
    virtual bool DoUpdatePathingRequest(UnknownHandle* handle);
};

class IMovementPathManagerDataTracker
{
public:
    virtual void Unk00();
    virtual void TrackAgentData();
    virtual void TrackPathingRequest(UnknownHandle* handle);
};

class UnknownBaseA
{
public:
    virtual void Unk00();

    uint64_t unk08;
    IMovementState* owner;
};

class UnknownBaseB
{
public:
    virtual void Unk00();
    virtual void GetPipelineStage();
    virtual void GetArbiterType(UnknownHandle* handle);
    virtual void MovementPathManagerArbiter_ForceRepath();
};

class MovementPathManagerArbiter;
void MovementPathManagerArbiter_ClearPath(MovementPathManagerArbiter* object, bool flag);

class MovementPathManagerArbiter : public UnknownBaseA, public UnknownBaseB
{
public:
    virtual void MovementPathManagerArbiter_ForceRepath();


    uint64_t unk20;
    uint64_t pAgentsA_pBuffer;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t pRegisterInterface;
    int state;
    UnknownHandle handle;
    BSPathingSolution* spPath;
    BSActorPathingMessageQueue* shared;
    BSReadWriteLock lock;
    uint64_t unk70;
    IMovementPathManagerDataTracker* listener;
};

void MovementPathManagerArbiter::MovementPathManagerArbiter_ForceRepath()
{
    BSAutoWriteLock guard(&lock);
    if (!handle.object)
        return;
    listener->TrackPathingRequest(&handle);
    // State 1 first replaces the shared object, then continues as state 2.
    if (state != 0) {
        switch (state) {
        case 1: {
            void* memory = AllocateDefaultAlignedBytes(0x38);
            BSActorPathingMessageQueue* created = memory ? BSActorPathingMessageQueue_ctor(memory) : nullptr;
            BSActorPathingMessageQueue* old = shared;
            if (created != old) {
                if (created)
                    _InterlockedIncrement(&created->uiRefCount);
                shared = created;
                if (old && !_InterlockedDecrement(&old->uiRefCount))
                    BSActorPathingMessageQueue_scalar_deleting_dtor(old, 1);
            }
        }
        case 2: {
            bool accepted = owner->DoUpdatePathingRequest(&handle);
            GetArbiterType(&handle);
            BSPathingSolution* held = spPath;
            if (held) {
                spPath = nullptr;
                if (!_InterlockedDecrement(&held->uiRefCount)) {
                    BSPathingSolution_dtor(held);
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Instance_cbuffer.Deallocate(held, false);
                }
            }
            if (accepted && BSPathManager_BuildPath(BSPathManager_QInstance(), &handle, &shared, true))
                state = 1;
            else
                MovementPathManagerArbiter_ClearPath(this, true);
            break;
        }
        }
    }
    BSPathingSolution* held = spPath;
    if (held) {
        spPath = nullptr;
        if (!_InterlockedDecrement(&held->uiRefCount)) {
            BSPathingSolution_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(held, false);
        }
    }
}
}   // namespace ns_MovementPathManagerArbiter_ForceRepath

// @f4 0x1424ffb50  bspathfinding/MovementPathManagerArbiter.cpp:658
namespace ns_MovementPathManagerArbiter_SetPath {
extern char MemoryManager_Instance_cbuffer;        // MemoryManager cbuffer (the singleton's storage)
extern uint32_t MemoryManager_Instance_uiinitFence;    // MemoryManager uiInitFence (2 = ready)

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)&MemoryManager_Instance_cbuffer;
    }
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
protected:
    static void UpdateInitState(char* buffer, uint32_t* initFence);
};


class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

struct BSTArrayBase_ctor_ : BSTArrayBase
{
    BSTArrayBase_ctor_();
};

struct BSSpinLock_Zeroed : BSSpinLock
{
    BSSpinLock_Zeroed() { owningThread = 0; lockCount = 0; }
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() : uiCapacity(0x80000000) {}

    uint32_t uiCapacity;            // high bit: the local buffer is in use
    union
    {
        void* pHeap;
        char LocalBuffer[N];
    };
};

// a BSTSmallArray<T, N> with sizeof(T) * N == 0x18 (element type not known)
struct MessageArray : public BSTSmallArrayHeapAllocator<0x18>, public BSTArrayBase_ctor_
{
};

class BSActorPathingMessageQueue
{
public:
    BSActorPathingMessageQueue() : uiRefCount(0) {}
    void* BSActorPathingMessageQueue_scalar_deleting_dtor(unsigned int auiFlags);     // scalar deleting destructor
    void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }

    volatile long uiRefCount;                       // 0x00
    MessageArray Messages;                // 0x08 (BSTSmallArray of an unknown element type)
    BSSpinLock_Zeroed QueueLock;                    // 0x30
};


class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();
    volatile long uiRefCount;                       // 0x08
    char pad0c[0xd8 - 0x0c];
    uint32_t uiFlags;                               // 0xd8
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

class IMovementPathManagerDataTracker
{
public:
    virtual ~IMovementPathManagerDataTracker();
    virtual void TrackAgentData();
    virtual void SetRequest(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>&);
    virtual void SetPath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>&, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>&);
};

class MovementArbiter
{
public:
    virtual ~MovementArbiter();
    char pad08[0x18 - 8];
};

class IMovementSetGoal
{
public:
    virtual ~IMovementSetGoal();
    virtual void SetGoal();
    virtual void SetRequestRestrictions();
    virtual void SetPath(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aspPath, const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequest) = 0;
};

class IMovementControllerRegisterInterface;
class MovementPathManagerArbiter : public MovementArbiter, public IMovementSetGoal, public IMovementQueryPathingState
{
public:
    // src: PC_PDB_2019 0x1424ffb50
    virtual void SetPath(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aspPath, const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequest);
private:
    void SetCurrentPath(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aspPath);
    void SetStaticPathState(bool abStatic);
public:
    char pAgentsA[0x18];                                                        // 0x28
    IMovementControllerRegisterInterface* pRegisterInterface;                                                   // 0x40
    int eState;                                                                 // 0x48
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;          // 0x50
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;            // 0x58
    BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount> spMessageQueue; // 0x60
    BSReadWriteLock Lock;                                                       // 0x68
    unsigned int MyID;                                                          // 0x70
    IMovementPathManagerDataTracker* pDataTracker;                              // 0x78
};

// src: PC_PDB_2019 0x1424ffb50
void MovementPathManagerArbiter::SetPath(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aspPath, const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequest)
{
    BSAutoWriteLock lock(&Lock);
    if (eState == 1)
    {
        BSActorPathingMessageQueue* pNew = new BSActorPathingMessageQueue;
        BSActorPathingMessageQueue* pOld = spMessageQueue.pPtr;
        if (pNew != pOld)
        {
            if (pNew)
                _InterlockedIncrement(&pNew->uiRefCount);
            spMessageQueue.pPtr = pNew;
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
                pOld->BSActorPathingMessageQueue_scalar_deleting_dtor(1);
        }
    }
    {
        BSPathingRequest* pNew = aspRequest.pPtr;
        BSPathingRequest* pOld = spRequest.pPtr;
        if (pNew != pOld)
        {
            if (pNew)
                _InterlockedIncrement(&pNew->uiRefCount);
            spRequest.pPtr = pNew;
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
                delete pOld;
        }
    }
    SetCurrentPath(aspPath);
    pDataTracker->SetRequest(aspRequest);
    pDataTracker->SetPath(aspRequest, aspPath);
    if (spRequest.pPtr && (bool)((spRequest.pPtr->uiFlags >> 11) & 1))
        SetStaticPathState(true);
}
}   // namespace ns_MovementPathManagerArbiter_SetPath

// @f4 0x1424ffd50  bspathfinding/MovementPathManagerArbiter.cpp:791
struct LockedSlot {
    uint8_t unk00[0x38];
    void* value;
    uint8_t unk40[0x08];
    uint8_t lock[8];
};

void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);
void BSTSmartPointer_operator_assign_BSPathingSolution_BGSDeferredPathHelper(void* source, void* destination);

struct LockGuard {
    void* lock;
    explicit LockGuard(void* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    ~LockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

bool MovementPathManagerArbiter_GetCurrentPath(LockedSlot* table, void* source)
{
    LockGuard guard(table->lock);
    BSTSmartPointer_operator_assign_BSPathingSolution_BGSDeferredPathHelper(source, &table->value);
    return table->value != 0;
}

// @f4 0x142500330  bspathfinding/MovementPathManagerArbiter.cpp:274
namespace ns_MovementPathManagerArbiter_Update {

class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

class MovementInterfaceID;
extern MovementInterfaceID IMovementQueryPathFollowing_TypeString;

class IMovementQueryPathFollowing {
public:
    virtual ~IMovementQueryPathFollowing();
    virtual bool IsPathComplete() const;
    virtual bool IsPathFailed() const;
};

class IMovementControllerRegisterInterface {
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void RegisterInterface();
    virtual void Unk02();
    virtual IMovementQueryPathFollowing* QueryInterface(const MovementInterfaceID& arID);
};

struct MovementPathManagerUpdateData {
    enum UPDATE_TYPE { UPDATE_NORMAL = 0 };

    float fTimeDelta;
    UPDATE_TYPE eUpdateType;
};

class BSPathingRequest;
class BSPathingSolution;
class BSActorPathingMessageQueue;
class IMovementPathManagerDataTracker;
class MovementPathManagerArbiter {
public:
    enum PATH_MANAGER_STATE {
        STATE_IDLE = 0,
        STATE_BUILDING = 1,
        STATE_PROCESSING = 2
    };

private:
    void Update(const MovementPathManagerUpdateData& arUpdateData);
    void UpdateBuildingPath(const MovementPathManagerUpdateData& arUpdateData);
    void UpdateProcessingPath(const MovementPathManagerUpdateData& arUpdateData);
    void CompletePath();
    void ClearPath(bool abNotify);

public:
    uint8_t unk00[0x28];
    uint8_t pAgentsA[0x18];                                     // 0x28
    IMovementControllerRegisterInterface* pRegisterInterface;   // 0x40
    PATH_MANAGER_STATE eState;                                  // 0x48
    BSPathingRequest* spRequest;                                            // 0x50
    BSPathingSolution* spPath;                                               // 0x58
    BSActorPathingMessageQueue* spMessageQueue;                                       // 0x60
    BSReadWriteLock Lock;                                       // 0x68
    uint32_t MyID;                                              // 0x70
    IMovementPathManagerDataTracker* pDataTracker;                                         // 0x78
};

// src: PC_PDB_2019 0x142500330
void MovementPathManagerArbiter::Update(const MovementPathManagerUpdateData& arUpdateData)
{
    BSAutoWriteLock lock(&Lock);
    if (eState == STATE_BUILDING)
        UpdateBuildingPath(arUpdateData);
    if (eState == STATE_PROCESSING) {
        if (pRegisterInterface) {
            IMovementQueryPathFollowing* pathingState = pRegisterInterface->QueryInterface(IMovementQueryPathFollowing_TypeString);
            if (pathingState) {
                if (pathingState->IsPathComplete())
                    CompletePath();
                else if (pathingState->IsPathFailed())
                    ClearPath(true);
            }
        }
        if (eState == STATE_PROCESSING)
            UpdateProcessingPath(arUpdateData);
    }
}
}   // namespace ns_MovementPathManagerArbiter_Update

// @f4 0x142500700  bspathfinding/MovementPathManagerArbiter.cpp:426
namespace ns_MovementPathManagerArbiter_SetCurrentPath {
class MemoryManager {
protected:
    static void UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence);
public:
    static __forceinline MemoryManager* GetSingleton();
    void* Allocate(unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);
    void Deallocate(void* apMem, bool abAlignmentRequired);
};
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern char IMovementMessageInterface_TypeString[];

__forceinline MemoryManager* MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return (MemoryManager*)MemoryManager_Instance_cbuffer;
}

struct BSTSmartPointerIntrusiveRefCount {
    template<class T> static void Acquire(T* p) { _InterlockedIncrement(&p->uiRefCount); }
    template<class T> static void Release(T* p)
    {
        if (_InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }
};

template<class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(T* apObject) { if (apObject) RefCount::Acquire(apObject); pObject = apObject; }
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pObject(aRhs.pObject) { if (aRhs.pObject) RefCount::Acquire(aRhs.pObject); }
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p)
            RefCount::Release(p);
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs);
    T* pObject;
};


class BSPathingSolution {
public:
    ~BSPathingSolution();
    static void operator delete(void* p) { MemoryManager::GetSingleton()->Deallocate(p, false); }
    long uiRefCount;
};

class MovementMessage {
public:
    virtual ~MovementMessage();
    long uiRefCount;
};

class MovementMessagePathEvent : public MovementMessage {
protected:
    MovementMessagePathEvent(const BSTSmartPointer<BSPathingRequest>& aspRequest);
public:
    virtual ~MovementMessagePathEvent();
    BSTSmartPointer<BSPathingRequest> spRequest;
};

class MovementMessageNewPath : public MovementMessagePathEvent {
public:
    MovementMessageNewPath(const BSTSmartPointer<BSPathingRequest>& aspRequest, const BSTSmartPointer<BSPathingSolution>& aspPath)
        : MovementMessagePathEvent(aspRequest), spPath(aspPath) {}
    virtual ~MovementMessageNewPath() {}
    static void* operator new(size_t aSize) { return MemoryManager::GetSingleton()->Allocate(aSize, 0, false); }
    static void operator delete(void* p) { MemoryManager::GetSingleton()->Deallocate(p, false); }
    BSTSmartPointer<BSPathingSolution> spPath;
};

class MovementMessageUpdateRequestImmediate : public MovementMessageNewPath {
public:
    MovementMessageUpdateRequestImmediate(const BSTSmartPointer<BSPathingRequest>& aspRequest, const BSTSmartPointer<BSPathingSolution>& aspPath)
        : MovementMessageNewPath(aspRequest, aspPath) {}
    virtual ~MovementMessageUpdateRequestImmediate() {}
};

class IMovementMessageInterface {
public:
    virtual ~IMovementMessageInterface();
    virtual void PostWarpToMessage();
    virtual void PostMessage(const BSTSmartPointer<MovementMessage>& aspMessage);
    virtual void SendMessageImmediate(MovementMessage& aMessage);
};

class IMovementControllerRegisterInterface {
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void RegisterInterface();
    virtual void Unk10();
    virtual IMovementMessageInterface* GetInterface(const char* apName);
};

class IMovementPathManagerAgent {
public:
    virtual ~IMovementPathManagerAgent();
    virtual void GetPathManagerAgentType();
    virtual void SetCurrentPath(const BSTSmartPointer<BSPathingRequest>& aspRequest, const BSTSmartPointer<BSPathingSolution>& aspPath);
};

class IMovementPathManagerDataTracker {
public:
    virtual ~IMovementPathManagerDataTracker();
    virtual void TrackAgentData();
    virtual void TrackPathingRequest();
    virtual void SetCurrentPath(const BSTSmartPointer<BSPathingRequest>& aspRequest, const BSTSmartPointer<BSPathingSolution>& aspPath);
};

template<class T>
struct BSTArray {
    T* pBuffer;
    unsigned int uiCapacity;
    unsigned int pad;
    unsigned int uiSize;
};

class BSActorPathingMessageQueue;
class MovementPathManagerArbiter {
public:
    void SetCurrentPath(const BSTSmartPointer<BSPathingSolution>& aspNewPath);

    char base[40];
    BSTArray<IMovementPathManagerAgent*> pAgentsA;
    IMovementControllerRegisterInterface* pRegisterInterface;
    unsigned int eState;
    BSTSmartPointer<BSPathingRequest> spRequest;
    BSTSmartPointer<BSPathingSolution> spPath;
    BSActorPathingMessageQueue* spMessageQueue;
    void* Lock;
    unsigned int MyID;
    IMovementPathManagerDataTracker* pDataTracker;
};

// src: PC_PDB_2019 0x142500700
void MovementPathManagerArbiter::SetCurrentPath(const BSTSmartPointer<BSPathingSolution>& aspNewPath)
{
    spPath = aspNewPath;
    pDataTracker->SetCurrentPath(spRequest, aspNewPath);
    eState = 2;
    const unsigned int uiCount = pAgentsA.uiSize;
    for (unsigned int i = 0; i < uiCount; ++i)
        pAgentsA.pBuffer[i]->SetCurrentPath(spRequest, spPath);
    if (pRegisterInterface) {
        IMovementMessageInterface* pInterface = pRegisterInterface->GetInterface(IMovementMessageInterface_TypeString);
        if (pInterface) {
            {
                MovementMessageUpdateRequestImmediate message(spRequest, spPath);
                pInterface->SendMessageImmediate(message);
            }
            BSTSmartPointer<MovementMessage> spMessage(new MovementMessageNewPath(spRequest, spPath));
            pInterface->PostMessage(spMessage);
        }
    }
}
}   // namespace ns_MovementPathManagerArbiter_SetCurrentPath

// @f4 0x142500bb0  bspathfinding/MovementPathManagerArbiter.cpp:1069
namespace ns_MovementPathManagerArbiter_CompletePath {
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
protected:
    static void UpdateInitState(char* memory, unsigned int* state);

public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void* Allocate(size_t size, unsigned int alignment, bool aligned);
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Acquire(T* object) { object->IncRef(); }
    template <class T> static void Release(T* object)
    {
        if (object->DecRef() == 0)
            delete object;
    }
};
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    BSTSmartPointer(T* value)
    {
        if (value)
            Policy::Acquire(value);
        pointer = value;
    }
    ~BSTSmartPointer()
    {
        T* old = pointer;
        if (old)
            Policy::Release(old);
    }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const { return static_cast<T*>(data)[index]; }
};

class BSPathingRequest {
public:
    bool IgnoresAgentResults() const { return ((pathingFlags >> 11) & 1) != 0; }

private:
    char requestFields[0xd8];
    uint32_t pathingFlags;
};

struct MovementPathManagerUpdateData;
struct MovementPathManagerAgentReturnData;

struct IMovementPathManagerAgent {
    virtual ~IMovementPathManagerAgent();
    virtual const BSFixedString& GetAgentType() const = 0;
    virtual void SetNewPath(const BSTSmartPointer<BSPathingRequest>& request,
                            const BSTSmartPointer<BSPathingSolution>& solution) = 0;
    virtual void PathManagerUpdate(const MovementPathManagerUpdateData& update,
                                   MovementPathManagerAgentReturnData& result) = 0;
    virtual void AddRestrictionsForRepath(const BSTSmartPointer<BSPathingRequest>& request);
    virtual void PathComplete(const BSTSmartPointer<BSPathingRequest>& request);
};

class MovementMessage {
public:
    virtual ~MovementMessage();

    unsigned int IncRef() { return _InterlockedIncrement(&refCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&refCount); }
    long refCount;
};

class MovementMessagePathEvent : public MovementMessage {
private:
    BSTSmartPointer<BSPathingRequest> request;
};

class MovementMessagePathComplete : public MovementMessagePathEvent {
public:
    MovementMessagePathComplete(const BSTSmartPointer<BSPathingRequest>& request,
                                const BSTSmartPointer<BSPathingSolution>& solution);
    void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }

private:
    BSTSmartPointer<BSPathingSolution> solution;
};


class IMovementMessageInterface : public IMovementInterface {
public:
    virtual void DispatchMessage(const BSTSmartPointer<MovementMessage>& message) = 0;
    virtual void QueueMessage(const BSTSmartPointer<MovementMessage>& message) = 0;
};

class MovementControllerAI {
public:
    virtual ~MovementControllerAI();
    virtual bool RegisterInterface(const BSFixedString& type, IMovementInterface* value);
    virtual IMovementInterface* GetInterface(const BSFixedString& type);
    virtual const IMovementInterface* GetInterface(const BSFixedString& type) const;
};

extern "C" const BSFixedString IMovementMessageInterface_TypeString;

class MovementPathManagerArbiter {
    void CompletePath();
    void SetStaticPathState(bool enabled);

    enum PathState { kPathComplete = 3 };
    char interfaces[0x28];
    BSTArray<IMovementPathManagerAgent*> agents;
    MovementControllerAI* controller;
    PathState pathState;
    BSTSmartPointer<BSPathingRequest> currentRequest;
    BSTSmartPointer<BSPathingSolution> currentSolution;
};

// src: PC_PDB_2019 0x142500bb0
void MovementPathManagerArbiter::CompletePath()
{
    pathState = kPathComplete;
    for (unsigned int i = 0; i < agents.size; ++i)
        agents[i]->PathComplete(currentRequest);

    if (controller) {
        IMovementMessageInterface* messages = static_cast<IMovementMessageInterface*>(controller->GetInterface(IMovementMessageInterface_TypeString));
        if (messages) {
            BSTSmartPointer<MovementMessage> message = new MovementMessagePathComplete(currentRequest, currentSolution);
            messages->QueueMessage(message);
        }
    }

    if (currentRequest->IgnoresAgentResults())
        SetStaticPathState(false);
}
}   // namespace ns_MovementPathManagerArbiter_CompletePath

// @f4 0x142500ce0  bspathfinding/MovementPathManagerArbiter.cpp:1021
namespace ns_MovementPathManagerArbiter_ClearPath {
struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  BSTSmartPointer(T *p) {
    if (p)
      p->IncRef();
    pObject = p;
  }
  BSTSmartPointer(const BSTSmartPointer &r) : pObject(r.pObject) {
    if (pObject)
      pObject->IncRef();
  }
  ~BSTSmartPointer() {
    T *p = pObject;
    if (p)
      p->DecRef();
  }
  BSTSmartPointer &operator=(T *apObject) {
    T *pOld = pObject;
    if (apObject != pOld) {
      if (apObject)
        apObject->IncRef();
      pObject = apObject;
      if (pOld)
        pOld->DecRef();
    }
    return *this;
  }
  T *operator->() const { return pObject; }

  T *pObject;
};

extern void BSActorPathingMessageQueue_scalar_deleting_dtor(class BSActorPathingMessageQueue *, unsigned) throw();
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();

class BSActorPathingMessageQueue {
public:
  static void *operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
  void IncRef() { _InterlockedIncrement(&refs); }
  void DecRef() {
    if (_InterlockedDecrement(&refs) == 0)
      BSActorPathingMessageQueue_scalar_deleting_dtor(this, 1);
  }
  struct Messages {
    unsigned capacity;
    __declspec(align(8)) char localMessages[24];
    BSTArrayBase count;
    Messages() : capacity(0x80000000) { BSTArrayBase_ctor(&count); }
  };
  struct QueueLock : BSSpinLock {
    QueueLock() {
      owningThread = 0;
      lockCount = 0;
    }
  };
  BSActorPathingMessageQueue() : refs(0), MessagesALock() {}

  long refs;
  Messages MessagesA;
  QueueLock MessagesALock;
};

class BSPathingSolution;
extern void BSPathingSolution_dtor(BSPathingSolution *);
class BSPathingSolution {
public:
  long uiRefCount;
  void IncRef() { _InterlockedIncrement(&uiRefCount); }
  void DecRef() {
    if (_InterlockedDecrement(&uiRefCount) == 0) {
      BSPathingSolution_dtor(this);
      MemoryManager::Instance().Deallocate(this, false);
    }
  }
};
class BSPathingRequest {
public:
  char pathParameters[192];
  struct {
    char sizeAndLock[24];
    unsigned uiData;
    bool TestBit(unsigned bit) const { return (uiData >> bit) & 1; }
  } ActorAttributes;
};
class MovementMessage {
public:
  virtual ~MovementMessage();
  long uiRefCount;
  void IncRef() { _InterlockedIncrement(&uiRefCount); }
  void DecRef() {
    if (!_InterlockedDecrement(&uiRefCount))
      delete this;
  }
  static void *operator new(size_t n) { return MemoryManager::Instance().Allocate(n, 0, false); }
};
class MovementMessagePathFailed : public MovementMessage {
public:
  MovementMessagePathFailed(const BSTSmartPointer<BSPathingRequest> &,
                            const BSTSmartPointer<BSPathingSolution> &);
  BSTSmartPointer<BSPathingRequest> spRequest;
  BSTSmartPointer<BSPathingSolution> spPath;
};
class MovementMessagePathCleared : public MovementMessage {
public:
  MovementMessagePathCleared(const BSTSmartPointer<BSPathingRequest> &,
                             const BSTSmartPointer<BSPathingSolution> &);
  BSTSmartPointer<BSPathingRequest> spRequest;
  BSTSmartPointer<BSPathingSolution> spPath;
};
class IMovementMessageInterface {
public:
  virtual ~IMovementMessageInterface();
  virtual void PostWarpToMessage();
  virtual void PostMessage(const BSTSmartPointer<MovementMessage> &aspMessage);
  virtual void SendMessageImmediate(MovementMessage &aMessage);
};

class IMovementControllerRegisterInterface {
public:
  virtual ~IMovementControllerRegisterInterface();
  virtual void RegisterInterface();
  virtual void Unk10();
  virtual IMovementMessageInterface *GetInterface(const char *apName);
};

class IMovementPathManagerAgent {
public:
  virtual ~IMovementPathManagerAgent();
  virtual void GetPathManagerAgentType();
  virtual void SetCurrentPath(const BSTSmartPointer<BSPathingRequest> &aspRequest,
                              const BSTSmartPointer<BSPathingSolution> &aspPath);
  virtual void UpdatePath();
  virtual void PathManagerUpdate();
  virtual void AddRestrictionsForRepath();
  virtual void ClearPath();
};

class IMovementPathManagerDataTracker {
public:
  virtual ~IMovementPathManagerDataTracker();
  virtual void TrackAgentData();
  virtual void TrackPathingRequest();
  virtual void SetCurrentPath(const BSTSmartPointer<BSPathingRequest> &aspRequest,
                              const BSTSmartPointer<BSPathingSolution> &aspPath);
};

extern char IMovementMessageInterface_TypeString[];
template <class T> struct WriteLockPolicy {
  static void Lock(T &l) { l.LockForWrite(); }
  static void Unlock(T &l) { l.UnlockWrite(); }
};
template <class T> class AgentArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  T *begin() { return static_cast<T *>(data); }
  T &operator[](unsigned i) { return begin()[i]; }
};
class MovementPathManagerArbiter {
public:
  char interfaces[40];
  AgentArray<IMovementPathManagerAgent *> pAgentsA;
  IMovementControllerRegisterInterface *pRegisterInterface;
  unsigned eState;
  BSTSmartPointer<BSPathingRequest> spRequest;
  BSTSmartPointer<BSPathingSolution> spPath;
  BSTSmartPointer<BSActorPathingMessageQueue> spMessageQueue;
  BSReadWriteLock Lock;
  unsigned MyID;
  IMovementPathManagerDataTracker *pDataTracker;

private:
  void SetStaticPathState(bool);
  void ClearPath(bool);
};
// src: PC_PDB_2019 0x142500ce0
void MovementPathManagerArbiter::ClearPath(bool abSendFailureMessage) {
  BSAutoLock<BSReadWriteLock, WriteLockPolicy> guard(Lock);
  if (eState) {
    for (unsigned i = 0; i < pAgentsA.size; ++i)
      pAgentsA[i]->ClearPath();
    BSTSmartPointer<BSPathingSolution> spprevPath(spPath);
    spPath = 0;
    if (eState == 1)
      spMessageQueue = new BSActorPathingMessageQueue();
    eState = 0;
    if (pRegisterInterface) {
      IMovementMessageInterface *receiver = pRegisterInterface->GetInterface(IMovementMessageInterface_TypeString);
      if (receiver && spRequest.pObject) {
        if (abSendFailureMessage)
          receiver->PostMessage(new MovementMessagePathFailed(spRequest, spprevPath));
        else
          receiver->PostMessage(new MovementMessagePathCleared(spRequest, spprevPath));
      }
    }
    pDataTracker->SetCurrentPath(spRequest, spPath);
    if (spRequest.pObject && spRequest->ActorAttributes.TestBit(11))
      SetStaticPathState(false);
  }
}
}   // namespace ns_MovementPathManagerArbiter_ClearPath

// @f4 0x142502030  bscore/BSTArray.inl:1313
struct ElementBody
{
	unsigned long long m_unk00;
	unsigned long long m_unk08;
	unsigned long long m_unk10;
	unsigned long long m_unk18;
	unsigned long long m_unk20;

	void BSPathingLocation_ctor();
};

// The flag byte.
struct ElementFlags
{
	unsigned char m_bits;

	void SetDirty() { m_bits |= 2; }
};

// The state block after the body.
struct ElementState
{
	unsigned short m_unk00;
	ElementFlags m_flags;
	unsigned char m_unk03;
	unsigned int m_unk04;
	unsigned int m_counter;

	void Reset()
	{
		m_counter = 0;
		m_flags.SetDirty();
	}
};

// A 64-byte record: an id, a body built by BSPathingLocation_ctor and a state block.
struct Element
{
	unsigned int m_id;
	unsigned int m_pad04;
	ElementBody m_body;
	ElementState m_state;
	unsigned int m_unk3C;

	Element()
	{
		m_id = 0;
		m_body.BSPathingLocation_ctor();
		m_state.Reset();
	}
};

struct ElementArray
{
	void* m_allocator;
	Element* m_data;
	unsigned int m_capacity;
	unsigned int m_size;

	void BSTArray_ConstructDefaultItems_MovementPathManagerAgentReturnData(unsigned int a_index, unsigned int a_count);
};

void ElementArray::BSTArray_ConstructDefaultItems_MovementPathManagerAgentReturnData(unsigned int a_index, unsigned int a_count)
{
	Element* element = m_data + a_index;
	for (unsigned int i = 0; i < a_count; ++i, ++element)
		new (element) Element();
}

// @f4 0x142b3a8f0  bspathfinding/MovementPathManagerArbiter.cpp:129
namespace ns_init_autoRegisterPathManagerArbiter {
class BSFixedString {
public:
    const char* data;
    BSFixedString(const char* str);
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& outCrc, uint64_t value, uint32_t seed);
}

class MovementArbiter {
public:
    static void RegisterSaveType(uint8_t saveType, const BSFixedString& name);
};


struct BSTScatterTable {
    uint8_t pad[0x318];
    void* entries;
};

struct BSTFactoryManager {
    uint64_t pad;
    BSTScatterTable table;
};

extern "C" {
extern uint32_t S4_MovementPathManagerArbiter;
extern BSFixedString typeString_MovementPathManagerArbiter;
extern void* autoRegisterPathManagerArbiter;
extern const void* AutoRegisterFactory_vftable_MovementPathManagerArbiter;
extern const void* AutoRegisterMovementArbiterCreator_MovementPathManagerArbiter_vftable;
void atexit_MovementPathManagerArbiter_QClassArbiterType_typeString();
void atexit_autoRegisterPathManagerArbiter();
int atexit(void (*func)(void));
BSTFactoryManager& BSTSingletonImplicit_QInstance_MovementArbiter();
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerArbiter(BSTScatterTable* table, void* entries, uint32_t hash, const BSFixedString& key, void* const& value, NoOpPreviousValueFunctor& functor);
void BSTScatterTableBase_Rehash_MovementArbiter(BSTScatterTable* table);
}

static inline uint32_t HashFixedString(const BSFixedString& str) {
    uint32_t crc;
    BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(str.data), 0);
    return crc;
}

static inline void InsertEntry(BSTScatterTable* table, const BSFixedString& key, void* const& value) {
    uint32_t hash = HashFixedString(key);
    NoOpPreviousValueFunctor functor;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerArbiter(table, table->entries, hash, key, value, functor)) {
        BSTScatterTableBase_Rehash_MovementArbiter(table);
    }
}

// Dynamic initializer for AutoRegisterMovementArbiterCreator<MovementPathManagerArbiter>.
// src: PC_PDB_2019 0x142b3a8f0
int InitMovementPathManagerArbiterCreator() {
    {
        if ((S4_MovementPathManagerArbiter & 1) == 0) {
            S4_MovementPathManagerArbiter |= 1;
            new (&typeString_MovementPathManagerArbiter) BSFixedString("Path Manager Arbiter");
            atexit(atexit_MovementPathManagerArbiter_QClassArbiterType_typeString);
        }
        autoRegisterPathManagerArbiter = const_cast<void*>(static_cast<const void*>(&AutoRegisterFactory_vftable_MovementPathManagerArbiter));
        void* creator = &autoRegisterPathManagerArbiter;
        BSTFactoryManager& mgr = BSTSingletonImplicit_QInstance_MovementArbiter();
        InsertEntry(&mgr.table, typeString_MovementPathManagerArbiter, creator);
        autoRegisterPathManagerArbiter = const_cast<void*>(static_cast<const void*>(&AutoRegisterMovementArbiterCreator_MovementPathManagerArbiter_vftable));
        MovementArbiter::RegisterSaveType(1, typeString_MovementPathManagerArbiter);
    }
    return atexit(atexit_autoRegisterPathManagerArbiter);
}
}   // namespace ns_init_autoRegisterPathManagerArbiter
