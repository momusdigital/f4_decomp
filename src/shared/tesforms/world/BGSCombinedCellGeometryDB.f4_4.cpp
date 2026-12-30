// Functions of shared/tesforms/world/BGSCombinedCellGeometryDB in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSTSmallArrayHeapAllocator_48.h"
#include <intrin.h>
#include <new>
#include "shared/BSTAtomicValue.h"

// @f4 0x14035c540  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:704
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BGSCombinedCellGeometryDB_ModelDB_QueuedHandles_AddRequest_char {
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
// Only the ID and control word of a model entry are accessed here.
struct EntryBase {
  ID id;
  BSTAtomicValue<volatile long> Ctrl;
};

namespace SDirectory2 {
class Cursor;
}
using SDirectory2::Cursor;
} // namespace BSResource
namespace BSModelDB {
struct NameContext {
  char buffer[260];
  const char *name;
  NameContext(const char *);
  ~NameContext();
};
} // namespace BSModelDB
namespace BGSCombinedCellGeometryDB {
namespace ModelDB {
struct DBTraits {
  struct ArgsType {
    int eLODFadeMult;
    unsigned uiLoadLevel;
    unsigned char flags;
    void *spOwner;
  };
};
} // namespace ModelDB
} // namespace BGSCombinedCellGeometryDB
using namespace BSResource;
using BGSCombinedCellGeometryDB::ModelDB::DBTraits;
// The release queue advances by one 24-byte entry queue per step.
struct EntryQueue {
  char queue[24];
};
extern void BSResource_EntryQueue_Push_ModelDB(EntryQueue *, EntryBase *);
extern EntryBase BSResource_REntryCache_deadbeef_ModelDB;
struct Cache {
  BSTAtomicValue<volatile long> Ctrl;
  EntryBase **ppTable;
  unsigned TableSize;
  __forceinline void AcquireReadCtrl(BSSafeSleep &arSleeper) {
    unsigned prior = Ctrl.value & 0x7fffffffu;
    unsigned observed = Ctrl.compareExchange(prior, prior + 1);
    while (observed != prior) {
      if (observed & 0x80000000u) {
        arSleeper.wait();
        prior = Ctrl.value;
      } else
        prior = observed;
      prior &= 0x7fffffffu;
      observed = Ctrl.compareExchange(prior, prior + 1);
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
      } else if (*slot == &BSResource_REntryCache_deadbeef_ModelDB) {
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
    if (old && old != &BSResource_REntryCache_deadbeef_ModelDB && old->id == id) {
      old->Ctrl.increment();
      e = old;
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
  char cacheStorage[0x90700 - 0x100 - sizeof(EntryDBBase)];
  struct {
    EntryQueue queues[4];
    volatile unsigned step;
    void Push(EntryBase *e, unsigned delay) {
      delay += step;
      delay &= 3;
      BSResource_EntryQueue_Push_ModelDB(&queues[delay], e);
    }
  } releaseQueue;
};
extern EntryDB *BSTSingletonSDMBase_pinstanceS_ModelDB;
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryBase *);
struct Handle {
  EntryBase *entry;
  Handle() : entry(0) {}
  Handle(Handle &&other) : entry(other.entry) { other.entry = 0; }
  static void Release(EntryBase *entry) {
    if (entry) {
      EntryDB *db = BSTSingletonSDMBase_pinstanceS_ModelDB;
      if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry))
        db->releaseQueue.Push(entry, 3);
    }
  }
  ~Handle() { Release(entry); }
  void reset(EntryBase *value) {
    if (value != entry) {
      EntryBase *old = entry;
      entry = value;
      Release(old);
    }
  }
};
struct HandleEntry {
  Handle handle;
  BSFixedString name;
  unsigned NextBusy;
  HandleEntry(Handle &&h, BSFixedString &&n)
      : handle(static_cast<Handle &&>(h)),
        name(static_cast<BSFixedString &&>(n)), NextBusy(~0u) {}
  HandleEntry(HandleEntry &&other)
      : handle(static_cast<Handle &&>(other.handle)),
        name(static_cast<BSFixedString &&>(other.name)),
        NextBusy(other.NextBusy) {
    other.NextBusy = ~0u;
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
extern unsigned BSTArray_Add_BGSCombinedCellGeometryDB(HandleArray *, HandleEntry &&);
extern EntryBase *BSResource_REntryCache_Acquire_ModelDB_StorageType(Cache *, const ID &,
                                void (&)(const EntryBase &));
extern void BSResource_REntryCache_NoOpFunctor_ModelDB(const EntryBase &);

extern void BSResource_SDirectory2_HandlePolicy_ReleaseReader(Cursor *);
// The directory returns a reader handle containing a single cursor.
struct Reader {
  Cursor *cursor;
  ~Reader() { BSResource_SDirectory2_HandlePolicy_ReleaseReader(cursor); }
};
extern Reader BSResource_SDirectory2_GetReader();
extern bool BSResource_SDirectory2_Exists(Cursor &, const ID &);
// The initializer passed to the cache captures the reader by reference.
struct CursorInitializer {
  Reader &reader;
  explicit CursorInitializer(Reader &r) : reader(r) {}
};
extern EntryBase *BSResource_REntryCache_Acquire_lambda_34deed59(Cache *, const ID &, const CursorInitializer &);
enum RequestAction { NoAction, QueueToStreamer };
extern ErrorCode BSResource_EntryDBBaseUtil_RequestEntryAction(const EntryDBBase *, EntryBase *,
                               RequestAction &, unsigned);
extern ErrorCode BSResource_EntryDBBase_QueueToStreamer_BGSCombinedCellGeometryDB(EntryDBBase *, const char *, EntryBase *,
                               unsigned, const DBTraits::ArgsType &);
extern bool BSModelDB_RegisterErrorStream(const ID &);
extern void (*BSResource_IEntryDB_QRequestQueuedCB_instance)();
namespace BGSCombinedCellGeometryDB {
namespace ModelDB {
class ResourceCollection {
protected:
  char taskHeader[15];
  unsigned char priority;
  char collection[0x78 - 16];
  unsigned uiBusyCount;
  int ePreviousPriority;
  bool bWarnOnError;
  HandleArray HandlesA;
  unsigned BusyList;
};
class QueuedHandles : public ResourceCollection {
  static __forceinline ErrorCode request(EntryDBBase *db, const ID &aID,
                                         const DBTraits::ArgsType &arArgs,
                                         Handle &h, unsigned requestPriority,
                                         bool errorStream) {
    ErrorCode result = NotFound;
    EntryBase *e;
    if (errorStream)
      e = BSResource_REntryCache_Acquire_ModelDB_StorageType(&db->cache, aID, BSResource_REntryCache_NoOpFunctor_ModelDB);
    else {
      e = db->cache.find(aID);
      if (!e) {
        Reader reader = BSResource_SDirectory2_GetReader();
        if (BSResource_SDirectory2_Exists(*reader.cursor, aID)) {
          e = BSResource_REntryCache_Acquire_lambda_34deed59(&db->cache, aID, CursorInitializer(reader));
        }
      }
    }
    if (e) {
      if (h.entry == e && h.entry)
        h.reset(0);
      RequestAction action = NoAction;
      result = BSResource_EntryDBBaseUtil_RequestEntryAction(db, e, action, requestPriority);
      h.reset(e);
      if (action == QueueToStreamer)
        result = BSResource_EntryDBBase_QueueToStreamer_BGSCombinedCellGeometryDB(db, 0, e, requestPriority, arArgs);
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
      unsigned index = BSTArray_Add_BGSCombinedCellGeometryDB(
          &HandlesA, HandleEntry(static_cast<Handle &&>(h),
                                 static_cast<BSFixedString &&>(name)));
      ++uiBusyCount;
      HandlesA.data()[index].NextBusy = BusyList;
      BusyList = index;
    }
  }

public:
  ErrorCode AddRequest(const char *apNameText,
                       const DBTraits::ArgsType &arArgs);
};
// src: PC_PDB_2019 0x14035c540
ErrorCode QueuedHandles::AddRequest(const char *apNameText,
                                    const DBTraits::ArgsType &arArgs) {
  if (!apNameText || !*apNameText)
    return NotFound;
  BSModelDB::NameContext ctx(apNameText);
  ID id(ctx.name);
  Handle h;
  bool errorStream = false;
  ErrorCode result;
  do {
    result =
        request(&BSTSingletonSDMBase_pinstanceS_ModelDB->base, id, arArgs, h, priority, errorStream);
    // Q14: A word-sized status keeps the callback and cache miss on the same
    // dispatch.
    const size_t status = result;
    if (status == Success || result == Busy) {
      if (status != Success) {
        addBusy(h, BSFixedString(ctx.name));
      } else {
        addReady(h, BSFixedString(ctx.name));
      }
      break;
    }
    if (errorStream || !(arArgs.flags & 4))
      break;
    errorStream = BSModelDB_RegisterErrorStream(id);
  } while (errorStream);
  return result;
}
} // namespace ModelDB
} // namespace BGSCombinedCellGeometryDB
}   // namespace ns_BGSCombinedCellGeometryDB_ModelDB_QueuedHandles_AddRequest_char
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
