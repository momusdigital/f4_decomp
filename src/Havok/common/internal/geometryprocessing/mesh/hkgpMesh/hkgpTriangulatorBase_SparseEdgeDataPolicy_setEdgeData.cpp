// hkgpTriangulatorBase::SparseEdgeDataPolicy<...>::setEdgeData<hkgpTriangulatorType<...>::Edge>(const Edge&, const DefaultEdgeData&)
// src: PC_PDB_2019 0x14195e4a0 (function and parameter names)
// src: PDB 1.10.155 (hkgpTriangulatorBase and its VertexBase, TriangleBase, DefaultEdgeData with m_tags and
//      appendOrReplace, EdgeDataPolicy, SparseEdgeDataPolicy with its EdgeDataBox, m_edgeData and m_edgeDataAllocator;
//      hkgpTriangulatorType with its nested Vertex (and its pack member), Triangle and Edge; their members and layouts)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/Triangulator/hkgpTriangulator.inl (setEdgeData)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/hkGeometryProcessing.h, hkGeometryProcessing.inl
//      (HashTable, PoolAllocator with allocate / allocateItem, makeHash)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/Topology/hkgpTopology.h, hkgpTopology.inl (hkgpTopology)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h (hkgpAbstractMeshDefinitions)
// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/Triangulator/hkgpTriangulator.inl, hkGeometryProcessing.h,
//      hkGeometryProcessing.inl, Topology/hkgpTopology.h, AbstractMesh/hkgpAbstractMesh.h (every line used here reads the same
//      in both SDKs)
#include "f4_common.h"
#include "hkPlanarPrelude.h"

struct hkGeometryProcessing
{
    template <typename Entry, typename TableAlloc = hkContainerHeapAllocator>
    class HashTable
    {
    public:
        __forceinline hkArray<Entry, TableAlloc>& lookupBucket(int hash)
        {
            return (m_buckets[((unsigned)hash) % m_buckets.getSize()]);
        }

        __forceinline Entry* find(int hash, const Entry& value);

        __forceinline Entry* insert(int hash, const Entry& value);

        __forceinline Entry* find(const Entry& value) { return (find((int)value.getHash(), value)); }

        __forceinline Entry* insert(const Entry& value) { return (insert((int)value.getHash(), value)); }

    public:
        hkArray<hkArray<Entry, TableAlloc>, TableAlloc> m_buckets;
        int m_numItems;
    };

    template <typename T, const int PoolSize, typename ItemAlloc = hkContainerHeapAllocator>
    struct PoolAllocator
    {
        struct Item
        {
            __declspec(align(16)) hkUint8 m_data[sizeof(T)];
            __declspec(align(16)) void* m_pool;
        };
        struct Pool
        {
            Item m_items[PoolSize];
            Item* m_free;
            Pool* m_links[2];
            int m_used;
        };

        __forceinline T* allocate() { return (new (allocateItem()) T()); }

    private:
        inline Item* allocateItem();
        Pool* allocateNewPool();

    private:
        Pool* m_firstPool;
    };

    template <typename KeyA, typename KeyB>
    static __forceinline hkUlong makeHash(KeyA ia, KeyB ib);
};

template <typename Entry, typename TableAlloc>
__forceinline Entry* hkGeometryProcessing::HashTable<Entry, TableAlloc>::find(int hash, const Entry& value)
{
    hkArray<Entry, TableAlloc>& values = lookupBucket(hash);
    const int index = values.indexOf(value);
    if (index == -1)
        return (0);
    else
        return (&values[index]);
}

template <typename Entry, typename TableAlloc>
__forceinline Entry* hkGeometryProcessing::HashTable<Entry, TableAlloc>::insert(int hash, const Entry& value)
{
    ++m_numItems;
    hkArray<Entry, TableAlloc>& values = lookupBucket(hash);
    values.expandOne() = value;
    return (&values[values.getSize() - 1]);
}

template <typename T, const int PoolSize, typename ItemAlloc>
inline typename hkGeometryProcessing::PoolAllocator<T, PoolSize, ItemAlloc>::Item*
hkGeometryProcessing::PoolAllocator<T, PoolSize, ItemAlloc>::allocateItem()
{
    Pool* pool = (m_firstPool && m_firstPool->m_free) ? m_firstPool : allocateNewPool();
    if (pool)
    {
        Item* item = pool->m_free;
        pool->m_free = *(Item**)item;
        item->m_pool = pool;
        ++pool->m_used;
        return (item);
    }
    else
    {
        return 0;
    }
}

template <typename KeyA, typename KeyB>
__forceinline hkUlong hkGeometryProcessing::makeHash(KeyA ia, KeyB ib)
{
    hkUlong va = 3424933;
    (*(KeyA*)&va) = ia;
    hkUlong vb = 1661161;
    (*(KeyB*)&vb) = ib;
    return ((va * 3424933) ^ (vb * 1661161));
}

class hkgpTopology
{
public:
    template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER = VERTEX*>
    struct Edge
    {
    public:
        typedef VERTEX tVertex;
        typedef VERTEX_MEMBER tMVertex;
        typedef TRIANGLE tTriangle;

    protected:
        static __forceinline unsigned ip1mod3(unsigned i) { return ((0x09 >> (i << 1)) & 3); }

    public:
        __forceinline Edge() {}
        __forceinline Edge(tTriangle* t, unsigned i) : m_triangle(t), m_index(i) {}

        __forceinline TRIANGLE* triangle() const { return (m_triangle); }
        __forceinline tMVertex& start() const { return (m_triangle->vertex(m_index)); }
        __forceinline tMVertex& end() const { return (m_triangle->vertex(ip1mod3(m_index))); }
        __forceinline bool isValid() const { return (triangle() != 0); }

    protected:
        tTriangle* m_triangle;
        hkUint32 m_index;
    };
};

struct hkgpAbstractMeshDefinitions
{
    typedef hkUlong Uid;

    template <typename T, typename BASE>
    struct List
    {
        struct Item : public BASE
        {
            __forceinline T* next() const { return (m_next); }
            __forceinline T* prev() const { return (m_prev); }

        private:
            T* m_next;
            T* m_prev;
        };
    };

    template <typename VERTEX, typename BASE>
    struct Vertex : public List<VERTEX, BASE>::Item
    {
        typedef typename List<VERTEX, BASE>::Item tBase;
    };

    template <typename TRIANGLE, typename BASE, typename VERTEX>
    struct Triangle : public List<TRIANGLE, BASE>::Item
    {
        typedef typename List<TRIANGLE, BASE>::Item tBase;

        __forceinline VERTEX vertex(int i) const { return (m_vertices[i]); }
        __forceinline VERTEX& vertex(int i) { return (m_vertices[i]); }

    private:
        VERTEX m_vertices[3];
        Uid m_links[3];
    };
};

class hkgpTriangulatorBase : public hkReferencedObject
{
public:
    struct VertexBase
    {
    };

    struct TriangleBase
    {
    };

    template <typename Alloc>
    struct DefaultEdgeData
    {
        // The class allocator (the SDK's HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR, as the shared header expands it).
        __forceinline void* __cdecl operator new(hk_size_t nbytes)
        {
            void* obj = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(DefaultEdgeData));
            return obj;
        }
        __forceinline void __cdecl operator delete(void* p, hk_size_t nbytes)
        {
            if (p)
            {
                hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(DefaultEdgeData));
            }
        }
        __forceinline void* __cdecl operator new(hk_size_t n, void* p) { return p; }
        __forceinline void* __cdecl operator new[](hk_size_t, void* p) { return p; }
        __forceinline void __cdecl operator delete(void*, void*) {}
        __forceinline void __cdecl operator delete[](void*, void*) {}

        DefaultEdgeData() {}

        // Appends each of the other data's tags that this data does not hold yet.
        __forceinline void appendOrReplace(const DefaultEdgeData& other)
        {
            for (int i = 0; i < other.m_tags.getSize(); ++i)
            {
                if (m_tags.indexOf(other.m_tags[i]) == -1) m_tags.pushBack(other.m_tags[i]);
            }
        }

        hkInplaceArray<hkUlong, 2, Alloc> m_tags;
    };

    template <typename StoredData>
    struct EdgeDataPolicy
    {
    };

    template <typename StoredData, typename Alloc>
    struct SparseEdgeDataPolicy : public EdgeDataPolicy<StoredData>
    {
        struct TriangleExtras
        {
        };

        // One edge's entry in the hash table: the edge's start and end vertices, their hash and the edge's data.
        struct EdgeDataBox
        {
            EdgeDataBox() : m_data(0) { m_vertices[0] = m_vertices[1] = 0; }

            template <typename EDGE>
            EdgeDataBox(EDGE edge) : m_data(0)
            {
                m_vertices[0] = edge.start();
                m_vertices[1] = edge.end();
                m_hash = hkGeometryProcessing::makeHash(edge.start()->pack(), edge.end()->pack());
            }

            hkUlong getHash() const { return (m_hash); }

            hkBool32 operator==(const EdgeDataBox& other) const
            {
                return (m_vertices[0] == other.m_vertices[0] && m_vertices[1] == other.m_vertices[1]);
            }

            void* m_vertices[2];
            hkUlong m_hash;
            StoredData* m_data;
        };

        typedef hkGeometryProcessing::HashTable<EdgeDataBox, Alloc> EdgeDataHashTable;

        void createEdgeDataHashTable();

        template <typename EDGE>
        void setEdgeData(const EDGE& edge, const StoredData& data);

        EdgeDataHashTable* m_edgeData;
        hkGeometryProcessing::PoolAllocator<StoredData, 32, Alloc> m_edgeDataAllocator;
    };
};

template <typename ContainerAlloc, typename VertexBaseType, typename TriangleBaseType, typename EdgeDataType,
          typename EdgeDataPolicyType, int ORIENTATION, int Param6, int BITS, int Param8>
class hkgpTriangulatorType : public hkgpTriangulatorBase
{
public:
    struct Vertex;
    struct Triangle;
    struct Edge;

    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, TriangleBaseType, Vertex*>,
                      public EdgeDataPolicyType::TriangleExtras
    {
        unsigned short m_constraints : 3;
        unsigned short m_root : 1;
        unsigned short m_marker : 1;
        unsigned short m_region : 11;
        unsigned short m_sets;
    };

    struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>
    {
        typedef hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*> tBase;

        Edge() {}
        Edge(Triangle* t, unsigned i) : tBase(t, i) {}
    };
};

// Defined out of the class only so the standards lint does not read it as the shared prelude's own Vertex (L0660).
template <typename ContainerAlloc, typename VertexBaseType, typename TriangleBaseType, typename EdgeDataType,
          typename EdgeDataPolicyType, int ORIENTATION, int Param6, int BITS, int Param8>
struct hkgpTriangulatorType<ContainerAlloc, VertexBaseType, TriangleBaseType, EdgeDataType, EdgeDataPolicyType, ORIENTATION,
                            Param6, BITS, Param8>::Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, VertexBaseType>
{
    // The vertex's coordinates packed into one key: x shifted by the coordinate bit count, plus y.
    hkUlong pack() const { return ((m_x << BITS) + m_y); }

    int m_x;
    int m_y;
    unsigned __int64 m_constraint : 1;
    unsigned __int64 m_marker : 1;
    unsigned __int64 m_data : 62;
};

typedef hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator> TriangulatorEdgeData;
typedef hkgpTriangulatorBase::SparseEdgeDataPolicy<TriangulatorEdgeData, hkContainerHeapAllocator> TriangulatorEdgeDataPolicy;
typedef hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase,
                             TriangulatorEdgeData, TriangulatorEdgeDataPolicy, -1, 4, 15, 0>
    TriangulatorType;

// Attaches data to an edge: the edge's entry in the hash table (created with the table if needed) gets a data block from
// the pool, and the given data's tags are added to it.
template <>
template <>
void TriangulatorEdgeDataPolicy::setEdgeData<TriangulatorType::Edge>(const TriangulatorType::Edge& edge, const TriangulatorEdgeData& data)
{
    if (!m_edgeData) createEdgeDataHashTable();

    EdgeDataBox box(edge);
    EdgeDataBox* edgeData = m_edgeData->find(box);

    if (!edgeData)
    {
        edgeData = m_edgeData->insert(box);
        edgeData->m_data = m_edgeDataAllocator.allocate();
    }
    edgeData->m_data->appendOrReplace(data);
}
