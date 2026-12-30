// Functions of Umbra/PathFinder in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <float.h>
#include <intrin.h>
#include <math.h>
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x14290b5a0
namespace ns_Umbra_PathFinder_ctor {
// src: Shared symbol for the end of the scene data.
class Block {
public:
    unsigned GetEnd() const;
};

namespace Umbra {

// src: Shared StackAlloc::allocate symbol.
struct StackAlloc {
    void* allocate(size_t bytes, const char* description);

    void* buffer;
    size_t capacity;
    size_t used;
    void* overflowAllocator;
    void* overflowBlocks;
};

// src: Reasoned name for the scene block accessed by the query.
struct SceneData {
    const Block* block;
};

// src: Reasoned name for the state that issues mapper tags.
struct TagState {
    unsigned firstTag;
    unsigned nextTag;

    unsigned acquire()
    {
        unsigned tag = nextTag;
        nextTag = tag + 1;
        return tag;
    }
};

// src: Shared QueryContext symbols and the allocator, error and tag fields.
struct QueryContext {
    enum Error {
        OutOfMemory = 2
    };

    unsigned endIndex() const
    {
        const SceneData* data = scene;
        const Block* block = data->block;
        return block->GetEnd();
    }

    const SceneData* scene;
    StackAlloc allocator;
    unsigned queryFlags;
    Error error;
    void* queryState;
    void* mappedTile;
    void* statistics;
    TagState tags;
};

// src: Reasoned name for the mapper allocation's allocator binding.
struct MapperAllocator {
    explicit MapperAllocator(StackAlloc& stack) : allocator(&stack) {}

    StackAlloc* allocator;
};

// The number a mapper takes from the running counter, given back when the mapper goes.
struct MapperIndex
{
    MapperIndex(TagState* counter) : tags(counter), tag(tags->acquire()) {}
    ~MapperIndex();

    TagState* tags;
    unsigned tag;
};

// src: Shared ArrayMapper::fetch and ArrayMapper destructor symbols.
struct ArrayMapper : MapperAllocator {
    ArrayMapper(QueryContext& context, int elementSize, int capacity)
        : MapperAllocator(context.allocator), index(&context.tags)
    {
        Umbra_ArrayMapper_init(elementSize, capacity);
    }

    ~ArrayMapper();

    void Umbra_ArrayMapper_init(int elementSize, int capacity);

    void* mappedData;
    const void* sourceData;
    MapperIndex index;
    int capacity;
    int mappedIndex;
    int mappedCount;
};

// src: Reasoned name for the map initialized from the scene's end index.
struct TraversalMap_Umbra_ConnectTraversal_Umbra_ClusterPathNode_ctor {
    TraversalMap_Umbra_ConnectTraversal_Umbra_ClusterPathNode_ctor(QueryContext& context, unsigned count);
    ~TraversalMap_Umbra_ConnectTraversal_Umbra_ClusterPathNode_ctor();

    QueryContext* context;
    void* entries;
    void* allocatedEntries;
    int entryCount;
    unsigned inlineEntries[6000];
};

typedef TraversalMap_Umbra_ConnectTraversal_Umbra_ClusterPathNode_ctor TraversalMap;

// src: Reasoned name for the aligned header preceding the allocated indices.
struct IndexAllocation {
    int count;
    unsigned capacity;
    void* owner;
};

// src: Reasoned name for the query's mappers and traversal index storage.
class TraversalStorage {
public:
    TraversalStorage(QueryContext& context);

private:
    QueryContext* context;
    ArrayMapper records;
    ArrayMapper links;
    ArrayMapper bounds;
    ArrayMapper metadata;
    TraversalMap map;
    uint16_t* indices;
    uint16_t endIndex;
    uint16_t lastIndex;
};

TraversalStorage::TraversalStorage(QueryContext& context)
    : context(&context),
      records(context, 20, 512),
      links(context, 8, 512),
      bounds(context, 16, 512),
      metadata(context, 16, 512),
      map(context, context.endIndex() + 2)
{
    int count = map.entryCount;
    if (count < 0xffff) {
        QueryContext* query = this->context;
        if (query->error != QueryContext::OutOfMemory) {
            StackAlloc& allocator = query->allocator;
            size_t bytes = sizeof(IndexAllocation) + sizeof(uint16_t) * count;
            IndexAllocation* allocation = static_cast<IndexAllocation*>(allocator.allocate(bytes, nullptr));
            allocation->count = count;
            indices = reinterpret_cast<uint16_t*>(allocation + 1);
            if (!indices) {
                query = this->context;
            } else {
                int entryCount = map.entryCount;
                endIndex = static_cast<uint16_t>(entryCount - 1);
                lastIndex = static_cast<uint16_t>(entryCount - 2);
                return;
            }
        }
        query->error = QueryContext::OutOfMemory;
    }
}

}  // namespace Umbra
}   // namespace ns_Umbra_PathFinder_ctor

// @f4 0x14290bab0
namespace ns_Umbra_PathFinder_dtor {
namespace Umbra {

struct StackAlloc {
    void deallocate(void* ptr);  // src: PDB 1.10.155
};

struct ArrayMapper {
    char data[0x38];
    ~ArrayMapper();  // src: PDB 1.10.155
};

struct OwnedBuffer {
    StackAlloc* alloc;
    void* data;

    ~OwnedBuffer()
    {
        if (data)
            alloc->deallocate(static_cast<char*>(data) - 0x10);
    }
};

struct PathFinder {
    struct Context {
        char pad[8];
        StackAlloc alloc;
    }* context;                 // 0x00
    ArrayMapper map0;            // 0x08
    ArrayMapper map1;            // 0x40
    ArrayMapper map2;            // 0x78
    ArrayMapper map3;            // 0xb0
    OwnedBuffer buffer;         // 0xe8
    char pad0f8[0x5dd0];        // 0xf8
    void* remoteData;           // 0x5ec8

    ~PathFinder();              // src: PDB 1.10.155 Umbra::PathFinder::~PathFinder
};

} // namespace Umbra

Umbra::PathFinder::~PathFinder()
{
    if (remoteData)
        context->alloc.deallocate(static_cast<char*>(remoteData) - 0x10);
}
}   // namespace ns_Umbra_PathFinder_dtor

// @f4 0x14290d1a0
namespace ns_Umbra_PathFinder_find {
// src: PDB 1.10.155 (function, class, and callee names); Umbra 3 pathfinder over mapped tome clusters and portals.

namespace Umbra
{

class StackAlloc
{
private:
    StackAlloc* m_parent;
    uint8_t*    m_start;
    uint8_t*    m_end;
    uint8_t*    m_cur;
    size_t      m_min;
};

class TagManager
{
public:
    inline TagManager(uint32_t head) : m_head(head), m_val(head) {}
    inline uint32_t get() { return m_val++; }
    inline void release(uint32_t tag) { m_val = tag; }

private:
    uint32_t m_head;
    uint32_t m_val;
};

class Tag
{
public:
    inline Tag() : m_mgr(0), m_value(0xFFFFFFFFu) {}
    inline ~Tag() { if (m_mgr) m_mgr->release(m_value); }

private:
    TagManager* m_mgr;
    uint32_t    m_value;
};

class DataPtr
{
public:
    inline DataPtr() : m_offset(0) {}
    inline DataPtr(uint32_t ofs) : m_offset(ofs) {}
    inline bool operator!() const { return m_offset == 0; }
    inline uint32_t getOffset() const { return m_offset; }
    inline void* getAddr(void* base) const { return !m_offset ? 0 : (uint8_t*)base + m_offset; }
    inline const void* getAddr(const void* base) const { return !m_offset ? 0 : (const uint8_t*)base + m_offset; }
    inline const void* getAddrNoCheck(const void* base) const { return (const uint8_t*)base + m_offset; }

private:
    uint32_t m_offset;
};

class DataArray
{
public:
    inline DataArray() : m_base(0), m_ofs(), m_elemSize(0), m_count(0) {}
    inline DataArray(const void* base, DataPtr ofs, int elemSize, int count)
        : m_base(base), m_ofs(ofs), m_elemSize(elemSize), m_count(count) {}
    inline bool operator!() const { return !m_ofs; }
    inline int getCount() const { return m_count; }

    template <class T>
    inline void getElem(T& elem, int idx) const
    {
        const void* addr = m_ofs.getAddrNoCheck(m_base);
        elem = *(addr + idx);
    }

    const void* m_base;
    DataPtr     m_ofs;
    int         m_elemSize;
    int         m_count;
};

class Vector3
{
public:
    enum Empty { NO_INIT };
    inline explicit Vector3(Empty) {}
    inline Vector3() : x(0.0f), y(0.0f), z(0.0f) {}
    inline Vector3(const Vector3& s) { x = s.x; y = s.y; z = s.z; }
    inline Vector3(float cx, float cy, float cz) : x(cx), y(cy), z(cz) {}
    inline float length() const { return sqrtf(x * x + y * y + z * z); }

    float x;
    float y;
    float z;
};

inline Vector3 operator-(const Vector3& v1, const Vector3& v2)
{
    return Vector3(v1.x - v2.x, v1.y - v2.y, v1.z - v2.z);
}

class Portal
{
public:
    inline Portal() : link(0), idx_z(0), xmn_xmx(0), ymn_ymx(0) {}
    inline bool isOutside() const { return ((link >> 28) & 0x1u) ? true : false; }
    inline bool isUser() const { return ((link >> 27) & 0x1u) ? true : false; }
    inline int getTargetTileIdx() const { return (int)(link & 0x3FFFFFFu); }
    inline int getTargetCluster() const { return getTargetTileIdx(); }
    inline int getTargetIndex() const { return (int)(idx_z >> 16); }

    uint32_t link;
    uint32_t idx_z;
    uint32_t xmn_xmx;
    uint32_t ymn_ymx;
};

struct PackedAABB
{
    uint32_t x;
    uint32_t y;
    uint32_t z;
};

class ClusterNode
{
public:
    inline int getPortalIndex() const { return (int)portalIdx; }
    inline int getPortalCount() const { return (int)portalCount; }

private:
    uint32_t   portalIdx;
    uint32_t   portalCount;
    PackedAABB bounds;
};

class ExtClusterNode
{
public:
    inline ExtClusterNode() : portalIdx(0), portalCount(0) {}
    inline int getPortalIndex() const { return (int)portalIdx; }
    inline int getPortalCount() const { return (int)portalCount; }

private:
    uint32_t portalIdx;
    uint32_t portalCount;
};

} // namespace Umbra

class Block
{
public:
    uint32_t GetEnd() const;
    Umbra::Vector3 Umbra_ImpTome_getClusterPortalCenter(const Umbra::Portal& portal) const;

    inline const void* getBase() const { return this; }
    inline int getNumClusters() const { return m_numClusters; }
    inline int getNumClusterPortals() const { return (int)GetEnd(); }
    inline Umbra::DataArray getClusterNodes() const
    {
        return Umbra::DataArray(getBase(), m_clusters, (int)sizeof(Umbra::ClusterNode), getNumClusters());
    }
    inline Umbra::DataArray getClusterPortals() const
    {
        return Umbra::DataArray(getBase(), m_clusterPortals, (int)sizeof(Umbra::Portal), getNumClusterPortals());
    }

private:
    uint64_t       unknown00;
    uint64_t       unknown08;
    uint32_t       unknown10;
    float          boundsMin[3];
    float          boundsMax[3];
    uint32_t       unknown2c;
    uint64_t       unknown30;
    uint64_t       unknown38;
    uint64_t       unknown40;
    uint64_t       unknown48;
    uint64_t       unknown50;
    uint64_t       unknown58;
    uint64_t       unknown60;
    uint64_t       unknown68;
    uint32_t       gateCentreOfs;
    uint32_t       unknown74;
    uint32_t       unknown78;
    int            m_numClusters;
    Umbra::DataPtr m_clusters;
    Umbra::DataPtr m_clusterPortals;
    uint64_t       unknown88;
    uint64_t       unknown90;
    uint64_t       unknown98;
    uint64_t       unknowna0;
    uint64_t       unknowna8;
    int            totalPortalsIndex;
    int            numTotalPortals;
    uint32_t       totalPortalsOfs;
};

uint32_t Block::GetEnd() const
{
    if (numTotalPortals)
        return ((const uint32_t*)(this + totalPortalsOfs))[totalPortalsIndex];
    Umbra::ClusterNode last = ((const Umbra::ClusterNode*)(this + m_clusters.getOffset()))[m_numClusters - 1];
    return (uint32_t)(last.getPortalIndex() + last.getPortalCount());
}

Umbra::Vector3 Block::Umbra_ImpTome_getClusterPortalCenter(const Umbra::Portal& portal) const
{
    if (portal.isUser())
        return ((const Umbra::Vector3*)(this + gateCentreOfs))[portal.ymn_ymx >> 12];
    const float scale = 1.0f / 65535.0f;
    float lo[3] = { 0.0f, 0.0f, 0.0f };
    float hi[3] = { 0.0f, 0.0f, 0.0f };
    int axis = (int)((portal.link >> 29) & 6u) >> 1;
    float d = (float)(portal.idx_z & 0xffffu) * scale;
    lo[axis] = hi[axis] = (1.0f - d) * boundsMin[axis] + d * boundsMax[axis];
    int a1 = (axis + 1) % 3;
    float u0 = (float)(portal.xmn_xmx >> 16) * scale;
    float u1 = (float)(portal.xmn_xmx & 0xffffu) * scale;
    hi[a1] = (1.0f - u0) * boundsMin[a1] + u0 * boundsMax[a1];
    lo[a1] = (1.0f - u1) * boundsMin[a1] + u1 * boundsMax[a1];
    int a2 = (axis + 2) % 3;
    float v0 = (float)(portal.ymn_ymx >> 16) * scale;
    float v1 = (float)(portal.ymn_ymx & 0xffffu) * scale;
    hi[a2] = (1.0f - v0) * boundsMin[a2] + v0 * boundsMax[a2];
    lo[a2] = (1.0f - v1) * boundsMin[a2] + v1 * boundsMax[a2];
    return Umbra::Vector3((lo[0] + hi[0]) * 0.5f, (lo[1] + hi[1]) * 0.5f, (lo[2] + hi[2]) * 0.5f);
}

namespace Umbra
{

class ArrayMapper
{
public:
    inline void setArray(const void* addr, size_t elemSize, int count)
    {
        (void)elemSize;
        m_count = count;
        m_mem = (uint8_t*)addr;
    }
    inline void setArray(const DataArray& arr)
    {
        setArray(arr.m_ofs.getAddr(arr.m_base), (size_t)arr.m_elemSize, arr.m_count);
    }
    template <class T>
    inline void get(T& elem, int idx)
    {
        elem = *((const T*)(m_mem + (size_t)idx * m_elemSize));
    }
    inline int getCount() const { return m_count; }

private:
    ArrayMapper(const ArrayMapper&);
    ArrayMapper& operator=(const ArrayMapper&);

    StackAlloc* m_stack;
    uint8_t*    m_mem;
    uintptr_t   m_remote;
    Tag         m_tag;
    int         m_elemSize;
    int         m_elemsPerSlice;
    int         m_curSlice;
    int         m_count;
};

class TomeContext
{
public:
    inline bool hasExtClusters() const { return !!m_extClusters; }
    inline DataArray getExtClusters(const void* base, int num) const
    {
        return DataArray(base, m_extClusters, (int)sizeof(ExtClusterNode), num);
    }
    inline DataArray getExtPortals(const void* base) const
    {
        return DataArray(base, m_extPortals, (int)sizeof(Portal), -1);
    }

private:
    const void* m_tome;
    DataPtr     m_objGlobalIdx;
    DataPtr     m_tileGlobalIdx;
    DataPtr     m_gateGlobalIdx;
    DataPtr     m_extClusters;
    DataPtr     m_extPortals;
    int         m_unknown1c;
};

class MappedTome
{
public:
    inline int getIndex() const { return m_idx; }
    inline const TomeContext* getContext() const { return m_ctx; }
    inline const Block* getTome() const { return m_tome; }
    inline const void* getBase() const { return m_base; }

    inline int mapLocalClusterPortal(int localIdx) const
    {
        if (m_ctx)
            localIdx += m_clusterPortalStart;
        return localIdx;
    }
    inline int mapGlobalClusterPortal(int globalIdx) const
    {
        return m_ctx ? globalIdx - m_clusterPortalStart : globalIdx;
    }
    inline bool hasExternalPortals() const { return m_ctx && m_ctx->hasExtClusters(); }
    inline DataArray getExtClusterNodes() const;
    inline DataArray getExtPortals() const;

    int                  m_idx;
    const TomeContext*   m_ctx;
    const Block* m_tome;
    const void*          m_base;
    int                  m_clusterStart;
    int                  m_clusterPortalStart;
    int                  m_numClusterPortals;
};

inline DataArray MappedTome::getExtClusterNodes() const
{
    if (!m_ctx || !m_ctx->hasExtClusters())
        return DataArray();
    return m_ctx->getExtClusters(getBase(), m_tome->getNumClusters());
}

inline DataArray MappedTome::getExtPortals() const
{
    if (!m_ctx)
        return DataArray();
    DataArray arr = m_ctx->getExtPortals(getBase());
    arr.m_count = m_numClusterPortals - m_tome->getNumClusterPortals();
    return arr;
}

class QueryState
{
public:
    inline const float* getGateCosts() const { return m_gateCosts; }
    inline bool isGateCostAdditive() const { return m_gateCostAdd; }
    inline const MappedTome& getDefaultTome() const { return m_mappedTome; }
    int findTomeByClusterPortal(int globalClusterPortal);
    void mapTome(MappedTome& mapped, int tomeIdx);

private:
    const void*     m_tome;
    const void*     m_collection;
    ArrayMapper*    m_tiles;
    const uint32_t* m_portalStates;
    const float*    m_gateCosts;
    bool            m_gateCostAdd;
    ArrayMapper*    m_tilePaths;
    int             m_bitsPerTilePath;
    void*           m_debug;
    StackAlloc      m_queryStack;
    StackAlloc      m_workStack;
    StackAlloc*     m_curStack;
    TagManager      m_tags;
    int             m_spuUsage;
    MappedTome      m_mappedTome;
};

class ImpPath;

class QueryContext
{
public:
    int findCluster(const Vector3& coord);
    bool isGateOpen(const Portal& portal);
    float getGateCost(const Portal& portal);
    inline QueryState* getState() const { return m_state; }
    inline const MappedTome& getDefaultTome() const { return m_state->getDefaultTome(); }
    inline void setError(uint32_t err) { m_error = err; }

private:
    QueryState* m_state;
    StackAlloc  m_stack;
    uint32_t    m_numMappedTiles;
    uint32_t    m_error;
    uint32_t    m_debugFlags;
    Tag         m_tagHead;
    TagManager  m_tags;
    uint32_t    m_fpState;
    void*       m_tileCache;
    int*        m_intStats;
};

template <class NODE>
class ConnectTraversal;

template <class K, class V, int SIZE>
class StaticHeap
{
public:
    inline int getSize() const { return m_used; }

private:
    template <class NODE> friend class ConnectTraversal;

    int m_used;
    K   m_keys[SIZE];
    V   m_values[SIZE];
};

struct ClusterPathNode
{
    int   index;
    float modifier;

    inline ClusterPathNode() : index(-1), modifier(0.0f) {}
    inline ClusterPathNode(int idx, float mod) : index(idx), modifier(mod) {}
    inline int getIndex() const { return index; }
};

static const int UMBRA_OPENSET_LIMIT = 2000;

inline bool testBit(const uint32_t* vector, const int idx)
{
    return (vector[idx >> 5] & (1u << (idx & 31))) != 0;
}

inline void setBit(uint32_t* vector, const int idx)
{
    vector[idx >> 5] |= (1u << (idx & 31));
}

template <class NODE>
class ConnectTraversal
{
public:
    inline void reset() { memset(m_open, 0, ((m_numNodes + 31) >> 5) * sizeof(uint32_t) * 2); }
    inline int getSize() const { return m_openSet.getSize(); }
    inline bool isEmpty() const { return m_openSet.getSize() == 0; }
    inline bool isNodeClosed(NODE n) const { return testBit(m_closed, n.getIndex()); }
    bool updateNode(NODE n, float dist);
    NODE removeFirst(float& distance);

private:
    StackAlloc*                                  m_stack;
    uint32_t*                                    m_open;
    uint32_t*                                    m_closed;
    int                                          m_numNodes;
    StaticHeap<float, NODE, UMBRA_OPENSET_LIMIT> m_openSet;
};

template <class NODE>
NODE ConnectTraversal<NODE>::removeFirst(float& distance)
{
    NODE res = m_openSet.m_values[0];
    distance = m_openSet.m_keys[0];
    int n = --m_openSet.m_used;
    if (n > 0)
    {
        float lastKey = m_openSet.m_keys[n];
        NODE lastVal = m_openSet.m_values[n];
        int i = 0;
        while (true)
        {
            int left = i * 2 + 1;
            if (left >= n)
                break;
            int right = left + 1;
            int smallest = (right < n && m_openSet.m_keys[right] < m_openSet.m_keys[left]) ? right : left;
            if (lastKey <= m_openSet.m_keys[smallest])
                break;
            m_openSet.m_keys[i] = m_openSet.m_keys[smallest];
            m_openSet.m_values[i] = m_openSet.m_values[smallest];
            i = smallest;
        }
        m_openSet.m_keys[i] = lastKey;
        m_openSet.m_values[i] = lastVal;
    }
    setBit(m_closed, res.getIndex());
    return res;
}

class QueryRunner
{
protected:
    QueryContext* m_query;
};

class PathFinder : public QueryRunner
{
public:
    void find(ImpPath& p, const Vector3& start, const Vector3& end, float maxDistance);

private:
    enum { INVALID_NODE = 0xFFFF };
    void reversePath();
    void outputPath(ImpPath& p, float modifier, const Vector3& start, const Vector3& end);

    ArrayMapper                       m_clusters;
    ArrayMapper                       m_extClusters;
    ArrayMapper                       m_clusterPortals;
    ArrayMapper                       m_extClusterPortals;
    ConnectTraversal<ClusterPathNode> m_traverse;
    uint16_t*                         m_sources;
    uint16_t                          m_startNodeIdx;
    uint16_t                          m_endNodeIdx;
};

inline bool addGateCost(QueryContext* q, const Portal& portal, float& dist, float& modifier)
{
    if (!portal.isUser())
        return true;

    const float* gateCosts = q->getState()->getGateCosts();
    if (!gateCosts)
        return true;

    float gateCost = q->getGateCost(portal);
    if (!q->getState()->isGateCostAdditive())
    {
        if (gateCost < 1.0f)
        {
            q->setError(3);
            return false;
        }
        modifier *= gateCost;
        dist *= gateCost;
    }
    else
    {
        if (gateCost < 0.0f)
        {
            q->setError(3);
            return false;
        }
        dist += gateCost;
    }

    return true;
}

inline bool isLinkActive(QueryContext* q, const Portal& link)
{
    if (link.isOutside())
        return false;

    if (link.isUser())
        return q->isGateOpen(link);

    return true;
}

// src: PDB 1.10.155
void PathFinder::find(ImpPath& p, const Vector3& start, const Vector3& end, float maxDistance)
{
    int endCluster = m_query->findCluster(end);
    int endTome = m_query->getDefaultTome().getIndex();
    int startCluster = m_query->findCluster(start);

    if (startCluster == -1 || endCluster == -1)
    {
        m_query->setError(5);
        return;
    }

    if (maxDistance < 0.0f)
        maxDistance = FLT_MAX;

    MappedTome mappedTome = m_query->getDefaultTome();

    m_traverse.reset();
    m_traverse.updateNode(ClusterPathNode(m_startNodeIdx, 1.0f), 0.0f);
    m_sources[m_startNodeIdx] = INVALID_NODE;

    while (!m_traverse.isEmpty())
    {
        float accumulatedDist;
        ClusterPathNode n = m_traverse.removeFirst(accumulatedDist);
        if (n.index == m_endNodeIdx)
        {
            reversePath();
            outputPath(p, n.modifier, start, end);
            return;
        }

        Vector3 source;
        int currentCluster;

        if (n.index == m_startNodeIdx)
        {
            source = start;
            currentCluster = startCluster;
            m_clusters.setArray(mappedTome.getTome()->getClusterNodes());
            m_extClusters.setArray(mappedTome.getExtClusterNodes());
            m_clusterPortals.setArray(mappedTome.getTome()->getClusterPortals());
            m_extClusterPortals.setArray(mappedTome.getExtPortals());
        }
        else
        {
            int tomeIdx = m_query->getState()->findTomeByClusterPortal(n.index);

            int oldIdx = mappedTome.getIndex();
            if (tomeIdx != mappedTome.getIndex())
            {
                m_query->getState()->mapTome(mappedTome, tomeIdx);
                m_clusterPortals.setArray(mappedTome.getTome()->getClusterPortals());
                m_extClusterPortals.setArray(mappedTome.getExtPortals());
            }

            int localIdx = mappedTome.mapGlobalClusterPortal(n.index);
            bool isExternal = localIdx >= mappedTome.getTome()->getNumClusterPortals();
            Portal currentPortal;

            if (isExternal)
                m_extClusterPortals.get(currentPortal, localIdx - mappedTome.getTome()->getNumClusterPortals());
            else
                m_clusterPortals.get(currentPortal, localIdx);

            tomeIdx = isExternal ? currentPortal.getTargetIndex() : mappedTome.getIndex();
            currentCluster = currentPortal.getTargetCluster();

            source = mappedTome.getTome()->Umbra_ImpTome_getClusterPortalCenter(currentPortal);

            if (tomeIdx != mappedTome.getIndex())
            {
                m_query->getState()->mapTome(mappedTome, tomeIdx);
                m_clusterPortals.setArray(mappedTome.getTome()->getClusterPortals());
                m_extClusterPortals.setArray(mappedTome.getExtPortals());
            }

            if (mappedTome.getIndex() != oldIdx)
            {
                m_clusters.setArray(mappedTome.getTome()->getClusterNodes());
                m_extClusters.setArray(mappedTome.getExtClusterNodes());
            }
        }

        if (currentCluster == endCluster && mappedTome.getIndex() == endTome)
        {
            ClusterPathNode target;
            target.index = m_endNodeIdx;
            target.modifier = n.modifier;
            float dist = accumulatedDist + target.modifier * (end - source).length();
            if (dist > maxDistance)
                continue;

            if (m_traverse.updateNode(target, dist))
                m_sources[target.index] = (uint16_t)n.index;

            if (m_traverse.getSize() >= UMBRA_OPENSET_LIMIT)
            {
                m_query->setError(2);
                return;
            }
        }
        else
        {
            ClusterNode clusterNode;
            ExtClusterNode extClusterNode;
            m_clusters.get(clusterNode, currentCluster);
            if (m_extClusters.getCount())
                m_extClusters.get(extClusterNode, currentCluster);

            for (int i = 0; i < clusterNode.getPortalCount() + extClusterNode.getPortalCount(); i++)
            {
                Portal targetPortal;
                ClusterPathNode target;
                target.modifier = n.modifier;
                if (i >= clusterNode.getPortalCount())
                {
                    int idx = i - clusterNode.getPortalCount() + extClusterNode.getPortalIndex();
                    m_extClusterPortals.get(targetPortal, idx);
                    target.index = mappedTome.mapLocalClusterPortal(mappedTome.getTome()->getNumClusterPortals() + idx);
                }
                else
                {
                    int idx = i + clusterNode.getPortalIndex();
                    m_clusterPortals.get(targetPortal, idx);
                    target.index = mappedTome.mapLocalClusterPortal(idx);
                }

                if (m_traverse.isNodeClosed(target))
                    continue;

                if (!isLinkActive(m_query, targetPortal))
                    continue;

                Vector3 center = mappedTome.getTome()->Umbra_ImpTome_getClusterPortalCenter(targetPortal);
                float dist = accumulatedDist + n.modifier * (center - source).length();

                if (!addGateCost(m_query, targetPortal, dist, target.modifier))
                    return;

                if ((end - center).length() + dist > maxDistance)
                    continue;

                if (m_traverse.updateNode(target, dist))
                    m_sources[target.index] = (uint16_t)n.index;

                if (m_traverse.getSize() >= UMBRA_OPENSET_LIMIT)
                {
                    m_query->setError(2);
                    return;
                }
            }
        }
    }

    m_query->setError(8);
}

} // namespace Umbra
}   // namespace ns_Umbra_PathFinder_find

// @f4 0x14290e060
struct AllocBuffer {
    uint64_t limit;
    void* data;
};

extern "C" uint32_t Umbra_ImpTome_getNumClusterPortals();
extern "C" void Umbra_StatsAlloc_allocate(AllocBuffer* buffer, size_t size, bool flag);

// src: PC_PDB_2019 0x14290e060
void* Umbra_PathFinder_getMemoryRequirement()
{
    AllocBuffer buffer;
    int count = (int)Umbra_ImpTome_getNumClusterPortals() + 2;
    buffer.limit = 0x7fffffff;
    buffer.data = nullptr;
    Umbra_StatsAlloc_allocate(&buffer, 0x44, false);
    Umbra_StatsAlloc_allocate(&buffer, 0x5ed8, false);
    Umbra_StatsAlloc_allocate(&buffer, (size_t)(((count + 0x1f) >> 5) * 2) * 4 + 0x10, false);
    Umbra_StatsAlloc_allocate(&buffer, 0x690, false);
    Umbra_StatsAlloc_allocate(&buffer, (size_t)count * 2 + 0x10, false);
    return buffer.data;
}

// @f4 0x14290ec20
namespace ns_Umbra_PathFinder_outputPath {
namespace Umbra {
struct Vector3 {
  float x, y, z;
  float lengthSquared() const { return x * x + y * y + z * z; }
  float distance(const Vector3 &p) const {
    Vector3 delta = {x - p.x, y - p.y, z - p.z};
    return sqrtf(delta.lengthSquared());
  }
};
struct Portal {
  unsigned flags, depth, horizontal, vertical;
  Portal() : flags(0), depth(0), horizontal(0), vertical(0) {}
  static inline unsigned gateBit(unsigned flags) {
    return (static_cast<unsigned char>(flags >> 27) & 1);
  }
};
struct PortalRange {
  uint64_t packed;
  int first() const { return static_cast<int>(packed); }
  int count() const { return static_cast<int>(packed >> 32); }
};
struct Cluster {
  unsigned words[5];
  PortalRange portals() const {
    PortalRange range;
    memcpy(&range, words, sizeof(range));
    return range;
  }
};

struct ImpTome {
  unsigned version, checksum, byteSize, metadata[2];
  Vector3 minimum, maximum;
  unsigned spatialIndex[17];
  unsigned gateVertices, gateVertexCount, gateIndices;
  int numClusters;
  unsigned clusterOffset, portalOffset;
  unsigned objectTables[10];
  int numTomes, hasPortalStarts;
  unsigned portalStartsOffset;
  template <class T> const T *at(unsigned offset) const {
    return reinterpret_cast<const T *>(reinterpret_cast<const char *>(this) + offset);
  }
  int portalCount() const;
  Vector3 getClusterPortalCenter(const Portal &) const;
};
__forceinline int ImpTome::portalCount() const {
  if (hasPortalStarts)
    return at<int>(portalStartsOffset)[numTomes];
  const Cluster *array = at<Cluster>(clusterOffset);
  ptrdiff_t index = numClusters;
  Cluster last = *(array + index - 1);
  return last.portals().first() + last.portals().count();
}

struct TomeContext {
  unsigned indices[4], gateMap, externalClusters, externalPortals;
};
struct DataArray {
  const char *base;
  struct Layout {
    unsigned offset;
    int stride, count;
  } layout;
  DataArray() : base(0) {
    layout.offset = 0;
    layout.stride = sizeof(Portal);
    layout.count = 0;
  }
  const char *pointer() const {
    if (!layout.offset)
      return 0;
    return base + layout.offset;
  }
  DataArray(const DataArray &source) { *this = source; }
};
struct MappedTome {
  struct IndexPair {
    int index, slot;
    IndexPair() : index(-1) {}
  } location;
  const TomeContext *context;
  const ImpTome *tome;
  const char *externalBase;
  struct StartIndices {
    int cluster, portal;
  } start;
  struct Counts {
    int portal, tile;
  } count;
  DataArray portals() const {
    int count = tome->portalCount();
    DataArray array;
    array.base = reinterpret_cast<const char *>(tome);
    array.layout.offset = tome->portalOffset;
    array.layout.stride = sizeof(Portal);
    array.layout.count = count;
    return array;
  }
  DataArray external() const {
    if (!context)
      return DataArray();
    DataArray array;
    array.base = externalBase;
    array.layout.offset = context->externalPortals;
    array.layout.stride = sizeof(Portal);
    array.layout.count = count.portal - tome->portalCount();
    return array;
  }
  unsigned localPortal(unsigned id) const {
    if (context)
      id -= start.portal;
    return id;
  }
};
class QueryState {
public:
  char resources[32];
  float *gateCosts;
  bool useGateCosts;
  char runtime[0xb0 - 0x29];
  MappedTome defaultTome;
  int findTomeByClusterPortal(int);
};
struct QueryContext {
  QueryState *state;
};
struct PortalReader {
  const char *data;
  char cache[24];
  int stride;
  int cacheRange[2];
  int count;
  char mapping[8];
  void setArray(const DataArray &array) {
    const char *p = array.pointer();
    count = array.layout.count;
    data = p;
  }
  const Portal &get(ptrdiff_t index) const {
    return *reinterpret_cast<const Portal *>(data + index * stride);
  }
};
struct PathSearch {
  QueryContext *context;
  QueryState &queryState() const { return *context->state; }
  char state[0x78];
  PortalReader portals, external;
  char searchNodes[0x5ec8 - 0xf0];
  unsigned short *previous;
  unsigned short endNode, startNode;
};
struct PathNode {
  Vector3 pos;
  int portal;
  float distance;
  unsigned reserved[3];
};
struct Path {
  PathNode *nodes;
  int capacity, size;
  __forceinline void append(const Vector3 &p, int portal, float distance) {
    union AlignedRecord {
      PathNode node;
      __m128 lanes[2];
    };
    AlignedRecord temp = {{p, portal, distance, {0, 0, 0}}};
    if (size < capacity) {
      PathNode &dst = nodes[size];
      dst = temp.node;
    }
    ++size;
  }
};
extern void Umbra_QueryState_mapTome(QueryState *, MappedTome &, int);
extern float Umbra_QueryContext_getGateCost(QueryContext *, const Portal &);
}
using namespace Umbra;

void Umbra_PathFinder_outputPath(PathSearch *search, Path &path, float scale, const Vector3 &start,
                   const Vector3 &end) {
  float distance = 0;
  Vector3 position = start;
  int node = search->endNode;
  path.append(start, -1, 0);
  MappedTome mapped = search->queryState().defaultTome;
  for (node = search->previous[node]; node != search->startNode; node = search->previous[node]) {
    int tome = search->queryState().findTomeByClusterPortal(node);
    if (tome != mapped.location.index) {
      Umbra_QueryState_mapTome(&search->queryState(), mapped, tome);
      search->portals.setArray(mapped.portals());
      search->external.setArray(mapped.external());
    }
    int local = mapped.localPortal(node);
    int internalCount = mapped.tome->portalCount();
    Portal portal;
    if (local >= internalCount)
      portal = search->external.get(ptrdiff_t(local) - mapped.tome->portalCount());
    else
      portal = search->portals.get(local);
    unsigned gateFlags = portal.flags;
    Vector3 center = mapped.tome->getClusterPortalCenter(portal);
    distance += center.distance(position) * scale;
    if (Portal::gateBit(gateFlags) && search->queryState().gateCosts &&
        search->queryState().useGateCosts)
      distance += Umbra_QueryContext_getGateCost(search->context, portal);
    const Vector3 pathPosition = center;
    path.append(pathPosition, node, distance);
    position = pathPosition;
  }
  path.append(end, -1, distance + end.distance(position) * scale);
}
}   // namespace ns_Umbra_PathFinder_outputPath

// @f4 0x14290f4e0
struct FreeListOwner {
    uint8_t unk0000[0x5EC8];
    uint16_t* links;
    uint8_t unk5ED0[2];
    uint16_t head;
};

void Umbra_PathFinder_reversePath(FreeListOwner* owner)
{
    uint16_t current = owner->head;
    uint16_t next = owner->links[current];

    if (next != 0xFFFF) {
        do {
            uint16_t link = owner->links[next];
            owner->links[next] = current;
            current = next;
            next = link;
        } while (next != 0xFFFF);
    }

    owner->links[owner->head] = 0xFFFF;
}
