// hkcdVertexGeometryImpl::findEdgeLinesContainingVertex
// src: Havok 2013.2 hkcdVertexGeometry.cpp:189 (findEdgeLinesContainingVertex), adapted to the
//      game's collinearity section (shared-plane fast path + hkVector4d vD + 5-arg coplanar, per disasm);
//      Havok 2013.2 hkcdVertexGeometry.h/.inl (Vertex/Line/Edge/VPolygon/VPolygonCollection members),
//      hkcdPlanarGeometryPrimitivesCollection.h (Collection m_storage layout),
//      hkcdIntAabb.inl containsPoint, hkSort.h removeDuplicatesFromSortedList.
// src: PC_PDB_2019 0x141fe30d0: hkcdVertexGeometry.obj, cl 17.0.61030.0.
// Unit flags: /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR (pdb_unit_sets run 0x141fee790-0x142038fc0 set 1)

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdVertexGeometry   // float mask table for this unit (as in matched sibling 0x141fdfe90)
#define HKMASKALIGN_SPECIAL_MEMBERS
#include "hkPlanarPrelude.h"
#include "types/hkcdPlanarEntityDebugger.h"
#include "types/hkcdPlanarEntity.h"



// src: Havok 2013.2 hkcdPlanarGeometryPlanesCollection.h / .inl getPlane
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

	hkVector4f m_offsetAndScale;											// 0x10
	hkArray<Plane, hkContainerHeapAllocator> m_planes;						// 0x20
	hkcdPlanarGeometryPredicates::OrientationCacheBase<12>* m_cache;		// 0x30
	hkCriticalSection* m_criticalAccess;									// 0x38
};

// src: Havok 2013.2 hkcdPlanarGeometryPrimitivesCollection.h (Collection layout; masks as in the game build:
//      END_PAYLOAD flag bit 29, payload mask 28 bits)
namespace hkcdPlanarGeometryPrimitives
{
	template <int LogMaxN> class Collection : public hkReferencedObject
	{
	public:
		enum
		{
			END_PAYLOAD_FLAG	= 0x20000000,
			BLOCK_FLAGS_MASK	= ~0x0fffffff,
			PAYLOAD_MASK		= 0x0fffffff,
		};

	protected:
		hkArray<int> m_storage;	///< The memory buffer (collection + 0x10)
	};
}

// src: Havok 2013.2 hkSort.h (hkSort macro) -> hkAlgorithm::quickSort, hkSort.inl:142 quickSort
namespace hkAlgorithm
{
	template<typename T, typename L>
	void __cdecl quickSortRecursive(T* pArr, int d, int h, L cmpLess);

	template<typename T, typename L>
	__forceinline void __cdecl quickSort(T* pArr, int iSize, L cmpLess)
	{
		if (iSize > 1)
		{
			int low = 0;
			int high = iSize - 1;
			quickSortRecursive(pArr, low, high, cmpLess);
		}
	}

	// src: Havok 2013.2 hkSort.h:250 removeDuplicatesFromSortedList
	template <typename T, typename Eq>
	__forceinline int removeDuplicatesFromSortedList(T* elements, int numElements, Eq eq)
	{
		if ( ! numElements )
		{
			return 0;
		}

		int prev = 0;
		for (int crt = 1; crt < numElements; crt++)
		{
			if ( !eq(elements[prev], elements[crt]) )
			{
				// Element not equal, crt survives
				elements[++prev] = elements[crt];
			}
		}

		return prev + 1;
	}
}

template<typename T, typename L>
__forceinline void hkSort(T* arr, int size, L cmpLess)
{
	hkAlgorithm::quickSort(arr, size, cmpLess);
}

// src: Havok 2013.2 hkcdIntAabb.h / .inl containsPoint
struct hkcdIntAabb
{
	__forceinline hkBool32 containsPoint(hkIntVectorParameter v) const
	{
		hkVector4Comparison cmp;
		cmp.setAnd(v.greaterEqualS32(m_min), m_max.greaterEqualS32(v));
		return cmp.horizontalAnd<3>().anyIsSet();
	}

	hkIntVector m_min;	// 0x0
	hkIntVector m_max;	// 0x10
};

// src: Havok 2013.2 hkcdVertexGeometry.h / .inl
class hkcdVertexGeometry : public hkcdPlanarEntity
{
public:
	typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;
	typedef hkcdPlanarGeometryPlanesCollection PlanesCollection;

	struct Vertex
	{
		__forceinline const hkIntVector& getPlanes() const { return m_planes; }
		__forceinline const hkIntVector& getPosition() const { return m_pos; }

		hkIntVector m_planes;	// 0x0
		hkIntVector m_pos;		// 0x10
	};

	struct LineIdDiscriminant {};
	typedef hkHandle<hkUint32, 0xFFFFFFFFU, LineIdDiscriminant> LineId;

	struct Line
	{
		__forceinline const hkIntVector& getPlanes() const { return m_data; }

		hkIntVector m_data;		// 0x0
	};

	struct EdgeIdDiscriminant {};
	typedef hkHandle<hkUint32, 0xFFFFFFFFU, EdgeIdDiscriminant> EdgeId;

	enum EdgeIdConstants
	{
		NUM_BITS_EDGE_ID	= 28,
		FLIPPED_EDGE_BIT	= NUM_BITS_EDGE_ID,
		FLIPPED_EDGE_FLAG	= 1 << FLIPPED_EDGE_BIT,
	};

	struct Edge
	{
		__forceinline LineId getLineId() const { return LineId(m_data.getComponent<2>()); }

		hkIntVector m_data;		// 0x0
	};

	struct VPolygonIdDiscriminant {};
	typedef hkHandle<hkUint32, 0, VPolygonIdDiscriminant> VPolygonId;

	struct VPolygon
	{
		enum
		{
			MATERIAL_ID_OFFSET		= 0,
			USER_DATA_OFFSET		= 1,
			BOUNDARY_EDGES_OFFSET	= 2,
		};

		__forceinline EdgeId getBoundaryEdgeId(int i) const
		{
			return EdgeId((&m_userData)[1 + i] & hkcdPlanarGeometryPrimitives::Collection<28>::PAYLOAD_MASK);
		}

		hkUint32 m_materialId;	// 0x0
		hkUint32 m_userData;	// 0x4
	};

	struct VPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<28>
	{
		__forceinline const VPolygon& getPolygon(VPolygonId polyId) const
		{
			return *reinterpret_cast<const VPolygon*>(&this->m_storage[polyId.value()]);
		}

		__forceinline int getNumBoundaryEdges(VPolygonId polyId) const
		{
			const int* planes = &this->m_storage[polyId.value() + VPolygon::USER_DATA_OFFSET];

			int count = 0;
			while ( !(planes[count++] & hkcdPlanarGeometryPrimitives::Collection<28>::END_PAYLOAD_FLAG) ) {}
			return count - 1;
		}
	};

	__forceinline const PlanesCollection* getPlanesCollection() const { return m_planes; }
	__forceinline const hkArray<Vertex>& getVertices() const { return m_vertices; }
	__forceinline const Edge& getEdge(EdgeId edgeId) const { return m_edges[edgeId.value() & (~FLIPPED_EDGE_FLAG)]; }
	__forceinline const Line& getLine(LineId lineId) const { return m_lines[lineId.value()]; }
	__forceinline const VPolygonCollection& getPolygons() const { return m_polys; }

	hkRefPtr<PlanesCollection> m_planes;				// 0x18
	hkArray<Vertex, hkContainerHeapAllocator> m_vertices;	// 0x20
	hkArray<Line, hkContainerHeapAllocator> m_lines;		// 0x30
	hkArray<Edge, hkContainerHeapAllocator> m_edges;		// 0x40
	VPolygonCollection m_polys;							// 0x50
};

namespace hkcdVertexGeometryImpl
{
	typedef hkcdPlanarGeometryPrimitives::Plane Plane;
	typedef hkcdVertexGeometry::PlaneId PlaneId;

	// src: Havok 2013.2 hkcdVertexGeometry.cpp:142 (VertexLinePair)
	struct VertexLinePair
	{
		static __forceinline bool __cdecl less(const VertexLinePair& vA, const VertexLinePair& vB) { return vA.m_lineId < vB.m_lineId; }
		static __forceinline bool __cdecl equal(const VertexLinePair& vA, const VertexLinePair& vB) { return vA.m_lineId == vB.m_lineId; }

		int m_vtxId;
		hkcdVertexGeometry::LineId m_lineId;
	};
}

// src: Havok 2013.2 hkcdVertexGeometry.cpp:142 VertexLinePair::less (out-of-line copy at 0x141fe8790,
//      passed by address as the sort predicate; bound via FUN_ as in matched sibling 0x141fdfe90)
extern bool __cdecl hkcdVertexGeometryImpl_VertexLinePair_less(const hkcdVertexGeometryImpl::VertexLinePair& vA, const hkcdVertexGeometryImpl::VertexLinePair& vB);

void hkcdVertexGeometryImpl_findEdgeLinesContainingVertex(const hkcdVertexGeometry* geomIn, const hkArray<hkcdIntAabb>& polyAabbsIn, int vtxId,
							hkArray<hkcdVertexGeometryImpl::VertexLinePair>& pairsOut)
{
	typedef hkcdVertexGeometryImpl::VertexLinePair VertexLinePair;
	typedef hkcdVertexGeometry::Vertex Vertex;
	typedef hkcdVertexGeometry::VPolygonCollection VPolygonCollection;
	typedef hkcdVertexGeometry::VPolygon VPolygon;
	typedef hkcdVertexGeometry::VPolygonId VPolygonId;
	typedef hkcdPlanarGeometryPrimitives::Plane Plane;
	typedef hkcdVertexGeometry::PlaneId PlaneId;

	// Get vertex and its approximate position
	const hkArray<Vertex>& vertices		= geomIn->getVertices();
	const VPolygonCollection& vPolys	= geomIn->getPolygons();
	const Vertex& vtx					= vertices[vtxId];
	const int firstPairOutIdx			= pairsOut.getSize();

	// If the vertex is on an edge, the edge must belong to a polygon, so the vertex should be included in the polygon's AABB!
	const int numPolys = polyAabbsIn.getSize();
	for (int pi = numPolys - 1; pi >= 0; pi--)
	{
		const hkcdIntAabb polyAabb	= polyAabbsIn[pi];

		if ( polyAabb.containsPoint(vtx.getPosition()) )
		{
			const VPolygonId vPolyId	(polyAabb.m_min.getComponent<3>());	// We have the polygon Id stored as the .w component of the min.
			const int numEdges			= vPolys.getNumBoundaryEdges(vPolyId);
			const VPolygon& vPoly		= vPolys.getPolygon(vPolyId);

			// Add all poly edges as candidates
			VertexLinePair* newPairs = pairsOut.expandBy(numEdges);

			for (int k = numEdges - 1; k >= 0; k--)
			{
				const hkcdVertexGeometry::EdgeId edgeId		= vPoly.getBoundaryEdgeId(k);
				const hkcdVertexGeometry::Edge& edge		= geomIn->getEdge(edgeId);
				newPairs[k].m_vtxId		= vtxId;
				newPairs[k].m_lineId	= edge.getLineId();
			}
		}
	}

	// Sort all candidates by edge and remove all duplicates!
	const int numCandidates = pairsOut.getSize() - firstPairOutIdx;
	hkSort(&pairsOut[firstPairOutIdx], numCandidates, hkcdVertexGeometryImpl_VertexLinePair_less);
	const int numUniqueCandidates = hkAlgorithm::removeDuplicatesFromSortedList(&pairsOut[firstPairOutIdx], numCandidates, VertexLinePair::equal);
	pairsOut.setSize(firstPairOutIdx + numUniqueCandidates);

	// Test the surviving candidates for coliniarity
	const hkcdPlanarGeometryPlanesCollection* pc	= geomIn->getPlanesCollection();
	const hkIntVector planeIds					= vtx.getPlanes();
	Plane vtxPlaneA;			pc->getPlane(PlaneId(planeIds.getComponent<0>()), vtxPlaneA);
	Plane vtxPlaneB;			pc->getPlane(PlaneId(planeIds.getComponent<1>()), vtxPlaneB);
	Plane vtxPlaneC;			pc->getPlane(PlaneId(planeIds.getComponent<2>()), vtxPlaneC);
	for (int k = pairsOut.getSize() - 1; k >= firstPairOutIdx; k--)
	{
		// Get edge and its planes
		const VertexLinePair& pair	= pairsOut[k];
		const hkIntVector& edge		= geomIn->getLine(pair.m_lineId).getPlanes();
		Plane edgePlanes[2];		pc->getPlane(PlaneId(edge.getComponent<0>()), edgePlanes[0]);
									pc->getPlane(PlaneId(edge.getComponent<1>()), edgePlanes[1]);

		// Testing for colinearity is equivalent to testing for the vertex to be coplanar on both planes defining the line
		hkBool coplanar[2] = { false, false };
		for (int j = 0; j < 2; j++)
		{
			const int planeId = edge.getComponent(j) & (~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG);
			coplanar[j] =	((planeId == (planeIds.getComponent<0>() & (~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG))) ||
							(planeId == (planeIds.getComponent<1>() & (~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG))) ||
							(planeId == (planeIds.getComponent<2>() & (~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG)))) ? 1 : 0;
		}
		if ( !coplanar[0] || !coplanar[1] )
		{
			hkVector4d vD;	vtx.getPosition().convertS32ToF32(vD);
			if ( !hkcdPlanarGeometryPredicates::coplanar(vD, vtxPlaneA, vtxPlaneB, vtxPlaneC, edgePlanes, 2) )
			{
				pairsOut.removeAt(k);
			}
		}
	}
}
