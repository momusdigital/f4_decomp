// Functions of bsmain/BSModelDB in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include <new>
#include "BSFixedString.h"
#include "BSNonReentrantSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSTSmallArrayHeapAllocator_48.h"
#include <string.h>
#include "shared/BSTAtomicValue.h"
#include "NiPointer.h"
#include "types/NiNode.h"

// @f4 0x141c8df60  bsmain/BSModelDB.cpp:420
namespace ns_BSModelDB_Demand_BSResource {
// Layouts: PC_PDB_2019 class facts (credit mathisto), names and offsets as the PDB gives them.

// the thread's memory-context word (.tls offset 0x9c0); the symbol map has no name for it
extern __declspec(thread) uint32_t etMemContextS;

// sets the thread's memory context for a scope and puts the old one back at exit
struct MemoryContextScope {   // src: reasoned (save/set/restore of the context word)
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;   // src: reasoned
};


class NiNode;

namespace BSResource {
    class Location;
    struct DAP;
    enum ErrorCode {};
    class Stream;

    struct FileID {
        unsigned int uiFile;   // 0x0
        unsigned int uiExt;    // 0x4
    };
    struct ID : public FileID {
        unsigned int uiDir;    // 0x8
        ID(const char* apNameText);   // src: map (exe symbol name)
    };

    template <class S, class C>
    class Entry;

    struct EntryDBBaseUtil {
        Location* pRootLocation;           // 0x0
        unsigned int ResourcePriorityBase; // 0x8
        bool bAllowDeadLoadSkipping;       // 0xc
    };

    template <class Traits, class DB>
    struct EntryDBTraits {
        struct CArgs {
            typename Traits::ArgsType UserArgs;   // 0x00
            BSFixedString NameText;               // 0x10
        };
    };

    template <class Traits> class EntryDB;

    template <class E>
    class EntryQueue {
    public:
        BSNonReentrantSpinLock Lock;   // 0x00
        E* pHead;                      // 0x08
        E** ppTail;                    // 0x10
    };

    template <class E, unsigned int N>
    class EntryBucketQueue {
    public:
        EntryQueue<E> Buckets[N];      // 0x00
        volatile unsigned int uiStep;  // src: PC_PDB_2019 EntryBucketQueue::uiStep volatile
    };

    class IEntryDB {
    public:
        class PostFlushNotify {
        public:
            virtual ~PostFlushNotify();
            unsigned int State;           // 0x08
            PostFlushNotify* pNext;       // 0x10
        };
        virtual ~IEntryDB();
        EntryBucketQueue<PostFlushNotify, 8> PostFlushNotifyQueue;   // 0x08
    };

    template <class S, class C, class P, unsigned int N>
    struct EntryCacheTraits;

    template <class T>
    class REntryCache;

    template <class S, class C, class P, unsigned int N>
    class __declspec(align(128)) REntryCache<EntryCacheTraits<S, C, P, N> > {
    public:
        BSTAtomicValue<unsigned int> Ctrl;   // PDB: BSTAtomicValue<unsigned int volatile>   // 0x00
        Entry<S, C>** ppTable;                        // 0x08
        unsigned int TableSize;                       // 0x10
        unsigned int TombstoneCount;                  // 0x14
        unsigned int Active;                          // 0x18
        unsigned int MaxActive;                       // 0x1c
        unsigned int Misses;                          // 0x20
    };

    template <class E, class DB>
    class RHandleType;

    template <class H, unsigned int N>
    struct StreamerTraits;

    template <class E, class DB, unsigned int N>
    struct StreamerTraits<RHandleType<E, DB>, N> {
        struct __declspec(align(64)) StreamRequest {
            unsigned __int64 KeyHigh;        // 0x00
            unsigned __int64 KeyLow;         // 0x08
            StreamRequest* pLeft;            // 0x10
            StreamRequest* pRight;           // 0x18
            StreamRequest** ppRoot;          // 0x20
            unsigned __int64 ParentAndBlack; // 0x28
            StreamRequest** ppTableSlot;     // 0x30
            E* pEntry;                       // 0x38
        };
    };
}

namespace BSTLocklessQueue {
    template <class T, unsigned int N, unsigned int F>
    struct PtrMultiProdCons {
        T* QueueA[N];
        __declspec(align(128)) volatile unsigned int uiQueueStart;
        __declspec(align(128)) volatile unsigned int uiQueueFetched;
        __declspec(align(128)) volatile unsigned int uiQueueEnd;
        __declspec(align(128)) volatile unsigned int uiQueueAlloced;
    };

    template <class Q, class T, unsigned int N, unsigned int F>
    struct ObjQueueBase {
        T ObjectA[N];
        Q Queued;
        Q Free;
    };

    template <class T, unsigned int N, unsigned int F>
    struct ObjMultiProdCons : public ObjQueueBase<PtrMultiProdCons<T, N * 2, F>, T, N, F> {};
}

namespace BSResource {
    template <class H, unsigned int N>
    class Streamer;

    template <class S, class C, class DB, unsigned int N>
    class Streamer<RHandleType<Entry<S, C>, DB>, N> {
    public:
        typedef typename StreamerTraits<RHandleType<Entry<S, C>, DB>, N>::StreamRequest StreamRequest;
        StreamRequest* pTableA[N * 2];
        BSTLocklessQueue::ObjMultiProdCons<StreamRequest, N, 0> Queue;
        C CArgsA[N];
        BSNonReentrantSpinLock SchedProtect;
        StreamRequest RescheduleSearchRequest;
        BSTAtomicValue<unsigned int> IDGen;
        StreamRequest* pRoot;
        StreamRequest* pLowest;
        StreamRequest* pTombstone;
        unsigned int TableActive;
    };

    template <class Traits>
    struct EntryDBBase;
}

enum ENUM_LOD_MULT {};

namespace BSModelDB {
    // src: PC_PDB_2019 BSModelDB::DBTraits
    struct DBTraits {
        // src: PC_PDB_2019 BSModelDB::DBTraits::ArgsType
        struct ArgsType {
            ENUM_LOD_MULT eLODFadeMult;   // 0x0
            unsigned int uiLoadLevel;     // 0x4
            bool bPrepareAfterLoad : 1;   // 0x8
            bool bFaceGenModel : 1;
            bool bUseErrorMarker : 1;
            bool bPerformProcess : 1;
            bool bCreateFadeNode : 1;
            bool bLoadTextures : 1;
        };
    };
    BSResource::ErrorCode Demand(const char* apNameText, BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>, BSResource::EntryDB<DBTraits> >& arResult, const DBTraits::ArgsType& arArgs);
}

namespace BSResource {
    // src: PC_PDB_2019 EntryDBBase<EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> > >
    template <>
    struct EntryDBBase<EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> > >
        : public EntryDBBaseUtil, public BSModelDB::DBTraits {
        typedef EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> >::CArgs CArgs;
        typedef Entry<NiPointer<NiNode>, CArgs> EntryType;
        REntryCache<EntryCacheTraits<NiPointer<NiNode>, CArgs, DAP, 64> > ECache;                   // 0x80
        Streamer<RHandleType<EntryType, EntryDB<BSModelDB::DBTraits> >, 4096> EStreamer;             // 0x100
        EntryBucketQueue<EntryType, 512> ReleaseQueue;                                              // 0x88600
    private:
        friend class EntryDB<BSModelDB::DBTraits>;
        friend ErrorCode BSModelDB::Demand(const char* apNameText, RHandleType<EntryType, EntryDB<BSModelDB::DBTraits> >& arResult, const BSModelDB::DBTraits::ArgsType& arArgs);
        ErrorCode Demand(const char* apNameText, const ID& arID, RHandleType<EntryType, EntryDB<BSModelDB::DBTraits> >& arResult, bool abForceReload, const BSModelDB::DBTraits::ArgsType& arArgs);   // src: map (exe symbol name); parameter names src: reasoned
    };

    // src: PC_PDB_2019 EntryDB<BSModelDB::DBTraits> (first two bases; the singleton base after them is not used here)
    template <>
    class EntryDB<BSModelDB::DBTraits>
        : public IEntryDB, public EntryDBBase<EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> > > {
    public:
        typedef EntryDBBase<EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> > > Base;
        // the kept copy is 0x141c90e60: the name's ID, then the base's Demand
        // NOT QUEUEABLE: __forceinline only because VS2012 /O2 will not inline this wrapper in a one-file build
        __forceinline ErrorCode Demand(const char* apNameText, RHandleType<Base::EntryType, EntryDB<BSModelDB::DBTraits> >& arResult, bool abForceReload, const BSModelDB::DBTraits::ArgsType& arArgs)
        {
            return Base::Demand(apNameText, ID(apNameText), arResult, abForceReload, arArgs);
        }

    };

    const char* PrepareName(char* apBuffer, unsigned int auiSize, const char* apNameText, const char* apPrefix);   // src: map (exe symbol name); parameter names src: reasoned
}

extern BSResource::EntryDB<BSModelDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSModelDB;   // the model database instance
inline BSResource::EntryDB<BSModelDB::DBTraits>* QModelDB() { return BSTSingletonSDMBase_pinstanceS_BSModelDB; }   // src: reasoned (singleton accessor)
extern bool BSModelDB_bCreateIfNotExist;   // src: reasoned (switch: pass the name and force a reload)

namespace BSModelDB {
    typedef BSResource::EntryDBBase<BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> > >::EntryType EntryType;   // src: reasoned
    typedef BSResource::RHandleType<EntryType, BSResource::EntryDB<DBTraits> > HandleType;   // src: reasoned

    // src: PC_PDB_2019 (BSModelDB::NameContext; constructor 0x141c8d6b0, empty destructor 0x141c8d6f0); member names reasoned
    class NameContext {
    public:
        NameContext(const char* apNameText) { pName = BSResource::PrepareName(acBuffer, sizeof(acBuffer), apNameText, "meshes\\"); }
        ~NameContext() {}

        char acBuffer[260];      // 0x000
        const char* pName;       // 0x108
    };

    void Prepare(HandleType& arHandle, const DBTraits::ArgsType& arArgs);   // src: map (exe symbol name); parameter names src: reasoned

    // src: PC_PDB_2019 0x141c8df60
    BSResource::ErrorCode Demand(const char* apNameText, HandleType& arResult, const DBTraits::ArgsType& arArgs)
    {
        MemoryContextScope kContext(0x10);
        BSResource::ErrorCode eError = BSResource::ErrorCode(1);
        if (apNameText && *apNameText) {
            NameContext ctx(apNameText);
            BSResource::ID id(ctx.pName);
            bool bForce = BSModelDB_bCreateIfNotExist;
            if (bForce)
                eError = QModelDB()->Demand(ctx.pName, arResult, bForce, arArgs);

            else
                eError = QModelDB()->Base::Demand(0, id, arResult, false, arArgs);
            if (eError == 0)
                Prepare(arResult, arArgs);
        }
        return eError;
    }
}
}   // namespace ns_BSModelDB_Demand_BSResource

// @f4 0x141c8e250  bsmain/BSModelDB.cpp:506
namespace ns_BSModelDB_FindModel {



namespace BSModelDB {
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase;

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    template <class T, class A> class Entry {
    public:
        uint64_t unk0;
        uint64_t unk8;
        uint64_t unk10;
        uint64_t unk18;
        T data;
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* pHead;
        void* pTail;
        uint32_t uiCount;
        void Push(T* apEntry);
    };

    template <class T, class DB> class RHandleType {
    public:
        RHandleType() : pEntry(0) {}
        ~RHandleType();
        T* pEntry;
    };
}

typedef BSResource::EntryDB<BSModelDB::DBTraits> ModelDB;
typedef BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, ModelDB>::CArgs> ModelEntry;
typedef BSResource::RHandleType<ModelEntry, ModelDB> ModelHandle;

namespace BSResource {
    template <> class EntryDB<BSModelDB::DBTraits> {
    public:
        uint8_t unk000[0x88700];
        EntryQueue<ModelEntry> aQueues[512];
        uint32_t uiQueueIndex;
    };
}

extern "C" ModelDB* BSTSingletonSDMBase_pinstanceS_BSModelDB;

template <>
inline ModelHandle::~RHandleType() {
    if (pEntry) {
        ModelDB* pDB = BSTSingletonSDMBase_pinstanceS_BSModelDB;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction((BSResource::EntryBase*)pEntry)) {
            // The ring slot before the current one; kept as add/and like the shipped code.
            const uint64_t& ruiPrev = pDB->uiQueueIndex + 511;
            pDB->aQueues[ruiPrev & 511].Push(pEntry);
        }
    }
}

namespace BSModelDB {
    bool GetCached(const char* apNameText, ModelHandle& arHandle);
    bool FindModel(const char* apNameText, NiPointer<NiNode>& arResult);
}

// src: PC_PDB_2019 0x141c8e250
bool BSModelDB::FindModel(const char* apNameText, NiPointer<NiNode>& arResult) {
    ModelHandle handle;
    bool bFound = GetCached(apNameText, handle);
    if (bFound)
        arResult = handle.pEntry->data;
    return bFound;
}
}   // namespace ns_BSModelDB_FindModel

// @f4 0x141c8e510  bsmain/BSModelDB.cpp:545
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BSModelDB_QueuedHandles_AddRequest {
#define BSFIXEDSTRING_SPECIAL_MEMBERS
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
struct BSSafeSleep {
  unsigned attempts;
  BSSafeSleep() : attempts(0) {}
  void wait() {
    if (attempts < 10000) {
      ++attempts;
      Sleep(0);
    } else
      Sleep(1);
  }
};

namespace BSResource {
enum ErrorCode { Success, NotFound, Busy = 6 };
enum RequestAction { NoAction, Load };
struct ID {
  unsigned uiFile, uiExt, uiDir;
  ID(const char *name);
  unsigned __int64 fileKey() const {
    return (static_cast<unsigned __int64>(uiExt) << 32) | uiFile;
  }
  bool operator==(const ID &other) const {
    return (fileKey() == other.fileKey()) & (uiDir == other.uiDir);
  }
};
struct EntryBase {
  ID id;
  BSTAtomicValue<volatile long> Ctrl;
};
struct Cursor;
} // namespace BSResource
namespace BSModelDB {
struct DBTraits {
  struct ArgsType {
    int eLODFadeMult;
    unsigned uiLoadLevel;
    unsigned char flags;
    void *spOwner;
  };
};
} // namespace BSModelDB
using namespace BSResource;
using BSModelDB::DBTraits;
struct EntryQueue {
  unsigned long long lock;
  EntryBase *head;
  EntryBase **tail;
};
extern void BSResource_EntryQueue_Push_NiNode(EntryQueue *, EntryBase *);
extern EntryBase BSResource_REntryCache_deadbeef_NiNode;
struct Cache {
  BSTAtomicValue<volatile long> Ctrl;
  EntryBase **ppTable;
  unsigned TableSize;
  __forceinline void AcquireReadCtrl(BSSafeSleep &arSleeper) {
    auto &lock = Ctrl;
    long prior = lock.value & 0x7fffffffu;
    long observed = lock.compareExchange(prior, prior + 1u);
    while (observed != prior) {
      if (observed < 0) {
        arSleeper.wait();
        prior = lock.value;
      } else
        prior = observed;
      prior &= 0x7fffffffu;
      observed = lock.compareExchange(prior, prior + 1u);
    }
  }

  __forceinline EntryBase **findSlot(const ID &id) {
    EntryBase **result = 0;
    unsigned mask = TableSize - 1, i = id.uiFile & mask, left = TableSize;
    do {
      EntryBase **slot = ppTable + i;
      if (!*slot) {
        if (!result)
          result = slot;
        left = 1;
      } else if (*slot == &BSResource_REntryCache_deadbeef_NiNode) {
        if (!result)
          result = slot;
        i = (i * 5 + 1) & mask;
      } else if ((*slot)->id == id) {
        result = slot;
        left = 1;
      } else
        i = (i * 5 + 1) & mask;
    } while (--left);
    return result;
  }
  __forceinline EntryBase *find(const ID &id) {
    BSSafeSleep sleep;
    AcquireReadCtrl(sleep);
    EntryBase *e = 0;
    EntryBase **slot = findSlot(id);
    EntryBase *old = slot ? *slot : 0;
    if (old && old != &BSResource_REntryCache_deadbeef_NiNode && old->id == id) {
      old->Ctrl.increment();
      e = old;
      // Publish the entry reference before dropping the cache read lock.
      _mm_mfence();
    }
    Ctrl.decrement();
    return e;
  }
};
// The request sees the database base, with the cache following its utility.
struct EntryDBBase {
  char entryDB[0x80];
  Cache cache;
};
struct EntryDB {
  char database[0x100];
  EntryDBBase base;
  char cacheStorage[0x88700 - 0x180 - sizeof(Cache)];
  struct {
    EntryQueue queues[512];
    volatile unsigned step;
    void Push(EntryBase *e, unsigned delay) {
      delay += step;
      delay &= 511;
      BSResource_EntryQueue_Push_NiNode(&queues[delay], e);
    }
  } releaseQueue;
};
extern EntryDB *BSTSingletonSDMBase_pinstanceS_BSModelDB;
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryBase *);
struct Handle {
  EntryBase *entry;
  Handle() : entry(0) {}
  Handle(Handle &&other) : entry(other.entry) { other.entry = 0; }
  static void Release(EntryBase *entry) {
    if (entry) {
      EntryDB *db = BSTSingletonSDMBase_pinstanceS_BSModelDB;
      if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry))
        db->releaseQueue.Push(entry, 511);
    }
  }
  void reset(EntryBase *value) {
    if (entry != value) {
      EntryBase *old = entry;
      entry = value;
      Release(old);
    }
  }
  ~Handle() { Release(entry); }
};
struct HandleEntry {
  Handle handle;
  BSFixedString name;
  unsigned nextBusy;
  HandleEntry(Handle &&h, BSFixedString &&n)
      : handle(static_cast<Handle &&>(h)),
        name(static_cast<BSFixedString &&>(n)), nextBusy(~0u) {}
  HandleEntry(HandleEntry &&other)
      : handle(static_cast<Handle &&>(other.handle)),
        name(static_cast<BSFixedString &&>(other.name)),
        nextBusy(other.nextBusy) {
    other.nextBusy = ~0u;
  }
};
extern void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[], *BSTArrayBase_IAllocatorFunctor_vftable[];
struct HandleArray {
  // The high capacity bit selects the inline pair in the allocator buffer.
  struct Buffer {
    unsigned capacity;
    union {
      char local[48];
      HandleEntry *heap;
    } storage;
  };
  union {
    BSTSmallArrayHeapAllocator<48> allocator;
    Buffer buffer;
  };
  BSTArrayBase count;
  HandleEntry *data() {
    return buffer.capacity & 0x80000000
               ? reinterpret_cast<HandleEntry *>(buffer.storage.local)
               : buffer.storage.heap;
  }
  __forceinline unsigned append(HandleEntry &&entry) {
    struct SmallArrayFunctor {
      void **vtable;
      BSTSmallArrayHeapAllocator<48> *allocator;
    } f = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable, &allocator};
    unsigned i = count.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f),
        buffer.capacity & 0x7fffffff, sizeof(HandleEntry));
    f.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (data() + i) HandleEntry(static_cast<HandleEntry &&>(entry));
    return i;
  }
};
extern void BSResource_SDirectory2_HandlePolicy_ReleaseReader(Cursor *);
struct Reader {
  Cursor *cursor;
  ~Reader() { BSResource_SDirectory2_HandlePolicy_ReleaseReader(cursor); }
};
// The reader returns through a single cursor slot and releases it on scope
// exit.
extern Reader BSResource_SDirectory2_GetReader();
extern bool BSResource_SDirectory2_Exists(Cursor &, const ID &);
// The cache receives the address of a captured directory reader.
struct CursorInitializer {
  Reader &reader;
  explicit CursorInitializer(Reader &r) : reader(r) {}
};
extern EntryBase *BSResource_REntryCache_Acquire_lambda_5a6cca69(Cache *, const ID &, const CursorInitializer &);
// Both calls pass the embedded database first and the action occupies one word.
extern ErrorCode BSResource_EntryDBBaseUtil_RequestEntryAction(const EntryDBBase *, EntryBase *,
                               RequestAction &, unsigned);
extern ErrorCode BSResource_EntryDBBase_QueueToStreamer_BSModelDB(EntryDBBase *, const char *, EntryBase *,
                               unsigned, const DBTraits::ArgsType &);
extern const char str_meshes[];
extern const char *BSResource_PrepareName(char *, unsigned, const char *, const char *);
// The busy path passes the embedded handle array and a movable entry.
extern unsigned BSTArray_Add_BSModelDB_48(HandleArray *, HandleEntry &&);
extern void (*BSResource_IEntryDB_QRequestQueuedCB_instance)();
namespace BSModelDB {
class QueuedHandles {
  char taskHeader[15];
  unsigned char priority;
  char collection[0x78 - 16];
  unsigned uiBusyCount;
  int ePreviousPriority;
  bool bWarnOnError;
  HandleArray HandlesA;
  unsigned BusyList;
  static __forceinline ErrorCode request(EntryDBBase *db, const ID &aID,
                                         const DBTraits::ArgsType &arArgs,
                                         Handle &h, unsigned requestPriority) {
    ErrorCode result = NotFound;
    EntryBase *e = db->cache.find(aID);
    if (!e) {
      Reader reader = BSResource_SDirectory2_GetReader();
      if (BSResource_SDirectory2_Exists(*reader.cursor, aID))
        e = BSResource_REntryCache_Acquire_lambda_5a6cca69(&db->cache, aID, CursorInitializer(reader));
    }
    if (e) {
      RequestAction action = NoAction;
      result = BSResource_EntryDBBaseUtil_RequestEntryAction(db, e, action, requestPriority);
      h.reset(e);
      if (action == Load)
        result = BSResource_EntryDBBase_QueueToStreamer_BSModelDB(db, 0, e, requestPriority, arArgs);
      if (result == Busy)
        BSResource_IEntryDB_QRequestQueuedCB_instance();
    }
    return result;
  }
  __forceinline unsigned addHandle(Handle &h, BSFixedString &&name) {
    return HandlesA.append(HandleEntry(static_cast<Handle &&>(h),
                                       static_cast<BSFixedString &&>(name)));
  }
  __forceinline void addReady(Handle &h, BSFixedString &&name) {
    if (h.entry)
      addHandle(h, static_cast<BSFixedString &&>(name));
  }
  __forceinline void addBusy(Handle &h, BSFixedString &&name) {
    if (h.entry) {
      unsigned index = BSTArray_Add_BSModelDB_48(
          &HandlesA, HandleEntry(static_cast<Handle &&>(h),
                                 static_cast<BSFixedString &&>(name)));
      ++uiBusyCount;
      HandlesA.data()[index].nextBusy = BusyList;
      BusyList = index;
    }
  }

public:
  ErrorCode AddRequest(const char *apNameText,
                       const DBTraits::ArgsType &arArgs);
};
// src: PC_PDB_2019 0x141c8e510
ErrorCode QueuedHandles::AddRequest(const char *apNameText,
                                    const DBTraits::ArgsType &arArgs) {
  ErrorCode result = Success;
  if (apNameText && *apNameText) {
    struct NameContext {
      char buffer[260];
      const char *name;
    } ctx;
    ctx.name = BSResource_PrepareName(ctx.buffer, sizeof(ctx.buffer), apNameText,
                             str_meshes);
    ID id(ctx.name);
    Handle h;
    result = request(&BSTSingletonSDMBase_pinstanceS_BSModelDB->base, id, arArgs, h, priority);
    const size_t status = result;
    if (status == Success || result == Busy) {
      if (status != Success)
        addBusy(h, BSFixedString(ctx.name));
      else
        addReady(h, BSFixedString(ctx.name));
    }
  }
  return result;
}
} // namespace BSModelDB
}   // namespace ns_BSModelDB_QueuedHandles_AddRequest
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x141c8f390  bsresource/BSResourceEntryDB.h:1156
namespace ns_BSResource_EntryDBBase_CachedForEach_BSModelDB_OutputModelInfoFunctor {
namespace BSResource {
    struct EntryBase {
        char opaque[0x20];
    };

    class EntryDBBaseUtil {
    public:
        static bool ReleaseEntryAction(EntryBase* entry);
    };
}

class NiNode;


namespace BSModelDB {
    struct DBTraits;

    // The model-info output functor of the model database's report.  Reasoned type.
    struct OutputModelInfoFunctor;
}

namespace BSResource {
    template <class Traits>
    class EntryDB;

    template <class Traits, class Database>
    struct EntryDBTraits {
        struct CArgs;
    };

    template <class T, class Args>
    class Entry : public EntryBase {
    };

    template <class T>
    class EntryQueue {
    public:
        void Push(T* entry);

        uint32_t lock;
        T* head;
        T** tail;
    };
}

typedef BSResource::EntryDB<BSModelDB::DBTraits> ModelDB;
typedef BSResource::EntryDBTraits<BSModelDB::DBTraits, ModelDB> ModelDBTraits;
typedef BSResource::Entry<NiPointer<NiNode>, ModelDBTraits::CArgs> ModelEntry;

namespace BSResource {
    template <>
    class EntryDB<BSModelDB::DBTraits> {
    public:
        EntryQueue<ModelEntry>& GetQueue(unsigned int index) { return releaseQueues[index & 511]; }

        void Release(ModelEntry* entry)
        {
            if (EntryDBBaseUtil::ReleaseEntryAction(entry)) {
                GetQueue(releaseIndex + 511).Push(entry);
            }
        }

        char prefix[0x88700];
        EntryQueue<ModelEntry> releaseQueues[512];
        volatile unsigned int releaseIndex;
    };
}

extern ModelDB* BSTSingletonSDMBase_pinstanceS_BSModelDB;   // EntryDB<BSModelDB::DBTraits>::pinstanceS

// A handle to a model entry; releasing it returns the entry to the database.
struct ModelHandle {
    ModelHandle() : entry(nullptr) {}
    ~ModelHandle()
    {
        if (entry) {
            BSTSingletonSDMBase_pinstanceS_BSModelDB->Release(entry);
        }
    }

    ModelEntry* entry;
};

// The visitor handed to the entry cache: the functor and the handle it may fill.
struct CachedForEachVisitor {
    BSModelDB::OutputModelInfoFunctor& rFunctor;
    ModelHandle& rHandle;
};

// BSResource::REntryCache<...>::ForEach<lambda> (bound in the shared symbol map)
void BSResource_REntryCache_ForEach_lambda_bfaa8ed0(void* cache, CachedForEachVisitor& visitor);

namespace BSResource {
    template <class Traits>
    class EntryDBBase {
    public:
        template <class Functor>
        void CachedForEach(Functor& aFunctor);

        uint8_t unk000[0x80];
        uint8_t ECache[0x80];
    };
}

// src: PC_PDB_2019 0x141c8f390
template <>
template <>
void BSResource::EntryDBBase<ModelDBTraits>::CachedForEach<BSModelDB::OutputModelInfoFunctor>(BSModelDB::OutputModelInfoFunctor& aFunctor)
{
    ModelHandle h;
    CachedForEachVisitor visitor = { aFunctor, h };
    BSResource_REntryCache_ForEach_lambda_bfaa8ed0(ECache, visitor);
}
}   // namespace ns_BSResource_EntryDBBase_CachedForEach_BSModelDB_OutputModelInfoFunctor

// @f4 0x141c900c0  bsresource/bsresourcestreamer.h:441
namespace ns_BSResource_Streamer_ctor_NiNode {


namespace BSModelDB {
    struct DBTraits {
        // 12 bytes: two dwords, then six one-bit flags (layout from the out-of-line CArgs constructors 0x140194bf0/0x140194c80)
        struct ArgsType {
            ArgsType()
                : uiFlags0(0), uiFlags1(0),
                  bFlag0(true), bFlag1(false), bFlag2(true), bFlag3(true), bFlag4(false), bFlag5(true) {}

            uint32_t uiFlags0;
            uint32_t uiFlags1;
            bool bFlag0 : 1;
            bool bFlag1 : 1;
            bool bFlag2 : 1;
            bool bFlag3 : 1;
            bool bFlag4 : 1;
            bool bFlag5 : 1;
        };
    };
}

namespace BSResource {
    template <class T> class EntryDB;

    template <class Traits, class DB>
    struct EntryDBTraits {
        struct CArgs : public Traits::ArgsType {
            BSFixedString Name;
        };
    };

    template <class T, class Args> class Entry;
    template <class E, class DB> class RHandleType;

    template <class HandleT, unsigned int N>
    struct StreamerTraits {
        __declspec(align(64)) struct StreamRequest {
            StreamRequest() : pLeft((StreamRequest*)-1), pRight((StreamRequest*)-1), pParent(0), pNext(0), pPrev(0), uiID(0), uiPriority(0), pArgs(0) {}

            StreamRequest* pLeft;
            StreamRequest* pRight;
            StreamRequest* pParent;
            StreamRequest* pNext;
            StreamRequest* pPrev;
            uint64_t uiID;
            uint64_t uiPriority;
            void* pArgs;
        };
    };
}

// The lockless queue of stream requests: its base constructor (0x141c8fe40) is out of line.
struct LockFreeEntryMap {
    LockFreeEntryMap();

    uint8_t aData[0x60400];
};

struct BSNonReentrantSpinLock {
    BSNonReentrantSpinLock() : uiLock(0) {}

    uint32_t uiLock;
};

template <class T>
struct BSTAtomicValue {
    BSTAtomicValue() : Value(0) {}

    T Value;
};

typedef BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> > ModelDBTraits;
typedef BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, ModelDBTraits::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > ModelHandle;
typedef BSResource::StreamerTraits<ModelHandle, 4096>::StreamRequest ModelStreamRequest;

extern ModelStreamRequest BSResource_Streamer_deadbeef_NiNode;  // the tombstone request ("deadbeef")

namespace BSResource {
    template <class HandleT, unsigned int N>
    class Streamer {
    public:
        typedef typename StreamerTraits<HandleT, N>::StreamRequest StreamRequest;

        Streamer();

        StreamRequest* pTableA[N * 2];
        LockFreeEntryMap Queue;
        ModelDBTraits::CArgs CArgsA[N];
        BSNonReentrantSpinLock SchedProtect;
        StreamRequest RescheduleSearchRequest;
        BSTAtomicValue<unsigned int> IDGen;
        StreamRequest* pRoot;
        StreamRequest* pLowest;
        StreamRequest* pTombstone;
        unsigned int TableActive;
    };

    // src: PC_PDB_2019 0x141c900c0
    template <>
    Streamer<ModelHandle, 4096>::Streamer()
        : pRoot(0), pLowest(0), pTombstone(&BSResource_Streamer_deadbeef_NiNode), TableActive(0)
    {
        RescheduleSearchRequest.pLeft = 0;
        RescheduleSearchRequest.pRight = 0;
        memset(pTableA, 0, sizeof(pTableA));
    }
}
}   // namespace ns_BSResource_Streamer_ctor_NiNode

// @f4 0x141c90f60  bsresource/BSResourceEntryDB.h:976
namespace ns_BSResource_EntryDBBase_EmptyLoadQueue_BSModelDB {

class NiNode;


namespace BSModelDB {
  struct DBTraits {
    struct ArgsType {
      struct Unk00 { void* p; };
      ArgsType() : pUnk00() { bUnk08_0 = 1; bUnk08_1 = 0; uiUnk08_2 = 3; bUnk08_4 = 0; bUnk08_5 = 1; }
      Unk00 pUnk00;
      uint8_t bUnk08_0 : 1;
      uint8_t bUnk08_1 : 1;
      uint8_t uiUnk08_2 : 2;
      uint8_t bUnk08_4 : 1;
      uint8_t bUnk08_5 : 1;
    };
  };
}

namespace BSResource {
  struct EntryBase;

  template <class D> class EntryDB;

  template <class D, class DB> struct EntryDBTraits;

  template <class T, class A> class Entry {
  public:
    typedef A ArgsType;
  };

  class EntryDBBaseUtil {
  public:
    enum TryFailAction { TFA_NONE, TFA_REQUEUE };
    static TryFailAction TryFailEntryAction(EntryBase* apEntry);
  };

  template <class T> class EntryQueue {
  public:
    void* pHead;
    void* pTail;
    uint32_t uiCount;
    void Push(T* apEntry);
  };

  template <class T, uint32_t N> class EntryBucketQueue {
  public:
    EntryQueue<T> Buckets[N];
    uint32_t uiStep;

    // Puts the entry in the bucket before the current step.
    void Push(T* apEntry) {
      const uint64_t& ruiPrev = uiStep + (N - 1);
      Buckets[ruiPrev & (N - 1)].Push(apEntry);
    }
  };

  template <class T, class DB> class RHandleType {
  public:
    typedef T EntryType;
    T* pEntry;
  };

  template <class H, int N> class Streamer {
  public:
    uint8_t unk000[0x88500];
    typename H::EntryType* PopBestRequest(typename H::EntryType::ArgsType& arArgs);
  };

  template <class Traits> class EntryDBBase;

  template <> struct EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> > {
    struct CArgs {
      CArgs() {}
      BSModelDB::DBTraits::ArgsType kArgs;
      BSFixedString strName;
    };
  };
}

typedef BSResource::EntryDB<BSModelDB::DBTraits> ThisDB;
typedef BSResource::EntryDBTraits<BSModelDB::DBTraits, ThisDB> ThisTraits;
typedef BSResource::Entry<NiPointer<NiNode>, ThisTraits::CArgs> ThisEntry;

namespace BSResource {
  template <> class EntryDBBase<ThisTraits> : public EntryDBBaseUtil, public BSModelDB::DBTraits {
  public:
    uint8_t unk1;
    uint8_t unk2;
    uint8_t unk3;
    uint32_t unk4;
    uint64_t unk8;
    uint64_t unk10;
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
    uint8_t ECache[0x80];
    Streamer<RHandleType<ThisEntry, ThisDB>, 4096> EStreamer;
    EntryBucketQueue<ThisEntry, 512> ReleaseQueue;

  protected:
    void EmptyLoadQueue();
  };
}

// src: PC_PDB_2019 0x141c90f60
void BSResource::EntryDBBase<ThisTraits>::EmptyLoadQueue() {
  ThisTraits::CArgs cargs;
  ThisEntry* pEntry;
  while ((pEntry = EStreamer.PopBestRequest(cargs)) != 0) {
    if (TryFailEntryAction((EntryBase*)pEntry) == TFA_REQUEUE)
      ReleaseQueue.Push(pEntry);
  }
}
}   // namespace ns_BSResource_EntryDBBase_EmptyLoadQueue_BSModelDB

// @f4 0x141c91120  bsresource/bsresourcestreamer.h:598
namespace ns_BSResource_Streamer_PopBestRequest_NiNode {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest* pLeft;
    StreamRequest* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest** ppSlot;
    Entry* pEntry;
};

struct LightLock {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock {
    LightLock* pLock;
    explicit AutoLightLock(LightLock& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct BSFixedString {
    const char* pData;
    BSFixedString& operator=(const BSFixedString& rhs);
};

struct CArgs {
    uint32_t f0;
    uint32_t f4;
    uint8_t b0 : 1;
    uint8_t b1 : 1;
    uint8_t b2 : 1;
    uint8_t b3 : 1;
    uint8_t b4 : 1;
    uint8_t b5 : 1;
    BSFixedString str;
    CArgs& operator=(const CArgs& rhs) {
        f0 = rhs.f0; f4 = rhs.f4;
        b0 = rhs.b0; b1 = rhs.b1; b2 = rhs.b2; b3 = rhs.b3; b4 = rhs.b4; b5 = rhs.b5;
        str = rhs.str;
        return *this;
    }
};

} // namespace BSResource

extern bool BSResource_Streamer_ConsumeToSchedule_NiNode(void* streamer, BSResource::StreamRequest** appDeadHead);
extern BSResource::StreamRequest* BSResource_Streamer_PruneHeadProcessed_NiNode(void* streamer, BSResource::StreamRequest** appDeadHead);
extern void* BSFixedString_operator_assign(void* dst, const void* src);
extern void BSTIntrusiveRBTree_Remove_NiNode(BSResource::StreamRequest* pReq);
extern void BSResource_Streamer_ReleaseRequestList_NiNode(void* streamer, BSResource::StreamRequest*& arpDeadHead);

inline BSResource::BSFixedString& BSResource::BSFixedString::operator=(const BSResource::BSFixedString& rhs) {
    BSFixedString_operator_assign(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer {
    uint8_t pad00[0x10000];
    StreamRequest aRequests[1];
    uint8_t padMid[0x603c0];
    CArgs aArgs[4096];
    LightLock kLock;
    uint8_t padLock[0x8c];
    StreamRequest* pBestNode;
    StreamRequest* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry* PopBestRequest(CArgs* apArgs);
};

// Pops the highest-priority stream request from the streamer queue.
// src: PC_PDB_2019 0x141c91120
Entry* Streamer::PopBestRequest(CArgs* arArgsResult) {
    Entry* pResult = 0;
    StreamRequest* pdead = 0;

    BSResource_Streamer_ConsumeToSchedule_NiNode(this, &pdead);
    do {
        {
            AutoLightLock guard(kLock);
            StreamRequest* pReq = BSResource_Streamer_PruneHeadProcessed_NiNode(this, &pdead);
            if (pReq) {
                pResult = pReq->pEntry;
                const CArgs& src = aArgs[(uint32_t)(pReq - aRequests)];
                arArgsResult->f0 = src.f0;
                arArgsResult->f4 = src.f4;
                arArgsResult->b0 = src.b0; arArgsResult->b1 = src.b1; arArgsResult->b2 = src.b2;
                arArgsResult->b3 = src.b3; arArgsResult->b4 = src.b4; arArgsResult->b5 = src.b5;
                arArgsResult->str = src.str;
                pReq->pEntry = 0;
                if (pReq == pBestNode) {
                    StreamRequest* right = pReq->pRight;
                    StreamRequest* cur = pReq;
                    StreamRequest* next = 0;
                    if (right) {
                        next = right;
                        while (next->pLeft) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest* parent = (StreamRequest*)(cur->uParent & ~uintptr_t(1));
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = (StreamRequest*)(parent->uParent & ~uintptr_t(1));
                            }
                        }
                    }
                    pBestNode = next;
                }
                BSTIntrusiveRBTree_Remove_NiNode(pReq);
                StreamRequest** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest* oldHead = pdead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pdead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && BSResource_Streamer_ConsumeToSchedule_NiNode(this, &pdead));

    BSResource_Streamer_ReleaseRequestList_NiNode(this, pdead);
    return pResult;
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_PopBestRequest_NiNode
