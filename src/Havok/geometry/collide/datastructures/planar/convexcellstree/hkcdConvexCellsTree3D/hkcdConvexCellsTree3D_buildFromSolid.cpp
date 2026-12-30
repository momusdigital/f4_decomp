#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkcdPlanarEntityDebugger.h"
#include "types/hkcdPlanarEntity.h"

// Source: disassembly of 0x141fd5820 and 0x141fd6980 + Havok 2014.1 SDK headers (class layouts and
// inlines): hkcdPlanarEntity.h, hkcdPlanarSolid.h, hkcdPlanarGeometryPrimitivesCollection.h,
// hkcdPlanarGeometryPolygonCollection.h/.inl, hkcdPlanarGeometryPlanesCollection.h, hkcdPlanarGeometry.h/.inl,
// hkcdConvexCellsCollection.h/.inl, hkcdConvexCellsTree.h, hkcdConvexCellsTree3D.h/.inl, only what these functions use.
class hkcdPlanarGeometry;

class hkcdPlanarGeometryPlanesCollection
{
	public:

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
};


class hkcdPlanarSolid : public hkcdPlanarEntity
{
	public:

		struct NodeIdDiscriminant {};
		typedef hkHandle<hkUint32, 0xFFFFFFFFU, NodeIdDiscriminant> NodeId;
		typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

		enum NodeTypes
		{
			NODE_TYPE_INTERNAL	= 0x0,
			NODE_TYPE_IN		= 0x1,
			NODE_TYPE_OUT		= 0x2,
			NODE_TYPE_UNKNOWN	= 0x3,
			NODE_TYPE_INVALID	= 0x4,
			NODE_TYPE_FREE		= 0xF,
		};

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
			__forceinline Node& accessNode(NodeId nodeId)	{ return m_storage[nodeId.value()]; }

			hkArray<Node> m_storage;
			NodeId m_firstFreeNodeId;
		};

		__forceinline Node& accessNode(NodeId nodeId) { return m_nodes->accessNode(nodeId); }

		__forceinline const NodeId getRootNodeId() const	{ return m_rootNodeId; }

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

			enum
			{
				LOG_MIN_BLOCK_SIZE	= 2,
				MIN_BLOCK_SIZE		= (1 << LOG_MIN_BLOCK_SIZE),
			};

			hkUint32 blockAlloc(hkUint32& blockSize);

		protected:

			hkArray<int> m_storage;
	};
}

class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_BIT>
{
	public:

		struct PolygonIdDiscriminant {};
		typedef hkHandle<hkUint32, INVALID_BLOCK_ADDR, PolygonIdDiscriminant> PolygonId;
		struct VertexIdDiscriminant {};
		typedef hkHandle<hkUint32, PAYLOAD_MASK, VertexIdDiscriminant> VertexId;
		typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

		struct Polygon
		{
			__forceinline void setMaterialId(int mtlId)
			{
				m_materialId = (mtlId & PAYLOAD_MASK) | (m_materialId & BLOCK_FLAGS_MASK);
			}

			__forceinline void setSupportPlaneId(PlaneId pid)
			{
				m_supportId = (m_supportId & BLOCK_FLAGS_MASK) | (pid.valueUnchecked() & PAYLOAD_MASK);
			}

			__forceinline void setBoundaryPlaneId(int i, PlaneId pid)
			{
				hkUint32& p = (&m_supportId)[1 + (i << 1)];
				p = (p & BLOCK_FLAGS_MASK) | (pid.valueUnchecked() & PAYLOAD_MASK);
			}

			__forceinline void setVertexId(int i, VertexId vid)
			{
				hkUint32& v = (&m_supportId)[2 + (i << 1)];
				v = (v & BLOCK_FLAGS_MASK) | (vid.valueUnchecked() & PAYLOAD_MASK);
			}

			__forceinline void setNegCellId(hkUint32 cellId)
			{
				m_negCellId = (cellId & PAYLOAD_MASK) | (m_negCellId & BLOCK_FLAGS_MASK);
			}

			__forceinline void setPosCellId(hkUint32 cellId)
			{
				m_posCellId = (cellId & PAYLOAD_MASK) | (m_posCellId & BLOCK_FLAGS_MASK);
			}

			hkUint32 m_materialId;
			hkUint32 m_posCellId;
			hkUint32 m_negCellId;
			hkUint32 m_supportId;
		};

		__forceinline Polygon& accessPolygon(PolygonId polyId)
		{
			return *reinterpret_cast<Polygon*>(&m_storage[polyId.value()]);
		}

		__forceinline PolygonId alloc(PlaneId supportPlaneId, hkUint32 materialId, int numBoundaryPlanes)
		{
			const int numDataElem	= numBoundaryPlanes << 1;
			hkUint32 allocSize		= hkMath::max2<hkUint32>(MIN_BLOCK_SIZE, (sizeof(Polygon) / sizeof(int)) + numDataElem);
			const PolygonId polyId(blockAlloc(allocSize));

			Polygon& poly = accessPolygon(polyId);
			poly.setMaterialId(materialId);
			poly.setSupportPlaneId(supportPlaneId);

			hkUint32* planes = &poly.m_supportId;
			planes[numDataElem] |= END_PAYLOAD_FLAG;

			return polyId;
		}
};

class hkcdPlanarGeometry : public hkcdPlanarEntity
{
	public:

		typedef hkcdPlanarGeometryPlanesCollection					PlanesCollection;
		typedef hkcdPlanarGeometryPrimitives::PlaneId				PlaneId;
		typedef hkcdPlanarGeometryPolygonCollection::Polygon		Polygon;
		typedef hkcdPlanarGeometryPolygonCollection::PolygonId		PolygonId;
		typedef hkcdPlanarGeometryPolygonCollection::VertexId		VertexId;
		struct VertexStorage;

		void computePolygonApproxVertices(const PolygonId& polyId);

		__forceinline Polygon& accessPolygon(PolygonId polyId)
		{
			return m_polys->accessPolygon(polyId);
		}

		__forceinline PolygonId addPolygon(PlaneId supportPlane, hkUint32 material, int numBounds)
		{
			const PolygonId newPolyId	= m_polys->alloc(supportPlane, material, numBounds);
			Polygon& newPoly			= accessPolygon(newPolyId);

			for (int i = 0 ; i < numBounds ; i++)
			{
				newPoly.setVertexId(i, VertexId::invalid());
			}
			return newPolyId;
		}

	protected:

		hkRefPtr<PlanesCollection> m_planes;
		hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;
		hkRefPtr<VertexStorage> m_vertices;
};

class hkcdConvexCellsCollection : public hkcdPlanarGeometryPrimitives::Collection<hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_BIT>
{
	public:

		struct CellIdDiscriminant {};
		typedef hkHandle<hkUint32, INVALID_BLOCK_ADDR, CellIdDiscriminant> CellId;
		typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;

		enum Labels
		{
			CELL_UNKNOWN		= 0,
			CELL_EMPTY			= 1,
			CELL_SOLID			= 2,
		};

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
			__forceinline void setEmpty()				{	m_flags &= ~CELL_SOLID_MASK;	m_flags |= CELL_EMPTY_MASK;	}
			__forceinline void setSolid()				{	m_flags &= ~CELL_EMPTY_MASK;	m_flags |= CELL_SOLID_MASK;	}
			__forceinline void setLeaf(bool leaf)		{	if ( leaf )		m_flags = m_flags | CELL_LEAF_MASK;		else m_flags = m_flags & (~CELL_LEAF_MASK); }

			__forceinline void setLabel(Labels l)
			{
				if ( l == CELL_SOLID )	{	setSolid();	}
				else					{	setEmpty();	}
			}

			__forceinline void setBoundaryPolygonId(int i, PolygonId pid)
			{
				hkUint32& p = (&m_flags)[1 + i];
				p = (p & BLOCK_FLAGS_MASK) | (pid.valueUnchecked() & PAYLOAD_MASK);
			}

			__forceinline void setUserData(hkUint32 data)
			{
				m_userData = (m_userData & (~PAYLOAD_MASK)) | (data & PAYLOAD_MASK);
			}

			hkUint32 m_userData;
			hkUint32 m_flags;
		};

		__forceinline Cell& accessCell(CellId cellId)
		{
			return *reinterpret_cast<Cell*>(&m_storage[cellId.value()]);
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

template <class CellType, class CellIdType, class CellStorage>
class hkcdConvexCellsTree : public hkcdPlanarEntity
{
	public:

		typedef CellType					Cell;
		typedef CellIdType					CellId;
		typedef hkcdPlanarSolid::NodeId		NodeId;
		typedef hkcdPlanarSolid::Node		Node;
		typedef hkcdPlanarGeometryPlanesCollection			PlanesCollection;
		typedef hkcdPlanarGeometryPlanesCollection::Bounds	Bounds;
		typedef hkcdPlanarGeometry::Polygon					Polygon;
		typedef hkcdPlanarGeometry::PolygonId				PolygonId;

	protected:

		hkRefPtr<CellStorage> m_cells;
		hkRefPtr<hkcdPlanarGeometry> m_mesh;
};

class hkcdConvexCellsTree3D : public hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell, hkcdConvexCellsCollection::CellId, hkcdConvexCellsCollection>
{
	public:

		typedef hkcdConvexCellsCollection::Labels		CellLabel;
		typedef hkcdPlanarGeometryPrimitives::PlaneId	PlaneId;

		enum PolygonSurfaceType
		{
			POLY_SURFACE_OPEN			= 0,
			POLY_SURFACE_DIRECT			= 0x01,
			POLY_SURFACE_INDIRECT		= 0x02,
			POLY_SURFACE_WATERTIGHT		= POLY_SURFACE_DIRECT | POLY_SURFACE_INDIRECT,
			POLY_SURFACE_INVALID		= 0x04,

			POLY_VISITED_FLAG			= 0x10,
		};

		void buildFromSolid(hkcdPlanarSolid* planes);
		void splitCell(hkcdPlanarSolid* solid, CellId cellId, PlaneId splitPlaneId, CellId& insideCellIdOut, CellId& outsideCellIdOut);
		CellId createBoundaryCell();

		__forceinline Cell& accessCell(CellId cellId)	{	return m_cells->accessCell(cellId);	}

	protected:

		PolygonId m_boundingPolys[PlanesCollection::NUM_BOUNDS];
		bool m_buildCellConnectivity;
};

// Allocates the root box cell: six boundary polygons, one per bound plane, each edged by the four
// neighbouring bound planes; with connectivity on, each polygon records the cell on its positive side.
// @f4-second-body 0x141fd6980
hkcdConvexCellsTree3D::CellId hkcdConvexCellsTree3D::createBoundaryCell()
{
	CellId cellId = m_cells->allocCell(PlanesCollection::NUM_BOUNDS);
	Cell& cell = accessCell(cellId);

	const Bounds polyBounds[PlanesCollection::NUM_BOUNDS][4] =
	{
		{ PlanesCollection::BOUND_NEG_Y, PlanesCollection::BOUND_NEG_Z, PlanesCollection::BOUND_POS_Y, PlanesCollection::BOUND_POS_Z },
		{ PlanesCollection::BOUND_NEG_Y, PlanesCollection::BOUND_POS_Z, PlanesCollection::BOUND_POS_Y, PlanesCollection::BOUND_NEG_Z },
		{ PlanesCollection::BOUND_NEG_Z, PlanesCollection::BOUND_NEG_X, PlanesCollection::BOUND_POS_Z, PlanesCollection::BOUND_POS_X },
		{ PlanesCollection::BOUND_NEG_Z, PlanesCollection::BOUND_POS_X, PlanesCollection::BOUND_POS_Z, PlanesCollection::BOUND_NEG_X },
		{ PlanesCollection::BOUND_NEG_Y, PlanesCollection::BOUND_POS_X, PlanesCollection::BOUND_POS_Y, PlanesCollection::BOUND_NEG_X },
		{ PlanesCollection::BOUND_NEG_Y, PlanesCollection::BOUND_NEG_X, PlanesCollection::BOUND_POS_Y, PlanesCollection::BOUND_POS_X },
	};

	for (int i = 0; i < PlanesCollection::NUM_BOUNDS; i++)
	{
		m_boundingPolys[i] = m_mesh->addPolygon(PlaneId(i), 0, 4);
		cell.setBoundaryPolygonId(i, m_boundingPolys[i]);

		Polygon& poly = m_mesh->accessPolygon(m_boundingPolys[i]);
		if ( m_buildCellConnectivity )
		{
			poly.setPosCellId(cellId.value());
			poly.setNegCellId(CellId::invalid().valueUnchecked());
			poly.setMaterialId(POLY_SURFACE_INVALID);
		}

		for (int k = 0; k < 4; k++)
		{
			poly.setBoundaryPlaneId(k, PlaneId(polyBounds[i][k]));
		}

		m_mesh->computePolygonApproxVertices(m_boundingPolys[i]);
	}

	return cellId;
}

// Walks the solid's BSP tree from the root, splitting the boundary cell at each internal node
// and labelling the leaf cells solid or empty.
// src: PC_PDB_2019 0x141fd5820
void hkcdConvexCellsTree3D::buildFromSolid(hkcdPlanarSolid* solid)
{
	{
		const CellId rootCellId = createBoundaryCell();
		solid->accessNode(solid->m_rootNodeId).m_data = rootCellId.value();
		accessCell(rootCellId).setUserData(solid->m_rootNodeId.value());
	}

	hkArray<NodeId> nodeStack;
	nodeStack.pushBack(solid->getRootNodeId());

	while ( nodeStack.getSize() )
	{
		const Node& node = solid->accessNode(nodeStack[0]);
		nodeStack.removeAt(0);

		const CellId cellId(node.m_data);
		if ( node.m_typeAndFlags == hkcdPlanarSolid::NODE_TYPE_INTERNAL )
		{
			CellId splitInside		= CellId::invalid();
			CellId outCell		= CellId::invalid();
			if ( cellId.isValid() )
			{
				splitCell(solid, cellId, node.m_planeId, splitInside, outCell);
			}
			const CellId insideCellId	= splitInside;
			const CellId outsideCellId	= outCell;

			solid->accessNode(node.m_left).m_data = insideCellId.valueUnchecked();
			if ( insideCellId.isValid() )
			{
				accessCell(insideCellId).setUserData(node.m_left.value());
			}
			nodeStack.pushBack(node.m_left);

			solid->accessNode(node.m_right).m_data = outsideCellId.valueUnchecked();
			if ( outsideCellId.isValid() )
			{
				accessCell(outsideCellId).setUserData(node.m_right.value());
			}
			nodeStack.pushBack(node.m_right);
		}
		else if ( cellId.isValid() )
		{
			Cell& cell = accessCell(cellId);
			cell.setLeaf(true);
			cell.setLabel((node.m_typeAndFlags == hkcdPlanarSolid::NODE_TYPE_IN) ? hkcdConvexCellsCollection::CELL_SOLID : hkcdConvexCellsCollection::CELL_EMPTY);
		}
	}
}
