// src/f4staging/f4blk_141ce0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <new>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "BSReadWriteLock.h"
#include "NiRefObject.h"

// @f4 0x141ced060
namespace f4m_141ced060 {
// Moves a run of 16-byte entries and their parallel 8-byte values.  src: reasoned name
void FUN_141ced060(void* self, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    if (srcIndex == destIndex)
        return;
    if (count == 0)
        return;

    uint32_t size16 = count * 16;
    uint32_t size8 = count * 8;

    memmove_s((char*)self + (size_t)destIndex * 16, size16,
              (char*)self + (size_t)srcIndex * 16, size16);
    memmove_s((char*)self + 0x548 + (size_t)destIndex * 8, size8,
              (char*)self + 0x548 + (size_t)srcIndex * 8, size8);
}
}   // namespace f4m_141ced060

// @f4 0x141ced180
namespace f4m_141ced180 {
extern "C" __declspec(dllimport) errno_t __stdcall memmove_s(void* destination, size_t numberOfElements, const void* source, size_t count);

namespace BSResource {
struct ID {
    uint8_t data[12];
};
}

struct BSBTreeFilePageBasicsID2048 {
    struct InteriorNode {
        BSResource::ID KeyA[100];
        uint64_t uiPageIndexA[101];

        static void MoveRight(InteriorNode* apNode, unsigned int auiStart, unsigned int auiDest, unsigned int auiCount);
    };
};

// src: PC_PDB_2019 0x141ced180
void BSBTreeFilePageBasicsID2048::InteriorNode::MoveRight(InteriorNode* apNode, unsigned int auiStart, unsigned int auiDest, unsigned int auiCount)
{
    if (auiDest == auiStart)
        return;

    if (auiCount) {
        unsigned int keyBytes = auiCount * sizeof(BSResource::ID);
        unsigned int pageBytes = auiCount * sizeof(uint64_t);
        memmove_s((uint8_t*)apNode + auiDest * sizeof(BSResource::ID), keyBytes, (uint8_t*)apNode + auiStart * sizeof(BSResource::ID), keyBytes);
        memmove_s((uint8_t*)apNode + 1208 + auiDest * sizeof(uint64_t), pageBytes, (uint8_t*)apNode + 1208 + auiStart * sizeof(uint64_t), pageBytes);
    }
}
}   // namespace f4m_141ced180

// @f4 0x141ced210
namespace f4m_141ced210 {
struct SettingEntry
{
    const char* key;
    void* value;
};

struct SettingTable
{
    SettingEntry settings[84];
    uint32_t count;
    uint32_t capacity;
    uint64_t metadata[84];

    void FUN_141ced210(uint32_t sourceIndex, uint32_t destinationIndex, uint32_t count);
};

void SettingTable::FUN_141ced210(uint32_t sourceIndex, uint32_t destinationIndex,
    uint32_t entryCount)
{
    if (destinationIndex != sourceIndex)
    {
        if (entryCount)
        {
            const uint32_t settingBytes = entryCount * sizeof(SettingEntry);
            const uint32_t metadataBytes = entryCount * sizeof(uint64_t);
            memmove_s(&settings[destinationIndex], settingBytes, &settings[sourceIndex], settingBytes);
            memmove_s(&metadata[destinationIndex], metadataBytes, &metadata[sourceIndex], metadataBytes);
        }
    }
}
}   // namespace f4m_141ced210

// @f4 0x141ced2f0
namespace f4m_141ced2f0 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

extern "C" void FUN_141ced2f0(void* dst, uint32_t dstIndex, const void* src, uint32_t srcIndex, uint32_t count)
{
    if (count == 0) {
        return;
    }
    uint32_t bytes = count << 4;
    memcpy_s(static_cast<uint8_t*>(dst) + (static_cast<uint64_t>(dstIndex) << 4), bytes,
             static_cast<const uint8_t*>(src) + (static_cast<uint64_t>(srcIndex) << 4), bytes);
}
}   // namespace f4m_141ced2f0

// @f4 0x141ced340
namespace f4m_141ced340 {
// src: PC_PDB_2019 0x141ced340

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
void PageBasics<BSResource::ID, 2048>::MoveToNode(InteriorNode* __restrict apDest, uint32_t auiDestPos, InteriorNode* __restrict apSrc, uint32_t auiSourcePos, uint32_t auiCount) {
    if (auiCount != 0) {
        uint32_t keyBytes = auiCount * uint32_t(sizeof(BSResource::ID));
        uint32_t idxBytes = auiCount * uint32_t(sizeof(uint64_t));
        memcpy_s(apDest->KeyA + auiDestPos, keyBytes, apSrc->KeyA + auiSourcePos, keyBytes);
        memcpy_s(&apDest->uiPageIndexA[1] + auiDestPos, idxBytes, &apSrc->uiPageIndexA[1] + auiSourcePos, idxBytes);
    }
}
}
}   // namespace f4m_141ced340

// @f4 0x141ced3e0
namespace f4m_141ced3e0 {
struct WideSlot {
    uint64_t first;
    uint64_t second;
};

struct SlotTable {
    void FUN_141ced3e0(uint32_t index, const SlotTable* source, uint32_t sourceIndex, uint32_t count);

    WideSlot wide[84];
    uint64_t unk540;
    uint64_t narrow[84];
};

// Copies count entries of both arrays from source.
void SlotTable::FUN_141ced3e0(uint32_t index, const SlotTable* source, uint32_t sourceIndex, uint32_t count) {
    if (count) {
        uint32_t wideBytes = count * sizeof(WideSlot);
        uint32_t narrowBytes = count * sizeof(uint64_t);
        memcpy_s(wide + index, wideBytes, source->wide + sourceIndex, wideBytes);
        memcpy_s(narrow + index, narrowBytes, source->narrow + sourceIndex, narrowBytes);
    }
}
}   // namespace f4m_141ced3e0

// @f4 0x141ced480
namespace f4m_141ced480 {
uint64_t FUN_141b59dd0(uint64_t, uint64_t);

uint64_t FUN_141ced480(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    outputValue1 = 0;
    const uint64_t callResult1 = FUN_141b59dd0(value1, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value4 = outputValue1;
    *reinterpret_cast<uint64_t*>(arg2) = value4;
    return callResult1;
}
}   // namespace f4m_141ced480

// @f4 0x141ced4b0
namespace f4m_141ced4b0 {
uint64_t FUN_141b59dd0(uint64_t, uint64_t);

uint64_t FUN_141ced4b0(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    outputValue1 = 0;
    const uint64_t callResult1 = FUN_141b59dd0(value1, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value4 = outputValue1;
    *reinterpret_cast<uint64_t*>(arg2) = value4;
    return callResult1;
}
}   // namespace f4m_141ced4b0

// @f4 0x141ced4e0
namespace f4m_141ced4e0 {
struct Object;
struct Local20;
struct Local8;
struct Arg1;
struct Type4_8;

struct Object
{
	unsigned __int64 u0;
	Type4_8* p8;
	char pad10[0xc];
	unsigned int u1c;
};

struct Local20
{
	unsigned __int64 u0;
};

struct Local8
{
	unsigned __int64 u0;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
};

struct Type4_8
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	char pad10[0x530];
	unsigned __int64 u540;
	unsigned __int64 u548;
	char pad550[0x2ac];
	unsigned int u7fc;
};

unsigned char FUN_141b59dd0(unsigned __int64, void*, void*);
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void*, size_t, const void*, size_t);

void FUN_141ced4e0(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2)
{
	Local8 kLocal8;
	Local20 kLocal20;
	unsigned __int64 v0 = apThis->u0;
	kLocal20.u0 = 0;
	kLocal8.u0 = 0;
	unsigned char r0 = FUN_141b59dd0(v0, &kLocal8, &kLocal20);
	if ((unsigned char)r0)
	{
	memcpy_s((void*)kLocal8.u0, 0x800, apThis->p8, 0x800);
	Type4_8* v1 = apThis->p8;
	unsigned __int64 v2 = kLocal20.u0;
	if (v1)
	{
	v1->u0 = apArg1->u0;
	v1->u4 = apArg1->u4;
	v1->u8 = apArg1->u8;
	unsigned int v3 = apArg1->uc;
	v1->uc = v3;
	}
	v1->u540 = v2;
	v1->u548 = auiArg2;
	v1->u7fc = 1;
	++apThis->u1c;
	}
}
}   // namespace f4m_141ced4e0

// @f4 0x141ced590
namespace f4m_141ced590 {
struct Object;
struct Local20;
struct Local8;
struct Arg1;
struct Type4_8;

struct Object
{
	unsigned __int64 u0;
	Type4_8* p8;
	char pad10[0xc];
	unsigned int u1c;
};

struct Local20
{
	unsigned __int64 u0;
};

struct Local8
{
	unsigned __int64 u0;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

struct Type4_8
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	char pad0c[0x4a4];
	unsigned __int64 u4b0;
	unsigned __int64 u4b8;
	char pad4c0[0x33c];
	unsigned int u7fc;
};

unsigned char FUN_141b59dd0(unsigned __int64, void*, void*);
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void*, size_t, const void*, size_t);

void FUN_141ced590(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2)
{
	Local8 kLocal8;
	Local20 kLocal20;
	unsigned __int64 v0 = apThis->u0;
	kLocal20.u0 = 0;
	kLocal8.u0 = 0;
	unsigned char r0 = FUN_141b59dd0(v0, &kLocal8, &kLocal20);
	if ((unsigned char)r0)
	{
	memcpy_s((void*)kLocal8.u0, 0x800, apThis->p8, 0x800);
	Type4_8* v1 = apThis->p8;
	unsigned __int64 v2 = kLocal20.u0;
	if (v1)
	{
	v1->u0 = apArg1->u0;
	v1->u4 = apArg1->u4;
	unsigned int v3 = apArg1->u8;
	v1->u8 = v3;
	}
	v1->u4b0 = v2;
	v1->u4b8 = auiArg2;
	v1->u7fc = 1;
	++apThis->u1c;
	}
}
}   // namespace f4m_141ced590

// @f4 0x141ced630
namespace f4m_141ced630 {
// One record of the master-texture table: the last field holds the frame in
// which the texture was used.  src: reasoned name
struct MasterTextureEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t lastFrame;  // +0x1c
};

// Stand-in for BSTextureArray::MasterTexture.  src: RTTI and vtable slot 45.
struct MasterTexture {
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
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    MasterTextureEntry* entries;  // +0x128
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
    BSSpinLock lock;  // +0x190

    void FUN_141ced630(uint32_t index, uint32_t value);
};

extern uint32_t DAT_146541f8c;
extern void FUN_141b10930(BSSpinLock* lock);
extern void FUN_141b10bf0(BSSpinLock* lock);
extern void FUN_141caf0d0(MasterTextureEntry* entry, uint32_t zero, uint32_t value);

void MasterTexture::FUN_141ced630(uint32_t index, uint32_t value)
{
    if (index == 0xFFFFFFFFu)
        return;
    BSSpinLock* lock = &this->lock;
    FUN_141b10930(lock);
    uint32_t previous = this->entries[index].lastFrame;
    if ((uint32_t)(DAT_146541f8c - previous) > 4) {
        this->entries[index].lastFrame = DAT_146541f8c;
        FUN_141caf0d0(&this->entries[index], 0, value);
    }
    if (lock)
        FUN_141b10bf0(lock);
}
}   // namespace f4m_141ced630

// @f4 0x141ced8b0
namespace f4m_141ced8b0 {
namespace BSResource
{
struct FileID
{
    uint32_t uiFile;
    uint32_t uiExt;

    uint64_t QKey() const { return ((uint64_t)uiExt << 32) | uiFile; }
};

struct ID : FileID
{
    uint32_t uiDir;

    bool operator==(const ID& arID) const
    {
        bool bDirEqual = uiDir == arID.uiDir;
        bool bFileEqual = QKey() == arID.QKey();
        return bDirEqual & bFileEqual;
    }
    bool operator<(const ID& arID) const
    {
        bool bDirEqual = uiDir == arID.uiDir;
        bool bFileLess = QKey() < arID.QKey();
        bool bDirLess = uiDir < arID.uiDir;
        return (bFileLess & bDirEqual) | bDirLess;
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
        K KeyA[(PageSize - 8 - 8) / (sizeof(K) + 8)];
        unsigned __int64 uiPageIndexA[(PageSize - 8 - 8) / (sizeof(K) + 8) + 1];
    };

    // Page trailer: the entry count is the last dword of the page.
    static unsigned int Count(const InteriorNode* apNode)
    {
        return *(const unsigned int*)((const char*)apNode + PageSize - sizeof(unsigned int));
    }

    static unsigned int QPosForKey(const InteriorNode* apNode, const K& arKey);
};

// src: PC_PDB_2019 0x141ced8b0
template <>
unsigned int PageBasics<BSResource::ID, 2048>::QPosForKey(const InteriorNode* apNode, const BSResource::ID& arKey)
{
    unsigned int uiLow = 0;
    unsigned int uiHigh = Count(apNode);
    while (uiLow < uiHigh)
    {
        unsigned int uiMid = (uiLow + uiHigh) >> 1;
        const BSResource::ID& rKey = apNode->KeyA[uiMid];
        if (arKey == rKey)
        {
            uiHigh = uiMid;
            break;
        }
        if (arKey < rKey)
            uiHigh = uiMid;
        else
            uiLow = uiMid + 1;
    }
    return uiHigh;
}
}
}   // namespace f4m_141ced8b0

// @f4 0x141ced970
namespace f4m_141ced970 {
namespace BSTextureArray
{
    struct Info
    {
        unsigned __int64 QSizeKey() const { return (static_cast<unsigned __int64>(uiHeight) << 32) | uiWidth; }
        unsigned __int64 QFormatKey() const { return (static_cast<unsigned __int64>(uiUserKey) << 32) | uiFormat; }

        bool operator==(const Info& arInfo) const
        {
            return QSizeKey() == arInfo.QSizeKey() && QFormatKey() == arInfo.QFormatKey();
        }
        bool operator<(const Info& arInfo) const
        {
            unsigned __int64 lhs = QSizeKey();
            unsigned __int64 rhs = arInfo.QSizeKey();
            if (lhs > rhs)
                return false;
            if (lhs != rhs)
                return true;
            return QFormatKey() < arInfo.QFormatKey();
        }

        unsigned int uiWidth;
        unsigned int uiHeight;
        unsigned int uiFormat;
        unsigned int uiUserKey;
    };
}

namespace BSBTreeFile
{
    template <class Key, unsigned int PageSize>
    struct PageBasics
    {
        enum
        {
            kMaxKeys = (PageSize - 2 * sizeof(unsigned __int64)) / (sizeof(Key) + sizeof(unsigned __int64))
        };

        struct InteriorNode
        {
            Key KeyA[kMaxKeys];
            unsigned __int64 uiPageIndexA[kMaxKeys + 1];
        };

        struct InteriorPage
        {
            InteriorNode node;
            unsigned __int64 metadataWord0;
            unsigned __int64 metadataWord1;
            unsigned int metadataWord2;
            unsigned int keyCount;
        };

        static unsigned int QPosForKey(const InteriorNode* apNode, const Key& arKey);
    };

    // src: PC_PDB_2019 0x141ced970
    template <>
    unsigned int PageBasics<BSTextureArray::Info, 2048>::QPosForKey(const InteriorNode* apNode, const BSTextureArray::Info& arKey)
    {
        unsigned int uiLow = 0;
        unsigned int uiHigh = reinterpret_cast<const InteriorPage*>(apNode)->keyCount;
        while (uiLow < uiHigh)
        {
            unsigned int uiMid = (uiLow + uiHigh) >> 1;
            if (arKey == apNode->KeyA[uiMid])
            {
                uiHigh = uiMid;
                break;
            }
            if (arKey < apNode->KeyA[uiMid])
                uiHigh = uiMid;
            else
                uiLow = uiMid + 1;
        }
        return uiHigh;
    }
}
}   // namespace f4m_141ced970

// @f4 0x141ceda80
namespace f4m_141ceda80 {
struct Container_FUN_141ceda80 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    uint8_t* data;
};

struct Key_FUN_141ceda80 {
    void* ptr;
    uint32_t value;
    int32_t index;
};

struct IdArray_FUN_141ceda80 : BSTArrayHeapAllocator, BSTArrayBase {
};

bool FUN_141cea370(Container_FUN_141ceda80* container, void* sub, void* entry);
void FUN_141ceb150(Container_FUN_141ceda80* container, void* sub, Key_FUN_141ceda80* key);

void FUN_141ceda80(void* self, uint32_t id) {
    uint8_t* me = (uint8_t*)self;
    Container_FUN_141ceda80* container = (Container_FUN_141ceda80*)(me + 0x108);
    void* sub = me + 0x60;
    if (!FUN_141cea370(container, sub, container->data + (uint64_t)id * 32)) {
        return;
    }
    {
        Key_FUN_141ceda80 key;
        key.ptr = 0;
        key.value = 0;
        key.index = -1;
        FUN_141ceb150(container, sub, &key);
    }
    IdArray_FUN_141ceda80* array = (IdArray_FUN_141ceda80*)(me + 0x158);
    uint32_t index;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
        index = array->AddUninitialized(functor, array->capacity, 4);
    }
    if (index != 0xffffffff) {
        uint32_t* slot = (uint32_t*)array->data + index;
        if (slot) {
            *slot = id;
        }
    }
}
}   // namespace f4m_141ceda80

// @f4 0x141cedcf0
namespace f4m_141cedcf0 {
struct SlotTable141cee430
{
    uint8_t unknown000[0x7fc];
    uint32_t unknown7fc;

    void Remove(unsigned int, unsigned int);
};

void FUN_141cedcf0(SlotTable141cee430* object, unsigned int index)
{
    unsigned int count = object->unknown7fc;
    --count;
    --index;
    object->Remove(index, count);
    object->unknown7fc = count;
}
}   // namespace f4m_141cedcf0

// @f4 0x141cedd20
namespace f4m_141cedd20 {
struct InteriorNode  // src: PDB 1.10.155
{
    unsigned char m_pad[0x7fc];
    unsigned int uiHeight;
};

// BSBTreeFile::PageBasics<BSTextureArray::Info,2048>::ShiftLeft  // src: PDB 1.10.155
void FUN_141cee4b0(InteriorNode* apNode, unsigned int auiPos, unsigned int auiCount);

// BSBTreeFile::PageBasics<BSTextureArray::Info,2048>::RemoveAt  // src: PDB 1.10.155
void FUN_141cedd20(InteriorNode* apNode, unsigned int auiPos)
{
    unsigned int newHeight = apNode->uiHeight - 1;
    FUN_141cee4b0(apNode, auiPos - 1, newHeight);
    apNode->uiHeight = newHeight;
}
}   // namespace f4m_141cedd20

// @f4 0x141cedd50
namespace f4m_141cedd50 {
// src: PC_PDB_2019 0x141cedd50


template <class T>
class NiPointer {
public:
    T* pObject;
};
struct BSTSingletonSDMOpStaticBuffer {
};
template <class T, class Op>
class BSTSingletonSDM {
public:
    unsigned char pad_0000[8];
};
class NiTexture : public NiRefObject {
public:
    BSFixedString m_kName;
    unsigned int uiFlags;
    NiTexture* m_pkPrev;
    NiTexture* m_pkNext;
    void* spStream;
    void* pRendererTexture;
    unsigned char DesiredDegradeLevel;
    unsigned char SavedDegradeLevel;
    bool m_bIsDDX;
};

namespace BSResource {
struct ID;
}

namespace BSTextureArray {

struct Info {
    uint32_t uiWidth;
    uint32_t uiHeight;
    uint32_t uiFormat;
    uint32_t uiUserKey;
};

class MasterTexture;
class PagerType {
public:
    uint32_t uiPageSize;
};

} // namespace BSTextureArray

namespace BSBTreeFile {

template <class EntryT, class KeyT, int PageSize>
struct PGFSEDL {
    typedef EntryT Entry;
    typedef KeyT Key;
    struct LeafNode { Entry EntryA[84]; };
};

template <class PagerT, class PageT, int MaxDepth>
class BPTree {
public:
    typedef typename PageT::Entry Entry;
    typedef typename PageT::Key Key;

    struct PagePtr { typename PageT::LeafNode* pLN; };

    struct Cursor {
        struct PageEntry {
            PagePtr pPage;
            uint64_t uiPageIndex;
        };
        PageEntry PageA[MaxDepth];
        uint32_t uiPosA[MaxDepth];
        uint32_t uiDepth;
    };

    bool CursorGoto(Cursor& cursor, const Key& key) const throw();
    bool CursorGetAt(const Cursor& cursor, Entry& entry) const throw();
    bool CursorRemoveAt(Cursor& cursor, Entry& entry) throw();

    PagerT* pFPol;
    PagePtr pRoot;
    uint64_t uiRootPageIndex;
    uint32_t uiActive;
    uint32_t uiDepth;
};

} // namespace BSBTreeFile

namespace BSTextureArray {

class Texture : public NiTexture {
public:
    float* pfLODLevel;
    void* pLODLevelsBuffer;
    bool bDirty;
};

class MasterTexture : public Texture {
public:
    struct IDToVirtualEntry;
    struct VirtualToPhysicalEntry;
    struct PhysicalEntry;
    typedef BSBTreeFile::BPTree<PagerType,
        BSBTreeFile::PGFSEDL<IDToVirtualEntry, BSResource::ID, 2048>, 7> VirtualTree;

    VirtualTree::Cursor Cursor;
    Info CreationInfo;
    PagerType Pg;
    VirtualTree IDToVirtualTree;
    BSTArray<VirtualToPhysicalEntry, BSTArrayHeapAllocator> VirtualToPhysicalA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> VirtualPriorizedA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> VirtualAvailableA;
    PhysicalEntry* PhysicalEntryA;
    PhysicalEntry* pFree;
    PhysicalEntry* pLRU;
    MasterTexture* pNext;
    BSReadWriteLock Lock;
    uint32_t uiTotalEntry;
    uint32_t uiUsedSlices;
    bool bMappingPending;
};

class MasterTextureDB : public BSTSingletonSDM<MasterTextureDB, BSTSingletonSDMOpStaticBuffer> {
public:
    struct Entry {
        Info Key;
        MasterTexture* pValue;
    };

    typedef BSBTreeFile::BPTree<
        PagerType,
        BSBTreeFile::PGFSEDL<Entry, Info, 2048>,
        7> TreeType;

    void RemoveAt(const Info& arInfo, MasterTexture* apTexture);

    TreeType::Cursor Cursor;
    Entry LocalEntry;
    PagerType Pg;
    TreeType Tr;
    BSTArray<NiPointer<MasterTexture>, BSTArrayHeapAllocator> PermanentMasterA;
    BSTArray<MasterTexture*, BSTArrayHeapAllocator> PendingMappingsA;
    BSSpinLock Lock;
    uint32_t uiTotalTextures;
};

void MasterTextureDB::RemoveAt(const Info& arInfo, MasterTexture* apTexture) {
    BSAutoLock<BSSpinLock> autoLock(Lock);
    TreeType& tree = Tr;
    TreeType::Cursor& cursor = Cursor;
    if (!tree.CursorGoto(cursor, arInfo) || !tree.CursorGetAt(cursor, LocalEntry)) {
        return;
    }
    MasterTexture** link = &LocalEntry.pValue;
    MasterTexture* texture = *link;
    bool removed = false;
    while (texture && !removed) {
        if (texture == apTexture) {
            *link = texture->pNext;
            removed = true;
        } else {
            link = &texture->pNext;
        }
        texture = *link;
    }
    if (removed) {
        --uiTotalTextures;
        if (LocalEntry.pValue) {
            if (cursor.uiDepth == tree.uiDepth) {
                const uint32_t leafLevel = cursor.uiDepth - 1;
                const uint32_t position = cursor.uiPosA[leafLevel];
                const TreeType::PagePtr page = cursor.PageA[leafLevel].pPage;
                const Entry& source = LocalEntry;
                page.pLN->EntryA[position].Key = source.Key;
                page.pLN->EntryA[position].pValue = source.pValue;
            }
        } else {
            tree.CursorRemoveAt(cursor, LocalEntry);
        }
    }
}

} // namespace BSTextureArray
}   // namespace f4m_141cedd50

// @f4 0x141cedeb0
namespace f4m_141cedeb0 {
// src: PC_PDB_2019 0x141cedeb0

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t m_uiThreadID;
    uint32_t m_uiState;
};

template <class T>
struct BSAutoLockWriteLockPolicy {
    static void Lock(T& aLock) { aLock.LockForWrite(); }
    static void Unlock(T& aLock) { aLock.UnlockWrite(); }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t aIndex) { return static_cast<T*>(data)[aIndex]; }
    const T& operator[](uint32_t aIndex) const { return static_cast<const T*>(data)[aIndex]; }
};

namespace BSTextureArray {

class Texture {
public:
    virtual ~Texture();
    char m_textureData[0x58];
};

class MasterTexture : public Texture {
public:
    struct VirtualToPhysicalEntry {
        uint32_t m_idFile;
        char m_idExt[4];
        uint32_t m_idDir;
        uint32_t uiRefCount;
        uint32_t m_flags;
        uint32_t m_priority;
        uint32_t m_slice;
        uint32_t m_reserved;
    };

    struct PhysicalEntry {
        PhysicalEntry* pPrev;
        PhysicalEntry* pNext;
        uint32_t uiRefCount;
        uint32_t uiVirtualIndex;
        volatile unsigned int uiLoadState;
        uint32_t m_reserved;
    };

    virtual void RemoveDataFromTexture(unsigned int auiIndex) throw();

private:
    void DeallocateEntry(PhysicalEntry* apEntry) throw();
    void RecycleVirtual(unsigned int auiVirtualIndex) throw();

    char Cursor[0x90];
    char CreationInfo[0x10];
    char Pg[8];
    char IDToVirtualTree[0x20];
    BSTArray<VirtualToPhysicalEntry, BSTArrayHeapAllocator> VirtualToPhysicalA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> VirtualPriorizedA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> VirtualAvailableA;
    PhysicalEntry* PhysicalEntryA;
    PhysicalEntry* pFree;
    PhysicalEntry* pLRU;
    MasterTexture* pNext;
    BSReadWriteLock Lock;
    unsigned int uiTotalEntry;
    unsigned int uiUsedSlices;
    bool bMappingPending;
};

void MasterTexture::RemoveDataFromTexture(unsigned int auiIndex) throw() {
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> autoLock(Lock);
    if (auiIndex != (unsigned int)-1) {
        PhysicalEntry* entry = &PhysicalEntryA[auiIndex];
        uint32_t virtualIndex = entry->uiVirtualIndex;
        uint32_t virtRefCount = --VirtualToPhysicalA[virtualIndex].uiRefCount;
        if (--entry->uiRefCount == 0) {
            if (entry->uiLoadState && virtRefCount == 0) {
                RecycleVirtual(virtualIndex);
                DeallocateEntry(entry);
            } else {
                if (pLRU) {
                    entry->pNext = pLRU;
                    entry->pPrev = pLRU->pPrev;
                    pLRU->pPrev->pNext = entry;
                    pLRU->pPrev = entry;
                } else {
                    entry->pNext = entry;
                    entry->pPrev = entry;
                }
                pLRU = entry;
            }
        }
    }
}

} // namespace BSTextureArray
}   // namespace f4m_141cedeb0

// @f4 0x141cedfe0
namespace f4m_141cedfe0 {
// A 128-bit key stored as four 32-bit words, compared as two 64-bit halves.
struct Key_141cedfe0
{
    uint32_t data[4];

    uint64_t High() const { return ((uint64_t)data[1] << 32) | data[0]; }
    uint64_t Low() const { return ((uint64_t)data[3] << 32) | data[2]; }

    bool operator>(const Key_141cedfe0& other) const
    {
        if (High() < other.High())
            return false;
        if (High() != other.High())
            return true;
        return Low() > other.Low();
    }
    bool operator==(const Key_141cedfe0& other) const { return High() == other.High() && Low() == other.Low(); }
};

struct Entry_141cedfe0
{
    Key_141cedfe0 key;                       // 0x00
    void* value;                             // 0x10
};

// A small sorted map stored inline; the top bit of the count word is a flag.
struct SortedMap_141cedfe0
{
    Entry_141cedfe0 entries[85];             // 0x000
    char pad7f8[4];
    uint32_t count : 31;                     // 0x7fc
    uint32_t flag : 1;

    bool FUN_141cedfe0(const Key_141cedfe0& key, uint32_t* index);
};

// Binary search: stores the lower-bound index and returns whether the key is present.
bool SortedMap_141cedfe0::FUN_141cedfe0(const Key_141cedfe0& key, uint32_t* index)
{
    uint32_t size = count;
    uint32_t low = 0;
    uint32_t high = size;
    while (low < high)
    {
        uint32_t middle = (low + high) >> 1;
        if (key > entries[middle].key)
            low = middle + 1;
        else
            high = middle;
    }
    *index = high;
    return high < size && entries[high].key == key;
}
}   // namespace f4m_141cedfe0
