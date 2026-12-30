#include "f4_common.h"
#include "NiPointer.h"
#include "types/BSTempEffect.h"

// CleanupQueue<TempEffectQueuePolicy, DoNothingCleanupPolicy, TempEffectProcessPolicy,
// DoNothingPostCleanupPolicy>::CleanupQueue() -- Game/Misc/DeferredDeleter.cpp

class IDDQueueCollection;


extern void* BSTSingletonSDMBase_pinstanceS_TempEffectQueuePolicy;                       // BSTSingletonSDM<CleanupQueue<TempEffect...>>::pinstanceS
extern IDDQueueCollection* BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS;         // IDDQueueCollection::pInstanceS

void IDDQueueCollection_RegisterQueue(IDDQueueCollection* collection, void* queue);   // IDDQueueCollection::RegisterQueue

template <class T, int SIZE>
class QueueWithOverflow;

namespace BSTLocklessQueue
{
    template <class T, int SIZE, int FLAGS>
    class PtrMultiProdCons;

    template <class Q, class T, int SIZE, int FLAGS>
    class __declspec(align(128)) ObjQueueBase
    {
    private:
        ObjQueueBase();
        friend class QueueWithOverflow<T, SIZE>;

        uint8_t storage[0x680];
    };
}

struct OverflowList
{
    OverflowList() :
        pHead(0),
        pTail(this),
        unk10(0),
        unk18(0),
        unk20(0),
        unk28(0),
        unk30(0)
    {
    }

    void* pHead;
    void* pTail;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    uint32_t unk30;
};

struct QueueCounts
{
    QueueCounts()
    {
        uiProcessed = 0;
        uiQueued = 0;
        uint64_t snapshot = uiCounts;
        (void)snapshot;
    }

    union
    {
        struct
        {
            volatile uint32_t uiProcessed;
            volatile uint32_t uiQueued;
        };
        volatile uint64_t uiCounts;
    };
};

template <class T, int SIZE>
class QueueWithOverflow :
    public BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<T, SIZE * 2, 0>, T, SIZE, 0>
{
public:
    QueueWithOverflow() {}

    QueueCounts kCounts;
    OverflowList kOverflow;
};

class IGCQueue
{
public:
    IGCQueue() {}

    virtual void ProcessQueue() = 0;
};

template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

template <class T, template <class> class OP>
struct BSTSingletonSDM
{
    BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_TempEffectQueuePolicy = static_cast<T*>(this); }
};

// The shared symbol map names the process policy base constructor with the policy at global scope.
struct TempEffectQueuePolicy;
typedef TempEffectQueuePolicy GlobalTempEffectQueuePolicy;   // the unnamed namespace below has its own

template <class POLICY>
class __declspec(align(128)) ProcessQueuePolicyBase
{
public:
    ProcessQueuePolicyBase();

    virtual bool ProcessItem();
};

namespace
{
    struct TempEffectQueuePolicy
    {
        typedef NiPointer<BSTempEffect> ItemType;
    };

    template <class POLICY>
    class TempEffectProcessPolicy : public ProcessQueuePolicyBase<GlobalTempEffectQueuePolicy>
    {
    public:
        TempEffectProcessPolicy() {}

        virtual bool ProcessItem();
    };

    typedef TempEffectQueuePolicy TempEffectPolicyType;
}

template <class POLICY>
class DoNothingCleanupPolicy
{
};

template <class POLICY>
class DoNothingPostCleanupPolicy
{
};

template <class POLICY, template <class> class CLEANUP, template <class> class PROCESS,
          template <class> class POSTCLEANUP>
class CleanupQueue :
    public IGCQueue,
    public BSTSingletonSDM<CleanupQueue<POLICY, CLEANUP, PROCESS, POSTCLEANUP>, BSTSingletonSDMOpStaticBuffer>
{
public:
    CleanupQueue();

    virtual void ProcessQueue();

    QueueWithOverflow<typename POLICY::ItemType, 16> ItemQueue;
    CLEANUP<POLICY> ItemCleanupPolicy;
    PROCESS<POLICY> ItemProcessPolicy;
    POSTCLEANUP<POLICY> ItemPostCleanupPolicy;
};

// src: PC_PDB_2019 0x140d267e0
template <>
CleanupQueue<TempEffectPolicyType, DoNothingCleanupPolicy, TempEffectProcessPolicy,
             DoNothingPostCleanupPolicy>::CleanupQueue()
{
    if (BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS)
        IDDQueueCollection_RegisterQueue(BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS, this);
}
