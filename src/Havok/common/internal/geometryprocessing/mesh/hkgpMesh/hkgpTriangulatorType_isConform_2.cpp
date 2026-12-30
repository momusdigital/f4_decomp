// hkgpTriangulatorType<...>::isConform(const Vertex*, const Vertex*, const Vertex*, const Vertex*)
// src: PC_PDB_2019 0x141972410 (function and parameter names)
// src: PDB 1.10.155 (hkgpTriangulatorConformPredicate<1>; hkgpTriangulatorBase and its VertexBase, TriangleBase,
//      DefaultEdgeData, SparseEdgeDataPolicy; hkgpTriangulatorType with its nested Vertex; their members and layouts)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/Triangulator/hkgpTriangulator.inl (isConform, notInCircle)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h (hkgpAbstractMeshDefinitions)
// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/Triangulator/hkgpTriangulator.inl,
//      AbstractMesh/hkgpAbstractMesh.h (every line used here reads the same in both SDKs)
#include "f4_common.h"
#include "hkPlanarPrelude.h"

struct hkgpAbstractMeshDefinitions
{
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
    };
};

// The triangulator's in-circle (Delaunay) conformity test of a triangle a, b, c against a point p.
template <int Mode>
struct hkgpTriangulatorConformPredicate
{
    template <typename Triangulator, typename MeshVertex>
    static __forceinline hkBool32 isConform(Triangulator*, const MeshVertex* a, const MeshVertex* b, const MeshVertex* c,
                              const MeshVertex* p)
    {
        return Triangulator::notInCircle(a->m_x, a->m_y, b->m_x, b->m_y, c->m_x, c->m_y, p->m_x, p->m_y);
    }
};

template <typename ContainerAlloc, typename VertexBaseType, typename TriangleBaseType, typename EdgeDataType,
          typename EdgeDataPolicyType, int ORIENTATION, int Param6, int BITS, int Param8>
class hkgpTriangulatorType : public hkgpTriangulatorBase
{
public:
    typedef hkInt64 tBigInt;
    // The conformity predicate this instance uses (the game's code inlines the <1> instance's test here).
    typedef hkgpTriangulatorConformPredicate<1> ConformPredicate;

    struct Vertex;

    static __forceinline hkBool32 notInCircle(hkInt32 ax, hkInt32 ay, hkInt32 bx, hkInt32 by, hkInt32 cx, hkInt32 cy,
                                              hkInt32 dx, hkInt32 dy)
    {
        ax -= dx;
        ay -= dy;
        bx -= dx;
        by -= dy;
        cx -= dx;
        cy -= dy;
        const tBigInt d0 = (tBigInt)(ax * by - bx * ay);
        const tBigInt d1 = (tBigInt)(bx * cy - cx * by);
        const tBigInt d2 = (tBigInt)(cx * ay - ax * cy);
        const tBigInt l0 = (tBigInt)(ax * ax + ay * ay);
        const tBigInt l1 = (tBigInt)(bx * bx + by * by);
        const tBigInt l2 = (tBigInt)(cx * cx + cy * cy);
        return (hkBool32)(((l0 * d1 + l1 * d2 + l2 * d0) * (tBigInt)ORIENTATION) >= 0);
    }

    static hkBool32 isConform(const Vertex* a, const Vertex* b, const Vertex* c, const Vertex* p);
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

// a, b, c conform against p when the triangulator's conformity predicate says so (here the in-circle test).
template <>
hkBool32 TriangulatorType::isConform(const Vertex* a, const Vertex* b, const Vertex* c, const Vertex* p)
{
    return ConformPredicate::isConform((hkgpTriangulatorType*)0, a, b, c, p);
}