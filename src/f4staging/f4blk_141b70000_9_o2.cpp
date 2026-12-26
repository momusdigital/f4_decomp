// src/f4staging/f4blk_141b70000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <string.h>
#include <intrin.h>
#include <new>
#include <stdint.h>
#include "NiPoint3.h"
#include "BSSpinLock.h"

// @f4 0x141b791c0
namespace f4m_141b791c0 {
extern void* DAT_145c05fe8;
void FUN_141b756f0(void*);

void FUN_141b791c0()
{
    if (DAT_145c05fe8 != 0)
    {
        FUN_141b756f0(DAT_145c05fe8);
        DAT_145c05fe8 = 0;
    }
}
}   // namespace f4m_141b791c0

// @f4 0x141b791f0
namespace f4m_141b791f0 {
// BSResource::SDirectory2::ThreadCursor: the singleton object (destroyed through its virtual destructor).
class BSResource_SDirectory2_ThreadCursor {
public:
    virtual ~BSResource_SDirectory2_ThreadCursor();
};

extern BSResource_SDirectory2_ThreadCursor* g_145c05ff0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSResource::SDirectory2::ThreadCursor,BSTSingletonSDMOpStaticBuffer>
struct BSResource_SDirectory2_ThreadCursorSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_SDirectory2_ThreadCursorSDM::KillSDM()
{
    if (g_145c05ff0) {
        g_145c05ff0->~BSResource_SDirectory2_ThreadCursor();
        g_145c05ff0 = nullptr;
    }
}
}   // namespace f4m_141b791f0

// @f4 0x141b79220
namespace f4m_141b79220 {
extern void* DAT_145c05fe8;
void FUN_141b756f0(void*);

void FUN_141b79220()
{
    if (DAT_145c05fe8 != 0)
    {
        FUN_141b756f0(DAT_145c05fe8);
        DAT_145c05fe8 = 0;
    }
}
}   // namespace f4m_141b79220

// @f4 0x141b79250
namespace f4m_141b79250 {
// BSResource::SDirectory2::ThreadCursor: the singleton object (destroyed through its virtual destructor).
class BSResource_SDirectory2_ThreadCursor {
public:
    virtual ~BSResource_SDirectory2_ThreadCursor();
};

extern BSResource_SDirectory2_ThreadCursor* g_145c05ff0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::SDirectory2::ThreadCursor,BSTSingletonSDMOpStaticBuffer<BSResource::SDirectory2::ThreadCursor>>>
struct BSResource_SDirectory2_ThreadCursorSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_SDirectory2_ThreadCursorSDMBase::KillSDM()
{
    if (g_145c05ff0) {
        g_145c05ff0->~BSResource_SDirectory2_ThreadCursor();
        g_145c05ff0 = nullptr;
    }
}
}   // namespace f4m_141b79250

// @f4 0x141b792b0
namespace f4m_141b792b0 {
struct BSTEventSinkBSResource_ArchiveRegisteredEvent;  // BSTEventSink<BSResource::ArchiveRegisteredEvent>

// BSTArray<BSTEventSink<BSResource::ArchiveRegisteredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_ArchiveRegisteredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSResource_ArchiveRegisteredEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSResource_ArchiveRegisteredEvent*));
}
}   // namespace f4m_141b792b0

// @f4 0x141b792e0
namespace f4m_141b792e0 {
struct BSTEventSinkBSResource_Archive2_ClearRegistryEvent;  // BSTEventSink<BSResource::Archive2::ClearRegistryEvent>

// BSTArray<BSTEventSink<BSResource::Archive2::ClearRegistryEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_Archive2_ClearRegistryEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSResource_Archive2_ClearRegistryEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSResource_Archive2_ClearRegistryEvent*));
}
}   // namespace f4m_141b792e0

// @f4 0x141b79310
namespace f4m_141b79310 {
struct BSTEventSinkBSResource_Archive2_RegisteredEvent;  // BSTEventSink<BSResource::Archive2::RegisteredEvent>

// BSTArray<BSTEventSink<BSResource::Archive2::RegisteredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_Archive2_RegisteredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSResource_Archive2_RegisteredEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSResource_Archive2_RegisteredEvent*));
}
}   // namespace f4m_141b79310

// @f4 0x141b79340
namespace f4m_141b79340 {
struct BSTEventSinkBSResource_Archive2_StreamOpenedEvent;  // BSTEventSink<BSResource::Archive2::StreamOpenedEvent>

// BSTArray<BSTEventSink<BSResource::Archive2::StreamOpenedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_Archive2_StreamOpenedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSResource_Archive2_StreamOpenedEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSResource_Archive2_StreamOpenedEvent*));
}
}   // namespace f4m_141b79340

// @f4 0x141b79370
namespace f4m_141b79370 {
struct BSResource_SDirectory2_Cursor;  // BSResource::SDirectory2::Cursor

// BSTArray<BSResource::SDirectory2::Cursor*, BSTArrayHeapAllocator>
struct BSResource_SDirectory2_CursorPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSResource_SDirectory2_CursorPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSResource_SDirectory2_Cursor*));
}
}   // namespace f4m_141b79370

// @f4 0x141b793e0
namespace f4m_141b793e0 {
struct Vec3_141b793e0 { float x, y, z; };

void FUN_141b793e0(Vec3_141b793e0* base, uint32_t dst, uint32_t src, uint32_t count)
{
    if (src == dst)
        return;
    if (count == 0)
        return;
    uint32_t bytes12 = count * sizeof(Vec3_141b793e0);
    uint32_t bytes8 = count * sizeof(uint64_t);
    memmove_s(base + dst, bytes12, base + src, bytes12);
    uint64_t* second = (uint64_t*)base;
    memmove_s(second + ((uint64_t)dst + 0x133), bytes8, second + ((uint64_t)src + 0x133), bytes8);
}
}   // namespace f4m_141b793e0

// @f4 0x141b794b0
namespace f4m_141b794b0 {
extern "C" {
extern void* DAT_142c18040;
}

namespace BSResource {
struct ID {
    uint8_t data[12];
};
}

namespace BSBTreeFile {

template <typename T, unsigned int N>
struct PageBasics {
    struct InteriorNode {
        BSResource::ID KeyA[204];
        uint64_t uiPageIndexA[205];
    };

    static void MoveRight(InteriorNode* apNode, unsigned int auiStart, unsigned int auiDest, unsigned int auiCount);
};

}

// src: PC_PDB_2019 0x141b794b0
void BSBTreeFile::PageBasics<BSResource::ID, 4096>::MoveRight(InteriorNode* apNode, unsigned int auiStart, unsigned int auiDest, unsigned int auiCount)
{
    if (auiDest == auiStart)
        return;
    if (!auiCount)
        return;

    unsigned int start = auiStart;
    unsigned int dest = auiDest;
    unsigned int keyBytes = auiCount * sizeof(BSResource::ID);
    unsigned int indexBytes = auiCount * sizeof(uint64_t);

    ((void* (__cdecl*)(void*, size_t, const void*, size_t))DAT_142c18040)(apNode->KeyA + dest, keyBytes, apNode->KeyA + start, keyBytes);
    ((void* (__cdecl*)(void*, size_t, const void*, size_t))DAT_142c18040)((uint8_t*)apNode + 2456 + dest * sizeof(uint64_t), indexBytes, (uint8_t*)apNode + 2456 + start * sizeof(uint64_t), indexBytes);
}
}   // namespace f4m_141b794b0

// @f4 0x141b79580
namespace f4m_141b79580 {
// src: PC_PDB_2019 0x141b79580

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
void PageBasics<BSResource::ID, 4096>::MoveToNode(InteriorNode* __restrict apDest, uint32_t auiDestPos, InteriorNode* __restrict apSrc, uint32_t auiSourcePos, uint32_t auiCount) {
    if (auiCount != 0) {
        uint32_t keyBytes = auiCount * uint32_t(sizeof(BSResource::ID));
        uint32_t idxBytes = auiCount * uint32_t(sizeof(uint64_t));
        memcpy_s(apDest->KeyA + auiDestPos, keyBytes, apSrc->KeyA + auiSourcePos, keyBytes);
        memcpy_s(&apDest->uiPageIndexA[1] + auiDestPos, idxBytes, &apSrc->uiPageIndexA[1] + auiSourcePos, idxBytes);
    }
}
}
}   // namespace f4m_141b79580

// @f4 0x141b79620
namespace f4m_141b79620 {
uint64_t FUN_141b59dd0(uint64_t, uint64_t);

uint64_t FUN_141b79620(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    outputValue1 = 0;
    const uint64_t callResult1 = FUN_141b59dd0(value1, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value4 = outputValue1;
    *reinterpret_cast<uint64_t*>(arg2) = value4;
    return callResult1;
}
}   // namespace f4m_141b79620

// @f4 0x141b79650
namespace f4m_141b79650 {
struct BlockAllocator;

// One 4 KiB state block.
struct StateBlock
{
    NiPoint3 position;              // 0x000
    uint8_t pad00c[0x990 - 0x00c];
    void* handle;                   // 0x990
    void* context;                  // 0x998
    uint8_t pad9a0[0xffc - 0x9a0];
    uint32_t active;                // 0xffc
};

bool FUN_141b59dd0(BlockAllocator* allocator, StateBlock** block, void** handle);

// Stack of saved state blocks over the current one.
struct StateStack
{
    BlockAllocator* allocator;  // 0x00
    StateBlock* current;        // 0x08
    uint8_t pad10[0x0c];
    uint32_t depth;             // 0x1c

    void FUN_141b79650(const NiPoint3& position, void* context);
};

// Saves the current block into a newly allocated one and restarts the current block at position.
void StateStack::FUN_141b79650(const NiPoint3& position, void* context)
{
    void* handle = 0;
    StateBlock* saved = 0;
    if (FUN_141b59dd0(allocator, &saved, &handle))
    {
        memcpy_s(saved, sizeof(StateBlock), current, sizeof(StateBlock));
        StateBlock* block = current;
        void* blockHandle = handle;
        new (&block->position) NiPoint3(position);
        block->handle = blockHandle;
        block->context = context;
        block->active = 1;
        ++depth;
    }
}
}   // namespace f4m_141b79650

// @f4 0x141b796f0
namespace f4m_141b796f0 {
namespace BSResource {
enum ErrorCode {
    kErrorNone = 0
};

class Stream;

template <class T, class R>
class BSTSmartPointerIntrusiveRefCount;

template <class T, class R>
class BSTSmartPointer {
public:
    T* pPtr;
};

namespace Archive2 {
namespace DataReader {

class DataLoader {
public:
    char pad30[0x30];
    char CurrentString[260];
    uint32_t TotalStrings;
    uint32_t NextStringIndex;
    uint16_t CurrentStringLength;

    ErrorCode GetData_GetData(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount<BSResource::Stream, void> >& arspStream, void* pData, uint64_t uiSize);
};

class StringLoader : public DataLoader {
public:
    ErrorCode NextString(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount<BSResource::Stream, void> >& arspStream);
};

}
}
}

extern "C" BSResource::ErrorCode FUN_141b78970(void* self, const void* stream, void* data, uint64_t size);

// src: PC_PDB_2019 0x141b796f0
BSResource::ErrorCode BSResource::Archive2::DataReader::StringLoader::NextString(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount<BSResource::Stream, void> >& arspStream)
{
    BSResource::ErrorCode result = (BSResource::ErrorCode)0;
    uint16_t zero = 0;

    if (NextStringIndex < TotalStrings) {
        result = FUN_141b78970(this, &arspStream, &CurrentStringLength, 2);
        if (result == BSResource::kErrorNone) {
            result = FUN_141b78970(this, &arspStream, CurrentString, CurrentStringLength);
            if (result != BSResource::kErrorNone)
                CurrentStringLength = zero;
        } else {
            CurrentStringLength = zero;
        }
        ++NextStringIndex;
    } else {
        CurrentStringLength = zero;
    }

    CurrentString[CurrentStringLength] = (char)zero;
    return result;
}
}   // namespace f4m_141b796f0

// @f4 0x141b79780
namespace f4m_141b79780 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141b79780Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown141b79780Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent141b79780;
class Unknown141b79780;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink141b79780 {
public:
    virtual ~UnknownSink141b79780();
    virtual int ProcessEvent(const UnknownEvent141b79780* event, Unknown141b79780* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown141b79780 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink141b79780*> sinks;
    BSTArray<UnknownSink141b79780*> pendingRegisters;
    BSTArray<UnknownSink141b79780*> pendingUnregisters;
    int8_t notifying;

    void FUN_141b79780(const UnknownEvent141b79780* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown141b79780::FUN_141b79780(const UnknownEvent141b79780* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_141b79780

// @f4 0x141b79a80
namespace f4m_141b79a80 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141b79a80Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown141b79a80Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent141b79a80;
class Unknown141b79a80;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink141b79a80 {
public:
    virtual ~UnknownSink141b79a80();
    virtual int ProcessEvent(const UnknownEvent141b79a80* event, Unknown141b79a80* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown141b79a80 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink141b79a80*> sinks;
    BSTArray<UnknownSink141b79a80*> pendingRegisters;
    BSTArray<UnknownSink141b79a80*> pendingUnregisters;
    int8_t notifying;

    void FUN_141b79a80(const UnknownEvent141b79a80* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown141b79a80::FUN_141b79a80(const UnknownEvent141b79a80* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_141b79a80

// @f4 0x141b79d80
namespace f4m_141b79d80 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141b79d80Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown141b79d80Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent141b79d80;
class Unknown141b79d80;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink141b79d80 {
public:
    virtual ~UnknownSink141b79d80();
    virtual int ProcessEvent(const UnknownEvent141b79d80* event, Unknown141b79d80* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown141b79d80 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink141b79d80*> sinks;
    BSTArray<UnknownSink141b79d80*> pendingRegisters;
    BSTArray<UnknownSink141b79d80*> pendingUnregisters;
    int8_t notifying;

    void FUN_141b79d80(const UnknownEvent141b79d80* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown141b79d80::FUN_141b79d80(const UnknownEvent141b79d80* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_141b79d80
