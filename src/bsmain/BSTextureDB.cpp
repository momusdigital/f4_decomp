// Functions of bsmain/BSTextureDB in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiTransform.h"
#include <stdint.h>
#include <xmmintrin.h>
#include "Setting.h"
#include <type_traits>
#include <string.h>
#include <intrin.h>
#include <new>
#include "NiObject.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include <atomic>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "shared/BSTAtomicValue.h"
#include "shared/Bucket.h"
#include "shared/Ctrl.h"
#include "shared/EntryNode.h"
#include "shared/FixedString.h"
#include "shared/Group.h"
#include "shared/HandleOwner.h"
#include "shared/ResourceId.h"
#include "shared/Token.h"
#include "shared/VolInt.h"
#include "BSTSingletonImplicit.h"
#include "NiPointer.h"
#include "enums/BSContainer.h"
#include "enums/BSResource.h"

// @f4 0x141c95c20  bsmain/BSTextureDB.cpp:143
namespace ns_BSTextureDB_DBTraits_IsReleasable {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x2c];
    Object3* m38; // +0x38
};

struct Object3
{
    uint8_t pad0[0x34];
    int m34; // +0x34
};

extern __declspec(thread) unsigned char BSTextureDB_bForceRelease;

bool BSTextureDB_DBTraits_IsReleasable(void* __formal, Object* arpTexture)
{
    if (BSTextureDB_bForceRelease == 0 && arpTexture->m0 != 0)
    {
        if (arpTexture->m0->m8 == 1)
        {
            if (!(arpTexture->m0->m38 != 0 && arpTexture->m0->m38->m34 != 1))
            {
                goto L_40;
            }
        }
        return false;
    }
    L_40: ;
    return true;
}
}   // namespace ns_BSTextureDB_DBTraits_IsReleasable

// @f4 0x141c95d10  bsmain/BSTextureDB.cpp:26
namespace ns_BSTextureDB_NameContext_ctor {
void* BSResource_PrepareName(void* apBuffer, int aiSize, const char* apName, const char* apPrefix);

void* BSTextureDB_NameContext_ctor(char* apThis, const char* apNameText)
{
	*reinterpret_cast<void**>(apThis + 0x108) = BSResource_PrepareName(apThis, 0x104, apNameText, "textures\\");
	return apThis;
}
}   // namespace ns_BSTextureDB_NameContext_ctor

// @f4 0x141c95d50  bsmain/BSTextureDB.cpp:28
// Does nothing (an empty override or callback).
void BSTextureDB_NameContext_dtor()
{
}

// @f4 0x141c95e90  bsmain/BSTextureDB.cpp:216
namespace ns_BSTextureDB_KillSDM {
extern __declspec(thread) uint8_t BSTextureDB_bForceRelease;

// src: reasoned name from the thread-local allocation context override.
struct ScopedAllocationContext {
    uint32_t previous;

    void Enter(uint32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

namespace BSResource {
    class IEntryDB;
    struct EntryBase;
    bool UnregisterDBExtension(uint32_t extensionID, IEntryDB*& database); // src: PC_PDB_2019 0x141b7d3d0

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* entry); // src: PC_PDB_2019 0x141b6e100
    };
}

// src: PC_PDB_2019 0x14036d3e0 for the type, reasoned names for the extension registrations.
namespace BSTextureDB {
    struct ExtensionRegistration {
        uint32_t baseID;
        uint32_t extensionID;
        uint32_t fallbackID;
    };

    struct TextureIDs {
        ExtensionRegistration dds;
        ExtensionRegistration tga;
        ExtensionRegistration bgsm;
    };

    void KillSDM();
}


// src: reasoned names from entry queue and cache shutdown.
struct TextureEntryQueue {
    BSResource::EntryBase* head;
    BSResource::EntryBase* tail;
    uint64_t count;

    void BSResource_EntryQueue_Push_NiTexture(BSResource::EntryBase* entry);
};

struct TextureEntryBucketQueue {
    enum { BucketCount = 64 };
    TextureEntryQueue queues[BucketCount];
    uint32_t current;

    TextureEntryQueue& BucketAtOffset(int32_t offset)
    {
        const uint32_t absoluteIndex = current + (BucketCount + offset);
        const uint32_t cycleStart = absoluteIndex & ~(BucketCount - 1u);
        return queues[absoluteIndex ^ cycleStart];
    }
};

struct TextureEntryStore;

struct ReleaseQueuedEntries {
    TextureEntryStore* store;
};

struct FindReleasableEntry {
    bool* found;
    BSResource::EntryBase** entry;
};

class Lock {
public:
    void WithReadLock(void* callback);
};

void BSResource_EntryBucketQueue_Process_lambda_592d2cd0(TextureEntryBucketQueue* queue, ReleaseQueuedEntries* callback);

struct TextureEntryStore {
    std::aligned_storage<0x80, 8>::type entryPool;
    Lock cacheLock;
    std::aligned_storage<0x22578, 8>::type cacheStorage;
    TextureEntryBucketQueue releaseQueue;
};

class TextureEntryDB {
public:
    virtual ~TextureEntryDB();
    virtual void Flush();

    std::aligned_storage<0xf8, 8>::type databaseState;
    TextureEntryStore store;

    void ReleaseEntry(BSResource::EntryBase* entry)
    {
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(entry)) {
            store.releaseQueue.BucketAtOffset(-1).BSResource_EntryQueue_Push_NiTexture(entry);
        }
    }
};

class NiTextureDBForwarded {
public:
    virtual ~NiTextureDBForwarded();
};

extern TextureEntryDB* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern NiTextureDBForwarded* BSTextureDB_pNiTextureDB;
extern NiTextureDBForwarded* ITextureDB_pHandler;

// src: PC_PDB_2019 0x141c95e90
void BSTextureDB::KillSDM()
{
    ScopedAllocationContext context;
    context.Enter(17);

    BSResource::IEntryDB* pDB;
    BSResource::UnregisterDBExtension(BSTSingletonImplicit<TextureIDs>::QInstance().bgsm.extensionID, pDB);
    BSResource::UnregisterDBExtension(BSTSingletonImplicit<TextureIDs>::QInstance().tga.extensionID, pDB);
    BSResource::UnregisterDBExtension(BSTSingletonImplicit<TextureIDs>::QInstance().dds.extensionID, pDB);

    BSTSingletonSDMBase_pinstanceS_BSTextureDB->Flush();
    TextureEntryDB* database = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
    const uint8_t previousDrainMode = BSTextureDB_bForceRelease;
    BSTextureDB_bForceRelease = 1;
    TextureEntryStore* store = &database->store;
    TextureEntryBucketQueue* releaseQueue = &store->releaseQueue;
    ReleaseQueuedEntries drain = {store};
    size_t passes = TextureEntryBucketQueue::BucketCount;
    do {
        BSResource_EntryBucketQueue_Process_lambda_592d2cd0(releaseQueue, &drain);
    } while (--passes);
    BSTextureDB_bForceRelease = previousDrainMode;

    bool found;
    BSResource::EntryBase* entry;
    memset(&found, 0, sizeof(found));
    FindReleasableEntry finder = {&found, &entry};
    entry = nullptr;
    BSTSingletonSDMBase_pinstanceS_BSTextureDB->store.cacheLock.WithReadLock(&finder);
    if (entry) {
        BSTSingletonSDMBase_pinstanceS_BSTextureDB->ReleaseEntry(entry);
    }

    if (BSTSingletonSDMBase_pinstanceS_BSTextureDB) {
        BSTSingletonSDMBase_pinstanceS_BSTextureDB->~TextureEntryDB();
        BSTSingletonSDMBase_pinstanceS_BSTextureDB = nullptr;
    }

    NiTextureDBForwarded* owner = BSTextureDB_pNiTextureDB;
    if (owner == ITextureDB_pHandler && owner) {
        ITextureDB_pHandler = nullptr;
    }
    delete owner;

    context.Leave();
}
}   // namespace ns_BSTextureDB_KillSDM

// @f4 0x141c96040  bsmain/BSTextureDB.cpp:566
namespace ns_BSTextureDB_Request_char {

class NiTexture;

namespace BSResource
{
    enum ErrorCode
    {
        RC_OK = 0,
        RC_NOT_FOUND = 1,
        RC_PENDING = 6
    };

    // The resource-name hash of a file (directory, name and extension).
    struct ID
    {
        ID(const char* apNameText);

        uint32_t uiFile;   // 0x00
        uint32_t uiExt;    // 0x04
        uint32_t uiDir;    // 0x08
    };

    const char* PrepareName(char* apBuffer, unsigned int auiBufferSize, const char* apNameText, const char* apPrefix);

    // A file name made ready for lookup (lower case, with the directory prefix) in a buffer of its own.
    struct PreparedName
    {
        PreparedName(const char* apNameText, const char* apPrefix) { pName = PrepareName(cBuffer, sizeof(cBuffer), apNameText, apPrefix); }

        char cBuffer[260];
        const char* pName;
    };

    template <class Traits, class DB>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class T, class Args>
    class Entry;

    template <class EntryT, class DB>
    class RHandleType
    {
    public:
        RHandleType& operator=(EntryT* apEntry);

        EntryT* pEntry;
    };

    template <class Traits>
    class EntryDB;

    template <class DBTraitsT>
    class EntryDBBase;
}

namespace BSTextureDB
{
    struct DBTraits
    {
        // How the texture is loaded.
        class ArgsType
        {
        public:
            ArgsType(uint32_t auiLoadLevel, bool abIsCubeMap, bool abReplicateCubeMap, bool abIsSRGB, bool aAllowDegrade)
                : uiLoadLevel(auiLoadLevel), bIsCubeMap(abIsCubeMap), bReplicateCubeMap(abReplicateCubeMap), bReserved(false), bIsSRGB(abIsSRGB),
                bAllowDegrade(aAllowDegrade)
            {
            }

            uint32_t uiLoadLevel;      // 0x00
            bool bIsCubeMap;           // 0x04
            bool bReplicateCubeMap;    // 0x05
            bool bReserved;            // 0x06
            bool bIsSRGB;              // 0x07
            bool bAllowDegrade;        // 0x08
        };
    };

    typedef BSResource::EntryDB<DBTraits> DB;
    typedef BSResource::EntryDBTraits<DBTraits, DB> Traits;
    typedef BSResource::Entry<NiPointer<NiTexture>, Traits::CArgs> EntryType;
    typedef BSResource::RHandleType<EntryType, DB> HandleType;

    BSResource::ErrorCode StreamerRequest(HandleType& aResult, const char* apNameText, bool abIsSRGB, unsigned int auiLoadLevel,
        unsigned int auiPriority, bool aAllowDegrade);
    BSResource::ErrorCode Request(const char* apNameText, HandleType& aResult, bool abAllowSearch, bool abIsCubeMap, unsigned int auiLoadLevel,
        unsigned int auiPriority, bool abReplicateCubeMap, bool abIsSRGB, bool aAllowDegrade);
}

extern void (*BSResource_IEntryDB_QRequestQueuedCB_instance)();             // called when a request has to wait (PC_PDB_2019: instance)

namespace BSResource
{
    template <>
    class EntryDBBase<EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> > >
    {
        friend class EntryDB<BSTextureDB::DBTraits>;

    private:
        ErrorCode Request(const char* apNameText, const ID& arID, BSTextureDB::HandleType& aResult, bool abAllowSearch, unsigned int auiPriority,
            const BSTextureDB::DBTraits::ArgsType& arArgs);
    };

    template <>
    class EntryDB<BSTextureDB::DBTraits>
    {
    public:
        ErrorCode Request(const char* apNameText, BSTextureDB::HandleType& aResult, bool abAllowSearch, unsigned int auiPriority,
            const BSTextureDB::DBTraits::ArgsType& arArgs)
        {
            const ErrorCode eResult = kBase.Request(apNameText, ID(apNameText), aResult, abAllowSearch, auiPriority, arArgs);
            if (eResult == RC_PENDING)
                BSResource_IEntryDB_QRequestQueuedCB_instance();
            return eResult;
        }

        char cStreamData[0x100];
        EntryDBBase<EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> > > kBase;   // 0x100
    };
}

extern BSTextureDB::DB* BSTSingletonSDMBase_pinstanceS_BSTextureDB;      // the texture database (PC_PDB_2019: pinstanceS)

// Requests a texture by file name: through the streamer first, then from the texture database.
// src: PC_PDB_2019 0x141c96040
BSResource::ErrorCode BSTextureDB::Request(const char* apNameText, HandleType& aResult, bool abAllowSearch, bool abIsCubeMap, unsigned int auiLoadLevel,
    unsigned int auiPriority, bool abReplicateCubeMap, bool abIsSRGB, bool aAllowDegrade)
{
    if (!apNameText || !*apNameText)
        return BSResource::RC_NOT_FOUND;

    const BSResource::PreparedName ctx(apNameText, "textures\\");
    if (!abIsCubeMap)
        abIsCubeMap = strstr(ctx.pName, "_e.dd") != 0;

    BSResource::ErrorCode eResult = StreamerRequest(aResult, ctx.pName, abIsSRGB, auiLoadLevel, auiPriority, aAllowDegrade);
    if (eResult == BSResource::RC_NOT_FOUND)
    {
        eResult = BSTSingletonSDMBase_pinstanceS_BSTextureDB->Request(ctx.pName, aResult, abAllowSearch, auiPriority,
            DBTraits::ArgsType(auiLoadLevel, abIsCubeMap, abReplicateCubeMap, abIsSRGB, aAllowDegrade));
    }
    if (eResult != BSResource::RC_OK && eResult != BSResource::RC_PENDING)
        aResult = 0;
    return eResult;
}
}   // namespace ns_BSTextureDB_Request_char

// @f4 0x141c96380  bsmain/BSTextureDB.cpp:644
namespace ns_BSTextureDB_RequestStreamerPrefetch {
void BSTextureDB_StreamerRequest_char(void* b, void* a, bool f, void* d, void* e, bool g);

void BSTextureDB_RequestStreamerPrefetch(void* apNameText, void* aResult, void* abIsCubeMap, void* auiLoadLevel, void* auiPriority, bool abIsSRGB, bool aAllowDegrade)
{
    BSTextureDB_StreamerRequest_char(aResult, apNameText, abIsSRGB, auiLoadLevel, auiPriority, aAllowDegrade);
}
}   // namespace ns_BSTextureDB_RequestStreamerPrefetch

// @f4 0x141c96fb0  bsmain/BSTextureDB.cpp:884
namespace ns_BSTextureDB_GetDBID {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

struct BSSafeSleep {
  unsigned attempts;
  BSSafeSleep() throw() : attempts(0) {}
  void wait() throw() {
    if (attempts < 10000) {
      ++attempts;
      Sleep(0);
    } else
      Sleep(1);
  }
};

namespace BSResource {
const char *PrepareName(char *apBuffer, unsigned int auiBufferSize, const char *apName, const char *apPrefix) throw();
struct FileID {
  unsigned uiFile, uiExt;
  unsigned __int64 Key() const throw() { return ((unsigned __int64)uiExt << 32) | uiFile; }
  bool operator==(const FileID &r) const throw() { return Key() == r.Key(); }
  FileID &operator=(const FileID &r) throw() {
    unsigned __int64 key = r.Key();
    uiFile = (unsigned)key;
    uiExt = (unsigned)(key >> 32);
    return *this;
  }
};
struct ID : FileID {
  unsigned uiDir;
  ID(const char *apName) throw();
  ID &operator=(const ID &r) throw() {
    uiDir = r.uiDir;
    FileID::operator=(r);
    return *this;
  }
  bool operator==(const ID &r) const throw() { return FileID::operator==(r) & (uiDir == r.uiDir); }
};
struct EntryBase {
  ID NameID;
  BSTAtomicValue<volatile unsigned> Ctrl;
};
template <class Storage, class Args> struct Entry : EntryBase {};
struct DAP {};
template <class S, class A, class Policy, unsigned Count>
struct EntryCacheTraits {
  typedef Entry<S, A> ResourceEntry;
};
template <class T> struct EntryDB;
template <class D, class T> struct EntryDBTraits {
  struct CArgs;
};
template <class Traits> struct REntryCache {
  typedef typename Traits::ResourceEntry ResourceEntry;
  BSTAtomicValue<volatile unsigned> Ctrl;
  void AcquireReadCtrl(BSSafeSleep &arSleeper) throw() {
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
};
namespace SDirectory2 {
class Cursor;
struct ReaderHandlePolicy;
bool Exists(Cursor &arCursor, const ID &arID) throw();
struct HandlePolicy {
  static void ReleaseReader(Cursor *apPtr) throw();
};
} // namespace SDirectory2
} // namespace BSResource

template <class T, class Policy> class BSTSmartPointer {
public:
  T *pPtr;
  ~BSTSmartPointer() throw() { BSResource::SDirectory2::HandlePolicy::ReleaseReader(pPtr); }
  T &operator*() const throw() { return *pPtr; }
};

namespace BSResource {
namespace SDirectory2 {
BSTSmartPointer<Cursor, ReaderHandlePolicy> GetReader() throw();
}
} // namespace BSResource

class NiTexture;
namespace BSTextureDB {
struct DBTraits;
}
namespace BSTextureStreamer {
bool ExistsIn(const BSResource::ID &arID) throw();
}
namespace BSResource {
typedef EntryCacheTraits<
    NiPointer<NiTexture>,
    EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> >::CArgs,
    DAP, 64>
    Traits;
typedef Traits::ResourceEntry ResourceEntry;
typedef REntryCache<Traits> Cache;
} // namespace BSResource

extern BSResource::ResourceEntry BSResource_REntryCache_deadbeef_NiTexture;
BSResource::ResourceEntry **BSResource_REntryCache_Search_NiTexture(BSResource::Cache *, const BSResource::ID &, BSResource::ResourceEntry *) throw();

struct TextureDBStandIn {
  char pad[0x180];
  BSResource::Cache kCache;
};
extern TextureDBStandIn *BSTSingletonSDMBase_pinstanceS_BSTextureDB;

namespace BSTextureDB {
// src: PC_PDB_2019 0x141c96fb0
bool GetDBID(const char *apName, BSResource::ID &arResultID) {
  struct {
    char acBuffer[260];
    const char *pName;
  } ctx;
  ctx.pName = BSResource::PrepareName(ctx.acBuffer, 260, apName, "textures\\");
  BSResource::ID nameID(ctx.pName);
  bool bResult = true;
  if (!BSTextureStreamer::ExistsIn(nameID)) {
    BSResource::Cache *pCache = &BSTSingletonSDMBase_pinstanceS_BSTextureDB->kCache;
    BSSafeSleep spins;
    pCache->AcquireReadCtrl(spins);
    unsigned state = 0x60000000;
    BSResource::ResourceEntry **slot = BSResource_REntryCache_Search_NiTexture(pCache, nameID, &BSResource_REntryCache_deadbeef_NiTexture);
    if (slot) {
      BSResource::ResourceEntry *pEntry = *slot;
      if (pEntry && pEntry != &BSResource_REntryCache_deadbeef_NiTexture && pEntry->NameID == nameID)
        state = pEntry->Ctrl.value & 0x70000000;
    }
    pCache->Ctrl.decrement();
    if (state == 0x60000000) {
      bool bExists = BSResource::SDirectory2::Exists(*BSResource::SDirectory2::GetReader(), nameID);
      if (!bExists)
        bResult = false;
    }
  }
  if (bResult)
    arResultID = nameID;
  return bResult;
}
} // namespace BSTextureDB
}   // namespace ns_BSTextureDB_GetDBID

// @f4 0x141c97190  bsmain/BSTextureDB.cpp:181
namespace ns_BSTextureDB_ExistsIn_char {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

struct BSSafeSleep {
  unsigned attempts;
  BSSafeSleep() throw() : attempts(0) {}
  void wait() throw() {
    if (attempts < 10000) {
      ++attempts;
      Sleep(0);
    } else
      Sleep(1);
  }
};

namespace BSResource {
const char *PrepareName(char *apBuffer, unsigned int auiBufferSize, const char *apName, const char *apPrefix) throw();
struct FileID {
  unsigned uiFile, uiExt;
  unsigned __int64 Key() const throw() { return ((unsigned __int64)uiExt << 32) | uiFile; }
  bool operator==(const FileID &r) const throw() { return Key() == r.Key(); }
  FileID &operator=(const FileID &r) throw() {
    unsigned __int64 key = r.Key();
    uiFile = (unsigned)key;
    uiExt = (unsigned)(key >> 32);
    return *this;
  }
};
struct ID : FileID {
  unsigned uiDir;
  ID(const char *apName) throw();
  ID &operator=(const ID &r) throw() {
    uiDir = r.uiDir;
    FileID::operator=(r);
    return *this;
  }
  bool operator==(const ID &r) const throw() { return FileID::operator==(r) & (uiDir == r.uiDir); }
};
struct EntryBase {
  ID NameID;
  BSTAtomicValue<volatile unsigned> Ctrl;
};
template <class Storage, class Args> struct Entry : EntryBase {};
struct DAP {};
template <class S, class A, class Policy, unsigned Count>
struct EntryCacheTraits {
  typedef Entry<S, A> ResourceEntry;
};
template <class T> struct EntryDB;
template <class D, class T> struct EntryDBTraits {
  struct CArgs;
};
template <class Traits> struct REntryCache {
  typedef typename Traits::ResourceEntry ResourceEntry;
  BSTAtomicValue<volatile unsigned> Ctrl;
  void AcquireReadCtrl(BSSafeSleep &arSleeper) throw() {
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
};
namespace SDirectory2 {
class Cursor;
struct ReaderHandlePolicy;
bool Exists(Cursor &arCursor, const ID &arID) throw();
struct HandlePolicy {
  static void ReleaseReader(Cursor *apPtr) throw();
};
} // namespace SDirectory2
} // namespace BSResource

template <class T, class Policy> class BSTSmartPointer {
public:
  T *pPtr;
  ~BSTSmartPointer() throw() { BSResource::SDirectory2::HandlePolicy::ReleaseReader(pPtr); }
  T &operator*() const throw() { return *pPtr; }
};

namespace BSResource {
namespace SDirectory2 {
BSTSmartPointer<Cursor, ReaderHandlePolicy> GetReader() throw();
}
} // namespace BSResource

class NiTexture;
namespace BSTextureDB {
struct DBTraits;
}
namespace BSTextureStreamer {
bool ExistsIn(const BSResource::ID &arID) throw();
}
namespace BSResource {
typedef EntryCacheTraits<
    NiPointer<NiTexture>,
    EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> >::CArgs,
    DAP, 64>
    Traits;
typedef Traits::ResourceEntry ResourceEntry;
typedef REntryCache<Traits> Cache;
} // namespace BSResource

extern BSResource::ResourceEntry BSResource_REntryCache_deadbeef_NiTexture;
BSResource::ResourceEntry **BSResource_REntryCache_Search_NiTexture(BSResource::Cache *, const BSResource::ID &, BSResource::ResourceEntry *) throw();

struct TextureDBStandIn {
  char pad[0x180];
  BSResource::Cache kCache;
};
extern TextureDBStandIn *BSTSingletonSDMBase_pinstanceS_BSTextureDB;

namespace BSTextureDB {
__forceinline bool ExistsInDB(const BSResource::ID &id) throw() {
  BSResource::Cache *pCache = &BSTSingletonSDMBase_pinstanceS_BSTextureDB->kCache;
  BSSafeSleep spins;
  pCache->AcquireReadCtrl(spins);
  unsigned state = 0x60000000;
  BSResource::ResourceEntry **slot = BSResource_REntryCache_Search_NiTexture(pCache, id, &BSResource_REntryCache_deadbeef_NiTexture);
  if (slot) {
    BSResource::ResourceEntry *pEntry = *slot;
    if (pEntry && pEntry != &BSResource_REntryCache_deadbeef_NiTexture && pEntry->NameID == id)
      state = pEntry->Ctrl.value & 0x70000000;
  }
  pCache->Ctrl.decrement();
  if (state == 0x60000000)
    return BSResource::SDirectory2::Exists(*BSResource::SDirectory2::GetReader(), id);
  return true;
}
// src: PC_PDB_2019 0x141c97190
bool ExistsIn(const char *apNameText) {
  struct {
    char acBuffer[260];
    const char *pName;
  } ctx;
  ctx.pName = BSResource::PrepareName(ctx.acBuffer, 260, apNameText, "textures\\");
  BSResource::ID id(ctx.pName);
  return BSTextureStreamer::ExistsIn(id) || ExistsInDB(id);
}
} // namespace BSTextureDB
}   // namespace ns_BSTextureDB_ExistsIn_char

// @f4 0x141c97350  bsmain/BSTextureDB.cpp:174
namespace ns_BSTextureDB_ExistsIn_BSResource {
struct Type;
struct Local10;
struct Result2;

struct Member180_Type
{
	char data[0x8];
};

struct Type
{
	char pad00[0x180];
	Member180_Type k180;
};

struct Local10
{
	unsigned __int64 u0;
};

struct Result2
{
	unsigned __int64 u0;
};

extern Type* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
unsigned char BSTextureStreamer_ExistsIn();
unsigned int BSResource_REntryCache_PollState(void*, unsigned __int64);
Result2* BSResource_SDirectory2_GetReader(void*);
unsigned char BSResource_SDirectory2_Exists(unsigned __int64, unsigned __int64);
void BSResource_SDirectory2_HandlePolicy_ReleaseReader(unsigned __int64);

unsigned char BSTextureDB_ExistsIn(unsigned __int64 arID)
{
	Local10 kLocal10;
	unsigned char existsIn = BSTextureStreamer_ExistsIn();
	if (!(unsigned char)existsIn)
	{
	unsigned int pollState = BSResource_REntryCache_PollState(&BSTSingletonSDMBase_pinstanceS_BSTextureDB->k180, arID);
	if ((unsigned int)pollState == 0x60000000)
	{
	Result2* reader = BSResource_SDirectory2_GetReader(&kLocal10);
	unsigned char exists = BSResource_SDirectory2_Exists(reader->u0, arID);
	unsigned int v0 = (unsigned char)exists;
	BSResource_SDirectory2_HandlePolicy_ReleaseReader(kLocal10.u0);
	if (!(unsigned char)v0)
	{
	return 0;
	}
	}
	}
	return 1;
}
}   // namespace ns_BSTextureDB_ExistsIn_BSResource

// @f4 0x141c973c0  bsmain/BSTextureDB.cpp:899
namespace ns_BSTextureDB_GetCached {
namespace BSResource {
    struct ID {
        unsigned file;
        unsigned extension;
        unsigned directory;
        unsigned entry;
        ID(const char*);
    };
}

struct Lock {
    void* BSResource_REntryCache_AcquireIfAvail_NiTexture(const BSResource::ID& id);
};

struct TextureCache {
    char reserved[0x180];
    Lock lock;
};

struct Resource;

extern TextureCache* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern char* BSResource_PrepareName(char*, unsigned, const char*, const char*);
extern void BSResource_RHandleType_operator_assign_TESDataHandler(Resource** target, Resource* value);

bool BSTextureDB_GetCached(const char* apNameText, Resource** arResult)
{
    struct { char buf[260]; char* path; } ctx;
    ctx.path = BSResource_PrepareName(ctx.buf, sizeof(ctx.buf), apNameText, "textures\\");
    TextureCache* cache = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
    Resource* found = (Resource*)cache->lock.BSResource_REntryCache_AcquireIfAvail_NiTexture(BSResource::ID(ctx.path));
    bool ok = found != 0;
    if (*arResult == found)
        BSResource_RHandleType_operator_assign_TESDataHandler(arResult, 0);
    BSResource_RHandleType_operator_assign_TESDataHandler(arResult, found);
    return ok;
}
}   // namespace ns_BSTextureDB_GetCached

// @f4 0x141c97460  bsmain/BSTextureDB.cpp:526
namespace ns_BSTextureDB_WaitFor {
extern "C" bool BSTextureDB_DBTraits_UserWaitForEntry(void* self, int a);
extern "C" bool BSResource_EntryDBBaseUtil_WaitForEntry(void* self, uint8_t a, int b, void* c);
extern "C" void BSResource_EntryDBBase_ForceLoadEntry_BSTextureDB_NiPointer_NiTexture_IEntryDB(void* a, void* b, void* c);
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

struct Cls {
    void* unk00;
};

extern "C" int BSTextureDB_WaitFor(Cls* arHandle, bool abFlush)
{
    void* rbx = arHandle->unk00;
    void* rsi = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
    uint8_t bpl = abFlush;
    int edi = 1;
    if (rbx != nullptr) {
        if (!BSTextureDB_DBTraits_UserWaitForEntry(rbx, 7)) {
            if (!BSResource_EntryDBBaseUtil_WaitForEntry(rbx, bpl, 7, rsi)) {
                BSResource_EntryDBBase_ForceLoadEntry_BSTextureDB_NiPointer_NiTexture_IEntryDB(static_cast<uint8_t*>(rsi) + 0x100, rbx, rsi);
            }
        }
        uint32_t val = *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(rbx) + 0xc) & 0x70000000U;
        if (val == 0x30000000U || val == 0x40000000U) {
            edi = 0;
        }
    }
    return edi;
}
}   // namespace ns_BSTextureDB_WaitFor

// @f4 0x141c97510  bsmain/BSTextureDB.cpp:245
namespace ns_BSTextureDB_SetTexture {
// src: PC_PDB_2019
// src: PC_PDB_2019
class NiTexture : public NiObject
{
public:
    BSFixedString m_kName;
};

// src: PC_PDB_2019
template <class T>
class NiPointer
{
public:
    void Assign(T* object)
    {
        T* oldObject = object_;
        if (oldObject != object)
        {
            if (object)
                object->IncRefCount();
            object_ = object;
            if (oldObject)
                oldObject->DecRefCount();
        }
    }

private:
    T* object_;
};

namespace BSTextureDB
{
    // src: PC_PDB_2019
    struct DBTraits;
    void SetTexture(NiTexture* apTexture);
}

namespace BSResource
{
    // src: PC_PDB_2019
    struct ID
    {
        explicit ID(const char* path);

        uint32_t file;
        uint32_t ext;
        uint32_t dir;
    };

    // src: PC_PDB_2019
    struct EntryBase
    {
        std::aligned_storage<32, 8>::type entryState;
    };

    // src: PC_PDB_2019
    struct EntryDBBaseUtil
    {
        static void PostDemandEntryAction(EntryBase* entry);
        static bool ReleaseEntryAction(EntryBase* entry);
    };

    // src: PC_PDB_2019
    template <class Resource, class Args>
    class Entry : public EntryBase
    {
    public:
        Resource resource;
    };

    // src: PC_PDB_2019
    template <class Traits, class DB>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    // src: PC_PDB_2019
    struct DAP;

    // src: PC_PDB_2019
    template <class Resource, class Args, class Policy, unsigned int QueueCount>
    struct EntryCacheTraits
    {
        typedef Entry<Resource, Args> EntryType;
    };

    // src: PC_PDB_2019
    template <class Traits>
    class REntryCache
    {
    public:
        typename Traits::EntryType* AcquireFresh(const ID& id);

    private:
        std::aligned_storage<0x22580, 8>::type cacheState;
    };

    // src: PC_PDB_2019
    template <class EntryType>
    class EntryQueue
    {
    public:
        void Push(EntryType* entry);

    private:
        std::aligned_storage<24, 8>::type queueState;
    };

    // src: PC_PDB_2019
    template <class Traits>
    class EntryDB
    {
    public:
        typedef NiPointer<NiTexture> Resource;
        typedef typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs Args;
        typedef Entry<Resource, Args> EntryType;

        void ReleaseEntry(EntryType* entry, unsigned int releaseDelay)
        {
            if (EntryDBBaseUtil::ReleaseEntryAction(entry))
            {
                const size_t queueCount = sizeof(releaseQueues) / sizeof(releaseQueues[0]);
                // Q14: Clear the bits that count complete turns of the ring.
                const unsigned int position = releaseQueueIndex + releaseDelay;
                const unsigned int slotMask = static_cast<unsigned int>(queueCount - 1);
                const unsigned int completeTurns = position & ~slotMask;
                releaseQueues[position ^ completeTurns].Push(entry);
            }
        }

        std::aligned_storage<0x180, 8>::type databaseState;
        REntryCache<EntryCacheTraits<Resource, Args, DAP, 64> > cache;
        EntryQueue<EntryType> releaseQueues[64];
        // src: reasoned name for the current position in the release queue ring.
        uint32_t releaseQueueIndex;
    };
}

// src: PC_PDB_2019
typedef BSResource::EntryDB<BSTextureDB::DBTraits> TextureEntryDB;
extern TextureEntryDB* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

namespace BSResource
{
    // src: PC_PDB_2019
    template <class EntryType, class DB>
    class RHandleType
    {
    public:
        RHandleType() : entry_(nullptr) {}

        void Attach(EntryType* entry)
        {
            if (entry_ != entry)
            {
                Release();
                entry_ = entry;
            }
        }

        void Release()
        {
            if (entry_)
                GetDB()->ReleaseEntry(entry_, 63);
        }

    private:
        static DB* GetDB() { return BSTSingletonSDMBase_pinstanceS_BSTextureDB; }

        EntryType* entry_;
    };
}

// src: PC_PDB_2019 0x141c97510
void BSTextureDB::SetTexture(NiTexture* apTexture)
{
    // Q14: End the texture reference before releasing the entry handle.
    BSResource::RHandleType<TextureEntryDB::EntryType, TextureEntryDB> handle;
    NiTexture* texture = apTexture;
    if (texture)
        texture->IncRefCount();

    const char* name = apTexture->m_kName.QString();
    TextureEntryDB* db = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
    TextureEntryDB::EntryType* entry = db->cache.AcquireFresh(BSResource::ID(name));
    handle.Attach(entry);

    entry->resource.Assign(texture);
    BSResource::EntryDBBaseUtil::PostDemandEntryAction(entry);

    if (texture)
        texture->DecRefCount();

    handle.Release();
}
}   // namespace ns_BSTextureDB_SetTexture

// @f4 0x141c97800  bsmain/BSTextureDB.cpp:272
class Counted {
public:
    virtual void Slot00();
    virtual void DeleteThis();
    volatile long refCount;  // 08
};

// src: reasoned; releases the held reference (a smart-pointer reset) and returns false. Name unknown.
bool BSTextureDB_GetTexture_BSFileEntry(void* unused, Counted** pointer)
{
    Counted* object = *pointer;
    if (object) {
        *pointer = 0;
        if (_InterlockedDecrement(&object->refCount) == 0) {
            object->DeleteThis();
        }
    }
    return false;
}

// @f4 0x141c97840  bsmain/BSTextureDB.cpp:282
namespace ns_BSTextureDB_PurgeUnusedTextures {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_EntryDB_BSTextureDB_DBTraits_FlushReleases_bool(void*, uint32_t);

void BSTextureDB_PurgeUnusedTextures(bool abFullFlush)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_FlushReleases_bool(BSTSingletonSDMBase_pinstanceS_BSTextureDB, abFullFlush);
}
}   // namespace ns_BSTextureDB_PurgeUnusedTextures

// @f4 0x141c97860  bsmain/BSTextureDB.cpp:288
namespace ns_BSTextureDB_CacheClear {
extern __declspec(thread) uint8_t BSTextureDB_bForceRelease;
extern char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_EntryBucketQueue_Process_lambda_592d2cd0(void* target, char** source);

void BSTextureDB_CacheClear(bool abForceRelease)
{
    uint8_t saved = BSTextureDB_bForceRelease;
    BSTextureDB_bForceRelease = abForceRelease;
    char* arg = BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x100;
    void* target = arg + 0x22600;
    for (int i = 0; i < 0x40; ++i)
        BSResource_EntryBucketQueue_Process_lambda_592d2cd0(target, &arg);
    BSTextureDB_bForceRelease = saved;
}
}   // namespace ns_BSTextureDB_CacheClear

// @f4 0x141c97910  bsmain/BSTextureDB.cpp:77
namespace ns_BSTextureDB_IsNameCubeMap {
extern "C" __declspec(dllimport) const char* __cdecl strstr(const char* text, const char* pattern);

// src: a string in the executable ("_e.dd"); true when the name contains it. Name unknown.
bool BSTextureDB_IsNameCubeMap(const char* apName)
{
    return strstr(apName, "_e.dd") != 0;
}
}   // namespace ns_BSTextureDB_IsNameCubeMap

// @f4 0x141c97940  bsmain/BSTextureDB.cpp:498
namespace ns_BSTextureDB_CreateNullTexture {
struct Object;
struct Object2;
struct NiRefObject;

struct Object
{
    NiRefObject* m0;
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8;
};

struct NiRefObject
{
    virtual void unk0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};


void* BSFixedString_ctor_char(void*, void*);
void* BSFixedString_dtor(void*);
Object2* NiTexture_Create(void*, int, unsigned char);
void* BSTextureDB_SetTexture(void*);

int BSTextureDB_CreateNullTexture(void* apNameText, Object* apArg2)
{
    __int64 tmp;
    void* result = BSFixedString_ctor_char(&tmp + 1, apNameText);
    Object2* result2 = (Object2*)(NiTexture_Create(result, 0, 1));
    if (apArg2->m0 != (void*)result2)
    {
        NiRefObject* value4 = apArg2->m0;
        if (result2 != 0)
        {
            void* value3 = apArg2->m0;
            _InterlockedIncrement((long*)&result2->m8);
            value4 = (NiRefObject*)value3;
        }
        apArg2->m0 = (NiRefObject*)result2;
        if (value4 != 0)
        {
            if (_InterlockedDecrement((long*)&value4->m_uiRefCount) == 0)
            {
                value4->DeleteThis();
            }
        }
    }
    BSFixedString_dtor(&tmp + 1);
    if (apArg2->m0 != 0)
    {
        BSTextureDB_SetTexture(apArg2->m0);
        return BSResource::EC_NONE;
    }
    return BSResource::EC_NOT_EXIST;
}
}   // namespace ns_BSTextureDB_CreateNullTexture

// @f4 0x141c979c0  bsmain/BSTextureDB.cpp:514
// src: PC_PDB_2019 0x141c979c0 (declaration types; members are read and written at byte offsets)

struct Vol_c_uint32_t
{
    uint8_t pad0[0xc];
    uint32_t volatile f;
};

void BSTextureDB_GetTextureFromHandle(uint8_t* arspTexture, uint8_t* arHandle)
{
    uint64_t v0;
    uint64_t t0;
    int32_t interlockedDecrement;
    uint64_t t2;
    uint64_t t3;
    uint64_t t4;
    int32_t interlockedDecrement2;
    t0 = *(uint64_t*)(arspTexture);
    if ((t0 != (uint64_t)0)) {
        *(uint64_t*)(arspTexture) = (uint64_t)0;
        interlockedDecrement = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t0 + 0x8));
        if ((interlockedDecrement == 0)) {
            ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t0) + 0x8))(t0);
        }
    }
    if ((*(uint64_t*)(arHandle) != (uint64_t)0)) {
        uint32_t tt = ((Vol_c_uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(arHandle)))->f & 0x70000000;
        if (((tt - 0x30000000) & 0xefffffff) == 0) {
            t2 = *(uint64_t*)(arHandle);
            t3 = *(uint64_t*)(arspTexture);
            t4 = *(uint64_t*)((uint8_t*)(uint8_t*)t2 + 0x20);
            if ((t3 != t4)) {
                if ((t4 != (uint64_t)0)) {
                    _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t4 + 0x8));
                    v0 = t4;
                } else {
                    v0 = (uint64_t)0;
                }
                *(uint64_t*)(arspTexture) = v0;
                if ((t3 != (uint64_t)0)) {
                    interlockedDecrement2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t3 + 0x8));
                    if ((interlockedDecrement2 == 0)) {
                        ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t3) + 0x8))(t3);
                    }
                }
            }
        }
    }
}

// @f4 0x141c97a50  bsmain/BSTextureDB.cpp:367
namespace ns_BSTextureDB_QueuedHandles_ctor {
class QueuedFile;
// BSTextureDB::QueuedHandles: a BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 2> (primary vtable at +0,
// BSResource::IEntryDB::PostFlushNotify vtable at +0x60).  src: RTTI
struct QueuedHandles {
    const void* const* vtable;
    uint8_t unk08[0x58];
    const void* const* postFlushNotifyVtable;
    uint8_t unk68[0x20];
    volatile uint32_t queueState;  // shared with the loader threads
    uint8_t unk8c[0x34];
    uint32_t HandlesA_iSize;
    uint32_t unkc4;
    int32_t BusyList;
};

// vtables of the collection base and of BSTextureDB::QueuedHandles (primary, PostFlushNotify) (src: RTTI)
extern const void* const BSQueuedResourceCollection_vftable_BSTextureDB_QueuedFile[];
extern const void* const BSQueuedResourceCollection_vftable_BSTextureDB_IEntryDB[];
extern const void* const BSTextureDB_QueuedHandles_vftable_QueuedFile[];
extern const void* const BSTextureDB_QueuedHandles_vftable_BSResource[];
// base-class constructor
void BSQueuedResourceCollectionBase_ctor_IO_TASK_PRIORITY(QueuedHandles* collection, void* arg1, void* arg2, bool arg3);
// BSTArrayBase constructor
void BSTArrayBase_ctor(uint32_t* arrayBase);

// src: RTTI: constructor of BSTextureDB::QueuedHandles (BSQueuedResourceCollection constructor inlined)
QueuedHandles* ConstructBSTextureDB_QueuedHandles(QueuedHandles* handles, void* aePriority, QueuedFile* apParent)
{
    BSQueuedResourceCollectionBase_ctor_IO_TASK_PRIORITY(handles, aePriority, apParent, false);
    handles->vtable = BSQueuedResourceCollection_vftable_BSTextureDB_QueuedFile;
    handles->postFlushNotifyVtable = BSQueuedResourceCollection_vftable_BSTextureDB_IEntryDB;
    handles->queueState = 0x80000000;
    BSTArrayBase_ctor(&handles->HandlesA_iSize);
    handles->BusyList = -1;
    handles->vtable = BSTextureDB_QueuedHandles_vftable_QueuedFile;
    handles->postFlushNotifyVtable = BSTextureDB_QueuedHandles_vftable_BSResource;
    return handles;
}
}   // namespace ns_BSTextureDB_QueuedHandles_ctor

// @f4 0x141c97ac0  bsmain/BSTextureDB.cpp:370
namespace ns_BSTextureDB_QueuedHandles_dtor {
// The queue's vtables (primary, then the lock base's).  src: RTTI BSTextureDB::QueuedHandles
extern void* BSTextureDB_QueuedHandles_vftable_QueuedFile[];
extern void* BSTextureDB_QueuedHandles_vftable_BSResource[];

struct QueueBase;
struct LockBase;
struct HandleArray;
struct ArrayBase;
void QueuedFile_dtor(QueueBase* base) throw();
void BSResource_IEntryDB_PostFlushNotify_dtor(LockBase* lock) throw();
void BSTArray_Clear_BSTextureDB_48(HandleArray* array, bool freeMemory) throw();
void BSTArrayBase_dtor(ArrayBase* base) throw();

// src: RTTI QueuedFile
struct QueueBase {
    ~QueueBase() { QueuedFile_dtor(this); }
    void** vtable;
    char unknown008[0x58];
};

// src: reasoned name
struct LockBase {
    ~LockBase() { BSResource_IEntryDB_PostFlushNotify_dtor(this); }
    void** vtable;
    char unknown008[0x20];
};

// The count half of an array.  src: BSTArray.h note
struct ArrayBase {
    ~ArrayBase() { BSTArrayBase_dtor(this); }
    uint32_t size;
    char unknown004[4];
};

// The inline-storage half.  src: reasoned name
struct SmallAllocator {
    char unknown000[0x38];
};

// A small array of handles.  src: reasoned name
struct HandleArray {
    ~HandleArray() { BSTArray_Clear_BSTextureDB_48(this, true); }
    SmallAllocator allocator;
    ArrayBase base;
};

// src: RTTI BSTextureDB::QueuedHandles
struct QueuedHandles : QueueBase, LockBase {
    __forceinline ~QueuedHandles()
    {
        QueueBase::vtable = BSTextureDB_QueuedHandles_vftable_QueuedFile;
        LockBase::vtable = BSTextureDB_QueuedHandles_vftable_BSResource;
    }
    HandleArray handles;
};

void BSTextureDB_QueuedHandles_dtor(QueuedHandles* self)
{
    self->~QueuedHandles();
}
}   // namespace ns_BSTextureDB_QueuedHandles_dtor

// @f4 0x141c98170  bsmain/BSTextureDB.cpp:453
int FormatTextBuffer(char* buffer, unsigned __int64 bufferSize, const char* format, ...);

// A task queue whose queued count sits at +0xc0.  src: STRING "Queued %u queued Textures."
struct TextureQueue {
    char unknown000[0xc0];
    unsigned int queuedCount;

    bool BSTextureDB_QueuedHandles_GetDescription(char* buffer, unsigned int bufferSize);
};

// Writes the queue's status line.
bool TextureQueue::BSTextureDB_QueuedHandles_GetDescription(char* buffer, unsigned int bufferSize)
{
    FormatTextBuffer(buffer, bufferSize, "Queued %u queued Textures.", queuedCount);
    return true;
}

// @f4 0x141c981a0  bsmain/BSTextureDB.cpp:458
namespace ns_BSTextureDB_QueuedHandles_DoOnRequeue {
void BSQueuedResourceCollection_ProcessBusyHandles_lambda_0084b712(void* apThis, int* apValue);

void BSTextureDB_QueuedHandles_DoOnRequeue(void* apThis, void* apUnused, int aiValue)
{
	int iValue = aiValue;
	BSQueuedResourceCollection_ProcessBusyHandles_lambda_0084b712(apThis, &iValue);
}
}   // namespace ns_BSTextureDB_QueuedHandles_DoOnRequeue

// @f4 0x141c981c0  bsmain/BSTextureDB.cpp:446
// Does nothing (an empty override or callback).
void BSTextureDB_QueuedHandles_OnErrorImpl()
{
}

// @f4 0x141c981d0  bsmain/BSTextureDB.cpp:486
void BSQueuedResourceCollectionBase_RunRequeueOrPoll();

void BSTextureDB_QueuedHandles_TryCompleteTask(void)
{
    BSQueuedResourceCollectionBase_RunRequeueOrPoll();
    return;
}

// @f4 0x141c981e0  bsmain/BSTextureDB.cpp:165
namespace ns_BSTextureDB_InitNullTextures {

struct ID
{
    uint64_t unk00;
    uint64_t unk08;
};

extern const char str_NullStream[];
extern const char str_empty[];
extern const char str_textures_sky[];

BSFixedString* BSFixedString_ctor_char(BSFixedString* result, const char* text);
ID* BSResource_ID_ctor_char_BSResourceID(ID* result, const char* text);
void BSResource_ReplicateAt(BSFixedString* stream, ID* id, bool recursive, int flags);
void BSFixedString_dtor(BSFixedString* value);

void BSTextureDB_InitNullTextures()
{
    BSFixedString nullStream;
    BSFixedString_ctor_char(&nullStream, str_NullStream);

    ID id;
    ID* idPtr = BSResource_ID_ctor_char_BSResourceID(&id, str_empty);
    BSResource_ReplicateAt(&nullStream, idPtr, true, 0);

    idPtr = BSResource_ID_ctor_char_BSResourceID(&id, str_textures_sky);
    BSResource_ReplicateAt(&nullStream, idPtr, true, 0);

    BSFixedString_dtor(&nullStream);
}
}   // namespace ns_BSTextureDB_InitNullTextures

// @f4 0x141c98260  bsmain/BSTextureDB.cpp:314
namespace ns_BSTextureDB_StreamerRequestHelper {
// src: PC_PDB_2019 0x141c98260 (function name)
// src: PDB 1.10.155 (namespace, class, struct, enumeration, member, method and template argument names, the
// layouts of the stand-in types; untouched ranges are gaps named by their offset)

extern "C" __declspec(dllimport) unsigned long Sleep(unsigned long dwMilliseconds);

class NiTexture;

class NiTexture : public NiRefObject
{
};


namespace BSTextureDB
{
    struct DBTraits
    {
        class ArgsType
        {
        public:
            ArgsType(unsigned int auiLoadLevel, bool abIsCubeMap, bool abReplicateCubeMap, bool abIsDDX, bool abIsSRGB,
                     bool aAllowDegrade)
                : uiLoadLevel(auiLoadLevel), bIsCubeMap(abIsCubeMap), bReplicateCubeMap(abReplicateCubeMap),
                  bIsDDX(abIsDDX), bIsSRGB(abIsSRGB), AllowDegrade(aAllowDegrade)
            {
            }

            unsigned int uiLoadLevel;   // 00
            bool bIsCubeMap;            // 04
            bool bReplicateCubeMap;     // 05
            bool bIsDDX;                // 06
            bool bIsSRGB;               // 07
            bool AllowDegrade;          // 08
            unsigned char unknown009[0x3];
        };
    };
}

namespace BSResource
{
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

    struct FileID
    {
        FileID(const char* apPath);
        FileID(const FileID& aRhs);
        FileID(unsigned int auiFile, unsigned int auiExt);
        FileID();
        const FileID& operator=(const FileID& aRhs);

        unsigned int uiFile;    // 00
        unsigned int uiExt;     // 04
    };

    struct ID : public FileID
    {
        ID(const char* apDir, const char* apFile);
        ID(const char* apPath);
        ID(const ID& aRhs);
        ID(unsigned int auiDir, unsigned int auiFile, unsigned int auiExt);
        ID();
        const ID& operator=(const ID& aRhs);

        unsigned int uiDir;     // 08
    };

    struct DAP
    {
        static void* Allocate(unsigned int auiSize);
        static void Deallocate(void* apBlock);
    };

    template <class T>
    struct BSTAtomicValue
    {
        T Value;   // 00
    };

    class Stream;
    struct BSTSmartPointerIntrusiveRefCount
    {
        static void Release(Stream* apPtr);
    };

    template <class T, class TPolicy>
    class BSTSmartPointer
    {
    public:
        ~BSTSmartPointer() { TPolicy::Release(pPtr); }

        T* GetPtr() const { return pPtr; }
        T& operator*() const { return *pPtr; }
        T* operator->() const { return pPtr; }

        T* pPtr;    // 00
    };

    struct EntryBase
    {
        ID NameID;                                              // 00
        BSTAtomicValue<volatile unsigned int> Ctrl;                      // 0c
        BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> pStream;    // 10
    };

    struct Location;

    struct EntryDBBaseUtil
    {
        enum RequestAction
        {
            RA_NONE = 0,
            RA_LOAD = 1
        };

        static ErrorCode RequestUserCreateAction(EntryBase* apEntry);
        static bool ReleaseEntryAction(EntryBase* apEntry);
        ErrorCode RequestEntryAction(EntryBase* apEntry, RequestAction& arResult, unsigned int aPriority) const;

        Location* pRootLocation;                    // 00
        unsigned int ResourcePriorityBase;          // 08
        bool bAllowDeadLoadSkipping;                // 0c
        unsigned char unknown00d[0x3];
    };

    template <class T> class EntryDB;

    template <class T0, class TDB>
    struct EntryDBTraits
    {
        struct CArgs
        {
            typename T0::ArgsType UserArgs;     // 00
            BSFixedString NameText;             // 10
        };
    };

    template <class T0, class TArgs>
    class Entry : public EntryBase
    {
    public:
        Entry<T0, TArgs>* pNext;   // 18
        T0 Data;                // 20
        unsigned int UserFlags; // 28
    };

    template <class TEntry, class TDB>
    class RHandleType
    {
    public:
        RHandleType& operator=(TEntry* apEntry);
        TEntry* GetPtr() const { return pEntry; }

        TEntry* pEntry;         // 00
    };

    template <class T0, class TArgs, class TPolicy, unsigned int I0>
    struct EntryCacheTraits
    {
        typedef Entry<T0, TArgs> EntryType;
    };

    template <class TTraits>
    class REntryCache
    {
    public:
        template <class TFunctor>
        typename TTraits::EntryType* Acquire(const ID& arID, const TFunctor& arFunctor);
        typename TTraits::EntryType* AcquireIfExist(const ID& arID);
        typename TTraits::EntryType* AcquireIfAvail(const ID& arID);

        unsigned char unknown000[0x80];
    };

    template <class TEntry>
    struct EntryQueue
    {
        void Push(TEntry* apEntry);

        unsigned char unknown000[0x8];  // 00 (the lock)
        TEntry* pHead;                  // 08
        TEntry** ppTail;                // 10
    };

    template <class TEntry, unsigned int I0>
    struct EntryBucketQueue
    {
        void Push(TEntry* apEntry) { Buckets[(uiStep + I0 - 1) & (I0 - 1)].Push(apEntry); }

        EntryQueue<TEntry> Buckets[I0];     // 000
        volatile unsigned int uiStep;       // 600
    };

    template <class T0>
    struct EntryDBBase;

    template <>
    struct EntryDBBase<EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> > >
        : public EntryDBBaseUtil
    {
        ErrorCode QueueToStreamer(const char* apNameText,
                                  Entry<NiPointer<NiTexture>,
                                        typename EntryDBTraits<BSTextureDB::DBTraits,
                                                               EntryDB<BSTextureDB::DBTraits> >::CArgs>* apEntry,
                                  unsigned int aPriority, const BSTextureDB::DBTraits::ArgsType& arUserArgs);

        unsigned char unknown010[0x70];
        REntryCache<EntryCacheTraits<NiPointer<NiTexture>,
                                     typename EntryDBTraits<BSTextureDB::DBTraits,
                                                            EntryDB<BSTextureDB::DBTraits> >::CArgs,
                                     DAP, 64> > ECache; // 80
        unsigned char unknown100[0x22500];
        EntryBucketQueue<Entry<NiPointer<NiTexture>,
                               typename EntryDBTraits<BSTextureDB::DBTraits,
                                                      EntryDB<BSTextureDB::DBTraits> >::CArgs>,
                         64> ReleaseQueue;  // 22600
        unsigned char unknown22c08[0x78];
    };

    struct EntryDBBaseGap
    {
        unsigned char unknown000[0x100];
    };

    template <class T0>
    class EntryDB : public EntryDBBaseGap,
                    public EntryDBBase<EntryDBTraits<T0, EntryDB<T0> > >
    {
        unsigned char unknown22d80[0x80];
    };

    typedef Entry<NiPointer<NiTexture>,
                  typename EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> >::CArgs> TextureEntry;
    typedef RHandleType<TextureEntry, EntryDB<BSTextureDB::DBTraits> > TextureHandle;
}

// src: PDB 1.10.155 (the singleton pointer the code loads the texture database through; the shared map has no
// name for it, so it is read through its placeholder)
extern BSResource::EntryDB<BSTextureDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

// BSResource_REntryCache_NoOpFunctor_NiTexture (src: PDB 1.10.155, the cache's NoOpFunctor; the shared map has no name for it): the functor
// passed to Acquire
void BSResource_REntryCache_NoOpFunctor_NiTexture(const BSResource::TextureEntry& arEntry);

namespace BSGraphics
{
    struct TextureHeader
    {
        union
        {
            unsigned __int64 ui64;

            struct
            {
                unsigned short uiHeight;    // 00
                unsigned short uiWidth;     // 02
                unsigned char uiMipCount;   // 04
                unsigned char uiFormat;     // 05
                unsigned char uiFlags;      // 06
                unsigned char uiTilemode;   // 07
            };
        };
    };
}

namespace BSTextureStreamer
{
    struct TextureDescHeader
    {
        BSResource::ID ID;                  // 00
        unsigned char ucDataFileIndex;      // 0c
        unsigned char ucChunkCount;         // 0d
        unsigned short usChunkOffset;       // 0e
    };

    struct ChunkDesc
    {
        unsigned __int64 uiDataFileOffset;  // 00
        unsigned int uiSize;                // 08
        unsigned int uiUncompressedSize;    // 0c
        unsigned short usMipFirst;          // 10
        unsigned short usMipLast;           // 12
        unsigned int uiPadding;             // 14
    };

    template <class T0>
    struct NativeDesc : public TextureDescHeader
    {
        const BSResource::ID& QKey() const { return ID; }

        T0 Info;                    // 10
        ChunkDesc ChunkA[4];        // 18
        BSFixedString StreamName;   // 78
    };

    bool RequestLoadForHandle(const BSResource::TextureHandle& arHandle, const char* apName,
                              const NativeDesc<BSGraphics::TextureHeader>& arDesc, bool abForceSRGB,
                              unsigned int auiMinLOD, unsigned int auiPriority, bool aAllowDegrade);
}

// src: PC_PDB_2019 0x141c98260
namespace BSTextureDB
{
BSResource::ErrorCode StreamerRequestHelper(BSResource::TextureHandle& arHandle,
                                                         const BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>& arDesc,
                                                         const char* apName, bool abForceSRGB, unsigned int auiMinLOD,
                                                         unsigned int auiPriority, bool aAllowDegrade)
{
    BSResource::ErrorCode eResult = BSResource::EC_UNSUPPORTED;
    BSResource::REntryCache<BSResource::EntryCacheTraits<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs, BSResource::DAP, 64> >& rCache = BSTSingletonSDMBase_pinstanceS_BSTextureDB->ECache;   // Q14: the entry cache, kept for the bytes (the PDB lists no such local)
    BSResource::TextureEntry* pEntry = rCache.Acquire(arDesc.QKey(), BSResource_REntryCache_NoOpFunctor_NiTexture);
    if (pEntry)
    {
        if (arHandle.pEntry == pEntry) arHandle = 0;
        eResult = BSResource::EntryDBBaseUtil::RequestUserCreateAction(pEntry);
    }
    arHandle = pEntry;
    if (eResult == BSResource::EC_NOT_EXIST)
    {
        unsigned int uiWaitCount = 0;
        while (!BSTextureStreamer::RequestLoadForHandle(arHandle, apName, arDesc, abForceSRGB, auiMinLOD, auiPriority,
                                                        aAllowDegrade))
        {
            if (uiWaitCount < 10000)
            {
                ++uiWaitCount;
                Sleep(0);
            }
            else
                Sleep(1);
        }
        return BSResource::EC_BUSY;
    }
    return eResult;
}
}
}   // namespace ns_BSTextureDB_StreamerRequestHelper

// @f4 0x141c98390  bsmain/BSTextureDB.cpp:337
namespace ns_BSTextureDB_StreamerRequest_char {
extern "C" void* BSFixedString_ctor(void*);
extern "C" void* BSFixedString_dtor(void*);
extern "C" void* BSResource_ID_ctor_char_BSResourceID(void*, const char*);
extern "C" int BSTextureDB_StreamerRequestHelper(void*, void*, void*, unsigned char, uint32_t, uint32_t, unsigned char);
extern "C" void BSTextureStreamer_ChunkDesc_ctor(void*);
extern "C" void BSTextureStreamer_ChunkDesc_dtor(void*);
extern "C" void BSTextureStreamer_TextureDescHeader_ctor_ushort(void*, uint32_t, unsigned char, uint32_t);
extern "C" void BSTextureStreamer_TextureDescHeader_dtor(void*);
extern "C" unsigned char BSTextureStreamer_GetDesc(void*, void*);

struct IDBuffer { uint8_t data[0x10]; };
struct DescBuffer {
    uint8_t pad0[0xe];
    uint16_t format;
    uint64_t chunkListHead;
    uint8_t chunks[0x60];
};
struct FixedStringBuffer { uint8_t data[8]; };
struct Locals {
    IDBuffer id;
    DescBuffer desc;
    FixedStringBuffer fixedString;
};

int BSTextureDB_StreamerRequest_char(void* arHandle, const char* apName, bool abForceSRGB, uint32_t auiMinLOD, uint32_t auiPriority, bool aAllowDegrade)
{
    Locals locals;
    BSTextureStreamer_TextureDescHeader_ctor_ushort(&locals.desc, 0, abForceSRGB, auiMinLOD);
    locals.desc.chunkListHead = 0;
    int count = 3;
    int index = count;
    uint8_t* chunk = locals.desc.chunks;
    do { BSTextureStreamer_ChunkDesc_ctor(chunk); chunk += 0x18; --index; } while (index >= 0);
    BSFixedString_ctor(&locals.fixedString);
    uint16_t format = 0x18;
    locals.desc.format = format;
    int result = (int)format - 0x17;
    void* id = BSResource_ID_ctor_char_BSResourceID(&locals.id, apName);
    if (BSTextureStreamer_GetDesc(id, &locals.desc) != 0)
        result = BSTextureDB_StreamerRequestHelper(arHandle, &locals.desc, (void *)(apName), abForceSRGB, auiMinLOD, auiPriority, aAllowDegrade);
    BSFixedString_dtor(&locals.fixedString);
    uint8_t* tail = (uint8_t*)&locals.fixedString;
    do { tail -= 0x18; BSTextureStreamer_ChunkDesc_dtor(tail); --count; } while (count >= 0);
    BSTextureStreamer_TextureDescHeader_dtor(&locals.desc);
    return result;
}
}   // namespace ns_BSTextureDB_StreamerRequest_char

// @f4 0x141c985f0  bsmain/BSTextureDB.cpp:460
namespace ns_BSTextureDB_lambda_0084b712_operator_call {
uint64_t BSTextureStreamer_ExistsIn(uint64_t);
uint64_t BSResource_Streamer_RescheduleEntry_NiTexture(uint64_t, uint64_t, uint32_t);
uint64_t BSTextureStreamer_EscalateHandle(uint64_t);
uint64_t BSTextureStreamer_WaitForStreamedHandle(uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_BSTextureDB;

uint8_t BSTextureDB_lambda_0084b712_operator_call(uint64_t self, uint64_t aHandle)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(aHandle);
    const uint64_t callResult1 = BSTextureStreamer_ExistsIn(value1);
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        const uint32_t value3 = *reinterpret_cast<const uint32_t*>(self);
        if (!(value3 != 0)) {
            const uint64_t callResult2 = BSTextureStreamer_WaitForStreamedHandle(aHandle);
            return 1;
        }
        const uint64_t callResult2 = BSTextureStreamer_EscalateHandle(aHandle);
        return 0;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(aHandle);
    if (!(value3 == 0)) {
        const uint64_t value4 = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
        const uint32_t value5 = *reinterpret_cast<const uint32_t*>(self);
        const uint64_t callResult2 = BSResource_Streamer_RescheduleEntry_NiTexture((value4 + 0x200), value3, value5);
        return 0;
    }
    return 0;
}
}   // namespace ns_BSTextureDB_lambda_0084b712_operator_call

// @f4 0x141c98680  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSTextureDB_lambda_29a6501f_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_Streamer_RescheduleEntry_NiTexture(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BSTextureDB_lambda_29a6501f_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiTexture((char*)BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_BSTextureDB_lambda_29a6501f_operator_call

// @f4 0x141c98740  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSTextureDB_lambda_abd14c52_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BSTextureDB_lambda_abd14c52_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_BSTextureDB_lambda_abd14c52_operator_call

// @f4 0x141c98760  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSTextureDB_lambda_abd14c52_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool BSTextureDB_lambda_abd14c52_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
	return true;
}
}   // namespace ns_BSTextureDB_lambda_abd14c52_helper_func_cdecl

// @f4 0x141c987b0  bsresource/BSResourceEntryDB.h:1147
namespace ns_BSTextureDB_lambda_f4e3275e_operator_call {
void BSResource_RHandleType_operator_assign_TESDataHandler(void* target, void* value);

// src: reasoned
struct Forwarder_141c987b0
{
    int32_t BSTextureDB_lambda_f4e3275e_operator_call(void* unused, void* value);

    uint64_t unk00;
    void*    target; // 0x08
};

// Passes the value on to the target. Always succeeds.
int32_t Forwarder_141c987b0::BSTextureDB_lambda_f4e3275e_operator_call(void* aKey, void* apEntry)
{
    BSResource_RHandleType_operator_assign_TESDataHandler(target, apEntry);
    return BSContainer::Continue;
}
}   // namespace ns_BSTextureDB_lambda_f4e3275e_operator_call

// @f4 0x141c987d0  bsresource/bsresourceentrycache.h:415
namespace ns_BSResource_REntryCache_Acquire_lambda_e1726938 {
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
  Entry(const ID &arID) throw()
      : EntryBase(arID), pNext(0), Data(), UserFlags(0) {}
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
  template <class F> ResourceEntry *Acquire(const ID &, const F &);
};
} // namespace BSResource
class NiTexture;
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
};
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
class lambda_e172693833dabca52a34d69e587c0514 {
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

// src: PC_PDB_2019 0x141c987d0
template <>
template <>
ResourceEntry *Cache::Acquire<lambda_e172693833dabca52a34d69e587c0514>(
    const ID &arID, const lambda_e172693833dabca52a34d69e587c0514 &arFunctor) {
  ResourceEntry *result = 0;
  BSSafeSleep spins;
  do {
    AcquireReadCtrl(spins);
    ResourceEntry **slot = BSResource_REntryCache_Search_NiTexture(this, arID, &BSResource_REntryCache_deadbeef_NiTexture);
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
      Ctrl.decrement();
    } else if (slot && Active + 1 < MaxActive) {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      result = BSResource_REntryCache_Create_NiPointer_NiTexture_BSTextureDB(this, arID);
      arFunctor(*result);
      if (TableSize > 32 && TombstoneCount > TableSize / 2) {
        BSResource_REntryCache_RemoveTombstones_NiTexture(this);
        insert(ppTable, TableSize, result);
      } else {
        *slot = result;
        TombstoneCount -= reused;
      }
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    } else {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      const unsigned oldSize = TableSize;
      const unsigned count = oldSize << 1;
      ResourceEntry **slots = static_cast<ResourceEntry **>(
          BSResource_DAP_Allocate(count * unsigned(sizeof(ResourceEntry *))));
      memset(slots, 0, size_t(count) * sizeof(*slots));
      for (unsigned i = 0; i < TableSize; ++i) {
        ResourceEntry *const &old = ppTable[i];
        if (old && old != &BSResource_REntryCache_deadbeef_NiTexture)
          insert(slots, count, old);
      }
      result = new ResourceEntry(arID);
      arFunctor(*result);
      insert(slots, count, result);
      BSResource_DAP_Deallocate(ppTable);
      TableSize = count;
      ppTable = slots;
      TombstoneCount = 0;
      unsigned limit = count * 2 / 3;
      MaxActive = limit < 16 ? 16 : limit;
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    }
  } while (!result);
  return result;
}
} // namespace BSResource
}   // namespace ns_BSResource_REntryCache_Acquire_lambda_e1726938

// @f4 0x141c98b80  bsresource/BSResourceEntryDB.h:1143
namespace ns_BSResource_EntryDBBase_CachedForEach_BSTextureDB {
struct EntryNode_141c98b80 {
    uint64_t fields[4];
};

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode_141c98b80* apEntry);
extern "C" void BSResource_EntryQueue_Push_NiTexture(void* apQueue, EntryNode_141c98b80* apEntry);

struct QueueSlot_141c98b80 {
    EntryNode_141c98b80* pHead;
    EntryNode_141c98b80** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_141c98b80* apEntry) {
        BSResource_EntryQueue_Push_NiTexture(this, apEntry);
    }
};

struct BucketQueue_141c98b80 {
    QueueSlot_141c98b80 Buckets[64];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_141c98b80* apEntry) {
        uint32_t s = uiStep + (64U - 1U);
        Buckets[s & (64U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr_141c98b80 {
    uint64_t aHeader[17632];
    BucketQueue_141c98b80 ReleaseQueue;

    void Release(EntryNode_141c98b80* apEntry) {
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry)) {
            ReleaseQueue.Push(apEntry);
        }
    }
};

extern "C" EntryDBMgr_141c98b80* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

struct LockCtx_141c98b80 {
    void* pArg;
    EntryNode_141c98b80** ppOutEntry;
};

extern "C" void BSResource_REntryCache_ForEach_NiTexture(void* apLock, LockCtx_141c98b80* apCtx);

struct CacheOwner_141c98b80 {
    uint64_t aState[16];
    uint64_t uiLock;

    void CachedForEach(void* apArg);
};

// src: PC_PDB_2019 0x141c98b80
void CacheOwner_141c98b80::CachedForEach(void* aFunctor) {
    EntryNode_141c98b80* h = 0;
    LockCtx_141c98b80 ctx;
    ctx.pArg = aFunctor;
    ctx.ppOutEntry = &h;
    BSResource_REntryCache_ForEach_NiTexture(&uiLock, &ctx);
    if (h) {
        BSTSingletonSDMBase_pinstanceS_BSTextureDB->Release(h);
    }
}
}   // namespace ns_BSResource_EntryDBBase_CachedForEach_BSTextureDB

// @f4 0x141c98c00  bsresource/bsresourceentrycache.h:388
struct _141c98c00_VolInt {
    volatile long v;
    _141c98c00_VolInt() {}
    explicit _141c98c00_VolInt(long x) : v(x) {}
};

static __forceinline long _141c98c00_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _141c98c00_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_ForEachImpl_NiTexture(_141c98c00_Lock* self, void* arg);
}


struct _141c98c00_Lock {
    _141c98c00_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _141c98c00_Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = _141c98c00_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_141c98c00(void* arg);
};


void _141c98c00_Lock::WithReadLock_141c98c00(void* arg) {
    LockRead();
    BSResource_REntryCache_ForEachImpl_NiTexture(this, arg);
    _InterlockedDecrement(&lock.v);
}

// @f4 0x141c98cb0  bsresource/bsresourceentrycache.h:218
namespace ns_BSResource_REntryCache_ForEachImpl_NiTexture {
struct StreamedResource141c98cb0 {
    char pad00[0xc];
    volatile uint32_t stateFlags;
};

struct ResourceSlotTable141c98cb0 {
    void* unk00;
    StreamedResource141c98cb0** slots;
    uint32_t slotCount;

    void CopyLoadedResources(ResourceSlotTable141c98cb0* target);
};

inline uint32_t AtomicCompareExchange141c98cb0(volatile uint32_t* dest, volatile uint32_t exchange, volatile uint32_t comparand)
{
    return _InterlockedCompareExchange((long*)dest, exchange, comparand);
}

extern StreamedResource141c98cb0 BSResource_REntryCache_deadbeef_NiTexture;
extern void BSResource_RHandleType_operator_assign_TESDataHandler(StreamedResource141c98cb0** dest, StreamedResource141c98cb0* resource);

// src: reasoned name
void ResourceSlotTable141c98cb0::CopyLoadedResources(ResourceSlotTable141c98cb0* arFunctor)
{
    for (uint32_t i = 0; i < slotCount; ++i) {
        StreamedResource141c98cb0* resource = slots[i];
        if (resource && resource != &BSResource_REntryCache_deadbeef_NiTexture) {
            StreamedResource141c98cb0* acquired = 0;
            uint32_t flags = resource->stateFlags;
            uint32_t state = flags & 0x70000000;
            while (state == 0x30000000 || state == 0x40000000) {
                uint32_t prev = AtomicCompareExchange141c98cb0(&resource->stateFlags, flags + 1, flags);
                if (prev == flags)
                    acquired = resource;
                flags = prev;
                state = prev & 0x70000000;
                if (acquired)
                    break;
            }
            if (acquired)
                BSResource_RHandleType_operator_assign_TESDataHandler(arFunctor->slots, slots[i]);
        }
    }
}
}   // namespace ns_BSResource_REntryCache_ForEachImpl_NiTexture

// @f4 0x141c98d80  bsresource/bsresourceentryqueue.h:275
namespace ns_BSResource_EntryBucketQueue_Process_lambda_592d2cd0 {
struct PoolNode {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    PoolNode* next;
};

struct PoolBucket {
    uint32_t lock;
    uint32_t field_04;
    PoolNode* head;
    PoolNode** tail;

    bool PopHead(PoolNode*& node) {
        PoolNode* first = head;
        if (first == 0) {
            return false;
        }
        node = first;
        head = first->next;
        first->next = 0;
        return true;
    }
};

struct BucketPool {
    PoolBucket buckets[64];
    uint32_t cursor;
};

struct PoolOwner {
    void* target;
};

extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t milliseconds);
void BSResource_EntryDBBase_ReleaseEntry_BSTextureDB(void* target, PoolNode* node, uint32_t index);

// Takes the next bucket in round-robin order, then drains its list one node at a time.
void BSResource_EntryBucketQueue_Process_lambda_592d2cd0(BucketPool* pool, PoolOwner* aFunctor) {
    uint32_t index;
    do {
        index = pool->cursor;
    } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&pool->cursor), (index + 1) & 0x3f, index) != index);

    PoolBucket* bucket = &pool->buckets[index];
    PoolNode* node = 0;
    for (;;) {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&bucket->lock), 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();

        bool popped = bucket->PopHead(node);
        if (popped && bucket->head == 0) {
            bucket->tail = &bucket->head;
        }

        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&bucket->lock), 0);

        if (!popped) {
            break;
        }
        BSResource_EntryDBBase_ReleaseEntry_BSTextureDB(aFunctor->target, node, index);
    }
}
}   // namespace ns_BSResource_EntryBucketQueue_Process_lambda_592d2cd0

// @f4 0x141c98e70  bsmain/BSQueuedResourceCollection.h:192
namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_0084b712 {
namespace BSResource
{
    // src: reasoned (BSResource::ID: file, extension and directory hashes)
    struct ID
    {
        unsigned int uiFile;
        unsigned int uiExt;
        unsigned int uiDir;
    };

    // The resource entry a handle points to. Its control word is shared with the streaming threads (an atomic
    // value, hence volatile); bits 28-30 are the load state.
    struct Entry_141c98e70
    {
        ID kName;                       // 0x00
        volatile unsigned int uiCtrl;   // 0x0c
    };

    // src: map BSResource::Streamer<...BSTextureDB...,1024>::RescheduleEntry
    struct Streamer_141c98e70
    {
        void BSResource_Streamer_RescheduleEntry_NiTexture(Entry_141c98e70* apEntry, unsigned int auiPriority);
    };

    // src: map BSResource::EntryDB<BSTextureDB::DBTraits> (only its streamer is used here)
    struct EntryDB_141c98e70
    {
        unsigned char unk000[0x200];
        Streamer_141c98e70 kStreamer;   // 0x200
    };
}

namespace BSTextureStreamer
{
    bool ExistsIn(const BSResource::ID& arID);
}

// src: data name BSResource::EntryDB<BSTextureDB::DBTraits>::pinstanceS
extern BSResource::EntryDB_141c98e70* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

// src: PC_PDB_2019 BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>,2>::HandleEntry
struct HandleEntry_141c98e70
{
    BSResource::Entry_141c98e70* pHandle;  // 0x00 (RHandleType)
    unsigned __int64 uiUnk08;              // 0x08
    unsigned int uiNext;                   // 0x10
    unsigned int uiUnk14;                  // 0x14
};

// src: map BSTextureStreamer::EscalateHandle (two overloads)
void BSTextureStreamer_WaitForStreamedHandle(HandleEntry_141c98e70& arHandle);
void BSTextureStreamer_EscalateHandle(HandleEntry_141c98e70& arHandle);

// src: PC_PDB_2019 BSTSmallArray<HandleEntry,2>: the top bit of the size word marks the inline buffer
struct HandleArray_141c98e70
{
    unsigned int uiSize;  // 0x00
    unsigned int uiPad;   // 0x04
    union
    {
        HandleEntry_141c98e70* pHeapData;   // 0x08
        HandleEntry_141c98e70 kLocal[2];    // 0x08
    };
    unsigned int uiCount;  // 0x38

    HandleEntry_141c98e70* GetData() { return (uiSize & 0x80000000) ? kLocal : pHeapData; }
    HandleEntry_141c98e70& operator[](unsigned int auiIndex) { return GetData()[auiIndex]; }
};

// The texture database's reschedule lambda (captures the priority by value).
struct lambda_0084b712d22f7918840185656ddc6a88
{
    unsigned int uiPriority;

    bool operator()(HandleEntry_141c98e70& arEntry) const
    {
        bool bKeep = true;
        if (BSTextureStreamer::ExistsIn(arEntry.pHandle->kName))
        {
            if (uiPriority == 0)
            {
                BSTextureStreamer_WaitForStreamedHandle(arEntry);
                bKeep = false;
            }
            else
                BSTextureStreamer_EscalateHandle(arEntry);
        }
        else if (arEntry.pHandle)
            BSTSingletonSDMBase_pinstanceS_BSTextureDB->kStreamer.BSResource_Streamer_RescheduleEntry_NiTexture(arEntry.pHandle, uiPriority);
        return bKeep;
    }
};

// src: PC_PDB_2019 BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>,2> (208 bytes)
class BSQueuedResourceCollection_141c98e70
{
public:
    unsigned int BSQueuedResourceCollection_ProcessBusyHandles_lambda_0084b712(const lambda_0084b712d22f7918840185656ddc6a88& aFunctor);

private:
    static bool IsBusy(const HandleEntry_141c98e70& arEntry)
    {
        if (!arEntry.pHandle)
            return false;
        const unsigned int uiState = arEntry.pHandle->uiCtrl & 0x70000000;
        return uiState == 0x10000000 || uiState == 0x20000000;
    }

    unsigned char unk00[0x78];
    unsigned int uiBusyCount;          // 0x78
    unsigned char unk7c[0xc];
    HandleArray_141c98e70 HandlesA;    // 0x88
    unsigned int BusyList;             // 0xc8
};

// src: PC_PDB_2019 0x141c98e70 (ProcessBusyHandles<lambda_0084b712d22f7918840185656ddc6a88>)
unsigned int BSQueuedResourceCollection_141c98e70::BSQueuedResourceCollection_ProcessBusyHandles_lambda_0084b712(const lambda_0084b712d22f7918840185656ddc6a88& aFunctor)
{
    unsigned int* puiIndex = &BusyList;
    unsigned int uiIndex;
    while ((uiIndex = *puiIndex) != 0xffffffff)
    {
        if (IsBusy(HandlesA[uiIndex]) && aFunctor(HandlesA[uiIndex]))
            puiIndex = &HandlesA[uiIndex].uiNext;
        else
        {
            *puiIndex = HandlesA[uiIndex].uiNext;
            --uiBusyCount;
        }
    }
    return uiBusyCount;
}
}   // namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_0084b712

// @f4 0x141c99050  bsmain/BSQueuedResourceCollection.h:192
namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_29a6501f {
// addr: 0x141c9e280
// src: reasoned name

extern "C" {
void BSResource_Streamer_RescheduleEntry_NiTexture(void*, void*, uint32_t);
}
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

struct Element {
    void* item;
    uint64_t unk;
    uint32_t next;
};

struct Item {
    char pad[0xc];
    uint32_t state;
};

uint32_t BSQueuedResourceCollection_ProcessBusyHandles_lambda_29a6501f(Group* self, uint32_t* aFunctor)
{
    uint32_t* link = &self->index;
    uint32_t idx = *link;
    while (idx != 0xffffffffu) {
        std::atomic_thread_fence(std::memory_order_acquire);
        Element* d1 = (self->flags & 0x80000000u) ? (Element*)&self->array : (Element*)self->array;
        void* item = d1[idx].item;
        bool keep = false;
        if (item) {
            uint32_t state = ((Item*)item)->state & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                std::atomic_thread_fence(std::memory_order_acquire);
                Element* d2 = (self->flags & 0x80000000u) ? (Element*)&self->array : (Element*)self->array;
                void* item2 = d2[idx].item;
                if (item2) {
                    BSResource_Streamer_RescheduleEntry_NiTexture((char*)BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, item2, *aFunctor);
                }
                std::atomic_thread_fence(std::memory_order_acquire);
                Element* d3 = (self->flags & 0x80000000u) ? (Element*)&self->array : (Element*)self->array;
                link = &d3[idx].next;
                keep = true;
            }
        }
        if (!keep) {
            std::atomic_thread_fence(std::memory_order_acquire);
            Element* d4 = (self->flags & 0x80000000u) ? (Element*)&self->array : (Element*)self->array;
            *link = d4[idx].next;
            --self->count;
        }
        idx = *link;
    }
    return self->count;
}
}   // namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_29a6501f

// @f4 0x141c99170  bsmain/BSQueuedResourceCollection.h:192
namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_abd14c52 {
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern "C" void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* db, void* handle);

struct ResourceEntry {
    uint8_t pad00[0x0c];
    volatile uint32_t stateFlags;
};

struct QueuedNode {
    ResourceEntry* entry;
    uint64_t pad08;
    uint32_t nextIndex;
    uint32_t pad14;
};

struct QueuedResourceList {
    uint8_t pad00[0x78];
    uint32_t pendingCount;
    uint8_t pad7c[0x0c];
    uint32_t capacityAndFlags;
    uint32_t pad8c;
    union {
        QueuedNode* heapData;
        uint8_t localStorage[0x38];
    };
    uint32_t headIndex;

    __forceinline QueuedNode* Data() {
        return (capacityAndFlags & 0x80000000u) ? reinterpret_cast<QueuedNode*>(localStorage) : heapData;
    }

    uint32_t DrainPending();
};

// Drains queued resource nodes and requests loading for entries in states 1 or 2.
// src: PC_PDB_2019 0x141c99170
uint32_t QueuedResourceList::DrainPending() {
    uint32_t* pCur = &headIndex;
    uint32_t idx = *pCur;
    while (idx != 0xffffffffu) {
        ResourceEntry* entry = Data()[idx].entry;
        if (entry != nullptr) {
            uint32_t state = entry->stateFlags & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, &Data()[idx]);
            }
        }
        *pCur = Data()[idx].nextIndex;
        --pendingCount;
        idx = *pCur;
    }
    return pendingCount;
}
}   // namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_abd14c52

// @f4 0x141c99280  bsmain/BSQueuedResourceCollection.h:134
namespace ns_BSQueuedResourceCollection_ctor_BSTextureDB_2 {
// BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 2>: queued resource collection (primary vtable
// at +0, BSResource::IEntryDB::PostFlushNotify vtable at +0x60).  src: RTTI
struct BSQueuedResourceCollection_BSTextureDB {
    const void* const* vtable;
    uint8_t unk08[0x58];
    const void* const* postFlushNotifyVtable;
    uint8_t unk68[0x20];
    uint32_t unk88;
    uint8_t unk8c[0x34];
    uint32_t queueSize;
    uint32_t unkc4;
    int32_t unkc8;
};

// vtables of the collection and of its PostFlushNotify subobject (src: RTTI)
extern const void* const BSQueuedResourceCollection_vftable_BSTextureDB_QueuedFile[];
extern const void* const BSQueuedResourceCollection_vftable_BSTextureDB_IEntryDB[];
// base-class constructor
void BSQueuedResourceCollectionBase_ctor_IO_TASK_PRIORITY(BSQueuedResourceCollection_BSTextureDB* collection);
// BSTArrayBase constructor
void BSTArrayBase_ctor(uint32_t* arrayBase);

// src: RTTI: constructor of BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 2>
BSQueuedResourceCollection_BSTextureDB* ConstructBSQueuedResourceCollection_BSTextureDB(BSQueuedResourceCollection_BSTextureDB* collection)
{
    BSQueuedResourceCollectionBase_ctor_IO_TASK_PRIORITY(collection);
    collection->vtable = BSQueuedResourceCollection_vftable_BSTextureDB_QueuedFile;
    collection->postFlushNotifyVtable = BSQueuedResourceCollection_vftable_BSTextureDB_IEntryDB;
    collection->unk88 = 0x80000000;
    BSTArrayBase_ctor(&collection->queueSize);
    collection->unkc8 = -1;
    return collection;
}
}   // namespace ns_BSQueuedResourceCollection_ctor_BSTextureDB_2

// @f4 0x141c992d0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTextureDB_48 {
void BSTArrayBase_ctor(uint32_t*);

struct Object {
    uint32_t flags;
};

void* BSTArray_ctor_BSTextureDB_48(Object* obj)
{
    obj->flags = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(obj) + 0x38));
    return obj;
}
}   // namespace ns_BSTArray_ctor_BSTextureDB_48

// @f4 0x141c99370  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_ctor_BSTextureDB_2 {
void BSTArrayBase_ctor(uint32_t*);

struct Object {
    uint32_t flags;
};

void* BSTSmallArray_ctor_BSTextureDB_2(Object* obj)
{
    obj->flags = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(obj) + 0x38));
    return obj;
}
}   // namespace ns_BSTSmallArray_ctor_BSTextureDB_2

// @f4 0x141c993a0  bsresource/bsresourceentry.h:146
namespace ns_BSResource_Entry_ctor_NiTexture_BSTextureDB_uint {
void BSResource_EntryBase_ctor_uint(void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field1;
    void* field2;
    int32_t field3;
};

void* BSResource_Entry_ctor_NiTexture_BSTextureDB_uint(void* apArg1)
{
    BSResource_EntryBase_ctor_uint(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field1 = nullptr;
    obj->field2 = nullptr;
    obj->field3 = 0;
    return apArg1;
}
}   // namespace ns_BSResource_Entry_ctor_NiTexture_BSTextureDB_uint

// @f4 0x141c99400  bsresource/BSResourceEntryDB.h:1385
namespace ns_BSResource_EntryDB_BSTextureDB_DBTraits_ctor {
extern "C" void __fastcall BSResource_IEntryDB_ctor(void* p);
extern "C" void __fastcall BSResource_EntryDBBase_ctor_BSTextureDB(void* p);
extern "C" uint8_t BSResource_EntryDB_BSTextureDB_DBTraits_vftable[];

struct Derived;
extern "C" Derived* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

struct Base0 {
    void* vtbl;
    uint8_t pad[0xf8];
    Base0() { BSResource_IEntryDB_ctor(this); }
};

struct Base1 {
    uint8_t pad[0x22c80];
    Base1() { BSResource_EntryDBBase_ctor_BSTextureDB(this); }
};

struct Base2 {
    uint64_t val;
};

struct Derived : public Base0, public Base1, public Base2 {
    // src: reasoned name
    Derived();
};

Derived::Derived() {
    Base2* b = (Base2*)((char*)this + 0x22d80);
    BSTSingletonSDMBase_pinstanceS_BSTextureDB = b ? (Derived*)((char*)b - 0x22d80) : 0;
    vtbl = BSResource_EntryDB_BSTextureDB_DBTraits_vftable;
}
}   // namespace ns_BSResource_EntryDB_BSTextureDB_DBTraits_ctor

// @f4 0x141c99470  bsresource/BSResourceEntryDB.h:486
namespace ns_BSResource_EntryDBBase_ctor_BSTextureDB {
extern "C" {
void* BSResource_DAP_Allocate(uint64_t size);
void* memset_2(void* dst, int val, uint64_t size);
void BSResource_Streamer_ctor_NiPointer(void* streamer);
}

namespace BSResource {

struct VolInt {
    volatile uint32_t v;
    explicit VolInt(uint32_t x) : v(x) {}
};

struct Queue {
    uint32_t uiLock;
    uint32_t pad04;
    void* pHead;
    void** ppTail;
    Queue() : uiLock(0), pHead(0), ppTail(&pHead) {}
};

struct REntryCache {
    VolInt kLock;
    uint32_t pad04;
    void* ppTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint32_t uiMinCap;
    uint32_t uiMaxLoad;

    REntryCache() : kLock(VolInt(0).v) {
        void* tbl = BSResource_DAP_Allocate(0x200);
        ppTable = tbl;
        uiCapacity = 0x40;
        uiTombstones = 0;
        uiCount = 0;
        uiMinCap = 0x10;
        uiMaxLoad = 0;
        memset_2(tbl, 0, 0x200);
    }
};

struct Streamer {
    uint8_t raw[0x22500];
    Streamer() { BSResource_Streamer_ctor_NiPointer(this); }
};

struct EntryDBBase {
    void* p0;
    uint32_t ui8;
    uint8_t bC;
    uint8_t pad0d[0x73];
    REntryCache kCache;
    uint8_t padA8[0x58];
    Streamer kStreamer;
    Queue aQueues[64];
    uint32_t uiCur;

    EntryDBBase();
};

// Initializes the resource entry database, hash table, streamer, and release queues.
// src: PC_PDB_2019 0x141c99470
EntryDBBase::EntryDBBase()
    : p0(0), ui8(8), bC(0), uiCur(0)
{
}

} // namespace BSResource
}   // namespace ns_BSResource_EntryDBBase_ctor_BSTextureDB

// @f4 0x141c99550  bsmain/bstexturestreamertypes.h:126
namespace ns_BSTextureStreamer_NativeDesc_BSGraphics_TextureHeader_ctor_BSTextureDB {
// One 0x18-byte slot.
struct ChunkDesc
{
    uint64_t data[3];
};

void BSTextureStreamer_TextureDescHeader_ctor_ushort(void* base, uint32_t mode);
void BSTextureStreamer_ChunkDesc_ctor(ChunkDesc* slot);
void BSFixedString_ctor(FixedString* string);

// Four slots and a name on top of the base part.
struct SlotOwner
{
    uint64_t unknown00;
    uint16_t unknown08[3];
    uint16_t entrySize;  // 0x0e
    void* current;       // 0x10
    ChunkDesc slots[4];       // 0x18
    FixedString name;    // 0x78

    SlotOwner* BSTextureStreamer_NativeDesc_BSGraphics_TextureHeader_ctor_BSTextureDB();
};

// Constructor: builds the base part, the four slots and the name, then sets the entry size.
SlotOwner* SlotOwner::BSTextureStreamer_NativeDesc_BSGraphics_TextureHeader_ctor_BSTextureDB()
{
    BSTextureStreamer_TextureDescHeader_ctor_ushort(this, 0);
    current = 0;
    ChunkDesc* slot = slots;
    for (int i = 3; i >= 0; --i)
    {
        BSTextureStreamer_ChunkDesc_ctor(slot);
        ++slot;
    }
    BSFixedString_ctor(&name);
    entrySize = 0x18;
    return this;
}
}   // namespace ns_BSTextureStreamer_NativeDesc_BSGraphics_TextureHeader_ctor_BSTextureDB

// @f4 0x141c995c0
void BSTLocklessQueue_ObjQueueBase_ctor_NiTexture(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_NiTexture(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_NiTexture(apThis);
	return apThis;
}

// @f4 0x141c995e0  bscore/bstlocklessqueue.h:386
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_NiTexture {
struct Entry {
    int64_t f00;
    int64_t f08;
    uint64_t f10[6];
    Entry() : f00(-1), f08(-1) {
        f10[0] = 0;
        f10[1] = 0;
        f10[2] = 0;
        f10[3] = 0;
        f10[4] = 0;
        f10[5] = 0;
    }
};

struct Ring {
    void* buf[2048];
    volatile long f10000;
    uint8_t pad0[0x7c];
    volatile long f10080;
    uint8_t pad1[0x7c];
    volatile long f10100;
    uint8_t pad2[0x7c];
    volatile long f10180;
    uint8_t pad3[0x7c];

    Ring() {
        memset(buf, 0, sizeof(buf));
        f10000 = 0;
        f10100 = 0;
        f10080 = 0;
        f10180 = 0;
    }
};

extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_NiTexture(Ring* r, Entry* e);

struct LockFreeEntryMap {
    Entry entries[1024];
    Ring ring1;
    Ring ring2;

    LockFreeEntryMap();
};

// Initializes the lock-free entry map and enqueues all 1024 free entries.
// src: reasoned name
LockFreeEntryMap::LockFreeEntryMap() {
    for (int i = 0; i < 1024; ++i) {
        BSTLocklessQueue_PtrMultiProdCons_Add_NiTexture(&ring2, &entries[i]);
    }
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_NiTexture

// @f4 0x141c997c0  bscore/bstlocklessqueue.h:193
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x4000];
    uint32_t count4000;
    char unknown4004[0x7c];
    uint32_t count4080;
    char unknown4084[0x7c];
    uint32_t count4100;
    char unknown4104[0x7c];
    uint32_t count4180;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor_NiTexture();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor_NiTexture()
{
    memset(data, 0, sizeof(data));
    count4000 = 0;
    count4100 = 0;
    count4080 = 0;
    count4180 = 0;
    return this;
}

// @f4 0x141c99800  bsresource/bsresourceentrycache.h:341
namespace ns_BSResource_REntryCache_ctor_NiTexture {
void* BSResource_DAP_Allocate(uint64_t size);

// src: reasoned name
struct CounterInit {
    volatile uint32_t value;
    CounterInit(uint32_t v) : value(v) {}
};
// A counter shared between threads.  src: reasoned name
struct Counter {
    volatile uint32_t value;
    Counter(const CounterInit& init) : value(init.value) {}
};
// A table of 0x40 eight-byte slots.  src: reasoned name
struct SlotTable {
    Counter counter;
    void** slots;
    uint32_t capacity;
    uint32_t unknown014;
    uint32_t count;
    uint32_t growBy;
    uint32_t unknown020;

    SlotTable();
};

SlotTable::SlotTable()
    : counter(CounterInit(0))
{
    slots = (void**)BSResource_DAP_Allocate(0x200);
    capacity = 0x40;
    unknown014 = 0;
    count = 0;
    growBy = 0x10;
    unknown020 = 0;
    memset(slots, 0, 0x200);
}
}   // namespace ns_BSResource_REntryCache_ctor_NiTexture

// @f4 0x141c999b0  bsresource/BSResourceEntryDB.h:436
namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BSTextureDB_ArgsType {
extern "C" void BSFixedString_ctor_2(void* self);

struct Src {
    uint32_t unk00;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
    uint8_t unk08;
};

struct Dst {
    uint32_t unk00;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
    uint8_t unk0c;
    uint8_t unk0d;
    uint8_t unk0e;
    uint8_t unk0f;
};

extern "C" Dst* BSResource_EntryDBTraits_CArgs_ctor_BSTextureDB_ArgsType(Dst* self, Src* aNameText, Src* arUserArgs)
{
    self->unk00 = arUserArgs->unk00;
    self->unk04 = arUserArgs->unk04;
    self->unk05 = arUserArgs->unk05;
    self->unk06 = arUserArgs->unk06;
    self->unk07 = arUserArgs->unk07;
    self->unk08 = arUserArgs->unk08;
    BSFixedString_ctor_2(reinterpret_cast<uint8_t*>(self) + 0x10);
    return self;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BSTextureDB_ArgsType

// @f4 0x141c99a00  bsresource/BSResourceEntryDB.h:440
namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BSTextureDB {
uint64_t BSFixedString_ctor_2(uint64_t, uint64_t);

uint64_t BSResource_EntryDBTraits_CArgs_ctor_BSTextureDB(uint64_t self, uint64_t arRhs)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arRhs);
    *reinterpret_cast<uint32_t*>(self) = value1;
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>((arRhs + 16) - 0xc);
    *reinterpret_cast<uint8_t*>((self + 16) - 0xc) = static_cast<uint8_t>(static_cast<uint32_t>(value3));
    const uint8_t value5 = *reinterpret_cast<const uint8_t*>((arRhs + 16) - 0xb);
    *reinterpret_cast<uint8_t*>((self + 16) - 0xb) = static_cast<uint8_t>(static_cast<uint32_t>(value5));
    const uint8_t value7 = *reinterpret_cast<const uint8_t*>((arRhs + 16) - 0xa);
    *reinterpret_cast<uint8_t*>((self + 16) - 0xa) = static_cast<uint8_t>(static_cast<uint32_t>(value7));
    const uint8_t value9 = *reinterpret_cast<const uint8_t*>((arRhs + 16) - 0x9);
    *reinterpret_cast<uint8_t*>((self + 16) - 0x9) = static_cast<uint8_t>(static_cast<uint32_t>(value9));
    const uint8_t value11 = *reinterpret_cast<const uint8_t*>((arRhs + 16) - 0x8);
    *reinterpret_cast<uint8_t*>((self + 16) - 0x8) = static_cast<uint8_t>(static_cast<uint32_t>(value11));
    BSFixedString_ctor_2((self + 16), (arRhs + 16));
    return self;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BSTextureDB

// @f4 0x141c99a50  bsmain/BSQueuedResourceCollection.h:109
namespace ns_BSQueuedResourceCollection_HandleEntry_ctor_BSTextureDB_2 {
struct Object
{
    uint64_t unknown000;
    uint8_t unknown008[0x8];
    uint32_t unknown010;
};

void BSFixedString_ctor_3(uint8_t* destination, uint8_t* source);

Object* BSQueuedResourceCollection_HandleEntry_ctor_BSTextureDB_2(Object* destination, Object* aRhs)
{
    destination->unknown000 = aRhs->unknown000;
    aRhs->unknown000 = 0;
    BSFixedString_ctor_3(destination->unknown008, aRhs->unknown008);
    destination->unknown010 = aRhs->unknown010;
    aRhs->unknown010 = 0xffffffff;
    return destination;
}
}   // namespace ns_BSQueuedResourceCollection_HandleEntry_ctor_BSTextureDB_2

// @f4 0x141c99aa0  bsmain/BSQueuedResourceCollection.h:104
void BSFixedString_ctor_3(void* apThis, void* apArg);

void** BSQueuedResourceCollection_HandleEntry_ctor_BSTextureDB_RHandleType_NiPointer_NiTexture(void** apThis, void** apOther, void* apArg)
{
	apThis[0] = *apOther;
	*apOther = 0;
	BSFixedString_ctor_3(apThis + 1, apArg);
	*reinterpret_cast<int*>(apThis + 2) = -1;
	return apThis;
}

// @f4 0x141c99b10
namespace ns_BSQueuedResourceCollection_dtor_BSTextureDB_2 {
struct Member60;
struct ArrayCount;
struct Member88;
struct OwnerBase;
void BSTArray_Clear_BSTextureDB_48(Member88* member, bool freeBlock) throw();
void BSTArrayBase_dtor(ArrayCount* count) throw();
void BSResource_IEntryDB_PostFlushNotify_dtor(Member60* member) throw();
void QueuedFile_dtor(OwnerBase* base) throw();

// src: reasoned name
struct Member60 {
    char unknown000;
    ~Member60() { BSResource_IEntryDB_PostFlushNotify_dtor(this); }
};

// The count of an array; its destructor is the shared one.  src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
    ~ArrayCount() { BSTArrayBase_dtor(this); }
};

// A block owner whose array count sits at +0x38.  src: reasoned name
struct Member88 {
    char unknown000[0x38];
    ArrayCount count;
    ~Member88() { BSTArray_Clear_BSTextureDB_48(this, true); }
};

// src: reasoned name
struct OwnerBase {
    char unknown000;
    ~OwnerBase() { QueuedFile_dtor(this); }
};

// An object whose members are torn down before its base.  src: reasoned name
struct Owner : OwnerBase {
    char unknown001[0x5f];
    Member60 member60;
    char unknown061[0x27];
    Member88 member88;

    ~Owner();
};

// The members and the base are torn down.
Owner::~Owner()
{
}
}   // namespace ns_BSQueuedResourceCollection_dtor_BSTextureDB_2

// @f4 0x141c99b60  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTextureDB_48 {
void BSTArray_Clear_BSTextureDB_48(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSTArray_dtor_BSTextureDB_48(void* apArg1)
{
    BSTArray_Clear_BSTextureDB_48(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x38));
}
}   // namespace ns_BSTArray_dtor_BSTextureDB_48

// @f4 0x141c99bb0
namespace ns_BSTSmallArray_dtor_BSTextureDB_2 {
void BSTArray_Clear_BSTextureDB_48(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSTSmallArray_dtor_BSTextureDB_2(void* apArg1)
{
    BSTArray_Clear_BSTextureDB_48(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x38));
}
}   // namespace ns_BSTSmallArray_dtor_BSTextureDB_2

// @f4 0x141c99be0  bsresource/BSResourceEntryDB.h:1388
namespace ns_BSResource_EntryDB_BSTextureDB_DBTraits_dtor {
extern void* BSResource_EntryDB_BSTextureDB_DBTraits_vftable[];extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
struct Manager;struct Entry{void* field00;void* field08;void* field10;void BSFixedString_dtor();};struct Queue{void BSResource_EntryBucketQueue_Process_lambda_592d2cd0(Manager**);};struct Member{void BSResource_REntryCache_Clear_NiTexture();};struct Manager{void BSResource_EntryDBBase_EmptyLoadQueue_BSTextureDB();};void BSResource_DAP_Deallocate(void*);
// The shared headers do not yet describe this manager's large embedded layout.
struct Object{void* vtable;void BSResource_IEntryDB_dtor();void BSResource_EntryDB_BSTextureDB_DBTraits_dtor();};
void Object::BSResource_EntryDB_BSTextureDB_DBTraits_dtor(){vtable=BSResource_EntryDB_BSTextureDB_DBTraits_vftable;Manager* manager=reinterpret_cast<Manager*>(reinterpret_cast<char*>(this)+0x100);manager->BSResource_EntryDBBase_EmptyLoadQueue_BSTextureDB();{Manager* current=manager;for(size_t count=64;count;--count)reinterpret_cast<Queue*>(reinterpret_cast<char*>(manager)+0x22600)->BSResource_EntryBucketQueue_Process_lambda_592d2cd0(&current);}BSTSingletonSDMBase_pinstanceS_BSTextureDB=0;Entry* end=reinterpret_cast<Entry*>(reinterpret_cast<char*>(manager)+0x22510);for(int i=1023;i>=0;--i)(--end)->BSFixedString_dtor();reinterpret_cast<Member*>(reinterpret_cast<char*>(manager)+0x80)->BSResource_REntryCache_Clear_NiTexture();BSResource_DAP_Deallocate(*reinterpret_cast<void**>(reinterpret_cast<char*>(manager)+0x88));BSResource_IEntryDB_dtor();}
}   // namespace ns_BSResource_EntryDB_BSTextureDB_DBTraits_dtor

// @f4 0x141c99ca0  bsresource/BSResourceEntryDB.h:488
namespace ns_BSResource_EntryDBBase_dtor_BSTextureDB {
struct BSFixedString
{
    ~BSFixedString();
    uint8_t unknown000[0x18];
};

extern "C" void BSResource_REntryCache_Clear_NiTexture(void* object);
extern "C" void BSResource_DAP_Deallocate(void* object);

struct Object
{
    uint8_t unknown000[0x80];
    uint8_t unknown080[8];
    void* unknown088;
    uint8_t unknown090[0x1c480];
    BSFixedString strings[0x400];
};

void BSResource_EntryDBBase_dtor_BSTextureDB(Object* object)
{
    int count = 0x3ff;
    BSFixedString* element = &object->strings[0x400];
    do
    {
        --element;
        element->~BSFixedString();
    } while (--count >= 0);
    BSResource_REntryCache_Clear_NiTexture(&object->unknown080);
    BSResource_DAP_Deallocate(object->unknown088);
}
}   // namespace ns_BSResource_EntryDBBase_dtor_BSTextureDB

// @f4 0x141c99d80  bsresource/bsresourceentrycache.h:346
namespace ns_BSResource_REntryCache_dtor_NiTexture {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk8;
};

void BSResource_REntryCache_Clear_NiTexture(NiAVObject* object);
void BSResource_DAP_Deallocate(void* unk8);

void BSResource_REntryCache_dtor_NiTexture(NiAVObject* object)
{
    BSResource_REntryCache_Clear_NiTexture(object);
    BSResource_DAP_Deallocate(object->unk8);
}
}   // namespace ns_BSResource_REntryCache_dtor_NiTexture

// @f4 0x141c99da0  bsresource/bsresourcestreamer.h:449
namespace ns_BSResource_Streamer_dtor_NiTexture {
void BSFixedString_dtor(void* string);

struct Entry {
    char name[0x18];
};

struct Table {
    char unk00[0x1c410];
    Entry entries[0x400];  // 1c410
};

// src: reasoned; releases the name of every entry, last first (an array destructor). Name unknown.
void BSResource_Streamer_dtor_NiTexture(Table* table)
{
    int i = 0x3ff;
    Entry* entry = table->entries + 0x400;
    for (; i >= 0; --i) {
        --entry;
        BSFixedString_dtor(entry);
    }
}
}   // namespace ns_BSResource_Streamer_dtor_NiTexture

// @f4 0x141c99ec0
namespace ns_BSQueuedResourceCollection_scalar_deleting_dtor_BSTextureDB_2 {
// src: PC_PDB_2019 0x141c99ec0
// BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>,2>::`scalar deleting destructor'

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* allocator, int* lockState) throw();
void MemoryManager_Deallocate(void* allocator, void* block, bool aligned) throw();
void BSTArray_Clear_BSTextureDB_48(void* state, bool flag) throw();
void BSTArrayBase_dtor(void* array) throw();
void BSResource_IEntryDB_PostFlushNotify_dtor(void* subObject) throw();
void QueuedFile_dtor(void* object) throw();

// src: RTTI QueuedFile
struct QueuedFile {
    ~QueuedFile() throw() { QueuedFile_dtor(this); }
    void* vtable;
    uint64_t iKey;
    uint64_t pLeft;
    uint64_t pRight;
    uint64_t ppRoot;
    uint64_t uiParentAndBlack;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t spParent_m_pObject;
    uint64_t pChildren;
    uint64_t unk58;
};

// src: RTTI BSResource::IEntryDB::PostFlushNotify
struct PostFlushNotify {
    ~PostFlushNotify() throw() { BSResource_IEntryDB_PostFlushNotify_dtor(this); }
    void* vtable;
    uint64_t unk08;
    uint64_t pNext;
    uint64_t unk18;
    uint64_t unk20;
};

// src: PC_PDB_2019 HandlesA
struct HandleArray {
    ~HandleArray() throw() {
        BSTArray_Clear_BSTextureDB_48(this, true);
        BSTArrayBase_dtor(&count);
    }
    uint64_t slot00;
    uint64_t HandleA_pBuffer;
    uint64_t slot10;
    uint64_t slot18;
    uint64_t slot20;
    uint64_t slot28;
    uint64_t slot30;
    uint32_t count;
};

// // src: PC_PDB_2019 0x141c99ec0
struct QueuedCollection : QueuedFile, PostFlushNotify {
    __forceinline ~QueuedCollection() throw() {}
    HandleArray handles;
    uint32_t busyList;
};

static inline void HeapFree(void* block) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

// Destroys the queued collection and, when asked, returns its memory to the heap.
QueuedCollection* BSQueuedResourceCollection_scalar_deleting_dtor_BSTextureDB_2(QueuedCollection* self, unsigned int flags) {
    self->~QueuedCollection();
    if (flags & 1)
        HeapFree(self);
    return self;
}
}   // namespace ns_BSQueuedResourceCollection_scalar_deleting_dtor_BSTextureDB_2

// @f4 0x141c99f50
namespace ns_BSResource_EntryDB_BSTextureDB_DBTraits_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSResource_EntryDB_BSTextureDB_DBTraits_dtor(void*, int);

void* BSResource_EntryDB_BSTextureDB_DBTraits_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSResource_EntryDB_BSTextureDB_DBTraits_scalar_deleting_dtor

// @f4 0x141c99fb0
namespace ns_ITextureDB_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (ITextureDB, vtable slot 0 is its scalar deleting destructor)
class ITextureDB
{
public:
	virtual ~ITextureDB() {}

	void* ITextureDB_scalar_deleting_dtor(unsigned int flags);
};

void* ITextureDB::ITextureDB_scalar_deleting_dtor(unsigned int flags)
{
	this->ITextureDB::~ITextureDB();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_ITextureDB_scalar_deleting_dtor

// @f4 0x141c9a000
namespace ns_BSTextureDB_NiTextureDBForwarded_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (ITextureDB, vtable slot 0 is its scalar deleting destructor)
class ITextureDB
{
public:
	virtual ~ITextureDB() {}

	void* BSTextureDB_NiTextureDBForwarded_scalar_deleting_dtor(unsigned int flags);
};

void* ITextureDB::BSTextureDB_NiTextureDBForwarded_scalar_deleting_dtor(unsigned int flags)
{
	this->ITextureDB::~ITextureDB();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTextureDB_NiTextureDBForwarded_scalar_deleting_dtor

// @f4 0x141c9a050
namespace ns_BSTextureDB_QueuedHandles_scalar_deleting_dtor {
// Vtables (from .rdata)
extern "C" const unsigned char BSTextureDB_QueuedHandles_vftable_QueuedFile[];
extern "C" const unsigned char BSTextureDB_QueuedHandles_vftable_BSResource[];

// MemoryManager globals (from .data)
extern "C" unsigned char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

// Callees
extern "C" void BSTArray_Clear_BSTextureDB_48(void* a1, bool a2);
extern "C" void BSTArrayBase_dtor(void* a1);
extern "C" void BSResource_IEntryDB_PostFlushNotify_dtor(void* a1);
extern "C" void QueuedFile_dtor(void* a1);
extern "C" void MemoryManager_UpdateInitState(void* a1, void* a2);
extern "C" void MemoryManager_Deallocate(void* a1, void* a2, bool a3);

// BSTextureDB::QueuedHandles layout (from PDB 1.10.155)
// vtable at +0x00, second vtable at +0x60, queue at +0x88, BSTArrayBase at +0xC0
struct QueuedHandles
{
    void* vftable;           // +0x00
    char pad08[0x58];        // +0x08
    void* secondVftable;     // +0x60
    char pad68[0x20];        // +0x68
    char queue[0x38];        // +0x88
    BSTArrayBase handles;    // +0xC0
};

// BSTextureDB::QueuedHandles::`scalar deleting destructor'  // src: PDB 1.10.155
QueuedHandles* BSTextureDB_QueuedHandles_scalar_deleting_dtor(QueuedHandles* pQueuedHandles, int flags)
{
    void* pVftable = (void*)BSTextureDB_QueuedHandles_vftable_QueuedFile;
    void* pSecondVftable = (void*)BSTextureDB_QueuedHandles_vftable_BSResource;
    pQueuedHandles->vftable = pVftable;
    char* pQueue = (char*)pQueuedHandles + 0x88;
    *(void**)(pQueue - 0x28) = pSecondVftable;
    BSTArray_Clear_BSTextureDB_48(pQueue, true);
    BSTArrayBase_dtor(pQueue + 0x38);
    BSResource_IEntryDB_PostFlushNotify_dtor(pQueue - 0x28);
    QueuedFile_dtor(pQueuedHandles);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pQueuedHandles, false);
    }
    return pQueuedHandles;
}
}   // namespace ns_BSTextureDB_QueuedHandles_scalar_deleting_dtor

// @f4 0x141c9a440  bsresource/bsresourceentrycache.h:534
namespace ns_BSResource_REntryCache_AcquireIfAvail_NiTexture {
static __forceinline long Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}

struct Lock;

extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void* __fastcall BSResource_REntryCache_AcquireIfAvailImpl_NiTexture(Lock* self, void* arg);
}

struct Lock {
    VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
#ifdef __clang__
    void* WithReadLock(void*) __asm__("?WithReadLock@Lock@ns_BSResource_REntryCache_AcquireIfAvail_NiTexture@@QEAAXPEAX@Z");
#else
    void WithReadLock(void* arg);
#endif
};

#ifdef __clang__
void* Lock::WithReadLock(void* arg) {
    LockRead();
    void* entry = BSResource_REntryCache_AcquireIfAvailImpl_NiTexture(this, arg);
    _InterlockedDecrement(&lock.v);
    return entry;
}
#else
void Lock::WithReadLock(void* arg) {
    LockRead();
    BSResource_REntryCache_AcquireIfAvailImpl_NiTexture(this, arg);
    _InterlockedDecrement(&lock.v);
}
#endif
}   // namespace ns_BSResource_REntryCache_AcquireIfAvail_NiTexture

// @f4 0x141c9a4f0  bsresource/bsresourceentrycache.h:254
namespace ns_BSResource_REntryCache_AcquireIfAvailImpl_NiTexture {
struct Key {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    bool operator==(const Key& o) const {
        uint64_t x = ((uint64_t)b << 32) | a;
        uint64_t y = ((uint64_t)o.b << 32) | o.a;
        return (y == x) & (o.c == c);
    }
};

extern "C" {
extern uint8_t BSResource_REntryCache_deadbeef_NiTexture[];
Key** BSResource_REntryCache_Search_NiTexture(void* self, const Key* key, void* sentinel);
#ifdef __clang__
void* BSResource_Entry_ReplicateIfAvailable_NiTexture(void* node);
#else
uint32_t BSResource_Entry_ReplicateIfAvailable_NiTexture(void* node);
#endif
}

// Looks up a 12-byte key in a tree against a sentinel and dispatches an action on exact match.
// src: reasoned name
#ifdef __clang__
void* LookupAndApply(void*, const Key*)
    __asm__("?LookupAndApply@ns_BSResource_REntryCache_AcquireIfAvailImpl_NiTexture@@YAIPEAXPEBUKey@1@@Z");
void* LookupAndApply(void* self, const Key* key) {
#else
uint32_t LookupAndApply(void* self, const Key* key) {
#endif
    Key** p = BSResource_REntryCache_Search_NiTexture(self, key, BSResource_REntryCache_deadbeef_NiTexture);
    if (p && *p && *p != (Key*)BSResource_REntryCache_deadbeef_NiTexture) {
        if (*key == **p) {
            return BSResource_Entry_ReplicateIfAvailable_NiTexture(*p);
        }
    }
    return 0;
}
}   // namespace ns_BSResource_REntryCache_AcquireIfAvailImpl_NiTexture

// @f4 0x141c9a570  bsresource/bsresourceentrycache.h:548
namespace ns_BSResource_REntryCache_AcquireIfAvailOrBusy_NiTexture {
static __forceinline long Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}

struct Lock;

extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
#ifdef __clang__
    void* __fastcall BSResource_REntryCache_AcquireIfAvailOrBusyImpl_NiTexture(Lock* self, void* arg);
#else
    void __fastcall BSResource_REntryCache_AcquireIfAvailOrBusyImpl_NiTexture(Lock* self, void* arg);
#endif
}

struct Lock {
    VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
#ifdef __clang__
    void* WithReadLock(void*) __asm__("?WithReadLock@Lock@ns_BSResource_REntryCache_AcquireIfAvailOrBusy_NiTexture@@QEAAXPEAX@Z");
#else
    void WithReadLock(void* arg);
#endif
};

#ifdef __clang__
void* Lock::WithReadLock(void* arg) {
    LockRead();
    void* entry = BSResource_REntryCache_AcquireIfAvailOrBusyImpl_NiTexture(this, arg);
    _InterlockedDecrement(&lock.v);
    return entry;
}
#else
void Lock::WithReadLock(void* arg) {
    LockRead();
    BSResource_REntryCache_AcquireIfAvailOrBusyImpl_NiTexture(this, arg);
    _InterlockedDecrement(&lock.v);
}
#endif
}   // namespace ns_BSResource_REntryCache_AcquireIfAvailOrBusy_NiTexture

// @f4 0x141c9a620  bsresource/bsresourceentrycache.h:275
namespace ns_BSResource_REntryCache_AcquireIfAvailOrBusyImpl_NiTexture {
struct Key {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    bool operator==(const Key& o) const {
        uint64_t x = ((uint64_t)b << 32) | a;
        uint64_t y = ((uint64_t)o.b << 32) | o.a;
        return (y == x) & (o.c == c);
    }
};

extern "C" {
extern uint8_t BSResource_REntryCache_deadbeef_NiTexture[];
Key** BSResource_REntryCache_Search_NiTexture(void* self, const Key* key, void* sentinel);
#ifdef __clang__
void* BSResource_Entry_ReplicateIfAvailableOrBusy_NiTexture(void* node);
#else
uint32_t BSResource_Entry_ReplicateIfAvailableOrBusy_NiTexture(void* node);
#endif
}

// Looks up a 12-byte key in a tree against a sentinel and dispatches an action on exact match.
// src: reasoned name
#ifdef __clang__
void* LookupAndApply(void*, const Key*)
    __asm__("?LookupAndApply@ns_BSResource_REntryCache_AcquireIfAvailOrBusyImpl_NiTexture@@YAIPEAXPEBUKey@1@@Z");
void* LookupAndApply(void* self, const Key* key) {
#else
uint32_t LookupAndApply(void* self, const Key* key) {
#endif
    Key** p = BSResource_REntryCache_Search_NiTexture(self, key, BSResource_REntryCache_deadbeef_NiTexture);
    if (p && *p && *p != (Key*)BSResource_REntryCache_deadbeef_NiTexture) {
        if (*key == **p) {
            return BSResource_Entry_ReplicateIfAvailableOrBusy_NiTexture(*p);
        }
    }
    return 0;
}
}   // namespace ns_BSResource_REntryCache_AcquireIfAvailOrBusyImpl_NiTexture

// @f4 0x141c9a6a0  bsresource/bsresourceentrycache.h:167
namespace ns_BSResource_REntryCache_AcquireWriteCtrl_NiTexture {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

void BSResource_REntryCache_AcquireWriteCtrl_NiTexture(Ctrl* apCtrl, BSSafeSleep& arSleeper)
{
	while (apCtrl->CompareExchange(0, 0x80000000) != 0)
		arSleeper.Wait();
	_mm_mfence();
}
}   // namespace ns_BSResource_REntryCache_AcquireWriteCtrl_NiTexture

// @f4 0x141c9a820  bscore/BSTArray.inl:602
namespace ns_BSTArray_Add_BSTextureDB_48 {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48>> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// The allocator of a BSTSmallArray with room for 48 bytes in place: the top bit of the capacity word says the items
// are in the local buffer.  src: RTTI (BSTSmallArrayHeapAllocator)
struct Unknown_Allocator {
    uint32_t capacity;
    union {
        void* heapData;
        uint64_t localData[6];
    };
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48>>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_Allocator* allocator;
};

struct Unknown_Field {
    void* unk00;
};

void BSFixedString_ctor_3(Unknown_Field* field, Unknown_Field* other) throw();

// An item of the array; moving it leaves the source empty.
struct Unknown_Item {
    Unknown_Item(Unknown_Item&& other)
    {
        unk00 = other.unk00;
        other.unk00 = nullptr;
        BSFixedString_ctor_3(&unk08, &other.unk08);
        unk10 = other.unk10;
        other.unk10 = 0xffffffff;
    }

    void* unk00;
    Unknown_Field unk08;
    uint32_t unk10;
};

// A BSTSmallArray of 24-byte items.
class Unknown {
public:
    Unknown_Item* Data()
    {
        void* items;
        if (allocator.capacity & 0x80000000) {
            items = &allocator.heapData;
        } else {
            items = allocator.heapData;
        }
        return static_cast<Unknown_Item*>(items);
    }

    uint32_t BSTArray_Add_BSTextureDB(Unknown_Item& item);

    Unknown_Allocator allocator;
    BSTArrayBase base;
};

// Adds an item at the end, moving it in; returns its index.
uint32_t Unknown::BSTArray_Add_BSTextureDB(Unknown_Item& amValue)
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity & 0x7fffffff, 24);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (Data() + index) Unknown_Item(static_cast<Unknown_Item&&>(amValue));
    return index;
}
}   // namespace ns_BSTArray_Add_BSTextureDB_48

// @f4 0x141c9a8d0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTextureDB_48 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x30>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_BSTextureDB_2();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_BSTextureDB_2()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x30> > functor(this);
    return AddUninitialized(functor, oldCapacity, 24);
}
}   // namespace ns_BSTArray_AddUninitialized_BSTextureDB_48

// @f4 0x141c9a920  bsresource/BSResourceEntryDB.h:1664
namespace ns_BSResource_EntryDB_BSTextureDB_DBTraits_CachedGetAt {
class NiObject;

struct ObjectPointer
{
    NiObject* object;

    ObjectPointer& BSResource_RHandleType_operator_assign_TESDataHandler(NiObject* other);
};

struct ObjectLookup
{
    NiObject* BSResource_REntryCache_AcquireIfAvailOrBusy_NiTexture(const void* key);
    NiObject* BSResource_REntryCache_AcquireIfAvail_NiTexture(const void* key);
};

struct ObjectOwner
{
    bool BSResource_EntryDB_BSTextureDB_DBTraits_CachedGetAt(const void* key, ObjectPointer& result, bool alternate);
};

// Looks the key up in the lookup table at +0x180 (one of two searches) and stores the
// object found, if any, into the result pointer; returns whether one was found.
bool ObjectOwner::BSResource_EntryDB_BSTextureDB_DBTraits_CachedGetAt(const void* arNameID, ObjectPointer& arResult, bool abAllowFoundIfBusy)
{
    ObjectLookup* lookup = reinterpret_cast<ObjectLookup*>(reinterpret_cast<uint8_t*>(this) + 0x180);
    NiObject* object = abAllowFoundIfBusy ? lookup->BSResource_REntryCache_AcquireIfAvailOrBusy_NiTexture(arNameID) : lookup->BSResource_REntryCache_AcquireIfAvail_NiTexture(arNameID);
    bool found = object != 0;
    if (arResult.object == object)
        arResult.BSResource_RHandleType_operator_assign_TESDataHandler(0);
    arResult.BSResource_RHandleType_operator_assign_TESDataHandler(object);
    return found;
}
}   // namespace ns_BSResource_EntryDB_BSTextureDB_DBTraits_CachedGetAt

// @f4 0x141c9a990  bsresource/BSResourceEntryDB.h:830
namespace ns_BSResource_EntryDBBase_CachedGetAt_BSTextureDB {
void* BSResource_REntryCache_AcquireIfAvailOrBusy_NiTexture(void* table, void* key); // finds or creates
void* BSResource_REntryCache_AcquireIfAvail_NiTexture(void* table, void* key); // finds

// src: reasoned
struct Owner
{
    bool BSResource_EntryDBBase_CachedGetAt_BSTextureDB(void* key, void** result, bool create);

    uint8_t unk00[0x80];
    uint8_t table[0x20]; // 0x80
};

// Looks the key up in the owner's table (creating the entry when asked); returns whether one was found.
bool Owner::BSResource_EntryDBBase_CachedGetAt_BSTextureDB(void* arNameID, void** arpEntry, bool abAllowFoundIfBusy)
{
    void* entry;
    if (abAllowFoundIfBusy)
        entry = BSResource_REntryCache_AcquireIfAvailOrBusy_NiTexture(table, arNameID);
    else
        entry = BSResource_REntryCache_AcquireIfAvail_NiTexture(table, arNameID);
    *arpEntry = entry;
    return entry != NULL;
}
}   // namespace ns_BSResource_EntryDBBase_CachedGetAt_BSTextureDB

// @f4 0x141c9a9e0  bsresource/BSResourceEntryDB.h:637
namespace ns_BSResource_EntryDBBase_CallWaitForEntry_BSTextureDB {
char BSResource_EntryDBBaseUtil_WaitForEntry(uint64_t, uint8_t, uint32_t, uint64_t);
char BSTextureDB_DBTraits_UserWaitForEntry(uint64_t, uint32_t);

uint8_t BSResource_EntryDBBase_CallWaitForEntry_BSTextureDB(uint64_t value, uint64_t apEntry, uint8_t abFlush, uint32_t auiMaxPriority, uint64_t arEntryDB)
{
    char offset;

    offset = BSTextureDB_DBTraits_UserWaitForEntry(apEntry, auiMaxPriority);
    if (offset == '\0')
    {
        offset = BSResource_EntryDBBaseUtil_WaitForEntry(apEntry, abFlush, auiMaxPriority, arEntryDB);
        if (offset == '\0')
        {
            return 0;
        }
    }
    return 1;
}
}   // namespace ns_BSResource_EntryDBBase_CallWaitForEntry_BSTextureDB

// @f4 0x141c9aa50  bsresource/BSResourceEntryDB.h:1227
namespace ns_BSResource_EntryDBBase_CancelEntry_BSTextureDB {
extern "C" int32_t BSResource_EntryDBBaseUtil_TryFailEntryAction(EntryNode* apEntry);
extern "C" void BSResource_EntryQueue_Push_NiTexture(void* apQueue, EntryNode* apEntry);

struct QueueSlot {
    EntryNode* pHead;
    EntryNode** ppTail;
    uint64_t uiLock;

    void Push(EntryNode* apEntry) {
        BSResource_EntryQueue_Push_NiTexture(this, apEntry);
    }
};

struct BucketQueue {
    QueueSlot Buckets[64];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode* apEntry) {
        uint32_t s = uiStep + (64U - 1U);
        Buckets[s & (64U - 1U)].Push(apEntry);
    }
};

struct EntryDBBase {
    uint64_t aHeader[17600];
    BucketQueue CancelQueue;

    void CancelEntry(EntryNode* apEntry);
};

// src: PC_PDB_2019 0x141c9aa50
void EntryDBBase::CancelEntry(EntryNode* apEntry) {
    if (BSResource_EntryDBBaseUtil_TryFailEntryAction(apEntry) == 1) {
        CancelQueue.Push(apEntry);
    }
}
}   // namespace ns_BSResource_EntryDBBase_CancelEntry_BSTextureDB

// @f4 0x141c9aaa0  bsresource/BSResourceEntryDB.h:1688
namespace ns_BSResource_EntryDB_BSTextureDB_DBTraits_CancelLoads {
struct Object;

struct Object
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

void BSResource_EntryDBBase_EmptyLoadQueue_BSTextureDB(void*);

void BSResource_EntryDB_BSTextureDB_DBTraits_CancelLoads(Object* apArg1)
{
    BSResource_EntryDBBase_EmptyLoadQueue_BSTextureDB(&apArg1->m100);
}
}   // namespace ns_BSResource_EntryDB_BSTextureDB_DBTraits_CancelLoads

// @f4 0x141c9aab0  bscore/bstlocklessqueue.h:202
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_NiTexture {
// BSTLocklessQueue_PtrMultiProdCons_Clear_NiTexture: clears the object's 0x4000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Object {
    void BSTLocklessQueue_PtrMultiProdCons_Clear_NiTexture();

    uint64_t       table[0x800];  // 0
    Bucket buckets[4];    // 4000
};

void Object::BSTLocklessQueue_PtrMultiProdCons_Clear_NiTexture()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_NiTexture

// @f4 0x141c9aaf0  bsresource/bsresourceentrycache.h:756
namespace ns_BSResource_REntryCache_Clear_NiTexture {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}

	long Exchange(volatile long aiValue)
	{
		return _InterlockedExchange(&iValue, aiValue);
	}
};

struct Cache
{
	Ctrl kCtrl;
	void** ppEntries;
	unsigned int uiCount;
	unsigned int uiA;
	unsigned int uiB;

	void AcquireWriteCtrl(BSSafeSleep& arSleep)
	{
		while (kCtrl.CompareExchange(0, 0x80000000) != 0)
			arSleep.Wait();
		_mm_mfence();
	}

	void ReleaseWriteCtrl()
	{
		_mm_mfence();
		kCtrl.Exchange(0);
	}
};

void BSResource_REntryCache_Clear_NiTexture(Cache* apThis)
{
	BSSafeSleep kSleep;
	kSleep.uiCount = 0;
	apThis->AcquireWriteCtrl(kSleep);
	for (unsigned int i = 0; i < apThis->uiCount; ++i)
		apThis->ppEntries[i] = 0;
	apThis->uiA = 0;
	apThis->uiB = 0;
	apThis->ReleaseWriteCtrl();
}
}   // namespace ns_BSResource_REntryCache_Clear_NiTexture

// @f4 0x141c9abc0  bsresource/bsresourceentrycache.h:783
namespace ns_BSResource_REntryCache_Create_NiTexture_BSTextureDB_uint {
struct Result1;

struct Result1
{
	char pad00[0x18];
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned int u28;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);
void BSResource_EntryBase_ctor_uint(Result1*, unsigned __int64, unsigned int);

Result1* BSResource_REntryCache_Create_NiTexture_BSTextureDB_uint(void*, unsigned __int64 arID, unsigned int aInitialCtrl)
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x30, 0, false));
	if (r1)
	{
	BSResource_EntryBase_ctor_uint(r1, arID, (unsigned int)aInitialCtrl);
	r1->u18 = 0;
	r1->u20 = 0;
	r1->u28 = 0;
	return r1;
	}
	return r1;
}
}   // namespace ns_BSResource_REntryCache_Create_NiTexture_BSTextureDB_uint

// @f4 0x141c9ac50  bsresource/BSResourceEntryDB.h:1604
namespace ns_BSResource_EntryDB_BSTextureDB_DBTraits_Demand_ID {
void BSResource_EntryDBBase_Demand_BSTextureDB_char(unsigned __int64, unsigned int, unsigned __int64, unsigned __int64, unsigned char, unsigned __int64);

void BSResource_EntryDB_BSTextureDB_DBTraits_Demand_ID(unsigned __int64 auiArg0, unsigned __int64 arNameID, unsigned __int64 arResult, unsigned char abCreateIfNotExist, unsigned __int64 aArgs)
{
	BSResource_EntryDBBase_Demand_BSTextureDB_char(auiArg0 + 0x100, 0, arNameID, arResult, (unsigned char)abCreateIfNotExist, aArgs);
}
}   // namespace ns_BSResource_EntryDB_BSTextureDB_DBTraits_Demand_ID

// @f4 0x141c9ac80  bsresource/BSResourceEntryDB.h:1624
namespace ns_BSResource_EntryDB_BSTextureDB_DBTraits_Demand_char {
struct ResourceHandle;
struct ResourceLoadContext;
struct ResourceDatabase
{
    void* entries;
};
struct ResourceCache
{
    uint8_t cacheState[0x100];
    ResourceDatabase database;

    uint32_t BSResource_EntryDB_BSTextureDB_DBTraits_Demand_char(const char* path, ResourceHandle* handle, bool create, ResourceLoadContext* context);
};

ResourceId* BSResource_ID_ctor_char_BSResourceID(ResourceId* id, const char* path);
uint32_t BSResource_EntryDBBase_Demand_BSTextureDB_char(ResourceDatabase* database, const char* path, const ResourceId* id,
                       ResourceHandle* handle, bool create, ResourceLoadContext* context);

uint32_t ResourceCache::BSResource_EntryDB_BSTextureDB_DBTraits_Demand_char(const char* apNameText, ResourceHandle* arResult, bool abCreateIfNotExist, ResourceLoadContext* aArgs)
{
    ResourceId id;
    return BSResource_EntryDBBase_Demand_BSTextureDB_char(&database, apNameText, BSResource_ID_ctor_char_BSResourceID(&id, apNameText), arResult, abCreateIfNotExist, aArgs);
}
}   // namespace ns_BSResource_EntryDB_BSTextureDB_DBTraits_Demand_char

// @f4 0x141c9acf0  bsresource/BSResourceEntryDB.h:914
namespace ns_BSResource_EntryDBBase_Demand_BSTextureDB_char {
struct BSResource_EntryDBBase_Demand_BSTextureDB_char_Owner
{
    char  pad00[0x80];
    void* table;
};

void* BSResource_REntryCache_Acquire_NiTexture_BSTextureDB(void* table, void* key, void* create);
void* BSResource_REntryCache_AcquireIfExist_NiTexture(void* table, void* key);
void* BSResource_REntryCache_Acquire_lambda_e1726938(void* table, void* key, void* args);
void  BSResource_REntryCache_NoOpFunctor_NiTexture();
void  BSResource_SDirectory2_GetReader(void** name);
bool  BSResource_SDirectory2_Exists(void* name, void* key);
void  BSResource_SDirectory2_HandlePolicy_ReleaseReader(void* name);
void  BSResource_RHandleType_operator_assign_TESDataHandler(void** slot, void* value);
int   BSResource_EntryDBBase_DemandEntry_BSTextureDB(BSResource_EntryDBBase_Demand_BSTextureDB_char_Owner* owner, void* context, void* entry, void** slot, void* extra, bool create);

// Finds (or creates) the entry for key, clears the slot if it already holds it,
// then hands the entry on to the next step.
int BSResource_EntryDBBase_Demand_BSTextureDB_char(BSResource_EntryDBBase_Demand_BSTextureDB_char_Owner* owner, void* apNameText, void* arNameID, void** arResult, bool abCreateIfNotExist, void* arUserArgs)
{
    void* entry;
    if (abCreateIfNotExist)
    {
        entry = BSResource_REntryCache_Acquire_NiTexture_BSTextureDB(&owner->table, arNameID, (void*)&BSResource_REntryCache_NoOpFunctor_NiTexture);
    }
    else
    {
        entry = BSResource_REntryCache_AcquireIfExist_NiTexture(&owner->table, arNameID);
        if (entry)
            goto found;
        void* name;
        BSResource_SDirectory2_GetReader(&name);
        if (BSResource_SDirectory2_Exists(name, arNameID))
        {
            void* args = &name;
            entry = BSResource_REntryCache_Acquire_lambda_e1726938(&owner->table, arNameID, &args);
        }
        BSResource_SDirectory2_HandlePolicy_ReleaseReader(name);
    }
    if (!entry)
        return ::BSResource::EC_NOT_EXIST;
found:
    if (*arResult == entry)
        BSResource_RHandleType_operator_assign_TESDataHandler(arResult, 0);
    return BSResource_EntryDBBase_DemandEntry_BSTextureDB(owner, apNameText, entry, arResult, arUserArgs, abCreateIfNotExist);
}
}   // namespace ns_BSResource_EntryDBBase_Demand_BSTextureDB_char

// @f4 0x141c9ae00  bsresource/BSResourceEntryDB.h:1078
namespace ns_BSResource_EntryDBBase_Demand_BSTextureDB_ID {
void BSResource_EntryDBBase_Demand_BSTextureDB_char(unsigned __int64, unsigned int, unsigned __int64, unsigned __int64, unsigned char, unsigned __int64);

void BSResource_EntryDBBase_Demand_BSTextureDB_ID(unsigned __int64 auiArg0, unsigned __int64 arNameID, unsigned __int64 arResult, unsigned char abCreateIfNotExist, unsigned __int64 arUserArgs)
{
	BSResource_EntryDBBase_Demand_BSTextureDB_char(auiArg0, 0, arNameID, arResult, (unsigned char)abCreateIfNotExist, arUserArgs);
}
}   // namespace ns_BSResource_EntryDBBase_Demand_BSTextureDB_ID

// @f4 0x141c9ae30  bsresource/BSResourceEntryDB.h:1099
namespace ns_BSResource_EntryDBBase_Demand_BSTextureDB_char_NiPointer_NiTexture {
struct TempBuffer {
    uint8_t data[0x10];
};

void* BSResource_ID_ctor_char_BSResourceID(TempBuffer* buffer);
void BSResource_EntryDBBase_Demand_BSTextureDB_char(void* target, void* a, void* b, void* c, bool flag, void* extra);

void BSResource_EntryDBBase_Demand_BSTextureDB_char_NiPointer_NiTexture(void* target, void* apNameNext, void* arResult, bool abCreateIfNotExist, void* arUserArgs)
{
    TempBuffer buffer;
    BSResource_EntryDBBase_Demand_BSTextureDB_char(target, apNameNext, BSResource_ID_ctor_char_BSResourceID(&buffer), arResult, abCreateIfNotExist, arUserArgs);
}
}   // namespace ns_BSResource_EntryDBBase_Demand_BSTextureDB_char_NiPointer_NiTexture

// @f4 0x141c9ae90  bsmain/BSTextureDB.cpp:42
namespace ns_BSTextureDB_NiTextureDBForwarded_Demand {
extern void BSTextureDB_Demand(void*, void*, char, char, int, char, char, char);

void BSTextureDB_NiTextureDBForwarded_Demand(void* p1, void* apNameText, void* arResult, char abAllowSearch, char abIsCubeMap, int aeReadLevel, char abReplicateCubeMap, char abIsSRGB, char aAllowDegrade)
{
    BSTextureDB_Demand(apNameText, arResult, abAllowSearch, abIsCubeMap, aeReadLevel, abReplicateCubeMap, abIsSRGB, aAllowDegrade);
}
}   // namespace ns_BSTextureDB_NiTextureDBForwarded_Demand

// @f4 0x141c9aef0  bsresource/BSResourceEntryDB.h:723
namespace ns_BSResource_EntryDBBase_DemandEntry_BSTextureDB {
// Reference-counted object (count word at +0xc, release through slot 0).
struct RefCountedObject {
    virtual ~RefCountedObject();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual bool Matches(BSFixedString* name);

    uint32_t field_08;
    uint32_t refCount;
};

struct Context {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
};

int BSResource_EntryDBBaseUtil_DemandEntryAction(void* first, const char* name, Context* second, RefCountedObject** found, int* state, uint8_t flag);
int BSResource_RHandleType_operator_assign_TESDataHandler(void* owner, Context* second);
void BSFixedString_ctor(BSFixedString* text);
void BSFixedString_dtor(BSFixedString* text);
const char* BSFixedString_QString(BSFixedString* text);
void BSTextureDB_DBTraits_Create(RefCountedObject** slot, const char* name, void* extra, void* target);
void BSResource_EntryDBBaseUtil_PostDemandEntryAction(Context* object);

int BSResource_EntryDBBase_DemandEntry_BSTextureDB(void* first, const char* apNameText, Context* apEntry, void* arResult, void* arUserArgs, uint8_t abSearchIfNoStream)
{
    RefCountedObject* pcurr = nullptr;
    int eaction = 0;
    int result = BSResource_EntryDBBaseUtil_DemandEntryAction(first, apNameText, apEntry, &pcurr, &eaction, abSearchIfNoStream);
    BSResource_RHandleType_operator_assign_TESDataHandler(arResult, apEntry);
    if (eaction == 1) {
        BSFixedString streamName;
        BSFixedString_ctor(&streamName);
        if (apNameText == nullptr || *apNameText == 0) {
            if (pcurr->Matches(&streamName)) {
                apNameText = BSFixedString_QString(&streamName);
            }
        }
        BSTextureDB_DBTraits_Create(&pcurr, apNameText, arUserArgs, &apEntry->field_20);
        BSResource_EntryDBBaseUtil_PostDemandEntryAction(apEntry);
        BSFixedString_dtor(&streamName);
    }
    RefCountedObject* owned = pcurr;
    if (owned) {
        uint32_t current = owned->refCount;
        uint32_t seen;
        uint32_t desired;
        do {
            seen = current;
            desired = seen - 0x1000;
            current = static_cast<uint32_t>(_InterlockedCompareExchange(reinterpret_cast<long*>(&owned->refCount), desired, seen));
        } while (current != seen);
        if ((desired & 0xfffff000) == 0) {
            delete owned;
        }
    }
    return result;
}
}   // namespace ns_BSResource_EntryDBBase_DemandEntry_BSTextureDB

// @f4 0x141c9b010  bsresource/BSResourceEntryDB.h:1371
namespace ns_BSResource_EntryDB_BSTextureDB_DBTraits_DoLoadIfSameOrBetter {
extern "C" void BSResource_EntryDBBase_PopIfSameOrBetter_BSTextureDB(char*, int, unsigned char);
void BSResource_EntryDB_BSTextureDB_DBTraits_DoLoadIfSameOrBetter(char* self, int aPriority) { BSResource_EntryDBBase_PopIfSameOrBetter_BSTextureDB(self + 0x100, aPriority, 1); }
}   // namespace ns_BSResource_EntryDB_BSTextureDB_DBTraits_DoLoadIfSameOrBetter

// @f4 0x141c9b020  bsresource/BSResourceEntryDB.h:1369
namespace ns_BSResource_EntryDB_BSTextureDB_DBTraits_DoMergeLoadsFromTo {
struct Object;

struct Object
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
};

void BSResource_Streamer_Reschedule_NiTexture(void*);

void BSResource_EntryDB_BSTextureDB_DBTraits_DoMergeLoadsFromTo(Object* apArg1)
{
    BSResource_Streamer_Reschedule_NiTexture(&apArg1->m200);
}
}   // namespace ns_BSResource_EntryDB_BSTextureDB_DBTraits_DoMergeLoadsFromTo

// @f4 0x141c9b030  bsmain/BSQueuedResourceCollection.h:213
namespace ns_BSQueuedResourceCollection_DoOnRequeue_BSTextureDB_2 {
void BSQueuedResourceCollection_ProcessBusyHandles_lambda_29a6501f(void* apThis, int* apValue);

void BSQueuedResourceCollection_DoOnRequeue_BSTextureDB_2(void* apThis, void* aeOldPriority, int aiValue)
{
	int iValue = aiValue;
	BSQueuedResourceCollection_ProcessBusyHandles_lambda_29a6501f(apThis, &iValue);
}
}   // namespace ns_BSQueuedResourceCollection_DoOnRequeue_BSTextureDB_2

// @f4 0x141c9b100  bsresource/BSResourceEntryDB.h:1691
namespace ns_BSResource_EntryDB_BSTextureDB_DBTraits_FlushReleases {
void BSResource_EntryBucketQueue_Process_lambda_592d2cd0(void* arg, void* local);

void BSResource_EntryDB_BSTextureDB_DBTraits_FlushReleases(void* base)
{
    char* p = (char*)base;
    p += 0x100;
    void* local = p;
    p += 0x22600;
    BSResource_EntryBucketQueue_Process_lambda_592d2cd0(p, &local);
}
}   // namespace ns_BSResource_EntryDB_BSTextureDB_DBTraits_FlushReleases

// @f4 0x141c9b130  bsresource/BSResourceEntryDB.h:768
namespace ns_BSResource_EntryDBBase_ForceLoadEntry_BSTextureDB_NiPointer_NiTexture_IEntryDB {
struct Resource;
struct ResourceRequest;
struct ResourceRegistry;

struct FixedString
{
    const char* entry;
};

struct LookupResult
{
    void* entry;
    bool pending;
    FixedString name;
};

struct DeferredQueue
{
    uint32_t lock;
    Resource* head;
    Resource** tail;
};

struct ReleaseRing
{
    DeferredQueue queues[64];
    volatile uint32_t currentQueue;
};

struct ResourcePool
{
    ResourceRegistry* Registry()
    {
        return reinterpret_cast<ResourceRegistry*>(reinterpret_cast<char*>(this) + 0x100);
    }

    ReleaseRing& DeferredReleases()
    {
        return *reinterpret_cast<ReleaseRing*>(reinterpret_cast<char*>(this) + 0x22600);
    }

    void BSResource_EntryDBBase_ForceLoadEntry_BSTextureDB_NiPointer_NiTexture_IEntryDB(Resource* resource, ResourceRequest* request);
};

void BSFixedString_ctor(FixedString* text);
void BSFixedString_dtor(FixedString* text);
void* BSResource_Streamer_PopMatchingEntry_NiTexture(ResourceRegistry* registry, Resource* resource, LookupResult* result);
void BSResource_EntryDBBase_LoadEntryFromQueue_BSTextureDB(ResourcePool* pool, Resource* resource, LookupResult* result, bool immediate);
uint32_t BSResource_EntryDBBaseUtil_ForceWaitAction(Resource* resource, ResourceRequest* request);
void BSResource_EntryQueue_Push_NiTexture(DeferredQueue* queue, Resource* resource);

// BSResource::EntryDBBase<...>::ForceLoadEntry  // src: PDB 1.10.155
void ResourcePool::BSResource_EntryDBBase_ForceLoadEntry_BSTextureDB_NiPointer_NiTexture_IEntryDB(Resource* apEntry, ResourceRequest* arIEntryDB)
{
    LookupResult cargs;
    cargs.entry = 0;
    cargs.pending = true;
    BSFixedString_ctor(&cargs.name);

    if (BSResource_Streamer_PopMatchingEntry_NiTexture(Registry(), apEntry, &cargs))
    {
        BSResource_EntryDBBase_LoadEntryFromQueue_BSTextureDB(this, apEntry, &cargs, false);
    }
    else if (BSResource_EntryDBBaseUtil_ForceWaitAction(apEntry, arIEntryDB) == 1)
    {
        ReleaseRing& ring = DeferredReleases();
        unsigned int bucket = ring.currentQueue + 63;
        bucket &= 0x3F;
        BSResource_EntryQueue_Push_NiTexture(&ring.queues[bucket], apEntry);
    }

    BSFixedString_dtor(&cargs.name);
}
}   // namespace ns_BSResource_EntryDBBase_ForceLoadEntry_BSTextureDB_NiPointer_NiTexture_IEntryDB

// @f4 0x141c9b1e0  bsmain/BSTextureDB.cpp:37
namespace ns_BSTextureDB_NiTextureDBForwarded_GetTexture {
void BSTextureDB_GetTexture_char(void*, void*, void*);

void BSTextureDB_NiTextureDBForwarded_GetTexture(void* apArg1, void* apNameText, void* arTexture)
{
    BSTextureDB_GetTexture_char(apNameText, arTexture, arTexture);
}
}   // namespace ns_BSTextureDB_NiTextureDBForwarded_GetTexture

// @f4 0x141c9b1f0  bsmain/BSTextureDB.cpp:131
namespace ns_BSTextureDB_GetTextureRefCount {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
};
int BSTextureDB_GetTextureRefCount(const UnknownRecord* apTexture)
{
    return apTexture->unk34;
}
}   // namespace ns_BSTextureDB_GetTextureRefCount

// @f4 0x141c9b200  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_BSTextureDB {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTextureDB[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void* BSResource_EntryDB_BSTextureDB_DBTraits_ctor(void*);

void BSTSingletonSDM_InitSDM_BSTextureDB()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTextureDB == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTextureDB = BSResource_EntryDB_BSTextureDB_DBTraits_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTextureDB);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTextureDB

// @f4 0x141c9b230  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_BSTextureDB {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTextureDB[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void* BSResource_EntryDB_BSTextureDB_DBTraits_ctor(void*);

void BSTSingletonSDMBase_InitSDM_BSTextureDB()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTextureDB == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTextureDB = BSResource_EntryDB_BSTextureDB_DBTraits_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTextureDB);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSTextureDB

// @f4 0x141c9b270  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTextureDB {
// BSResource::EntryDB<BSTextureDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBSTextureDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBSTextureDB_DBTraits();
};

extern BSResource_EntryDBBSTextureDB_DBTraits* BSTSingletonSDMBase_pinstanceS_BSTextureDB_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSResource::EntryDB<BSTextureDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>
struct BSResource_EntryDBBSTextureDB_DBTraitsSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBSTextureDB_DBTraitsSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTextureDB_global) {
        BSTSingletonSDMBase_pinstanceS_BSTextureDB_global->~BSResource_EntryDBBSTextureDB_DBTraits();
        BSTSingletonSDMBase_pinstanceS_BSTextureDB_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTextureDB

// @f4 0x141c9b2a0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTextureDB {
// BSResource::EntryDB<BSTextureDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBSTextureDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBSTextureDB_DBTraits();
};

extern BSResource_EntryDBBSTextureDB_DBTraits* BSTSingletonSDMBase_pinstanceS_BSTextureDB_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BSTextureDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BSTextureDB::DBTraits>>>>
struct BSResource_EntryDBBSTextureDB_DBTraitsSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBSTextureDB_DBTraitsSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTextureDB_global) {
        BSTSingletonSDMBase_pinstanceS_BSTextureDB_global->~BSResource_EntryDBBSTextureDB_DBTraits();
        BSTSingletonSDMBase_pinstanceS_BSTextureDB_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTextureDB

// @f4 0x141c9b2e0  bsmain/BSQueuedResourceCollection.h:244
namespace ns_BSQueuedResourceCollection_OnErrorImpl_BSTextureDB_NiPointer_NiTexture {
// Does nothing (an empty override or callback).
void BSQueuedResourceCollection_OnErrorImpl_BSTextureDB_NiPointer_NiTexture()
{
}
}   // namespace ns_BSQueuedResourceCollection_OnErrorImpl_BSTextureDB_NiPointer_NiTexture

// @f4 0x141c9b2f0  bsresource/BSResourceEntryDB.h:845
namespace ns_BSResource_EntryDBBase_OnWaitForEntry_BSTextureDB {
extern "C" bool BSTextureDB_DBTraits_UserWaitForEntry(void* self, uint32_t a);
extern "C" bool BSResource_EntryDBBaseUtil_WaitForEntry(void* self, uint8_t a, uint32_t b, void* c);
extern "C" void BSResource_EntryDBBase_ForceLoadEntry_BSTextureDB_NiPointer_NiTexture_IEntryDB(void* self, void* b, void* c);

extern "C" void BSResource_EntryDBBase_OnWaitForEntry_BSTextureDB(void* self, void* apEntry, uint8_t abFlush, uint32_t auiMaxPriority, void* arEntryDB)
{
    bool al = BSTextureDB_DBTraits_UserWaitForEntry(apEntry, auiMaxPriority);
    if (!al) {
        al = BSResource_EntryDBBaseUtil_WaitForEntry(apEntry, abFlush, auiMaxPriority, arEntryDB);
        if (!al) {
            BSResource_EntryDBBase_ForceLoadEntry_BSTextureDB_NiPointer_NiTexture_IEntryDB(self, apEntry, arEntryDB);
        }
    }
}
}   // namespace ns_BSResource_EntryDBBase_OnWaitForEntry_BSTextureDB

// @f4 0x141c9b360  bsresource/BSResourceEntryDB.h:1104
namespace ns_BSResource_EntryDBBase_PollState {
extern "C" uint32_t BSResource_REntryCache_PollState(void* self);
extern "C" void* BSResource_SDirectory2_GetReader(void** outHandle);
extern "C" bool BSResource_SDirectory2_Exists(void* self, void* ptr);
extern "C" void BSResource_SDirectory2_HandlePolicy_ReleaseReader(void* handle);

extern "C" uint32_t BSResource_EntryDBBase_PollState(void* self, void* arNameID)
{
    uint32_t result = BSResource_REntryCache_PollState(reinterpret_cast<uint8_t*>(self) + 0x80);
    if (result == 0x60000000U) {
        void* handle;
        void* objPtr = BSResource_SDirectory2_GetReader(&handle);
        bool ok = BSResource_SDirectory2_Exists(*reinterpret_cast<void**>(objPtr), arNameID);
        BSResource_SDirectory2_HandlePolicy_ReleaseReader(handle);
        if (ok) {
            result = 0;
        }
    }
    return result;
}
}   // namespace ns_BSResource_EntryDBBase_PollState

// @f4 0x141c9b3c0  bsresource/bsresourceentrycache.h:747
namespace ns_BSResource_REntryCache_PollState {
static __forceinline long Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}

struct Lock;

extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_PollStateImpl(Lock* self, void* arg);
}

struct Lock {
    VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock(void* arg);
};

void Lock::WithReadLock(void* arg) {
    LockRead();
    BSResource_REntryCache_PollStateImpl(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace ns_BSResource_REntryCache_PollState

// @f4 0x141c9b470  bsresource/bsresourceentrycache.h:313
namespace ns_BSResource_REntryCache_PollStateImpl {
class NiTexture;

template <class T>
class NiPointer
{
public:
    T* ptr;
};

namespace BSTextureDB
{
    struct DBTraits
    {
    };
}

namespace BSResource
{
    enum ResourceState
    {
        kStateMissing = 0x60000000
    };

    struct FileID
    {
        uint32_t uiFile;
        uint32_t uiExt;

        uint64_t AsUInt64() const
        {
            return (static_cast<uint64_t>(uiExt) << 32) | uiFile;
        }
    };

    struct ID : FileID
    {
        uint32_t uiDir;
    };

    struct DAP
    {
    };

    template <class Traits>
    class EntryDB
    {
    };

    template <class Traits, class DB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    template <class Data, class Args>
    class Entry
    {
    public:
        ID id;
        uint32_t state;
    };

    template <class Data, class Args, class Allocator, unsigned int Size>
    struct EntryCacheTraits
    {
        typedef Entry<Data, Args> EntryType;
    };

    template <class Traits>
    class REntryCache
    {
    public:
        typedef typename Traits::EntryType EntryType;

    private:
        ResourceState PollStateImpl(const ID& arID) const;
    };
}

typedef BSResource::EntryCacheTraits<
    NiPointer<NiTexture>,
    BSResource::EntryDBTraits<
        BSTextureDB::DBTraits,
        BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs,
    BSResource::DAP,
    64> TextureCacheTraits;

typedef BSResource::Entry<
    NiPointer<NiTexture>,
    BSResource::EntryDBTraits<
        BSTextureDB::DBTraits,
        BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs> TextureCacheEntry;

extern TextureCacheEntry BSResource_REntryCache_deadbeef_NiTexture;

TextureCacheEntry** BSResource_REntryCache_Search_NiTexture(const void* cache, const BSResource::ID& arID, const TextureCacheEntry* tombstone);
BSResource::ResourceState BSResource_REntryCache_PollStateImpl(const void* cache, const BSResource::ID& arID);

// src: PC_PDB_2019 0x141c9b470
BSResource::ResourceState BSResource::REntryCache<TextureCacheTraits>::PollStateImpl(const BSResource::ID& arID) const
{
    return BSResource_REntryCache_PollStateImpl(this, arID);
}

BSResource::ResourceState BSResource_REntryCache_PollStateImpl(const void* cache, const BSResource::ID& arID)
{
    const TextureCacheEntry* tombstone = &BSResource_REntryCache_deadbeef_NiTexture;
    TextureCacheEntry** slot = BSResource_REntryCache_Search_NiTexture(cache, arID, tombstone);
    if (slot)
    {
        TextureCacheEntry* entry = *slot;
        if (entry && entry != tombstone)
        {
            uint32_t arDir = arID.uiDir;
            bool fileMatch = (static_cast<uint64_t>(entry->id.uiExt) << 32 | entry->id.uiFile) ==
                             (static_cast<uint64_t>(arID.uiExt) << 32 | arID.uiFile);
            bool dirMatch = entry->id.uiDir == arDir;
            if (fileMatch & dirMatch)
            {
                return static_cast<BSResource::ResourceState>(entry->state & 0x70000000);
            }
        }
    }
    return BSResource::kStateMissing;
}
}   // namespace ns_BSResource_REntryCache_PollStateImpl

// @f4 0x141c9b7c0  bsresource/bsresourcestreamer.h:626
namespace ns_BSResource_Streamer_PopRequestIfSameOrBetter_NiTexture {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

struct PoolNode
{
    uint64_t key;
    void* unk08;
    PoolNode* right;
    PoolNode* left;
    void* unk20;
    uintptr_t parentAndColor;
    void** owner;
    void* value;
};

struct PoolEntry
{
    uint32_t id;
    uint8_t b4;
    uint8_t b5;
    uint8_t b6;
    uint8_t b7;
    uint8_t b8;
    uint8_t pad9[7];
    void* name;
};

struct Pool
{
    uint8_t pad0000[0x4000];
    PoolNode nodes[0x610];
    PoolEntry entries[0x400];
    long lock;
    uint8_t pad22404[0x8c];
    PoolNode* cursor;
    void* ownerReset[1];
    int32_t count;
};

bool BSResource_Streamer_ConsumeToSchedule_NiTexture(Pool* pool, PoolNode** freeList);
void BSResource_Streamer_ReleaseRequestList_NiTexture(Pool* pool, PoolNode** freeList);
PoolNode* BSResource_Streamer_PruneHeadProcessed_NiTexture(Pool* pool, PoolNode** freeList);
void BSTIntrusiveRBTree_Remove_NiTexture(PoolNode* node);
void BSFixedString_operator_assign(void** dst, void** src);

void* BSResource_Streamer_PopRequestIfSameOrBetter_NiTexture(Pool* pool, uint32_t aPriority, PoolEntry* arArgsResult)
{
    void* result = 0;
    PoolNode* freeList = 0;
    BSResource_Streamer_ConsumeToSchedule_NiTexture(pool, &freeList);
    do {
        long* lock = &pool->lock;
        uint32_t spins = 0;
        if (_InterlockedCompareExchange(lock, 1, 0) != 0) {
            do {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
            } while (_InterlockedCompareExchange(lock, 1, 0) != 0);
        }
        _mm_mfence();
        PoolNode* node = BSResource_Streamer_PruneHeadProcessed_NiTexture(pool, &freeList);
        if (node && (uint32_t)(node->key >> 32) <= aPriority) {
            result = node->value;
            uint32_t index = (uint32_t)(node - pool->nodes);
            PoolEntry* entry = &pool->entries[index];
            arArgsResult->id = entry->id;
            arArgsResult->b4 = entry->b4;
            arArgsResult->b5 = entry->b5;
            arArgsResult->b6 = entry->b6;
            arArgsResult->b7 = entry->b7;
            arArgsResult->b8 = entry->b8;
            BSFixedString_operator_assign(&arArgsResult->name, &entry->name);
            node->value = 0;
            if (node == pool->cursor) {
                PoolNode* child = node;
                PoolNode* prev = 0;
                PoolNode* n = node->left;
                if (n) {
                    prev = n;
                    for (PoolNode* r = n->right; r; r = r->right)
                        prev = r;
                } else {
                    for (PoolNode* p = (PoolNode*)(node->parentAndColor & ~(uintptr_t)1); p && !prev; ) {
                        if (p->right == child) {
                            prev = p;
                        } else {
                            child = p;
                            p = (PoolNode*)(p->parentAndColor & ~(uintptr_t)1);
                        }
                    }
                }
                pool->cursor = prev;
            }
            BSTIntrusiveRBTree_Remove_NiTexture(node);
            *node->owner = pool->ownerReset[0];
            PoolNode* old = freeList;
            node->owner = 0;
            --pool->count;
            freeList = node;
            node->left = old;
        }
        if (lock) {
            _mm_mfence();
            _InterlockedExchange(lock, 0);
        }
    } while (!result && BSResource_Streamer_ConsumeToSchedule_NiTexture(pool, &freeList));
    BSResource_Streamer_ReleaseRequestList_NiTexture(pool, &freeList);
    return result;
}
}   // namespace ns_BSResource_Streamer_PopRequestIfSameOrBetter_NiTexture

// @f4 0x141c9b9e0  bsresource/bsresourcestreamer.h:273
namespace ns_BSResource_Streamer_PruneHeadProcessed_NiTexture {
struct TrackedTreeObj {
    uint32_t fields0[3];
    uint32_t flags;
};

struct TaggedRBNode {
    uint64_t fields0[2];
    TaggedRBNode* left;
    TaggedRBNode* right;
    uint64_t keyValue;
    uintptr_t parentAndColor;
    void** backPtr;
    TrackedTreeObj* obj;

    TaggedRBNode* GetParent() const {
        return reinterpret_cast<TaggedRBNode*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
};

struct RBTreeOwner {
    uint8_t headerData[0x22490];
    TaggedRBNode* minNode;
    void* sentinel;
    uint32_t count;
};

extern void BSTIntrusiveRBTree_Remove_NiTexture(TaggedRBNode* node);

// src: reasoned name (prune expired RB-tree front entries onto free list)
TaggedRBNode* PruneExpiredTreeNodes(RBTreeOwner* owner, TaggedRBNode** appDeadHead) {
    TaggedRBNode* cur = owner->minNode;
    while (cur != 0) {
        TrackedTreeObj* obj = cur->obj;
        if (obj != 0) {
            uint32_t st = obj->flags & 0x70000000u;
            if (st != 0x30000000u && st != 0x40000000u && st != 0x50000000u) {
                break;
            }
        }
        TaggedRBNode* child = cur;
        TaggedRBNode* next = 0;
        if (cur->right != 0) {
            next = cur->right;
            while (next->left != 0) {
                next = next->left;
            }
        } else {
            TaggedRBNode* parent = cur->GetParent();
            while (parent != 0 && next == 0) {
                if (parent->left == child) {
                    next = parent;
                } else {
                    child = parent;
                    parent = parent->GetParent();
                }
            }
        }
        if (cur == owner->minNode) {
            owner->minNode = next;
        }
        BSTIntrusiveRBTree_Remove_NiTexture(cur);
        *cur->backPtr = owner->sentinel;
        cur->backPtr = 0;
        --owner->count;
        cur->right = *appDeadHead;
        *appDeadHead = cur;
        cur = next;
    }
    return cur;
}
}   // namespace ns_BSResource_Streamer_PruneHeadProcessed_NiTexture

// @f4 0x141c9bc00  bsresource/BSResourceEntryDB.h:549
namespace ns_BSResource_EntryDBBase_QueueToStreamer_BSTextureDB {
namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct BSFixedString {
    const char* pData;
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

extern "C" {
BSResource::BSFixedString* BSFixedString_ctor_char(BSResource::BSFixedString* dst, const char* src);
BSResource::BSFixedString* BSFixedString_ctor_2(BSResource::BSFixedString* dst, const BSResource::BSFixedString* src);
void BSFixedString_dtor(BSResource::BSFixedString* str);
bool BSResource_Streamer_Request_NiTexture(void* streamer, BSResource::Entry* entry, uint32_t prio, const BSResource::CArgs* args);
bool BSResource_EntryDBBase_PopIfSameOrBetter_BSTextureDB(void* db, uint32_t prio, bool flag);
void BSResource_EntryDBBase_LoadEntryFromQueue_BSTextureDB(void* db, BSResource::Entry* entry, const BSResource::CArgs* args, uint32_t flag);
}

namespace BSResource {

struct EntryDBBase {
    uint8_t pad0[0x100];
    uint8_t kStreamer[8];

    uint32_t QueueToStreamer(const char* apPath, Entry* apEntry, uint32_t auiPriority, const CArgs& arArgs);
};

// Queues a resource entry to the streamer or loads it synchronously if the streamer queue is full.
// src: PC_PDB_2019 0x141c9bc00
uint32_t EntryDBBase::QueueToStreamer(const char* apNameText, Entry* apEntry, uint32_t aPriority, const CArgs& arUserArgs) {
    BSFixedString tmp;
    BSFixedString* pTmp = BSFixedString_ctor_char(&tmp, apNameText);

    CArgs cargs;
    cargs.f0 = arUserArgs.f0;
    cargs.b4 = arUserArgs.b4;
    cargs.b5 = arUserArgs.b5;
    cargs.b6 = arUserArgs.b6;
    cargs.b7 = arUserArgs.b7;
    cargs.b8 = arUserArgs.b8;
    BSFixedString_ctor_2(&cargs.str, pTmp);
    BSFixedString_dtor(&tmp);

    uint32_t minPrio = aPriority ? (aPriority - 1) : 0;
    uint32_t res = 6;
    while (!BSResource_Streamer_Request_NiTexture(kStreamer, apEntry, aPriority, &cargs)) {
        if (!BSResource_EntryDBBase_PopIfSameOrBetter_BSTextureDB(this, minPrio, true)) {
            BSResource_EntryDBBase_LoadEntryFromQueue_BSTextureDB(this, apEntry, &cargs, 0);
            res = ((apEntry->uiState & 0x70000000u) != 0x30000000u) ? 1u : 0u;
            break;
        }
    }

    BSFixedString_dtor(&cargs.str);
    return res;
}

} // namespace BSResource
}   // namespace ns_BSResource_EntryDBBase_QueueToStreamer_BSTextureDB

// @f4 0x141c9bd30  bsresource/BSResourceEntryDB.h:1127
namespace ns_BSResource_EntryDBBase_RegisterAt_BSTextureDB {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

struct Object2
{
    uint8_t pad0[0x20];
    Object5* m20; // +0x20
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1(void*);
    int m8; // +0x8
};


void* BSResource_RHandleType_operator_assign_TESDataHandler(void*, Object2*);
void* BSResource_EntryDBBaseUtil_PostDemandEntryAction(Object2*);
Object2* BSResource_REntryCache_AcquireFresh_NiTexture(void*, void*, void*, void*);

int BSResource_EntryDBBase_RegisterAt_BSTextureDB(Object* arNameID, void* arData, Object3* arResult, void* apArg1)
{
    Object2* result = (Object2*)(BSResource_REntryCache_AcquireFresh_NiTexture(&arNameID->m80, arData, arResult, apArg1));
    BSResource_RHandleType_operator_assign_TESDataHandler(apArg1, result);
    if ((void*)result->m20 != arResult->m0)
    {
        void* value5 = arResult->m0;
        Object5* value6 = result->m20;
        if (arResult->m0 != 0)
        {
            void* value3 = result->m20;
            void* value4 = arResult->m0;
            _InterlockedIncrement((long*)&arResult->m0->m8);
            value5 = value4;
            value6 = (Object5*)value3;
        }
        result->m20 = (Object5*)value5;
        if (value6 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value6->m8);
            if (count0 == 0)
            {
                value6->vf1(value5);
            }
        }
    }
    BSResource_EntryDBBaseUtil_PostDemandEntryAction(result);
    return ::BSResource::EC_NONE;
}
}   // namespace ns_BSResource_EntryDBBase_RegisterAt_BSTextureDB

// @f4 0x141c9bda0  bsresource/bsresourceentry.h:207
namespace ns_BSResource_Entry_ReplicateIfAvailable_NiTexture {
class NiTexture;

template <class T>
struct BSTAtomicValue
{
    T CompareExchange(T aOld, T aNew)
    {
        return _InterlockedCompareExchange(&value, static_cast<long>(aNew), static_cast<long>(aOld));
    }

    T value;
};

struct EntryTexture
{
    enum
    {
        STATE_MASK = 0x70000000
    };

    EntryTexture* ReplicateIfAvailable();

    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    BSTAtomicValue<volatile long> uiCtrl;
};

// src: PC_PDB_2019 0x141c9bda0
EntryTexture* EntryTexture::ReplicateIfAvailable()
{
    EntryTexture* pResult = 0;
    unsigned int uiOld = uiCtrl.value;
    unsigned int uiState = uiOld & STATE_MASK;
    while (!pResult && !((uiState + 0xD0000000u) & 0xEFFFFFFFu))
    {
        unsigned int uiPrev = uiCtrl.CompareExchange(uiOld, uiOld + 1);
        if (uiPrev == uiOld)
            pResult = this;
        uiOld = uiPrev;
        uiState = uiOld & STATE_MASK;
    }
    return pResult;
}
}   // namespace ns_BSResource_Entry_ReplicateIfAvailable_NiTexture

// @f4 0x141c9bdf0  bsresource/bsresourceentry.h:223
namespace ns_BSResource_Entry_ReplicateIfAvailableOrBusy_NiTexture {
namespace BSTextureDB { struct DBTraits; }
class NiTexture;
template<class T> class NiPointer;

namespace BSResource {

    inline unsigned int CompareExchange(volatile long& arDest, volatile unsigned int auiNew, volatile unsigned int auiOld)
    {
        return _InterlockedCompareExchange(&arDest, auiNew, auiOld);
    }

    template <class T_DBTraits>
    class EntryDB;

    template <class T_DBTraits, class T_EntryDB>
    struct EntryDBTraits {
        struct CArgs;
    };

    template <class T, class T_CArgs>
    class Entry {
     public:
        enum {
            STATE_MASK = 0x70000000
        };

        Entry* ReplicateIfAvailableOrBusy();

        uint32_t unk00;
        uint32_t unk04;
        uint32_t unk08;
        volatile long uiCtrl;
    };

}  // namespace BSResource

// src: PC_PDB_2019 0x141c9bdf0
template <>
BSResource::Entry<NiPointer<NiTexture>,
                  BSResource::EntryDBTraits<BSTextureDB::DBTraits,
                                            BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>*
BSResource::Entry<NiPointer<NiTexture>,
                  BSResource::EntryDBTraits<BSTextureDB::DBTraits,
                                            BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>::
    ReplicateIfAvailableOrBusy()
{
    Entry* pResult = 0;
    unsigned int uiCtrl = this->uiCtrl;
    unsigned int uiState = uiCtrl & STATE_MASK;
    while (uiState == 0x10000000 || uiState == 0x20000000 || uiState == 0x30000000 || uiState == 0x40000000) {
        unsigned int uiPrev = CompareExchange(this->uiCtrl, uiCtrl + 1, uiCtrl);
        if (uiPrev == uiCtrl)
            pResult = this;
        uiCtrl = uiPrev;
        uiState = uiCtrl & STATE_MASK;
        if (pResult)
            break;
    }
    return pResult;
}
}   // namespace ns_BSResource_Entry_ReplicateIfAvailableOrBusy_NiTexture

// @f4 0x141c9be40  bsresource/BSResourceEntryDB.h:1429
namespace ns_BSResource_EntryDB_BSTextureDB_DBTraits_Request_ID {
struct ResourceManager;
struct ResourceLoader;
struct ResourceName;
struct ResourceHandle;
struct LoadContext;

enum LoadResult
{
    LoadRequiresNotification = 6
};

extern void (*BSResource_IEntryDB_QRequestQueuedCB_instance)();

LoadResult BSResource_EntryDBBase_Request_BSTextureDB_char(ResourceLoader* loader, void* owner, const ResourceName* name,
                        ResourceHandle* result, bool create, uint32_t flags, LoadContext* context);

LoadResult BSResource_EntryDB_BSTextureDB_DBTraits_Request_ID(ResourceManager* manager, const ResourceName* arNameID, ResourceHandle* arResult,
                        bool abCreateIfNotExist, uint32_t aPriority, LoadContext* aArgs)
{
    ResourceLoader* loader = reinterpret_cast<ResourceLoader*>(reinterpret_cast<char*>(manager) + 0x100);
    LoadResult status = BSResource_EntryDBBase_Request_BSTextureDB_char(loader, 0, arNameID, arResult, abCreateIfNotExist, aPriority, aArgs);
    if (status == LoadRequiresNotification)
        BSResource_IEntryDB_QRequestQueuedCB_instance();
    return status;
}
}   // namespace ns_BSResource_EntryDB_BSTextureDB_DBTraits_Request_ID

// @f4 0x141c9be90  bsresource/BSResourceEntryDB.h:1457
namespace ns_BSResource_EntryDB_BSTextureDB_DBTraits_Request_char {
struct Owner {
    uint8_t unk00[0x100];
    uint8_t inner[8];
};

extern void (*BSResource_IEntryDB_QRequestQueuedCB_instance)();

Token* BSResource_ID_ctor_char_BSResourceID(Token* output);
int BSResource_EntryDBBase_Request_BSTextureDB_char(void* inner, void* first, Token* token, void* second, uint8_t flag, uint32_t count, uint64_t value);

int BSResource_EntryDB_BSTextureDB_DBTraits_Request_char(Owner* owner, void* apNameText, void* arResult, uint8_t abCreateIfNotExist, uint32_t aPriority, uint64_t aArgs)
{
    Token token;
    int result = BSResource_EntryDBBase_Request_BSTextureDB_char(owner->inner, apNameText, BSResource_ID_ctor_char_BSResourceID(&token), arResult, abCreateIfNotExist, aPriority, aArgs);
    if (result == 6)
        BSResource_IEntryDB_QRequestQueuedCB_instance();
    return result;
}
}   // namespace ns_BSResource_EntryDB_BSTextureDB_DBTraits_Request_char

// @f4 0x141c9bf20  bsresource/BSResourceEntryDB.h:877
namespace ns_BSResource_EntryDBBase_Request_BSTextureDB_char {
struct Container {
    char field_00[0x80];
    char sub_80[1];
};

void* BSResource_REntryCache_Acquire_NiTexture_BSTextureDB(void* table, void* key, void* callback);
void* BSResource_REntryCache_Acquire_lambda_e1726938(void* table, void* key, void*** ref);
void BSResource_RHandleType_operator_assign_TESDataHandler(void* slot, int value);
void* BSResource_REntryCache_AcquireIfExist_NiTexture(void* table, void* key);
int BSResource_EntryDBBase_RequestEntry_BSTextureDB(Container* container, void* arg, void* item, void** slot, int number, void* extra);
void BSResource_SDirectory2_GetReader(void** handle);
void BSResource_SDirectory2_HandlePolicy_ReleaseReader(void* handle);
bool BSResource_SDirectory2_Exists(void* handle, void* key);
void BSResource_REntryCache_NoOpFunctor_NiTexture();

// Finds or creates an entry for a key, then hands it on.
int BSResource_EntryDBBase_Request_BSTextureDB_char(Container* container, void* apNameText, void* arNameID, void** arResult, bool abCreateIfNotExist, int aPriority, void* arUserArgs)
{
    void* item;
    if (abCreateIfNotExist) {
        item = BSResource_REntryCache_Acquire_NiTexture_BSTextureDB(container->sub_80, arNameID, &BSResource_REntryCache_NoOpFunctor_NiTexture);
    } else {
        item = BSResource_REntryCache_AcquireIfExist_NiTexture(container->sub_80, arNameID);
        if (!item) {
            void* handle;
            BSResource_SDirectory2_GetReader(&handle);
            if (BSResource_SDirectory2_Exists(handle, arNameID)) {
                void** handleRef = &handle;
                item = BSResource_REntryCache_Acquire_lambda_e1726938(container->sub_80, arNameID, &handleRef);
            }
            BSResource_SDirectory2_HandlePolicy_ReleaseReader(handle);
        }
    }
    if (!item)
        return ::BSResource::EC_NOT_EXIST;
    if (*arResult == item)
        BSResource_RHandleType_operator_assign_TESDataHandler(arResult, 0);
    return BSResource_EntryDBBase_RequestEntry_BSTextureDB(container, apNameText, item, arResult, aPriority, arUserArgs);
}
}   // namespace ns_BSResource_EntryDBBase_Request_BSTextureDB_char

// @f4 0x141c9c020  bsresource/BSResourceEntryDB.h:1001
namespace ns_BSResource_EntryDBBase_Request_BSTextureDB_ID {
void BSResource_EntryDBBase_Request_BSTextureDB_char(unsigned __int64, unsigned int, unsigned __int64, unsigned __int64, unsigned char, unsigned int, unsigned __int64);

void BSResource_EntryDBBase_Request_BSTextureDB_ID(unsigned __int64 auiArg0, unsigned __int64 arNameID, unsigned __int64 arResult, unsigned char abCreateIfNotExist, unsigned int aPriority, unsigned __int64 arUserArgs)
{
	BSResource_EntryDBBase_Request_BSTextureDB_char(auiArg0, 0, arNameID, arResult, (unsigned char)abCreateIfNotExist, (unsigned int)aPriority, arUserArgs);
}
}   // namespace ns_BSResource_EntryDBBase_Request_BSTextureDB_ID

// @f4 0x141c9c050  bsresource/BSResourceEntryDB.h:1020
namespace ns_BSResource_EntryDBBase_Request_BSTextureDB_char_NiPointer_NiTexture {
struct Object;

struct Local
{
    uint8_t unknown000[0x10];
};

Local* BSResource_ID_ctor_char_BSResourceID(Local* local);

void BSResource_EntryDBBase_Request_BSTextureDB_char(Object* object, void* source, Local* local, void* context, bool flag, uint32_t value, uint64_t extra);

void BSResource_EntryDBBase_Request_BSTextureDB_char_NiPointer_NiTexture(Object* object, void* apNameText, void* arResult, bool abCreateIfNotExist, uint32_t aPriority, uint64_t arUserArgs)
{
    Local local;
    BSResource_EntryDBBase_Request_BSTextureDB_char(object, apNameText, BSResource_ID_ctor_char_BSResourceID(&local), arResult, abCreateIfNotExist, aPriority, arUserArgs);
}
}   // namespace ns_BSResource_EntryDBBase_Request_BSTextureDB_char_NiPointer_NiTexture

// @f4 0x141c9c1e0  bsresource/BSResourceEntryDB.h:696
namespace ns_BSResource_EntryDBBase_RequestEntry_BSTextureDB {
int BSResource_EntryDBBaseUtil_RequestEntryAction(void* object, uint64_t key, int* status, int value);
void BSResource_RHandleType_operator_assign_TESDataHandler(void* other, uint64_t key);
int BSResource_EntryDBBase_QueueToStreamer_BSTextureDB(void* object, void* first, uint64_t key, int value, void* extra);

// Generic: forwards to a helper, then takes the second helper's result when the status is 1.
int BSResource_EntryDBBase_RequestEntry_BSTextureDB(void* object, void* apNameText, uint64_t apEntry, void* arResult, int aPriority, void* arUserArgs) {
    int eaction = 0;
    int result = BSResource_EntryDBBaseUtil_RequestEntryAction(object, apEntry, &eaction, aPriority);
    BSResource_RHandleType_operator_assign_TESDataHandler(arResult, apEntry);
    if (eaction == 1) {
        return BSResource_EntryDBBase_QueueToStreamer_BSTextureDB(object, apNameText, apEntry, aPriority, arUserArgs);
    }
    return result;
}
}   // namespace ns_BSResource_EntryDBBase_RequestEntry_BSTextureDB

// @f4 0x141c9c270  bsresource/bsresourcestreamer.h:478
namespace ns_BSResource_Streamer_Reschedule_NiTexture {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

namespace TextureStreaming {

enum { RequestCapacity = 1024, TableCapacity = 2 * RequestCapacity };

struct ResourceEntry {
    unsigned file, extension, directory;
    volatile unsigned control;
    bool queued() const {
        unsigned state = control & 0x70000000;
        return state != 0x30000000 && state != 0x40000000 && state != 0x50000000;
    }
};

struct StreamRequest {
    uint64_t keyHigh, keyLow;
    unsigned priority() const { return unsigned(keyHigh >> 32); }
    void setPriority(unsigned value) {
        keyHigh = (keyHigh & 0xffffffffULL) | (uint64_t(value) << 32);
    }

    StreamRequest *left, *right, **root;
    uintptr_t parentAndBlack;
    StreamRequest** slot;
    ResourceEntry* entry;

    StreamRequest* parent() const {
        return reinterpret_cast<StreamRequest*>(parentAndBlack & ~uintptr_t(1));
    }
    StreamRequest* successor() {
        StreamRequest* child = this;
        StreamRequest* result = 0;
        if (right) {
            result = right;
            while (result->left) {
                result = result->left;
            }
        } else {
            for (StreamRequest* up = parent(); up && !result;) {
                if (up->left == child) {
                    result = up;
                } else {
                    child = up;
                    up = up->parent();
                }
            }
        }
        return result;
    }
    bool active() const { return entry && entry->queued(); }
};

struct RequestList {
    StreamRequest* head;
    RequestList() : head(0) {}
    void push(StreamRequest* r) {
        StreamRequest* previous = head;
        head = r;
        r->right = previous;
    }
};

struct SpinWait {
    unsigned count;
    SpinWait() : count(0) {}
    void wait() {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

struct BSNonReentrantSpinLock {
    long value;
    void acquire() {
        SpinWait spin;
        while (_InterlockedCompareExchange(&value, 1, 0) != 0) {
            spin.wait();
        }
        _mm_mfence();
    }
    void release() {
        _mm_mfence();
        _InterlockedExchange(&value, 0);
    }
};

struct QueueGuard {
    BSNonReentrantSpinLock* lock;
    QueueGuard(BSNonReentrantSpinLock& mutex) : lock(&mutex) { lock->acquire(); }
    void release() {
        if (lock) {
            lock->release();
        }
    }
};

struct IncomingQueue {
    StreamRequest* entries[TableCapacity];
    __declspec(align(128)) volatile unsigned start;
    __declspec(align(128)) volatile unsigned fetched;
    __declspec(align(128)) volatile unsigned end;
    __declspec(align(128)) volatile unsigned allocated;
};

struct StreamRequestKey {
    const StreamRequest* req;
    StreamRequestKey(const StreamRequest* p) : req(p) {}
    bool operator<(const StreamRequestKey& other) const {
        return (req->keyHigh < other.req->keyHigh) |
               ((req->keyHigh == other.req->keyHigh) & (req->keyLow < other.req->keyLow));
    }
};
struct Streamer;
extern StreamRequest BSResource_StreamerTraits_MaxKeyValue_NiTexture;
extern StreamRequest* BSTIntrusiveRBTree_Search_NiTexture(StreamRequest*, const StreamRequestKey&);
extern void BSTIntrusiveRBTree_Remove_NiTexture(StreamRequest*);
extern void BSTIntrusiveRBTree_Insert_NiTexture(StreamRequest**, StreamRequest*, StreamRequest**);
extern StreamRequest* BSTLocklessQueue_PtrMultiProdCons_Next_NiTexture(IncomingQueue*);
extern void BSResource_Streamer_ReleaseRequestList_NiTexture(Streamer*, StreamRequest**);

struct Streamer {
    StreamRequest* slots[TableCapacity];
    StreamRequest requestPool[RequestCapacity];
    IncomingQueue incoming, freeRequests;
    unsigned char arguments[RequestCapacity][24];
    BSNonReentrantSpinLock lock;
    __declspec(align(64)) StreamRequest searchRequest;
    unsigned idGen;
    StreamRequest *root, *first, *removed;
    unsigned count;

    static StreamRequestKey keyFor(const StreamRequest* node) {
        return node ? StreamRequestKey(node) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_NiTexture);
    }
    void insert(StreamRequest* item) {
        if (keyFor(item) < keyFor(first)) {
            first = item;
        }
        StreamRequest* result;
        BSTIntrusiveRBTree_Insert_NiTexture(&root, item, &result);
    }
    void retire(StreamRequest* item, RequestList& discard) {
        StreamRequest* const& tombstone = removed;
        StreamRequest** slot = item->slot;
        *slot = tombstone;
        StreamRequest* previous = discard.head;
        item->slot = 0;
        --count;
        discard.head = item;
        item->right = previous;
    }
    unsigned findFreeSlot(unsigned probe) const {
        unsigned slot = TableCapacity;
        unsigned remaining = TableCapacity;
        while (slot == TableCapacity) {
            if (!remaining) {
                break;
            }
            if (!slots[probe] || slots[probe] == removed) {
                slot = probe;
            }
            --remaining;
            probe = (5 * probe + 1) & (TableCapacity - 1);
        }
        return slot;
    }
    void indexRequest(StreamRequest* item) {
        unsigned slot =
            findFreeSlot((reinterpret_cast<uintptr_t>(item->entry) >> 4) & (TableCapacity - 1));
        item->slot = &slots[slot];
        *item->slot = item;
        ++count;
    }
};

// src: RTTI and modding community. The BSTextureDB entry database forwards its load-priority merge
// to this streamer.
void BSResource_Streamer_Reschedule_NiTexture(Streamer* queue, unsigned aOld, unsigned aNew) {
    RequestList discard;
    {
        QueueGuard guard(queue->lock);
        queue->searchRequest.setPriority(aNew + 1);
        StreamRequest* pending = 0;
        StreamRequest* item = BSTIntrusiveRBTree_Search_NiTexture(queue->root, &queue->searchRequest);
        while (item && item->priority() <= aOld) {
            StreamRequest* next = item->successor();
            if (item == queue->first) {
                queue->first = next;
            }
            BSTIntrusiveRBTree_Remove_NiTexture(item);
            if (item->active()) {
                item->setPriority(aNew);
                item->right = pending;
                pending = item;
            } else {
                queue->retire(item, discard);
            }
            item = next;
        }
        StreamRequest* node = pending;
        while (node) {
            StreamRequest* next = node->right;
            queue->insert(node);
            node = next;
        }
        while (StreamRequest* entry = BSTLocklessQueue_PtrMultiProdCons_Next_NiTexture(&queue->incoming)) {
            _mm_mfence();
            if (entry->active()) {
                unsigned priority = entry->priority();
                if (priority > aNew && priority <= aOld) {
                    entry->setPriority(aNew);
                }
                queue->insert(entry);
                queue->indexRequest(entry);
            } else {
                discard.push(entry);
            }
        }
        guard.release();
    }
    BSResource_Streamer_ReleaseRequestList_NiTexture(queue, &discard.head);
}

} // namespace TextureStreaming
}   // namespace ns_BSResource_Streamer_Reschedule_NiTexture

// @f4 0x141c9c660  bsresource/bsresourcestreamer.h:311
namespace ns_BSResource_Streamer_ScheduleRequestList_NiTexture {
struct TreeNode {
    uint64_t keyHi;
    uint64_t keyLo;
    void* parent;
    TreeNode* next;
};

struct NodePtr {
    TreeNode* p;
    NodePtr(TreeNode* x) : p(x) {}
    NodePtr(const NodePtr& o) : p(o.p) {}
};

extern TreeNode BSResource_StreamerTraits_MaxKeyValue_NiTexture;
extern "C" void BSTIntrusiveRBTree_Insert_NiTexture(void* tree, TreeNode* node, TreeNode** outInserted);

struct Owner {
    uint8_t headerBlock[0x22488];
    void* treeRoot;
    TreeNode* minNode;
};

static inline bool KeyLess(const TreeNode* a, const TreeNode* b) {
    return static_cast<bool>((a->keyHi < b->keyHi) | ((a->keyHi == b->keyHi) & (a->keyLo < b->keyLo)));
}

// src: reasoned name (splice singly-linked node list into intrusive 128-bit key-ordered tree at offset 0x22488)
void SpliceListToTree(Owner* owner, TreeNode** apHead) {
    TreeNode* node = *apHead;
    while (node != 0) {
        TreeNode* next = node->next;
        NodePtr curMin = owner->minNode ? NodePtr(owner->minNode) : NodePtr(&BSResource_StreamerTraits_MaxKeyValue_NiTexture);
        if (KeyLess(node, curMin.p)) {
            owner->minNode = node;
        }
        TreeNode* inserted;
        BSTIntrusiveRBTree_Insert_NiTexture(&owner->treeRoot, node, &inserted);
        node = next;
    }
    *apHead = 0;
}
}   // namespace ns_BSResource_Streamer_ScheduleRequestList_NiTexture

// @f4 0x141c9c720  bscore/bstintrusiverbtree.h:349
namespace ns_BSTIntrusiveRBTree_Search_NiTexture {
struct TreeKey {
    uint64_t high;
    uint64_t low;
};

inline bool operator<(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowLess = x.low < y.low;
    bool highLess = x.high < y.high;
    return sameHigh & lowLess | highLess;
}

inline bool operator>(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowMore = x.low > y.low;
    bool highMore = x.high > y.high;
    return sameHigh & lowMore | highMore;
}

struct TreeNode {
    TreeKey key;      // +0x00
    TreeNode* left;   // +0x10
    TreeNode* right;  // +0x18
};

extern TreeKey BSResource_StreamerTraits_MaxKeyValue_NiTexture;

struct KeyRef {
    KeyRef(const TreeKey* key) : key(key) {}
    const TreeKey* key;
};

TreeNode* BSTIntrusiveRBTree_Search_NiTexture(TreeNode* apTreeRoot, const TreeKey* const& arKey)
{
    TreeNode* result = 0;
    KeyRef best(&BSResource_StreamerTraits_MaxKeyValue_NiTexture);
    while (apTreeRoot) {
        const TreeKey& key = *arKey;
        bool sameHigh = best.key->high == key.high;
        bool sameLow = best.key->low == key.low;
        if (sameHigh & sameLow)
            break;
        const KeyRef& ref = apTreeRoot ? KeyRef(&apTreeRoot->key) : KeyRef(&BSResource_StreamerTraits_MaxKeyValue_NiTexture);
        if (!(*ref.key < key) && *ref.key < *best.key) {
            result = apTreeRoot;
            best = ref;
        }
        if (key < *ref.key)
            apTreeRoot = apTreeRoot->left;
        else if (key > *ref.key)
            apTreeRoot = apTreeRoot->right;
    }
    return result;
}
}   // namespace ns_BSTIntrusiveRBTree_Search_NiTexture

// @f4 0x141c9c890  bsmain/BSTextureDB.cpp:35
namespace ns_BSTextureDB_NiTextureDBForwarded_SetTexture {
extern void BSTextureDB_SetTexture(void* value);

void BSTextureDB_NiTextureDBForwarded_SetTexture(void*, void* apTexture)
{
    BSTextureDB_SetTexture(apTexture);
}
}   // namespace ns_BSTextureDB_NiTextureDBForwarded_SetTexture

// @f4 0x141c9c8a0  gamebryo/corelibs/nimain/NiTexture.h:121
namespace ns_NiTexture_SetWantState {
struct Object;

struct Object
{
	char pad00[0x18];
	unsigned int u18;
};

void NiTexture_SetWantState(Object* apThis, unsigned int auiState)
{
	apThis->u18 = apThis->u18 & 0xfffffff8;
	apThis->u18 = apThis->u18 | ((unsigned int)auiState & 7);
}
}   // namespace ns_NiTexture_SetWantState

// @f4 0x141c9c8b0  gamebryo/corelibs/nimain/NiTexture.h:70
namespace ns_ITextureDB_Uninstall {
extern void* ITextureDB_pHandler;

void ITextureDB_Uninstall()
{
    ITextureDB_pHandler = 0;
}
}   // namespace ns_ITextureDB_Uninstall

// @f4 0x141c9c8c0  bsresource/bsresourcestreamer.h:342
namespace ns_BSResource_Streamer_UnscheduleRequest_BSTextureDB {
void BSTIntrusiveRBTree_Remove_NiTexture(void* object);

struct Owner {
    char unk00000[0x22490];
    void* current;  // 22490
};

// src: reasoned; replaces the current object when it is the old one, then BSTIntrusiveRBTree_Remove_NiTexture on the old one. Name unknown.
void BSResource_Streamer_UnscheduleRequest_BSTextureDB(Owner* owner, void* apReq, void* apSucc)
{
    if (apReq == owner->current) {
        owner->current = apSucc;
    }
    BSTIntrusiveRBTree_Remove_NiTexture(apReq);
}
}   // namespace ns_BSResource_Streamer_UnscheduleRequest_BSTextureDB

// @f4 0x141c9c8e0  bsresource/BSResourceEntryDB.h:1377
namespace ns_BSResource_EntryDB_BSTextureDB_DBTraits_UserFlush {
// Returns a null pointer.
void *BSResource_EntryDB_BSTextureDB_DBTraits_UserFlush()
{
    return 0;
}
}   // namespace ns_BSResource_EntryDB_BSTextureDB_DBTraits_UserFlush

// @f4 0x141c9c8f0  bsresource/BSResourceEntryDB.h:1551
namespace ns_BSResource_EntryDB_BSTextureDB_DBTraits_WaitFor {
extern void BSResource_EntryDBBase_OnWaitForEntry_BSTextureDB(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

uint32_t BSResource_EntryDB_BSTextureDB_DBTraits_WaitFor(int64_t argument1, int64_t *arHandle, uint64_t abFlush, uint64_t auiMaxPriority)
{
  int64_t value1;
  uint32_t value2;

  value1 = *arHandle;
  value2 = 1;
  if (value1 != 0) {
    BSResource_EntryDBBase_OnWaitForEntry_BSTextureDB((uint64_t)(argument1 + 0x100), (uint64_t)value1, (uint64_t)abFlush, (uint64_t)auiMaxPriority, (uint64_t)argument1);
    uint32_t kind = *(uint32_t *)(value1 + 0xc) & 0x70000000;
    if (kind == 0x30000000 || kind == 0x40000000) {
      value2 = 0;
    }
  }
  return value2;
}
}   // namespace ns_BSResource_EntryDB_BSTextureDB_DBTraits_WaitFor
