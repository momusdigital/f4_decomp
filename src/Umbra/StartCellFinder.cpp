// Functions of Umbra/StartCellFinder in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>

// @f4 0x142914100
namespace ns_Umbra_StartCellFinder_findStartCells {
namespace Umbra
{
struct KDTree
{
    static int getLUTSize(int);
};
} // namespace Umbra
bool UmbraAABBOverlaps(const float*, const float*);

struct Vec3
{
    float x, y, z;
    Vec3() {}
    Vec3(float a, float b, float c) : x(a), y(b), z(c) {}
};
struct Bounds
{
    Vec3 low, high;
};

struct DataArray
{
    const char* base;
    unsigned offset;
    int stride;
    int count;
    DataArray(const void* ptr, unsigned off, int bytes, int size)
        : base(static_cast<const char*>(ptr)), offset(off), stride(bytes), count(size)
    {
    }
};

struct SpatialTree
{
    unsigned nodeCount;
    const unsigned* nodes;
    const unsigned* ranks;
    DataArray splits;
    SpatialTree() : splits(0, 0, 0, 0) {}
    SpatialTree(int n, const unsigned* data, const DataArray& planes)
        : nodeCount(n), nodes(data), ranks(data + unsigned((n * 2 + 31) >> 5)), splits(planes)
    {
    }
};

struct NodeInfo
{
    unsigned char reserved;
    unsigned char type;
    unsigned char mask, flags;
};

// Each fourth component carries the node index or traversal flags.
struct NodeBounds
{
    Vec3 low;
    union {
        int node;
        float lowW;
    };
    Vec3 high;
    union {
        NodeInfo info;
        float highW;
    };
    NodeBounds() : low(0, 0, 0), node(-1), high(0, 0, 0) {}
};
struct StackEntry : NodeBounds
{
    unsigned char traversalState[4];
    unsigned char depth;
};

struct TreeDesc
{
    Bounds bounds;
    unsigned nodesAndFlags;
    unsigned nodesOffset;
    unsigned nodeMetadata;
    unsigned planeCount;
    unsigned planeOffset;
};
struct Traverser
{
    SpatialTree tree;
    int top;
    StackEntry stack[40];
};

struct Query
{
    const float* data;
    int mode;
};
struct Inner
{
    char context[0x40];
    void* hook;
};
struct Host
{
    Inner* inner;
    char pool[0x2c];
    int status;
    unsigned flags;
};

extern const unsigned* Umbra_mapArray(void* pool, const DataArray* req, int first, int count);
extern int Umbra_KDTree_rank(Traverser* self, int index);
extern int Umbra_ImpTile_getCellIndex(const TreeDesc* desc, int index, void* table);
struct Handle;
extern void Umbra_PortalCuller_addStartCell(void* env, const Handle& arg, int index);
extern void Umbra_QueryContext_visualizeCell(Host* host, const TreeDesc* desc, int index);
extern bool Umbra_intersect_AABB_Quad(const float* box, const float* q);
extern void Umbra_KDTraverseStack_Umbra_NoUserData_pushChildren_1(Traverser* self, int axes, float split, bool visitBoth, unsigned char leftDepth,
                          unsigned char rightDepth);
extern void Umbra_unmapArray(void* pool, const unsigned* ptr);

struct Handle
{
    unsigned lo, hi;
    Handle(unsigned a, unsigned b) : lo(a), hi(b) {}
};
struct SharedData
{
    char header[0x4a0];
    unsigned table[1];
};
struct Env
{
    Host* host;
    SharedData* shared;
};
struct Visitor
{
    Env* env;
    Query* query;
};

// Visits the leaves that intersect the query bounds.
bool Umbra_StartCellFinder_findStartCells(Visitor* visitor, Handle handle, const TreeDesc* desc)
{
    int nodeCount = desc->nodesAndFlags >> 5;
    DataArray request(desc, desc->nodesOffset, 4,
                      ((nodeCount * 2 + 31) >> 5) + (Umbra::KDTree::getLUTSize(nodeCount) >> 2));
    const unsigned* words = Umbra_mapArray(visitor->env->host->pool, &request, 0, -1);
    if (!words)
    {
        visitor->env->host->status = 2;
        return false;
    }
    Traverser traversal;
    Bounds bounds;
    bounds.low.x = desc->bounds.low.x;
    bounds.low.y = desc->bounds.low.y;
    bounds.low.z = desc->bounds.low.z;
    bounds.high.x = desc->bounds.high.x;
    bounds.high.y = desc->bounds.high.y;
    bounds.high.z = desc->bounds.high.z;
    traversal.tree =
        SpatialTree(desc->nodesAndFlags >> 5, words, DataArray(desc, desc->planeOffset, 4, desc->planeCount));
    traversal.top = -1;
    if (traversal.tree.nodeCount)
    {
        NodeBounds root;
        root.node = 0;
        root.low = bounds.low;
        root.high = bounds.high;
        NodeInfo& info = root.info;
        info.reserved = 0;
        info.type = traversal.tree.nodes[0] & 3;
        info.mask = 0x3f;
        info.flags = 0;
        traversal.top = 0;
        StackEntry& entry = traversal.stack[0];

        entry.low.x = root.low.x;
        entry.low.y = root.low.y;
        entry.low.z = root.low.z;
        entry.lowW = root.lowW;
        entry.high.x = root.high.x;
        entry.high.y = root.high.y;
        entry.high.z = root.high.z;
        entry.highW = root.highW;
    }
    bool found = false;
    while (traversal.top != -1)
    {
        StackEntry& entry = traversal.stack[traversal.top];
        Bounds box;
        box.low.x = entry.low.x;
        box.low.y = entry.low.y;
        box.low.z = entry.low.z;
        box.high.x = entry.high.x;
        box.high.y = entry.high.y;
        box.high.z = entry.high.z;

        bool inside = true;
        switch (visitor->query->mode)
        {
        case 0:
            inside = UmbraAABBOverlaps(&box.low.x, visitor->query->data);
            break;
        case 1:
            inside = Umbra_intersect_AABB_Quad(&box.low.x, visitor->query->data);
            break;
        case 2: {
            const float* point = visitor->query->data;
            inside = point[0] >= box.low.x && box.high.x >= point[0] && point[1] >= box.low.y &&
                     box.high.y >= point[1] && point[2] >= box.low.z && box.high.z >= point[2];
            break;
        }
        }
        if (!inside)
        {
            traversal.top--;
            continue;
        }
        if (traversal.stack[traversal.top].info.type == 3)
        {
            int leaf = traversal.stack[traversal.top].node;
            int base = Umbra_KDTree_rank(&traversal, leaf);
            int leafIndex = leaf - base;
            Env* context = visitor->env;
            unsigned* table = context->shared->table;
            int index = Umbra_ImpTile_getCellIndex(desc, leafIndex, table);
            if (index >= 0)
            {
                Umbra_PortalCuller_addStartCell(visitor->env, handle, index);
                Host* host = visitor->env->host;
                if (host->inner->hook && (host->flags & 0x10))
                    Umbra_QueryContext_visualizeCell(host, desc, index);
                found = true;
            }
        }
        if (traversal.stack[traversal.top].info.type == 3)
        {
            traversal.top--;
        }
        else
        {
            const NodeBounds& nodeBounds = traversal.stack[traversal.top];
            float split;
            if (nodeBounds.node < traversal.tree.splits.count)
                split = reinterpret_cast<const float*>(traversal.tree.splits.base +
                                                       traversal.tree.splits.offset)[nodeBounds.node];
            else
            {
                int axis = nodeBounds.info.type;
                const float* lo = &nodeBounds.low.x;
                const float* hi = &nodeBounds.high.x;
                split = (hi[axis] + lo[axis]) * 0.5f;
            }
            Umbra_KDTraverseStack_Umbra_NoUserData_pushChildren_1(&traversal, 3, split, true, traversal.stack[traversal.top].depth,
                          traversal.stack[traversal.top].depth);
        }
    }
    Umbra_unmapArray(visitor->env->host->pool, words);
    return found;
}
}   // namespace ns_Umbra_StartCellFinder_findStartCells

// @f4 0x1429144f0
namespace ns_Umbra_StartCellFinder_findStartCellsForObject {
extern const __m128 Umbra_g_intScale;
bool UmbraAABBOverlaps(const float* first, const float* second);

namespace Umbra
{
    class DataPtr
    {
    public:
        inline DataPtr() : m_offset(0) {}
        inline bool operator!() const { return m_offset == 0; }
        inline const void* getAddr(const void* base) const { return !m_offset ? 0 : static_cast<const uint8_t*>(base) + m_offset; }
        inline const void* getAddrNoCheck(const void* base) const { return static_cast<const uint8_t*>(base) + m_offset; }

    private:
        uint32_t m_offset;
    };

    class DataArray
    {
    public:
        inline DataArray() : m_base(0), m_ofs(), m_elemSize(0), m_count(0) {}
        inline DataArray(const void* base, DataPtr ofs, int elemSize, int count)
        {
            m_base = base;
            m_ofs = ofs;
            m_elemSize = elemSize;
            m_count = count;
        }
        inline bool operator!() const { return !m_ofs; }
        inline int getCount() const { return m_count; }
        template <typename T> inline T get(int i) const { return reinterpret_cast<const T*>(m_ofs.getAddrNoCheck(m_base))[i]; }

        const void* m_base;
        DataPtr     m_ofs;
        int         m_elemSize;
        int         m_count;
    };

    class Vector3
    {
    public:
        Vector3() : x(0.0f), y(0.0f), z(0.0f) {}
        Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
        float& operator[](int i) { return (&x)[i]; }
        const float& operator[](int i) const { return (&x)[i]; }

        float x;
        float y;
        float z;
    };

    class AABB
    {
    public:
        AABB() {}
        AABB(const Vector3& boxMin, const Vector3& boxMax) { mn = boxMin; mx = boxMax; }

        Vector3 mn;
        Vector3 mx;
    };

    struct Quad;
    bool intersect(const AABB& aabb, const Quad& quad);

    template <typename T> const T& readField(const void* base, size_t offset)
    {
        return *reinterpret_cast<const T*>(static_cast<const uint8_t*>(base) + offset);
    }

    struct Range
    {
        unsigned int start;
        unsigned int count;
    };

    struct PackedAABB
    {
        PackedAABB() {}
        void unpack(const AABB& ref, Vector3& mn, Vector3& mx) const
        {
            __m128 lo = _mm_mul_ps(_mm_cvtepi32_ps(_mm_set_epi32(0, y >> 16, static_cast<uint16_t>(x), x >> 16)), Umbra_g_intScale);
            __m128 hi = _mm_mul_ps(_mm_cvtepi32_ps(_mm_set_epi32(0, static_cast<uint16_t>(z), z >> 16, static_cast<uint16_t>(y))), Umbra_g_intScale);
            float l[4], h[4];
            _mm_storeu_ps(l, lo);
            _mm_storeu_ps(h, hi);
            for (int i = 0; i < 3; i++)
            {
                mn[i] = (1.0f - l[i]) * ref.mn[i] + l[i] * ref.mx[i];
                mx[i] = (1.0f - h[i]) * ref.mn[i] + h[i] * ref.mx[i];
            }
        }

        uint32_t x;
        uint32_t y;
        uint32_t z;
    };

    struct CellNode
    {
        Range portals;
        Range objects;
        unsigned int bitIndex;
        unsigned int flags;
        PackedAABB bounds;

        CellNode() {}
    };

    struct ImpTile
    {
        AABB bounds;
        uint32_t reserved18;
        uint32_t reserved1c;
        uint32_t reserved20;
        uint32_t reserved24;
        uint32_t reserved28;
        uint32_t reserved2c;
        float expand;
        uint32_t m_cellCount : 16;
        uint32_t m_cellFlags : 16;
        DataPtr m_cells;

        int cellCount() const { return m_cellCount; }
        AABB getBounds() const { return AABB(bounds.mn, bounds.mx); }
        DataArray getCells() const
        {
            return DataArray(this, m_cells, sizeof(CellNode), cellCount());
        }
    };

    struct PackedLayout
    {
        uint32_t widths;
        DataPtr dataOffset;
        int numElements;

        int getTotalBits() const
        {
            return ((((widths >> 5) & 31) + (widths & 31)) * numElements + 31) & ~31;
        }
    };

    struct CellGrid
    {
        const PackedLayout& layout() const { return m_layout; }
        const uint32_t* getData() const { return static_cast<const uint32_t*>(m_layout.dataOffset.getAddrNoCheck(this)); }
        uint8_t reserved00[0x54];
        PackedLayout m_layout;
    };

    struct RemapTable
    {
        uint64_t reserved00;
        DataPtr table;
        int count;
    };
    class MappedTile
    {
    public:
        const ImpTile* tile() const { return m_tile; }
        const CellGrid* grid() const { return m_grid; }
        DataArray getRemapTable() const { return DataArray(m_remapBase, m_remap->table, sizeof(int), 0); }
        int remapObject(int index) const
        {
            if (!m_remap)
                return index;
            const DataArray table = getRemapTable();
            return table.get<int>(index);
        }
        const void* reserved00;
        const RemapTable* m_remap;
        const CellGrid* m_grid;
        const uint8_t* m_remapBase;
        const void* reserved20;
        const void* reserved28;
        const ImpTile* m_tile;
    };

    class QueryContext
    {
    public:
        bool visualizeCells() const
        {
            const void* data = readField<const void*>(this, 0);
            return readField<const void*>(data, 0x40) && (readField<uint8_t>(this, 0x38) & 0x10);
        }
        void visualizeCell(const ImpTile* tile, int index);
    };

    struct BitStream
    {
        const uint32_t* data;
        int size;
        int pos;

        uint32_t readShort(int width)
        {
            const uint32_t* d = data;
            const uint32_t word = pos >> 5;
            const uint32_t offset = pos & 31;
            const uint32_t low = d[word] >> offset;
            const uint32_t high = (d[word + 1] << (32 - offset)) & ~((1u << (31 - offset)) - 1);
            size -= width;
            pos += width;
            return (high | low) & ((1u << width) - 1);
        }

        __forceinline uint32_t readBits(int width)
        {
            uint32_t bits;
            if (width < 32)
            {
                const uint32_t* d = data;
                uint32_t word = pos >> 5;
                uint32_t ofs = pos & 31;
                uint32_t lo = d[word] >> ofs;
                uint32_t hi = (d[word + 1] << (32 - ofs)) & ~((1u << (31 - ofs)) - 1);
                bits = (hi | lo) & ((1u << width) - 1);
            }
            else
            {
                const uint32_t* d = data;
                uint32_t word = pos >> 5;
                int ofs = pos & 31;
                uint32_t lo = d[word] >> ofs;
                uint32_t hi = (d[word + 1] << (32 - ofs)) & ~((1u << (32 - ofs)) - 1) & (-ofs >> 31);
                bits = hi | lo;
            }
            size -= width;
            pos = width + pos;
            return bits;
        }
    };

    struct CellIterator
    {
        BitStream stream;
        int indexBits;
        int runBits;
        int count;
        int value;
        int run;
        bool wide;

        void init(const CellGrid* grid, int start, int numItems)
        {
            int totalBits = grid->layout().getTotalBits();
            uint32_t packed = grid->layout().widths;
            int bitsB = (packed >> 5) & 31;
            int bitsA = packed & 31;
            int elementBits = bitsA + bitsB;
            int startBit = start * elementBits;
            int remaining = totalBits - startBit;
            // Q14: assigning the unpacked bit widths in both branch arms raises their register priority above the grid pointer before late tail merging.
            if (remaining != 0)
            {
                stream.data = grid->getData();
                stream.size = remaining;
                stream.pos = startBit;
                runBits = bitsB;
                indexBits = bitsA;
            }
            else
            {
                runBits = bitsB;
                indexBits = bitsA;
            }
            count = numItems;
            run = 0;
            wide = elementBits > 31;
        }
    };

    class ArrayMapper
    {
    public:
        inline void setArray(const void* addr, size_t elemSize, int count)
        {
            (void)elemSize;
            m_count = count;
            m_mem = static_cast<const uint8_t*>(addr);
        }
        inline void setArray(const DataArray& arr)
        {
            setArray(arr.m_ofs.getAddr(arr.m_base), static_cast<size_t>(arr.m_elemSize), arr.m_count);
        }
        template <class T>
        inline T get(int idx) const
        {
            return *reinterpret_cast<const T*>(m_mem + static_cast<intptr_t>(idx) * m_elemSize);
        }

        void* m_stack;
        const uint8_t* m_mem;
        uintptr_t m_remote;
        uint64_t m_tagMgr;
        uint64_t m_tagValue;
        int m_elemSize;
        int m_elemsPerSlice;
        int m_curSlice;
        int m_count;
    };

    class PortalCuller
    {
    public:
        struct Tile
        {
            Tile() {}

            int32_t index;
            int32_t slot;
        };

        QueryContext* query;

        ArrayMapper& cells() { return m_cells; }

        CellIterator& iterator() { return m_iterator; }
        void addStartCell(const Tile& tile, int index);
        uint8_t reserved008[0xbd8];
        ArrayMapper m_cells;
        uint8_t reservedc18[0x40];
        CellIterator m_iterator;
    };
}
void Umbra_PortalCuller_addStartCell(Umbra::PortalCuller* culler, const Umbra::PortalCuller::Tile& tile, int index);
namespace Umbra {
    struct Shape
    {
        const void* data;
        int32_t mode;
    };

    class StartCellFinder
    {
        PortalCuller* m_culler;
        const Shape* m_shape;
        int32_t m_targetObject;

        bool findStartCellsForObject(PortalCuller::Tile tile, const MappedTile& mapped);

        bool shapeOverlaps(const AABB& bounds) const
        {
switch (m_shape->mode)
{
case 0:
 return UmbraAABBOverlaps(&bounds.mn.x, reinterpret_cast<const float*>(m_shape->data));
case 1:
 return intersect(bounds, *reinterpret_cast<const Quad*>(m_shape->data));
case 2:
 {
 const Vector3& p = *reinterpret_cast<const Vector3*>(m_shape->data);
 return (p.x >= bounds.mn.x && bounds.mx.x >= p.x &&
 p.y >= bounds.mn.y && bounds.mx.y >= p.y &&
 p.z >= bounds.mn.z && bounds.mx.z >= p.z);
 }
}
return true;
        }
        __forceinline bool cellHasObject(const MappedTile& mapped, const CellNode& record)
        {
            const CellGrid* grid = mapped.grid();
            m_culler->iterator().init(grid, record.objects.start, record.objects.count);
            for (int j = 0; j < static_cast<int>(record.objects.count); j++)
            {
                CellIterator& it = m_culler->iterator();
                if (it.run == 0)
                {
                    if (!it.wide)
                    {
                        const uint32_t pair = it.stream.readShort(it.indexBits + it.runBits);
                        it.value = pair & ((1u << it.indexBits) - 1);
                        it.run = pair >> it.indexBits;
                    }
                    else
                    {
                        it.value = it.stream.readBits(it.indexBits);
                        it.run = it.stream.readBits(it.runBits);
                    }
                }
                it.count--;
                it.run--;
                int object = mapped.remapObject(it.value++);
                if (object == m_targetObject)
                    return true;
            }
            return false;
        }
    };
    // src: reasoned name from Umbra PortalCuller start-cell traversal (0x1429144f0)
    bool StartCellFinder::findStartCellsForObject(PortalCuller::Tile tile, const MappedTile& mapped)
    {
        m_culler->cells().setArray(mapped.tile()->getCells());

        bool found = false;
        for (int i = 0; i < mapped.tile()->cellCount(); ++i)
        {
            const CellNode& record = m_culler->cells().get<CellNode>(i);
            const PackedAABB& packed = record.bounds;
            Vector3 mn, mx;
            packed.unpack(mapped.tile()->getBounds(), mn, mx);
            AABB bounds(Vector3(mn.x, mn.y, mn.z), Vector3(mx.x, mx.y, mx.z));

            if (!shapeOverlaps(bounds))
                continue;
            if (cellHasObject(mapped, record))
            {
                ns_Umbra_StartCellFinder_findStartCellsForObject::Umbra_PortalCuller_addStartCell(m_culler, tile, i);
                if (m_culler->query->visualizeCells())
                    m_culler->query->visualizeCell(mapped.tile(), i);
                found = true;
            }
        }
        return found;
    }
}
}   // namespace ns_Umbra_StartCellFinder_findStartCellsForObject
