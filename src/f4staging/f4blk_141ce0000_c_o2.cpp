// src/f4staging/f4blk_141ce0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <string.h>
#include <new>
#include <intrin.h>

// @f4 0x141cec5d0
namespace f4m_141cec5d0 {
extern unsigned char DAT_14609a150[];
extern void* DAT_14609a148;
void* FUN_141ce81c0(void*);

void FUN_141cec5d0()
{
    if (DAT_14609a148 == 0)
    {
        DAT_14609a148 = FUN_141ce81c0(DAT_14609a150);
    }
}
}   // namespace f4m_141cec5d0

// @f4 0x141cec600
namespace f4m_141cec600 {
extern unsigned char DAT_14609a150[];
extern void* DAT_14609a148;
void* FUN_141ce81c0(void*);

void FUN_141cec600()
{
    if (DAT_14609a148 == 0)
    {
        DAT_14609a148 = FUN_141ce81c0(DAT_14609a150);
    }
}
}   // namespace f4m_141cec600

// @f4 0x141cec630
namespace f4m_141cec630 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray141cec630 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_141cec630(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray141cec630::FUN_141cec630(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_141cec630

// @f4 0x141cec670
namespace f4m_141cec670 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void FUN_141cec670(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_141cec670(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 32);
}
}   // namespace f4m_141cec670

// @f4 0x141cec6b0
namespace f4m_141cec6b0 {
// src: PC_PDB_2019 0x141cec6b0
//
// Carves the master texture's physical entries out of the engine heap and threads them onto the
// circular free list.

extern "C" char DAT_1438cc980;
extern "C" unsigned int DAT_1438cce00;

class MemoryManager
{
protected:
	static void UpdateInitState(char* pBuffer, unsigned int* puiFence);

public:
	void* Allocate(unsigned __int64 size, unsigned int align, bool zeroed);

	// Carves a block for one engine array out of the shared heap.
	static void* AllocateBlock(unsigned __int64 size)
	{
		if (DAT_1438cce00 != 2)
			UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
	}
};

class BSTextureArray
{
public:
	class MasterTexture
	{
	public:
		class PhysicalEntry
		{
		public:
			PhysicalEntry* pPrev;		// 0x00
			PhysicalEntry* pNext;		// 0x08
			unsigned int uiField10;		// 0x10
			unsigned int iField14;		// 0x14
			unsigned char m_pad[8];		// 0x18

			static void* operator new[](size_t size)
			{
				return MemoryManager::AllocateBlock(size);
			}

			static void operator delete[](void* pMem)
			{
			}
		};

	private:
		void Initialize();

		unsigned char m_pad0[0x170];		// 0x000
		PhysicalEntry* PhysicalEntryA;		// 0x170
		PhysicalEntry* pFree;				// 0x178
		unsigned char m_pad1[0x18];			// 0x180
		unsigned int uiTotalEntry;			// 0x198
	};
};

void BSTextureArray::MasterTexture::Initialize()
{
	PhysicalEntry* pFirst = new PhysicalEntry[uiTotalEntry];
	PhysicalEntryA = pFirst;
	pFirst->pNext = pFirst;
	pFirst->pPrev = pFirst;
	pFree = pFirst;
	pFirst->iField14 = 0xFFFFFFFFu;

	PhysicalEntry* pEntry = pFirst + 1;
	for (unsigned int i = 1; i < uiTotalEntry; ++i, ++pEntry)
	{
		pEntry->uiField10 = 0;
		pEntry->pNext = pFree;
		pEntry->pPrev = pFree->pPrev;
		pFree->pPrev->pNext = pEntry;
		pFree->pPrev = pEntry;
		pEntry->iField14 = 0xFFFFFFFFu;
	}
}
}   // namespace f4m_141cec6b0

// @f4 0x141cec810
namespace f4m_141cec810 {
namespace BSTextureArray {
struct Info {
  unsigned int uiWidth;
  unsigned int uiHeight;
  unsigned int uiFormat;
  unsigned int uiMipCount;
};
namespace MasterTextureDB {
struct Entry {
  Info kInfo;
  unsigned __int64 uiValue;
  Entry(const Entry &arEntry) : kInfo(arEntry.kInfo), uiValue(arEntry.uiValue) {}
};
}
}

namespace BSBTreeFile {
template <class Key, int PAGE_SIZE> struct PageBasics {};

template <class Entry, class Key, int PAGE_SIZE> struct PGFSEDL : public PageBasics<Key, PAGE_SIZE> {
  enum { MAX_ENTRIES = 84, HALF_ENTRIES = 42, LEAF_FLAG = 0x80000000 };
  static const unsigned int ENTRY_SIZE = sizeof(Entry);
  struct LeafNode {
    Entry kEntries[MAX_ENTRIES];
    char cPad[0x1c];
    unsigned int uiCount;
  };
  static void InsertSplit(LeafNode *__restrict apDest, LeafNode *__restrict apSrc, const Entry &arEntry,
                          unsigned int auiPos, Key &arKeySplit);
};
}

// src: PC_PDB_2019 0x141cec810
template <>
void BSBTreeFile::PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>::InsertSplit(
    LeafNode *__restrict apDest, LeafNode *__restrict apSrc, const BSTextureArray::MasterTextureDB::Entry &arEntry,
    unsigned int auiPos, BSTextureArray::Info &arKeySplit) {
  typedef BSTextureArray::MasterTextureDB::Entry Entry;
  if (auiPos < HALF_ENTRIES) {
    memcpy_s(apDest->kEntries, sizeof(Entry) * HALF_ENTRIES, &apSrc->kEntries[HALF_ENTRIES],
             sizeof(Entry) * HALF_ENTRIES);
    unsigned int uiMove = HALF_ENTRIES - auiPos;
    if (uiMove != 0)
      memmove_s(&apSrc->kEntries[auiPos] + 1, uiMove * ENTRY_SIZE, &apSrc->kEntries[auiPos], uiMove * ENTRY_SIZE);
    new (&apSrc->kEntries[auiPos]) Entry(arEntry);
    apSrc->uiCount = LEAF_FLAG | (HALF_ENTRIES + 1);
    apDest->uiCount = LEAF_FLAG | HALF_ENTRIES;
    arKeySplit = apSrc->kEntries[HALF_ENTRIES].kInfo;
  } else {
    auiPos -= HALF_ENTRIES;
    if (auiPos != 0)
      memcpy_s(apDest->kEntries, auiPos * ENTRY_SIZE, &apSrc->kEntries[HALF_ENTRIES], auiPos * ENTRY_SIZE);
    new (&apDest->kEntries[auiPos]) Entry(arEntry);
    unsigned int uiMove = HALF_ENTRIES - auiPos;
    if (uiMove != 0)
      memcpy_s(&apDest->kEntries[auiPos + 1], uiMove * ENTRY_SIZE, &apSrc->kEntries[auiPos + HALF_ENTRIES],
               uiMove * ENTRY_SIZE);
    apSrc->uiCount = LEAF_FLAG | HALF_ENTRIES;
    apDest->uiCount = LEAF_FLAG | (HALF_ENTRIES + 1);
    arKeySplit = apSrc->kEntries[HALF_ENTRIES - 1].kInfo;
  }
}
}   // namespace f4m_141cec810

// @f4 0x141cec9c0
namespace f4m_141cec9c0 {
namespace BSResource {
struct FileID {
    uint32_t uiFile, uiExt;
    FileID(const FileID& other) : uiFile(other.uiFile), uiExt(other.uiExt) {}
    uint64_t GetFileID() const { return (uint64_t(uiExt) << 32) | uiFile; }
    void SetFileID(uint64_t value) { uiFile = uint32_t(value); uiExt = uint32_t(value >> 32); }
};
struct ID : FileID {
    uint32_t uiDir;
    void Set(const ID& id) { uiDir = id.uiDir; SetFileID(id.GetFileID()); }
};
}

namespace BSTextureArray { namespace MasterTexture {
struct IDToVirtualEntry {
    BSResource::ID id;
    unsigned uiVirtualIndex;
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

typedef BSTextureArray::MasterTexture::IDToVirtualEntry VirtualEntry;
// src: PC_PDB_2019 0x141cec9c0
template<>
void PGFSEDL<VirtualEntry, BSResource::ID, 2048>::InsertSplit(LeafNode* __restrict dest, LeafNode* __restrict src, const VirtualEntry& entry, unsigned pos, BSResource::ID& split)
{
    if (pos < Half) {
        CopyEntries(dest->EntryA, src->EntryA + Half, Half);
        const unsigned count = Half - pos;
        if (count) {
            size_t bytes = count * unsigned(sizeof(VirtualEntry));
            VirtualEntry* first = src->EntryA + pos;
            memmove_s(first + 1, bytes, first, bytes);
        }
        new (src->EntryA + pos) VirtualEntry(entry);
        src->SetCount(Half + 1);
        dest->SetCount(Half);
        split.Set(src->EntryA[Half].id);
    } else {
        pos -= Half;
        CopyEntries(dest->EntryA, src->EntryA + Half, pos);
        new (dest->EntryA + pos) VirtualEntry(entry);
        const unsigned count = Half - pos;
        if (count) {
            size_t bytes = count * unsigned(sizeof(VirtualEntry));
            const VirtualEntry* first = src->EntryA + (pos + Half);
            memcpy_s(dest->EntryA + (pos + 1), bytes, first, bytes);
        }
        src->SetCount(Half);
        dest->SetCount(Half + 1);
        split.Set(src->EntryA[Half - 1].id);
    }
}
}
}   // namespace f4m_141cec9c0

// @f4 0x141cecb40
namespace f4m_141cecb40 {
namespace BSResource {
struct FileID {
  unsigned int file;
  unsigned int ext;
  FileID() {}
  FileID(const FileID &a) : file(a.file), ext(a.ext) {}
  unsigned __int64 Key() const { return ((unsigned __int64)ext << 32) | file; }
  FileID &operator=(const FileID &a) {
    unsigned __int64 uiKey = a.Key();
    file = (unsigned int)uiKey;
    ext = (unsigned int)(uiKey >> 32);
    return *this;
  }
};
struct ID : public FileID {
  unsigned int dir;
  ID &operator=(const ID &a) {
    dir = a.dir;
    FileID::operator=(a);
    return *this;
  }
};
}

namespace BSBTreeFile {
template <class Key, unsigned int PAGE_SIZE> struct PageBasics {
  enum { MAX_KEYS = 100, HALF_KEYS = 50 };
  struct InteriorNode {
    Key kKeys[MAX_KEYS];
    unsigned __int64 uiChildren[MAX_KEYS + 1];
    char cPad[0x24];
    unsigned int uiCount;
  };
  static void ShiftRight(InteriorNode *apNode, unsigned int auiStart, unsigned int auiEnd);
  static void MoveToNode(InteriorNode *__restrict apDest, unsigned int auiDestPos, InteriorNode *__restrict apSrc,
                         unsigned int auiSourcePos, unsigned int auiCount);
  static void InsertSplit(InteriorNode *__restrict apDest, InteriorNode *__restrict apSrc, Key &arKeySplit,
                          unsigned __int64 auiPageIndex, unsigned int auiPos);
};
}

// src: PC_PDB_2019 0x141cecb40
template <>
void BSBTreeFile::PageBasics<BSResource::ID, 2048>::InsertSplit(InteriorNode *__restrict apDest,
                                                                InteriorNode *__restrict apSrc,
                                                                BSResource::ID &arKeySplit,
                                                                unsigned __int64 auiPageIndex, unsigned int auiPos) {
  unsigned __int64 uiFirstChild = auiPageIndex;
  if (auiPos < HALF_KEYS) {
    BSResource::ID kKey = arKeySplit;
    uiFirstChild = apSrc->uiChildren[HALF_KEYS];
    arKeySplit = apSrc->kKeys[HALF_KEYS - 1];
    memcpy_s(apDest->kKeys, sizeof(BSResource::ID) * HALF_KEYS, &apSrc->kKeys[HALF_KEYS], sizeof(BSResource::ID) * HALF_KEYS);
    memcpy_s(&apDest->uiChildren[1], sizeof(unsigned __int64) * HALF_KEYS, &apSrc->uiChildren[HALF_KEYS + 1],
             sizeof(unsigned __int64) * HALF_KEYS);
    ShiftRight(apSrc, auiPos, HALF_KEYS - 1);
    new (&apSrc->kKeys[auiPos]) BSResource::ID(kKey);
    apSrc->uiChildren[auiPos + 1] = auiPageIndex;
  } else {
    unsigned int uiStart = 0;
    auiPos -= HALF_KEYS;
    if (auiPos != 0) {
      BSResource::ID kKey = arKeySplit;
      unsigned int uiCount = auiPos - 1;
      uiFirstChild = apSrc->uiChildren[HALF_KEYS + 1];
      arKeySplit = apSrc->kKeys[HALF_KEYS];
      MoveToNode(apDest, 0, apSrc, HALF_KEYS + 1, uiCount);
      new (&apDest->kKeys[uiCount]) BSResource::ID(kKey);
      apDest->uiChildren[uiCount + 1] = auiPageIndex;
      uiStart = auiPos;
    }
    if (uiStart < HALF_KEYS)
      MoveToNode(apDest, uiStart, apSrc, uiStart + HALF_KEYS, HALF_KEYS - uiStart);
  }
  apDest->uiCount = HALF_KEYS;
  apDest->uiChildren[0] = uiFirstChild;
  apSrc->uiCount = HALF_KEYS;
}
}   // namespace f4m_141cecb40

// @f4 0x141cecd10
namespace f4m_141cecd10 {
// src: PC_PDB_2019 0x141cecd10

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
void PageBasics<BSTextureArray::Info, 2048>::InsertSplit(InteriorNode* __restrict apDest, InteriorNode* __restrict apSrc, BSTextureArray::Info& arKeySplit, uint64_t auiPageIndex, uint32_t auiPos) {
    uint64_t rightZeroPage = auiPageIndex;
    if (auiPos < HalfInteriorKeys) {
        BSTextureArray::Info insertKey(arKeySplit);
        rightZeroPage = apSrc->uiPageIndexA[HalfInteriorKeys];
        arKeySplit = apSrc->KeyA[HalfInteriorKeys - 1];
        uint32_t keyBytes = HalfInteriorKeys * uint32_t(sizeof(BSTextureArray::Info));
        memcpy_s(apDest->KeyA, keyBytes, apSrc->KeyA + HalfInteriorKeys, keyBytes);
        uint32_t idxBytes = HalfInteriorKeys * uint32_t(sizeof(uint64_t));
        memcpy_s(&apDest->uiPageIndexA[1], idxBytes, &apSrc->uiPageIndexA[HalfInteriorKeys + 1], idxBytes);
        ShiftRight(apSrc, auiPos, HalfInteriorKeys - 1);
        new (apSrc->KeyA + auiPos) BSTextureArray::Info(insertKey);
        apSrc->uiPageIndexA[auiPos + 1] = auiPageIndex;
    } else {
        uint32_t destOffset = 0;
        auiPos -= HalfInteriorKeys;
        if (auiPos != 0) {
            BSTextureArray::Info insertKey(arKeySplit);
            rightZeroPage = apSrc->uiPageIndexA[HalfInteriorKeys + 1];
            arKeySplit = apSrc->KeyA[HalfInteriorKeys];
            uint32_t insPos = auiPos - 1;
            MoveToNode(apDest, 0, apSrc, HalfInteriorKeys + 1, insPos);
            new (apDest->KeyA + insPos) BSTextureArray::Info(insertKey);
            apDest->uiPageIndexA[insPos + 1] = auiPageIndex;
            destOffset = auiPos;
        }
        if (destOffset < HalfInteriorKeys) {
            MoveToNode(apDest, destOffset, apSrc, HalfInteriorKeys + destOffset, HalfInteriorKeys - destOffset);
        }
    }
    SetInteriorCount(apDest, HalfInteriorKeys);
    apDest->uiPageIndexA[0] = rightZeroPage;
    SetInteriorCount(apSrc, HalfInteriorKeys);
}
}
}   // namespace f4m_141cecd10

// @f4 0x141cecef0
namespace f4m_141cecef0 {
extern void* DAT_14609a148;
void FUN_141ce87c0(void*);

void FUN_141cecef0()
{
    if (DAT_14609a148 != 0)
    {
        FUN_141ce87c0(DAT_14609a148);
        DAT_14609a148 = 0;
    }
}
}   // namespace f4m_141cecef0

// @f4 0x141cecf20
namespace f4m_141cecf20 {
extern void* DAT_14609a148;
void FUN_141ce87c0(void*);

void FUN_141cecf20()
{
    if (DAT_14609a148 != 0)
    {
        FUN_141ce87c0(DAT_14609a148);
        DAT_14609a148 = 0;
    }
}
}   // namespace f4m_141cecf20

// @f4 0x141cecfd0
namespace f4m_141cecfd0 {
struct SlotInfo {
    uint32_t a;
    uint32_t b;
    uint32_t c;
};

struct SlotTable {
    void FUN_141cecfd0(uint32_t to, uint32_t from, uint32_t count);

    SlotInfo infos[100];
    uint64_t unk4b0;
    uint64_t values[100];
};

// Moves count slots from 'from' to 'to'.
void SlotTable::FUN_141cecfd0(uint32_t to, uint32_t from, uint32_t count) {
    if (from == to) {
        return;
    }
    if (count) {
        uint32_t infoBytes = count * 12;
        uint32_t valueBytes = count * 8;
        memmove_s(&infos[to], infoBytes, &infos[from], infoBytes);
        memmove_s(&values[to], valueBytes, &values[from], valueBytes);
    }
}
}   // namespace f4m_141cecfd0
