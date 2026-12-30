// Functions of bshavok/bhkWorld in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray_inst.h"
#include "BSReadWriteLock.h"
#include "Setting.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "NiTransform.h"
#include "NiRefObject.h"
#include "NiObject.h"
#include <new>
#include "NiPoint3.h"
#include "shared/hclOperator.h"
#include "hknpCollisionTypes.h"
#include "shared/BSAutoLockWriteLockPolicy.h"
#include "shared/hknpApiCommand.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "NiPointer.h"
#include "hkcdRay.h"
#include "shared/hknpQueryFilterData.h"
#include "NiObjectNET.h"
#include "NiAVObject.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "types/hclClothInstance.h"
#include "types/bhkBipedOrientationController.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "shared/hknpStepInput.h"
#include "types/hkTask.h"
#include "types/bhkNPCollisionObject.h"
#include "types/hkBlockStreamAllocator.h"
#include "types/hknpBackfaceCollisionModifier.h"
#include "types/hknpBSShapeCodec.h"
#include "enums/BSClothUtils.h"
#include "enums/BSVisit.h"

// @f4 0x141d6c590  bshavok/bhkWorld.cpp:3405
namespace ns_hclBSWorld_AddClothInstances {
// hclBSWorld::AddClothInstances: adds every cloth instance the world does not hold yet, under the world's write lock.




template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator
    {
        const T* p;
        const_iterator(const T* ap) : p(ap) {}
        const T& operator*() const { return *p; }
        const_iterator& operator++() { ++p; return *this; }
        bool operator!=(const const_iterator& r) const { return p != r.p; }
    };
    const T* QBegin() const { return size == 0 ? 0 : static_cast<const T*>(data); }
    const T* QEnd() const { return size == 0 ? 0 : static_cast<const T*>(data) + size; }
    const_iterator begin() const { return const_iterator(QBegin()); }
    const_iterator end() const { return const_iterator(QEnd()); }
};

class hclWorld : public hkReferencedObject
{
public:
    void addClothInstance(hclClothInstance* apInstance);

    hkArray<hclClothInstance*> m_clothInstances;     // 10
};

class hclBSWorld : public hclWorld
{
public:
    void AddClothInstances(const BSTArray<hkRefPtr<hclClothInstance>, BSTArrayHeapAllocator>& arClothInstanceA);

    BSReadWriteLock& QWorldLock() { return *reinterpret_cast<BSReadWriteLock*>(reinterpret_cast<char*>(this) + 0xa0); }
};

// src: PC_PDB_2019 0x141d6c590
void hclBSWorld::AddClothInstances(const BSTArray<hkRefPtr<hclClothInstance>, BSTArrayHeapAllocator>& arClothInstanceA)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> kLock(QWorldLock());
    typedef BSTArray<hkRefPtr<hclClothInstance>, BSTArrayHeapAllocator>::const_iterator It;
    for (It it = arClothInstanceA.begin(), itEnd = arClothInstanceA.end(); it != itEnd; ++it)
    {
        hclClothInstance* pInstance = *it;
        if (m_clothInstances.indexOf(pInstance) == -1)
            addClothInstance(pInstance);
    }
}
}   // namespace ns_hclBSWorld_AddClothInstances

// @f4 0x141d6c840  bshavok/bhkWorld.cpp:3097
namespace ns_hknpBSWorld_ProcessDeferredCommands {
struct hknpBodyId {
    int value;
};
class hknpThreadSafetyCheck {
  public:
    void acquireReadAccess();
    void releaseReadAccess();
    unsigned char accessState[64];
};
class hknpBody {
  public:
    hkTransformf m_transform;
    unsigned m_flags;
    unsigned char collisionAndMotionData[76];
};
namespace hknpActivationBehavior {
enum Enum : int;
}
class hknpWorld : public hkReferencedObject {
  public:
    hknpWorld *bodyManagerWorld;
    class hknpMotionManager *bodyManagerMotions;
    hkArray<hknpBody> m_bodies;
    unsigned char managersAndSimulation[0x660];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    void setBodyTransform(hknpBodyId bodyId, const hkTransformf &transform,
                          hknpActivationBehavior::Enum activationBehavior);
    void setBodyVelocity(hknpBodyId bodyId, const hkVector4f &linearVelocity, const hkVector4f &angularVelocity);
    void setBodyMass(hknpBodyId bodyId, float massOrNegativeDensity);
    void setBodyPosition(hknpBodyId bodyId, const hkVector4f &position,
                         hknpActivationBehavior::Enum activationBehavior);

    struct ReadAccess {
        hknpThreadSafetyCheck &check;
        ReadAccess(hknpThreadSafetyCheck &c) : check(c) { check.acquireReadAccess(); }
        ~ReadAccess() { check.releaseReadAccess(); }
    };
    __forceinline hkBool32 isBodyValid(hknpBodyId id) {
        ReadAccess access(m_threadSafetyCheck);
        hkBool32 valid = id.value != 0x7fffffff &&
                         static_cast<unsigned>(id.value) < static_cast<unsigned>(m_bodies.getCapacity()) &&
                         (m_bodies[id.value].m_flags & 3) != 0;
        return valid;
    }
};
class hknpBSWorld : public hknpWorld {
  public:
    void *m_userData;
    BSReadWriteLock WorldLock;
    static void ProcessDeferredCommands();
};

struct hknpBodyCommand : hknpApiCommand {
    hknpBodyId bodyId;
};
struct hknpSetBodyTransformCommand : hknpBodyCommand {
    hknpActivationBehavior::Enum activationBehavior;
    hkTransformf transform;
};
struct hknpSetBodyVelocityCommand : hknpBodyCommand {
    hkVector4f linearVelocity, angularVelocity;
};
struct hknpSetBodyMassCommand : hknpBodyCommand {
    float mass;
};
struct hknpSetBodyPositionCommand : hknpBodyCommand {
    hknpActivationBehavior::Enum activationBehavior;
    hkVector4f position;
};
namespace DeferredPhysicsWorld {
struct hknpBSScaleConvexShapeCommand : hknpBodyCommand {
    hkVector4f scale;
    hkRefPtr<hkReferencedObject> shape;
    unsigned shapeKey;
    void executeCommand(hknpWorld *world) const;
};
template <class T> struct __declspec(align(16)) Command {
    T command;
    hknpBSWorld *world;
};

struct BSTArrayIteratorBase {
    ~BSTArrayIteratorBase() {}
};
template <class T, class Allocator> struct Queue : BSTArray<T, Allocator> {
    void *buffer() const { return this->pBuffer; }
    bool empty() const { return size == 0; }
    struct iterator : BSTArrayIteratorBase {
        T *ptr;
        iterator(T *value) : ptr(value) {}
        T &operator*() const { return *ptr; }
        bool operator!=(const iterator &rhs) const { return ptr != rhs.ptr; }
        iterator &operator++() {
            ++ptr;
            return *this;
        }
    };
    iterator begin() const { return empty() ? 0 : static_cast<T *>(buffer()); }
    iterator end() const { return empty() ? 0 : static_cast<T *>(buffer()) + size; }
    __forceinline void clear() {
        if (buffer()) {
            T *item = static_cast<T *>(buffer());
            for (unsigned i = 0, n = size; i < n; ++i)
                item[i].~T();
            size = 0;
        }
    }
};
extern void BSTScatterTableKernel_NoOpFunctor_hknpBSWorld(hknpBSWorld *const &, hknpBSWorld *const &);
struct WorldKernel {
    struct Entry {
        hknpBSWorld *key;
        Entry *next;
    };
    unsigned kernelState, capacity, freeCount, freeIndex;
    unsigned char allocator[16];
    Entry *entries;
    struct Iterator {
        Entry *current, *limit;
        bool atEmpty() const { return current < limit && !current->next; }
        __forceinline void skip() {
            while (atEmpty())
                ++current;
        }
        Iterator &operator++() {
            do {
                ++current;
            } while (current < limit && !current->next);
            return *this;
        }
        hknpBSWorld *operator*() const { return current->key; }
        bool operator!=(const Iterator &other) const { return current != other.current; }
    };
    Iterator begin() const {
        Iterator it = {0, 0};
        if (entries) {
            it.current = entries;
            it.limit = entries + capacity;
            it.skip();
        }
        return it;
    }
    Iterator end() const {
        Entry *limit = entries ? entries + capacity : 0;
        Iterator it = {limit, limit};
        return it;
    }
    void releaseEntries() {
        Entry *entry = entries;
        for (unsigned remaining = capacity; remaining--; ++entry) {
            if (entry->next) {
                BSTScatterTableKernel_NoOpFunctor_hknpBSWorld(entry->key, entry->key);
                entry->next = 0;
            }
        }
    }
    void resetFreeList() {
        freeIndex = freeCount = capacity;
    }
};
struct ThreadLocalCommands {
    Queue<Command<hknpSetBodyTransformCommand>,
          BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator>
        SetBodyTransformCmdA;
    Queue<Command<hknpSetBodyVelocityCommand>,
          BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator>
        SetBodyVelocityCmdA;
    Queue<Command<hknpSetBodyMassCommand>,
          BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator>
        SetBodyMassCmdA;
    Queue<Command<hknpSetBodyPositionCommand>,
          BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator>
        SetBodyPosCmdA;
    Queue<Command<hknpBSScaleConvexShapeCommand>,
          BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator>
        ScaleCvxShapeCmdA;
    unsigned __int64 tableState;
    WorldKernel CommandPhysicsWorldSet;
};
template <> inline void *Queue<ThreadLocalCommands, BSTArrayHeapAllocator>::buffer() const { return data; }
extern Queue<ThreadLocalCommands, BSTArrayHeapAllocator> DeferredPhysicsWorld_CommandA;
}
using namespace DeferredPhysicsWorld;

// src: PC_PDB_2019 0x141d6c840
void hknpBSWorld::ProcessDeferredCommands() {
    for (auto &thread : DeferredPhysicsWorld_CommandA)
        for (auto world : thread.CommandPhysicsWorldSet)
            world->WorldLock.LockForWrite();

    for (auto &thread : DeferredPhysicsWorld_CommandA) {
        for (auto &item : thread.SetBodyTransformCmdA)
            if (item.world->isBodyValid(item.command.bodyId))
                item.world->setBodyTransform(item.command.bodyId, item.command.transform,
                                             item.command.activationBehavior);
        for (auto &item : thread.SetBodyVelocityCmdA)
            if (item.world->isBodyValid(item.command.bodyId))
                item.world->setBodyVelocity(item.command.bodyId, item.command.linearVelocity,
                                            item.command.angularVelocity);
        for (auto &item : thread.SetBodyMassCmdA)
            if (item.world->isBodyValid(item.command.bodyId))
                item.world->setBodyMass(item.command.bodyId, item.command.mass);
        for (auto &item : thread.SetBodyPosCmdA)
            if (item.world->isBodyValid(item.command.bodyId))
                item.world->setBodyPosition(item.command.bodyId, item.command.position,
                                            item.command.activationBehavior);
        for (auto &item : thread.ScaleCvxShapeCmdA)
            if (item.world->isBodyValid(item.command.bodyId))
                item.command.executeCommand(item.world);
        thread.SetBodyTransformCmdA.clear();
        thread.SetBodyVelocityCmdA.clear();
        thread.SetBodyMassCmdA.clear();
        thread.SetBodyPosCmdA.clear();
        thread.ScaleCvxShapeCmdA.clear();
    }
    auto it = DeferredPhysicsWorld_CommandA.begin();
    const auto last = DeferredPhysicsWorld_CommandA.end();
    while (it != last) {
        auto &thread = *it;
        WorldKernel &worlds = thread.CommandPhysicsWorldSet;
        for (auto world : worlds) {
            world->WorldLock.UnlockWrite();
            world->removeReference();
        }
        ThreadLocalCommands *next;
        if (worlds.entries) {
            worlds.releaseEntries();
            next = &thread + 1;
        } else {
            worlds.capacity = 0;
            next = &thread + 1;
        }
        worlds.resetFreeList();
        it = next;
    }
}
}   // namespace ns_hknpBSWorld_ProcessDeferredCommands

// @f4 0x141d6d330  bshavok/bhkWorld.cpp:3355
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpBSWorld_activateBody {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpBodyIdBaseDiscriminant;
struct hknpBroadPhaseIdDiscriminant;
typedef hkHandle<hkUint32, 0xffffffff, hknpBroadPhaseIdDiscriminant> hknpBroadPhaseId;



struct hknpBody
{
    char m_pad0[0x40];
    hkUint32 m_flags;
    char m_pad44[0x6c - 0x44];
    hknpBroadPhaseId m_broadPhaseId;
    char m_pad70[0x90 - 0x70];

    __forceinline bool isValid() const { return (m_flags & 3) != 0; }
    __forceinline bool isAddedToWorld() const { return m_broadPhaseId.value() + 1 != 0; }
};

struct ReadAccessGuard
{
    __forceinline ReadAccessGuard(hknpThreadSafetyCheck& c) : m_check(c) { m_check.acquireReadAccess(); }
    __forceinline ~ReadAccessGuard() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};

class hknpWorld
{
public:
    void activateBody(hknpBodyId bodyId);

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        ReadAccessGuard guard(const_cast<hknpThreadSafetyCheck&>(m_threadSafetyCheck));
        return bodyId.value() != 0x7fffffff && bodyId.value() < (hkUint32)m_bodies.getCapacity() &&
            m_bodies[bodyId.value()].isValid();
    }

    __forceinline hkBool32 isBodyAdded(hknpBodyId bodyId)
    {
        ReadAccessGuard guard(m_threadSafetyCheck);
        return isBodyValid(bodyId) && m_bodies[bodyId.value()].isAddedToWorld();
    }

    char m_pad0[0x20];
    hkArray<hknpBody> m_bodies;
    char m_pad30[0x690 - 0x30];
    hknpThreadSafetyCheck m_threadSafetyCheck;
    char m_pad6a0[0x6d0 - 0x6a0];
};

class hknpBSWorld : public hknpWorld
{
public:
    void activateBody(hknpBodyId aBodyId);
protected:
    void deferActivationForPendingBody(hknpBodyId aBodyId);
};

// src: PC_PDB_2019 0x141d6d330
void hknpBSWorld::activateBody(hknpBodyId aBodyId)
{
    hkBool32 bAdded = isBodyAdded(aBodyId);
    if (bAdded)
        hknpWorld::activateBody(aBodyId);
    else
        deferActivationForPendingBody(aBodyId);
}
}   // namespace ns_hknpBSWorld_activateBody
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141d6d400  bshavok/bhkWorld.cpp:3284
namespace ns_hknpBSWorld_clearBodyProperty {

class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();

    unsigned char m_pad_0000[8];
};


class hknpBodyManager
{
public:
    void clearProperty(hknpBodyId bodyId, unsigned short key);

    unsigned char m_pad_0000[16];
};

class hknpWorld
{
public:
    unsigned char m_pad_0000[0x010];                        // +0x000
    hknpBodyManager m_bodyManager;                          // +0x010
    unsigned char m_pad_0020[0x690 - 0x020];                // +0x020
    hknpThreadSafetyCheck m_threadSafetyCheck;              // +0x690
};

namespace
{
class WriteAccess
{
public:
    WriteAccess(hknpThreadSafetyCheck& rCheck) : m_rCheck(rCheck) { m_rCheck.acquireWriteAccess(); }
    ~WriteAccess() { m_rCheck.releaseWriteAccess(); }

private:
    hknpThreadSafetyCheck& m_rCheck;
};
}

class hknpBSWorld : public hknpWorld
{
public:
    void clearBodyProperty(hknpBodyId bodyId, unsigned short key);

    unsigned char m_pad_0000[0x6D0];                        // +0x6D0
};

// src: PC_PDB_2019 0x141d6d400
void hknpBSWorld::clearBodyProperty(hknpBodyId bodyId, unsigned short key)
{
    WriteAccess kAccess(m_threadSafetyCheck);

    m_bodyManager.clearProperty(bodyId, key);
}
}   // namespace ns_hknpBSWorld_clearBodyProperty

// @f4 0x141d6d530  bshavok/bhkWorld.cpp:3309
namespace ns_hknpBSWorld_setBodyStatic {

struct hknpMotionId
{
    unsigned int m_value;

    hknpMotionId()
        : m_value(0)
    {
    }
};

class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();

    unsigned char m_padding00_40[0x40];
};

struct hknpWriteAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpWriteAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireWriteAccess();
    }

    ~hknpWriteAccessGuard()
    {
        m_check.releaseWriteAccess();
    }
};

class hknpWorld
{
public:
    enum RebuildCachesMode
    {
        REBUILD_CACHES = 0,
        DONT_REBUILD_CACHES = 1
    };

    unsigned char m_padding00_690[0x690];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    void setBodyMotion(hknpBodyId bodyId, hknpMotionId motionId, RebuildCachesMode cacheBehavior);
};

class hknpBSWorld : public hknpWorld
{
public:
    void setBodyStatic(hknpBodyId bodyId, hknpWorld::RebuildCachesMode cacheBehavior);
};

// src: PC_PDB_2019 0x141d6d530
void hknpBSWorld::setBodyStatic(hknpBodyId bodyId, hknpWorld::RebuildCachesMode cacheBehavior)
{
    hknpWriteAccessGuard guard(m_threadSafetyCheck);
    setBodyMotion(bodyId, hknpMotionId(), cacheBehavior);
}
}   // namespace ns_hknpBSWorld_setBodyStatic

// @f4 0x141d6e3b0  bshavok/bhkWorld.cpp:867
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_bhkWorld_dtor {
#define BSTARRAY_SPECIAL_MEMBERS

// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

extern volatile long NiRefObject_ms_uiObjects;   // NiRefObject::ms_uiObjects
extern unsigned int bhkWorld_iCount;    // live bhkWorld count

class NiRefObject {
public:
    NiRefObject();
    virtual ~NiRefObject() { _InterlockedDecrement(&NiRefObject_ms_uiObjects); }
    virtual void DeleteThis();

    unsigned int m_uiRefCount;
    unsigned char pad_000c[0x4];
};

class NiObject : public NiRefObject {
public:
    virtual ~NiObject() {}
};

class hkTaskQueue : public hkReferencedObject {};
class hkbnpPhysicsInterface : public hkReferencedObject {};
class hclBSWorld : public hkReferencedObject {};

class hkSignal {
public:
    void unsubscribeAll(void* apObject);

    void* m_subscriptions;
};

class hknpBSWorld : public hkReferencedObject {
public:
    char pad10[0x4d8 - 0x10];
    hkSignal kSignal4d8;
    hkSignal kSignal4e0;
    char pad4e8[0x6d0 - 0x4e8];
    void* m_userData;
};

class bhkIWorldStepListener;


template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    ~BSTArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

class bhkCharProxyManager {
public:
    virtual ~bhkCharProxyManager();
    char pad08[0x70 - 8];
};

class bhkCharRigidBodyManager {
public:
    virtual ~bhkCharRigidBodyManager();
    char pad08[0x70 - 8];
};

class bhkTrapListener;

class bhkWorld;
void bhkVisualDebugger_RemoveWorld(bhkWorld* apWorld);

class bhkWorld : public NiObject {
public:
    virtual ~bhkWorld();

    hkRefPtr<hkTaskQueue> spTaskQueue;                      // 0x10
    BSTArray<bhkIWorldStepListener*> StepListenerA;         // 0x18
    hkRefPtr<hkbnpPhysicsInterface> spBehaviorInterface;    // 0x30
    BSReadWriteLock CharProxyManagerLock;                   // 0x38
    BSReadWriteLock CharRigidBodyManagerLock;               // 0x40
    BSReadWriteLock StepListenerALock;                      // 0x48
    float Origin[4];                                        // 0x50
    hkRefPtr<hknpBSWorld> spWorldNP;                        // 0x60
    bhkCharProxyManager CharProxyManager;                   // 0x68
    bhkCharRigidBodyManager CharRigidBodyManager;           // 0xd8
    hkRefPtr<hclBSWorld> spClothWorld;                      // 0x148
    char* pClothStepBuffer;                                 // 0x150
    int iClothStepBufferSize;                               // 0x158
    int eAdditionMode;                                      // 0x15c
    bhkTrapListener* pTrapListener;                         // 0x160
    float fOriginalTau;
    float fOriginalDamping;
    bool bGlobalWindActivated;
    bool bAdded;
    bool bEnabled;
};

// src: PC_PDB_2019 0x141d6e3b0
bhkWorld::~bhkWorld()
{
    --bhkWorld_iCount;
    MemoryContextScope kContext(0x33);
    bhkVisualDebugger_RemoveWorld(this);
    if (pTrapListener) {
        spWorldNP->kSignal4d8.unsubscribeAll(pTrapListener);
        spWorldNP->kSignal4e0.unsubscribeAll(pTrapListener);
    }
    hkRefPtr<hknpBSWorld> spWorld = spWorldNP;
    spWorldNP = 0;
    if (spWorld)
        spWorld->m_userData = 0;
    char* pBuffer = pClothStepBuffer;
    if (pBuffer)
        hkMemoryRouter::alignedFree(hkMemoryRouter::getInstance().heap(), pBuffer);
}
}   // namespace ns_bhkWorld_dtor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141d6e840  bshavok/bhkWorld.cpp:2775
namespace ns_bhkWorld_GetGravity {
// Returns the gravity vector of the physics world, under a read mark of the world.




// src: Havok (class name)
class hknpWorld {
public:
    const hkVector4f& getGravity() const
    {
        m_threadSafetyCheck.acquireReadAccess();
        m_threadSafetyCheck.releaseReadAccess();
        return m_gravity;
    }

    uint64_t unk000;
    uint64_t unk008;
    uint64_t m_bodyManager_m_world;
    uint64_t m_bodyManager_m_motionManager;
    uint64_t m_bodyManager_m_bodies_m_data;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t m_bodyManager_m_previousAabbs_m_data;
    uint64_t unk040;
    uint64_t m_bodyManager_m_bodyNames_m_data;
    uint64_t unk050;
    uint64_t m_bodyManager_m_propertyMap_m_elem;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t m_bodyManager_m_activeBodyIds_m_data;
    uint64_t unk080;
    uint64_t m_bodyManager_m_bodyIdToCellIndexMap_m_data;
    uint64_t unk090;
    uint64_t m_bodyManager_m_scheduledBodyChanges_m_data;
    uint64_t unk0A0;
    uint64_t m_bodyManager_m_scheduledBodyChangeIndices_m_data;
    uint64_t unk0B0;
    uint64_t m_bodyManager_m_bodiesToAddAsActive_m_data;
    uint64_t unk0C0;
    uint64_t m_bodyManager_m_bodiesToAddAsInactive_m_data;
    uint64_t unk0D0;
    uint64_t m_motionManager_m_bodyManager;
    uint64_t m_motionManager_m_motions_m_data;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t m_motionManager_m_activeMotionGrid_m_data;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t m_constraintManager_m_world;
    uint64_t m_constraintManager_m_constraintBuffer;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t m_modifierManager;
    uint64_t m_persistentStreamAllocator_m_pntr;
    uint64_t m_stepLocalStreamAllocator;
    uint64_t m_simulation;
    uint64_t m_spaceSplitter;
    uint64_t m_broadPhase;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t m_collisionCacheManager;
    uint64_t m_collisionDispatcher;
    uint64_t m_collisionQueryDispatcher;
    uint64_t unk208;
    uint64_t m_lastFrameContactData_m_allocator;
    uint64_t unk218;
    uint64_t m_lastFrameContactData_m_blockStreamPpu;
    uint64_t unk228;
    uint64_t m_lastFrameContactData_m_blocks_m_data;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t m_contactSolver;
    uint64_t m_constraintAtomSolver;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t m_solverVelocities_m_data;
    uint64_t unk480;
    uint64_t m_solverSumVelocities_m_data;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t m_deactivationManager;
    uint64_t unk4A8;
    uint64_t m_signals_m_worldDestroyed_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_worldShifted_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_bodyBufferFull_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_bodyBufferChanged_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_bodyCreated_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_bodyAdded_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_bodyRemoved_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_bodyDestroyed_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_motionBufferFull_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_motionBufferChanged_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_motionCreated_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_motionDestroyed_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_staticBodyMoved_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_bodySwitchStaticDynamic_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_bodyAttached_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_bodyDetached_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_bodyShapeChanged_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_bodyChanged_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_constraintBufferFull_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_constraintBufferChanged_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_constraintCreated_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_constraintDestroyed_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_constraintEnabled_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_constraintDisabled_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_immediateConstraintAdded_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_preCollide_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_postCollide_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_preSolve_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_postSolve_m_slots_m_ptrAndInt;
    uint64_t m_commandDispatcher;
    uint64_t m_traceDispatcher_m_pntr;
    uint64_t m_userData;
    hkVector4f m_gravity;  // src: reasoned name
    uint64_t m_defaultModifierSet_m_pntr;
    uint64_t m_materialLibrary_m_pntr;
    uint64_t m_motionPropertiesLibrary_m_pntr;
    uint64_t m_qualityLibrary_m_pntr;
    uint64_t m_dirtyMaterials_m_storage_m_words_m_data;
    uint64_t unk5E8;
    uint64_t unk5F0;
    uint64_t m_dirtyQualities_m_storage_m_words_m_data;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t m_shapeManager_m_mutableShapeInfos_m_data;
    uint64_t unk618;
    uint64_t m_shapeManager_m_freeMutableShapeInfos_m_data;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t m_shapeTagCodec_m_pntr;
    uint64_t m_nullShapeTagCodec;
    uint64_t m_eventDispatcher_m_pntr;
    uint64_t m_internalPhysicsCommandDispatcher_m_pntr;
    uint64_t unk658;
    uint64_t m_postCollideTask;
    uint64_t m_postSolveTask;
    uint64_t unk670;
    uint64_t m_simulationContext;
    uint64_t m_actionManager;
    uint64_t unk688;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;  // src: reasoned name
};

// src: PC_PDB_2019 (class name)
class hknpBSWorld : public hknpWorld {
public:
    // src: reasoned name (0x141d6d8d0 where not inlined)
    void MarkForRead() { worldLock.LockForRead(); }
    // src: reasoned name (0x141d6d890 where not inlined)
    void MarkForWrite() { worldLock.LockForWrite(); }
    // src: reasoned name (0x141d6d8f0 where not inlined)
    void UnmarkForRead() { worldLock.UnlockRead(); }
    // src: reasoned name (0x141d6d8b0 where not inlined)
    void UnmarkForWrite() { worldLock.UnlockWrite(); }

    uint64_t unk6A0;
    uint64_t m_threadSafetyCheck_m_criticalSection_m_section_OwningThread;
    uint64_t m_threadSafetyCheck_m_criticalSection_m_section_LockSemaphore;
    uint64_t m_threadSafetyCheck_m_criticalSection_m_section_SpinCount;
    uint64_t unk6C0;
    uint64_t unk6C8;
    uint64_t m_userData;
    BSReadWriteLock worldLock;  // src: reasoned name
};

// Set while the current thread must not take world marks.
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// src: PC_PDB_2019 (class name)
class bhkWorld {
public:
    // src: PC_PDB_2019 0x141d6e840
    const hkVector4f& GetGravity() const;

    void* vtable00;
    uint64_t unk08;
    uint64_t spTaskQueue_m_pntr;
    uint64_t StepListenerA_pBuffer;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t spBehaviorInterface_m_pntr;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    hknpBSWorld* worldNP;  // src: reasoned name
};

// src: PC_PDB_2019 (class name)
class bhkAutoWorldMark {
public:
    enum MarkType {
        kRead,   // src: reasoned name
        kWrite,  // src: reasoned name
        kNone    // src: reasoned name
    };

    // src: PC_PDB_2019 0x140064d40 where not inlined
    bhkAutoWorldMark(const bhkWorld* world, MarkType type) : markType(type)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            if (world) {
                markedWorld = world->worldNP;
                if (markedWorld) {
                    if (markType == kRead) {
                        markedWorld->MarkForRead();
                    } else {
                        markedWorld->MarkForWrite();
                    }
                }
            } else {
                markedWorld = 0;
            }
        } else {
            markedWorld = 0;
            markType = kNone;
        }
    }

    // src: PC_PDB_2019 0x1400586c0 where not inlined
    ~bhkAutoWorldMark()
    {
        if (markedWorld) {
            if (markType == kRead) {
                markedWorld->UnmarkForRead();
            } else {
                markedWorld->UnmarkForWrite();
            }
            markedWorld = 0;
            markType = kNone;
        }
    }

    hknpBSWorld* markedWorld;  // src: reasoned name
    MarkType markType;         // src: reasoned name
};

// The gravity used when there is no physics world.
extern const hkVector4f g_vectorfConstants_2_m128_f32_0;

// src: PC_PDB_2019 0x141d6e840
const hkVector4f& bhkWorld::GetGravity() const
{
    bhkAutoWorldMark mark(this, bhkAutoWorldMark::kRead);
    if (worldNP) {
        return worldNP->getGravity();
    }
    return g_vectorfConstants_2_m128_f32_0;
}
}   // namespace ns_bhkWorld_GetGravity

// @f4 0x141d6e910  bshavok/bhkWorld.cpp:2785
namespace ns_bhkWorld_AddTrapListener {
class hknpWorld;
class bhkTrapListener;
class bhkWorld;

extern __declspec(thread) uint8_t bhkAutoWorldMark_UseEmptyMarks;


template <class T0, class T1>
class hkSignal2
{
public:
    struct Slot;
    template <class TListener, class TFunc>
    Slot* subscribe(TListener* apListener, TFunc aFunc, const char* apName);

private:
    void* m_data;
};

class hknpWorld
{
public:
    uint8_t unk_000[0x4d8];
    hkSignal2<hknpWorld*, hknpBodyId> bodyAddedSignal;
    hkSignal2<hknpWorld*, hknpBodyId> bodyRemovedSignal;
    uint8_t unk_4e8[0x1f0];
    BSReadWriteLock lock;
};

class bhkTrapListener
{
public:
    uint8_t unk_00[8];
    bhkWorld* world;

    void onBodyAddedSignal(hknpWorld* apWorld, hknpBodyId aBodyId);
    void onBodyRemovedSignal(hknpWorld* apWorld, hknpBodyId aBodyId);
};

class bhkWorld
{
public:
    uint8_t unk_000[0x60];
    hknpWorld* world;
    uint8_t unk_068[0xf8];
    bhkTrapListener* trapListener;

    void AddTrapListener(bhkTrapListener* apListener);
};

struct ScopedWorldWriteLock
{
    hknpWorld* target;
    int mode;

    ScopedWorldWriteLock(hknpWorld* apWorld) : target(apWorld), mode(1)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            target->lock.LockForWrite();
        }
        else
        {
            target = 0;
            mode = 2;
        }
    }

    ~ScopedWorldWriteLock()
    {
        if (target)
        {
            if (mode == 0)
                target->lock.UnlockRead();
            else
                target->lock.UnlockWrite();
        }
    }
};

// src: PC_PDB_2019 0x141d6e910
void bhkWorld::AddTrapListener(bhkTrapListener* apListener)
{
    if (this->world)
    {
        ScopedWorldWriteLock lock(this->world);
        this->world->bodyAddedSignal.subscribe(apListener, &bhkTrapListener::onBodyAddedSignal, "bhkTrapListener");
        this->world->bodyRemovedSignal.subscribe(apListener, &bhkTrapListener::onBodyRemovedSignal, "bhkTrapListener");
    }

    this->trapListener = apListener;
    if (apListener)
        apListener->world = this;
}
}   // namespace ns_bhkWorld_AddTrapListener

// @f4 0x141d6f7b0  bshavok/bhkWorld.cpp:1233
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("g_vectorfConstants")
namespace ns_bhkWorld_InitializeClothJobs {
#define g_vectorfConstants g_vectorfConstants_2
#define NIPOINT3A_SPECIAL_MEMBERS

extern unsigned long hkMonitorStream_m_instance;
extern const char str_TtbhkWorld_InitializeClothJobs[];
extern const char str_Et[];
struct hkMonitorStream {
    struct TimerCommand {
        const char *name;
        unsigned ticks;
    };
    char *m_start;
    char *m_end;
    char *m_capacity;
    char *m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
    void timer(const char *name) {
        TimerCommand *entry = reinterpret_cast<TimerCommand *>(m_end);
        if (m_end < m_capacityMinus16) {
            entry->name = name;
            entry->ticks = static_cast<unsigned>(__rdtsc());
            m_end = reinterpret_cast<char *>(entry + 1);
        }
    }
    static hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
    }
};
class ReadGuard {
public:
    BSReadWriteLock *held;
    ReadGuard() : held(0) {}
    void Acquire(BSReadWriteLock *lock) { if (lock) { lock->LockForRead(); held = lock; } }
    ~ReadGuard() { if (held) held->UnlockRead(); }
};
class hclClothInstance;
class hkBitField;
namespace BSClothUtils {
class BSTransformSet {
public:
    char transforms[0x170];
    NiPoint3A SimulationOffset;
    hclClothInstance* pCloth;
    char frameState[56];
    const NiTransform &GetRootTransform() const;
    void BeginFrame(float previous, float current, float delta, float step, unsigned count);
};
void Teleport(hclClothInstance *, const hkQsTransformf &, const hkQsTransformf &,
              const hkBitField *, hkQsTransformf *);
}
class hclClothInstance : public hkReferencedObject {
public:
    char instanceState[0x30];
    hkArray<BSClothUtils::BSTransformSet *> m_transformSets;
    char actions[16];
};
class hclConstraintStiffnessModelUtil {
public:
    enum Type { STANDARD, LEGACY, SLOW_MOTION };
    static void setStiffnessModel(hclClothInstance *, Type, float, float);
};
struct hclOperatorExecutionData {
    float m_timeStep;
    class hclWorld* m_world;
    hclClothInstance* m_clothInstance;
    void* m_runtimeBuffer;
    hkBool m_onTheFlyNotifications;
    float m_stateTiming;
};
struct __declspec(align(16)) hclFullClothJob {
    char jobHeader[16];
    hclOperatorExecutionData m_executionData;
};
class hclBSWorld {
public:
    char header[0x10];
    hkArray<hclClothInstance *> m_clothInstances;
    char worldState[0x80];
    BSReadWriteLock WorldLock;
};
class hclBSClothParameterizedWindAction {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void apply();
    virtual void getSpuDispatchId();
    virtual void isActive();
    virtual void Update(float frameDelta);
};
extern hkArray<hclFullClothJob> BSClothJobs_ClothJobA;
extern hclBSClothParameterizedWindAction **bhkWorld_WindActionPoolA;
extern unsigned bhkWorld_uiactionPoolSize, bhkWorld_uiNumClothStepsS;
extern float bhkWorld_fDeltaTimeS, bhkWorld_fStepTimeS, bhkWorld_fClothUpdateRemainderS, BSTimer_fGlobalTimeMultiplier;
extern const hkQsTransformf hkQsTransformf_identityStorage_2;
extern void hclWorld_startStepMultiThreaded(hclBSWorld *, void *, unsigned, float, char *, hkArray<hclFullClothJob> *);
class bhkWorld {
public:
    char worldState[0x148];
    hclBSWorld *spClothWorld;
    char *pClothStepBuffer;
    char setup[0x18];
    bool bGlobalWindActivated, bAdded, bEnabled;
    char tail[13];
    void InitializeClothJobs(unsigned auiThreadCount);
protected:
    void ResizeClothBuffer(unsigned);
};
static_assert(sizeof(bhkWorld)==384 && sizeof(hclBSWorld)==168 && sizeof(hclClothInstance)==96, "world");
static_assert(sizeof(hclFullClothJob)==64 && sizeof(BSClothUtils::BSTransformSet)==448, "cloth");
static_assert(sizeof(hkMonitorStream)==40, "monitor");
// src: PC_PDB_2019 0x141d6f7b0
void bhkWorld::InitializeClothJobs(unsigned auiThreadCount) {
    hkMonitorStream &timer = hkMonitorStream::getInstance();
    timer.timer(str_TtbhkWorld_InitializeClothJobs);
    {
    ReadGuard guard;
    guard.Acquire(&spClothWorld->WorldLock);
    ResizeClothBuffer(auiThreadCount);
    if (bhkWorld_fStepTimeS > 0.0f) {
        float delta = bhkWorld_fDeltaTimeS;
        float accumulated = bhkWorld_fClothUpdateRemainderS + delta;
        if (!(accumulated >= bhkWorld_fStepTimeS)) {
            delta = bhkWorld_fStepTimeS - bhkWorld_fClothUpdateRemainderS;
            accumulated = bhkWorld_fStepTimeS;
        }
        if (bGlobalWindActivated) {
            for (unsigned i = 0; i < bhkWorld_uiactionPoolSize; ++i) {
                hclBSClothParameterizedWindAction *listener = bhkWorld_WindActionPoolA[i];
                if (listener)
                    listener->Update(delta);
            }
        }
        float previous = bhkWorld_fClothUpdateRemainderS;
        unsigned steps = static_cast<unsigned>(accumulated / bhkWorld_fStepTimeS);
        bhkWorld_uiNumClothStepsS = steps < 6 ? steps : 6;
        bhkWorld_fClothUpdateRemainderS = accumulated - bhkWorld_uiNumClothStepsS * bhkWorld_fStepTimeS;
        float factor = 1.0f / BSTimer_fGlobalTimeMultiplier;
        float slowMotion = factor;
        if (!(slowMotion >= 1.0f))
            slowMotion = 1.0f;
        float stepLength = bhkWorld_fStepTimeS * factor;
        if (spClothWorld) {
            const hkArray<hclClothInstance *> &instances = spClothWorld->m_clothInstances;
            for (hclClothInstance *cloth : instances) {
                hclConstraintStiffnessModelUtil::setStiffnessModel(cloth, hclConstraintStiffnessModelUtil::SLOW_MOTION, slowMotion, 1.0f);
                if (cloth->m_transformSets.getSize() > 0) {
                    BSClothUtils::BSTransformSet *first = cloth->m_transformSets[0];
                    auto& root = first->GetRootTransform();
                    const NiPoint3& position = root.m_Translate;
                    NiPoint3 oldTranslation = {position.x - first->SimulationOffset.x,
                        position.y - first->SimulationOffset.y,
                        position.z - first->SimulationOffset.z};
                    bool teleported = false;
                    if (oldTranslation.x*oldTranslation.x + oldTranslation.y*oldTranslation.y + oldTranslation.z*oldTranslation.z > 900000000.0f) {
                        hkQsTransformf previousWorld;
                        NiPoint4 translation = {oldTranslation.x, oldTranslation.y, oldTranslation.z, 0.0f};
                        previousWorld.m_translation.m_quad = _mm_load_ps(translation.m_pt);
                        previousWorld.m_rotation.setIdentity();
                        previousWorld.m_scale.setConstant<HK_QUADREAL_1>();
                        BSClothUtils::Teleport(cloth, previousWorld, hkQsTransformf_identityStorage_2, 0, 0);
                        teleported = true;
                    }
                    for (BSClothUtils::BSTransformSet *current : cloth->m_transformSets) {
                        if (teleported)
                            {
                            __declspec(align(16)) NiPoint3A translation(position);
                            _mm_store_ps(&current->SimulationOffset.x, _mm_load_ps(&translation.x));
                        }
                        current->BeginFrame(previous, bhkWorld_fClothUpdateRemainderS, delta, bhkWorld_fStepTimeS, bhkWorld_uiNumClothStepsS);
                    }
                }
            }
            BSClothJobs_ClothJobA.reserve((spClothWorld->m_clothInstances.getSize()+2)*bhkWorld_uiNumClothStepsS - 2);
            hclWorld_startStepMultiThreaded(spClothWorld, 0, auiThreadCount, stepLength, pClothStepBuffer, &BSClothJobs_ClothJobA);
            for (int i=0; i<BSClothJobs_ClothJobA.getSize(); ++i)
                BSClothJobs_ClothJobA[i].m_executionData.m_clothInstance->addReference();
        }
    }
    }
    timer.timer(str_Et);
}
}   // namespace ns_bhkWorld_InitializeClothJobs
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141d70240  bshavok/bhkWorld.cpp:1050
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("ReleaseDefaultShape")
#pragma push_macro("SetMemorySystemInstance")
#pragma push_macro("TheadLocalColObjDeferredReleaseA")
#pragma push_macro("backfaceCollisionModifier")
#pragma push_macro("bipedOrientationController")
#pragma push_macro("clothJobs")
#pragma push_macro("collisionFilter")
#pragma push_macro("multithreadedSystem")
#pragma push_macro("pPersistentStreamAlloc")
#pragma push_macro("pStepLocalAlloc")
#pragma push_macro("pmemSysS")
#pragma push_macro("shapeCodec")
#pragma push_macro("spBodyQualityLibrary")
#pragma push_macro("threadMemoryContext")
#pragma push_macro("windListenerCount")
#pragma push_macro("windListeners")
namespace ns_bhkWorld_QuitSystem {
#define BSTARRAY_SPECIAL_MEMBERS

class bhkWorld {
public:
  static void QuitSystem();
};
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  __forceinline void Clear() {
    T *items = static_cast<T *>(this->data);
    if (items) {
      for (unsigned i = 0, count = size; i < count; ++i, ++items)
        items->~T();
      this->Deallocate();
      size = 0;
    }
  }
  __forceinline ~BSTArray() { Clear(); }
};
class WindListener : public hkReferencedObject {};
class hknpBodyQualityLibrary : public hkReferencedObject {};
class bhkMultithreadedSystem {
public:
  ~bhkMultithreadedSystem();
};
class bhkCollisionFilter {
public:
  virtual ~bhkCollisionFilter();
};
class hkMemorySystem {
public:
  virtual ~hkMemorySystem();
  virtual void mainInit();
  virtual hkResult mainQuit(int flags);
};
struct ClothJob {
  char jobHeader[0x20];
  hkReferencedObject *cloth;
  char jobData[0x18];
};

#define windListeners bhkWorld_WindActionPoolA
#define windListenerCount bhkWorld_uiactionPoolSize
#define backfaceCollisionModifier BSTSingletonSDMBase_pinstanceS_hknpBackfaceCollisionModifier
#define shapeCodec BSTSingletonSDMBase_pinstanceS_hknpBSShapeCodec
#define bipedOrientationController BSTSingletonSDMBase_pinstanceS_bhkBipedOrientationController
#define multithreadedSystem BSTSingletonSDMBase_pinstanceS_bhkMultithreadedSystem
#define collisionFilter BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter
#define clothJobs BSClothJobs_ClothJobA
#define threadMemoryContext etMemContextS

extern BSTArray<hkRefPtr<WindListener>> windListeners;
extern unsigned windListenerCount;
extern BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>>>
    TheadLocalColObjDeferredReleaseA;
extern hkRefPtr<hknpBodyQualityLibrary> spBodyQualityLibrary;
extern hknpBackfaceCollisionModifier *backfaceCollisionModifier;
extern hknpBSShapeCodec *shapeCodec;
extern bhkBipedOrientationController *bipedOrientationController;
extern bhkMultithreadedSystem *multithreadedSystem;
extern bhkCollisionFilter *collisionFilter;
extern hkArray<ClothJob> clothJobs;
extern hkBlockStreamAllocator *pPersistentStreamAlloc, *pStepLocalAlloc;
extern hkMemorySystem *pmemSysS;
extern __declspec(thread) unsigned threadMemoryContext;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned next) : previous(threadMemoryContext) {
    threadMemoryContext = next;
  }
  ~MemoryContext() { threadMemoryContext = previous; }
};
template <class T> void DestroySingleton(T *&instance) {
  if (instance) {
    instance->~T();
    instance = 0;
  }
}
namespace BSConnectPoint {
void UnregisterLoaders();
}
class bhkCharacterControllerCinfo {
public:
  static void ReleaseDefaultManager();
};
#define ReleaseDefaultShape bhkCharacterControllerCinfo_ReleaseDefaultShape
extern void ReleaseDefaultShape();
namespace bhkCollisionQuery {
void KillSDM();
}
class bhkCharacterController {
public:
  static void KillSDM();
};
extern void bhkVisualDebugger_KillSDM();
namespace hkBaseSystem {
hkResult quit();
}
#define SetMemorySystemInstance hkMemorySystem_replaceInstance
extern void SetMemorySystemInstance(hkMemorySystem *system);

// src: PC_PDB_2019 0x141d70240
void bhkWorld::QuitSystem() {
  MemoryContext context(0x33);
  windListeners.Clear();
  windListenerCount = 0;
  TheadLocalColObjDeferredReleaseA.Clear();
  spBodyQualityLibrary = 0;
  BSConnectPoint::UnregisterLoaders();
  bhkCharacterControllerCinfo::ReleaseDefaultManager();
  ReleaseDefaultShape();
  DestroySingleton(backfaceCollisionModifier);
  DestroySingleton(shapeCodec);
  bhkCollisionQuery::KillSDM();
  bhkCharacterController::KillSDM();
  bhkVisualDebugger_KillSDM();
  DestroySingleton(bipedOrientationController);
  DestroySingleton(multithreadedSystem);
  DestroySingleton(collisionFilter);
  clothJobs.clearAndDeallocate();
  if (pPersistentStreamAlloc)
    pPersistentStreamAlloc->removeReference();
  if (pStepLocalAlloc)
    pStepLocalAlloc->removeReference();
  hkBaseSystem::quit();
  pmemSysS->mainQuit(3);
  pmemSysS->~hkMemorySystem();
  pmemSysS = 0;
  SetMemorySystemInstance(0);
}
}   // namespace ns_bhkWorld_QuitSystem
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("ReleaseDefaultShape")
#pragma pop_macro("SetMemorySystemInstance")
#pragma pop_macro("TheadLocalColObjDeferredReleaseA")
#pragma pop_macro("backfaceCollisionModifier")
#pragma pop_macro("bipedOrientationController")
#pragma pop_macro("clothJobs")
#pragma pop_macro("collisionFilter")
#pragma pop_macro("multithreadedSystem")
#pragma pop_macro("pPersistentStreamAlloc")
#pragma pop_macro("pStepLocalAlloc")
#pragma pop_macro("pmemSysS")
#pragma pop_macro("shapeCodec")
#pragma pop_macro("spBodyQualityLibrary")
#pragma pop_macro("threadMemoryContext")
#pragma pop_macro("windListenerCount")
#pragma pop_macro("windListeners")

// @f4 0x141d70640  bshavok/bhkWorld.cpp:1668
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
namespace ns_bhkWorld_PickObject {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants g_vectorfConstants_2

class hknpBodyId {
public:
  unsigned m_serialAndIndex;
  hknpBodyId() : m_serialAndIndex(0x7fffffffu) {}
};
typedef hkHandle<unsigned short, 0xffff, struct hknpMaterialIdDiscriminant>
    hknpMaterialId;
class hknpCollisionFilter;
struct hknpCollisionQuery {
  hkPadSpu<hknpCollisionFilter *> m_filter;
  hknpQueryFilterData m_filterData;
  hkUint8 m_levelOfDetail;
  hknpCollisionQuery() {
    m_filter = 0;
    m_levelOfDetail = 0;
  }
};
struct hknpCollisionResult {
  struct BodyInfo {
    hknpBodyId m_bodyId;
    hknpMaterialId m_shapeMaterialId;
    hkPadSpu<unsigned> m_shapeKey;
    hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
    hkPadSpu<unsigned __int64> m_shapeUserData;
    void reset() {
      m_bodyId = hknpBodyId();
      m_shapeKey = ~0u;
      m_shapeMaterialId = hknpMaterialId::invalid();
      m_shapeCollisionFilterInfo = 0;
      m_shapeUserData = 0;
    }
  };
  hkVector4f m_position;
  hkVector4f m_normal;
  hkPadSpu<float> m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  unsigned m_queryType;
  hkPadSpu<unsigned> m_hitResult;
  hknpCollisionResult() { reset(); }
  void reset() {
    m_queryType = 0;
    m_hitResult = 0;
    m_fraction = 3.40282e38f;
    m_position.setZero();
    m_normal.setZero();
    m_queryBodyInfo.reset();
    m_hitBodyInfo.reset();
  }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
  hknpCollisionQueryCollector()
      : m_hints(0),
        m_earlyOutThreshold(hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>()) {}
  virtual void reset();
  virtual void addHit(const hknpCollisionResult &hit);
  virtual bool hasHit() const;
  virtual unsigned getNumHits() const;
  virtual const hknpCollisionResult *getHits() const;
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};
class hknpClosestHitCollector : public hknpCollisionQueryCollector {
public:
  hknpClosestHitCollector() : m_hasHit(false) {}
  hknpCollisionResult m_hit;
  hkBool m_hasHit;
};
struct hknpRayCastQuery : hknpCollisionQuery {
  hkcdRay m_ray;
  unsigned m_flags;
  hknpRayCastQuery() : m_flags(0) {}
};
class hknpCollisionFilter : public hkReferencedObject {
public:
  unsigned char m_type;
};
class hknpBSCustomCollisionFilter : public hknpCollisionFilter {
public:
  hkUlong CollideAgainstLayers;
  unsigned CustomFilter;
  bool IgnoreNoCollisionFlag;
  hknpBSCustomCollisionFilter() {
    m_type = 4;
    CollideAgainstLayers = 0;
    CustomFilter = 0;
    IgnoreNoCollisionFlag = false;
  }
};

extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];

struct TimerRecord {
  const char *name;
  unsigned ticks;
};
struct hkMonitorStream {
  void *start;
  TimerRecord *end;
  void *capacity;
  TimerRecord *limit;
  void timer(const char *name) {
    TimerRecord *command = end;
    if (command < limit) {
      command->name = name;
      const unsigned ticks = static_cast<unsigned>(__rdtsc());
      command->ticks = ticks;
      end = command + 1;
    }
  }
};

class hknpThreadSafetyCheck {
public:
  void acquireReadAccess();
  void releaseReadAccess();
  void acquireWriteAccess();
  void releaseWriteAccess();
  template <int Mode> class Accessor;
};
template <int Mode> class hknpThreadSafetyCheck::Accessor {
  hknpThreadSafetyCheck &m_owner;

public:
  Accessor(hknpThreadSafetyCheck &owner) : m_owner(owner) {
    if (Mode)
      m_owner.acquireWriteAccess();
    else
      m_owner.acquireReadAccess();
  }
  ~Accessor() {
    if (Mode)
      m_owner.releaseWriteAccess();
    else
      m_owner.releaseReadAccess();
  }
};
class hknpWorld : public hkReferencedObject {
public:
  char worldState[0x150 - 0x10];
  struct hknpModifierManager {
    char modifierState[0x5e8];
    hkRefPtr<hknpCollisionFilter> m_collisionFilter;
  } *m_modifierManager;
  char managers[0x690 - 0x158];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;
  hknpCollisionFilter *getCollisionFilter() const {
    hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
    hknpCollisionFilter *const collisionFilter =
        m_modifierManager->m_collisionFilter;
    return collisionFilter;
  }
  void castRay(const hknpRayCastQuery &, hknpCollisionQueryCollector *) const;
};
class hknpBSWorld : public hknpWorld {
public:
  char worldData[0x6d8 - 0x698];
  BSReadWriteLock WorldLock;
};
class bhkPickData {
public:
  hknpRayCastQuery npCastQuery;
  hknpCollisionResult npResult;
  hkRefPtr<hknpBSWorld> spCastWorld;
  hkUlong CustomCollideLayers;
  hknpCollisionQueryCollector *pnpCollector;
  unsigned eCollectorType;
  bool IncrementPickTime, AllowFailedPicks, bPickFailed;
  void Reset();
};
class bhkWorld {
public:
  char worldState[0x60];
  hkRefPtr<hknpBSWorld> spWorldNP;
  bool PickObject(bhkPickData &arPickData);
};
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

struct bhkWorldReadLock {
  hknpBSWorld *world;
  enum LockMode { Read, Write, Disabled };
  LockMode mode;
  __forceinline bhkWorldReadLock(bhkWorld *apWorld) : mode(Read) {
    if (!bhkAutoWorldMark_UseEmptyMarks) {
      world = apWorld->spWorldNP;
      if (world)
        world->WorldLock.LockForRead();
    } else {
      world = 0;
      mode = Disabled;
    }
  }
  __forceinline ~bhkWorldReadLock() {
    if (world) {
      if (mode == Read)
        world->WorldLock.UnlockRead();
      else
        world->WorldLock.UnlockWrite();
    }
  }
};

class hknpAllHitsCollector : public hknpCollisionQueryCollector {
public:
  void sortHits();
};
extern bool bhkWorld_bPickCountOverride, bhkWorld_bVatsReplay;
extern float bhkWorld_fCurrentPickTime, bhkWorld_fMaxPickTimeVATS, bhkWorld_fMaxPickTime;
extern const unsigned hknpBSCustomCollisionFilter_QueryFilterValueSC;

// src: PC_PDB_2019 0x141d70640
bool bhkWorld::PickObject(bhkPickData &arPickData) {
  bool hit = false;
  arPickData.Reset();
  if (arPickData.AllowFailedPicks && !bhkWorld_bPickCountOverride &&
      bhkWorld_fCurrentPickTime > (bhkWorld_bVatsReplay ? bhkWorld_fMaxPickTimeVATS : bhkWorld_fMaxPickTime)) {
    arPickData.bPickFailed = true;
  } else {
    static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance))
        ->timer("TtPickObject");
    hknpBSWorld *world = spWorldNP;
    if (world) {
      bhkWorldReadLock lock(this);
      arPickData.spCastWorld = world;
      hknpClosestHitCollector closest;
      hknpCollisionQueryCollector *collector =
          arPickData.pnpCollector ? arPickData.pnpCollector : &closest;
      collector->reset();
      hknpBSCustomCollisionFilter customFilter;
      customFilter.CollideAgainstLayers = arPickData.CustomCollideLayers;
      if (!arPickData.CustomCollideLayers) {
        arPickData.npCastQuery.m_filter = world->getCollisionFilter();
      } else {
        customFilter.CustomFilter =
            arPickData.npCastQuery.m_filterData.m_collisionFilterInfo;
        arPickData.npCastQuery.m_filterData.m_collisionFilterInfo =
            hknpBSCustomCollisionFilter_QueryFilterValueSC;
        arPickData.npCastQuery.m_filter = &customFilter;
      }
      world->castRay(arPickData.npCastQuery, collector);
      if (collector->hasHit()) {
        hit = true;
        if (!arPickData.eCollectorType && arPickData.pnpCollector)
          static_cast<hknpAllHitsCollector *>(collector)->sortHits();
        arPickData.npResult = *collector->getHits();
      }
    }
    static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance))
        ->timer(str_Et);
  }
  return hit;
}
}   // namespace ns_bhkWorld_PickObject
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141d70b30  bshavok/bhkWorld.cpp:1760
namespace ns_bhkWorld_AddObjectsAndMoveController {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

class bhkWorld;
class bhkNPCollisionObject;

class BSXFlags
{
public:
    static BSXFlags* Find(NiObjectNET* apObject);

    char pad[0x18];
    int iFlags;
};


class hknpBSWorld
{
public:
    char pad[0x6d8];
    BSReadWriteLock WorldLock;
};

class bhkWorld
{
public:
    bool AddObjectsAndMoveController(NiAVObject* apObject, NiAVObject* apRoot);

    char pad[0x60];
    hknpBSWorld* spWorldNP;
};

struct NPCollisionObjectVTable
{
    void* pInheritedMethods[46];
    void (*AddToWorld)(bhkNPCollisionObject*, bhkWorld&);
};

class bhkNPCollisionObject
{
public:
    void AddToWorld(bhkWorld& arWorld)
    {
        pVTable->AddToWorld(this, arWorld);
    }

private:
    const NPCollisionObjectVTable* pVTable;
};

class BSMemoryContextScope
{
public:
    explicit BSMemoryContextScope(uint32_t auiContext) : uiOldContext(etMemContextS)
    {
        etMemContextS = auiContext;
    }

    ~BSMemoryContextScope() { etMemContextS = uiOldContext; }

private:
    uint32_t uiOldContext;
};

class bhkWorldWriteLocker
{
public:
    explicit bhkWorldWriteLocker(hknpBSWorld* apWorld) : pWorld(apWorld), eMode(Write)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (pWorld)
                pWorld->WorldLock.LockForWrite();
        }
        else
        {
            pWorld = 0;
            eMode = None;
        }
    }

    ~bhkWorldWriteLocker()
    {
        if (pWorld)
        {
            if (eMode == Read)
                pWorld->WorldLock.UnlockRead();
            else
                pWorld->WorldLock.UnlockWrite();
        }
    }

private:
    enum Mode { Read, Write, None };
    hknpBSWorld* pWorld;
    Mode eMode;
};



template <class T, class Alloc, unsigned int N>
class BSTObjectArena : public Alloc
{
    struct Page
    {
        T aItems[N];
        Page* pNext;
    };

public:
    struct iterator
    {
        iterator(T* apCurrent, Page* apPage) : pCurrent(apCurrent), pPage(apPage) {}
        bool operator!=(const iterator& arOther) const { return pCurrent != arOther.pCurrent; }

        iterator& operator++()
        {
            T* pPageEnd = pPage->aItems + N;
            ++pCurrent;
            if (pCurrent >= pPageEnd)
            {
                pPage = pPage->pNext;
                if (pPage)
                    pCurrent = pPage->aItems;
            }
            return *this;
        }

        T& operator*() const { return *pCurrent; }
        T* pCurrent;
        Page* pPage;
    };

    BSTObjectArena() : pHead(0), ppTail(&pHead), pTail(0), pFree(0), pEnd(0), pBegin(0), uiSize(0) {}
    ~BSTObjectArena();

    __forceinline iterator end() const
    {
        T* p = pEnd;
        if (pTail && p >= pTail->aItems + N && pTail->pNext)
            p = pTail->pNext->aItems;
        return iterator(p, 0);
    }

    __forceinline iterator begin() const
    {
        return pBegin == pEnd ? end() : iterator(pHead ? pBegin : 0, pHead);
    }

private:
    Page* pHead;
    Page** ppTail;
    Page* pTail;
    Page* pFree;
    T* pEnd;
    T* pBegin;
    unsigned int uiSize;
};

typedef BSTObjectArena<bhkNPCollisionObject*, BSTObjectArenaScrapAlloc, 32> CollisionObjectArena;

struct MoveControllerVisitor
{
    CollisionObjectArena& colObjA;
    bhkWorld* pWorld;
    unsigned int& objectGroup;
    bool& firstColObject;
    NiAVObject*& pRoot;
};

extern "C" int BSVisit_TraverseScenegraphNPCollision_lambda_298d2b16(NiAVObject* apRoot, const MoveControllerVisitor& arVisitor);

// src: PC_PDB_2019 0x141d70b30
bool bhkWorld::AddObjectsAndMoveController(NiAVObject* apObject, NiAVObject* apRoot)
{
    BSMemoryContextScope context(0x36);
    if (apObject && apRoot)
    {
        BSXFlags* pFlags = BSXFlags::Find(apRoot);
        const int iAdd = pFlags ? pFlags->iFlags & 2 : 0;
        if (iAdd)
        {
            bhkWorldWriteLocker worldLock(spWorldNP);
            bool firstColObject = true;
            unsigned int objectGroup = 0;
            CollisionObjectArena colObjA;
            MoveControllerVisitor visitor = { colObjA, this, objectGroup, firstColObject, apRoot };
            BSVisit_TraverseScenegraphNPCollision_lambda_298d2b16(apRoot, visitor);

            for (bhkNPCollisionObject* pCollision : colObjA)
                pCollision->AddToWorld(*this);
        }
    }
    return false;
}
}   // namespace ns_bhkWorld_AddObjectsAndMoveController

// @f4 0x141d71c50  bshavok/bhkWorld.cpp:2408
namespace ns_bhkWorld_AddObject {
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;  // set while this thread already holds the physics world
extern bool bhkWorld_bInitGroupDuringAdd;


class CFilter {
public:
  ~CFilter() {}
  unsigned int GetSystemGroup() const { return filter >> 16; }
  unsigned int GetLayer() const { return filter & 0x7f; }
  void SetSystemGroup(unsigned int auiGroup) { filter = (auiGroup << 16) | (filter & 0xffff); }
  unsigned int filter;
};

class bhkCollisionFilter {
public:
  char pad00[0x1c];
  unsigned int uiNextFreeSystemGroup;
  char pad20[0xa0 - 0x20];
  unsigned int LayerSystemGroupA[128];
  unsigned int GetNewSystemGroup() {
    uiNextFreeSystemGroup = (uiNextFreeSystemGroup + 1) & 0xffff;
    if (uiNextFreeSystemGroup == 0)
      uiNextFreeSystemGroup = 10;
    return uiNextFreeSystemGroup;
  }
};
extern bhkCollisionFilter *BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter;

class hknpBSWorld {
public:
  char pad[0x6d8];
  BSReadWriteLock WorldLock;
};

class bhkWorld;
class bhkNPCollisionObject;

namespace bhkWorldNS {
class IObjectFilter {
public:
  virtual bool Accept(bhkNPCollisionObject *apCollision);
};
struct ObjectRecData {
  bhkWorld *pWorld;
  void *pUnk08;
  unsigned int bAdded : 1;
  unsigned int uiPad14;
  unsigned int uiSystemGroup;
  unsigned int uiPad1c;
  int iCount;
  unsigned int uiPad24;
  void *pUnk28;
  IObjectFilter *pFilter;
};
}

class bhkWorld : public NiObject {
public:
  char pad10[0x60 - 0x10];
  hknpBSWorld *spWorldNP;
  char pad68[0x180 - 0x68];
  static void AddObject(bhkNPCollisionObject *apCollision, bhkWorldNS::ObjectRecData &arData);
};

class bhkWorldLock {
public:
  enum { READ, WRITE, NONE };
  bhkWorldLock(bhkWorld *apWorld) : pWorld(0), eType(WRITE) {
    if (!bhkAutoWorldMark_UseEmptyMarks) {
      if (apWorld) {
        pWorld = apWorld->spWorldNP;
        if (pWorld)
          pWorld->WorldLock.LockForWrite();
      }
    } else {
      eType = NONE;
    }
  }
  ~bhkWorldLock() {
    if (pWorld) {
      if (eType == READ)
        pWorld->WorldLock.UnlockRead();
      else
        pWorld->WorldLock.UnlockWrite();
    }
  }
  hknpBSWorld *pWorld;
  int eType;
};

template <class T, class Owner> class NiTFlags {
public:
  void SetBit(T aMask, bool abVal) {
    if (abVal)
      uFlags |= aMask;
    else
      uFlags &= ~aMask;
  }
  T uFlags;
};

class bhkNPCollisionObject {
public:
  virtual ~bhkNPCollisionObject();
  virtual void DeleteThis();
  virtual void GetRTTI();
  virtual void v03();
  virtual void v04();
  virtual void IsSwitchNode();
  virtual void IsFadeNode();
  virtual void IsMultiBoundNode();
  virtual void IsGeometry();
  virtual void IsTriStrips();
  virtual void IsTriShape();
  virtual void IsDynamicTriShape();
  virtual void IsSegmentedTriShape();
  virtual void IsSubIndexTriShape();
  virtual void IsNiGeometry();
  virtual void IsNiTriBasedGeom();
  virtual void IsNiTriShape();
  virtual void IsParticlesGeom();
  virtual void IsParticleSystem();
  virtual void IsLinesGeom();
  virtual void IsLight();
  virtual void IsBhkNiCollisionObject();
  virtual void IsBhkBlendCollisionObject();
  virtual void IsBhkRigidBody();
  virtual void IsBhkLimitedHingeConstraint();
  virtual void IsbhkNPCollisionObject();
  virtual void CreateClone();
  virtual void LoadBinary();
  virtual void LinkObject();
  virtual void RegisterStreamables();
  virtual void SaveBinary();
  virtual void IsEqual();
  virtual void ProcessClone();
  virtual void PostLinkObject();
  virtual void StreamCanSkip();
  virtual void GetStreamableRTTI();
  virtual void GetBlockAllocationSize();
  virtual void GetGroup();
  virtual void SetGroup();
  virtual void IsNiControllerManager();
  virtual void SetSceneGraphObject();
  virtual void UpdateWorldData();
  virtual void Initialize();
  virtual void Convert();
  virtual void LockMotionImpl();
  virtual void CreateInstance(bhkWorld &arWorld);
  virtual void AddToWorld(bhkWorld &arWorld);
  virtual void RemoveFromWorld();
  virtual bool SetCollisionFilterInfo(CFilter aFilterInfo);
  CFilter GetCollisionFilterInfo() const;
  unsigned int uiRefCount;
  char pad0c[0x18 - 0x0c];
  NiTFlags<unsigned short, bhkNPCollisionObject> flags;
  void SetKeyframed(bool abKeyframed) {
    flags.SetBit(4, abKeyframed);
    if (abKeyframed)
      flags.SetBit(8, true);
  }
};

// src: PC_PDB_2019 0x141d71c50
void bhkWorld::AddObject(bhkNPCollisionObject *apCollision, bhkWorldNS::ObjectRecData &arData) {
  apCollision->SetKeyframed(arData.bAdded);
  bool bnotify = !arData.pFilter || arData.pFilter->Accept(apCollision);
  if (bnotify) {
    hknpBSWorld *pworldNP = arData.pWorld ? arData.pWorld->spWorldNP : 0;
    bhkWorldLock lock(arData.pWorld);
    if (pworldNP) {
      apCollision->CreateInstance(*arData.pWorld);
      apCollision->AddToWorld(*arData.pWorld);
      if (bhkWorld_bInitGroupDuringAdd) {
        CFilter ifilter = apCollision->GetCollisionFilterInfo();
        unsigned int uiGroup = ifilter.GetSystemGroup();
        if (!arData.uiSystemGroup) {
          if (!uiGroup) {
            uiGroup = BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter->LayerSystemGroupA[ifilter.GetLayer()];
            if (!uiGroup)
              uiGroup = BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter->GetNewSystemGroup();
          }
          arData.uiSystemGroup = uiGroup;
        }
        ifilter.SetSystemGroup(arData.uiSystemGroup);
        apCollision->SetCollisionFilterInfo(ifilter);
      }
    }
  }
  arData.bAdded = 0;
  ++arData.iCount;
}
}   // namespace ns_bhkWorld_AddObject

// @f4 0x141d72090  bshavok/bhkWorld.cpp:2684
namespace ns_bhkWorld_AddPhysicsStepListener {
// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};


// Holds a write lock for the length of a scope.
class BSAutoWriteLock {
public:
    explicit BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(this->data); }

    int GetItemIndex(const T& aItem)
    {
        int iIndex = -1;
        for (uint32_t i = 0; i < this->size && iIndex == -1; ++i)
        {
            if (QData()[i] == aItem)
                iIndex = i;
        }
        return iIndex;
    }

    uint32_t Add(const T& aItem)
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        const uint32_t uiIndex = this->AddUninitialized(kFunctor, this->capacity, sizeof(T));
        new (&QData()[uiIndex]) T(aItem);
        return uiIndex;
    }
};

class bhkIWorldStepListener;

class bhkWorld {
public:
    void AddPhysicsStepListener(bhkIWorldStepListener& arListener);

    unsigned char unknown0[0x18];
    BSTArray<bhkIWorldStepListener*, BSTArrayHeapAllocator> StepListenerA;   // 0x18
    unsigned char unknown30[0x18];
    BSReadWriteLock StepListenerALock;                                        // 0x48
};

// src: PC_PDB_2019 0x141d72090
// Adds a listener to the physics step, once, under the listener list's write lock (memory context 51).
void bhkWorld::AddPhysicsStepListener(bhkIWorldStepListener& arListener)
{
    MemoryContextScope kContext(51);
    BSAutoWriteLock kLock(StepListenerALock);
    bhkIWorldStepListener* pListener = &arListener;
    if (StepListenerA.GetItemIndex(pListener) == -1)
        StepListenerA.Add(pListener);
}
}   // namespace ns_bhkWorld_AddPhysicsStepListener

// @f4 0x141d72190  bshavok/bhkWorld.cpp:2694
namespace ns_bhkWorld_RemovePhysicsStepListener {


enum MEM_CONTEXT { kHavokContext = 0x33 };
extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }
    ~AutoMemContext() { etMemContextS = previousContext; }

private:
    MEM_CONTEXT previousContext;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Find(const T& value) const
    {
        const uint32_t notFound = static_cast<uint32_t>(-1);
        uint32_t index = notFound;
        for (uint32_t i = 0; i < size && index == notFound; ++i) {
            if (static_cast<const T*>(data)[i] == value) {
                index = i;
            }
        }
        return index;
    }

    void Remove(uint32_t index)
    {
        if (size == 1) {
            if (data) {
                size = 0;
            }
        } else {
            MoveItems(data, index, index + 1, size - index - 1, sizeof(T));
            --size;
        }
    }
};

class bhkIWorldStepListener;

class hkbnpPhysicsInterface;
class bhkWorld {
public:
    bool RemovePhysicsStepListener(bhkIWorldStepListener& listener);

private:
    unsigned char m_baseAndTaskQueue[0x18];
    BSTArray<bhkIWorldStepListener*> StepListenerA;
    hkbnpPhysicsInterface* spBehaviorInterface;
    BSReadWriteLock CharProxyManagerLock;
    BSReadWriteLock CharRigidBodyManagerLock;
    BSReadWriteLock StepListenerALock;
};

// src: PC_PDB_2019 0x141d72190
bool bhkWorld::RemovePhysicsStepListener(bhkIWorldStepListener& arListener)
{
    AutoMemContext context(kHavokContext);
    bool removed = false;
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(StepListenerALock);
    const uint32_t index = StepListenerA.Find(&arListener);
    if (index != static_cast<uint32_t>(-1)) {
        StepListenerA.Remove(index);
        removed = true;
    }
    return removed;
}
}   // namespace ns_bhkWorld_RemovePhysicsStepListener

// @f4 0x141d72510  bshavok/bhkWorld.cpp:2802
namespace ns_bhkWorld_AddPhysicsSystem {
// The thread is inside a Havok world step (the world is already locked for it).
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;


class hknpWorld
{
public:
    enum AdditionMode { DO_NOT_ADD_BODIES, ADD_BODIES_NOW, ADD_BODIES_LATER };
    enum AdditionFlagsEnum { ADD_AS_ACTIVE = 1 };
};

struct hknpActivationMode
{
    enum Enum { KEEP_DEACTIVATED, ACTIVATE };
};


class hknpPhysicsSystem
{
public:
    void addToWorld(hknpWorld::AdditionMode mode, hkFlags<hknpWorld::AdditionFlagsEnum, unsigned char> flags,
                    hknpActivationMode::Enum activationMode);
};

class hknpBSWorld : public hknpWorld
{
public:
    char unk00[0x6d8];
    BSReadWriteLock worldLock;   // 6d8
};

// Scoped lock on a Havok world; does nothing while the thread is inside the world's step.
struct hknpBSWorldLock
{
    enum { kRead, kWrite, kNone };

    hknpBSWorldLock(hknpBSWorld* w, int m) : world(w), mode(m)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (world)
            {
                if (mode == kRead)
                    world->worldLock.LockForRead();
                else
                    world->worldLock.LockForWrite();
            }
        }
        else
        {
            world = 0;
            mode = kNone;
        }
    }
    ~hknpBSWorldLock()
    {
        if (world)
        {
            if (mode == kRead)
                world->worldLock.UnlockRead();
            else
                world->worldLock.UnlockWrite();
        }
    }

    hknpBSWorld* world;
    int mode;
};

class bhkWorld
{
public:
    void AddPhysicsSystem(hknpPhysicsSystem& system, bool activate);

    char unk00[0x60];
    hknpBSWorld* pWorld;   // 60
    char unk68[0x15c - 0x68];
    hknpWorld::AdditionMode additionMode;   // 15c
};

// src: symbol map (?AddPhysicsSystem@bhkWorld@@QEAAXAEAVhknpPhysicsSystem@@_N@Z)
void bhkWorld::AddPhysicsSystem(hknpPhysicsSystem& arPhysicsSystem, bool aStartActive)
{
    hknpBSWorldLock lock(pWorld, hknpBSWorldLock::kWrite);
    if (!aStartActive)
        arPhysicsSystem.addToWorld(additionMode, hknpWorld::ADD_AS_ACTIVE, hknpActivationMode::KEEP_DEACTIVATED);
    else
        arPhysicsSystem.addToWorld(additionMode, 0, hknpActivationMode::ACTIVATE);
}
}   // namespace ns_bhkWorld_AddPhysicsSystem

// @f4 0x141d72770  bshavok/bhkWorld.cpp:2821
namespace ns_bhkWorld_CreateRagdollInstance {

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

class hknpWorld {
public:
    enum AdditionMode { ADD_BODY_NOW = 0 };
    enum AdditionFlagsEnum { NO_ADDITION_FLAGS = 0 };
};

class hknpBSWorld : public hknpWorld {
public:
    BSReadWriteLock& GetWorldLock()
    {
        return *reinterpret_cast<BSReadWriteLock*>(reinterpret_cast<char*>(this) + 0x6d8);
    }

    static bool IsLockingDisabled()
    {
        return bhkAutoWorldMark_UseEmptyMarks;
    }
};

class hknpRagdollData;
class hknpPhysicsSystem {
public:
    enum Flags { ADD_TO_WORLD_AND_ACTIVATE = 5 };
};

class hknpRagdoll {
public:
    hknpRagdoll(const hknpRagdollData* data, hknpWorld* world, const hkTransformf& transform,
                hknpWorld::AdditionMode mode, hkFlags<hknpWorld::AdditionFlagsEnum, unsigned char> additionFlags,
                hknpPhysicsSystem::Flags flags);

    static hknpRagdoll* Allocate()
    {
        const int objectSize = 88;
        return static_cast<hknpRagdoll*>(static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter))->heap().blockAlloc(objectSize));
    }
};

class bhkWorld {
    hknpBSWorld* GetWorldNP() const
    {
        return *reinterpret_cast<hknpBSWorld* const*>(reinterpret_cast<const char*>(this) + 0x60);
    }

public:
    hknpRagdoll* CreateRagdollInstance(hknpRagdollData& arPhysicsSystem, const hkTransformf& arInitialTransf);
};

// src: PC_PDB_2019 0x141d72770
hknpRagdoll* bhkWorld::CreateRagdollInstance(hknpRagdollData& arPhysicsSystem, const hkTransformf& arInitialTransf)
{
    hknpBSWorld* world = GetWorldNP();
    enum LockMode { kRead, kWrite, kNone };
    LockMode lockMode = kWrite;
    if (!hknpBSWorld::IsLockingDisabled()) {
        if (world)
            world->GetWorldLock().LockForWrite();
    } else {
        world = nullptr;
        lockMode = kNone;
    }

    hknpRagdoll* result = nullptr;
    if (hknpRagdoll* storage = hknpRagdoll::Allocate()) {
        result = ::new (storage) hknpRagdoll(&arPhysicsSystem, GetWorldNP(), arInitialTransf,
                                             hknpWorld::ADD_BODY_NOW, hknpWorld::NO_ADDITION_FLAGS,
                                             hknpPhysicsSystem::ADD_TO_WORLD_AND_ACTIVATE);
    }
    if (world) {
        if (lockMode == kRead)
            world->GetWorldLock().UnlockRead();
        else
            world->GetWorldLock().UnlockWrite();
    }
    return result;
}
}   // namespace ns_bhkWorld_CreateRagdollInstance

// @f4 0x141d732b0  bshavok/bhkWorld.cpp:547
namespace ns_BSClothJobs_SolveClothJob {
extern unsigned long hkMonitorStream_m_instance;
extern __declspec(thread) unsigned etMemContextS;

struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned id) : previous(etMemContextS) { etMemContextS = id; }
  ~MemoryContext() { etMemContextS = previous; }
};

class hkMonitorStream {
public:
  struct Command {
    const char *m_commandAndMonitor;
  };
  struct TimerCommand : Command {
    hkUint32 m_time0;
    hkUint32 m_time1;
    __forceinline void setTime() { m_time0 = static_cast<hkUint32>(__rdtsc()); }
  };
  struct TimerBeginObjectNameCommand : TimerCommand {
    const char *m_objectName;
  };
  __forceinline hkBool32 memoryAvailable() const {
    return m_end < m_capacityMinus16;
  }
  __forceinline char *getEnd() { return m_end; }
  __forceinline void setEnd(char *ptr) { m_end = ptr; }
  static __forceinline hkMonitorStream &getInstance() {
    return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
  }
  static __forceinline hkMonitorStream *getInstancePtr() {
    return static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
  }

  char *m_start;
  char *m_end;
  char *m_capacity;
  char *m_capacityMinus16;
};

__forceinline void TimerIntern(hkMonitorStream &stream, const char *name) {
  if (stream.memoryAvailable()) {
    hkMonitorStream::TimerCommand *__restrict h =
        reinterpret_cast<hkMonitorStream::TimerCommand *>(stream.getEnd());
    h->m_commandAndMonitor = name;
    h->setTime();
    stream.setEnd(reinterpret_cast<char *>(h + 1));
  }
}
__forceinline void TimerBegin(const char *name) {
  hkMonitorStream &mStream = hkMonitorStream::getInstance();
  TimerIntern(mStream, name);
}
__forceinline void TimerEnd() {
  hkMonitorStream &mStream = hkMonitorStream::getInstance();
  TimerIntern(mStream, "Et");
}

class hkTimeFunctionHelper {
public:
  __forceinline hkTimeFunctionHelper(hkMonitorStream *stream, const char *name)
      : m_stream(stream) {
    TimerIntern(*stream, name);
  }
  __forceinline ~hkTimeFunctionHelper() { TimerIntern(*m_stream, "Et"); }
  hkMonitorStream *m_stream;
};

class hclWorld {
public:
  bool _reusingBuffers() const;
  void *_getNextAvailableBuffer();
};
class hclSimClothData {
public:
  struct OverridableSimulationInfo {
    char settings[0x1e];
    hkBool m_transferMotionEnabled;
  };
  struct TransferMotionData {
    int m_transformSetIndex;
    int m_transformIndex;
  };
  char simData[0x150];
  TransferMotionData m_transferMotionData;
};
class hclSimClothInstance : public hkReferencedObject {
public:
  const hclSimClothData::OverridableSimulationInfo &getSimulationInfo() const;
  const hclSimClothData *m_simClothData;
  hkArray<hkVector4f> m_particlePositions;
  hkArray<hkVector4f> m_previousPositions;
  char simulationState[0x120 - 0x38];
  hkTransformf m_worldFromModel;
};
class hclClothState {
public:
  char stateData[0x18];
  hkArray<int> m_operators;
};
class hclClothData : public hkReferencedObject {
public:
  hkStringPtr m_name;
  char simAndBufferData[0x48 - 0x18];
  hkArray<hclOperator *> m_operators;
  hkArray<hclClothState *> m_clothStateDatas;
};
class hclTransformSet : public hkReferencedObject {
public:
  hkArray<hkMatrix4f> m_transforms;
};
class hclOperatorExecutionData;
class hclClothInstance : public hkReferencedObject {
public:
  void setCurrentState(unsigned int state);
  void _preExecuteCloth(hclOperatorExecutionData &executionData);
  void _postExecuteCloth(hclOperatorExecutionData &executionData);
  const hclClothData *m_clothData;
  int m_currentState;
  hkArray<hclSimClothInstance *> m_simClothInstances;
  hkArray<void *> m_bufferSets;
  hkArray<hclTransformSet *> m_transformSets;
};
class hclOperatorExecutionData {
public:
  void *m_userData;
  hclWorld *m_world;
  hclClothInstance *m_clothInstance;
  void *m_buffer;
};
class hclOperatorDispatcher {
public:
  static void _dispatchCpu(const hclOperator *op,
                           const hclOperatorExecutionData &executionData);
};
class hclCharacterUtils {
public:
  static void resetPreviousTransferMotionTransform(
      hclClothInstance *clothInstance, hclSimClothInstance *simClothInstance);
  static void transferMotionPrevBufferOnly(
      hclSimClothInstance *simClothInstance, hkQsTransformf &previousLocation,
      hkQsTransformf &newLocation, float blendAmountTranslation,
      float blendAmountRotation);
};
extern void hkQsTransformf_setFromTransform_hkTransformf(hkQsTransformf *self, const hkTransformf &transform);
extern hkUint64 hkStopwatch_getTickCounter();
extern hkUint64 hkStopwatch_getTicksPerSecond();
extern float hkStopwatch_divide64(hkUint64 a, hkUint64 b);

namespace BSClothUtils {
class BSTransformSet : public hclTransformSet {
public:
  void BeginFrame(float afPreviousFrameRemainder, float afCurrentFrameReminder,
                  float afFrameDelta, float afStepLength,
                  unsigned int auiNumSteps);
  bool QClothSupportsLOD() const;
  void ResetPrediction();
  char boneAndPoseState[0x194 - 0x20];
  int eTargetLodLevel;
  int AnimateStateIndex;
  int SimulateStateIndex;
  int TransitionToSimulateStage;
  float fFrameDelta;
  float fStepLength;
  float fPreviousFrameRemainder;
  float fCurrentFrameRemainder;
  bool bFirstFrame;
  bool bFirstStep;
  bool bFirstStepInSimulate;
  bool bSettleOnTransitionToSim;
};
} // namespace BSClothUtils

struct ClothJobData {
  char jobState[0x10];
  hclOperatorExecutionData executionData;
  unsigned outputCount;
  float fElapsedTime;
  char rest[8];
};
extern ClothJobData *BSClothJobs_ClothJobA;
extern unsigned BSClothJobs_uNumSimSettleSteps_uValue_str;
extern float bhkWorld_fStepTimeS;

namespace BSClothJobs {
// src: PC_PDB_2019 0x141d732b0
void SolveClothJob(void *apData) {
  hkTimeFunctionHelper jobTimer(hkMonitorStream::getInstancePtr(),
                                "TtSolveClothJob");
  MemoryContext context(0x3a);
  ClothJobData &data = BSClothJobs_ClothJobA[static_cast<int>(reinterpret_cast<hkLong>(apData))];
  unsigned uiNumSteps = 1;
  const hclClothData *clothData = data.executionData.m_clothInstance->m_clothData;
  int state = data.executionData.m_clothInstance->m_currentState;
  const hclClothState *clothState = clothData->m_clothStateDatas[state];
  BSClothUtils::BSTransformSet *transformSet =
      static_cast<BSClothUtils::BSTransformSet *>(
          data.executionData.m_clothInstance->m_transformSets[0]);
  if (transformSet->bSettleOnTransitionToSim &&
      transformSet->eTargetLodLevel == ::BSClothUtils::LOD_SIMULATED &&
      transformSet->TransitionToSimulateStage != 0 &&
      transformSet->bFirstFrame && transformSet->bFirstStep) {
    uiNumSteps = BSClothJobs_uNumSimSettleSteps_uValue_str;
    transformSet->BeginFrame(0.0f, 0.0f, uiNumSteps * bhkWorld_fStepTimeS,
                             bhkWorld_fStepTimeS, uiNumSteps);
  }
  for (unsigned step = 0; step < uiNumSteps; ++step) {
    {
      hkTimeFunctionHelper switchTimer(hkMonitorStream::getInstancePtr(),
                                       "TtSwitchClothState");
      int targetLod = transformSet->eTargetLodLevel;
      if (transformSet->QClothSupportsLOD()) {
        if (targetLod == 0) {
          if (state == transformSet->SimulateStateIndex) {
            state = transformSet->AnimateStateIndex;
            data.executionData.m_clothInstance->setCurrentState(state);
            clothState = clothData->m_clothStateDatas[state];
            transformSet->ResetPrediction();
          }
          transformSet->TransitionToSimulateStage = 0;
        } else if (state == transformSet->AnimateStateIndex) {
          if (transformSet->TransitionToSimulateStage == -1) {
            transformSet->TransitionToSimulateStage = 0;
          } else if (transformSet->TransitionToSimulateStage == 0) {
            hclClothInstance *clothInstance = data.executionData.m_clothInstance;
            for (hclSimClothInstance **it = clothInstance->m_simClothInstances.begin(),
                                     **itEnd = clothInstance->m_simClothInstances.end();
                 it != itEnd; ++it) {
              hclSimClothInstance *simCloth = *it;
              simCloth->m_previousPositions = simCloth->m_particlePositions;
              hclCharacterUtils::resetPreviousTransferMotionTransform(
                  clothInstance, simCloth);
            }
            transformSet->TransitionToSimulateStage = 1;
          } else {
            transformSet->bFirstStepInSimulate = true;
            hclClothInstance *clothInstance = data.executionData.m_clothInstance;
            for (hclSimClothInstance **it = clothInstance->m_simClothInstances.begin(),
                                     **itEnd = clothInstance->m_simClothInstances.end();
                 it != itEnd; ++it) {
              hclSimClothInstance *simCloth = *it;
              if (simCloth->getSimulationInfo().m_transferMotionEnabled) {
                const hclSimClothData *simClothData = simCloth->m_simClothData;
                hclTransformSet *set = clothInstance->m_transformSets
                    [simClothData->m_transferMotionData.m_transformSetIndex];
                hkQsTransformf currentWorldFromModel;
                currentWorldFromModel.set4x4ColumnMajor(
                    &set->m_transforms[simClothData->m_transferMotionData
                                           .m_transformIndex](0, 0));
                hkQsTransformf previousWorldFromModel;
                hkQsTransformf_setFromTransform_hkTransformf(&previousWorldFromModel,
                              simCloth->m_worldFromModel);
                hclCharacterUtils::transferMotionPrevBufferOnly(
                    simCloth, previousWorldFromModel, currentWorldFromModel,
                    1.0f, 1.0f);
              }
            }
            state = transformSet->SimulateStateIndex;
            data.executionData.m_clothInstance->setCurrentState(state);
            clothState = clothData->m_clothStateDatas[state];
            transformSet->TransitionToSimulateStage = 0;
          }
        }
      }
    }
    if (data.executionData.m_world->_reusingBuffers()) {
      data.executionData.m_buffer =
          data.executionData.m_world->_getNextAvailableBuffer();
      if (!data.executionData.m_buffer)
        continue;
    }
    hkUint64 startTicks = hkStopwatch_getTickCounter();
    if (hkMonitorStream::getInstance().memoryAvailable()) {
      hkMonitorStream::TimerBeginObjectNameCommand *__restrict h =
          reinterpret_cast<hkMonitorStream::TimerBeginObjectNameCommand *>(
              hkMonitorStream::getInstance().getEnd());
      h->m_commandAndMonitor = "Ot";
      h->m_objectName =
          data.executionData.m_clothInstance->m_clothData->m_name.cString();
      h->setTime();
      hkMonitorStream::getInstance().setEnd(reinterpret_cast<char *>(h + 1));
    }
    data.executionData.m_clothInstance->_preExecuteCloth(data.executionData);
    TimerBegin("TtExecute Operators");
    for (const int *it = clothState->m_operators.begin(),
                   *itEnd = clothState->m_operators.end();
         it != itEnd; ++it)
      hclOperatorDispatcher::_dispatchCpu(clothData->m_operators[*it],
                                          data.executionData);
    TimerEnd();
    hkUint64 elapsedTicks = hkStopwatch_getTickCounter() - startTicks;
    data.fElapsedTime = hkStopwatch_divide64(elapsedTicks, hkStopwatch_getTicksPerSecond());
    data.executionData.m_clothInstance->_postExecuteCloth(data.executionData);
    TimerEnd();
  }
}
} // namespace BSClothJobs
}   // namespace ns_BSClothJobs_SolveClothJob

// @f4 0x141d73bc0  bshavok/bhkWorld.cpp:1776
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_bhkWorld_lambda_298d2b16_operator_call {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace DirectX {
struct __declspec(align(16)) XMVECTORF32 {
  union {
    float f[4];
    __m128 v;
  };
  operator __m128() const { return v; }
};
struct __declspec(align(16)) XMVECTORI32 {
  union {
    int i[4];
    __m128 v;
  };
  operator __m128() const { return v; }
};
extern const XMVECTORF32 g_XMOne;
extern const XMVECTORF32 g_XMIdentityR3;
extern const XMVECTORI32 g_XMMask3;
} // namespace DirectX


static __forceinline __m128 TransformDirection(__m128 translation, __m128 x, __m128 y, __m128 z) {
    // Weight the rotation rows by the three translation components.
    translation = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(translation, translation, 0xaa), z),
                             _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(translation, translation, 0), x),
                                        _mm_mul_ps(_mm_shuffle_ps(translation, translation, 0x55), y)));
    return translation;
}

// Q14: Construct the inverse directly in the temporary used by the transform product.
struct InverseTransform : NiTransform {
    explicit InverseTransform(const NiTransform& source) {
        // The inverse starts with unit scale before the packed translation replaces it.
        m_fScale = 1.0f;
        __m128 x = _mm_load_ps(source.m_Rotate.m_pEntry[0].m_pt);
        __m128 y = _mm_load_ps(source.m_Rotate.m_pEntry[1].m_pt);
        __m128 z = _mm_load_ps(source.m_Rotate.m_pEntry[2].m_pt);
        __m128 w = DirectX::g_XMIdentityR3.v;
        const __m128 xy = _mm_shuffle_ps(x, y, 0x44);
        const __m128 xyHigh = _mm_shuffle_ps(x, y, 0xee);
        const __m128 zw = _mm_shuffle_ps(z, w, 0x44);
        __m128 translation = _mm_load_ps(&source.m_Translate.x);
        x = _mm_shuffle_ps(xy, zw, 0x88);
        y = _mm_shuffle_ps(xy, zw, 0xdd);
        const __m128 zwHigh = _mm_shuffle_ps(z, w, 0xee);
        z = _mm_shuffle_ps(xyHigh, zwHigh, 0x88);
        __m128 scale = _mm_div_ps(DirectX::g_XMOne.v, _mm_shuffle_ps(translation, translation, 0xff));
        translation = _mm_sub_ps(_mm_setzero_ps(), translation);
        __m128 inv = _mm_mul_ps(TransformDirection(translation, x, y, z), scale);
        // Store the reciprocal scale in the W component.
        inv = _mm_shuffle_ps(inv, inv, 0x27);
        inv = _mm_move_ss(inv, scale);
        inv = _mm_shuffle_ps(inv, inv, 0x27);
        _mm_store_ps(m_Rotate.m_pEntry[0].m_pt, x);
        _mm_store_ps(m_Rotate.m_pEntry[1].m_pt, y);
        _mm_store_ps(m_Rotate.m_pEntry[2].m_pt, z);
        _mm_store_ps(&m_Translate.x, inv);
    }
};


namespace hknpActivationBehavior {
enum Enum { KEEP, ACTIVATE };
}

class hknpWorld {
public:
  void setBodyTransform(hknpBodyId bodyId, const hkTransformf &transform,
                        hknpActivationBehavior::Enum activationBehavior);
};

class hknpBSWorld : public hknpWorld {};

class hknpApiCommand {
public:
  unsigned short m_sizePaddedTo16;
  unsigned char m_filterBits;
  unsigned char m_primaryType;
  unsigned short m_secondaryType;

  __forceinline hknpApiCommand(unsigned short secondaryType,
                               unsigned short size)
      : m_sizePaddedTo16(size), m_filterBits(0), m_primaryType(1),
        m_secondaryType(secondaryType) {}
};

struct hknpSetBodyTransformCommand : hknpApiCommand {
  hknpBodyId m_bodyId;
  hknpActivationBehavior::Enum m_activationBehavior;
  hkTransformf m_transform;

  __forceinline hknpSetBodyTransformCommand(
      hknpBodyId bodyId, const hkTransformf &transform,
      hknpActivationBehavior::Enum activationBehavior)
      : hknpApiCommand(6, sizeof(hknpSetBodyTransformCommand)),
        m_bodyId(bodyId), m_activationBehavior(activationBehavior),
        m_transform(transform) {}
};

extern __declspec(thread) bool hknpBSWorld_ShouldDeferCmds;

namespace DeferredPhysicsWorld {
void AddCommand(const hknpApiCommand &arNPCommand, hknpBSWorld *apPhysicsWorld);

static __forceinline void
SetBodyTransform(hknpBSWorld *apWorld, hknpBodyId aBodyId,
                 const hkTransformf &arTransform,
                 hknpActivationBehavior::Enum aeBehavior) {
  if (!hknpBSWorld_ShouldDeferCmds)
    apWorld->setBodyTransform(aBodyId, arTransform, aeBehavior);
  else
    AddCommand(hknpSetBodyTransformCommand(aBodyId, arTransform, aeBehavior),
               apWorld);
}
} // namespace DeferredPhysicsWorld

class NiCollisionObject;

class NiAVObject {
public:
  unsigned char pad_0000[0x70];
  NiTransform m_kWorld;
  unsigned char pad_00b0[0x50];
  NiCollisionObject *m_spCollisionObject;
  unsigned __int64 m_uFlags;

  void SetCollisionObject(NiCollisionObject *pkCollisionObject);

  __forceinline void SetBit(bool bValue, unsigned __int64 uMask) {
    m_uFlags = bValue ? (m_uFlags | uMask) : (m_uFlags & ~uMask);
  }
  void SetSelectiveUpdate(bool bValue) { SetBit(bValue, 0x2); }
  void SetSelectiveUpdateTransforms(bool bValue) { SetBit(bValue, 0x4); }
  void SetSelectiveUpdateRigid(bool bValue) { SetBit(bValue, 0x10); }
};

class NiCollisionObject : public NiObject {
public:
  virtual void SetSceneGraphObject();
  virtual void UpdateWorldData();
  virtual void Initialize();
  virtual void Convert();
  NiAVObject *m_pkSceneObject;
};

class bhkNPCollisionObjectBase : public NiCollisionObject {
public:
  virtual void LockMotionImpl();
  unsigned short m_uFlags;
};

class CFilter {
public:
  unsigned int uiFilter;
  CFilter() {}
  unsigned int GetSystemGroup() const { return uiFilter >> 16; }
  unsigned int GetCollisionLayer() const { return uiFilter & 0x7f; }
  void SetSystemGroup(unsigned int auiGroup) {
    uiFilter = (auiGroup << 16) | static_cast<unsigned short>(uiFilter);
  }
};

namespace hknpMotionPropertiesId {
enum Preset { STATIC, DYNAMIC, KEYFRAMED };
}

class hknpBody {
public:
  unsigned char pad_0000[0x40];
  unsigned int m_flags;
};

class bhkWorld {
public:
  unsigned char pad_0000[0x60];
  hknpBSWorld *spWorldNP;
};

class bhkNPCollisionObject : public bhkNPCollisionObjectBase {
public:
  virtual void CreateInstance(bhkWorld &arWorld);
  virtual void AddToWorld(bhkWorld &arWorld);
  virtual void RemoveFromWorld();
  virtual bool SetCollisionFilterInfo(CFilter auiFilterInfo);
  unsigned char pad_0020[0x10];

  hknpBodyId GetBodyId() const;
  hknpBody *AccessBody();
  void SetMotionType(hknpMotionPropertiesId::Preset aeType) const;
  CFilter GetCollisionFilterInfo() const;
  bool IsBodyStaticOrKeyframed() const;
  bool IsBodyConstrainedToWorld() const;
};

class bhkNPCollisionProxyObject : public bhkNPCollisionObjectBase {
public:
  bhkNPCollisionProxyObject(bhkNPCollisionObject &arColObj,
                            const NiTransform &arOffset);
  unsigned char pad_0020[0x50];
};

class bhkCollisionFilter {
public:
  unsigned char pad_0000[0x1c];
  unsigned int uiNextFreeSystemGroup;
  unsigned char pad_0020[0x80];
  unsigned int uiLayerSystemGroup[128];

  unsigned int GetNewSystemGroup() {
    uiNextFreeSystemGroup = (uiNextFreeSystemGroup + 1) & 0xffff;
    if (!uiNextFreeSystemGroup)
      uiNextFreeSystemGroup = 10;
    return uiNextFreeSystemGroup;
  }
};

extern bhkCollisionFilter *BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter;
extern bool bhkWorld_bInitGroupDuringAdd;
extern const __m128 vBS2HkScaleSC_bhkWorld;


template <class T, class Alloc, unsigned int N> class BSTObjectArena {
private:
  void *Reserve();

public:
  __forceinline void push_back(const T &arValue) {
    void *pSlot = Reserve();
    if (pSlot)
      new (pSlot) T(arValue);
  }
};

struct Closure {
  BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>
      &arColObjs;
  bhkWorld *pWorld;
  unsigned int &uiSystemGroup;
  bool &bRootColObj;
  NiAVObject *&pRoot;
};

// The anonymous call operator receives its captures before the collision object.
// src: PC_PDB_2019 0x141d73bc0
int bhkWorld_lambda_298d2b16_operator_call(Closure *self, bhkNPCollisionObject *apColObj) {
  self->arColObjs.push_back(apColObj);

  NiAVObject *pObject = apColObj->m_pkSceneObject;
  pObject->SetSelectiveUpdateRigid(false);
  pObject->SetSelectiveUpdate(true);
  pObject->SetSelectiveUpdateTransforms(true);
  apColObj->CreateInstance(*self->pWorld);

  hkTransformf worldTransfHk;
  worldTransfHk.getRotation().getColumn(0).m_quad = _mm_and_ps(
      _mm_load_ps(pObject->m_kWorld.m_Rotate.m_pEntry[0].m_pt),
      DirectX::g_XMMask3);
  worldTransfHk.getRotation().getColumn(1).m_quad = _mm_and_ps(
      _mm_load_ps(pObject->m_kWorld.m_Rotate.m_pEntry[1].m_pt),
      DirectX::g_XMMask3);
  worldTransfHk.getRotation().getColumn(2).m_quad = _mm_and_ps(
      _mm_load_ps(pObject->m_kWorld.m_Rotate.m_pEntry[2].m_pt),
      DirectX::g_XMMask3);
  __m128i kTranslation = _mm_or_si128(
      _mm_castps_si128(_mm_mul_ps(
          _mm_load_ps(&pObject->m_kWorld.m_Translate.x), vBS2HkScaleSC_bhkWorld)),
      _mm_castps_si128(DirectX::g_XMIdentityR3));
  worldTransfHk.getTranslation().m_quad =
      *reinterpret_cast<__m128 *>(&kTranslation);

  hknpBSWorld *pPhysicsWorld = self->pWorld->spWorldNP;
  DeferredPhysicsWorld::SetBodyTransform(
      pPhysicsWorld, apColObj->GetBodyId(), worldTransfHk,
      hknpActivationBehavior::ACTIVATE);

  hknpBody *pBody = apColObj->AccessBody();
  if (pBody && (pBody->m_flags & 0x10000)) {
    apColObj->SetMotionType(hknpMotionPropertiesId::KEYFRAMED);
    pBody->m_flags &= ~0x10000;
  }

  if (bhkWorld_bInitGroupDuringAdd) {
    CFilter colObjFilter = apColObj->GetCollisionFilterInfo();
    unsigned int uiGroup = colObjFilter.GetSystemGroup();
    if (!self->uiSystemGroup) {
      if (!uiGroup) {
        uiGroup = BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter
                      ->uiLayerSystemGroup[colObjFilter.GetCollisionLayer()];
        if (!uiGroup)
          uiGroup = BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter->GetNewSystemGroup();
        self->uiSystemGroup = uiGroup;
      } else {
        self->uiSystemGroup = uiGroup;
      }
    }
    colObjFilter.SetSystemGroup(self->uiSystemGroup);
    apColObj->SetCollisionFilterInfo(colObjFilter);
  }

  if (self->bRootColObj) {
    if (!apColObj->IsBodyStaticOrKeyframed() &&
        !apColObj->IsBodyConstrainedToWorld()) {
      if (self->pRoot->m_spCollisionObject != apColObj) {
        const NiTransform& world = apColObj->m_pkSceneObject->m_kWorld;
        NiTransform rootColOffset = InverseTransform(world) * self->pRoot->m_kWorld;
        bhkNPCollisionProxyObject *pProxy =
            new bhkNPCollisionProxyObject(*apColObj, rootColOffset);
        self->pRoot->SetCollisionObject(pProxy);
        pProxy->m_uFlags |= 0xc;
      } else {
        apColObj->m_uFlags |= 0xc;
      }
    }
    self->bRootColObj = false;
  }
  return BSVisit::Continue;
}
}   // namespace ns_bhkWorld_lambda_298d2b16_operator_call
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141d758f0  bshavok/bhkWorld.cpp:482
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_StepHelper_lambda_d99e8107 {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* hHandle, unsigned long dwMilliseconds);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* hSemaphore, long lReleaseCount, long* lpPreviousCount);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* hHandle, unsigned long dwMilliseconds, int bAlertable);

class hknpSolverData;

class hknpWorld
{
public:
    void generateCollideTasks(const hknpStepInput& stepInput, struct hkTaskGraph* taskGraph, hknpSolverData*& solverData);
};


struct hkTaskGraph
{
    struct TaskInfo
    {
        hkRefPtr<hkTask> m_task;
        int m_numSubTasks;
        int m_flags;
    };

    struct Dependency
    {
        int m_parent;
        int m_child;
    };

    hkArray<TaskInfo, hkContainerHeapAllocator> m_tasks;
    hkArray<Dependency, hkContainerHeapAllocator> m_dependencies;
};

namespace BSJobs
{
    class JobList
    {
    public:
        void AddJob(void(__cdecl* apFunc)(void*), void* apData, const char* apName);
        void Submit(JobList* apNext, bool abWait);
        void Reset();
    };
}

struct bhkTaskSchedule;
void bhkTaskSchedule_ctor(bhkTaskSchedule* apThis, hkTaskGraph* apGraph);
void MemoryManager_AutoScrapBuffer_dtor(bhkTaskSchedule* apThis);
void BSJobs_JobList_Wait(BSJobs::JobList* apJobList);

struct bhkTaskSchedule
{
    uint64_t m_scrap[4];
    uint32_t m_maxThreads;
    uint32_t m_jobCount;
    uint32_t m_semaphoreCount;

    bhkTaskSchedule(hkTaskGraph& arGraph)
    {
        bhkTaskSchedule_ctor(this, &arGraph);
    }

    ~bhkTaskSchedule()
    {
        MemoryManager_AutoScrapBuffer_dtor(this);
    }
};

struct bhkMultithreadedSystem
{
    uint64_t m_unk[7];
    void* m_eventHandle;
};

extern void* bhkTaskSchedule_TasksAvailSema;
extern bhkMultithreadedSystem* BSTSingletonSDMBase_pinstanceS_bhkMultithreadedSystem;
extern void ProcessTaskScheduleFn(void*);

struct StepFunctor
{
    hknpWorld* m_world;
    const hknpStepInput* m_stepInput;
    hknpSolverData** m_solverData;

    void operator()(hkTaskGraph& arGraph) const
    {
        m_world->generateCollideTasks(*m_stepInput, &arGraph, *m_solverData);
    }
};

// src: PC_PDB_2019 0x141d758f0
void StepHelper_lambda_d99e8107(hkTaskGraph& arGraph, BSJobs::JobList* apJobList, unsigned int aTotalThreads, bool abThread, const StepFunctor& aFunctor)
{
    bool bDone;
    do
    {
        aFunctor(arGraph);
        int taskCount = arGraph.m_tasks.getSize();
        bDone = (taskCount == 0);
        if (!bDone)
        {
            if (taskCount == 1 && arGraph.m_tasks[0].m_numSubTasks == 1)
            {
                arGraph.m_tasks[0].m_task->process();
            }
            else
            {
                bhkTaskSchedule schedule(arGraph);
                BSJobs_JobList_Wait(apJobList);
                uint32_t numThreads = schedule.m_maxThreads;
                if (aTotalThreads < numThreads)
                {
                    numThreads = aTotalThreads;
                }
                uint32_t numJobs = abThread ? numThreads : 0;
                schedule.m_jobCount = numJobs;
                if (numJobs != 0)
                {
                    while (WaitForSingleObject(bhkTaskSchedule_TasksAvailSema, 0) != 0x102u)
                    {
                    }
                    ReleaseSemaphore(bhkTaskSchedule_TasksAvailSema, static_cast<long>(schedule.m_semaphoreCount), 0);
                }
                for (uint32_t i = 0; i < numThreads; ++i)
                {
                    apJobList->AddJob(ProcessTaskScheduleFn, &schedule, 0);
                }
                apJobList->Submit(0, !abThread);
                WaitForSingleObjectEx(BSTSingletonSDMBase_pinstanceS_bhkMultithreadedSystem->m_eventHandle, 0xFFFFFFFFu, 0);
            }
        }
        arGraph.m_tasks.clear();
        arGraph.m_dependencies.clear();
    } while (!bDone);
}
}   // namespace ns_StepHelper_lambda_d99e8107
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141d7a2e0  bscore/BSTArray.inl:602
namespace ns_BSTArray_Add_hknpBSScaleConvexShapeCommand {
// src: PDB 1.10.155

extern "C" void DeferredPhysicsWorld_Command_ctor(void* dst, void* src);

struct DeferredPhysicsWorld {
    struct hknpBSScaleConvexShapeCommand {};
    template <class T>
    struct Command {
        uint8_t unk00[0x40];
        __forceinline Command(Command&& o) { DeferredPhysicsWorld_Command_ctor(this, &o); }
    };
};

template <uint32_t ALIGN>
class BSTAlignedHeapArrayAllocator {
public:
    class Allocator {
    public:
        void* data;
        uint32_t capacity;
    };
};

extern "C" void* BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];
extern "C" void* BSTArrayBase_IAllocatorFunctor_vftable[];

struct LocalFunctor {
    void* vftable;
    BSTAlignedHeapArrayAllocator<16>::Allocator* allocator;
    __forceinline LocalFunctor(BSTAlignedHeapArrayAllocator<16>::Allocator* a) : vftable(BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable), allocator(a) {}
    __forceinline ~LocalFunctor() { vftable = BSTArrayBase_IAllocatorFunctor_vftable; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(T&& item);
};

template <>
uint32_t BSTArray<DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>, BSTAlignedHeapArrayAllocator<16>::Allocator>::Add(
    DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>&& amValue) {
    uint32_t idx;
    {
        LocalFunctor func(this);
        idx = AddUninitialized(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&func), capacity, sizeof(DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>));
    }
    ::new (static_cast<DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>*>(data) + idx) DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>(
        static_cast<DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>&&>(amValue));
    return idx;
}
}   // namespace ns_BSTArray_Add_hknpBSScaleConvexShapeCommand

// @f4 0x141d7e1c0  Havok/physics/physics/dynamics/world/hknpWorld.inl:420
namespace ns_hknpWorld_setBodyKeyframed {

class hknpThreadSafetyCheck {
public:
    void acquireWriteAccess();
    void releaseWriteAccess();

private:
    unsigned char m_stateAndCriticalSection[0x38];
};

class hknpWorldWriteAccess {
public:
    explicit hknpWorldWriteAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireWriteAccess(); }
    ~hknpWorldWriteAccess() { m_check.releaseWriteAccess(); }

private:
    hknpThreadSafetyCheck& m_check;
};

class hknpWorld : public hkReferencedObject {
public:
    enum RebuildCachesMode : int;

    void setBodyMass(hknpBodyId bodyId, float mass);
    void setBodyKeyframed(hknpBodyId bodyId, RebuildCachesMode rebuildCaches);

private:
    unsigned char precedingThreadSafetyCheck[0x690 - sizeof(hkReferencedObject)];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: PC_PDB_2019 0x141d7e1c0
void hknpWorld::setBodyKeyframed(hknpBodyId bodyId, RebuildCachesMode)
{
    const hknpWorldWriteAccess writeAccess(m_threadSafetyCheck);
    setBodyMass(bodyId, 0.0f);
}
}   // namespace ns_hknpWorld_setBodyKeyframed

// @f4 0x141d7e210  Havok/physics/physics/dynamics/world/hknpWorld.inl:411
namespace ns_hknpWorld_setBodyStatic {

struct hknpMotionId
{
    unsigned int m_value;

    hknpMotionId()
        : m_value(0)
    {
    }
};

class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();

    unsigned char m_padding00_40[0x40];
};

struct hknpWriteAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpWriteAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireWriteAccess();
    }

    ~hknpWriteAccessGuard()
    {
        m_check.releaseWriteAccess();
    }
};

class hknpWorld
{
public:
    enum RebuildCachesMode
    {
        REBUILD_CACHES = 0,
        DONT_REBUILD_CACHES = 1
    };

    unsigned char m_padding00_690[0x690];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    void setBodyMotion(hknpBodyId bodyId, hknpMotionId motionId, RebuildCachesMode cacheBehavior);
};

class hknpBSWorld : public hknpWorld
{
public:
    void hknpWorld_setBodyStatic(hknpBodyId bodyId, hknpWorld::RebuildCachesMode cacheBehavior);
};

// src: PC_PDB_2019 0x141d6d530
void hknpBSWorld::hknpWorld_setBodyStatic(hknpBodyId bodyId, hknpWorld::RebuildCachesMode cacheBehavior)
{
    hknpWriteAccessGuard guard(m_threadSafetyCheck);
    setBodyMotion(bodyId, hknpMotionId(), cacheBehavior);
}
}   // namespace ns_hknpWorld_setBodyStatic

// @f4 0x142bffdb0
// src: PC_PDB_2019 0x142af7720: fHavokWindMultiplier. One definition, two functions: its dynamic initializer 0x142af7720 and its atexit
// destructor 0x142bffdb0.
SettingT<INISettingCollection> fHavokWindMultiplier("fHavokWindMultiplier:HAVOK", 1500.0f);

// @f4 0x142bffdf0
// src: PC_PDB_2019 0x142af7790: fMaxRandomDelay. One definition, two functions: its dynamic initializer 0x142af7790 and its atexit
// destructor 0x142bffdf0.
SettingT<INISettingCollection> fMaxRandomDelay("fMaxRandomDelay:HAVOK", -1.0f);

// @f4 0x142bffe30
// src: PC_PDB_2019 0x142af7800: fMaxWindActionTimingDifference. One definition, two functions: its dynamic initializer 0x142af7800 and its atexit
// destructor 0x142bffe30.
SettingT<INISettingCollection> fMaxWindActionTimingDifference("fMaxWindActionTimingDifference:HAVOK", 0.8f);
