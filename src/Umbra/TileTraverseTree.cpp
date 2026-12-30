// Functions of Umbra/TileTraverseTree in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include <math.h>
#include <xmmintrin.h>
#include <string.h>
#include <emmintrin.h>
#include <algorithm>

// @f4 0x14290fd40
namespace ns_Umbra_TileTraverseTree_init_Umbra_StartCellFinder {
// src: PDB 1.10.155 ??$init@VStartCellFinder@Umbra@@@TileTraverseTree@Umbra@@QEAA_NAEBVTransformer@1@AEBVIntersectFilter@1@VStartCellFinder@1@M@Z
// Class and callee names from the symbol map; member layouts are stand-ins built from the uses here.

bool UmbraAABBOverlaps(const float* a, const float* b);

class UmbraQueryRunner
{
public:
    bool QueryKDTree(unsigned int tile, unsigned int node);
};

namespace Umbra
{
    typedef __m128 SIMDRegister;

    class Vector3
    {
    public:
        Vector3() {}
        Vector3(float x, float y, float z) { v[0] = x; v[1] = y; v[2] = z; }
        Vector3(const Vector3& o) { v[0] = o.v[0]; v[1] = o.v[1]; v[2] = o.v[2]; }

        void set(const Vector3& o) { v[0] = o.v[0]; v[1] = o.v[1]; v[2] = o.v[2]; }

        float& operator[](int i) { return v[i]; }
        const float& operator[](int i) const { return v[i]; }

        float v[3];
    };

    union Vector4
    {
        Vector4(const Vector3& xyz, float aw) { f.x = xyz[0]; f.y = xyz[1]; f.z = xyz[2]; f.w = aw; }

        SIMDRegister simd;
        struct
        {
            float x;
            float y;
            float z;
            float w;
        } f;
    };

    class AABB
    {
    public:
        AABB() : mn(0.0f, 0.0f, 0.0f), mx(0.0f, 0.0f, 0.0f) {}
        AABB(const AABB& o) : mn(o.mn) { mx = o.mx; }

        Vector3 mn;
        Vector3 mx;
    };

    struct Quad
    {
        Vector3 corners[4];
    };

    bool intersect(const AABB& box, const Quad& quad);

    class IntersectFilter
    {
    public:
        enum Type
        {
            OVERLAP_AABB = 0,
            OVERLAP_QUAD = 1,
            CONTAINS_POINT = 2
        };

        union
        {
            const float* aabb;
            const Quad* quad;
            const Vector3* point;
        };
        int type;
    };

    inline SIMDRegister SIMDSelect(SIMDRegister a, SIMDRegister b, SIMDRegister mask)
    {
        return _mm_or_ps(_mm_andnot_ps(mask, a), _mm_and_ps(mask, b));
    }

    inline SIMDRegister SIMDDot4(const SIMDRegister& a, const SIMDRegister& b)
    {
        SIMDRegister m = _mm_mul_ps(a, b);
        SIMDRegister sum = _mm_add_ps(_mm_shuffle_ps(m, m, 0x00), _mm_shuffle_ps(m, m, 0x55));
        sum = _mm_add_ps(sum, _mm_shuffle_ps(m, m, 0xaa));
        return _mm_add_ps(sum, _mm_shuffle_ps(m, m, 0xff));
    }

    class Transformer
    {
    public:
        SIMDRegister unknown000, unknown010, unknown020, unknown030, unknown040, unknown050, unknown060, unknown070;
        SIMDRegister unknown080, unknown090, unknown0a0, unknown0b0, unknown0c0, unknown0d0, unknown0e0, unknown0f0;
        SIMDRegister unknown100, unknown110, unknown120, unknown130, unknown140, unknown150, unknown160, unknown170;
        SIMDRegister unknown180, unknown190, unknown1a0, unknown1b0, unknown1c0, unknown1d0, unknown1e0;
        SIMDRegister frustumPlanes[5];
        SIMDRegister unknown240, unknown250, unknown260, unknown270, unknown280, unknown290, unknown2a0, unknown2b0;
        SIMDRegister unknown2c0, unknown2d0, unknown2e0, unknown2f0, unknown300, unknown310, unknown320, unknown330;
        SIMDRegister planeSelectMasks[6];
        SIMDRegister unknown3a0, unknown3b0, unknown3c0, unknown3d0, unknown3e0, unknown3f0, unknown400, unknown410;
        SIMDRegister unknown420, unknown430, unknown440, unknown450, unknown460, unknown470, unknown480, unknown490;
        Vector3 cameraPos;
        uint32_t unknown4ac;
        SIMDRegister unknown4b0;
        SIMDRegister boundsExpand;
        SIMDRegister unknown4d0, unknown4e0, unknown4f0, unknown500, unknown510, unknown520, unknown530, unknown540;
        SIMDRegister nearPlane;
    };

    class ImpTile
    {
    public:
        uint64_t unknown00, unknown08, unknown10, unknown18, unknown20, unknown28;
        float expand;
    };

    class DataArray
    {
    public:
        DataArray(const void* b, uint32_t o, int e, int c) : base(b), offset(o), elementSize(e), count(c) {}

        bool isEmpty() const { return offset == 0; }
        const void* getPtr(size_t byteOffset) const
        {
            return static_cast<const unsigned char*>(base) + byteOffset;
        }

        const void* base;
        uint32_t offset;
        int elementSize;
        int count;
    };

    struct ImpTome
    {
        DataArray getNodeDistances() const
        {
            return DataArray(this, nodeDistanceOffset, sizeof(float), treeBits >> 5);
        }

        uint32_t unknown00, unknown04, unknown08, unknown0c, unknown10;
        AABB bounds;
        uint32_t treeBits;
        uint32_t unknown30, unknown34, unknown38, unknown3c, unknown40, unknown44, unknown48, unknown4c;
        uint32_t unknown50, unknown54, unknown58, unknown5c, unknown60, unknown64, unknown68, unknown6c;
        uint32_t unknown70, unknown74, unknown78, unknown7c, unknown80, unknown84, unknown88, unknown8c;
        uint32_t unknown90, unknown94, unknown98;
        uint32_t nodeDistanceOffset;
    };

    class ArrayMapper;

    inline void setChildLink(uint16_t& node, int child)
    {
        node = (uint16_t)child | 0x8000;
    }

    inline void markFound(uint16_t& node)
    {
        node |= 0x4000;
    }

    inline float computeDist(const Vector3& p, const Vector3& mnv, const Vector3& mxv)
    {
        float distSqr = 0.0f;
        for (int axis = 0; axis < 3; axis++)
        {
            float delta = (p[axis] > mxv[axis]) ? (p[axis] - mxv[axis]) : ((p[axis] < mnv[axis]) ? (mnv[axis] - p[axis]) : 0.0f);
            distSqr += delta * delta;
        }
        return sqrtf(distSqr);
    }

    inline void setBit(uint32_t* bits, int index)
    {
        bits[index >> 5] |= 1u << (index & 31);
    }

    struct TileContentInfo
    {
        uint64_t unknown00, unknown08, unknown10, unknown18, unknown20, unknown28;
        bool wideCounts;
    };

    struct QueryState
    {
        bool nodeHasContent(int index) const;

        const ImpTome* tome;
        const TileContentInfo* contentInfo;
        ArrayMapper* contentCounts;
    };

    struct MappingStack
    {
        uint32_t unknown00;
        uint32_t depth;
    };

    struct MappingScope
    {
        MappingScope(MappingStack& mappingStack) : stack(&mappingStack)
        {
            const uint32_t previousDepth = mappingStack.depth;
            mappingStack.depth = previousDepth + 1;
            depth = previousDepth;
        }

        ~MappingScope();

        MappingStack* stack;
        uint32_t depth;
        uint32_t unknown0c;
    };

    class TileTraverseTree;

    struct QueryContext
    {
        QueryState* state;
        uint64_t workStorage;
        uint64_t unknown010, unknown018, unknown020, unknown028;
        uint64_t unknown030, unknown038, unknown040, unknown048;
        MappingStack mappings;

    private:
        friend class TileTraverseTree;
        const ImpTile* mapTile(int tile);
    };

    class ArrayMapper
    {
    public:
        ArrayMapper(QueryContext* context, const DataArray& array, size_t capacity)
            : workStorage(&context->workStorage), mapping(context->mappings)
        {
            const size_t offset = array.offset;
            init(array.elementSize, capacity);
            const void* ptr = array.isEmpty() ? 0 : array.getPtr(offset);
            size = array.count;
            data = ptr;
        }

        ~ArrayMapper();

        intptr_t byteOffset(const int& index) const
        {
            return (intptr_t)elementSize * index;
        }

        template <class T> T get(int index) const
        {
            return *(const T*)((const unsigned char*)data + byteOffset(index));
        }

    private:
        void init(size_t elementSize, size_t capacity);

        void* workStorage;
        const void* data;
        uint64_t unknown10;
        MappingScope mapping;
        int elementSize;
        uint32_t unknown2c, unknown30;
        int size;
    };

    inline bool QueryState::nodeHasContent(int index) const
    {
        if (contentInfo && contentInfo->wideCounts)
            return contentCounts->get<uint64_t>(index) != 0;
        return contentCounts->get<uint32_t>(index) != 0;
    }

    class KDTree
    {
    public:
        int getNumSplitValues() const { return splitValues.count; }
        float getSplitValue(int index) const
        {
            const float* values = (const float*)(splitValues.offset + (const unsigned char*)splitValues.base);
            return values[index];
        }

        uint64_t unknown00, unknown08, unknown10;
        DataArray splitValues;
    };

    enum KDTraverseEntry
    {
        KDTRAVERSE_BOTH = 3
    };

    template <class T> class KDTraverseStack
    {
    public:
        struct Entry
        {
            Vector3 mn;
            int index;
            Vector3 mx;
            uint8_t depth;
            uint8_t axis;
            uint8_t unknown1e, unknown1f;
            int unknown20;
            T userData;
        };

        // ?init@KDTraverseStack (out of line in the game)
        void init(const KDTree& tree, const AABB& bounds);
        // ?pushChildren@KDTraverseStack (out of line in the game)
        void pushChildren(KDTraverseEntry entries, float split, bool leftFirst, T left, T right);

        bool isEmpty() const { return top == -1; }
        Entry& getTop() { return stack[top]; }
        void pop() { top--; }

        uint64_t unknown00, unknown08, unknown10, unknown18, unknown20, unknown28;
        int top;
        Entry stack[40];
    };

    inline float getSplitValue(const KDTree& tree, const KDTraverseStack<int>::Entry& e)
    {
        if (e.index < tree.getNumSplitValues())
            return tree.getSplitValue(e.index);
        return (e.mx[e.axis] + e.mn[e.axis]) * 0.5f;
    }

    class PortalCuller;

    class StartCellFinder : public UmbraQueryRunner
    {
    public:
        PortalCuller* culler;
        const IntersectFilter* filter;
        int value;
    };

    class TileTraverseTree
    {
    public:
        struct PendingNode
        {
            PendingNode(uint16_t n, uint16_t c) : node(n), childrenLeft(c) {}

            uint16_t node;
            uint16_t childrenLeft;
        };

        template <class T>
        bool init(const Transformer& transformer, const IntersectFilter& filter, T finder, float lodScale);

        int allocNode()
        {
            int node = m_numNodes;
            m_numNodes = node + 1;
            m_nodes[node] = 0;
            return node;
        }

        QueryContext* m_query;
        uint64_t unknown008, unknown010;
        uint32_t* m_visitedTiles;
        KDTree m_tree;
        uint16_t* m_nodes;
        int m_maxNodes;
        int m_numNodes;
        KDTraverseStack<int> m_stack;
        PendingNode m_pending[40];
        int m_numPending;
        int unknown77c;
    };

    template <class T>
    bool TileTraverseTree::init(const Transformer& transformer, const IntersectFilter& filter, T finder, float lodScale)
    {
        m_numNodes = 1;
        {
            AABB rootBounds = m_query->state->tome->bounds;
            m_stack.init(m_tree, rootBounds);
        }
        m_stack.getTop().userData = allocNode();
        m_numPending = 0;
        unknown77c = -1;

        const ImpTome* tome = m_query->state->tome;
        ArrayMapper nodeDistances(m_query, tome->getNodeDistances(), 512);

        while (!m_stack.isEmpty() && m_numNodes < m_maxNodes)
        {
            int node = m_stack.getTop().userData;
            bool isLeaf = m_stack.getTop().axis == 3;

            AABB box;
            box.mn.set(m_stack.getTop().mn);
            box.mx.set(m_stack.getTop().mx);

            bool inside;
            switch (filter.type)
            {
            case IntersectFilter::OVERLAP_AABB:
                inside = UmbraAABBOverlaps(box.mn.v, filter.aabb);
                break;
            case IntersectFilter::OVERLAP_QUAD:
                inside = intersect(box, *filter.quad);
                break;
            case IntersectFilter::CONTAINS_POINT:
            {
                const Vector3& p = *filter.point;
                inside = p[0] >= box.mn[0] && p[0] <= box.mx[0] &&
                         p[1] >= box.mn[1] && p[1] <= box.mx[1] &&
                         p[2] >= box.mn[2] && p[2] <= box.mx[2];
                break;
            }
            default:
                inside = true;
                break;
            }

            bool hasContent = isLeaf || m_query->state->nodeHasContent(m_stack.getTop().index);

            if (isLeaf && inside)
            {
                if (finder.QueryKDTree(m_stack.getTop().index, node))
                {
                    for (int i = m_numPending; i != 0;)
                    {
                        i--;
                        if (m_nodes[m_pending[i].node] & 0x7fff)
                            break;
                        markFound(m_nodes[m_pending[i].node]);
                    }
                }
                else
                    inside = false;
            }

            bool visible = true;
            if (!inside && hasContent)
            {
                const ImpTile* tile = m_query->mapTile(m_stack.getTop().index);
                float e = tile->expand;
                SIMDRegister expand = _mm_setr_ps(e, e, e, 0.0f);
                expand = _mm_add_ps(expand, transformer.boundsExpand);
                Vector4 mn4(m_stack.getTop().mn, 1.0f);
                SIMDRegister mn = _mm_sub_ps(mn4.simd, expand);
                Vector4 mx4(m_stack.getTop().mx, 1.0f);
                SIMDRegister mx = _mm_add_ps(mx4.simd, expand);

                SIMDRegister d = SIMDDot4(transformer.nearPlane, SIMDSelect(mn, mx, transformer.planeSelectMasks[0]));
                d = _mm_min_ps(d, SIMDDot4(transformer.frustumPlanes[0], SIMDSelect(mn, mx, transformer.planeSelectMasks[1])));
                d = _mm_min_ps(d, SIMDDot4(transformer.frustumPlanes[1], SIMDSelect(mn, mx, transformer.planeSelectMasks[2])));
                d = _mm_min_ps(d, SIMDDot4(transformer.frustumPlanes[2], SIMDSelect(mn, mx, transformer.planeSelectMasks[3])));
                d = _mm_min_ps(d, SIMDDot4(transformer.frustumPlanes[3], SIMDSelect(mn, mx, transformer.planeSelectMasks[4])));
                d = _mm_min_ps(d, SIMDDot4(transformer.frustumPlanes[4], SIMDSelect(mn, mx, transformer.planeSelectMasks[5])));
                visible = _mm_movemask_ps(_mm_cmplt_ps(d, _mm_setzero_ps())) == 0;
            }

            bool split = false;
            if (visible)
            {
                split = !isLeaf;
                if (!inside && !isLeaf && hasContent && lodScale > 0.0f)
                {
                    Vector3 mnv = m_stack.getTop().mn;
                    Vector3 mxv = m_stack.getTop().mx;
                    float dist = computeDist(transformer.cameraPos, mnv, mxv);
                    if (dist > nodeDistances.get<float>(m_stack.getTop().index) * lodScale)
                        split = false;
                }

                if (!split)
                    setBit(m_visitedTiles, m_stack.getTop().index);
            }

            if (!split)
            {
                m_stack.pop();
                while (m_numPending != 0)
                {
                    if (--m_pending[m_numPending - 1].childrenLeft != 0)
                        break;
                    m_numPending--;
                }
                continue;
            }

            int left = allocNode();
            allocNode();
            setChildLink(m_nodes[node], left);
            const KDTraverseStack<int>::Entry& top = m_stack.getTop();
            float splitValue = getSplitValue(m_tree, top);
            m_stack.pushChildren(KDTRAVERSE_BOTH, splitValue, true, left, left + 1);
            m_pending[m_numPending] = PendingNode((uint16_t)node, 2);
            m_numPending++;
        }

        if (m_nodes[1] & 0x7fff)
        {
            AABB rootBounds = m_query->state->tome->bounds;
            m_stack.init(m_tree, rootBounds);
            m_stack.getTop().userData = 1;
        }
        return m_numNodes < m_maxNodes;
    }

    template bool TileTraverseTree::init<StartCellFinder>(const Transformer&, const IntersectFilter&, StartCellFinder, float);
}
}   // namespace ns_Umbra_TileTraverseTree_init_Umbra_StartCellFinder

// @f4 0x142911560
namespace ns_Umbra_TileTraverseTree_ctor {
namespace Umbra
{
// src: Inferred from the packed node count and relative array offsets.
struct TileData
{
    int nodeCount() const { return packedCount >> 5; }
    int biasedNodeCount() const { return nodeCount() + 31; }

    char header[0x2c];
    unsigned int packedCount;
    int treeOffset;
    int unk34[2];
    int nodeOffset;
};

struct TileHolder
{
    TileData* data;
};

struct StackAlloc
{
    void* allocate(unsigned long long size, const char* tag);
};

struct QueryContext
{
    TileData* tile() const { return holder->data; }

    TileHolder* holder;
    StackAlloc allocator;
};

struct KDTree
{
    static int getLUTSize(int n);
};

struct BufferDesc
{
    BufferDesc() {}
    BufferDesc(TileData* data, int offset, int stride, int count)
        : data(data), offset(offset), stride(stride), count(count) {}

    TileData* data;
    int offset;
    int stride;
    int count;
};

inline BufferDesc nodeData(TileData* tile)
{
    return BufferDesc(tile, tile->nodeOffset, 4, tile->nodeCount());
}

struct TileLayout
{
    TileLayout() : nodeCount(0), base(0), nodes(0, 0, 0, 0) {}

    TileLayout(int count, void* mem, const BufferDesc& desc)
    {
        nodeCount = count;
        base = static_cast<unsigned int*>(mem);
        lut = base + static_cast<unsigned int>((count * 2 + 31) >> 5);
        nodes = desc;
    }

    int nodeCount;
    unsigned int* base;
    unsigned int* lut;
    BufferDesc nodes;
};

// src: The 40 traversal entries begin at offset 0x94 and are 40 bytes apart.
#pragma pack(push, 4)
struct TraverseState
{
    TraverseState() : index(-1), data(0), count(0) {}

    int index;
    void* data;
    int count;
};

struct TraverseEntry
{
    TraverseEntry() : data(0), count(0) {}

    void* data;
    int count;
    TraverseState state;
    int unk1C[3];
};
#pragma pack(pop)

struct TileTraverseTree
{
    QueryContext* ctx;
    void* unk08;
    int unk10;
    unsigned int* visited;
    TileLayout layout;
    unsigned short* order;
    int capacity;
    int unk5C;
    int unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    int unk88;
    int unk8C[2];
    TraverseEntry entries[40];

    TileTraverseTree(QueryContext* context, int cap);
};
}

extern "C" void* Umbra_mapArray(Umbra::StackAlloc* alloc, Umbra::BufferDesc* desc, int first, int count);

// src: 1.10.155 PDB name reported in prior attempts for 0x142911560.
Umbra::TileTraverseTree::TileTraverseTree(QueryContext* context, int cap)
    : ctx(context), unk08(0), unk10(0), capacity(cap), unk60(0), unk68(0), unk78(0), unk80(0), unk88(0)
{
    void* mem;
    {
        TileData* tile = context->tile();
        int count = tile->nodeCount();
        BufferDesc tree(tile, tile->treeOffset, 4,
                        ((count * 2 + 31) >> 5) + (KDTree::getLUTSize(count) >> 2));
        mem = Umbra_mapArray(&context->allocator, &tree, 0, -1);
    }

    TileData* source = context->tile();
    int count = context->tile()->nodeCount();
    layout = TileLayout(count, mem, nodeData(source));

    // The allocator's array header stores the element count before the 16-byte boundary.
    TileData* tile = context->tile();
    int words = tile->biasedNodeCount() >> 5;
    unsigned int* header = static_cast<unsigned int*>(
        context->allocator.allocate(sizeof(unsigned int) * (tile->biasedNodeCount() >> 5) + 16, 0));
    *header = words;
    visited = header + 4;
    if (visited)
        memset(visited, 0, sizeof(unsigned int) * (context->tile()->biasedNodeCount() >> 5));

    order = static_cast<unsigned short*>(context->allocator.allocate(sizeof(unsigned short) * capacity, 0));
    *order = 0;
}
}   // namespace ns_Umbra_TileTraverseTree_ctor

// @f4 0x142911880
namespace ns_Umbra_TileTraverseTree_dtor {
extern "C" void Umbra_StackAlloc_deallocate(void* self, void* ptr);
extern "C" void Umbra_unmapArray(void* self, void* ptr);

struct StackAlloc {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
};

extern "C" void Umbra_TileTraverseTree_dtor(StackAlloc* self)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self->unk00);
    Umbra_StackAlloc_deallocate(base + 8, reinterpret_cast<void*>(self->unk50));

    uint64_t v = self->unk18;
    if (v != 0) {
        uint8_t* b = reinterpret_cast<uint8_t*>(self->unk00);
        Umbra_StackAlloc_deallocate(b + 8, reinterpret_cast<void*>(v - 0x10));
    }

    uint8_t* b2 = reinterpret_cast<uint8_t*>(self->unk00);
    Umbra_unmapArray(b2 + 8, reinterpret_cast<void*>(self->unk28));
}
}   // namespace ns_Umbra_TileTraverseTree_dtor

// @f4 0x142911c50
// Does nothing (an empty override or callback).
void Umbra_TileTraverseTree_checkTileHandle()
{
}

// @f4 0x1429122c0
struct StringTable
{
    uint8_t unk00[0x50];
    uint16_t* data;
    int32_t unk58;
    int32_t length;
};

int32_t Umbra_TileTraverseTree_expandNode(StringTable* table, int32_t index)
{
    uint16_t* data = table->data;
    int32_t first = table->length++;
    data[first] = 0;

    data = table->data;
    int32_t second = table->length++;
    data[second] = 0;

    data = table->data;
    data[index] = (uint16_t)((uint16_t)first | 0x8000);
    return first;
}

// @f4 0x142915670
struct CoverageResult {
    uint16_t index;
    uint16_t unk02;
};

struct CoverageTable {
    uint64_t unk00;
    uint8_t* bits;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    int32_t stride;
};

struct CoverageData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    CoverageTable* table;
    int32_t count;
};

struct CoverageInner {
    CoverageData* data;
};

struct CoverageMap {
    CoverageInner* inner;
    uint8_t unk08[0x48];
    uint16_t* output;
    uint8_t unk58[0x680];
    CoverageResult results[40];
    int32_t count;
    int32_t cachedValue;
};

int32_t Umbra_TileTraverseTree_getTraversableTile(CoverageMap* map, int32_t value)
{
    if (value == map->cachedValue)
        return map->results[map->count].index;

    CoverageData* data = map->inner->data;
    int32_t total = static_cast<int32_t>(data->count);
    uint32_t found = 0;
    CoverageTable* table = data->table;
    int32_t product = total * value;
    map->count = 0;
    int32_t wordIndex = product >> 5;
    product &= 0x1f;
    int32_t remaining = total;
    int32_t resultIndex = static_cast<int32_t>(found) + 1;
    map->cachedValue = value;
    int64_t wordCursor = static_cast<int64_t>(wordIndex);

    uint16_t highMask;
    uint16_t lowMask;

    if (total == 0)
        goto finish;

    highMask = 0x7fff;
    lowMask = 0x3fff;

    while (true)
    {
        int64_t currentWord = wordCursor;
        int32_t bitsAvail = 32 - product;
        ++wordCursor;
        int32_t stride = table->stride;
        int32_t* chosen = (bitsAvail <= remaining) ? &bitsAvail : &remaining;
        int32_t shift = product;
        int32_t bitCount = *chosen;
        uint8_t* bits = table->bits;
        int64_t offset = stride * currentWord;
        uint32_t word = *reinterpret_cast<uint32_t*>(bits + offset);
        remaining -= bitCount;
        word >>= shift;

        if (bitCount != 0)
        {
            do
            {
                --bitCount;
                uint16_t* output = map->output;
                uint32_t bit = word;
                int64_t index = resultIndex;
                bit &= 1;
                uint16_t* slot = &output[index];

                if (found != 0)
                {
                    if ((*slot & highMask) == 0)
                    {
                        map->results[map->count].index = static_cast<uint16_t>(resultIndex);
                        ++map->count;
                    }
                    uint16_t masked = static_cast<uint16_t>(*slot & lowMask);
                    ++masked;
                    resultIndex = static_cast<int32_t>(masked) - static_cast<int32_t>(bit);
                }
                found |= bit;
                word >>= 1;
            } while (bitCount != 0);
        }

        product = 0;
        if (remaining == 0)
            break;
    }

finish:
    map->results[map->count].index = static_cast<uint16_t>(resultIndex);
    return resultIndex;
}

// @f4 0x142916190
struct PackedTree {
    int count;
    const unsigned* nodes;
    const unsigned* ranks;

    unsigned char axis(int index) const {
        const unsigned word = nodes[static_cast<__int64>(index * 2) >> 5];
        return static_cast<unsigned char>((word >> ((index & 15) * 2)) & 3);
    }
};

int Umbra_KDTree_rank(const PackedTree*, int);

struct TreeEntry {
    float low[3];
    int node;
    float high[3];
    unsigned char level, axis, faceMask, reserved;
    int side, tag;

    float midpoint(int dimension) const {
        return (high[dimension] + low[dimension]) * 0.5f;
    }
};

struct ChildTags {
    int right, left;
};

struct SplitTreeData {
    PackedTree topology;
    const char* splitBase;
    unsigned splitOffset;
    int splitCapacity, splitCount, nodeCount;
};

struct TreeStack {
    SplitTreeData tree;
    int top;
    TreeEntry entries[40];

    TreeEntry& current() { return entries[top]; }

    void pushChildren(int rightNode, int leftTag, int rightTag) {
        setChild(entries[top], rightNode, 2, rightTag);
        setChild(entries[top + 1], rightNode - 1, 1, leftTag);
        ++top;
    }

    void setChild(TreeEntry& entry, int node, int side, int tag) {
        entry.node = node;
        entry.axis = tree.topology.axis(node);
        entry.side = side;
        entry.tag = tag;
    }
};

void Umbra_KDTraverseStack_int_pushChildren_1(TreeStack*, int, float, bool, int, int);

static bool emptyTag(unsigned value) {
    const unsigned short bits = static_cast<unsigned short>(value);
    return (bits & 0x7fff) == 0;
}
static bool leafTag(unsigned value) {
    const unsigned short bits = static_cast<unsigned short>(value);
    return (bits & 0x8000) == 0;
}
static unsigned short leftTag(unsigned bits) { return bits & 0x3fff; }
static unsigned short rightTag(unsigned bits) { return static_cast<unsigned short>(leftTag(bits) + 1); }

struct CellTreeWalk {
    void* context;
    float eye[3];
    bool direction[3], perspective;
    unsigned* active;
    SplitTreeData tree;
    const unsigned short* tags;
    int tagCapacity, tagCount;
    TreeStack stack;

    bool tagEmpty(int index) const { return emptyTag(tags[index]); }
};

static void clearBit(unsigned* words, int index) {
    words[static_cast<__int64>(index) >> 5] &= ~(1u << (index & 31));
}

int Umbra_TileTraverseTree_next(CellTreeWalk& walk, int& outNode) {
    while (walk.stack.top != -1) {
        TreeStack& stack = walk.stack;
        const int tagIndex = stack.current().tag;
        const unsigned tag = walk.tags[tagIndex];

        if (emptyTag(tag)) {
            // Clear each leaf in this subtree before resuming the outer traversal.
            const int stop = walk.stack.top - 1;
            while (walk.stack.top > stop) {
                TreeEntry& item = stack.entries[stack.top];
                const unsigned skipped = walk.tags[item.tag];
                if (leafTag(skipped)) {
                    clearBit(walk.active, item.node);
                    --stack.top;
                } else {
                    const ChildTags children = { rightTag(skipped), leftTag(skipped) };
                    stack.pushChildren(2 * Umbra_KDTree_rank(&stack.tree.topology, item.node),
                                       children.left, children.right);
                }
            }
        } else if (leafTag(tag)) {
            outNode = stack.entries[stack.top].node;
            return tagIndex;
        } else {
            const TreeEntry& entry = stack.current();
            const float split = entry.node < walk.tree.splitCount
                ? reinterpret_cast<const float*>(walk.tree.splitBase + walk.tree.splitOffset)[entry.node]
                : entry.midpoint(entry.axis);

            const int right = rightTag(tag);
            bool leftFirst = false;
            if (walk.tagEmpty(right)) {
                leftFirst = true;
            } else if (!walk.tagEmpty(leftTag(tag))) {
                const int axis = stack.current().axis;
                leftFirst = walk.perspective ? split > walk.eye[axis] : walk.direction[axis];
            }

            Umbra_KDTraverseStack_int_pushChildren_1(&stack, 3, split, leftFirst, leftTag(tag), right);
        }
    }
    return 0;
}
