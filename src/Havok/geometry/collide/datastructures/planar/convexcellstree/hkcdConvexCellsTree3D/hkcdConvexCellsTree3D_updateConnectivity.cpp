#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkcdPlanarEntityDebugger.h"
#include "types/hkcdPlanarEntity.h"

// Havok 2014.1 hkcdPlanarEntity.h, hkcdPlanarSolid.h, hkcdPlanarGeometryPrimitivesCollection.h,
// hkcdPlanarGeometryPolygonCollection.h, hkcdConvexCellsCollection.h, hkcdPlanarGeometry.h,
// hkcdConvexCellsTree.h, hkcdConvexCellsTree3D.h, only what this function uses.
class hkcdPlanarGeometryPlanesCollection;


class hkcdPlanarSolid : public hkcdPlanarEntity
{
	public:

		struct NodeIdDiscriminant {};
		typedef hkHandle<hkUint32, 0xFFFFFFFFU, NodeIdDiscriminant> NodeId;
		typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

		struct Node
		{
			NodeId	m_parent;
			NodeId	m_left;
			NodeId	m_right;
			NodeId	m_nextFreeNodeId;
			PlaneId m_planeId;
			hkUint32 m_data;
			hkUint32 m_typeAndFlags;
		};

		struct NodeStorage : public hkReferencedObject
		{
			__forceinline Node& accessNode(NodeId nodeId)			{ return m_storage[nodeId.value()]; }

			hkArray<Node> m_storage;
			NodeId m_firstFreeNodeId;
		};

		__forceinline Node& accessNode(NodeId nodeId) { return m_nodes->accessNode(nodeId); }

		hkRefPtr<NodeStorage> m_nodes;
		hkRefPtr<const hkcdPlanarGeometryPlanesCollection> m_planes;
		NodeId m_rootNodeId;
};

namespace hkcdPlanarGeometryPrimitives
{
	template <int LogMaxN>
	class Collection : public hkReferencedObject
	{
		public:

			enum
			{
				LOG_MIN_BLOCK_SIZE	= 2,
				LOG_MAX_BLOCK_SIZE	= LogMaxN,
				MIN_BLOCK_SIZE		= (1 << LOG_MIN_BLOCK_SIZE),
				MAX_BLOCK_SIZE		= (1 << LOG_MAX_BLOCK_SIZE),
				LOG_MAX_DIVISIONS	= 5,
				MAX_DIVISIONS		= (1 << LOG_MAX_DIVISIONS),
				NUM_SECONDARY_BMPS	= LOG_MAX_BLOCK_SIZE - LOG_MIN_BLOCK_SIZE,
				INVALID_BLOCK_ADDR	= 0,
				END_PAYLOAD_BIT		= LogMaxN			+ 1,
				END_BLOCK_BIT		= END_PAYLOAD_BIT	+ 1,
				FREE_BLOCK_BIT		= END_BLOCK_BIT		+ 1,
				END_PAYLOAD_FLAG	= 1 << END_PAYLOAD_BIT,
				END_BLOCK_FLAG		= 1 << END_BLOCK_BIT,
				FREE_BLOCK_FLAG		= 1 << FREE_BLOCK_BIT,
				BLOCK_FLAGS_MASK	= (hkUint32)(-1 << END_PAYLOAD_BIT),
				PAYLOAD_MASK		= ~BLOCK_FLAGS_MASK,
			};

			hkUint32 blockAlloc(hkUint32& blockSize);

			__forceinline void blockFree(hkUint32 blockAddr)
			{
				blockFree(blockAddr, computePayloadSize(blockAddr));
			}

			void blockFree(hkUint32 blockAddr, hkUint32 payloadLen);

		protected:

			__forceinline hkUint32 computePayloadSize(hkUint32 blockAddr) const
			{
				hkUint32 nextBlockAddr = blockAddr;
				while ( !(m_storage[nextBlockAddr++] & END_PAYLOAD_FLAG) ) {}
				return nextBlockAddr - blockAddr;
			}

		protected:

			hkArray<int> m_storage;
			hkUint32 m_primaryBitmap;
			hkUint32 m_secondaryBitmaps[NUM_SECONDARY_BMPS];
			hkUint32 m_freeBlocks[NUM_SECONDARY_BMPS][MAX_DIVISIONS];
	};
}

class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_BIT>
{
	public:

		struct PolygonIdDiscriminant {};
		typedef hkHandle<hkUint32, INVALID_BLOCK_ADDR, PolygonIdDiscriminant> PolygonId;

		struct Polygon
		{
			__forceinline void setMaterialId(int mtlId)			{ m_materialId = (mtlId & PAYLOAD_MASK) | (m_materialId & BLOCK_FLAGS_MASK); }
			__forceinline hkUint32 getNegCellId() const		{ return m_negCellId & PAYLOAD_MASK; }
			__forceinline void setNegCellId(hkUint32 cellId)	{ m_negCellId = (cellId & PAYLOAD_MASK) | (m_negCellId & BLOCK_FLAGS_MASK); }
			__forceinline hkUint32 getPosCellId() const		{ return m_posCellId & PAYLOAD_MASK; }
			__forceinline void setPosCellId(hkUint32 cellId)	{ m_posCellId = (cellId & PAYLOAD_MASK) | (m_posCellId & BLOCK_FLAGS_MASK); }

		protected:

			hkUint32 m_materialId;
			hkUint32 m_posCellId;
			hkUint32 m_negCellId;
			hkUint32 m_supportId;
		};

		__forceinline Polygon& accessPolygon(PolygonId polyId)
		{
			return *reinterpret_cast<Polygon*>(&m_storage[polyId.value()]);
		}
};

class hkcdConvexCellsCollection : public hkcdPlanarGeometryPrimitives::Collection<hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_BIT>
{
	public:

		struct CellIdDiscriminant {};
		typedef hkHandle<hkUint32, INVALID_BLOCK_ADDR, CellIdDiscriminant> CellId;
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
			friend class hkcdConvexCellsCollection;

			enum
			{
				USER_DATA_OFFSET		= 0,
				FLAGS_OFFSET			= 1,
				BOUNDARY_POLY_OFFSET	= 2,
			};

			__forceinline bool isLeaf() const		{ return (m_flags & CELL_LEAF_MASK); }
			__forceinline PolygonId getBoundaryPolygonId(int i) const
			{
				return PolygonId((&m_flags)[1 + i] & PAYLOAD_MASK);
			}
			__forceinline void setBoundaryPolygonId(int i, PolygonId pid)
			{
				hkUint32& p = (&m_flags)[1 + i];
				p = (p & BLOCK_FLAGS_MASK) | (pid.valueUnchecked() & PAYLOAD_MASK);
			}
			__forceinline int isEmpty() const		{ return (m_flags & CELL_EMPTY_MASK); }
			__forceinline int isSolid() const		{ return (m_flags & CELL_SOLID_MASK); }
			__forceinline void setEmpty()			{ m_flags &= ~CELL_SOLID_MASK; m_flags |= CELL_EMPTY_MASK; }
			__forceinline void setSolid()			{ m_flags &= ~CELL_EMPTY_MASK; m_flags |= CELL_SOLID_MASK; }
			__forceinline void setLeaf(bool leaf)	{ if ( leaf ) m_flags = m_flags | CELL_LEAF_MASK; else m_flags = m_flags & (~CELL_LEAF_MASK); }
			__forceinline hkUint32 getUserData() const	{ return m_userData & PAYLOAD_MASK; }
			__forceinline void setUserData(hkUint32 data)
			{
				m_userData = (m_userData & (~PAYLOAD_MASK)) | (data & PAYLOAD_MASK);
			}

		protected:

			hkUint32 m_userData;
			hkUint32 m_flags;
		};

		__forceinline const Cell& getCell(CellId cellId) const
		{
			return *reinterpret_cast<const Cell*>(&m_storage[cellId.value()]);
		}

		__forceinline Cell& accessCell(CellId cellId)
		{
			return *reinterpret_cast<Cell*>(&m_storage[cellId.value()]);
		}

		__forceinline int getNumBoundaryPolygons(CellId cellId) const
		{
			const int* polys = &m_storage[cellId.value() + hkcdConvexCellsCollection::Cell::FLAGS_OFFSET];
			int count = 0;
			while ( !(polys[count++] & END_PAYLOAD_FLAG) ) {}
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

		__forceinline void freeCell(CellId cellId)
		{
			blockFree(cellId.value());
		}
};

class hkcdPlanarGeometry : public hkcdPlanarEntity
{
	public:

		typedef hkcdPlanarGeometryPolygonCollection::Polygon Polygon;
		typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;

		__forceinline Polygon& accessPolygon(PolygonId polyId)	{ return m_polys->accessPolygon(polyId); }

	protected:

		hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
		hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;
};

template <class CellType, class CellIdType, class CellStorage>
class hkcdConvexCellsTree : public hkcdPlanarEntity
{
	public:

		typedef CellType					Cell;
		typedef CellIdType					CellId;
		typedef hkcdPlanarSolid::NodeId		NodeId;
		typedef hkcdPlanarGeometryPolygonCollection::Polygon	Polygon;
		typedef hkcdPlanarGeometryPolygonCollection::PolygonId	PolygonId;
		typedef hkcdPlanarGeometryPrimitives::PlaneId			PlaneId;

	protected:

		hkRefPtr<CellStorage> m_cells;
		hkRefPtr<hkcdPlanarGeometry> m_mesh;
};

class hkcdConvexCellsTree3D : public hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell, hkcdConvexCellsCollection::CellId, hkcdConvexCellsCollection>
{
	public:

		enum PolygonSurfaceType
		{
			POLY_SURFACE_OPEN			= 0,
			POLY_SURFACE_DIRECT			= 0x01,
			POLY_SURFACE_INDIRECT		= 0x02,
			POLY_SURFACE_WATERTIGHT		= POLY_SURFACE_DIRECT | POLY_SURFACE_INDIRECT,
			POLY_SURFACE_INVALID		= 0x04,
			POLY_VISITED_FLAG			= 0x10,
		};

		__forceinline const Cell& getCell(CellId cellId) const	{ return m_cells->getCell(cellId); }
		__forceinline Cell& accessCell(CellId cellId)			{ return m_cells->accessCell(cellId); }

	protected:

		void updateConnectivity(hkcdPlanarSolid* solid, CellId cellId, PolygonId splitPolygonId, PolygonId insidePolyId, PolygonId outsidePolyId, PlaneId splitPlaneId);
};

// Replaces the neighbour cell across the split polygon by a copy whose boundary has the two new halves, then links them.
// src: PC_PDB_2019 0x141fda560
void hkcdConvexCellsTree3D::updateConnectivity(hkcdPlanarSolid* solid, CellId cellId, PolygonId splitPolygonId, PolygonId insidePolyId, PolygonId outsidePolyId, PlaneId splitPlaneId)
{
	Polygon& splitPoly = m_mesh->accessPolygon(splitPolygonId);
	const CellId n1Id(splitPoly.getNegCellId());
	const CellId n2Id(splitPoly.getPosCellId());
	CellId otherCellId = (n1Id == cellId) ? n2Id : n1Id;

	if ( otherCellId.isValid() )
	{
		const Cell& otherCell = getCell(otherCellId);
		const int numBoundaryPolys = m_cells->getNumBoundaryPolygons(otherCellId);

		hkArray<PolygonId> polyIds;
		polyIds.reserve(numBoundaryPolys + 1);
		for (int k = 0; k < numBoundaryPolys; k++)
		{
			const PolygonId pid = otherCell.getBoundaryPolygonId(k);
			if ( pid != splitPolygonId )
			{
				polyIds.pushBack(pid);
			}
		}
		polyIds.pushBack(insidePolyId);
		polyIds.pushBack(outsidePolyId);

		const CellId newCellId = m_cells->allocCell(polyIds.getSize());
		Cell& newCell = accessCell(newCellId);
		for (int k = polyIds.getSize() - 1; k >= 0; k--)
		{
			newCell.setBoundaryPolygonId(k, polyIds[k]);

			Polygon& poly = m_mesh->accessPolygon(polyIds[k]);
			poly.setNegCellId((poly.getNegCellId() == otherCellId.value()) ? newCellId.value() : poly.getNegCellId());
			poly.setPosCellId((poly.getPosCellId() == otherCellId.value()) ? newCellId.value() : poly.getPosCellId());
		}

		const NodeId nodeId(getCell(otherCellId).getUserData());
		solid->accessNode(nodeId).m_data = newCellId.value();
		accessCell(newCellId).setUserData(nodeId.value());

		const Cell& oldCell = getCell(otherCellId);
		if ( oldCell.isSolid() )
		{
			newCell.setSolid();
		}
		if ( oldCell.isEmpty() )
		{
			newCell.setEmpty();
		}
		newCell.setLeaf(oldCell.isLeaf());

		m_cells->freeCell(otherCellId);
		otherCellId = newCellId;
	}

	Polygon& insidePoly		= m_mesh->accessPolygon(insidePolyId);
	Polygon& outsidePoly	= m_mesh->accessPolygon(outsidePolyId);
	const bool splitPolyNeg	= (n1Id == cellId);
	insidePoly.setNegCellId(splitPolyNeg ? cellId.value() : otherCellId.value());
	insidePoly.setPosCellId(splitPolyNeg ? otherCellId.value() : cellId.value());
	outsidePoly.setNegCellId(splitPolyNeg ? cellId.value() : otherCellId.value());
	outsidePoly.setPosCellId(splitPolyNeg ? otherCellId.value() : cellId.value());
	splitPoly.setMaterialId(POLY_SURFACE_INVALID);
}
