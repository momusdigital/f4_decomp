// src/f4staging/f4blk_141ce0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <string.h>
#include "NiPoint3.h"

// @f4 0x141cee100
namespace f4m_141cee100 {
// src: PC_PDB_2019 0x141cee100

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
bool PGFSEDL<BSTextureArray::MasterTexture::IDToVirtualEntry, BSResource::ID, 2048>::Search(const LeafNode* apNode, const BSResource::ID& arKey, uint32_t& aruiPos) {
    uint32_t count = GetLeafCount(apNode);
    uint32_t low = 0;
    uint32_t high = count;
    while (low < high) {
        uint32_t mid = (low + high) >> 1;
        if (!(arKey > apNode->EntryA[mid].GetKey())) {
            high = mid;
        } else {
            low = mid + 1;
        }
    }
    aruiPos = high;
    return high < count && apNode->EntryA[high].GetKey() == arKey;
}
}
}   // namespace f4m_141cee100

// @f4 0x141cee240
namespace f4m_141cee240 {
struct Entry
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
};

struct Data
{
    Entry unknown000[100];
    uint64_t unknown4b0[1];
};

void FUN_141cee240(Data* object, const Entry* source, uint64_t value, uint32_t index)
{
    Entry* entry = object->unknown000 + index;
    if (entry != nullptr)
    {
        *entry = *source;
    }
    object->unknown4b0[index + 1] = value;
}
}   // namespace f4m_141cee240

// @f4 0x141cee2e0
namespace f4m_141cee2e0 {
extern "C" {
bool __fastcall FUN_141b10ff0(void* alloc, uint32_t newCap, uint32_t elemSize);
bool __fastcall FUN_141b11070(void* alloc, uint32_t newCap, uint32_t oldSize, uint32_t a4, uint32_t a5, uint32_t elemSize);
}

struct Elem_141cee2e0 {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    Elem_141cee2e0() : a(0), b(0), c(0) {}
};

struct Arr_141cee2e0 : public BSTArrayHeapAllocator {
    uint32_t uiSize;

    __forceinline void ConstructRange(uint32_t start, uint32_t count) {
        Elem_141cee2e0* p = reinterpret_cast<Elem_141cee2e0*>(data) + start;
        for (uint32_t i = 0; i < count; ++i) {
            new (p) Elem_141cee2e0();
            ++p;
        }
    }

    bool SetSize(uint32_t auiNewSize);
};

// Resizes the BSTArray to auiNewSize elements, growing storage and default-initializing new entries.
// src: PC_PDB_2019 0x141cee2e0
bool Arr_141cee2e0::SetSize(uint32_t auiNewSize) {
    bool bResult = true;
    if (auiNewSize == 0) {
        if (reinterpret_cast<Elem_141cee2e0*>(data)) {
            uiSize = 0;
        }
    } else if (auiNewSize == uiSize) {
        bResult = true;
    } else {
        if (auiNewSize > capacity) {
            if (capacity == 0) {
                bResult = FUN_141b10ff0(this, auiNewSize, sizeof(Elem_141cee2e0));
            } else {
                bResult = FUN_141b11070(this, auiNewSize, uiSize, 0, 0, sizeof(Elem_141cee2e0));
            }
            if (bResult) {
                ConstructRange(uiSize, auiNewSize - uiSize);
            }
        } else if (auiNewSize >= uiSize) {
            ConstructRange(uiSize, auiNewSize - uiSize);
        }
    }
    if (bResult) {
        uiSize = auiNewSize;
    }
    return bResult;
}
}   // namespace f4m_141cee2e0

// @f4 0x141cee430
namespace f4m_141cee430 {
struct SlotKey141cee430 {
    uint32_t id;
    uint32_t type;
    uint32_t flags;
};

struct SlotTable141cee430 {
    SlotKey141cee430 keys[100];
    uint32_t count;
    uint32_t capacity;
    void* values[100];

    void Remove(uint32_t index, uint32_t end);
};

// src: reasoned name (shifts both parallel arrays down over the slot at index)
void SlotTable141cee430::Remove(uint32_t index, uint32_t end)
{
    uint32_t moveCount = end - index;
    if (moveCount) {
        uint32_t keyBytes = moveCount * sizeof(SlotKey141cee430);
        uint32_t valueBytes = moveCount * sizeof(void*);
        memmove_s(keys + index, keyBytes, keys + index + 1, keyBytes);
        memmove_s(values + index, valueBytes, values + index + 1, valueBytes);
    }
}
}   // namespace f4m_141cee430

// @f4 0x141cee4b0
namespace f4m_141cee4b0 {
namespace BSTextureArray {
struct Info {
    uint64_t unk00;
    uint64_t unk08;
};
}

namespace BSBTreeFile {

template <class T, unsigned int N>
struct PageBasics {
    struct InteriorNode {
        T KeyA[84];
        uint64_t uiPageIndexA[85];
    };

    static void ShiftLeft(InteriorNode* apNode, unsigned int auiStart, unsigned int auiEnd);
};

}

// src: PC_PDB_2019 0x141cee4b0
void BSBTreeFile::PageBasics<BSTextureArray::Info, 2048>::ShiftLeft(InteriorNode* apNode, unsigned int auiStart, unsigned int auiEnd)
{
    unsigned int uiCount = auiEnd - auiStart;
    if (uiCount) {
        unsigned int uiKeyBytes = uiCount * sizeof(BSTextureArray::Info);
        unsigned int uiIndexBytes = uiCount * sizeof(uint64_t);
        memmove_s(apNode->KeyA + auiStart, uiKeyBytes, apNode->KeyA + auiStart + 1, uiKeyBytes);
        memmove_s(apNode->uiPageIndexA + auiStart + 1, uiIndexBytes, apNode->uiPageIndexA + auiStart + 2, uiIndexBytes);
    }
}
}   // namespace f4m_141cee4b0

// @f4 0x141cee590
namespace f4m_141cee590 {
extern "C" {
extern void* DAT_142c18040;
}

struct BSBTreeFilePageBasicsID2048Key {
    uint32_t data[3];
};

struct BSBTreeFilePageBasicsID2048InteriorNode {
    BSBTreeFilePageBasicsID2048Key KeyA[100];
    uint8_t pad4bc[0x4b8 - 0x4b0];
    uint64_t uiPageIndexA[101];
};

namespace BSResource {
struct ID;
}

namespace BSBTreeFile {

template <typename T, unsigned int N>
struct PageBasics;

template <>
struct PageBasics<BSResource::ID, 2048> {
    struct InteriorNode;

    static void ShiftRight(InteriorNode* apNode, unsigned int auiStart, unsigned int auiEnd);
};

struct PageBasics<BSResource::ID, 2048>::InteriorNode : BSBTreeFilePageBasicsID2048InteriorNode {
};

// src: PC_PDB_2019 0x141cee590
void PageBasics<BSResource::ID, 2048>::ShiftRight(InteriorNode* apNode, unsigned int auiStart, unsigned int auiEnd)
{
    unsigned int moveCount = auiEnd - auiStart;
    if (moveCount) {
        unsigned int keyBytes = moveCount * sizeof(BSBTreeFilePageBasicsID2048Key);
        unsigned int pageBytes = moveCount * sizeof(uint64_t);
        ((void* (__cdecl*)(void*, size_t, const void*, size_t))DAT_142c18040)(apNode->KeyA + auiStart + 1, keyBytes, apNode->KeyA + auiStart, keyBytes);
        ((void* (__cdecl*)(void*, size_t, const void*, size_t))DAT_142c18040)(apNode->uiPageIndexA + auiStart + 1, pageBytes, apNode->uiPageIndexA + auiStart, pageBytes);
    }
}

}
}   // namespace f4m_141cee590

// @f4 0x141cee610
namespace f4m_141cee610 {
// src: PC_PDB_2019 0x141cee610
// BSBTreeFile::PageBasics<BSTextureArray::Info,2048>::ShiftRight

// A texture-array info key occupies one 16-byte slot of the interior node.
struct TextureInfo {
    uint64_t key;
    uint64_t value;
};

// Interior nodes keep two parallel arrays: 16-byte keys at offset 0 and
// 8-byte page indices further along, with a count field between them.
struct InteriorNode {
    TextureInfo KeyA[84];
    uint64_t uiCount;
    uint64_t uiPageIndexA[85];
};

void FUN_141cee610(InteriorNode* apNode, unsigned int auiStart, unsigned int auiEnd)
{
    unsigned int count = auiEnd - auiStart;
    if (!count)
        return;

    unsigned int keyBytes = count * (unsigned int)sizeof(TextureInfo);
    unsigned int pageBytes = count * (unsigned int)sizeof(uint64_t);

    // Move both key and page-index runs one slot to the right.
    memmove_s(apNode->KeyA + auiStart + 1, keyBytes, apNode->KeyA + auiStart, keyBytes);
    memmove_s(apNode->uiPageIndexA + auiStart + 1, pageBytes, apNode->uiPageIndexA + auiStart, pageBytes);
}
}   // namespace f4m_141cee610

// @f4 0x141cee690
namespace f4m_141cee690 {
namespace BSTextureArray
{
	struct Info
	{
		Info(const Info& arInfo) : uiData0(arInfo.uiData0), uiData1(arInfo.uiData1), uiData2(arInfo.uiData2), uiData3(arInfo.uiData3) {}

		uint32_t uiData0;
		uint32_t uiData1;
		uint32_t uiData2;
		uint32_t uiData3;
	};

	class MasterTexture;

	struct MasterTextureDB
	{
		struct Entry
		{
			Info Key;
			MasterTexture* pValue;
		};
	};
}

namespace BSBTreeFile
{
	// Moves a run of entries within a page.
	template <class T> inline void MoveEntries(T* apDest, T* apSource, uint32_t auiCount)
	{
		if (auiCount)
		{
			const uint32_t uiBytes = auiCount * (uint32_t)sizeof(T);
			memmove_s(apDest, uiBytes, apSource, uiBytes);
		}
	}

	// Every page ends with a word holding the entry count, with the top bit marking a leaf.
	template <class Key, unsigned int PAGE_SIZE> class PageBasics
	{
	public:
		enum
		{
			LEAF_FLAG = 0x80000000
		};

		static uint32_t& PageWord(void* apPage) { return *(uint32_t*)((char*)apPage + PAGE_SIZE - sizeof(uint32_t)); }
	};

	template <class Entry, class Key, unsigned int PAGE_SIZE> class PGFSEDL : public PageBasics<Key, PAGE_SIZE>
	{
	public:
		enum
		{
			LEAF_CAPACITY = (PAGE_SIZE - 0x20) / sizeof(Entry)
		};

		struct LeafNode
		{
			Entry EntryA[LEAF_CAPACITY];
		};

		static bool TryInsertAt(LeafNode* apNode, const Entry& arEntry, unsigned int auiPos);
	};

	// src: PC_PDB_2019 0x141cee690
	template <class Entry, class Key, unsigned int PAGE_SIZE>
	bool PGFSEDL<Entry, Key, PAGE_SIZE>::TryInsertAt(LeafNode* apNode, const Entry& arEntry, unsigned int auiPos)
	{
		const uint32_t uiCount = PageWord(apNode) & ~LEAF_FLAG;
		if (uiCount < LEAF_CAPACITY)
		{
			MoveEntries(&apNode->EntryA[auiPos] + 1, &apNode->EntryA[auiPos], uiCount - auiPos);
			new (&apNode->EntryA[auiPos]) Entry(arEntry);
			PageWord(apNode) = (uiCount + 1) | LEAF_FLAG;
			return true;
		}
		return false;
	}

	template bool PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>::TryInsertAt(
		PGFSEDL<BSTextureArray::MasterTextureDB::Entry, BSTextureArray::Info, 2048>::LeafNode* apNode,
		const BSTextureArray::MasterTextureDB::Entry& arEntry, unsigned int auiPos);
}
}   // namespace f4m_141cee690

// @f4 0x141cee740
namespace f4m_141cee740 {
extern "C" int (__cdecl* DAT_142c18040)(void* dest, size_t destSize, const void* src, size_t count);

struct Cls_141cee740 {
    uint8_t unk00[0x7fc];
    uint32_t unk7fc;
};

struct Elem_141cee740 {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t d;
};

extern "C" bool FUN_141cee740(Cls_141cee740* self, const Elem_141cee740* src, uint32_t index)
{
    uint32_t ebx = self->unk7fc;
    ebx &= 0x7FFFFFFFU;
    if (ebx < 0x7e) {
        uint32_t eax = ebx - index;
        if (eax != 0) {
            uint32_t edx = eax << 4;
            uint64_t r8 = static_cast<uint64_t>(index) << 4;
            uint8_t* base = reinterpret_cast<uint8_t*>(self) + r8;
            DAT_142c18040(base + 0x10, edx, base, edx);
        }
        Elem_141cee740* dst = reinterpret_cast<Elem_141cee740*>(reinterpret_cast<uint8_t*>(self) + (static_cast<uint64_t>(index) << 4));
        if (dst != nullptr) {
            dst->a = src->a;
            dst->b = src->b;
            dst->c = src->c;
            dst->d = src->d;
        }
        self->unk7fc = (ebx + 1) | 0x80000000U;
        return true;
    }
    return false;
}
}   // namespace f4m_141cee740

// @f4 0x141cee7e0
namespace f4m_141cee7e0 {
struct PathPoints {
    bool FUN_141cee7e0(const NiPoint3& point, void* object, uint32_t index);
    void FUN_141cee590(uint32_t index, uint32_t count);

    NiPoint3 points[100];
    void* objects[100];
    uint8_t unk7d0[0x2c];
    uint32_t count;
};

// Inserts a point and its object at the index while there is room.
bool PathPoints::FUN_141cee7e0(const NiPoint3& point, void* object, uint32_t index) {
    uint32_t current = count;
    bool hasRoom = current < 100;
    if (hasRoom) {
        FUN_141cee590(index, current);
        new (&points[index]) NiPoint3(point);
        objects[index + 1] = object;
        count = current + 1;
    }
    return hasRoom;
}
}   // namespace f4m_141cee7e0

// @f4 0x141cee880
namespace f4m_141cee880 {
// src: PC_PDB_2019 0x141cee880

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
bool PageBasics<BSTextureArray::Info, 2048>::TryInsertAt(InteriorNode* apNode, const BSTextureArray::Info& arKey, uint64_t auiPageIndex, uint32_t auiPos) {
    uint32_t count = GetInteriorCount(apNode);
    bool ok = count < MaxInteriorKeys;
    if (ok) {
        ShiftRight(apNode, auiPos, count);
        new (apNode->KeyA + auiPos) BSTextureArray::Info(arKey);
        apNode->uiPageIndexA[auiPos + 1] = auiPageIndex;
        SetInteriorCount(apNode, count + 1);
    }
    return ok;
}
}
}   // namespace f4m_141cee880

// @f4 0x141cee920
namespace f4m_141cee920 {
struct ArchiveKey12 {
  unsigned file;
  unsigned extension;
  unsigned directory;
  ArchiveKey12(const ArchiveKey12 &k)
      : file(k.file), extension(k.extension), directory(k.directory) {}
  void copyFrom(const ArchiveKey12 &source) {
    memcpy_s(this, sizeof(*this), &source, sizeof(source));
  }
};

struct ArchiveIndexPage100 {
  ArchiveKey12 keys[100];
  ArchiveIndexPage100 *children[101];
  unsigned char reserved[36];
  unsigned count;
  void construct(unsigned index, const ArchiveKey12 &key,
                 ArchiveIndexPage100 *child) {
    new (keys + index) ArchiveKey12(key);
    children[index + 1] = child;
  }
};
typedef ArchiveIndexPage100 TreePage;

extern void FUN_141cecfd0(TreePage *, unsigned destination, unsigned source,
                          unsigned count);
extern void FUN_141ced340(TreePage *, unsigned destination, const TreePage *,
                          unsigned source, unsigned count);

// Redistribute a full right page across its left sibling and the parent
// separator.
bool FUN_141cee920(TreePage *left, TreePage *right, const ArchiveKey12 &key,
                   TreePage *child, unsigned index, TreePage *parent,
                   unsigned parentChild) {
  const unsigned leftCount = left->count;
  bool fits = leftCount < 100;
  if (fits) {
    unsigned retained = (100 + leftCount) / 2;
    unsigned moved = 100 - retained;
    unsigned pivot = moved - 1;
    ArchiveKey12 &separator = (parent->keys + parentChild)[-1];
    left->keys[leftCount].copyFrom(separator);
    left->children[leftCount + 1] = right->children[0];
    if (pivot < index) {
      FUN_141ced340(left, leftCount + 1, right, 0, pivot);
      separator.copyFrom(right->keys[pivot]);
      right->children[0] = right->children[pivot + 1];
      FUN_141cecfd0(right, 0, moved, index - moved);
      right->construct(index - moved, key, child);
      FUN_141cecfd0(right, (index - moved) + 1, index, 100 - index);
      right->count = retained + 1;
      left->count = leftCount + moved;
    } else if (pivot == index) {
      new ((parent->keys + parentChild) - 1) ArchiveKey12(key);
      right->children[0] = child;
      FUN_141ced340(left, leftCount + 1, right, 0, pivot);
      FUN_141cecfd0(right, 0, pivot, 100 - pivot);
      right->count = retained + 1;
      left->count = leftCount + moved;
    } else {
      separator.copyFrom(right->keys[pivot]);
      right->children[0] = right->children[pivot + 1];
      unsigned position = leftCount + 1;
      FUN_141ced340(left, position, right, 0, index);
      position += index;
      left->construct(position, key, child);
      FUN_141ced340(left, position + 1, right, index, pivot - index);
      FUN_141cecfd0(right, 0, moved, retained);
      right->count = retained;
      left->count = leftCount + moved + 1;
    }
  }
  return fits;
}
}   // namespace f4m_141cee920

// @f4 0x141ceec00
namespace f4m_141ceec00 {
struct ArchiveKey16 {
  unsigned file;
  unsigned extension;
  unsigned directory;
  unsigned entry;
  void copyFrom(const ArchiveKey16 &source) {
    memcpy_s(this, sizeof(*this), &source, sizeof(source));
  }
};

struct ArchiveIndexPage84 {
  ArchiveKey16 keys[84];
  ArchiveIndexPage84 *children[85];
  unsigned char reserved[20];
  unsigned count;
};
typedef ArchiveIndexPage84 TreePage;

extern void FUN_141ced060(TreePage *, unsigned destination, unsigned source,
                          unsigned count);
extern void FUN_141ced3e0(TreePage *, unsigned destination, const TreePage *,
                          unsigned source, unsigned count);

// Redistribute a full right page across its left sibling and the parent
// separator.
bool FUN_141ceec00(TreePage *left, TreePage *right, const ArchiveKey16 &key,
                   TreePage *child, unsigned index, TreePage *parent,
                   unsigned parentChild) {
  const unsigned leftCount = left->count;
  bool fits = leftCount < 84;
  if (fits) {
    unsigned retained = (84 + leftCount) / 2;
    unsigned moved = 84 - retained;
    unsigned pivot = moved - 1;
    ArchiveKey16 &separator = (parent->keys + parentChild)[-1];
    left->keys[leftCount].copyFrom(separator);
    left->children[leftCount + 1] = right->children[0];
    if (pivot < index) {
      FUN_141ced3e0(left, leftCount + 1, right, 0, pivot);
      separator.copyFrom(right->keys[pivot]);
      right->children[0] = right->children[pivot + 1];
      FUN_141ced060(right, 0, moved, (index - moved));
      new (right->keys + (index - moved)) ArchiveKey16(key);
      right->children[(index - moved) + 1] = child;
      FUN_141ced060(right, (index - moved) + 1, index, 84 - index);
      right->count = retained + 1;
      left->count = leftCount + moved;
    } else if (pivot == index) {
      new (&separator) ArchiveKey16(key);
      right->children[0] = child;
      FUN_141ced3e0(left, leftCount + 1, right, 0, pivot);
      FUN_141ced060(right, 0, pivot, 84 - pivot);
      right->count = retained + 1;
      left->count = leftCount + moved;
    } else {
      separator.copyFrom(right->keys[pivot]);
      right->children[0] = right->children[pivot + 1];
      unsigned position = leftCount + 1;
      FUN_141ced3e0(left, position, right, 0, index);
      position += index;
      new (left->keys + position) ArchiveKey16(key);
      left->children[position + 1] = child;
      FUN_141ced3e0(left, position + 1, right, index, pivot - index);
      FUN_141ced060(right, 0, moved, retained);
      right->count = retained;
      left->count = leftCount + moved + 1;
    }
  }
  return fits;
}
}   // namespace f4m_141ceec00

// @f4 0x141ceeed0
namespace f4m_141ceeed0 {
extern int (*DAT_142c18048)(void* dst, size_t dstSize, const void* src, size_t count);

namespace BSResource
{
struct FileID
{
    FileID(const FileID& arID) : uiFile(arID.uiFile), uiExt(arID.uiExt) {}

    unsigned int uiFile;
    unsigned int uiExt;
};

struct ID : public FileID
{
    unsigned int uiDir;

    ID(const ID& arKey) : FileID(arKey), uiDir(arKey.uiDir) {}
    ID& operator=(const ID& arKey)
    {
        DAT_142c18048(this, sizeof(*this), &arKey, sizeof(arKey));
        return *this;
    }
};
}

namespace BSBTreeFile
{
template <class K, int PageSize>
struct PageBasics
{
    struct InteriorNode
    {
        K KeyA[100];
        unsigned __int64 uiPageIndexA[101];
    };

    // Page trailer: the entry count is the last dword of the page.
    static unsigned int& Count(InteriorNode* apNode)
    {
        return *(unsigned int*)((char*)apNode + PageSize - sizeof(unsigned int));
    }

    static void MoveRight(InteriorNode* apNode, unsigned int auiFrom, unsigned int auiTo, unsigned int auiCount);
    static void MoveToNode(InteriorNode* __restrict apDest, unsigned int auiDestPos, InteriorNode* __restrict apSrc, unsigned int auiSourcePos, unsigned int auiCount);
    static void ShiftRight(InteriorNode* apNode, unsigned int auiPos, unsigned int auiEnd);
    static bool TryOverflowRight(InteriorNode* __restrict apRight, InteriorNode* __restrict apNode, const K& arKey, unsigned __int64 auiPageIndex, unsigned int auiPos, InteriorNode* __restrict apParent, unsigned int auiParentPos);
};

// src: PC_PDB_2019 0x141ceeed0
template <>
bool PageBasics<BSResource::ID, 2048>::TryOverflowRight(InteriorNode* __restrict apRight, InteriorNode* __restrict apNode, const BSResource::ID& arKey, unsigned __int64 auiPageIndex, unsigned int auiPos, InteriorNode* __restrict apParent, unsigned int auiParentPos)
{
    typedef BSResource::ID Key;
    const unsigned int uiMaxKeys = 100;
    unsigned int uiRightCount = Count(apRight);
    bool bRoom = uiRightCount < uiMaxKeys;
    if (bRoom)
    {
        unsigned int uiMiddle = (uiRightCount + uiMaxKeys) / 2;
        unsigned int uiShift = uiMaxKeys - uiMiddle;
        unsigned int uiKeep = uiMiddle + 1;
        MoveRight(apRight, 0, uiShift, uiRightCount);
        apRight->uiPageIndexA[uiShift] = apRight->uiPageIndexA[0];

        (apRight->KeyA + uiShift)[-1] = apParent->KeyA[auiParentPos];
        if (auiPos < uiKeep)
        {
            MoveToNode(apRight, 0, apNode, uiKeep, uiShift - 1);
            apRight->uiPageIndexA[0] = apNode->uiPageIndexA[uiKeep];
            apParent->KeyA[auiParentPos] = apNode->KeyA[uiMiddle];
            ShiftRight(apNode, auiPos, uiMiddle);
            new (apNode->KeyA + auiPos) Key(arKey);
            apNode->uiPageIndexA[auiPos + 1] = auiPageIndex;
        }
        else if (uiKeep == auiPos)
        {
            new (apParent->KeyA + auiParentPos) Key(arKey);
            MoveToNode(apRight, 0, apNode, uiKeep, uiShift - 1);
            apRight->uiPageIndexA[0] = auiPageIndex;
        }
        else
        {
            unsigned int uiSlot = auiPos - uiKeep - 1;
            apParent->KeyA[auiParentPos] = apNode->KeyA[uiKeep];
            apRight->uiPageIndexA[0] = apNode->uiPageIndexA[uiKeep + 1];
            MoveToNode(apRight, 0, apNode, uiKeep + 1, uiSlot);
            new (apRight->KeyA + uiSlot) Key(arKey);
            apRight->uiPageIndexA[uiSlot + 1] = auiPageIndex;
            MoveToNode(apRight, uiSlot + 1, apNode, auiPos, uiMaxKeys - auiPos);
        }
        Count(apNode) = uiMiddle + 1;
        Count(apRight) = uiShift + uiRightCount;
    }
    return bRoom;
}
}
}   // namespace f4m_141ceeed0
