// Functions of shared/tesforms/world/BGSCombinedCellGeometryDB in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPointer.h"
#include "BSTEventSink.h"
#include "BSTSingletonSDM.h"
#include "BSReadWriteLock.h"
#include "MemoryManager.h"
#include "BSNonReentrantSpinLock.h"
#include <intrin.h>
#include <string.h>
#include <new>
#include "BSTSingletonImplicit.h"
#include "NiRefObject.h"
#include "shared/IOTask.h"
#include "shared/QueuedFile.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BSTAtomicValue.h"
#include "types/TESObjectCELL.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/NiNode.h"
#include "types/BSFadeNode.h"
#include "types/BSGeometry.h"
#include "types/QueuedChildren.h"
#include "types/NiRTTI.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSTriShape.h"
#include "types/NiSwitchNode.h"
#include "types/NiTriStrips.h"

// @f4 0x14035c4d0  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:790
namespace ns_BGSCombinedCellGeometryDB_ModelDB_QueuedHandles_dtor {

namespace BSResource
{
class IEntryDB
{
public:
    class PostFlushNotify
    {
    public:
        virtual ~PostFlushNotify();
    };
};
}

struct HandleArrayAllocator
{
    uint8_t pad00[0x38];
};

extern void BSTArrayBase_dtor(BSTArrayBase& arBase);

struct HandleArray
{
    uint8_t pad00[0x38];
    BSTArrayBase base;

    void BSTArray_Clear_BGSCombinedCellGeometryDB(bool abFree);

    ~HandleArray()
    {
        BSTArray_Clear_BGSCombinedCellGeometryDB(true);
        BSTArrayBase_dtor(base);
    }
};

namespace BGSCombinedCellGeometryDB
{
namespace ModelDB
{

class QueuedHandles
    : public QueuedFile
    , public BSResource::IEntryDB::PostFlushNotify
{
public:
    uint8_t pad68[0x20];
    HandleArray Handles;

    virtual ~QueuedHandles();
};

// src: PC_PDB_2019 0x14035c4d0
QueuedHandles::~QueuedHandles()
{
}

}
}
}   // namespace ns_BGSCombinedCellGeometryDB_ModelDB_QueuedHandles_dtor

// @f4 0x14035d830  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:1686
namespace ns_BGSCombinedCellGeometryDB_RequestPreload {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern void *AllocateDefaultAlignedBytes(size_t);
class TESWorldSpace;
enum IO_TASK_PRIORITY {};

class BSAutoReadLock {
public:
  BSAutoReadLock(BSReadWriteLock &arLock) : pLock(&arLock) { pLock->LockForRead(); }
  ~BSAutoReadLock() {
    if (pLock)
      pLock->UnlockRead();
  }
  BSReadWriteLock *pLock;
};

namespace BSBTreeFile {
template <class KEY, unsigned int PAGE_SIZE> struct PageBasics {
  enum { LEAF = 0x80000000, MAX_KEYS = (PAGE_SIZE - 4) / (sizeof(KEY) + 8) };
  struct InteriorNode {
    KEY Keys[MAX_KEYS];
    unsigned __int64 Children[MAX_KEYS + 1];
    unsigned char reserved[PAGE_SIZE - 4 - MAX_KEYS * (sizeof(KEY) + 8) - 8];
    unsigned uiCount;
  };
};

template <class T, class KEY, unsigned int PAGE_SIZE> struct PGFSEDL : PageBasics<KEY, PAGE_SIZE> {
  enum { MAX_ENTRIES = (PAGE_SIZE - 4) / sizeof(T) };
  typedef KEY Key;
  struct LeafNode {
    T Entries[MAX_ENTRIES];
    unsigned char pad[PAGE_SIZE - 4 - MAX_ENTRIES * sizeof(T)];
    unsigned int uiCount;
    unsigned int Count() const { return uiCount & 0x7fffffff; }
  };
};

template <class PAGER, class IMPL, unsigned int MAX_DEPTH> class BPTree : public IMPL {
public:
  typedef typename IMPL::InteriorNode InteriorNode;
  typedef typename IMPL::LeafNode LeafNode;
  typedef typename IMPL::Key Key;
  struct PagePtr {
    PagePtr() : pPage(0), uiIndex(0) {}
    void *pPage;
    unsigned __int64 uiIndex;
  };
  struct Cursor {
    Cursor() : uiDepth(0) { memset(Positions, 0, sizeof(Positions)); }
    PagePtr Pages[MAX_DEPTH];
    unsigned int Positions[MAX_DEPTH];
    unsigned int uiDepth;
  };

  static InteriorNode *AsInterior(void *apPage) {
    InteriorNode *pNode = static_cast<InteriorNode *>(apPage);
    return (pNode->uiCount & IMPL::LEAF) ? 0 : pNode;
  }

  bool CursorValid(const Cursor &arCursor) const {
    bool bValid = false;
    if (arCursor.uiDepth == uiDepth)
      bValid = arCursor.Positions[uiDepth - 1] <
               static_cast<LeafNode *>(arCursor.Pages[uiDepth - 1].pPage)->Count();
    return bValid;
  }
  const Key &CursorEntry(const Cursor &arCursor) const {
    return static_cast<LeafNode *>(arCursor.Pages[uiDepth - 1].pPage)
        ->Entries[arCursor.Positions[uiDepth - 1]];
  }
  void CursorClear(Cursor &arCursor) const {
    if (arCursor.uiDepth) {
      ReleasePages(arCursor, arCursor.uiDepth);
      arCursor.uiDepth = 0;
    }
  }
  void ReleasePages(Cursor &arCursor, unsigned int depth) const {
    if (depth) {
      unsigned int i = depth - 1;
      do {
        arCursor.Pages[i].uiIndex = 0;
        arCursor.Positions[i] = 0;
      } while (i--);
    }
  }

  PAGER *pFPol;
  void *pRoot;
  unsigned __int64 uiRootPageIndex;
  unsigned int uiActive;
  unsigned int uiDepth;
};
} // namespace BSBTreeFile
class QueuedFile {
public:
  virtual ~QueuedFile();
  uint64_t iKey;
  QueuedFile *pLeft, *pRight, **ppRoot;
  uint64_t uiParentAndBlack;
  volatile long iRefCount;
  void IncRefCount() { _InterlockedIncrement(&iRefCount); }
  void DecRefCount() {
    const long count = _InterlockedDecrement(&iRefCount);
    if (!count)
      delete this;
  }
  unsigned char taskState[0x60 - 0x34];
  void QueueMe();
};
class IOSystemTask {
public:
  virtual ~IOSystemTask();
  volatile long iRefCount;
  void IncRefCount() { _InterlockedIncrement(&iRefCount); }
  void DecRefCount() {
    const long count = _InterlockedDecrement(&iRefCount);
    if (!count)
      delete this;
  }
};
class IOManager {
public:
  unsigned GetThreadID() const;
  void InstallSystemTask(IOSystemTask *);
};
extern IOManager *pIOManager_2;

namespace BSResource {
namespace Archive2 {
struct ClearRegistryEvent;
}
enum ErrorCode { kNotExist = 1, kUnsupported = 8 };
struct FileID {
  unsigned uiFile, uiExt;
  FileID(unsigned, unsigned);
};
struct ID : FileID {
  unsigned uiDir;
  ID(unsigned file, unsigned ext) : FileID(file, ext) {}
};
struct EntryBase;
struct EntryDBBaseUtil {
  static ErrorCode RequestUserCreateAction(EntryBase *);
  static bool ReleaseEntryAction(EntryBase *);
};
template <class Traits> class EntryDB;
template <class Traits, class DB> struct EntryDBTraits {
  struct CArgs {};
};
template <class Payload, class Args> class Entry;
template <class T, class DB> class RHandleType {
public:
  T *pEntry;
  RHandleType() : pEntry(0) {}
  ~RHandleType();
};
} // namespace BSResource
namespace BGSCombinedCellGeometryDB {
class Data;
struct DBTraits;
typedef BSResource::EntryDB<DBTraits> CellDB;
typedef BSResource::EntryDBTraits<DBTraits, CellDB>::CArgs CellArgs;
typedef BSResource::Entry<Data *, CellArgs> CellEntry;
typedef BSResource::RHandleType<CellEntry, CellDB> CellHandle;

class CDXInfoKey {
public:
  CDXInfoKey(unsigned int aFormID, int aiCellX, int aiCellY, bool abInterior)
      : HighBits((((((static_cast<unsigned __int64>(aFormID) << 12) |
                     (static_cast<unsigned __int64>(aiCellX) & 0xfff))
                        << 12 |
                    (static_cast<unsigned __int64>(aiCellY) & 0xfff))
                   << 1) |
                  static_cast<unsigned __int64>(abInterior))
                 << 7),
        LowBits(0) {}
  bool operator==(const CDXInfoKey &other) const {
    return (HighBits == other.HighBits) & (LowBits == other.LowBits);
  }
  bool operator>(const CDXInfoKey &other) const {
    return (HighBits > other.HighBits) | ((HighBits == other.HighBits) & (LowBits > other.LowBits));
  }
  bool operator<(const CDXInfoKey &other) const {
    return (HighBits < other.HighBits) | ((HighBits == other.HighBits) & (LowBits < other.LowBits));
  }
  unsigned __int64 HighBits;
  unsigned __int64 LowBits;
};

class LoadTask : public QueuedFile {
  unsigned char loadData[0x140 - 0x60];

public:
  void *operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
  LoadTask(CellHandle &&, unsigned, IO_TASK_PRIORITY);
};
class PreloadTask : public IOSystemTask {
  unsigned char requestStorage[0xe580 - 0x10];

public:
  void *operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
  PreloadTask();
  void AddRequest(const CDXInfoKey &, LoadTask *);
};
class CDX : public BSTEventSink<BSResource::Archive2::ClearRegistryEvent>,
            public BSTSingletonSDM<CDX, BSTSingletonSDMOpStaticBuffer> {
public:
  class Pager {};
  typedef BSBTreeFile::BPTree<Pager, BSBTreeFile::PGFSEDL<CDXInfoKey, CDXInfoKey, 4096>, 3> Tree;

  virtual ~CDX();
  bool BatchRequest(const CDXInfoKey &, IO_TASK_PRIORITY, LoadTask *);
  bool HasCell(const CDXInfoKey &arCellKey);
  BSReadWriteLock RWLock;
  Pager Pg;
  Tree Tr;
};

typedef CDX::Tree Tree;
typedef Tree::InteriorNode InteriorNode;
typedef Tree::LeafNode LeafNode;

// Search takes the leaf first and writes the insertion position through its third argument.
// @f4-second-body 0x1403704a0
bool BSBTreeFile_PGFSEDL_Search_BGSCombinedCellGeometryDB(const LeafNode *leaf, const CDXInfoKey &key, unsigned &position) {
  unsigned count = leaf->uiCount & 0x7fffffff;
  unsigned lo = 0, hi = count;
  while (lo < hi) {
    unsigned mid = (lo + hi) >> 1;
    if (!(key > leaf->Entries[mid]))
      hi = mid;
    else
      lo = mid + 1;
  }
  position = hi;
  return hi < count && leaf->Entries[hi] == key;
}
// CursorGoto reads the tree through its first argument and updates the cursor in place.
// @f4-second-body 0x1403694a0
bool BSBTreeFile_BPTree_CursorGoto_BGSCombinedCellGeometryDB(const Tree *tree, Tree::Cursor &arCursor, const CDXInfoKey &arKey) {
  unsigned depth = 0;
  bool found = false;
  if (arCursor.Pages[0].pPage != tree->pRoot) {
    arCursor.Pages[0].pPage = tree->pRoot;
    arCursor.Pages[0].uiIndex = tree->uiRootPageIndex;
  }

  do {
    unsigned level = depth;
    void *page = arCursor.Pages[level].pPage;
    InteriorNode *node = Tree::AsInterior(page);
    if (node) {
      unsigned begin = 0, end = node->uiCount;
      while (begin < end) {
        unsigned mid = (end + begin) >> 1;
        const CDXInfoKey &entry = node->Keys[mid];
        if (arKey == entry) {
          end = mid;
          break;
        }
        if (arKey < entry)
          end = mid;
        else
          begin = mid + 1;
      }
      arCursor.Positions[level] = end;
      ++depth;
      if (arCursor.Pages[depth].uiIndex != node->Children[end]) {
        arCursor.Pages[depth].pPage = reinterpret_cast<void *>(node->Children[end]);
        arCursor.Pages[depth].uiIndex = node->Children[end];
      }
    } else {
      found = BSBTreeFile_PGFSEDL_Search_BGSCombinedCellGeometryDB(static_cast<LeafNode *>(page), arKey, arCursor.Positions[level]);
      ++depth;
    }
  } while (depth < tree->uiDepth);
  arCursor.uiDepth = depth;
  return found;
}

__forceinline bool CDX::HasCell(const CDXInfoKey &arCellKey) {
  const uint64_t bits = arCellKey.HighBits;
  Tree::Cursor cursor;
  bool bFound;
  {
    BSAutoReadLock lock(RWLock);
    BSBTreeFile_BPTree_CursorGoto_BGSCombinedCellGeometryDB(&Tr, cursor, arCellKey);
    bFound = Tr.CursorValid(cursor) && !((Tr.CursorEntry(cursor).HighBits ^ bits) & ~uint64_t(127));
  }
  Tr.CursorClear(cursor);
  return bFound;
}

struct EntryQueue {
  BSNonReentrantSpinLock Lock;
  CellEntry *pHead, **ppTail;
};
struct EntryBucketQueue {
  EntryQueue Buckets[128];
  volatile unsigned uiStep;
};
} // namespace BGSCombinedCellGeometryDB
namespace BSResource {
struct EntryBase {
  ID NameID;
  unsigned Ctrl;
};
template <class Payload, class Args> class Entry : public EntryBase {};
template <class Traits> class EntryDB {
public:
  unsigned char databaseState[0x180];
  unsigned char ECache[0x80];
  unsigned char EStreamer[0x780];
  BGSCombinedCellGeometryDB::EntryBucketQueue ReleaseQueue;
};
} // namespace BSResource
extern BGSCombinedCellGeometryDB::CDX *BSTSingletonSDMBase_pinstanceS_CDX;
extern BGSCombinedCellGeometryDB::CellDB *BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB;
// The system task acquires the new reference before releasing the previous task.
template <class T> class BSTSmartPointer {
public:
  T *pPtr;
  T *operator->() const { return pPtr; }
  operator T *() const { return pPtr; }
  BSTSmartPointer &operator=(T *p) {
    if (p != pPtr) {
      T *old = pPtr;
      if (p)
        p->IncRefCount();
      pPtr = p;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
};
extern BSTSmartPointer<BGSCombinedCellGeometryDB::PreloadTask> BGSCombinedCellGeometryDB_spPreloadTaskInstance;

namespace BGSCombinedCellGeometryDB {
extern void BSResource_REntryCache_NoOpFunctor_Data(const CellEntry &);
// The cache address and callback identify the cell entry specialization.
extern CellEntry *BSResource_REntryCache_Acquire_BGSCombinedCellGeometryDB_Data(void *, const BSResource::ID &, void (&)(const CellEntry &));
// The queue is one of the 128 release buckets for cell entries.
extern void BSResource_EntryQueue_Push_Data(EntryQueue *, CellEntry *);
} // namespace BGSCombinedCellGeometryDB
namespace BSResource {
template <class T, class DB> inline RHandleType<T, DB>::~RHandleType() {
  if (pEntry) {
    DB *db = BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB;
    if (EntryDBBaseUtil::ReleaseEntryAction(pEntry)) {
      unsigned next = db->ReleaseQueue.uiStep + 127u;
      size_t i = static_cast<size_t>(next) & 127u;
      BGSCombinedCellGeometryDB::BSResource_EntryQueue_Push_Data(&db->ReleaseQueue.Buckets[i], pEntry);
    }
  }
}
} // namespace BSResource
namespace BGSCombinedCellGeometryDB {
// src: PC_PDB_2019 0x14035d830
BSResource::ErrorCode RequestPreload(unsigned aFormID, int aCellX, int aCellY, TESWorldSpace *apWorldSpace,
                                     NiPointer<QueuedFile> &aTask, IO_TASK_PRIORITY aePriority) {
  BSResource::ErrorCode result = BSResource::kNotExist;
  CDXInfoKey cellKey(aFormID, aCellX, aCellY, !apWorldSpace);
  const uint64_t cellID = cellKey.HighBits;
  if (BSTSingletonSDMBase_pinstanceS_CDX->HasCell(cellKey)) {
    BSResource::ID id(unsigned(cellID) & ~127u, 0);
    id.uiDir = unsigned(cellID >> 32);
    CellHandle h;
    // A failed acquisition has its own status even when the cell exists.
    BSResource::ErrorCode status = BSResource::kUnsupported;
    CellEntry *entry = BSResource_REntryCache_Acquire_BGSCombinedCellGeometryDB_Data(BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB->ECache, id, BSResource_REntryCache_NoOpFunctor_Data);
    if (entry) {
      status = BSResource::EntryDBBaseUtil::RequestUserCreateAction(entry);
      h.pEntry = entry;
    }
    result = status;
    if (status == BSResource::kNotExist) {
      NiPointer<LoadTask> task(new LoadTask(static_cast<CellHandle &&>(h), aFormID, aePriority));
      const unsigned thread = GetCurrentThreadId();
      if (pIOManager_2->GetThreadID() != thread) {
        if (!BGSCombinedCellGeometryDB_spPreloadTaskInstance) {
          BGSCombinedCellGeometryDB_spPreloadTaskInstance = new PreloadTask;
          pIOManager_2->InstallSystemTask(BGSCombinedCellGeometryDB_spPreloadTaskInstance);
        }
        BGSCombinedCellGeometryDB_spPreloadTaskInstance->AddRequest(cellKey, task);
      } else {
        BSTSingletonSDMBase_pinstanceS_CDX->BatchRequest(cellKey, aePriority, task);
        task->QueueMe();
      }
      aTask = task;
    }
  }
  return result;
}
} // namespace BGSCombinedCellGeometryDB
}   // namespace ns_BGSCombinedCellGeometryDB_RequestPreload

// @f4 0x14035e120  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:1354
namespace ns_BGSCombinedCellGeometryDB_CDX_BatchRequest {
class MemoryManager {
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
protected:
    static void UpdateInitState(char* buffer, uint32_t* fence);
public:
    static MemoryManager& GetSingleton();
};

extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}


class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

enum IO_TASK_PRIORITY {
    IO_TASK_PRIORITY_CRITICAL,
    IO_TASK_PRIORITY_VERY_HIGH,
    IO_TASK_PRIORITY_HIGH,
    IO_TASK_PRIORITY_MID,
    IO_TASK_PRIORITY_LOW,
    IO_TASK_PRIORITY_VERY_LOW
};

class QueuedFile : public IOTask {
public:
    void IncRefCount() { _InterlockedIncrement(&iRefCount); }
    void DecRefCount() {
        uint32_t uiCount = _InterlockedDecrement(&iRefCount);
        if (uiCount == 0)
            DeleteThis();
    }
    void QueueMe();
    void DeleteThis() { delete this; }

    uint8_t pad40[0x20];
};


namespace BSResource {
    struct ID {
        uint32_t uiFile;
        uint32_t uiExt;
        uint32_t uiDir;
    };

    bool EnableSignalOnPrefetch(bool abEnable);
}

namespace BSStaticTriShapeDB {
    class IBatchRequestIter {
    public:
        virtual bool Unknown00();
    };

    class QueuedHandles : public QueuedFile {
    public:
        QueuedHandles(IO_TASK_PRIORITY aePriority, QueuedFile* apParent);
        void BatchRequest(IBatchRequestIter& arIter, bool abQueue);

        uint8_t pad60[0x70];
    };
}

namespace BSBTreeFile {
    template <class Key, class Value, int PageSize>
    struct PGFSEDL {
        typedef Key KeyType;
    };

    template <class Pager, class Node, int Levels>
    class BPTree {
    public:
        struct Cursor {
            struct Level {
                uint64_t uiPage;
                void* pNode;
            };

            Cursor() {
                Stack[0].uiPage = 0;
                Stack[0].pNode = 0;
                Stack[1].uiPage = 0;
                Stack[1].pNode = 0;
                Stack[2].uiPage = 0;
                Stack[2].pNode = 0;
                uiDepth = 0;
                memset(Index, 0, sizeof(Index));
            }
            void Clear() {
                if (uiDepth) {
                    uint32_t i = uiDepth - 1;
                    do {
                        Stack[i].pNode = 0;
                        Index[i] = 0;
                    } while (i--);
                    uiDepth = 0;
                }
            }

            Level Stack[Levels];
            uint32_t Index[Levels];
            uint32_t uiDepth;
        };

        bool CursorGoto(Cursor& arCursor, const typename Node::KeyType& arKey) const;
    };
}

class BGSCombinedCellGeometryDB {
public:
    class LoadTask;

    class CDXInfoKey {
    public:
        enum ResourceType { };

        CDXInfoKey(const CDXInfoKey& arCell, const BSResource::ID& arID)
        {
            HighBits = (arCell.HighBits & ~(uint64_t)0x7f) | (uint64_t)ExtToType(arID.uiExt);
            LowBits = ((uint64_t)arID.uiDir << 32) | arID.uiFile;
        }

        static ResourceType ExtToType(uint32_t auiExt);

        uint64_t HighBits;
        uint64_t LowBits;
    };

    class CDX {
    public:
        class Pager {
        public:
            uint32_t uiUnk00;
        };

        typedef BSBTreeFile::BPTree<Pager, BSBTreeFile::PGFSEDL<CDXInfoKey, CDXInfoKey, 4096>, 3> Tree;

        class PsgBatchIter : public BSStaticTriShapeDB::IBatchRequestIter {
        public:
            PsgBatchIter(Tree& arTree, Tree::Cursor& arCursor, const CDXInfoKey& arCellKey, const BSResource::ID& arID)
                : Begin(arCellKey, arID), Key(Begin), pTree(&arTree), pCursor(&arCursor), bPrevSignal(BSResource::EnableSignalOnPrefetch(true))
            {
                pTree->CursorGoto(*pCursor, Begin);
            }
            ~PsgBatchIter() { BSResource::EnableSignalOnPrefetch(bPrevSignal); }

            virtual bool Unknown00();

            CDXInfoKey Begin;
            CDXInfoKey Key;
            Tree* pTree;
            Tree::Cursor* pCursor;
            bool bPrevSignal;
        };

        bool BatchRequest(const CDXInfoKey& aCellKey, IO_TASK_PRIORITY aePriority, LoadTask* apLoadTask);
        bool GetHasDataForCell(const CDXInfoKey& arCellKey, Tree::Cursor& arCursor);

    private:
        void QueueTextures(Tree::Cursor& arCursor, const CDXInfoKey& arCellKey, uint32_t auiType, IO_TASK_PRIORITY aePriority, QueuedFile* apParent);
        void QueueMaterials(Tree::Cursor& arCursor, const CDXInfoKey& arCellKey, IO_TASK_PRIORITY aePriority, QueuedFile* apParent);
        void GetRefrKeys(Tree::Cursor& arCursor, const CDXInfoKey& arCellKey, LoadTask* apLoadTask);
        void QueueVisibility(Tree::Cursor& arCursor, const CDXInfoKey& arCellKey, LoadTask* apLoadTask);

    public:
        void* pSinkVTable;
        uint32_t uiSingletonPad;
        BSReadWriteLock RWLock;
        Pager Pg;
        Tree Tr;
    };

    class LoadTask : public QueuedFile {
    };
};

extern BSResource::ID BSStaticTriShapeDB_ExtC;

// src: PC_PDB_2019 0x14035e120
bool BGSCombinedCellGeometryDB::CDX::BatchRequest(const CDXInfoKey& aCellKey, IO_TASK_PRIORITY aePriority, LoadTask* apLoadTask)
{
    Tree::Cursor cursor;
    BSAutoReadLock lock(&RWLock);
    const bool bresult = GetHasDataForCell(aCellKey, cursor);
    if (bresult) {
        PsgBatchIter iter(Tr, cursor, aCellKey, BSStaticTriShapeDB_ExtC);
        void* pMemory = MemoryManager::GetSingleton().Allocate(sizeof(BSStaticTriShapeDB::QueuedHandles), 0, false);
        NiPointer<BSStaticTriShapeDB::QueuedHandles> spHandles(pMemory ? new (pMemory) BSStaticTriShapeDB::QueuedHandles(aePriority, apLoadTask) : 0);
        spHandles->BatchRequest(iter, true);
        spHandles->QueueMe();
        QueueTextures(cursor, aCellKey, 2, aePriority, apLoadTask);
        QueueMaterials(cursor, aCellKey, aePriority, apLoadTask);
        GetRefrKeys(cursor, aCellKey, apLoadTask);
        QueueVisibility(cursor, aCellKey, apLoadTask);
    }
    cursor.Clear();
    return bresult;
}
}   // namespace ns_BGSCombinedCellGeometryDB_CDX_BatchRequest

// @f4 0x14035e370  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:1383
namespace ns_BGSCombinedCellGeometryDB_CDX_PreloadGrid {
enum IO_TASK_PRIORITY {};
class TESFile;
class TESWorldSpace {
public:
  TESObjectCELL *GetCellFromKey(unsigned int auiKey) const;
};

// GetFile receives the cell directly through its TESForm base.
extern TESFile *TESForm_GetFile(const TESObjectCELL *self, int aiIndex); // TESForm::GetFile
extern bool TESFile_GetMaster(const TESFile *self);                        // TESFile::GetMaster

class BSAutoReadLock {
public:
  BSAutoReadLock(BSReadWriteLock &arLock) : pLock(&arLock) { pLock->LockForRead(); }
  ~BSAutoReadLock() {
    if (pLock)
      pLock->UnlockRead();
  }
  BSReadWriteLock *pLock;
};

class QueuedFile {
public:
  virtual ~QueuedFile();
  void QueueMe();
  unsigned char schedulingData[0x28];
  volatile long iRefCount;
};

template <class T> class BSTSmartPointer {
public:
  BSTSmartPointer(T *apObject) : m_pObject(apObject) {
    if (m_pObject)
      _InterlockedIncrement(&m_pObject->iRefCount);
  }
  // Keep the acquired pointer across the reference count change.
  BSTSmartPointer(const BSTSmartPointer &arOther) : m_pObject(arOther.m_pObject) {
    T *pObject = m_pObject;
    if (pObject)
      _InterlockedIncrement(&pObject->iRefCount);
    m_pObject = pObject;
  }
  ~BSTSmartPointer() {
    if (m_pObject) {
      const long count = _InterlockedDecrement(&m_pObject->iRefCount);
      if (count == 0)
        delete m_pObject;
    }
  }
  T *operator->() const { return m_pObject; }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

namespace BSSystemFileStreamer {
void WaitInactive(unsigned int aWaitTimeMS);
}

namespace BSResource {
namespace Archive2 {
struct ClearRegistryEvent;
}
enum ErrorCode { kNone = 0, kNotExist = 1 };

struct FileID {
  unsigned int uiFile;
  unsigned int uiExt;
  FileID(unsigned int aFile, unsigned int aExt);
};

struct ID : public FileID {
  unsigned int uiDir;
  // The directory comes from the high half of the key after FileID construction.
  ID(unsigned int aFile, unsigned int aExt) : FileID(aFile, aExt) {}
};

struct EntryBase {};
struct EntryDBBaseUtil {
  static ErrorCode RequestUserCreateAction(EntryBase *apEntry);
  static bool ReleaseEntryAction(EntryBase *apEntry);
};
bool EnableSignalOnPrefetch(bool abEnable);

template <class Traits> class EntryDB;
template <class Traits, class DB> struct EntryDBTraits {
  struct CArgs {};
};
template <class Payload, class Args> class Entry : public EntryBase {};

template <class T, class DB> class RHandleType {
public:
  explicit RHandleType(T *apEntry) : pEntry(apEntry) {}
  ~RHandleType() {
    if (pEntry) {
      DB &rDB = DB::QInstance();
      if (EntryDBBaseUtil::ReleaseEntryAction(pEntry))
        rDB.Push(pEntry, 127);
    }
  }
  T *pEntry;
};

} // namespace BSResource

namespace BSTextureDB {
struct TextureIDs {
  BSResource::FileID id;
};
} // namespace BSTextureDB

namespace BSStaticTriShapeDB {
class IBatchRequestIter {
public:
  virtual bool GetNext(BSResource::ID &arID) = 0;
};
class QueuedHandles : public QueuedFile {
public:
  void BatchRequest(IBatchRequestIter &aIter, bool abCreateSRV);
  unsigned char requestData[0xd0 - 0x38];
};
} // namespace BSStaticTriShapeDB
// The constructor receives the allocation first and returns the initialized object.
extern BSStaticTriShapeDB::QueuedHandles *BSStaticTriShapeDB_QueuedHandles_ctor(void *apMemory, IO_TASK_PRIORITY aePriority,
                                                        QueuedFile *apParent);

// BSStaticTriShapeDB_ExtC_uiExt is the extension of the type zero resource ID at BSStaticTriShapeDB_ExtC.
extern BSResource::ID BSStaticTriShapeDB_ExtC;
extern unsigned int BSMaterialDB_MaterialIDBGSM_uiExt, BSMaterialDB_MaterialIDBGEM_uiExt, BSModelDB_NifExt_uiExt, BSStaticTriShapeDB_ExtC_uiExt, BSPrecomputedVisibility_BSVisDB_VisID_uiExt;
extern int uGridsToLoad_uValue_str; // cells per side of the loaded grid

namespace BSBTreeFile {
template <class KEY, unsigned int PAGE_SIZE> struct PageBasics {
  enum { LEAF = 0x80000000, MAX_KEYS = (PAGE_SIZE - 4) / (sizeof(KEY) + 8) };
  struct InteriorNode {
    KEY Keys[MAX_KEYS];
    unsigned __int64 Children[MAX_KEYS + 1];
    unsigned char reserved[PAGE_SIZE - 4 - MAX_KEYS * (sizeof(KEY) + 8) - 8];
    unsigned uiCount;
  };
};

template <class T, class KEY, unsigned int PAGE_SIZE> struct PGFSEDL : PageBasics<KEY, PAGE_SIZE> {
  enum { MAX_ENTRIES = (PAGE_SIZE - 4) / sizeof(T) };
  typedef KEY Key;
  struct LeafNode {
    T Entries[MAX_ENTRIES];
    unsigned char pad[PAGE_SIZE - 4 - MAX_ENTRIES * sizeof(T)];
    unsigned int uiCount;
    unsigned int Count() const { return uiCount & 0x7fffffff; }
  };
};

template <class PAGER, class IMPL, unsigned int MAX_DEPTH> class BPTree : public IMPL {
public:
  typedef typename IMPL::InteriorNode InteriorNode;
  typedef typename IMPL::LeafNode LeafNode;
  typedef typename IMPL::Key Key;
  struct PagePtr {
    PagePtr() : pPage(0), uiIndex(0) {}
    void *pPage;
    unsigned __int64 uiIndex;
  };
  struct Cursor {
    Cursor() : uiDepth(0) { memset(Positions, 0, sizeof(Positions)); }
    PagePtr Pages[MAX_DEPTH];
    unsigned int Positions[MAX_DEPTH];
    unsigned int uiDepth;
  };

  static InteriorNode *AsInterior(void *apPage) {
    InteriorNode *pNode = static_cast<InteriorNode *>(apPage);
    return (pNode->uiCount & IMPL::LEAF) ? 0 : pNode;
  }

  bool CursorValid(const Cursor &arCursor) const {
    bool bValid = false;
    if (arCursor.uiDepth == uiDepth)
      bValid = arCursor.Positions[uiDepth - 1] <
               static_cast<LeafNode *>(arCursor.Pages[uiDepth - 1].pPage)->Count();
    return bValid;
  }
  const Key &CursorEntry(const Cursor &arCursor) const {
    return static_cast<LeafNode *>(arCursor.Pages[uiDepth - 1].pPage)
        ->Entries[arCursor.Positions[uiDepth - 1]];
  }
  void CursorClear(Cursor &arCursor) const {
    if (arCursor.uiDepth) {
      ReleasePages(arCursor, arCursor.uiDepth);
      arCursor.uiDepth = 0;
    }
  }
  void ReleasePages(Cursor &arCursor, unsigned int depth) const {
    if (depth) {
      unsigned int i = depth - 1;
      do {
        arCursor.Pages[i].uiIndex = 0;
        arCursor.Positions[i] = 0;
      } while (i--);
    }
  }

  PAGER *pFPol;
  void *pRoot;
  unsigned __int64 uiRootPageIndex;
  unsigned int uiActive;
  unsigned int uiDepth;
};
} // namespace BSBTreeFile


namespace BGSCombinedCellGeometryDB {
class Data;
struct DBTraits {};
typedef BSResource::EntryDB<DBTraits> EntryDBType;
typedef BSResource::Entry<Data *, BSResource::EntryDBTraits<DBTraits, EntryDBType>::CArgs> CellEntry;
typedef BSResource::RHandleType<CellEntry, EntryDBType> CellHandle;

class CDXInfoKey {
public:
  CDXInfoKey(unsigned int aFormID, int aiCellX, int aiCellY, bool abExterior)
      : HighBits((((((static_cast<unsigned __int64>(aFormID) << 12) |
                     (static_cast<unsigned __int64>(aiCellX) & 0xfff))
                        << 12 |
                    (static_cast<unsigned __int64>(aiCellY) & 0xfff))
                   << 1) |
                  static_cast<unsigned __int64>(abExterior))
                 << 7),
        LowBits(0) {}
  explicit CDXInfoKey(unsigned __int64 aHighBits) : HighBits(aHighBits), LowBits(0) {}
  __forceinline CDXInfoKey(const CDXInfoKey &arCellKey, const BSResource::ID &arID)
      : HighBits((arCellKey.HighBits & ~static_cast<unsigned __int64>(0x7f)) | ExtToType(arID.uiExt)),
        LowBits((static_cast<unsigned __int64>(arID.uiDir) << 32) | arID.uiFile) {}

  static __forceinline int ExtToType(unsigned int auiExt) {
    int iType = 8;
    if (auiExt == BSTSingletonImplicit<BSTextureDB::TextureIDs>::QInstance().id.uiExt)
      iType = 3;
    else if (auiExt == BSMaterialDB_MaterialIDBGSM_uiExt)
      iType = 1;
    else if (auiExt == BSMaterialDB_MaterialIDBGEM_uiExt)
      iType = 2;
    else if (auiExt == BSModelDB_NifExt_uiExt)
      iType = 5;
    else if (auiExt == BSStaticTriShapeDB_ExtC_uiExt)
      iType = 0;
    else if (auiExt == BSPrecomputedVisibility_BSVisDB_VisID_uiExt)
      iType = 7;
    return iType;
  }
  bool operator==(const CDXInfoKey &other) const {
    return (HighBits == other.HighBits) & (LowBits == other.LowBits);
  }
  bool operator>(const CDXInfoKey &other) const {
    return (HighBits > other.HighBits) | ((HighBits == other.HighBits) & (LowBits > other.LowBits));
  }
  bool operator<(const CDXInfoKey &other) const {
    return (HighBits < other.HighBits) | ((HighBits == other.HighBits) & (LowBits < other.LowBits));
  }
  bool SameCell(const CDXInfoKey &arOther) const {
    return ((HighBits ^ arOther.HighBits) & ~static_cast<unsigned __int64>(0x7f)) == 0;
  }

  unsigned __int64 HighBits;
  unsigned __int64 LowBits;
};

class LoadTask : public QueuedFile {
public:
  LoadTask(CellHandle &&arHandle, unsigned int aFormID, IO_TASK_PRIORITY aePriority);
  void *operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }
  void operator delete(void *apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
  unsigned char taskData[0x140 - 0x38];
};

struct CellTask {
  CellTask(const CDXInfoKey &arKey, const BSTSmartPointer<LoadTask> &arTask)
      : Key(arKey.HighBits), spTask(arTask) {}
  CDXInfoKey Key;
  BSTSmartPointer<LoadTask> spTask;
};
} // namespace BGSCombinedCellGeometryDB

// The arena of cell tasks. The map names its out-of-line destructor only through this class name.
class ChunkQueue : public BSTObjectArenaScrapAlloc {
public:
  typedef BGSCombinedCellGeometryDB::CellTask T;
  struct Page {
    char cBuffer[sizeof(T) * 32];
    Page *pNext;
  };
  class iterator {
  public:
    iterator(char *apPos, Page *apPage) : pPos(apPos), pPage(apPage) {}
    bool operator!=(const iterator &arOther) const { return pPos != arOther.pPos; }
    T *operator->() const { return reinterpret_cast<T *>(pPos); }
    iterator &operator++() {
      pPos += sizeof(T);
      if (pPos >= pPage->cBuffer + sizeof(T) * 32) {
        pPage = pPage->pNext;
        if (pPage)
          pPos = pPage->cBuffer;
      }
      return *this;
    }
    char *pPos;
    Page *pPage;
  };

  ChunkQueue()
      : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}
  ~ChunkQueue();

  __forceinline void *AddUninitialized() {
    if (!pCurr || pCurrAddPos == pCurr->cBuffer + sizeof(T) * 32) {
      Page *pPage = pAvail;
      if (pPage)
        pAvail = pPage->pNext;
      else
        pPage = static_cast<Page *>(Allocate(sizeof(Page)));
      if (pPage) {
        pPage->pNext = 0;
        *ppTail = pPage;
        ppTail = &pPage->pNext;
        pCurr = pPage;
      } else {
        pPage = 0;
        pCurr = 0;
      }
      pCurrAddPos = reinterpret_cast<char *>(pCurr);
      if (!pCurrHeadPos)
        pCurrHeadPos = pCurrAddPos;
    }
    ++Size;
    char *pSlot = pCurrAddPos;
    pCurrAddPos += sizeof(T);
    return pSlot;
  }
  iterator end() const {
    char *pPos = pCurrAddPos;
    if (pCurr && pPos >= pCurr->cBuffer + sizeof(T) * 32 && pCurr->pNext)
      pPos = pCurr->pNext->cBuffer;
    return iterator(pPos, 0);
  }
  iterator begin() const {
    return pCurrHeadPos == pCurrAddPos ? end() : iterator(pHead ? pCurrHeadPos : 0, pHead);
  }

  Page *pHead;
  Page **ppTail;
  Page *pCurr;
  Page *pAvail;
  char *pCurrAddPos;
  char *pCurrHeadPos;
  unsigned int Size;
};

namespace BSResource {
template <class T> class EntryQueue {
public:
  void *pHead;
  void *pTail;
  void *pLock;
};
extern void BSResource_EntryQueue_Push_Data(EntryQueue<BGSCombinedCellGeometryDB::CellEntry> *self,
                          BGSCombinedCellGeometryDB::CellEntry *apEntry);
template <class Traits> class EntryDB {
public:
  typedef Entry<BGSCombinedCellGeometryDB::Data *, typename EntryDBTraits<Traits, EntryDB>::CArgs> EntryType;
  struct Cache {
    unsigned char storage[0x800];
  };
  static EntryDB &QInstance();

  unsigned char baseData[0x180];
  Cache EntryCache;
  EntryQueue<EntryType> Buckets[128];
  volatile unsigned int uiStep;
  void Push(EntryType *apEntry, unsigned int auiStepDelay) {
    auiStepDelay += uiStep;
    auiStepDelay &= 127;
    BSResource_EntryQueue_Push_Data(&Buckets[auiStepDelay], apEntry);
  }
};
} // namespace BSResource

extern BGSCombinedCellGeometryDB::EntryDBType *BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB; // the cell database singleton
extern BGSCombinedCellGeometryDB::CellEntry *
BSResource_REntryCache_Acquire_BGSCombinedCellGeometryDB_Data(BGSCombinedCellGeometryDB::EntryDBType::Cache *self, const BSResource::ID &arID,
              void (*arFunctor)(const BGSCombinedCellGeometryDB::CellEntry &)); // REntryCache::Acquire
extern void BSResource_REntryCache_NoOpFunctor_Data(const BGSCombinedCellGeometryDB::CellEntry &arEntry); // the Acquire functor

template <>
inline BGSCombinedCellGeometryDB::EntryDBType &BGSCombinedCellGeometryDB::EntryDBType::QInstance() {
  return *BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB;
}
namespace BGSCombinedCellGeometryDB {
class CDX : public BSTEventSink<BSResource::Archive2::ClearRegistryEvent>,
            public BSTSingletonSDM<CDX, BSTSingletonSDMOpStaticBuffer> {
public:
  class Pager {};
  class PsgBatchIter;
  typedef BSBTreeFile::BPTree<Pager, BSBTreeFile::PGFSEDL<CDXInfoKey, CDXInfoKey, 4096>, 3> Tree;

  virtual ~CDX();
  void PreloadGrid(unsigned int aFormID, int aStartCellX, int aStartCellY, TESWorldSpace *apWorldSpace,
                   IO_TASK_PRIORITY aePriority);

private:
  void QueueMaterials(Tree::Cursor &aCursor, const CDXInfoKey &aCellKey, IO_TASK_PRIORITY aePriority,
                      QueuedFile *apParent);
  void QueueTextures(Tree::Cursor &aCursor, const CDXInfoKey &aCellKey, unsigned int aLoadLevel,
                     IO_TASK_PRIORITY aePriority, QueuedFile *apParent);
  void QueueVisibility(Tree::Cursor &aCursor, const CDXInfoKey &aCellKey, LoadTask *apLoadTask);
  void GetRefrKeys(Tree::Cursor &aCursor, const CDXInfoKey &aCellKey, LoadTask *apTask);

public:
  bool HasCell(const CDXInfoKey &arCellKey);
  BSReadWriteLock RWLock;
  Pager Pg;
  Tree Tr;
};

typedef CDX::Tree Tree;
typedef Tree::InteriorNode InteriorNode;
typedef Tree::LeafNode LeafNode;

// Search takes the leaf first and writes the insertion position through its third argument.
// @f4-second-body 0x1403704a0
bool BSBTreeFile_PGFSEDL_Search_BGSCombinedCellGeometryDB(const LeafNode *leaf, const CDXInfoKey &key, unsigned &position) {
  unsigned count = leaf->uiCount & 0x7fffffff;
  unsigned lo = 0, hi = count;
  while (lo < hi) {
    unsigned mid = (lo + hi) >> 1;
    if (!(key > leaf->Entries[mid]))
      hi = mid;
    else
      lo = mid + 1;
  }
  position = hi;
  return hi < count && leaf->Entries[hi] == key;
}
// CursorGoto reads the tree through its first argument and updates the cursor in place.
// @f4-second-body 0x1403694a0
bool BSBTreeFile_BPTree_CursorGoto_BGSCombinedCellGeometryDB(const Tree *tree, Tree::Cursor &arCursor, const CDXInfoKey &arKey) {
  unsigned depth = 0;
  bool found = false;
  if (arCursor.Pages[0].pPage != tree->pRoot) {
    arCursor.Pages[0].pPage = tree->pRoot;
    arCursor.Pages[0].uiIndex = tree->uiRootPageIndex;
  }

  do {
    unsigned level = depth;
    void *page = arCursor.Pages[level].pPage;
    InteriorNode *node = Tree::AsInterior(page);
    if (node) {
      unsigned begin = 0, end = node->uiCount;
      while (begin < end) {
        unsigned mid = (end + begin) >> 1;
        const CDXInfoKey &entry = node->Keys[mid];
        if (arKey == entry) {
          end = mid;
          break;
        }
        if (arKey < entry)
          end = mid;
        else
          begin = mid + 1;
      }
      arCursor.Positions[level] = end;
      ++depth;
      if (arCursor.Pages[depth].uiIndex != node->Children[end]) {
        arCursor.Pages[depth].pPage = reinterpret_cast<void *>(node->Children[end]);
        arCursor.Pages[depth].uiIndex = node->Children[end];
      }
    } else {
      found = BSBTreeFile_PGFSEDL_Search_BGSCombinedCellGeometryDB(static_cast<LeafNode *>(page), arKey, arCursor.Positions[level]);
      ++depth;
    }
  } while (depth < tree->uiDepth);
  arCursor.uiDepth = depth;
  return found;
}

__forceinline bool CDX::HasCell(const CDXInfoKey &arCellKey) {
  Tree::Cursor cursor;
  bool bFound;
  {
    BSAutoReadLock lock(RWLock);
    BSBTreeFile_BPTree_CursorGoto_BGSCombinedCellGeometryDB(&Tr, cursor, arCellKey);
    bFound = Tr.CursorValid(cursor) && Tr.CursorEntry(cursor).SameCell(arCellKey);
  }
  Tr.CursorClear(cursor);
  return bFound;
}

class CDX::PsgBatchIter : public BSStaticTriShapeDB::IBatchRequestIter {
public:
  PsgBatchIter(Tree &arTree, Tree::Cursor &arCursor, const CDXInfoKey &arCellKey)
      : StartKey(arCellKey, BSStaticTriShapeDB_ExtC), CurrentKey(StartKey), pTree(&arTree), pCursor(&arCursor),
        bSignalOnPrefetch(BSResource::EnableSignalOnPrefetch(true)) {
    BSBTreeFile_BPTree_CursorGoto_BGSCombinedCellGeometryDB(pTree, *pCursor, StartKey);
  }
  ~PsgBatchIter() { BSResource::EnableSignalOnPrefetch(bSignalOnPrefetch); }
  virtual bool GetNext(BSResource::ID &arID);

  CDXInfoKey StartKey;
  CDXInfoKey CurrentKey;
  Tree *pTree;
  Tree::Cursor *pCursor;
  bool bSignalOnPrefetch;
};

static __forceinline BSStaticTriShapeDB::QueuedHandles *
CreateQueuedHandles(IO_TASK_PRIORITY aePriority, const BSTSmartPointer<LoadTask> &arParent) {
  void *pMemory = MemoryManager::Instance().Allocate(sizeof(BSStaticTriShapeDB::QueuedHandles), 0, false);
  return pMemory ? BSStaticTriShapeDB_QueuedHandles_ctor(pMemory, aePriority, arParent) : 0;
}

// src: PC_PDB_2019 0x14035e370
void CDX::PreloadGrid(unsigned int aFormID, int aStartCellX, int aStartCellY, TESWorldSpace *apWorldSpace,
                      IO_TASK_PRIORITY aePriority) {
  ChunkQueue taskA;
  const int iEndCellX = aStartCellX + uGridsToLoad_uValue_str;
  for (int iCellX = aStartCellX; iCellX < iEndCellX; ++iCellX) {
    const int iEndCellY = aStartCellY + uGridsToLoad_uValue_str;
    for (int iCellY = aStartCellY; iCellY < iEndCellY; ++iCellY) {
      if (apWorldSpace) {
        TESObjectCELL *pCell =
            apWorldSpace->GetCellFromKey((static_cast<unsigned>(iCellX) << 16) | static_cast<unsigned short>(iCellY));
        if (pCell && TESForm_GetFile(pCell, -1) && !TESFile_GetMaster(TESForm_GetFile(pCell, -1)))
          continue;
      }
      CDXInfoKey cellKey(aFormID, iCellX, iCellY, apWorldSpace == 0);
      if (HasCell(cellKey)) {
        BSResource::ID id(static_cast<unsigned int>(cellKey.HighBits) & 0xffffff80, 0);
        id.uiDir = static_cast<unsigned int>(cellKey.HighBits >> 32);
        CellEntry *pEntry = BSResource_REntryCache_Acquire_BGSCombinedCellGeometryDB_Data(&EntryDBType::QInstance().EntryCache, id, BSResource_REntryCache_NoOpFunctor_Data);
        if (pEntry) {
          BSResource::ErrorCode eResult = BSResource::EntryDBBaseUtil::RequestUserCreateAction(pEntry);
          CellHandle h(pEntry);
          if (eResult == BSResource::kNotExist) {
            LoadTask *pTask = new LoadTask(static_cast<CellHandle &&>(h), aFormID, aePriority);
            new (taskA.AddUninitialized()) CellTask(cellKey, pTask);
          }
        }
      }
    }
  }
  if (taskA.Size) {
    BSAutoReadLock lock(RWLock);
    Tree::Cursor cursor;
    for (ChunkQueue::iterator it = taskA.begin(), itEnd = taskA.end(); it != itEnd; ++it) {
      PsgBatchIter iter(Tr, cursor, it->Key);
      BSTSmartPointer<BSStaticTriShapeDB::QueuedHandles> spHandles(
          CreateQueuedHandles(aePriority, it->spTask));
      spHandles->BatchRequest(iter, true);
      spHandles->QueueMe();
    }
    for (ChunkQueue::iterator it = taskA.begin(), itEnd = taskA.end(); it != itEnd; ++it)
      QueueMaterials(cursor, it->Key, aePriority, it->spTask);
    for (ChunkQueue::iterator it = taskA.begin(), itEnd = taskA.end(); it != itEnd; ++it)
      QueueTextures(cursor, it->Key, 2, aePriority, it->spTask);
    for (ChunkQueue::iterator it = taskA.begin(), itEnd = taskA.end(); it != itEnd; ++it)
      QueueVisibility(cursor, it->Key, it->spTask);
    for (ChunkQueue::iterator it = taskA.begin(), itEnd = taskA.end(); it != itEnd; ++it) {
      GetRefrKeys(cursor, it->Key, it->spTask);
      it->spTask->QueueMe();
    }
    Tr.CursorClear(cursor);
    BSSystemFileStreamer::WaitInactive(30000);
  }
}
} // namespace BGSCombinedCellGeometryDB
}   // namespace ns_BGSCombinedCellGeometryDB_CDX_PreloadGrid

// @f4 0x140363b00  bsresource/bsresourcestreamer.h:441
namespace ns_BSResource_Streamer_ctor_ModelDB {
namespace BSStringPool { class Entry; }

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSStringPool::Entry* pData;
};

template<class T> class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};

namespace BGSCombinedCellGeometryDB {
    class LoadTask;

namespace ModelDB {
    struct DBTraits {
        struct StorageType;

        // Field names are guesses; the layout comes from the copy constructor (0x14035c070).
        struct ArgsType {
            ArgsType() : uiUnknown00(0), uiUnknown04(0), bFlag0(1), bFlag1(0), bFlag2(1), bFlag3(1), bFlag4(0), bFlag5(1) {}

            unsigned int uiUnknown00;   // meaning unknown
            unsigned int uiUnknown04;   // meaning unknown
            bool bFlag0 : 1;            // meaning unknown
            bool bFlag1 : 1;            // meaning unknown
            bool bFlag2 : 1;            // meaning unknown
            bool bFlag3 : 1;            // meaning unknown
            bool bFlag4 : 1;            // meaning unknown
            bool bFlag5 : 1;            // meaning unknown
            NiPointer<LoadTask> spTask;
        };
    };
}
}

namespace BSResource {
    template<class Traits> class EntryDB;
    template<class Value, class Args> class Entry;
    template<class Traits, class DB> struct EntryDBTraits {
        struct CArgs {
            typename Traits::ArgsType Args;
            BSFixedString Name;
        };
    };

    template<class EntryType, class DB> class RHandleType {
    public:
        EntryType* pEntry;
    };

    template<class Handle, unsigned int N> struct StreamerTraits {
        struct __declspec(align(64)) StreamRequest {
            StreamRequest()
                : iUnknown00(-1), iUnknown08(-1), uiUnknown10(0), uiUnknown18(0), uiUnknown20(0),
                  uiUnknown28(0), uiUnknown30(0), uiUnknown38(0) {}

            long long iUnknown00;             // meaning unknown
            long long iUnknown08;             // meaning unknown
            unsigned long long uiUnknown10;   // meaning unknown
            unsigned long long uiUnknown18;   // meaning unknown
            unsigned long long uiUnknown20;   // meaning unknown
            unsigned long long uiUnknown28;   // meaning unknown
            unsigned long long uiUnknown30;   // meaning unknown
            unsigned long long uiUnknown38;   // meaning unknown
        };
    };

    template<class Handle, unsigned int N> class Streamer;
}

namespace BSTLocklessQueue {
    template<class T, unsigned int N, unsigned int M> class ObjMultiProdCons;

    template<class T, unsigned int N, unsigned int M> class PtrMultiProdCons {
public:
        T* apTable[N];
        __declspec(align(128)) unsigned int uiUnknown0;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown1;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown2;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown3;   // meaning unknown
    };

    template<class Ptr, class T, unsigned int N, unsigned int M> class ObjQueueBase {
        template<class T2, unsigned int N2, unsigned int M2> friend class ObjMultiProdCons;

        ObjQueueBase();

    public:
        T aEntries[N];
        Ptr kFree;
        Ptr kUsed;
    };

    template<class T, unsigned int N, unsigned int M>
    class ObjMultiProdCons : public ObjQueueBase<PtrMultiProdCons<T, 2 * N, M>, T, N, M> {
    public:
        ObjMultiProdCons() {}
    };
}

class BSNonReentrantSpinLock {
public:
    BSNonReentrantSpinLock() : uiLockCount(0) {}
    unsigned int uiLockCount;
};

template<class T> struct BSTAtomicValue {
    BSTAtomicValue() : value(0) {}
    T value;
};

namespace BSResource {
    typedef RHandleType<Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,
        EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits, EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> >::CArgs>,
        EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> > ModelHandle;

    extern char BSResource_Streamer_deadbeef_ModelDB[];

    template<>
    class __declspec(align(128)) Streamer<ModelHandle, 4096> {
    public:
        typedef StreamerTraits<ModelHandle, 4096>::StreamRequest StreamRequest;
        typedef EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits, EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> >::CArgs CArgs;

        Streamer();

        StreamRequest* pTableA[8192];
        BSTLocklessQueue::ObjMultiProdCons<StreamRequest, 4096, 0> Queue;
        CArgs CArgsA[4096];
        BSNonReentrantSpinLock SchedProtect;
        StreamRequest RescheduleSearchRequest;
        BSTAtomicValue<unsigned int> IDGen;
        StreamRequest* pRoot;
        StreamRequest* pLowest;
        StreamRequest* pTombstone;
        unsigned int TableActive;
    };

    // src: PC_PDB_2019 0x140363b00
    Streamer<ModelHandle, 4096>::Streamer()
        : SchedProtect(), IDGen(), pRoot(0), pLowest(0),
          pTombstone(reinterpret_cast<StreamRequest*>(BSResource_Streamer_deadbeef_ModelDB)), TableActive(0)
    {
        RescheduleSearchRequest.iUnknown00 = 0;
        RescheduleSearchRequest.iUnknown08 = 0;
        memset(pTableA, 0, sizeof(pTableA));
    }
}
}   // namespace ns_BSResource_Streamer_ctor_ModelDB

// @f4 0x140365610  bsresource/bsresourcestreamer.h:449
namespace ns_BSResource_Streamer_dtor_ModelDB {
// addr: 0x140365610
// src: reasoned

void BSFixedString_dtor(void* p);

class BSFixedString
{
public:
    ~BSFixedString() throw() { BSFixedString_dtor(this); }
    const char* data;
};

struct LoadTask
{
    virtual ~LoadTask() throw() {}
    uint8_t pad08[0x28];
    volatile long refCount;
};

template <class T>
struct NiPointer
{
    T* m_pObject;

    ~NiPointer()
    {
        T* p = m_pObject;
        if (p)
        {
            long ref = _InterlockedDecrement(&p->refCount);
            if (ref == 0)
                delete p;
        }
    }
};

struct ArgsType
{
    uint64_t pad00[2];
    NiPointer<LoadTask> task;
};

struct CArgs
{
    ArgsType args;
    BSFixedString name;
};

struct Streamer
{
    uint8_t pad[0x70400];
    CArgs entries[0x1000];
};

void BSResource_Streamer_dtor_ModelDB(Streamer* s)
{
    s->~Streamer();
}
}   // namespace ns_BSResource_Streamer_dtor_ModelDB

// @f4 0x140365760  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:898
namespace ns_BGSCombinedCellGeometryDB_LoadTask_dtor {
extern void BSTArrayBase_dtor(BSTArrayBase* apBase) throw();
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator) throw();
extern void BSTScatterTableBase_dtor_BSFadeNode(void* apTable) throw();

class QueuedFile
{
public:
    virtual ~QueuedFile();
    uint8_t pad08[0x2c];
    int iState;
    uint8_t pad38[0x28];
};

namespace BSResource
{
class IEntryDB
{
public:
    class PostFlushNotify
    {
    public:
        virtual ~PostFlushNotify();
    };
};

struct EntryBase
{
    uint8_t pad00[0xc];
    volatile uint32_t Ctrl;
    uint8_t pad10[0x10];
    void* pData;
};

struct EntryQueue
{
    void* pHead;
    void** ppTail;
    uint8_t pad10[8];
};

struct EntryDBBaseUtil
{
    enum RequestAction {};
    static RequestAction DemandUserCreateAction(EntryBase* apEntry) throw();
    static void PostDemandEntryAction(EntryBase* apEntry) throw();
    static bool ReleaseEntryAction(EntryBase* apEntry) throw();
};
}

namespace BGSCombinedCellGeometryDB
{
class Data;

struct HandleArray
{
    uint8_t pad00[0x38];
    BSTArrayBase base;

    void BSTArray_Clear_BGSCombinedCellGeometryDB(bool abFreeMemory) throw();

    ~HandleArray() throw()
    {
        BSTArray_Clear_BGSCombinedCellGeometryDB(true);
        BSTArrayBase_dtor(&base);
    }
};

namespace ModelDB
{
class QueuedHandles
    : public QueuedFile
    , public BSResource::IEntryDB::PostFlushNotify
{
public:
    virtual ~QueuedHandles() {}

    uint8_t pad68[0x20];
    HandleArray Handles;
    uint8_t padc8[8];
};
}

struct VisQueue
{
    void BSResource_EntryQueue_Push_BSPrecomputedVisibility(BSResource::EntryBase* apEntry) throw();
    uint8_t pad00[0x18];
};

struct DataQueue
{
    void BSResource_EntryQueue_Push_Data(BSResource::EntryBase* apEntry) throw();
    uint8_t pad00[0x18];
};

struct VisDB
{
    uint8_t pad00[0x2700];
    struct
    {
        VisQueue Buckets[32];
        volatile uint32_t uiStep;
        void Push(BSResource::EntryBase* apEntry, uint32_t auiStepDelay) throw()
        {
            auiStepDelay += uiStep;
            auiStepDelay &= 31;
            Buckets[auiStepDelay].BSResource_EntryQueue_Push_BSPrecomputedVisibility(apEntry);
        }
    } ReleaseQueueData;
};

struct DataDB
{
    void BSResource_EntryDB_BGSCombinedCellGeometryDB_DBTraits_Cancel(void* arHandle) throw();

    uint8_t pad00[0x980];
    struct
    {
        DataQueue Buckets[128];
        volatile uint32_t uiStep;
        void Push(BSResource::EntryBase* apEntry, uint32_t auiStepDelay) throw()
        {
            auiStepDelay += uiStep;
            auiStepDelay &= 127;
            Buckets[auiStepDelay].BSResource_EntryQueue_Push_Data(apEntry);
        }
    } ReleaseQueueData;
};

extern VisDB* BSTSingletonSDMBase_pinstanceS_BSVisDB;
extern DataDB* BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB;
extern bool bUseCombinedObjects_uValue_str;

struct VisHandle
{
    BSResource::EntryBase* pEntry;
    ~VisHandle() throw()
    {
        if (pEntry) {
            BSResource::EntryBase* released = pEntry;
            VisDB* db = BSTSingletonSDMBase_pinstanceS_BSVisDB;
            if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(released))
                db->ReleaseQueueData.Push(released, 31);
        }
    }
};

struct DataHandle
{
    BSResource::EntryBase* pEntry;
    int DemandUserCreate() throw()
    {
        if (!pEntry)
            return 0;
        return BSResource::EntryDBBaseUtil::DemandUserCreateAction(pEntry);
    }
    ~DataHandle() throw()
    {
        if (pEntry) {
            BSResource::EntryBase* released = pEntry;
            DataDB* db = BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB;
            if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(released))
                db->ReleaseQueueData.Push(released, 127);
        }
    }
};

struct KeyArray : BSTArrayHeapAllocator, BSTArrayBase
{
    ~KeyArray() throw()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct CloneMapType
{
    uint8_t pad00[8];
    struct Table
    {
        uint8_t pad00[0x28];
        ~Table() throw() { BSTScatterTableBase_dtor_BSFadeNode(this); }
    } table;
};

class LoadTask : public ModelDB::QueuedHandles
{
public:
    virtual ~LoadTask();

    Data* CreateData() throw();
    void DoClearHandles() throw();

    CloneMapType CloneMap;
    KeyArray KeyA;
    DataHandle hData;
    VisHandle hVis;
    uint32_t CloneMapLock;
    uint32_t QueuedTasks;
    uint32_t CompletedTasks;
    uint32_t CellID;
    uint32_t PhysicsHandleIndex;
};

// src: PC_PDB_2019 0x140365760
LoadTask::~LoadTask()
{
    if (iState == 5 && hData.pEntry) {
        uint32_t uiState = hData.pEntry->Ctrl & 0x70000000;
        if (uiState == 0x10000000 || uiState == 0x20000000) {
            if (bUseCombinedObjects_uValue_str && !QueuedTasks && Handles.base.size) {
                if (hData.DemandUserCreate() == 1) {
                    hData.pEntry->pData = CreateData();
                    BSResource::EntryDBBaseUtil::PostDemandEntryAction(hData.pEntry);
                }
            } else {
                BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB->BSResource_EntryDB_BGSCombinedCellGeometryDB_DBTraits_Cancel(&hData);
            }
        }
    }
    DoClearHandles();
}
}
}   // namespace ns_BGSCombinedCellGeometryDB_LoadTask_dtor

// @f4 0x1403675f0  bsmain/BSQueuedResourceCollection.h:150
namespace ns_BSQueuedResourceCollection_Add_BGSCombinedCellGeometryDB {
class BSFixedString {
public:
    const char* data;
    BSFixedString(BSFixedString&& arOther);
    ~BSFixedString();
};

namespace BGSCombinedCellGeometryDB { namespace ModelDB { struct DBTraits { struct StorageType { uint64_t unk00; }; }; } }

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

typedef Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType, EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits, EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> > TargetHandle;

template <>
class EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> {
public:
    uint8_t unk00[0x90700];
    EntryBucketQueue<TargetEntry, 4> ReleaseQueue;
};
}

extern "C" BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_ModelDB;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = BSTSingletonSDMBase_pinstanceS_ModelDB;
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

// src: PC_PDB_2019 0x1403675f0
template <>
void BSQueuedResourceCollection<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>, 2>::Add(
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
}   // namespace ns_BSQueuedResourceCollection_Add_BGSCombinedCellGeometryDB

// @f4 0x140368eb0  bsresource/bsresourcestreamer.h:380
namespace ns_BSResource_Streamer_ConsumeToSchedule_Data {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest {
    uint8_t pad00[0x18];
    StreamRequest* pNextDead;
    uint8_t pad20[0x10];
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

} // namespace BSResource

extern BSResource::StreamRequest* BSTLocklessQueue_PtrMultiProdCons_Next_Data(void* queue);
extern void BSResource_Streamer_ScheduleRequest_Data(void* streamer, BSResource::StreamRequest* req);

namespace BSResource {

struct Streamer {
    StreamRequest* aTable[0x4];
    uint8_t padTable[0xe0];
    uint8_t kQueue[0x580];
    LightLock kLock;
    uint8_t padLock[0x94];
    StreamRequest* pSentinel;
    uint32_t uiActiveCount;

    bool ConsumeToSchedule(StreamRequest** appDeadHead);
};

// Drains pending stream requests from the lockless queue and schedules active entries.
// src: PC_PDB_2019 0x140368eb0
bool Streamer::ConsumeToSchedule(StreamRequest** appDeadHead) {
    AutoLightLock guard(kLock);
    bool bScheduled = false;

    for (StreamRequest* pReq = BSTLocklessQueue_PtrMultiProdCons_Next_Data(kQueue); pReq != 0; pReq = BSTLocklessQueue_PtrMultiProdCons_Next_Data(kQueue)) {
        _mm_mfence();
        Entry* pEntry = pReq->pEntry;
        if (pEntry) {
            uint32_t state = pEntry->uiState & 0x70000000;
            if (state != 0x30000000 && state != 0x40000000 && state != 0x50000000) {
                BSResource_Streamer_ScheduleRequest_Data(this, pReq);
                uint32_t idx = (uint32_t)(((uintptr_t)pReq->pEntry >> 4) & 0x3);
                uint32_t slot = 0x4;
                uint32_t probes = 0x4;
                do {
                    if (probes == 0) {
                        break;
                    }
                    StreamRequest* cur = aTable[idx];
                    if (!cur || cur == pSentinel) {
                        slot = idx;
                    }
                    idx = (idx * 5 + 1) & 0x3;
                    --probes;
                } while (slot == 0x4);
                bScheduled = true;
                StreamRequest** ppSlot = &aTable[slot];
                pReq->ppSlot = ppSlot;
                *ppSlot = pReq;
                ++uiActiveCount;
                continue;
            }
        }
        pReq->pNextDead = *appDeadHead;
        *appDeadHead = pReq;
    }

    return bScheduled;
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_ConsumeToSchedule_Data

// @f4 0x140369150  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:1072
namespace ns_BGSCombinedCellGeometryDB_LoadTask_CreateData {

template <class T>
class NiPointer
{
public:
    NiPointer() : pointer(nullptr) {}

    T* Get() const { return pointer; }

    NiPointer& operator=(T* incoming)
    {
        T* old = pointer;
        if (old != incoming)
        {
            if (incoming)
                incoming->IncRefCount();
            pointer = incoming;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }

private:
    T* pointer;
};

struct ModelEntry
{
    unsigned char pad00[0x20];
    NiPointer<NiNode> node;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& result, unsigned int key, unsigned int initial);
}

extern "C" unsigned int BSTScatterTableKernel_deadbeef_BSFadeNode;

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Key, class Value, class Storage> struct BSTScatterTableEntry { Key key; Value value; BSTScatterTableEntry* next; };

template <class Key, class Value, class Storage, class Hash, class Allocator, unsigned int Alignment>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
};

template <class Traits>
class BSTScatterTableKernel
{
protected:
    typedef typename Traits::key_type Key;
    typedef typename Traits::mapped_type Value;
    typedef typename Traits::entry_type Entry;

    unsigned int growth;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    const void* sentinel;
    unsigned char pad18[8];

    BSTScatterTableKernel() : capacity(0), freeCount(0), lastFree(0), sentinel(&BSTScatterTableKernel_deadbeef_BSFadeNode) {}

    void Swap(BSTScatterTableKernel& other)
    {
        SwapValue(capacity, other.capacity);
        SwapValue(freeCount, other.freeCount);
        SwapValue(lastFree, other.lastFree);
        SwapValue(sentinel, other.sentinel);
    }

    template <class T>
    static void SwapValue(T& first, T& second)
    {
        T saved = first;
        first = second;
        second = saved;
    }

public:
    struct NoOpPreviousValueFunctor { void operator()(const Value&) const {} };

    Entry* GetNewEntry(Entry* entries);
    template <class Functor>
    bool SetAt(Entry* entries, unsigned int hash, const Key& key, const Value& value, Functor& previousValue);
};

// @f4-second-body 0x140361a20
template <class Traits>
template <class Functor>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* entries, unsigned int hash, const Key& key, const Value& value, Functor& previousValue)
{
    if (entries) {
        Entry* entry = entries + (hash & (capacity - 1));
        if (!entry->next) {
            entry->key = key;
            entry->value = value;
            entry->next = static_cast<Entry*>(const_cast<void*>(sentinel));
            --freeCount;
            return true;
        }
        Entry* cur = entry;
        do {
            if (cur->key == key) {
                previousValue(cur->value);
                cur->value = value;
                return true;
            }
            cur = cur->next;
        } while (cur != sentinel);
        Entry* fresh = GetNewEntry(entries);
        if (fresh) {
            unsigned int h;
            BSCRC32::GenerateCRC(h, entry->key, 0);
            Entry* home = entries + (h & (capacity - 1));
            if (entry == home) {
                fresh->key = key;
                fresh->value = value;
                fresh->next = entry->next;
                entry->next = fresh;
            } else {
                while (home->next != entry) home = home->next;
                memcpy_s(fresh, sizeof(Entry), entry, sizeof(Entry));
                home->next = fresh;
                entry->key = key;
                entry->value = value;
                entry->next = static_cast<Entry*>(const_cast<void*>(sentinel));
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef typename Traits::entry_type Entry;

    Entry* entries;

    void Rehash();

protected:
    BSTScatterTableBase() : entries(nullptr) {}
    BSTScatterTableBase(unsigned int reserve);

public:
    void Swap(BSTScatterTableBase& other)
    {
        Kernel::Swap(other);
        this->SwapValue(entries, other.entries);
    }

    __forceinline void SetAt(const typename Traits::key_type& key, const ModelEntry* entry)
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        const unsigned int hash = crc;
        const NiPointer<NiNode>& value = entry->node;
        typename Kernel::NoOpPreviousValueFunctor previousValue;
        if (!Kernel::SetAt(entries, hash, key, value, previousValue))
        {
            do
            {
                Rehash();
            } while (!Kernel::SetAt(entries, hash, key, value, previousValue));
        }
    }
};

template <class Key, class Value>
class BSTHashMap
{
    typedef BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<Key>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> Traits;

    struct Table : BSTScatterTableBase<Traits>
    {
        Table() {}
        explicit Table(unsigned int reserve) : BSTScatterTableBase<Traits>(reserve) {}
    };

    unsigned char pad00[8];
    Table table;

public:
    BSTHashMap() {}
    explicit BSTHashMap(unsigned int reserve) : table(reserve) {}

    void Swap(BSTHashMap& other) { table.Swap(other.table); }
    __forceinline void SetAt(const Key& key, const ModelEntry* entry) { table.SetAt(key, entry); }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int GetSize() const { return size; }
    const T& operator[](unsigned int index) const { return static_cast<const T*>(data)[index]; }
};

struct QueuedHandle
{
    ModelEntry* entry;
    unsigned char pad08[0x10];
};

class BGSCombinedCellGeometryDB
{
public:
    class Data;
    class LoadTask;
};

class BGSCombinedCellGeometryDB::Data
{
public:
    void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }

    explicit Data(unsigned int count) : KeyToRootNodeMap(count) {}

    BSTHashMap<BSGeometry*, NiPointer<BSFadeNode> > CloneMap;
    BSTHashMap<unsigned int, NiPointer<NiNode> > KeyToRootNodeMap;
    NiPointer<NiNode> PhysicsNode;
};

class BGSCombinedCellGeometryDB::LoadTask
{
public:
    virtual ~LoadTask();
    virtual void TaskSlot01();
    virtual void TaskSlot02();
    virtual void TaskSlot03();
    virtual void TaskSlot04();
    virtual void TaskSlot05();
    virtual void TaskSlot06();
    virtual void TaskSlot07();
    virtual void TaskSlot08();
    virtual void TaskSlot09();
    virtual void TaskSlot10();
    virtual void TaskSlot11();
    virtual void TaskSlot12();
    virtual void TaskSlot13();
    virtual void TaskSlot14();
    virtual void TaskSlot15();
    virtual void TaskSlot16();
    virtual void DoClearHandles();

private:
    Data* CreateData();

    unsigned char pad08[0x80];
    unsigned int handleCapacityAndLocal;
    union HandleBuffer
    {
        QueuedHandle local[2];
        QueuedHandle* heap;

        __forceinline QueuedHandle* Get(unsigned int capacityAndLocal)
        {
            HandleBuffer* storage = this;
            if (capacityAndLocal & 0x80000000u)
                return storage->local;
            return storage->heap;
        }
    } handleBuffer;
    unsigned char padC0[0x10];
    BSTHashMap<BSGeometry*, NiPointer<BSFadeNode> > CloneMap;
    BSTArray<unsigned int> KeyA;
    unsigned char pad118[0x20];
    unsigned int PhysicsHandleIndex;
};

// src: PC_PDB_2019 0x140369150
BGSCombinedCellGeometryDB::Data* BGSCombinedCellGeometryDB::LoadTask::CreateData()
{
    Data* result = new Data(KeyA.GetSize());
    QueuedHandle* handles = (handleCapacityAndLocal & 0x80000000u) ? handleBuffer.local : handleBuffer.heap;
    result->PhysicsNode = handles[PhysicsHandleIndex].entry->node.Get();

    for (unsigned int index = 0; index < KeyA.GetSize(); ++index)
    {
        handles = (handleCapacityAndLocal & 0x80000000u) ? handleBuffer.local : handleBuffer.heap;
        ModelEntry* entry = handles[index].entry;
        result->KeyToRootNodeMap.SetAt(KeyA[index], entry);
    }

    DoClearHandles();
    result->CloneMap.Swap(CloneMap);
    return result;
}
}   // namespace ns_BGSCombinedCellGeometryDB_LoadTask_CreateData

// @f4 0x14036a400  bsresource/BSResourceEntryDB.h:976
namespace ns_BSResource_EntryDBBase_EmptyLoadQueue_BGSCombinedCellGeometryDB {
class BSFixedString
{
public:
  BSFixedString();
  ~BSFixedString();
  void* data;
};

namespace BGSCombinedCellGeometryDB {
  class Data;
  struct DBTraits {};
}

namespace BSResource {
  struct EntryBase;

  template <class D> class EntryDB;

  template <class D, class DB> struct EntryDBTraits {
    struct CArgs {
      struct Flags { uint8_t uiBits; };
      CArgs() : kFlags() {}
      Flags kFlags;
      BSFixedString strName;
    };
  };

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
      const uint32_t& ruiPrev = uiStep + (N - 1);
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
    uint8_t unk000[0x780];
    typename H::EntryType* PopBestRequest(typename H::EntryType::ArgsType& arArgs);
  };

  template <class Traits> class EntryDBBase;
}

typedef BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> CCGDB;
typedef BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits, CCGDB> CCGTraits;
typedef BSResource::Entry<BGSCombinedCellGeometryDB::Data*, CCGTraits::CArgs> CCGEntry;

namespace BSResource {
  template <> class EntryDBBase<CCGTraits> : public EntryDBBaseUtil, public BGSCombinedCellGeometryDB::DBTraits {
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
    Streamer<RHandleType<CCGEntry, CCGDB>, 2> EStreamer;
    EntryBucketQueue<CCGEntry, 128> ReleaseQueue;

  protected:
    void EmptyLoadQueue();
  };
}

// src: PC_PDB_2019 0x14036a400
void BSResource::EntryDBBase<CCGTraits>::EmptyLoadQueue() {
  CCGTraits::CArgs cargs;
  CCGEntry* pEntry;
  while ((pEntry = EStreamer.PopBestRequest(cargs)) != 0) {
    if (TryFailEntryAction((EntryBase*)pEntry) == TFA_REQUEUE)
      ReleaseQueue.Push(pEntry);
  }
}
}   // namespace ns_BSResource_EntryDBBase_EmptyLoadQueue_BGSCombinedCellGeometryDB

// @f4 0x14036a4b0  bsresource/BSResourceEntryDB.h:976
namespace ns_BSResource_EntryDBBase_EmptyLoadQueue_ModelDB {
// Layouts: PC_PDB_2019 class facts (credit mathisto), names and offsets as the PDB gives them.

namespace BSStringPool { class Entry; }

// BSFixedString.h is layout only (members not declared yet, Q5 flag-only): private copy with ctor/dtor.
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSStringPool::Entry* pData;   // 0x0
};



// IOTask: base of the load task; iRefCount at 0x30, virtual destructor in slot 0
class IOTask {
public:
    virtual ~IOTask();
    void IncRefCount() { _InterlockedIncrement((long*)&iRefCount); }
    void DecRefCount() {
        int iNewCount = _InterlockedDecrement((long*)&iRefCount);
        if (iNewCount == 0)
            delete this;
    }
    unsigned __int64 iKey;              // 0x08
    IOTask* pLeft;                      // 0x10
    IOTask* pRight;                     // 0x18
    IOTask** ppRoot;                    // 0x20
    unsigned __int64 uiParentAndBlack;  // 0x28
    int iRefCount;                      // 0x30 (volatile int in the PDB)
};

class QueuedFile : public IOTask {};
class BSQueuedResourceCollectionBase : public QueuedFile {};
template <class DB, unsigned int N>
class BSQueuedResourceCollection : public BSQueuedResourceCollectionBase {};

namespace BSResource {
    template <class Traits> class EntryDB;
    struct DAP;
    class Location;
}

enum ENUM_LOD_MULT {};

namespace BSModelDB {
    struct DBTraits {
        struct ArgsType {
            ArgsType() : eLODFadeMult(), uiLoadLevel(0), bPrepareAfterLoad(true), bFaceGenModel(false), bUseErrorMarker(true),
                bPerformProcess(true), bCreateFadeNode(false), bLoadTextures(true) {}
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
}

namespace BGSCombinedCellGeometryDB {
    class LoadTask;
    namespace ModelDB {
        struct DBTraits {
            struct StorageType;
            struct ArgsType : public BSModelDB::DBTraits::ArgsType {
                NiPointer<LoadTask> spOwner;   // 0x10
            };
        };
        class QueuedHandles : public BSQueuedResourceCollection<BSResource::EntryDB<DBTraits>, 2> {};
    }
    class LoadTask : public ModelDB::QueuedHandles {};
}

namespace BSResource {
    struct EntryBase {};

    template <class S, class C>
    class Entry : public EntryBase {};

    template <class E, class DB>
    class RHandleType;

    template <class Traits, class DB>
    struct EntryDBTraits {
        struct CArgs {
            typename Traits::ArgsType UserArgs;   // 0x00
            BSFixedString NameText;               // 0x18
        };
    };

    struct EntryDBBaseUtil {
        enum TryFailAction {};
        static TryFailAction TryFailEntryAction(EntryBase* pEntry);
        Location* pRootLocation;           // 0x0
        unsigned int ResourcePriorityBase; // 0x8
        bool bAllowDeadLoadSkipping;       // 0xc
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
        Entry<S, C>* PopBestRequest(C& rArgs);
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

    template <class E>
    class EntryQueue {
    public:
        void Push(E* pEntry);
        BSNonReentrantSpinLock Lock;   // 0x00
        E* pHead;                      // 0x08
        E** ppTail;                    // 0x10
    };

    template <class E, unsigned int N>
    class EntryBucketQueue {
    public:
        void Push(E* apEntry, unsigned int auiStepDelay) { auiStepDelay += uiStep; Buckets[auiStepDelay % N].Push(apEntry); }
        EntryQueue<E> Buckets[N];      // 0x00
        volatile unsigned int uiStep;  // 0x60
    };

    template <class Traits>
    struct EntryDBBase;

    template <>
    struct EntryDBBase<EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits, EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> > >
        : public EntryDBBaseUtil, public BGSCombinedCellGeometryDB::ModelDB::DBTraits {
        typedef EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits, EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> >::CArgs CArgs;
        typedef Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType, CArgs> EntryType;
        REntryCache<EntryCacheTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType, CArgs, DAP, 64> > ECache;
        Streamer<RHandleType<EntryType, EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> >, 4096> EStreamer;
        EntryBucketQueue<EntryType, 4> ReleaseQueue;
    protected:
        void EmptyLoadQueue();
    };

    // src: PC_PDB_2019 0x14036a4b0
    void EntryDBBase<EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits, EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> > >::EmptyLoadQueue()
    {
        CArgs cargs;
        EntryType* pEntry;
        while ((pEntry = EStreamer.PopBestRequest(cargs)) != 0) {
            if (EntryDBBaseUtil::TryFailEntryAction(pEntry) == 1)
                ReleaseQueue.Push(pEntry, 3);
        }
    }
}
}   // namespace ns_BSResource_EntryDBBase_EmptyLoadQueue_ModelDB

// @f4 0x14036aba0  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:648
namespace ns_BGSCombinedCellGeometryDB_CDX_GetHasDataForCell {
namespace BSBTreeFile {
template <class Key, class Entry, unsigned PageSize> struct PGFSEDL;

template <class Pager, class PageFormat, unsigned MaxDepth> class BPTree {
public:
    struct Cursor {
        struct PageHandle {
            PageHandle() : page(0), id(0) {}
            void* page;
            uintptr_t id;
        };
        PageHandle path[MaxDepth];
        uint32_t indices[MaxDepth];
        uint32_t depth;

        Cursor() : depth(0) { memset(indices, 0, sizeof(indices)); }
        ~Cursor() {
            if (depth) {
                unsigned level = depth - 1;
                do {
                    path[level].id = 0;
                    indices[level] = 0;
                } while (level--);
                depth = 0;
            }
        }
    };
};
}

namespace BGSCombinedCellGeometryDB {
class CDXInfoKey;
class CDX {
    class Pager;
    typedef BSBTreeFile::PGFSEDL<CDXInfoKey, CDXInfoKey, 4096> PageFormat;
    typedef BSBTreeFile::BPTree<Pager, PageFormat, 3>::Cursor Cursor;
public:
    bool GetHasDataForCell(const CDXInfoKey& key, Cursor& cursor);
    bool GetHasDataForCell(const CDXInfoKey& key);
};

// src: PC_PDB_2019 0x14036aba0
bool CDX::GetHasDataForCell(const CDXInfoKey& aCellKey) {
    Cursor cursor;
    return GetHasDataForCell(aCellKey, cursor);
}
}
}   // namespace ns_BGSCombinedCellGeometryDB_CDX_GetHasDataForCell

// @f4 0x14036ac00  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:638
namespace ns_BGSCombinedCellGeometryDB_CDX_GetHasDataForCell_BSBTreeFile {
// Source: disassembly of 0x14036ac00 + PDB class layout (CDX, CDXInfoKey, BPTree<...,3>, Cursor, PageEntry, PagePtr, PGFSEDL LeafNode, MemoryPager, CDX::Pager) + PDB function facts 0x14036ac00 (params aCellKey/aCursor) + map callee names

namespace BSResource { namespace Archive2 { struct ClearRegistryEvent; } }

template <class Traits> struct BSTSingletonSDMBase;
template <class T, class Op>
struct BSTSingletonSDMBase<BSTSDMTraits<T, Op> > : BSTSDMTraits<T, Op>, Op {};


// src: map decorated names (struct BSAutoReadLock); members src: reasoned from the disassembly (lock on entry, null-checked unlock on exit)
struct BSAutoReadLock {
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }   // apLock: src: reasoned (parameter name)
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }
    BSReadWriteLock* pLock;   // src: reasoned (the lock the destructor releases)
};

// Layouts below: PC_PDB_2019 class layouts (bgscombinedcellgeometrydb.cpp, bstbtreefile.h)
namespace BGSCombinedCellGeometryDB {
class CDXInfoKey {
public:
    // src: reasoned (member-wise copy, as the matched sibling 0x140369600 writes it); Q14: a user copy-assign leaves out the unused LowBits copy, as the game does
    CDXInfoKey& operator=(const CDXInfoKey& arKey)
    {
        HighBits = arKey.HighBits;
        LowBits = arKey.LowBits;
        return *this;
    }

    uint64_t HighBits;   // 0x00
    uint64_t LowBits;    // 0x08
};
}

namespace BSBTreeFile {
class MemoryPager {
public:
    uint32_t uiPageSize;   // 0x00
};

template <class Key, unsigned int PageSize>
struct PageBasics {
    struct InteriorNode;
};

template <class Key, class Value, unsigned int PageSize>
struct PGFSEDL : public PageBasics<Key, PageSize> {
    struct LeafNode {
        Value EntryA[PageSize / 16 - 2];   // 0x000 (4064 bytes)
    };

    // copies out the entry at auiPos when the leaf holds it; the count is the page's last word, top bit = leaf
    // GetAt, apNode, auiPos, arEntry, bResult: src: reasoned (names)
    static bool GetAt(const LeafNode* apNode, unsigned int auiPos, Value& arEntry)  // src: reasoned (bounded leaf read, same shape as the matched sibling trees)
    {
        bool bResult = auiPos < (((const unsigned int*)apNode)[PageSize / 4 - 1] & 0x7FFFFFFF);
        if (bResult)
            arEntry = apNode->EntryA[auiPos];
        return bResult;
    }
};

template <class Pager, class Policy, unsigned int Depth>
class BPTree : public Policy {
public:
    class PagePtr {
    public:
        union {
            typename Policy::InteriorNode* pIN;
            typename Policy::LeafNode* pLN;
            void* pV;
        };
    };

    struct Cursor {
        struct PageEntry {
            PagePtr pPage;          // 0x00
            uint64_t uiPageIndex;   // 0x08
        };

        PageEntry PageA[Depth];     // 0x00
        uint32_t uiPosA[Depth];     // 0x30
        uint32_t uiDepth;           // 0x3c
    };

    bool CursorGoto(Cursor& arCursor, const BGSCombinedCellGeometryDB::CDXInfoKey& arKey) const;   // map name 0x1403694a0; arCursor/arKey: src: reasoned (parameter names)

    // src: map name BPTree::CursorGetAt (on the sibling BPTree instances, same signature shape); body, parameter and local names src: reasoned (as the matched sibling 0x141cea1b0)
    bool CursorGetAt(const Cursor& arCursor, BGSCombinedCellGeometryDB::CDXInfoKey& arEntry) const
    {
        if (arCursor.uiDepth == uiDepth) {
            unsigned int uiLevel = uiDepth - 1;
            const typename Policy::LeafNode* pLeaf = arCursor.PageA[uiLevel].pPage.pLN;
            unsigned int uiPos = arCursor.uiPosA[uiLevel];
            if (Policy::GetAt(pLeaf, uiPos, arEntry))
                return true;
        }
        return false;
    }

    Pager* pFPol;                 // 0x00
    PagePtr pRoot;                // 0x08
    uint64_t uiRootPageIndex;     // 0x10
    uint32_t uiActive;            // 0x18
    uint32_t uiDepth;             // 0x1c
};
}

namespace BGSCombinedCellGeometryDB {
class CDX : public BSTEventSink<BSResource::Archive2::ClearRegistryEvent>, public BSTSingletonSDM<CDX, BSTSingletonSDMOpStaticBuffer> {
public:
    class Pager : public BSBTreeFile::MemoryPager {
    };

    typedef BSBTreeFile::BPTree<Pager, BSBTreeFile::PGFSEDL<CDXInfoKey, CDXInfoKey, 4096>, 3> Tree;   // src: reasoned (alias for the PDB type of Tr)

    bool GetHasDataForCell(const CDXInfoKey& aCellKey, Tree::Cursor& aCursor);

    BSReadWriteLock RWLock;     // 0x0c
    Pager Pg;                   // 0x14
    Tree Tr;                    // 0x18
};

// src: PC_PDB_2019 0x14036ac00
bool CDX::GetHasDataForCell(const CDXInfoKey& aCellKey, Tree::Cursor& aCursor)
{
    BSAutoReadLock Lock(&RWLock);   // src: reasoned (local name)
    Tr.CursorGoto(aCursor, aCellKey);
    CDXInfoKey kEntry;   // src: reasoned (local name)
    // src: reasoned (same cell: key bits above the low 7 match)
    return Tr.CursorGetAt(aCursor, kEntry) && ((aCellKey.HighBits ^ kEntry.HighBits) & ~(uint64_t)0x7F) == 0;
}
}
}   // namespace ns_BGSCombinedCellGeometryDB_CDX_GetHasDataForCell_BSBTreeFile

// @f4 0x14036b780  bsresource/BSResourceEntryDB.h:653
namespace ns_BSResource_EntryDBBase_LoadEntryFromQueue_Data {
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;
    void* data;
};


struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* apPtr) {
        if (apPtr->DecRef() == 0) {
            delete apPtr;
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : _p(0) {}
    ~BSTSmartPointer() {
        if (_p) {
            RefManager::Release(_p);
        }
    }
    T* operator->() const { return _p; }
    T* _p;
};

namespace BSResource {

class StreamBase {
public:
    virtual ~StreamBase();
    virtual void vslot01();
    virtual void vslot02();
    virtual void vslot03();
    virtual void vslot04();
    virtual void vslot05();
    virtual void vslot06();
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual bool DoGetName(BSFixedString& arOut) const;

    uint32_t DecRef() {
        uint32_t cur = uiFlags;
        uint32_t prev;
        uint32_t next;
        do {
            prev = cur;
            next = cur - 0x1000;
            cur = static_cast<uint32_t>(_InterlockedCompareExchange(
                &uiFlags,
                static_cast<long>(next),
                static_cast<long>(prev)));
        } while (cur != prev);
        return next & 0xFFFFF000U;
    }

    uint32_t uiTotalSize;
    volatile long uiFlags;
};

class Stream : public StreamBase {};

struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct EntryBase {
    ID NameID;
    volatile uint32_t Ctrl;
    BSTSmartPointer<Stream> pStream;
};

template <class DataT, class CArgsT>
class Entry : public EntryBase {
public:
    Entry* pNext;
    DataT Data;
    uint32_t UserFlags;
};

template <class EntryT>
struct EntryQueue {
    void Push(EntryT* apEntry);

    uint32_t Lock;
    EntryT* pHead;
    EntryT** ppTail;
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

struct EntryDBBaseUtil {
    enum LoadFromQueueAction : int32_t {
        kNone = 0,
        kRequeue = 1,
        kLoad = 2
    };

    LoadFromQueueAction LoadEntryFromQueueAction(
        const char* apName,
        EntryBase* apEntry,
        BSTSmartPointer<Stream>& aspStream,
        bool abAllowCancel);
    static LoadFromQueueAction PostLoadEntryFromQueueAction(EntryBase* apEntry);

    void* pRootLocation;
    uint32_t ResourcePriorityBase;
    bool bAllowDeadLoadSkipping;
};

template <class Traits>
class EntryDB;

template <class UTraits, class DB>
struct EntryDBTraits {
    typedef UTraits UDBTraits;
    typedef typename UTraits::DataType DataType;

    struct CArgs {
        typename UTraits::ArgsType UserArgs;
        BSFixedString NameText;
    };
};

}  // namespace BSResource

namespace BGSCombinedCellGeometryDB {
class Data;
struct DBTraits {
    typedef Data* DataType;
    struct ArgsType {
    };
    static void Create(
        BSTSmartPointer<BSResource::Stream>&,
        const char*,
        const ArgsType&,
        DataType&) {}
};
}  // namespace BGSCombinedCellGeometryDB

namespace BSResource {
template <class Traits>
struct EntryDBBase : public EntryDBBaseUtil, public Traits::UDBTraits {
    typedef Entry<typename Traits::DataType, typename Traits::CArgs> EntryType;

    __declspec(align(128)) uint64_t ECache[16];
    uint64_t EStreamer[240];
    EntryBucketQueue<EntryType, 128> LoadQueue;

private:
    bool LoadEntryFromQueue(EntryType* apEntry, const typename Traits::CArgs& arArgs, bool abSkipIfBusy);
};
}  // namespace BSResource

// src: PC_PDB_2019 0x14036b780
template <>
bool BSResource::EntryDBBase<
    BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits, BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> > >::LoadEntryFromQueue(
    EntryType* apEntry,
    const BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits, BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs& arArgs,
    bool abSkipIfBusy) {
    BSTSmartPointer<Stream> pcurr;
    const char* pName = arArgs.NameText.QString();
    bool bLoaded = false;
    LoadFromQueueAction eAction = LoadEntryFromQueueAction(pName, apEntry, pcurr, abSkipIfBusy);
    if (eAction == kRequeue) {
        LoadQueue.Push(apEntry);
    } else if (eAction == kLoad) {
        BSFixedString streamName;
        if (!pName && pcurr->DoGetName(streamName)) {
            pName = streamName.QString();
        }
        BGSCombinedCellGeometryDB::DBTraits::Create(pcurr, pName, arArgs.UserArgs, apEntry->Data);
        if (PostLoadEntryFromQueueAction(apEntry) == kRequeue) {
            LoadQueue.Push(apEntry);
        }
        bLoaded = true;
    }
    return bLoaded;
}
}   // namespace ns_BSResource_EntryDBBase_LoadEntryFromQueue_Data

// @f4 0x14036c280  bsresource/bsresourcestreamer.h:598
namespace ns_BSResource_Streamer_PopBestRequest_Data {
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
    uint64_t pad0;
    BSFixedString str;
};

} // namespace BSResource

extern bool BSResource_Streamer_ConsumeToSchedule_Data(void* streamer, BSResource::StreamRequest** appDeadHead);
extern BSResource::StreamRequest* BSResource_Streamer_PruneHeadProcessed_Data(void* streamer, BSResource::StreamRequest** appDeadHead);
extern void* BSFixedString_operator_assign(void* dst, const void* src);
extern void BSTIntrusiveRBTree_Remove_Data(BSResource::StreamRequest* pReq);
extern void BSResource_Streamer_ReleaseRequestList_Data(void* streamer, BSResource::StreamRequest*& arpDeadHead);

inline BSResource::BSFixedString& BSResource::BSFixedString::operator=(const BSResource::BSFixedString& rhs) {
    BSFixedString_operator_assign(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer {
    uint8_t pad00[0x80];
    StreamRequest aRequests[1];
    uint8_t padMid[0x540];
    CArgs aArgs[8];
    LightLock kLock;
    uint8_t padLock[0x8c];
    StreamRequest* pBestNode;
    StreamRequest* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry* PopBestRequest(CArgs* apArgs);
};

// Pops the highest-priority stream request from the streamer queue.
// src: PC_PDB_2019 0x14036c280
Entry* Streamer::PopBestRequest(CArgs* arArgsResult) {
    Entry* pResult = 0;
    StreamRequest* pdead = 0;

    BSResource_Streamer_ConsumeToSchedule_Data(this, &pdead);
    do {
        {
            AutoLightLock guard(kLock);
            StreamRequest* pReq = BSResource_Streamer_PruneHeadProcessed_Data(this, &pdead);
            if (pReq) {
                pResult = pReq->pEntry;
                arArgsResult->str = aArgs[(uint32_t)(pReq - aRequests)].str;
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
                BSTIntrusiveRBTree_Remove_Data(pReq);
                StreamRequest** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest* oldHead = pdead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pdead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && BSResource_Streamer_ConsumeToSchedule_Data(this, &pdead));

    BSResource_Streamer_ReleaseRequestList_Data(this, pdead);
    return pResult;
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_PopBestRequest_Data

// @f4 0x14036c420  bsresource/bsresourcestreamer.h:598
namespace ns_BSResource_Streamer_PopBestRequest_ModelDB {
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

struct Sub24 {
    uint64_t raw[3];
    Sub24& operator=(const Sub24& rhs);
};

struct CArgs {
    Sub24 sub;
    BSFixedString str;
};

} // namespace BSResource

extern bool BSResource_Streamer_ConsumeToSchedule_ModelDB(void* streamer, BSResource::StreamRequest** appDeadHead);
extern BSResource::StreamRequest* BSResource_Streamer_PruneHeadProcessed_ModelDB(void* streamer, BSResource::StreamRequest** appDeadHead);
extern void* BSFixedString_operator_assign(void* dst, const void* src);
extern void* BGSCombinedCellGeometryDB_ModelDB_DBTraits_ArgsType_operator_assign(void* dst, const void* src);
extern void BSTIntrusiveRBTree_Remove_ModelDB(BSResource::StreamRequest* pReq);
extern void BSResource_Streamer_ReleaseRequestList_ModelDB(void* streamer, BSResource::StreamRequest*& arpDeadHead);

inline BSResource::BSFixedString& BSResource::BSFixedString::operator=(const BSResource::BSFixedString& rhs) {
    BSFixedString_operator_assign(this, &rhs);
    return *this;
}
inline BSResource::Sub24& BSResource::Sub24::operator=(const BSResource::Sub24& rhs) {
    BGSCombinedCellGeometryDB_ModelDB_DBTraits_ArgsType_operator_assign(this, &rhs);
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
// src: PC_PDB_2019 0x14036c420
Entry* Streamer::PopBestRequest(CArgs* arArgsResult) {
    Entry* pResult = 0;
    StreamRequest* pdead = 0;

    BSResource_Streamer_ConsumeToSchedule_ModelDB(this, &pdead);
    do {
        {
            AutoLightLock guard(kLock);
            StreamRequest* pReq = BSResource_Streamer_PruneHeadProcessed_ModelDB(this, &pdead);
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
                BSTIntrusiveRBTree_Remove_ModelDB(pReq);
                StreamRequest** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest* oldHead = pdead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pdead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && BSResource_Streamer_ConsumeToSchedule_ModelDB(this, &pdead));

    BSResource_Streamer_ReleaseRequestList_ModelDB(this, pdead);
    return pResult;
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_PopBestRequest_ModelDB

// @f4 0x14036c5e0  bsresource/BSResourceEntryDB.h:947
namespace ns_BSResource_EntryDBBase_PopIfSameOrBetter_BGSCombinedCellGeometryDB {
// Pops streamer requests of at least the given priority and loads them until one load fails to complete
// or the streamer has nothing left; returns whether any request was popped.

// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    // src: PC_PDB_2019 0x141b41ca0
    BSFixedString();
    // src: PC_PDB_2019 0x141b41e60
    ~BSFixedString();

    const char* data;
};

namespace BGSCombinedCellGeometryDB
{
    class Data;

    struct DBTraits
    {
        typedef Data* Value_t;

        struct ArgsType
        {
        };
    };
}

namespace BSResource
{
    template <class T, class Args>
    class Entry
    {
    public:
        typedef Args Args_t;

        uint64_t unk00;
    };

    template <class EntryType, class DB>
    class RHandleType
    {
    public:
        typedef EntryType Entry_t;

        RHandleType() : pEntry(0) {}
        ~RHandleType();

        EntryType* pEntry;
    };

    template <class HandleType, int SIZE>
    class Streamer
    {
    public:
        typedef typename HandleType::Entry_t Entry_t;
        typedef typename Entry_t::Args_t Args_t;

        Entry_t* PopRequestIfSameOrBetter(uint32_t aPriority, Args_t& args);

        uint64_t unk00;
    };

    template <class DBTraitsType>
    class EntryDB;

    template <class DBTraitsType, class DB>
    struct EntryDBTraits
    {
        typedef DBTraitsType DBTraits;
        typedef typename DBTraitsType::Value_t Value_t;

        struct CArgs
        {
            CArgs() : UserArgs() {}

            typename DBTraitsType::ArgsType UserArgs;
            BSFixedString NameText;
        };

        typedef Entry<Value_t, CArgs> Entry_t;
        typedef RHandleType<Entry_t, DB> Handle_t;
    };

    struct EntryDBBaseUtil
    {
        uint64_t unk00;
        uint64_t unk08;
    };

    template <class Traits>
    struct EntryDBBase : public EntryDBBaseUtil, public Traits::DBTraits
    {
        typedef typename Traits::Entry_t Entry_t;
        typedef typename Traits::CArgs CArgs;

    protected:
        bool PopIfSameOrBetter(uint32_t aPriority, bool abSkipIfBusy);

    private:
        bool LoadEntryFromQueue(Entry_t* entry, const CArgs& args, bool abSkipIfBusy);

    public:
        uint64_t unk010;
        uint64_t unk018;
        uint64_t unk020;
        uint64_t unk028;
        uint64_t unk030;
        uint64_t unk038;
        uint64_t unk040;
        uint64_t unk048;
        uint64_t unk050;
        uint64_t unk058;
        uint64_t unk060;
        uint64_t unk068;
        uint64_t unk070;
        uint64_t unk078;
        uint64_t unk080;
        uint64_t unk088;
        uint64_t unk090;
        uint64_t unk098;
        uint64_t unk0A0;
        uint64_t unk0A8;
        uint64_t unk0B0;
        uint64_t unk0B8;
        uint64_t unk0C0;
        uint64_t unk0C8;
        uint64_t unk0D0;
        uint64_t unk0D8;
        uint64_t unk0E0;
        uint64_t unk0E8;
        uint64_t unk0F0;
        uint64_t unk0F8;
        Streamer<typename Traits::Handle_t, 2> EStreamer;  // 0x100
    };
}

// src: PC_PDB_2019 0x14036c5e0
template <class Traits>
bool BSResource::EntryDBBase<Traits>::PopIfSameOrBetter(uint32_t aPriority, bool abSkipIfBusy)
{
    CArgs cargs;
    Entry_t* entry = EStreamer.PopRequestIfSameOrBetter(aPriority, cargs);
    bool popped = entry != 0;
    if (popped && !LoadEntryFromQueue(entry, cargs, abSkipIfBusy)) {
        while ((entry = EStreamer.PopRequestIfSameOrBetter(aPriority, cargs)) != 0) {
            if (LoadEntryFromQueue(entry, cargs, abSkipIfBusy)) {
                break;
            }
        }
    }
    return popped;
}

template bool BSResource::EntryDBBase<
    BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits, BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits > > >::
    PopIfSameOrBetter(uint32_t aPriority, bool abSkipIfBusy);
}   // namespace ns_BSResource_EntryDBBase_PopIfSameOrBetter_BGSCombinedCellGeometryDB

// @f4 0x14036c6d0  bsresource/BSResourceEntryDB.h:947
namespace ns_BSResource_EntryDBBase_PopIfSameOrBetter_ModelDB {
// Layouts from PC_PDB_2019 (credit mathisto). Only what this function touches is modelled.

// BSFixedString.h is layout only (members not declared yet, Q5 flag-only): private copy with ctor/dtor.
namespace BSStringPool { class Entry; }
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSStringPool::Entry* pData;
};

// bsmain/iomanager.h
class IOTask {
public:
    virtual ~IOTask();
    void DecRefCount() {
        int iNewCount = _InterlockedDecrement((long*)&iRefCount);
        if (iNewCount == 0)
            delete this;
    }
    uint64_t iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    uint64_t uiParentAndBlack;
    int iRefCount;
    int eState;
    bool bPausable;
};

// bsmain/queuedfiles.h

class QueuedFile : public IOTask {
public:
    int eContext;
    NiPointer<QueuedFile> spParent;
    QueuedChildren* pChildren;
    unsigned int uiState;
};

enum ENUM_LOD_MULT {};   // enumerators not in the PDB facts; only the zero default is used

namespace BSModelDB {
struct DBTraits {
    struct ArgsType {
        ArgsType()
            : eLODFadeMult(static_cast<ENUM_LOD_MULT>(0)), uiLoadLevel(0), bPrepareAfterLoad(true), bFaceGenModel(false),
              bUseErrorMarker(true), bPerformProcess(true), bCreateFadeNode(false), bLoadTextures(true) {}
        ENUM_LOD_MULT eLODFadeMult;
        unsigned int uiLoadLevel;
        bool bPrepareAfterLoad : 1;
        bool bFaceGenModel : 1;
        bool bUseErrorMarker : 1;
        bool bPerformProcess : 1;
        bool bCreateFadeNode : 1;
        bool bLoadTextures : 1;
    };
};
}

class BGSCombinedCellGeometryDB {
public:
    // LoadTask's own bases (QueuedHandles .. BSQueuedResourceCollectionBase) add nothing this function reads.
    class LoadTask : public QueuedFile {};
    struct ModelDB {
        struct DBTraits {
            struct StorageType;
            struct ArgsType : BSModelDB::DBTraits::ArgsType {
                NiPointer<LoadTask> spOwner;
            };
        };
    };
};

namespace BSResource {
class Location;

struct EntryDBBaseUtil {
    Location* pRootLocation;
    unsigned int ResourcePriorityBase;
    bool bAllowDeadLoadSkipping;
};

template <class Traits> class EntryDB;
template <class Storage, class Args> class Entry;
template <class EntryT, class DB> class RHandleType;
template <class Handle, unsigned int N> class Streamer;
template <class Traits, class DB> struct EntryDBTraits;
template <class Traits> struct EntryDBBase;

typedef BGSCombinedCellGeometryDB::ModelDB::DBTraits CCGModelTraits;
typedef EntryDB<CCGModelTraits> CCGModelDB;

template <> struct EntryDBTraits<CCGModelTraits, CCGModelDB> {
    struct CArgs {
        CCGModelTraits::ArgsType UserArgs;
        BSFixedString NameText;
    };
};

typedef EntryDBTraits<CCGModelTraits, CCGModelDB> CCGEntryTraits;
typedef Entry<CCGModelTraits::StorageType, CCGEntryTraits::CArgs> CCGEntry;

template <> class Streamer<RHandleType<CCGEntry, CCGModelDB>, 4096> {
public:
    CCGEntry* PopRequestIfSameOrBetter(unsigned int aPriority, CCGEntryTraits::CArgs& arArgs);
};

class DAP;
template <class Storage, class Args, class Policy, unsigned int N> struct EntryCacheTraits;
template <class CacheTraits> class REntryCache;

// bsresource/bsresourceentrycache.h: 128 bytes, placed at +128 in EntryDBBase (so 128-byte aligned).
template <> class __declspec(align(128)) REntryCache<EntryCacheTraits<CCGModelTraits::StorageType, CCGEntryTraits::CArgs, DAP, 64> > {
public:
    unsigned int Ctrl;   // BSTAtomicValue<unsigned int volatile> (no header)
    CCGEntry** ppTable;
    unsigned int TableSize;
    unsigned int TombstoneCount;
    unsigned int Active;
    unsigned int MaxActive;
    unsigned int Misses;
};

template <> struct EntryDBBase<CCGEntryTraits> : EntryDBBaseUtil, CCGModelTraits {
    REntryCache<EntryCacheTraits<CCGModelTraits::StorageType, CCGEntryTraits::CArgs, DAP, 64> > ECache;
    Streamer<RHandleType<CCGEntry, CCGModelDB>, 4096> EStreamer;

protected:
    bool PopIfSameOrBetter(unsigned int aPriority, bool abSkipIfBusy);

private:
    bool LoadEntryFromQueue(CCGEntry* apEntry, const CCGEntryTraits::CArgs& arArgs, bool abSkipIfBusy);
};

// src: PC_PDB_2019 0x14036c6d0
bool EntryDBBase<CCGEntryTraits>::PopIfSameOrBetter(unsigned int aPriority, bool abSkipIfBusy) {
    CCGEntryTraits::CArgs cargs;
    CCGEntry* pEntry = EStreamer.PopRequestIfSameOrBetter(aPriority, cargs);
    bool bResult = pEntry != 0;
    if (bResult && !LoadEntryFromQueue(pEntry, cargs, abSkipIfBusy)) {
        while ((pEntry = EStreamer.PopRequestIfSameOrBetter(aPriority, cargs)) != 0) {
            if (LoadEntryFromQueue(pEntry, cargs, abSkipIfBusy))
                break;
        }
    }
    return bResult;
}
}
}   // namespace ns_BSResource_EntryDBBase_PopIfSameOrBetter_ModelDB

// @f4 0x14036c7e0  bsresource/bsresourcestreamer.h:626
namespace ns_BSResource_Streamer_PopRequestIfSameOrBetter_Data {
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
    uint64_t pad0;
    BSFixedString str;
};

} // namespace BSResource

extern bool BSResource_Streamer_ConsumeToSchedule_Data(void* streamer, BSResource::StreamRequest** appDeadHead);
extern BSResource::StreamRequest* BSResource_Streamer_PruneHeadProcessed_Data(void* streamer, BSResource::StreamRequest** appDeadHead);
extern void* BSFixedString_operator_assign(void* dst, const void* src);
extern void BSTIntrusiveRBTree_Remove_Data(BSResource::StreamRequest* pReq);
extern void BSResource_Streamer_ReleaseRequestList_Data(void* streamer, BSResource::StreamRequest*& arpDeadHead);

inline BSResource::BSFixedString& BSResource::BSFixedString::operator=(const BSResource::BSFixedString& rhs) {
    BSFixedString_operator_assign(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer {
    uint8_t pad00[0x80];
    StreamRequest aRequests[1];
    uint8_t padMid[0x540];
    CArgs aArgs[8];
    LightLock kLock;
    uint8_t padLock[0x8c];
    StreamRequest* pBestNode;
    StreamRequest* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry* PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs* apArgs);
};

// Pops the highest-priority stream request if its priority is at least as urgent as auiPriority.
// src: PC_PDB_2019 0x14036c7e0
Entry* Streamer::PopRequestIfSameOrBetter(uint32_t aPriority, CArgs* arArgsResult) {
    Entry* pResult = 0;
    StreamRequest* pdead = 0;

    BSResource_Streamer_ConsumeToSchedule_Data(this, &pdead);
    do {
        {
            AutoLightLock guard(kLock);
            StreamRequest* pReq = BSResource_Streamer_PruneHeadProcessed_Data(this, &pdead);
            if (pReq && (uint32_t)(pReq->uiKey >> 32) <= aPriority) {
                pResult = pReq->pEntry;
                arArgsResult->str = aArgs[(uint32_t)(pReq - aRequests)].str;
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
                BSTIntrusiveRBTree_Remove_Data(pReq);
                StreamRequest** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest* oldHead = pdead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pdead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && BSResource_Streamer_ConsumeToSchedule_Data(this, &pdead));

    BSResource_Streamer_ReleaseRequestList_Data(this, pdead);
    return pResult;
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_PopRequestIfSameOrBetter_Data

// @f4 0x14036c9b0  bsresource/bsresourcestreamer.h:626
namespace ns_BSResource_Streamer_PopRequestIfSameOrBetter_ModelDB {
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

struct Sub24 {
    uint64_t raw[3];
    Sub24& operator=(const Sub24& rhs);
};

struct CArgs {
    Sub24 sub;
    BSFixedString str;
};

} // namespace BSResource

extern bool BSResource_Streamer_ConsumeToSchedule_ModelDB(void* streamer, BSResource::StreamRequest** appDeadHead);
extern BSResource::StreamRequest* BSResource_Streamer_PruneHeadProcessed_ModelDB(void* streamer, BSResource::StreamRequest** appDeadHead);
extern void* BSFixedString_operator_assign(void* dst, const void* src);
extern void* BGSCombinedCellGeometryDB_ModelDB_DBTraits_ArgsType_operator_assign(void* dst, const void* src);
extern void BSTIntrusiveRBTree_Remove_ModelDB(BSResource::StreamRequest* pReq);
extern void BSResource_Streamer_ReleaseRequestList_ModelDB(void* streamer, BSResource::StreamRequest*& arpDeadHead);

inline BSResource::BSFixedString& BSResource::BSFixedString::operator=(const BSResource::BSFixedString& rhs) {
    BSFixedString_operator_assign(this, &rhs);
    return *this;
}
inline BSResource::Sub24& BSResource::Sub24::operator=(const BSResource::Sub24& rhs) {
    BGSCombinedCellGeometryDB_ModelDB_DBTraits_ArgsType_operator_assign(this, &rhs);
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

    Entry* PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs* apArgs);
};

// Pops the highest-priority stream request if its priority is at least as urgent as auiPriority.
// src: PC_PDB_2019 0x14036c9b0
Entry* Streamer::PopRequestIfSameOrBetter(uint32_t aPriority, CArgs* arArgsResult) {
    Entry* pResult = 0;
    StreamRequest* pdead = 0;

    BSResource_Streamer_ConsumeToSchedule_ModelDB(this, &pdead);
    do {
        {
            AutoLightLock guard(kLock);
            StreamRequest* pReq = BSResource_Streamer_PruneHeadProcessed_ModelDB(this, &pdead);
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
                BSTIntrusiveRBTree_Remove_ModelDB(pReq);
                StreamRequest** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest* oldHead = pdead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pdead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && BSResource_Streamer_ConsumeToSchedule_ModelDB(this, &pdead));

    BSResource_Streamer_ReleaseRequestList_ModelDB(this, pdead);
    return pResult;
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_PopRequestIfSameOrBetter_ModelDB

// @f4 0x14036d950  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:490
namespace ns_BGSCombinedCellGeometryDB_CDX_QueueMaterials {
enum IO_TASK_PRIORITY {};
namespace BSResource {
namespace Archive2 {
struct ClearRegistryEvent;
}
struct FileID {
    unsigned uiFile, uiExt;
    FileID() : uiFile(0), uiExt(0) {}
    FileID(unsigned, unsigned);
    FileID &operator=(const FileID &rhs) {
        const uint64_t key = rhs.Key();
        uiFile = unsigned(key);
        uiExt = unsigned(key >> 32);
        return *this;
    }
    uint64_t Key() const { return uiFile | (uint64_t(uiExt) << 32); }
};
struct ID : public FileID {
    unsigned uiDir;
    ID() : uiDir(0) {}
    ID(unsigned dir, unsigned file, unsigned ext) : FileID(file, ext), uiDir(dir) {}
    ID &operator=(const ID &rhs) {
        uiDir = rhs.uiDir;
        FileID::operator=(rhs);
        return *this;
    }
};
bool EnableSignalOnPrefetch(bool);
}
class QueuedFile {
  public:
    virtual ~QueuedFile();
    unsigned char schedulingData[0x28];
    volatile long iRefCount;
    void QueueMe();
};
namespace BSMaterialDB {
class QueuedHandles : public QueuedFile {
  public:
    unsigned char requestData[0xd0 - 0x38];
    void *operator new(size_t bytes) { return MemoryManager::Instance().Allocate(bytes, 0, false); }
    QueuedHandles(IO_TASK_PRIORITY, QueuedFile *);
    void AddRequest(const BSResource::ID &, bool);
};
}
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class RefPolicy> class BSTSmartPointer {
  public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() {
        if (pPtr && !_InterlockedDecrement(&pPtr->iRefCount))
            delete pPtr;
    }
    BSTSmartPointer &operator=(T *rhs) {
        if (rhs != pPtr) {
            T *old = pPtr;
            if (rhs)
                _InterlockedIncrement(&rhs->iRefCount);
            pPtr = rhs;
            if (old && !_InterlockedDecrement(&old->iRefCount))
                delete old;
        }
        return *this;
    }
    T *operator->() const { return pPtr; }
    T *pPtr;
};
template <class T> class BSAutoQueuedResourceCollection {
  public:
    BSAutoQueuedResourceCollection(QueuedFile *parent, IO_TASK_PRIORITY priority)
        : pParent(parent), ePriority(priority) {}
    virtual ~BSAutoQueuedResourceCollection() {
        if (spCollection.pPtr)
            spCollection.pPtr->QueueMe();
    }
    const BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> &operator->() {
        if (!spCollection.pPtr)
            spCollection = new T(ePriority, pParent);
        return spCollection;
    }
    BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> spCollection;
    QueuedFile *pParent;
    IO_TASK_PRIORITY ePriority;
};
namespace BSTextureDB {
struct TextureIDs {
    BSResource::FileID id;
};
} // namespace BSTextureDB

extern unsigned BSMaterialDB_MaterialIDBGSM_uiExt, BSMaterialDB_MaterialIDBGEM_uiExt, BSModelDB_NifExt_uiExt, BSStaticTriShapeDB_ExtC_uiExt, BSPrecomputedVisibility_BSVisDB_VisID_uiExt;
namespace BGSCombinedCellGeometryDB {
class CDXInfoKey {
  public:
    uint64_t HighBits, LowBits;
    CDXInfoKey() : HighBits(0), LowBits(0) {}
    CDXInfoKey(const CDXInfoKey &cell, int type)
        : HighBits((cell.HighBits & ~uint64_t(127)) | type), LowBits(0) {}
    bool operator==(const CDXInfoKey &other) const {
        return (HighBits == other.HighBits) & (LowBits == other.LowBits);
    }
    bool operator>(const CDXInfoKey &other) const {
        return (HighBits > other.HighBits) | ((HighBits == other.HighBits) & (LowBits > other.LowBits));
    }
    bool operator<(const CDXInfoKey &other) const {
        return (HighBits < other.HighBits) | ((HighBits == other.HighBits) & (LowBits < other.LowBits));
    }
    static unsigned TypeToExt(unsigned type) {
        unsigned ext = 0;
        switch (type) {
        case 3:
        case 4:
            ext = BSTSingletonImplicit<BSTextureDB::TextureIDs>::QInstance().id.uiExt;
            break;
        case 1:
            ext = BSMaterialDB_MaterialIDBGSM_uiExt;
            break;
        case 2:
            ext = BSMaterialDB_MaterialIDBGEM_uiExt;
            break;
        case 5:
            ext = BSModelDB_NifExt_uiExt;
            break;
        case 0:
            ext = BSStaticTriShapeDB_ExtC_uiExt;
            break;
        case 7:
            ext = BSPrecomputedVisibility_BSVisDB_VisID_uiExt;
            break;
        }
        return ext;
    }
    void GetResourceID(BSResource::ID &id) {
        unsigned ext = TypeToExt(unsigned(HighBits & 127));
        const uint64_t file = LowBits;
        id = BSResource::ID(unsigned(file >> 32), unsigned(file), ext);
    }
};
} // namespace BGSCombinedCellGeometryDB
namespace BSBTreeFile {
template <class KEY, unsigned PAGE_SIZE> struct PageBasics {
    enum { LEAF = 0x80000000, MAX_KEYS = (PAGE_SIZE - 4) / (sizeof(KEY) + 8) };
    struct InteriorNode {
        KEY Keys[MAX_KEYS];
        uint64_t Children[MAX_KEYS + 1];
        unsigned char reserved[PAGE_SIZE - 4 - MAX_KEYS * (sizeof(KEY) + 8) - 8];
        unsigned uiCount;
    };
};

template <class T, class KEY, unsigned PAGE_SIZE> struct PGFSEDL : PageBasics<KEY, PAGE_SIZE> {
    enum { MAX_ENTRIES = (PAGE_SIZE - 4) / sizeof(T) };

    struct LeafNode {
        T Entries[MAX_ENTRIES];
        unsigned char reserved[PAGE_SIZE - 4 - MAX_ENTRIES * sizeof(T)];
        unsigned uiCount;
    };
};
template <class PAGER, class IMPL, unsigned MAX_DEPTH> class BPTree : public IMPL {
  public:
    typedef typename IMPL::InteriorNode InteriorNode;
    typedef typename IMPL::LeafNode LeafNode;
    struct PagePtr {
        void *pPage;
        uint64_t uiIndex;
    };
    struct Cursor {
        PagePtr Pages[MAX_DEPTH];
        unsigned Positions[MAX_DEPTH];
        unsigned uiDepth;
    };

    static InteriorNode *AsInterior(void *apPage) {
        InteriorNode *pNode = static_cast<InteriorNode *>(apPage);
        return (pNode->uiCount & IMPL::LEAF) ? 0 : pNode;
    }
    bool CursorNext(Cursor &arCursor, BGSCombinedCellGeometryDB::CDXInfoKey &arEntry) const;

    PAGER *pFPol;
    void *pRoot;
    uint64_t uiRootPageIndex;
    unsigned uiActive;
    unsigned uiDepth;
};

} // namespace BSBTreeFile
namespace BGSCombinedCellGeometryDB {
class CDX : public BSTEventSink<BSResource::Archive2::ClearRegistryEvent>,
            public BSTSingletonSDM<CDX, BSTSingletonSDMOpStaticBuffer> {
  public:
    class Pager {};
    typedef BSBTreeFile::BPTree<Pager, BSBTreeFile::PGFSEDL<CDXInfoKey, CDXInfoKey, 4096>, 3> Tree;
    BSReadWriteLock RWLock;
    Pager Pg;
    Tree Tr;

  private:
    void QueueMaterials(Tree::Cursor &, const CDXInfoKey &, IO_TASK_PRIORITY, QueuedFile *);
};

typedef CDX::Tree Tree;
typedef Tree::InteriorNode InteriorNode;
typedef Tree::LeafNode LeafNode;

// @f4-second-body 0x1403704a0
bool BSBTreeFile_PGFSEDL_Search_BGSCombinedCellGeometryDB(const LeafNode *leaf, const CDXInfoKey &key, unsigned &position) {
    unsigned count = leaf->uiCount & 0x7fffffff;
    unsigned lo = 0, hi = count;
    while (lo < hi) {
        unsigned mid = (lo + hi) >> 1;
        if (!(key > leaf->Entries[mid]))
            hi = mid;
        else
            lo = mid + 1;
    }
    position = hi;
    return hi < count && leaf->Entries[hi] == key;
}
// CursorGoto reads the tree through its first argument and updates the cursor in place.
// @f4-second-body 0x1403694a0
bool BSBTreeFile_BPTree_CursorGoto_BGSCombinedCellGeometryDB(const Tree *tree, Tree::Cursor &arCursor, const CDXInfoKey &arKey) {
    unsigned depth = 0;
    bool found = false;
    if (arCursor.Pages[0].pPage != tree->pRoot) {
        arCursor.Pages[0].pPage = tree->pRoot;
        arCursor.Pages[0].uiIndex = tree->uiRootPageIndex;
    }

    do {
        unsigned level = depth;
        void *page = arCursor.Pages[level].pPage;
        InteriorNode *node = Tree::AsInterior(page);
        if (node) {
            unsigned begin = 0, end = node->uiCount;
            while (begin < end) {
                unsigned mid = (end + begin) >> 1;
                const CDXInfoKey &entry = node->Keys[mid];
                if (arKey == entry) {
                    end = mid;
                    break;
                }
                if (arKey < entry)
                    end = mid;
                else
                    begin = mid + 1;
            }
            arCursor.Positions[level] = end;
            ++depth;
            if (arCursor.Pages[depth].uiIndex != node->Children[end]) {
                arCursor.Pages[depth].pPage = reinterpret_cast<void *>(node->Children[end]);
                arCursor.Pages[depth].uiIndex = node->Children[end];
            }
        } else {
            found = BSBTreeFile_PGFSEDL_Search_BGSCombinedCellGeometryDB(static_cast<LeafNode *>(page), arKey, arCursor.Positions[level]);
            ++depth;
        }
    } while (depth < tree->uiDepth);
    arCursor.uiDepth = depth;
    return found;
}
// src: PC_PDB_2019 0x14036d950
void CDX::QueueMaterials(Tree::Cursor &aCursor, const CDXInfoKey &aCellKey, IO_TASK_PRIORITY aePriority,
                         QueuedFile *apParent) {
    CDXInfoKey workingKey;
    BSResource::ID workingID;
    BSAutoQueuedResourceCollection<BSMaterialDB::QueuedHandles> task(apParent, aePriority);
    const bool previous = BSResource::EnableSignalOnPrefetch(false);
    enum MaterialType { FirstMaterial = 1, LastMaterial = 2 };
    for (MaterialType type = FirstMaterial; unsigned(type) <= LastMaterial; type = MaterialType(type + 1)) {
        const CDXInfoKey startKey(aCellKey, type);
        BSBTreeFile_BPTree_CursorGoto_BGSCombinedCellGeometryDB(&Tr, aCursor, startKey);
        while (Tr.CursorNext(aCursor, workingKey) && workingKey.HighBits == startKey.HighBits) {
            workingKey.GetResourceID(workingID);
            task->AddRequest(workingID, false);
        }
    }
    BSResource::EnableSignalOnPrefetch(previous);
}
}
}   // namespace ns_BGSCombinedCellGeometryDB_CDX_QueueMaterials

// @f4 0x14036df80  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:549
namespace ns_BGSCombinedCellGeometryDB_CDX_Register {
// src: PC_PDB_2019 0x14036df80


class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() { if (pLock) pLock->UnlockWrite(); }

    BSReadWriteLock* pLock;
};

namespace BSResource {

enum ErrorCode {
    RC_NONE = 0
};

class Stream {
public:
    virtual ~Stream() throw();
    virtual ErrorCode DoOpen() throw();
    virtual void vf02() throw();
    virtual void vf03() throw();
    virtual void vf04() throw();
    virtual void vf05() throw();
    virtual void vf06() throw();
    virtual ErrorCode DoRead(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64 auiOffset, unsigned __int64& auiRead) throw();

    void IncRef()
    {
        unsigned int uiOld;
        do {
            uiOld = uiFlags;
        } while ((unsigned int)_InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), uiOld | 8, uiOld) != uiOld);
    }
    void DecRef()
    {
        unsigned int uiOld = uiFlags;
        unsigned int uiPrev;
        unsigned int uiNew;
        do {
            uiPrev = uiOld;
            uiNew = uiOld - 0x1000;
            uiOld = (unsigned int)_InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), uiNew, uiOld);
        } while (uiOld != uiPrev);
        if ((uiNew & 0xfffff000) == 0)
            delete this;
    }
    ErrorCode Open()
    {
        IncRef();
        return DoOpen();
    }
    ErrorCode Read(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64 auiOffset, unsigned __int64& auiRead)
    {
        if (uiFlags & 1)
            return (ErrorCode)1;
        return DoRead(apBuffer, auiBytes, auiOffset, auiRead);
    }

    unsigned int uiSize;      // 08
    unsigned int uiFlags;     // 0c
};

template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() { if (pObject) pObject->DecRef(); }
    T* operator->() const { return pObject; }

    T* pObject;
};

class Location {
public:
    virtual void vf00() throw();
    virtual void vf01() throw();
    virtual void vf02() throw();
    virtual ErrorCode DoCreateStream(const char* apName, BSTSmartPointer<Stream>& arStream, Location*& arLocation, bool abWritable, void* apExtra) throw();
};

void GetLocationRoot(Location*& arRoot, bool abCreate) throw();

}

namespace BGSCombinedCellGeometryDB {

class CDXInfoKey {
public:
    union {
        unsigned __int64 uiKey;   // 00
        struct {
            unsigned int uiCellID;    // 00
            unsigned short usX;       // 04
            unsigned char ucY;        // 06
            unsigned char ucFile;     // 07
        };
    };
    unsigned __int64 uiData;      // 08
};

}

namespace BSBTreeFile {

template <class K, class V, unsigned int PAGE>
struct PGFSEDL {
};

template <class PAGER, class FMT, unsigned int DEPTH>
class BPTree {
public:
    struct PageRef {
        PageRef() : uiPage(0), pData(0) {}
        unsigned __int64 uiPage;   // 00
        void* pData;               // 08
    };

    struct Cursor {
        Cursor() : uiDepth(0) { memset(uiIndex, 0, sizeof(uiIndex)); }
        void Clear()
        {
            if (uiDepth) {
                unsigned int i = uiDepth - 1;
                do {
                    kPath[i].pData = 0;
                    uiIndex[i] = 0;
                } while (i-- != 0);
            }
        }

        PageRef kPath[DEPTH];          // 00
        unsigned int uiIndex[DEPTH];   // 30
        unsigned int uiDepth;          // 3c
    };

    __declspec(noalias) bool CursorGoto(Cursor& arCursor, const BGSCombinedCellGeometryDB::CDXInfoKey& arKey) const throw();
    __declspec(noalias) bool CursorInsertAt(Cursor& arCursor, const BGSCombinedCellGeometryDB::CDXInfoKey& arKey, BGSCombinedCellGeometryDB::CDXInfoKey& arValue, bool abFound) throw();
};

}

namespace BGSCombinedCellGeometryDB {

class CDX {
public:
    class Pager {
    public:
        unsigned int unk00;
    };

    struct Header {
        unsigned int uiMagic;   // 00
        unsigned int uiCount;   // 04
    };

    void Register(const char* apNameText, unsigned __int64 aTESFileIndex);

    void* pSinkVtbl;                 // 00
    unsigned int unk08;              // 08
    BSReadWriteLock RWLock;          // 0c
    Pager Pg;                        // 14 (padded)
    BSBTreeFile::BPTree<Pager, BSBTreeFile::PGFSEDL<CDXInfoKey, CDXInfoKey, 4096>, 3> Tr;   // 18
};

void CDX::Register(const char* apNameText, unsigned __int64 aTESFileIndex)
{
    typedef BSBTreeFile::BPTree<Pager, BSBTreeFile::PGFSEDL<CDXInfoKey, CDXInfoKey, 4096>, 3> Tree;

    BSResource::BSTSmartPointer<BSResource::Stream> spstream;
    BSResource::Location* plocation = 0;
    BSResource::GetLocationRoot(plocation, false);
    if (apNameText && plocation->DoCreateStream(apNameText, spstream, plocation, false, 0) == BSResource::RC_NONE
        && spstream->Open() == BSResource::RC_NONE) {
        Header hdr;
        hdr.uiMagic = 0;
        hdr.uiCount = 0;
        Tree::Cursor cursor = Tree::Cursor();
        unsigned __int64 read = 0;
        if (spstream->Read(&hdr, sizeof(hdr), 0, read) == BSResource::RC_NONE && hdr.uiMagic == 'xdcb') {
            unsigned int uiMax = hdr.uiCount > 0x10000 ? 0x10000 : hdr.uiCount;
            MemoryManager::AutoScrapBuffer scratch(uiMax * sizeof(CDXInfoKey), 8);
            CDXInfoKey* buff = static_cast<CDXInfoKey*>(scratch.pPtr);
            BSAutoWriteLock kLock(&RWLock);
            unsigned __int64 uiOffset = read;
            unsigned __int64 uiFileBits = aTESFileIndex << 56;
            unsigned int uiLeft = hdr.uiCount;
            unsigned int uiCount = uiLeft < uiMax ? uiLeft : uiMax;
            while (uiLeft) {
                if (spstream->Read(buff, uiCount * sizeof(CDXInfoKey), uiOffset, read) == BSResource::RC_NONE) {
                    for (unsigned int i = 0; i < uiCount; ++i) {
                        if (buff[i].uiKey & 0xff00000000000000ull) {
                            buff[i].ucFile = 0;
                            buff[i].uiKey |= uiFileBits;
                        }
                    }
                    CDXInfoKey kValue;
                    for (unsigned int i = 0; i < uiCount; ++i) {
                        bool bFound = Tr.CursorGoto(cursor, buff[i]);
                        Tr.CursorInsertAt(cursor, buff[i], kValue, bFound);
                    }
                    uiOffset += read;
                } else {
                    uiLeft = uiCount;
                }
                uiLeft -= uiCount;
                uiCount = uiLeft < uiMax ? uiLeft : uiMax;
            }
            cursor.Clear();
        }
    }
}

}
}   // namespace ns_BGSCombinedCellGeometryDB_CDX_Register

// @f4 0x14036e6b0  bsresource/bsresourcestreamer.h:289
namespace ns_BSResource_Streamer_ReleaseRequest_Data {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace BGSCombinedCellGeometryDB { struct DBTraits {}; class Data; }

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
template <class HandleT, uint32_t M>
struct StreamerTraits {
    struct StreamRequest {
        uint8_t unk00[0x18];
        StreamRequest* pNext;
        uint8_t unk20[0x18];
        HandleT hEntry;
    };
};
typedef Entry<BGSCombinedCellGeometryDB::Data*, EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits, EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BGSCombinedCellGeometryDB::DBTraits> > TargetHandle;
template <>
class EntryDB<BGSCombinedCellGeometryDB::DBTraits> {
public:
    uint8_t unk00[0x980];
    EntryBucketQueue<TargetEntry, 128> ReleaseQueue;
};
}

namespace BSTLocklessQueue {
template <class T, uint32_t M, uint32_t Z>
class PtrMultiProdCons {
public:
    uint8_t unk00[0x280];
    void Add(T* apItem);
};
}

extern "C" BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}

template <class HandleT, uint32_t M>
class Streamer {
public:
    typedef typename StreamerTraits<HandleT, M>::StreamRequest ReqT;
    struct RequestArgs {
        uint64_t UserArgs;
        BSFixedString NameText;
    };
    uint8_t unk00[0x80];
    ReqT aRequests[M];
    uint8_t unkGap1[0x280];
    BSTLocklessQueue::PtrMultiProdCons<ReqT, M * 2, 0> kFreeQueue;
    RequestArgs aArgs[M];

    __forceinline void ReleaseRequestImpl(ReqT* apReq) {
        BSResource::TargetHandle hTmp;
        hTmp.pEntry = apReq->hEntry.pEntry;
        apReq->hEntry.pEntry = 0;
        uint32_t uiIdx = static_cast<uint32_t>(apReq - aRequests);
        aArgs[uiIdx].~RequestArgs();
        kFreeQueue.Add(apReq);
    }

    void ReleaseRequest(ReqT* apReq);
};
}

// src: PC_PDB_2019 0x14036e6b0
template <>
void BSResource::Streamer<BSResource::TargetHandle, 2>::ReleaseRequest(
    BSResource::StreamerTraits<BSResource::TargetHandle, 2>::StreamRequest* apReq)
{
    ReleaseRequestImpl(apReq);
}
}   // namespace ns_BSResource_Streamer_ReleaseRequest_Data

// @f4 0x14036e750  bsresource/bsresourcestreamer.h:298
namespace ns_BSResource_Streamer_ReleaseRequestList_Data {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace BGSCombinedCellGeometryDB { struct DBTraits {}; class Data; }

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
template <class HandleT, uint32_t M>
struct StreamerTraits {
    struct StreamRequest {
        uint8_t unk00[0x18];
        StreamRequest* pNext;
        uint8_t unk20[0x18];
        HandleT hEntry;
    };
};
typedef Entry<BGSCombinedCellGeometryDB::Data*, EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits, EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BGSCombinedCellGeometryDB::DBTraits> > TargetHandle;
template <>
class EntryDB<BGSCombinedCellGeometryDB::DBTraits> {
public:
    uint8_t unk00[0x980];
    EntryBucketQueue<TargetEntry, 128> ReleaseQueue;
};
}

namespace BSTLocklessQueue {
template <class T, uint32_t M, uint32_t Z>
class PtrMultiProdCons {
public:
    uint8_t unk00[0x280];
    void Add(T* apItem);
};
}

extern "C" BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}

template <class HandleT, uint32_t M>
class Streamer {
public:
    typedef typename StreamerTraits<HandleT, M>::StreamRequest ReqT;
    struct RequestArgs {
        uint64_t UserArgs;
        BSFixedString NameText;
    };
    uint8_t unk00[0x80];
    ReqT aRequests[M];
    uint8_t unkGap1[0x280];
    BSTLocklessQueue::PtrMultiProdCons<ReqT, M * 2, 0> kFreeQueue;
    RequestArgs aArgs[M];

    __forceinline void ReleaseRequestImpl(ReqT* apReq) {
        BSResource::TargetHandle hTmp;
        hTmp.pEntry = apReq->hEntry.pEntry;
        apReq->hEntry.pEntry = 0;
        uint32_t uiIdx = static_cast<uint32_t>(apReq - aRequests);
        aArgs[uiIdx].~RequestArgs();
        kFreeQueue.Add(apReq);
    }

    void ReleaseRequestList(ReqT*& apHead);
};
}

// src: PC_PDB_2019 0x14036e750
template <>
void BSResource::Streamer<BSResource::TargetHandle, 2>::ReleaseRequestList(
    BSResource::StreamerTraits<BSResource::TargetHandle, 2>::StreamRequest*& apHead)
{
    typedef BSResource::StreamerTraits<BSResource::TargetHandle, 2>::StreamRequest ReqT;
    ReqT* pCur = apHead;
    while (pCur) {
        ReqT* pNext = pCur->pNext;
        ReleaseRequestImpl(pCur);
        pCur = pNext;
    }
    apHead = 0;
}
}   // namespace ns_BSResource_Streamer_ReleaseRequestList_Data

// @f4 0x140371380  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:1829
namespace ns_BGSCombinedCellGeometryDB_Unpacker_Thread_ThreadProc {
extern "C" {
__declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* hHandle, unsigned long dwMilliseconds);
__declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* hHandle, unsigned long dwMilliseconds, int bAlertable);
__declspec(dllimport) int __stdcall ReleaseSemaphore(void* hSemaphore, long lReleaseCount, long* lpPreviousCount);
__declspec(dllimport) int __stdcall SetEvent(void* hEvent);
}

class NiNode;

// src: reasoned (Gamebryo NiObject type queries; MSVC orders the IsNode overloads in reverse)
class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
};

class NiAVObject : public NiObject
{
};



template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();
    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;              // 0x8
    unsigned short m_usMaxSize; // 0x10
    unsigned short m_usSize;    // 0x12
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

class NiNode : public NiAVObject
{
public:
    unsigned char pad_0010[0x110];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;   // 0x120
};

namespace BSGraphics
{
    class Context;
    class Renderer
    {
    public:
        void SetContext(Context* pContext);
    };
}

extern BSGraphics::Renderer BSGraphics_gRenderer;

namespace BSVisit
{
    enum BSVisitControl { BS_VISIT_CONTINUE, BS_VISIT_STOP };
}

namespace BGSCombinedCellGeometryDB
{
    class LoadTask
    {
    public:
        virtual ~LoadTask();
        unsigned int DecRefCount() { unsigned int uiCount = _InterlockedDecrement(&m_refCount); if (!uiCount) delete this; return uiCount; }
        void ProcessTriShape(BSTriShape* pTriShape);

        unsigned char pad_0008[0x28];
        long m_refCount;              // 0x30
        unsigned int m_eState;        // 0x34
        unsigned char pad_0038[0xf4];
        long m_iPendingUnpacks;       // 0x12c
        long m_iFinishedUnpacks;      // 0x130
    };

    namespace Unpacker
    {
        struct Data
        {
            NiPointer<NiAVObject> spRoot;
            NiPointer<LoadTask> spTask;
        };

        class DataQueue
        {
        public:
            virtual ~DataQueue();
            virtual bool Push(const Data& kData);
            virtual bool TryPush(const Data& kData);
            virtual bool Pop(Data& kData);
            virtual bool TryPop(Data& kData);
        };

        class ThreadData : public DataQueue
        {
        public:
            unsigned char pad_0008[0x604f8];
            void* hWorkSemaphore;     // 0x60500
            void* hQueueSemaphore;    // 0x60508
            void* hPausedEvent;       // 0x60510
            void* hResumeEvent;       // 0x60518
            unsigned char pad_60520[0x28];
            long iThreadCount;        // 0x60548
            long iRunningCount;       // 0x6054c
            unsigned char pad_60550[0x4];
            volatile bool bPause;              // 0x60554
            volatile bool bQuit;               // 0x60555
        };

        class BSThread
        {
        public:
            virtual ~BSThread();
            virtual unsigned int ThreadProc();
            unsigned char pad_0008[0x48];
        };

        class Thread : public BSThread
        {
        public:
            virtual unsigned int ThreadProc();

            ThreadData* pData;   // 0x50
        };
    }
}

// The visitor ThreadProc hands each unpacked geometry to.
struct Lambda
{
    BGSCombinedCellGeometryDB::LoadTask* pTask;
    BSVisit::BSVisitControl operator()(BSGeometry* pGeometry) const;
};

inline BSVisit::BSVisitControl Lambda::operator()(BSGeometry* pGeometry) const
{
    BGSCombinedCellGeometryDB::LoadTask* pLoadTask = pTask;
    if (pLoadTask->m_eState != 6)
    {
        BSTriShape* pTriShape = pGeometry->IsTriShape();
        if (pTriShape)
            pLoadTask->ProcessTriShape(pTriShape);
    }
    return BSVisit::BS_VISIT_CONTINUE;
}

// BSVisit::TraverseScenegraphGeometries<lambda>
BSVisit::BSVisitControl BSVisit_TraverseScenegraphGeometries_lambda_1fdfd578(NiAVObject* pObject, Lambda& kVisitor)
{
    BSVisit::BSVisitControl eControl = BSVisit::BS_VISIT_CONTINUE;
    if (pObject)
    {
        BSGeometry* pGeometry = pObject->IsGeometry();
        if (pGeometry)
        {
            eControl = kVisitor(pGeometry);
        }
        else
        {
            NiNode* pNode = pObject->IsNode();
            if (pNode)
            {
                unsigned int uiCount = pNode->m_kChildren.GetSize();
                for (unsigned int i = 0; i < uiCount && eControl != BSVisit::BS_VISIT_STOP; ++i)
                    eControl = BSVisit_TraverseScenegraphGeometries_lambda_1fdfd578(pNode->m_kChildren.GetAt(i), kVisitor);
            }
        }
    }
    return eControl;
}

// src: PC_PDB_2019 0x140371380
unsigned int BGSCombinedCellGeometryDB::Unpacker::Thread::ThreadProc()
{
    BSGraphics_gRenderer.SetContext(0);
    _InterlockedIncrement(&pData->iThreadCount);
    _InterlockedIncrement(&pData->iRunningCount);
    while (!pData->bQuit)
    {
        WaitForSingleObject(pData->hWorkSemaphore, 0xffffffff);
        Data data;
        while (!pData->bQuit && !pData->bPause && pData->TryPop(data))
        {
            ReleaseSemaphore(pData->hQueueSemaphore, 1, 0);
            LoadTask* pTask = data.spTask;
            Lambda kVisitor = { pTask };
            BSVisit_TraverseScenegraphGeometries_lambda_1fdfd578(data.spRoot, kVisitor);
            _mm_mfence();
            _InterlockedIncrement(&pTask->m_iFinishedUnpacks);
            _InterlockedDecrement(&pTask->m_iPendingUnpacks);
        }
        if (pData->bPause)
        {
            if (!_InterlockedDecrement(&pData->iRunningCount))
                SetEvent(pData->hPausedEvent);
            WaitForSingleObjectEx(pData->hResumeEvent, 0xffffffff, 0);
            _InterlockedIncrement(&pData->iRunningCount);
        }
    }
    _InterlockedDecrement(&pData->iThreadCount);
    return 0;
}
}   // namespace ns_BGSCombinedCellGeometryDB_Unpacker_Thread_ThreadProc
