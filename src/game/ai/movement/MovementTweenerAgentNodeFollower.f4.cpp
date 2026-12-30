// Functions of game/ai/movement/MovementTweenerAgentNodeFollower in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiMatrix3.h"
#include "BSReadWriteLock.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "NiObject.h"
#include <new>
#include "shared/BSTFactoryManager.h"
#include "shared/BSTScatterTable.h"
#include "shared/IMovementTweenerAgent.h"
#include "TESObjectREFR.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "shared/HandleManager.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "IMovementState.h"
#include "types/MovementAgent.h"

// @f4 0x140f3eee0  game/ai/movement/MovementTweenerAgentNodeFollower.cpp:41
namespace ns_MovementTweenerAgentNodeFollower_ctor {
extern const uint32_t BSUntypedPointerHandle_21_5_hNull;

class MovementAgent {
public:
    virtual ~MovementAgent();

private:
    void* controller;
    IMovementState* agentData;
};

struct MovementHandlerOutputDataSmallDelta;
struct MovementTweenerAgentOutputData;


class MovementTweenerAgent : public MovementAgent, public IMovementTweenerAgent {
public:
    MovementTweenerAgent();
    virtual ~MovementTweenerAgent();
};

class NodeFollowerSetupSource;

class ITweenerNodeFollowerSetup {
public:
    virtual ~ITweenerNodeFollowerSetup();

protected:
    ITweenerNodeFollowerSetup() : setupSource(nullptr) {}

private:
    NodeFollowerSetupSource* setupSource;
};

class BSReadWriteLock {
public:
    BSReadWriteLock();

private:
    uint32_t writerThread;
    volatile uint32_t lockState;
};

class NiNode;

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : bits(BSUntypedPointerHandle_21_5_hNull) {}

private:
    uint32_t bits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>> class BSPointerHandle {
    Handle handle;
};

template <class T> class NiPointer {
public:
    NiPointer() : pointer(nullptr) {}
    ~NiPointer();

private:
    T* pointer;
};


class MovementTweenerAgentNodeFollower : public MovementTweenerAgent, public ITweenerNodeFollowerSetup {
public:
    MovementTweenerAgentNodeFollower();
    virtual ~MovementTweenerAgentNodeFollower();
    virtual void Update(const MovementHandlerOutputDataSmallDelta&, MovementTweenerAgentOutputData&);

private:
    uint32_t followerFlags;
    BSPointerHandle<TESObjectREFR> targetHandle;
    NiPointer<NiNode> targetNode;
    BSReadWriteLock lock;
};

// src: PC_PDB_2019 0x140f3eee0
MovementTweenerAgentNodeFollower::MovementTweenerAgentNodeFollower()
    : followerFlags(0), targetHandle(), targetNode(), lock(BSReadWriteLock()) {}
}   // namespace ns_MovementTweenerAgentNodeFollower_ctor

// @f4 0x140f3f1a0  game/ai/movement/MovementTweenerAgentNodeFollower.cpp:144
namespace ns_MovementTweenerAgentNodeFollower_Update {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};



class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess
    long uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteSelf();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};

struct NiPoint3
{
    float x, y, z;

    NiPoint3& operator=(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        return *this;
    }

    NiPoint3& operator-=(const NiPoint3& arPoint)
    {
        x -= arPoint.x;
        y -= arPoint.y;
        z -= arPoint.z;
        return *this;
    }
};

extern const NiPoint3 NiPoint3_ZERO;   // a zero vector (name reasoned; unbound in the symbol map)


class NiTransform
{
public:
    NiTransform() : m_fScale(1.0f) {}

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiObjectNET : public NiObject
{
public:
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
};

class NiNode;

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};

class TESForm
{
public:
    virtual ~TESForm();
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    void GetTransform(NiTransform& arTransform) const;
};

class Actor : public TESObjectREFR {};

struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

struct MovementData
{
};

struct MovementHandlerOutputDataSmallDelta : MovementData
{
};

struct MovementTweenerAgentOutputData
{
    NiPoint3 DeltaVector;
    NiPoint3 DeltaRotation;
};

class MovementAgent
{
public:
    virtual ~MovementAgent();
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
};

struct IMovementTweenerAgent
{
    virtual ~IMovementTweenerAgent();
    virtual void UnknownVirtual08();   // placeholder, not used here
    virtual void Update(const MovementHandlerOutputDataSmallDelta& arData, MovementTweenerAgentOutputData& arRetData) = 0;
};

class MovementTweenerAgent : public MovementAgent, public IMovementTweenerAgent {};

class ITweenerNodeFollowerSetup
{
public:
    virtual ~ITweenerNodeFollowerSetup();
};

class IMovementControllerRegisterInterface;

class MovementTweenerAgentNodeFollower : public MovementTweenerAgent, public ITweenerNodeFollowerSetup
{
public:
    virtual void Update(const MovementHandlerOutputDataSmallDelta&, MovementTweenerAgentOutputData& arRetData);

    IMovementControllerRegisterInterface* pRegisterInterface;
    unsigned int MyID;
    BSPointerHandle<Actor> hActor;
    NiPointer<NiAVObject> spNodeToFollow;
    BSReadWriteLock Lock;
};

// src: PC_PDB_2019 0x140f3f1a0
void MovementTweenerAgentNodeFollower::Update(const MovementHandlerOutputDataSmallDelta&, MovementTweenerAgentOutputData& arRetData)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(Lock);

    arRetData.DeltaVector = NiPoint3_ZERO;
    arRetData.DeltaRotation = NiPoint3_ZERO;

    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spactor);
    if (spactor && spNodeToFollow)
    {
        NiTransform actorTransform;
        spactor->GetTransform(actorTransform);
        arRetData.DeltaVector = spNodeToFollow->m_kWorld.m_Translate;
        arRetData.DeltaVector -= actorTransform.m_Translate;
    }
}
}   // namespace ns_MovementTweenerAgentNodeFollower_Update

// @f4 0x140f3f2f0  game/ai/movement/MovementTweenerAgentNodeFollower.cpp:133
namespace ns_MovementTweenerAgentNodeFollower_SetFollowNode {

void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock) throw();     // LockForWrite

struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* l) throw() : lock(l) { BSReadWriteLock_LockForWrite(l); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

struct NiRefObject
{
    virtual void v0();
    virtual void DeleteThis();
    volatile long refCount;
};

extern "C" long _InterlockedDecrement(volatile long*);
extern "C" long _InterlockedIncrement(volatile long*);
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct MovementTweenerAgentNodeFollower
{
    virtual void v0();
    virtual void SetFollowNode(NiRefObject** pNew);

    uint8_t pad08[0x10];
    NiRefObject* target;       // 0x18
    BSReadWriteLock lock;           // 0x20
};

void MovementTweenerAgentNodeFollower::SetFollowNode(NiRefObject** aspNodeToFollow)
{
    BSAutoWriteLock guard(&lock);
    NiRefObject* old = target;
    NiRefObject* neu = *aspNodeToFollow;
    if (old != neu)
    {
        if (neu)
            _InterlockedIncrement(&neu->refCount);
        target = neu;
        if (old && AtomicDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace ns_MovementTweenerAgentNodeFollower_SetFollowNode

// @f4 0x142aafee0  game/ai/movement/MovementTweenerAgentNodeFollower.cpp:32
class BSFixedString {
public:
    const char* data;
    BSFixedString(const char* str);
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& outCrc, uint64_t value, uint32_t seed);
}



extern "C" {
extern uint32_t S2_MovementTweenerAgentNodeFollower;
extern BSFixedString typeString_MovementTweenerAgentNodeFollower;
extern void* autoRegisterMovementTweenerAgentNodeFollower;
extern const void* AutoRegisterFactory_vftable_MovementTweenerAgentNodeFollower;
extern const void* AutoRegisterMovementAgentCreator_vftable_MovementTweenerAgentNodeFollower;
void atexit_MovementTweenerAgentNodeFollower_QClassAgentType_typeString();
void atexit_autoRegisterMovementTweenerAgentNodeFollower();
int atexit(void (*func)(void));
BSTFactoryManager& BSTSingletonImplicit_QInstance_MovementAgent();
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerAgentAnimationDrive(BSTScatterTable* table, void* entries, uint32_t hash, const BSFixedString& key, void* const& value, NoOpPreviousValueFunctor& functor);
void BSTScatterTableBase_Rehash_MovementAgent(BSTScatterTable* table);
}

static inline uint32_t HashFixedString(const BSFixedString& str) {
    uint32_t crc;
    BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(str.data), 0);
    return crc;
}

static inline void InsertEntry(BSTScatterTable* table, const BSFixedString& key, void* const& value) {
    uint32_t hash = HashFixedString(key);
    NoOpPreviousValueFunctor functor;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerAgentAnimationDrive(table, table->entries, hash, key, value, functor)) {
        BSTScatterTableBase_Rehash_MovementAgent(table);
    }
}

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementTweenerAgentNodeFollower>.
// src: PC_PDB_2019 0x142aafee0
int InitMovementTweenerAgentNodeFollowerCreator() {
    {
        if ((S2_MovementTweenerAgentNodeFollower & 1) == 0) {
            S2_MovementTweenerAgentNodeFollower |= 1;
            new (&typeString_MovementTweenerAgentNodeFollower) BSFixedString("Node Follower");
            atexit(atexit_MovementTweenerAgentNodeFollower_QClassAgentType_typeString);
        }
        autoRegisterMovementTweenerAgentNodeFollower = const_cast<void*>(static_cast<const void*>(&AutoRegisterFactory_vftable_MovementTweenerAgentNodeFollower));
        void* creator = &autoRegisterMovementTweenerAgentNodeFollower;
        BSTFactoryManager& mgr = BSTSingletonImplicit_QInstance_MovementAgent();
        InsertEntry(&mgr.table, typeString_MovementTweenerAgentNodeFollower, creator);
        autoRegisterMovementTweenerAgentNodeFollower = const_cast<void*>(static_cast<const void*>(&AutoRegisterMovementAgentCreator_vftable_MovementTweenerAgentNodeFollower));
        MovementAgent::RegisterSaveType(141, typeString_MovementTweenerAgentNodeFollower);
    }
    return atexit(atexit_autoRegisterMovementTweenerAgentNodeFollower);
}
