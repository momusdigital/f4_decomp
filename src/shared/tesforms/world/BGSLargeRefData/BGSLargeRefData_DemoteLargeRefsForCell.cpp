#include "BSPointerHandle.h"
#include "BSTArray.h"
#include "TESObjectREFR.h"
#include "NiAVObject.h"
#include "shared/AlwaysMatchFunctor.h"
#include "types/TESObjectCELL.h"
#include "types/ExtraDataList.h"

// Set3D is the virtual call at slot 136, after the form and reference methods.
struct ReferenceVTable {
    void (*formAndReferenceMethods[136])();
    void (*Set3D)(TESObjectREFR *, NiAVObject *, bool);
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
// GetHandle receives the reference first and returns its caller-supplied handle buffer.
extern RefHandle *TESObjectREFR_GetHandle(TESObjectREFR *, RefHandle *);

class IOTask;
class IOManager {
  public:
    void CancelTask(IOTask *, void *);
};
class IOTask {
  public:
    virtual ~IOTask();
    char taskState[0x28];
    long refCount;
};
class QueuedPromoteLargeReferencesTask : public IOTask {};
class BGSDynamicPersistenceManager {
  public:
    bool DemoteReference(TESObjectREFR *, TESForm *, bool);
};
extern BGSDynamicPersistenceManager *BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager;
extern IOManager *pIOManager_2;
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned value) : previous(etMemContextS) { etMemContextS = value; }
    ~MemoryContext() { etMemContextS = previous; }
};
struct RefPromoteAutoLock;
extern void BGSDynamicPersistenceManager_RefPromoteAutoLock_ctor(RefPromoteAutoLock *);
extern void BGSDynamicPersistenceManager_RefPromoteAutoLock_dtor(RefPromoteAutoLock *);
struct RefPromoteAutoLock {
    bool locked;
    RefPromoteAutoLock() { BGSDynamicPersistenceManager_RefPromoteAutoLock_ctor(this); }
    ~RefPromoteAutoLock() { BGSDynamicPersistenceManager_RefPromoteAutoLock_dtor(this); }
};
extern TESForm *TESForm_GetFormByNumericID(unsigned);

namespace DeferredDeleter {
void Add(const RefHandle &);
}
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned, unsigned);
}

struct TaskPtr {
    QueuedPromoteLargeReferencesTask *ptr;
    TaskPtr() : ptr(0) {}
    ~TaskPtr() {
        if (ptr) {
            long n = _InterlockedDecrement(&ptr->refCount);
            if (!n)
                delete ptr;
        }
    }
    TaskPtr &operator=(const TaskPtr &rhs) {
        if (ptr != rhs.ptr) {
            if (ptr && !_InterlockedDecrement(&ptr->refCount))
                delete ptr;
            ptr = rhs.ptr;
            if (ptr)
                _InterlockedIncrement(&ptr->refCount);
        }
        return *this;
    }
};
struct RefPtr {
    TESObjectREFR *ptr;
    RefPtr(TESObjectREFR *value) : ptr(value) {
        if (ptr)
            ptr->IncRefCount();
    }
    ~RefPtr() {
        if (ptr)
            ptr->DecRefCount();
    }
    TESObjectREFR *operator->() const { return ptr; }
    operator TESObjectREFR *() const { return ptr; }
};
template <class Value> struct CellMap {
    struct Entry {
        unsigned key;
        Value value;
        Entry *next;
    };
    void *allocatorState;
    struct Kernel {
        unsigned flags, capacity, freeCount, lastFree;
        Entry *sentinel;
        void *allocator;
        Entry *entries;
        __forceinline Entry *Find(const unsigned &key) {
            unsigned hash;
            BSCRC32::GenerateCRC(hash, key, 0);
            Entry *found = 0;
            if (entries) {
                Entry *entry = entries + (hash & (capacity - 1));
                if (entry && entry->next) {
                    do {
                        if (entry->key == key) {
                            found = entry;
                            break;
                        }
                        entry = entry->next;
                    } while (entry && entry != sentinel);
                }
            }
            return found;
        }
    } kernel;
    __forceinline bool GetAt(unsigned key, Value &value) {
        Entry *found = kernel.Find(key);
        bool exists = found != 0;
        if (exists)
            value = found->value;
        return exists;
    }
};
// ConditionalRemoveAt takes the task table, the hash and a reference to the cell key.
extern bool BSTScatterTableKernel_ConditionalRemoveAt_QueuedPromoteLargeReferencesTask(CellMap<TaskPtr>::Kernel *, CellMap<TaskPtr>::Entry *, unsigned, const unsigned &,
                          AlwaysMatchFunctor &);
static __forceinline void RemoveTask(CellMap<TaskPtr>::Kernel &kernel, const unsigned &key) {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, key, 0);
    AlwaysMatchFunctor match;
    BSTScatterTableKernel_ConditionalRemoveAt_QueuedPromoteLargeReferencesTask(&kernel, kernel.entries, hash, key, match);
}
class BGSLargeRefData {
  public:
    struct REF_CELL_DATA {
        unsigned uiRefID, uiParentCellKey;
    };
    struct OverlapArray : BSTArrayHeapAllocator, BSTArrayBase {};
    CellMap<OverlapArray *> CellOverlappingRefMap;
    CellMap<TaskPtr> CellPromoteTaskMap;
    void DemoteLargeRefsForCell(TESObjectCELL *);
};
inline bool HasFormFlag(const TESForm *form, unsigned bit) { return (form->iFormFlags >> bit) & 1; }

// src: PC_PDB_2019 0x140375800
void BGSLargeRefData::DemoteLargeRefsForCell(TESObjectCELL *apCell) {
    MemoryContext context(104);
    if (apCell) {
        int icellX, icellY;
        apCell->GetDataXandY(icellX, icellY);
        unsigned lookupKey =
            (static_cast<unsigned>(static_cast<short>(icellX)) << 16) | static_cast<unsigned short>(icellY);
        const unsigned uicellkey = lookupKey;
        TaskPtr task;
        if (CellPromoteTaskMap.GetAt(lookupKey, task) && task.ptr) {
            // Q14: Preserve the lookup key while removal takes the cell key by reference.
            lookupKey = uicellkey;
            RemoveTask(CellPromoteTaskMap.kernel, uicellkey);
            pIOManager_2->CancelTask(task.ptr, apCell);
        }
        OverlapArray *refs = 0;
        if (CellOverlappingRefMap.GetAt(lookupKey, refs) && refs) {
            RefPromoteAutoLock promoteautolock;
            const unsigned count = refs->size;
            for (unsigned i = 0; i < count; ++i) {
                TESForm *form = TESForm_GetFormByNumericID(static_cast<REF_CELL_DATA *>(refs->data)[i].uiRefID);
                RefPtr ref = form ? form->IsReference() : 0;
                if (!ref)
                    continue;

                if (!HasFormFlag(ref, 21)) {
                    if (BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager->DemoteReference(ref, apCell, false)) {
                        if (ref->pParentCell && HasFormFlag(ref->pParentCell, 13)) {
                            const ReferenceVTable *methods =
                                *reinterpret_cast<const ReferenceVTable *const *>(ref.ptr);
                            methods->Set3D(ref, 0, true);
                            ref->pParentCell->RemoveReference(ref);
                            RefHandle handle;
                            DeferredDeleter::Add(*TESObjectREFR_GetHandle(ref, &handle));
                        }
                    } else
                        ref->spExtraList.pPtr->RemoveLargeRefOwnerCell(apCell);
                }
            }
        }
    }
}
