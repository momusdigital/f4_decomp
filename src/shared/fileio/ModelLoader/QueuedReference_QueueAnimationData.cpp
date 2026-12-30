#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "Actor.h"
#include "BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount.h"
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "TESObjectREFR.h"
#include <intrin.h>
#include <new>
#include "shared/FixedLengthMemoryManagementPol.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "shared/SubgraphIdentifier.h"
#include "types/BSTObjectArenaScrapAlloc.h"

// The thread-local memory context the game switches around allocations.
extern __declspec(thread) unsigned etMemContextS;
class MemoryContext {
  public:
    unsigned saved;
    explicit MemoryContext(unsigned context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContext() { etMemContextS = saved; }
};
// A null buffer returns the shared empty string.
extern const char str_empty[];
template <class CharT, int N, class Pol> class BSStringT {
  public:
    CharT Buffer[N];
    CharT *pString;
    uint16_t sLen;
    uint16_t sMaxLen;
    const CharT *c_str() const { return pString ? pString : str_empty; }
    uint32_t GetLength() const { return sLen == 0xffff ? (uint32_t)strlen(pString) : sLen; }
};
template <unsigned N>
class BSStaticStringT : public BSStringT<char, N, FixedLengthMemoryManagementPol> {};


template <class T, class Alloc, unsigned N> class BSTObjectArena : public Alloc {
  public:
    struct Page {
        T entries[N];
        Page *next;
    };
    struct Iterator {
        T *entry;
        Page *block;
        Iterator(T *p, Page *b) : entry(p), block(b) {}
        Iterator(const Iterator &other) : entry(other.entry), block(other.block) {}
        void advance() {
            if (++entry >= block->entries + N) {
                block = block->next;
                if (block)
                    entry = block->entries;
            }
        }
    };
    Page *pHead;
    Page **ppTail;
    Page *pCurr;
    Page *pAvail;
    T *pCurrAddPos;
    T *pCurrHeadPos;
    unsigned int Size;

    BSTObjectArena()
        : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}
    ~BSTObjectArena();
    T *Reserve() {
        if (!pCurr || pCurrAddPos == pCurr->entries + N) {
            Page *page = pAvail;
            if (page)
                pAvail = page->next;
            else
                page = static_cast<Page *>(Allocate(sizeof(Page)));
            if (page) {
                page->next = 0;
                *ppTail = page;
                ppTail = &page->next;
                pCurr = page;
            } else {
                pCurr = 0;
            }
            pCurrAddPos = pCurr->entries;
            if (!pCurrHeadPos)
                pCurrHeadPos = pCurr->entries;
        }
        T *slot = pCurrAddPos++;
        ++Size;
        return slot;
    }
    Iterator end() const {
        T *limit = pCurrAddPos;
        if (pCurr && limit >= pCurr->entries + N && pCurr->next)
            limit = pCurr->next->entries;
        return Iterator(limit, 0);
    }
    Iterator begin() const {
        return pCurrHeadPos == pCurrAddPos ? end() : Iterator(pHead ? pCurrHeadPos : 0, pHead);
    }
};
typedef BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 6> ProjectArena;

class QueuedFile {
  public:
    virtual ~QueuedFile();
    char pad08[7];
    unsigned char priority;
    char pad10[0x30 - 0x10];
    long refCount;
    char pad34[0x60 - 0x34];
    void QueueMe();
};

enum IO_TASK_PRIORITY : int {};

namespace BShkbHkxDB {
class QueuedHandles : public QueuedFile {
  public:
    char pad60[0x80 - 0x60];
    bool bWarnOnError;
    char pad81[0xe0 - 0x81];
    QueuedHandles(IO_TASK_PRIORITY aePriority, QueuedFile *apParent);
    void SetCallback(void *apArg, void (*apCallback)(void *));
    static void *operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
};
} // namespace BShkbHkxDB

template <class T> struct BSTSmartPointerGamebryoRefCount;
template <> class BSTSmartPointer<BShkbHkxDB::QueuedHandles, BSTSmartPointerGamebryoRefCount> {
  public:
    BShkbHkxDB::QueuedHandles *pPtr;
    BShkbHkxDB::QueuedHandles *operator->() const { return pPtr; }
};

template <class T> class BSAutoQueuedResourceCollection {
  public:
    T *handles;
    QueuedFile *parent;
    unsigned priority;
    BSAutoQueuedResourceCollection(QueuedFile *task, unsigned p)
        : handles(0), parent(task), priority(p) {}
    virtual ~BSAutoQueuedResourceCollection() {
        if (handles) {
            handles->QueueMe();
            T *task = handles;
            if (task) {
                long count = _InterlockedDecrement(&task->refCount);
                if (!count)
                    delete task;
            }
        }
    }
    const BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> &operator->();
    T *Get() {
        if (!handles) {
            T *created = new T(static_cast<IO_TASK_PRIORITY>(priority), parent);
            if (created != handles) {
                T *old = handles;
                if (created)
                    _InterlockedIncrement(&created->refCount);
                handles = created;
                if (old && !_InterlockedDecrement(&old->refCount))
                    delete old;
            }
        }
        return handles;
    }
};

// The initializer receives only the address of the new identifier.
extern void SubgraphIdentifier_ctor_BSSubGraphDataTypes(SubgraphIdentifier *self);
namespace BSSubBehaviorUtils {
bool CreateID(const char *apProjectFilename, SubgraphIdentifier &arIdentifier);
}
namespace AnimationSystemUtils {
bool QueueAnimationsForProject(const char *pBehaviorProjectPath,
                               BSAutoQueuedResourceCollection<BShkbHkxDB::QueuedHandles> &arHandleQueue,
                               BSFixedString &arProjectName);
}
namespace AnimationSpeedInformationSingleton {
bool QueueSpeedInformationForSubgraph(const SubgraphIdentifier &arIdentifierC,
                                      BShkbHkxDB::QueuedHandles &arQueuedHandles);
}
class AnimationClipDataSingleton {
  public:
    bool QueueSubgraphAndOffsetData(const SubgraphIdentifier &arIdentifierC,
                                    BShkbHkxDB::QueuedHandles &arQueuedHandles);
};
extern AnimationClipDataSingleton *BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton;

class BipedAnim {
  public:
    long refCount;
    ~BipedAnim();
    template <int N>
    bool CollectBipedAnimationProjects(
        BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, N> &arProjectA);
    static void operator delete(void *p) { MemoryManager::Instance().Deallocate(p, false); }
};

template <class T> class NiPointer {
  public:
    T *m_pObject;
};

class QueuedModel : public QueuedFile {
    char pad60[0xd8 - 0x60];
};

class QueuedReference : public QueuedModel {
  public:
    BSStaticStringT<260> ProjectToLoadA[2];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> hRef;
    NiPointer<class NiAVObject> spCloned3D;
    NiPointer<class AttachDistant3DTask> spAttachDistant3DTask;
    unsigned WaitCount;
    bool bQueuedAnimations;

  private:
    static void DoTaskFinishedWork(void *apArg);
    void QueueAnimationData(const NiPointer<TESObjectREFR> &aspHolder, bool abSetCallback);
};

// The reference header omits the virtuals. Slot 162 takes only the holder and returns its biped pointer
// by reference.
struct ReferenceVirtuals {
    void *precedingMethods[162];
    const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> &(*GetBiped)(
        const TESObjectREFR *);
};

class BipedPtr : public BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> {
  public:
    BipedPtr() { pPtr = 0; }
    void Attach(BipedAnim *p) {
        if (p) {
            pPtr = p;
            _InterlockedIncrement(&p->refCount);
        }
    }
    ~BipedPtr() {
        if (pPtr && !_InterlockedDecrement(&pPtr->refCount))
            delete pPtr;
    }
    BipedAnim *operator->() const { return pPtr; }
};

static __forceinline Actor *AsActor(TESObjectREFR *ref) {
    return ref->cFormType == 0x41 ? static_cast<Actor *>(ref) : 0;
}

// src: PC_PDB_2019 0x1400e2a30
void QueuedReference::QueueAnimationData(const NiPointer<TESObjectREFR> &aspHolder, bool abSetCallback) {
    MemoryContext context(0x73);
    if (!aspHolder.m_pObject)
        return;
    if (ProjectToLoadA[0].GetLength() == 0)
        return;

    BSAutoQueuedResourceCollection<BShkbHkxDB::QueuedHandles> queuedAnim(this, priority);
    if (abSetCallback)
        queuedAnim->SetCallback(this, DoTaskFinishedWork);

    ProjectArena projectToLoadA;
    for (unsigned i = 0; i < 2; ++i) {
        if (ProjectToLoadA[i].GetLength() == 0)
            break;
        const char *pProject = ProjectToLoadA[i].c_str();
        BSFixedString *slot = projectToLoadA.Reserve();
        if (slot)
            new (slot) BSFixedString(pProject);
    }

    TESObjectREFR *holder = aspHolder.m_pObject;
    const ReferenceVirtuals &methods = **reinterpret_cast<const ReferenceVirtuals *const *>(holder);
    BipedPtr spBiped;
    spBiped.Attach(methods.GetBiped(holder).pPtr);
    if (spBiped.pPtr)
        spBiped->CollectBipedAnimationProjects<6>(projectToLoadA);

    ProjectArena::Iterator it = projectToLoadA.begin();
    ProjectArena::Iterator end = projectToLoadA.end();
    for (; it.entry != end.entry; it.advance()) {
        BSFixedString fixedStringProject;
        if (AnimationSystemUtils::QueueAnimationsForProject(it.entry->QString(), queuedAnim,
                                                            fixedStringProject))
            bQueuedAnimations = true;

        Actor *pActor = AsActor(aspHolder.m_pObject);
        if (pActor) {
            SubgraphIdentifier identifier;
            SubgraphIdentifier_ctor_BSSubGraphDataTypes(&identifier);
            BSSubBehaviorUtils::CreateID(it.entry->QString(), identifier);
            queuedAnim.Get()->bWarnOnError = false;
            AnimationSpeedInformationSingleton::QueueSpeedInformationForSubgraph(identifier,
                                                                                 *queuedAnim.Get());
            BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton->QueueSubgraphAndOffsetData(identifier, *queuedAnim.Get());
            queuedAnim.Get()->bWarnOnError = true;
        }
    }
    _InterlockedIncrement(reinterpret_cast<long *>(&WaitCount));
}
