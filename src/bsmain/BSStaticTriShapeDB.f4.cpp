// Functions of bsmain/BSStaticTriShapeDB in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Setting.h"
#include <string.h>
#include <intrin.h>
#include "BSReadWriteLock.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <utility>
#include "BSTSingletonSDM.h"
#include <windows.h>
#include <new>
#include "BSNonReentrantSpinLock.h"
#include "shared/BSTObjectArenaHeapAlloc.h"

// @f4 0x141c815d0  bsmain/BSStaticTriShapeDB.cpp:126
namespace ns_BSStaticTriShapeDB_DBTraits_Create {
struct BSTSmartPointerIntrusiveRefCount;

// Single-pointer intrusive smart pointer; only its layout is needed here.  src: PC_PDB_2019
template <class T, class RefManager>
class BSTSmartPointer {
public:
    T* pPtr;
};

namespace BSResource {
    // src: RTTI. Only the slot this unit calls is named; the rest keep their vtable index.
    class Stream {
    public:
        virtual ~Stream();
        virtual void VirtualFunction01();
        virtual void VirtualFunction02();
        virtual void VirtualFunction03();
        virtual void VirtualFunction04();
        virtual void VirtualFunction05();
        virtual void VirtualFunction06();
        // Reads up to `bytes` bytes at `offset` into `buffer`; 0 on success.
        virtual int DoReadAt(void* buffer, uint64_t bytes, uint64_t offset, uint64_t& read) const;

        // Reads unless the stream is flagged unreadable; 0 on success.
        int ReadAt(void* buffer, uint64_t bytes, uint64_t offset, uint64_t& read) const
        {
            if (flags & 1) {
                return 1;
            }
            return DoReadAt(buffer, bytes, offset, read);
        }

        uint32_t totalSize;
        uint32_t flags;   // bit 0 set: the stream cannot be read
    };
}

// src: PC_PDB_2019
class MemoryManager {
public:
    // Temporary scrap-heap allocation released when it goes out of scope.
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(size_t size, size_t alignment);
        ~AutoScrapBuffer();

        void* pData;
    };
};

// Switches the thread's memory context; Restore puts the previous one back.
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = saved; }

    uint32_t saved;
};

// Bytes per vertex: the low four bits of a vertex descriptor count dwords.
inline uint32_t GetVertexSize(uint64_t vertexDesc)
{
    return static_cast<uint32_t>((vertexDesc << 2) & 0x3c);
}

// src: PC_PDB_2019
namespace BSStaticTriShapeDB {
    struct CpuBuffer {
        unsigned char* pVertexData;
        unsigned short* pIndexData;
        CpuBuffer* pParent;
        const uint64_t uiVertexDesc;
        unsigned int RefCount;
    };

    CpuBuffer* CreateCpuBuffer(uint64_t vertexDesc, unsigned int vertexBytes, unsigned int indexBytes);

    struct DBTraits {
        struct ArgsType {
            uint64_t VertexDesc;
            unsigned int Offset;
            unsigned int VertexCount;
            unsigned int IndexCount;
            bool bCreateSRV;
        };

        static void Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& aStream, const char*,
                           const ArgsType& aArgs, CpuBuffer*& aOutStorage);
    };
}

// src: PC_PDB_2019 0x141c815d0
void BSStaticTriShapeDB::DBTraits::Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& aStream,
                                          const char*, const ArgsType& aArgs, CpuBuffer*& aOutStorage)
{
    MemoryContextScope context(43);
    {
        unsigned int vertexBytes = GetVertexSize(aArgs.VertexDesc) * aArgs.VertexCount;
        unsigned int indexBytes = aArgs.IndexCount * 2;
        unsigned int totalBytes = vertexBytes + indexBytes;
        MemoryManager::AutoScrapBuffer b(totalBytes, 8);
        uint64_t read = 0;
        if (aStream.pPtr->ReadAt(b.pData, totalBytes, aArgs.Offset, read) == 0) {
            CpuBuffer* buffer = CreateCpuBuffer(aArgs.VertexDesc, vertexBytes, indexBytes);
            memcpy_s(buffer->pVertexData, vertexBytes, b.pData, vertexBytes);
            memcpy_s(buffer->pIndexData, indexBytes, static_cast<unsigned char*>(b.pData) + vertexBytes, indexBytes);
            aOutStorage = buffer;
        } else {
            aOutStorage = nullptr;
        }
    }
    context.Restore();
}
}   // namespace ns_BSStaticTriShapeDB_DBTraits_Create

// @f4 0x141c81830  bsmain/BSStaticTriShapeDB.cpp:780
namespace ns_BSStaticTriShapeDB_Register {
namespace BSResource
{
    struct FileID
    {
        uint32_t uiFile;
        uint32_t uiExt;
    };

    struct ID : FileID
    {
        explicit ID(const char* path);
        uint32_t uiDir;
    };

    class StreamBase
    {
    public:
        virtual ~StreamBase();

        unsigned long DecRef()
        {
            long observed = flags;
            long previous, next;
            do {
                previous = observed;
                next = previous - 0x1000;
                observed = _InterlockedCompareExchange(&flags, next, previous);
            } while (observed != previous);
            return next & 0xfffff000;
        }

        uint32_t totalSize;
        volatile long flags;
    };

    class Stream : public StreamBase {};
}

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* previous = pPtr;
        if (previous && !previous->DecRef())
            delete previous;
    }

    T* pPtr;
};

namespace BSResource
{
    enum ErrorCode { kNone };
    class LocationTraverser;
    class Location
    {
    public:
        virtual ~Location();
        virtual ErrorCode UnknownVirtual08();
        virtual void UnknownVirtual10();
        virtual ErrorCode DoCreateStream(const char*, BSTSmartPointer<Stream>&, Location*&,
                                         bool, LocationTraverser*) = 0;
    };

    void GetLocationRoot(Location*&, bool);
}

// Inferred name for the scoped thread memory context.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }
private:
    uint32_t previous;
};

namespace BSStaticTriShapeDB
{
    void RegisterID(const BSResource::ID&, const BSTSmartPointer<BSResource::Stream>&);

    // src: PC_PDB_2019 0x141c81830
    void Register(const char* apNameText)
    {
        MemoryContextScope context(9);
        if (apNameText && *apNameText) {
            BSTSmartPointer<BSResource::Stream> spstream;
            BSResource::Location* plocation = 0;
            BSResource::GetLocationRoot(plocation, false);
            if (plocation->DoCreateStream(apNameText, spstream, plocation, false, 0) == BSResource::kNone)
                RegisterID(BSResource::ID(apNameText), spstream);
        }
    }
}
}   // namespace ns_BSStaticTriShapeDB_Register

// @f4 0x141c81950  bsmain/BSStaticTriShapeDB.cpp:833
namespace ns_BSStaticTriShapeDB_Demand {
namespace BSResource {
enum ErrorCode { Success = 0, NotExist = 1, Busy = 6, Unavailable = 8 };
struct FileID {
  unsigned uiFile, uiExt;
  FileID() : uiFile(0), uiExt(0) {}
  FileID(unsigned, unsigned);
};
struct ID : FileID {
  unsigned uiDir;
  ID() : uiDir(0) {}
  ID(unsigned directory, unsigned fileCode, unsigned extension)
      : FileID(fileCode, extension), uiDir(directory) {}
  uint64_t fileKey() const { return (static_cast<uint64_t>(uiExt) << 32) | uiFile; }
};
class Stream {
public:
  // The final release invokes the first virtual slot with the delete flag set.
  struct Dispatch {
    void (*destroy)(Stream *, unsigned);
  } *vtable;
  unsigned totalSize;
  volatile long flags;
  bool release() {
    long before, after, observed = flags;
    do {
      before = observed;
      after = before - 0x1000;
      observed = _InterlockedCompareExchange(&flags, after, before);
    } while (observed != before);
    return !(after & 0xfffff000);
  }
};
} // namespace BSResource
namespace BSStaticTriShapeDB {
struct ShapeID {
  unsigned dir, file;
};
struct CpuBuffer;
struct DBTraits {
  struct ArgsType {
    uint64_t vertexDesc;
    unsigned offset, vertexCount, indexCount;
    bool createSRV;
  };
};
namespace Index {
struct Entry {
  BSResource::ID NameID;
  unsigned BaseOffset;
  BSResource::Stream *Stream;
  uint64_t VertexDesc;
  unsigned VertexCount, IndexCount;
  Entry() : Stream(0) {}
  const Entry &operator=(const Entry &);
};
} // namespace Index
} // namespace BSStaticTriShapeDB
struct PageView {
  unsigned char payload[4088];
  unsigned pageState, countAndFlags;
  unsigned count() const { return countAndFlags & 0x7fffffff; }
  bool isLeaf() const { return (countAndFlags >> 31) != 0; }
};
struct BranchPage {
  BSResource::ID keys[204];
  PageView *children[205];
  unsigned pageState, countAndFlags;
};
struct LeafPage {
  BSStaticTriShapeDB::Index::Entry records[102];
};
struct Tree {
  void *header;
  PageView *root, *rootPage;
  unsigned state, depth;
  BSReadWriteLock lock;
};
struct ShapeIndex {
  char state[16];
  Tree tree;
};
extern ShapeIndex *BSTSingletonSDMBase_pinstanceS_BSStaticTriShapeDB_Manager;

struct Cursor {
  struct Level {
    PageView *node;
    uint64_t page;
    Level() : node(0), page(0) {}
  };
  Level levels[3];
  unsigned positions[3], depth;
  Cursor() : depth(0) { memset(positions, 0, sizeof(positions)); }
};

struct Reader : Cursor {
  BSStaticTriShapeDB::Index::Entry entry;
  Tree &tree;
  Reader(Tree *&searchTree, PageView *&currentRoot) : tree(BSTSingletonSDMBase_pinstanceS_BSStaticTriShapeDB_Manager->tree) {
    searchTree = &tree;
    currentRoot = levels[0].node;

    tree.lock.LockForRead();
  }
  ~Reader() {
    unsigned n = depth;
    if (n) {
      --n;
      do {
        levels[n].page = 0;
        positions[n] = 0;
      } while (n--);
    }
    tree.lock.UnlockRead();
    if (entry.Stream && entry.Stream->release())
      entry.Stream->vtable->destroy(entry.Stream, 1);
  }
};
struct ResourceEntry {
  BSResource::ID id;
  unsigned Ctrl;
  char links[16];
  BSStaticTriShapeDB::CpuBuffer *Data;
};
struct EntryQueue {
  uint64_t lock;
  ResourceEntry *head;
  ResourceEntry **tail;
};
// Push receives the address of a 24-byte queue followed by the entry pointer.
extern void BSResource_EntryQueue_Push_BSStaticTriShapeDB(EntryQueue *, ResourceEntry *);
struct EntryDB {
  char state[384];
  char cache[0x240700 - 384];
  struct ReleaseQueue {
    EntryQueue Buckets[512];
    volatile unsigned uiStep;
    void Push(ResourceEntry *entry, unsigned delay) {
      delay += uiStep;
      delay &= 511;
      BSResource_EntryQueue_Push_BSStaticTriShapeDB(&Buckets[delay], entry);
    }
  } releaseQueue;
};

extern EntryDB *BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern unsigned BSStaticTriShapeDB_ExtC_uiExt;
extern void BSResource_REntryCache_NoOpFunctor_BSStaticTriShapeDB(const ResourceEntry &);
// The leaf search takes the same page address that holds the type bit.
extern bool BSBTreeFile_PGFSEDL_Search_BSStaticTriShapeDB(const PageView *, const BSResource::ID &, unsigned &);
// Acquire takes the embedded cache address and a plain initialization callback.
extern ResourceEntry *BSResource_REntryCache_Acquire_BSStaticTriShapeDB_CpuBuffer(void *, const BSResource::ID &,
                                    void (*)(const ResourceEntry &));
// The request and release calls use the same entry base at offset zero.
extern BSResource::ErrorCode BSResource_EntryDBBaseUtil_RequestUserCreateAction_BSResourceEntryDB(ResourceEntry *);
// Demand returns a word-sized action tested against one.
extern int BSResource_EntryDBBaseUtil_DemandUserCreateAction(ResourceEntry *);
// Create receives the address of the single pointer in the stream handle.
extern void BSStaticTriShapeDB_DBTraits_Create(BSResource::Stream **, const char *,
                          const BSStaticTriShapeDB::DBTraits::ArgsType &,
                          BSStaticTriShapeDB::CpuBuffer *&);
extern void BSResource_EntryDBBaseUtil_PostDemandEntryAction(ResourceEntry *);
extern BSStaticTriShapeDB::CpuBuffer *BSStaticTriShapeDB_CreateCpuBuffer_CpuBuffer(BSStaticTriShapeDB::CpuBuffer *);
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(ResourceEntry *);

struct Handle {
  ResourceEntry *entry;
  Handle() : entry(0) {}
  ~Handle() {
    if (entry) {
      EntryDB *db = BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
      if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry))
        db->releaseQueue.Push(entry, 511);
    }
  }
};

static __forceinline BSResource::ErrorCode Request(Handle &handle, const BSResource::ID &id) {
  BSResource::ErrorCode status = BSResource::Unavailable;
  ResourceEntry *requested = BSResource_REntryCache_Acquire_BSStaticTriShapeDB_CpuBuffer(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->cache, id, BSResource_REntryCache_NoOpFunctor_BSStaticTriShapeDB);
  if (requested) {
    status = BSResource_EntryDBBaseUtil_RequestUserCreateAction_BSResourceEntryDB(requested);
    handle.entry = requested;
  }
  return status;
}
namespace BSStaticTriShapeDB {

static __forceinline bool CursorGoto(const Tree &tree, Cursor &rdr, const BSResource::ID &id,
                                     PageView *currentRoot) {
  unsigned depth = 0;
  bool found = false;
  if (currentRoot != tree.root) {
    rdr.levels[0].node = tree.root;
    rdr.levels[0].page = uint64_t(tree.rootPage);
  }
  do {
    unsigned level = depth;
    const Cursor::Level &current = rdr.levels[level];
    PageView *page = current.node;
    const BranchPage *branch = page->isLeaf() ? 0 : reinterpret_cast<const BranchPage *>(page);
    if (branch) {
      unsigned lo = 0, hi = branch->countAndFlags;
      while (lo < hi) {
        unsigned mid = (lo + hi) / 2;
        const BSResource::ID &key = branch->keys[mid];
        uint64_t file = key.fileKey();
        bool sameDir = id.uiDir == key.uiDir;
        if (static_cast<unsigned char>(sameDir & (id.fileKey() == file))) {
          hi = mid;
          break;
        }
        if (static_cast<unsigned char>((sameDir & (id.fileKey() < file)) | (id.uiDir < key.uiDir)))
          hi = mid;
        else
          lo = mid + 1;
      }
      rdr.positions[depth++] = hi;
      PageView *next = branch->children[rdr.positions[level]];
      if (rdr.levels[depth].page != uint64_t(next)) {
        rdr.levels[depth].node = next;
        rdr.levels[depth].page = uint64_t(next);
      }
    } else {
      found = BSBTreeFile_PGFSEDL_Search_BSStaticTriShapeDB(current.node, id, rdr.positions[depth++]);
    }
  } while (depth < tree.depth);
  rdr.depth = depth;
  return found;
}

static __forceinline bool ReadEntry(Reader &rdr) {
  bool valid = false;
  if (rdr.depth == rdr.tree.depth) {
    unsigned last = rdr.tree.depth - 1;
    PageView *leaf = rdr.levels[last].node;
    unsigned index = rdr.positions[last];
    valid = index < leaf->count();
    if (valid)
      rdr.entry = reinterpret_cast<const LeafPage *>(leaf->payload)->records[index];
  }
  return valid;
}

// src: PC_PDB_2019 0x141c81950
BSResource::ErrorCode Demand(const ShapeID &aID, CpuBuffer *&aOutTriShape, bool abCreateSRV) {
  Tree *tree;
  PageView *currentRoot;
  Reader rdr(tree, currentRoot);
  BSResource::ID id(aID.dir, aID.file, BSStaticTriShapeDB_ExtC_uiExt);
  BSResource::ErrorCode result = BSResource::NotExist;
  bool found = CursorGoto(*tree, rdr, id, currentRoot);
  if (found && ReadEntry(rdr)) {
    Handle handle;
    result = Request(handle, id);
    if (result == BSResource::NotExist || result == BSResource::Busy) {
      DBTraits::ArgsType args;
      args.vertexDesc = rdr.entry.VertexDesc;
      args.offset = aID.file + rdr.entry.BaseOffset;
      args.vertexCount = rdr.entry.VertexCount;
      args.indexCount = rdr.entry.IndexCount;
      args.createSRV = abCreateSRV;
      if (handle.entry && BSResource_EntryDBBaseUtil_DemandUserCreateAction(handle.entry) == 1) {
        CpuBuffer *buffer;
        BSStaticTriShapeDB_DBTraits_Create(&rdr.entry.Stream, 0, args, buffer);
        handle.entry->Data = buffer;
        BSResource_EntryDBBaseUtil_PostDemandEntryAction(handle.entry);
      }
    }
    if (handle.entry) {
      unsigned state = handle.entry->Ctrl & 0x70000000;
      if (state == 0x30000000 || state == 0x40000000) {
        aOutTriShape = BSStaticTriShapeDB_CreateCpuBuffer_CpuBuffer(handle.entry->Data);
        result = BSResource::Success;
      }
    }
  }
  return result;
}
} // namespace BSStaticTriShapeDB
}   // namespace ns_BSStaticTriShapeDB_Demand

// @f4 0x141c81d10  bsmain/BSStaticTriShapeDB.cpp:890
namespace ns_BSStaticTriShapeDB_Demand_uint64 {
namespace BSResource {
    enum ErrorCode { kNone = 0, kNotFound = 1, kBusy = 6, kInvalid = 8 };

    class Stream {
    public:
        virtual void DeleteThis(unsigned int auiFlags);
        virtual void V1();
        virtual void V2();
        virtual void V3();
        virtual void V4();
        virtual void V5();
        virtual void V6();
        virtual unsigned int DoRead(void* apBuf, uint64_t auiBytes, uint64_t auiOffset, uint64_t& aruiRead);
        void IncRef()
        {
            long iOld = iRefCount;
            long iExpected;
            long iNew;
            do {
                iExpected = iOld;
                iNew = iExpected + 0x1000;
                iOld = _InterlockedCompareExchange(&iRefCount, iNew, iExpected);
            } while (iOld != iExpected);
        }
        bool DecRef()
        {
            long iOld = iRefCount;
            long iExpected;
            long iNew;
            do {
                iExpected = iOld;
                iNew = iExpected - 0x1000;
                iOld = _InterlockedCompareExchange(&iRefCount, iNew, iExpected);
            } while (iOld != iExpected);
            return (iNew & 0xfffff000) == 0;
        }
        uint32_t uiUnknown08;
        long iRefCount;
    };

    struct FileID {
        // both halves are cleared as the one 64-bit value they are compared as
        FileID() { *reinterpret_cast<unsigned __int64*>(this) = 0; }
        FileID(unsigned int auiFile, unsigned int auiExt);
        unsigned int uiFile;
        unsigned int uiExt;
        unsigned __int64 QFileExt() const { return (static_cast<unsigned __int64>(uiExt) << 32) | uiFile; }
    };

    struct ID : FileID {
        ID() : uiDir(0) {}
        ID(unsigned int auiFile, unsigned int auiExt, unsigned int auiDir) : FileID(auiFile, auiExt) { uiDir = auiDir; }
        bool operator==(const ID& arRHS) const { return (uiDir == arRHS.uiDir) & (QFileExt() == arRHS.QFileExt()); }
        bool operator<(const ID& arRHS) const { return ((QFileExt() < arRHS.QFileExt()) & (uiDir == arRHS.uiDir)) | (uiDir < arRHS.uiDir); }
        bool operator>(const ID& arRHS) const { return ((QFileExt() > arRHS.QFileExt()) & (uiDir == arRHS.uiDir)) | (uiDir > arRHS.uiDir); }
        unsigned int uiDir;
    };

    struct EntryBase {
        ID kName;
        volatile unsigned int uiCtrl;   // reference count and state, changed by other threads
        uint64_t uiUnknown10;
        uint64_t uiUnknown18;
    };

    struct EntryDBBaseUtil {
        enum RequestAction { kNoAction = 0, kUserCreate = 1 };
        static ErrorCode RequestUserCreateAction(EntryBase* apEntry);
        static RequestAction DemandUserCreateAction(EntryBase* apEntry);
        static void PostDemandEntryAction(EntryBase* apEntry);
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        if (pObject && pObject->DecRef())
            pObject->DeleteThis(1);
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arRHS);
    T* pObject;
};

namespace BSStaticTriShapeDB {
    struct ShapeID {
        unsigned int FileID;
        unsigned int Offset;
    };

    struct CpuBuffer {
        unsigned char* pVertexData;
        unsigned short* pIndexData;
        CpuBuffer* pParent;
        const unsigned __int64 uiVertexDesc;
        unsigned int RefCount;
    };

    class Index {
    public:
        struct Entry {
            BSResource::ID kID;
            unsigned int uiOffset;
            BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream;
            unsigned __int64 uiVertexDesc;
            unsigned int uiVertexCount;
            unsigned int uiIndexCount;
            const Entry& operator=(const Entry& arRHS);
        };
    };

    struct DBTraits {
        struct ArgsType {
            unsigned __int64 uiVertexDesc;
            unsigned int uiOffset;
            unsigned int uiVertexCount;
            unsigned int uiIndexCount;
            bool bCreateSRV;
        };
        static void Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arStream, const char* apName, const ArgsType& arArgs, CpuBuffer*& arpOut);
    };

    CpuBuffer* CreateCpuBuffer(unsigned __int64 auiVertexDesc, unsigned int auiVertexBytes, unsigned int auiIndexBytes);
    CpuBuffer* CreateCpuBuffer(CpuBuffer* apParent);

    struct TriShapeEntry : BSResource::EntryBase {
        CpuBuffer* pData;
    };

    BSResource::ErrorCode Demand(const ShapeID& aID, CpuBuffer*& aOutTriShape, unsigned __int64 aVertexDesc, unsigned int aVertexCount, unsigned int aIndexCount, bool abCreateSRV);
}

namespace BSBTreeFile {
    template <class Key, unsigned int PAGE_SIZE>
    struct PageBasics {
        struct InteriorNode {
            Key kKeys[204];
            unsigned __int64 pChildren[204];
            unsigned int uiUnknownFF0;
            unsigned int uiUnknownFF4;
            unsigned int uiUnknownFF8;
            unsigned int uiCount;
        };
    };

    template <class Entry, class Key, unsigned int PAGE_SIZE>
    struct PGFSEDL : PageBasics<Key, PAGE_SIZE> {
        struct LeafNode {
            Entry kEntries[102];
            unsigned int uiUnknownFF0;
            unsigned int uiUnknownFF4;
            unsigned int uiUnknownFF8;
            unsigned int uiCount;
        };

        static bool Search(const LeafNode* apLeaf, const Key& arID, unsigned int& aruiPos);
    };
}

namespace BSStaticTriShapeDB {
    typedef BSBTreeFile::PGFSEDL<Index::Entry, BSResource::ID, 4096> IndexTraits;
    typedef IndexTraits::InteriorNode InteriorNode;
    typedef IndexTraits::LeafNode LeafNode;

    struct Page {
        Page() : pNode(0), uiPageID(0) {}
        InteriorNode* pNode;
        unsigned __int64 uiPageID;
    };

    struct Cursor {
        Cursor() : uiDepth(0)
        {
            memset(uiPos, 0, sizeof(uiPos));
        }
        Page kPages[3];
        unsigned int uiPos[3];
        unsigned int uiDepth;
    };

    struct Tree {
        void* pPager;
        InteriorNode* pRoot;
        unsigned __int64 uiRootPageID;
        unsigned int uiUnknown18;
        unsigned int uiDepth;
        bool CursorGetEntry(const Cursor& arCursor, Index::Entry& arOut) const
        {
            if (arCursor.uiDepth != uiDepth)
                return false;
            LeafNode* pLeaf = reinterpret_cast<LeafNode*>(arCursor.kPages[uiDepth - 1].pNode);
            unsigned int uiIndex = arCursor.uiPos[uiDepth - 1];
            bool bValid = uiIndex < (pLeaf->uiCount & 0x7fffffff);
            if (bValid)
                arOut = pLeaf->kEntries[uiIndex];
            return bValid;
        }
        BSReadWriteLock kLock;
    };

    struct Manager {
        uint64_t uiUnknown00;
        uint64_t uiUnknown08;
        Tree kTree;
    };
}

extern BSStaticTriShapeDB::Manager* BSTSingletonSDMBase_pinstanceS_BSStaticTriShapeDB_Manager;

namespace BSStaticTriShapeDB {
    struct Reader {
        Reader() : pTree(&BSTSingletonSDMBase_pinstanceS_BSStaticTriShapeDB_Manager->kTree) { pTree->kLock.LockForRead(); }
        ~Reader()
        {
            if (kCursor.uiDepth) {
                unsigned int i = kCursor.uiDepth - 1;
                do {
                    kCursor.kPages[i].uiPageID = 0;
                    kCursor.uiPos[i] = 0;
                } while (i-- != 0);
            }
            pTree->kLock.UnlockRead();
        }

        bool ReadCurrent()
        {
            return pTree->CursorGetEntry(kCursor, kEntry);
        }
        Cursor kCursor;
        Index::Entry kEntry;
        Tree* pTree;
    };
}

struct EntryQueue {
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
};

void BSResource_EntryQueue_Push_BSStaticTriShapeDB(EntryQueue* apQueue, BSStaticTriShapeDB::TriShapeEntry* apEntry);

template <unsigned int N>
struct ReleaseQueueRing {
    EntryQueue kQueues[N];
    unsigned int uiHead;

    void Push(BSStaticTriShapeDB::TriShapeEntry* apEntry)
    {
        unsigned int uiIdx = uiHead;
        unsigned int uiMask = N - 1;
        if (uiMask)
            uiIdx += uiMask;
        BSResource_EntryQueue_Push_BSStaticTriShapeDB(&kQueues[uiIdx & uiMask], apEntry);
    }
};

struct REntryCache {
    BSStaticTriShapeDB::TriShapeEntry* pSlots[0x480b0];
};

struct EntryDB {
    EntryQueue kPendingQueues[16];
    REntryCache kCache;
    ReleaseQueueRing<512> kReleaseRing;
};

extern unsigned int BSStaticTriShapeDB_ExtC_uiExt;
extern EntryDB* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern uint8_t BSResource_REntryCache_NoOpFunctor_BSStaticTriShapeDB_address;

BSStaticTriShapeDB::TriShapeEntry* BSResource_REntryCache_Acquire_BSStaticTriShapeDB_CpuBuffer(REntryCache* apCache, const BSResource::ID& arID, const void* apfnInit);

inline void ReleaseEntry(EntryDB* apDB, BSStaticTriShapeDB::TriShapeEntry* apEntry)
{
    if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(apEntry))
        apDB->kReleaseRing.Push(apEntry);
}

struct RHandle {
    RHandle() : pEntry(0) {}
    ~RHandle()
    {
        if (pEntry)
            ReleaseEntry(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, pEntry);
    }
    BSStaticTriShapeDB::TriShapeEntry* pEntry;
};

inline BSResource::ErrorCode RequestEntry(const BSResource::ID& arID, BSStaticTriShapeDB::TriShapeEntry*& arpEntry)
{
    BSResource::ErrorCode eResult = BSResource::kInvalid;
    BSStaticTriShapeDB::TriShapeEntry* pFound = BSResource_REntryCache_Acquire_BSStaticTriShapeDB_CpuBuffer(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->kCache, arID, &BSResource_REntryCache_NoOpFunctor_BSStaticTriShapeDB_address);
    if (pFound) {
        eResult = BSResource::EntryDBBaseUtil::RequestUserCreateAction(pFound);
        arpEntry = pFound;
    }
    return eResult;
}

// src: PC_PDB_2019 0x141c81d10
BSResource::ErrorCode BSStaticTriShapeDB::Demand(const ShapeID& aID, CpuBuffer*& aOutTriShape, unsigned __int64 aVertexDesc, unsigned int aVertexCount, unsigned int aIndexCount, bool abCreateSRV)
{
    Reader rdr;
    BSResource::ID id(aID.Offset, BSStaticTriShapeDB_ExtC_uiExt, aID.FileID);
    RHandle kHandle;
    BSResource::ErrorCode eResult = RequestEntry(id, kHandle.pEntry);
    TriShapeEntry* pEntry = kHandle.pEntry;

    if (eResult == BSResource::kNotFound || eResult == BSResource::kBusy) {
        Tree* pTree = rdr.pTree;
        unsigned int uiLevel = 0;
        bool bFound = false;
        if (rdr.kCursor.kPages[0].pNode != pTree->pRoot) {
            rdr.kCursor.kPages[0].pNode = pTree->pRoot;
            rdr.kCursor.kPages[0].uiPageID = pTree->uiRootPageID;
        }
        do {
            InteriorNode* pNode = rdr.kCursor.kPages[uiLevel].pNode;
            const unsigned __int64 uiIdx = uiLevel;
            InteriorNode* pInterior = (pNode->uiCount & 0x80000000) ? 0 : pNode;
            if (pInterior) {
                unsigned int uiLow = 0;
                unsigned int uiHigh = pInterior->uiCount;
                if (uiHigh) {
                    do {
                        unsigned int uiMid = (uiLow + uiHigh) >> 1;
                        const BSResource::ID& kKey = pInterior->kKeys[uiMid];
                        if (id == kKey) {
                            uiHigh = uiMid;
                            break;
                        }
                        if (id < kKey)
                            uiHigh = uiMid;
                        else
                            uiLow = uiMid + 1;
                    } while (uiLow < uiHigh);
                }
                rdr.kCursor.uiPos[uiIdx] = uiHigh;
                ++uiLevel;
                unsigned __int64 uiChild = pInterior->pChildren[uiHigh];
                if (rdr.kCursor.kPages[uiLevel].uiPageID != uiChild) {
                    rdr.kCursor.kPages[uiLevel].pNode = reinterpret_cast<InteriorNode*>(uiChild);
                    rdr.kCursor.kPages[uiLevel].uiPageID = uiChild;
                }
            } else {
                const LeafNode* pLeaf = reinterpret_cast<const LeafNode*>(pNode);
                bFound = IndexTraits::Search(pLeaf, id, rdr.kCursor.uiPos[uiIdx]);
                ++uiLevel;
            }
        } while (uiLevel < pTree->uiDepth);
        rdr.kCursor.uiDepth = uiLevel;

        if (bFound && rdr.ReadCurrent()) {
            DBTraits::ArgsType args;
            args.uiVertexDesc = rdr.kEntry.uiVertexDesc;
            args.uiOffset = aID.Offset + rdr.kEntry.uiOffset;
            args.uiVertexCount = rdr.kEntry.uiVertexCount;
            args.uiIndexCount = rdr.kEntry.uiIndexCount;
            args.bCreateSRV = abCreateSRV;
            if (pEntry && BSResource::EntryDBBaseUtil::DemandUserCreateAction(pEntry) == BSResource::EntryDBBaseUtil::kUserCreate) {
                CpuBuffer* pBuffer;
                DBTraits::Create(rdr.kEntry.spStream, 0, args, pBuffer);
                pEntry->pData = pBuffer;
                BSResource::EntryDBBaseUtil::PostDemandEntryAction(pEntry);
            }
        } else {
            if (pEntry && BSResource::EntryDBBaseUtil::DemandUserCreateAction(pEntry) == BSResource::EntryDBBaseUtil::kUserCreate) {
                unsigned int uiVertexBytes = static_cast<unsigned int>((aVertexDesc << 2) & 0x3c) * aVertexCount;
                unsigned int uiIndexBytes = aIndexCount * 2;
                CpuBuffer* pBuffer = CreateCpuBuffer(aVertexDesc, uiVertexBytes, uiIndexBytes);
                memset(pBuffer->pVertexData, 0, uiVertexBytes);
                memset(pBuffer->pIndexData, 0, uiIndexBytes);
                pEntry->pData = pBuffer;
                BSResource::EntryDBBaseUtil::PostDemandEntryAction(pEntry);
            }
        }
    }

    if (pEntry) {
        unsigned int uiState = pEntry->uiCtrl & 0x70000000;
        if (uiState == 0x30000000 || uiState == 0x40000000) {
            aOutTriShape = CreateCpuBuffer(pEntry->pData);
            eResult = BSResource::kNone;
        }
    }
    return eResult;
}

template <class T, class RefCountPolicy>
const BSTSmartPointer<T, RefCountPolicy>& BSTSmartPointer<T, RefCountPolicy>::operator=(const BSTSmartPointer& arRHS)
{
    T* pNew = arRHS.pObject;
    T* pOld = pObject;
    if (pNew != pOld) {
        if (pNew)
            pNew->IncRef();
        pObject = pNew;
        if (pOld && pOld->DecRef())
            pOld->DeleteThis(1);
    }
    return *this;
}

template <class Entry, class Key, unsigned int PAGE_SIZE>
bool BSBTreeFile::PGFSEDL<Entry, Key, PAGE_SIZE>::Search(const LeafNode* apLeaf, const Key& arID, unsigned int& aruiPos)
{
    unsigned int uiCount = apLeaf->uiCount & 0x7fffffff;
    unsigned int uiLow = 0;
    unsigned int uiHigh = uiCount;
    while (uiLow < uiHigh) {
        unsigned int uiMid = (uiLow + uiHigh) >> 1;
        if (arID > apLeaf->kEntries[uiMid].kID)
            uiLow = uiMid + 1;
        else
            uiHigh = uiMid;
    }
    aruiPos = uiHigh;
    return uiHigh < uiCount && apLeaf->kEntries[uiHigh].kID == arID;
}

const BSStaticTriShapeDB::Index::Entry& BSStaticTriShapeDB::Index::Entry::operator=(const Entry& arRHS)
{
    kID.uiDir = arRHS.kID.uiDir;
    unsigned __int64 q = arRHS.kID.QFileExt();
    kID.uiFile = static_cast<unsigned int>(q);
    kID.uiExt = static_cast<unsigned int>(q >> 32);
    spStream = arRHS.spStream;
    uiOffset = arRHS.uiOffset;
    uiVertexDesc = arRHS.uiVertexDesc;
    uiVertexCount = arRHS.uiVertexCount;
    uiIndexCount = arRHS.uiIndexCount;
    return *this;
}

__declspec(thread) unsigned int g_uiMemCtx;

void BSStaticTriShapeDB::DBTraits::Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arStream, const char* apName, const ArgsType& arArgs, CpuBuffer*& arpOut)
{
    (void)apName;
    unsigned int uiOldCtx = g_uiMemCtx;
    g_uiMemCtx = 0x2b;
    unsigned int uiVertexBytes = static_cast<unsigned int>((arArgs.uiVertexDesc << 2) & 0x3c) * arArgs.uiVertexCount;
    unsigned int uiIndexBytes = arArgs.uiIndexCount * 2;
    unsigned int uiTotal = uiVertexBytes + uiIndexBytes;
    MemoryManager::AutoScrapBuffer kBuf(uiTotal, 8);
    BSResource::Stream* pStream = arStream.pObject;
    uint64_t uiRead = 0;
    if ((pStream->iRefCount & 1) == 0 && pStream->DoRead(kBuf.pPtr, uiTotal, arArgs.uiOffset, uiRead) == 0) {
        CpuBuffer* pOut = CreateCpuBuffer(arArgs.uiVertexDesc, uiVertexBytes, uiIndexBytes);
        memcpy_s(pOut->pVertexData, uiVertexBytes, kBuf.pPtr, uiVertexBytes);
        memcpy_s(pOut->pIndexData, uiIndexBytes, static_cast<unsigned char*>(kBuf.pPtr) + uiVertexBytes, uiIndexBytes);
        arpOut = pOut;
    } else {
        arpOut = 0;
    }
    g_uiMemCtx = uiOldCtx;
}
}   // namespace ns_BSStaticTriShapeDB_Demand_uint64

// @f4 0x141c82570  bsmain/BSStaticTriShapeDB.cpp:1107
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BSStaticTriShapeDB_QueuedHandles_BatchRequest {
// BatchRequest of the static tri-shape database's queued handles: for every id the iterator yields, it looks the id
// up in the database's B-tree index, copies the entry found, prefetches the byte ranges of each directory's stream in
// merged runs, acquires the entry from the resource database, queues it with the streamer and keeps a handle to it.
#define BSFIXEDSTRING_SPECIAL_MEMBERS

namespace BSResource
{
enum ErrorCode
{
    EC_NONE = 0,
    EC_QUEUE = 1,
    EC_PENDING = 6,
    EC_INVALID = 8
};

struct FileID
{
    FileID() : uiFile(0), uiExt(0) {}

    uint64_t QKey() const { return (uint64_t)uiExt << 32 | uiFile; }

    uint32_t uiFile;
    uint32_t uiExt;
};

struct ID : public FileID
{
    ID() : uiDir(0) {}

    uint32_t uiDir;
};

// An ID as stored in an index page.
struct PageKey
{
    uint64_t QKey() const { return (uint64_t)uiExt << 32 | uiFile; }

    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

inline bool operator==(const ID& arLeft, const PageKey& arRight)
{
    bool bSameDir = arLeft.uiDir == arRight.uiDir;
    bool bSameFile = ((uint64_t)arLeft.uiExt << 32 | arLeft.uiFile) == ((uint64_t)arRight.uiExt << 32 | arRight.uiFile);
    return bSameDir & bSameFile;
}

inline bool operator<(const ID& arLeft, const PageKey& arRight)
{
    bool bSameDir = arLeft.uiDir == arRight.uiDir;
    bool bLess = (((uint64_t)arLeft.uiExt << 32 | arLeft.uiFile) < ((uint64_t)arRight.uiExt << 32 | arRight.uiFile)) & bSameDir;
    return bLess | (arLeft.uiDir < arRight.uiDir);
}

// The stream a database reads from: the count word holds the references in steps of 0x1000 and flags below.
class Stream
{
public:
    virtual ~Stream();
    virtual void DoOpen();
    virtual void DoClose();
    virtual void DoGetKey();
    virtual void DoGetInfo();
    virtual void DoClone();
    virtual void DoRead();
    virtual void DoReadAt();
    virtual void DoWrite();
    virtual void DoSeek();
    virtual void DoSetEndOfStream();
    virtual void DoPrefetchAt(uint64_t auiBytes, uint64_t auiOffset, uint32_t auiPriority);

    uint32_t uiTotalSize;
    uint32_t iFlags;
};

struct EntryBase
{
    ID Name;
    long uiRefCount;
};
}

struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(BSResource::Stream* apStream)
    {
        uint32_t uiCount = apStream->iFlags;
        uint32_t uiOld;
        do
        {
            uiOld = uiCount;
            uiCount = _InterlockedCompareExchange((long*)&apStream->iFlags, uiOld + 0x1000, uiOld);
        } while (uiCount != uiOld);
    }

    static void Release(BSResource::Stream* apStream)
    {
        uint32_t uiCount = apStream->iFlags;
        uint32_t uiOld;
        uint32_t uiNew;
        do
        {
            uiOld = uiCount;
            uiNew = uiOld - 0x1000;
            uiCount = _InterlockedCompareExchange((long*)&apStream->iFlags, uiNew, uiOld);
        } while (uiCount != uiOld);
        if ((uiNew & 0xfffff000) == 0)
            delete apStream;
    }
};

template <class T, class TRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        if (pObject)
            TRefCount::Release(pObject);
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arPointer);   // out of line

    T* pObject;
};

typedef BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> StreamPointer;

namespace BSResource
{
class EntryDBBaseUtil
{
public:
    static bool ReleaseEntryAction(EntryBase* apEntry);
    static ErrorCode RequestUserCreateAction(EntryBase* apEntry, const StreamPointer& arStream);
};
}

namespace BSStaticTriShapeDB
{
struct CpuBuffer;

struct DBTraits
{
    struct ArgsType
    {
        uint64_t VertexDesc;
        uint32_t uiBaseOffset;
        uint32_t uiVertexCount;
        uint32_t uiIndexCount;
        bool bCreateSRV;
    };
};

typedef BSResource::EntryBase Entry;

class EntryQueue
{
public:
    void Push(Entry* apEntry);   // EntryQueue<Entry<CpuBuffer*, CArgs>>::Push

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

class EntryBucketQueue
{
public:
    void Push(Entry* apEntry, unsigned int auiOffset)
    {
        unsigned int uiBucket = uiStep + auiOffset;
        Buckets[uiBucket % 512].Push(apEntry);
    }

    EntryQueue Buckets[512];
    volatile unsigned int uiStep;   // Q14: volatile ring-buffer step prevents folding (x + 511) % 512 into dec
};

class REntryCache
{
public:
    Entry* Acquire(const BSResource::ID& arID, void (*apFunctor)(const Entry&));   // REntryCache<...>::Acquire<void(const Entry&)>

    uint64_t uiStorageA[0x480b0];
};

void BSResource_REntryCache_NoOpFunctor_BSStaticTriShapeDB(const Entry& arEntry);   // the entry-creation callback the cache calls

class EntryDBBase : public BSResource::EntryDBBaseUtil
{
public:
    BSResource::ErrorCode QueueToStreamer(const char* apName, Entry* apEntry, unsigned int auiPriority, const DBTraits::ArgsType& arArgs);

    uint64_t unk000;
    uint32_t uiPrefetchFlags;
    uint32_t unk00c;
    uint64_t unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    REntryCache Cache;
};

class EntryDB
{
public:
    void Release(Entry* apEntry)
    {
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(apEntry))
            ReleaseQueue.Push(apEntry, 511);
    }

    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8;
    EntryDBBase Base;
    EntryBucketQueue ReleaseQueue;
};
}

extern BSStaticTriShapeDB::EntryDB* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

namespace BSStaticTriShapeDB
{
class HandleType
{
public:
    HandleType() : pEntry(0) {}
    HandleType(HandleType&& arHandle) : pEntry(arHandle.pEntry) { arHandle.pEntry = 0; }
    ~HandleType()
    {
        Entry* pOld = pEntry;
        if (pOld)
            Release(pOld);
    }
    void operator=(Entry* apEntry)
    {
        if (apEntry != pEntry)
        {
            Entry* pOldEntry = pEntry;
            pEntry = apEntry;
            Release(pOldEntry);
        }
    }
    void Reset()
    {
        if (pEntry)
        {
            Entry* pOldEntry = pEntry;
            pEntry = 0;
            Release(pOldEntry);
        }
    }
    static void Release(Entry* apEntry)
    {
        if (apEntry)
            BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->Release(apEntry);
    }

    Entry* pEntry;
};

struct HandleEntry
{
    HandleEntry(HandleType&& arHandle, BSFixedString&& arName) : Handle(static_cast<HandleType&&>(arHandle)), Name(static_cast<BSFixedString&&>(arName)), uiNextBusy(0xffffffff) {}

    HandleType Handle;
    BSFixedString Name;
    uint32_t uiNextBusy;
};

class HandleAllocator
{
public:
    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[48];
        void* pExternal;
    } Buffer;
};

class HandleArray : public HandleAllocator, public BSTArrayBase
{
public:
    HandleEntry& operator[](uint32_t auiIndex) { return static_cast<HandleEntry*>(QBuffer())[auiIndex]; }
    uint32_t BSTArray_Add_BSStaticTriShapeDB(HandleEntry&& arEntry);   // BSTArray<HandleEntry, BSTSmallArrayHeapAllocator<48>>::Add
};

// One 4 KB page of the index file: an internal node's keys and children, or a leaf's entries; the top bit of the
// count marks a leaf.
struct IndexEntry
{
    BSResource::PageKey Name;
    uint32_t uiBaseOffset;
    BSResource::Stream* pStream;
    uint64_t VertexDesc;
    uint32_t uiVertexCount;
    uint32_t uiIndexCount;
};

union Page;

struct InternalPage
{
    BSResource::PageKey KeysA[204];
    Page* ChildrenA[205];
    uint32_t unkff8;
    uint32_t uiCount;
};

struct LeafPage
{
    IndexEntry EntriesA[102];
    uint32_t unkff0;
    uint32_t unkff4;
    uint32_t unkff8;
    uint32_t uiCount;
};

union Page
{
    InternalPage Internal;
    LeafPage Leaf;
};

// BSBTreeFile::PGFSEDL<Index::Entry, BSResource::ID, 4096>::Search: the position of the id in a leaf page
bool BSBTreeFile_PGFSEDL_Search_BSStaticTriShapeDB(const Page* apLeaf, const BSResource::ID& arID, uint32_t& aruiIndex);

class Index
{
public:
    struct Entry
    {
        BSResource::ID Name;
        uint32_t uiBaseOffset;
        StreamPointer spStream;
        uint64_t VertexDesc;
        uint32_t uiVertexCount;
        uint32_t uiIndexCount;
    };

    // The page pointer of the B-tree file.
    struct PagePtr
    {
        PagePtr() : pV(0) {}
        PagePtr(Page* apPage) : pV(apPage) {}

        Page* pV;
    };

    struct PageEntry
    {
        PageEntry() : pPage(0), uiPageID(0) {}

        PagePtr pPage;
        uint64_t uiPageID;
    };

    struct Cursor
    {
        Cursor() : uiDepth(0) { memset(uiPosA, 0, sizeof(uiPosA)); }

        PageEntry PageA[3];
        uint32_t uiPosA[3];
        uint32_t uiDepth;
    };

    struct CursorWithEntry : public Cursor
    {
        Entry E;
    };

    uint64_t unk00;
    Page* pRoot;
    uint64_t uiRootID;
    uint32_t unk18;
    uint32_t uiDepth;
    BSReadWriteLock Lock;
};

class Manager
{
public:
    uint64_t unk00;
    uint64_t unk08;
    Index Registry;
};
}

extern BSStaticTriShapeDB::Manager* BSTSingletonSDMBase_pinstanceS_BSStaticTriShapeDB_Manager;

namespace BSStaticTriShapeDB
{
class Reader : public Index::CursorWithEntry
{
public:
    Reader() : pIndex(&BSTSingletonSDMBase_pinstanceS_BSStaticTriShapeDB_Manager->Registry) { pIndex->Lock.LockForRead(); }
    ~Reader()
    {
        if (uiDepth)
        {
            uint32_t uiLevel = uiDepth - 1;
            do
            {
                PageA[uiLevel].uiPageID = 0;
                uiPosA[uiLevel] = 0;
            } while (uiLevel--);
            uiDepth = 0;
        }
        pIndex->Lock.UnlockRead();
    }

    // The cursor stands on an entry: it reached the leaf level and its position is inside the leaf.
    // Q14: the leaf page and position are handed back for the entry copy that follows
    bool QValid(Page*& arpLeaf, uint32_t& aruiPos) const
    {
        const uint32_t uiLevels = pIndex->uiDepth;
        if (uiDepth != uiLevels)
            return false;
        arpLeaf = PageA[uiLevels - 1].pPage.pV;
        aruiPos = uiPosA[uiLevels - 1];
        return aruiPos < (arpLeaf->Leaf.uiCount & 0x7fffffff);
    }

    Index* pIndex;
};

class IBatchRequestIter
{
public:
    virtual bool Next(BSResource::ID& arID) = 0;
};

class QueuedHandles
{
public:
    void BatchRequest(IBatchRequestIter& aIter, bool abCreateSRV);
    // Q14: helper ensures the default BSFixedString temporary is built before the null check
    __forceinline void AddEntry(HandleType& arHandle, bool abBusy, BSFixedString&& arName = BSFixedString()) { if (arHandle.pEntry) { const uint32_t uiIndex = HandlesA.BSTArray_Add_BSStaticTriShapeDB(HandleEntry(static_cast<HandleType&&>(arHandle), static_cast<BSFixedString&&>(arName))); if (abBusy) { ++uiBusyCount; HandlesA[uiIndex].uiNextBusy = uiBusyList; uiBusyList = uiIndex; } } }

    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint8_t unk0c;
    uint8_t unk0d;
    uint8_t unk0e;
    uint8_t ucPriority;
    uint64_t unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58, unk60, unk68, unk70;
    uint32_t uiBusyCount;
    uint32_t unk7c;
    uint64_t unk80;
    HandleArray HandlesA;
    uint32_t uiBusyList;
    uint32_t unkcc;
};

// src: PC_PDB_2019 0x141c82570
void QueuedHandles::BatchRequest(IBatchRequestIter& aIter, bool abCreateSRV)
{
    Reader rdr;
    BSResource::ID id;
    HandleType handle;
    uint32_t uiStart = 0;
    uint32_t uiEnd = 0;
    uint32_t uiPrefetchDir = 0;
    StreamPointer spPrefetch;
    uint32_t uiPriority = (uint32_t)ucPriority << 8 | BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->Base.uiPrefetchFlags;
    while (aIter.Next(id))
    {
        Index* pIndex = rdr.pIndex;   // Q14: the index read once per id for the walk down the tree
        uint32_t uiLevel = 0;
        bool bFound = false;
        if (rdr.PageA[0].pPage.pV != pIndex->pRoot)
        {
            rdr.PageA[0].pPage.pV = pIndex->pRoot;
            rdr.PageA[0].uiPageID = pIndex->uiRootID;
        }
        do
        {
            Page* pPage = rdr.PageA[uiLevel].pPage.pV;
            Page* pInternal = (pPage->Internal.uiCount & 0x80000000) ? 0 : pPage;   // Q14: null for a leaf page, tested next
            if (pInternal)
            {
                uint32_t uiLow = 0;
                uint32_t uiHigh = pInternal->Internal.uiCount;
                if (uiLow < uiHigh)
                do
                {
                    uint32_t uiMid = (uiHigh + uiLow) >> 1;
                    const BSResource::PageKey& rKey = pInternal->Internal.KeysA[uiMid];
                    if (id == rKey)
                    {
                        uiHigh = uiMid;
                        break;
                    }
                    if (id < rKey)
                        uiHigh = uiMid;
                    else
                        uiLow = uiMid + 1;
                } while (uiLow < uiHigh);
                rdr.uiPosA[uiLevel] = uiHigh;
                ++uiLevel;
                Page* pChild = pInternal->Internal.ChildrenA[uiHigh];
                if (rdr.PageA[uiLevel].uiPageID != (uint64_t)pChild)
                {
                    rdr.PageA[uiLevel].pPage.pV = pChild;
                    rdr.PageA[uiLevel].uiPageID = (uint64_t)pInternal->Internal.ChildrenA[uiHigh];
                }
            }
            else
            {
                bFound = BSBTreeFile_PGFSEDL_Search_BSStaticTriShapeDB(pPage, id, rdr.uiPosA[uiLevel]);
                ++uiLevel;
            }
        } while (uiLevel < pIndex->uiDepth);
        rdr.uiDepth = uiLevel;
        Page* pLeaf;
        uint32_t uiPos;
        if (!bFound || !rdr.QValid(pLeaf, uiPos))
            continue;

        const IndexEntry& rSource = pLeaf->Leaf.EntriesA[uiPos];
        rdr.E.Name.uiDir = rSource.Name.uiDir;
        uint64_t uiKey = (uint64_t)rSource.Name.uiExt << 32 | rSource.Name.uiFile;
        rdr.E.Name.uiFile = (uint32_t)uiKey;
        rdr.E.Name.uiExt = (uint32_t)(uiKey >> 32);
        rdr.E.spStream = reinterpret_cast<const StreamPointer&>(rSource.pStream);   // Q14: the page stores the smart pointer's word
        rdr.E.uiBaseOffset = rSource.uiBaseOffset;
        rdr.E.VertexDesc = rSource.VertexDesc;
        rdr.E.uiVertexCount = rSource.uiVertexCount;
        rdr.E.uiIndexCount = rSource.uiIndexCount;

        uint32_t uiOffset = id.uiFile + rdr.E.uiBaseOffset;
        uint32_t uiNewStart = uiOffset >> 16;
        uint32_t uiNewEnd = ((uint32_t)((rdr.E.VertexDesc << 2) & 0x3c) * rdr.E.uiVertexCount + 0xffff + uiOffset + rdr.E.uiIndexCount * 2) >> 16;   // Q14: 64-bit shift before 32-bit mask
        if (id.uiDir != uiPrefetchDir)
        {
            if (uiStart && uiEnd && !(spPrefetch.pObject->iFlags & 1))
                spPrefetch.pObject->DoPrefetchAt((uint64_t)(uiEnd - uiStart) << 16, (uint64_t)uiStart << 16, uiPriority);
            uiPrefetchDir = id.uiDir;
            uiStart = uiNewStart;
            uiEnd = uiNewEnd;
            // Q14: the smart pointer's assignment, inlined at this site (the game calls it out of line above)
            BSResource::Stream* pNew = rdr.E.spStream.pObject;
            if (pNew != spPrefetch.pObject)
            {
                BSResource::Stream* pOld = spPrefetch.pObject;
                spPrefetch.pObject = pNew;
                if (pNew)
                    BSTSmartPointerIntrusiveRefCount::Acquire(pNew);
                if (pOld)
                    BSTSmartPointerIntrusiveRefCount::Release(pOld);
            }
        }

        DBTraits::ArgsType args;
        args.VertexDesc = rdr.E.VertexDesc;
        args.uiVertexCount = rdr.E.uiVertexCount;
        args.uiIndexCount = rdr.E.uiIndexCount;
        args.bCreateSRV = abCreateSRV;
        args.uiBaseOffset = uiOffset;
        BSResource::ErrorCode eResult = BSResource::EC_INVALID;
        EntryDBBase* pDB = &BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->Base;
        const uint8_t ucQueuePriority = ucPriority;   // Q14: the queue priority read before the cache lookup
        Entry* pEntry = pDB->Cache.Acquire(id, BSResource_REntryCache_NoOpFunctor_BSStaticTriShapeDB);
        if (pEntry)
        {
            if (handle.pEntry == pEntry)
                handle.Reset();
            eResult = BSResource::EntryDBBaseUtil::RequestUserCreateAction(pEntry, rdr.E.spStream);
            if (eResult == BSResource::EC_QUEUE)
            {
                _InterlockedIncrement(&pEntry->uiRefCount);
                eResult = pDB->QueueToStreamer(0, pEntry, ucQueuePriority, args);
            }
        }
        handle = pEntry;

        if (eResult == BSResource::EC_PENDING)
        {
            if (uiEnd + uiStart)   // Q14: end first, as the original adds them
            {
                if ((uiNewStart >= uiStart && uiNewStart <= uiEnd) || (uiNewEnd >= uiStart && uiNewEnd <= uiEnd) || (uiStart >= uiNewStart && uiStart <= uiNewEnd) || (uiEnd >= uiNewStart && uiEnd <= uiNewEnd))
                {
                    uiStart = uiNewStart < uiStart ? uiNewStart : uiStart;
                    uiEnd = uiNewEnd > uiEnd ? uiNewEnd : uiEnd;
                }
                else
                {
                    if (!(spPrefetch.pObject->iFlags & 1))
                        spPrefetch.pObject->DoPrefetchAt((uint64_t)(uiEnd - uiStart) << 16, (uint64_t)uiStart << 16, uiPriority);
                    uiEnd = uiNewEnd;
                    uiStart = uiNewStart;
                }
            }
            else
            {
                uiStart = uiNewStart;
                uiEnd = uiNewEnd;
            }
            AddEntry(handle, true);
        }
        else
            AddEntry(handle, false);
    }
    if (uiPrefetchDir && uiStart && uiEnd && !(spPrefetch.pObject->iFlags & 1))
        spPrefetch.pObject->DoPrefetchAt((uint64_t)(uiEnd - uiStart) << 16, (uint64_t)uiStart << 16, uiPriority);
}
}
}   // namespace ns_BSStaticTriShapeDB_QueuedHandles_BatchRequest
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x141c82f00  bsmain/BSStaticTriShapeDB.cpp:1222
namespace ns_BSStaticTriShapeDB_Builder_ctor_BSSystemFile {
// src: PC_PDB_2019 0x141c82f00

namespace BSResource {
struct FileID {
    uint32_t uiFile;
    uint32_t uiExt;
    FileID() : uiFile(0), uiExt(0) {}
    FileID(const FileID& a) : uiFile(a.uiFile), uiExt(a.uiExt) {}
};
struct ID : public FileID {
    uint32_t uiDir;
    ID() : FileID(), uiDir(0) {}
    ID(const ID& a) : FileID(a), uiDir(a.uiDir) {}
};
}

class BSSystemFile {
public:
    enum ErrorCode { kErrNone = 0 };
    ErrorCode Read(void* apBuf, uint64_t auiBytes, uint64_t& aruiRead) {
        ErrorCode e = DoRead(apBuf, auiBytes, aruiRead);
        uiFlags = (uiFlags & 0x80000000u) | static_cast<uint32_t>(e);
        return e;
    }
    bool IsGood() const { return (uiFlags & 0x3fffffffu) == 0; }
private:
    ErrorCode DoRead(void* apBuf, uint64_t auiBytes, uint64_t& aruiRead) const;
public:
    uint32_t uiFlags;
};

namespace BSSHA1 {
class Value {
public:
    Value() {
        memset(cHash, 0, sizeof(cHash));
    }
    Value(const void* apData, uint64_t auiSize);
    Value& operator=(const Value& arOther) {
        memcpy_s(cHash, sizeof(cHash), arOther.cHash, sizeof(cHash));
        return *this;
    }
    uint8_t cHash[0x14];
};
}


template <class T, class Alloc, uint32_t PageSize>
class BSTObjectArena : public Alloc {
public:
    BSTObjectArena()
        : pHead(0), ppTailNext(&pHead), pCurPage(0), pFreePages(0), pNextFree(0), pFirst(0), uiCount(0) {}
    void* pHead;
    void** ppTailNext;
    void* pCurPage;
    void* pFreePages;
    T* pNextFree;
    T* pFirst;
    uint32_t uiCount;
};

template <class Key, class Value, class Entry, class Alloc, uint32_t PageSize, uint32_t Mode>
class BSTBTreePolicy : public Alloc {
public:
    struct Node {
        Entry kEntries[20];
        Node* pChildren[21];
        uint32_t uiNumEntries;
        uint8_t cPad[0x34];
    };

    struct EntryAccum {
        Entry kEntry;
        Node* pRight;
        EntryAccum() : kEntry(), pRight(0) {}
    };

    struct ExtractValueFunctor {
        Value* pOut;
        explicit ExtractValueFunctor(Value* apOut) : pOut(apOut) {}
    };

    struct NoOpFunctor {};

    template <class F>
    struct PreviousValueInvokedDetect {
        F* pInner;
        uint32_t uiDelta;
        explicit PreviousValueInvokedDetect(F* apInner) : pInner(apInner), uiDelta(1) {}
    };

private:
    template <class F>
    static bool Search(const Node* apNode, const Key& arKey, F& arFunc);

    template <class F>
    bool InsertEntry(Node* apNode, uint32_t& aruiSplit, EntryAccum& arAccum, const Key& arKey, const Value& arVal, F& arFunc, bool abReplace);

public:
    BSTBTreePolicy() : uiCount(0), uiCapacity(20), pRoot(0), pFreeNodes(0) {
        Node* pNew = static_cast<Node*>(Alloc::Allocate(sizeof(Node)));
        pNew->uiNumEntries = 0;
        pNew->pChildren[0] = 0;
        pRoot = pNew;
    }

    bool FindImpl(const Key& arKey, Value& arOut) const {
        ExtractValueFunctor kFunc(&arOut);
        bool bRes = false;
        if (pRoot) {
            bRes = Search(pRoot, arKey, kFunc);
        }
        return bRes;
    }

    bool Find(const Key& arKey, Value& arOut) const {
        return FindImpl(arKey, arOut);
    }

    Node* AllocNode() {
        Node* pNew;
        if (pFreeNodes) {
            pNew = pFreeNodes;
            pFreeNodes = pFreeNodes->pChildren[0];
        } else {
            pNew = static_cast<Node*>(Alloc::Allocate(sizeof(Node)));
            uiCapacity += 20;
        }
        return pNew;
    }

    Node* NewNode() {
        Node* pNew = AllocNode();
        pNew->pChildren[0] = 0;
        pNew->uiNumEntries = 0;
        return pNew;
    }

    template <class F>
    __forceinline void InsertEntryAtRoot(Node*& arpRoot, const Key& arKey, const Value& arVal, F& arFunc, bool abReplace) {
        Node* pOldRoot = arpRoot;
        EntryAccum kAccum;
        uint32_t uiSplit = 0;
        PreviousValueInvokedDetect<F> kDetect(&arFunc);
        InsertEntry(pOldRoot, uiSplit, kAccum, arKey, arVal, kDetect, abReplace);
        if (uiSplit != 0) {
            Node* pNewRoot = NewNode();
            pNewRoot->uiNumEntries = 1;
            pNewRoot->pChildren[0] = pOldRoot;
            pNewRoot->kEntries[0] = kAccum.kEntry;
            pNewRoot->pChildren[1] = kAccum.pRight;
            arpRoot = pNewRoot;
        }
        uiCount += kDetect.uiDelta;
    }

    template <class F>
    __forceinline void InsertEntryAtRoot(const Key& arKey, const Value& arVal, F& arFunc, bool abReplace) {
        if (!pRoot) {
            Node* pNew = AllocNode();
            pNew->uiNumEntries = 0;
            pRoot = pNew;
            pNew->pChildren[0] = 0;
        }
        InsertEntryAtRoot(pRoot, arKey, arVal, arFunc, abReplace);
    }

    __forceinline void Insert(const Key& arKey, const Value& arVal, bool abReplace = false) {
        NoOpFunctor kNoOp;
        InsertEntryAtRoot(arKey, arVal, kNoOp, abReplace);
    }

    uint32_t uiCount;
    uint32_t uiCapacity;
    Node* pRoot;
    Node* pFreeNodes;
};

namespace BSStaticTriShapeDB {
class Builder {
public:
    struct FileRecord {
        uint32_t uiField0;
        uint32_t uiField4;
        uint32_t uiField8;
        uint32_t uiNumVerts;
        uint32_t uiNumIndices;
    };

    struct DataListElem {
        DataListElem* pNext;
        FileRecord kRec;
        uint32_t uiField1C;
        uint32_t uiDataSize;
    };

    struct DataList {
        DataListElem* pHead;
        uint32_t uiCount;
        DataList() : pHead(0), uiCount(0) {}
        DataList& operator=(const DataList& arOther) {
            pHead = arOther.pHead;
            uiCount = arOther.uiCount;
            return *this;
        }
    };

    struct BTEntry {
        BSSHA1::Value kKey;
        DataList kVal;
        BTEntry() : kKey(), kVal() {}
    };

    struct FileHeader {
        uint32_t uiMagic;
        uint32_t uiCount;
    };

    virtual ~Builder();
    Builder(const BSResource::ID& arID, BSSystemFile&& arFile, bool abFlag);

    BSTObjectArena<DataListElem*, BSTObjectArenaHeapAlloc, 1024> kArena; // 0x08
    uint64_t pad_0040;                                                 // 0x40
    BSTBTreePolicy<BSSHA1::Value, DataList, BTEntry, BSTObjectArenaHeapAlloc, 1024, 0> kTree; // 0x48
    BSResource::ID kID;                                                // 0x60
    uint64_t uiTotalBytes;                                             // 0x70
    uint32_t uiUniqueBytes;                                            // 0x78
    uint32_t uiUniqueCount;                                            // 0x7c
    uint32_t uiTotalCount;                                             // 0x80
    uint32_t uiDataBytes;                                              // 0x84
    bool bFlag88;                                                      // 0x88
    bool bFlag89;                                                      // 0x89
};

Builder::Builder(const BSResource::ID& arID, BSSystemFile&& amSourceFile, bool abLockRenderer)
    : kArena()
    , kTree()
    , kID(arID)
    , uiTotalBytes(0)
    , uiUniqueBytes(0)
    , uiUniqueCount(0)
    , uiTotalCount(0)
    , uiDataBytes(0)
    , bFlag88(abLockRenderer)
    , bFlag89(true)
{
    uint64_t nread = 0;
    if (!amSourceFile.IsGood()) {
        return;
    }

    FileHeader kHeader;
    if (amSourceFile.Read(&kHeader, sizeof(kHeader), nread) != BSSystemFile::kErrNone) {
        return;
    }
    if (kHeader.uiMagic != 0x67737062u) {
        return;
    }

    DataListElem* phead = 0;
    DataListElem** ppListTail = &phead;

    uint32_t uiBatchMax = (kHeader.uiCount > 0x4000u) ? 0x4000u : kHeader.uiCount;

    MemoryManager::AutoScrapBuffer b(static_cast<uint64_t>(uiBatchMax) * sizeof(FileRecord), 8);
    uint32_t uiRem = kHeader.uiCount;
    uint32_t uiBatch = (uiRem < uiBatchMax) ? uiRem : uiBatchMax;
    while (uiRem != 0) {
        if (!amSourceFile.IsGood()) {
            break;
        }
        if (amSourceFile.Read(b.pPtr, static_cast<uint64_t>(uiBatch) * sizeof(FileRecord), nread) == BSSystemFile::kErrNone) {
            FileRecord* pRecs = static_cast<FileRecord*>(b.pPtr);
            for (uint32_t i = 0; i < uiBatch; ++i) {
                uint32_t uiDataSize = pRecs[i].uiNumIndices * 2u;
                uiDataSize += pRecs[i].uiNumVerts * static_cast<uint32_t>((static_cast<uint64_t>(pRecs[i].uiField4) << 2) & 0x3cull);
                DataListElem* pElem = static_cast<DataListElem*>(MemoryManager::Instance().Allocate(static_cast<uint64_t>(uiDataSize) + 0x28, 0, false));
                pElem->pNext = 0;
                pElem->kRec = pRecs[i];
                pElem->uiField1C = pRecs[0].uiField0;
                pElem->uiDataSize = uiDataSize;
                *ppListTail = pElem;
                ppListTail = &pElem->pNext;
            }
        }
        uiRem -= uiBatch;
        uiBatch = (uiRem < uiBatchMax) ? uiRem : uiBatchMax;
    }

    if (amSourceFile.IsGood()) {
        for (DataListElem* pElem = phead; phead != 0; pElem = phead) {
            if (amSourceFile.Read(pElem + 1, pElem->uiDataSize, nread) != BSSystemFile::kErrNone) {
                break;
            }
            BSSHA1::Value key(pElem + 1, pElem->uiDataSize);
            phead = pElem->pNext;
            DataList list;
            kTree.Find(key, list);
            pElem->pNext = list.pHead;
            list.pHead = pElem;
            kTree.Insert(key, list, false);
            ++uiTotalCount;
            uiUniqueBytes += pElem->uiDataSize;
            uiDataBytes += pElem->uiDataSize;
            ++uiUniqueCount;
            uiTotalBytes += pElem->uiDataSize;
        }
    }
}
}
}   // namespace ns_BSStaticTriShapeDB_Builder_ctor_BSSystemFile

// @f4 0x141c83410  bsmain/BSStaticTriShapeDB.cpp:1393
namespace ns_BSStaticTriShapeDB_Builder_AddShape_BSGraphics {
// Copies a shape's vertex and index data into a scratch buffer (from the GPU buffers' CPU copies when they match,
// otherwise through the renderer) and adds the packed data to the database.

class MemoryManager
{
public:
    class AutoScrapBuffer
    {
    public:
        AutoScrapBuffer(unsigned __int64 aSize, unsigned __int64 aAlignment);
        ~AutoScrapBuffer();

        void* pData;
    };
};

namespace BSGraphics
{
    struct VertexBuffer
    {
        void* pUnk00;
        void* pData;            // 0x08
        char pad10[0x24];
        unsigned int uiSize;    // 0x34
    };

    struct IndexBuffer
    {
        void* pUnk00;
        void* pData;            // 0x08
        char pad10[0x24];
        unsigned int uiSize;    // 0x34
    };

    struct VertexDesc
    {
        static unsigned int GetSize(unsigned __int64 auiDesc) { return static_cast<unsigned int>((auiDesc << 2) & 0x3c); }
    };

    struct TriShape
    {
        unsigned __int64 uiVertexDesc;
        VertexBuffer* pVB;
        IndexBuffer* pIB;
        unsigned int uiRefCount;
    };

    class TriShapeDataAccess
    {
    public:
        const void* GetIndexData() const
        {
            if (pCombined)
                return pVertexData + uiIndexOffset;
            return pIndexData;
        }

        void* pCombined;        // 0x00
        char pad08[0x18];
        unsigned int uiIndexOffset;   // 0x20
        char* pVertexData;      // 0x28
        const void* pIndexData; // 0x30
    };

    class Renderer
    {
    public:

        TriShapeDataAccess* GetTriShapeDataAccess(TriShape* apShape, bool abRead);   // GetDynamicTriShapeStaticDataAccess
        void ReleaseTriShapeDataAccess(TriShapeDataAccess* apAccess);
    };
}

extern BSGraphics::Renderer BSGraphics_gRenderer;   // the renderer

namespace BSStaticTriShapeDB
{
    struct ShapeID
    {
        unsigned int FileID;
        unsigned int Offset;
    };

    class Builder
    {
    public:
        bool AddShape(BSGraphics::TriShape* apShape, unsigned int aTotalVertexes, unsigned int aTotalIndexes,
                      ShapeID& aOutID);

    private:
        bool AddShape(unsigned __int64 aVertexDesc, void* apData, unsigned int aSize, unsigned int aTotalVertexes,
                      unsigned int aTotalIndexes, ShapeID& aOutID);
    };
}

// src: PC_PDB_2019 0x141c83410
bool BSStaticTriShapeDB::Builder::AddShape(BSGraphics::TriShape* apShape, unsigned int aTotalVertexes,
                                           unsigned int aTotalIndexes, BSStaticTriShapeDB::ShapeID& aOutID)
{
    unsigned int uiVertexBytes = BSGraphics::VertexDesc::GetSize(apShape->uiVertexDesc) * aTotalVertexes;
    unsigned int uiIndexBytes = aTotalIndexes * 2;
    unsigned int uiTotalBytes = uiVertexBytes + uiIndexBytes;
    MemoryManager::AutoScrapBuffer buff(uiTotalBytes, 8);
    char* pData = static_cast<char*>(buff.pData);

    if (apShape->pVB && apShape->pVB->pData && apShape->pVB->uiSize == uiVertexBytes
        && apShape->pIB && apShape->pIB->pData && apShape->pIB->uiSize == uiIndexBytes)
    {
        memcpy_s(pData, uiVertexBytes, apShape->pVB->pData, uiVertexBytes);
        memcpy_s(pData + uiVertexBytes, uiIndexBytes, apShape->pIB->pData, uiIndexBytes);
    }
    else
    {
        BSGraphics::TriShapeDataAccess* pAccess = BSGraphics_gRenderer.GetTriShapeDataAccess(apShape, true);
        memcpy_s(pData, uiVertexBytes, pAccess->pVertexData, uiVertexBytes);
        memcpy_s(pData + uiVertexBytes, uiIndexBytes, pAccess->GetIndexData(), uiIndexBytes);
        BSGraphics_gRenderer.ReleaseTriShapeDataAccess(pAccess);
    }

    return AddShape(apShape->uiVertexDesc, pData, uiTotalBytes, aTotalVertexes, aTotalIndexes, aOutID);
}
}   // namespace ns_BSStaticTriShapeDB_Builder_AddShape_BSGraphics

// @f4 0x141c83970  bsmain/BSStaticTriShapeDB.cpp:706
namespace ns_BSStaticTriShapeDB_RegisterID {
template<class T> struct BSTSmartPointerIntrusiveRefCount;
template<class T, template<class> class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }
    T* pPtr;
};
namespace BSResource {
    struct FileID { unsigned uiFile, uiExt; };
    struct ID : FileID { unsigned uiDir; };
    struct Info;
    enum ErrorCode { kNone, kUnsupported = 8 };
    class StreamBase {
    public:
        virtual ~StreamBase();
        virtual ErrorCode DoOpen();
        virtual void DoClose();
        virtual unsigned __int64 DoGetKey() const;
        virtual ErrorCode DoGetInfo(Info&);
        unsigned uiTotalSize;
        long uiFlags;
        ErrorCode Open() {
            long expected;
            do {
                expected = uiFlags;
            } while (_InterlockedCompareExchange(&uiFlags, expected | 8, expected) != expected);
            return DoOpen();
        }
        void IncRef() {
            long current = uiFlags, expected;
            do {
                expected = current;
                current = _InterlockedCompareExchange(&uiFlags, expected + 0x1000, expected);
            } while (current != expected);
        }
        __forceinline void DecRef() {
            long current = uiFlags, expected, next;
            do {
                expected = current;
                next = expected - 0x1000;
                current = _InterlockedCompareExchange(&uiFlags, next, expected);
            } while (current != expected);
            if (!(next & 0xfffff000)) delete this;
        }
    };
    typedef unsigned __int64 FilePosition;
    class Stream : public StreamBase {
    public:
        virtual void DoClone(BSTSmartPointer<Stream>&) const;
        virtual ErrorCode DoRead(void*, FilePosition, FilePosition&) const;
        virtual ErrorCode DoReadAt(void*, FilePosition, FilePosition, FilePosition&) const;
        ErrorCode ReadAt(void* buffer, FilePosition size, FilePosition pos, FilePosition& read) const {
            return (uiFlags & 1) ? kUnsupported : DoReadAt(buffer, size, pos, read);
        }
    };
}
extern void* ourMalloc(size_t);
extern void ourFree(void*);
extern unsigned BSStaticTriShapeDB_ExtC_uiExt, CExtC_uiExt;
namespace BSStaticTriShapeDB {
    using BSResource::Stream;
    typedef BSTSmartPointer<Stream> StreamPtr;
    typedef BSResource::FilePosition FilePosition;
    struct CsgPageEntry { unsigned offset, size; };
    class CsgStream : public Stream {
    public:
        char CacheProt[40];
        unsigned EntryCount, TableSize;
        char* pMemoryRoot;
        char PageCache[64];
        StreamPtr Source;
        CsgPageEntry* pEntries;
        FilePosition CurrentOffset;
        CsgStream(const StreamPtr&, CsgPageEntry*&&, unsigned);
    };
    struct PsgHeader { unsigned signature, count; };
    struct CsgHeader { unsigned signature, count, pageCount; };
    struct PsgRegistrationCaptures {
        FilePosition& pos;
        FilePosition& read;
        const StreamPtr& stream;
        const BSResource::ID& id;
    };
    // Both calls pass the captured state as the first argument of the registration operator.
    extern void BSStaticTriShapeDB_lambda_d4be7055_operator_call(const PsgRegistrationCaptures*, unsigned, unsigned, const StreamPtr&);

// src: PC_PDB_2019 0x141c83970
void RegisterID(const BSResource::ID& aID, const StreamPtr& aStream) {
    if (aStream->Open() != BSResource::kNone) return;
    FilePosition pos = 0, read = 0;
    PsgRegistrationCaptures registerPsgEntries = {pos, read, aStream, aID};
    if (aID.uiExt == BSStaticTriShapeDB_ExtC_uiExt) {
        PsgHeader hdr;
        if (aStream->ReadAt(&hdr, sizeof(hdr), pos, read) == BSResource::kNone && hdr.signature == 'gspb') {
            pos += read;
            BSStaticTriShapeDB_lambda_d4be7055_operator_call(&registerPsgEntries, hdr.count, sizeof(hdr) + 20 * hdr.count, aStream);
        }
    } else if (aID.uiExt == CExtC_uiExt) {
        CsgHeader hdr;
        if (aStream->ReadAt(&hdr, sizeof(hdr), pos, read) != BSResource::kNone || hdr.signature != 'gscb') return;
        pos += read;
        CsgPageEntry* pentries;
        CsgPageEntry* pageData = static_cast<CsgPageEntry*>(ourMalloc(sizeof(CsgPageEntry) * hdr.pageCount));
        Stream* stream = aStream.pPtr;
        FilePosition tableSize = sizeof(CsgPageEntry) * hdr.pageCount;
        BSResource::ErrorCode status;
        CsgPageEntry* cleanup;
        // Q14: Bind the page table and its cleanup pointer in each arm of the access check.
        if (!(stream->uiFlags & 1)) {
            cleanup = pentries = pageData;
            status = stream->DoReadAt(pentries, tableSize, pos, read);
        } else {
            cleanup = pentries = pageData;
            status = BSResource::kUnsupported;
        }
        if (status != BSResource::kNone) {
            ourFree(cleanup);
            return;
        }
        pos += read;
        Stream* source = new CsgStream(aStream, std::move(pentries), hdr.pageCount);
        StreamPtr csgSource = {source};
        if (source) source->IncRef();
        BSStaticTriShapeDB_lambda_d4be7055_operator_call(&registerPsgEntries, hdr.count, 0, csgSource);
        if (source) source->DecRef();
    }
}
}
}   // namespace ns_BSStaticTriShapeDB_RegisterID

// @f4 0x141c83d00  bsmain/BSStaticTriShapeDB.cpp:712
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BSStaticTriShapeDB_lambda_d4be7055_operator_call {
// src: PC_PDB_2019 0x141c83d00
#define BSFIXEDSTRING_SPECIAL_MEMBERS

template <class T>
class BSTEventSource
{
public:
    void Notify(const T& arEvent);
};

namespace BSResource
{
    enum ErrorCode { kNone = 0 };

    struct FileID
    {
        FileID() : uiFile(0), uiExt(0) {}
        FileID(unsigned int auiFile, unsigned int auiExt);

        unsigned int uiFile;
        unsigned int uiExt;
    };

    struct ID : FileID
    {
        ID() : uiDir(0) {}
        ID(unsigned int auiDir, unsigned int auiFile, unsigned int auiExt)
            : FileID(auiFile, auiExt), uiDir(auiDir) {}

        unsigned int uiDir;
    };

    class StreamBase
    {
    public:
        virtual void* DeleteThis(unsigned int auiFlags);

        void IncRef()
        {
            long observed = uiFlags;
            long previous;
            do {
                previous = observed;
                observed = _InterlockedCompareExchange(&uiFlags, previous + 0x1000, previous);
            } while (observed != previous);
        }

        unsigned int DecRef()
        {
            unsigned int uiExpected = uiFlags;
            unsigned int uiOld;
            unsigned int uiNew;
            do {
                uiOld = uiExpected;
                uiNew = uiOld - 0x1000;
                uiExpected = _InterlockedCompareExchange(&uiFlags, uiNew, uiOld);
            } while (uiExpected != uiOld);
            return uiNew & 0xFFFFF000;
        }

        unsigned int uiTotalSize;
        unsigned int uiFlags;
    };

    class Stream : public StreamBase
    {
    public:
        virtual void UnknownVirtual08();
        virtual void UnknownVirtual10();
        virtual void UnknownVirtual18();
        virtual void UnknownVirtual20();
        virtual void UnknownVirtual28();
        virtual void UnknownVirtual30();
        virtual ErrorCode DoReadAt(void* apBuffer, uint64_t auiBytes, uint64_t auiPos, uint64_t& auiRead) const;
        virtual void UnknownVirtual40();
        virtual void UnknownVirtual48();
        virtual void UnknownVirtual50();
        virtual void UnknownVirtual58();
        virtual void UnknownVirtual60();
        virtual void UnknownVirtual68();
        virtual void UnknownVirtual70();
        virtual void DoGetName(BSFixedString& arName) const;

        ErrorCode ReadAt(void* apBuffer, uint64_t auiBytes, uint64_t auiPos, uint64_t& auiRead) const
        {
            if (uiFlags & 1)
                return static_cast<ErrorCode>(8);
            return DoReadAt(apBuffer, auiBytes, auiPos, auiRead);
        }
    };
}

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr) { apPtr->IncRef(); }
    static void Release(T* apPtr)
    {
        if (apPtr->DecRef() == 0)
            apPtr->DeleteThis(1);
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(nullptr) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (pPtr)
            RefManager<T>::Acquire(pPtr);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager<T>::Release(pPtr);
    }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

namespace BSStaticTriShapeDB
{
    struct PSGRegisteredEvent
    {
        PSGRegisteredEvent(const BSTSmartPointer<BSResource::Stream>& aStream, const char* apName)
            : spStream(aStream), pName(apName) {}

        BSTSmartPointer<BSResource::Stream> spStream;
        const char* pName;
    };
}

namespace BSBTreeFile
{
    template <class E, class K, int PAGE_SIZE>
    struct PGFSEDL
    {
        typedef E EntryType;
        typedef K KeyType;
    };

    template <class Pager, class Traits, int DEPTH>
    class BPTree
    {
    public:
        struct Cursor
        {
            struct Level
            {
                uint64_t uiPage;
                void* pNode;
            };

            Cursor()
            {
                for (int i = 0; i < DEPTH; ++i) {
                    kPath[i].uiPage = 0;
                    kPath[i].pNode = nullptr;
                }
                uiDepth = 0;
                memset(uiIndex, 0, sizeof(uiIndex));
            }

            Level kPath[DEPTH];
            unsigned int uiIndex[DEPTH];
            unsigned int uiDepth;
        };

        // Q14: In-header BPTree template definitions in BSBTreeFile.h show the compiler that cursor and entry references do not escape to globals.
        __declspec(noalias) bool CursorGoto(Cursor& arCursor, const typename Traits::KeyType& arKey) const;
        __declspec(noalias) bool CursorInsertAt(Cursor& arCursor, const typename Traits::EntryType& arEntry,
                                                typename Traits::EntryType& arReplaced, bool abFound);

        Pager* pPager;
        uint64_t uiRoot;
        uint64_t uiPageCount;
        uint64_t uiHeight;
    };
}

namespace BSStaticTriShapeDB
{
    class Manager;
}

extern unsigned int BSStaticTriShapeDB_ExtC_uiExt;
extern BSStaticTriShapeDB::Manager* BSTSingletonSDMBase_pinstanceS_BSStaticTriShapeDB_Manager;

namespace BSStaticTriShapeDB
{
    class Index
    {
    public:
        class Pager;

        struct Entry
        {
            Entry() : NameID(), pStream() {}
            Entry(const BSResource::ID& aID, unsigned int auiBaseOffset, const BSTSmartPointer<BSResource::Stream>& aStream,
                  uint64_t auiVertexDesc, unsigned int auiVertexCount, unsigned int auiIndexCount)
                : NameID(aID), BaseOffset(auiBaseOffset), pStream(aStream),
                  VertexDesc(auiVertexDesc), VertexCount(auiVertexCount), IndexCount(auiIndexCount) {}

            BSResource::ID NameID;
            unsigned int BaseOffset;
            BSTSmartPointer<BSResource::Stream> pStream;
            uint64_t VertexDesc;
            unsigned int VertexCount;
            unsigned int IndexCount;
        };

        typedef BSBTreeFile::BPTree<Pager, BSBTreeFile::PGFSEDL<Entry, BSResource::ID, 4096>, 3> Tree;

        struct CursorWithEntry : Tree::Cursor
        {
            Entry E;
        };

        Tree kTree;
        BSReadWriteLock kLock;
    };

    class Manager : public BSTSingletonSDM<Manager, BSTSingletonSDMOpStaticBuffer>
    {
    public:
        virtual ~Manager();

        Index kIndex;
        BSTEventSource<PSGRegisteredEvent> kRegisteredEvents;
    };

    class Writer : public Index::CursorWithEntry
    {
    public:
        Writer() : pIndex(&BSTSingletonSDMBase_pinstanceS_BSStaticTriShapeDB_Manager->kIndex)
        {
            pIndex->kLock.LockForWrite();
        }
        ~Writer()
        {
            if (uiDepth != 0) {
                unsigned int i = uiDepth - 1;
                do {
                    kPath[i].pNode = nullptr;
                    uiIndex[i] = 0;
                } while (i-- != 0);
                uiDepth = 0;
            }
            pIndex->kLock.UnlockWrite();
        }

        Index* pIndex;
    };

    struct PsgEntry
    {
        unsigned int uiNameHash;
        unsigned int uiVertexDescLow;
        unsigned int uiVertexDescHigh;
        unsigned int uiVertexCount;
        unsigned int uiIndexCount;
    };
}

// src: PC_PDB_2019 0x141c83d00
struct lambda_d4be7055fa439260259132f8bd5d18e8
{
    uint64_t& pos;
    uint64_t& read;
    const BSTSmartPointer<BSResource::Stream>& aStream;
    const BSResource::ID& aID;

    void operator()(unsigned int aEntryCount, unsigned int aBaseOffset,
                    const BSTSmartPointer<BSResource::Stream>& aSource) const;
};

void lambda_d4be7055fa439260259132f8bd5d18e8::operator()(unsigned int aEntryCount, unsigned int aBaseOffset,
                                                         const BSTSmartPointer<BSResource::Stream>& aSource) const
{
    using namespace BSStaticTriShapeDB;

    Writer wrtr;

    unsigned int uiBatch = aEntryCount > 0x4000 ? 0x4000 : aEntryCount;
    MemoryManager::AutoScrapBuffer b(static_cast<uint64_t>(uiBatch) * sizeof(PsgEntry), 8);
    unsigned int uiRemaining = aEntryCount;
    unsigned int uiCount = uiRemaining < uiBatch ? uiRemaining : uiBatch;

    while (uiRemaining != 0) {
        if (aStream->ReadAt(b.pPtr, static_cast<uint64_t>(uiCount) * sizeof(PsgEntry), pos, read) == BSResource::kNone) {
            const PsgEntry* precord = static_cast<const PsgEntry*>(b.pPtr);
            for (unsigned int i = 0; i < uiCount; ++i, ++precord) {
                uint64_t uiVertexDesc = (static_cast<uint64_t>(precord->uiVertexDescHigh) << 32) | precord->uiVertexDescLow;
                Index::Entry entry(BSResource::ID(aID.uiFile, precord->uiNameHash, BSStaticTriShapeDB_ExtC_uiExt), aBaseOffset, aSource,
                                   uiVertexDesc, precord->uiVertexCount, precord->uiIndexCount);
                Index::Tree* ptree = &wrtr.pIndex->kTree;
                ptree->CursorInsertAt(wrtr, entry, wrtr.E, ptree->CursorGoto(wrtr, entry.NameID));
            }
        }
        pos += read;
        uiRemaining -= uiCount;
        uiCount = uiRemaining < uiBatch ? uiRemaining : uiBatch;
    }

    Manager* pmanager = BSTSingletonSDMBase_pinstanceS_BSStaticTriShapeDB_Manager;
    BSFixedString name;
    aSource->DoGetName(name);
    pmanager->kRegisteredEvents.Notify(PSGRegisteredEvent(aSource, name.QString()));
}
}   // namespace ns_BSStaticTriShapeDB_lambda_d4be7055_operator_call
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x141c86c80  bsmain/BSStaticTriShapeDB.cpp:508
namespace ns_BSStaticTriShapeDB_CsgStream_ctor {
extern char MemoryManager_Instance_cbuffer[];          // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// Heap allocation through the engine's memory manager.
inline void* MemoryAllocate(size_t size)
{
    return MemoryManager::GetSingleton().Allocate(size, 0, false);
}

// src: PC_PDB_2019 (class name)
class BSCriticalSection {
public:
    BSCriticalSection() { InitializeCriticalSection(&criticalSection); }

    CRITICAL_SECTION criticalSection;
};

namespace BSResource {
    // src: RTTI. The reference count lives in the upper bits of flags, in steps of 0x1000.
    class StreamBase {
    public:
        explicit StreamBase(unsigned int size) : totalSize(size), flags(0) {}
        virtual ~StreamBase();

        void IncRef()
        {
            unsigned int current = flags;
            unsigned int expected;
            do {
                expected = current;
                current = _InterlockedCompareExchange(&flags, expected + 0x1000, expected);
            } while (current != expected);
        }

        unsigned int totalSize;
        unsigned int flags;
    };

    // src: RTTI
    class Stream : public StreamBase {
    public:
        explicit Stream(unsigned int size) : StreamBase(size) {}
    };
}

struct BSTSmartPointerIntrusiveRefCount;

// Intrusive smart pointer.  src: PC_PDB_2019
template <class T, class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        if (other.pPtr) {
            other.pPtr->IncRef();
        }
    }

    T* pPtr;
};

namespace BSBTreeFile {
    // src: PC_PDB_2019 (struct name; 24 bytes)
    struct PageInfo {
        uint8_t storage[24];
    };

    // src: PC_PDB_2019 (class name)
    class PageInfoTable {
    public:
        PageInfoTable(PageInfo** apTable, unsigned int aTableSize, PageInfo* apInfos, unsigned int aInfoCount);
        static unsigned int QRequiredTableSize(unsigned int aInfoCount);

        uint8_t storage[0x30];
    };

    // Fixed set of 64 KiB pages and their lookup table.  src: PC_PDB_2019 (class name)
    template <unsigned int Ways>
    class PageCache {
    public:
        PageCache(char* apPages, unsigned int aPageCount, PageInfo** apTable, unsigned int aTableSize, PageInfo* apInfos) :
            Table(apTable, aTableSize, apInfos, aPageCount), pPages(apPages), PageCount(aPageCount)
        {
        }

        PageInfoTable Table;
        char* pPages;
        unsigned int PageCount;
    };
}

namespace BSStaticTriShapeDB {
    // src: PC_PDB_2019
    struct CsgPageEntry {
        unsigned int CompressedSize;
        unsigned int FileOffset;
    };

    // src: PC_PDB_2019
    class CsgStream : public BSResource::Stream {
    public:
        enum {
            kPageSize = 0x10000,
            kMaxCachedPages = 256,
        };

        CsgStream(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& aSource,
                  CsgPageEntry*&& apEntries, unsigned int aEntryCount);
        virtual ~CsgStream();

        static unsigned int CachedPages(unsigned int aEntryCount)
        {
            return aEntryCount < kMaxCachedPages ? aEntryCount : kMaxCachedPages;
        }

        static unsigned int StreamSize(const CsgPageEntry* apEntries, unsigned int aEntryCount)
        {
            const CsgPageEntry& last = apEntries[aEntryCount - 1];
            return last.FileOffset - apEntries[0].FileOffset + last.CompressedSize;
        }

        BSCriticalSection CacheProt;
        const unsigned int EntryCount;
        const unsigned int TableSize;
        char* pMemoryRoot;
        BSBTreeFile::PageCache<16> PageCache;
        BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> Source;
        CsgPageEntry* pEntries;
        uint64_t CurrentOffset;
    };
}

// src: PC_PDB_2019 0x141c86c80
BSStaticTriShapeDB::CsgStream::CsgStream(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& aSource,
                                         CsgPageEntry*&& apEntries, unsigned int aEntryCount) :
    BSResource::Stream(StreamSize(apEntries, aEntryCount)),
    EntryCount(aEntryCount),
    TableSize(BSBTreeFile::PageInfoTable::QRequiredTableSize(CachedPages(aEntryCount))),
    // One block: the cached pages, then the page table, then one PageInfo per page.
    pMemoryRoot(static_cast<char*>(MemoryAllocate((CachedPages(aEntryCount) << 16) +
                                                  CachedPages(aEntryCount) * sizeof(BSBTreeFile::PageInfo) +
                                                  TableSize * sizeof(BSBTreeFile::PageInfo*)))),
    PageCache(pMemoryRoot, CachedPages(aEntryCount),
              reinterpret_cast<BSBTreeFile::PageInfo**>(pMemoryRoot + (CachedPages(aEntryCount) << 16)), TableSize,
              reinterpret_cast<BSBTreeFile::PageInfo*>(pMemoryRoot + (CachedPages(aEntryCount) << 16) +
                                                       TableSize * sizeof(BSBTreeFile::PageInfo*))),
    Source(aSource),
    pEntries(apEntries),
    CurrentOffset(0)
{
    apEntries = nullptr;
}
}   // namespace ns_BSStaticTriShapeDB_CsgStream_ctor

// @f4 0x141c87b40  bsmain/BSQueuedResourceCollection.h:117
namespace ns_BSQueuedResourceCollection_HandleEntry_dtor_BSStaticTriShapeDB {

namespace BSStaticTriShapeDB {
    struct CpuBuffer;
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase;

    template <class T, class A> class Entry {};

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

    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        ~RHandleType();
    };
}

typedef BSResource::EntryDB<BSStaticTriShapeDB::DBTraits> TriShapeDB;
typedef BSResource::Entry<BSStaticTriShapeDB::CpuBuffer*, BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits, TriShapeDB>::CArgs> CpuBufferEntry;

namespace BSResource {
    template <> class EntryDB<BSStaticTriShapeDB::DBTraits> {
    public:
        uint8_t unk000[0x240700];
        EntryQueue<CpuBufferEntry> aQueues[512];
        uint32_t uiQueueIndex;
    };
}

extern "C" TriShapeDB* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

template <>
inline BSResource::RHandleType<CpuBufferEntry, TriShapeDB>::~RHandleType() {
    CpuBufferEntry* pEntry = this->pEntry;
    if (pEntry) {
        TriShapeDB* pDB = BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction((BSResource::EntryBase*)pEntry)) {
            // The ring slot before the current one; kept as add/and like the shipped code.
            const uint64_t& ruiPrev = pDB->uiQueueIndex + 511;
            pDB->aQueues[ruiPrev & 511].Push(pEntry);
        }
    }
}

template <class DB, int N> class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        BSResource::RHandleType<CpuBufferEntry, DB> Handle;
        BSFixedString Name;
        uint32_t NextBusy;
        ~HandleEntry();
    };
};

// src: PC_PDB_2019 0x141c87b40
template <>
BSQueuedResourceCollection<TriShapeDB, 2>::HandleEntry::~HandleEntry() {
}
}   // namespace ns_BSQueuedResourceCollection_HandleEntry_dtor_BSStaticTriShapeDB

// @f4 0x141c88940  bsmain/BSQueuedResourceCollection.h:150
namespace ns_BSQueuedResourceCollection_Add_BSStaticTriShapeDB {

namespace BSStaticTriShapeDB
{
    struct DBTraits;
    struct CpuBuffer;
}

namespace BSResource
{
    // Common base of the entries a resource database hands out. // src: PC_PDB_2019
    struct EntryBase
    {
    };

    // Helpers shared by every resource database. // src: PC_PDB_2019
    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    // Per-database traits; CArgs carries the request arguments into the entry. // src: PC_PDB_2019
    template <class T_DBTraits, class T_EntryDB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    // One loaded resource of type T. // src: PC_PDB_2019
    template <class T, class T_CArgs>
    class Entry : public EntryBase
    {
    };

    // A locked queue of entries. // src: PC_PDB_2019
    template <class T_Entry>
    class EntryQueue
    {
    public:
        void Push(T_Entry* apEntry);

        // Field names reasoned: a lock word, then the head and the tail link of the list.
        uint32_t uiLock;
        T_Entry* pHead;
        T_Entry** ppTail;
    };

    // N rotating queues; an entry pushed with offset k lands k buckets after the current one.
    // src: PC_PDB_2019 (EntryBucketQueue<T,N>::Push)
    template <class T_Entry, uint32_t N>
    class EntryBucketQueue
    {
    public:
        void Push(T_Entry* apEntry, uint32_t auiOffset)
        {
            unsigned __int64 uiBucket = auiOffset + uiCurrentBucket;
            Buckets[uiBucket % N].Push(apEntry);
        }

        EntryQueue<T_Entry> Buckets[N];
        volatile uint32_t uiCurrentBucket;
    };

    template <class T_DBTraits>
    class EntryDB;

    template <class T_Entry, class T_EntryDB>
    class RHandleType;

    typedef Entry<BSStaticTriShapeDB::CpuBuffer*, EntryDBTraits<BSStaticTriShapeDB::DBTraits, EntryDB<BSStaticTriShapeDB::DBTraits> >::CArgs> TriShapeEntry;

    // State shared by the databases of one entry type. // src: PC_PDB_2019
    template <class T_Traits>
    struct EntryDBBase : public EntryDBBaseUtil
    {
        // An entry whose last handle went away waits a full turn of the release queue.
        void Release(TriShapeEntry* apEntry)
        {
            if (ReleaseEntryAction(apEntry))
            {
                ReleaseQueue.Push(apEntry, 511);
            }
        }

        uint8_t pad0[0x240600];
        EntryBucketQueue<TriShapeEntry, 512> ReleaseQueue;
    };

    // src: RTTI (the first base of EntryDB)
    class IEntryDB
    {
    public:
        uint8_t pad0[0x100];
    };

    // A resource database. // src: PC_PDB_2019
    template <class T_DBTraits>
    class EntryDB : public IEntryDB, public EntryDBBase<EntryDBTraits<T_DBTraits, EntryDB<T_DBTraits> > >
    {
    public:
        typedef RHandleType<TriShapeEntry, EntryDB> HandleType;

        static EntryDB* QInstance();
    };
}

// BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>::pinstanceS
extern BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

namespace BSResource
{
    template <class T_DBTraits>
    EntryDB<T_DBTraits>* EntryDB<T_DBTraits>::QInstance()
    {
        return BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
    }

    // Handle that keeps an entry of a resource database alive. // src: PC_PDB_2019
    template <class T_Entry, class T_EntryDB>
    class RHandleType
    {
    public:
        RHandleType(RHandleType&& amOther) : pEntry(amOther.pEntry) { amOther.pEntry = 0; }
        ~RHandleType()
        {
            Release(pEntry);
        }

        T_Entry* pEntry;

    private:
        static void Release(T_Entry* apEntry)
        {
            if (apEntry)
            {
                T_EntryDB::QInstance()->Release(apEntry);
            }
        }
    };
}

// The small-buffer allocator: a 31-bit capacity, a flag for the in-place buffer, then the buffer.  src: PC_PDB_2019 (names)
class BSTSmallArrayHeapAllocatorCore {
public:
    void* QBuffer() { if (uiUsingInternalBuffer) return &pBuffer; return pBuffer; }

    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    void* pBuffer;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }

    union {
        BSTSmallArrayHeapAllocatorCore Core;
        char cStorage[N + sizeof(uint64_t)];
    } ExtendedBuffer;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int Add(T&& amItem);
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::QBuffer())[auiIndex]; }
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// src: RTTI (QueuedFile, IEntryDB::PostFlushNotify bases)
class BSQueuedResourceCollectionBase
{
public:
    uint8_t pad0[0x78];
    uint32_t uiBusyCount;   // name reasoned
    uint8_t pad7C[0xC];
};

// src: PC_PDB_2019 (layout: HandlesA 0x88, BusyList 0xC8 for N=2, 0xB0 for N=1)
template <class T_EntryDB, unsigned int N>
class BSQueuedResourceCollection : public BSQueuedResourceCollectionBase
{
public:
    typedef typename T_EntryDB::HandleType HandleType;

    struct HandleEntry
    {
        HandleEntry(HandleType&& amHandle, BSFixedString&& amName)
            : Handle(static_cast<HandleType&&>(amHandle)), Name(static_cast<BSFixedString&&>(amName)), uiNextBusy((unsigned int)-1)
        {
        }

        HandleType Handle;
        BSFixedString Name;
        unsigned int uiNextBusy;
    };

    void Add(HandleType&& amHandle, bool abBusy, BSFixedString&& amName);

    BSTSmallArray<HandleEntry, N> HandlesA;
    unsigned int BusyList;
};

// src: PC_PDB_2019 0x141c88940
template <class T_EntryDB, unsigned int N>
void BSQueuedResourceCollection<T_EntryDB, N>::Add(HandleType&& amHandle, bool abBusy, BSFixedString&& amName)
{
    if (amHandle.pEntry)
    {
        unsigned int uiIndex = HandlesA.Add(HandleEntry(static_cast<HandleType&&>(amHandle), static_cast<BSFixedString&&>(amName)));
        if (abBusy)
        {
            ++uiBusyCount;
            HandlesA[uiIndex].uiNextBusy = BusyList;
            BusyList = uiIndex;
        }
    }
}

typedef BSQueuedResourceCollection<BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>, 2> TriShapeCollection;
template void TriShapeCollection::Add(TriShapeCollection::HandleType&&, bool, BSFixedString&&);
}   // namespace ns_BSQueuedResourceCollection_Add_BSStaticTriShapeDB

// @f4 0x141c88ce0  bssystem/BSTBTreeFile.h:1894
namespace ns_BSBTreeFile_PGFSEDL_BalancedInsert_BSStaticTriShapeDB {
// src: PC_PDB_2019 0x141c88ce0
template<class T>
struct BSTSmartPointerIntrusiveRefCount;

template<class T, template<class> class RefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

namespace BSResource {
class Stream;

struct FileID {
    unsigned int uiFile;
    unsigned int uiExt;

    FileID& operator=(const FileID& arOther) {
        unsigned __int64 uiPacked = (static_cast<unsigned __int64>(arOther.uiExt) << 32) | arOther.uiFile;
        uiFile = static_cast<unsigned int>(uiPacked);
        uiExt = static_cast<unsigned int>(uiPacked >> 32);
        return *this;
    }
};

struct ID : FileID {
    unsigned int uiDir;

    ID& operator=(const ID& arOther) {
        uiDir = arOther.uiDir;
        FileID::operator=(arOther);
        return *this;
    }
};
}

namespace BSStaticTriShapeDB {
class Index {
public:
    struct Entry {
        BSResource::ID NameID;
        unsigned int BaseOffset;
        BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> Stream;
        unsigned __int64 VertexDesc;
        unsigned int VertexCount;
        unsigned int IndexCount;

        Entry(const Entry& arOther);
    };
};
}

namespace BSBTreeFile {
template<class Key, int PageSize>
struct PageBasics {
    struct InteriorNode {
        enum {
            eMaxKeys = (PageSize - sizeof(unsigned int) - sizeof(unsigned __int64)) /
                       (sizeof(Key) + sizeof(unsigned __int64))
        };
        Key KeyA[eMaxKeys];
        unsigned __int64 uiPageIndexA[eMaxKeys + 1];
    };

    static unsigned int* QFlagsAddr(void* apPage) {
        return static_cast<unsigned int*>(apPage) + PageSize / sizeof(unsigned int) - 1;
    }

    static const unsigned int* QFlagsAddr(const void* apPage) {
        return static_cast<const unsigned int*>(apPage) + PageSize / sizeof(unsigned int) - 1;
    }
};

template<class Entry, class Key, int PageSize>
struct PGFSEDL : public PageBasics<Key, PageSize> {
    enum {
        eMaxEntries = ((PageSize - sizeof(unsigned int)) / sizeof(Entry)) & ~1u
    };

    struct LeafNode {
        Entry EntryA[eMaxEntries];
    };

    static unsigned int QActiveCount(const LeafNode* apNode) {
        return *PageBasics<Key, PageSize>::QFlagsAddr(apNode) & 0x7fffffffu;
    }

    static void SetActiveCount(LeafNode* apNode, unsigned int auiCount) {
        *PageBasics<Key, PageSize>::QFlagsAddr(apNode) = auiCount | 0x80000000u;
    }

    static void MoveToNode(LeafNode* __restrict apDest, unsigned int auiDestPos,
                           LeafNode* __restrict apSrc, unsigned int auiSourcePos,
                           unsigned int auiCount) {
        if (auiCount) {
            unsigned int uiBytes = auiCount * static_cast<unsigned int>(sizeof(Entry));
            memcpy_s(&apDest->EntryA[auiDestPos], uiBytes, &apSrc->EntryA[auiSourcePos], uiBytes);
        }
    }

    static void MoveRight(LeafNode* apNode, unsigned int auiStart, unsigned int auiDest,
                          unsigned int auiCount) {
        const unsigned int uiDelta = auiDest - auiStart;
        if (uiDelta && auiCount) {
            unsigned int uiBytes = auiCount * static_cast<unsigned int>(sizeof(Entry));
            memmove_s(&apNode->EntryA[auiDest], uiBytes, &apNode->EntryA[auiStart], uiBytes);
        }
    }

    static void MoveLeft(LeafNode* apNode, unsigned int auiDest, unsigned int auiStart,
                         unsigned int auiCount) {
        const unsigned int uiDelta = auiStart - auiDest;
        if (uiDelta && auiCount) {
            unsigned int uiBytes = auiCount * static_cast<unsigned int>(sizeof(Entry));
            memmove_s(&apNode->EntryA[auiDest], uiBytes, &apNode->EntryA[auiStart], uiBytes);
        }
    }

    static void ShiftRight(LeafNode* apNode, unsigned int auiStart, unsigned int auiEnd) {
        const unsigned int uiCount = auiEnd - auiStart;
        if (uiCount) {
            unsigned int uiBytes = uiCount * static_cast<unsigned int>(sizeof(Entry));
            memmove_s(apNode->EntryA + auiStart + 1, uiBytes, apNode->EntryA + auiStart, uiBytes);
        }
    }

    static bool BalancedInsert(LeafNode* __restrict apLeft, LeafNode* __restrict apRight,
                               LeafNode* __restrict apNode, const Entry& arEntry,
                               unsigned int auiPos,
                               typename PageBasics<Key, PageSize>::InteriorNode* __restrict apParent,
                               unsigned int auiParentPos, unsigned int& aruiDirtyFlags);
};

// src: PC_PDB_2019 0x141c88ce0
template<>
bool PGFSEDL<BSStaticTriShapeDB::Index::Entry, BSResource::ID, 4096>::BalancedInsert(
    LeafNode* __restrict apLeft, LeafNode* __restrict apRight, LeafNode* __restrict apNode,
    const BSStaticTriShapeDB::Index::Entry& arEntry, unsigned int auiPos,
    PageBasics<BSResource::ID, 4096>::InteriorNode* __restrict apParent,
    unsigned int auiParentPos, unsigned int& aruiDirtyFlags) {
    unsigned int uiLeftCount = apLeft ? QActiveCount(apLeft) : eMaxEntries;
    unsigned int uiRightCount = apRight ? QActiveCount(apRight) : eMaxEntries;
    bool bResult = false;

    if (uiRightCount < eMaxEntries) {
        const unsigned int uiNewCount = (uiRightCount + eMaxEntries) / 2;
        const unsigned int uiMove = eMaxEntries - uiNewCount;
        MoveRight(apRight, 0, uiMove, uiRightCount);
        if (auiPos <= uiNewCount) {
            MoveToNode(apRight, 0, apNode, uiNewCount, uiMove);
            ShiftRight(apNode, auiPos, uiNewCount);
            new (&apNode->EntryA[auiPos]) BSStaticTriShapeDB::Index::Entry(arEntry);
        } else {
            const unsigned int uiRightPos = auiPos - uiNewCount;
            MoveToNode(apRight, 0, apNode, uiNewCount + 1, uiRightPos - 1);
            new (&apRight->EntryA[uiRightPos - 1]) BSStaticTriShapeDB::Index::Entry(arEntry);
            MoveToNode(apRight, uiRightPos, apNode, auiPos, eMaxEntries - auiPos);
        }
        SetActiveCount(apNode, uiNewCount + 1);
        SetActiveCount(apRight, uiRightCount + uiMove);
        apParent->KeyA[auiParentPos] = apNode->EntryA[uiNewCount].NameID;
        aruiDirtyFlags = 2;
        bResult = true;
    } else if (uiLeftCount < uiRightCount) {
        const unsigned int uiNewCount = (uiLeftCount + eMaxEntries) / 2;
        const unsigned int uiMove = eMaxEntries - uiNewCount;
        if (uiMove <= auiPos) {
            MoveToNode(apLeft, uiLeftCount, apNode, 0, uiMove);
            const unsigned int uiLeftKeep = auiPos - uiMove;
            MoveLeft(apNode, 0, uiMove, uiLeftKeep);
            new (apNode->EntryA + auiPos - uiMove) BSStaticTriShapeDB::Index::Entry(arEntry);
            MoveLeft(apNode, uiLeftKeep + 1, auiPos, eMaxEntries - auiPos);
        } else {
            MoveToNode(apLeft, uiLeftCount, apNode, 0, auiPos);
            unsigned int uiInsertPos = uiLeftCount + auiPos;
            unsigned int uiRem = uiMove - auiPos;
            new (&apLeft->EntryA[uiInsertPos]) BSStaticTriShapeDB::Index::Entry(arEntry);
            ++uiInsertPos;
            --uiRem;
            MoveToNode(apLeft, uiInsertPos, apNode, auiPos, uiRem);
            MoveLeft(apNode, 0, uiRem + auiPos, uiNewCount + 1);
        }
        SetActiveCount(apNode, uiNewCount + 1);
        SetActiveCount(apLeft, uiLeftCount + uiMove);
        apParent->KeyA[auiParentPos - 1] = apLeft->EntryA[uiLeftCount + uiMove - 1].NameID;
        aruiDirtyFlags = 1;
        bResult = true;
    } else {
        aruiDirtyFlags = 0;
    }
    return bResult;
}
}
}   // namespace ns_BSBTreeFile_PGFSEDL_BalancedInsert_BSStaticTriShapeDB

// @f4 0x141c89220  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSStaticTriShapeDB_48 {

namespace BSStaticTriShapeDB { struct DBTraits {}; struct CpuBuffer; }

namespace BSResource {
struct EntryBase { uint64_t unk00; };
struct EntryDBBaseUtil { static bool ReleaseEntryAction(EntryBase* apEntry); };
template <class T, class ArgsT> class Entry : public EntryBase { public: T data; };
template <class TraitsT> class EntryDB;
template <class TraitsT, class DBT> struct EntryDBTraits { struct CArgs {}; };
template <class EntryT> class EntryQueue { public: uint64_t unk00[3]; void Push(EntryT* apEntry); };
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
    __forceinline ~RHandleType();
};
typedef Entry<BSStaticTriShapeDB::CpuBuffer*, EntryDBTraits<BSStaticTriShapeDB::DBTraits, EntryDB<BSStaticTriShapeDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSStaticTriShapeDB::DBTraits> > TargetHandle;
template <>
class EntryDB<BSStaticTriShapeDB::DBTraits> {
public:
    uint8_t unk00[0x240700];
    EntryBucketQueue<TargetEntry, 512> ReleaseQueue;
};
}

extern "C" BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}
}

class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    uint32_t unk04;
    void Deallocate();
};
template <uint32_t N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    union {
        void* pHeap;
        uint8_t aLocal[N];
    };
    __forceinline void* GetData() {
        return bLocal ? aLocal : pHeap;
    }
};
template <class DBT, uint32_t N>
class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        BSResource::TargetHandle hEntry;
        BSFixedString kName;
        int32_t iNextBusy;
        uint32_t unk14;
    };
};
template <class T, class AllocT>
class BSTArray : public AllocT {
public:
    uint32_t uiSize;
    void Clear(bool abDeallocate);
};
typedef BSQueuedResourceCollection<BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>, 2>::HandleEntry TargetHE;

// src: PC_PDB_2019 0x141c89220
template <>
void BSTArray<TargetHE, BSTSmallArrayHeapAllocator<48> >::Clear(bool abFreeMemory) {
    if (GetData()) {
        uint32_t uiCount = uiSize;
        TargetHE* pData = static_cast<TargetHE*>(GetData());
        for (uint32_t i = 0; i < uiCount; ++i) {
            pData[i].~TargetHE();
        }
        if (abFreeMemory) {
            Deallocate();
        }
        uiSize = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSStaticTriShapeDB_48

// @f4 0x141c8a150  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BSStaticTriShapeDB {
namespace BSStaticTriShapeDB { struct DBTraits; }

namespace BSResource {
    struct EntryBase;
    template <class Traits> class EntryDB;
}
struct ReleaseQueue {
    unsigned __int64 lock;
    BSResource::EntryBase* head;
    BSResource::EntryBase** tail;
};
void BSResource_EntryQueue_Push_BSStaticTriShapeDB(ReleaseQueue* queue, BSResource::EntryBase* entry);
struct ReleaseState {
    unsigned char precedingState[0x240700];
    struct {
        ReleaseQueue Buckets[512];
        volatile unsigned int uiStep;
        void Push(BSResource::EntryBase* apEntry, unsigned int auiStepDelay) {
            auiStepDelay += uiStep;
            auiStepDelay &= 511;
            BSResource_EntryQueue_Push_BSStaticTriShapeDB(&Buckets[auiStepDelay], apEntry);
        }
    } ReleaseQueueData;
};
extern ReleaseState* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(BSResource::EntryBase* entry);

template <class DB, unsigned int Count>
class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        struct HandleType {
            BSResource::EntryBase* entry;
            ~HandleType() {
                if (entry) {
                    BSResource::EntryBase* released = entry;
                    ReleaseState* state = BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
                    if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(released))
                        state->ReleaseQueueData.Push(released, 511);
                }
            }
        } Handle;
        BSFixedString Name;
        unsigned int NextBusy;
    };
};

template <unsigned int Bytes>
class BSTSmallArrayHeapAllocator {
protected:
    unsigned int capacity;
    union {
        unsigned char local[Bytes];
        void* heap;
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

typedef BSQueuedResourceCollection<BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>, 2>::HandleEntry StaticTriShapeHandleEntry;

template <>
// src: PC_PDB_2019 0x141c8a150
void BSTArray<StaticTriShapeHandleEntry, BSTSmallArrayHeapAllocator<48> >::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    StaticTriShapeHandleEntry* items = static_cast<StaticTriShapeHandleEntry*>((capacity & 0x80000000u) ? static_cast<void*>(local) : heap);
    StaticTriShapeHandleEntry* item = items + aiStartIndex;
    if (aiCount) {
        size_t remaining = aiCount;
        do {
            item->~StaticTriShapeHandleEntry();
            ++item;
        } while (--remaining);
    }
}
}   // namespace ns_BSTArray_DestructItems_BSStaticTriShapeDB

// @f4 0x141c8a7c0  bsresource/BSResourceEntryDB.h:976
namespace ns_BSResource_EntryDBBase_EmptyLoadQueue_BSStaticTriShapeDB {
// src: PDB 1.10.155


struct BSStaticTriShapeDB { struct CpuBuffer; struct DBTraits {}; };

namespace BSResource {
struct EntryBase {};

template <class DBTraitsT>
class EntryDB {};

template <class DBTraitsT, class EntryDBT>
struct EntryDBTraits {
    struct CArgs {
        uint8_t unk00[0x18];
        BSFixedString name;
    };
};

template <class DataT, class ArgsT>
class Entry : public EntryBase {};

template <class EntryT, class EntryDBT>
class RHandleType {};

template <class HandleT, unsigned int N>
class Streamer {
public:
    typedef Entry<BSStaticTriShapeDB::CpuBuffer*, EntryDBTraits<BSStaticTriShapeDB::DBTraits, EntryDB<BSStaticTriShapeDB::DBTraits>>::CArgs> EntryT;
    typedef EntryDBTraits<BSStaticTriShapeDB::DBTraits, EntryDB<BSStaticTriShapeDB::DBTraits>>::CArgs ArgsT;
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
    typedef Entry<BSStaticTriShapeDB::CpuBuffer*, typename TraitsT::CArgs> EntryT;
    uint8_t unk00[0x100];
    Streamer<RHandleType<EntryT, EntryDB<BSStaticTriShapeDB::DBTraits>>, 16384> streamer;
    uint8_t unk101[2360832 - 0x101];
    EntryBucketQueue<EntryT, 512> loadQueue;

    void EmptyLoadQueue();
};
}

template <>
void BSResource::EntryDBBase<BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits, BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>>>::EmptyLoadQueue() {
    typedef EntryDBTraits<BSStaticTriShapeDB::DBTraits, EntryDB<BSStaticTriShapeDB::DBTraits>>::CArgs ArgsT;
    ArgsT cargs;
    while (EntryT* entry = streamer.PopBestRequest(cargs)) {
        if (EntryDBBaseUtil::TryFailEntryAction(entry) == EntryDBBaseUtil::kAction1) {
            loadQueue.Push(entry);
        }
    }
}
}   // namespace ns_BSResource_EntryDBBase_EmptyLoadQueue_BSStaticTriShapeDB

// @f4 0x141c8ac90  bssystem/BSTBTreeFile.h:1857
namespace ns_BSBTreeFile_PGFSEDL_InsertSplit_BSStaticTriShapeDB {
namespace BSResource {
struct FileID {
    uint32_t uiFile, uiExt;
    uint64_t GetFileID() const { return (uint64_t(uiExt) << 32) | uiFile; }
    void SetFileID(uint64_t value) { uiFile = uint32_t(value); uiExt = uint32_t(value >> 32); }
};
struct ID : FileID {
    uint32_t uiDir;
    void Set(const ID& id) { uiDir = id.uiDir; SetFileID(id.GetFileID()); }
};
}

namespace BSResource { class Stream; }
namespace BSStaticTriShapeDB { namespace Index {
struct Entry {
    BSResource::ID NameID;
    unsigned BaseOffset;
    BSResource::Stream* Stream;
    uint64_t VertexDesc;
    unsigned VertexCount, IndexCount;
    Entry(const Entry&);
};
} }

namespace BSBTreeFile {
template<class Entry, class Key, unsigned PageBytes>
struct PGFSEDL {
    enum { Half = (PageBytes - sizeof(uint32_t)) / sizeof(Entry) / 2 };
    struct LeafNode {
        Entry EntryA[2 * Half];
        void SetCount(unsigned count) {
            reinterpret_cast<uint32_t*>(this)[PageBytes / sizeof(uint32_t) - 1] = 0x80000000u | count;
        }
    };
    static void CopyEntries(Entry* dest, const Entry* src, unsigned count) {
        if (count) {
            unsigned bytes = count * unsigned(sizeof(Entry));
            memcpy_s(dest, bytes, src, bytes);
        }
    }
    static void InsertSplit(LeafNode* __restrict dest, LeafNode* __restrict src, const Entry& entry, unsigned pos, Key& split);
};

typedef BSStaticTriShapeDB::Index::Entry TriShapeEntry;
// src: PC_PDB_2019 0x141c8ac90
template<>
void PGFSEDL<TriShapeEntry, BSResource::ID, 4096>::InsertSplit(LeafNode* __restrict apDest, LeafNode* __restrict apSrc, const TriShapeEntry& arEntry, unsigned auiPos, BSResource::ID& arKeySplit)
{
    if (auiPos < Half) {
        CopyEntries(apDest->EntryA, apSrc->EntryA + Half, Half);
        const unsigned count = Half - auiPos;
        if (count) {
            size_t bytes = count * unsigned(sizeof(TriShapeEntry));
            TriShapeEntry* first = apSrc->EntryA + auiPos;
            memmove_s(first + 1, bytes, first, bytes);
        }
        new (apSrc->EntryA + auiPos) TriShapeEntry(arEntry);
        apSrc->SetCount(Half + 1);
        apDest->SetCount(Half);
        arKeySplit.Set(apSrc->EntryA[Half].NameID);
    } else {
        auiPos -= Half;
        CopyEntries(apDest->EntryA, apSrc->EntryA + Half, auiPos);
        new (apDest->EntryA + auiPos) TriShapeEntry(arEntry);
        const unsigned count = Half - auiPos;
        if (count) {
            size_t bytes = count * unsigned(sizeof(TriShapeEntry));
            const TriShapeEntry* first = apSrc->EntryA + (auiPos + Half);
            memcpy_s(apDest->EntryA + (auiPos + 1), bytes, first, bytes);
        }
        apSrc->SetCount(Half);
        apDest->SetCount(Half + 1);
        arKeySplit.Set(apSrc->EntryA[Half - 1].NameID);
    }
}
}
}   // namespace ns_BSBTreeFile_PGFSEDL_InsertSplit_BSStaticTriShapeDB

// @f4 0x141c8b5d0  bsresource/bsresourcestreamer.h:598
namespace ns_BSResource_Streamer_PopBestRequest_BSStaticTriShapeDB {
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
    uint64_t f0;
    uint32_t f8;
    uint32_t fc;
    uint32_t f10;
    uint8_t f14;
    BSFixedString str;
};

} // namespace BSResource

extern bool BSResource_Streamer_ConsumeToSchedule_BSStaticTriShapeDB(void* streamer, BSResource::StreamRequest** appDeadHead);
extern BSResource::StreamRequest* BSResource_Streamer_PruneHeadProcessed_BSStaticTriShapeDB(void* streamer, BSResource::StreamRequest** appDeadHead);
extern void* BSFixedString_operator_assign(void* dst, const void* src);
struct Node;
extern void UnlinkRBNode(Node* pReq);
extern void BSResource_Streamer_ReleaseRequestList_BSStaticTriShapeDB(void* streamer, BSResource::StreamRequest*& arpDeadHead);

inline BSResource::BSFixedString& BSResource::BSFixedString::operator=(const BSResource::BSFixedString& rhs) {
    BSFixedString_operator_assign(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer {
    uint8_t pad00[0x40000];
    StreamRequest aRequests[1];
    uint8_t padMid[0x1803c0];
    CArgs aArgs[16384];
    LightLock kLock;
    uint8_t padLock[0x8c];
    StreamRequest* pBestNode;
    StreamRequest* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry* PopBestRequest(CArgs* apArgs);
};

// Pops the highest-priority stream request from the streamer queue.
// src: PC_PDB_2019 0x141c8b5d0
Entry* Streamer::PopBestRequest(CArgs* arArgsResult) {
    Entry* pResult = 0;
    StreamRequest* pdead = 0;

    BSResource_Streamer_ConsumeToSchedule_BSStaticTriShapeDB(this, &pdead);
    do {
        {
            AutoLightLock guard(kLock);
            StreamRequest* pReq = BSResource_Streamer_PruneHeadProcessed_BSStaticTriShapeDB(this, &pdead);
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
                UnlinkRBNode(reinterpret_cast<Node*>(pReq));
                StreamRequest** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest* oldHead = pdead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pdead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && BSResource_Streamer_ConsumeToSchedule_BSStaticTriShapeDB(this, &pdead));

    BSResource_Streamer_ReleaseRequestList_BSStaticTriShapeDB(this, pdead);
    return pResult;
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_PopBestRequest_BSStaticTriShapeDB

// @f4 0x141c8b880  bsresource/bsresourcestreamer.h:626
namespace ns_BSResource_Streamer_PopRequestIfSameOrBetter_BSStaticTriShapeDB {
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
    uint64_t f0;
    uint32_t f8;
    uint32_t fc;
    uint32_t f10;
    uint8_t f14;
    BSFixedString str;
};

} // namespace BSResource

extern bool BSResource_Streamer_ConsumeToSchedule_BSStaticTriShapeDB(void* streamer, BSResource::StreamRequest** appDeadHead);
extern BSResource::StreamRequest* BSResource_Streamer_PruneHeadProcessed_BSStaticTriShapeDB(void* streamer, BSResource::StreamRequest** appDeadHead);
extern void* BSFixedString_operator_assign(void* dst, const void* src);
struct Node;
extern void UnlinkRBNode(Node* pReq);
extern void BSResource_Streamer_ReleaseRequestList_BSStaticTriShapeDB(void* streamer, BSResource::StreamRequest*& arpDeadHead);

inline BSResource::BSFixedString& BSResource::BSFixedString::operator=(const BSResource::BSFixedString& rhs) {
    BSFixedString_operator_assign(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer {
    uint8_t pad00[0x40000];
    StreamRequest aRequests[1];
    uint8_t padMid[0x1803c0];
    CArgs aArgs[16384];
    LightLock kLock;
    uint8_t padLock[0x8c];
    StreamRequest* pBestNode;
    StreamRequest* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry* PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs* apArgs);
};

// Pops the highest-priority stream request if its priority is at least as urgent as auiPriority.
// src: PC_PDB_2019 0x141c8b880
Entry* Streamer::PopRequestIfSameOrBetter(uint32_t aPriority, CArgs* arArgsResult) {
    Entry* pResult = 0;
    StreamRequest* pdead = 0;

    BSResource_Streamer_ConsumeToSchedule_BSStaticTriShapeDB(this, &pdead);
    do {
        {
            AutoLightLock guard(kLock);
            StreamRequest* pReq = BSResource_Streamer_PruneHeadProcessed_BSStaticTriShapeDB(this, &pdead);
            if (pReq && (uint32_t)(pReq->uiKey >> 32) <= aPriority) {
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
                UnlinkRBNode(reinterpret_cast<Node*>(pReq));
                StreamRequest** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest* oldHead = pdead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pdead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && BSResource_Streamer_ConsumeToSchedule_BSStaticTriShapeDB(this, &pdead));

    BSResource_Streamer_ReleaseRequestList_BSStaticTriShapeDB(this, pdead);
    return pResult;
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_PopRequestIfSameOrBetter_BSStaticTriShapeDB

// @f4 0x141c8c400  bsresource/bsresourcestreamer.h:460
namespace ns_BSResource_Streamer_Request_BSStaticTriShapeDB {

struct RingQueue;
void* RingQueuePop(RingQueue* apQueue);

namespace BSStaticTriShapeDB {
struct CpuBuffer;
struct DBTraits {
    struct ArgsType {
        uint64_t unk00;
        uint32_t unk08;
        uint32_t unk0c;
        uint32_t unk10;
        uint8_t unk14;
        __forceinline ArgsType(const ArgsType& a)
            : unk00(a.unk00), unk08(a.unk08), unk0c(a.unk0c), unk10(a.unk10), unk14(a.unk14) {}
    };
};
}

namespace BSResource {
struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};
struct EntryBase {
    ID NameID;
    uint32_t Ctrl;
    void* pStream;
};
template <class T, class ArgsT> class Entry : public EntryBase { public: T data; };
template <class TraitsT> class EntryDB {};
template <class TraitsT, class DBT>
struct EntryDBTraits {
    struct CArgs {
        typename TraitsT::ArgsType UserArgs;
        BSFixedString NameText;
    };
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
};
template <class HandleT, uint32_t M>
struct StreamerTraits {
    struct StreamRequestKey {
        uint64_t uiHigh;
        uint64_t uiLow;
    };
    struct StreamRequest {
        StreamRequestKey kKey;
        uint8_t unk10[0x20];
        uint64_t uiFlags;
        HandleT hEntry;
    };
};
typedef Entry<BSStaticTriShapeDB::CpuBuffer*, EntryDBTraits<BSStaticTriShapeDB::DBTraits, EntryDB<BSStaticTriShapeDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSStaticTriShapeDB::DBTraits> > TargetHandle;
typedef EntryDBTraits<BSStaticTriShapeDB::DBTraits, EntryDB<BSStaticTriShapeDB::DBTraits> >::CArgs TargetArgs;
}

namespace BSTLocklessQueue {
template <class T, uint32_t M, uint32_t Z>
class PtrMultiProdCons {
public:
    uint8_t unk00[0x40200];
    void Add(T* apItem);
};
}

namespace BSResource {
template <class HandleT, uint32_t M>
class Streamer {
public:
    typedef typename StreamerTraits<HandleT, M>::StreamRequest ReqT;
    uint8_t unk00[0x40000];
    ReqT aRequests[M];
    BSTLocklessQueue::PtrMultiProdCons<ReqT, M * 2, 0> kPendingQueue;
    BSTLocklessQueue::PtrMultiProdCons<ReqT, M * 2, 0> kFreeQueue;
    TargetArgs aArgs[M];
    uint8_t unk240400[0x80];
    volatile long uiSeq;

    bool Request(TargetEntry* apEntry, uint32_t auiPriority, const TargetArgs& arArgs);
};
}

// src: PC_PDB_2019 0x141c8c400
template <>
bool BSResource::Streamer<BSResource::TargetHandle, 16384>::Request(
    BSResource::TargetEntry* apEntry, uint32_t aPriority, const BSResource::TargetArgs& arArgs)
{
    typedef BSResource::StreamerTraits<BSResource::TargetHandle, 16384>::StreamRequest ReqT;
    ReqT* pReq = static_cast<ReqT*>(RingQueuePop(reinterpret_cast<RingQueue*>(&kFreeQueue)));
    if (!pReq) {
        return false;
    }
    uint32_t uiIdx = static_cast<uint32_t>(pReq - aRequests);
    new (&aArgs[uiIdx]) BSResource::TargetArgs(arArgs);
    uint32_t uiOrder = static_cast<uint32_t>(_InterlockedIncrement(&uiSeq));
    uint64_t uiId = (static_cast<uint64_t>(apEntry->NameID.uiDir) << 32) | apEntry->NameID.uiFile;
    pReq->hEntry.pEntry = apEntry;
    pReq->uiFlags = 0;
    pReq->kKey.uiHigh = (static_cast<uint64_t>(aPriority) << 32) | (uiId >> 32);
    pReq->kKey.uiLow = (uiId << 32) | uiOrder;
    kPendingQueue.Add(pReq);
    return true;
}
}   // namespace ns_BSResource_Streamer_Request_BSStaticTriShapeDB

// @f4 0x141c8d220  bssystem/BSTBTreeFile.h:1837
namespace ns_BSBTreeFile_PGFSEDL_TryInsertAt_BSStaticTriShapeDB {
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
    T* pointer;
};

namespace BSResource {
class Stream;
struct ID {
    uint32_t file;
    uint32_t ext;
    uint32_t dir;
};
}

namespace BSStaticTriShapeDB {
class Index {
public:
    struct Entry {
        Entry(const Entry& entry);

        BSResource::ID id;
        uint32_t flags;
        BSTSmartPointer<BSResource::Stream> stream;
        uint64_t offset;
        uint32_t dataSize;
        uint32_t unpackedSize;
    };
};
}

namespace BSBTreeFile {
template <class Entry, class Key, unsigned PageSize> struct PGFSEDL {
    enum { kLeafBit = 0x80000000u, kCapacity = (PageSize - sizeof(uint32_t)) / sizeof(Entry) };
    struct LeafNode {
        Entry* Entries() { return reinterpret_cast<Entry*>(this); }

        uint32_t& CountAndFlags() {
            return *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(this) + PageSize - sizeof(uint32_t));
        }
    };

    static bool TryInsertAt(LeafNode* leaf, const Entry& entry, uint32_t index);
};

typedef BSStaticTriShapeDB::Index::Entry TriShapeEntry;
typedef PGFSEDL<TriShapeEntry, BSResource::ID, 4096> TriShapePageFormat;
static_assert(sizeof(TriShapeEntry) == 0x28, "static tri-shape leaf entry stride");

// src: PC_PDB_2019 0x141c8d220
template <>
bool TriShapePageFormat::TryInsertAt(LeafNode* apNode, const TriShapeEntry& arEntry, uint32_t auiPos)
{
    const uint32_t count = apNode->CountAndFlags() & ~kLeafBit;
    if (count < kCapacity) {
        const uint32_t entriesToMove = count - auiPos;
        if (entriesToMove) {
            const uint32_t bytesToMove = entriesToMove * sizeof(TriShapeEntry);
            memmove_s(apNode->Entries() + auiPos + 1, bytesToMove, apNode->Entries() + auiPos, bytesToMove);
        }
        new (apNode->Entries() + auiPos) TriShapeEntry(arEntry);
        apNode->CountAndFlags() = (count + 1) | kLeafBit;
        return true;
    }
    return false;
}
}
}   // namespace ns_BSBTreeFile_PGFSEDL_TryInsertAt_BSStaticTriShapeDB
