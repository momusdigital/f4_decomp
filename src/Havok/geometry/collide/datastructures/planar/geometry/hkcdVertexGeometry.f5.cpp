// Functions of Havok/geometry/collide/datastructures/planar/geometry/hkcdVertexGeometry in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkcdPlanarEntityDebugger.h"
#include "types/hkKeyPair.h"

// @f4 0x141fde410  Havok/geometry/collide/datastructures/planar/geometry/hkcdVertexGeometry.cpp:566
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectordConstants")
// src: PC_PDB_2019 0x141fde410 (names of locals, unit flags)
// src: Havok 2013.2 hkcdVertexGeometry.cpp:546 hkcdVertexGeometry::weldVertices (structure, names); the game's build welds through
//      hkcdPlanarGeometryWeldUtil::getPotentiallyCollidingPoints and hkUnionFind, as its calls and the PDB locals show
// src: Havok 2014.1.0 hkUnionFind.h, hkLocalBuffer.h, hk1AxisSweep.h (hkKeyPair), hkcdPlanarGeometryWeldUtil.h,
//      hkcdPlanarGeometryPlanesCollection.h/.inl (getPlane)
#define g_vectordConstants g_vectordConstants_2
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif



// src: Havok 2014.1.0 hkLocalBuffer.h
template <typename T>
class hkFixedArray
{
    public:
        __forceinline T& operator[] (int i) { return m_data[i]; }
        __forceinline const T& operator[] (int i) const { return m_data[i]; }

        __forceinline hkFixedArray(T* t, int n) : m_data(t) {}

    protected:
        __forceinline hkFixedArray() {}

        hkPadSpu<T*> m_data;
        hkPadSpu<int> m_size;
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
    public:
        __forceinline hkLocalBuffer(int n, const char* what = 0);
        __forceinline ~hkLocalBuffer();
};

// src: Havok 2014.1.0 hkLocalBuffer.h (hkLocalBuffer constructor and destructor)
template <typename T>
__forceinline hkLocalBuffer<T>::hkLocalBuffer(int capacity, const char* what)
{
    this->m_data = hkAllocateStack<T>(capacity);
    this->m_size = capacity;
}

// src: Havok 2014.1.0 hkLocalBuffer.h
template <typename T>
__forceinline hkLocalBuffer<T>::~hkLocalBuffer()
{
    hkDeallocateStack(this->m_data.val(), this->m_size);
}

// src: Havok 2014.1.0 hkUnionFind.h
class hkUnionFind
{
    public:
        typedef hkFixedArray<int> IntArray;

        hkUnionFind(IntArray& parents, int numElements);
        ~hkUnionFind() {}

        __forceinline void beginAddEdges() { m_isCollapsed = 0; }
        void addEdge(int i1, int i2);
        __forceinline void endAddEdges() {}
        hkResult assignGroups(hkArray<int>& elementsPerGroup);
        hkResult sortByGroupId(const hkArray<int>& elementsPerGroup, hkArray<int>& orderedGroups) const;
        int findRootOfNode(int i);

        IntArray& m_parents;
        int m_numNodes;
        hkBool32 m_isCollapsed;
        int m_numRoots;
};

// src: Havok 2014.1.0 hkcdPlanarGeometryWeldUtil.h
class hkcdPlanarGeometryWeldUtil
{
    public:
        static void getPotentiallyCollidingPoints(hkArray<hkIntVector>& m_points, hkUint32 tolerance, hkArray<hkKeyPair>& pairs);
};

// src: Havok 2014.1.0 hkcdPlanarGeometryPlanesCollection.h/.inl
class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
    public:
        typedef hkcdPlanarGeometryPrimitives::Plane Plane;
        typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

        __forceinline void getPlane(PlaneId planeId, Plane& planeOut) const
        {
            const int idx = planeId.value() & (~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG);
            const Plane& p = m_planes[idx];

            if ( planeId.value() & hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG )
            {
                planeOut.setOpposite(p);
            }
            else
            {
                planeOut = p;
            }
        }

        hkVector4f m_offsetAndScale;
        hkArray<Plane> m_planes;
};

// src: Havok 2013.2 hkcdPlanarEntity.h
class hkcdPlanarEntity : public hkReferencedObject
{
    public:
        typedef hkcdPlanarGeometryPrimitives::Plane Plane;
        typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

        hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;   // 0x10
};

// src: Havok 2013.2 hkcdVertexGeometry.h
class hkcdVertexGeometry : public hkcdPlanarEntity
{
    public:
        struct Vertex
        {
            __forceinline hkIntVector& accessPlanes() { return m_planes; }
            __forceinline const hkIntVector& getPlanes() const { return m_planes; }
            __forceinline hkIntVector& accessPosition() { return m_pos; }
            __forceinline const hkIntVector& getPosition() const { return m_pos; }

            hkIntVector m_planes;   // 0x0
            hkIntVector m_pos;      // 0x10
        };

        void weldVertices();
        void remapVertices(const hkArray<int>& vtxRemap);   // 0x141fe19f0

        hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;   // 0x18
        hkArray<Vertex> m_vertices;                              // 0x20
};

// src: Havok 2013.2 hkcdVertexGeometry.cpp:44-125 (namespace hkcdVertexGeometryImpl, verticesCoincide)
namespace hkcdVertexGeometryImpl
{
    typedef hkcdPlanarEntity::Plane             Plane;
    typedef hkcdPlanarEntity::PlaneId           PlaneId;
    typedef hkcdPlanarGeometryPlanesCollection  PlanesCollection;

    //
    //	Returns true if two vertices coincide

    static __forceinline hkBool32 __cdecl verticesCoincide(const PlanesCollection* geomPlanes, hkIntVectorParameter planeIdsA, hkIntVectorParameter planeIdsB)
    {
        // Get planes of A
        Plane planesA[3];
        geomPlanes->getPlane(PlaneId(planeIdsA.getComponent<0>()), planesA[0]);
        geomPlanes->getPlane(PlaneId(planeIdsA.getComponent<1>()), planesA[1]);
        geomPlanes->getPlane(PlaneId(planeIdsA.getComponent<2>()), planesA[2]);

        // Get planes of B
        Plane planesB[3];
        geomPlanes->getPlane(PlaneId(planeIdsB.getComponent<0>()), planesB[0]);
        geomPlanes->getPlane(PlaneId(planeIdsB.getComponent<1>()), planesB[1]);
        geomPlanes->getPlane(PlaneId(planeIdsB.getComponent<2>()), planesB[2]);

        // Point A must be coplanar on all 3 planes of B in order for A == B.
        return hkcdPlanarGeometryPredicates::coplanar(planesA[0], planesA[1], planesA[2], planesB, 3);
    }
}

//
//	Welds all other vertices

void hkcdVertexGeometry::weldVertices()
{
    // Compute plane intersections
    const int numSrcVerts = m_vertices.getSize();
    // Q14: vHalf is loaded once at function entry to match the game's single replicated 0.5 constant
    // kept live in a register across the intersection loop (approximateIntersectionFast rounds by +0.5).
    hkVector4d vHalf;   vHalf.setAll(hkSimdDouble64::getConstant<HK_QUADREAL_INV_2>());
    hkArray<hkIntVector> intersections;
    intersections.setSize(numSrcVerts);

    for (int k = numSrcVerts - 1; k >= 0; k--)
    {
        // Get planes
        const hkIntVector& srcVtx = m_vertices[k].getPlanes();

        Plane planes[3];
        m_planes->getPlane(PlaneId(srcVtx.getComponent<0>()), planes[0]);
        m_planes->getPlane(PlaneId(srcVtx.getComponent<1>()), planes[1]);
        m_planes->getPlane(PlaneId(srcVtx.getComponent<2>()), planes[2]);

        // Estimate the intersection and round it to the nearest integer
        // Q14: inner scope matches the game's stack-slot reuse between getPlane's temporaries and vD.
        {
            hkVector4d vD;
            hkcdPlanarGeometryPredicates::approximateIntersectionFast(planes, vD);
            vD.add(vHalf);

            hkIntVector vI;
            vI.setConvertF32toS32(vD);
            vI.setComponent<3>(srcVtx.getComponent<3>());
            intersections[k] = vI;
        }
    }

    // Collect the pairs of vertices close enough to be welded
    hkArray<hkKeyPair> pairs;
    hkcdPlanarGeometryWeldUtil::getPotentiallyCollidingPoints(intersections, 4, pairs);

    // Group the vertices that are actually coincident
    hkLocalBuffer<int> parents(numSrcVerts);
    hkUnionFind unionBuilder(parents, numSrcVerts);
    unionBuilder.beginAddEdges();
    for (int k = pairs.getSize(); --k >= 0;)
    {
        const int vA = pairs[k].m_keyA;
        const int vB = pairs[k].m_keyB;

        if ( unionBuilder.findRootOfNode(vA) != unionBuilder.findRootOfNode(vB) )   // the compiler calls for vB first
        {
            const hkIntVector planesA = m_vertices[vA].getPlanes();
            const hkIntVector planesB = m_vertices[vB].getPlanes();
            if ( hkcdVertexGeometryImpl::verticesCoincide(m_planes, planesA, planesB) )
            {
                unionBuilder.addEdge(vA, vB);
            }
        }
    }
    unionBuilder.endAddEdges();

    hkArray<int> numElemsInGroup;
    hkArray<int> groupVtxIds;
    hkArray<int> vtxRemap;
    unionBuilder.assignGroups(numElemsInGroup);
    unionBuilder.sortByGroupId(numElemsInGroup, groupVtxIds);
    vtxRemap.setSize(numSrcVerts);

    // Create one vertex per group
    const int numGroups = numElemsInGroup.getSize();
    hkArray<Vertex> verticesOut;
    verticesOut.setSize(numGroups);
    for (int base = 0, gi = 0; gi < numGroups; gi++)   // base initialized before gi to match initialization order
    {
        Vertex& nv = verticesOut[gi];
        nv.accessPlanes()   = m_vertices[groupVtxIds[base]].getPlanes();
        nv.accessPosition() = intersections[groupVtxIds[base]];

        for (int k = 0; k < numElemsInGroup[gi]; k++)
        {
            vtxRemap[groupVtxIds[base + k]] = gi;
        }
        base += numElemsInGroup[gi];
    }

    // Remap vertices
    m_vertices.swap(verticesOut);
    remapVertices(vtxRemap);

    // Store vertex index in the .w components, for further welding ops
    for (int vi = verticesOut.getSize() - 1; vi >= 0; vi--)
    {
        verticesOut[vi].accessPlanes().setComponent<3>(vi);
    }
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectordConstants")
