// src: PC_PDB_2019 0x141fd5ab0; Havok 2013.2 source hkcdConvexCellsTree3D.cpp:188 (splitCell); Havok 2014.1 SDK hkcdConvexCellsTree3D.h/.inl, hkcdConvexCellsTree.h/.inl, hkcdConvexCellsCollection.h/.inl, hkcdPlanarGeometryPolygonCollection.h/.inl, hkcdPlanarGeometry.h/.inl, hkcdPlanarGeometryPlanesCollection.h/.inl, hkcdPlanarGeometryPrimitivesCollection.h
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#ifndef HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#endif
#ifndef HKMASKALIGN_SPECIAL_MEMBERS
#define HKMASKALIGN_SPECIAL_MEMBERS
#endif
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdConvexCellsTree3D
#include "hkPlanarPrelude.h"
#include "types/hkCriticalSection.h"
#include "types/hkcdPlanarEntity.h"
#include "types/hkcdPlanarEntityDebugger.h"

namespace hkcdPlanarGeometryPrimitives
{
	template<int LogMaxN> class Collection;
}
template<class CellType, class CellIdType, class CellStorage> class hkcdConvexCellsTree;
class hkcdConvexCellsCollection;
class hkcdConvexCellsTree3D;
class hkcdPlanarGeometry;
class hkcdPlanarGeometryPlanesCollection;
class hkcdPlanarGeometryPolygonCollection;
class hkcdPlanarSolid;

// src: Havok 2014.1 SDK hkcdPlanarGeometryPrimitivesCollection.h:18-117
namespace hkcdPlanarGeometryPrimitives
{
	template<> class Collection<28> : public hkReferencedObject
	{
	public:
		enum
		{
			LOG_MIN_BLOCK_SIZE	= 2,
			LOG_MAX_BLOCK_SIZE	= 28,
			MIN_BLOCK_SIZE		= (1 << LOG_MIN_BLOCK_SIZE),
			MAX_BLOCK_SIZE		= (1 << LOG_MAX_BLOCK_SIZE),
			INVALID_BLOCK_ADDR	= 0,
			END_PAYLOAD_BIT		= 28 + 1,
			END_BLOCK_BIT		= END_PAYLOAD_BIT + 1,
			FREE_BLOCK_BIT		= END_BLOCK_BIT + 1,
			END_PAYLOAD_FLAG	= 1 << END_PAYLOAD_BIT,
			END_BLOCK_FLAG		= 1 << END_BLOCK_BIT,
			FREE_BLOCK_FLAG		= 1 << FREE_BLOCK_BIT,
			BLOCK_FLAGS_MASK	= (hkUint32)(-1 << END_PAYLOAD_BIT),
			PAYLOAD_MASK		= ~BLOCK_FLAGS_MASK,
		};

		hkUint32 blockAlloc(hkUint32& allocSizeOut);

		hkArray<int, hkContainerHeapAllocator> m_storage;
		hkUint32 m_primaryBitmap;
		hkUint32 m_secondaryBitmaps[26];
		hkUint32 m_freeBlocks[26][32];
	};
}

// src: Havok 2014.1 SDK hkcdPlanarGeometryPolygonCollection.h:17-125, .inl:12-163
class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<28>
{
public:
	struct PolygonIdDiscriminant {};
	typedef hkHandle<hkUint32, INVALID_BLOCK_ADDR, PolygonIdDiscriminant> PolygonId;
	struct VertexIdDiscriminant {};
	typedef hkHandle<hkUint32, PAYLOAD_MASK, VertexIdDiscriminant> VertexId;
	typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

	struct Polygon
	{
		enum
		{
			MATERIAL_ID_OFFSET		= 0,
			POSITIVE_CELL_ID_OFFSET	= 1,
			NEGATIVE_CELL_ID_OFFSET	= 2,
			SUPPORT_PLANE_ID_OFFSET	= 3,
			BOUNDARY_PLANES_OFFSET	= 4,
		};

		__forceinline hkUint32 getMaterialId() const { return m_materialId & PAYLOAD_MASK; }
		__forceinline void setMaterialId(int mtlId) { m_materialId = (mtlId & PAYLOAD_MASK) | (m_materialId & BLOCK_FLAGS_MASK); }

		__forceinline PlaneId getSupportPlaneId() const { return PlaneId(m_supportId & PAYLOAD_MASK); }
		__forceinline void setSupportPlaneId(PlaneId pid) { m_supportId = (m_supportId & BLOCK_FLAGS_MASK) | (pid.valueUnchecked() & PAYLOAD_MASK); }

		__forceinline PlaneId getBoundaryPlaneId(int i) const { return PlaneId((&m_supportId)[1 + (i << 1)] & PAYLOAD_MASK); }
		__forceinline void setBoundaryPlaneId(int i, PlaneId pid)
		{
			hkUint32& p = (&m_supportId)[1 + (i << 1)];
			p = (p & BLOCK_FLAGS_MASK) | (pid.valueUnchecked() & PAYLOAD_MASK);
		}

		__forceinline VertexId getVertexId(int i) const { return VertexId((&m_supportId)[2 + (i << 1)] & PAYLOAD_MASK); }
		__forceinline void setVertexId(int i, VertexId vid)
		{
			hkUint32& v = (&m_supportId)[2 + (i << 1)];
			v = (v & BLOCK_FLAGS_MASK) | (vid.valueUnchecked() & PAYLOAD_MASK);
		}

		__forceinline hkUint32 getNegCellId() const { return m_negCellId & PAYLOAD_MASK; }
		__forceinline void setNegCellId(hkUint32 cellId) { m_negCellId = (cellId & PAYLOAD_MASK) | (m_negCellId & BLOCK_FLAGS_MASK); }
		__forceinline hkUint32 getPosCellId() const { return m_posCellId & PAYLOAD_MASK; }
		__forceinline void setPosCellId(hkUint32 cellId) { m_posCellId = (cellId & PAYLOAD_MASK) | (m_posCellId & BLOCK_FLAGS_MASK); }

		hkUint32 m_materialId;
		hkUint32 m_posCellId;
		hkUint32 m_negCellId;
		hkUint32 m_supportId;
	};

	__forceinline const Polygon& getPolygon(PolygonId polyId) const { return *reinterpret_cast<const Polygon*>(&m_storage[polyId.value()]); }
	__forceinline Polygon& accessPolygon(PolygonId polyId) { return *reinterpret_cast<Polygon*>(&m_storage[polyId.value()]); }

	__forceinline int getNumBoundaryPlanes(PolygonId polyId) const
	{
		const int* planes = &m_storage[polyId.value() + Polygon::SUPPORT_PLANE_ID_OFFSET];
		int count = 0;
		while (!(planes[count] & END_PAYLOAD_FLAG))
		{
			count += 2;
		}
		return (count >> 1);
	}

	__forceinline PolygonId alloc(PlaneId supportPlaneId, hkUint32 materialId, int numBoundaryPlanes)
	{
		const int numDataElem = numBoundaryPlanes << 1;
		hkUint32 allocSize = hkMath::max2<hkUint32>(MIN_BLOCK_SIZE, (sizeof(Polygon) / sizeof(int)) + numDataElem);
		const PolygonId polyId(blockAlloc(allocSize));

		Polygon& poly = accessPolygon(polyId);
		poly.setMaterialId(materialId);
		poly.setSupportPlaneId(supportPlaneId);

		hkUint32* planes = &poly.m_supportId;
		planes[numDataElem] |= END_PAYLOAD_FLAG;

		return polyId;
	}
};

// src: Havok 2014.1 SDK hkcdConvexCellsCollection.h:17-134, .inl:12-160
class hkcdConvexCellsCollection : public hkcdPlanarGeometryPrimitives::Collection<28>
{
public:
	struct CellIdDiscriminant {};
	typedef hkHandle<hkUint32, INVALID_BLOCK_ADDR, CellIdDiscriminant> CellId;
	typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;
	typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;

	enum
	{
		CELL_EMPTY_BIT		= 0,
		CELL_SOLID_BIT		= 1,
		CELL_LEAF_BIT		= 2,
		CELL_VISITED_BIT	= 3,
		CELL_EMPTY_MASK		= (1 << CELL_EMPTY_BIT),
		CELL_SOLID_MASK		= (1 << CELL_SOLID_BIT),
		CELL_LEAF_MASK		= (1 << CELL_LEAF_BIT),
		CELL_VISITED_MASK	= (1 << CELL_VISITED_BIT),
	};

	struct Cell
	{
		enum
		{
			USER_DATA_OFFSET		= 0,
			FLAGS_OFFSET			= 1,
			BOUNDARY_POLY_OFFSET	= 2,
		};

		__forceinline PolygonId getBoundaryPolygonId(int i) const { return PolygonId((&m_flags)[1 + i] & PAYLOAD_MASK); }
		__forceinline void setBoundaryPolygonId(int i, PolygonId pid)
		{
			hkUint32& p = (&m_flags)[1 + i];
			p = (p & BLOCK_FLAGS_MASK) | (pid.valueUnchecked() & PAYLOAD_MASK);
		}

		__forceinline void setLeaf(bool leaf)
		{
			if (leaf) m_flags = m_flags | CELL_LEAF_MASK;
			else m_flags = m_flags & (~CELL_LEAF_MASK);
		}

		hkUint32 m_userData;
		hkUint32 m_flags;
	};

	__forceinline const Cell& getCell(CellId cellId) const { return *reinterpret_cast<const Cell*>(&m_storage[cellId.value()]); }
	__forceinline Cell& accessCell(CellId cellId) { return *reinterpret_cast<Cell*>(&m_storage[cellId.value()]); }

	__forceinline int getNumBoundaryPolygons(CellId cellId) const
	{
		const int* polys = &m_storage[cellId.value() + Cell::FLAGS_OFFSET];
		int count = 0;
		while (!(polys[count++] & END_PAYLOAD_FLAG)) {}
		return count - 1;
	}

	__forceinline CellId allocCell(int numBoundaryPolys)
	{
		hkUint32 allocSize = hkMath::max2<hkUint32>(MIN_BLOCK_SIZE, (sizeof(Cell) / sizeof(int)) + numBoundaryPolys);
		const CellId cellId(blockAlloc(allocSize));

		Cell& cell = accessCell(cellId);
		cell.m_flags = 0;

		hkUint32* polys = &cell.m_flags;
		polys[numBoundaryPolys] |= END_PAYLOAD_FLAG;

		return cellId;
	}
};



// src: Havok 2014.1 SDK hkcdPlanarGeometryPlanesCollection.h:21-165, .inl:12-25
class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
public:
	typedef hkcdPlanarGeometryPrimitives::Plane Plane;
	typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

	enum Bounds
	{
		BOUND_POS_X	= 0,
		BOUND_NEG_X	= 1,
		BOUND_POS_Y	= 2,
		BOUND_NEG_Y	= 3,
		BOUND_POS_Z	= 4,
		BOUND_NEG_Z	= 5,
		NUM_BOUNDS	= 6,
	};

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

	hkVector4f m_offsetAndScale;
	hkArray<Plane, hkContainerHeapAllocator> m_planes;
	hkcdPlanarGeometryPredicates::OrientationCacheBase<12>* m_cache;
	hkCriticalSection* m_criticalAccess;
};

// src: Havok 2014.1 SDK hkcdPlanarGeometry.h:18-181, .inl:9-51
class hkcdPlanarGeometry : public hkcdPlanarEntity
{
public:
	typedef hkcdPlanarGeometryPrimitives::Plane Plane;
	typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;
	typedef hkcdPlanarGeometryPolygonCollection::Polygon Polygon;
	typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;
	typedef hkcdPlanarGeometryPolygonCollection::VertexId VertexId;
	typedef hkcdPlanarGeometryPlanesCollection PlanesCollection;

	struct VertexStorage : public hkReferencedObject, public hkArray<hkVector4d, hkContainerHeapAllocator>
	{
	};

	hkcdPlanarGeometryPredicates::Orientation classify(PolygonId polygonId, PlaneId planeId) const;
	void split(PolygonId polygonId, PlaneId h, PolygonId& insidePolyId, PolygonId& outsidePolyId);
	unsigned int clipPolygon(PlaneId supportPlaneId, PlaneId*& boundsIn, PlaneId*& boundsOut, int numBounds, const PlaneId* clippingPlanesIn, int numClippingPlanesIn);
	void computePolygonApproxVertices(const PolygonId& polyId);

	__forceinline const PlanesCollection* getPlanesCollection() const { return m_planes; }

	__forceinline PolygonId addPolygon(PlaneId supportPlane, hkUint32 material, int numBounds)
	{
		const PolygonId newPolyId = m_polys->alloc(supportPlane, material, numBounds);
		Polygon& newPoly = accessPolygon(newPolyId);
		for (int i = 0; i < numBounds; i++)
		{
			newPoly.setVertexId(i, VertexId::invalid());
		}
		return newPolyId;
	}

	__forceinline const Polygon& getPolygon(PolygonId polyId) const { return m_polys->getPolygon(polyId); }
	__forceinline Polygon& accessPolygon(PolygonId polyId) { return m_polys->accessPolygon(polyId); }
	__forceinline int getNumBoundaryPlanes(PolygonId polyId) const { return m_polys->getNumBoundaryPlanes(polyId); }

	hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
	hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;
	hkRefPtr<VertexStorage> m_vertices;
};

class hkcdPlanarSolid : public hkcdPlanarEntity
{
public:
	struct Node {};
	struct NodeIdDiscriminant {};
	struct NodeStorage : public hkReferencedObject
	{
		hkArray<Node, hkContainerHeapAllocator> m_storage;
		hkHandle<unsigned int, 4294967295, NodeIdDiscriminant> m_firstFreeNodeId;
	};
	hkRefPtr<NodeStorage> m_nodes;
	hkRefPtr<const hkcdPlanarGeometryPlanesCollection> m_planes;
	hkHandle<unsigned int, 4294967295, NodeIdDiscriminant> m_rootNodeId;
};

template<> class hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell, hkcdConvexCellsCollection::CellId, hkcdConvexCellsCollection> : public hkcdPlanarEntity
{
public:
	typedef hkcdConvexCellsCollection::Cell Cell;
	typedef hkcdConvexCellsCollection::CellId CellId;
	typedef hkcdPlanarGeometryPlanesCollection::Bounds Bounds;
	typedef hkcdPlanarGeometry::Polygon Polygon;
	typedef hkcdPlanarGeometry::PolygonId PolygonId;
	typedef hkcdPlanarGeometry::Plane Plane;
	typedef hkcdPlanarGeometry::PlaneId PlaneId;
	typedef hkcdPlanarGeometry::VertexId VertexId;
	typedef hkcdPlanarGeometry::PlanesCollection PlanesCollection;

	hkRefPtr<hkcdConvexCellsCollection> m_cells;
	hkRefPtr<hkcdPlanarGeometry> m_mesh;
};

// src: Havok 2014.1 SDK hkcdConvexCellsTree3D.h:17-150, .inl:12-84
class hkcdConvexCellsTree3D : public hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell, hkcdConvexCellsCollection::CellId, hkcdConvexCellsCollection>
{
public:
	enum PolygonSurfaceType
	{
		POLY_SURFACE_OPEN		= 0,
		POLY_SURFACE_DIRECT		= 0x01,
		POLY_SURFACE_INDIRECT	= 0x02,
		POLY_SURFACE_WATERTIGHT	= POLY_SURFACE_DIRECT | POLY_SURFACE_INDIRECT,
		POLY_SURFACE_INVALID	= 0x04,
		POLY_VISITED_FLAG		= 0x10,
	};

	void splitCell(hkcdPlanarSolid* solid, CellId cellId, PlaneId splitPlaneId, CellId& insideCellIdOut, CellId& outsideCellIdOut);

	__forceinline const Cell& getCell(CellId cellId) const { return m_cells->getCell(cellId); }
	__forceinline Cell& accessCell(CellId cellId) { return m_cells->accessCell(cellId); }

	__forceinline void createSplittingPolygon(PlaneId splitPlaneId, PlaneId* boundsOut) const
	{
		const PlanesCollection* planesCol = m_mesh->getPlanesCollection();
		Plane splitPlane;
		planesCol->getPlane(splitPlaneId, splitPlane);

		hkInt64Vector4 iNrm;
		splitPlane.getExactNormal(iNrm);
		hkInt64Vector4 absN;
		absN.setAbs(iNrm);
		const int maxIdx = absN.getIndexOfMaxComponent<3>();
		const hkVector4fComparison cmpN = iNrm.lessZero();
		const Bounds boundsTemplate = (Bounds)(((cmpN.getMask() >> maxIdx) & 1) | (maxIdx << 1));

		const Polygon& polyTemplate = m_mesh->getPolygon(m_boundingPolys[boundsTemplate]);
		boundsOut[0] = polyTemplate.getBoundaryPlaneId(0);
		boundsOut[1] = polyTemplate.getBoundaryPlaneId(1);
		boundsOut[2] = polyTemplate.getBoundaryPlaneId(2);
		boundsOut[3] = polyTemplate.getBoundaryPlaneId(3);
	}

	__forceinline PolygonId addClosingCap(const PlaneId* clippingPlanes, int numPlanes, PlaneId splitPlaneId)
	{
		const hkUint32 maxNumBounds = 4 + numPlanes;

		hkInplaceArray<PlaneId, 1024> boundsBuffer;
		boundsBuffer.setSize(maxNumBounds << 1);

		PlaneId* inputBounds = &boundsBuffer[0];
		PlaneId* clippedBounds = &boundsBuffer[maxNumBounds];
		createSplittingPolygon(splitPlaneId, inputBounds);

		const hkUint32 numBounds = m_mesh->clipPolygon(splitPlaneId, inputBounds, clippedBounds, 4, clippingPlanes, numPlanes);
		const PolygonId splitPolyId = m_mesh->addPolygon(splitPlaneId, 0, numBounds);
		Polygon& poly = m_mesh->accessPolygon(splitPolyId);
		for (int k = numBounds - 1; k >= 0; k--)
		{
			poly.setBoundaryPlaneId(k, clippedBounds[k]);
		}

		m_mesh->computePolygonApproxVertices(splitPolyId);

		return splitPolyId;
	}

protected:
	void updateConnectivity(hkcdPlanarSolid* solid, CellId cellId, PolygonId splitPolygonId, PolygonId insidePolyId, PolygonId outsidePolyId, PlaneId splitPlaneId);

public:
	PolygonId m_boundingPolys[6];
	bool m_buildCellConnectivity;
};

// src: Havok 2013.2 source hkcdConvexCellsTree3D.cpp:188-359 (updated for 2014.1 vertex indices)
void hkcdConvexCellsTree3D::splitCell(hkcdPlanarSolid* solid, CellId cellId, PlaneId splitPlaneId, CellId& insideCellIdOut, CellId& outsideCellIdOut)
{
	const int numPolygons = m_cells->getNumBoundaryPolygons(cellId);
	accessCell(cellId).setLeaf(false);

	hkInplaceArray<PolygonId, 512> polyIdsIn;	polyIdsIn.setSize(numPolygons + 1);
	hkInplaceArray<PolygonId, 512> polyIdsOut;	polyIdsOut.setSize(numPolygons + 1);
	hkInplaceArray<PlaneId, 512> planeIdsIn;	planeIdsIn.setSize(numPolygons + 1);
	hkInplaceArray<PlaneId, 512> planeIdsOut;	planeIdsOut.setSize(numPolygons + 1);
	int numPolysIn = 0;
	int numPolysOut = 0;

	for (int pi = 0; pi < numPolygons; pi++)
	{
		const Cell& originalCell = getCell(cellId);
		const PolygonId originalPolyId = originalCell.getBoundaryPolygonId(pi);
		PlaneId supportId = m_mesh->getPolygon(originalPolyId).getSupportPlaneId();

		if (m_buildCellConnectivity)
		{
			const Polygon& originalPolygon = m_mesh->getPolygon(originalPolyId);
			supportId = (originalPolygon.getPosCellId() == cellId.value()) ? supportId : hkcdPlanarGeometryPrimitives::getOppositePlaneId(supportId);
		}

		const hkcdPlanarGeometryPredicates::Orientation ori = m_mesh->classify(originalPolyId, splitPlaneId);

		planeIdsIn[numPolysIn] = supportId;
		planeIdsOut[numPolysOut] = supportId;

		switch (ori)
		{
		case hkcdPlanarGeometryPredicates::IN_FRONT_OF:
			polyIdsOut[numPolysOut++] = originalPolyId;
			break;
		case hkcdPlanarGeometryPredicates::BEHIND:
			polyIdsIn[numPolysIn++] = originalPolyId;
			break;
		case hkcdPlanarGeometryPredicates::INTERSECT:
			{
				PolygonId insidePolyId, outsidePolyId;
				m_mesh->split(originalPolyId, splitPlaneId, insidePolyId, outsidePolyId);
				polyIdsIn[numPolysIn++] = insidePolyId;
				polyIdsOut[numPolysOut++] = outsidePolyId;
				if (m_buildCellConnectivity)
				{
					updateConnectivity(solid, cellId, originalPolyId, insidePolyId, outsidePolyId, splitPlaneId);
				}
			}
			break;
		default:
			break;
		}
	}

	insideCellIdOut = CellId::invalid();
	outsideCellIdOut = CellId::invalid();

	if (numPolysIn && numPolysOut)
	{
		const int numPlaneIds = hkMath::min2(numPolysIn, numPolysOut);
		PolygonId cappingPolyId = addClosingCap((numPolysOut > numPlaneIds) ? planeIdsIn.begin() : planeIdsOut.begin(), numPlaneIds, splitPlaneId);
		if (m_buildCellConnectivity)
		{
			Polygon& capingPoly = m_mesh->accessPolygon(cappingPolyId);
			capingPoly.setMaterialId(POLY_SURFACE_OPEN);
			capingPoly.setNegCellId(cellId.value());
			capingPoly.setPosCellId(cellId.value());
		}

		{
			polyIdsIn[numPolysIn++] = cappingPolyId;

			insideCellIdOut = m_cells->allocCell(numPolysIn);
			Cell& insideCell = accessCell(insideCellIdOut);
			for (int k = numPolysIn - 1; k >= 0; k--)
			{
				insideCell.setBoundaryPolygonId(k, polyIdsIn[k]);
				if (m_buildCellConnectivity)
				{
					Polygon& poly = m_mesh->accessPolygon(polyIdsIn[k]);
					poly.setPosCellId((poly.getPosCellId() == cellId.value()) ? insideCellIdOut.value() : poly.getPosCellId());
					poly.setNegCellId((poly.getPosCellId() != insideCellIdOut.value()) ? insideCellIdOut.value() : poly.getNegCellId());
				}
			}
		}

		{
			if (m_buildCellConnectivity)
			{
				polyIdsOut[numPolysOut++] = cappingPolyId;
			}
			else
			{
				const Polygon& cappingPoly = m_mesh->getPolygon(cappingPolyId);
				const hkUint32 mtlId = cappingPoly.getMaterialId();
				const PlaneId invSupportId = hkcdPlanarGeometryPrimitives::getOppositePlaneId(cappingPoly.getSupportPlaneId());
				const int numBounds = m_mesh->getNumBoundaryPlanes(cappingPolyId);
				const PolygonId oppCapId = m_mesh->addPolygon(invSupportId, mtlId, numBounds);

				{
					const Polygon& capPoly = m_mesh->getPolygon(cappingPolyId);
					Polygon& invCappingPoly = m_mesh->accessPolygon(oppCapId);

					for (int bi = numBounds - 1, fi = 0, vi = 0; bi >= 0; bi--, fi++, vi--)
					{
						if (vi == -1)
						{
							vi = numBounds - 1;
						}
						const PlaneId boundId = capPoly.getBoundaryPlaneId(numBounds - 1 - bi);
						invCappingPoly.setBoundaryPlaneId(bi, boundId);
						const VertexId vertId = capPoly.getVertexId(fi);
						invCappingPoly.setVertexId(vi, vertId);
					}
				}

				polyIdsOut[numPolysOut++] = oppCapId;
			}
			outsideCellIdOut = m_cells->allocCell(numPolysOut);
			Cell& outsideCell = accessCell(outsideCellIdOut);

			for (int k = numPolysOut - 1; k >= 0; k--)
			{
				outsideCell.setBoundaryPolygonId(k, polyIdsOut[k]);
				if (m_buildCellConnectivity)
				{
					Polygon& poly = m_mesh->accessPolygon(polyIdsOut[k]);
					poly.setNegCellId((poly.getNegCellId() == cellId.value()) ? outsideCellIdOut.value() : poly.getNegCellId());
					poly.setPosCellId((poly.getNegCellId() != outsideCellIdOut.value()) ? outsideCellIdOut.value() : poly.getPosCellId());
				}
			}
		}
	}
	else
	{
		CellId newCellId = CellId::invalid();
		if (m_buildCellConnectivity)
		{
			const int nbSrcPolys = m_cells->getNumBoundaryPolygons(cellId);
			newCellId = m_cells->allocCell(nbSrcPolys);
			Cell& newCell = accessCell(newCellId);
			const Cell& srcCell = getCell(cellId);
			for (int i = 0; i < nbSrcPolys; i++)
			{
				PolygonId polyId = srcCell.getBoundaryPolygonId(i);
				newCell.setBoundaryPolygonId(i, polyId);
				Polygon& poly = m_mesh->accessPolygon(polyId);
				poly.setNegCellId((poly.getNegCellId() == cellId.value()) ? newCellId.value() : poly.getNegCellId());
				poly.setPosCellId((poly.getPosCellId() == cellId.value()) ? newCellId.value() : poly.getPosCellId());
			}
		}

		if (numPolysIn)
		{
			insideCellIdOut = (newCellId.isValid()) ? newCellId : cellId;
		}
		else
		{
			outsideCellIdOut = (newCellId.isValid()) ? newCellId : cellId;
		}
	}
}
