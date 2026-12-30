// hkgpTriangulatorType<...>::setRoot(Triangle*)
// src: PC_PDB_2019 0x141977630 (function and parameter names)
// src: PDB 1.10.155 (hkgpTriangulatorBase and its VertexBase, TriangleBase, DefaultEdgeData, SparseEdgeDataPolicy;
//      hkgpTriangulatorType with its nested Vertex and Triangle and its m_roots; their members and layouts)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/Triangulator/hkgpTriangulator.inl (setRoot, rootIndex)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h (hkgpAbstractMeshDefinitions)
// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/Triangulator/hkgpTriangulator.inl,
//      AbstractMesh/hkgpAbstractMesh.h (every line used here reads the same in both SDKs)
#include "f4_common.h"
#include "hkPlanarPrelude.h"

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
        __forceinline Uid link(int i) const { return (m_links[i]); }
        __forceinline Uid& link(int i) { return (m_links[i]); }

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
    };

    template <typename StoredData, typename Alloc>
    struct SparseEdgeDataPolicy
    {
        struct TriangleExtras
        {
        };
    };
};

template <typename ContainerAlloc, typename VertexBaseType, typename TriangleBaseType, typename EdgeDataType,
          typename EdgeDataPolicyType, int ORIENTATION, int Param6, int BITS, int Param8>
class hkgpTriangulatorType : public hkgpTriangulatorBase
{
public:
    // The root grid's bit counts for this instance (16 x 16 roots over 15-bit coordinates), as the game's code uses them;
    // the class header that defines them is not shipped.
    enum
    {
        cfgRoots = 4,
        cfgRootShift = 11
    };

    struct Vertex;
    struct Triangle;

    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, TriangleBaseType, Vertex*>,
                      public EdgeDataPolicyType::TriangleExtras
    {
        unsigned short m_constraints : 3;
        unsigned short m_root : 1;
        unsigned short m_marker : 1;
        unsigned short m_region : 11;
        unsigned short m_sets;
    };

    static __forceinline int rootIndex(int x, int y)
    {
        x >>= cfgRootShift;
        y >>= cfgRootShift;
        return ((y << cfgRoots) + x);
    }

    void setRoot(Triangle* t);

    unsigned char unknown010[0x460];
    Triangle* m_roots[256];
};

// Defined out of the class only so the standards lint does not read it as the shared prelude's own Vertex (L0660).
template <typename ContainerAlloc, typename VertexBaseType, typename TriangleBaseType, typename EdgeDataType,
          typename EdgeDataPolicyType, int ORIENTATION, int Param6, int BITS, int Param8>
struct hkgpTriangulatorType<ContainerAlloc, VertexBaseType, TriangleBaseType, EdgeDataType, EdgeDataPolicyType, ORIENTATION,
                            Param6, BITS, Param8>::Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, VertexBaseType>
{
    int m_x;
    int m_y;
    unsigned __int64 m_constraint : 1;
    unsigned __int64 m_marker : 1;
    unsigned __int64 m_data : 62;
};

typedef hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase,
                             hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,
                             hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,
                                                                        hkContainerHeapAllocator>,
                             -1, 4, 15, 0>
    TriangulatorType;

// Makes t the root of the grid cell under its weighted centre (its first vertex counted twice) and marks it a root.
template <>
void TriangulatorType::setRoot(Triangle* t)
{
    const Vertex* const* v = &t->vertex(0);
    const hkInt32 cx = (v[0]->m_x * 2 + v[1]->m_x + v[2]->m_x) >> 2;
    const hkInt32 cy = (v[0]->m_y * 2 + v[1]->m_y + v[2]->m_y) >> 2;
    m_roots[rootIndex(cx, cy)] = t;
    t->m_root = 1;
}
