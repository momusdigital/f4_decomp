// Functions of bspathfinding/MovementControllerAI in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <type_traits>
#include <xmmintrin.h>
#include <utility>
#include <intrin.h>
#include <new>
#include "BSScrapArray.h"
#include "IMovementInterface.h"
#include "IMovementState.h"
#include "MemoryManager.h"
#include "BSIntrusiveRefCounted.h"
#include "BSReadWriteLock.h"
#include "BSTArray_inst.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/IMovementControllerRegisterInterface.h"
#include "shared/MovementAgent.h"
#include "shared/MovementArbiter.h"
#include "BSTSingletonImplicit.h"
#include "shared/BSPathingStreamRead.h"
#include "shared/IBSTCreator.h"
#include "types/MovementHandlerOutputDataLargeDelta.h"
#include "types/MovementTweenerOutputData.h"
#include "types/IMovementControllerDataTracker.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/BSPathingStreamWrite.h"

// @f4 0x1424ec480  bspathfinding/MovementControllerAI.cpp:178
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_MovementControllerAI_ctor {
#define BSTARRAY_SPECIAL_MEMBERS

struct MovementHandlerOutputDataSmallDelta;

// src: PC_PDB_2019, controller base layout
struct BSIntrusiveRefCounted {
protected:
    BSIntrusiveRefCounted() : refCount(0) {}

private:
    unsigned int refCount;  // src: reasoned name for the intrusive reference count
};


// src: PC_PDB_2019, inline-capacity controller arrays
template <unsigned int InlineBytes>
class BSTSmallArrayHeapAllocator {
protected:
    BSTSmallArrayHeapAllocator() : capacity(kInlineStorage) {}

private:
    enum { kInlineStorage = 1u << 31 };

    unsigned int capacity;  // src: reasoned name for capacity with the inline-storage flag
    union {
        void* heapStorage;
        typename std::aligned_storage<InlineBytes, __alignof(void*)>::type inlineStorage;
    };
};


template <class T, unsigned int Capacity>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * Capacity> > {};

// src: PC_PDB_2019, controller interface table
template <class Key, class Value>
struct BSTTuple {
    Key first;
    Value second;
};

// src: PC_PDB_2019 0x141b10910
class BSReadWriteLock {
public:
    BSReadWriteLock();

private:
    volatile uint64_t lockState;  // src: reasoned name for the packed lock state
};


class MovementControllerNullDataTracker : public IMovementControllerDataTracker {};


// src: PC_PDB_2019, controller layout and virtual methods
class MovementControllerAI : public IMovementControllerRegisterInterface, public BSIntrusiveRefCounted {
public:
    MovementControllerAI(unsigned int aMyID);
    virtual ~MovementControllerAI();
    virtual const IMovementInterface* GetInterface(const BSFixedString& name) const;
    virtual void UnregisterInterface(const BSFixedString& name);
    virtual void UpdateSmallDelta(float delta, MovementHandlerOutputDataSmallDelta& handlerOutput,
                                  MovementTweenerOutputData& tweenerOutput);
    virtual void UpdateLargeDelta(float delta, MovementHandlerOutputDataLargeDelta& handlerOutput,
                                  MovementTweenerOutputData& tweenerOutput);

private:
    class ActiveArbiterSmartPtr {
        MovementArbiter* arbiter;
    };

    class ActiveAgentSmartPtr {
        MovementAgent* agent;
    };

    BSTSmallArray<ActiveArbiterSmartPtr, 2> spArbitersA;
    BSTSmallArray<ActiveAgentSmartPtr, 1> spAgentsA;
    BSTSmallArray<BSTTuple<BSFixedString, IMovementInterface*>, 11> Interfaces;
    BSReadWriteLock InterfacesLock;
    unsigned int MyID;
    IMovementControllerDataTracker* pDataTracker;
};

// src: PC_PDB_2019 0x1424ec480
MovementControllerAI::MovementControllerAI(unsigned int aMyID)
    : InterfacesLock(BSReadWriteLock()),
      MyID(aMyID),
      pDataTracker(&BSTSingletonImplicit<MovementControllerNullDataTracker>::QInstance())
{
}
}   // namespace ns_MovementControllerAI_ctor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1424ec5a0  bspathfinding/MovementControllerAI.cpp:281
namespace ns_MovementControllerAI_UpdateSmallDelta {
class NiPoint3 {
public:
    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    float x, y, z;
};

class __declspec(align(16)) NiPoint3A {
public:
    NiPoint3A& operator=(const NiPoint3A& other)
    {
        _mm_store_ps(lanes, _mm_load_ps(other.lanes));
        return *this;
    }

private:
    float lanes[4];
};

struct MovementHandlerOutputDataSmallDelta {
    NiPoint3A movementAngles;
    NiPoint3A angularVelocity;
    __declspec(align(16)) float speed;
    __declspec(align(16)) float deltaTime;

    MovementHandlerOutputDataSmallDelta& operator=(const MovementHandlerOutputDataSmallDelta& other)
    {
        movementAngles = other.movementAngles;
        angularVelocity = other.angularVelocity;
        speed = other.speed;
        deltaTime = other.deltaTime;
        return *this;
    }
};

struct MovementTweenerOutputData {
    NiPoint3 additiveVelocity;
    NiPoint3 additiveRotation;
};

namespace VelocityObstacle {
class ObstacleMovingSphere;
class ObstaclePolygon;
}


template <class T, class Allocator, unsigned Capacity>
class BSTObjectArena {
public:
    ~BSTObjectArena();

private:
    char arenaStorage[0x40];
};

struct MovementUpdateDataSmallDelta {
    explicit MovementUpdateDataSmallDelta(float deltaTime);

    char updateHeader[0x10];
    BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32> movingObstacles;
    BSTObjectArena<VelocityObstacle::ObstaclePolygon, BSTObjectArenaScrapAlloc, 32> polygonObstacles;
    char handlerData[0x60];
    MovementHandlerOutputDataSmallDelta handlerOutput;
    MovementTweenerOutputData tweenerOutput;
};


class MovementArbiter {
public:
    virtual ~MovementArbiter();
    virtual const BSFixedString& GetArbiterType() const;
    virtual const BSFixedString& GetArbiterName() const;
    virtual uint8_t GetSaveType() const;
    virtual void RegisterWithController(IMovementControllerRegisterInterface& controller);
    virtual void UnregisterFromController(IMovementControllerRegisterInterface& controller);
    virtual void Activate();
    virtual void Deactivate();
    virtual void UpdateSmallDelta(MovementUpdateDataSmallDelta& update);
};

class MovementPostUpdateArbiter {
public:
    virtual ~MovementPostUpdateArbiter();
    virtual void UpdateSmallDelta(MovementUpdateDataSmallDelta& update);
};

template <unsigned Bytes>
class BSTSmallArrayHeapAllocator {
protected:
    const void* GetData() const { return usesLocalStorage ? local : heap; }

private:
    uint32_t capacity : 31;
    uint32_t usesLocalStorage : 1;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
};

template <class T, unsigned N>
class BSTSmallArray : private BSTSmallArrayHeapAllocator<sizeof(T) * N>, private BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(GetData())[index]; }
};

class MovementControllerAI {
public:
    virtual ~MovementControllerAI();
    virtual void Reset();
    virtual const IMovementInterface* GetInterface(const BSFixedString&) const;
    virtual void RegisterInterface();
    virtual void UnregisterInterface(const BSFixedString&);
    virtual void GetMovementState();
    virtual void Update();
    virtual void UpdateSmallDelta(float deltaTime, MovementHandlerOutputDataSmallDelta& handlerOutput,
                                  MovementTweenerOutputData& tweenerOutput);
    virtual void UpdateLargeDelta(float deltaTime, MovementHandlerOutputDataLargeDelta& output);
    virtual void BeginUpdate();
    virtual void EndUpdate();

private:
    class ActiveArbiterSmartPtr {
    public:
        MovementArbiter* Get() const { return reinterpret_cast<MovementArbiter*>(pointerAndActive & ~uintptr_t(1)); }
        bool IsActive() const { return (pointerAndActive & 1) != 0; }

    private:
        uintptr_t pointerAndActive;
    };

    uint32_t refCount;
    BSTSmallArray<ActiveArbiterSmartPtr, 2> arbiters;
    char controllerData[0xe8];
    MovementPostUpdateArbiter* postUpdateArbiter;
};

// src: PC_PDB_2019 0x1424ec5a0
void MovementControllerAI::UpdateSmallDelta(float afDeltaTime, MovementHandlerOutputDataSmallDelta& arRetData,
                                            MovementTweenerOutputData& arOutTweenerData)
{
    BeginUpdate();
    MovementUpdateDataSmallDelta updateData(afDeltaTime);
    for (uint32_t index = 0; index < arbiters.GetSize(); ++index) {
        MovementArbiter* arbiter = arbiters[index].Get();
        if (arbiters[index].IsActive())
            arbiter->UpdateSmallDelta(updateData);
    }
    if (postUpdateArbiter)
        postUpdateArbiter->UpdateSmallDelta(updateData);

    arRetData = updateData.handlerOutput;
    arOutTweenerData = updateData.tweenerOutput;
    EndUpdate();
}
}   // namespace ns_MovementControllerAI_UpdateSmallDelta

// @f4 0x1424ec860  bspathfinding/MovementControllerAI.cpp:200
namespace ns_MovementControllerAI_RegisterInterface {
void BSReadWriteLock_LockForWrite(void* lock);
void BSReadWriteLock_UnlockWrite(void* lock);
bool BSTArray_Add_IMovementInterface(void* table, void* key, void* value);

struct LockGuard {
    LockGuard(void* lock) : held(lock)
    {
        BSReadWriteLock_LockForWrite(lock);
    }

    ~LockGuard()
    {
        if (held != 0)
            BSReadWriteLock_UnlockWrite(held);
    }

    void* held;
};

struct MovementControllerAI {
    char unk000[0x48];
    char table[0xc0];
    char unk108[0x08];
};

bool MovementControllerAI_RegisterInterface(MovementControllerAI* self, void* arInterfaceType, void* arInterface)
{
    LockGuard guard(&self->unk108);
    BSTArray_Add_IMovementInterface(&self->table, arInterfaceType, arInterface);
    return true;
}
}   // namespace ns_MovementControllerAI_RegisterInterface

// @f4 0x1424eca50  bspathfinding/MovementControllerAI.cpp:245
namespace ns_MovementControllerAI_UnregisterInterface {
void BSReadWriteLock_LockForWrite(void*);
void BSReadWriteLock_UnlockWrite(void*);


// One registered interface: its type name and the interface.
struct InterfaceEntry {
    BSFixedString type;
    void* pInterface;
};

// The interface list: a small array whose high capacity bit marks the inline buffer in use.
struct InterfaceArray {
    uint32_t capacity;
    uint32_t pad04;
    union {
        InterfaceEntry* heap;
        InterfaceEntry local[11];
    };
    uint32_t size;
};

void BSTArray_Remove_IMovementInterface(InterfaceArray* array, uint32_t index, uint32_t count);

// Holds a read-write lock for writing while in scope.
struct WriteLockGuard {
    explicit WriteLockGuard(void* lock) : pLock(lock) { BSReadWriteLock_LockForWrite(pLock); }
    ~WriteLockGuard() { if (pLock) BSReadWriteLock_UnlockWrite(pLock); }
    void* pLock;
};

// The movement controller's interface registry.
struct MovementControllerAI {
    void MovementControllerAI_UnregisterInterface(const BSFixedString& arInterfaceType);

    uint8_t pad00[0x48];
    InterfaceArray Interfaces;
    uint8_t InterfacesLock[8];
};

// src: PC_PDB_2019 0x1424eca50
// Removes the interface registered under the given type name.
void MovementControllerAI::MovementControllerAI_UnregisterInterface(const BSFixedString& arInterfaceType)
{
    WriteLockGuard guard(InterfacesLock);
    InterfaceArray& interfaces = Interfaces;
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < interfaces.size && index == 0xFFFFFFFF; ++i) {
        InterfaceEntry* items = (interfaces.capacity & 0x80000000) ? interfaces.local : interfaces.heap;
        if (arInterfaceType.pData == items[i].type.pData) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        BSTArray_Remove_IMovementInterface(&interfaces, index, 1);
    }
}
}   // namespace ns_MovementControllerAI_UnregisterInterface

// @f4 0x1424ecb00  bspathfinding/MovementControllerAI.cpp:484
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_MovementControllerAI_LoadSet {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1424ecb00 (function name, parameter and local names, layouts)

class IMovementDebugRenderingInterface;

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->refCount);
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(arOther.pObject)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->refCount);
    }
    ~BSTSmartPointer()
    {
        T* pOld = pObject; // Q14: the pointer read once, so the release tests it once
        if (pOld)
        {
            if (_InterlockedDecrement(&pOld->refCount) == 0)
                delete pOld;
        }
    }
    BSTSmartPointer& operator=(T* apObject)
    {
        T* pOld = pObject;
        pObject = apObject;
        if (pObject)
            _InterlockedIncrement(&pObject->refCount);
        if (pOld)
        {
            if (_InterlockedDecrement(&pOld->refCount) == 0)
                delete pOld;
        }
        return *this;
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

class MovementAgent;

// src: PDB 1.10.155 (virtual slots)
class MovementArbiter
{
public:
    virtual ~MovementArbiter();
    virtual const BSFixedString& GetPipelineStage() const;
    virtual const BSFixedString& GetArbiterType() const;
    virtual unsigned char GetArbiterSaveType() const;
    virtual void RegisterWithController(IMovementControllerRegisterInterface& arController);
    virtual IMovementDebugRenderingInterface* GetDebugRenderingInterface();
    virtual void Activate();
    virtual void Init(BSPathingStreamRead& arStream);
    virtual void UpdateSmallDelta(float afTime);
    virtual void UpdateLargeDelta(float afTime);
    virtual void Kill();
    virtual void Deactivate();
    virtual void UnregisterWithController();
    virtual void SaveGame(BSPathingStreamWrite& arStream);
    virtual void LoadGame(BSPathingStreamRead& arStream);
    virtual bool AddAgent(const BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>& arAgent);
    virtual bool RemoveAgent(const BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>& arAgent);
    virtual void RemoveAllAgents();

    long refCount;
    const IMovementState* pMovementState;
};

// src: PDB 1.10.155 (virtual slots)
class MovementAgent
{
public:
    virtual ~MovementAgent();
    virtual const BSFixedString& GetAgentType() const;
    virtual unsigned char GetAgentSaveType() const;
    virtual void* GetPipelineStageInterface(const BSFixedString& arStage);
    virtual void RegisterWithController(IMovementControllerRegisterInterface& arController);
    virtual IMovementDebugRenderingInterface* GetDebugRenderingInterface();
    virtual void Activate();
    virtual void Init(BSPathingStreamRead& arStream);
    virtual void Kill();
    virtual void Deactivate();
    virtual void UnregisterWithController();

    long refCount;
    const IMovementState* pMovementState;
};

// The small-array block: a 31-bit capacity and a 1-bit in-place flag in the first word, then the in-place
// buffer or the heap pointer.  src: PC_PDB_2019 (sizes, names); the bit split is read from this function's code
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();
    void Adopt(BSTSmallArrayHeapAllocatorCore& arOther, unsigned int auiCount, unsigned int auiItemSize, unsigned int auiLocalSize);

    unsigned int uiAllocSize : 31;
    unsigned int uiLocal : 1;
};

template <int ByteCount>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    BSTSmallArrayHeapAllocator()
    {
        BSTSmallArrayHeapAllocatorCore* ap[1] = { this };
        ap[0]->uiAllocSize = 0;
        uiLocal = 1;
    }
    __forceinline void* QBuffer() { const void* _q0 = Buffer.local; (void)_q0; const void* _q1 = Buffer.local; (void)_q1; const void* _q2 = Buffer.local; (void)_q2; const void* _q3 = Buffer.local; (void)_q3; const void* _q4 = Buffer.local; (void)_q4; const void* _q5 = Buffer.local; (void)_q5; return uiLocal ? Buffer.local : Buffer.pHeap; }
    __forceinline const void* QBuffer() const { const void* _q0 = Buffer.local; (void)_q0; const void* _q1 = Buffer.local; (void)_q1; const void* _q2 = Buffer.local; (void)_q2; const void* _q3 = Buffer.local; (void)_q3; const void* _q4 = Buffer.local; (void)_q4; const void* _q5 = Buffer.local; (void)_q5; return uiLocal ? Buffer.local : Buffer.pHeap; }
    unsigned int QAllocSize() const { return uiAllocSize; }

    union
    {
        unsigned char local[ByteCount];
        void* pHeap;
    } Buffer;
};

template <class ElementType, class AllocatorType>
class BSTArray : public AllocatorType, public BSTArrayBase
{
public:
    BSTArray(unsigned int auiCount)
    {
        BSTArrayAllocatorFunctor<AllocatorType> functor(this);
        BSTArrayBase::InitialReserve(functor, auiCount, sizeof(ElementType));
    }
    ~BSTArray()
    {
        if (AllocatorType::QBuffer())
        {
            unsigned int count = size;
            ElementType* pItems = static_cast<ElementType*>(AllocatorType::QBuffer());
            for (unsigned int item = 0; item < count; ++item)
                pItems[item].~ElementType();
            AllocatorType::Deallocate();
            size = 0;
        }
    }

    unsigned int QSize() const { return size; }
    ElementType& operator[](unsigned int auiIndex) { return static_cast<ElementType*>(AllocatorType::QBuffer())[auiIndex]; }
    const ElementType& operator[](unsigned int auiIndex) const { return static_cast<const ElementType*>(AllocatorType::QBuffer())[auiIndex]; }

    // Q14: our own helper: the first index the predicate accepts (the scan stops once one is found)
    template <class Predicate, class Argument>
    unsigned int FindAgent(Predicate apfnPredicate, const Argument& arArgument) const
    {
        unsigned int index = static_cast<unsigned int>(-1);
        unsigned int count = size;
        unsigned int i = 0;
        if (count)
        {
            size_t off = 0;
            do
            {
                if (index != -1)
                    break;
                const ElementType* pItem = reinterpret_cast<const ElementType*>(static_cast<const char*>(AllocatorType::QBuffer()) + off);
                if (apfnPredicate(*pItem, arArgument))
                    index = i;
                ++i;
                off += sizeof(ElementType);
            } while (i < count);
        }
        return index;
    }

    template <class Predicate, class Argument>
    unsigned int Find(Predicate apfnPredicate, const Argument& arArgument) const
    {
        unsigned int index = static_cast<unsigned int>(-1);
        unsigned int count = size;
        for (unsigned int i = 0; i < count && index == -1; ++i)
        {
            if (apfnPredicate((*this)[i], arArgument))
                index = i;
        }
        return index;
    }

    template <class ItemType>
    unsigned int Add(const ItemType& arItem)
    {
        unsigned int index;
        {
            BSTArrayAllocatorFunctor<AllocatorType> functor(this); // Q14: the functor's scope ends with the call
            index = BSTArrayBase::AddUninitialized(functor, AllocatorType::QAllocSize(), sizeof(ElementType));
        }
        if (index != -1)
        {
            ElementType* pItem = &(*this)[index];
            if (pItem)
                new (pItem) ElementType(arItem);
        }
        return index;
    }

    // the game's out-of-line append of a smart pointer with an active flag (declared only)
    template <class ItemType, class FlagType>
    unsigned int Add(ItemType aItem, FlagType aFlag);

    void RemoveFast(unsigned int auiIndex, unsigned int auiCount)
    {
        unsigned int moveCount = auiCount;
        if (size - auiIndex - auiCount < moveCount)
            moveCount = size - auiIndex - auiCount;
        ElementType* pItem = &(*this)[auiIndex];
        for (unsigned int count = auiCount; count; --count)
        {
            pItem->~ElementType();
            ++pItem;
        }
        unsigned int sourceIndex = QSize() - moveCount; // Q14: the source index computed before the buffer is read
        BSTArrayBase::MoveItems(AllocatorType::QBuffer(), auiIndex, sourceIndex, moveCount, sizeof(ElementType));
        size -= auiCount;
    }

    // Q14: our own helper: releases the items and empties the array, keeping the block
    void Clear()
    {
        if (AllocatorType::QBuffer())
        {
            unsigned int count = size;
            ElementType* pItems = static_cast<ElementType*>(AllocatorType::QBuffer());
            for (unsigned int item = 0; item < count; ++item)
                pItems[item].~ElementType();
            size = 0;
        }
    }
};

template <class ElementType, unsigned int LocalCount>
class BSTSmallArray : public BSTArray<ElementType, BSTSmallArrayHeapAllocator<LocalCount * sizeof(ElementType)> >
{
public:
    BSTSmallArray(unsigned int auiCount) : BSTArray<ElementType, BSTSmallArrayHeapAllocator<LocalCount * sizeof(ElementType)> >(auiCount) {}

    // Q14: our own helper: empties this array and takes over the other one's block and items
    void Adopt(BSTSmallArray& arOther)
    {
        this->Clear();
        BSTSmallArrayHeapAllocatorCore::Adopt(arOther, arOther.size, sizeof(ElementType), LocalCount * sizeof(ElementType));
        this->size = arOther.size;
        arOther.size = 0;
    }
};

template <class ElementType>
class BSScrapArray : public BSTArray<ElementType, BSScrapArrayAllocator>
{
public:
    BSScrapArray(unsigned int auiCount) : BSTArray<ElementType, BSScrapArrayAllocator>(auiCount) {}
};

struct MovementControllerLoadedSetDescription
{
    BSTSmallArray<BSFixedString, 8> Arbiters;
    BSTSmallArray<BSFixedString, 32> Agents;
};


// The creator table of the agent factory manager (a scatter table with 64 entries in place).  src: reasoned
struct AgentFactoryEntry
{
    BSFixedString key;
    IBSTCreator<MovementAgent>* pCreator;
    AgentFactoryEntry* pNext;
};

struct AgentFactoryManager
{
    IBSTCreator<MovementAgent>* GetFactory(const BSFixedString& arName);
    static MovementAgent* Create(const BSFixedString& arName);

    unsigned int unknown000;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiCapacity;
    unsigned __int64 unknown010;
    AgentFactoryEntry* pSentinel;
    AgentFactoryEntry localEntries[64];
    AgentFactoryEntry* pEntries;
};

struct ArbiterFactoryManager;
IBSTCreator<MovementArbiter>* BSTFactoryManager_GetFactory_MovementArbiter(ArbiterFactoryManager* apManager, const BSFixedString& arName); // its GetFactory

// The arbiter factory manager, a stand-in with only its create.  src: reasoned
struct ArbiterFactoryManager
{
    static MovementArbiter* Create(const BSFixedString& arName);
};

ArbiterFactoryManager* BSTSingletonImplicit_QInstance_MovementArbiter(); // the arbiter factory manager's QInstance

// Q14: the factory manager's create, a stand-in: the arbiter manager's lookup is the out-of-line one
inline MovementArbiter* ArbiterFactoryManager::Create(const BSFixedString& arName)
{
    MovementArbiter* pArbiter = 0;
    IBSTCreator<MovementArbiter>* pCreator = BSTFactoryManager_GetFactory_MovementArbiter(BSTSingletonImplicit_QInstance_MovementArbiter(), arName);
    if (pCreator)
        pArbiter = pCreator->Create();
    return pArbiter;
}

void BSCRC32_GenerateCRC_uint64(unsigned int& arCRC, unsigned __int64 auiKey, unsigned int auiSeed); // BSCRC32::GenerateCRC
AgentFactoryManager* BSTSingletonImplicit_QInstance_MovementAgent(); // the agent factory manager's QInstance

// Q14: the scatter-table lookup the game inlines, a stand-in reading what the real one reads
inline IBSTCreator<MovementAgent>* AgentFactoryManager::GetFactory(const BSFixedString& arName)
{
    unsigned int crc;
    BSCRC32_GenerateCRC_uint64(crc, reinterpret_cast<unsigned __int64>(arName.pData), 0);
    AgentFactoryEntry* pFound = 0;
    if (pEntries)
    {
        AgentFactoryEntry* pEntry = &pEntries[crc & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            bool bDone = false;
            do
            {
                if (pEntry->key.pData == arName.pData)
                {
                    pFound = pEntry;
                    bDone = true;
                }
                else
                {
                    pEntry = pEntry->pNext;
                    if (!pEntry || pEntry == pSentinel)
                        bDone = true;
                }
            } while (!bDone);
        }
    }
    return pFound ? pFound->pCreator : 0;
}

// Q14: the factory manager's create, a stand-in over the inlined lookup above
inline MovementAgent* AgentFactoryManager::Create(const BSFixedString& arName)
{
    MovementAgent* pAgent = 0;
    IBSTCreator<MovementAgent>* pCreator = BSTSingletonImplicit_QInstance_MovementAgent()->GetFactory(arName);
    if (pCreator)
        pAgent = pCreator->Create();
    return pAgent;
}

bool FindArbiterByNameFunctor(const MovementArbiter* apArbiter, const BSFixedString& arStage); // `anonymous namespace'::FindArbiterByStageFunctor
bool FindAgentByNameFunctor(const MovementAgent* apAgent, const BSFixedString& arName); // `anonymous namespace'::FindAgentByNameFunctor

class MovementControllerAI
{
public:
    // A pointer whose low bit marks the arbiter active.  src: PC_PDB_2019 (class name); the bit is read from the code
    class ActiveArbiterSmartPtr
    {
    public:
        ActiveArbiterSmartPtr(const ActiveArbiterSmartPtr& arOther)
        {
            MovementArbiter* pObject = arOther.QPtr();
            uiStorage = reinterpret_cast<unsigned __int64>(pObject);
            if (pObject)
                _InterlockedIncrement(&pObject->refCount);
            uiStorage = arOther.uiStorage;
        }
        ~ActiveArbiterSmartPtr()
        {
            uiStorage &= ~static_cast<unsigned __int64>(1);
            MovementArbiter* pObject = reinterpret_cast<MovementArbiter*>(uiStorage);
            if (pObject)
            {
                if (_InterlockedDecrement(&pObject->refCount) == 0)
                    delete pObject;
            }
        }
        bool QActive() const { return (uiStorage & 1) != 0; }
        MovementArbiter* QPtr() const { return reinterpret_cast<MovementArbiter*>(uiStorage & ~static_cast<unsigned __int64>(1)); }
        MovementArbiter* operator->() const { return QPtr(); }
        operator MovementArbiter*() const { return QPtr(); }

        unsigned __int64 uiStorage;
    };

    // A pointer whose low bit marks the agent active.  src: PC_PDB_2019 (class name); the bit is read from the code
    class ActiveAgentSmartPtr
    {
    public:
        ActiveAgentSmartPtr(const ActiveAgentSmartPtr& arOther)
        {
            MovementAgent* pObject = arOther.QPtr();
            uiStorage = reinterpret_cast<unsigned __int64>(pObject);
            if (pObject)
                _InterlockedIncrement(&pObject->refCount);
            uiStorage = arOther.uiStorage;
        }
        ~ActiveAgentSmartPtr()
        {
            uiStorage &= ~static_cast<unsigned __int64>(1);
            MovementAgent* pObject = reinterpret_cast<MovementAgent*>(uiStorage);
            if (pObject)
            {
                if (_InterlockedDecrement(&pObject->refCount) == 0)
                    delete pObject;
            }
        }
        bool QActive() const { return (uiStorage & 1) != 0; }
        MovementAgent* QPtr() const { return reinterpret_cast<MovementAgent*>(uiStorage & ~static_cast<unsigned __int64>(1)); }
        MovementAgent* operator->() const { return QPtr(); }
        operator MovementAgent*() const { return QPtr(); }

        unsigned __int64 uiStorage;
    };

    virtual ~MovementControllerAI();

    bool LoadSet(const MovementControllerLoadedSetDescription& arSetDescription);

    unsigned int uiRefCount;
    unsigned int unknown00c;
    BSTSmallArray<ActiveArbiterSmartPtr, 2> spArbitersA;
    BSTSmallArray<ActiveAgentSmartPtr, 1> spAgentsA;
};


// src: PC_PDB_2019 0x1424ecb00
bool MovementControllerAI::LoadSet(const MovementControllerLoadedSetDescription& arSetDescription)
{
    bool result = true;
    BSScrapArray<BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount> > oldArbitersStillValid(spArbitersA.QSize());
    BSTSmallArray<ActiveArbiterSmartPtr, 2> newArbiterArray(arSetDescription.Arbiters.QSize());

    for (unsigned int i = 0; i < arSetDescription.Arbiters.QSize() && result; ++i)
    {
        unsigned int index = spArbitersA.Find(FindArbiterByNameFunctor, arSetDescription.Arbiters[i]);
        if (index != -1)
        {
            if (spArbitersA[index].QActive())
                oldArbitersStillValid.Add(spArbitersA[index].QPtr());
            newArbiterArray.Add(spArbitersA[index]);
            spArbitersA.RemoveFast(index, 1);
        }
        else
        {
            BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount> spArbiter(ArbiterFactoryManager::Create(arSetDescription.Arbiters[i]));
            result = spArbiter != 0;
            if (result)
                newArbiterArray.Add(spArbiter, false);
        }
    }

    if (result)
    {
        for (unsigned int i = 0; i < spArbitersA.QSize(); ++i)
        {
            spArbitersA[i]->RemoveAllAgents();
            spArbitersA[i]->Kill();
            spArbitersA[i]->Deactivate();
            spArbitersA[i]->UnregisterWithController();
        }
        spArbitersA.Adopt(newArbiterArray);

        BSTSmallArray<ActiveAgentSmartPtr, 1> newAgentArray(arSetDescription.Agents.QSize());
        for (unsigned int i = 0; i < arSetDescription.Agents.QSize() && result; ++i)
        {
            unsigned int index = spAgentsA.FindAgent(FindAgentByNameFunctor, arSetDescription.Agents[i]);
            if (index != -1)
            {
                newAgentArray.Add(spAgentsA[index]);
                spAgentsA.RemoveFast(index, 1);
            }
            else
            {
                BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount> spAgent(AgentFactoryManager::Create(arSetDescription.Agents[i]));
                result = spAgent != 0;
                if (result)
                    newAgentArray.Add(spAgent, false);
            }
        }

        if (result)
        {
            for (unsigned int i = 0; i < spAgentsA.QSize(); ++i)
            {
                ActiveAgentSmartPtr* pBuf = static_cast<ActiveAgentSmartPtr*>(spAgentsA.QBuffer());
                if (pBuf[i].QActive())
                {
                    for (unsigned int j = 0; j < oldArbitersStillValid.QSize(); ++j)
                    {
                        MovementArbiter* pArbiter = oldArbitersStillValid[j];
                        { ActiveAgentSmartPtr* pB = static_cast<ActiveAgentSmartPtr*>(spAgentsA.QBuffer()); pArbiter->RemoveAgent(pB[i].QPtr()); }
                    }
                }
                { ActiveAgentSmartPtr* pB = static_cast<ActiveAgentSmartPtr*>(spAgentsA.QBuffer()); pB[i]->Kill(); }
                spAgentsA[i]->Deactivate();
                { ActiveAgentSmartPtr* pB = static_cast<ActiveAgentSmartPtr*>(spAgentsA.QBuffer()); pB[i]->UnregisterWithController(); }
            }
            spAgentsA.Adopt(newAgentArray);
        }
    }
    return result;
}
}   // namespace ns_MovementControllerAI_LoadSet
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1424ed550  bspathfinding/MovementControllerAI.cpp:836
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_MovementControllerAI_ActivateSet {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(unsigned __int64 aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x1424ed550 (function name, parameter name)
// src: PDB 1.10.155 (class, member and local names, layouts, prototypes)

namespace BSContainer {
enum ForEachResult
{
    Stop = 0,
    Continue = 1
};
}

template <class TFirstElement, class TSecondElement>
struct BSTTuple
{
    BSTTuple() {}
    BSTTuple(const BSTTuple& other) : First(other.First), Second(other.Second) {}
    BSTTuple& operator=(const BSTTuple& other)
    {
        First = other.First;
        Second = other.Second;
        return *this;
    }

    TFirstElement First;
    TSecondElement Second;
};


// A private stand-in for the scrap array until include/ has the full template; the base and allocator are the shared ones.
template <class ElementType, class AllocatorType>
class BSTArray : public AllocatorType, public BSTArrayBase
{
public:
    BSTArray() {}
    BSTArray(unsigned int count)
    {
        BSTArrayAllocatorFunctor<AllocatorType> functor(this);
        BSTArrayBase::InitialReserve(functor, count, sizeof(ElementType));
    }
    ~BSTArray()
    {
        if (AllocatorType::QBuffer())
        {
            AllocatorType::Deallocate();
            BSTArrayBase::size = 0;
        }
    }

    unsigned int QSize() const { return BSTArrayBase::size; }
    unsigned int QAllocSize() const { return AllocatorType::QAllocSize(); }
    bool InitialReserve(unsigned int count)
    {
        return BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<AllocatorType>(this), count, sizeof(ElementType));
    }
    bool SetAllocSize(unsigned int newCapacity)
    {
        return BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<AllocatorType>(this), QAllocSize(), newCapacity, sizeof(ElementType));
    }
    unsigned int AddUninitialized()
    {
        BSTArrayAllocatorFunctor<AllocatorType> functor(this);
        return BSTArrayBase::AddUninitialized(functor, QAllocSize(), sizeof(ElementType));
    }
    unsigned int Add(const ElementType& item)
    {
        unsigned int index = AddUninitialized();
        if (index != -1)
        {
            ElementType* destinationItem = &(*this)[index];
            if (destinationItem)
                *destinationItem = item;
        }
        return index;
    }
     template <class OtherElementType, class OtherAllocatorType>
    bool AppendTo(BSTArray<OtherElementType, OtherAllocatorType>& destination) const;
    BSTArrayConstIterator<ElementType> begin() const { return BSTArrayConstIterator<ElementType>(QSize() == 0 ? 0 : (const ElementType*)AllocatorType::data); }
    BSTArrayConstIterator<ElementType> end() const { return BSTArrayConstIterator<ElementType>(QSize() == 0 ? 0 : (const ElementType*)AllocatorType::data + QSize()); }
    ElementType& operator[](unsigned int index) { return ((ElementType*)AllocatorType::QBuffer())[index]; }
    const ElementType& operator[](unsigned int index) const { return ((const ElementType*)AllocatorType::data)[index]; }
};

template <class ElementType>
class BSScrapArray : public BSTArray<ElementType, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
    BSScrapArray(unsigned int count) : BSTArray<ElementType, BSScrapArrayAllocator>(count) {}
};

// A private stand-in for the small-array heap block until include/ has its accessors; layouts from the PDB member offsets.
// src: PDB 1.10.155 (member offsets)
template <int ByteCount>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return isLocal ? inlineBuffer : heapBuffer; }
    const void* QBuffer() const { return isLocal ? inlineBuffer : heapBuffer; }

    unsigned int allocSize : 31; // the capacity and the in-place flag share the first word (the flag is its top bit)
    unsigned int isLocal : 1;
    unsigned int unknown004;
    union
    {
        unsigned char inlineBuffer[ByteCount];
        void* heapBuffer;
    };
};

template <class ElementType, unsigned int ElementCount>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<ElementCount * sizeof(ElementType)>, public BSTArrayBase
{
public:
    BSTSmallArray() {}
    unsigned int QSize() const { return BSTArrayBase::size; }
    ElementType& operator[](unsigned int index) { return ((ElementType*)BSTSmallArrayHeapAllocator<ElementCount * sizeof(ElementType)>::QBuffer())[index]; }
    const ElementType& operator[](unsigned int index) const { return ((const ElementType*)BSTSmallArrayHeapAllocator<ElementCount * sizeof(ElementType)>::QBuffer())[index]; }
};

class MovementControllerAI;

// A private stand-in until include/ has it; the buffer, cursor and size are read from the description elements in the game copy.
class BSPathingStreamRead
{
public:
    virtual ~BSPathingStreamRead() {}
};

class BSPathingStreamSimpleBufferRead : public BSPathingStreamRead
{
public:
    virtual ~BSPathingStreamSimpleBufferRead() {}
    BSPathingStreamSimpleBufferRead(const void* buffer, unsigned int size) : pBuffer(buffer), pCurrent(buffer), uiSize(size) {}

    const void* pBuffer;
    const void* pCurrent;
    unsigned int uiSize;
    unsigned int unknown01c;
};

// The description of one arbiter or agent in the set to activate; layout from the offsets this function touches, otherwise unproven.
struct MovementControllerActiveSetDescription
{
    struct Description
    {
        BSFixedString name;
        BSFixedString interfaceName;
        const void* buffer;
        unsigned int size;
        unsigned int unknown01c;
    };

    BSTSmallArray<Description, 8> Arbiters;
    BSTSmallArray<Description, 32> Agents;
};

class MovementArbiter;
class MovementAgent;


// src: PC_PDB_2019 (bases and member offsets)
class MovementControllerAI : public IMovementControllerRegisterInterface, public BSIntrusiveRefCounted
{
public:
    class ActiveArbiterSmartPtr
    {
    public:
        ActiveArbiterSmartPtr(const ActiveArbiterSmartPtr& other);
        ~ActiveArbiterSmartPtr();
        MovementArbiter* operator->();

        MovementArbiter* pPtr;
    };

    class ActiveAgentSmartPtr
    {
    public:
        ActiveAgentSmartPtr(const ActiveAgentSmartPtr& other);
        ~ActiveAgentSmartPtr();
        MovementAgent* operator->();

        MovementAgent* pPtr;
    };

    struct KillAgentFunctor
    {
        KillAgentFunctor(MovementControllerAI& movementController, const BSScrapArray<BSTTuple<unsigned int, unsigned int>>& arbitersActiveInDescription)
            : rMovementController(movementController), rArbitersActiveInDescription(arbitersActiveInDescription)
        {
        }
        BSContainer::ForEachResult operator()(ActiveAgentSmartPtr& agent);

        MovementControllerAI& rMovementController;
        const BSScrapArray<BSTTuple<unsigned int, unsigned int>>& rArbitersActiveInDescription;
    };

    virtual ~MovementControllerAI();
    virtual bool RegisterInterface(const BSFixedString& name, IMovementInterface& movementInterface);
    virtual IMovementInterface* GetInterface(const BSFixedString& name);
    virtual const IMovementInterface* GetInterface(const BSFixedString& name) const;

private:
    bool BuildDescriptionDeltas(const MovementControllerActiveSetDescription& setDescription, BSScrapArray<unsigned int>& arbitersActiveNotInDescription, BSScrapArray<unsigned int>& agentsActiveNotInDescription, BSScrapArray<BSTTuple<unsigned int, unsigned int>>& arbitersActiveInDescription, BSScrapArray<BSTTuple<unsigned int, unsigned int>>& agentsActiveInDescription, BSScrapArray<unsigned int>& arbitersNotActiveNotInDescription, BSScrapArray<unsigned int>& agentsNotActiveNotInDescription, BSScrapArray<BSTTuple<unsigned int, unsigned int>>& arbitersNotActiveInDescription, BSScrapArray<BSTTuple<unsigned int, unsigned int>>& agentsNotActiveInDescription);
    static BSContainer::ForEachResult KillArbiter(ActiveArbiterSmartPtr& arbiter);

public:
    bool ActivateSet(const MovementControllerActiveSetDescription& arSetDescription);

    BSTSmallArray<ActiveArbiterSmartPtr, 2> spArbitersA;                          // 0x10
    BSTSmallArray<ActiveAgentSmartPtr, 1> spAgentsA;                              // 0x30
    BSTSmallArray<BSTTuple<BSFixedString, IMovementInterface*>, 11> Interfaces;   // 0x48
    BSReadWriteLock InterfacesLock;                                               // 0x108
    unsigned int MyID;                                                            // 0x110
    IMovementControllerDataTracker* pDataTracker;                                 // 0x118
};

// A private stand-in until include/ has it; only the slots this function calls and the fields it touches are declared.
class MovementArbiter
{
public:
    virtual ~MovementArbiter();
    virtual void GetPipelineStage();
    virtual const BSFixedString& GetArbiterType() const;
    virtual void GetArbiterSaveType();
    virtual void RegisterWithController(IMovementControllerRegisterInterface& movementController);
    virtual void GetDebugRenderingInterface();
    virtual void Activate();
    virtual void Init(BSPathingStreamRead& initStream);
    virtual void UpdateSmallDelta();
    virtual void UpdateLargeDelta();
    virtual void Kill();
    virtual void Deactivate();
    virtual void UnregisterWithController();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void AddAgent(MovementControllerAI::ActiveAgentSmartPtr& agent);

    long refCount;
    unsigned int unknown00c;
    const IMovementState* pMovementState;
};

class MovementAgent
{
public:
    virtual ~MovementAgent();
    virtual const BSFixedString& GetAgentType() const;
    virtual void GetAgentSaveType();
    virtual void GetPipelineStageInterface();
    virtual void RegisterWithController(IMovementControllerRegisterInterface& movementController);
    virtual void GetDebugRenderingInterface();
    virtual void Activate();
    virtual void Init(BSPathingStreamRead& initStream);

    long refCount;
    unsigned int unknown00c;
    const IMovementState* pMovementState;
};

MovementControllerAI::ActiveArbiterSmartPtr::ActiveArbiterSmartPtr(const ActiveArbiterSmartPtr& other)
{
    pPtr = (MovementArbiter*)((unsigned __int64)other.pPtr & ~(unsigned __int64)1);
    if (pPtr)
        _InterlockedIncrement(&pPtr->refCount);
}

MovementControllerAI::ActiveArbiterSmartPtr::~ActiveArbiterSmartPtr()
{
    MovementArbiter* pObject = pPtr; // Q14: the pointer read once, so the release tests it once
    if (pObject)
    {
        if (_InterlockedDecrement(&pObject->refCount) == 0)
            delete pObject;
    }
}

MovementArbiter* MovementControllerAI::ActiveArbiterSmartPtr::operator->()
{
    return (MovementArbiter*)((unsigned __int64)pPtr & ~(unsigned __int64)1);
}

MovementControllerAI::ActiveAgentSmartPtr::ActiveAgentSmartPtr(const ActiveAgentSmartPtr& other)
{
    pPtr = (MovementAgent*)((unsigned __int64)other.pPtr & ~(unsigned __int64)1);
    if (pPtr)
        _InterlockedIncrement(&pPtr->refCount);
}

MovementControllerAI::ActiveAgentSmartPtr::~ActiveAgentSmartPtr()
{
    MovementAgent* pObject = pPtr; // Q14: the pointer read once, so the release tests it once
    if (pObject)
    {
        if (_InterlockedDecrement(&pObject->refCount) == 0)
            delete pObject;
    }
}

MovementAgent* MovementControllerAI::ActiveAgentSmartPtr::operator->()
{
    return (MovementAgent*)((unsigned __int64)pPtr & ~(unsigned __int64)1);
}

unsigned int ArrayIndexMapping(unsigned int index); // `anonymous namespace'::ArrayIndexMapping (src: PDB 1.10.155)
unsigned int TupleFirstIndexMapping(const BSTTuple<unsigned int, unsigned int>& tuple); // `anonymous namespace'::TupleFirstIndexMapping (src: PDB 1.10.155)
BSContainer::ForEachResult MovementControllerAI_Activate_MovementControllerAI_ActiveArbiterSmartPtr(MovementControllerAI::ActiveArbiterSmartPtr& arbiter); // MovementControllerAI::Activate<MovementControllerAI::ActiveArbiterSmartPtr> (src: PDB 1.10.155)
BSContainer::ForEachResult MovementControllerAI_Activate_MovementControllerAI_ActiveAgentSmartPtr(MovementControllerAI::ActiveAgentSmartPtr& agent); // MovementControllerAI::Activate<MovementControllerAI::ActiveAgentSmartPtr> (src: PDB 1.10.155)
BSContainer::ForEachResult MovementControllerAI_SetActive(MovementControllerAI::ActiveArbiterSmartPtr& arbiter); // MovementControllerAI::SetActive<MovementControllerAI::ActiveArbiterSmartPtr> (src: PDB 1.10.155)
BSContainer::ForEachResult MovementControllerAI_SetActive_MovementControllerAI_ActiveAgentSmartPtr(MovementControllerAI::ActiveAgentSmartPtr& agent); // MovementControllerAI::SetActive<MovementControllerAI::ActiveAgentSmartPtr> (src: PDB 1.10.155)

extern char str_empty_25[];
extern char str_empty_12[];

// src: PC_PDB_2019 0x1424ed550
bool MovementControllerAI::ActivateSet(const MovementControllerActiveSetDescription& arSetDescription)
{
    unsigned int i; // the loop index shared by the function's loops (measured against per-loop indices: same length, fewer differing instructions)
    BSScrapArray<unsigned int> arbitersActiveNotInDescription(spArbitersA.QSize());
    BSScrapArray<unsigned int> agentsActiveNotInDescription(spAgentsA.QSize());
    BSScrapArray<BSTTuple<unsigned int, unsigned int>> arbitersActiveInDescription(spArbitersA.QSize());
    BSScrapArray<BSTTuple<unsigned int, unsigned int>> agentsActiveInDescription(spAgentsA.QSize());
    BSScrapArray<unsigned int> arbitersNotActiveNotInDescription(spArbitersA.QSize());
    BSScrapArray<unsigned int> agentsNotActiveNotInDescription(spAgentsA.QSize());
    BSScrapArray<BSTTuple<unsigned int, unsigned int>> arbitersNotActiveInDescription(spArbitersA.QSize());
    BSScrapArray<BSTTuple<unsigned int, unsigned int>> agentsNotActiveInDescription(spAgentsA.QSize());

    bool result = BuildDescriptionDeltas(arSetDescription, arbitersActiveNotInDescription, agentsActiveNotInDescription, arbitersActiveInDescription, agentsActiveInDescription, arbitersNotActiveNotInDescription, agentsNotActiveNotInDescription, arbitersNotActiveInDescription, agentsNotActiveInDescription); // Q14: the delta-build result, kept for the bytes (the PDB lists no such local)
    if (result)
    {
        {
            BSContainer::ForEachResult r = BSContainer::Continue;
            i = 0;
            while (i < arbitersActiveNotInDescription.QSize() && r == BSContainer::Continue)
            {
                r = KillArbiter(spArbitersA[ArrayIndexMapping(arbitersActiveNotInDescription[i])]);
                ++i;
            }
        }

        KillAgentFunctor killAgents(*this, arbitersActiveInDescription);
 {
            BSContainer::ForEachResult r = BSContainer::Continue;
            i = 0;
            while (i < agentsActiveNotInDescription.QSize() && r == BSContainer::Continue)
            {
                r = killAgents(spAgentsA[ArrayIndexMapping(agentsActiveNotInDescription[i])]);
                ++i;
            }
        }

        for (i = 0; i < arbitersNotActiveInDescription.QSize(); ++i)
            spArbitersA[TupleFirstIndexMapping(arbitersNotActiveInDescription[i])]->RegisterWithController(*this);
        {
            const BSScrapArray<BSTTuple<unsigned int, unsigned int>>& rNA = agentsNotActiveInDescription;
            for (i = 0; i < rNA.QSize(); ++i)
                spAgentsA[TupleFirstIndexMapping(rNA[i])]->RegisterWithController(*this);
        }

        BSScrapArray<BSTTuple<unsigned int, unsigned int>> allArbitersInDescription(arSetDescription.Arbiters.QSize());
        arbitersNotActiveInDescription.AppendTo(allArbitersInDescription);
        arbitersActiveInDescription.AppendTo(allArbitersInDescription);
        for (i = 0; i < allArbitersInDescription.QSize(); ++i)
        {
            // Q14: the element read through the buffer member (the offset is the first address operand)
            if (IMovementInterface* interface = GetInterface(arSetDescription.Arbiters[static_cast<BSTTuple<unsigned int, unsigned int>*>(allArbitersInDescription.data)[i].Second].interfaceName))
                spArbitersA[static_cast<BSTTuple<unsigned int, unsigned int>*>(allArbitersInDescription.data)[i].First]->pMovementState = static_cast<const IMovementState*>(interface);
        }

        BSScrapArray<BSTTuple<unsigned int, unsigned int>> allAgentsInDescription(arSetDescription.Agents.QSize());
        // Q14: the agents' two appends are the array's append written out in place (the game inlines them here and
        // calls the out-of-line AppendTo for the arbiters above).
         {
            unsigned int needed = allAgentsInDescription.QSize() + agentsNotActiveInDescription.QSize();
            if (!(allAgentsInDescription.QAllocSize() < needed && !allAgentsInDescription.SetAllocSize(needed)))
            {
                BSTArrayConstIterator<BSTTuple<unsigned int, unsigned int>> item = agentsNotActiveInDescription.begin();
                BSTArrayConstIterator<BSTTuple<unsigned int, unsigned int>> last = agentsNotActiveInDescription.end();
                for (; item != last; ++item)
                    allAgentsInDescription.Add(*item);
            }
        }
        {
            unsigned int needed = agentsActiveInDescription.QSize() + allAgentsInDescription.QSize();
            if (!(allAgentsInDescription.QAllocSize() < needed && !allAgentsInDescription.SetAllocSize(needed)))
            {
                BSTArrayConstIterator<BSTTuple<unsigned int, unsigned int>> item = agentsActiveInDescription.begin();
                BSTArrayConstIterator<BSTTuple<unsigned int, unsigned int>> last = agentsActiveInDescription.end();
                for (; item != last; ++item)
                    allAgentsInDescription.Add(*item);
            }
        }
        for (i = 0; i < allAgentsInDescription.QSize(); ++i)
        {
            if (IMovementInterface* interface = GetInterface(arSetDescription.Agents[allAgentsInDescription[i].Second].interfaceName))
                spAgentsA[allAgentsInDescription[i].First]->pMovementState = static_cast<const IMovementState*>(interface);
        }

 {
            BSContainer::ForEachResult r = BSContainer::Continue;
            i = 0;
            while (i < arbitersNotActiveInDescription.QSize() && r == BSContainer::Continue)
            {
                r = MovementControllerAI_Activate_MovementControllerAI_ActiveArbiterSmartPtr(spArbitersA[TupleFirstIndexMapping(arbitersNotActiveInDescription[i])]);
                ++i;
            }
        }
 {
            BSContainer::ForEachResult r = BSContainer::Continue;
            i = 0;
            while (i < agentsNotActiveInDescription.QSize() && r == BSContainer::Continue)
            {
                r = MovementControllerAI_Activate_MovementControllerAI_ActiveAgentSmartPtr(spAgentsA[TupleFirstIndexMapping(agentsNotActiveInDescription[i])]);
                ++i;
            }
        }

        for (i = 0; i < agentsActiveInDescription.QSize(); ++i)
        {
            unsigned int idx = TupleFirstIndexMapping(agentsActiveInDescription[i]);
            BSTSmallArray<ActiveAgentSmartPtr, 1>* pA; if (idx & 1) pA = &spAgentsA; else pA = &spAgentsA;
            ActiveAgentSmartPtr agent((*pA)[idx]);
            for (unsigned int j = 0; j < arbitersNotActiveInDescription.QSize(); ++j)
                spArbitersA[TupleFirstIndexMapping(arbitersNotActiveInDescription[j])]->AddAgent(agent);
        }

        for (i = 0; i < agentsNotActiveInDescription.QSize(); ++i)
        {
            unsigned int idx = TupleFirstIndexMapping(agentsNotActiveInDescription[i]);
            BSTSmallArray<ActiveAgentSmartPtr, 1>* pA; if (idx & 1) pA = &spAgentsA; else pA = &spAgentsA;
            ActiveAgentSmartPtr agent((*pA)[idx]);
            for (unsigned int j = 0; j < allArbitersInDescription.QSize(); ++j)
                spArbitersA[TupleFirstIndexMapping(allArbitersInDescription[j])]->AddAgent(agent);
        }

        for (i = 0; i < allArbitersInDescription.QSize(); ++i)
        {
            BSPathingStreamSimpleBufferRead initStream(arSetDescription.Arbiters[allArbitersInDescription[i].Second].buffer, arSetDescription.Arbiters[allArbitersInDescription[i].Second].size);
            spArbitersA[allArbitersInDescription[i].First]->Init(initStream);
        }
        for (i = 0; i < allAgentsInDescription.QSize(); ++i)
        {
            BSPathingStreamSimpleBufferRead initStream(arSetDescription.Agents[allAgentsInDescription[i].Second].buffer, arSetDescription.Agents[allAgentsInDescription[i].Second].size);
            spAgentsA[allAgentsInDescription[i].First]->Init(initStream);
        }

 {
            BSContainer::ForEachResult r = BSContainer::Continue;
            i = 0;
            while (i < arbitersNotActiveInDescription.QSize() && r == BSContainer::Continue)
            {
                r = MovementControllerAI_SetActive(spArbitersA[TupleFirstIndexMapping(arbitersNotActiveInDescription[i])]);
                ++i;
            }
        }
 {
            BSContainer::ForEachResult r = BSContainer::Continue;
            i = 0;
            while (i < agentsNotActiveInDescription.QSize() && r == BSContainer::Continue)
            {
                r = MovementControllerAI_SetActive_MovementControllerAI_ActiveAgentSmartPtr(spAgentsA[TupleFirstIndexMapping(agentsNotActiveInDescription[i])]);
                ++i;
            }
        }
    }
    else
    {
        char loadedList[260];
        loadedList[0] = '\0';
        for (i = 0; i < spArbitersA.QSize(); ++i)
        {
            strcat_s(loadedList, sizeof(loadedList), str_empty_25);
            strcat_s(loadedList, sizeof(loadedList), spArbitersA[i]->GetArbiterType().QString());
            strcat_s(loadedList, sizeof(loadedList), str_empty_12);
        }
        for (i = 0; i < spAgentsA.QSize(); ++i)
        {
            strcat_s(loadedList, sizeof(loadedList), str_empty_25);
            strcat_s(loadedList, sizeof(loadedList), spAgentsA[i]->GetAgentType().QString());
            strcat_s(loadedList, sizeof(loadedList), str_empty_12);
        }

        char setDescriptionList[260];
        setDescriptionList[0] = '\0';
        for (i = 0; i < arSetDescription.Arbiters.QSize(); ++i)
        {
            strcat_s(setDescriptionList, sizeof(setDescriptionList), str_empty_25);
            strcat_s(setDescriptionList, sizeof(setDescriptionList), arSetDescription.Arbiters[i].name.QString());
            strcat_s(setDescriptionList, sizeof(setDescriptionList), str_empty_12);
        }
        for (i = 0; i < arSetDescription.Agents.QSize(); ++i)
        {
            strcat_s(setDescriptionList, sizeof(setDescriptionList), str_empty_25);
            strcat_s(setDescriptionList, sizeof(setDescriptionList), arSetDescription.Agents[i].name.QString());
            strcat_s(setDescriptionList, sizeof(setDescriptionList), str_empty_12);
        }
    }
    return result;
}
}   // namespace ns_MovementControllerAI_ActivateSet
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1424ee990  bspathfinding/MovementControllerAI.cpp:1003
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_MovementControllerAI_BuildDescriptionDeltas {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

extern unsigned S4_MovementControllerAI;

template <class A, class B> struct BSTTuple {
  A first;
  B second;
  BSTTuple(A a, B b) : first(a), second(b) {}
  BSTTuple(const BSTTuple &p) : first(p.first), second(p.second) {}
};

template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
  T *QBuffer() { return static_cast<T *>(BSScrapArrayAllocator::QBuffer()); }
  const T *QBuffer() const { return static_cast<const T *>(this->data); }
  T *begin() { return QBuffer(); }
  const T *begin() const { return QBuffer(); }
  T &GetAt(size_t index) { return begin()[index]; }
  const T &GetAt(size_t index) const { return begin()[index]; }
  T &operator[](size_t index) { return GetAt(index); }
  const T &operator[](size_t index) const { return GetAt(index); }
  void SetSize(unsigned count) { this->size = count; }
  unsigned QSize() const { return this->size; }
  bool reserve(unsigned count) {
    return this->InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), count,
                                sizeof(T));
  }
  explicit __forceinline BSScrapArray(unsigned count) { reserve(count); }
  ~BSScrapArray() {
    if (QBuffer()) {
      this->Deallocate();
      SetSize(0);
    }
  }
  // The allocator functor lives only through AddUninitialized.
  __forceinline T *AppendSlot() {
    unsigned uiCapacity = this->QAllocSize();
    unsigned index;
    {
      BSTArrayAllocatorFunctor<BSScrapArrayAllocator> f(this);
      index = this->AddUninitialized(f, uiCapacity, sizeof(T));
    }
    return index == ~0u ? 0 : &(*this)[index];
  }
  __forceinline void Add(const T &value) {
    T *slot = AppendSlot();
    if (slot)
      new (slot) T(value);
  }
  template <class A, class B> __forceinline void Emplace(A a, B b) {
    T *slot = AppendSlot();
    if (slot)
      new (slot) T(a, b);
  }
  // Bound the search before scanning the name and index pairs.
  __forceinline unsigned FindName(const char *name) const {
    unsigned found = ~0u;
    unsigned count = QSize();
    for (unsigned k = 0; k < count && found == ~0u; ++k)
      if (name == (*this)[k].first)
        found = k;
    return found;
  }
  __forceinline void RemoveSwap(unsigned i) {
    unsigned remaining = QSize() - i - 1;
    unsigned count = remaining < 1 ? remaining : 1;
    this->MoveItems(QBuffer(), i, QSize() - count, count, sizeof(T));
    SetSize(QSize() - 1);
  }
};

template <class T, int N> class BSTSmallArray {
public:
  unsigned flags;
  union {
    T *heap;
    char local[N * sizeof(T)];
  } storage;
  unsigned size;
  const T &operator[](unsigned i) const { return GetData()[i]; }
  const T *GetData() const {
    return (flags & 0x80000000 ? reinterpret_cast<const T *>(storage.local) : storage.heap);
  }
};

struct MovementControllerActiveSetDescription {
  struct Description {
    BSFixedString name, alternateName;
    char parameters[16];
  };

  BSTSmallArray<Description, 8> arbiters;
  BSTSmallArray<Description, 32> agents;
};

struct MovementArbiter {
  virtual void Destroy() = 0;
  virtual void Update() = 0;
  virtual const BSFixedString &GetName() = 0;
};

struct MovementAgent {
  virtual void Destroy() = 0;
  virtual const BSFixedString &GetName() = 0;
};

template <class T> struct MovementActivePtr {
  size_t packed;
  T *get() const { return reinterpret_cast<T *>(packed & ~size_t(1)); }
  bool active() const { return (packed & 1) != 0; }
};

typedef BSTTuple<unsigned, unsigned> IndexPair;
typedef BSTTuple<const char *, unsigned> NamedIndex;

class MovementControllerAI {
  char registerInterface[16];
  typedef MovementActivePtr<MovementArbiter> ActiveArbiterSmartPtr;
  typedef MovementActivePtr<MovementAgent> ActiveAgentSmartPtr;
  BSTSmallArray<ActiveArbiterSmartPtr, 2> spArbitersA;
  BSTSmallArray<ActiveAgentSmartPtr, 1> spAgentsA;
  bool BuildDescriptionDeltas(const MovementControllerActiveSetDescription &arSetDescription,
                              BSScrapArray<unsigned> &arOutArbitersActiveNotInDescription,
                              BSScrapArray<unsigned> &arOutAgentsActiveNotInDescription,
                              BSScrapArray<IndexPair> &arOutArbitersActiveInDescription,
                              BSScrapArray<IndexPair> &arOutAgentsActiveInDescription,
                              BSScrapArray<unsigned> &arOutArbitersNotActiveNotInDescription,
                              BSScrapArray<unsigned> &arOutAgentsNotActiveNotInDescription,
                              BSScrapArray<IndexPair> &arOutArbitersNotActiveInDescription,
                              BSScrapArray<IndexPair> &arOutAgentsNotActiveInDescription);
};

// src: PC_PDB_2019 0x1424ee990
bool MovementControllerAI::BuildDescriptionDeltas(
    const MovementControllerActiveSetDescription &arSetDescription,
    BSScrapArray<unsigned> &arOutArbitersActiveNotInDescription,
    BSScrapArray<unsigned> &arOutAgentsActiveNotInDescription,
    BSScrapArray<IndexPair> &arOutArbitersActiveInDescription,
    BSScrapArray<IndexPair> &arOutAgentsActiveInDescription,
    BSScrapArray<unsigned> &arOutArbitersNotActiveNotInDescription,
    BSScrapArray<unsigned> &arOutAgentsNotActiveNotInDescription,
    BSScrapArray<IndexPair> &arOutArbitersNotActiveInDescription,
    BSScrapArray<IndexPair> &arOutAgentsNotActiveInDescription) {
  bool success = true;
  if (!(S4_MovementControllerAI & 1))
    S4_MovementControllerAI |= 1;

  BSScrapArray<NamedIndex> arbitersCopy(spArbitersA.size);
  for (unsigned i = 0; i < spArbitersA.size; ++i) {
    // Keep the fixed string reference until the tuple takes its pooled name.
    const BSFixedString &name = spArbitersA[i].get()->GetName();
    arbitersCopy.Add(NamedIndex(name.QString(), i));
  }

  for (unsigned i = 0; success && i < arSetDescription.arbiters.size; ++i) {
    const char *name = arSetDescription.arbiters[i].name.QString();
    unsigned found = arbitersCopy.FindName(name);
    success = found != ~0u;
    if (success) {
      const ActiveArbiterSmartPtr *items = spArbitersA.GetData();
      unsigned index = arbitersCopy[found].second;
      if (items[index].active())
        arOutArbitersActiveInDescription.Emplace(index, i);
      else
        arOutArbitersNotActiveInDescription.Emplace(index, i);
      arbitersCopy.RemoveSwap(found);
    }
  }

  if (success) {
    for (unsigned i = 0; i < arbitersCopy.QSize(); ++i) {
      if (spArbitersA[arbitersCopy[i].second].active())
        arOutArbitersActiveNotInDescription.Add(arbitersCopy[i].second);
      else
        arOutArbitersNotActiveNotInDescription.Add(arbitersCopy[i].second);
    }
  }

  BSScrapArray<NamedIndex> agentsCopy(spAgentsA.size);
  for (unsigned i = 0; i < spAgentsA.size; ++i) {
    const BSFixedString &name = spAgentsA[i].get()->GetName();
    agentsCopy.Add(NamedIndex(name.QString(), i));
  }

  for (unsigned i = 0; success && i < arSetDescription.agents.size; ++i) {
    const char *name = arSetDescription.agents[i].name.QString();
    unsigned found = agentsCopy.FindName(name);
    success = found != ~0u;
    if (success) {
      const ActiveAgentSmartPtr *items = spAgentsA.GetData();
      unsigned index = agentsCopy[found].second;
      if (items[index].active())
        arOutAgentsActiveInDescription.Emplace(index, i);
      else
        arOutAgentsNotActiveInDescription.Emplace(index, i);
      agentsCopy.RemoveSwap(found);
    }
  }

  if (success) {
    for (unsigned i = 0; i < agentsCopy.QSize(); ++i) {
      if (spAgentsA[agentsCopy[i].second].active())
        arOutAgentsActiveNotInDescription.Add(agentsCopy[i].second);
      else
        arOutAgentsNotActiveNotInDescription.Add(agentsCopy[i].second);
    }
  }

  if (success)
    success =
        arOutAgentsActiveInDescription.QSize() + arOutAgentsNotActiveInDescription.QSize() ==
            arSetDescription.agents.size &&
        arOutArbitersActiveInDescription.QSize() + arOutArbitersNotActiveInDescription.QSize() ==
            arSetDescription.arbiters.size;
  return success;
}
}   // namespace ns_MovementControllerAI_BuildDescriptionDeltas
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1424ef460  bscore/BSTArray.inl:641
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8>> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A reference-counted object whose count sits at 0x08.  src: RTTI layout of NiRefObject (modding community)
class Unknown_Object {
public:
    virtual ~Unknown_Object();

    uint32_t refCount;
};

// Holds a reference to an Unknown_Object.
class Unknown_Ref {
public:
    Unknown_Ref(const Unknown_Ref& other) : object(other.object)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    ~Unknown_Ref()
    {
        Unknown_Object* held = object;
        if (held && !_InterlockedDecrement(reinterpret_cast<long*>(&held->refCount))) {
            delete held;
        }
    }

    Unknown_Object* object;
};

// An item of the array: a held object whose pointer carries a flag in its lowest bit.
struct Unknown_Item {
    Unknown_Item(const Unknown_Ref& ref, bool flag) : ref(ref)
    {
        Bits() &= ~static_cast<uintptr_t>(1);
        Bits() |= static_cast<uintptr_t>(flag);
    }

    uintptr_t& Bits() { return *reinterpret_cast<uintptr_t*>(&ref.object); }

    Unknown_Ref ref;
};

// The allocator of a BSTSmallArray with room for one item in place: the top bit of the capacity word says the item
// is in the local buffer.  src: RTTI (BSTSmallArrayHeapAllocator)
struct Unknown_Allocator {
    uint32_t capacity;
    union {
        void* heapData;
        uint64_t localData;
    };
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8>>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_Allocator* allocator;
};

inline void Unknown_Construct(Unknown_Item* item, Unknown_Ref ref, bool flag)
{
    new (item) Unknown_Item(ref, flag);
}

// A BSTSmallArray of flagged references.
class Unknown {
public:
    Unknown_Item* Data()
    {
        void* items;
        if (allocator.capacity & 0x80000000) {
            items = &allocator.heapData;
        } else {
            items = allocator.heapData;
        }
        return static_cast<Unknown_Item*>(items);
    }
    Unknown_Item& operator[](uint32_t index) { return Data()[index]; }

    uint32_t BSTArray_Add_MovementAgent(Unknown_Ref ref, bool flag);

    Unknown_Allocator allocator;
    BSTArrayBase base;
};

// Adds a flagged reference at the end; returns its index.
uint32_t Unknown::BSTArray_Add_MovementAgent(Unknown_Ref ref, bool flag)
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity & 0x7fffffff, 8);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff) {
        Unknown_Construct(&(*this)[index], ref, flag);
    }
    return index;
}

// @f4 0x1424ef7e0  bscore/BSTArray.inl:219
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_AppendTo_BSTTuple_uint {
// src: PC_PDB_2019 0x1424ef7e0
#define BSTARRAY_SPECIAL_MEMBERS

template <class T1, class T2>
struct BSTTuple {
    BSTTuple(const BSTTuple& arSource) : first(arSource.first), second(arSource.second) {}

    T1 first;
    T2 second;
};

typedef BSTTuple<unsigned int, unsigned int> IndexPair;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class U, class A>
    bool AppendTo(BSTArray<U, A>& arDestArray) const;

    __forceinline bool Reserve(unsigned int auiCount)
    {
        if (this->capacity < auiCount)
            return SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, auiCount, sizeof(T));
        return true;
    }

    __forceinline unsigned int Grow()
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        return AddUninitialized(kFunctor, this->capacity, sizeof(T));
    }

    __forceinline void Add(const T& arValue)
    {
        unsigned int uiIndex = Grow();
        if (uiIndex != 0xffffffff)
            new (static_cast<T*>(this->Allocator::data) + uiIndex) T(arValue);
    }

    __forceinline const T* begin() const
    {
        if (!size)
            return 0;
        return static_cast<const T*>(this->Allocator::data);
    }
    __forceinline const T* end() const
    {
        if (!size)
            return 0;
        return static_cast<const T*>(this->Allocator::data) + size;
    }
};

template <class T, class Allocator>
template <class U, class A>
bool BSTArray<T, Allocator>::AppendTo(BSTArray<U, A>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.Reserve(size + arDestArray.size)) {
        bResult = true;
        for (BSTArrayConstIterator<T> it = begin(), itEnd = end(); it != itEnd; ++it)
            arDestArray.Add(*it);
    }
    return bResult;
}

template bool BSTArray<IndexPair, BSScrapArrayAllocator>::AppendTo<IndexPair, BSScrapArrayAllocator>(
    BSTArray<IndexPair, BSScrapArrayAllocator>&) const;
}   // namespace ns_BSTArray_AppendTo_BSTTuple_uint
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1424f0c70  bspathfinding/movementupdatedata.h:101
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
// The shared header's own switch: it declares the array base's and the heap allocator's constructors, which the
// game's code calls.
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1424f0c70 (function name, parameter name)
// src: PDB 1.10.155 (class, member, enumerator and parameter names, the members' constructors, layouts)



// src: PDB 1.10.155 (members, the update types, the constructor); a private stand-in until include/ has it
struct MovementPathManagerUpdateData
{
    enum UPDATE_TYPE
    {
        SMALL_DELTA_UPDATE = 0,
        LARGE_DELTA_UPDATE = 1
    };

    MovementPathManagerUpdateData(float afTimeDelta, UPDATE_TYPE aeUpdateType)
        : fTimeDelta(afTimeDelta), eUpdateType(aeUpdateType)
    {
    }

    float fTimeDelta;
    UPDATE_TYPE eUpdateType;
};

// src: PDB 1.10.155 (member, the constructor); a private stand-in until include/ has it
struct MovementPlannerUpdateDataLargeDelta
{
    MovementPlannerUpdateDataLargeDelta(float afTimeDelta) : fTimeDelta(afTimeDelta) {}

    float fTimeDelta;
};

// src: PDB 1.10.155 (members, the constructor); a private stand-in until include/ has it
struct MovementHandlerUpdateDataLargeDelta
{
    MovementHandlerUpdateDataLargeDelta(float afTimeDelta)
        : fTimeDelta(afTimeDelta), fMaxAcceleration(0.0f), fMaxDeceleration(0.0f), fMaxRotationSpeed(0.0f)
    {
    }

    float fTimeDelta;
    float fMaxAcceleration;
    float fMaxDeceleration;
    float fMaxRotationSpeed;
};


// src: PDB 1.10.155 (members, the constructor); a private stand-in until include/ has it
struct MovementUpdateDataLargeDelta
{
    MovementUpdateDataLargeDelta(float afTimeDelta);

    MovementPathManagerUpdateData PathManagerUpdateData;
    MovementPlannerUpdateDataLargeDelta PlannerUpdateData;
    MovementHandlerUpdateDataLargeDelta HandlerUpdateData;
    MovementHandlerOutputDataLargeDelta HandlerOutputData;
};

// The update data of one large-delta step: the path manager, planner and handler all get the step's time, the path
// manager a large-delta update, the handler no limits yet, and the handler's output starts with no events.
MovementUpdateDataLargeDelta::MovementUpdateDataLargeDelta(float afTimeDelta)
    : PathManagerUpdateData(afTimeDelta, MovementPathManagerUpdateData::LARGE_DELTA_UPDATE),
      PlannerUpdateData(afTimeDelta),
      HandlerUpdateData(afTimeDelta)
{
}
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1424f1860  bspathfinding/MovementControllerAI.cpp:746
namespace ns_MovementControllerAI_KillAgentFunctor_operator_call {
namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

template <class A, class B> struct BSTTuple {
  A first;
  B second;
};

template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  const T *GetData() const { return static_cast<const T *>(data); }
  const T &operator[](unsigned int aiIndex) const { return GetData()[aiIndex]; }
};

class MovementArbiter {
public:
  virtual ~MovementArbiter();
  virtual void *GetArbiterType();
  virtual void unresolved_vfunc_2();
  virtual void unresolved_vfunc_3();
  virtual void unresolved_vfunc_4();
  virtual void unresolved_vfunc_5();
  virtual void unresolved_vfunc_6();
  virtual void unresolved_vfunc_7();
  virtual void unresolved_vfunc_8();
  virtual void unresolved_vfunc_9();
  virtual void unresolved_vfunc_10();
  virtual void unresolved_vfunc_11();
  virtual void unresolved_vfunc_12();
  virtual void unresolved_vfunc_13();
  virtual void unresolved_vfunc_14();
  virtual void unresolved_vfunc_15();
  virtual void DetachAgent(class BSTSmartPointerMovementAgent &arAgent);
  long refCount;
};

class MovementAgent {
public:
  virtual ~MovementAgent();
  virtual void unresolved_vfunc_1();
  virtual void unresolved_vfunc_2();
  virtual void *CanDetach(void *apArbiterType);
  virtual void unresolved_vfunc_4();
  virtual void unresolved_vfunc_5();
  virtual void unresolved_vfunc_6();
  virtual void unresolved_vfunc_7();
  virtual void Kill0();
  virtual void Kill1();
  virtual void Kill2();
  long refCount;
};

class BSTSmartPointerMovementAgent {
public:
  MovementAgent *pObject;
  explicit BSTSmartPointerMovementAgent(MovementAgent *apObject) : pObject(apObject) {
    if (apObject)
      _InterlockedIncrement(&apObject->refCount);
  }
  ~BSTSmartPointerMovementAgent() {
    MovementAgent *pagent = pObject;
    if (pagent && _InterlockedDecrement(&pagent->refCount) == 0)
      delete pagent;
  }
  operator MovementAgent *() const { return pObject; }
  MovementAgent *operator->() const { return pObject; }
};

// @f4-second-body 0x1424f3200
unsigned int TupleFirstIndexMapping(const BSTTuple<unsigned int, unsigned int> &arTuple) {
  return arTuple.first;
}

class MovementControllerAI {
public:
  class ActiveAgentSmartPtr {
  public:
    uintptr_t taggedPointer;
    MovementAgent *Get() const { return reinterpret_cast<MovementAgent *>(taggedPointer & ~uintptr_t(1)); }
    MovementAgent *operator->() const { return Get(); }
    void ClearFlag() { taggedPointer &= ~uintptr_t(1); }
  };
  class ActiveArbiterSmartPtr {
  public:
    uintptr_t taggedPointer;
    MovementArbiter *Get() const { return reinterpret_cast<MovementArbiter *>(taggedPointer & ~uintptr_t(1)); }
  };

  struct SmallArbiterArray {
    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union {
      void *heap;
      ActiveArbiterSmartPtr local[2];
    };
    unsigned int size;
    const ActiveArbiterSmartPtr &operator[](unsigned int aiIndex) const {
      const ActiveArbiterSmartPtr *pitems = uiUsingInternalBuffer ? local : static_cast<const ActiveArbiterSmartPtr *>(heap);
      return pitems[aiIndex];
    }
  };

  struct KillAgentFunctor {
    struct DetachAgentFromArbiter {
      BSTSmartPointerMovementAgent spAgent;
      explicit DetachAgentFromArbiter(MovementAgent *apAgent) : spAgent(apAgent) {}
      BSContainer::ForEachResult operator()(MovementArbiter *apArbiter) {
        if (spAgent->CanDetach(apArbiter->GetArbiterType()))
          apArbiter->DetachAgent(spAgent);
        return BSContainer::kContinue;
      }
    };
    MovementControllerAI &rMovementController;
    const BSScrapArray<BSTTuple<unsigned int, unsigned int> > &rArbitersActiveInDescription;
    BSContainer::ForEachResult operator()(ActiveAgentSmartPtr &arAgent);
  };

  // src: PC_PDB_2019 0x1424f0130
  template <class MappingFunctorT, class ModifyFunctorT, class MappingElemT>
  bool ForEachArbiterMapping(
      MappingFunctorT &arMappingFunctor,
      ModifyFunctorT &arModifyFunctor,
      const BSScrapArray<MappingElemT> &arMappingArray) {
    for (unsigned int i = 0; i < arMappingArray.size; ++i) {
      unsigned int uiIndex = arMappingFunctor(arMappingArray.GetData()[i]);
      if (arModifyFunctor(spArbitersA[uiIndex].Get()) == BSContainer::kStop)
        return false;
    }
    return true;
  }

  void *vtbl;
  char pad8[0x10 - 8];
  SmallArbiterArray spArbitersA;
};

// src: PC_PDB_2019 0x1424f1860
BSContainer::ForEachResult MovementControllerAI::KillAgentFunctor::operator()(ActiveAgentSmartPtr &arAgent) {
  DetachAgentFromArbiter detachAgent(arAgent.Get());
  rMovementController.ForEachArbiterMapping(TupleFirstIndexMapping, detachAgent, rArbitersActiveInDescription);
  arAgent.ClearFlag();
  arAgent->Kill0();
  arAgent->Kill1();
  arAgent->Kill2();
  return BSContainer::kContinue;
}
}   // namespace ns_MovementControllerAI_KillAgentFunctor_operator_call
