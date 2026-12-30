// Functions of bsanimation/BSSubBehaviorGraphSingleton in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "shared/SubgraphIdentifier.h"
#include "types/QueuedChildren.h"
#include "types/BSTObjectArenaScrapAlloc.h"

// @f4 0x141713200  bsanimation/BSSubBehaviorGraphSingleton.cpp:84
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#define BSTARRAY_SPECIAL_MEMBERS   // the game's own BSTArrayBase and BSTArrayHeapAllocator constructors

// src: PDB 1.10.155
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_NORMAL = 0
};

// src: PDB 1.10.155
enum BS_TASK_STATE
{
    BS_TASK_STATE_NONE = 0
};

// The pool's copy constructor, out of line: it counts the entry the source holds.  src: PDB 1.10.155
void BSFixedString_ctor_2(BSFixedString* apTarget, const BSFixedString* apSource);

// The graph's name, interned by the string pool.
class GraphName : public BSFixedString
{
public:
    GraphName(const BSFixedString& arSource) { BSFixedString_ctor_2(this, &arSource); }
};

// A counted handle: the pointer is owned by one reference count of the object behind it.  src: PDB 1.10.155
template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    // Q14: takes the new pointer as already reachable, so no null test is written for it.
    NiPointer& operator=(T* apObject)
    {
        T* pOldObject = m_pObject;
        if (pOldObject != apObject)
        {
            apObject->IncRefCount();
            m_pObject = apObject;
            if (pOldObject && pOldObject->DecRefCount() == 0)
                delete pOldObject;
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155
class IOTask
{
public:
    IOTask(IO_TASK_PRIORITY aePriority, bool abPausable);   // 0x141ca4bd0
    virtual ~IOTask();

    void IncRefCount() { _InterlockedIncrement(&iRefCount); }
    unsigned int DecRefCount() { return _InterlockedDecrement(&iRefCount); }

    unsigned __int64 iKey;              // 0x08
    IOTask* pLeft;                      // 0x10
    IOTask* pRight;                     // 0x18
    IOTask** ppRoot;                    // 0x20
    unsigned __int64 uiParentAndBlack;  // 0x28
    long iRefCount;                     // 0x30
    BS_TASK_STATE eState;               // 0x34
    const bool bPausable;               // 0x38
};


// src: PDB 1.10.155
class QueuedFile : public IOTask
{
public:
    int eContext;                   // 0x40
    NiPointer<QueuedFile> spParent; // 0x48
    QueuedChildren* pChildren;      // 0x50
    volatile unsigned int uiState;  // 0x58
};

namespace BSResource {
namespace IEntryDB {

// src: PDB 1.10.155
class PostFlushNotify
{
public:
    virtual ~PostFlushNotify();

    unsigned char NotifyData[0x10];   // 0x08
};

}   // namespace IEntryDB
}   // namespace BSResource

namespace BShkbHkxDB {

// The request collection the sub behavior handles are delivered through: the fields of QueuedFile,
// then BSQueuedResourceCollectionBase and the collection itself.  src: PDB 1.10.155
class QueuedHandles : public QueuedFile, public BSResource::IEntryDB::PostFlushNotify
{
public:
    // Q14: declared not to throw, so building one needs no cleanup region.  0x1414a6f20
    QueuedHandles(IO_TASK_PRIORITY aePriority, QueuedFile* pParent) throw();

    unsigned int uiBusyCount;             // 0x78
    IO_TASK_PRIORITY ePreviousPriority;   // 0x7c
    bool bWarnOnError;                    // 0x80

private:
    unsigned char CollectionData[0x58];   // 0x88 the handles the collection keeps in flight
};

}   // namespace BShkbHkxDB

class BSSubBehaviorGraphSingletonData;

namespace {

// One request for the sub behavior files of a graph.  src: PC_PDB_2019 0x141713420
class QueuedSubBehaviorHandles : public BShkbHkxDB::QueuedHandles
{
public:
    QueuedSubBehaviorHandles(IO_TASK_PRIORITY aePriority, QueuedFile* pParent) throw()   // Q14: no exception frame
        : QueuedHandles(aePriority, pParent)
        , spBSSubBehaviorGraphSingletonData(nullptr)
    {
        bWarnOnError = false;
    }

    static void* operator new(size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0, false); }

    NiPointer<BSSubBehaviorGraphSingletonData> spBSSubBehaviorGraphSingletonData;   // 0xe0
};

}   // namespace

// src: PDB 1.10.155
class SharedBehaviorGraphData
{
public:
    SharedBehaviorGraphData();   // 0x141710800

private:
    unsigned char GraphData[0x118];
};


template <class T0, class T1, int iN>
class BSTObjectArena;

// src: PDB 1.10.155
template <class T0, class T1>
class BSTArray : public T1, public BSTArrayBase
{
public:
    BSTArray() {}

    // an array that takes its first block from an object arena
    template <class T2T, class T3T, int iCount>
    BSTArray(const BSTObjectArena<T2T, T3T, iCount>& arArena);   // 0x141711830

    template <class TArg>
    unsigned int Add(TArg&& aItem);   // 0x1417119b0
};

// src: PC_PDB_2019 0x141713200
class BSSubBehaviorGraphSingletonData : public IOTask
{
public:
    BSSubBehaviorGraphSingletonData(IO_TASK_PRIORITY aePriorityC,
                                    const BSFixedString& arSubRootBehaviorC,
                                    const BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arAnimationPathAC,
                                    unsigned char aucID,
                                    const SubgraphIdentifier& arIdentifierC);

    SharedBehaviorGraphData SharedData;                                  // 0x40
    NiPointer<QueuedSubBehaviorHandles> spSubBehaviorHandles;            // 0x158
    BSTArray<BSFixedString, BSTArrayHeapAllocator> LoadedBehaviorFileA;  // 0x160
    BSTArray<BSFixedString, BSTArrayHeapAllocator> AnimationPathA;       // 0x178
    const GraphName GraphNameC;                                          // 0x190
    const SubgraphIdentifier IdentifierC;                                // 0x198
    unsigned __int16 usUseCount;                                         // 0x1a0
    unsigned __int8 ucID;                                                // 0x1a2
    bool bFinishedLoading;                                               // 0x1a3
    bool bFoundSubgraphFilenames;                                        // 0x1a4
};

// src: PC_PDB_2019 0x141713200
BSSubBehaviorGraphSingletonData::BSSubBehaviorGraphSingletonData(
    IO_TASK_PRIORITY aePriorityC,
    const BSFixedString& arSubRootBehaviorC,
    const BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arAnimationPathAC,
    unsigned char aucID,
    const SubgraphIdentifier& arIdentifierC)
    : IOTask(aePriorityC, true)
    , SharedData()
    , spSubBehaviorHandles(new QueuedSubBehaviorHandles(aePriorityC, nullptr))
    , LoadedBehaviorFileA()
    , AnimationPathA(arAnimationPathAC)
    , GraphNameC(arSubRootBehaviorC)
    , IdentifierC(arIdentifierC)
    , usUseCount(1)
    , ucID(aucID)
    , bFinishedLoading(false)
    , bFoundSubgraphFilenames(false)
{
    spSubBehaviorHandles->spBSSubBehaviorGraphSingletonData = this;
    LoadedBehaviorFileA.Add(arSubRootBehaviorC);
}
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
