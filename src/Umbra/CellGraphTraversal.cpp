// Functions of Umbra/CellGraphTraversal in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>
#include <stddef.h>
#include <stdint.h>
#include <float.h>

// @f4 0x142906090
namespace ns_Umbra_CellGraphTraversal_ctor {
namespace Umbra
{
    // src: PDB 1.10.155
    class Vector3
    {
    public:
        float x;
        float y;
        float z;
    };

    // src: reasoned name for a nullable offset in the query data.
    struct CellArrayOffset
    {
        void* resolve(void* base) const
        {
            if (offset == 0)
                return 0;
            return reinterpret_cast<char*>(base) + offset;
        }

        uint32_t offset;
    };

    // src: reasoned names for the query data and mapper state.
    struct QueryContextBase
    {
        uint64_t unknown000;
        uint64_t unknown008;
        uint64_t unknown010;
        uint64_t unknown018;
        uint64_t unknown020;
        uint64_t unknown028;
        uint64_t unknown030;
        uint64_t unknown038;
        uint64_t unknown040;
        uint64_t unknown048;
        uint64_t unknown050;
        uint64_t unknown058;
        uint64_t unknown060;
        uint64_t unknown068;
        uint64_t unknown070;
        uint64_t unknown078;
        uint64_t unknown080;
        CellArrayOffset cellArrayOffset;
        unsigned int unknown08c;
        unsigned int cellCount;
    };

    struct QueryContextData
    {
        QueryContextBase* base;
    };

    struct ContextCounter
    {
        unsigned int allocate()
        {
            return count++;
        }

        uint32_t unknown000;
        int count;
    };

    class QueryContext
    {
    public:
        QueryContextData* data;
        ContextCounter counter008;
        uint64_t unknown010;
        uint64_t unknown018;
        uint64_t unknown020;
        uint64_t unknown028;
        uint64_t unknown030;
        uint64_t unknown038;
        uint64_t unknown040;
        uint64_t unknown048;
        ContextCounter counter050;
    };

    struct MappedCounterRef
    {
        MappedCounterRef(ContextCounter* from) : counter(from), savedCount(from->allocate()) {}
        ~MappedCounterRef();

        ContextCounter* counter;
        int savedCount;
        uint32_t unknown008;
    };

    struct ArrayMapper
    {
        ArrayMapper(QueryContext* contextValue, size_t elementSize)
            : source(&contextValue->counter008), ref(&contextValue->counter050)
        {
            Umbra_ArrayMapper_init(elementSize, 0x200);
        }
        ArrayMapper(QueryContext* contextValue, size_t elementSize, CellArrayOffset offsetValue,
                    unsigned int countValue, QueryContextBase* base)
            : source(&contextValue->counter008), ref(&contextValue->counter050)
        {
            Umbra_ArrayMapper_init(elementSize, 0x200);
            // Q14: Resolve the offset before updating the array view.
            void* mappedData = offsetValue.resolve(base);
            elementCount = countValue;
            data = mappedData;
        }
        ~ArrayMapper();

    private:
        void Umbra_ArrayMapper_init(size_t elementSize, size_t blockSize); // init

    public:
        ContextCounter* source;
        void* data;
        uint64_t unknown010;
        MappedCounterRef ref;
        unsigned int unknown028;
        uint32_t unknown02c;
        uint32_t unknown030;
        unsigned int elementCount;
    };

    // src: reasoned name for the initial minimum and maximum coordinates.
    struct Bounds
    {
        Vector3 minimum;
        Vector3 maximum;
    };

#pragma pack(push, 4)
    // src: reasoned name for this group of traversal fields.
    struct MappedCellState
    {
        void* unknown170;
        void* unknown178;
        unsigned int unknown180;
    };

    // src: reasoned name for this group of traversal fields.
    struct TraversalQueue
    {
        void* unknown190;
        void* unknown198;
        void* unknown1a0;
        void* unknown1a8;
        unsigned int unknown1b0;
    };

#pragma pack(pop)

    // src: reasoned name for this group of traversal fields.
    struct TraversalStack
    {
        void* unknown1d0;
        void* unknown1d8;
        void* unknown1e0;
    };

    // src: reasoned name for this group of traversal fields.
    struct TraversalBuffer
    {
        void* unknown1f8;
        void* unknown200;
    };

    // src: PDB 1.10.155
    struct CellGraphTraversal
    {
        CellGraphTraversal(QueryContext* context, const Vector3& origin, unsigned int* indices);

        QueryContext* context;
        Vector3 origin;
        Bounds bounds;
        uint32_t unknown02c;
        uint64_t unknown030;
        uint64_t unknown038;
        uint64_t unknown040;
        uint64_t unknown048;
        uint64_t unknown050;
        uint64_t unknown058;
        uint64_t unknown060;
        uint64_t unknown068;
        uint64_t unknown070;
        uint64_t unknown078;
        uint64_t unknown080;
        uint64_t unknown088;
        uint64_t unknown090;
        uint64_t unknown098;
        uint64_t unknown0a0;
        uint64_t unknown0a8;
        ArrayMapper cellOffsets;
        ArrayMapper cells;
        ArrayMapper portals;
        uint64_t unknown158;
        uint64_t unknown160;
        uint64_t unknown168;
        MappedCellState cellState;
        uint32_t unknown184;
        uint64_t unknown188;
        TraversalQueue queue;
        uint32_t unknown1b4;
        unsigned int* indices;
        int unknown1c0;
        uint32_t unknown1c4;
        int unknown1c8;
        uint32_t unknown1cc;
        TraversalStack stack;
        uint64_t unknown1e8;
        uint64_t unknown1f0;
        TraversalBuffer buffer;
        uint64_t unknown208;
        void* unknown210;
        void* unknown218;
    };

    CellGraphTraversal::CellGraphTraversal(QueryContext* queryContext, const Vector3& originValue, unsigned int* indices)
        : context(queryContext), origin(originValue), bounds(),
          cellOffsets(queryContext, 4, queryContext->data->base->cellArrayOffset, queryContext->data->base->cellCount + 1,
                     queryContext->data->base),
          cells(queryContext, 0x24), portals(queryContext, 8), cellState(), queue(),
          indices(indices), unknown1c0(-1), unknown1c8(-1), stack(), buffer()
    {
        unknown210 = 0;
        unknown218 = 0;
    }
}
}   // namespace ns_Umbra_CellGraphTraversal_ctor

// @f4 0x142906b40
namespace ns_Umbra_CellGraphTraversal_dtor {
namespace Umbra
{
class ArrayMapper
{
public:
    ~ArrayMapper();

private:
    unsigned char m_data[0x38];
};

class CellGraphTraversal
{
public:
    ~CellGraphTraversal();

private:
    unsigned char m_header[0xb0];
    ArrayMapper m_mapperA;
    ArrayMapper m_mapperB;
    ArrayMapper m_mapperC;
};

// src: PDB 1.10.155 0x142906b40 (Umbra::CellGraphTraversal::~CellGraphTraversal)
CellGraphTraversal::~CellGraphTraversal()
{
}
}
}   // namespace ns_Umbra_CellGraphTraversal_dtor

// @f4 0x142906bf0
namespace ns_Umbra_CellGraphTraversal_cellBounds {
namespace Umbra
{
    class Vector3
    {
    public:
        Vector3()
        {
            v[0] = v[1] = v[2] = 0.0f;
        }

        float v[3];
    };

    class AABB
    {
    public:
        AABB(const Vector3& mn, const Vector3& mx)
        {
            m_mn = mn;
            m_mx = mx;
        }

        Vector3 m_mn;
        Vector3 m_mx;
    };

    class PackedAABB
    {
    public:
        uint16_t m_min[3];
        uint16_t m_max[3];

        void unpack(const AABB& aabb, Vector3& outMin, Vector3& outMax) const;
    };

    class TileCell
    {
    public:
        uint32_t m_unk00;
        uint32_t m_unk04;
        uint32_t m_unk08;
        uint32_t m_unk0c;
        uint32_t m_unk10;
        uint32_t m_unk14;
        PackedAABB m_bounds;
    };

    class Cell
    {
    public:
        int32_t m_tileIndex;
        int32_t m_cellIndex;
    };

    class ImpTile
    {
    public:
        Vector3 m_boundsMin;
        Vector3 m_boundsMax;
        uint32_t m_treeNodeCount;
        uint32_t m_treeDataOffset;
        uint32_t m_unk20;
        uint32_t m_unk24;
        uint32_t m_unk28;
        uint32_t m_unk2c;
        uint32_t m_unk30;
        uint32_t m_unk34;
        uint32_t m_cellsOffset;

        __forceinline void getCellBounds(Vector3& outMin, Vector3& outMax, int cellIndex) const
        {
            const TileCell* cells =
                reinterpret_cast<const TileCell*>(reinterpret_cast<const uint8_t*>(this) + m_cellsOffset);
            TileCell entry = cells[cellIndex];
            entry.m_bounds.unpack(AABB(m_boundsMin, m_boundsMax), outMin, outMax);
        }
    };

    class CellGraphTraversal
    {
    public:
        uint64_t m_unk00;
        uint64_t m_unk08;
        uint64_t m_unk10;
        uint64_t m_unk18;
        uint64_t m_unk20;
        uint64_t m_unk28;
        uint64_t m_unk30;
        uint64_t m_unk38;
        uint64_t m_unk40;
        uint64_t m_unk48;
        uint64_t m_unk50;
        uint64_t m_unk58;
        uint64_t m_unk60;
        uint64_t m_unk68;
        uint64_t m_unk70;
        uint64_t m_unk78;
        uint64_t m_unk80;
        uint64_t m_unk88;
        uint64_t m_unk90;
        uint64_t m_unk98;
        uint64_t m_unkA0;
        uint64_t m_unkA8;
        uint64_t m_unkB0;
        uint64_t m_unkB8;
        uint64_t m_unkC0;
        uint64_t m_unkC8;
        uint64_t m_unkD0;
        uint64_t m_unkD8;
        uint64_t m_unkE0;
        uint64_t m_unkE8;
        uint64_t m_unkF0;
        uint64_t m_unkF8;
        uint64_t m_unk100;
        uint64_t m_unk108;
        uint64_t m_unk110;
        uint64_t m_unk118;
        uint64_t m_unk120;
        uint64_t m_unk128;
        uint64_t m_unk130;
        uint64_t m_unk138;
        uint64_t m_unk140;
        uint64_t m_unk148;
        uint64_t m_unk150;
        uint64_t m_unk158;
        uint64_t m_unk160;
        uint64_t m_unk168;
        uint64_t m_unk170;
        uint64_t m_unk178;
        uint64_t m_unk180;
        uint64_t m_unk188;
        uint64_t m_unk190;
        uint64_t m_unk198;
        uint64_t m_unk1A0;
        uint64_t m_unk1A8;
        uint64_t m_unk1B0;
        uint64_t m_unk1B8;
        uint64_t m_unk1C0;
        uint64_t m_unk1C8;
        uint64_t m_unk1D0;
        uint64_t m_unk1D8;
        uint64_t m_unk1E0;
        uint64_t m_unk1E8;
        uint64_t m_unk1F0;
        const ImpTile* m_tile;

        // src: reasoned (Umbra::CellGraphTraversal::cellBounds; sits immediately after ~CellGraphTraversal 0x142906b40 and ~PortalRayTracer 0x142906b90 in alphabetical order, unpacking cell bounds from m_tile via unpack)
        void cellBounds(Vector3& outMin, Vector3& outMax, const Cell& cell) const;
    };

    void CellGraphTraversal::cellBounds(Vector3& outMin, Vector3& outMax, const Cell& cell) const
    {
        m_tile->getCellBounds(outMin, outMax, cell.m_cellIndex);
    }
}
}   // namespace ns_Umbra_CellGraphTraversal_cellBounds

// @f4 0x142906dd0
#pragma push_macro("UMBRA_BITVECTOR_DWORDS")
#pragma push_macro("UMBRA_BIT_DWORD")
#pragma push_macro("UMBRA_BIT_MASK")
#pragma push_macro("UMBRA_PREFETCH")
namespace ns_Umbra_CellGraphTraversal_enterNode {
#define UMBRA_BITVECTOR_DWORDS(x) (((x) + 31) >> 5)
#define UMBRA_BIT_DWORD(idx) ((idx) >> 5)
#define UMBRA_BIT_MASK(idx) (1u << ((idx) & 31))
#define UMBRA_PREFETCH(ptr) _mm_prefetch((const char*)(ptr), _MM_HINT_T0)

typedef unsigned int UINT32;
typedef unsigned char UINT8;
typedef unsigned long long UINTPTR;

namespace Umbra {

struct PortalNode {
    int slot;
    int local;
    int global;
    PortalNode(int s, int l, int g) : slot(s), local(l), global(g) {}
    PortalNode() : slot(-1) {}
};

struct PackedAABB { UINT32 x, y, z; };

class CellNode {
public:
    int getPortalIndex() const { return portalIdx; }
    int getPortalCount() const { return portalCount; }
    int getObjectIndex() const { return objIdx; }
    int getObjectCount() const { return objCount; }
private:
    UINT32 portalIdx;
    UINT32 portalCount;
    UINT32 objIdx;
    UINT32 objCount;
    UINT32 clusterIndex;
    UINT32 clusterCount;
    PackedAABB bounds;
};

class ExtCellNode {
public:
    ExtCellNode() : portalIdx(0), portalCount(0) {}
    int getPortalIndex() const { return portalIdx; }
    int getPortalCount() const { return portalCount; }
private:
    UINT32 portalIdx;
    UINT32 portalCount;
};

class DataPtr {
public:
    DataPtr() : m_offset(0) {}
    DataPtr(UINT32 ofs) : m_offset(ofs) {}
    bool operator!() const { return m_offset == 0; }
    UINT32 getOffset() const { return m_offset; }
    void* getAddr(void* base) const { return !m_offset ? 0 : (UINT8*)base + m_offset; }
    const void* getAddr(const void* base) const { return !m_offset ? 0 : (const UINT8*)base + m_offset; }
    const void* getAddrNoCheck(const void* base) const { return (const UINT8*)base + m_offset; }
private:
    UINT32 m_offset;
};

class DataArray {
public:
    DataArray() : m_base(0), m_ofs(), m_elemSize(0), m_count(0) {}
    DataArray(const void* base, DataPtr ofs, int elemSize, int count)
        : m_base(base), m_ofs(ofs), m_elemSize(elemSize), m_count(count) {}
    bool operator!() const { return !m_ofs; }
    int getCount() const { return m_count; }
    const void* m_base;
    DataPtr m_ofs;
    int m_elemSize;
    int m_count;
};

struct Portal { UINT32 words[4]; };

class ArrayMapper {
public:
    template<class T> void get(T& elem, int idx) {
        elem = *((const T*)(m_mem + ptrdiff_t(idx) * m_elemSize));
    }
    int getCount() const { return m_count; }
    void* m_stack;
    UINT8* m_mem;
    UINTPTR m_remote;
    char m_tag[16];
    int m_elemSize;
    int m_elemsPerSlice;
    int m_curSlice;
    int m_count;
};

class ImpTome {
public:
    const void* getBase() const { return this; }
    int getObjectListElemWidth() const { return (int)((m_listWidths) & ((1 << 5) - 1)); }
    int getObjectListCountWidth() const { return (int)((m_listWidths >> 5) & ((1 << 5) - 1)); }
    int getObjectListTotalWidth() const { return getObjectListElemWidth() + getObjectListCountWidth(); }
    DataArray getObjectLists() const {
        return DataArray(getBase(), m_objectLists, sizeof(UINT32), UMBRA_BITVECTOR_DWORDS(m_objectListSize * getObjectListTotalWidth()));
    }
    char header[0x54];
    UINT32 m_listWidths;
    DataPtr m_objectLists;
    int m_objectListSize;
};

class ImpTile {
public:
    const void* getBase() const { return this; }
    DataArray getPortals(const CellNode& node) const {
        return DataArray(getBase(), DataPtr(m_portals.getOffset() + node.getPortalIndex() * sizeof(Portal)),
            sizeof(Portal), node.getPortalCount());
    }
    char header[0x3c];
    DataPtr m_portals;
};

class ExtTile {
public:
    bool hasExtCells() const { return !!m_extCells; }
    DataArray getExtPortals(const void* base, const ExtCellNode& node) const {
        return DataArray(base, DataPtr(m_extPortals.getOffset() + node.getPortalIndex() * sizeof(Portal)),
            sizeof(Portal), node.getPortalCount());
    }
    char header[8];
    DataPtr m_extCells;
    DataPtr m_extPortals;
};

class MappedTome {
public:
    const ImpTome* getTome() const { return m_tome; }
    const void* getBase() const { return m_base; }
    MappedTome() : m_idx(-1), m_ctx(0), m_tome(0), m_base(0), m_clusterStart(0), m_clusterPortalStart(0), m_numClusterPortals(0) {}
    int m_idx;
    const void* m_ctx;
    const ImpTome* m_tome;
    const void* m_base;
    int m_clusterStart;
    int m_clusterPortalStart;
    int m_numClusterPortals;
};

class MappedTile {
public:
    const ImpTile* getTile() const { return m_tile; }
    const ExtTile* getExtTile() const { return m_extTile; }
    const MappedTome& getMappedTome() const { return m_mappedTome; }
    bool hasExternalPortals() const { return m_extTile && m_extTile->hasExtCells(); }
    DataArray getExtPortals(const ExtCellNode& node) const {
        if (!m_extTile)
            return DataArray();
        return m_extTile->getExtPortals(m_mappedTome.getBase(), node);
    }
    MappedTile() : m_tile(0), m_extTile(0), m_localSlot(0) {}
    MappedTome m_mappedTome;
    const ImpTile* m_tile;
    const ExtTile* m_extTile;
    int m_localSlot;
};

class ArrayIteratorPortal {
public:
    int setArray(const DataArray& arr) {
        UINTPTR addr = (UINTPTR)arr.m_ofs.getAddr(arr.m_base);
        m_left = 0;
        m_left = addr ? arr.m_count : 0;
        m_cur = (const Portal*)addr;
        UMBRA_PREFETCH(m_cur);
        return m_left;
    }
    int hasMore() const { return m_left; }
    const Portal* m_cur;
    int m_left;
};

class PortalIteratorT {
public:
    int init(const MappedTile& tile, CellNode& node, ExtCellNode* extNode) {
        m_extPortals.m_count = 0;
        m_isExternal = false;
        if (extNode && tile.hasExternalPortals()) {
            m_extPortals = tile.getExtPortals(*extNode);
        }
        m_iter.setArray(tile.getTile()->getPortals(node));
        return hasMore();
    }
    int hasMore() const { return m_iter.hasMore() + m_extPortals.getCount(); }
    ArrayIteratorPortal m_iter;
    DataArray m_extPortals;
    bool m_isExternal;
};

class BitStreamReader {
public:
    int setArray(const DataArray& arr, int bitofs, int bitcount) {
        if (!bitcount)
            return 0;
        m_buffer = (const UINT32*)arr.m_ofs.getAddrNoCheck(arr.m_base);
        m_left = bitcount;
        m_curPos = bitofs;
        return bitcount;
    }
    const UINT32* m_buffer;
    int m_left;
    int m_curPos;
};

class RangeIterator {
public:
    int setArray(const DataArray& arr, int bitwidthElem, int bitwidthCount, int ofs, int count) {
        int width = bitwidthElem + bitwidthCount;
        m_reader.setArray(arr, width * ofs, arr.m_count * 32 - width * ofs);
        m_isWide        = (bitwidthElem + bitwidthCount) > 31;
        m_bitwidthElem  = bitwidthElem;
        m_bitwidthCount = bitwidthCount;
        m_left          = count;
        m_count         = 0;
        return count;
    }
    BitStreamReader m_reader;
    int m_bitwidthElem;
    int m_bitwidthCount;
    int m_left;
    int m_value;
    int m_count;
    bool m_isWide;
};

class CellGraphTraversal {
public:
    bool enterNode(const PortalNode& node);
    char head[0xe8];
    ArrayMapper m_cellNodeMap;
    ArrayMapper m_extCellNodeMap;
    char pad1[8];
    PortalIteratorT m_portalIter;
    RangeIterator m_objectIter;
    UINT32* m_visitedCells;
    int m_slot;
    MappedTile m_mappedTile;
    int m_cameraPos[3];
    int m_numNodes;
    float m_portalExpand;
};

static __forceinline bool testAndSetBit(UINT32* vector, const int idx) {
    UINT32* p = vector + (idx >> 5);
    UINT32 mask = 1u << (idx & 31);
    UINT32 old = *p;
    *p = old | mask;
    return (old & mask) != 0;
}

// src: Umbra 3.x runtime CellGraphTraversal::enterNode

bool CellGraphTraversal::enterNode(const PortalNode& node)
{
    if (testAndSetBit(m_visitedCells, node.global))
        return false;

    CellNode cell;
    m_cellNodeMap.get(cell, node.local);
    ExtCellNode extCell;
    if (m_mappedTile.hasExternalPortals())
        m_extCellNodeMap.get(extCell, node.local);
    m_objectIter.setArray(m_mappedTile.getMappedTome().getTome()->getObjectLists(),
        m_mappedTile.getMappedTome().getTome()->getObjectListElemWidth(),
        m_mappedTile.getMappedTome().getTome()->getObjectListCountWidth(),
        cell.getObjectIndex(), cell.getObjectCount());
    m_portalIter.init(m_mappedTile, cell, &extCell);
    m_numNodes++;
    return true;
}

}
}   // namespace ns_Umbra_CellGraphTraversal_enterNode
#pragma pop_macro("UMBRA_BITVECTOR_DWORDS")
#pragma pop_macro("UMBRA_BIT_DWORD")
#pragma pop_macro("UMBRA_BIT_MASK")
#pragma pop_macro("UMBRA_PREFETCH")

// @f4 0x1429088a0
namespace ns_Umbra_CellGraphTraversal_prefetchNode {

namespace Umbra {

class Vector3 {
public:
    float x, y, z;
};

class Vector4 {
public:
    Vector4(const Vector3& v) : x(v.x), y(v.y), z(v.z), w(1.f) {}
    float x, y, z, w;
};

inline __m128 loadPoint(const Vector3& v)
{
    __declspec(align(16)) Vector4 point(v);
    return _mm_load_ps(&point.x);
}

class AABB {
public:
    Vector3 min, max;
};

class Vector4i {
public:
    int x, y, z, w;
};

struct PortalNode {
    int tileIndex;
    int cellIndex;
};

// Offsets are relative to their owning tile or tome. Zero denotes an absent array.
class Offset {
public:
    Offset(unsigned int value = 0) : offset(value) {}
    operator unsigned int() const { return offset; }
    unsigned int offset;
};

class DataArray {
public:
    DataArray() : base(0), offset(0), elementSize(0), count(0) {}
    DataArray(const void* address, Offset byteOffset, int stride, int length)
        : base(address), offset(byteOffset), elementSize(stride), count(length) {}

    const unsigned char* getPtr() const
    {
        if (!offset)
            return 0;
        return static_cast<const unsigned char*>(base) + offset;
    }

    const void* base;
    Offset offset;
    int elementSize;
    int count;
};

class ArrayMapper {
public:
    void setData(const DataArray& array)
    {
        // Q14: Resolve the offset before updating the mapper.
        const unsigned char* start = array.getPtr();
        count = array.count;
        data = start;
    }

    void prefetch(int index) const
    {
        const uintptr_t address = reinterpret_cast<uintptr_t>(data) + index * elementSize;
        _mm_prefetch(reinterpret_cast<const char*>(address), _MM_HINT_T0);
    }

    void* allocator;
    const unsigned char* data;
    void* buffer;
    void* tagManager;
    int tag;
    int currentBlock;
    int elementSize;
    int elementsPerBlock;
    int firstIndex;
    int count;
};

class ImpTile {
public:
    DataArray getCells() const
    {
        return DataArray(this, cellOffset, 36, cellCount);
    }

    AABB bounds;
    unsigned int nodeCountAndBits;
    unsigned int treeOffset;
    unsigned int cellMapOffset;
    int splitCount;
    unsigned int splitOffset;
    unsigned int flags;
    float portalExpansion;
    unsigned short cellCount;
    unsigned short portalCount;
    Offset cellOffset;
    Offset portalOffset;
};

class ExternalTile {
public:
    int tomeIndex;
    int tileIndex;
    Offset cellOffset;
    Offset portalOffset;
};

class ImpTome;
class MappedTome {
public:
    int index;
    const void* context;
    const ImpTome* tome;
    const void* collectionBase;
    const void* objectMap;
    int objectOffset;
};

class MappedTile : public MappedTome {
public:
    const ImpTile* tile;
    const ExternalTile* external;
    int localIndex;

    DataArray getExternalCells() const
    {
        if (external && external->cellOffset)
            return DataArray(collectionBase, external->cellOffset, 8, tile->cellCount);
        return DataArray();
    }
};

class QueryContext {
public:
    void mapTile(MappedTile& tile, int index);
};

class Portal;
class PackedRunIterator {
public:
    const unsigned int* data;
    int remainingBits;
    int firstBit;
    int indexBits;
    int runBits;
    int remaining;
    int currentIndex;
    int currentRun;
    bool wide;
};

class CellGraphTraversal {
public:
    void prefetchNode(const PortalNode& node);

private:
    QueryContext* context;
    Vector3 position;
    AABB bounds;
    __m128 minPoint, maxPoint;
    __declspec(align(16)) float origin[3][4];
    __declspec(align(16)) float scaleFactors[3][4];
    ArrayMapper cellStarts;
    ArrayMapper cells;
    ArrayMapper externalCells;
    PortalNode currentCell;
    const Portal* portals;
    int portalCount;
    DataArray externalPortals;
    bool readingExternalPortals;
    PackedRunIterator objects;
    unsigned int* visited;
    int currentTile;
    MappedTile mapped;
    Vector4i localPosition;
    float portalExpansion;
};

// src: reasoned from QueryContext::mapTile and the two node array prefetches
void CellGraphTraversal::prefetchNode(const PortalNode& node)
{
    if (currentTile != node.tileIndex) {
        context->mapTile(mapped, node.tileIndex);
        currentTile = node.tileIndex;
        cells.setData(mapped.tile->getCells());
        externalCells.setData(mapped.getExternalCells());

        bounds = mapped.tile->bounds;
        // Broadcast the per-axis scale and origin for decoding 16-bit cell bounds.
        __m128 lo = loadPoint(bounds.min);
        __m128 hi = loadPoint(bounds.max);
        __m128 scale = _mm_mul_ps(_mm_sub_ps(hi, lo), _mm_set1_ps(1.f / 65535.f));

        _mm_store_ps(scaleFactors[0], _mm_shuffle_ps(scale, scale, _MM_SHUFFLE(0, 0, 0, 0)));
        _mm_store_ps(scaleFactors[1], _mm_shuffle_ps(scale, scale, _MM_SHUFFLE(1, 1, 1, 1)));
        _mm_store_ps(scaleFactors[2], _mm_shuffle_ps(scale, scale, _MM_SHUFFLE(2, 2, 2, 2)));
        _mm_store_ps(origin[0], _mm_shuffle_ps(lo, lo, _MM_SHUFFLE(0, 0, 0, 0)));
        _mm_store_ps(origin[1], _mm_shuffle_ps(lo, lo, _MM_SHUFFLE(1, 1, 1, 1)));
        _mm_store_ps(origin[2], _mm_shuffle_ps(lo, lo, _MM_SHUFFLE(2, 2, 2, 2)));

        // Express the query position in the same local coordinate system.
        localPosition.x = int((65535.f / (bounds.max.x - bounds.min.x)) * (position.x - bounds.min.x));
        localPosition.y = int((65535.f / (bounds.max.y - bounds.min.y)) * (position.y - bounds.min.y));
        localPosition.z = int((65535.f / (bounds.max.z - bounds.min.z)) * (position.z - bounds.min.z));

        __declspec(align(16)) Vector4 minVector(bounds.min);
        __declspec(align(16)) Vector4 maxVector(bounds.max);
        minPoint = _mm_load_ps(&minVector.x);
        maxPoint = _mm_load_ps(&maxVector.x);
        portalExpansion = mapped.tile->portalExpansion;
    }

    cells.prefetch(node.cellIndex);
    externalCells.prefetch(node.cellIndex);
}
}
}   // namespace ns_Umbra_CellGraphTraversal_prefetchNode
