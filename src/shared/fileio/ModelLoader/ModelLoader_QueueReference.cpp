#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "NiPointer.h"
#include "shared/NoOpPreviousValueFunctor.h"

enum IO_TASK_PRIORITY { IO_PRIORITY_DEFAULT };
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "BSReadWriteLock.h"

class TESBoundObject : public TESForm {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > Handle;
class TESObjectCELL;
class QueuedFile;
class IOManager;
// The member returns its handle through storage supplied after the object pointer.
extern Handle *TESObjectREFR_GetHandle(TESObjectREFR *, Handle *);
extern void *operator_new(size_t);
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned category) : previous(etMemContextS) { etMemContextS = category; }
    ~MemoryContext() { etMemContextS = previous; }
};
struct ReferenceVTable {
    void *formMethods[0x4b];
    void (*PreModelLoaderQueueing)(TESObjectREFR *);
    void *referenceMethods[0xb6 - 0x4c];
    void *(*IsProjectile)(TESObjectREFR *);
};
static inline ReferenceVTable *ReferenceMethods(TESObjectREFR *ref) {
    return *reinterpret_cast<ReferenceVTable **>(ref);
}
struct MainState {
    char runtimeData[0x360];
    unsigned flags;
    bool TestBit(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};
struct UIState {
    char menuData[0x1e0];
    unsigned numPausesGame;
};
extern TESObjectREFR *TESObjectREFR_pPlayerRefr;
extern IOManager *pIOManager_2;
extern UIState *BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern MainState *pSaveLoadGame;
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

class QueuedFile {
public:
    virtual ~QueuedFile();
    virtual void GetDescription();
    virtual void Run();
    virtual void Finish();
    virtual void Cancel();
    virtual void Process();
    virtual void PostProcess();
    virtual void SetPriority(IO_TASK_PRIORITY);
    char taskState[7];
    unsigned char priority;
    char queueState[0x20];
    long refCount;
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount() {
        long remaining = _InterlockedDecrement(&refCount);
        if (!remaining)
            delete this;
    }
    // Allocation can return null, in which case construction is skipped.
    static void *operator new(size_t size) throw() { return operator_new(size); }
};
class QueuedReference : public QueuedFile {
    char referenceData[0x2f0];
};
class QueuedTree : public QueuedReference {};
class QueuedHead;
class QueuedCharacter : public QueuedReference {
    QueuedHead* characterData;
};
class QueuedPlayer : public QueuedCharacter {
    void *playerData;

public:
    QueuedPlayer(IO_TASK_PRIORITY);
};
// The constructor receives a pointer to a separate handle copy in the second argument.
extern QueuedReference *QueuedReference_ctor(void *, Handle *, IO_TASK_PRIORITY);
static inline QueuedReference *CreateQueuedReference(const Handle &key, const IO_TASK_PRIORITY &priority) {
    void *storage = operator_new(sizeof(QueuedReference));
    if (!storage)
        return 0;
    Handle copy = key;
    return QueuedReference_ctor(storage, &copy, priority);
}
// The constructor receives a pointer to a separate handle copy in the second argument.
extern QueuedTree *QueuedTree_ctor(void *, Handle *, IO_TASK_PRIORITY);
static inline QueuedTree *CreateQueuedTree(const Handle &key, const IO_TASK_PRIORITY &priority) {
    void *storage = operator_new(sizeof(QueuedTree));
    if (!storage)
        return 0;
    Handle copy = key;
    return QueuedTree_ctor(storage, &copy, priority);
}
// The constructor receives a pointer to a separate handle copy in the second argument.
extern QueuedCharacter *QueuedCharacter_ctor(void *, Handle *, IO_TASK_PRIORITY);
static inline QueuedCharacter *CreateQueuedCharacter(const Handle &key, const IO_TASK_PRIORITY &priority) {
    void *storage = operator_new(sizeof(QueuedCharacter));
    if (!storage)
        return 0;
    Handle copy = key;
    return QueuedCharacter_ctor(storage, &copy, priority);
}
extern bool TESObjectCELL_IsCombinedObjectRef(TESObjectCELL const *self, class TESObjectREFR const &arRef);
extern void TESObjectREFR_AdjustQueuePriority(TESObjectREFR *self, IO_TASK_PRIORITY &aerPriority);
extern void BSCRC32_GenerateCRC_2(unsigned int &aiCRC, unsigned int auiData, unsigned int aInitialValue);
struct QueueTable;
struct QueueEntry;
typedef NiPointer<QueuedReference> QueuedPointer;
extern bool BSTScatterTableKernel_SetAt_ModelLoader(QueueTable *, QueueEntry *, unsigned, const Handle &, const QueuedPointer &,
                          NoOpPreviousValueFunctor &);
extern void BSTScatterTableBase_Rehash_QueuedReference(void *self);
extern unsigned int IOManager_GetThreadID(IOManager const *self);
extern void QueuedFile_QueueMe(QueuedFile *self);
extern void TESObjectCELL_IncQueuedRefCount(TESObjectCELL *self);
extern bool TESObjectREFR_Is3DCritical(TESObjectREFR const *self);
extern void TESObjectCELL_IncCriticalQueuedRefCount(TESObjectCELL *self);
extern bool TESObjectREFR_GetVisibleDistant(TESObjectREFR const *self);
extern void TESObjectCELL_IncQueuedDistantRefCount(TESObjectCELL *self, class TESObjectREFR *apRef);
struct WriteLock {
    BSReadWriteLock *lock;
    WriteLock(BSReadWriteLock &l) : lock(&l) { lock->LockForWrite(); }
    ~WriteLock() {
        if (lock)
            lock->UnlockWrite();
    }
};
struct QueueEntry {
    Handle key;
    QueuedPointer value;
    QueueEntry *next;
    QueueEntry(QueueEntry *chain, const Handle &aKey, const QueuedPointer &aValue)
        : key(aKey), value(aValue), next(chain) {}
};
struct QueueTable {
    unsigned flags, capacity, freeCount, lastFree;
    QueueEntry *sentinel;
    void *allocator;
    QueueEntry *entries;
    __forceinline QueueEntry *Find(const Handle &key) {
        unsigned hash;
        BSCRC32_GenerateCRC_2(hash, key.iBits, 0);
        QueueEntry *match = 0;
        if (entries) {
            QueueEntry *entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.iBits == key.iBits) {
                        match = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return match;
    }
    __forceinline bool GetAt(const Handle &key, QueuedPointer &value) {
        QueueEntry *entry = Find(key);
        bool found = entry != 0;
        if (found)
            value = entry->value;
        return found;
    }
    __forceinline void SetAt(const Handle &key, const QueuedPointer &value) {
        unsigned hash;
        BSCRC32_GenerateCRC_2(hash, key.iBits, 0);
        unsigned hashValue = hash;
        NoOpPreviousValueFunctor handler;
        while (!BSTScatterTableKernel_SetAt_ModelLoader(this, entries, hashValue, key, value, handler))
            BSTScatterTableBase_Rehash_QueuedReference(this);
    }
};
extern QueueEntry *BSTScatterTableKernel_GetNewEntry_QueuedReference(QueueTable *, QueueEntry *);

// SetAt receives the table kernel as its first argument and the value handler last.
// @f4-second-body 0x1400e8d80
bool BSTScatterTableKernel_SetAt_ModelLoader(QueueTable *self, QueueEntry *apTable, unsigned auiHashValue, const Handle &aKey,
                   const QueuedPointer &aValue, NoOpPreviousValueFunctor &arPreviousValueHandler) {
    bool inserted = false;
    if (apTable) {

        QueueEntry *target = &apTable[auiHashValue & (self->capacity - 1)];
        if (!target->next) {
            new (target) QueueEntry(self->sentinel, aKey, aValue);
            --self->freeCount;
            inserted = true;
        } else {
            QueueEntry *entry = target;
            do {
                if (entry->key.iBits == aKey.iBits) {
                    entry->value = aValue;
                    inserted = true;
                    break;
                }
                entry = entry->next;
            } while (entry != self->sentinel);
            if (!inserted) {
                QueueEntry *fresh = BSTScatterTableKernel_GetNewEntry_QueuedReference(self, apTable);
                if (fresh) {
                    unsigned hash;
                    BSCRC32_GenerateCRC_2(hash, target->key.iBits, 0);
                    QueueEntry *home = &apTable[hash & (self->capacity - 1)];
                    if (target == home) {
                        new (fresh) QueueEntry(target->next, aKey, aValue);
                        target->next = fresh;
                    } else {
                        while (home->next != target)
                            home = home->next;
                        memcpy_s(fresh, sizeof(*fresh), target, sizeof(*target));
                        home->next = fresh;
                        new (target) QueueEntry(self->sentinel, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
struct QueueMap {
    void *mapState;
    QueueTable kernel;
};
class ModelLoader {
    void *singletonState;
    QueueMap QueuedReferences, DelayedQueue;
    BSReadWriteLock LockReferences;

public:
    void QueueReference(TESObjectREFR *, IO_TASK_PRIORITY, bool);
};

// src: PC_PDB_2019 0x1400e3d80
void ModelLoader::QueueReference(TESObjectREFR *apRef, IO_TASK_PRIORITY aePriority,
                                 bool abAllowQueueReferenceQueuing) {
    Handle ahRef;
    TESObjectREFR_GetHandle(apRef, &ahRef);
    if (pSaveLoadGame->TestBit(1) && !pSaveLoadGame->TestBit(3))
        return;
    if (ReferenceMethods(apRef)->IsProjectile(apRef))
        return;
    if (apRef->pParentCell)
        TESObjectCELL_IsCombinedObjectRef(apRef->pParentCell, *apRef);
    ReferenceMethods(apRef)->PreModelLoaderQueueing(apRef);
    TESObjectREFR_AdjustQueuePriority(apRef, aePriority);
    WriteLock guard(LockReferences);
    QueuedPointer spqueuedReference;
    if (QueuedReferences.kernel.GetAt(ahRef, spqueuedReference)) {
        if (spqueuedReference->priority != aePriority)
            spqueuedReference->SetPriority(aePriority);
    } else {
        MemoryContext queueContext(0x64);
        if (apRef == TESObjectREFR_pPlayerRefr) {
            MemoryContext playerContext(0x66);
            spqueuedReference = new QueuedPlayer(aePriority);
        } else {
            int formType = apRef->data.pObjectReference->cFormType;
            switch (formType) {
                case 0x28: {
                    MemoryContext treeContext(0x23);
                    spqueuedReference = CreateQueuedTree(ahRef, aePriority);
                    break;
                }
                case 0x2d: {
                    MemoryContext characterContext(0x65);
                    spqueuedReference = CreateQueuedCharacter(ahRef, aePriority);
                    break;
                }
                default:
                    spqueuedReference = CreateQueuedReference(ahRef, aePriority);
                    break;
            }
            QueuedReferences.kernel.SetAt(ahRef, spqueuedReference);
        }
        apRef->eModelState = 1;
        bool delay = false;
        if (abAllowQueueReferenceQueuing) {
            unsigned thread = GetCurrentThreadId();
            delay = (thread != IOManager_GetThreadID(pIOManager_2) || (apRef->cFormType == 0x41 ? apRef : 0)) &&
                    !(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->numPausesGame > 0);
        }
        if (delay)
            DelayedQueue.kernel.SetAt(ahRef, spqueuedReference);
        else
            QueuedFile_QueueMe(spqueuedReference);
        if (apRef->pParentCell) {
            TESObjectCELL_IncQueuedRefCount(apRef->pParentCell);
            if (TESObjectREFR_Is3DCritical(apRef))
                TESObjectCELL_IncCriticalQueuedRefCount(apRef->pParentCell);
            if (TESObjectREFR_GetVisibleDistant(apRef))
                TESObjectCELL_IncQueuedDistantRefCount(apRef->pParentCell, apRef);
        }
    }
}
