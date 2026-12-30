// Functions of game/misc/TaskQueueInterface in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include "NiPoint3.h"
#include "Actor.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include <emmintrin.h>
#include <windows.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/Hazard.h"
#include "shared/RefObject.h"
#include "BSPointerHandle.h"
#include "shared/RefCounted.h"
#include "BSExtraData.h"
#include "shared/HandleManager.h"
#include "shared/TESObjectWEAP.h"
#include "shared/BGSObjectInstanceT.h"
#include "shared/BSTMessageQueue.h"
#include "types/Projectile.h"
#include "types/BGSAttackData.h"
#include "types/TBO_InstanceData.h"
#include "types/TaskQueueInterface.h"
#include "NiObjectNET.h"
#include "types/BSPackedTaskQueue.h"
#include "types/TESEffectShader.h"
#include "types/BSEffectShaderData.h"
#include "types/BGSHeadPart.h"
#include "types/BGSMaterialSwap.h"
#include "types/BGSPerk.h"
#include "types/bhkNPCollisionObject.h"
#include "types/BGSInventoryItem.h"
#include "types/Crime.h"

// @f4 0x140d586f0  game/misc/TaskQueueInterface.cpp:360
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_TaskQueueInterface_QueueCellTransformChildTask {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140d586f0
// src: PDB 1.10.155 (class layouts, members and template arguments; untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (enumeration MEM_CONTEXT)
enum MEM_CONTEXT
{
    MC_GAME_SYSTEM = 0x56
};

// src: PDB 1.10.155 (class AutoMemContext: its member and its guard operations)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = (MEM_CONTEXT)etMemContextS;
        etMemContextS = (uint32_t)memContext;
    }

    void Leave() { etMemContextS = (uint32_t)iOldMemContext; }

    ~AutoMemContext() { Leave(); }

    MEM_CONTEXT iOldMemContext;
};

// src: PDB 1.10.155 (class template NiPointer: the constructors, the destructor, the assignments, the conversions and getPtr)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject) { m_pObject = Acquire(arOther.m_pObject); }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject);
    NiPointer& operator=(const NiPointer& arOther)
    {
        if (m_pObject != arOther.m_pObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(arOther.m_pObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }
    T* operator->() const { return m_pObject; }

    bool operator==(const NiPointer& arOther) const { return m_pObject == arOther.m_pObject; }
    bool operator==(T* apObject) const { return m_pObject == apObject; }
    bool operator!=(const NiPointer& arOther) const { return m_pObject != arOther.m_pObject; }
    bool operator!=(T* apObject) const { return m_pObject != apObject; }

    T* getPtr() const { return m_pObject; }

    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }
    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    T* m_pObject;
};


class NiNode;

// src: PDB 1.10.155 (class NiAVObject: the parent and the size)
class NiAVObject : public NiObjectNET
{
public:
    NiNode* GetParent() { return m_pkParent; }
    const NiNode* GetParent() const { return m_pkParent; }

    NiNode* m_pkParent;   // 0x28
    uint8_t unknown030[0xf0];
};

// src: PDB 1.10.155 (class NiNode: the size)
class NiNode : public NiAVObject
{
public:
    uint8_t unknown120[0x20];
};

namespace
{
    // src: PDB 1.10.155 (class template NiNodeSetHashPolicy: Hash)
    template <class T>
    struct NiNodeSetHashPolicy
    {
        static unsigned int Hash(const T& arKey)
        {
            return (unsigned int)((uintptr_t)arKey.getPtr() >> 4);
        }
    };
}

// src: PDB 1.10.155 (struct template BSTSetKeyValuePolicy: the item, QKey, QValue, SetValue and Set)
template <class StoredKey, class StoredValue>
struct BSTSetKeyValuePolicy
{
    BSTSetKeyValuePolicy(const StoredKey& arKey, const StoredValue& arValue) : Item(arKey) {}

    const StoredKey& QKey() const { return Item; }
    const StoredValue& QValue() const { return Item; }
    void SetValue(const StoredValue& arValue) { Item = arValue; }
    void Set(const StoredKey& arKey, const StoredValue& arValue) { Item = arKey; }

    StoredKey Item;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the constructor and pNext)
template <class StoredKey, class StoredValue, template <class, class> class Storage>
struct BSTScatterTableEntry : protected Storage<StoredKey, StoredValue>
{
    BSTScatterTableEntry(BSTScatterTableEntry* apNext, const StoredKey& aKey, const StoredValue& aValue)
        : Storage<StoredKey, StoredValue>(aKey, aValue), pNext(apNext)
    {
    }

    using Storage<StoredKey, StoredValue>::QKey;
    using Storage<StoredKey, StoredValue>::QValue;

    void Set(const StoredKey& aKey, const StoredValue& aValue, BSTScatterTableEntry* apNext);

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits)
template <class StoredKey, class StoredValue, template <class, class> class Storage, class HashPolicy, class StoredAlloc, int BucketCount>
struct BSTScatterTableTraits
{
    typedef StoredKey KeyT;
    typedef StoredValue ValueT;
    typedef BSTScatterTableEntry<StoredKey, StoredValue, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
    typedef StoredAlloc AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the fields, HashToIndex, HashToEntry, GetAt, SetAt, GetNewEntry and ConstructEntry)
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::HashPolicyType
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyT KeyType;
    typedef typename Traits::ValueT ValueType;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const ValueType& arPreviousValue, const ValueType& arValue) const {}
    };

    static void ConstructEntry(Entry* apEntry, Entry* apNext, const KeyType& aKey, const ValueType& aValue)
    {
        new (apEntry) Entry(apNext, aKey, aValue);
    }

    unsigned int HashToIndex(unsigned int auiHashValue) const { return auiHashValue & (uiSize - 1); }

    Entry* HashToEntry(Entry* apTable, unsigned int auiHashValue)
    {
        return &apTable[auiHashValue & (uiSize - 1)];
    }
    const Entry* HashToEntry(const Entry* apTable, unsigned int auiHashValue) const
    {
        return &apTable[auiHashValue & (uiSize - 1)];
    }

    const Entry* GetAt(const Entry* apTable, unsigned int auiHashValue, const KeyType& aKey) const
    {
        const Entry* result = 0;
        if (apTable)
        {
            const Entry* entry = HashToEntry(apTable, auiHashValue);
            if (entry && entry->pNext)
            {
                do
                {
                    if (entry->QKey() == aKey)
                    {
                        result = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        return result;
    }

    template <class T>
    bool GetAt(const Entry* apTable, unsigned int auiHashValue, const KeyType& aKey, T& aValue) const
    {
        const Entry* entry = GetAt(apTable, auiHashValue, aKey);
        bool result = entry != 0;
        if (result)
            aValue = entry->QValue();
        return result;
    }

    Entry* GetNewEntry(Entry* apTable)
    {
        Entry* result = 0;
        if (uiFree)
        {
            unsigned int uiMask = uiSize - 1; // Q14: the bucket mask, kept for the bytes (the PDB lists no such local); 77 B either way, but without it this member's own copy differs by register allocation
            do
            {
                uiLastFree = (uiLastFree - 1) & uiMask;
                Entry* candidate = &apTable[uiLastFree];
                if (!candidate->pNext)
                    result = candidate;
            } while (!result);
            --uiFree;
        }
        return result;
    }

    template <class PreviousValueFunctor>
    bool SetAt(Entry* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue,
               PreviousValueFunctor& arPreviousValueHandler)
    {
        bool bResult = false;
        if (apTable)
        {
            Entry* entry = HashToEntry(apTable, auiHashValue);
            if (!entry->pNext)
            {
                ConstructEntry(entry, pTerminator, aKey, aValue);
                --uiFree;
                bResult = true;
            }
            else
            {
                Entry* iter = entry;
                do
                {
                    if (iter->QKey() == aKey)
                    {
                        arPreviousValueHandler(iter->QValue(), aValue);
                        bResult = true;
                        break;
                    }
                    iter = iter->pNext;
                } while (iter != pTerminator);
                if (!bResult)
                {
                    Entry* newEntry = GetNewEntry(apTable);
                    if (newEntry)
                    {
                        Entry* home = HashToEntry(apTable, Traits::HashPolicyType::Hash(entry->QKey()));
                        if (entry == home)
                        {
                            Entry* next = entry->pNext;
                            ConstructEntry(newEntry, next, aKey, aValue);
                            entry->pNext = newEntry;
                        }
                        else
                        {
                            Entry* prev = home;
                            while (prev->pNext != entry)
                                prev = prev->pNext;
                            memcpy_s(newEntry, sizeof(Entry), entry, sizeof(Entry));
                            prev->pNext = newEntry;
                            ConstructEntry(entry, pTerminator, aKey, aValue);
                        }
                        bResult = true;
                    }
                }
            }
        }
        return bResult;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the fields, Rehash, GetAtImpl and SetAtIfNotPresentImpl)
template <class Traits>
class BSTScatterTableBase : protected BSTScatterTableKernel<Traits>, public Traits::AllocatorType
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyT KeyType;
    typedef typename Traits::ValueT ValueType;

private:
    void Rehash();

public:
    bool SetAtImpl(const KeyType& arKey, const ValueType& arValue);

protected:
    bool GetAtImpl(const KeyType& arKey, ValueType& arValue) const
    {
        return Kernel::GetAt(pTable, Traits::HashPolicyType::Hash(arKey), arKey, arValue);
    }

public:
    // __forceinline: measured need; without it the insert stays a call and the function is 389 B instead of 747 B
    __forceinline bool SetAtIfNotPresentImpl(const KeyType& arKey, const ValueType& arValue)
    {
        unsigned int uiHash = Traits::HashPolicyType::Hash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(pTable, uiHash, arKey, arValue, functor))
            Rehash();
        return true;
    }

    Entry* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable)
template <class Traits>
class BSTScatterTable : public BSTScatterTableBase<Traits>
{
public:
    bool GetAt(const typename Traits::KeyT& arKey, typename Traits::ValueT& arValue) const
    {
        return BSTScatterTableBase<Traits>::GetAtImpl(arKey, arValue);
    }
};

// src: PDB 1.10.155 (struct template BSTSetTraits)
template <class T, template <class> class HashPolicy, template <class> class Allocator>
struct BSTSetTraits
{
    typedef T ElementType;
    typedef BSTScatterTableTraits<T, T, BSTSetKeyValuePolicy, HashPolicy<T>,
                                  Allocator<BSTScatterTableEntry<T, T, BSTSetKeyValuePolicy> >, 8>
        TableTraits;
    typedef BSTScatterTable<TableTraits> TableType;
};

// src: PDB 1.10.155 (class template BSTSetBase: GetIsElement and AddElementUnique)
template <class Traits>
class BSTSetBase : public Traits, protected Traits::TableType
{
public:
    typedef typename Traits::ElementType ElementType;

    bool AddElement(const ElementType& arElem);

    bool GetIsElement(const ElementType& arElem) const
    {
        ElementType element;
        return this->GetAt(arElem, element);
    }

    bool AddElementUnique(const ElementType& arElem)
    {
        return this->SetAtIfNotPresentImpl(arElem, arElem);
    }
};

// src: PDB 1.10.155 (class template BSTSet)
template <class T, template <class> class HashPolicy>
class BSTSet : public BSTSetBase<BSTSetTraits<T, HashPolicy, BSTScatterTableHeapAllocator> >
{
};

typedef BSTSet<NiPointer<NiNode>, NiNodeSetHashPolicy> DeferredNodeSet;

// The deferred cell nodes awaiting a forced transform (the game's own name for this set is in the comment).
extern DeferredNodeSet ForcedDeferredCellNodes;   // ForcedDeferredCellNodes

// The lock serialising the deferred cell nodes (the game's own name for this lock is in the comment).
extern BSSpinLock DeferredCellNodeLock;   // DeferredCellNodeLock

// src: PDB 1.10.155 (class TaskQueueInterface: the queues and the size)
class TaskQueueInterface
{
public:
    void QueueCellTransformChildTask(NiNode* apNode);

    BSPackedTaskQueue* pQueue;            // 0x0
    BSPackedTaskQueue* pSecondaryQueue;   // 0x8
    BSPackedTaskQueue* pActiveQueue;      // 0x10
};

// The function-local static name checked below and its init guard (DynamicNodeName).
extern BSFixedString DynamicNodeName;
extern unsigned int S20_TaskQueueInterface;
extern char atexit_TaskQueueInterface_QueueCellTransformChildTask_DynamicNodeName;

// atexit, called by its address (the shared map names it atexit).
void atexit_atonexit(void* apFunc);

// src: PC_PDB_2019 0x140d586f0
void TaskQueueInterface::QueueCellTransformChildTask(NiNode* apNode)
{
    AutoMemContext memContext(MC_GAME_SYSTEM, true, 0, 0);
    BSAutoLock<BSSpinLock> lock(DeferredCellNodeLock);

    if ((S20_TaskQueueInterface & 1) == 0)
    {
        S20_TaskQueueInterface |= 1;
        new (&DynamicNodeName) BSFixedString("DynamicNode");
        atexit_atonexit(&atexit_TaskQueueInterface_QueueCellTransformChildTask_DynamicNodeName);
    }

    NiPointer<NiNode> spNode(apNode);
    NiNode* pkParent = spNode ? spNode->GetParent() : nullptr; // Q14: the node's parent, kept for the bytes (the PDB lists no such local); 747 B with it (exact), 747 B without but 283 bytes differ
    if (pkParent && pkParent->m_kName.pData == DynamicNodeName.pData)
        return;

    if (!ForcedDeferredCellNodes.GetIsElement(spNode))
        ForcedDeferredCellNodes.AddElementUnique(spNode);
}
}   // namespace ns_TaskQueueInterface_QueueCellTransformChildTask
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x140d597d0  game/misc/TaskQueueInterface.cpp:634
namespace ns_TaskQueueInterface_QueueActorKnockParalyze {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Actor {
    uint8_t pQueue[0x28];
    volatile long refCount;   // +0x28
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    Actor* object;   // +0x08
    bool flag;            // +0x10
    uint8_t rest[0x6f];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueActorKnockParalyze(Actor* a_object, bool a_flag);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0xb with its arguments (new references held for the pointers); queues it unless on the owning thread,
// else runs it now.
void TaskQueueInterface::QueueActorKnockParalyze(Actor* apActor, bool abAllowDeadActor)
{
    if (!apActor) {
        return;
    }
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0xb;
    task.object = apActor;
    task.flag = abAllowDeadActor;
    _InterlockedIncrement(&apActor->refCount);
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueActorKnockParalyze

// @f4 0x140d599c0  game/misc/TaskQueueInterface.cpp:654
namespace ns_TaskQueueInterface_QueueActorClearKnock {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();


struct BSPackedTask
{
	BSPackedTask() { memset(this, 0, sizeof(*this)); }

	unsigned int eType;
	unsigned int pad04;
	Actor* pActor;
	bool bQueryMobilityForKnockState;
	unsigned char Data[0x80 - 0x11];
};

class BSPackedTaskQueue
{
public:
	virtual ~BSPackedTaskQueue();
	virtual bool Queue(const BSPackedTask& arTask);
};

// Task-queue globals (no symbols yet): queueing is enabled, the main thread's id, and the lock the queues share.
extern bool TaskQueueInterface_bActive_global;
extern unsigned int TaskQueueInterface_ThreadID_global;

// Whether the calling thread is the main thread.
inline bool IsMainThread()
{
	const unsigned int mainThreadID = TaskQueueInterface_ThreadID_global;
	return mainThreadID == GetCurrentThreadId();
}
extern BSSpinLock ActiveQueueLock_global;

class TaskQueueInterface
{
public:
	enum TASK_TYPE
	{
		TASK_ACTOR_CLEAR_KNOCK = 0x0c
	};

	static void TaskUnpackFunc(const BSPackedTask& arTask);
	void QueueActorClearKnock(Actor* apActor, bool aQueryMobilityForKnockState);

	BSPackedTaskQueue* pQueue;
	BSPackedTaskQueue* pSecondaryQueue;
	BSPackedTaskQueue* pActiveQueue;
};

// src: PC_PDB_2019 0x140d599c0
void TaskQueueInterface::QueueActorClearKnock(Actor* apActor, bool aQueryMobilityForKnockState)
{
	if (apActor)
	{
		BSPackedTask task;
		task.eType = TASK_ACTOR_CLEAR_KNOCK;
		task.pActor = apActor;
		task.bQueryMobilityForKnockState = aQueryMobilityForKnockState;
		apActor->IncRefCount();
		if (TaskQueueInterface_bActive_global && !IsMainThread())
		{
			bool queued;
			{
				BSAutoLock<BSSpinLock> lock(ActiveQueueLock_global);
				queued = pActiveQueue->Queue(task);
			}
			if (queued)
			{
				return;
			}
		}
		TaskUnpackFunc(task);
	}
}
}   // namespace ns_TaskQueueInterface_QueueActorClearKnock

// @f4 0x140d59aa0  game/misc/TaskQueueInterface.cpp:1030
namespace ns_TaskQueueInterface_QueueActorUpdateModel {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern bool TaskQueueInterface_bActive;              // tasks may be queued
extern uint32_t TaskQueueInterface_ThreadID;          // main thread id
extern BSSpinLock ActiveQueueLock;        // task queue lock
struct BSPackedTask {
    BSPackedTask() { memset(this, 0, sizeof(*this)); }
    uint32_t eType;          // 00
    uint32_t pad04;
    void* pData;             // 08
    uint32_t uiData;         // 10
    uint32_t unk14;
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
};
class BSPackedTaskQueue {
public:
    virtual ~BSPackedTaskQueue();
    virtual bool QueueTask(const BSPackedTask& arTask);   // 08
};
class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& arTask);
    void QueueActorUpdateModel(Actor& arActor, unsigned short ausUpdateFlags);
    BSPackedTaskQueue* pQueue;            // 00
    BSPackedTaskQueue* pSecondaryQueue;   // 08
    BSPackedTaskQueue* pActiveQueue;      // 10
};

// src: PC_PDB_2019 0x140d59aa0
void TaskQueueInterface::QueueActorUpdateModel(Actor& arActor, unsigned short ausUpdateFlags) {
    BSPackedTask task;
    task.eType = 0x4d;
    task.pData = &arActor;
    task.uiData = ausUpdateFlags;
    arActor.IncRefCount();
    if (TaskQueueInterface_bActive) {
        const uint32_t uiMainThread = TaskQueueInterface_ThreadID;
        if (uiMainThread != GetCurrentThreadId()) {
        bool bQueued;
        {
            BSAutoLock<BSSpinLock> kLock(ActiveQueueLock);
            bQueued = pActiveQueue->QueueTask(task);
        }
        if (bQueued)
            return;
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueActorUpdateModel

// @f4 0x140d59b70  game/misc/TaskQueueInterface.cpp:1044
namespace ns_TaskQueueInterface_QueueActorGreetPlayer {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <class T> class BSUntypedPointerHandle_ {};
template <unsigned A, unsigned B> class BSUntypedPointerHandle { public: uint32_t handle; };
template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& a_other) : handle(a_other.handle) {}
    H handle;
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

struct TESTopicInfo {
    uint8_t pQueue[0x14];
    uint32_t formID;   // +0x14
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t formID;     // +0x08
    uint32_t pad0c;
    uint32_t handle;     // +0x10
    uint8_t rest[0x6c];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueActorGreetPlayer(TESObjectREFR* a_ref, TESTopicInfo* a_form);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x60 with the form's id (0 without one) and the reference's handle; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueActorGreetPlayer(TESObjectREFR* arActor, TESTopicInfo* apInfo)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x60;
    const uint32_t formID = apInfo ? apInfo->formID : 0;
    task.formID = formID;
    task.handle = arActor->GetHandle().handle.handle;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueActorGreetPlayer

// @f4 0x140d59d60  game/misc/TaskQueueInterface.cpp:1071
namespace ns_TaskQueueInterface_QueueActorStopCombat {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	unsigned int iHandle;
};

template <class T, class HANDLE = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle() {}

	HANDLE Handle;
};

class TESObjectREFR
{
public:
	virtual ~TESObjectREFR();

	BSPointerHandle<TESObjectREFR> GetHandle();
};

class Actor : public TESObjectREFR
{
};

struct BSPackedTask
{
	BSPackedTask() { memset(this, 0, sizeof(*this)); }

	unsigned int eType;
	unsigned int pad04;
	BSPointerHandle<TESObjectREFR> hRef;
	unsigned char Data[0x80 - 0x0c];
};

class BSPackedTaskQueue
{
public:
	virtual ~BSPackedTaskQueue();
	virtual bool Queue(const BSPackedTask& arTask);
};

// Task-queue globals (no symbols yet): queueing is enabled, the main thread's id, and the lock the queues share.
extern bool TaskQueueInterface_bActive_global;
extern unsigned int TaskQueueInterface_ThreadID_global;

// Whether the calling thread is the main thread.
inline bool IsMainThread()
{
	const unsigned int mainThreadID = TaskQueueInterface_ThreadID_global;
	return mainThreadID == GetCurrentThreadId();
}
extern BSSpinLock ActiveQueueLock_global;

class TaskQueueInterface
{
public:
	enum TASK_TYPE
	{
		TASK_ACTOR_STOP_COMBAT = 0x62
	};

	static void TaskUnpackFunc(const BSPackedTask& arTask);
	void QueueActorStopCombat(Actor& arActor);

	BSPackedTaskQueue* pQueue;
	BSPackedTaskQueue* pSecondaryQueue;
	BSPackedTaskQueue* pActiveQueue;
};

// src: PC_PDB_2019 0x140d59d60
void TaskQueueInterface::QueueActorStopCombat(Actor& arActor)
{
	BSPackedTask task;
	task.eType = TASK_ACTOR_STOP_COMBAT;
	task.hRef = arActor.GetHandle();
	if (TaskQueueInterface_bActive_global && !IsMainThread())
	{
		bool queued;
		{
			BSAutoLock<BSSpinLock> lock(ActiveQueueLock_global);
			queued = pActiveQueue->Queue(task);
		}
		if (queued)
		{
			return;
		}
	}
	TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueActorStopCombat

// @f4 0x140d59e30  game/misc/TaskQueueInterface.cpp:1083
namespace ns_TaskQueueInterface_QueueCombatEvent {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t arg1;   // +0x08
    uint8_t pad0c[0x4];
    uint64_t arg2;   // +0x10
    uint8_t rest[0x68];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueCombatEvent(const uint32_t& a_arg1, uint64_t a_arg2);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x63 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::QueueCombatEvent(const uint32_t& ahActor, uint64_t apQueuedEvent)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x63;
    task.arg1 = ahActor;
    task.arg2 = apQueuedEvent;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueCombatEvent

// @f4 0x140d5a090  game/misc/TaskQueueInterface.cpp:691
namespace ns_TaskQueueInterface_QueueHavokAdd {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Locks a spin lock for the scope.  src: modding community (BSAutoLock)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock() {
        lock->Unlock();
    }

    BSSpinLock* lock;
};


struct GameEvent {
    uint32_t type;
    uint32_t unk04;
    RefCounted* source;
    RefCounted* target;
    uint32_t value;
    uint32_t unk1c;
    uint32_t extra;
    uint8_t unk24[0x5c];
};

class BSPackedTaskQueue {
public:
    virtual void Unk00();
    virtual bool Handle(GameEvent* event);
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;
void TaskQueueInterface_TaskUnpackFunc(GameEvent* event);

struct TaskQueueInterface {
    void TaskQueueInterface_QueueHavokAdd(RefCounted* source, RefCounted* target, uint32_t value, uint32_t extra);

    uint8_t unk00[0x10];
    BSPackedTaskQueue* sink;
};

// Sends event 0x10 for source and target, queueing it unless the sink handles it immediately.
void TaskQueueInterface::TaskQueueInterface_QueueHavokAdd(RefCounted* ap3D, RefCounted* apWorld, uint32_t auiGroup, uint32_t aIgnorePart) {
    if (!ap3D) {
        return;
    }
    _InterlockedIncrement(&ap3D->refCount);
    if (apWorld) {
        _InterlockedIncrement(&apWorld->refCount);
    }
    GameEvent task;
    memset(&task, 0, sizeof(task));
    task.type = 0x10;
    task.source = ap3D;
    task.target = apWorld;
    task.value = auiGroup;
    task.extra = aIgnorePart;
    if (TaskQueueInterface_bActive) {
        uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool handled;
            {
                BSAutoLock guard(&ActiveQueueLock);
                handled = sink->Handle(&task);
            }
            if (handled) {
                return;
            }
        }
    }
    TaskQueueInterface_TaskUnpackFunc(&task);
}
}   // namespace ns_TaskQueueInterface_QueueHavokAdd

// @f4 0x140d5a260  game/misc/TaskQueueInterface.cpp:769
namespace ns_TaskQueueInterface_QueueHavokMotionChange {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct NiAVObject {
    uint8_t pQueue[0x8];
    volatile long refCount;   // +0x8
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    NiAVObject* object;   // +0x08
    uint32_t value;       // +0x10
    uint32_t pad14;
    bool flag;            // +0x18
    uint8_t rest[0x67];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueHavokMotionChange(NiAVObject* a_object, uint32_t a_value, bool a_flag);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x1f with its arguments (new references held for the pointers); queues it unless on the owning thread,
// else runs it now.
void TaskQueueInterface::QueueHavokMotionChange(NiAVObject* ap3D, uint32_t aeType, bool abForce)
{
    if (!ap3D) {
        return;
    }
    _InterlockedIncrement(&ap3D->refCount);
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x1f;
    task.object = ap3D;
    task.value = aeType;
    task.flag = abForce;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueHavokMotionChange

// @f4 0x140d5a8c0  game/misc/TaskQueueInterface.cpp:1677
namespace ns_TaskQueueInterface_QueueHavokCollisionGroupChangeForFlyActionRequest {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Actor {
    uint8_t pQueue[0x28];
    volatile long refCount;   // +0x28
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    Actor* object;   // +0x08
    bool flag;            // +0x10
    uint8_t rest[0x6f];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueHavokCollisionGroupChangeForFlyActionRequest(Actor* a_object, bool a_flag);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x46 with its arguments (new references held for the pointers); queues it unless on the owning thread,
// else runs it now.
void TaskQueueInterface::QueueHavokCollisionGroupChangeForFlyActionRequest(Actor* apActor, bool abSetting)
{
    if (!apActor) {
        return;
    }
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x46;
    task.object = apActor;
    task.flag = abSetting;
    _InterlockedIncrement(&apActor->refCount);
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueHavokCollisionGroupChangeForFlyActionRequest

// @f4 0x140d5ab40  game/misc/TaskQueueInterface.cpp:1652
namespace ns_TaskQueueInterface_QueueCharConBumperState {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Actor {
    uint8_t pQueue[0x28];
    volatile long refCount;   // +0x28
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    Actor* arg1;   // +0x08
    bool arg2;   // +0x10
    uint8_t rest[0x6f];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueCharConBumperState(Actor& a_arg1, bool a_arg2);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x44 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::QueueCharConBumperState(Actor& arActor, bool abEnable)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x44;
    task.arg1 = &arActor;
    task.arg2 = abEnable;
    _InterlockedIncrement(&arActor.refCount);
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueCharConBumperState

// @f4 0x140d5acd0  game/misc/TaskQueueInterface.cpp:1919
namespace ns_TaskQueueInterface_QueueClothScaleSkinBones {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <class T> class BSUntypedPointerHandle_ {};
template <unsigned A, unsigned B> class BSUntypedPointerHandle { public: uint32_t handle; };
template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& a_other) : handle(a_other.handle) {}
    H handle;
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};


struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    RefObject* arg1;   // +0x08
    uint32_t handle;   // +0x10
    uint8_t rest[0x6c];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueClothScaleSkinBones(RefObject* a_object, TESObjectREFR* a_ref);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x59 with its arguments; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueClothScaleSkinBones(RefObject* ar3D, TESObjectREFR* arActor)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x59;
    task.arg1 = ar3D;
    task.handle = arActor->GetHandle().handle.handle;
    _InterlockedIncrement(&ar3D->refCount);
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueClothScaleSkinBones

// @f4 0x140d5ae70  game/misc/TaskQueueInterface.cpp:935
namespace ns_TaskQueueInterface_QueueAttachAnimationObject {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct QueuedAnimationObject {
    uint8_t pQueue[0x30];
    volatile long refCount;   // +0x30
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    QueuedAnimationObject* arg1;   // +0x08
    uint8_t rest[0x70];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueAttachAnimationObject(QueuedAnimationObject* a_arg1);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x72 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::QueueAttachAnimationObject(QueuedAnimationObject* apQueuedAnimObj)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x72;
    task.arg1 = apQueuedAnimObj;
    if (apQueuedAnimObj) {
        _InterlockedIncrement(&apQueuedAnimObj->refCount);
    }
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueAttachAnimationObject

// @f4 0x140d5b420  game/misc/TaskQueueInterface.cpp:1109
namespace ns_TaskQueueInterface_QueueSet3DNull {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

inline void UnlockSpinLock(BSSpinLock* lock) {
    uint32_t count = lock->lockCount;
    uint32_t newCount = count - 1;
    if (newCount == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, count);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock* lock) : lock(lock) {
        if (lock) {
            BSSpinLock_Lock(lock, 0);
        }
    }
    ~BSAutoLock() {
        if (lock) {
            UnlockSpinLock(lock);
        }
    }

    BSSpinLock* lock;
};


struct TESObjectREFR {
    uint8_t unk000[0x28];
    volatile long refCount;
    uint8_t unk02c[0xde];
    uint8_t eModelState;
};

struct TargetEvent {
    uint32_t type;
    uint32_t unk04;
    TESObjectREFR* target;
    uint8_t unk10[0x70];
};

class BSPackedTaskQueue {
public:
    virtual void Unk00();
    virtual bool Handle(TargetEvent* event);
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;
void TaskQueueInterface_TaskUnpackFunc(TargetEvent* event);

struct TaskQueueInterface {
    void TaskQueueInterface_QueueSet3DNull(TESObjectREFR* target);

    uint8_t unk00[0x10];
    BSPackedTaskQueue* handler;
};

// Sends a type-0x15 event for the target (handled directly when another thread owns the queue).
void TaskQueueInterface::TaskQueueInterface_QueueSet3DNull(TESObjectREFR* apRef) {
    if (!apRef) {
        return;
    }
    TargetEvent task;
    memset(&task, 0, sizeof(task));
    task.type = 0x15;
    task.target = apRef;
    _InterlockedIncrement(&apRef->refCount);
    if (apRef->eModelState == 2) {
        apRef->eModelState = 4;
    }
    uint32_t ownerThread;
    if (TaskQueueInterface_bActive && (ownerThread = TaskQueueInterface_ThreadID, ownerThread != GetCurrentThreadId())) {
        bool handled;
        {
            BSAutoLock guard(&ActiveQueueLock);
            handled = handler->Handle(&task);
        }
        if (handled) {
            return;
        }
    }
    TaskQueueInterface_TaskUnpackFunc(&task);
}
}   // namespace ns_TaskQueueInterface_QueueSet3DNull

// @f4 0x140d5b5f0  game/misc/TaskQueueInterface.cpp:1152
namespace ns_TaskQueueInterface_QueueSetSwitchnodeIndex {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

class TESObjectREFR {
public:
    virtual void Unk_00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Unk_4C();
    virtual void Unk_4D();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Unk_70();
    virtual void Unk_71();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void Unk_8B();
    virtual void* GetActor();   // +0x460

    uint8_t pSecondaryQueue[0x20];
    volatile long refCount;   // +0x28
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    TESObjectREFR* object;   // +0x08
    uint32_t value;      // +0x10
    uint8_t rest[0x6c];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueSetSwitchnodeIndex(TESObjectREFR* a_object, uint32_t a_value);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x86 for an actor reference; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueSetSwitchnodeIndex(TESObjectREFR* apRef, uint32_t aIndex)
{
    if (!apRef || !apRef->GetActor()) {
        return;
    }
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x86;
    task.object = apRef;
    task.value = aIndex;
    _InterlockedIncrement(&apRef->refCount);
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueSetSwitchnodeIndex

// @f4 0x140d5b6e0  game/misc/TaskQueueInterface.cpp:1168
namespace ns_TaskQueueInterface_QueueObstacleDoorOpenClose {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct TESObjectREFR {
    uint8_t pQueue[0x28];
    volatile long refCount;   // +0x28
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    TESObjectREFR* object;   // +0x08
    uint8_t rest[0x70];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueObstacleDoorOpenClose(TESObjectREFR* a_object, bool a_first);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x17 (or 0x18) with the object; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueObstacleDoorOpenClose(TESObjectREFR* apDoorRef, bool abOpen)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = abOpen ? 0x17 : 0x18;
    task.object = apDoorRef;
    if (apDoorRef) {
        _InterlockedIncrement(&apDoorRef->refCount);
    }
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueObstacleDoorOpenClose

// @f4 0x140d5b8a0  game/misc/TaskQueueInterface.cpp:1232
namespace ns_TaskQueueInterface_QueueSetOpenState {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct TESObjectREFR {
    uint8_t pQueue[0x28];
    volatile long refCount;   // +0x28
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    TESObjectREFR* arg1;   // +0x08
    bool arg2;   // +0x10
    uint8_t pad11[0x7];
    bool arg3;   // +0x18
    uint8_t rest[0x67];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueSetOpenState(TESObjectREFR* a_arg1, bool a_arg2, bool a_arg3);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x1a with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::QueueSetOpenState(TESObjectREFR* apRef, bool abOpen, bool abSnap)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x1a;
    task.arg1 = apRef;
    task.arg2 = abOpen;
    task.arg3 = abSnap;
    if (apRef) {
        _InterlockedIncrement(&apRef->refCount);
    }
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueSetOpenState

// @f4 0x140d5bbb0  game/misc/TaskQueueInterface.cpp:1293
namespace ns_TaskQueueInterface_QueueWaterSplashEffects {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    float arg1;      // +0x08
    uint32_t pad0c;
    float x;         // +0x10
    uint32_t pad14;
    float y;         // +0x18
    uint32_t pad1c;
    float z;         // +0x20
    uint8_t rest[0x5c];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueWaterSplashEffects(float a_value, const NiPoint3& a_point);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x24 with the value and the point; queues it when queuing is on and this is not the owning thread,
// else runs it now.
void TaskQueueInterface::QueueWaterSplashEffects(float afSplashingBodySize, const NiPoint3& aSplashLocation)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x24;
    task.arg1 = afSplashingBodySize;
    task.x = aSplashLocation.x;
    task.y = aSplashLocation.y;
    task.z = aSplashLocation.z;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueWaterSplashEffects

// @f4 0x140d5bca0  game/misc/TaskQueueInterface.cpp:1305
namespace ns_TaskQueueInterface_QueueAddRipple {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    float arg1;      // +0x08
    uint32_t pad0c;
    float x;         // +0x10
    uint32_t pad14;
    float y;         // +0x18
    uint32_t pad1c;
    float z;         // +0x20
    uint8_t rest[0x5c];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueAddRipple(float a_value, const NiPoint3& a_point);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x25 with the value and the point; queues it when queuing is on and this is not the owning thread,
// else runs it now.
void TaskQueueInterface::QueueAddRipple(float afSize, const NiPoint3& aLocation)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x25;
    task.arg1 = afSize;
    task.x = aLocation.x;
    task.y = aLocation.y;
    task.z = aLocation.z;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueAddRipple

// @f4 0x140d5bf40  game/misc/TaskQueueInterface.cpp:731
namespace ns_TaskQueueInterface_QueueActorMoveCharController {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Actor {
    uint8_t pQueue[0x28];
    volatile long refCount;   // +0x28
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    Actor* object;   // +0x08
    bool flag;            // +0x10
    uint8_t rest[0x6f];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueActorMoveCharController(Actor* a_object, bool a_flag);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x2a with its arguments (new references held for the pointers); queues it unless on the owning thread,
// else runs it now.
void TaskQueueInterface::QueueActorMoveCharController(Actor* apActor, bool aClearNoSim)
{
    if (!apActor) {
        return;
    }
    _InterlockedIncrement(&apActor->refCount);
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x2a;
    task.object = apActor;
    task.flag = aClearNoSim;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueActorMoveCharController

// @f4 0x140d5c020  game/misc/TaskQueueInterface.cpp:751
namespace ns_TaskQueueInterface_QueueActorSetWorldCharController {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Actor {
    uint8_t pQueue[0x28];
    volatile long refCount;   // +0x28
};

struct bhkWorld {
    uint8_t pQueue[0x8];
    volatile long refCount;   // +0x8
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    Actor* object;   // +0x08
    bhkWorld* other;    // +0x10
    uint8_t rest[0x68];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueActorSetWorldCharController(Actor* a_object, bhkWorld* a_other);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x2b with its arguments (new references held for the pointers); queues it unless on the owning thread,
// else runs it now.
void TaskQueueInterface::QueueActorSetWorldCharController(Actor* apActor, bhkWorld* apWorld)
{
    if (!apActor) {
        return;
    }
    _InterlockedIncrement(&apActor->refCount);
    if (apWorld) {
        _InterlockedIncrement(&apWorld->refCount);
    }
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x2b;
    task.object = apActor;
    task.other = apWorld;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueActorSetWorldCharController

// @f4 0x140d5c100  game/misc/TaskQueueInterface.cpp:1343
namespace ns_TaskQueueInterface_QueueDeleteActiveEffect {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

class ActiveEffect {
public:
    void ClearTarget();

    uint64_t unk00;
    volatile long refCount;   // +0x08
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    ActiveEffect* effect;   // +0x08
    uint8_t rest[0x70];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueDeleteActiveEffect(ActiveEffect* a_effect);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Holds a new reference to the effect, clears its target and packs task 0x2d with it; queues it unless on the owning
// thread, else runs it now.
void TaskQueueInterface::QueueDeleteActiveEffect(ActiveEffect* apEffect)
{
    if (!apEffect) {
        return;
    }
    _InterlockedIncrement(&apEffect->refCount);
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x2d;
    task.effect = apEffect;
    apEffect->ClearTarget();
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueDeleteActiveEffect

// @f4 0x140d5c1d0  game/misc/TaskQueueInterface.cpp:1360
namespace ns_TaskQueueInterface_QueueRemoveSpell {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t arg1;   // +0x08
    uint8_t pad0c[0x4];
    uint64_t arg2;   // +0x10
    uint8_t rest[0x68];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueRemoveSpell(const uint32_t& a_arg1, uint64_t a_arg2);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x55 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::QueueRemoveSpell(const uint32_t& ahTargetActor, uint64_t apSpell)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x55;
    task.arg1 = ahTargetActor;
    task.arg2 = apSpell;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueRemoveSpell

// @f4 0x140d5c370  game/misc/TaskQueueInterface.cpp:1385
namespace ns_TaskQueueInterface_QueueSetDisplacementSpell {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

class SpellItem;
struct AlchemyItem {
    uint8_t unk000[0x1b0];
    SpellItem* data_pAddictionItem;   // +0x1b0
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t id;           // +0x08
    uint32_t pad0c;
    AlchemyItem* target;  // +0x10
    uint8_t rest[0x68];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueSetDisplacementSpell(const uint32_t& a_id, AlchemyItem* a_target);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x71 for a loaded target; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueSetDisplacementSpell(const uint32_t& ahTargetActor, AlchemyItem* apPotion)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    if (!apPotion || !apPotion->data_pAddictionItem) {
        return;
    }
    task.type = 0x71;
    task.id = ahTargetActor;
    task.target = apPotion;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueSetDisplacementSpell

// @f4 0x140d5c450  game/misc/TaskQueueInterface.cpp:1402
namespace ns_TaskQueueInterface_QueueNonActorMagicCasterUpdate {
extern "C" void* __cdecl memset(void* dst, int val, unsigned long long size);
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern bool TaskQueueInterface_bActive;
extern unsigned long TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

class BaseExtraList {
public:
    BSExtraData* GetExtraData(unsigned char type) const;
};


struct ReadLockGuard {
    BSReadWriteLock* target;
    explicit ReadLockGuard(BSReadWriteLock* l) : target(l) { target->LockForRead(); }
    ~ReadLockGuard() { if (target) target->UnlockRead(); }
};

struct ExtraDataList {
    unsigned char unk0[8];
    BaseExtraList ExtraData;
    unsigned char unk10[0x17];
    BSReadWriteLock lock;
};

template <int A, int B>
class BSUntypedPointerHandle {
public:
    unsigned int handle;
};


class TESObjectREFR {
public:
    unsigned char unk0[0x100];
    ExtraDataList* extra;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

extern bool TESObjectREFR_IsCellAttached(TESObjectREFR* r);

struct BSPackedTask {
    int type;
    unsigned int unk04;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > h;
    unsigned int unk0C;
    float f;
    unsigned char unk14[0x6C];
};

struct BSPackedTaskQueue {
    virtual void vf0();
    virtual bool Enqueue(const BSPackedTask& task);
};

struct TaskQueueInterface {
    unsigned char unk0[0x10];
    BSPackedTaskQueue* queue;

    void QueueNonActorMagicCasterUpdate(TESObjectREFR& refr, float f);
    static void TaskUnpackFunc(const BSPackedTask& task);
};

// src: PC_PDB_2019 0x140d5c450
void TaskQueueInterface::QueueNonActorMagicCasterUpdate(TESObjectREFR& arCaster, float aDelta) {
    BSExtraData* ed;
    {
        ExtraDataList* eh = arCaster.extra;
        ReadLockGuard guard(&eh->lock);
        ed = eh->ExtraData.GetExtraData(0x31);
    }
    if (!ed || !TESObjectREFR_IsCellAttached(&arCaster)) {
        return;
    }
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x73;
    task.h = arCaster.GetHandle();
    task.f = aDelta;
    if (TaskQueueInterface_bActive) {
        unsigned long tid = TaskQueueInterface_ThreadID;
        if (tid != GetCurrentThreadId()) {
            ActiveQueueLock.Lock();
            bool ok = queue->Enqueue(task);
            ActiveQueueLock.Unlock();
            if (ok) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueNonActorMagicCasterUpdate

// @f4 0x140d5c6e0  game/misc/TaskQueueInterface.cpp:1445
namespace ns_TaskQueueInterface_QueueAttachDetachCastingAudioVisuals {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Actor {
    uint8_t pQueue[0x28];
    volatile long refCount;   // +0x28
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    Actor* object;   // +0x08
    uint32_t value;      // +0x10
    uint32_t pad14;
    bool first;          // +0x18
    uint8_t pad19[7];
    bool second;         // +0x20
    uint8_t rest[0x5f];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueAttachDetachCastingAudioVisuals(Actor* a_object, uint32_t a_value, bool a_first, bool a_second);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x32 with its arguments (a new reference to the object); queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueAttachDetachCastingAudioVisuals(Actor* apActor, uint32_t aeSource, bool abAttach, bool abFresh)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x32;
    task.object = apActor;
    task.value = aeSource;
    task.second = abFresh;
    task.first = abAttach;
    if (apActor) {
        _InterlockedIncrement(&apActor->refCount);
    }
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueAttachDetachCastingAudioVisuals

// @f4 0x140d5c7d0  game/misc/TaskQueueInterface.cpp:1462
namespace ns_TaskQueueInterface_QueueClearShaderReferenceEffect {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Counted {
    uint64_t unk00;
    volatile long refCount;   // +0x08
};

class ShaderReferenceEffect {
public:
    virtual void Unk_00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk_03();
    virtual void Unk_04();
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
    virtual void Initialize();
    virtual void Attach();
    virtual void Detach();
    virtual void Update();
    virtual void Get3D();
    virtual void GetManagerHandlesSaveLoad();
    virtual void GetClearWhenCellIsUnloaded();
    virtual void GetType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void FinishLoadGame();
    virtual void IsInterfaceEffect();
    virtual void SetInterfaceEffect();
    virtual void GetStackable();
    virtual void GetStackableMatch();
    virtual void Push();
    virtual void Pop();
    virtual void HandleDeferredDeleteImpl();
    virtual void Init();
    virtual void Suspend();
    virtual void Resume();
    virtual void Update3D();
    virtual void ClearTarget();
    virtual void UpdateParentCell();
    virtual void UpdatePosition();
    virtual Counted* GetCounted();   // +0x208

    uint8_t pSecondaryQueue[0x30];
    uint32_t value;      // +0x38
    uint8_t unk3c[0xf0 - 0x3c];
    TESEffectShader* second;        // +0xf0
    BSEffectShaderData* first;         // +0xf8
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t value;      // +0x08
    uint32_t pad0c;
    void* first;         // +0x10
    void* second;        // +0x18
    Counted* counted;   // +0x20
    uint8_t rest[0x58];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueClearShaderReferenceEffect(ShaderReferenceEffect* a_source);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x34 from the source (with a new reference to its counted object); queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueClearShaderReferenceEffect(ShaderReferenceEffect* apHitEffect)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x34;
    task.value = apHitEffect->value;
    task.first = apHitEffect->first;
    task.second = apHitEffect->second;
    Counted* counted = apHitEffect->GetCounted();
    if (counted) {
        _InterlockedIncrement(&counted->refCount);
    }
    task.counted = counted;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueClearShaderReferenceEffect

// @f4 0x140d5c8c0  game/misc/TaskQueueInterface.cpp:1478
namespace ns_TaskQueueInterface_QueueForceWeather {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint64_t arg1;   // +0x08
    bool arg2;   // +0x10
    uint8_t rest[0x6f];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueForceWeather(uint64_t a_arg1, bool a_arg2);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x35 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::QueueForceWeather(uint64_t apWeather, bool abOverride)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x35;
    task.arg1 = apWeather;
    task.arg2 = abOverride;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueForceWeather

// @f4 0x140d5c990  game/misc/TaskQueueInterface.cpp:1492
namespace ns_TaskQueueInterface_QueueKillHazard {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <unsigned A, unsigned B> class BSUntypedPointerHandle { public: uint32_t handle; };

template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& a_other) : handle(a_other.handle) {}
    H handle;
};

typedef BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> > HazardHandle;

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static HazardHandle CreateHandle(T* a_object);
};

extern const uint32_t BSUntypedPointerHandle_21_5_hNull;

inline HazardHandle GetHazardHandle(Hazard* a_hazard)
{
    if (a_hazard && !(a_hazard->handleRefCount & 0x3ff)) {
        HazardHandle none;
        none.handle.handle = BSUntypedPointerHandle_21_5_hNull;
        return none;
    }
    return BSPointerHandleManagerInterface<Hazard, HandleManager>::CreateHandle(a_hazard);
}

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t handle;   // +0x08
    uint8_t rest[0x74];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueKillHazard(Hazard* a_hazard);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x36 with the hazard's handle; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueKillHazard(Hazard* apHazard)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x36;
    task.handle = GetHazardHandle(apHazard).handle.handle;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueKillHazard

// @f4 0x140d5ca80  game/misc/TaskQueueInterface.cpp:1505
namespace ns_TaskQueueInterface_QueueInitializeHazard3D {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <unsigned A, unsigned B> class BSUntypedPointerHandle { public: uint32_t handle; };

template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& a_other) : handle(a_other.handle) {}
    H handle;
};

typedef BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> > HazardHandle;

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static HazardHandle CreateHandle(T* a_object);
};

extern const uint32_t BSUntypedPointerHandle_21_5_hNull;

inline HazardHandle GetHazardHandle(Hazard* a_hazard)
{
    if (a_hazard && !(a_hazard->handleRefCount & 0x3ff)) {
        HazardHandle none;
        none.handle.handle = BSUntypedPointerHandle_21_5_hNull;
        return none;
    }
    return BSPointerHandleManagerInterface<Hazard, HandleManager>::CreateHandle(a_hazard);
}

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t handle;   // +0x08
    uint8_t rest[0x74];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueInitializeHazard3D(Hazard* a_hazard);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x37 with the hazard's handle; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueInitializeHazard3D(Hazard* apHazard)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x37;
    task.handle = GetHazardHandle(apHazard).handle.handle;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueInitializeHazard3D

// @f4 0x140d5cc60  game/misc/TaskQueueInterface.cpp:1532
namespace ns_TaskQueueInterface_QueueUpdateHazardLight {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <unsigned A, unsigned B> class BSUntypedPointerHandle { public: uint32_t handle; };

template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& a_other) : handle(a_other.handle) {}
    H handle;
};

typedef BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> > HazardHandle;

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static HazardHandle CreateHandle(T* a_object);
};

extern const uint32_t BSUntypedPointerHandle_21_5_hNull;

inline HazardHandle GetHazardHandle(Hazard* a_hazard)
{
    if (a_hazard && !(a_hazard->handleRefCount & 0x3ff)) {
        HazardHandle none;
        none.handle.handle = BSUntypedPointerHandle_21_5_hNull;
        return none;
    }
    return BSPointerHandleManagerInterface<Hazard, HandleManager>::CreateHandle(a_hazard);
}

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t handle;   // +0x08
    uint32_t pad0c;
    float value;       // +0x10
    uint8_t rest[0x6c];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueUpdateHazardLight(Hazard* a_hazard, float a_value);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x39 with the hazard's handle and the value; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueUpdateHazardLight(Hazard* apHazard, float aDelta)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x39;
    task.handle = GetHazardHandle(apHazard).handle.handle;
    task.value = aDelta;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueUpdateHazardLight

// @f4 0x140d5cd70  game/misc/TaskQueueInterface.cpp:1546
namespace ns_TaskQueueInterface_QueueDetachHazardLight {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <unsigned A, unsigned B> class BSUntypedPointerHandle { public: uint32_t handle; };

template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& a_other) : handle(a_other.handle) {}
    H handle;
};

typedef BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> > HazardHandle;

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static HazardHandle CreateHandle(T* a_object);
};

extern const uint32_t BSUntypedPointerHandle_21_5_hNull;

inline HazardHandle GetHazardHandle(Hazard* a_hazard)
{
    if (a_hazard && !(a_hazard->handleRefCount & 0x3ff)) {
        HazardHandle none;
        none.handle.handle = BSUntypedPointerHandle_21_5_hNull;
        return none;
    }
    return BSPointerHandleManagerInterface<Hazard, HandleManager>::CreateHandle(a_hazard);
}

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t handle;   // +0x08
    uint8_t rest[0x74];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueDetachHazardLight(Hazard* a_hazard);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x3a with the hazard's handle; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueDetachHazardLight(Hazard* apHazard)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x3a;
    task.handle = GetHazardHandle(apHazard).handle.handle;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueDetachHazardLight

// @f4 0x140d5ce60  game/misc/TaskQueueInterface.cpp:1558
namespace ns_TaskQueueInterface_QueueActorSetFlyState {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Actor {
    uint8_t pQueue[0x28];
    volatile long refCount;   // +0x28
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    Actor* arg1;   // +0x08
    uint32_t arg2;   // +0x10
    uint8_t rest[0x6c];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueActorSetFlyState(Actor* a_arg1, uint32_t a_arg2);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x3c with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::QueueActorSetFlyState(Actor* apActor, uint32_t aeFlyState)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x3c;
    task.arg1 = apActor;
    task.arg2 = aeFlyState;
    if (apActor) {
        _InterlockedIncrement(&apActor->refCount);
    }
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueActorSetFlyState

// @f4 0x140d5cf30  game/misc/TaskQueueInterface.cpp:1573
namespace ns_TaskQueueInterface_QueueRemoveDecal {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t arg1;   // +0x08
    uint8_t pad0c[0x4];
    bool arg2;   // +0x10
    uint8_t rest[0x6f];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueRemoveDecal(uint32_t a_arg1, bool a_arg2);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x3d with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::QueueRemoveDecal(uint32_t auiEffectID, bool abPermanent)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x3d;
    task.arg1 = auiEffectID;
    task.arg2 = abPermanent;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueRemoveDecal

// @f4 0x140d5d000  game/misc/TaskQueueInterface.cpp:1585
namespace ns_TaskQueueInterface_QueueRemoveAllDecals {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    union {
        bool b;
        uint32_t u;
        void* p;
    } arg0;                  // +0x08
    uint8_t rest[0x70];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueTask(bool a_arg);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x3e with its argument; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::QueueTask(bool abSkipPermanent)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x3e;
    task.arg0.b = abSkipPermanent;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueRemoveAllDecals

// @f4 0x140d5d250  game/misc/TaskQueueInterface.cpp:1622
namespace ns_TaskQueueInterface_QueueSetRagdollPhysicsWorld {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Actor {
    uint8_t pQueue[0x28];
    volatile long refCount;   // +0x28
};

struct bhkWorld {
    uint8_t pQueue[0x8];
    volatile long refCount;   // +0x08
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    Actor* arg1;   // +0x08
    bhkWorld* arg2;   // +0x10
    uint8_t rest[0x68];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueSetRagdollPhysicsWorld(Actor* a_arg1, bhkWorld* a_arg2);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x42 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::QueueSetRagdollPhysicsWorld(Actor* apActor, bhkWorld* apWorld)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x42;
    task.arg1 = apActor;
    task.arg2 = apWorld;
    if (apActor) {
        _InterlockedIncrement(&apActor->refCount);
    }
    if (apWorld) {
        _InterlockedIncrement(&apWorld->refCount);
    }
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueSetRagdollPhysicsWorld

// @f4 0x140d5d330  game/misc/TaskQueueInterface.cpp:1638
namespace ns_TaskQueueInterface_QueueAddRagdollToWorld {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Actor {
    uint8_t pQueue[0x28];
    volatile long refCount;   // +0x28
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    Actor* arg1;   // +0x08
    uint8_t rest[0x70];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueAddRagdollToWorld(Actor* a_arg1);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x43 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::QueueAddRagdollToWorld(Actor* apActor)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x43;
    task.arg1 = apActor;
    if (apActor) {
        _InterlockedIncrement(&apActor->refCount);
    }
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueAddRagdollToWorld

// @f4 0x140d5d3f0  game/misc/TaskQueueInterface.cpp:1665
namespace ns_TaskQueueInterface_QueueShow1stPerson {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    bool arg1;   // +0x08
    uint8_t rest[0x77];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueShow1stPerson(bool a_arg1);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x45 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::QueueShow1stPerson(bool abShow1stPerson)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x45;
    task.arg1 = abShow1stPerson;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueShow1stPerson

// @f4 0x140d5d570  game/misc/TaskQueueInterface.cpp:1755
namespace ns_TaskQueueInterface_QueueRemoveTempEffect {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSTempEffect {
    uint8_t pQueue[0x8];
    volatile long refCount;   // +0x08
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    BSTempEffect* arg1;   // +0x08
    uint8_t rest[0x70];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueRemoveTempEffect(BSTempEffect* a_arg1);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x49 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::QueueRemoveTempEffect(BSTempEffect* apEffect)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x49;
    task.arg1 = apEffect;
    _InterlockedIncrement(&apEffect->refCount);
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueRemoveTempEffect

// @f4 0x140d5d630  game/misc/TaskQueueInterface.cpp:1768
namespace ns_TaskQueueInterface_QueueDetachTempEffect {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSTempEffect {
    uint8_t pQueue[0x8];
    volatile long refCount;   // +0x08
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    BSTempEffect* arg1;   // +0x08
    uint8_t rest[0x70];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueDetachTempEffect(BSTempEffect* a_arg1);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x4e with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::QueueDetachTempEffect(BSTempEffect* apEffect)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x4e;
    task.arg1 = apEffect;
    _InterlockedIncrement(&apEffect->refCount);
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueDetachTempEffect

// @f4 0x140d5d960  game/misc/TaskQueueInterface.cpp:1795
namespace ns_TaskQueueInterface_QueueRemovePerk {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <class T> class BSUntypedPointerHandle_ {};
template <unsigned A, unsigned B> class BSUntypedPointerHandle { public: uint32_t handle; };
template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& a_other) : handle(a_other.handle) {}
    H handle;
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    void* object;        // +0x08
    bool flag;           // +0x10
    uint8_t pad11[7];
    uint32_t handle;     // +0x18
    uint8_t rest[0x64];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueRemovePerk(TESObjectREFR* a_ref, BGSPerk* a_object, bool a_flag);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x50 with the object, the flag and the reference's handle; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueRemovePerk(TESObjectREFR* apActor, BGSPerk* apPerk, bool abTemporary)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x50;
    task.object = apPerk;
    task.flag = abTemporary;
    task.handle = apActor->GetHandle().handle.handle;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueRemovePerk

// @f4 0x140d5dcf0  game/misc/TaskQueueInterface.cpp:1858
namespace ns_TaskQueueInterface_QueueActorDisarm {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t arg1;   // +0x08
    uint8_t pad0c[0x4];
    uint32_t arg2;   // +0x10
    uint8_t rest[0x6c];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueActorDisarm(const uint32_t& a_arg1, const uint32_t& a_arg2);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x53 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::QueueActorDisarm(const uint32_t& ahTarget, const uint32_t& ahAttacker)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x53;
    task.arg1 = ahTarget;
    task.arg2 = ahAttacker;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueActorDisarm

// @f4 0x140d5ddc0  game/misc/TaskQueueInterface.cpp:1871
namespace ns_TaskQueueInterface_QueueWeaponKillForce {
class SpellItem;
class VATSCommand;
class TESAmmo;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};


// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members)
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();

    TESFileArray* sourceFiles;          // 08
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
// src: modding-community layout (slots 01 to b5 of the primary virtual table are not used here; each carries its
// slot number)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
    virtual void Virtual09(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void Virtual10();
    virtual void Virtual11(); virtual void Virtual12(); virtual void Virtual13(); virtual void Virtual14();
    virtual void Virtual15(); virtual void Virtual16(); virtual void Virtual17(); virtual void Virtual18();
    virtual void Virtual19(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
    virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void Virtual20();
    virtual void Virtual21(); virtual void Virtual22(); virtual void Virtual23(); virtual void Virtual24();
    virtual void Virtual25(); virtual void Virtual26(); virtual void Virtual27(); virtual void Virtual28();
    virtual void Virtual29(); virtual void Virtual2a(); virtual void Virtual2b(); virtual void Virtual2c();
    virtual void Virtual2d(); virtual void Virtual2e(); virtual void Virtual2f(); virtual void Virtual30();
    virtual void Virtual31(); virtual void Virtual32(); virtual void Virtual33(); virtual void Virtual34();
    virtual void Virtual35(); virtual void Virtual36(); virtual void Virtual37(); virtual void Virtual38();
    virtual void Virtual39(); virtual void Virtual3a(); virtual void Virtual3b(); virtual void Virtual3c();
    virtual void Virtual3d(); virtual void Virtual3e(); virtual void Virtual3f(); virtual void Virtual40();
    virtual void Virtual41(); virtual void Virtual42(); virtual void Virtual43(); virtual void Virtual44();
    virtual void Virtual45(); virtual void Virtual46(); virtual void Virtual47(); virtual void Virtual48();
    virtual void Virtual49(); virtual void Virtual4a(); virtual void Virtual4b(); virtual void Virtual4c();
    virtual void Virtual4d(); virtual void Virtual4e(); virtual void Virtual4f(); virtual void Virtual50();
    virtual void Virtual51(); virtual void Virtual52(); virtual void Virtual53(); virtual void Virtual54();
    virtual void Virtual55(); virtual void Virtual56(); virtual void Virtual57(); virtual void Virtual58();
    virtual void Virtual59(); virtual void Virtual5a(); virtual void Virtual5b(); virtual void Virtual5c();
    virtual void Virtual5d(); virtual void Virtual5e(); virtual void Virtual5f(); virtual void Virtual60();
    virtual void Virtual61(); virtual void Virtual62(); virtual void Virtual63(); virtual void Virtual64();
    virtual void Virtual65(); virtual void Virtual66(); virtual void Virtual67(); virtual void Virtual68();
    virtual void Virtual69(); virtual void Virtual6a(); virtual void Virtual6b(); virtual void Virtual6c();
    virtual void Virtual6d(); virtual void Virtual6e(); virtual void Virtual6f(); virtual void Virtual70();
    virtual void Virtual71(); virtual void Virtual72(); virtual void Virtual73(); virtual void Virtual74();
    virtual void Virtual75(); virtual void Virtual76(); virtual void Virtual77(); virtual void Virtual78();
    virtual void Virtual79(); virtual void Virtual7a(); virtual void Virtual7b(); virtual void Virtual7c();
    virtual void Virtual7d(); virtual void Virtual7e(); virtual void Virtual7f(); virtual void Virtual80();
    virtual void Virtual81(); virtual void Virtual82(); virtual void Virtual83(); virtual void Virtual84();
    virtual void Virtual85(); virtual void Virtual86(); virtual void Virtual87(); virtual void Virtual88();
    virtual void Virtual89(); virtual void Virtual8a(); virtual void Virtual8b(); virtual void Virtual8c();
    virtual void Virtual8d(); virtual void Virtual8e(); virtual void Virtual8f(); virtual void Virtual90();
    virtual void Virtual91(); virtual void Virtual92(); virtual void Virtual93(); virtual void Virtual94();
    virtual void Virtual95(); virtual void Virtual96(); virtual void Virtual97(); virtual void Virtual98();
    virtual void Virtual99(); virtual void Virtual9a(); virtual void Virtual9b(); virtual void Virtual9c();
    virtual void Virtual9d(); virtual void Virtual9e(); virtual void Virtual9f(); virtual void Virtuala0();
    virtual void Virtuala1(); virtual void Virtuala2(); virtual void Virtuala3(); virtual void Virtuala4();
    virtual void Virtuala5(); virtual void Virtuala6(); virtual void Virtuala7(); virtual void Virtuala8();
    virtual void Virtuala9(); virtual void Virtualaa(); virtual void Virtualab(); virtual void Virtualac();
    virtual void Virtualad(); virtual void Virtualae(); virtual void Virtualaf(); virtual void Virtualb0();
    virtual void Virtualb1(); virtual void Virtualb2(); virtual void Virtualb3(); virtual void Virtualb4();
    virtual void Virtualb5();
    // src: reasoned name (slot b6: the reference itself when it is a projectile, else null; Projectile and the
    // projectile classes derived from it return this, while TESObjectREFR, Actor, Explosion and Hazard return null)
    virtual Projectile* AsProjectile();
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: reasoned name (owns the reference a handle lookup returned and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : spPointer(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (spPointer.m_pObject)
            spPointer.m_pObject->DecRefCount();
    }

    operator T*() const { return spPointer.m_pObject; }
    T* operator->() const { return spPointer.m_pObject; }

    NiPointer<T> spPointer;

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: reasoned name (looks a reference up by its handle)
// Q14: the handle is taken by value, so the lookup reads a copy of it on the stack; taken by const reference, the
// address of the handle inside the caller's object goes to the lookup and the stack copy is missing.
inline NiPointer<TESObjectREFR> LookupRefByHandle(BSPointerHandle<TESObjectREFR> ahHandle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, spref);
    return spref;
}

extern "C" char MemoryManager_Instance_cbuffer[];            // cbuffer: the storage of the heap
extern "C" unsigned int MemoryManager_Instance_uiinitFence;      // uiinitFence: 2 once the heap is set up

// src: PC_PDB_2019 0x141b0f450 (MemoryManager::UpdateInitState)
void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apFence);

// src: reasoned name (the heap, set up on first use)
inline MemoryManager& GetHeapManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

// src: PC_PDB_2019 (DamageImpactData; 0x40 bytes at the start of HitData)
// src: modding-community layout (location, normal and velocity as 16-byte vectors, then the collision object)
class __declspec(align(16)) DamageImpactData
{
public:
    float fLocationX, fLocationY, fLocationZ, fLocationW;   // 00
    float fNormalX, fNormalY, fNormalZ, fNormalW;           // 10
    float fVelocityX, fVelocityY, fVelocityZ, fVelocityW;   // 20
    bhkNPCollisionObject* spCollisionObject;                                // 30  NiPointer<bhkNPCollisionObject>
};


// src: PC_PDB_2019 (HitData; 0xe0 bytes, the members with their names; enum and smart pointer members are written
// as their plain value types)
class HitData
{
public:
    // src: PC_PDB_2019 0x140fbde80
    HitData(const HitData& arHitData);

    // Hit data is allocated from the game heap.
    void* operator new(size_t aSize) { return GetHeapManager().Allocate(aSize, 0, false); }

    DamageImpactData ImpactData;                       // 00
    BSPointerHandle<Actor> hAggressor;                 // 40
    BSPointerHandle<Actor> hTarget;                    // 44
    BSPointerHandle<TESObjectREFR> hSourceRef;         // 48
    BGSAttackData* spAttackData;                       // 50  NiPointer<BGSAttackData>
    BGSObjectInstanceT<TESObjectWEAP> Weapon;          // 58
    SpellItem* pCriticalEffect;                        // 68
    SpellItem* pHitEffect;                             // 70
    VATSCommand* spVATSCommand;                        // 78  BSTSmartPointer<VATSCommand>
    const TESAmmo* pAmmo;                              // 80
    void* pDamageTypesA;                               // 88  BSTArray of damage types and their values
    float fHealthDamage;                               // 90
    float fTotalDamage;                                // 94
    float fPhysicalDamage;                             // 98
    float fTargetedLimbDamage;                         // 9c
    float fPercentBlocked;                             // a0
    float fResistedPhysicalDamage;                     // a4
    float fResistedTypedDamage;                        // a8
    int eStagger;                                      // ac  STAGGER_MAGNITUDE
    float fSneakAttackBonus;                           // b0
    float fBonusHealthDamageMult;                      // b4
    float fPushBack;                                   // b8
    float fReflectedDamage;                            // bc
    float fCriticalDamageMult;                         // c0
    unsigned int uiFlags;                              // c4
    unsigned int EquipIndex;                           // c8  BGSEquipIndex
    unsigned int uiMaterial;                           // cc
    int eDamageLimb;                                   // d0  BGSBodyPartDefs::LIMB_ENUM
};

static_assert(sizeof(HitData) == 0xe0, "HitData is 0xe0 bytes");

// src: PC_PDB_2019 (struct BSPackedTask)
// src: reasoned layout (0x80 bytes, as the clearing of a task shows: the task type at 00, then fifteen 8-byte
// argument slots)
struct BSPackedTask
{
    // src: reasoned name (task type 0x54, the force of a weapon kill)
    enum { kWeaponKillForce = 0x54 };

    union Argument
    {
        HitData* pHitData;
        bool bValue;
    };

    uint32_t eType;             // 00
    Argument Arguments[15];     // 08
};

static_assert(sizeof(BSPackedTask) == 0x80, "BSPackedTask is 0x80 bytes");


// src: PC_PDB_2019 (BSPackedTaskQueue, the class of the three queues of TaskQueueInterface)
// src: reasoned layout (a message queue of packed tasks)
class BSPackedTaskQueue : public BSTMessageQueue<BSPackedTask>
{
};

// src: reasoned name (the lock policy of the queue's guard: locks through BSSpinLock::Lock and releases with the
// engine's unlock written out in place, which drops the count and clears the owner when it reaches zero)
template <class T>
struct InlineUnlockPolicy
{
    static void Lock(T& arLock) { arLock.Lock(); }
    static void Unlock(T& arLock)
    {
        const uint32_t uiCount = arLock.lockCount;
        const uint32_t uiRemaining = uiCount - 1;
        if (uiRemaining == 0)
        {
            arLock.owningThread = uiRemaining;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&arLock.lockCount,
                static_cast<long>(uiRemaining), static_cast<long>(uiCount));
        }
        else
        {
            _InterlockedDecrement((long*)&arLock.lockCount);
        }
    }
};

extern "C" bool TaskQueueInterface_bActive;              // when clear, every task runs at once instead of being queued
extern "C" unsigned int TaskQueueInterface_ThreadID;      // id of the thread on which tasks run at once instead of being queued
extern "C" BSSpinLock ActiveQueueLock;        // ActiveQueueLock: guards the active queue

// src: PC_PDB_2019 (TaskQueueInterface; 0x18 bytes)
class TaskQueueInterface
{
public:
    void QueueWeaponKillForce(const HitData& arHitData);

    // src: PC_PDB_2019 0x140d60440
    static void TaskUnpackFunc(const BSPackedTask& arTask);

    // src: reasoned name (puts a task on the active queue; the task runs at once instead when tasks are not
    // queued, on the thread with the stored id, or when the queue does not take it)
    void QueueTask(const BSPackedTask& arTask)
    {
        bool bQueued = false;
        if (TaskQueueInterface_bActive) {
            // Q14: the thread id is read into a local inside the flag test, before the call; compared in place it
            // is read after GetCurrentThreadId returns, and read into a local ahead of the flag test the register
            // that holds it is saved in the prologue instead of around the call.
            const unsigned int uiTaskThreadID = TaskQueueInterface_ThreadID;
            if (uiTaskThreadID != GetCurrentThreadId()) {
                // Hold the lock of the active queue while the task is put on it.
                BSAutoLock<BSSpinLock, InlineUnlockPolicy> lock(ActiveQueueLock);
                bQueued = pActiveQueue->Push(arTask);
            }
        }
        if (!bQueued)
            TaskUnpackFunc(arTask);
    }

    BSPackedTaskQueue* pQueue;              // 00
    BSPackedTaskQueue* pSecondaryQueue;     // 08
    BSPackedTaskQueue* pActiveQueue;        // 10
};

// src: PC_PDB_2019 0x140d5ddc0
// Queues the force of a weapon kill: the task carries a copy of the hit and whether its source is a projectile.
void TaskQueueInterface::QueueWeaponKillForce(const HitData& arHitData)
{
    // Start from a cleared task of the weapon kill force type.
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.eType = BSPackedTask::kWeaponKillForce;
    // The task keeps its own copy of the hit.
    task.Arguments[0].pHitData = new HitData(arHitData);
    // Look up the source of the hit and note whether it is a projectile.
    // Q14: the looked-up pointer is handed by value to a second holder that owns the release; one owning holder
    // handed straight to the lookup is re-read from the stack before the release and takes other saved registers.
    BSScopedHandleRef<TESObjectREFR> spsourceRef(LookupRefByHandle(arHitData.hSourceRef));
    task.Arguments[1].bValue = spsourceRef && spsourceRef->AsProjectile();
    QueueTask(task);
}
}   // namespace ns_TaskQueueInterface_QueueWeaponKillForce

// @f4 0x140d5df60  game/misc/TaskQueueInterface.cpp:1889
namespace ns_TaskQueueInterface_QueueSwapTextures {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSGeometry {
    uint8_t pQueue[0x8];
    volatile long refCount;   // +0x08
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    BSGeometry* arg1;   // +0x08
    uint64_t arg2;   // +0x10
    uint8_t rest[0x68];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueSwapTextures(BSGeometry* a_arg1, uint64_t a_arg2);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x5a with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::QueueSwapTextures(BSGeometry* apGeom, uint64_t apTextureSet)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x5a;
    task.arg1 = apGeom;
    task.arg2 = apTextureSet;
    _InterlockedIncrement(&apGeom->refCount);
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueSwapTextures

// @f4 0x140d5e030  game/misc/TaskQueueInterface.cpp:1930
namespace ns_TaskQueueInterface_QueueCullPlayerGeometry {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

inline void UnlockSpinLock(BSSpinLock* lock) {
    uint32_t count = lock->lockCount;
    uint32_t newCount = count - 1;
    if (newCount == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, count);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock* lock) : lock(lock) {
        if (lock) {
            BSSpinLock_Lock(lock, 0);
        }
    }
    ~BSAutoLock() {
        if (lock) {
            UnlockSpinLock(lock);
        }
    }

    BSSpinLock* lock;
};

struct UIMessage {
    uint32_t type;
    uint32_t unk04;
    bool first;
    uint8_t unk09[7];
    bool second;
    uint8_t unk11[0x6f];
};

extern bool TaskQueueInterface_bActive;
extern DWORD TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

class BSPackedTaskQueue {
public:
    virtual void Unk00();
    virtual bool Post(UIMessage* message);
};

void TaskQueueInterface_TaskUnpackFunc(UIMessage* message);

struct TaskQueueInterface {
    void TaskQueueInterface_QueueCullPlayerGeometry(bool first, bool second);

    uint8_t unk00[0x10];
    BSPackedTaskQueue* queue;
};

// Sends message 0x5b, queued from other threads.
void TaskQueueInterface::TaskQueueInterface_QueueCullPlayerGeometry(bool abFirstPerson, bool abCull) {
    UIMessage task;
    memset(&task, 0, sizeof(task));
    task.type = 0x5b;
    task.first = abFirstPerson;
    task.second = abCull;
    if (TaskQueueInterface_bActive) {
        DWORD owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
        bool posted;
        {
            BSAutoLock lock(&ActiveQueueLock);
            posted = queue->Post(&task);
        }
        if (posted) {
            return;
        }
        }
    }
    TaskQueueInterface_TaskUnpackFunc(&task);
}
}   // namespace ns_TaskQueueInterface_QueueCullPlayerGeometry

// @f4 0x140d5e100  game/misc/TaskQueueInterface.cpp:1944
namespace ns_TaskQueueInterface_QueueVATSEffectHighlight {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Counted0 { volatile long refCount; };
struct Counted8 { uint64_t pQueue; volatile long refCount; };

template <class T>
struct Ptr {
    Ptr(const Ptr& a_other) : ptr(a_other.ptr) {}
    T* ptr;
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    Counted0* first;    // +0x08
    Counted8* second;   // +0x10
    uint8_t rest[0x68];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueVATSEffectHighlight(Counted0* const& a_first, Counted8* const& a_second);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x5c with new references to both objects; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueVATSEffectHighlight(Counted0* const& arspTarget, Counted8* const& aspOccluder)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x5c;
    if (arspTarget) {
        _InterlockedIncrement(&arspTarget->refCount);
    }
    task.first = arspTarget;
    if (aspOccluder) {
        _InterlockedIncrement(&aspOccluder->refCount);
    }
    task.second = aspOccluder;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueVATSEffectHighlight

// @f4 0x140d5e380  game/misc/TaskQueueInterface.cpp:1989
namespace ns_TaskQueueInterface_QueueTintScenegraph {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();


struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    RefObject* arg1;   // +0x08
    float f0;        // +0x10
    uint32_t pad14;
    float f1;        // +0x18
    uint32_t pad1c;
    float f2;        // +0x20
    uint32_t pad24;
    float f3;        // +0x28
    uint8_t rest[0x54];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueTintScenegraph(RefObject* a_object, const float* a_values);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x5f with the object and four values; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueTintScenegraph(RefObject* apRoot, const float* arColor)
{
    if (!apRoot) {
        return;
    }
    _InterlockedIncrement(&apRoot->refCount);
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x5f;
    task.arg1 = apRoot;
    task.f0 = arColor[0];
    task.f1 = arColor[1];
    task.f2 = arColor[2];
    task.f3 = arColor[3];
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueTintScenegraph

// @f4 0x140d5e550  game/misc/TaskQueueInterface.cpp:2022
namespace ns_TaskQueueInterface_QueueShowPipboy {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t arg1;   // +0x08
    uint8_t rest[0x74];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueShowPipboy(uint32_t a_arg1);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x65 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::QueueShowPipboy(uint32_t aeAnimType)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x65;
    task.arg1 = aeAnimType;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueShowPipboy

// @f4 0x140d5e790  game/misc/TaskQueueInterface.cpp:2049
namespace ns_TaskQueueInterface_QueueSetTimeSlowdown {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    float first;     // +0x08
    uint32_t pad0c;
    float second;    // +0x10
    uint8_t rest[0x6c];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueSetTimeSlowdown(float a_first, float a_second);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x68 with two values; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueSetTimeSlowdown(float afTimeMult, float afPlayerMult)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x68;
    task.first = afTimeMult;
    task.second = afPlayerMult;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueSetTimeSlowdown

// @f4 0x140d5e930  game/misc/TaskQueueInterface.cpp:2089
namespace ns_TaskQueueInterface_QueueSyncPowerArmorFurnitureVisuals {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <class T> class BSUntypedPointerHandle_ {};
template <unsigned A, unsigned B> class BSUntypedPointerHandle { public: uint32_t handle; };


struct TESObjectREFR {
    uint8_t pQueue[0x28];
    volatile long refCount;   // +0x28
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    TESObjectREFR* object;   // +0x08
    bool first;          // +0x10
    uint8_t pad11[7];
    void* other;         // +0x18
    bool second;         // +0x20
    uint8_t pad21[7];
    bool third;          // +0x28
    uint8_t rest[0x57];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueSyncPowerArmorFurnitureVisuals(TESObjectREFR* a_object, bool a_first, BGSInventoryItem* a_other, bool a_second, bool a_third);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x6a with its arguments (a new reference to the object); queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueSyncPowerArmorFurnitureVisuals(TESObjectREFR* apFurniture, bool abForceFurnitureUpdate, BGSInventoryItem* apTempItemToAdd, bool abHideCore, bool abRevealFurniture)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x6a;
    task.object = apFurniture;
    task.first = abForceFurnitureUpdate;
    task.other = apTempItemToAdd;
    task.second = abHideCore;
    task.third = abRevealFurniture;
    if (apFurniture) {
        _InterlockedIncrement(&apFurniture->refCount);
    }
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueSyncPowerArmorFurnitureVisuals

// @f4 0x140d5ea30  game/misc/TaskQueueInterface.cpp:2109
namespace ns_TaskQueueInterface_QueueAddFollower {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t arg1;   // +0x08
    uint32_t pad0c;
    uint32_t arg2;   // +0x10
    uint32_t pad14;
    float arg3;      // +0x18
    uint8_t rest[0x64];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueAddFollower(const uint32_t& a_first, const uint32_t& a_second, float a_value);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x6b with two ids and a value; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueAddFollower(const uint32_t& ahLeader, const uint32_t& ahFollower, float afIntendedDistance)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x6b;
    task.arg1 = ahLeader;
    task.arg2 = ahFollower;
    task.arg3 = afIntendedDistance;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueAddFollower

// @f4 0x140d5ebd0  game/misc/TaskQueueInterface.cpp:2137
namespace ns_TaskQueueInterface_QueueCallForHelp {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <class T> class BSUntypedPointerHandle_ {};
template <unsigned A, unsigned B> class BSUntypedPointerHandle { public: uint32_t handle; };
template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& a_other) : handle(a_other.handle) {}
    H handle;
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t handle;   // +0x08
    uint32_t pad0c;
    void* arg2;        // +0x10
    uint8_t rest[0x68];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueCallForHelp(TESObjectREFR* a_ref, Crime* a_arg);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x6d with its arguments; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueCallForHelp(TESObjectREFR* apActor, Crime* apCrime)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x6d;
    task.handle = apActor->GetHandle().handle.handle;
    task.arg2 = apCrime;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueCallForHelp

// @f4 0x140d5ecb0  game/misc/TaskQueueInterface.cpp:2152
namespace ns_TaskQueueInterface_QueueAddActiveEffect {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct ActiveEffect {
    uint8_t pQueue[0x8];
    volatile long refCount;   // +0x8
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t id;          // +0x08
    uint32_t pad0c;
    ActiveEffect* other;    // +0x10
    uint8_t rest[0x68];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueAddActiveEffect(const uint32_t& a_id, ActiveEffect& a_other);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x6e with its arguments (new references held for the pointers); queues it unless on the owning thread,
// else runs it now.
void TaskQueueInterface::QueueAddActiveEffect(const uint32_t& ahTarget, ActiveEffect& arEffect)
{
    _InterlockedIncrement(&arEffect.refCount);
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x6e;
    task.id = ahTarget;
    task.other = &arEffect;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueAddActiveEffect

// @f4 0x140d5ed80  game/misc/TaskQueueInterface.cpp:2169
namespace ns_TaskQueueInterface_QueueRemoveActiveEffect {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct ActiveEffect {
    bool TestFlag(uint32_t a_bit) const { return ((uiFlags >> a_bit) & 1) != 0; }

    uint64_t unk00;
    volatile long refCount;   // +0x08
    uint8_t unk0c[0x84 - 0x0c];
    uint32_t uiFlags;           // +0x84
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t id;         // +0x08
    uint32_t pad0c;
    ActiveEffect* object;   // +0x10
    uint8_t rest[0x68];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueRemoveActiveEffect(const uint32_t& a_id, ActiveEffect& a_object);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Marks the object queued (flag bit 30) and packs task 0x6f once; queues it unless on the owning thread, else runs it.
void TaskQueueInterface::QueueRemoveActiveEffect(const uint32_t& ahTarget, ActiveEffect& arEffect)
{
    if (arEffect.TestFlag(30)) {
        return;
    }
    arEffect.uiFlags |= 0x40000000;
    _InterlockedIncrement(&arEffect.refCount);
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x6f;
    task.id = ahTarget;
    task.object = &arEffect;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueRemoveActiveEffect

// @f4 0x140d5f040  game/misc/TaskQueueInterface.cpp:2232
namespace ns_TaskQueueInterface_QueueReplaceHeadPart {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t id;       // +0x08
    uint32_t pad0c;
    void* first;       // +0x10
    void* second;      // +0x18
    uint8_t rest[0x60];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueReplaceHeadPart(const uint32_t& a_id, BGSHeadPart* a_first, BGSHeadPart* a_second);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x75 with the id and two pointers; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueReplaceHeadPart(const uint32_t& ahActor, BGSHeadPart* apOldPart, BGSHeadPart* apNewPart)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x75;
    task.id = ahActor;
    task.first = apOldPart;
    task.second = apNewPart;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueReplaceHeadPart

// @f4 0x140d5f820  game/misc/TaskQueueInterface.cpp:2377
namespace ns_TaskQueueInterface_QueueSetLightState {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct TESObjectREFR {
    uint8_t pQueue[0x28];
    volatile long refCount;   // +0x28
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    TESObjectREFR* arg1;   // +0x08
    bool arg2;   // +0x10
    uint8_t rest[0x6f];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueSetLightState(TESObjectREFR& a_arg1, bool a_arg2);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x79 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::QueueSetLightState(TESObjectREFR& arRef, bool abValue)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x79;
    task.arg1 = &arRef;
    task.arg2 = abValue;
    _InterlockedIncrement(&arRef.refCount);
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueSetLightState

// @f4 0x140d5f8f0  game/misc/TaskQueueInterface.cpp:2396
namespace ns_TaskQueueInterface_QueueAddOrRemoveLight {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <class T> class BSUntypedPointerHandle_ {};
template <unsigned A, unsigned B> class BSUntypedPointerHandle { public: uint32_t handle; };
template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& a_other) : handle(a_other.handle) {}
    H handle;
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t handle;   // +0x08
    uint32_t pad0c;
    bool arg2;         // +0x10
    uint8_t pad11[7];
    bool arg3;         // +0x18
    uint8_t rest[0x67];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueAddOrRemoveLight(TESObjectREFR& a_ref, bool a_first, bool a_second);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x7a with its arguments; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueAddOrRemoveLight(TESObjectREFR& arRef, bool aAdd, bool aMagic)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x7a;
    task.handle = arRef.GetHandle().handle.handle;
    task.arg2 = aAdd;
    task.arg3 = aMagic;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueAddOrRemoveLight

// @f4 0x140d5f9e0  game/misc/TaskQueueInterface.cpp:2410
namespace ns_TaskQueueInterface_QueueProjectileCombatHit {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Locks a spin lock for the scope.  src: modding community (BSAutoLock)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock() {
        lock->Unlock();
    }

    BSSpinLock* lock;
};

struct HandleObject {
    uint8_t unk00[0x28];
    volatile long refCount;
};

struct GameEvent {
    uint32_t type;
    uint32_t unk04;
    HandleObject* source;
    HandleObject* target;
    uint8_t unk18[0x68];
};

class BSPackedTaskQueue {
public:
    virtual void Unk00();
    virtual bool Handle(GameEvent* event);
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;
void TaskQueueInterface_TaskUnpackFunc(GameEvent* event);

struct TaskQueueInterface {
    void TaskQueueInterface_QueueProjectileCombatHit(HandleObject* source, HandleObject* target);

    uint8_t unk00[0x10];
    BSPackedTaskQueue* sink;
};

// Sends event 0x7b for source and target, queueing it unless the sink handles it immediately.
void TaskQueueInterface::TaskQueueInterface_QueueProjectileCombatHit(HandleObject* arCollider, HandleObject* apCollidee) {
    GameEvent task;
    memset(&task, 0, sizeof(task));
    task.type = 0x7b;
    task.source = arCollider;
    task.target = apCollidee;
    _InterlockedIncrement(&arCollider->refCount);
    if (apCollidee) {
        _InterlockedIncrement(&apCollidee->refCount);
    }
    if (TaskQueueInterface_bActive) {
        uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool handled;
            {
                BSAutoLock guard(&ActiveQueueLock);
                handled = sink->Handle(&task);
            }
            if (handled) {
                return;
            }
        }
    }
    TaskQueueInterface_TaskUnpackFunc(&task);
}
}   // namespace ns_TaskQueueInterface_QueueProjectileCombatHit

// @f4 0x140d5fac0  game/misc/TaskQueueInterface.cpp:2430
namespace ns_TaskQueueInterface_QueueApplyMaterialSwap {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct NiAVObject {
    uint64_t unk00;
    volatile long refCount;   // +0x08
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    NiAVObject* object;   // +0x08
    void* other;         // +0x10
    float value;         // +0x18
    uint32_t pad1c;
    bool first;          // +0x20
    uint8_t pad21[7];
    bool second;         // +0x28
    uint8_t rest[0x57];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueApplyMaterialSwap(NiAVObject* a_object, BGSMaterialSwap* a_other, float a_value, bool a_first, bool a_second);

    uint64_t pQueue;
    uint64_t pSecondaryQueue;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock ActiveQueueLock;

// Packs task 0x7c with its arguments (a new reference to the object); queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::QueueApplyMaterialSwap(NiAVObject* apRoot, BGSMaterialSwap* apSwapToApply, float aRemappingIndex, bool aUncullAfter, bool aForceUpgradeAfter)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x7c;
    task.object = apRoot;
    task.other = apSwapToApply;
    task.value = aRemappingIndex;
    task.first = aUncullAfter;
    task.second = aForceUpgradeAfter;
    _InterlockedIncrement(&apRoot->refCount);
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(ActiveQueueLock);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace ns_TaskQueueInterface_QueueApplyMaterialSwap

// @f4 0x140d60040  game/misc/TaskQueueInterface.cpp:2522
namespace ns_TaskQueueInterface_QueueProjectile3DLoaded {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	unsigned int iHandle;
};

template <class T, class HANDLE = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle() {}

	HANDLE Handle;
};

class TESObjectREFR
{
public:
	virtual ~TESObjectREFR();

	BSPointerHandle<TESObjectREFR> GetHandle();
};

class Projectile : public TESObjectREFR
{
};

struct BSPackedTask
{
	BSPackedTask() { memset(this, 0, sizeof(*this)); }

	unsigned int eType;
	unsigned int pad04;
	BSPointerHandle<TESObjectREFR> hRef;
	unsigned char Data[0x80 - 0x0c];
};

class BSPackedTaskQueue
{
public:
	virtual ~BSPackedTaskQueue();
	virtual bool Queue(const BSPackedTask& arTask);
};

// Task-queue globals (no symbols yet): queueing is enabled, the main thread's id, and the lock the queues share.
extern bool TaskQueueInterface_bActive;
extern unsigned int TaskQueueInterface_ThreadID;

// Whether the calling thread is the main thread.
inline bool IsMainThread()
{
	const unsigned int mainThreadID = TaskQueueInterface_ThreadID;
	return mainThreadID == GetCurrentThreadId();
}
extern BSSpinLock ActiveQueueLock;

class TaskQueueInterface
{
public:
	enum TASK_TYPE
	{
		TASK_PROJECTILE_3D_LOADED = 0x87
	};

	static void TaskUnpackFunc(const BSPackedTask& arTask);
	void QueueProjectile3DLoaded(Projectile* apProjectileRef);

	BSPackedTaskQueue* pQueue;
	BSPackedTaskQueue* pSecondaryQueue;
	BSPackedTaskQueue* pActiveQueue;
};

// src: PC_PDB_2019 0x140d60040
void TaskQueueInterface::QueueProjectile3DLoaded(Projectile* apProjectileRef)
{
	if (apProjectileRef)
	{
		BSPackedTask task;
		task.eType = TASK_PROJECTILE_3D_LOADED;
		task.hRef = apProjectileRef->GetHandle();
		if (TaskQueueInterface_bActive && !IsMainThread())
		{
			bool queued;
			{
				BSAutoLock<BSSpinLock> lock(ActiveQueueLock);
				queued = pActiveQueue->Queue(task);
			}
			if (queued)
			{
				return;
			}
		}
		TaskUnpackFunc(task);
	}
}
}   // namespace ns_TaskQueueInterface_QueueProjectile3DLoaded

// @f4 0x140d602c0  game/misc/TaskQueueInterface.cpp:2557
// src: PC_PDB_2019 TaskQueueInterface::Shutdown

namespace BSJobs {
class JobList {
public:
    ~JobList();
};
}


struct TaskQueueEntry {
    NiRefObject* ptr;
    TaskQueueEntry* next;
};

struct TaskQueueMap {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    void* sentinel;
    uint64_t pad18;
    TaskQueueEntry* entries;
};

extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern TaskQueueMap ForcedDeferredCellNodes_at_8;
extern BSJobs::JobList* pSJobList;
extern void* TaskQueueInterface_pInstance;
void BSTScatterTableKernel_NoOpFunctor_NiNodeSetHashPolicy(void* a, void* b);
}

struct AutoMemContext {
    uint32_t prev;
    AutoMemContext(uint32_t ctx) : prev(etMemContextS) { etMemContextS = ctx; }
    ~AutoMemContext() { etMemContextS = prev; }
};

static inline void FreeMemory(void* p)
{
    MemoryManager::Instance().Deallocate(p, false);
}

void TaskQueueInterface::Shutdown()
{
    AutoMemContext ctx(0x57);

    if (ForcedDeferredCellNodes_at_8.entries) {
        uint32_t count = ForcedDeferredCellNodes_at_8.capacity;
        TaskQueueEntry* entry = ForcedDeferredCellNodes_at_8.entries;
        while (count--) {
            if (entry->next) {
                BSTScatterTableKernel_NoOpFunctor_NiNodeSetHashPolicy(entry, entry);
                NiRefObject* obj = entry->ptr;
                entry->next = 0;
                if (obj) {
                    obj->DecRefCount();
                }
            }
            ++entry;
        }
        FreeMemory(ForcedDeferredCellNodes_at_8.entries);
        ForcedDeferredCellNodes_at_8.entries = 0;
        ForcedDeferredCellNodes_at_8.capacity = 0;
    } else {
        ForcedDeferredCellNodes_at_8.capacity = 0;
    }
    ForcedDeferredCellNodes_at_8.freeCount = 0;
    ForcedDeferredCellNodes_at_8.lastFree = 0;

    BSJobs::JobList* jobList = pSJobList;
    if (jobList) {
        jobList->~JobList();
        FreeMemory(jobList);
        pSJobList = 0;
    }

    void* aux = TaskQueueInterface_pInstance;
    if (aux) {
        FreeMemory(aux);
    }
    TaskQueueInterface_pInstance = 0;
}

// @f4 0x140d64280  bsanimation/BSAnimationGraphManager.h:157
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_AddRagdollToWorldFunctor {
struct Element { void* item; };

struct ElementList {
    uint32_t capacityFlags;
    Element* heapData;
    BSTArrayBase base;

    Element* begin() { return (capacityFlags & 0x80000000) ? reinterpret_cast<Element*>(&heapData) : heapData; }
};

struct BSAnimationGraphManager {
    char field_00[0x40];
    ElementList spGraphA;
    char field_58[0x70];
    BSSpinLock lock;
    void ForEachAnimationGraph(void* context);
};

extern __declspec(thread) uint32_t etMemContextS;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins);
uint32_t RagdollSystemUtils_AddRagdollToWorldFunctor_operator_call(void* context, Element* element);

struct AutoLock {
    BSSpinLock* lock;

    AutoLock(BSSpinLock* target) : lock(target) { BSSpinLock_Lock(lock, 0); }
    ~AutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

struct TagScope {
    uint32_t previous;
    TagScope(uint32_t value) { previous = etMemContextS; etMemContextS = value; }
    ~TagScope() { etMemContextS = previous; }
};

// Visits each element of a locked list until a visit reports failure.
void BSAnimationGraphManager::ForEachAnimationGraph(void* arFunctor)
{
    TagScope tag(0x73);
    {
        AutoLock guard(&lock);
        uint32_t result = 1;
        for (uint32_t index = 0; index < spGraphA.base.size && result == 1; ++index)
            result = RagdollSystemUtils_AddRagdollToWorldFunctor_operator_call(arFunctor, &spGraphA.begin()[index]);
    }
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_AddRagdollToWorldFunctor
