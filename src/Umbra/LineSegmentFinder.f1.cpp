// Functions of Umbra/LineSegmentFinder in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>

// @f4 0x14290a390
// src: PDB 1.10.155 ??$queryInternal@$00@LineSegmentFinder@Umbra@@AEAA_NAEBVVector3@1@0AEAVCell@1@1PEAV?$UserList@H@1@@Z
// Umbra occlusion runtime: walks the portal graph from the start cell along a line segment.
// Names from the PDB: LineSegmentFinder, queryInternal, QueryContext, ArrayMapper, MappedTile, Portal, Cell, CellLocation, DataArray,
// UserList, QueryState, ImpTome, ImpTile, AABB and the vectors, and the functions called. The other type names and all member names
// are our own; the layouts are stand-ins built from the uses here.

namespace Umbra
{
    typedef __m128 SIMDRegister;
    typedef __m128i SIMDRegister32;

    struct Vector3
    {
        Vector3() {}
        Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}

        Vector3 operator-(const Vector3& o) const
        {
            return Vector3(x - o.x, y - o.y, z - o.z);
        }

        float& operator[](int axis) { return (&x)[axis]; }

        float x;
        float y;
        float z;
    };

    // Q14: four floats, aligned: the original loads these values with aligned 16-byte moves
    struct __declspec(align(16)) Vector4
    {
        Vector4(const Vector3& v, float aw) : x(v.x), y(v.y), z(v.z), w(aw) {}
        Vector4(float ax, float ay, float az, float aw) : x(ax), y(ay), z(az), w(aw) {}

        float x, y, z, w;
    };

    struct AABB
    {
        Vector3 mn;
        Vector3 mx;
    };

    // Q14: the box of a gate portal is copied in 8-byte steps
    struct __declspec(align(8)) PortalBox
    {
        Vector3 mn;
        Vector3 mx;
    };

    struct CellLocation
    {
        int tile;
        int index;
    };

    class Cell : public CellLocation
    {
    public:
        bool valid() const;

        Cell& operator=(const CellLocation& loc)
        {
            CellLocation::operator=(loc);
            return *this;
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

    class Offset
    {
    public:
        Offset(unsigned int value = 0) : offset(value) {}
        operator unsigned int() const { return offset; }
        unsigned int offset;
    };

    class DataArray
    {
    public:
        DataArray() : base(0), offset(0), elementSize(0), count(0) {}
        DataArray(const void* b, Offset o, int e, int c) : base(b), offset(o), elementSize(e), count(c) {}

        const void* getPtr() const
        {
            if (offset == 0)
                return 0;
            return (const unsigned char*)base + offset;
        }

        // Q14: name of our own
        int getInt(int index) const { const int* p = (const int*)((const unsigned char*)base + offset); return p[index]; }

        const void* base;
        Offset offset;
        int elementSize;
        int count;
    };

    class Portal
    {
    public:
        int getTarget() const { return link & 0x3ffffff; }
        bool isDisabled() const { return ((link >> 26) & 1) != 0; }
        bool isGate() const { return ((link >> 27) & 1) != 0; }
        bool isBackFace() const { return ((link >> 28) & 1) != 0; }
        int getFace() const { return int(link >> 29); }

        unsigned int link;
        unsigned int plane;
        unsigned int first;
        unsigned int second;
    };

    struct PortalRange
    {
        PortalRange() : first(0), count(0) {}

        unsigned int first;
        int count;
    };

    struct CellRecord
    {
        PortalRange portals;
        PortalRange clusters;
        unsigned int unk10;
        unsigned int unk14;
        unsigned int bounds[3];
    };

    class ImpTome
    {
    public:
        DataArray getClusterBounds() const { return DataArray(this, clusterBounds, sizeof(AABB), clusterBoundsCount); }
        const int* getTileStarts() const { return (const int*)((const unsigned char*)this + tileStarts); }

        // Q14: the vertex table is described before the portal's index is read
        PortalBox getPortalBounds(const Portal& portal) const
        {
            DataArray table(this, vertices, sizeof(Vector3), 0);
            unsigned int at = portal.second >> 12;
            const Vector3* points = (const Vector3*)((const unsigned char*)table.base + table.offset);
            return *(const PortalBox*)&points[at];
        }

        uint32_t unk00, unk04, unk08, unk0c, unk10, unk14, unk18, unk1c;
        uint32_t unk20, unk24, unk28, unk2c, unk30, unk34, unk38, unk3c;
        int clusterBoundsCount;
        Offset clusterBounds;
        uint32_t unk48, unk4c, unk50;
        uint32_t clusterBits;
        Offset clusterData;
        int clusterCount;
        uint32_t unk60, unk64, unk68, unk6c;
        Offset vertices;
        uint32_t unk74, unk78, unk7c, unk80, unk84;
        Offset tileStarts;
    };

    struct ImpTile
    {
        DataArray getCells() const { return DataArray(this, cells, sizeof(CellRecord), cellCount); }
        const CellRecord* getCellRecords() const { return (const CellRecord*)((const unsigned char*)this + cells); }

        AABB bounds;
        uint32_t unk18, unk1c, unk20, unk24, unk28, unk2c;
        float expand;
        uint16_t cellCount;
        uint16_t unk36;
        Offset cells;
        Offset portals;
    };

    struct ExternalTile
    {
        uint32_t unk00, unk04;
        Offset clusterMap;
        Offset tileMap;
    };

    struct ExternalCells
    {
        uint32_t unk00, unk04;
        Offset cells;
        Offset portals;
    };

    class MappedTile
    {
    public:
        MappedTile() : index(-1), external(0), tome(0), base(0), tile(0), ext(0) {}

        DataArray getTileMap() const { return DataArray(base, external->tileMap, 4, 0); }
        DataArray getClusterMap() const { return DataArray(base, external->clusterMap, 4, 0); }

        // Q14: name of our own; an unmapped tile keeps its index
        int mapTile(int tileIndex) const
        {
            if (!external)
                return tileIndex;
            return getTileMap().getInt(tileIndex);
        }

        bool hasExternalCells() const { return ext && ext->cells; }

        DataArray getExternalCells() const
        {
            if (hasExternalCells())
                return DataArray(base, ext->cells, sizeof(PortalRange), tile->cellCount);
            return DataArray();
        }

        int index;
        uint32_t unk04;
        const ExternalTile* external;
        const ImpTome* tome;
        const void* base;
        int unk20;
        int unk24;
        uint64_t unk28;
        const ImpTile* tile;
        const ExternalCells* ext;
        uint64_t unk40;
    };

    struct QueryState
    {
        const ImpTome* tome;
    };

    struct MappingStack
    {
        uint32_t unk00;
        uint32_t depth;
    };

    // saves the depth of the mapping stack and puts it back at the end; named after its destructor
    struct Umbra_Tag_dtor
    {
        Umbra_Tag_dtor(MappingStack& mappingStack) : stack(&mappingStack)
        {
            // Q14: the old depth goes through its own name
            uint32_t previousDepth = mappingStack.depth++;
            depth = previousDepth;
        }

        ~Umbra_Tag_dtor();

        MappingStack* stack;
        uint32_t depth;
        uint32_t unk0c;
    };

    class QueryContext
    {
    public:
        void mapTile(MappedTile& tile, int index);
        bool isGateOpen(const MappedTile& tile, const Portal& portal);
        CellLocation findCell(const Vector3& point);

        QueryState* state;
        uint64_t workStorage;
        uint64_t unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
        MappingStack mappings;
    };

    class ArrayMapper
    {
    public:
        ArrayMapper(QueryContext* context, size_t elemSize, size_t capacity)
            : workStorage(&context->workStorage), mapping(context->mappings)
        {
            init(elemSize, capacity);
        }

        ~ArrayMapper();

        void set(const DataArray& array)
        {
            // Q14: the address is worked out first and stored last
            const void* mappedData = array.getPtr();
            size = array.count;
            data = mappedData;
        }

        const void* getPtr(int index) const
        {
            return (const unsigned char*)data + elementSize * index;
        }

        template <class T> T get(int index) const
        {
            return *(const T*)getPtr(index);
        }

        void init(size_t elemSize, size_t capacity);

        void* workStorage;
        const void* data;
        uint64_t unk10;
        Umbra_Tag_dtor mapping;
        int elementSize;
        uint32_t unk2c, unk30;
        int size;
    };

    // Q14: name of our own; hands out the portals of a cell, the tile's own list first and then the second list
    class PortalIterator
    {
    public:
        PortalIterator() : m_ptr(0), m_count(0), m_secondary(false) {}

        int remaining() const { return m_count + m_stream.count; }

        // an array without data hands out nothing, whatever its count says
        void setPortals(DataArray& portals)
        {
            const Portal* cursor = (const Portal*)portals.getPtr();
            if (!cursor)
                portals.count = 0;
            m_count = portals.count;
            m_ptr = cursor;
            _mm_prefetch((const char*)cursor, _MM_HINT_T0);
        }

        const Portal& next()
        {
            if (m_count == 0)
            {
                m_secondary = true;
                setPortals(m_stream);
                m_stream = DataArray();
            }
            m_count--;
            const Portal& portal = *m_ptr++;
            _mm_prefetch((const char*)m_ptr, _MM_HINT_T0);
            return portal;
        }

        uint64_t unk00;
        const Portal* m_ptr;
        int m_count;
        DataArray m_stream;
        bool m_secondary;
    };

    // Q14: name of our own; offset of a portal range inside a table
    inline Offset portalAt(Offset portals, unsigned int first) { return Offset(first * sizeof(Portal) + portals.offset); }

    // Q14: stand-in bit-stream helpers (below 32 bits and the full-word case)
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

    struct ClusterReader
    {
        // Q14: stand-in reads of the packed cluster stream
        unsigned int readNarrow(int bits)
        {
            unsigned int res = extractNarrow(data, pos, bits);
            pos += bits;
            remaining -= bits;
            return res;
        }

        unsigned int readBits(int bits)
        {
            unsigned int res;
            if (bits < 32)
                res = extractNarrow(data, pos, bits);
            else
                res = extractWide(data, pos);
            pos += bits;
            remaining -= bits;
            return res;
        }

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

    // Q14: stand-in sign bit of a float
    inline unsigned int signBit(float f)
    {
        union { float value; unsigned int bits; } u;
        u.value = f;
        return u.bits >> 31;
    }

    // Q14: name of our own; four floats loaded as one register
    inline SIMDRegister loadVector(const Vector4& v) { return _mm_load_ps(&v.x); }

    // Q14: stand-in bit-vector helpers
    inline bool testBit(const uint32_t* bits, int index)
    {
        return (bits[index >> 5] & (1u << (index & 31))) != 0;
    }

    inline void setBit(uint32_t* bits, int index)
    {
        bits[index >> 5] |= 1u << (index & 31);
    }

    inline void clearBit(uint32_t* bits, int index)
    {
        bits[index >> 5] &= ~(1u << (index & 31));
    }

    inline bool testAndSetBit(uint32_t* bits, int index)
    {
        intptr_t at = index >> 5;
        unsigned int mask = 1u << (index & 31);
        unsigned int old = bits[at];
        bits[at] = old | mask;
        return (old & mask) != 0;
    }

    class LineSegmentFinder
    {
    public:
        struct StackEntry
        {
            StackEntry() {}
            StackEntry(int t, int c, int g) : tile(t), cluster(c), global(g) {}

            int tile;
            int cluster;
            int global;
        };

    private:
        template <int N> bool queryInternal(const Vector3& start, const Vector3& end, Cell& startCell, Cell& endCell, UserList<int>* list);

        // Q14: segment against a box already in tile space: no overlap in the unit range
        bool rejectBox(SIMDRegister boxMin, SIMDRegister boxMax) const
        {
            boxMin = _mm_sub_ps(boxMin, m_localStart);
            boxMin = _mm_mul_ps(boxMin, m_invDir);
            boxMax = _mm_sub_ps(boxMax, m_localStart);
            boxMax = _mm_mul_ps(boxMax, m_invDir);
            SIMDRegister tmin = _mm_min_ps(boxMin, boxMax);
            SIMDRegister tmax = _mm_max_ps(boxMin, boxMax);
            SIMDRegister enter = _mm_shuffle_ps(tmin, tmin, 0x00);
            enter = _mm_max_ps(enter, _mm_shuffle_ps(tmin, tmin, 0x55));
            enter = _mm_max_ps(enter, _mm_shuffle_ps(tmin, tmin, 0xaa));
            SIMDRegister beyondEnd = _mm_cmplt_ps(_mm_set1_ps(1.0f), tmin);
            SIMDRegister empty = _mm_cmplt_ps(tmax, enter);
            SIMDRegister behind = _mm_cmplt_ps(tmax, _mm_setzero_ps());
            SIMDRegister out = _mm_or_ps(behind, beyondEnd);
            out = _mm_or_ps(out, empty);
            return (_mm_movemask_ps(out) & 7) != 0;
        }

        // Q14: world point into the current tile's quantized space
        SIMDRegister toTile(const Vector4& v) const
        {
            return _mm_mul_ps(_mm_sub_ps(loadVector(v), m_tileMin), m_scale);
        }

        QueryContext* m_query;
        StackEntry m_stack[256];
        unsigned int m_stackBottom;
        unsigned int m_stackTop;
        int m_visited[256];
        unsigned int m_visitedHead;
        unsigned int m_visitedTail;
        float m_expand;
        Vector3 m_start;
        Vector3 m_end;
        uint32_t unk1034;
        uint32_t* m_clusterBits;
        uint32_t* m_cellBits;
        ArrayMapper m_cells;
        ArrayMapper m_extCells;
        ClusterReader m_reader;
        ArrayMapper m_tileStarts;
        uint64_t unk1118;
        SIMDRegister m_startV;
        SIMDRegister m_endV;
        SIMDRegister m_localStart;
        SIMDRegister m_localEnd;
        SIMDRegister m_tileMin;
        SIMDRegister m_tileMax;
        SIMDRegister m_scale;
        SIMDRegister m_expandV;
        SIMDRegister m_invDir;
    };

    template <> bool LineSegmentFinder::queryInternal<1>(const Vector3& start, const Vector3& end, Cell& startCell, Cell& endCell, UserList<int>* list)
    {
        ArrayMapper clusterBounds(m_query, sizeof(AABB), 512);

        m_start = start;
        m_end = end;
        Vector3 dir = m_end - m_start;
        // Q14: the top of the 16-bit range; made here, before the two end points
        SIMDRegister quantize = _mm_set1_ps(65535.0f);
        m_startV = loadVector(Vector4(m_start, 1.0f));
        m_endV = loadVector(Vector4(m_end, 1.0f));
        unsigned int faceMask = 0;
        for (int face = 0; face < 6; face++)
        {
            // Q14: the side and the sign have their own names; the last face is then not simplified, as in the original
            unsigned int side = face & 1;
            unsigned int sign = signBit(dir[face >> 1]);
            faceMask |= (sign ^ side) << face;
        }

        const ImpTome* rootTome = m_query->state->tome;
        // Q14: every step has its own name, in the order of the original
        int firstTile = startCell.tile;
        const int* starts = rootTome->getTileStarts();
        int tileStart = starts[firstTile];
        int firstCluster = startCell.index;
        int firstGlobal = tileStart + firstCluster;
        m_visitedHead = 0;
        m_visitedTail = 0;
        m_stackBottom = 0;
        m_stackTop = 0;
        m_stack[m_stackTop++] = StackEntry(firstTile, firstCluster, firstGlobal);

        // Q14: the tome is read again instead of using rootTome, as in the original
        if (list)
            clusterBounds.set(m_query->state->tome->getClusterBounds());

        int currentTile = -1;
        MappedTile mapped;
        const ImpTile* tile = 0;
        PortalRange extRange;
        PortalIterator portals;
        // Q14: the lanes are cleared one by one
        SIMDRegister32 faceLo;
        faceLo.m128i_i32[0] = 0;
        faceLo.m128i_i32[1] = 0;
        faceLo.m128i_i32[2] = 0;
        faceLo.m128i_i32[3] = 0;
        SIMDRegister32 faceHi;
        faceHi.m128i_i32[0] = 0;
        faceHi.m128i_i32[1] = 0;
        faceHi.m128i_i32[2] = 0;
        faceHi.m128i_i32[3] = 0;
        SIMDRegister zero = _mm_setzero_ps();
        SIMDRegister boxMin = zero;
        SIMDRegister boxMax = zero;
        bool found = false;

        while (m_stackTop != m_stackBottom)
        {
            unsigned int top = (m_stackTop - 1) & 0xff;
            m_stackTop = top;
            StackEntry entry = m_stack[top];

            if (entry.tile != currentTile)
            {
                m_query->mapTile(mapped, entry.tile);
                tile = mapped.tile;
                m_cells.set(tile->getCells());
                m_extCells.set(mapped.getExternalCells());
                // Q14: both corners are copied before the first is used, and each vector has a local besides its member
                Vector3 bmin = tile->bounds.mn;
                Vector3 bmax = tile->bounds.mx;
                SIMDRegister tileMin = loadVector(Vector4(bmin, 1.0f));
                m_tileMin = tileMin;
                SIMDRegister tileMax = loadVector(Vector4(bmax, 1.0f));
                m_tileMax = tileMax;
                m_expand = tile->expand;
                m_expandV = loadVector(Vector4(m_expand, m_expand, m_expand, 0.0f));
                // Q14: in this block some sub-expressions (the span, the scale, the two zero tests) are written out again
                // instead of using their names, and the vector of ones has two names (unit and one)
                SIMDRegister span = _mm_sub_ps(tileMax, tileMin);
                SIMDRegister noSpan = _mm_cmpeq_ps(span, zero);
                const SIMDRegister unit = _mm_set1_ps(1.0f);
                SIMDRegister r = _mm_rcp_ps(_mm_or_ps(_mm_andnot_ps(noSpan, span), _mm_and_ps(_mm_cmpeq_ps(span, zero), unit)));
                SIMDRegister inverse = _mm_sub_ps(_mm_add_ps(r, r), _mm_mul_ps(_mm_mul_ps(_mm_sub_ps(tileMax, tileMin), r), r));
                m_scale = _mm_mul_ps(inverse, quantize);
                m_localStart = _mm_mul_ps(_mm_mul_ps(inverse, quantize), _mm_sub_ps(m_startV, tileMin));
                m_localEnd = _mm_mul_ps(_mm_mul_ps(inverse, quantize), _mm_sub_ps(m_endV, tileMin));
                SIMDRegister delta = _mm_sub_ps(m_localEnd, m_localStart);
                SIMDRegister isZero = _mm_cmpeq_ps(delta, zero);
                const SIMDRegister one = _mm_set1_ps(1.0f);
                SIMDRegister direction = _mm_or_ps(_mm_andnot_ps(_mm_cmpeq_ps(delta, zero), delta), _mm_and_ps(one, isZero));
                SIMDRegister stillZero = _mm_cmpeq_ps(direction, zero);
                r = _mm_rcp_ps(_mm_or_ps(_mm_andnot_ps(stillZero, direction), _mm_and_ps(stillZero, one)));
                m_invDir = _mm_sub_ps(_mm_add_ps(r, r), _mm_mul_ps(_mm_mul_ps(direction, r), r));
                currentTile = entry.tile;
            }

            _mm_prefetch((const char*)m_cells.getPtr(entry.cluster), _MM_HINT_T0);
            setBit(m_cellBits, entry.global);
            m_visited[m_visitedTail] = entry.global;
            m_visitedTail = (m_visitedTail + 1) & 0xff;
            if (m_visitedTail == m_visitedHead)
            {
                clearBit(m_cellBits, m_visited[m_visitedTail]);
                m_visitedHead = (m_visitedHead + 1) & 0xff;
            }

            CellRecord record = m_cells.get<CellRecord>(entry.cluster);
            if (mapped.hasExternalCells())
                extRange = m_extCells.get<PortalRange>(entry.cluster);

            portals.m_stream.count = 0;
            portals.m_secondary = false;
            if (mapped.hasExternalCells())
            {
                // Q14: the kept range is read through a reference, not by its own name
                const PortalRange& range = extRange;
                portals.m_stream = DataArray(mapped.base, portalAt(mapped.ext->portals, range.first), sizeof(Portal), range.count);
            }

            // Q14: the tile is taken from the mapping again, not from its local
            DataArray ownPortals(mapped.tile, portalAt(mapped.tile->portals, record.portals.first), sizeof(Portal), record.portals.count);
            portals.setPortals(ownPortals);

            if (list)
            {
                const ImpTome* tome = mapped.tome;
                int clusterCount = record.clusters.count;
                int runBits = (tome->clusterBits >> 5) & 31;
                int valueBits = tome->clusterBits & 31;
                // Q14: total bit count computed from the tome's packed widths, not from the summed width below
                int words = (int)((((tome->clusterBits & 31) + ((tome->clusterBits >> 5) & 31)) * tome->clusterCount + 31) >> 5);
                int startBit = (valueBits + runBits) * record.clusters.first;
                int size = words * 32 - startBit;
                if (size)
                {
                    m_reader.data = (const unsigned int*)((const unsigned char*)tome + tome->clusterData);
                    m_reader.remaining = size;
                    m_reader.pos = startBit;
                }
                m_reader.wide = (valueBits + runBits) > 31;
                m_reader.valueBits = valueBits;
                m_reader.runBits = runBits;
                m_reader.count = clusterCount;
                m_reader.run = 0;

                while (list->count <= list->capacity && m_reader.count != 0)
                {
                    if (m_reader.run == 0)
                    {
                        if (!m_reader.wide)
                        {
                            unsigned int packed = m_reader.readNarrow(m_reader.runBits + m_reader.valueBits);
                            m_reader.value = packed & ((1u << m_reader.valueBits) - 1);
                            m_reader.run = packed >> m_reader.valueBits;
                        }
                        else
                        {
                            m_reader.value = m_reader.readBits(m_reader.valueBits);
                            m_reader.run = m_reader.readBits(m_reader.runBits);
                        }
                    }
                    m_reader.count--;
                    m_reader.run--;
                    int cluster = m_reader.value++;
                    if (mapped.external)
                        cluster = mapped.getClusterMap().getInt(cluster);

                    AABB bounds = clusterBounds.get<AABB>(cluster);
                    SIMDRegister clusterMin = toTile(Vector4(bounds.mn, 1.0f));
                    SIMDRegister clusterMax = toTile(Vector4(bounds.mx, 1.0f));
                    if (testAndSetBit(m_clusterBits, cluster))
                        continue;
                    if (rejectBox(clusterMin, clusterMax))
                        continue;
                    list->append(cluster);
                }
            }

            int total = portals.remaining();
            for (int i = 0; i < total; i++)
            {
                const Portal& portal = portals.next();

                if (portal.isDisabled())
                    continue;
                if (portal.isGate())
                {
                    if (!m_query->isGateOpen(mapped, portal))
                        continue;
                    // Q14: the expansion is made into a vector before the box is copied, and both corners are written out by component
                    Vector3 grow(m_expand, m_expand, m_expand);
                    PortalBox gate = mapped.tome->getPortalBounds(portal);
                    Vector3 gateMin(gate.mn.x - grow.x, gate.mn.y - grow.y, gate.mn.z - grow.z);
                    Vector3 gateMax(gate.mx.x + grow.x, gate.mx.y + grow.y, gate.mx.z + grow.z);
                    boxMin = toTile(Vector4(gateMin, 0.0f));
                    boxMax = toTile(Vector4(gateMax, 0.0f));
                }
                else
                {
                    if (portal.isBackFace())
                        continue;
                    int face = portal.getFace();
                    if (!(faceMask & (1 << face)))
                        continue;
                    int axis = (face >> 1) & 3;
                    faceLo.m128i_i32[axis] = faceHi.m128i_i32[axis] = portal.plane & 0xffff;
                    axis = (1 << axis) & 3;
                    faceLo.m128i_i32[axis] = portal.first >> 16;
                    faceHi.m128i_i32[axis] = portal.first & 0xffff;
                    axis = (1 << axis) & 3;
                    faceLo.m128i_i32[axis] = portal.second >> 16;
                    faceHi.m128i_i32[axis] = portal.second & 0xffff;
                }

                StackEntry next;
                next.tile = portal.getTarget();
                next.cluster = portal.plane >> 16;
                // the portals of the second list already name a global tile
                if (!portals.m_secondary)
                    next.tile = mapped.mapTile(next.tile);
                // Q14: the start of the tile is stored first, then the cluster is added to it
                next.global = m_tileStarts.get<int>(next.tile);
                next.global += next.cluster;
                if (testBit(m_cellBits, next.global))
                    continue;
                if (!portal.isGate())
                {
                    SIMDRegister expand = _mm_mul_ps(m_expandV, m_scale);
                    boxMin = _mm_sub_ps(_mm_cvtepi32_ps(faceLo), expand);
                    boxMax = _mm_add_ps(_mm_cvtepi32_ps(faceHi), expand);
                }
                if (rejectBox(boxMin, boxMax))
                    continue;

                m_stack[m_stackTop] = next;
                m_stackTop = (m_stackTop + 1) & 0xff;
                if (m_stackTop == m_stackBottom)
                    m_stackBottom = (m_stackBottom + 1) & 0xff;
            }

            // Q14: the record is read a second time, through a pointer to the table, and its packed box through its own pointer
            const CellRecord* cellRecords = tile->getCellRecords();
            CellRecord cell = cellRecords[entry.cluster];
            const unsigned int* packedBox = cell.bounds;
            SIMDRegister32 cellMin = _mm_set_epi32(0, packedBox[1] >> 16, (unsigned short)packedBox[0], packedBox[0] >> 16);
            SIMDRegister32 cellMax = _mm_set_epi32(0, (unsigned short)packedBox[2], packedBox[2] >> 16, (unsigned short)packedBox[1]);
            SIMDRegister32 endPoint = _mm_cvttps_epi32(m_localEnd);
            if (_mm_movemask_epi8(_mm_cmpgt_epi32(cellMin, endPoint)) == 0 && _mm_movemask_epi8(_mm_cmpgt_epi32(endPoint, cellMax)) == 0)
            {
                if (!endCell.valid())
                    endCell = m_query->findCell(m_end);
                if (entry.tile == endCell.tile && entry.cluster == endCell.index)
                {
                    found = true;
                    break;
                }
            }
        }

        for (unsigned int i = m_visitedHead; i != m_visitedTail; i = (i + 1) & 0xff)
            clearBit(m_cellBits, m_visited[i]);
        return found;
    }
}
