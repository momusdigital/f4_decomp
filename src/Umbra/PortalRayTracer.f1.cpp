// Functions of Umbra/PortalRayTracer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x142907ea0
namespace ns_Umbra_PortalRayTracer_init {
namespace Umbra {

struct Vector3 {
    float x;
    float y;
    float z;
};

struct CellLocation {
    int32_t tile;
    int32_t cell;

    CellLocation() {}
};

class ImpTome {
public:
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint32_t cellBaseOffset;
};

struct QueryState {
    const ImpTome* tome;
};

class ImpTile {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    float metric;
    uint32_t cellCount;
    int32_t objectCount;

    float getMetric() const { return metric; }
};

class MappedTome {
public:
    int32_t tomeIndex;
    uint32_t pad04;
    void* ptr08;
    void* ptr10;
    void* ptr18;
    void* ptr20;
    void* ptr28;

    MappedTome() : tomeIndex(-1), ptr08(0), ptr10(0), ptr18(0) {}
};

class MappedTile {
public:
    MappedTome tome;
    const ImpTile* tile;
    void* tileAux;
    int32_t tileIndex;
    uint32_t pad44;

    MappedTile() : tile(0), tileAux(0) {}
};

class QueryContext {
public:
    QueryState* state;

    CellLocation findCell(const Vector3& pos);
};

class ImpOcclusionBuffer {
public:
    uint8_t unk00[0x570];
    int32_t bounds[4];
    uint64_t unk580;
    uint64_t unk588;
    void* buffer;
};

struct RayTraceOutput {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    ImpOcclusionBuffer* occlusionBuffer;
};

struct StartCell {
    int32_t tile;
    int32_t cell;
    int32_t globalCell;
};

// The unnamed element constructor at 0x1428fe4b0 and destructor at 0x1428fea10 are represented by
// placeholder namespaces so the compiler's generated array constructor/destructor symbols resolve to them.
namespace _Umbra_DepthBuffer_CachedBlockRow_ctor {
    struct WriteBackElemBase {
        WriteBackElemBase();
        uint64_t head;
        void* target;
        int32_t savedValue;
        uint32_t pad14;
    };
}

namespace _Umbra_DepthBuffer_CachedBlockRow_dtor {
    struct WriteBackElem : public _Umbra_DepthBuffer_CachedBlockRow_ctor::WriteBackElemBase {
        using _Umbra_DepthBuffer_CachedBlockRow_ctor::WriteBackElemBase::WriteBackElemBase;
        ~WriteBackElem();
    };
}

using _Umbra_DepthBuffer_CachedBlockRow_dtor::WriteBackElem;

void RasterizerDebugCheck();

class Rasterizer {
public:
    QueryContext* context;
    void* buffer;
    float clearDepth;
    bool dirty;
    WriteBackElem writeBack[2];

    Rasterizer(QueryContext* ctx) : context(ctx), buffer(0), clearDepth(1.0f) {
        writeBack[0].head = 0;
        // Q14: compile-time-disabled check retains the EH unwind state emitted in the original build.
        if (false) {
            RasterizerDebugCheck();
        }
    }

    ~Rasterizer() {
        // Q14: compile-time-disabled check retains the EH unwind state emitted in the original build.
        if (false) {
            RasterizerDebugCheck();
        }
    }
};

class PortalRayTracer {
public:
    QueryContext* m_context;
    Vector3 m_cameraPos;
    uint32_t unk14;
    void* m_cameraTransform;
    float m_invViewProj[16];
    void* m_visitedBits;
    RayTraceOutput* m_output;
    Vector3 m_pixelStepX;
    Vector3 m_pixelStepY;
    uint64_t unk88;
    float m_rayOriginSimd[4];
    float m_rayDirSimd[4];
    float m_invRayDirSimd[4];
    float m_invRayDirLenSqSimd[4];
    uint64_t unkD0;
    uint64_t unkD8;
    Vector3 m_rayDir;
    Vector3 m_invRayDir;
    float m_invRayDirLenSq;
    float m_hitDist;
    float m_farZ;
    float m_tileMetric;

    // src: reasoned (Umbra::PortalRayTracer helper called from 0x142907110; class from ??1PortalRayTracer@Umbra@@QEAA@XZ at 0x142906b90)
    int32_t initStartCell(StartCell* outCell);
};

} // namespace Umbra

void Umbra_QueryContext_mapTile_MappedTile(Umbra::QueryContext* ctx, Umbra::MappedTile* outTile, int32_t tileIndex);

namespace Umbra {

int32_t PortalRayTracer::initStartCell(StartCell* outCell) {
    CellLocation loc = m_context->findCell(m_cameraPos);
    if (loc.tile == -1 || loc.cell == -1) {
        return 5;
    }

    MappedTile mappedTile;
    ns_Umbra_PortalRayTracer_init::Umbra_QueryContext_mapTile_MappedTile(m_context, &mappedTile, loc.tile);
    if (mappedTile.tile->objectCount == 0) {
        return 3;
    }

    m_tileMetric = mappedTile.tile->getMetric();
    outCell->tile = loc.tile;
    outCell->cell = loc.cell;

    const ImpTome* tome = m_context->state->tome;
    const int32_t* cellBases = (const int32_t*)((const uint8_t*)tome + tome->cellBaseOffset);
    outCell->globalCell = cellBases[loc.tile] + loc.cell;

    if (m_output->occlusionBuffer != 0) {
        Rasterizer rasterizer(m_context);
        void* buf = m_output->occlusionBuffer->buffer;
        rasterizer.buffer = buf;
        rasterizer.dirty = false;
        uint8_t* row = (uint8_t*)buf;
        uint8_t* end = row + 0x4000;
        for (; row < end; row += 0x400) {
            memset(row, 0, 0x400);
        }
        rasterizer.clearDepth = 0.0f;
    }

    return 0;
}

} // namespace Umbra
}   // namespace ns_Umbra_PortalRayTracer_init

// @f4 0x142908ca0
namespace ns_Umbra_PortalRayTracer_trace {
// src: class Umbra::PortalRayTracer from its constructor 0x142906250, destructor 0x142906b90 and execute 0x142907110 in the
// symbol map; the function itself has no known name
// Umbra occlusion runtime: object distance query. Pops portal nodes from the tracer stack, walks the cell graph,
// tests the objects of each cell against the ray box, the screen-size threshold and the frustum, and pushes
// the portals the ray crosses. Class names from the symbol map; layouts are stand-ins from the uses, and the names of the
// portal flags are our own, from what this function does with them.

extern "C" const __m128i xmm_00000000ffffffffffffffffffffffff;
extern "C" const __m128 Umbra_g_intScale;

namespace Umbra
{
    typedef __m128 SIMDRegister;
    typedef __m128i SIMDRegister32;

    class Vector3
    {
    public:
        Vector3() : x(0.0f), y(0.0f), z(0.0f) {}
        Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
        Vector3(const Vector3& v) : x(v.x), y(v.y), z(v.z) {}

        float& operator[](int axis) { return ((float*)this)[axis]; }
        const float& operator[](int axis) const { return ((const float*)this)[axis]; }

        float x;
        float y;
        float z;
    };

    struct Vector4
    {
        Vector4() : x(0.0f), y(0.0f), z(0.0f), w(0.0f) {}
        Vector4(const Vector3& v, float aw) : x(v.x), y(v.y), z(v.z), w(aw) {}

        const float& operator[](int axis) const { return ((const float*)this)[axis]; }

        float x, y, z, w;
    };

    union Vector4SIMD
    {
        Vector4SIMD(const Vector3& v, float aw) { f.x = v.x; f.y = v.y; f.z = v.z; f.w = aw; }

        struct
        {
            float x, y, z, w;
        } f;
        SIMDRegister simd;
    };

    struct AABB
    {
        Vector3 mn;
        Vector3 mx;
    };

    // Q14: four floats filled from a vector register and read back by component, aligned for the 16-byte store
    struct __declspec(align(16)) Vector4Value
    {
        Vector4Value() {}
        explicit Vector4Value(SIMDRegister v) { _mm_store_ps(&x, v); }

        float x, y, z, w;
    };

    // Box of an object for the distance test; the last lanes hold the squared near and far limits
    struct ObjectDistanceBounds
    {
        Vector4Value lo;
        Vector4Value hi;
    };

    struct PortalNode
    {
        PortalNode() : tile(-1) {}
        int tile;
        int cell;
        int global;
    };

    // Q14: four floats cleared on construction and aligned: the game clears this object with one aligned 16-byte store
    struct __declspec(align(16)) Vector4A : public Vector4
    {
        Vector4A() {}
    };

    class Portal
    {
    public:
        int getTarget() const { return link & 0x3ffffff; }
        bool isDisabled() const { return ((link >> 26) & 1) != 0; }
        bool isGate() const { return ((link >> 27) & 1) != 0; }
        bool isOutside() const { return ((link >> 28) & 1) != 0; }
        int getFace() const { return int(link >> 29); }

        // Q14: name of our own; the box a portal covers inside its tile
        void getBounds(const Vector3& tileMin, const Vector3& tileMax, float expand, Vector3& mn, Vector3& mx) const
        {
            int axis = (int)(link >> 29 & 6) >> 1;
            SIMDRegister planeT = _mm_mul_ps(_mm_cvtepi32_ps(_mm_set1_epi32(plane)), Umbra_g_intScale);
            unsigned int ps = second;
            unsigned int psLo = ps & 0xffff;
            unsigned int psHi = ps >> 16;
            unsigned int pf = first;
            unsigned int pfLo = pf & 0xffff;
            unsigned int pfHi = pf >> 16;
            SIMDRegister rangeT = _mm_mul_ps(_mm_cvtepi32_ps(_mm_set_epi32(psLo, psHi, pfLo, pfHi)), Umbra_g_intScale);
            Vector4A uv;
            float tp;
            _mm_store_ss(&tp, planeT);
            _mm_store_ps(&uv.x, rangeT);
            mn[axis] = mx[axis] = (1.0f - tp) * tileMin[axis] + tp * tileMax[axis];
            axis = (axis + 1) % 3;
            mn[axis] = (1.0f - uv[0]) * tileMin[axis] + tileMax[axis] * uv[0] - expand;
            mx[axis] = (1.0f - uv[1]) * tileMin[axis] + tileMax[axis] * uv[1] + expand;
            axis = (axis + 1) % 3;
            mn[axis] = (1.0f - uv[2]) * tileMin[axis] + tileMax[axis] * uv[2] - expand;
            mx[axis] = (1.0f - uv[3]) * tileMin[axis] + tileMax[axis] * uv[3] + expand;
        }

        unsigned int link;
        unsigned short plane;
        unsigned short targetCell;
        unsigned int first;
        unsigned int second;
    };

    // Q14: helper of our own; the end points are passed by value
    inline float lerp(float a, float b, float t)
    {
        return (1.0f - t) * a + b * t;
    }

    // Q14: helper of our own; upper 16 bits of a packed pair, used for the middle word only
    inline int highHalf(unsigned int v) { return v >> 16; }

    struct PackedAABB
    {
        void unpack(const AABB& aabb, Vector3& mn, Vector3& mx) const
        {
            SIMDRegister32 iMin = _mm_set_epi32(0, highHalf(zx), (unsigned short)xy, (xy >> 16));
            SIMDRegister32 iMax = _mm_set_epi32(0, (unsigned short)yz, (yz >> 16), (unsigned short)zx);
            Vector4Value t0(_mm_mul_ps(_mm_cvtepi32_ps(iMin), Umbra_g_intScale));
            Vector4Value t1(_mm_mul_ps(_mm_cvtepi32_ps(iMax), Umbra_g_intScale));
            mn.x = lerp(aabb.mn.x, aabb.mx.x, t0.x);
            mx.x = lerp(aabb.mn.x, aabb.mx.x, t1.x);
            mn.y = lerp(aabb.mn.y, aabb.mx.y, t0.y);
            mx.y = lerp(aabb.mn.y, aabb.mx.y, t1.y);
            mn.z = lerp(aabb.mn.z, aabb.mx.z, t0.z);
            mx.z = lerp(aabb.mn.z, aabb.mx.z, t1.z);
        }

        unsigned int xy, zx, yz;
    };

    struct CellRecord
    {
        unsigned int portalFirst;
        int portalCount;
        unsigned int objectFirst;
        int objectCount;
        int index;
        unsigned int unk14;
        PackedAABB bounds;
    };

    struct ImpTile
    {
        const CellRecord* getCellRecords() const { return (const CellRecord*)((const unsigned char*)this + cells); }

        AABB bounds;
        uint32_t unk18, unk1c, unk20, unk24, unk28, unk2c;
        float expand;
        unsigned int cellInfo;
        unsigned int cells;
        unsigned int portals;
    };

    class DataArray
    {
    public:
        DataArray() : base(0), offset(0), stride(0), count(0) {}
        DataArray(const void* data, unsigned int start, int elementSize, int elements) : base((const unsigned char*)data), offset(start), stride(elementSize), count(elements) {}

        const void* getPtr() const
        {
            if (offset == 0)
                return 0;
            return base + offset;
        }
        int getInt(int i) const
        {
            const int* p = (const int*)(base + offset);
            return p[i];
        }

        const unsigned char* base;
        unsigned int offset;
        int stride;
        int count;
    };

    struct ExternalTile
    {
        uint32_t unk00, unk04;
        unsigned int objectMap;
        unsigned int tileMap;
    };

    struct ExternalCells
    {
        uint32_t unk00;
        unsigned int faceMask;
        unsigned int cells;
        unsigned int portals;
    };

    class MappedTile
    {
    public:
        int mapObject(int object) const
        {
            if (!external)
                return object;
            return getObjectMap().getInt(object);
        }
        DataArray getObjectMap() const { return DataArray(base, external->objectMap, 4, 0); }

        // Q14: the flag comes as a byte; it is set when the index is a global one already
        int mapTile(int tile, unsigned char mapped) const
        {
            if (mapped || !external)
                return tile;
            DataArray map(base, external->tileMap, 4, 0);
            return map.getInt(tile);
        }

        int index;
        int unk04;
        const ExternalTile* external;
        const void* tome;
        const unsigned char* base;
        int unk20;
        int unk24;
        uint64_t unk28;
        const ImpTile* tile;
        const ExternalCells* ext;
    };

    // Q14: helper of our own; the widened index comes by reference and the element size has its own name
    inline intptr_t scaled(const intptr_t& at, int size)
    {
        intptr_t wide = size;
        return at * wide;
    }

    class ArrayMapper
    {
    public:
        ~ArrayMapper();

        const void* getPtr(int index) const
        {
            return (const unsigned char*)data + (intptr_t)elementSize * index;
        }

        int getInt(int index) const { return *(const int*)((const unsigned char*)data + scaled(index, elementSize)); }

        void* workStorage;
        const void* data;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        int elementSize;
        uint32_t unk2c, unk30;
        int size;
    };

    inline bool isClear(const unsigned int* bits, int index)
    {
        return (bits[index >> 5] & (1u << (index & 31))) == 0;
    }

    class QueryContext
    {
    public:
        bool isGateOpen(const MappedTile& tile, const Portal& portal);

        // Q14: name of our own; fills in the node behind a portal and tells whether it is still to be visited
        bool enterPortal(const MappedTile& tile, PortalNode& node, const Portal& portal, int secondary, const ArrayMapper& tileStarts, const unsigned int* visited)
        {
            int target = portal.getTarget();
            target = tile.mapTile(target, secondary);
            if (portal.isGate() && !isGateOpen(tile, portal))
                return false;
            node.tile = target;
            node.cell = portal.targetCell;
            node.global = tileStarts.getInt(target) + node.cell;
            return isClear(visited, node.global);
        }
    };

    template <class T> class UserList
    {
    public:
        bool append(const T& val)
        {
            bool fits = count < capacity;
            if (fits)
                items[count] = val;
            count++;
            return fits;
        }

        T* items;
        int capacity;
        int count;
    };

    struct ObjectRunReader
    {
        const unsigned int* data;
        int remaining;
        int pos;
        int valueBits;
        int runBits;
        int count;
        int value;
        int run;
        bool wide;
    };

    class Transformer
    {
    public:
        bool frustumTestBounds(SIMDRegister mn, SIMDRegister mx) const;

        uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
        Vector4 worldToClip[4];
        uint64_t unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
        uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8;
        uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
        uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
        uint64_t unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8;
        uint64_t unk1c0, unk1c8, unk1d0, unk1d8;
        Vector4 planes[22];
        Vector4 planeMasks[22];
        Vector3 cameraPos;
        int activePlaneCount;
        uint64_t unk4b0, unk4b8, unk4c0, unk4c8;
        uint32_t unk4d0;
        int activePlanes[22];
        uint32_t unk52c;
        Vector4 boundsMin;
        Vector4 boundsMax;
        uint64_t unk550, unk558, unk560, unk568;
        SIMDRegister32 viewport;
    };

    // Q14: helper of our own; sets one bit of an object bit array
    inline void setBit(unsigned int* bits, intptr_t word, unsigned int mask) { bits[word] |= mask; }

    class ImpObjectDistanceParams
    {
    public:
        uint64_t unk00;
        UserList<int>* objects;
        UserList<int>* cells;
        unsigned int* objectBits;
        unsigned int* objectBits2;
        unsigned int* cellBits;
        uint64_t unk30, unk38, unk40;
        UserList<float> distances;
        UserList<float> sizes;
    };

    // Q14: name of our own; hands out the portals of a cell, the tile's own list first and then the second list
    class PortalIterator
    {
    public:
        int remaining() const { return m_count + m_stream.count; }

        const Portal& next()
        {
            if (m_count == 0)
            {
                m_secondary = true;
                const Portal* cursor = (const Portal*)m_stream.getPtr();
                int cnt;
                if (cursor)
                    cnt = m_stream.count;
                else
                    cnt = 0;
                m_count = cnt;
                m_ptr = cursor;
                _mm_prefetch((const char*)cursor, _MM_HINT_T0);
                m_stream = DataArray();
            }
            m_count--;
            const Portal& portal = *m_ptr++;
            _mm_prefetch((const char*)m_ptr, _MM_HINT_T0);
            return portal;
        }

        const ImpTile* m_tile;
        const Portal* m_ptr;
        int m_count;
        DataArray m_stream;
        bool m_secondary;
    };

    class CellGraphTraversal
    {
    public:
        CellGraphTraversal(QueryContext* query, const Vector3& origin, unsigned int* visited);

        void prefetchNode(const PortalNode& node);
        bool enterNode(const PortalNode& node);
        void cellBounds(Vector3& mn, Vector3& mx, const CellRecord& record) const
        {
            AABB aabb;
            aabb.mn = m_mapped.tile->bounds.mn;
            aabb.mx = m_mapped.tile->bounds.mx;
            record.bounds.unpack(aabb, mn, mx);
        }

        QueryContext* m_query;
        Vector3 m_origin;
        AABB m_bounds;
        SIMDRegister m_tileMin;
        SIMDRegister m_tileMax;
        SIMDRegister m_splat[6];
        ArrayMapper m_tileStarts;
        ArrayMapper m_cells;
        ArrayMapper m_extCells;
        PortalIterator m_portals;
        ObjectRunReader m_reader;
        unsigned int* m_visited;
        int m_currentTile;
        MappedTile m_mapped;
        uint64_t unk208;
        int m_cellCoord[3];
        int m_nodeCount;
        float m_expand;
    };

    class PortalRayTracer
    {
    private:
        void trace();

        bool intersectAABB(Vector3 mn, Vector3 mx, float& tNear, float& tFar, const Vector3& dir);

        QueryContext* m_query;
        Vector3 m_origin;
        uint32_t unk14;
        Transformer* m_transformer;
        uint64_t unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
        unsigned int* m_visited;
        ImpObjectDistanceParams* m_results;
        uint64_t unk70, unk78, unk80, unk88, unk90, unk98, unka0, unka8;
        uint64_t unkb0, unkb8, unkc0, unkc8;
        Vector3 m_inflate;
        uint32_t unkdc;
        Vector3 m_dir;
        Vector3 m_invDir;
        float m_coneSlope;
        float m_maxDistance;
        uint64_t unk100, unk108;
        SIMDRegister m_weights;
        float m_threshold;
        struct StackEntry
        {
            float dist;
            PortalNode node;
        } m_stack[256];
        int m_stackSize;
        ArrayMapper m_objectBounds;
        ArrayMapper m_objectDistances;
    };

    inline unsigned int extractNarrow(const unsigned int* data, int position, int bits)
    {
        unsigned int word = position >> 5;
        unsigned int shift = position & 31;
        unsigned int lo = data[word] >> shift;
        unsigned int hi = data[word + 1] << (32 - shift);
        hi &= ~((1u << (31 - shift)) - 1);
        unsigned int mask = (1u << bits) - 1;
        return (hi | lo) & mask;
    }

    inline unsigned int extractWide(const unsigned int* data, int position)
    {
        unsigned int word = position >> 5;
        int shift = position & 31;
        unsigned int lo = data[word] >> shift;
        int up = 32 - shift;
        unsigned int hi = (data[word + 1] << up) & ~((1u << up) - 1);
        hi &= (unsigned int)((-shift) >> 31);
        return hi | lo;
    }

    // Q14: helper of our own; takes b where the mask is set and a elsewhere
    inline SIMDRegister select(SIMDRegister a, SIMDRegister b, SIMDRegister mask)
    {
        return _mm_or_ps(_mm_andnot_ps(mask, a), _mm_and_ps(b, mask));
    }

    // Q14: helper of our own; keeps the projected coordinate of the corners inside the view and gives the others the limit
    inline SIMDRegister insideOr(SIMDRegister limit, SIMDRegister projected, const SIMDRegister& inside)
    {
        SIMDRegister kept = _mm_and_ps(inside, projected);
        return _mm_or_ps(kept, _mm_andnot_ps(inside, limit));
    }

    inline SIMDRegister minLanes(const SIMDRegister& a, const SIMDRegister& b) { return _mm_min_ps(a, b); }
    inline SIMDRegister maxLanes(const SIMDRegister& a, const SIMDRegister& b) { return _mm_max_ps(a, b); }

    // Smallest lane of a and smallest lane of b, in the two low lanes; the game keeps a copy of it at 0x142906d40
    inline SIMDRegister horizontalMin(const SIMDRegister& a, const SIMDRegister& b)
    {
        SIMDRegister lo = _mm_unpacklo_ps(a, b);
        SIMDRegister hi = _mm_unpackhi_ps(a, b);
        SIMDRegister m = _mm_min_ps(lo, hi);
        return _mm_min_ps(m, _mm_movehl_ps(m, m));
    }

    // The same for the largest lanes; the game keeps a copy of it at 0x142906d20
    inline SIMDRegister horizontalMax(const SIMDRegister& a, const SIMDRegister& b)
    {
        SIMDRegister lo = _mm_unpacklo_ps(a, b);
        SIMDRegister hi = _mm_unpackhi_ps(a, b);
        SIMDRegister m = _mm_max_ps(lo, hi);
        return _mm_max_ps(m, _mm_movehl_ps(m, m));
    }

    // Q14: helper of our own; lanes equal to zero are replaced by one before the reciprocal, parameters by reference
    inline SIMDRegister safeReciprocal(const SIMDRegister& v, const SIMDRegister& zero)
    {
        SIMDRegister mask = _mm_cmpeq_ps(zero, v);
        return _mm_rcp_ps(_mm_or_ps(_mm_andnot_ps(mask, v), _mm_and_ps(_mm_set1_ps(1.0f), mask)));
    }

    // Q14: squared distance from a point to a box, the last lane added after it is spread over the vector
    inline SIMDRegister boxDistanceSq(SIMDRegister lo, SIMDRegister hi, SIMDRegister p)
    {
        SIMDRegister d = _mm_and_ps(_mm_sub_ps(_mm_min_ps(hi, _mm_max_ps(lo, p)), p), _mm_castsi128_ps(_mm_load_si128(&xmm_00000000ffffffffffffffffffffffff)));
        d = _mm_mul_ps(d, d);
        SIMDRegister sum = _mm_add_ps(_mm_shuffle_ps(d, d, 0x00), _mm_shuffle_ps(d, d, 0x55));
        sum = _mm_add_ps(sum, _mm_shuffle_ps(d, d, 0xaa));
        d = _mm_shuffle_ps(d, d, 0xff);
        return _mm_add_ps(sum, d);
    }

    // Q14: helper of our own; masked offset from a point to its nearest point in a box, returned through a parameter
    inline void boxDelta(SIMDRegister lo, SIMDRegister hi, SIMDRegister p, SIMDRegister& delta)
    {
        SIMDRegister c = _mm_min_ps(hi, _mm_max_ps(lo, p));
        SIMDRegister xyz = _mm_castsi128_ps(_mm_load_si128(&xmm_00000000ffffffffffffffffffffffff));
        delta = _mm_sub_ps(c, p);
        delta = _mm_and_ps(xyz, delta);
    }

    // Q14: helper of our own; sum of the four squared lanes
    inline SIMDRegister lengthSq(SIMDRegister d)
    {
        // Q14: the square and the last lane have their own names
        SIMDRegister sq = _mm_mul_ps(d, d);
        SIMDRegister sum = _mm_add_ps(_mm_shuffle_ps(sq, sq, 0x00), _mm_shuffle_ps(sq, sq, 0x55));
        sum = _mm_add_ps(sum, _mm_shuffle_ps(sq, sq, 0xaa));
        SIMDRegister last = _mm_shuffle_ps(sq, sq, 0xff);
        return _mm_add_ps(last, sum);
    }

    // Q14: names of our own; smaller and larger of two values, returned by reference
    template <class T> inline const T& umbraMin(const T& a, const T& b) { return (a <= b) ? a : b; }
    template <class T> inline const T& umbraMax(const T& a, const T& b) { return (a >= b) ? a : b; }

    inline Vector3 operator-(const Vector3& a, const Vector3& b) { return Vector3(a.x - b.x, a.y - b.y, a.z - b.z); }
    inline Vector3 operator*(const Vector3& a, const Vector3& b) { return Vector3(a.x * b.x, a.y * b.y, a.z * b.z); }
    inline Vector3& operator+=(Vector3& a, const Vector3& b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }
    inline Vector3& operator-=(Vector3& a, const Vector3& b) { a.x -= b.x; a.y -= b.y; a.z -= b.z; return a; }
    inline Vector3 umbraMin(const Vector3& a, const Vector3& b) { return Vector3(umbraMin(a.x, b.x), umbraMin(a.y, b.y), umbraMin(a.z, b.z)); }
    inline Vector3 umbraMax(const Vector3& a, const Vector3& b) { return Vector3(umbraMax(a.x, b.x), umbraMax(a.y, b.y), umbraMax(a.z, b.z)); }

    // Clips the view ray against a box that is widened with its distance from the camera; the near limit only grows.
    // Defined ahead of its caller, as in the same unit
    // @f4-second-body 0x142908100
    bool PortalRayTracer::intersectAABB(Vector3 mn, Vector3 mx, float& tNear, float& tFar, const Vector3& dir)
    {
        // the box corner the ray leaves last
        Vector3 corner;
        corner.x = (dir.x < 0.0f) ? mn.x : mx.x;
        corner.y = (dir.y < 0.0f) ? mn.y : mx.y;
        corner.z = (dir.z < 0.0f) ? mn.z : mx.z;

        Vector3 camera = m_transformer->cameraPos;
        Vector3 delta = corner - camera;
        Vector3 along = delta * dir;
        float width = umbraMax((along.x + along.y + along.z) * m_coneSlope, 0.0f);
        Vector3 pad(m_inflate.x * width, m_inflate.y * width, m_inflate.z * width);
        mn -= pad;
        mx += pad;

        Vector3 t0;
        Vector3 t1;
        t0 = Vector3((mn.x - camera.x) * m_invDir.x, (mn.y - camera.y) * m_invDir.y, (mn.z - camera.z) * m_invDir.z);
        t1 = Vector3((mx.x - camera.x) * m_invDir.x, (mx.y - camera.y) * m_invDir.y, (mx.z - camera.z) * m_invDir.z);
        Vector3 enter = umbraMin(t0, t1);
        Vector3 leave = umbraMax(t0, t1);

        float first = tNear;
        float last = 3.4028234663852886e+38f;
        first = umbraMax(first, enter.x);
        last = umbraMin(last, leave.x);
        first = umbraMax(first, enter.y);
        last = umbraMin(last, leave.y);
        first = umbraMax(first, enter.z);
        last = umbraMin(last, leave.z);
        tNear = first;
        tFar = last;
        return last >= first;
    }

    // Q14: helper of our own; signed distance of the box corner facing a plane, that is a four-lane dot product
    inline SIMDRegister cornerDistance(const Transformer& t, int plane, SIMDRegister mn, SIMDRegister mx)
    {
        SIMDRegister mask = _mm_load_ps(&t.planeMasks[plane].x);
        SIMDRegister corner = _mm_or_ps(_mm_and_ps(mask, mx), _mm_andnot_ps(mask, mn));
        corner = _mm_mul_ps(corner, _mm_load_ps(&t.planes[plane].x));
        SIMDRegister sum = _mm_add_ps(_mm_shuffle_ps(corner, corner, 0x00), _mm_shuffle_ps(corner, corner, 0x55));
        sum = _mm_add_ps(sum, _mm_shuffle_ps(corner, corner, 0xaa));
        return _mm_add_ps(sum, _mm_shuffle_ps(corner, corner, 0xff));
    }

    // Q14: same-unit frustum test of a box against the active planes, four at a time; it follows the game's logic and is not
    // byte exact at its own address. Defined ahead of its caller, which relies on the test writing no memory
    bool Transformer::frustumTestBounds(SIMDRegister boxMin, SIMDRegister boxMax) const
    {
        int count = activePlaneCount;
        const int* active = activePlanes;
        SIMDRegister mx = boxMax;
        SIMDRegister mn = boxMin;
        if (count == 0)
            return true;

        SIMDRegister zero = _mm_setzero_ps();
        SIMDRegister outside = _mm_or_ps(_mm_cmpgt_ps(mn, _mm_load_ps(&boundsMax.x)), _mm_cmplt_ps(mx, _mm_load_ps(&boundsMin.x)));
        SIMDRegister nearest = zero;
        while (count >= 4)
        {
            int i0 = active[0];
            int i1 = active[1];
            int i2 = active[2];
            int i3 = active[3];
            active += 4;
            SIMDRegister d0 = cornerDistance(*this, i0, mn, mx);
            SIMDRegister d1 = cornerDistance(*this, i1, mn, mx);
            SIMDRegister d2 = cornerDistance(*this, i2, mn, mx);
            SIMDRegister d3 = cornerDistance(*this, i3, mn, mx);
            nearest = _mm_min_ps(nearest, _mm_min_ps(_mm_min_ps(d0, d1), _mm_min_ps(d2, d3)));
            count -= 4;
        }

        int plane;
        switch (count)
        {
        case 3:
            plane = *active++;
            nearest = _mm_min_ps(nearest, cornerDistance(*this, plane, mn, mx));
        case 2:
            plane = *active++;
            nearest = _mm_min_ps(nearest, cornerDistance(*this, plane, mn, mx));
        case 1:
            plane = *active++;
            nearest = _mm_min_ps(nearest, cornerDistance(*this, plane, mn, mx));
        }
        if (_mm_movemask_ps(_mm_or_ps(_mm_cmplt_ps(nearest, zero), outside)))
            return false;
        return true;
    }

    void PortalRayTracer::trace()
    {
        CellGraphTraversal traversal(m_query, m_origin, m_visited);
        Vector4SIMD origin(m_origin, 1.0f);

        while (m_stackSize != 0)
        {
            --m_stackSize;
            StackEntry entry = m_stack[m_stackSize];
            float entryDist = entry.dist;

            traversal.prefetchNode(entry.node);
            if (!traversal.enterNode(entry.node))
                continue;

            if (m_results->cells)
            {
                const ImpTile* tile = traversal.m_mapped.tile;
                int cellIndex;
                if ((tile->cellInfo >> 16) == 0)
                    cellIndex = -1;
                else
                {
                    const CellRecord* records = tile->getCellRecords();
                    CellRecord record = records[entry.node.cell];
                    cellIndex = record.index;
                }
                unsigned int* bits = m_results->cellBits;
                unsigned int* word = &bits[cellIndex >> 5];
                unsigned int mask = 1u << (cellIndex & 31);
                unsigned int old = *word;
                *word = old | mask;
                if ((old & mask) == 0)
                    m_results->cells->append(cellIndex);
            }

            if (m_results->objects || m_results->objectBits2)
            {
                ObjectRunReader& reader = traversal.m_reader;
                while (reader.count != 0)
                {
                    if (reader.run == 0)
                    {
                        int position = reader.pos;
                        if (!reader.wide)
                        {
                            int bits = reader.runBits + reader.valueBits;
                            unsigned int packed = extractNarrow(reader.data, position, bits);
                            reader.pos = bits + position;
                            reader.remaining -= bits;
                            reader.value = packed & ((1u << reader.valueBits) - 1);
                            reader.run = packed >> reader.valueBits;
                        }
                        else
                        {
                            int bits = reader.valueBits;
                            unsigned int value;
                            if (bits < 32)
                                value = extractNarrow(reader.data, position, bits);
                            else
                                value = extractWide(reader.data, position);
                            reader.pos = bits + position;
                            reader.remaining -= bits;
                            reader.value = value;

                            position = reader.pos;
                            bits = reader.runBits;
                            unsigned int run;
                            if (bits < 32)
                                run = extractNarrow(reader.data, position, bits);
                            else
                                run = extractWide(reader.data, position);
                            reader.pos = bits + position;
                            reader.remaining -= bits;
                            reader.run = run;
                        }
                    }
                    reader.count--;
                    reader.run--;
                    int object = traversal.m_mapped.mapObject(reader.value++);
                    // Q14: the results are read before the word and the mask of the bit
                    const ImpObjectDistanceParams* results = m_results;
                    intptr_t word = object >> 5;
                    unsigned int mask = 1u << (object & 31);
                    if (results->objectBits[word] & mask)
                        continue;

                    float tNear = 0.0f;
                    AABB bounds;
                    bounds = *(const AABB*)m_objectBounds.getPtr(object);
                    ObjectDistanceBounds limits;
                    _mm_store_ps(&limits.lo.x, _mm_set1_ps(0.0f));
                    _mm_store_ps(&limits.hi.x, _mm_setr_ps(0.0f, 0.0f, 0.0f, 3.4028234663852886e+38f));
                    if (m_objectDistances.data)
                    {
                        _mm_store_ps(&limits.lo.x, _mm_load_ps(&((const ObjectDistanceBounds*)m_objectDistances.getPtr(object))->lo.x));
                        _mm_store_ps(&limits.hi.x, _mm_load_ps(&((const ObjectDistanceBounds*)m_objectDistances.getPtr(object))->hi.x));
                    }

                    // the clipped pixel rectangle: an output of the projection below that this query stores and does not read
                    SIMDRegister32 rect;
                    Vector4 boxMin(bounds.mn, 1.0f);
                    float area;
                    Vector4 boxMax(bounds.mx, 1.0f);
                    {
                        const Transformer* t = m_transformer;
                        SIMDRegister a = _mm_loadu_ps(&boxMin.x);
                        SIMDRegister d = _mm_sub_ps(_mm_loadu_ps(&boxMax.x), a);
                        // Q14: the statement order of this block is chosen: edges, first corner, then the other corners
                        SIMDRegister ex = _mm_mul_ps(_mm_shuffle_ps(d, d, 0x00), _mm_load_ps(&t->worldToClip[0].x));
                        SIMDRegister ey = _mm_mul_ps(_mm_shuffle_ps(d, d, 0x55), _mm_load_ps(&t->worldToClip[1].x));
                        SIMDRegister ez = _mm_mul_ps(_mm_shuffle_ps(d, d, 0xaa), _mm_load_ps(&t->worldToClip[2].x));
                        SIMDRegister p0 = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(a, a, 0x00), _mm_load_ps(&t->worldToClip[0].x)), _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(a, a, 0x55), _mm_load_ps(&t->worldToClip[1].x)), _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(a, a, 0xaa), _mm_load_ps(&t->worldToClip[2].x)), _mm_load_ps(&t->worldToClip[3].x))));
                        SIMDRegister p1 = _mm_add_ps(p0, ex);
                        SIMDRegister p2 = _mm_add_ps(ey, p1);
                        SIMDRegister p3 = _mm_add_ps(p0, ey);
                        SIMDRegister t0 = _mm_unpacklo_ps(p0, p2);
                        SIMDRegister t1 = _mm_unpacklo_ps(p1, p3);
                        SIMDRegister t2 = _mm_unpackhi_ps(p0, p2);
                        SIMDRegister t3 = _mm_unpackhi_ps(p1, p3);
                        SIMDRegister x0 = _mm_unpacklo_ps(t0, t1);
                        SIMDRegister y0 = _mm_unpackhi_ps(t0, t1);
                        SIMDRegister w0 = _mm_unpackhi_ps(t2, t3);
                        const SIMDRegister32 clip = t->viewport;
                        SIMDRegister x1 = _mm_add_ps(_mm_shuffle_ps(ez, ez, 0x00), x0);
                        SIMDRegister y1 = _mm_add_ps(_mm_shuffle_ps(ez, ez, 0x55), y0);
                        SIMDRegister w1 = _mm_add_ps(_mm_shuffle_ps(ez, ez, 0xff), w0);
                        SIMDRegister zero = _mm_setzero_ps();
                        SIMDRegister r0 = safeReciprocal(w0, zero);
                        SIMDRegister r1 = safeReciprocal(w1, zero);
                        SIMDRegister px0 = _mm_mul_ps(x0, r0);
                        SIMDRegister py0 = _mm_mul_ps(y0, r0);
                        SIMDRegister px1 = _mm_mul_ps(r1, x1);
                        SIMDRegister py1 = _mm_mul_ps(r1, y1);
                        SIMDRegister mn;
                        SIMDRegister mx;
                        if (_mm_movemask_ps(_mm_cmplt_ps(_mm_min_ps(w0, w1), zero)))
                        {
                            SIMDRegister posOne = _mm_set1_ps(1.0f);
                            SIMDRegister signMask = _mm_castsi128_ps(_mm_set1_epi32(0x80000000));
                            SIMDRegister nw0 = _mm_xor_ps(signMask, w0);
                            SIMDRegister x0lo = _mm_cmplt_ps(nw0, x0);
                            SIMDRegister x0hi = _mm_cmplt_ps(x0, w0);
                            SIMDRegister y0lo = _mm_cmplt_ps(nw0, y0);
                            SIMDRegister y0hi = _mm_cmplt_ps(y0, w0);
                            SIMDRegister nw1 = _mm_xor_ps(signMask, w1);
                            SIMDRegister x1lo = _mm_cmplt_ps(nw1, x1);
                            SIMDRegister x1hi = _mm_cmplt_ps(x1, w1);
                            SIMDRegister y1lo = _mm_cmplt_ps(nw1, y1);
                            SIMDRegister y1hi = _mm_cmplt_ps(y1, w1);
                            // Q14: a corner is inside when it is within both limits; one compare of each pair is written out again
                            SIMDRegister x0in = _mm_and_ps(_mm_cmplt_ps(nw0, x0), x0hi);
                            SIMDRegister y0in = _mm_and_ps(y0lo, _mm_cmplt_ps(y0, w0));
                            SIMDRegister x1in = _mm_and_ps(x1lo, _mm_cmplt_ps(x1, w1));
                            SIMDRegister y1in = _mm_and_ps(y1lo, _mm_cmplt_ps(y1, w1));
                            // Q14: the first blend is written in steps, and minus one is named right after its first step
                            SIMDRegister keptX1 = _mm_and_ps(x1lo, insideOr(posOne, px1, x1in));
                            SIMDRegister minusOne = _mm_set1_ps(-1.0f);
                            SIMDRegister leftX1 = _mm_andnot_ps(x1lo, minusOne);
                            SIMDRegister lowX1 = _mm_or_ps(leftX1, keptX1);
                            SIMDRegister minX = minLanes(select(minusOne, insideOr(posOne, px0, x0in), x0lo), lowX1);
                            SIMDRegister maxX = maxLanes(select(posOne, insideOr(minusOne, px0, x0in), x0hi), select(posOne, insideOr(minusOne, px1, x1in), x1hi));
                            SIMDRegister minY = minLanes(select(minusOne, insideOr(posOne, py0, y0in), y0lo), select(minusOne, insideOr(posOne, py1, y1in), y1lo));
                            SIMDRegister maxY = maxLanes(select(posOne, insideOr(minusOne, py0, y0in), y0hi), select(posOne, insideOr(minusOne, py1, y1in), y1hi));
                            mn = horizontalMin(minX, minY);
                            mx = horizontalMax(maxX, maxY);
                        }
                        else
                        {
                            mn = horizontalMin(_mm_min_ps(px0, px1), _mm_min_ps(py0, py1));
                            mx = horizontalMax(_mm_max_ps(px0, px1), _mm_max_ps(py0, py1));
                        }
                        SIMDRegister screen = _mm_movelh_ps(mn, mx);
                        SIMDRegister clamped = _mm_min_ps(screen, _mm_set1_ps(1.0f));
                        clamped = _mm_max_ps(clamped, _mm_set1_ps(-1.0f));
                        SIMDRegister size = _mm_sub_ps(_mm_movehl_ps(clamped, clamped), clamped);
                        size = _mm_mul_ps(size, _mm_shuffle_ps(size, size, 0x55));
                        _mm_store_ss(&area, size);
                        SIMDRegister scaled = _mm_set1_ps(32.0f);
                        scaled = _mm_mul_ps(screen, scaled);
                        area *= 0.25f;
                        scaled = _mm_add_ps(scaled, _mm_setr_ps(32.0f, 32.0f, 32.999996185302734f, 32.999996185302734f));
                        SIMDRegister32 pixels = _mm_cvttps_epi32(scaled);
                        SIMDRegister32 gt = _mm_cmpgt_epi32(pixels, clip);
                        SIMDRegister32 hi = _mm_or_si128(_mm_andnot_si128(gt, clip), _mm_and_si128(gt, pixels));
                        SIMDRegister32 lo = _mm_or_si128(_mm_andnot_si128(gt, pixels), _mm_and_si128(gt, clip));
                        // Q14: the low-lane mask is spelled in two ways, once for each half
                        _mm_store_si128(&rect, _mm_castps_si128(_mm_or_ps(_mm_andnot_ps(_mm_castsi128_ps(_mm_setr_epi32(-1, -1, 0, 0)), _mm_castsi128_ps(lo)), _mm_and_ps(_mm_castsi128_ps(_mm_set_epi32(0, 0, -1, -1)), _mm_castsi128_ps(hi)))));
                    }
                    if (!(area >= m_threshold))
                        continue;

                    float tFar;
                    if (!intersectAABB(bounds.mn, bounds.mx, tNear, tFar, m_dir))
                        continue;

                    SIMDRegister limitsLo = _mm_load_ps(&limits.lo.x);
                    SIMDRegister limitsHi = _mm_load_ps(&limits.hi.x);
                    SIMDRegister dist = boxDistanceSq(limitsLo, limitsHi, origin.simd);
                    dist = _mm_mul_ps(dist, m_weights);
                    if (_mm_movemask_ps(_mm_or_ps(_mm_cmple_ps(_mm_shuffle_ps(limitsHi, limitsHi, 0xff), dist),
                            _mm_cmplt_ps(dist, _mm_shuffle_ps(limitsLo, limitsLo, 0xff)))))
                        continue;

                    if (!m_transformer->frustumTestBounds(_mm_loadu_ps(&boxMin.x), _mm_loadu_ps(&boxMax.x)))
                        continue;

                    setBit(m_results->objectBits, word, mask);
                    if (m_results->objects)
                        m_results->objects->append(object);
                    if (m_results->objectBits2)
                        setBit(m_results->objectBits2, word, mask);
                    if (m_results->distances.items)
                    {
                        float distance;
                        SIMDRegister boxLo = _mm_loadu_ps(m_objectDistances.data ? &limits.lo.x : &bounds.mn.x);
                        SIMDRegister boxHi = _mm_loadu_ps(m_objectDistances.data ? &limits.hi.x : &bounds.mx.x);
                        SIMDRegister delta;
                        boxDelta(boxLo, boxHi, origin.simd, delta);
                        _mm_store_ss(&distance, lengthSq(delta));
                        m_results->distances.append(distance);
                    }
                    if (m_results->sizes.items)
                        m_results->sizes.append(area);
                }
            }

            {
                Vector3 mn;
                Vector3 mx;
                const CellRecord* records = traversal.m_mapped.tile->getCellRecords();
                CellRecord record = records[entry.node.cell];
                traversal.cellBounds(mn, mx, record);
                float tNear = 0.0f;
                float tFar = 0.0f;
                intersectAABB(mn, mx, tNear, tFar, m_dir);
                if (m_maxDistance < tFar)
                    m_maxDistance = tFar;
            }

            while (traversal.m_portals.remaining() != 0)
            {
                const Portal& portal = traversal.m_portals.next();

                bool gate = portal.isGate();
                if (!gate)
                {
                    int face = portal.getFace();
                    int side = face & 1;
                    int axis = (face >> 1) & 3;
                    int plane = portal.plane;
                    int coord = traversal.m_cellCoord[axis];
                    if (plane != coord && (plane < coord) != (side == 0))
                        continue;
                }
                if (portal.isDisabled())
                    continue;

                float t = entryDist;
                if (!gate)
                {
                    Vector3 boxMn;
                    Vector3 boxMx;
                    portal.getBounds(traversal.m_bounds.mn, traversal.m_bounds.mx, traversal.m_expand, boxMn, boxMx);
                    float tFar;
                    if (!intersectAABB(boxMn, boxMx, t, tFar, m_dir))
                        continue;
                }

                if (portal.isOutside())
                {
                    unsigned int faceMask = traversal.m_mapped.ext ? traversal.m_mapped.ext->faceMask : 0x3f;
                    if (faceMask & (1u << (portal.link >> 29)))
                        m_maxDistance = 1.0f;
                    continue;
                }

                PortalNode nextNode;
                if (!m_query->enterPortal(traversal.m_mapped, nextNode, portal, traversal.m_portals.m_secondary != 0, traversal.m_tileStarts, traversal.m_visited))
                    continue;
                if (m_stackSize >= 256)
                    continue;

                StackEntry& next = m_stack[m_stackSize++];
                next.node = nextNode;
                next.dist = t;
            }
        }
    }
}
}   // namespace ns_Umbra_PortalRayTracer_trace
