// Functions of Umbra/RuntimeTomeGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <stddef.h>
#include <float.h>

// @f4 0x1428e9380
namespace ns_Umbra_RuntimeTomeGenerator_copyLeafPortals {
namespace Umbra {
struct Vector3 {
    union {
        struct {
            float x, y, z;
        };
        float coord[3];
    };
    Vector3() {}
    Vector3(float a, float b, float c) {
        coord[0] = a;
        coord[1] = b;
        coord[2] = c;
    }

    float operator[](int i) const { return coord[i]; }
};

class AABB {
  public:
    Vector3 low, high;
};
}
using Umbra::AABB;
struct Tile {
    AABB bounds;
    unsigned metadata[5], flags, version;
    unsigned cellCount : 16;
};
struct Portal {
    unsigned target, layer, x, y;
};
struct PortalRange {
    int first, count;
};
struct TileRecord {
    const Tile *tile;
    int target, cluster, next, enabled;
    void *cellData;
    const PortalRange *ranges;
    const Portal *portals;
};
struct RectList {
    void *allocator, *entries;
    int capacity, count;
};
struct SplitTree {
    int count;
    const unsigned *nodes;
    unsigned axis(int index) const {
        int bit = index * 2;
        int wordIndex = bit >> 5;
        int shift = (index & 15) * 2;
        unsigned word = nodes[wordIndex];
        return (word >> shift) & 3;
    }

    int Umbra_KDTree_rank(int node);
};
struct FaceRect {
    float lowerX, lowerY, upperX, upperY;
    FaceRect() {}
    FaceRect(float x0, float y0, float x1, float y1) : lowerX(x0), lowerY(y0), upperX(x1), upperY(y1) {}
};
struct BitSet {
    void *allocator;
    unsigned *words;
};
namespace Umbra {
class RuntimeTomeGenerator {
  public:
    char config[0x20];
    SplitTree tree;
    char treeState[0x40];
    TileRecord *tiles;
    char generatorState[0x58];
    int *nodeToTile;
    char lookupState[0x90];
    int *tileToSlot;
    int mapCapacity, mapSize;
    void *linkState;
    RectList links;
    void *headAllocator;
    int *heads;
    AABB &getAABBByIndex(AABB &bounds, int tile);
    int mapIndexToSlot(int tile);
    int getCellBitEntry(int tile, int cell, int depth);
    void copyLeafPortals(int tile, int node, int depth, BitSet &connected, unsigned &faces);
};
}
extern const __m128 Umbra_RuntimeTomeGenerator_copyLeafPortals_data;
extern const float real_477fff00;
extern void MergeLinkedRectangles(RectList &links, int &head, int index, int tag, int layer, __m128i &low,
                                  __m128i &high);

struct Point2i {
    int x, y;

    static __m128 toVector(Point2i p) { return _mm_cvtepi32_ps(_mm_setr_epi32(p.x, p.y, 0, 0)); }
};

void Umbra::RuntimeTomeGenerator::copyLeafPortals(int tile, int node, int depth, BitSet &connected,
                                                unsigned &faces) {
    int splitAxis = tree.axis(node);
    if (splitAxis == 3) {
        AABB world;
        getAABBByIndex(world, tile);
        int source = nodeToTile[node];
        ptrdiff_t tileIndex = source;
        const PortalRange *ranges = tiles[tileIndex].ranges;
        if (!ranges || !tiles[tileIndex].enabled)
            return;
        const Tile *data = tiles[tileIndex].tile;
        int slotIndex = mapSize ? tileToSlot[mapIndexToSlot(tile)] : -1;
        int cell = 0;
        const AABB box = data->bounds;
        ptrdiff_t sourceSlot = slotIndex;

        FaceRect rectangles[6];
        for (int face = 0; face < 6; ++face) {
            int u = ((face >> 1) + 1) % 3;
            int v = ((face >> 1) + 2) % 3;
            rectangles[face] = FaceRect(box.low[u], box.low[v], box.high[u], box.high[v]);
        }

        int cellCount = data->cellCount;
        if (cell >= cellCount)
            return;

        const float highZ = world.high[2], highY = world.high[1], highX = world.high[0];
        const float lowZ = world.low[2], lowY = world.low[1], lowX = world.low[0];

        const float coordinateScale = real_477fff00;
        do {
            const Portal *first = tiles[tileIndex].portals + ranges[cell].first;
            for (int j = 0; j < ranges[cell].count; ++j) {
                const Portal *portal = &first[j];
                int target = portal->target & 0x03ffffff;
                if (sourceSlot != -1) {
                    int slot = tileToSlot[target];
                    if (slot != -1) {
                        faces |= 1u << (portal->target >> 29);
                        unsigned *words = connected.words;
                        words[ptrdiff_t(slot) >> 5] |= 1u << (slot & 31);
                        continue;
                    }
                }

                int face = portal->target >> 29;
                Point2i lo = {int(portal->x >> 16), int(portal->y >> 16)};
                Point2i hi = {int(portal->x & 65535), int(portal->y & 65535)};
                const unsigned &faceFlags = (unsigned(face) << 29) | (1u << 26);
                const unsigned &tag = faceFlags | unsigned(target);
                const FaceRect &rect = rectangles[face];
                int axis = (face >> 1) & 3;
                const Umbra::Vector3 extent(highX - lowX, highY - lowY, highZ - lowZ);
                int u = (axis + 1) % 3, v = (axis + 2) % 3;
                Point2i lower, upper;
                upper.x = int((rect.upperX - world.low[u]) / extent[u] * coordinateScale);
                upper.y = int((rect.upperY - world.low[v]) / extent[v] * coordinateScale);
                lower.x = int((rect.lowerX - world.low[u]) / extent[u] * coordinateScale);
                lower.y = int((rect.lowerY - world.low[v]) / extent[v] * coordinateScale);

                const Point2i minPoint = lower, maxPoint = upper;
                __m128 origin = Point2i::toVector(minPoint);
                __m128 scale = _mm_mul_ps(_mm_sub_ps(Point2i::toVector(maxPoint), origin), Umbra_RuntimeTomeGenerator_copyLeafPortals_data);
                __m128i low =
                    _mm_cvttps_epi32(_mm_add_ps(origin, _mm_mul_ps(Point2i::toVector(lo), scale)));
                __m128i high =
                    _mm_cvttps_epi32(_mm_add_ps(origin, _mm_mul_ps(Point2i::toVector(hi), scale)));

                int head = getCellBitEntry(source, cell, depth - 1);
                MergeLinkedRectangles(links, heads[head], 0, tag, portal->layer, low, high);
            }
            cellCount = data->cellCount;
        } while (++cell < cellCount);
    } else {
        if (nodeToTile[node] >= 0)
            ++depth;
        copyLeafPortals(tile, tree.Umbra_KDTree_rank(node) * 2 - 1, depth, connected, faces);
        copyLeafPortals(tile, tree.Umbra_KDTree_rank(node) * 2, depth, connected, faces);
    }
}
}   // namespace ns_Umbra_RuntimeTomeGenerator_copyLeafPortals

// @f4 0x1428e9ce0
namespace ns_Umbra_RuntimeTomeGenerator_estimateTomeSize {
// Estimates the byte size of a runtime tome built from the given tomes and generator tiles: gathers the tiles'
// sizes, then counts the tome header allocation with a counting allocator.

namespace Umbra
{
class ImpTome;

template <class T> class Array
{
private:
    void* m_allocator;
    T* m_data;
    int m_capacity;
    int m_size;
};

class CountingAllocator
{
public:
    CountingAllocator() : m_limit(0x7fffffff), m_used(0) {}

    void* Umbra_StatsAlloc_allocate(size_t size, const char* info);

    unsigned long long m_limit;
    unsigned long long m_used;
};

class RuntimeTomeGenerator
{
public:
    struct GeneratorTile
    {
        void* tome;
        int x;
        int y;
        int index;
        int minLevel;
        int maxLevel;
        void* result;
        void* extra;
    };
    struct TileSizes
    {
        unsigned int sizes[4];
    };

private:
    static unsigned long long estimateTomeSize(const ImpTome** tomes, int count, const Array<GeneratorTile>& tiles);
};

void Umbra_RuntimeTomeGenerator_estimateTome(const ImpTome** tomes, int count, const Array<RuntimeTomeGenerator::GeneratorTile>& tiles,
                   RuntimeTomeGenerator::TileSizes* sizes);

// src: PDB 1.10.155 0x1428e9ce0
unsigned long long RuntimeTomeGenerator::estimateTomeSize(const ImpTome** tomes, int count, const Array<GeneratorTile>& tiles)
{
    TileSizes sizes;
    Umbra_RuntimeTomeGenerator_estimateTome(tomes, count, tiles, &sizes);
    CountingAllocator counter;
    counter.Umbra_StatsAlloc_allocate(0x150, 0);
    return counter.m_used + 16;
}
}
}   // namespace ns_Umbra_RuntimeTomeGenerator_estimateTomeSize

// @f4 0x1428eb8d0
namespace ns_Umbra_RuntimeTomeGenerator_generatePortals {
struct CellRange
{
    int first, count;
};

struct PackedPortal
{
    unsigned target;
    unsigned short flags, cell;
    unsigned x, y;

    bool isInternal() const { return ((target >> 28) & 1) == 0; }

    unsigned node() const { return target & 0x3ffffff; }
};
struct Portal;

template <class T> struct Buffer
{
    void* allocator;
    T* entries;
    int capacity, count;

    T& operator[](int i) const { return entries[i]; }

    void removeSwap(int i)
    {
        entries[i] = entries[count - 1];
        --count;
    }
};

struct SplitTree
{
    int count;
    const unsigned* nodes;
    const unsigned* ranks;
    const char* splitBase;
    unsigned splitOffset;
    int splitCapacity, splitCount;
    const char* leafBase;
    unsigned leafOffset;
    unsigned rankInfo[5];
    int bitWidth;
    float bounds[6];
};

struct BoundaryBuilder
{
    Buffer<Portal>* portals;
    Buffer<int>* heads;
    int face;
    float bounds[6];
    const SplitTree* tree;
    const unsigned* bits;
    int width, empty, plane, projection[3];
};

struct PortalBuilder
{
    Buffer<Portal>* portals;
    Buffer<int>* heads;
    int face;
    float bounds[6];
    const SplitTree* first;
    const unsigned* firstBits;
    int firstWidth, firstMask;
    const SplitTree* second;
    const unsigned* secondBits;
    int secondWidth, index, secondMask, plane, projection[3];
    PortalBuilder(Buffer<Portal>*, Buffer<int>*, const SplitTree&, const SplitTree&, int, int);
};

struct RectList : Buffer<Portal>
{
};

extern void MergeLinkedRectangles(RectList&, int&, int, int, int, __m128i&, __m128i&);
extern BoundaryBuilder* Umbra_BorderMatcher_ctor(BoundaryBuilder*, Buffer<Portal>*, Buffer<int>*, const SplitTree*,
                                      int);
extern const __m128i Umbra_RuntimeTomeGenerator_generatePortals_data;

namespace Umbra
{
struct Vector3
{
    union {
        struct
        {
            float x, y, z;
        };

        float v[3];
    };

    float operator[](int i) const { return v[i]; }

    Vector3() {}

    Vector3(float a, float b, float c) : x(a), y(b), z(c) {}

    Vector3 operator-(const Vector3& rhs) const { return Vector3(x - rhs.x, y - rhs.y, z - rhs.z); }
};

struct Int2
{
    int x, y;
};

struct FaceBounds
{
    float minX, minY, maxX, maxY;
};

class AABB
{
  public:
    Vector3 low, high;

    const Vector3& getMin() const { return low; }

    const Vector3& getMax() const { return high; }

    FaceBounds project(int face) const
    {
        int normal = face >> 1;
        FaceBounds rect;
        int x = (normal + 1) % 3;
        rect.minX = getMin()[x];
        int y = (normal + 2) % 3;
        rect.minY = getMin()[y];
        rect.maxX = getMax()[x];
        rect.maxY = getMax()[y];
        return rect;
    }

    static bool positive(int face) { return (face & 1) != 0; }

    int sharedFace(const AABB& other) const
    {
        for (int face = 0; face < 6; ++face)
        {
            if (positive(face) ? getMax()[face / 2] == other.getMin()[face / 2]
                               : getMin()[face / 2] == other.getMax()[face / 2])
                return face;
        }
        return -1;
    }
};

struct TomeHeader
{
    char header[0x34];
    unsigned short cellCount;
};

struct InputTile
{
    const TomeHeader* tile;
    int node;
    char tileState[20];
    const CellRange* cells;
    const PackedPortal* portals;
};

struct GeneratedTile
{
    AABB bounds;
    int node, faceMask;
    const CellRange* cells;
    const PackedPortal* portals;
};

struct TileLinks
{
    int tile, faces, count;
    char linkState[20];
};

struct TomeCollection
{
    void* allocator;
    const unsigned char* base;
    unsigned linksOffset;

    const TileLinks* links() const
    {
        if (!linksOffset)
            return 0;
        return reinterpret_cast<const TileLinks*>(base + linksOffset);
    }
};

static inline __m128i selectLanes(__m128i mask, __m128i yes, __m128i no)
{
    return _mm_or_si128(_mm_andnot_si128(mask, no), _mm_and_si128(yes, mask));
}

class RuntimeTomeGenerator
{
  public:
    char buildState[0x68];
    Buffer<InputTile> inputs;
    char treeState[0x48];
    Buffer<int> nodeToTile;
    Buffer<GeneratedTile> generated;
    char mappingState[0x68];
    Buffer<int> previous;
    int builtFaces, copiedFaces;
    RectList portals;
    Buffer<int> heads;
    AABB& getAABBByIndex(AABB&, int);
    SplitTree getMatchingTree(int tile, int face);

    __forceinline void mergePortals(RectList& output, const CellRange* cells, const PackedPortal* packed,
                                    int count, int node, int otherNode, int face, int plane, __m128 scale,
                                    __m128 offset)
    {
        for (int cell = 0; cell < count; ++cell)
        {
            const PackedPortal* first = packed + cells[cell].first;
            for (int j = 0; j < cells[cell].count; ++j)
            {
                const PackedPortal& p = first[j];
                if (!p.isInternal() || p.node() != unsigned(node))
                    continue;
                __m128i start = _mm_set_epi32(0, 0, p.y >> 16, p.x >> 16);
                __m128i end = _mm_set_epi32(0, 0, p.y & 65535, p.x & 65535);
                start = _mm_cvttps_epi32(_mm_add_ps(_mm_mul_ps(_mm_cvtepi32_ps(start), scale), offset));
                end = _mm_cvttps_epi32(_mm_add_ps(_mm_mul_ps(_mm_cvtepi32_ps(end), scale), offset));
                __m128i zero = _mm_setzero_si128();
                start = selectLanes(_mm_cmpgt_epi32(start, zero), start, zero);
                end = selectLanes(_mm_cmpgt_epi32(end, Umbra_RuntimeTomeGenerator_generatePortals_data), Umbra_RuntimeTomeGenerator_generatePortals_data, end);
                MergeLinkedRectangles(output, heads[p.cell], 0, (unsigned(face) << 29) | otherNode,
                                      (unsigned(cell) << 16) | plane, start, end);
            }
        }
    }

    void generatePortals(int tile, Buffer<int>& neighbors, const TomeCollection* old, int& reused);
};

// Connect adjacent tiles or reuse rectangles from the previous collection.
void RuntimeTomeGenerator::generatePortals(int tile, Buffer<int>& neighbors, const TomeCollection* old,
                                         int& reused)
{
    reused = 0;
    int node =
        tile >= inputs.count ? generated.entries[ptrdiff_t(tile) - inputs.count].node : inputs[tile].node;
    AABB bounds;
    getAABBByIndex(bounds, tile);
    int oldIndex = -1;
    const TileLinks* links = 0;
    if (previous.count)
    {
        oldIndex = previous[node];
        const TileLinks* tiles = old->links();
        if (oldIndex != -1 && !tiles[oldIndex].count)
            oldIndex = -1;
        else
            links = tiles + oldIndex;
    }
    if (tile >= inputs.count)
    {
        const int& faces = generated.entries[ptrdiff_t(tile) - inputs.count].faceMask;
        if (faces)
        {
            int previousFaces = 0;
            if (links)
                previousFaces = links->faces;
            int mask = faces;
            reused |= mask & previousFaces;
            mask &= ~previousFaces;
            for (int face = 0; face < 6; ++face)
            {
                if (mask & (1 << face))
                {
                    SplitTree tree = getMatchingTree(tile, face);
                    BoundaryBuilder builder;
                    Umbra_BorderMatcher_ctor(&builder, &portals, &heads, &tree, face);
                }
            }
        }
    }
    for (int i = 0; i < neighbors.count; ++i)
    {
        int otherNode = neighbors[i];
        int neighbor = nodeToTile[otherNode];
        if (oldIndex != -1 && previous[otherNode] != -1)
        {
            AABB other;
            getAABBByIndex(other, neighbor);
            int face = bounds.sharedFace(other);
            if (face != -1)
                reused |= 1 << face;
            continue;
        }
        neighbors.removeSwap(i--);
        if (otherNode < node)
        {
            ++copiedFaces;
            const CellRange* cells;
            const PackedPortal* packed;
            int count;
            if (neighbor >= inputs.count)
            {
                ptrdiff_t index = ptrdiff_t(neighbor) - inputs.count;
                count = 1;
                cells = generated.entries[index].cells;
                packed = generated.entries[index].portals;
            }
            else
            {
                count = inputs[neighbor].tile->cellCount;
                cells = inputs[neighbor].cells;
                packed = inputs[neighbor].portals;
            }
            if (!cells || !packed)
                continue;
            RectList& output = portals;
            int face, plane;
            __m128 scale, offset;
            {
                AABB current;
                getAABBByIndex(current, tile);
                AABB other;
                getAABBByIndex(other, neighbor);
                face = current.sharedFace(other);
                plane = (face & 1) * 65535;
                int normal = face >> 1;
                int u = ((normal & 3) + 1) % 3, v = (u + 1) % 3;
                FaceBounds rect = current.project(face);
                Vector3 extent = other.getMax() - other.getMin();
                Int2 low, high;
                high.x = int((rect.maxX - other.getMin()[u]) / extent[u] * 65535.0f);
                high.y = int((rect.maxY - other.getMin()[v]) / extent[v] * 65535.0f);
                low.x = int((rect.minX - other.getMin()[u]) / extent[u] * 65535.0f);
                low.y = int((rect.minY - other.getMin()[v]) / extent[v] * 65535.0f);
                const Int2 size = {high.x - low.x, high.y - low.y};
                const Int2 origin = low;
                scale = _mm_setr_ps(65535.0f / size.x, 65535.0f / size.y, 0, 0);
                offset = _mm_mul_ps(_mm_setr_ps(-float(origin.x), -float(origin.y), 0, 0), scale);
            }
            mergePortals(output, cells, packed, count, node, otherNode, face, plane, scale, offset);
        }
        else
        {
            AABB other;
            getAABBByIndex(other, neighbor);
            int face = bounds.sharedFace(other);
            if (face != -1)
            {
                ++builtFaces;
                SplitTree left = getMatchingTree(tile, face);
                SplitTree right = getMatchingTree(neighbor, face ^ 1);
                PortalBuilder builder(&portals, &heads, left, right, face, otherNode);
            }
        }
    }
}
} // namespace Umbra
}   // namespace ns_Umbra_RuntimeTomeGenerator_generatePortals

// @f4 0x1428ec810
namespace ns_Umbra_RuntimeTomeGenerator_getInputTree {
extern "C" const unsigned int Umbra_RuntimeTomeGenerator_m_defaultMap;

namespace Umbra {

typedef unsigned int UINT32;

class Vector3 {
public:
    enum Empty { NO_INIT };
    float x, y, z;
    explicit Vector3(Empty) {}
    Vector3(void) : x(0.0f), y(0.0f), z(0.0f) {}
    Vector3(const Vector3& s) { x = s.x; y = s.y; z = s.z; }
    Vector3(float cx, float cy, float cz) : x(cx), y(cy), z(cz) {}
    const float& operator[](int i) const { return (&x)[i]; }
    float& operator[](int i) { return (&x)[i]; }
};

class AABB {
private:
    Vector3 m_min;
    Vector3 m_max;
public:
    enum Empty { NO_INIT };
    AABB(Empty) : m_min(Vector3::NO_INIT), m_max(Vector3::NO_INIT) {}
    AABB(void) : m_min(FLT_MAX,FLT_MAX,FLT_MAX), m_max(-FLT_MAX,-FLT_MAX,-FLT_MAX) {}
    AABB(const AABB& s) : m_min(s.m_min), m_max(s.m_max) {}
    AABB(const Vector3& mn, const Vector3& mx) { set(mn, mx); }
    AABB& operator=(const AABB& s) { m_min = s.m_min; m_max = s.m_max; return *this; }
    void set(const Vector3& mn, const Vector3& mx) { m_min = mn; m_max = mx; }
    const Vector3& getMin(void) const { return m_min; }
    const Vector3& getMax(void) const { return m_max; }
};

class DataPtr {
public:
    DataPtr(void) : m_offset(0) {}
    DataPtr(UINT32 ofs) : m_offset(ofs) {}
    bool operator!(void) const { return m_offset == 0; }
    UINT32 getOffset(void) const { return m_offset; }
    void* getAddr(void* base) const { return !m_offset ? 0 : (unsigned char*)base + m_offset; }
    const void* getAddr(const void* base) const { return !m_offset ? 0 : (const unsigned char*)base + m_offset; }
    const void* getAddrNoCheck(const void* base) const { return (const unsigned char*)base + m_offset; }
private:
    UINT32 m_offset;
};

class DataArray {
public:
    DataArray(void) : m_base(0), m_ofs(), m_elemSize(0), m_count(0) {}
    DataArray(const void* base, DataPtr ofs, int elemSize, int count)
        : m_base(base), m_ofs(ofs), m_elemSize(elemSize), m_count(count) {}
    bool operator!(void) const { return !m_ofs; }
    int getCount(void) const { return m_count; }
    const void* m_base;
    DataPtr     m_ofs;
    int         m_elemSize;
    int         m_count;
};

class BitDataArray {
public:
    BitDataArray(void) : m_array(), m_bitOffset(0) {}
    BitDataArray(const DataArray& arr, int bitOffset, int bitLen = -1)
        : m_array(arr), m_bitOffset(bitOffset), m_bitLen(bitLen) {}
    bool operator!(void) const { return !m_array; }
    DataArray m_array;
    UINT32    m_bitOffset;
    int       m_bitLen;
};

class KDTree {
public:
    KDTree(int nodes, const UINT32* data, const DataArray& splitValues)
        : m_numNodes(nodes), m_data(data),
          m_lut(m_data + getNodeArraySize(nodes)), m_splitValues(splitValues) {}
    KDTree(void) : m_numNodes(0), m_data(0) {}
    static int getDataDwords(int numNodes)
    {
        return getNodeArraySize(numNodes) + (getLUTSize(numNodes) >> 2);
    }
    static int getLUTSize(int numNodes);
    static UINT32 getNodeArraySize(int numNodes)
    {
        return (UINT32)((numNodes * 2 + 31) >> 5);
    }
private:
    UINT32          m_numNodes;
    const UINT32*   m_data;
    const UINT32*   m_lut;
    DataArray       m_splitValues;
};

struct SerializedTreeData {
    UINT32      m_nodeCount_mapWidth;
    DataPtr     m_treeData;
    DataPtr     m_map;
    UINT32      m_numSplitValues;
    DataPtr     m_splitValues;

    int getNodeCount(void) const { return m_nodeCount_mapWidth >> 5; }
    int getMapWidth(void) const { return m_nodeCount_mapWidth & 0x1F; }
    DataArray getTreeData(const void* base) const
    {
        return DataArray(base, m_treeData, sizeof(UINT32), KDTree::getDataDwords(getNodeCount()));
    }
    DataArray getSplitValues(const void* base) const
    {
        return DataArray(base, m_splitValues, sizeof(float), m_numSplitValues);
    }
};

class ImpTome {
public:
    const Vector3& getTreeMin(void) const { return m_treeMin; }
    const Vector3& getTreeMax(void) const { return m_treeMax; }
    const SerializedTreeData& getTileTree(void) const { return m_tileTree; }
    void* getBase(void) const { return (void*)this; }

private:
    UINT32              m_versionMagic;
    UINT32              m_crc32;
    UINT32              m_size;
    float               m_lodBaseDistance;
    UINT32              m_flags;
    Vector3             m_treeMin;
    Vector3             m_treeMax;
    SerializedTreeData  m_tileTree;
};

struct GeneratorTree {
    KDTree          tree;
    BitDataArray    map;
    int             mapWidth;
    AABB            aabb;
};

class Allocator;
template<class T> class Array {
public:
    Allocator* allocator;
    T* data;
    int capacity;
    int size;
    int getSize() const { return size; }
};

class RuntimeTomeGenerator {
public:
    AABB& getAABBByIndex(AABB& bounds, int index);

private:
    struct Estimate { int numTargets; int numMaxCells; int numGates; int numMaxClusters; };
    struct GeneratorTile { int x; };
    struct EmptyTile { AABB m_aabb; int m_slot; };
    struct ExternalPortal { int x; };
    typedef Array<GeneratorTile> TileArray;

    GeneratorTree getInputTree(int index);
    bool isEmpty(int inputIndex) { return inputIndex >= m_tiles.getSize(); }

    Allocator* m_mainAllocator;
    Allocator* m_resultAllocator;
    Estimate m_estimate;
    KDTree m_topLevelTree;
    UINT32 m_flags;
    const ImpTome** m_tomes;
    int m_numTomes;
    TileArray m_tiles;
    AABB m_minBounds;
    AABB m_bounds;
    Array<int> m_leafStarts;
    Array<int> m_slotToIndex;
    Array<EmptyTile> m_emptyTiles;
    Array<DataPtr> m_emptySlotOfs;
    int m_numSlots;
    bool m_missingMatchingData;
    KDTree m_defaultTree;
};

static inline const void* map(const DataArray& arr)
{
    return arr.m_ofs.getAddr(arr.m_base);
}

// src: reasoned from Umbra 3 SDK source RuntimeTomeGenerator::getInputTree, auroramod/x64-zt deps/umbra3
GeneratorTree RuntimeTomeGenerator::getInputTree(int index)
{
    if (isEmpty(index))
    {
        GeneratorTree tree;
        tree.tree = m_defaultTree;
        tree.map = BitDataArray(DataArray(((const UINT32*)&Umbra_RuntimeTomeGenerator_m_defaultMap) - 1, DataPtr((UINT32)sizeof(UINT32)), sizeof(UINT32), -1), 0);
        tree.mapWidth = 1;
        AABB bounds(AABB::NO_INIT);
        tree.aabb = getAABBByIndex(bounds, index);
        return tree;
    }

    const ImpTome* input = m_tomes[index];
    SerializedTreeData serialized = input->getTileTree();

    GeneratorTree tree;

    tree.tree = KDTree(
        serialized.getNodeCount(),
        (const UINT32*)map(serialized.getTreeData(input)),
        DataArray((const float*)map(serialized.getSplitValues(input)) - 1, DataPtr(4), sizeof(float), serialized.m_numSplitValues));

    tree.map = BitDataArray();
    tree.mapWidth = 0;
    tree.aabb = AABB(input->getTreeMin(), input->getTreeMax());

    return tree;
}

}
}   // namespace ns_Umbra_RuntimeTomeGenerator_getInputTree
