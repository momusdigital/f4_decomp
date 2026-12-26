// src/f4staging/f4blk_141c80000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <string.h>
#include <new>

// @f4 0x141c84180
namespace f4m_141c84180 {
struct GridSpec_141c84180
{
    uint64_t count;             
    uint32_t dimB;              
    uint32_t dimC;              
};

struct GridData_141c84180
{
    void* first;                
    void* second;               
};

GridData_141c84180* FUN_141c83bc0(uint64_t count, uint32_t span, uint32_t bytes);

void FUN_141c84180(GridSpec_141c84180* spec, GridData_141c84180** out)
{
    uint64_t count = spec->count;
    uint32_t dimC = spec->dimC;
    uint32_t span = (uint32_t)((count << 2) & 0x3c) * spec->dimB;
    uint32_t bytes = dimC * 2;
    GridData_141c84180* data = FUN_141c83bc0(count, span, bytes);
    memset(data->first, 0, span);
    memset(data->second, 0, bytes);
    *out = data;
}
}   // namespace f4m_141c84180

// @f4 0x141c84200
namespace f4m_141c84200 {
// src: PC_PDB_2019 (BSTSmartPointer<T, RefCountPolicy>)
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	T* operator->() const { return pObject; }

	T* pObject;  // 00
};

namespace BSResource
{
	// src: PC_PDB_2019 (BSResource::ErrorCode)
	enum ErrorCode
	{
		kNone = 0,
		kNotExist = 1,
		kAsyncPending = 6
	};

	// src: PC_PDB_2019 (BSResource::FileID / ID: hashed file name, extension and directory)
	struct FileID
	{
		unsigned int file;  // 00
		unsigned int ext;   // 04
	};

	struct ID : public FileID
	{
		unsigned int uiDir;  // 08
	};

	// src: PC_PDB_2019 (BSResource::Stream; vtable slot 11 is DoPrefetchAt)
	class Stream
	{
	public:
		virtual ~Stream();
		virtual void VirtualSlot01();
		virtual void VirtualSlot02();
		virtual void VirtualSlot03();
		virtual void VirtualSlot04();
		virtual void VirtualSlot05();
		virtual void VirtualSlot06();
		virtual void VirtualSlot07();
		virtual void VirtualSlot08();
		virtual void VirtualSlot09();
		virtual void VirtualSlot10();
		virtual ErrorCode DoPrefetchAt(unsigned __int64 auiBytes, unsigned __int64 auiPos, unsigned int auiPriority) const;

		unsigned int uiTotalSize;  // 08
		unsigned int uiFlags;      // 0C
	};

	template <class T, class CArgs>
	class Entry;

	template <class Traits>
	class EntryDB;

	template <class Traits, class DB>
	struct EntryDBTraits
	{
		struct CArgs;
	};

	template <class E, class DB>
	class RHandleType;
}

namespace BSBTreeFile
{
	// src: PC_PDB_2019 (fixed-size-entry leaf page; the top bit of the count marks a leaf)
	template <class E, class K, unsigned int SIZE>
	struct PGFSEDL
	{
		typedef E EntryType;

		bool IsValidIndex(unsigned int auiIndex) const { return auiIndex < (uiCount & 0x7FFFFFFF); }

		E aEntries[(SIZE - 4) / sizeof(E)];
		unsigned int auiUnused[(SIZE - 4 - ((SIZE - 4) / sizeof(E)) * sizeof(E)) / 4];
		unsigned int uiCount;  // SIZE - 4
	};

	// src: PC_PDB_2019 (BSBTreeFile::BPTree<Pager, Page, DEPTH>)
	template <class Pager, class Page, unsigned int DEPTH>
	class BPTree
	{
	public:
		struct Cursor
		{
			struct Level
			{
				Page* pPage;    // 00
				void* pHandle;  // 08
			};

			Level aLevels[DEPTH];        // 00
			unsigned int auiIndex[DEPTH];  // 30
			unsigned int uiDepth;          // 3C
		};

		bool CursorGoto(Cursor& arCursor, const BSResource::ID& aKey) const;

		bool CursorGetEntry(const Cursor& arCursor, typename Page::EntryType& arEntry) const
		{
			if (arCursor.uiDepth != uiDepth)
			{
				return false;
			}
			const unsigned int uiLevel = uiDepth - 1;
			const Page* pPage = arCursor.aLevels[uiLevel].pPage;
			const unsigned int uiIndex = arCursor.auiIndex[uiLevel];
			const bool bValid = pPage->IsValidIndex(uiIndex);
			if (bValid)
			{
				arEntry = pPage->aEntries[uiIndex];
			}
			return bValid;
		}

		Pager* pPager;              // 00
		unsigned int auiRoot[5];    // 08
		unsigned int uiDepth;       // 1C
	};
}

namespace BSStaticTriShapeDB
{
	struct CpuBuffer;

	// src: PC_PDB_2019 (BSStaticTriShapeDB::Index)
	class Index
	{
	public:
		class Pager;

		struct Entry
		{
			const Entry& operator=(const Entry& arEntry);

			BSResource::ID id;                                   // 00
			unsigned int uiOffset;                               // 0C
			BSTSmartPointer<BSResource::Stream> spStream;        // 10
			unsigned __int64 uiVertexDesc;                       // 18
			unsigned int uiVertices;                             // 20
			unsigned int uiIndices;                              // 24
		};

		typedef BSBTreeFile::BPTree<Pager, BSBTreeFile::PGFSEDL<Entry, BSResource::ID, 4096>, 3> Tree;

		struct CursorWithEntry : public Tree::Cursor
		{
			Entry entry;  // 40
		};

		Tree tree;  // 00
	};

	class Reader : public Index::CursorWithEntry
	{
	public:
		Index* pIndex;  // 68
	};

	// src: PC_PDB_2019 (BSStaticTriShapeDB::DBTraits)
	struct DBTraits
	{
		struct ArgsType
		{
			unsigned __int64 uiVertexDesc;  // 00
			unsigned int uiOffset;          // 08
			unsigned int uiVertices;        // 0C
			unsigned int uiIndices;         // 10
			bool bCreateSRV;                // 14
		};
	};

	typedef BSResource::EntryDB<DBTraits> DB;
	typedef BSResource::Entry<CpuBuffer*, BSResource::EntryDBTraits<DBTraits, DB>::CArgs> DBEntry;
	typedef BSResource::RHandleType<DBEntry, DB> RHandle;

	BSResource::ErrorCode Request(Reader& aReader, const BSResource::ID& aID, RHandle& aResult, unsigned int aPriority, bool abCreateSRV);
}

namespace BSResource
{
	template <>
	class EntryDB<BSStaticTriShapeDB::DBTraits>
	{
	public:
		ErrorCode RequestBypassStreamLookup(const ID& aID, BSStaticTriShapeDB::RHandle& aResult, unsigned int aPriority,
			const BSStaticTriShapeDB::DBTraits::ArgsType& aArgs, const BSTSmartPointer<Stream>& aspStream);

		char cUnknown[0x108];
		unsigned int uiBasePriority;  // 108
	};
}

// BSTSingletonSDM<BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>>::pInstance
extern BSStaticTriShapeDB::DB* DAT_1438ccfd8;

// src: PC_PDB_2019 0x141c84200
BSResource::ErrorCode BSStaticTriShapeDB::Request(Reader& aReader, const BSResource::ID& aID, RHandle& aResult, unsigned int aPriority, bool abCreateSRV)
{
	BSResource::ErrorCode eResult = BSResource::kNotExist;
	if (aReader.pIndex->tree.CursorGoto(aReader, aID) && aReader.pIndex->tree.CursorGetEntry(aReader, aReader.entry))
	{
		Index::Entry& entry = aReader.entry;

		const unsigned __int64 uiVertexDesc = entry.uiVertexDesc;
		const unsigned int uiOffset = entry.uiOffset + aID.file;
		const unsigned int uiVertices = entry.uiVertices;
		const unsigned int uiIndices = entry.uiIndices;

		DBTraits::ArgsType args;
		args.uiVertexDesc = uiVertexDesc;
		args.uiOffset = uiOffset;
		args.uiVertices = uiVertices;
		args.uiIndices = uiIndices;
		args.bCreateSRV = abCreateSRV;
		eResult = DAT_1438ccfd8->RequestBypassStreamLookup(aID, aResult, aPriority, args, entry.spStream);
		if (eResult == BSResource::kAsyncPending && !(entry.spStream->uiFlags & 1))
		{
			const unsigned int uiVertexSize = static_cast<unsigned int>(uiVertexDesc << 2) & 0x3C;
			entry.spStream->DoPrefetchAt(uiVertexSize * uiVertices + uiIndices * sizeof(unsigned short), uiOffset,
				(aPriority << 8) | DAT_1438ccfd8->uiBasePriority);
		}
	}
	return eResult;
}
}   // namespace f4m_141c84200

// @f4 0x141c84380
namespace f4m_141c84380 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Node_141c84380 {
    Node_141c84380* next;
};

extern "C" void FUN_141c84380(void* a, void* b, Node_141c84380** head)
{
    Node_141c84380* node = *head;
    if (node != nullptr) {
        do {
            Node_141c84380* next = node->next;
            if (DAT_1438cce00 != 2U) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, node, false);
            node = next;
        } while (node != nullptr);
    }
}
}   // namespace f4m_141c84380

// @f4 0x141c843e0
namespace f4m_141c843e0 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Node_141c843e0 {
    Node_141c843e0* next;
};

extern "C" void FUN_141c843e0(void* self, Node_141c843e0** head)
{
    Node_141c843e0* node = *head;
    if (node != nullptr) {
        do {
            Node_141c843e0* next = node->next;
            if (DAT_1438cce00 != 2U) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, node, false);
            node = next;
        } while (node != nullptr);
    }
}
}   // namespace f4m_141c843e0

// @f4 0x141c84460
namespace f4m_141c84460 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void FUN_140006840(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_141c84460(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006840((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141c84460

// @f4 0x141c84520
namespace f4m_141c84520 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_141c84520(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141c84520

// @f4 0x141c84540
namespace f4m_141c84540 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_141c84540(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_141c84540

// @f4 0x141c845a0
namespace f4m_141c845a0 {
namespace BSResource {

struct FileID_141c845a0 {
    uint32_t uiFile;
    uint32_t uiExt;
};

struct ID_141c845a0 : public FileID_141c845a0 {
    uint32_t uiDir;
};

struct Entry_141c845a0 {
    ID_141c845a0 id;
    volatile long refCount;
    uint64_t pad10;
    void* pData18;
    void* pData20;
    uint32_t uiFlags28;
    uint32_t pad2c;
};

struct VolInt_141c845a0 {
    volatile long v;
    explicit VolInt_141c845a0(long x) : v(x) {}
};

} // namespace BSResource

extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

extern uint32_t DAT_1436cb110;
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

extern BSResource::Entry_141c845a0* FUN_141c89820(void* self, const BSResource::ID_141c845a0& arID);
extern void FUN_141c8c180(void* self);
extern BSResource::Entry_141c845a0** FUN_141c8ce40(void* self, const BSResource::ID_141c845a0& arID, void* sentinel);
extern void* FUN_141b0efd0(void* memMgr, uint64_t size, uint32_t align, bool aligned);
extern void FUN_141b0f450(void* memMgr, uint32_t* fence);
extern void FUN_141b6cfb0(void* entry, const BSResource::ID_141c845a0& arID);
extern void* FUN_141b7db90(uint32_t size);
extern void FUN_141b7dbe0(void* ptr);

namespace BSResource {

struct REntryCache_141c845a0 {
    volatile long lock;
    uint32_t pad04;
    Entry_141c845a0** pTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint32_t uiGrowThreshold;
    uint32_t uiTotalAllocated;

    void LockRead(uint32_t& spins) {
        int32_t cur = lock & 0x7FFFFFFF;
        VolInt_141c845a0 expected(cur);
        VolInt_141c845a0 desired(cur + 1);
        long prev = _InterlockedCompareExchange(&lock, desired.v, expected.v);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            VolInt_141c845a0 exp2(cur);
            VolInt_141c845a0 des2(cur + 1);
            prev = _InterlockedCompareExchange(&lock, des2.v, exp2.v);
        }
    }

    bool UpgradeToWrite(uint32_t& spins) {
        VolInt_141c845a0 desired((long)0x80000000);
        VolInt_141c845a0 expected(1);
        bool ok = (_InterlockedCompareExchange(&lock, desired.v, expected.v) == 1);
        if (!ok) {
            _InterlockedDecrement(&lock);
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        } else {
            _mm_mfence();
        }
        return ok;
    }

    void UnlockWrite() {
        VolInt_141c845a0 zero(0);
        _mm_mfence();
        _InterlockedExchange(&lock, zero.v);
    }

    static void InsertIntoTable(Entry_141c845a0** table, uint32_t cap, Entry_141c845a0* entry) {
        uint32_t mask = cap - 1;
        uint32_t idx = entry->id.uiFile & mask;
        uint32_t probes = mask;
        do {
            if (!table[idx]) {
                table[idx] = entry;
                probes = 1;
            } else {
                idx = (idx * 5 + 1) & mask;
            }
        } while (--probes != 0);
    }

    Entry_141c845a0* Acquire(const ID_141c845a0& arID, void (&arFunctor)(const Entry_141c845a0&));
};

// Acquires or creates a cached resource entry by ID, growing or purging tombstones as needed.
// src: PC_PDB_2019 0x141c845a0
Entry_141c845a0* REntryCache_141c845a0::Acquire(const ID_141c845a0& arID, void (&arFunctor)(const Entry_141c845a0&)) {
    Entry_141c845a0* pEntry = 0;
    struct { uint32_t n; } uiSpins = { 0 };

    do {
        LockRead(uiSpins.n);
        Entry_141c845a0** ppSlot = FUN_141c8ce40(this, arID, &DAT_1436cb110);
        if (ppSlot) {
            Entry_141c845a0* pFound = *ppSlot;
            uint32_t bTombstone = (pFound == (Entry_141c845a0*)&DAT_1436cb110);
            if (!bTombstone && pFound) {
                _InterlockedIncrement(&pFound->refCount);
                pEntry = pFound;
                _mm_mfence();
                _InterlockedDecrement(&lock);
                continue;
            }
            if (uiCount + 1 < uiGrowThreshold) {
                if (UpgradeToWrite(uiSpins.n)) {
                    pEntry = FUN_141c89820(this, arID);
                    arFunctor(*pEntry);
                    if (uiCapacity > 0x20 && uiTombstones > (uiCapacity >> 1)) {
                        FUN_141c8c180(this);
                        InsertIntoTable(pTable, uiCapacity, pEntry);
                        ++uiCount;
                        ++uiTotalAllocated;
                    } else {
                        *ppSlot = pEntry;
                        uiTombstones -= bTombstone;
                        ++uiCount;
                        ++uiTotalAllocated;
                    }
                    UnlockWrite();
                }
                continue;
            }
        }

        if (UpgradeToWrite(uiSpins.n)) {
            uint32_t oldCap = uiCapacity;
            uint32_t newCap = oldCap + oldCap;
            Entry_141c845a0** newTable = (Entry_141c845a0**)FUN_141b7db90(newCap * 8);
            memset(newTable, 0, (size_t)newCap * 8);
            for (uint32_t i = 0; i < uiCapacity; ++i) {
                Entry_141c845a0* e = pTable[i];
                if (e && e != (Entry_141c845a0*)&DAT_1436cb110) {
                    InsertIntoTable(newTable, newCap, e);
                }
            }
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            Entry_141c845a0* e = (Entry_141c845a0*)FUN_141b0efd0(DAT_1438cc980, sizeof(Entry_141c845a0), 0, false);
            if (e) {
                FUN_141b6cfb0(e, arID);
                e->pData18 = 0;
                e->pData20 = 0;
                e->uiFlags28 = 0;
                pEntry = e;
            } else {
                pEntry = 0;
            }
            arFunctor(*pEntry);
            InsertIntoTable(newTable, newCap, pEntry);
            FUN_141b7dbe0(pTable);
            uiCapacity = newCap;
            pTable = newTable;
            uiTombstones = 0;
            uint32_t newThresh = (newCap * 2) / 3;
            if (newThresh < 16) {
                newThresh = 16;
            }
            ++uiCount;
            ++uiTotalAllocated;
            uiGrowThreshold = newThresh;
            UnlockWrite();
        }
    } while (!pEntry);

    return pEntry;
}

} // namespace BSResource
}   // namespace f4m_141c845a0

// @f4 0x141c84930
namespace f4m_141c84930 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
class MemoryManager {
public:
  void *Allocate(size_t, unsigned, bool);
};
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager *, int *);
void *FUN_141b7db90(unsigned);
void FUN_141b7dbe0(void *);

template <class T> struct BSTAtomicValue {
  T value;
  unsigned compareExchange(T expected, T desired) {
    return _InterlockedCompareExchange((long *)&value, desired, expected);
  }
  void releaseWriter(T desired) {
    _mm_mfence();
    _InterlockedExchange((long *)&value, desired);
  }
  void decrement() { _InterlockedDecrement((long *)&value); }
  void increment() { _InterlockedIncrement((long *)&value); }
};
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
bool FUN_141b71b00(Cursor &, StreamPtr &);
} // namespace SDirectory2
struct EntryBase;
void FUN_141b6cfb0(EntryBase *, const ID &);
struct EntryBase {
  explicit EntryBase(const ID &arID) throw() { FUN_141b6cfb0(this, arID); }

  ID NameID;
  BSTAtomicValue<volatile unsigned> Ctrl;
  StreamPtr pStream;
};

template <class Storage, class Args> struct Entry : EntryBase {
  Entry *pNext;
  Storage Data;
  unsigned UserFlags;
  Entry(const ID &arID) throw()
      : EntryBase(arID), pNext(0), Data(), UserFlags(0) {}
  static void *operator new(size_t size) throw() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
  }
};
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
namespace BSStaticTriShapeDB {
struct CpuBuffer;
struct DBTraits;
} // namespace BSStaticTriShapeDB
namespace BSResource {
typedef EntryCacheTraits<
    BSStaticTriShapeDB::CpuBuffer *,
    EntryDBTraits<BSStaticTriShapeDB::DBTraits,
                  EntryDB<BSStaticTriShapeDB::DBTraits>>::CArgs,
    DAP, 64>
    Traits;
typedef Traits::ResourceEntry ResourceEntry;
typedef REntryCache<Traits> Cache;
template <class E> struct CursorInitializer {
  SDirectory2::Cursor *&cursor;
  void operator()(E &entry) const {
    SDirectory2::FUN_141b71b00(*cursor, entry.pStream);
  }
};
extern ResourceEntry DAT_1436cb110;
ResourceEntry **FUN_141c8ce40(Cache *, const ID &, ResourceEntry *);
ResourceEntry *FUN_141c89820(Cache *, const ID &);
void FUN_141c8c180(Cache *);

// src: PC_PDB_2019 0x141c84930
template <>
template <>
ResourceEntry *Cache::Acquire<CursorInitializer<ResourceEntry>>(
    const ID &arID, const CursorInitializer<ResourceEntry> &arFunctor) {
  ResourceEntry *result = 0;
  BSSafeSleep spins;
  do {
    AcquireReadCtrl(spins);
    ResourceEntry **slot = FUN_141c8ce40(this, arID, &DAT_1436cb110);
    ResourceEntry *old = 0;
    unsigned reused = 0;
    if (slot) {
      old = *slot;
      reused = old == &DAT_1436cb110;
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
      result = FUN_141c89820(this, arID);
      arFunctor(*result);
      if (TableSize > 32 && TombstoneCount > TableSize / 2) {
        FUN_141c8c180(this);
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
          FUN_141b7db90(count * unsigned(sizeof(ResourceEntry *))));
      memset(slots, 0, size_t(count) * sizeof(*slots));
      for (unsigned i = 0; i < TableSize; ++i) {
        ResourceEntry *const &old = ppTable[i];
        if (old && old != &DAT_1436cb110)
          insert(slots, count, old);
      }
      result = new ResourceEntry(arID);
      arFunctor(*result);
      insert(slots, count, result);
      FUN_141b7dbe0(ppTable);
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
}   // namespace f4m_141c84930

// @f4 0x141c84ce0
namespace f4m_141c84ce0 {
// src: PC_PDB_2019 0x141c84ce0

namespace BSResource {

struct FileID {
    uint32_t uiFile;
    uint32_t uiExt;

    __forceinline uint64_t GetValue64() const {
        return (static_cast<uint64_t>(uiExt) << 32) | uiFile;
    }
    __forceinline void SetValue64(uint64_t aVal) {
        uiFile = static_cast<uint32_t>(aVal);
        uiExt = static_cast<uint32_t>(aVal >> 32);
    }
    __forceinline FileID& operator=(const FileID& arOther) {
        SetValue64(arOther.GetValue64());
        return *this;
    }
    __forceinline bool operator==(const FileID& arOther) const {
        return GetValue64() == arOther.GetValue64();
    }
    __forceinline bool operator<(const FileID& arOther) const {
        return GetValue64() < arOther.GetValue64();
    }
    __forceinline bool operator>(const FileID& arOther) const {
        return GetValue64() > arOther.GetValue64();
    }
};

struct ID : FileID {
    uint32_t uiDir;

    __forceinline ID& operator=(const ID& arOther) {
        uiDir = arOther.uiDir;
        FileID::operator=(arOther);
        return *this;
    }
    __forceinline bool operator==(const ID& arOther) const {
        return (uiDir == arOther.uiDir) & FileID::operator==(arOther);
    }
    __forceinline bool operator<(const ID& arOther) const {
        return (uiDir < arOther.uiDir) | ((uiDir == arOther.uiDir) & FileID::operator<(arOther));
    }
    __forceinline bool operator>(const ID& arOther) const {
        return (uiDir > arOther.uiDir) | ((uiDir == arOther.uiDir) & FileID::operator>(arOther));
    }
};

class Stream {
public:
    virtual ~Stream();
    uint32_t pad08;
    long uiRefCount;

    __forceinline void DecRef() {
        long expected = uiRefCount;
        long oldVal;
        long newVal;
        do {
            oldVal = expected;
            newVal = oldVal - 0x1000;
            expected = _InterlockedCompareExchange(&uiRefCount, newVal, oldVal);
        } while (expected != oldVal);
        if ((newVal & 0xfffff000) == 0) {
            delete this;
        }
    }
};

namespace Archive2 {
namespace Index {
class Pager;
struct EntryHeader {
    BSResource::ID NameID;
    uint8_t DataFileIndex;
    uint8_t ChunkCount;
    uint16_t ChunkOffsetOrType;
};
class Entry : public EntryHeader {
public:
    char Buffer[16];
    void* StringName;

    Entry(const Entry& arOther);
    ~Entry();
    Entry& operator=(const Entry& arOther);
    __forceinline const BSResource::ID& GetKey() const { return NameID; }
};
}
}

} // namespace BSResource

namespace BGSCombinedCellGeometryDB {
class CDXInfoKey {
public:
    uint64_t HighBits;
    uint64_t LowBits;

    __forceinline const CDXInfoKey& GetKey() const { return *this; }
    __forceinline bool operator==(const CDXInfoKey& o) const {
        return HighBits == o.HighBits && LowBits == o.LowBits;
    }
    __forceinline bool operator<(const CDXInfoKey& o) const {
        return HighBits < o.HighBits || (HighBits == o.HighBits && LowBits < o.LowBits);
    }
    __forceinline bool operator>(const CDXInfoKey& o) const {
        return HighBits > o.HighBits || (HighBits == o.HighBits && LowBits > o.LowBits);
    }
};
namespace CDX { class Pager; }
} // namespace BGSCombinedCellGeometryDB

namespace BSTextureArray {
class PagerType;
class MasterTexture;

struct Info {
    uint32_t uiWidth;
    uint32_t uiHeight;
    uint32_t uiFormat;
    uint32_t uiUserKey;

    __forceinline uint64_t Low64() const {
        return (static_cast<uint64_t>(uiHeight) << 32) | uiWidth;
    }
    __forceinline uint64_t High64() const {
        return (static_cast<uint64_t>(uiUserKey) << 32) | uiFormat;
    }
    __forceinline bool operator==(const Info& o) const {
        return Low64() == o.Low64() && High64() == o.High64();
    }
    __forceinline bool operator<(const Info& o) const {
        return Low64() <= o.Low64() && (Low64() != o.Low64() || High64() < o.High64());
    }
    __forceinline bool operator>(const Info& o) const {
        return o < *this;
    }
};

namespace MasterTextureDB {
struct Entry {
    Info Key;
    MasterTexture* pValue;

    __forceinline const Info& GetKey() const { return Key; }
};
}

class MasterTexture {
public:
    struct IDToVirtualEntry {
        BSResource::ID ID;
        uint32_t uiVirtualIndex;

        __forceinline const BSResource::ID& GetKey() const { return ID; }
    };
};

} // namespace BSTextureArray

namespace BSGraphics {
struct TextureHeader {
    uint64_t ui64;
};
}

namespace BSTextureStreamer {
class Pager;
struct TextureDescHeader {
    BSResource::ID ID;
    uint8_t ucDataFileIndex;
    uint8_t ucChunkCount;
    uint16_t usChunkOffset;
};
struct ChunkDesc {
    uint64_t uiDataFileOffset;
    uint32_t uiSize;
    uint32_t uiUncompressedSize;
    uint16_t usMipFirst;
    uint16_t usMipLast;
    uint32_t uiPadding;
};
template <class Hdr>
struct NativeDesc : TextureDescHeader {
    Hdr Info;
    ChunkDesc ChunkA[4];
    BSFixedString StreamName;

    NativeDesc(const NativeDesc& arOther);
    const NativeDesc& operator=(const NativeDesc& arOther);

    __forceinline const BSResource::ID& GetKey() const { return ID; }
};
}

namespace BSStaticTriShapeDB {
namespace Index {
class Pager;
struct Entry {
    BSResource::ID NameID;
    uint32_t BaseOffset;
    BSResource::Stream* Stream;
    uint64_t VertexDesc;
    uint32_t VertexCount;
    uint32_t IndexCount;

    Entry(const Entry& arOther);
    __forceinline ~Entry() {
        if (Stream) {
            Stream->DecRef();
        }
    }
    __forceinline const BSResource::ID& GetKey() const { return NameID; }
};
}
}

namespace BSBTreeFile {

template <class Pager, class NodePolicy, uint32_t MAX_DEPTH>
class BPTree {
public:
    struct NOOPFunctor {
        template <class T>
        __forceinline void operator()(T&) {}
    };
};

template <class Key, uint32_t PAGE_SIZE>
struct PageBasics {
    static const uint32_t FooterOffset = PAGE_SIZE - sizeof(uint32_t);
    static const uint32_t MaxInteriorKeys = ((PAGE_SIZE - 12U) / (sizeof(Key) + sizeof(uint64_t))) & ~1U;
    static const uint32_t HalfInteriorKeys = MaxInteriorKeys / 2;

    struct InteriorNode {
        Key KeyA[MaxInteriorKeys];
        uint64_t uiPageIndexA[MaxInteriorKeys + 1];
    };

    static __forceinline uint32_t GetInteriorCount(const InteriorNode* apNode) {
        return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(apNode) + FooterOffset);
    }
    static __forceinline void SetInteriorCount(InteriorNode* apNode, uint32_t auiCount) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(apNode) + FooterOffset) = auiCount;
    }
    static __forceinline uint32_t GetLeafCount(const void* apPage) {
        return *reinterpret_cast<const uint32_t*>(static_cast<const char*>(apPage) + FooterOffset) & 0x7fffffffU;
    }
    static __forceinline void SetLeafCount(void* apPage, uint32_t auiCount) {
        *reinterpret_cast<uint32_t*>(static_cast<char*>(apPage) + FooterOffset) = auiCount | 0x80000000U;
    }

    static void MoveToNode(InteriorNode* __restrict apDest, uint32_t auiDestPos, InteriorNode* __restrict apSrc, uint32_t auiSourcePos, uint32_t auiCount);
    static void ShiftRight(InteriorNode* apNode, uint32_t auiStart, uint32_t auiEnd);
    static void ShiftLeft(InteriorNode* apNode, uint32_t auiStart, uint32_t auiEnd);
    static void MoveLeft(InteriorNode* apNode, uint32_t auiDest, uint32_t auiStart, uint32_t auiCount);
    static void MoveRight(InteriorNode* apNode, uint32_t auiStart, uint32_t auiDest, uint32_t auiCount);
    static bool TryInsertAt(InteriorNode* apNode, const Key& arKey, uint64_t auiPageIndex, uint32_t auiPos);
    static uint32_t QPosForKey(const InteriorNode* apNode, const Key& arKey);
    static void InsertSplit(InteriorNode* __restrict apDest, InteriorNode* __restrict apSrc, Key& arKeySplit, uint64_t auiPageIndex, uint32_t auiPos);
};

template <class Entry, class Key, uint32_t PAGE_SIZE>
struct PGFSEDL : PageBasics<Key, PAGE_SIZE> {
    static const uint32_t MaxLeafEntries = ((PAGE_SIZE - sizeof(uint32_t)) / sizeof(Entry)) & ~1U;
    static const uint32_t HalfEntries = MaxLeafEntries / 2;

    struct LeafNode {
        Entry EntryA[MaxLeafEntries];
    };

private:
    static inline void MoveToNode(LeafNode* __restrict apDest, uint32_t auiDestPos, LeafNode* __restrict apSrc, uint32_t auiSrcPos, uint32_t auiCount) {
        if (auiCount != 0) {
            Entry* pDest = apDest->EntryA + auiDestPos;
            Entry* pSrc = apSrc->EntryA + auiSrcPos;
            size_t bytes = uint32_t(auiCount * uint32_t(sizeof(Entry)));
            memcpy_s(pDest, bytes, pSrc, bytes);
        }
    }
    static __forceinline void ShiftRight(LeafNode* apNode, uint32_t auiStart, uint32_t auiEnd) {
        auiEnd -= auiStart;
        if (auiEnd != 0) {
            Entry* p = apNode->EntryA + auiStart;
            size_t bytes = uint32_t(auiEnd * uint32_t(sizeof(Entry)));
            memmove_s(p + 1, bytes, p, bytes);
        }
    }
    static __forceinline void ShiftLeft(LeafNode* apNode, uint32_t auiStart, uint32_t auiEnd) {
        auiEnd -= auiStart;
        if (auiEnd != 0) {
            Entry* p = apNode->EntryA + auiStart;
            size_t bytes = uint32_t(auiEnd * uint32_t(sizeof(Entry)));
            memmove_s(p, bytes, p + 1, bytes);
        }
    }

public:
    template <class Functor>
    static void ClearEach(LeafNode* apNode, Functor& arFunctor);
    static bool TryRemoveAt(LeafNode* __restrict apNode, Entry& arPrev, uint32_t auiPos, uint32_t& aruiUnderflow);
    static bool Search(const LeafNode* apNode, const Key& arKey, uint32_t& aruiPos);
};

} // namespace BSBTreeFile

namespace BSBTreeFile {
template <>
template <>
void PGFSEDL<BSStaticTriShapeDB::Index::Entry, BSResource::ID, 4096>::ClearEach<BPTree<BSStaticTriShapeDB::Index::Pager, PGFSEDL<BSStaticTriShapeDB::Index::Entry, BSResource::ID, 4096>, 3>::NOOPFunctor>(LeafNode* apNode, BPTree<BSStaticTriShapeDB::Index::Pager, PGFSEDL<BSStaticTriShapeDB::Index::Entry, BSResource::ID, 4096>, 3>::NOOPFunctor& arFunctor) {
    typedef BSStaticTriShapeDB::Index::Entry EntryT;
    uint32_t count = GetLeafCount(apNode);
    for (uint32_t i = 0; i < count; ++i) {
        arFunctor(apNode->EntryA[i]);
        apNode->EntryA[i].~EntryT();
    }
    SetLeafCount(apNode, 0);
}
}
}   // namespace f4m_141c84ce0

// @f4 0x141c84d70
namespace f4m_141c84d70 {
class BSTObjectArenaHeapAlloc
{
public:
    void Deallocate(void* apMemory) const;
};

struct ClearFunctor
{
    void* pCapture;
};

struct BTNode
{
    char pad0[0x320];
    BTNode* pNextBlock;
};

struct BTreePolicy : public BSTObjectArenaHeapAlloc
{
    uint32_t uiSize;
    BTNode* pRoot;
    BTNode* pBlocks;
};

void FUN_141c84f80(BTreePolicy* apPolicy, BTNode** appRoot, ClearFunctor aFunctor, bool abFreeMemory);

struct BTreeHashMap
{
    void* vtable;
    BTreePolicy kPolicy;

    void FUN_141c84d70(ClearFunctor aFunctor, bool abFreeMemory);
};

void BTreeHashMap::FUN_141c84d70(ClearFunctor aFunctor, bool abFreeMemory)
{
    BTreePolicy* pPolicy = &kPolicy;
    FUN_141c84f80(pPolicy, &pPolicy->pRoot, aFunctor, abFreeMemory);
    if (abFreeMemory)
    {
        for (BTNode* pBlock = pPolicy->pBlocks; pBlock; )
        {
            BTNode* pFree = pBlock;
            pBlock = pBlock->pNextBlock;
            pPolicy->Deallocate(pFree);
        }
    }
    pPolicy->uiSize = 0;
}
}   // namespace f4m_141c84d70

// @f4 0x141c84dd0
namespace f4m_141c84dd0 {
extern void FUN_141c84e90(void* self, void* a2, void* arg, bool flag);
extern void FUN_141b137e0(void* self, void* node);

void FUN_141c84dd0(void* self, void* arg, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    FUN_141c84e90(self, base + 0x8, arg, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x10); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x320);
            FUN_141b137e0(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x0) = 0;
}
}   // namespace f4m_141c84dd0

// @f4 0x141c84e30
namespace f4m_141c84e30 {
extern void FUN_141c84f80(void* self, void* a2, void* arg, bool flag);
extern void FUN_141b137e0(void* self, void* node);

void FUN_141c84e30(void* self, void* arg, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    FUN_141c84f80(self, base + 0x8, arg, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x10); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x320);
            FUN_141b137e0(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x0) = 0;
}
}   // namespace f4m_141c84e30

// @f4 0x141c84e90
namespace f4m_141c84e90 {
struct TreeNode
{
    uint64_t unk000;
    uint64_t unk008;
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
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    TreeNode* children[21];
    uint32_t count;
};

struct NodePool
{
    uint32_t unk00;
    uint32_t used;
    uint64_t unk08;
    TreeNode* freeList;
};

void FUN_141b137e0(NodePool* pool, TreeNode* node);

void FUN_141c84e90(NodePool* pool, TreeNode** slot, void* context, bool release)
{
    TreeNode* node = *slot;
    if (node)
    {
        uint32_t n = node->count;
        if (n)
        {
            TreeNode** child = node->children;
            do
            {
                FUN_141c84e90(pool, child, context, release);
                ++child;
                --n;
            } while (n);
            FUN_141c84e90(pool, child, context, release);
        }
        if (release)
        {
            FUN_141b137e0(pool, node);
            pool->used -= 0x14;
        }
        else
        {
            node->children[0] = pool->freeList;
            node->count = 0;
            pool->freeList = node;
        }
    }
    *slot = 0;
}
}   // namespace f4m_141c84e90

// @f4 0x141c84f80
namespace f4m_141c84f80 {
class MemoryManager {
protected:
    static void UpdateInitState(char*, unsigned int*);
public:
    void Deallocate(void* p, bool aligned);
};
extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

class BSTObjectArenaHeapAlloc {
public:
    void Deallocate(void* p) const;
    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
};

struct DataListNode {
    DataListNode* pNext;
};

struct BTEntry {
    uint8_t key[0x18];
    DataListNode* pHead;
    uint8_t pad[0x8];
};

struct BTNode {
    BTEntry Entries[20];
    BTNode* pNodes[21];
    unsigned int uiUsedEntries;
};

struct ClearFunctor {
    uint8_t dummy;
};

struct BTreePolicy : public BSTObjectArenaHeapAlloc {
    BTNode* pRoot;
    BTNode* pAvailNodes;
};

static inline void FreeList(DataListNode* pHead);
class MemoryManagerAccess : public MemoryManager {
public:
    static void Init() { UpdateInitState((char*)&DAT_1438cc980, (unsigned int*)&DAT_1438cce00); }
};
static inline void FreeList(DataListNode* pHead)
{
    while (pHead) {
        DataListNode* pNext = pHead->pNext;
        if (DAT_1438cce00 != 2) {
            MemoryManagerAccess::Init();
        }
        DAT_1438cc980.Deallocate(pHead, false);
        pHead = pNext;
    }
}

// src: PC_PDB_2019 0x141c84f80
void FUN_141c84f80(BTreePolicy* self, BTNode** appNode, ClearFunctor& arFunctor, bool abFreeMemory)
{
    BTNode* pNode = *appNode;
    if (pNode) {
        unsigned int uiCount = pNode->uiUsedEntries;
        if (uiCount) {
            BTNode** ppChild = pNode->pNodes;
            BTEntry* pEntry = pNode->Entries;
            do {
                FUN_141c84f80(self, ppChild, arFunctor, abFreeMemory);
                FreeList(pEntry->pHead);
                ++pEntry;
                ++ppChild;
                --uiCount;
            } while (uiCount);
            FUN_141c84f80(self, ppChild, arFunctor, abFreeMemory);
        }
        if (abFreeMemory) {
            self->Deallocate(pNode);
            self->uiAllocatedSize -= 20;
            *appNode = 0;
        } else {
            pNode->pNodes[0] = self->pAvailNodes;
            pNode->uiUsedEntries = 0;
            self->pAvailNodes = pNode;
            *appNode = 0;
        }
        return;
    }
    *appNode = 0;
}
}   // namespace f4m_141c84f80
