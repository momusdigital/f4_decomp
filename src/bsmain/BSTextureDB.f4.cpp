// Functions of bsmain/BSTextureDB in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "NiPointer_NiTexture.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include <cstdint>
#include <new>
#include "NiPointer.h"
#include "shared/BSTAtomicValue.h"

// @f4 0x141c95ac0  bsmain/BSTextureDB.cpp:88
namespace ns_BSTextureDB_DBTraits_Create {
enum MEM_CONTEXT { kTextureContext = 0x40 };
extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext {
public:
    AutoMemContext(MEM_CONTEXT context, bool, const char*, int) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }
    ~AutoMemContext() { etMemContextS = previousContext; }

private:
    MEM_CONTEXT previousContext;
};


namespace BSResource {
enum ErrorCode : int;
enum SeekMode : int;
class Info;
class AsyncStream;

class Stream {
public:
    virtual ~Stream();
    virtual ErrorCode DoOpen();
    virtual void DoClose();
    virtual uint64_t DoGetKey() const;
    virtual ErrorCode DoGetInfo(Info& info);
    virtual ErrorCode DoClone(Stream*& stream) const;
    virtual ErrorCode DoRead(void* buffer, uint64_t size, uint64_t& read) const;
    virtual ErrorCode DoReadAt(void* buffer, uint64_t position, uint64_t size, uint64_t& read) const;
    virtual ErrorCode DoWrite(const void* buffer, uint64_t size, uint64_t& written) const;
    virtual ErrorCode DoSeek(int64_t position, SeekMode mode, uint64_t& newPosition) const;
    virtual ErrorCode DoSetEndOfStream();
    virtual ErrorCode DoPrefetchAt(uint64_t position, uint64_t size, unsigned int priority) const;
    virtual ErrorCode DoCreateAsync(AsyncStream*& stream) const;
    virtual unsigned int DoGetReadAlignment() const;
    virtual ErrorCode DoPrefetchAll(unsigned int priority) const;
    virtual bool DoGetName(BSFixedString& name) const;
};
}

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount> class BSTSmartPointer {
public:
    T* operator->() const { return m_ptr; }

private:
    T* m_ptr;
};
typedef BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> TextureStreamPtr;


class NiTexture : public NiRefObject {
public:
    static unsigned int QLoadLevel();
    static void SetLoadLevel(unsigned int level);
    static NiTexture* Create(const TextureStreamPtr& stream, const char* path, bool defaultFormat,
                             bool streamable, bool allowDeferredLoading);
};


namespace BSTextureDB {
struct DBTraits {
    class ArgsType;
    static void Create(TextureStreamPtr& stream, const char* path, const ArgsType& args, NiPointer<NiTexture>& texture);
};

class DBTraits::ArgsType {
public:
    unsigned int GetLoadLevel() const { return loadLevel; }
    bool IsDefaultFormat() const { return defaultFormat; }
    bool IsStreamable() const { return streamable; }
    bool IsDeferredLoadingAllowed() const { return allowDeferredLoading; }

private:
    unsigned int loadLevel;
    uint16_t loadOptions;
    bool defaultFormat;
    bool streamable;
    bool allowDeferredLoading;
};

// src: PC_PDB_2019 0x141c95ac0
void DBTraits::Create(TextureStreamPtr& arpStream, const char* path, const ArgsType& aArgs, NiPointer<NiTexture>& arpTexture)
{
    AutoMemContext context(kTextureContext, false, __FILE__, __LINE__);
    const unsigned int previousLevel = NiTexture::QLoadLevel();
    NiTexture::SetLoadLevel(aArgs.GetLoadLevel());
    if (!path || !*path) {
        BSFixedString streamName;
        if (arpStream->DoGetName(streamName))
            path = streamName.QString();
    }
    arpTexture = NiTexture::Create(arpStream, path, aArgs.IsDefaultFormat(), aArgs.IsStreamable(), aArgs.IsDeferredLoadingAllowed());
    NiTexture::SetLoadLevel(previousLevel);
}
}
}   // namespace ns_BSTextureDB_DBTraits_Create

// @f4 0x141c95bc0  bsmain/BSTextureDB.cpp:155
namespace ns_BSTextureDB_DBTraits_Destroy {
// src: PC_PDB_2019 0x141c95bc0 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, layouts)

// src: PDB 1.10.155 (the memory context this function uses, with its literal value)
enum MEM_CONTEXT
{
    MC_GB_TEXTURE = 0x40
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT etMemContextS;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = etMemContextS;
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};


class NiTexture : public NiRefObject
{
};


// src: PDB 1.10.155 (Destroy and its parameter)
class BSTextureDB
{
public:
    struct DBTraits
    {
        static void Destroy(NiPointer<NiTexture>& arpTexture);
    };
};

// Lets the database's texture go, inside the texture memory context.
void BSTextureDB::DBTraits::Destroy(NiPointer<NiTexture>& arpTexture)
{
    AutoMemContext memContext(MC_GB_TEXTURE, false, __FILE__, __LINE__);
    arpTexture = 0;
}
}   // namespace ns_BSTextureDB_DBTraits_Destroy

// @f4 0x141c95c70  bsmain/BSTextureDB.cpp:113
namespace ns_BSTextureDB_DBTraits_UserWaitForEntry {
class NiTexture;

namespace BSTextureDB {
    struct DBTraits;
}

namespace BSResource {
    struct ID {
        uint32_t uiFile;
        uint32_t uiExt;
        uint32_t uiDir;
    };


    struct EntryBase {
        ID NameID;
        volatile long Ctrl;
        void* pStream;
    };

    template <class T, class A> class Entry : public EntryBase {};

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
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

    template <class T, uint32_t N> class EntryBucketQueue {
    public:
        EntryQueue<T> Buckets[N];
        uint32_t uiStep;

        // Puts the entry in the bucket before the current step.
        void Push(T* apEntry) {
            const uint32_t& ruiPrev = uiStep + (N - 1);
            Buckets[ruiPrev & (N - 1)].Push(apEntry);
        }
    };

    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        RHandleType(T* apEntry) {
            _InterlockedIncrement(&apEntry->Ctrl);
            pEntry = apEntry;
        }
        ~RHandleType();
    };
}

typedef BSResource::EntryDB<BSTextureDB::DBTraits> TextureDB;
typedef BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, TextureDB>::CArgs> TextureEntry;
typedef BSResource::RHandleType<TextureEntry, TextureDB> TextureHandle;

namespace BSResource {
    template <> class EntryDB<BSTextureDB::DBTraits> {
    public:
        uint8_t unk000[0x22700];
        EntryBucketQueue<TextureEntry, 64> ReleaseQueue;
    };
}

extern "C" TextureDB* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

template <>
inline TextureHandle::~RHandleType() {
    TextureEntry* pEntry = this->pEntry;
    if (pEntry) {
        TextureDB* pDB = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(pEntry))
            pDB->ReleaseQueue.Push(pEntry);
    }
}

namespace BSTextureStreamer {
    bool ExistsIn(const BSResource::ID& arID);
}

// BSTextureStreamer::EscalateHandle
void BSTextureStreamer_WaitForStreamedHandle(TextureHandle& arHandle);

namespace BSTextureDB {
    struct DBTraits {
        static bool UserWaitForEntry(BSResource::EntryBase* apEntry, unsigned int aMaxPriority);
    };
}

// src: PC_PDB_2019 0x141c95c70
bool BSTextureDB::DBTraits::UserWaitForEntry(BSResource::EntryBase* apEntry, unsigned int aMaxPriority) {
    bool bExists = BSTextureStreamer::ExistsIn(apEntry->NameID);
    if (bExists) {
        TextureHandle h(static_cast<TextureEntry*>(apEntry));
        BSTextureStreamer_WaitForStreamedHandle(h);
    }
    return bExists;
}
}   // namespace ns_BSTextureDB_DBTraits_UserWaitForEntry

// @f4 0x141c95d60  bsmain/BSTextureDB.cpp:192
namespace ns_BSTextureDB_InitSDM {
class MemoryManager;
namespace BSResource {
class IEntryDB;
class Location;
}
namespace BSResource { void GetLocationRoot(BSResource::Location *&, bool); }
namespace BSResource { void RegisterDBForExtension(unsigned int, BSResource::IEntryDB *); }
namespace BSTextureDB { void InitNullTextures(); }
namespace BSTextureDB { void InitSDM(); }
class MemoryManager {
    friend void BSTextureDB::InitSDM();
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t BSTextureDB_NiTextureDBForwarded_vftable;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t * BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern uint64_t * ITextureDB_pHandler;
extern uint64_t * BSTextureDB_pNiTextureDB;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTextureDB;
extern __declspec(thread) uint32_t etMemContextS;
uint8_t * BSTSingletonImplicit_BSTextureDB_TextureIDs_QInstance();

uint64_t BSResource_EntryDB_BSTextureDB_DBTraits_ctor(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x141c95d60
void BSTextureDB::InitSDM()
{
    uint8_t *v2;
    uint8_t *instance;
    uint8_t *proot;

    proot = (uint8_t *)0x0;
    MemoryContextScope ctx0(0x11);
    BSResource::GetLocationRoot(*(BSResource::Location * *)(&proot), false);
    if (BSTSingletonSDMBase_pinstanceS_BSTextureDB == (uint8_t *)0x0) {
        BSTSingletonSDMBase_pinstanceS_BSTextureDB = (uint8_t *)BSResource_EntryDB_BSTextureDB_DBTraits_ctor((uint8_t *)&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTextureDB);
    }
    *(uint8_t **)(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x100) = proot;
    BSTextureDB::InitNullTextures();
    v2 = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
    instance = BSTSingletonImplicit_BSTextureDB_TextureIDs_QInstance();
    BSResource::RegisterDBForExtension(*(uint32_t *)(instance + 4), (BSResource::IEntryDB *)(v2));
    v2 = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
    instance = BSTSingletonImplicit_BSTextureDB_TextureIDs_QInstance();
    BSResource::RegisterDBForExtension(*(uint32_t *)(instance + 0x10), (BSResource::IEntryDB *)(v2));
    v2 = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
    instance = BSTSingletonImplicit_BSTextureDB_TextureIDs_QInstance();
    BSResource::RegisterDBForExtension(*(uint32_t *)(instance + 0x1c), (BSResource::IEntryDB *)(v2));
    if (ITextureDB_pHandler == (uint64_t *)0x0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
        }
        uint64_t *p = (uint64_t *)((uint8_t *)(((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(8, 0, false)));
        if (p != (uint64_t *)0x0) {
            *p = (uint64_t)(&BSTextureDB_NiTextureDBForwarded_vftable);
        }
        BSTextureDB_pNiTextureDB = p;
        ITextureDB_pHandler = p;
    }
    return;
}
}   // namespace ns_BSTextureDB_InitSDM

// @f4 0x141c961e0  bsmain/BSTextureDB.cpp:617
namespace ns_BSTextureDB_Request_ID {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager *, int *);
void *BSResource_DAP_Allocate(unsigned);
void BSResource_DAP_Deallocate(void *);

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
struct FileID {
  unsigned uiFile, uiExt;
};
struct ID : FileID {
  unsigned uiDir;
};
class Stream;
struct StreamPtr {
  Stream *pPtr;
};
namespace SDirectory2 {
class Cursor;
bool BSResource_SDirectory2_Retrieve_Stream(Cursor &, StreamPtr &);
} // namespace SDirectory2
struct EntryBase;
void BSResource_EntryBase_ctor_BSResourceEntryDB(EntryBase *, const ID &);
struct EntryBase {
  explicit EntryBase(const ID &arID) throw() { BSResource_EntryBase_ctor_BSResourceEntryDB(this, arID); }

  ID NameID;
  BSTAtomicValue<volatile unsigned> Ctrl;
  StreamPtr pStream;
};

template <class Storage, class Args> class Entry : public EntryBase {
public:
  Entry *pNext;
  Storage Data;
  unsigned UserFlags;
  Entry(const ID &arID) throw() : EntryBase(arID), pNext(0) {
    Data.m_pObject = 0;
    UserFlags = 0;
  }
  static void *operator new(size_t size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
  }
};
struct DAP {};
template <class S, class A, class Policy, unsigned Count>
struct EntryCacheTraits {
  typedef Entry<S, A> ResourceEntry;
};
template <class T> class EntryDB;
template <class D, class T> struct EntryDBTraits {
  struct CArgs;
};
template <class Traits> class REntryCache {
public:
  typedef typename Traits::ResourceEntry ResourceEntry;
  BSTAtomicValue<volatile unsigned> Ctrl;
  ResourceEntry **ppTable;
  unsigned TableSize, TombstoneCount, Active, MaxActive, Misses;
  void AcquireReadCtrl(BSSafeSleep &arSleeper) {
    unsigned prior = Ctrl.value;
    for (;;) {
      prior &= 0x7fffffffu;
      const unsigned expected = prior;
      const unsigned desired = prior + 1;
      const unsigned observed = Ctrl.compareExchange(expected, desired);
      if (observed == expected)
        break;
      if (observed & 0x80000000u) {
        arSleeper.wait();
        prior = Ctrl.value;
        continue;
      }
      prior = observed;
    }
  }
  bool TryAcquireWriteOrResetCtrl(BSSafeSleep &arSleeper) {
    bool acquired = Ctrl.compareExchange(1, 0x80000000u) == 1;
    if (!acquired) {
      Ctrl.decrement();
      arSleeper.wait();
    } else
      _mm_mfence();
    return acquired;
  }
  static void insert(ResourceEntry **slots, unsigned count,
                     ResourceEntry *entry) {
    unsigned mask = count - 1;
    unsigned index = mask & entry->NameID.uiFile;
    unsigned left = mask;
    do {
      if (!slots[index]) {
        slots[index] = entry;
        left = 1;
      } else
        index = (index * 5 + 1) & mask;
    } while (--left);
  }
};
} // namespace BSResource
namespace BSTextureDB {
struct DBTraits;
}
namespace BSResource {
typedef EntryCacheTraits<
    NiPointer<NiTexture>,
    EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits>>::CArgs,
    DAP, 64>
    Traits;
typedef Traits::ResourceEntry ResourceEntry;
typedef REntryCache<Traits> Cache;
} // namespace BSResource
class CursorInitializer {
public:
  BSResource::SDirectory2::Cursor *&cursor;
  void operator()(BSResource::ResourceEntry &entry) const {
    BSResource::SDirectory2::BSResource_SDirectory2_Retrieve_Stream(*cursor, entry.pStream);
  }
};
namespace BSResource {

extern ResourceEntry BSResource_REntryCache_deadbeef_NiTexture;
ResourceEntry **BSResource_REntryCache_Search_NiTexture(Cache *, const ID &, ResourceEntry *);
ResourceEntry *BSResource_REntryCache_Create_NiPointer_NiTexture_BSTextureDB(Cache *, const ID &);
void BSResource_REntryCache_RemoveTombstones_NiTexture(Cache *);

// The cache is the receiver and the final argument holds the captured cursor.
// @f4-second-body 0x141c987d0
ResourceEntry *BSResource_REntryCache_Acquire_lambda_e1726938(Cache *cache, const ID &arID,
              const CursorInitializer &arFunctor) {
  ResourceEntry *result = 0;
  BSSafeSleep spins;
  do {
    cache->AcquireReadCtrl(spins);
    ResourceEntry **slot = BSResource_REntryCache_Search_NiTexture(cache, arID, &BSResource_REntryCache_deadbeef_NiTexture);
    ResourceEntry *old = 0;
    unsigned reused = 0;
    if (slot) {
      old = *slot;
      reused = old == &BSResource_REntryCache_deadbeef_NiTexture;
    }
    if (!reused && old) {
      old->Ctrl.increment();
      result = old;
      _mm_mfence();
      cache->Ctrl.decrement();
    } else if (slot && cache->Active + 1 < cache->MaxActive) {
      if (!cache->TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      result = BSResource_REntryCache_Create_NiPointer_NiTexture_BSTextureDB(cache, arID);
      arFunctor(*result);
      if (cache->TableSize > 32 &&
          cache->TombstoneCount > cache->TableSize / 2) {
        BSResource_REntryCache_RemoveTombstones_NiTexture(cache);
        cache->insert(cache->ppTable, cache->TableSize, result);
      } else {
        *slot = result;
        cache->TombstoneCount -= reused;
      }
      ++cache->Active;
      ++cache->Misses;
      cache->Ctrl.releaseWriter(0);
    } else {
      if (!cache->TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      const unsigned oldSize = cache->TableSize;
      const unsigned count = oldSize << 1;
      ResourceEntry **slots = static_cast<ResourceEntry **>(
          BSResource_DAP_Allocate(count * unsigned(sizeof(ResourceEntry *))));
      memset(slots, 0, size_t(count) * sizeof(*slots));
      for (unsigned i = 0; i < cache->TableSize; ++i) {
        ResourceEntry *const &old = cache->ppTable[i];
        if (old && old != &BSResource_REntryCache_deadbeef_NiTexture)
          cache->insert(slots, count, old);
      }
      result = new ResourceEntry(arID);
      arFunctor(*result);
      cache->insert(slots, count, result);
      BSResource_DAP_Deallocate(cache->ppTable);
      cache->TableSize = count;
      cache->ppTable = slots;
      cache->TombstoneCount = 0;
      unsigned limit = count * 2 / 3;
      cache->MaxActive = limit < 16 ? 16 : limit;
      ++cache->Active;
      ++cache->Misses;
      cache->Ctrl.releaseWriter(0);
    }
  } while (!result);
  return result;
}
} // namespace BSResource

namespace BSTextureDB {
struct DBTraits {
  class ArgsType {
  public:
    unsigned uiLoadLevel;
    bool bIsCubeMap, bReplicateCubeMap, bIsDDX, bIsSRGB, AllowDegrade;
  };
};
} // namespace BSTextureDB

namespace BSResource {
struct ID;
enum ErrorCode { Success, NotFound, Busy = 6 };
template <class Traits> class EntryDB;

template <class Value, class Args> class Entry;
template <class E, class DB> class RHandleType {
public:
  E *pEntry;
  RHandleType &operator=(E *);
};
namespace SDirectory2 {
class Cursor;
struct ReaderHandlePolicy;
} // namespace SDirectory2
} // namespace BSResource

namespace BSTextureDB {
using namespace BSResource;
typedef EntryDB<DBTraits> Database;
typedef Entry<NiPointer<NiTexture>, EntryDBTraits<DBTraits, Database>::CArgs>
    TextureEntry;
typedef RHandleType<TextureEntry, Database> TextureHandle;
} // namespace BSTextureDB

namespace BSResource {
template <> class EntryDB<BSTextureDB::DBTraits> {
public:
  char dbState[0x100];
  struct EntryDBBase {
    struct EntryDBBaseUtil {
      char state[0x80];
    } utility;
    Cache cache;
  } base;
};
} // namespace BSResource

using namespace BSTextureDB;
using namespace BSResource;
extern Database *BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern TextureEntry *BSResource_REntryCache_AcquireIfExist_NiTexture(void *, const ID &);
extern void BSResource_SDirectory2_HandlePolicy_ReleaseReader(SDirectory2::Cursor *);
template <class T, class Policy> class BSTSmartPointer;
template <>
class BSTSmartPointer<SDirectory2::Cursor, SDirectory2::ReaderHandlePolicy> {
public:
  SDirectory2::Cursor *ptr;
  ~BSTSmartPointer() { BSResource_SDirectory2_HandlePolicy_ReleaseReader(ptr); }
};
typedef BSTSmartPointer<SDirectory2::Cursor, SDirectory2::ReaderHandlePolicy>
    Reader;
namespace BSResource {
namespace SDirectory2 {
Reader GetReader();
}
} // namespace BSResource
extern bool BSResource_SDirectory2_Exists(SDirectory2::Cursor &, const ID &);

extern ErrorCode BSResource_EntryDBBaseUtil_RequestEntryAction(void *, TextureEntry *, int &, unsigned);
extern ErrorCode BSResource_EntryDBBase_QueueToStreamer_BSTextureDB(void *, const char *, TextureEntry *, unsigned,
                               const DBTraits::ArgsType &);
extern void (*BSResource_IEntryDB_QRequestQueuedCB_instance)();

namespace BSTextureDB {
extern ErrorCode StreamerRequest(TextureHandle &, const ID &, bool, unsigned,
                                 unsigned, bool);
static __forceinline ErrorCode requestEntry(const ID &arID,
                                            TextureHandle &arResult,
                                            const DBTraits::ArgsType &args,
                                            unsigned auiPriority) {
  ErrorCode result = NotFound;
  Database::EntryDBBase &db = BSTSingletonSDMBase_pinstanceS_BSTextureDB->base;
  TextureEntry *entry = BSResource_REntryCache_AcquireIfExist_NiTexture(&db.cache, arID);
  if (!entry) {
    Reader reader = SDirectory2::GetReader();
    if (BSResource_SDirectory2_Exists(*reader.ptr, arID)) {
      CursorInitializer init = {reader.ptr};
      entry = BSResource_REntryCache_Acquire_lambda_e1726938(&db.cache, arID, init);
    }
  }
  if (entry) {
    if (arResult.pEntry == entry)
      arResult = 0;
    int action = 0;
    result = BSResource_EntryDBBaseUtil_RequestEntryAction(&db.utility, entry, action, auiPriority);
    arResult = entry;
    if (action == 1)
      result = BSResource_EntryDBBase_QueueToStreamer_BSTextureDB(&db.utility, 0, entry, auiPriority, args);
    if (result == Busy)
      BSResource_IEntryDB_QRequestQueuedCB_instance();
  }
  return result;
}

// src: PC_PDB_2019 0x141c961e0
ErrorCode Request(const ID &arID, TextureHandle &arResult, bool abIsCubeMap,
                  unsigned auiLoadLevel, unsigned auiPriority,
                  bool abReplicateCubeMap, bool abIsSRGB, bool aAllowDegrade) {
  ErrorCode result = BSTextureDB::StreamerRequest(
      arResult, arID, abIsSRGB, auiLoadLevel, auiPriority, aAllowDegrade);
  if (result == NotFound) {
    DBTraits::ArgsType args;
    args.AllowDegrade = aAllowDegrade;
    args.uiLoadLevel = auiLoadLevel;
    args.bIsCubeMap = abIsCubeMap;
    args.bReplicateCubeMap = abReplicateCubeMap;
    args.bIsDDX = false;
    args.bIsSRGB = abIsSRGB;
    result = requestEntry(arID, arResult, args, auiPriority);
  }
  if (result != Success && result != Busy)
    arResult = 0;
  return result;
}
} // namespace BSTextureDB
}   // namespace ns_BSTextureDB_Request_ID

// @f4 0x141c96760  bsmain/BSTextureDB.cpp:741
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BSTextureDB_Demand_BSResource {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

// src: PDB 1.10.155 (namespace, class, struct, enumeration, member, method and template argument names, the
// layouts of the stand-in types; untouched ranges are gaps named by their offset)
class NiTexture;

template <class TObjectType, class TPolicyType>
class BSTSmartPointer;

struct BSTSmartPointerIntrusiveRefCount;

namespace BSResource
{
    class Stream;
}


// src: PDB 1.10.155 (the base and the layout up to the members used)
class NiTexture : public NiRefObject
{
};

namespace BSGraphics
{
    // src: PDB 1.10.155 (struct, members)
    struct TextureHeader
    {
        TextureHeader() : ui64(0) {}

        union
        {
            unsigned __int64 ui64;
            struct
            {
                unsigned short uiHeight;
                unsigned short uiWidth;
                unsigned char uiMipCount;
                unsigned char uiFormat;
                unsigned char uiFlags;
                unsigned char uiTilemode;
            };
        };
    };
}

namespace BSTextureDB
{
    // src: PDB 1.10.155 (struct, member and method names)
    struct DBTraits
    {
        class ArgsType
        {
        public:
            ArgsType() {}
            ArgsType(unsigned int auiLoadLevel, bool abIsCubeMap, bool abReplicateCubeMap, bool abIsDDX, bool abIsSRGB, bool aAllowDegrade)
                : uiLoadLevel(auiLoadLevel), bIsCubeMap(abIsCubeMap), bReplicateCubeMap(abReplicateCubeMap),
                  bIsDDX(abIsDDX), bIsSRGB(abIsSRGB), AllowDegrade(aAllowDegrade)
            {
            }
            ArgsType(const ArgsType& aRhs)
                : uiLoadLevel(aRhs.uiLoadLevel), bIsCubeMap(aRhs.bIsCubeMap), bReplicateCubeMap(aRhs.bReplicateCubeMap),
                  bIsDDX(aRhs.bIsDDX), bIsSRGB(aRhs.bIsSRGB), AllowDegrade(aRhs.AllowDegrade)
            {
            }

            unsigned int uiLoadLevel;
            bool bIsCubeMap;
            bool bReplicateCubeMap;
            bool bIsDDX;
            bool bIsSRGB;
            bool AllowDegrade;
        };

        static void Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arStream, const char* apName, const ArgsType& arArgs, NiPointer<NiTexture>& arResult);
    };
}

namespace BSResource
{
    class Stream;
    class AsyncStream;
    class ICacheDriveOp;
    struct Info;
    struct BSEventFlag;
    struct Location;
    enum SeekMode {};

    // src: PDB 1.10.155 (enumeration and enumerators)
    enum ErrorCode
    {
        EC_NONE = 0,
        EC_NOT_EXIST = 1,
        EC_INVALID_PATH = 2,
        EC_FILE_ERROR = 3,
        EC_INVALID_TYPE = 4,
        EC_MEMORY_ERROR = 5,
        EC_BUSY = 6,
        EC_INVALID_PARAM = 7,
        EC_UNSUPPORTED = 8
    };

    // src: PDB 1.10.155 (struct, members)
    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;
    };

    // src: PDB 1.10.155 (the resource identifier: its members)
    struct ID : public FileID
    {
        unsigned int uiDir;
    };

    // src: PDB 1.10.155 (the directory-and-path members used)
    struct DAP
    {
    };

    // src: PDB 1.10.155 (the atomic value: its volatile member)
    template <class TValueType>
    struct BSTAtomicValue
    {
        volatile TValueType Value;
    };

    // src: PDB 1.10.155 (class, virtual slots, members)
    class StreamBase
    {
    public:
        virtual ~StreamBase();
        virtual ErrorCode DoOpen() = 0;
        virtual void DoClose() = 0;
        virtual unsigned __int64 DoGetKey() const;
        virtual ErrorCode DoGetInfo(Info& arInfo);

        unsigned int uiTotalSize;
        unsigned int uiFlags;
    };

    // src: PDB 1.10.155 (the stream base: its virtual slots to the tagged-read pair)
    class Stream : public StreamBase
    {
    public:
        virtual ~Stream();
        virtual void DoClone(BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& arStream) const = 0;
        virtual ErrorCode DoRead(void* apBuffer, unsigned __int64 aui64Size, unsigned __int64& arRead) const = 0;
        virtual ErrorCode DoReadAt(void* apBuffer, unsigned __int64 aui64Size, unsigned __int64 aui64Offset, unsigned __int64& arRead) const;
        virtual ErrorCode DoWrite(const void* apBuffer, unsigned __int64 aui64Size, unsigned __int64& arWritten) const = 0;
        virtual ErrorCode DoSeek(__int64 ai64Offset, SeekMode aeMode, unsigned __int64& arPosition) const = 0;
        virtual ErrorCode DoSetEndOfStream();
        virtual ErrorCode DoPrefetchAt(unsigned __int64 aui64Offset, unsigned __int64 aui64Size, unsigned int auiCount) const;
        virtual ErrorCode DoStartTaggedPrioritizedRead(void* apBuffer, unsigned __int64 aui64Size, unsigned __int64 aui64Offset, unsigned int auiCount, volatile unsigned int* apEvent, unsigned int& arRead, BSEventFlag* apFlag) const;
        virtual ErrorCode DoWaitTags(volatile unsigned int* apEvent, unsigned int auiCount, BSEventFlag* apFlag) const;
        virtual ErrorCode DoPrefetchAll(unsigned int auiCount) const;
        virtual bool DoGetName(BSFixedString& arName) const;
        virtual ErrorCode DoCreateAsync(BSTSmartPointer<AsyncStream, BSTSmartPointerIntrusiveRefCount>& arStream) const;
        virtual bool DoQTaggedPrioritizedReadSupported() const;
        virtual ErrorCode DoCreateOp(BSTSmartPointer<ICacheDriveOp, BSTSmartPointerIntrusiveRefCount>& arOp, const char* apName) const;
        virtual bool DoGetIsFromArchive() const;
    };
}

// src: PDB 1.10.155 (the intrusive smart pointer over its reference-count policy)
template <class TObjectType, class TPolicyType>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { TPolicyType::Release(pPtr); }

    TObjectType* operator->() const { return pPtr; }
    TObjectType& operator*() const { return *pPtr; }

    TObjectType* pPtr;
};

// src: PDB 1.10.155 (the intrusive reference-count policy)
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(BSResource::Stream* pStream)
    {
        if (pStream)
        {
            unsigned int uiCount = pStream->uiFlags;
            unsigned int uiNewCount;
            unsigned int uiExpectedCount;
            do
            {
                uiExpectedCount = uiCount;
                uiNewCount = uiCount - 0x1000;
                uiCount = _InterlockedCompareExchange(reinterpret_cast<long*>(&pStream->uiFlags), uiNewCount, uiExpectedCount);
            } while (uiCount != uiExpectedCount);
            if ((uiNewCount & 0xfffff000) == 0)
                delete pStream;
        }
    }
};

namespace BSResource
{
    // src: PDB 1.10.155 (struct, members)
    struct EntryBase
    {
        ID NameID;
        BSTAtomicValue<unsigned int volatile> Ctrl;
        BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> pStream;
    };

    // src: PDB 1.10.155 (the entry base fields and the data member)
    template <class TValueType, class TArgsType>
    class Entry : public EntryBase
    {
    public:
        Entry* pNext;
        TValueType Data;
        unsigned int UserFlags;
    };

    // src: PDB 1.10.155 (the entry database traits)
    template <class TDBTraits, class TEntryDBType>
    struct EntryDBTraits
    {
        struct CArgs
        {
            typename TDBTraits::ArgsType UserArgs;
            BSFixedString NameText;
        };
    };

    template <class TTraitsType>
    class EntryDB;

    // src: PDB 1.10.155 (the release queue and its bucket push)
    template <class TEntryType>
    class EntryQueue
    {
    public:
        void Push(TEntryType* pEntry);

        unsigned char unknown000[0x8];
        TEntryType* pHead;
        TEntryType** ppTail;
    };

    // src: PDB 1.10.155 (struct, members)
    template <class TEntryType, unsigned int kBucketCount>
    class EntryBucketQueue
    {
    public:
        void Push(TEntryType* apEntry, unsigned int auiOffset)
        {
            unsigned int uiBucket = auiOffset;
            uiBucket += uiStep;
            Buckets[uiBucket % kBucketCount].Push(apEntry);
        }

        EntryQueue<TEntryType> Buckets[kBucketCount];
        volatile unsigned int uiStep;
    };

    // src: PDB 1.10.155 (the database base helper: the bucket step)
    struct EntryDBBaseUtil
    {
        Location* pRootLocation;
        unsigned int ResourcePriorityBase;
        bool bAllowDeadLoadSkipping;

        enum RequestAction
        {
            RA_NONE = 0,
            RA_LOAD = 1
        };

        ErrorCode DemandEntryAction(const char* apName, EntryBase* pEntry, BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& arStream, RequestAction& arAction, bool abFlag) const;
        static void PostDemandEntryAction(EntryBase* pEntry);
        static bool ReleaseEntryAction(EntryBase* pEntry);
        static ErrorCode RequestUserCreateAction(EntryBase* pEntry);
        static ErrorCode RequestUserCreateAction(EntryBase* pEntry, const BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& arStream);
    };

    namespace SDirectory2
    {
        class Cursor;

        // src: PDB 1.10.155 (the handle policy: its release)
        struct HandlePolicy
        {
            static void ReleaseReader(Cursor* pCursor);
        };

        // src: PDB 1.10.155 (the reader handle policy)
        struct ReaderHandlePolicy : HandlePolicy
        {
            static void Release(Cursor* pCursor) { HandlePolicy::ReleaseReader(pCursor); }
        };

        BSTSmartPointer<Cursor, ReaderHandlePolicy> GetReader();
        bool Exists(Cursor& arCursor, const ID& arID);
    }

    typedef EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> > TextureTraits;
    typedef Entry<NiPointer<NiTexture>, TextureTraits::CArgs> TextureEntry;

    // src: PDB 1.10.155 (the cache traits)
    template <class TValueType, class TArgsType, class TDAPType, unsigned int kCacheSize>
    struct EntryCacheTraits
    {
    };

    typedef EntryCacheTraits<NiPointer<NiTexture>, TextureTraits::CArgs, DAP, 64> TextureCacheTraits;

    // src: PDB 1.10.155 (the cache: its control word and lookups)
    template <class TTraitsType>
    class REntryCache
    {
    public:
        template <class TFunctorType>
        TextureEntry* Acquire(const ID& arID, const TFunctorType& arFunctor);
        TextureEntry* AcquireIfExist(const ID& arID);

        BSTAtomicValue<unsigned int volatile> Ctrl;
        TextureEntry** ppTable;
        unsigned int TableSize;
        unsigned int TombstoneCount;
        unsigned int Active;
        unsigned int MaxActive;
        unsigned int Misses;
        unsigned char unknown024[0x5c];
    };

    typedef REntryCache<TextureCacheTraits> TextureCache;

    template <class TEntryType, class TEntryDBType>
    class RHandleType;

    typedef RHandleType<TextureEntry, EntryDB<BSTextureDB::DBTraits> > TextureHandle;

    template <class TTraitsType>
    struct EntryDBBase;

    // src: PDB 1.10.155 (the database base for the texture traits: the demand entry points)
    template <>
    struct EntryDBBase<EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> > > : public EntryDBBaseUtil
    {
        void Release(TextureEntry* apEntry)
        {
            if (ReleaseEntryAction(apEntry))
                ReleaseQueue.Push(apEntry, 63);
        }

        ErrorCode DemandEntry(const char* apNameText, TextureEntry* apEntry, TextureHandle& arResult, const BSTextureDB::DBTraits::ArgsType& arUserArgs, bool abSearchIfNoStream);
        ErrorCode Demand(const char* apNameText, const ID& arNameID, TextureHandle& arResult, bool abCreateIfNotExist, const BSTextureDB::DBTraits::ArgsType& arUserArgs);

        unsigned char unknown010[0x70];
        TextureCache ECache;
        unsigned char unknown100[0x22500];
        EntryBucketQueue<TextureEntry, 64> ReleaseQueue;
        unsigned char unknown22c08[0x78];
    };

    // src: PDB 1.10.155 (class, bases, virtual slots)
    class IEntryDB
    {
    public:
        struct NotifyLoadDone;

        virtual ~IEntryDB();
        virtual void CancelLoads() = 0;
        virtual void FlushReleases() = 0;
        virtual bool DoLoadIfSameOrBetter(unsigned int auiPriority) = 0;
        virtual void DoMergeLoadsFromTo(unsigned int auiFrom, unsigned int auiTo) = 0;
        virtual unsigned int UserFlush(NotifyLoadDone* apNotify, unsigned int auiCount) = 0;

        unsigned char unknown008[0xf8];
    };

    extern EntryDB<BSTextureDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

    // src: PDB 1.10.155 (the database: its layout up to the members used)
    template <class TDBTraits>
    class EntryDB : public IEntryDB, public EntryDBBase<EntryDBTraits<TDBTraits, EntryDB<TDBTraits> > >
    {
    public:
        unsigned char unknown22d80[0x80];
    };
}

extern BSResource::EntryDB<BSTextureDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

namespace BSResource
{
    // src: PDB 1.10.155 (the resource handle type: its entry member, release and assignment)
    template <class TEntryType, class TEntryDBType>
    class RHandleType
    {
    public:
        RHandleType() : pEntry(0) {}
        ~RHandleType() { Release(pEntry); }

        static void Release(TEntryType* apEntry)
        {
            if (apEntry)
                BSTSingletonSDMBase_pinstanceS_BSTextureDB->Release(apEntry);
        }

        RHandleType& operator=(TEntryType* apEntry)
        {
            TEntryType* pOldEntry = pEntry;
            if (apEntry != pOldEntry)
            {
                pEntry = apEntry;
                Release(pOldEntry);
            }
            return *this;
        }

        bool operator==(TEntryType* apEntry) { return pEntry == apEntry; }
        TEntryType* operator->() const { return pEntry; }

        TEntryType* pEntry;
    };
}

namespace BSTextureStreamer
{
    // src: PDB 1.10.155 (struct, members, methods)
    struct TextureDescHeader
    {
        TextureDescHeader(unsigned short ausChunkOffset);
        ~TextureDescHeader();

        BSResource::ID ID;
        unsigned char ucDataFileIndex;
        unsigned char ucChunkCount;
        unsigned short usChunkOffset;
    };

    // src: PDB 1.10.155 (the chunk description)
    struct ChunkDesc
    {
        ChunkDesc();
        ~ChunkDesc();

        unsigned __int64 uiDataFileOffset;
        unsigned int uiSize;
        unsigned int uiUncompressedSize;
        unsigned short usMipFirst;
        unsigned short usMipLast;
        unsigned int uiPadding;
    };

    // src: PDB 1.10.155 (the streamed texture description and its constructor)
    template <class TNativeType>
    struct NativeDesc : public TextureDescHeader
    {
        NativeDesc() : TextureDescHeader(0), Info() { usChunkOffset = 0x18; }

        BSGraphics::TextureHeader Info;
        ChunkDesc ChunkA[4];
        BSFixedString StreamName;
    };

    bool GetDesc(const BSResource::ID& arID, NativeDesc<BSGraphics::TextureHeader>& arDesc);
    bool DemandLoadForHandle(const BSResource::TextureHandle& arHandle, const char* apName, const NativeDesc<BSGraphics::TextureHeader>& arDesc, bool abIsSRGB, unsigned int auiLoadLevel, bool abAllowDegrade);
}

void BSResource_REntryCache_NoOpFunctor_NiTexture(const BSResource::TextureEntry& arEntry); // src: PDB 1.10.155 0x140cb9e00
BSResource::ErrorCode BSTextureStreamer_WaitForStreamedHandle(const BSResource::TextureHandle& arHandle); // src: PDB 1.10.155 0x141caef40, BSTextureStreamer::WaitForStreamedHandle

// src: PDB 1.10.155 (the lookup closure's reader-pointer member and call operator; its own name is the compiler's)
class lambda_e172693833dabca52a34d69e587c0514
{
public:
    BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::ReaderHandlePolicy>* pReader;
};

// src: PDB 1.10.155 (DemandEntry of the texture database base)
inline BSResource::ErrorCode BSResource::EntryDBBase<BSResource::TextureTraits>::DemandEntry(const char* apNameText, BSResource::TextureEntry* apEntry, BSResource::TextureHandle& arResult, const BSTextureDB::DBTraits::ArgsType& arUserArgs, bool abSearchIfNoStream)
{
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> pcurr;
    BSResource::EntryDBBaseUtil::RequestAction eaction = BSResource::EntryDBBaseUtil::RA_NONE;
    BSResource::ErrorCode eResult = DemandEntryAction(apNameText, apEntry, pcurr, eaction, abSearchIfNoStream);
    arResult = apEntry;
    if (eaction == BSResource::EntryDBBaseUtil::RA_LOAD)
    {
        const char* pcName = apNameText;
        BSFixedString streamName;
        if (!pcName || !*pcName)
        {
            if (pcurr->DoGetName(streamName))
                pcName = streamName.QString();
        }
        BSTextureDB::DBTraits::Create(pcurr, pcName, arUserArgs, apEntry->Data);
        BSResource::EntryDBBaseUtil::PostDemandEntryAction(apEntry);
    }
    return eResult;
}

// src: PDB 1.10.155 (Demand of the texture database base)
inline BSResource::ErrorCode BSResource::EntryDBBase<BSResource::TextureTraits>::Demand(const char* apNameText, const BSResource::ID& arNameID, BSResource::TextureHandle& arResult, bool abCreateIfNotExist, const BSTextureDB::DBTraits::ArgsType& arUserArgs)
{
    BSResource::ErrorCode eResult = BSResource::EC_NOT_EXIST;
    BSResource::TextureEntry* pEntry = nullptr;
    if (abCreateIfNotExist)
    {
        pEntry = ECache.Acquire(arNameID, ns_BSTextureDB_Demand_BSResource::BSResource_REntryCache_NoOpFunctor_NiTexture);
    }
    else
    {
        pEntry = ECache.AcquireIfExist(arNameID);
        if (!pEntry)
        {
            BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::ReaderHandlePolicy> reader = BSResource::SDirectory2::GetReader();
            if (BSResource::SDirectory2::Exists(*reader, arNameID))
            {
                lambda_e172693833dabca52a34d69e587c0514 aReader;
                aReader.pReader = &reader;
                pEntry = ECache.Acquire(arNameID, aReader);
            }
        }
    }
    if (pEntry)
    {
        if (arResult == pEntry)
            arResult = nullptr;
        eResult = DemandEntry(apNameText, pEntry, arResult, arUserArgs, abCreateIfNotExist);
    }
    return eResult;
}

namespace BSTextureDB
{
    // src: PC_PDB_2019 0x141c96760
    BSResource::ErrorCode Demand(const BSResource::ID& arID, NiPointer<NiTexture>& arResult, bool abIsCubeMap, unsigned int auiLoadLevel, bool abReplicateCubeMap, bool abIsSRGB, bool aAllowDegrade)
    {
        BSResource::TextureHandle handle;
        arResult = 0;

        BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader> desc;

        BSResource::ErrorCode eResult;
        if (BSTextureStreamer::GetDesc(arID, desc))
        {
            eResult = BSResource::EC_UNSUPPORTED;
            BSResource::TextureEntry* pEntry = BSTSingletonSDMBase_pinstanceS_BSTextureDB->ECache.Acquire(arID, BSResource_REntryCache_NoOpFunctor_NiTexture);
            if (pEntry)
            {
                if (handle == pEntry)
                    handle = nullptr;
                eResult = BSResource::EntryDBBaseUtil::RequestUserCreateAction(pEntry);
            }
            handle = pEntry;
            if (eResult == BSResource::EC_NOT_EXIST)
            {
                if (BSTextureStreamer::DemandLoadForHandle(handle, 0, desc, abIsSRGB, auiLoadLevel, aAllowDegrade))
                    eResult = BSResource::EC_NONE;
                else
                    eResult = BSResource::EC_FILE_ERROR;
            }
            else if (eResult == BSResource::EC_BUSY)
            {
                eResult = BSTextureStreamer_WaitForStreamedHandle(handle);
            }
        }
        else
        {
            eResult = BSTSingletonSDMBase_pinstanceS_BSTextureDB->Demand(0, arID, handle, false, DBTraits::ArgsType(auiLoadLevel, abIsCubeMap, abReplicateCubeMap, false, abIsSRGB, aAllowDegrade));
        }

        if (eResult == BSResource::EC_NONE)
            arResult = handle->Data;

        return eResult;
    }
}
}   // namespace ns_BSTextureDB_Demand_BSResource
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x141c97ef0  bsmain/BSTextureDB.cpp:422
namespace ns_BSTextureDB_QueuedHandles_AddRequest_char {
// src: PC_PDB_2019 0x141c97ef0

class NiTexture;


namespace BSTextureDB { struct DBTraits {}; }

namespace BSResource {
enum ErrorCode {
    E_ERROR_NONE = 0,
    E_ERROR_BUSY = 6
};
struct EntryBase {
    uint64_t aHeader;
};
struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* apEntry);
};
template <class T, class ArgsT>
class Entry : public EntryBase {
public:
    T data;
};
template <class TraitsT>
class EntryDB;
template <class TraitsT, class DBT>
struct EntryDBTraits {
    struct CArgs {};
};
template <class EntryT>
class EntryQueue {
public:
    uint64_t aLinks[3];
    void Push(EntryT* apEntry);
};
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;

    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline RHandleType() : pEntry(0) {}
    __forceinline RHandleType(RHandleType&& arOther) : pEntry(arOther.pEntry) {
        arOther.pEntry = 0;
    }
    __forceinline ~RHandleType();
};

typedef Entry<NiPointer<NiTexture>, EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSTextureDB::DBTraits> > TargetHandle;

template <>
class EntryDB<BSTextureDB::DBTraits> {
public:
    uint64_t aStorage[0x22700 / 8];
    EntryBucketQueue<TargetEntry, 64> ReleaseQueue;
};
}

extern "C" BSResource::EntryDB<BSTextureDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}
}

namespace BSTextureDB {
BSResource::ErrorCode Request(const char* apName, BSResource::TargetHandle& arHandle, bool ab1, bool ab2, uint32_t aui3, uint32_t auiPriority, bool ab4, bool ab5, bool ab6);
}

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiCapacityAndFlags;
    uint32_t uiPad04;
    union {
        void* pHeap;
        uint8_t aLocal[N];
    };
    __forceinline void* GetData() {
        if (uiCapacityAndFlags & 0x80000000u) {
            return aLocal;
        }
        return pHeap;
    }
};

template <class T, class AllocT>
class BSTArray : public AllocT {
public:
    uint32_t uiSize;
    uint32_t Add(T&& arVal);
};

template <class DBT, uint32_t N>
class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        BSResource::TargetHandle hEntry;
        BSFixedString kName;
        int32_t iNextBusy;
        uint32_t uiPad14;

        __forceinline HandleEntry(BSResource::TargetHandle&& amHandle, BSFixedString&& amName)
            : hEntry(static_cast<BSResource::TargetHandle&&>(amHandle))
            , kName(static_cast<BSFixedString&&>(amName))
            , iNextBusy(-1)
        {}
    };

    uint64_t uiBase00;
    uint32_t uiBase08;
    uint16_t usBase0c;
    uint8_t ucBase0e;
    uint8_t ucPriority;
    uint64_t aBase10[(0x78 - 0x10) / 8];
    uint32_t uiBusyCount;
    uint32_t aPreArray[3];
    BSTArray<HandleEntry, BSTSmallArrayHeapAllocator<48> > aEntries;
    int32_t iFirstBusy;

    __forceinline void Add(BSResource::TargetHandle&& amHandle, bool abBusy, BSFixedString&& amName) {
        if (!amHandle.pEntry) {
            return;
        }
        uint32_t uiIdx = aEntries.Add(HandleEntry(static_cast<BSResource::TargetHandle&&>(amHandle), static_cast<BSFixedString&&>(amName)));
        if (abBusy) {
            ++uiBusyCount;
            static_cast<HandleEntry*>(aEntries.GetData())[uiIdx].iNextBusy = iFirstBusy;
            iFirstBusy = static_cast<int32_t>(uiIdx);
        }
    }
};

namespace BSTextureDB {
class QueuedHandles : public BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 2> {
public:
    void AddRequest(const char* apName, bool ab1, bool ab2, uint32_t aui3, bool ab4, bool ab5, bool ab6);
};
}

void BSTextureDB::QueuedHandles::AddRequest(const char* apNameText, bool abAllowSearch, bool abIsCubeMap, uint32_t auiLoadLevel, bool abReplicateCubeMap, bool abIsSRGB, bool aAllowDegrade) {
    BSResource::TargetHandle handle;
    BSResource::ErrorCode eErr = BSTextureDB::Request(apNameText, handle, abAllowSearch, abIsCubeMap, auiLoadLevel, ucPriority, abReplicateCubeMap, abIsSRGB, aAllowDegrade);
    switch (eErr) {
    case BSResource::E_ERROR_NONE:
        Add(static_cast<BSResource::TargetHandle&&>(handle), false, BSFixedString(apNameText));
        break;
    case BSResource::E_ERROR_BUSY:
        Add(static_cast<BSResource::TargetHandle&&>(handle), true, BSFixedString(apNameText));
        break;
    default:
        break;
    }
}
}   // namespace ns_BSTextureDB_QueuedHandles_AddRequest_char

// @f4 0x141c984c0  bsmain/BSTextureDB.cpp:355
namespace ns_BSTextureDB_StreamerRequest_ID {

class NiTexture;

namespace BSResource {
enum ErrorCode { kNotFound = 1 };
struct FileID {
    unsigned int uiFile;
    unsigned int uiExt;
};
struct ID : FileID {
    unsigned int uiDir;
};

template <class Traits> class EntryDB;
template <class Traits, class DB> struct EntryDBTraits {
    struct CArgs;
};
template <class T, class Args> class Entry;
template <class E, class DB> class RHandleType;
}

namespace BSGraphics {
struct TextureHeader {
    union {
        struct {
            uint16_t height;
            uint16_t width;
            uint8_t mipCount;
            uint8_t format;
            uint8_t flags;
            uint8_t tileMode;
        };
        uint64_t raw;
    };

    TextureHeader() : raw(0) {}
};
}

namespace BSTextureStreamer {
struct TextureDescHeader {
    BSResource::ID id;
    uint8_t dataFileIndex;
    uint8_t chunkCount;
    uint16_t chunkOffset;

    TextureDescHeader(unsigned short offset);
    ~TextureDescHeader();
};

struct ChunkDesc {
    uint64_t offset;
    uint32_t compressedSize;
    uint32_t uncompressedSize;
    uint16_t firstMip;
    uint16_t lastMip;

    ChunkDesc();
    ~ChunkDesc();
};

template <class Header> struct NativeDesc : TextureDescHeader {
    Header header;
    ChunkDesc chunks[4];
    BSFixedString name;

    NativeDesc() : TextureDescHeader(0)
    {
        chunkOffset = sizeof(TextureDescHeader) + sizeof(Header);
    }
};

typedef NativeDesc<BSGraphics::TextureHeader> TextureDesc;
bool GetDesc(const BSResource::ID& id, TextureDesc& desc);
}

namespace BSTextureDB {
struct DBTraits;
typedef BSResource::EntryDB<DBTraits> TextureDB;
typedef BSResource::EntryDBTraits<DBTraits, TextureDB> TextureTraits;
typedef BSResource::Entry<NiPointer<NiTexture>, TextureTraits::CArgs> TextureEntry;
typedef BSResource::RHandleType<TextureEntry, TextureDB> TextureHandle;

BSResource::ErrorCode StreamerRequestHelper(TextureHandle& handle, const BSTextureStreamer::TextureDesc& desc,
                                            const char* name, bool forceSRGB, unsigned int minLOD,
                                            unsigned int priority, bool allowDegrade);

// src: PC_PDB_2019 0x141c984c0
BSResource::ErrorCode StreamerRequest(TextureHandle& arHandle, const BSResource::ID& arID,
                                      bool abForceSRGB, unsigned int auiMinLOD,
                                      unsigned int auiPriority, bool aAllowDegrade)
{
    BSTextureStreamer::TextureDesc desc;
    BSResource::ErrorCode result = BSResource::kNotFound;
    if (BSTextureStreamer::GetDesc(arID, desc))
        result = StreamerRequestHelper(arHandle, desc, nullptr, abForceSRGB, auiMinLOD, auiPriority, aAllowDegrade);
    return result;
}
}
}   // namespace ns_BSTextureDB_StreamerRequest_ID

// @f4 0x141c99d10  bsmain/bstexturestreamertypes.h:137
namespace ns_BSTextureStreamer_NativeDesc_BSGraphics_TextureHeader_dtor {
// Binary header of a streamed texture.
namespace BSGraphics {
struct TextureHeader {
    uint64_t width;
    uint64_t height;
    uint64_t format;
};
}


namespace BSTextureStreamer {

// One chunk of a streamed texture.
class ChunkDesc {
public:
    ~ChunkDesc();
    uint64_t offset;
    uint64_t size;
    uint64_t data;
};

// Header shared by every texture descriptor.
class TextureDescHeader {
public:
    ~TextureDescHeader();
    uint64_t width;
    uint64_t height;
    uint64_t flags;
};

template <class T>
class NativeDesc : public TextureDescHeader {
public:
    ~NativeDesc() {}
    ChunkDesc chunks[4];
    BSFixedString name;
};

} // namespace BSTextureStreamer

template class BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>;
}   // namespace ns_BSTextureStreamer_NativeDesc_BSGraphics_TextureHeader_dtor

// @f4 0x141c9a720  bsmain/BSQueuedResourceCollection.h:150
namespace ns_BSQueuedResourceCollection_BSResource_EntryDB_BSTextureDB_DBTraits_2_Add {
class NiTexture;

namespace BSTextureDB { struct DBTraits {}; }

namespace BSResource {
struct EntryBase {
    uint64_t unk00;
};
struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* apEntry);
};
template <class T, class ArgsT>
class Entry : public EntryBase {
public:
    T data;
};
template <class TraitsT>
class EntryDB;
template <class TraitsT, class DBT>
struct EntryDBTraits {
    struct CArgs {};
};
template <class EntryT>
class EntryQueue {
public:
    uint64_t unk00[3];
    void Push(EntryT* apEntry);
};
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;

    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline RHandleType(RHandleType&& arOther) : pEntry(arOther.pEntry) {
        arOther.pEntry = 0;
    }
    __forceinline ~RHandleType();
};

typedef Entry<NiPointer<NiTexture>, EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSTextureDB::DBTraits> > TargetHandle;

template <>
class EntryDB<BSTextureDB::DBTraits> {
public:
    uint8_t unk00[0x22700];
    EntryBucketQueue<TargetEntry, 64> ReleaseQueue;
};
}

extern "C" BSResource::EntryDB<BSTextureDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}
}

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiCapacityAndFlags;
    uint32_t unk04;
    union {
        void* pHeap;
        uint8_t aLocal[N];
    };
    __forceinline void* GetData() {
        if (uiCapacityAndFlags & 0x80000000u) {
            return aLocal;
        }
        return pHeap;
    }
};

template <class T, class AllocT>
class BSTArray : public AllocT {
public:
    uint32_t uiSize;
    uint32_t Add(T&& arVal);
};

template <class DBT, uint32_t N>
class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        BSResource::TargetHandle hEntry;
        BSFixedString kName;
        int32_t iNextBusy;
        uint32_t unk14;

        __forceinline HandleEntry(BSResource::TargetHandle&& amHandle, BSFixedString&& amName)
            : hEntry(static_cast<BSResource::TargetHandle&&>(amHandle))
            , kName(static_cast<BSFixedString&&>(amName))
            , iNextBusy(-1)
        {}
    };

    uint8_t unk00[0x78];
    uint32_t uiBusyCount;
    uint8_t unk7C[0x0c];
    BSTArray<HandleEntry, BSTSmallArrayHeapAllocator<48> > aEntries;
    int32_t iFirstBusy;

    void Add(BSResource::TargetHandle&& amHandle, bool abBusy, BSFixedString&& amName);
};

// src: PC_PDB_2019 0x141c9a720
template <>
void BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 2>::Add(
    BSResource::TargetHandle&& amHandle, bool abBusy, BSFixedString&& amName)
{
    if (!amHandle.pEntry) {
        return;
    }
    uint32_t uiIdx = aEntries.Add(HandleEntry(static_cast<BSResource::TargetHandle&&>(amHandle), static_cast<BSFixedString&&>(amName)));
    if (abBusy) {
        ++uiBusyCount;
        static_cast<HandleEntry*>(aEntries.GetData())[uiIdx].iNextBusy = iFirstBusy;
        iFirstBusy = static_cast<int32_t>(uiIdx);
    }
}
}   // namespace ns_BSQueuedResourceCollection_BSResource_EntryDB_BSTextureDB_DBTraits_2_Add

// @f4 0x141c9b050  bsresource/BSResourceEntryDB.h:976
namespace ns_BSResource_EntryDBBase_EmptyLoadQueue_BSTextureDB {
// src: PDB 1.10.155


class NiTexture;
namespace BSTextureDB { struct DBTraits {}; }

namespace BSResource {
struct EntryBase {};

template <class DBTraitsT>
class EntryDB {};

template <class DBTraitsT, class EntryDBT>
struct EntryDBTraits {
    struct CArgs {
        uint64_t unk00;
        bool unk08;
        uint8_t unk09[7];
        BSFixedString name;
        __forceinline CArgs() : unk00(0), unk08(true) {}
    };
};

template <class DataT, class ArgsT>
class Entry : public EntryBase {};

template <class EntryT, class EntryDBT>
class RHandleType {};

template <class HandleT, unsigned int N>
class Streamer {
public:
    typedef Entry<NiPointer<NiTexture>, EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits>>::CArgs> EntryT;
    typedef EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits>>::CArgs ArgsT;
    EntryT* PopBestRequest(ArgsT& args);
};

template <class EntryT>
class EntryQueue {
public:
    uint8_t unk00[0x18];
    void Push(EntryT* pEntry);
};

class EntryDBBaseUtil {
public:
    enum TryFailAction {
        kAction0 = 0,
        kAction1 = 1
    };
    static TryFailAction TryFailEntryAction(EntryBase* pEntry);
};

template <class EntryT, unsigned int N>
struct EntryBucketQueue {
    EntryQueue<EntryT> buckets[N];
    volatile uint32_t uiStep;
    __forceinline void Push(EntryT* pEntry) {
        uint32_t s = uiStep + (N - 1U);
        buckets[static_cast<size_t>(s) & (N - 1U)].Push(pEntry);
    }
};

template <class TraitsT>
class EntryDBBase {
public:
    typedef Entry<NiPointer<NiTexture>, typename TraitsT::CArgs> EntryT;
    uint8_t unk00[0x100];
    Streamer<RHandleType<EntryT, EntryDB<BSTextureDB::DBTraits>>, 1024> streamer;
    uint8_t unk101[140800 - 0x101];
    EntryBucketQueue<EntryT, 64> loadQueue;

    void EmptyLoadQueue();
};
}

template <>
void BSResource::EntryDBBase<BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>>::EmptyLoadQueue() {
    typedef EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits>>::CArgs ArgsT;
    ArgsT cargs;
    while (EntryT* entry = streamer.PopBestRequest(cargs)) {
        if (EntryDBBaseUtil::TryFailEntryAction(entry) == EntryDBBaseUtil::kAction1) {
            loadQueue.Push(entry);
        }
    }
}
}   // namespace ns_BSResource_EntryDBBase_EmptyLoadQueue_BSTextureDB

// @f4 0x141c9b4f0  bsresource/bsresourcestreamer.h:598
namespace ns_BSResource_Streamer_PopBestRequest_NiTexture {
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
    uint8_t b4;
    uint8_t b5;
    uint8_t b6;
    uint8_t b7;
    uint8_t b8;
    BSFixedString str;
};

} // namespace BSResource

extern bool BSResource_Streamer_ConsumeToSchedule_NiTexture(void* streamer, BSResource::StreamRequest** appDeadHead);
extern BSResource::StreamRequest* BSResource_Streamer_PruneHeadProcessed_NiTexture(void* streamer, BSResource::StreamRequest** appDeadHead);
extern void* BSFixedString_operator_assign(void* dst, const void* src);
extern void BSTIntrusiveRBTree_Remove_NiTexture(BSResource::StreamRequest* pReq);
extern void BSResource_Streamer_ReleaseRequestList_NiTexture(void* streamer, BSResource::StreamRequest*& arpDeadHead);

inline BSResource::BSFixedString& BSResource::BSFixedString::operator=(const BSResource::BSFixedString& rhs) {
    BSFixedString_operator_assign(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer {
    uint8_t pad00[0x4000];
    StreamRequest aRequests[1];
    uint8_t padMid[0x183c0];
    CArgs aArgs[1024];
    LightLock kLock;
    uint8_t padLock[0x8c];
    StreamRequest* pBestNode;
    StreamRequest* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry* PopBestRequest(CArgs* apArgs);
};

// Pops the highest-priority stream request from the streamer queue.
// src: PC_PDB_2019 0x141c9b4f0
Entry* Streamer::PopBestRequest(CArgs* arArgsResult) {
    Entry* pResult = 0;
    StreamRequest* pdead = 0;

    BSResource_Streamer_ConsumeToSchedule_NiTexture(this, &pdead);
    do {
        {
            AutoLightLock guard(kLock);
            StreamRequest* pReq = BSResource_Streamer_PruneHeadProcessed_NiTexture(this, &pdead);
            if (pReq) {
                pResult = pReq->pEntry;
                *arArgsResult = aArgs[(uint32_t)(pReq - aRequests)];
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
                BSTIntrusiveRBTree_Remove_NiTexture(pReq);
                StreamRequest** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest* oldHead = pdead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pdead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && BSResource_Streamer_ConsumeToSchedule_NiTexture(this, &pdead));

    BSResource_Streamer_ReleaseRequestList_NiTexture(this, pdead);
    return pResult;
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_PopBestRequest_NiTexture

// @f4 0x141c9b6d0  bsresource/BSResourceEntryDB.h:947
namespace ns_BSResource_EntryDBBase_PopIfSameOrBetter_BSTextureDB {
// Finds the entries registered under id in the list at +0x100 and offers each to BSResource_EntryDBBase_LoadEntryFromQueue_BSTextureDB until one is taken.
// Returns whether any entry was found.

// src: symbol map (destructor bound at 0x141b41e60)
class BSFixedString
{
public:
    ~BSFixedString();

    void* data;
};

void BSFixedString_ctor(BSFixedString* string);   // empty-string constructor (placeholder until shared)

struct SearchState
{
    SearchState() : current(NULL), first(true) { BSFixedString_ctor(&name); }

    void* current;         // 00
    bool first;            // 08
    BSFixedString name;    // 10
};

void* BSResource_Streamer_PopRequestIfSameOrBetter_NiTexture(void* list, uint32_t id, SearchState* state);

class Owner
{
public:
    bool BSResource_EntryDBBase_LoadEntryFromQueue_BSTextureDB(void* entry, SearchState* state, bool flag);
    bool BSResource_EntryDBBase_PopIfSameOrBetter_BSTextureDB(uint32_t id, bool flag);

    char pad[0x100];
    char list[8];          // 100
};

bool Owner::BSResource_EntryDBBase_PopIfSameOrBetter_BSTextureDB(uint32_t aPriority, bool abSkipIfBusy)
{
    SearchState cargs;
    void* entry = BSResource_Streamer_PopRequestIfSameOrBetter_NiTexture(list, aPriority, &cargs);
    bool found = entry != NULL;
    if (found && !BSResource_EntryDBBase_LoadEntryFromQueue_BSTextureDB(entry, &cargs, abSkipIfBusy))
    {
        while ((entry = BSResource_Streamer_PopRequestIfSameOrBetter_NiTexture(list, aPriority, &cargs)) != NULL)
        {
            if (BSResource_EntryDBBase_LoadEntryFromQueue_BSTextureDB(entry, &cargs, abSkipIfBusy))
                break;
        }
    }
    return found;
}
}   // namespace ns_BSResource_EntryDBBase_PopIfSameOrBetter_BSTextureDB

// @f4 0x141c9c0c0  bsresource/bsresourcestreamer.h:460
namespace ns_BSResource_Streamer_Request_NiTexture {
namespace BSStringPool { class Entry; }


class NiTexture;

namespace BSTextureDB {
    struct DBTraits {
        struct ArgsType {
            ArgsType(const ArgsType& arOther)
                : uiUnknown00(arOther.uiUnknown00), bUnknown04(arOther.bUnknown04), bUnknown05(arOther.bUnknown05),
                  bUnknown06(arOther.bUnknown06), bUnknown07(arOther.bUnknown07), bUnknown08(arOther.bUnknown08) {}

            unsigned int uiUnknown00;   // meaning unknown
            bool bUnknown04;            // meaning unknown
            bool bUnknown05;            // meaning unknown
            bool bUnknown06;            // meaning unknown
            bool bUnknown07;            // meaning unknown
            bool bUnknown08;            // meaning unknown
        };
    };
}

class StreamBase {
public:
    virtual void UnknownVirtual00();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual unsigned long long GetSize();     // guess
};

namespace BSResource {
    template<class Traits> class EntryDB;
    template<class Value, class Args> class Entry;

    template<class Traits, class DB> struct EntryDBTraits {
        struct CArgs {
            typename Traits::ArgsType Args;
            BSFixedString Name;
        };
    };

    typedef EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> > TextureTraits;

    template<class Value>
    class Entry<Value, TextureTraits::CArgs> {
    public:
        Value pValue;                      // meaning unknown
        unsigned long long uiUnknown08;    // meaning unknown
        StreamBase* pStream;
    };

    template<class EntryType, class DB> class RHandleType {};
}

namespace BSResource {
    template<class Handle, unsigned int N> struct StreamerTraits {
        struct __declspec(align(64)) StreamRequest {
            long long iUnknown00;             // meaning unknown
            long long iUnknown08;             // meaning unknown
            unsigned long long uiUnknown10;   // meaning unknown
            unsigned long long uiUnknown18;   // meaning unknown
            unsigned long long uiUnknown20;   // meaning unknown
            unsigned long long uiUnknown28;   // meaning unknown
            unsigned long long uiUnknown30;   // meaning unknown
            void* pEntry;
        };
    };

    template<class Handle, unsigned int N> class Streamer;
}

namespace BSTLocklessQueue {
    template<class T, unsigned int N, unsigned int M> class PtrMultiProdCons {
    public:
        T* apTable[N];
        __declspec(align(128)) unsigned int uiUnknown0;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown1;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown2;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown3;   // meaning unknown

        T* Next();
        void Add(T* apItem);
    };

    template<class Ptr, class T, unsigned int N, unsigned int M> class ObjQueueBase {
    public:
        T aEntries[N];
        Ptr kFree;
        Ptr kUsed;
    };

    template<class T, unsigned int N, unsigned int M>
    class ObjMultiProdCons : public ObjQueueBase<PtrMultiProdCons<T, 2 * N, M>, T, N, M> {};
}

namespace BSResource {
    typedef RHandleType<Entry<NiPointer<NiTexture>, TextureTraits::CArgs>, EntryDB<BSTextureDB::DBTraits> > TextureHandle;

    template<>
    class __declspec(align(128)) Streamer<TextureHandle, 1024> {
    public:
        typedef StreamerTraits<TextureHandle, 1024>::StreamRequest StreamRequest;
        typedef TextureTraits::CArgs CArgs;

        bool Request(Entry<NiPointer<NiTexture>, CArgs>* apEntry, unsigned int aPriority, const CArgs& arArgs);

        StreamRequest* pTableA[2048];
        BSTLocklessQueue::ObjMultiProdCons<StreamRequest, 1024, 0> Queue;
        CArgs CArgsA[1024];
        unsigned int SchedProtect;
        StreamRequest RescheduleSearchRequest;
        long IDGen;
        StreamRequest* pRoot;
        StreamRequest* pLowest;
        StreamRequest* pTombstone;
        unsigned int TableActive;
    };
}

// src: PC_PDB_2019 0x141c9c0c0
bool BSResource::Streamer<BSResource::TextureHandle, 1024>::Request(Entry<NiPointer<NiTexture>, CArgs>* apEntry, unsigned int aPriority, const CArgs& arArgs)
{
    StreamRequest* pRequest = Queue.kUsed.Next();
    bool bResult = false;
    if (pRequest) {
        new (&CArgsA[static_cast<unsigned int>(pRequest - Queue.aEntries)]) CArgs(arArgs);

        unsigned int uiID = _InterlockedIncrement(&IDGen);
        unsigned long long uiSize = apEntry->pStream ? apEntry->pStream->GetSize() : 0;

        pRequest->pEntry = apEntry;
        pRequest->uiUnknown30 = 0;
        pRequest->iUnknown00 = (static_cast<unsigned long long>(aPriority) << 32) | (uiSize >> 32);
        pRequest->iUnknown08 = (uiSize << 32) | uiID;
        Queue.kFree.Add(pRequest);
        bResult = true;
    }
    return bResult;
}
}   // namespace ns_BSResource_Streamer_Request_NiTexture
