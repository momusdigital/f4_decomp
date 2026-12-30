// Functions of Umbra/PortalIteratorT in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include <float.h>
#include <new>
#include <stdint.h>
#include <emmintrin.h>
#include <intrin.h>
#include <math.h>

// @f4 0x1428a89b0
// Does nothing (an empty override or callback).
void Umbra_PortalIteratorT_1_dtor()
{
}

// @f4 0x142907e00
namespace Umbra
{
// Type and member names are guesses, inferred from tile mapping and the portal ranges.
struct Vector3
{
    float x, y, z;
};

struct ImpTile
{
    Vector3 boundsMin, boundsMax;
    uint32_t treeNodeInfo;
    uint32_t treeDataOffset;
    uint32_t cellMapOffset;
    uint32_t uiUnknown24; // meaning unknown
    uint32_t uiUnknown28; // meaning unknown
    uint32_t uiUnknown2C; // meaning unknown
    uint32_t uiUnknown30; // meaning unknown
    uint16_t cellCount;
    uint32_t cellOffset;
    uint32_t portalOffset;
};

struct ExternalTile
{
    int tomeIndex;
    uint32_t uiUnknown04; // meaning unknown
    uint32_t cellOffset;
    uint32_t portalOffset;
};

struct MappedTile
{
    int tomeIndex;
    const void* mapping;
    const void* tome;
    const void* collection;
    uint32_t uiUnknown20; // meaning unknown
    uint32_t uiUnknown24; // meaning unknown
    uint32_t uiUnknown28; // meaning unknown
    const ImpTile* tile;
    const ExternalTile* external;
};

struct PortalRange
{
    uint32_t first, count;
};

struct DataArray
{
    const void* base;
    uint32_t offset, elementSize, count;

    DataArray(const void* base, uint32_t offset, uint32_t elementSize, uint32_t count)
        : base(base), offset(offset), elementSize(elementSize), count(count) {}
};

struct PortalIterator
{
    uint64_t uiUnknown00; // meaning unknown
    const char* portals;
    uint32_t count;
    DataArray external;
    bool bUnknown30; // meaning unknown
};

uint32_t Umbra_PortalIteratorT_1_init_MappedTile(PortalIterator& it, const MappedTile& mapped,
                       const PortalRange& local, const PortalRange* outside)
{
    it.external.count = 0;
    it.bUnknown30 = false;
    if (outside && mapped.external && mapped.external->cellOffset) {
        it.external = DataArray(mapped.collection, mapped.external->portalOffset + outside->first * 16,
                                16, outside->count);
    }

    const ImpTile* tile = mapped.tile;
    uint32_t offset = tile->portalOffset + local.first * 16;
    uint32_t count = local.count;
    it.portals = offset == 0 ? 0 : reinterpret_cast<const char*>(tile) + offset;
    it.count = it.portals ? count : 0;
    _mm_prefetch(it.portals, _MM_HINT_T0);
    return it.count + it.external.count;
}
}

// @f4 0x1429084b0
struct Elem { char data[16]; };

struct __declspec(align(8)) RelPtr {
    unsigned int off;
    unsigned int pad;
};

struct __declspec(align(8)) Count {
    int n;
};

struct Block {
    char* base;
    RelPtr rel;
    Count cnt;
    Block() : base(0) { rel.off = 0; rel.pad = 0; cnt.n = 0; }
    char* get() const { if (rel.off == 0) return 0; return base + rel.off; }
};

struct Iter {
    void* vt;
    Elem* cur;
    int remaining;
    Block next;
    bool started;

    Elem* Next();
};

// src: reasoned name (pops next 16-byte element from a chunked block iterator)
Elem* Iter::Next()
{
    if (remaining == 0) {
        started = true;
        char* p = next.get();
        remaining = 0;
        remaining = p ? next.cnt.n : 0;
        cur = (Elem*)p;
        _mm_prefetch(p, _MM_HINT_T0);
        next = Block();
    }
    Elem* r = cur;
    --remaining;
    cur = r + 1;
    _mm_prefetch((const char*)cur, _MM_HINT_T0);
    return r;
}

// @f4 0x14290e190
namespace ns_Umbra_PortalIteratorT_1_init_MappedTome {
struct PortalHeader {
    uint32_t field00;
    uint32_t field04;
    uint32_t field08;
    uint32_t field0c;
    uint32_t field10;
    uint32_t count;
    uint32_t offset;
};

struct PortalTable {
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t field58;
    uint64_t field60;
    uint64_t field68;
    uint64_t field70;
    uint64_t field78;
    uint32_t field80;
    uint32_t clusterOffset;
};

struct MappedTome {
    uint64_t field00;
    PortalHeader* header;
    PortalTable* table;
    const uint8_t* base;

    const uint8_t* getClusterPortals(uint32_t index) const {
        uint32_t offset = index * 16 + table->clusterOffset;
        if (offset == 0)
            return 0;
        return reinterpret_cast<const uint8_t*>(table) + offset;
    }
};

struct ClusterNode {
    uint32_t index;
    uint32_t count;
};

struct ExtClusterNode {
    uint32_t index;
    uint32_t count;
};

struct ExtPortalStream {
    const uint8_t* base;
    uint32_t offset;
    uint32_t stride;
    uint32_t count;

    ExtPortalStream() {}
    ExtPortalStream(const uint8_t* b, uint32_t off, uint32_t str, uint32_t cnt)
        : base(b), offset(off), stride(str), count(cnt) {}
};

struct PortalIterator {
    uint64_t field00;
    const uint8_t* entry;
    uint32_t count;
    uint32_t field14;
    ExtPortalStream extStream;
    uint8_t done;

    void setPortals(const uint8_t* ptr, uint32_t cnt) {
        entry = ptr;
        count = ptr ? cnt : 0;
        _mm_prefetch(reinterpret_cast<const char*>(ptr), _MM_HINT_T0);
    }

    uint32_t Umbra_PortalIteratorT_1_init_MappedTome(MappedTome& tome, ClusterNode& cluster, ExtClusterNode& ext);
};

uint32_t PortalIterator::Umbra_PortalIteratorT_1_init_MappedTome(MappedTome& tome, ClusterNode& cluster, ExtClusterNode& ext)
{
    extStream.count = 0;
    done = 0;

    PortalHeader* header = tome.header;
    if (header != 0 && header->count != 0) {
        extStream = ExtPortalStream(tome.base, ext.index * 16 + header->offset, 16, ext.count);
    }

    uint32_t clusterCount = cluster.count;
    const uint8_t* portals = tome.getClusterPortals(cluster.index);
    setPortals(portals, clusterCount);
    return extStream.count + count;
}
}   // namespace ns_Umbra_PortalIteratorT_1_init_MappedTome

// @f4 0x1429159f0
// Target: Umbra_PortalIteratorT_0_init (156 bytes)

typedef unsigned int u32;
typedef unsigned long long u64;

struct Range { u64 q; u32 offset; u32 stride; u32 count; };
static inline Range MakeRange(u64 q, u32 o, u32 c) { Range r; r.q = q; r.offset = o; r.stride = 16; r.count = c; return r; }

struct Hdr2 { char pad[8]; u32 count; u32 base; };
struct Hdr1 { char pad[0x3c]; u32 base; };

struct Src {
    char pad[0x18];
    u64 q18;
    char pad2[0x10];
    Hdr1* h30;
    Hdr2* h38;
};

struct Idx { u32 index; u32 count; };

struct Out {
    u64 pad0;
    char* ptr;
    u32 count;
    u32 pad14;
    Range range;
    bool flag;
};

u32 Umbra_PortalIteratorT_0_init(Out* out, Src* src, Idx* a, Idx* b)
{
    out->range.count = 0;
    out->flag = false;
    if (b) {
        Hdr2* h = src->h38;
        if (h && h->count != 0) {
            out->range = MakeRange(src->q18, b->index * 16 + h->base, b->count);
        }
    }
    Hdr1* h1 = src->h30;
    u32 cnt = a->count;
    u32 off = a->index * 16 + h1->base;
    char* p = off == 0 ? 0 : (char*)h1 + off;
    out->ptr = p;
    u32 n = p ? cnt : 0;
    out->count = n;
    _mm_prefetch(p, _MM_HINT_T0);
    return n;
}
