#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSTSingletonImplicit.h"

namespace BSResource {
struct ID {
  unsigned uiFile, uiExt, uiDir;
};
namespace SDirectory2 {
class Cursor;
}
using SDirectory2::Cursor;
enum ErrorCode { Success, NotFound, Busy = 6 };
struct EntryBase;
} // namespace BSResource
using namespace BSResource;
// The cache exposes only entry pointers here. The queue stores one 24-byte
// header per step.
struct EntryQueue {
  char queue[24];
};
extern void BSResource_EntryQueue_Push_NiTexture(EntryQueue *, EntryBase *);
// The database passes its utility and cache subobjects separately to the
// request calls.
struct EntryDBBase {
  char utility[128];
  char cache[128];
};
struct EntryDB {
  char database[0x100];
  EntryDBBase base;
  char cacheStorage[0x22700 - 0x100 - sizeof(EntryDBBase)];
  struct {
    EntryQueue Queues[64];
    volatile unsigned uiStep;
    void Push(EntryBase *entry, unsigned delay) {
      delay += uiStep;
      delay &= 63;
      BSResource_EntryQueue_Push_NiTexture(&Queues[delay], entry);
    }
  } releaseQueue;
};
extern EntryDB *BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryBase *);
// A texture handle owns one entry and defers release through the database.
struct Handle {
  EntryBase *entry;
  Handle() : entry(0) {}
  Handle(Handle &&other) : entry(other.entry) { other.entry = 0; }
  static void Release(EntryBase *entry) {
    if (entry) {
      EntryDB *db = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
      if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry))
        db->releaseQueue.Push(entry, 63);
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
  ::Handle Handle;
  BSFixedString Name;
  unsigned NextBusy;
  HandleEntry(::Handle &&h, BSFixedString &&n)
      : Handle(static_cast<::Handle &&>(h)),
        Name(static_cast<BSFixedString &&>(n)), NextBusy(~0u) {}
};
struct HandleArray {
  unsigned capacity;
  union {
    char local[48];
    HandleEntry *heap;
  } storage;
  BSTArrayBase count;
  HandleEntry *data() {
    return capacity & 0x80000000
               ? reinterpret_cast<HandleEntry *>(storage.local)
               : storage.heap;
  }
};
namespace BSTextureDB {
struct TextureIDs {
  ID DDSID, DDXID, BTXID, EmptyID;
};
} // namespace BSTextureDB
extern ErrorCode BSTextureDB_StreamerRequest_ID(Handle &, const ID &, bool, unsigned, unsigned,
                               bool);
extern void BSResource_REntryCache_NoOpFunctor_NiTexture(const EntryBase &);
extern EntryBase *BSResource_REntryCache_Acquire_NiTexture_BSTextureDB(void *, const ID &,
                                void (&)(const EntryBase &));
extern EntryBase *BSResource_REntryCache_AcquireIfExist_NiTexture(void *, const ID &);
extern void BSResource_SDirectory2_HandlePolicy_ReleaseReader(Cursor *);
// The directory returns a single cursor with ownership of the reader lock.
struct Reader {
  Cursor *cursor;
  ~Reader() { BSResource_SDirectory2_HandlePolicy_ReleaseReader(cursor); }
};
extern Reader BSResource_SDirectory2_GetReader();
extern bool BSResource_SDirectory2_Exists(Cursor &, const ID &);
// The cache initializer captures the reader by reference.
struct CursorInitializer {
  Reader &reader;
};
extern EntryBase *BSResource_REntryCache_Acquire_lambda_e1726938(void *, const ID &, const CursorInitializer &);
enum RequestAction { NoAction, QueueToStreamer };
extern ErrorCode BSResource_EntryDBBaseUtil_RequestEntryAction(void *, EntryBase *, RequestAction &, unsigned);
// The streamer reads the load level followed by five one-byte options.
struct TextureArgs {
  unsigned uiLoadLevel;
  bool bIsCubeMap, bReplicateCubeMap, bIsDDX, bIsSRGB, AllowDegrade;
};
extern ErrorCode BSResource_EntryDBBase_QueueToStreamer_BSTextureDB(void *, const char *, EntryBase *, unsigned,
                               const TextureArgs &);
extern unsigned BSTArray_Add_BSTextureDB(HandleArray *, HandleEntry &&);
extern void (*BSResource_IEntryDB_QRequestQueuedCB_instance)();

namespace BSTextureDB {
// Two handles fit in local storage. Busy entries form an index chain.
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

protected:
  void Add(Handle &&amHandle, bool abBusy, BSFixedString &&amName) {
    if (!amHandle.entry)
      return;
    unsigned index = BSTArray_Add_BSTextureDB(
        &HandlesA, HandleEntry(static_cast<Handle &&>(amHandle),
                               static_cast<BSFixedString &&>(amName)));
    if (abBusy) {
      ++uiBusyCount;
      HandlesA.data()[index].NextBusy = BusyList;
      BusyList = index;
    }
  }
};
class QueuedHandles : public ResourceCollection {
public:
  void AddRequest(const ID &arID, bool abAllowSearch, bool abIsCubeMap,
                  unsigned auiLoadLevel, bool abReplicateCubeMap, bool abIsSRGB,
                  bool aAllowDegrade);
};
static __forceinline ErrorCode requestEntry(const ID &arID, Handle &handle,
                                            const TextureArgs &args,
                                            unsigned requestPriority,
                                            bool abAllowSearch) {
  ErrorCode result = NotFound;
  EntryDBBase &db = BSTSingletonSDMBase_pinstanceS_BSTextureDB->base;
  EntryBase *entry;
  if (abAllowSearch)
    entry = BSResource_REntryCache_Acquire_NiTexture_BSTextureDB(db.cache, arID, BSResource_REntryCache_NoOpFunctor_NiTexture);
  else {
    entry = BSResource_REntryCache_AcquireIfExist_NiTexture(db.cache, arID);
    if (!entry) {
      Reader reader = BSResource_SDirectory2_GetReader();
      if (BSResource_SDirectory2_Exists(*reader.cursor, arID)) {
        CursorInitializer init = {reader};
        entry = BSResource_REntryCache_Acquire_lambda_e1726938(db.cache, arID, init);
      }
    }
  }
  if (entry) {
    if (handle.entry == entry)
      handle.reset(0);
    RequestAction action = NoAction;
    result = BSResource_EntryDBBaseUtil_RequestEntryAction(db.utility, entry, action, requestPriority);
    handle.reset(entry);
    if (action == QueueToStreamer)
      result = BSResource_EntryDBBase_QueueToStreamer_BSTextureDB(db.utility, 0, entry, requestPriority, args);
    if (result == Busy)
      BSResource_IEntryDB_QRequestQueuedCB_instance();
  }
  return result;
}
// src: PC_PDB_2019 0x141c97b30
void QueuedHandles::AddRequest(const ID &arID, bool abAllowSearch,
                               bool abIsCubeMap, unsigned auiLoadLevel,
                               bool abReplicateCubeMap, bool abIsSRGB,
                               bool aAllowDegrade) {
  Handle handle;
  ErrorCode result = BSTextureDB_StreamerRequest_ID(handle, arID, abIsSRGB, auiLoadLevel,
                                   priority, aAllowDegrade);
  if (result == NotFound) {
    TextureArgs args;
    unsigned extension = arID.uiExt;
    // The singleton owns these IDs independently of the request arguments.
    const TextureIDs *__restrict ids =
        &BSTSingletonImplicit<TextureIDs>::QInstance();
    args.bIsCubeMap = abIsCubeMap;
    args.bReplicateCubeMap = abReplicateCubeMap;
    args.bIsDDX = extension == ids->DDXID.uiExt;
    args.bIsSRGB = abIsSRGB;
    args.uiLoadLevel = auiLoadLevel;
    args.AllowDegrade = aAllowDegrade;
    result = requestEntry(arID, handle, args, priority, abAllowSearch);
  }
  switch (result) {
  case Success:
    Add(static_cast<Handle &&>(handle), false, BSFixedString());
    break;
  case Busy:
    Add(static_cast<Handle &&>(handle), true, BSFixedString());
    break;
  }
}
} // namespace BSTextureDB
