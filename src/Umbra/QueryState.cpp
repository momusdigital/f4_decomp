// Functions of Umbra/QueryState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <cmath>
#include <cstdint>
#include "NiPoint3.h"
#include <new>
#include <stdint.h>
#include <intrin.h>

// @f4 0x1428b8610
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void Umbra_QueryState_setGateStates(UnkObject* self, void* value) {
    self->unk18 = value;
}

// @f4 0x142902a40
namespace ns_Umbra_QueryState_ctor {
struct Buffer
{
    uint8_t* unk00;
    uint8_t* unk08;
    uint8_t* unk10;
    uint8_t* unk18;
    uint64_t unk20;
};

struct Object
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
    uint64_t unk40;
    Buffer unk48;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    Buffer* unk98;
    uint32_t unkA0;
    uint32_t unkA4;
    uint32_t unkA8;
    uint32_t unkAC;
    uint32_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
};

Object* Umbra_QueryState_ctor(Object* object, uint8_t* buffer, uint64_t size)
{
    uint64_t zero = 0;
    Buffer* nested = &object->unk48;
    uint8_t* aligned = reinterpret_cast<uint8_t*>((uintptr_t)(buffer + 15) & ~(uintptr_t)15);
    object->unk00 = zero;
    uint8_t* end = buffer + size;
    object->unk08 = zero;
    object->unk10 = zero;
    object->unk18 = zero;
    object->unk20 = zero;
    object->unk30 = zero;
    object->unk38 = (uint32_t)zero;
    object->unk40 = zero;

    nested->unk10 = end;
    nested->unk00 = reinterpret_cast<uint8_t*>(zero);

    nested->unk08 = aligned;
    nested->unk18 = aligned;
    nested->unk20 = static_cast<uint64_t>(end - aligned);

    object->unk78 = zero;
    object->unk80 = zero;
    object->unk70 = zero;
    object->unk88 = zero;
    object->unk90 = zero;

    object->unk98 = nested;
    object->unkA0 = 1;
    object->unkA4 = 1;
    object->unkA8 = 1;

    Object* result = object;
    (&object->unkB0)[0] = 0xffffffff;
    (&object->unkB8)[0] = zero;
    (&object->unkC0)[0] = zero;
    (&object->unkC8)[0] = zero;

    return result;
}
}   // namespace ns_Umbra_QueryState_ctor

// @f4 0x1429042f0
// A self-relative offset to data stored after the table (0 = none).
struct RelOffset
{
    uint32_t value;
};

// Table header: entry count at +0x7c, offset of the sorted start table at +0xb4.
struct RangeTable
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70;
    uint32_t unk78;
    int count;              // +0x7c
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8;
    uint32_t unkB0;
    RelOffset startsOffset; // +0xb4
};

struct RangeList
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    int count;              // +0x50
};

struct UseCounter
{
    int unk00;
    int depth;
};

// Bumps the depth for the length of a scope.
struct DepthGuard
{
    UseCounter* counter;
    int saved;
    DepthGuard(UseCounter* c) : counter(c)
    {
        saved = c->depth;
        c->depth = saved + 1;
    }
    ~DepthGuard()
    {
        if (counter)
            counter->depth = saved;
    }
};

struct RangeLookup
{
    RangeTable* table;      // +0
    RangeList* list;        // +8
    uint64_t unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    UseCounter counter;     // +0xa0
    uint64_t unkA8;
    int extraResult;        // +0xb0
    uint32_t unkB4;
    uint64_t unkB8;
    RangeTable* extraTable; // +0xc0
    uint64_t unkC8;
    int extraBase;          // +0xd0
};

// Returns the index of the range that holds the given position, -1 when out of bounds.
int Umbra_QueryState_findTomeByCluster(RangeLookup* self, int pos)
{
    RangeTable* table;
    if (pos < 0 || pos >= (table = self->table)->count)
        return -1;
    if (!self->list || self->list->count == 0)
        return 0;
    if (pos >= self->extraBase && pos - self->extraBase < self->extraTable->count)
        return self->extraResult;

    RelOffset off = table->startsOffset;
    DepthGuard guard(&self->counter);
    int lo = 0;
    const int* starts = 0;
    if (off.value)
        starts = (const int*)((const char*)table + off.value);
    int hi = (self->list ? self->list->count : 0) - 1;
    while (hi - lo > 0)
    {
        int mid = (lo + 1 + hi) / 2;
        if (pos >= starts[mid])
            lo = mid;
        else
            hi = mid - 1;
    }
    return lo;
}

// @f4 0x1429043f0
namespace ns_Umbra_QueryState_findTomeByClusterPortal {
class Block {
public:
    unsigned int GetEnd() const;

    uint64_t m_b00, m_b08, m_b10, m_b18, m_b20, m_b28, m_b30, m_b38;
    uint64_t m_b40, m_b48, m_b50, m_b58, m_b60, m_b68, m_b70, m_b78;
    uint64_t m_b80, m_b88, m_b90, m_b98, m_ba0, m_ba8, m_bb0;
    uint32_t m_keyOffset;
};

struct ClusterTome {
    uint64_t m_t00, m_t08, m_t10, m_t18, m_t20, m_t28, m_t30, m_t38;
    uint64_t m_t40, m_t48;
    int m_portalCount;
};

struct QueryCounters {
    int m_queries;
    int m_active;
};

struct ActiveGuard {
    QueryCounters* m_p;
    int m_old;

    ActiveGuard(QueryCounters* p) : m_p(p), m_old(p->m_active) { p->m_active = m_old + 1; }
    ~ActiveGuard() { if (m_p) m_p->m_active = m_old; }
};

struct KeyOff {
    uint32_t v;
};

static inline KeyOff loadKey(const Block* b) {
    KeyOff k;
    k.v = b->m_keyOffset;
    return k;
}

namespace Umbra {

class QueryState {
public:
    int findTomeByClusterPortal(int a1);

private:
    Block* m_block;
    ClusterTome* m_tome;
    uint64_t m_s10, m_s18, m_s20, m_s28, m_s30, m_s38, m_s40, m_s48;
    uint64_t m_s50, m_s58, m_s60, m_s68, m_s70, m_s78, m_s80, m_s88;
    uint64_t m_s90, m_s98;
    QueryCounters m_counters;
    uint64_t m_sa8;
    int m_cachedTome;
    uint32_t m_sb4, m_sb8, m_sbc, m_sc0, m_sc4, m_sc8, m_scc, m_sd0;
    int m_cacheFirst;
    int m_cacheCount;
};

// src: PDB 1.10.155
int QueryState::findTomeByClusterPortal(int a1) {
    KeyOff key;
    if (a1 < 0)
        goto invalid;

    Block* block = m_block;
    if (a1 >= (int)block->GetEnd())
        goto invalid;

    if (!m_tome || !m_tome->m_portalCount)
        return 0;

    if (a1 >= m_cacheFirst && a1 - m_cacheFirst < m_cacheCount)
        return m_cachedTome;

    key = loadKey(block);
    int result;
    {
        int low = 0;
        ActiveGuard guard(&m_counters);
        const int* keys = 0;
        if (key.v)
            keys = (const int*)((const char*)block + key.v);
        int high = (m_tome ? m_tome->m_portalCount : 0) - 1;
        while (high - low > 0) {
            int mid = (low + 1 + high) / 2;
            if (a1 >= keys[mid])
                low = mid;
            else
                high = mid - 1;
        }
        result = low;
    }
    return result;

invalid:
    return -1;
}

} // namespace Umbra
}   // namespace ns_Umbra_QueryState_findTomeByClusterPortal

// @f4 0x1429049c0
namespace ns_Umbra_QueryState_getTagManager {
namespace Umbra {

// TagManager: hands out tags for one query; returned by value.
class TagManager {
public:
    explicit TagManager(uint32_t tag) : current(tag), first(tag) {}

private:
    uint32_t current;
    uint32_t first;
};

// QueryState: the working state of a visibility query (only the field this function reads).
class QueryState {
public:
    TagManager getTagManager() const;  // src: modding community (Buffout 4 PDB)

private:
    uint8_t state[0xA4];
    uint32_t tag;  // 0xA4
};

// A tag manager that starts at this query's tag.
TagManager QueryState::getTagManager() const
{
    return TagManager(tag);
}

}  // namespace Umbra
}   // namespace ns_Umbra_QueryState_getTagManager

// @f4 0x1429049e0
// The object this accessor reads from; it hands back the pointer kept at 0x10.
struct Rec {
    uint64_t unk00;   // 0x00
    uint64_t unk08;   // 0x08
    void* unk10;      // 0x10
};

void* Umbra_QueryState_getTileArray(Rec* self)
{
    return self->unk10;
}

// @f4 0x142904af0
struct Object;

Object* Umbra_QueryState_importRemoteObj(Object* self, Object* other)
{
    return other;
}

// @f4 0x142905060
namespace ns_Umbra_QueryState_mapTome {
namespace Umbra
{
    // Private stand-ins until include/ has the types; field names below are
    // ours, gaps are named by offset.
    struct Tome
    {
        uint8_t unknown000[0xb4];
        unsigned int unknown0b4;
        unsigned int unknown0b8;
    };

    struct Table
    {
        uint8_t unknown000[0x40];
        uint64_t base;
        uint8_t unknown048[4];
        unsigned int unknown04c;

        // src: reasoned
        void* getEntry(int i) const { return (void*)(base + (unknown04c + i * 32)); }
    };

    class MappedTome
    {
    public:
        int index;
        int unknown004;
        void* entry;
        uint64_t entryValue;
        Tome* tome;
        int start;
        int nextStart;
        int length;
        int unknown02c;

        // src: reasoned (constructors: the default record, and one filled from the tome tables)
        MappedTome() {}
        explicit MappedTome(Tome* t) : index(0), entry(0), entryValue((uint64_t)t), tome(t), start(0), nextStart(0), length(0) {}
        MappedTome(int i, void* e, Tome* t, int ns)
        {
            index = i;
            entry = e;
            entryValue = *(uint64_t*)e;
            this->tome = t;
            nextStart = ns;
            start = ((int*)((char*)t + t->unknown0b4))[i];
            length = ((int*)((char*)t + t->unknown0b8))[i + 1] - ns;
        }
    };

    // src: PDB 1.10.155 (class and method names)
    class QueryState
    {
    public:
        void mapTome(MappedTome& mappedTome, int index);

    private:
        Tome* tome;
        Table* pTable;
        uint8_t unknown010[0xa0];
        MappedTome mappedTome;
    };

    // src: PDB 1.10.155 (class and method names)
    void QueryState::mapTome(MappedTome& mappedTome, int index)
    {
        MappedTome result;
        void* entry = (pTable != 0 && index != -1) ? pTable->getEntry(index) : 0;
        if (entry != 0)
        {
            result = MappedTome(index, entry, tome, ((int*)((char*)tome + tome->unknown0b8))[index]);
            mappedTome = result;
            this->mappedTome = result;
            return;
        }
        result = MappedTome(tome);
        mappedTome = result;
        this->mappedTome = result;
    }
}
}   // namespace ns_Umbra_QueryState_mapTome

// @f4 0x1429055a0
namespace ns_Umbra_QueryState_setQueryData {
// Umbra runtime: sets up the per-tome state of a query. It frees the two mappers of the
// previous tome, resets the stack allocator, and maps two bit arrays of the new tome.
// src: symbol map for QueryState (getTagManager reads the tag manager at A0), ImpTomeCollection (its
// constructor fills 30 and the result at 38), ImpTome, StackAlloc, TagManager, ArrayMapper, DataArray.
// The other class names, the method name and the field names are reasoned guesses.

namespace Umbra
{

class StackAlloc
{
public:
    void* allocate(size_t size, const char* info)
    {
        uint8_t* p = pCurrent;
        uint8_t* next = p + ((size + 15) & ~(size_t)15);
        if (next > pEnd)
            return NULL;
        pCurrent = next;
        return p;
    }
    void deallocate(void* ptr)
    {
        if (ptr)
            pCurrent = (uint8_t*)ptr;
    }
    void reset()
    {
        uiSize = pEnd - pStart;
        pCurrent = pStart;
    }

    StackAlloc* pParent;
    uint8_t* pStart;
    uint8_t* pEnd;
    uint8_t* pCurrent;
    size_t uiSize;
};

class TagManager
{
public:
    uint32_t uiUnknown00;   // meaning unknown
    int iTag;
};

// Saves the current tag and restores it on destruction.
struct ScopedTag
{
    ScopedTag(TagManager* pManager) : pManager(pManager)
    {
        int iTag = pManager->iTag;
        pManager->iTag = iTag + 1;
        iSavedTag = iTag;
    }
    ~ScopedTag()
    {
        if (pManager)
            pManager->iTag = iSavedTag;
    }

    TagManager* pManager;
    int iSavedTag;
};

// An array stored as an offset from a base pointer.
class DataArray
{
public:
    DataArray(const void* pBase, uint32_t uiOffset, int iElemSize, int iCount)
        : pBase(pBase), uiOffset(uiOffset), iElemSize(iElemSize), iCount(iCount) {}

    const void* getPtr() const
    {
        if (!uiOffset)
            return NULL;
        return (const uint8_t*)pBase + uiOffset;
    }

    const void* pBase;
    uint32_t uiOffset;
    int iElemSize;
    int iCount;
};

// Gives access to an array of a tome. With no cache it points straight at the data.
class ArrayMapper
{
public:
    ArrayMapper(StackAlloc* pAlloc, TagManager* pTags, int iElemSize)
        : pAllocator(pAlloc), kTag(pTags)
    {
        iElementSize = iElemSize;
    }

    void setArray(const DataArray& kArray)
    {
        pData = kArray.getPtr();
        iCount = kArray.iCount;
    }

    StackAlloc* pAllocator;     // 00
    const void* pData;          // 08
    const void* pSource;        // 10
    ScopedTag kTag;             // 18
    int iElementSize;           // 28
    int iUnknown2C;             // meaning unknown
    int iUnknown30;             // meaning unknown
    int iCount;                 // 34
};

// Tome data. Only the fields used here are named.
class ImpTome
{
public:
    enum { kVersion = 0x12 };   // name is a guess

    DataArray getFirstArray() const { return DataArray(this, uiFirstArrayOffset, 4, uiPackedCount >> 5); }
    DataArray getMatrix() const { return DataArray(this, uiMatrixOffset, 4, (iCellCount * iBitsPerCell + 31) >> 5); }

    uint16_t usVersion;         // 00
    uint16_t usUnknown02;       // meaning unknown
    uint32_t uiUnknown04;       // meaning unknown
    uint64_t uiUnknown08;       // meaning unknown
    uint64_t uiUnknown10;       // meaning unknown
    uint64_t uiUnknown18;       // meaning unknown
    uint64_t uiUnknown20;       // meaning unknown
    uint32_t uiUnknown28;       // meaning unknown
    uint32_t uiPackedCount;     // 2C: element count of the first array in the high 27 bits (name is a guess)
    uint64_t uiUnknown30;       // meaning unknown
    uint64_t uiUnknown38;       // meaning unknown
    uint64_t uiUnknown40;       // meaning unknown
    uint64_t uiUnknown48;       // meaning unknown
    uint64_t uiUnknown50;       // meaning unknown
    uint64_t uiUnknown58;       // meaning unknown
    uint64_t uiUnknown60;       // meaning unknown
    uint64_t uiUnknown68;       // meaning unknown
    uint64_t uiUnknown70;       // meaning unknown
    uint64_t uiUnknown78;       // meaning unknown
    uint64_t uiUnknown80;       // meaning unknown
    uint64_t uiUnknown88;       // meaning unknown
    int iCellCount;             // 90
    int iBitsPerCell;           // 94
    uint32_t uiMatrixOffset;    // 98: bit matrix, one row per cell (name is a guess)
    uint32_t uiUnknown9C;       // meaning unknown
    uint32_t uiFirstArrayOffset; // A0 (name is a guess)
};

// Tome collection data; the built tome sits at 40.
struct ImpTomeCollection
{
    uint64_t uiUnknown00;       // meaning unknown
    uint64_t uiUnknown08;       // meaning unknown
    uint64_t uiUnknown10;       // meaning unknown
    uint64_t uiUnknown18;       // meaning unknown
    uint64_t uiUnknown20;       // meaning unknown
    uint64_t uiUnknown28;       // meaning unknown
    bool bWideElements;         // 30: 8-byte elements in the first array (name is a guess)
    uint8_t ucUnknown31;        // meaning unknown
    uint16_t usUnknown32;       // meaning unknown
    uint32_t uiUnknown34;       // meaning unknown
    uint64_t uiUnknown38;       // meaning unknown
    const ImpTome* pTome;       // 40
};

// Set to the start of each new tome. Field meanings are unknown; the name is a guess.
struct TomeCursor
{
    TomeCursor(const ImpTome* pTome)
        : iUnknown00(0), pUnknown08(NULL), pTome10(pTome), pTome18(pTome),
          iUnknown20(0), iUnknown24(0), iUnknown28(0)
    {
    }

    int iUnknown00;             // meaning unknown
    const void* pUnknown08;     // meaning unknown
    const ImpTome* pTome10;     // set to the tome; meaning unknown
    const ImpTome* pTome18;     // set to the tome; meaning unknown
    int iUnknown20;             // meaning unknown
    int iUnknown24;             // meaning unknown
    int iUnknown28;             // meaning unknown
};

// Query state over one tome.
struct QueryState
{
    void setTome(const ImpTome* pTome, const ImpTomeCollection* pHolder);

    const ImpTome* pTome;       // 00
    const ImpTomeCollection* pHolder;  // 08
    ArrayMapper* pFirstMapper;  // 10
    uint64_t uiUnknown18;       // meaning unknown
    uint64_t uiUnknown20;       // meaning unknown
    uint64_t uiUnknown28;       // meaning unknown
    ArrayMapper* pMatrixMapper; // 30
    int iBitsPerCell;           // 38
    uint32_t uiUnknown3C;       // meaning unknown
    uint64_t uiUnknown40;       // meaning unknown
    StackAlloc kAllocator;      // 48
    uint64_t uiUnknown70;       // meaning unknown
    uint64_t uiUnknown78;       // meaning unknown
    uint64_t uiUnknown80;       // meaning unknown
    uint64_t uiUnknown88;       // meaning unknown
    uint64_t uiUnknown90;       // meaning unknown
    uint64_t uiUnknown98;       // meaning unknown
    TagManager kTagManager;     // A0
    uint64_t uiUnknownA8;       // meaning unknown
    TomeCursor kCursor;         // B0
};

}

using namespace Umbra;

// src: reasoned name (frees the mappers of the old tome, then maps the arrays of the new one)
void QueryState::setTome(const ImpTome* pNewTome, const ImpTomeCollection* pNewHolder)
{
    if (pMatrixMapper)
    {
        pMatrixMapper->~ArrayMapper();
        kAllocator.deallocate(pMatrixMapper);
    }
    if (pFirstMapper)
    {
        pFirstMapper->~ArrayMapper();
        kAllocator.deallocate(pFirstMapper);
    }
    kAllocator.reset();

    pTome = NULL;
    pHolder = NULL;
    pMatrixMapper = NULL;
    pFirstMapper = NULL;

    if (pNewHolder)
    {
        pHolder = pNewHolder;
        pNewTome = pNewHolder->pTome;
    }
    if (!pNewTome || pNewTome->usVersion != ImpTome::kVersion)
        return;
    pTome = pNewTome;

    pFirstMapper = new (kAllocator.allocate(sizeof(ArrayMapper), NULL))
        ArrayMapper(&kAllocator, &kTagManager, (pHolder ? pHolder->bWideElements : false) ? 8 : 4);
    pFirstMapper->setArray(pTome->getFirstArray());

    pMatrixMapper = new (kAllocator.allocate(sizeof(ArrayMapper), NULL)) ArrayMapper(&kAllocator, &kTagManager, 4);
    pMatrixMapper->setArray(pTome->getMatrix());

    iBitsPerCell = pTome->iBitsPerCell;
    kCursor = TomeCursor(pTome);
}
}   // namespace ns_Umbra_QueryState_setQueryData

// @f4 0x142905790
namespace ns_Umbra_QueryState_setWorkMem {
struct Arena {
    void* owner;   // 00
    char* begin;   // 08
    char* end;     // 10
    char* cursor;  // 18
    size_t left;   // 20
};
struct Object {
    char pad00[0x48];
    char fallback[0x28];    // 48
    Arena arena;  // 70
    void* current;          // 98
};

// Sets up the arena over the buffer (16-aligned start), making it current; the fallback when there is no buffer.
void Umbra_QueryState_setWorkMem(Object* object, char* buffer, size_t size)
{
    Arena* arena = &object->arena;
    char* begin = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(buffer) + 0xF) & ~static_cast<uintptr_t>(0xF));
    char* end = buffer + size;
    arena->end = end;
    arena->owner = 0;
    arena->begin = begin;
    arena->cursor = begin;
    arena->left = end - begin;
    if (buffer) {
        object->current = arena;
    } else {
        object->current = object->fallback;
    }
}
}   // namespace ns_Umbra_QueryState_setWorkMem
