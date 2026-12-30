// src: PC_PDB_2019 0x141fdfe90 (names, layouts: hklayout)
// src: Havok 2013.2 source Geometry/Collide/DataStructures/Planar/Geometry/hkcdVertexGeometry.cpp:646-738 (weldLines)
// src: Havok 2013.2/2014.1 SDK hkcdVertexGeometry.h/.inl, hkcdPlanarGeometryPlanesCollection.h/.inl, hkSort.h/.inl
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdVertexGeometry
#define HKMASKALIGN_SPECIAL_MEMBERS
#include "hkPlanarPrelude.h"
#include "types/hkcdPlanarEntityDebugger.h"
#include "types/hkcdPlanarEntity.h"
#include "types/hkCriticalSection.h"

namespace hkAlgorithm
{
	// src: Havok 2014.1 Common/Base/Algorithm/Sort/hkSort.h:195, .inl:142
	template <typename T, typename L>
	void __cdecl quickSortRecursive(T* pArr, int d, int h, L cmpLess);

	template <typename T, typename L>
	__forceinline void __cdecl quickSort(T* pArr, int iSize, L cmpLess)
	{
		if (iSize > 1)
		{
			int low = 0;
			int high = iSize - 1;
			quickSortRecursive(pArr, low, high, cmpLess);
		}
	}
}
#define hkSort hkAlgorithm::quickSort




// src: Havok 2013.2 hkcdPlanarGeometryPlanesCollection.h:21, .inl:12-25 (size 0x40)
class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
public:
	typedef hkcdPlanarGeometryPrimitives::Plane Plane;
	typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;
	typedef hkcdPlanarGeometryPredicates::Orientation Orientation;

	virtual ~hkcdPlanarGeometryPlanesCollection();

	__forceinline void getPlane(PlaneId planeId, Plane& planeOut) const
	{
		const int idx = planeId.value() & (~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG);
		const Plane& p = m_planes[idx];

		if (planeId.value() & hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG)
		{
			planeOut.setOpposite(p);
		}
		else
		{
			planeOut = p;
		}
	}

	hkVector4f m_offsetAndScale; // 0x10
	hkArray<Plane, hkContainerHeapAllocator> m_planes; // 0x20
	hkcdPlanarGeometryPredicates::OrientationCacheBase<12>* m_cache; // 0x30
	hkCriticalSection* m_criticalAccess; // 0x38
};

namespace hkcdPlanarGeometryPrimitives
{
	template <int LogMaxN>
	class Collection : public hkReferencedObject
	{
	public:
		hkArray<int, hkContainerHeapAllocator> m_storage; // 0x10
		unsigned int m_primaryBitmap; // 0x20
		unsigned int m_secondaryBitmaps[26]; // 0x24
		unsigned int m_freeBlocks[26][32]; // 0x8c
	};
}

// src: Havok 2013.2 hkcdVertexGeometry.h:17, .inl:52-66 (size 0xde0)
class hkcdVertexGeometry : public hkcdPlanarEntity
{
public:
	typedef hkcdPlanarGeometryPrimitives::Plane Plane;
	typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

	struct Vertex
	{
		hkIntVector m_planes;
		hkIntVector m_pos;
	};

	struct LineIdDiscriminant {};
	typedef hkHandle<unsigned int, 0xFFFFFFFFU, LineIdDiscriminant> LineId;

	struct Line
	{
		__forceinline const hkIntVector& getPlanes() const { return m_data; }
		__forceinline void setId(LineId lineId) { m_data.setComponent<3>(lineId.value()); }

		hkIntVector m_data;
	};

	struct EdgeIdDiscriminant {};
	typedef hkHandle<unsigned int, 0xFFFFFFFFU, EdgeIdDiscriminant> EdgeId;

	struct Edge
	{
		hkIntVector m_data;
	};

	class VPolygonCollectionBase : public hkcdPlanarGeometryPrimitives::Collection<28>
	{
	};

	struct VPolygonCollection : public VPolygonCollectionBase
	{
	};

	void weldLines();
	void remapLines(const hkArray<int, hkContainerHeapAllocator>& remapTable);

	hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes; // 0x18
	hkArray<Vertex, hkContainerHeapAllocator> m_vertices; // 0x20
	hkArray<Line, hkContainerHeapAllocator> m_lines; // 0x30
	hkArray<Edge, hkContainerHeapAllocator> m_edges; // 0x40
	VPolygonCollection m_polys; // 0x50
};

extern "C" hkBool32 __cdecl hkcdVertexGeometryImpl_vecLess_XYZ(hkIntVectorParameter vA, hkIntVectorParameter vB); // src: PC_PDB_2019 0x141fe20b0 hkcdVertexGeometryImpl::vecLess_XYZ
extern "C" void __cdecl hkArray_hkcdVertexGeometry_Line_hkContainerHeapAllocator_swap(hkArray<hkcdVertexGeometry::Line, hkContainerHeapAllocator>* self, hkArray<hkcdVertexGeometry::Line, hkContainerHeapAllocator>& a); // src: PC_PDB_2019 0x141fe96e0 hkArray<Line>::swap

namespace hkcdVertexGeometryImpl
{
	typedef hkcdPlanarGeometryPrimitives::Plane Plane;
	typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;
	typedef hkcdPlanarGeometryPlanesCollection PlanesCollection;

	// src: Havok 2013.2 hkcdVertexGeometry.cpp:130
	__forceinline hkBool32 __cdecl linesCoincide(const PlanesCollection* geomPlanes, hkIntVectorParameter edgeA, hkIntVectorParameter edgeB)
	{
		Plane planesA[2];
		geomPlanes->getPlane(PlaneId(edgeA.getComponent<0>()), planesA[0]);
		geomPlanes->getPlane(PlaneId(edgeA.getComponent<1>()), planesA[1]);
		Plane planesB[2];
		geomPlanes->getPlane(PlaneId(edgeB.getComponent<0>()), planesB[0]);
		geomPlanes->getPlane(PlaneId(edgeB.getComponent<1>()), planesB[1]);

		return hkcdPlanarGeometryPredicates::edgeOnPlane(planesA[0], planesA[1], planesB[0]) &&
			   hkcdPlanarGeometryPredicates::edgeOnPlane(planesA[0], planesA[1], planesB[1]);
	}
}

// src: Havok 2013.2 hkcdVertexGeometry.cpp:646-738 (approximateEdgeDirectionFast per Havok 2014.1)
void hkcdVertexGeometry::weldLines()
{
	// Compute edge directions
	const int numSrcLines = m_lines.getSize();
	hkArray<hkIntVector> directions;
	directions.setSize(numSrcLines + 1);

	for (int k = numSrcLines - 1; k >= 0; k--)
	{
		// Get planes
		const hkIntVector& line = m_lines[k].getPlanes();
		Plane planeA;	m_planes->getPlane(PlaneId(line.getComponent<0>()), planeA);
		Plane planeB;	m_planes->getPlane(PlaneId(line.getComponent<1>()), planeB);

		// Estimate the interval of the exact intersection
		hkIntVector vI;
		hkcdPlanarGeometryPredicates::approximateEdgeDirectionFast(planeA, planeB, vI);
		vI.setComponent<3>(line.getComponent<3>());
		directions[k] = vI;
	}

	// Sort directions by xyz
	hkSort(directions.begin(), numSrcLines, &hkcdVertexGeometryImpl_vecLess_XYZ);
	directions[numSrcLines].setAll(-1);	// Add the end marker!

	// Try to collapse directions in the same group
	hkArray<int> lineRemap;		lineRemap.setSize(numSrcLines, -1);
	hkArray<Line> newLines;		newLines.reserve(numSrcLines);
	{
		hkIntVector prevLineGroup;	prevLineGroup.setAll(-1);
		hkVector4Comparison mXYZ;	mXYZ.set<hkVector4ComparisonMask::MASK_XYZ>();
		int prevGroupStartIdx		= 0;

		for (int k = 0; k <= numSrcLines; k++)
		{
			const hkIntVector crtLine	= directions[k];
			hkVector4Comparison cmp		= prevLineGroup.compareEqualS32(crtLine);	// [px == cx, py == cy, pz == cz, *]
			cmp.setAndNot(mXYZ, cmp);												// [px != cx, py != cy, pz != cz, 0]

			if (cmp.anyIsSet())
			{
				// A new group has started!
				// Process previous group
				if (k - prevGroupStartIdx)
				{
					const int startNewEdgeIdx = newLines.getSize();

					// For each old edge, try to weld to the new ones
					for (int i = prevGroupStartIdx; i < k; i++)
					{
						const int oldLineIdx	= directions[i].getComponent<3>();
						const Line& eOld		= m_lines[oldLineIdx];

						// Compare against all new
						int j = newLines.getSize() - 1;
						for (; j >= startNewEdgeIdx; j--)
						{
							const Line& eNew = newLines[j];
							if (hkcdVertexGeometryImpl::linesCoincide(m_planes, eOld.getPlanes(), eNew.getPlanes()))
							{
								lineRemap[oldLineIdx] = j;
								break;
							}
						}

						// If nothing was found, add new edge
						if (j < startNewEdgeIdx)
						{
							lineRemap[oldLineIdx] = newLines.getSize();
							newLines.pushBack(eOld);
						}
					}
				}

				// Initialize stuff for the new group
				prevGroupStartIdx	= k;
				prevLineGroup		= crtLine;
			}
		}
	}

	// Replace lines with unique ones
	hkArray_hkcdVertexGeometry_Line_hkContainerHeapAllocator_swap(&m_lines, newLines);

	// Remap line indices
	remapLines(lineRemap);

	// Store line index in the .w components, for further welding ops
	for (int ei = m_lines.getSize() - 1; ei >= 0; ei--)
	{
		m_lines[ei].setId(LineId(ei));
	}
}
