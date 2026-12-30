#include "TESForm.h"
#include "BSExtraData.h"
#include "BSReadWriteLock.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "NiPointer.h"
#include <intrin.h>
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "types/BaseExtraList.h"
#include "types/ExtraDataList.h"
#include "types/BSTObjectArenaScrapAlloc.h"

enum IO_TASK_PRIORITY {};
class QueuedFile {
  public:
    virtual ~QueuedFile();
    char taskLinks[0x28];
    volatile long iRefCount;
    char taskState[0x2c];
    void IncRefCount() { _InterlockedIncrement(&iRefCount); }
    void DecRefCount() {
        long remaining = _InterlockedDecrement(&iRefCount);
        if (!remaining)
            delete this;
    }
    void QueueMe();
};

struct ReadGuard {
    BSReadWriteLock *held;
    ReadGuard(BSReadWriteLock *lock) : held(lock) { held->LockForRead(); }
    ~ReadGuard() {
        if (held)
            held->UnlockRead();
    }
};
class ExtraCombinedRefs : public BSExtraData {
  public:
    struct RefMap {
        uint64_t allocator;
        uint64_t table[5];
    } CombinedRefIDMap;
};
class TESWorldSpace : public TESForm {};
class TESObjectCELL : public TESForm {
  public:
    char nameAndLocks[0x20];
    unsigned short sCellFlags;
    char state[6];
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    char cellData[0x78];
    TESWorldSpace *pWorldSpace;
    int GetDataX() const;
    int GetDataY() const;
};

namespace BSResource {
enum ErrorCode { Success, NotExist, Busy = 6, Unsupported = 8 };
struct FileID {
    unsigned uiFile, uiExt;
    FileID(unsigned, unsigned);
};
struct ID : FileID {
    unsigned uiDir;
    ID(unsigned file, unsigned dir) : FileID(file, 0), uiDir(dir) {}
};
struct EntryBase {
    ID NameID;
    volatile long Ctrl;
    unsigned state() const { return Ctrl & 0x70000000; }
};
struct EntryDBBaseUtil {
    static ErrorCode RequestUserCreateAction(EntryBase *);
    static bool ReleaseEntryAction(EntryBase *);
};
template <class T, class A> class Entry : public EntryBase {};
template <class Traits, class DB> struct EntryDBTraits {
    struct CArgs;
};
template <class T> class EntryQueue {
  public:
    T *pHead, **ppTail;
    uint64_t lock;
    void Push(T *);
};
template <class Traits> class EntryDB;
template <class T, class DB> class RHandleType {
  public:
    T *pEntry;
    // The load task takes a copy only after a successful entry acquisition.
    RHandleType(const RHandleType &rhs) {
        T *entry = rhs.pEntry;
        _InterlockedIncrement(&entry->Ctrl);
        pEntry = entry;
    }
    ~RHandleType() {
        if (pEntry) {
            DB *db = DB::Get();
            if (EntryDBBaseUtil::ReleaseEntryAction(pEntry))
                db->ReleaseQueueData.Push(pEntry, 127);
        }
    }
    RHandleType &operator=(T *);
    bool failed() const {
        if (!pEntry)
            return false;
        unsigned state = pEntry->state();
        return state == 0 || state == 0x50000000;
    }
    ErrorCode status() const {
        ErrorCode result = NotExist;
        if (pEntry) {
            unsigned state = pEntry->state();
            if (state != 0x50000000)
                result = state == 0x30000000 || state == 0x40000000 ? Success : Busy;
        }
        return result;
    }
};
}

template <class K, class V, class E, class Alloc, int Size, int Flags> class BSTBTreePolicy : public Alloc {
  public:
    struct Node {
        V keys[6];
        Node *children[7];
        unsigned count;
    };
    unsigned size, capacity;
    Node *root, *freeList;
    BSTBTreePolicy() : size(0), capacity(6), root(0), freeList(0) {
        Node *node = static_cast<Node *>(this->Allocate(Size));
        node->count = 0;
        node->children[0] = 0;
        root = node;
    }
    ~BSTBTreePolicy();
};
template <class T> class BSTScrapSet {
  public:
    struct Entry;
    BSTBTreePolicy<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> Map;
};
struct QueueModels {
    NiPointer<QueuedFile> *task;
    BSTScrapSet<TESBoundObject *> *queued;
    unsigned mode;
};
// The traversal takes the table subobject and the captured task, set and mode.
extern void BSTScatterTableBase_ForEachImpl_lambda_c1dcb444(const void *table, QueueModels &callback);

namespace BGSCombinedCellGeometryDB {
class Data;
struct DBTraits;
typedef BSResource::EntryDB<DBTraits> Database;
typedef BSResource::Entry<Data *, BSResource::EntryDBTraits<DBTraits, Database>::CArgs> CellEntry;
typedef BSResource::RHandleType<CellEntry, Database> Handle;
extern Database *BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB;
extern void BSResource_REntryCache_NoOpFunctor_Data(const CellEntry &);
// The cache receives the entry initializer by function reference.
extern CellEntry *BSResource_REntryCache_Acquire_BGSCombinedCellGeometryDB_Data(void *, const BSResource::ID &, void (&)(const CellEntry &));
}
namespace BSResource {
template <> class EntryDB<BGSCombinedCellGeometryDB::DBTraits> {
  public:
    char control[0x180];
    char cache[0x800];
    struct ReleaseQueue {
        EntryQueue<BGSCombinedCellGeometryDB::CellEntry> Buckets[128];
        volatile unsigned uiStep;
        void Push(BGSCombinedCellGeometryDB::CellEntry *entry, unsigned delay) {
            delay += uiStep;
            delay &= 127;
            Buckets[delay].Push(entry);
        }
    } ReleaseQueueData;
    static EntryDB *Get() { return BGSCombinedCellGeometryDB::BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB; }
};
}
namespace BGSCombinedCellGeometryDB {
class CDXInfoKey {
  public:
    uint64_t HighBits, LowBits;
    __forceinline CDXInfoKey(const TESObjectCELL *cell) : LowBits(0) {
        if (cell->sCellFlags & 1) {
            HighBits = (uint64_t(cell->GetFormID()) << 32) | 0x80;
        } else if (cell->pWorldSpace) {
            uint64_t key = cell->pWorldSpace->GetFormID();
            key <<= 12;
            key |= cell->GetDataX() & 0xfff;
            key <<= 12;
            key |= cell->GetDataY() & 0xfff;
            HighBits = key << 8;
        } else {
            HighBits = 0;
        }
    }
};
class LoadTask : public QueuedFile {
    char queuedHandlesAndData[0xe0];

  public:
    LoadTask(Handle &&, unsigned, const ExtraCombinedRefs *, IO_TASK_PRIORITY);
};
class CDX {
  public:
    bool BatchRequest(const CDXInfoKey &, IO_TASK_PRIORITY, LoadTask *);
};
extern CDX *BSTSingletonSDMBase_pinstanceS_CDX;

static __forceinline BSResource::ErrorCode request(Handle &arHandle, const BSResource::ID &id) {
    using namespace BSResource;
    ErrorCode result = Unsupported;
    CellEntry *entry = BSResource_REntryCache_Acquire_BGSCombinedCellGeometryDB_Data(Database::Get()->cache, id, BSResource_REntryCache_NoOpFunctor_Data);
    if (entry) {
        if (arHandle.pEntry == entry)
            arHandle = 0;
        result = EntryDBBaseUtil::RequestUserCreateAction(entry);
    }
    arHandle = entry;
    return result;
}

// src: PC_PDB_2019 0x14035d490
BSResource::ErrorCode UpdateRequest(Handle &arHandle, NiPointer<QueuedFile> &arspTask,
                                    const TESObjectCELL *apCell, IO_TASK_PRIORITY aePriority) {
    using namespace BSResource;
    ErrorCode result = arHandle.status();
    if (result == Success) {
        arspTask = nullptr;
    } else if (result == NotExist) {
        CDXInfoKey cellKey(apCell);
        const uint64_t bits = cellKey.HighBits;
        ExtraCombinedRefs *refs;
        {
            ExtraDataList *list = apCell->spExtraList.pPtr;
            BSReadWriteLock *lock = &list->ExtraRWLock;
            ReadGuard guard(lock);
            refs = static_cast<ExtraCombinedRefs *>(list->ExtraData.GetExtraData(0xc5));
        }
        if (refs) {
            ID id(unsigned(bits) & ~0x7fU, unsigned(bits >> 32));
            result = request(arHandle, id);
            if (result == NotExist) {
                arspTask = new LoadTask(Handle(arHandle), apCell->GetFormID(), refs, aePriority);
                QueuedFile *task = arspTask;
                if (!BSTSingletonSDMBase_pinstanceS_CDX->BatchRequest(cellKey, aePriority, static_cast<LoadTask *>(task))) {
                    BSTScrapSet<TESBoundObject *> queuedset;
                    QueueModels queueModels = {&arspTask, &queuedset, 2};
                    BSTScatterTableBase_ForEachImpl_lambda_c1dcb444(refs->CombinedRefIDMap.table, queueModels);
                }
                arspTask->QueueMe();
                if (arHandle.failed()) {
                    arHandle = 0;
                    arspTask = nullptr;
                } else {
                    result = Busy;
                }
            } else if (result == Success) {
                arspTask = nullptr;
            }
        } else {
            arHandle = 0;
            arspTask = nullptr;
        }
    }
    return result;
}
}
