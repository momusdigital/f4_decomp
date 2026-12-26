// src/f4staging/f4blk_141710000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"

// @f4 0x1417166e0
namespace f4m_1417166e0 {
class MemoryManager {
protected:
    static void UpdateInitState(char* apMem, uint32_t* apState);
public:
    void Deallocate(void* apMem, bool abAligned);
    static __forceinline MemoryManager* GetSingleton();
};

extern "C" char DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;

__forceinline MemoryManager* MemoryManager::GetSingleton() {
    if (DAT_1438cce00 != 2) {
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

namespace BSTLocklessQueue {

template <class T, uint32_t SIZE, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    uint8_t unk00[((SIZE * 8 + 0x7f) & ~0x7f) + 0x200];
    T* Next();
    void Add(T* apData);
};

} // namespace BSTLocklessQueue

class BSTObjectArenaHeapAlloc {
public:
    void Deallocate(void* apMem) const;
};

template <class T, uint32_t PAGE_SIZE = 256>
class BSTObjectArena : public BSTObjectArenaHeapAlloc {
public:
    struct Page {
        T aData[PAGE_SIZE];
        Page* pNext;
    };

    Page* pFirstPage;
    Page** ppLastPageNext;
    Page* pLastPage;
    uint64_t unk18;
    T* pEnd;
    T* pCur;
    uint32_t uiCount;

    __forceinline void PopFront() {
        pCur->~T();
        Page* pPage = pFirstPage;
        pCur++;
        if (pCur >= &pPage->aData[PAGE_SIZE]) {
            Page* pNext = pPage->pNext;
            if (pPage == pLastPage) {
                pEnd = 0;
                pCur = 0;
                ppLastPageNext = &pFirstPage;
                pLastPage = 0;
            } else {
                pCur = pNext->aData;
            }
            Deallocate(pPage);
            pFirstPage = pNext;
        }
        --uiCount;
    }
};

template <class T, uint32_t N>
class QueueWithOverflow {
public:
    uint8_t m_aStorage[(sizeof(T) * N + 0x7f) & ~0x7f];
    BSTLocklessQueue::PtrMultiProdCons<T, N * 2, 0> m_kQueue;
    BSTLocklessQueue::PtrMultiProdCons<T, N * 2, 0> m_kFree;
    BSSpinLock m_kLock;
    BSTObjectArena<T, 256> m_kOverflow;

    bool Pop(T& arOut);
};

class NiRefObjectVDel {
public:
    virtual ~NiRefObjectVDel();
    uint8_t unk08[0x28];
    volatile long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    __forceinline NiPointer() : m_pObject(0) {}
    __forceinline ~NiPointer() {
        T* p = m_pObject;
        if (p) {
            long c = _InterlockedExchangeAdd(&p->m_uiRefCount, -1) - 1;
            if (c == 0) {
                delete p;
            }
        }
    }
    __forceinline NiPointer& operator=(T* p) {
        if (m_pObject != p) {
            T* old = m_pObject;
            if (p) {
                _InterlockedIncrement(&p->m_uiRefCount);
            }
            m_pObject = p;
            if (old) {
                long c = _InterlockedExchangeAdd(&old->m_uiRefCount, -1) - 1;
                if (c == 0) {
                    delete old;
                }
            }
        }
        return *this;
    }
    __forceinline NiPointer& operator=(const NiPointer& o) {
        T* old = m_pObject;
        T* p = o.m_pObject;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->m_uiRefCount);
            }
            m_pObject = p;
            if (old) {
                long c = _InterlockedExchangeAdd(&old->m_uiRefCount, -1) - 1;
                if (c == 0) {
                    delete old;
                }
            }
        }
        return *this;
    }
};
class BSSubBehaviorGraphSingletonData : public NiRefObjectVDel {};

typedef QueueWithOverflow<NiPointer<BSSubBehaviorGraphSingletonData>, 64> TargetQueue;

// src: PC_PDB_2019 0x1417166e0
template <>
bool TargetQueue::Pop(NiPointer<BSSubBehaviorGraphSingletonData>& arOut)
{
    bool bPopped = false;
    NiPointer<BSSubBehaviorGraphSingletonData>* pItem = m_kQueue.Next();
    if (pItem) {
        arOut = *pItem;
        *pItem = 0;
        m_kFree.Add(pItem);
        bPopped = true;
    } else {
        BSAutoLock<BSSpinLock> lock(m_kLock);
        if (m_kOverflow.uiCount != 0) {
            arOut = *m_kOverflow.pCur;
            m_kOverflow.PopFront();
            bPopped = true;
        }
    }
    return bPopped;
}
}   // namespace f4m_1417166e0

// @f4 0x141716910
namespace f4m_141716910 {
// addr: 0x140d33590
// src: public symbols, PC_PDB_2019 0x140d33590
// CleanupQueue<QueuedFileQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::PumpQueue

extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_140d33590
{
    explicit ScopedMemoryContext_140d33590(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_140d33590() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class QueuedFile_140d33590
{
public:
    virtual void* DeleteThis(unsigned int flags);
    char pad[0x28];
    volatile long m_uiRefCount;
};

inline long AtomicDecrement_140d33590(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

template <class T>
class NiPointer_140d33590
{
public:
    NiPointer_140d33590() throw() : m_pObject(0) {}
    ~NiPointer_140d33590() throw()
    {
        if (m_pObject && AtomicDecrement_140d33590(&m_pObject->m_uiRefCount) == 0)
            m_pObject->DeleteThis(1);
    }
    T* m_pObject;
};

struct Queue_140d33590 { char data[0xf00]; };
bool FUN_1417166e0(Queue_140d33590* q, NiPointer_140d33590<QueuedFile_140d33590>& out) throw();

struct CleanupQueue_140d33590
{
    char pad[0x80];
    Queue_140d33590 ItemQueue;

    // Pops one queued entry; the entry is released when it leaves scope.
    bool PopItem()
    {
        NiPointer_140d33590<QueuedFile_140d33590> item;
        return FUN_1417166e0(&ItemQueue, item);
    }

    bool FUN_141716910();
};

bool CleanupQueue_140d33590::FUN_141716910()
{
    ScopedMemoryContext_140d33590 scope(0x73);
    if (PopItem())
        return true;
    return false;
}
}   // namespace f4m_141716910

// @f4 0x141716fa0
namespace f4m_141716fa0 {
class MemoryManager {
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
protected:
    static void UpdateInitState(char* buffer, uint32_t* fence);
public:
    static MemoryManager& GetSingleton();
};

extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton() {
    if (DAT_1438cce00 != 2)
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

enum IO_TASK_PRIORITY {
    IO_TASK_PRIORITY_CRITICAL,
    IO_TASK_PRIORITY_VERY_HIGH,
    IO_TASK_PRIORITY_HIGH,
    IO_TASK_PRIORITY_MID,
    IO_TASK_PRIORITY_LOW,
    IO_TASK_PRIORITY_VERY_LOW
};

class IOTask {
public:
    virtual ~IOTask();

    uint32_t uiState;
    uint8_t pad0C[3];
    uint8_t ePriority;
    uint8_t pad10[0x20];
    volatile long iRefCount;
    uint8_t pad34[0xc];
};

class QueuedFile : public IOTask {
public:
    void DeleteThis() { delete this; }
    uint32_t DecRefCount() {
        uint32_t uiCount = _InterlockedDecrement(&iRefCount);
        if (uiCount == 0)
            DeleteThis();
        return uiCount;
    }
    void QueueMe();
};

struct BSTSmartPointerGamebryoRefCount {
    template <class T> static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->iRefCount); }
    template <class T> static void Release(T* apObject) {
        apObject->DecRefCount();
    }
};

template <class T, class RefManager = BSTSmartPointerGamebryoRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() {
        T* p = pObject;
        if (p)
            RefManager::Release(p);
    }
    BSTSmartPointer& operator=(T* apRhs) {
        if (apRhs != pObject) {
            T* pOld = pObject;
            if (apRhs)
                RefManager::Acquire(apRhs);
            pObject = apRhs;
            if (pOld)
                RefManager::Release(pOld);
        }
        return *this;
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

template <class T>
class NiPointer {
public:
    operator T*() const { return pObject; }

    T* pObject;
};

namespace BShkbHkxDB {
    class QueuedHandles : public QueuedFile {
    public:
        QueuedHandles(IO_TASK_PRIORITY aePriority, QueuedFile* apParent);
        bool AddhkxRequestExtensionFixed(const char* apName);

        uint8_t pad40[0x40];
        bool bFlag80;
        uint8_t pad81[0x5f];
    };
}

template <class T>
class BSAutoQueuedResourceCollection {
public:
    BSAutoQueuedResourceCollection(IO_TASK_PRIORITY aePriority, QueuedFile* apParent)
        : pParent(apParent), ePriority(aePriority) {}
    virtual ~BSAutoQueuedResourceCollection() {
        if (spQueue)
            spQueue->QueueMe();
    }
    const BSTSmartPointer<T>& operator->();

    BSTSmartPointer<T> spQueue;
    QueuedFile* pParent;
    IO_TASK_PRIORITY ePriority;
};

template <class T>
inline const BSTSmartPointer<T>& BSAutoQueuedResourceCollection<T>::operator->() {
    if (!spQueue) {
        void* pMemory = MemoryManager::GetSingleton().Allocate(sizeof(T), 0, false);
        spQueue = pMemory ? new (pMemory) T(ePriority, pParent) : 0;
    }
    return spQueue;
}

struct BSTObjectArenaScrapAlloc {
    void* pAllocator;
};

template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    struct Page {
        char aData[N * sizeof(T)];
        Page* pNext;
    };

    class const_iterator {
    public:
        const_iterator(T* apCurr, Page* apPage) : pCurr(apCurr), pPage(apPage) {}
        const T* operator->() const { return pCurr; }
        bool operator!=(const const_iterator& aRhs) const { return pCurr != aRhs.pCurr; }
        const_iterator& operator++() {
            ++pCurr;
            if ((char*)pCurr >= pPage->aData + sizeof(pPage->aData)) {
                pPage = pPage->pNext;
                if (pPage)
                    pCurr = (T*)pPage->aData;
            }
            return *this;
        }

        T* pCurr;
        Page* pPage;
    };

    char* GetAddPos() const {
        char* pPos = pCurrAddPos;
        if (pCurr && pPos >= pCurr->aData + sizeof(pCurr->aData) && pCurr->pNext)
            pPos = pCurr->pNext->aData;
        return pPos;
    }
    const_iterator begin() const {
        return pCurrHeadPos == pCurrAddPos ? end() : const_iterator(pHead ? (T*)pCurrHeadPos : 0, pHead);
    }
    const_iterator end() const { return const_iterator((T*)GetAddPos(), 0); }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;
};

namespace {
    class QueuedSubBehaviorHandles : public QueuedFile {
    };
}

class SharedBehaviorGraphData {
public:
    uint8_t aData[0x118];
};

template <class T, class Allocator>
class BSTArray {
public:
    T* pData;
    uint32_t uiCapacity;
    uint32_t pad0C;
    uint32_t uiSize;
    uint32_t pad14;
};

struct SubgraphIdentifier {
    uint64_t uiIdentifier;
};

class BSSubBehaviorGraphSingletonData : public IOTask {
public:
    void RequestAdditionalFiles(const BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arAddtionalFileToRequestAC);

    SharedBehaviorGraphData SharedData;
    NiPointer<QueuedSubBehaviorHandles> spSubBehaviorHandles;
    BSTArray<BSFixedString, BSTArrayHeapAllocator> LoadedBehaviorFileA;
    BSTArray<BSFixedString, BSTArrayHeapAllocator> AnimationPathA;
    const BSFixedString GraphNameC;
    const SubgraphIdentifier IdentifierC;
    uint16_t usUseCount;
    uint8_t ucID;
    bool bFinishedLoading;
    bool bFoundSubgraphFilenames;
};

// src: PC_PDB_2019 0x141716fa0
void BSSubBehaviorGraphSingletonData::RequestAdditionalFiles(const BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arAddtionalFileToRequestAC)
{
    if (arAddtionalFileToRequestAC.Size) {
        BSAutoQueuedResourceCollection<BShkbHkxDB::QueuedHandles> autoQueue((IO_TASK_PRIORITY)ePriority, spSubBehaviorHandles);
        autoQueue->bFlag80 = false;
        BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::const_iterator it = arAddtionalFileToRequestAC.begin();
        BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::const_iterator itEnd = arAddtionalFileToRequestAC.end();
        for (; it != itEnd; ++it) {
            const char* pName = it->QString();
            autoQueue->AddhkxRequestExtensionFixed(pName);
        }
    }
}
}   // namespace f4m_141716fa0
