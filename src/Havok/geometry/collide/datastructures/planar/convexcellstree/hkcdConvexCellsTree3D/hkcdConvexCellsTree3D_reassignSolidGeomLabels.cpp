#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkcdPlanarEntityDebugger.h"
#include "types/hkcdPlanarGeometry.h"
#include "types/hkcdPlanarEntity.h"

// Havok 2014.1 hkcdPlanarEntity, hkcdPlanarSolid, hkcdConvexCellsCollection, hkcdConvexCellsTree3D, only what this function uses.
class hkcdPlanarGeometryPlanesCollection;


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
				INVALID_BLOCK_ADDR	= 0,
				END_PAYLOAD_BIT		= LogMaxN + 1,
				BLOCK_FLAGS_MASK	= (hkUint32)(-1 << END_PAYLOAD_BIT),
				PAYLOAD_MASK		= ~BLOCK_FLAGS_MASK,
			};

		protected:

			hkArray<int> m_storage;
	};
}

class hkcdPlanarGeometryPolygonCollection
{
	public:

		struct PolygonIdDiscriminant {};
		typedef hkHandle<hkUint32, 0, PolygonIdDiscriminant> PolygonId;
};

class hkcdConvexCellsCollection : public hkcdPlanarGeometryPrimitives::Collection<hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_BIT>
{
	public:

		struct CellIdDiscriminant {};
		typedef hkHandle<hkUint32, INVALID_BLOCK_ADDR, CellIdDiscriminant> CellId;

		enum
		{
			CELL_EMPTY_BIT		= 0,
			CELL_SOLID_BIT		= 1,
			CELL_EMPTY_MASK		= (1 << CELL_EMPTY_BIT),
			CELL_SOLID_MASK		= (1 << CELL_SOLID_BIT),
		};

		struct Cell
		{
			__forceinline int isSolid() const	{	return (m_flags & CELL_SOLID_MASK);	}
			__forceinline void setUserData(hkUint32 data)
			{
				m_userData = (m_userData & (~PAYLOAD_MASK)) | (data & PAYLOAD_MASK);
			}

		protected:

			hkUint32 m_userData;
			hkUint32 m_flags;
		};

		__forceinline Cell& accessCell(CellId cellId)
		{
			return *reinterpret_cast<Cell*>(&m_storage[cellId.value()]);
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

	protected:

		hkRefPtr<CellStorage> m_cells;
		hkRefPtr<hkcdPlanarGeometry> m_mesh;
};

class hkcdConvexCellsTree3D : public hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell, hkcdConvexCellsCollection::CellId, hkcdConvexCellsCollection>
{
	public:

		typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;

		void reassignSolidGeomLabels(const hkcdPlanarGeometry& originalGeom, hkcdPlanarSolid* solid, const hkArray<PolygonId>& originalBoundaryPolygonIds, hkcdPlanarEntityDebugger* debugger);

	protected:

		void inferCellsLabels(hkcdPlanarEntityDebugger* debugger);
		void markBoundaryCells(const hkcdPlanarGeometry& originalGeom, const hkArray<PolygonId>& originalBoundaryPolygonIds, hkcdPlanarEntityDebugger* debugger);
};

// Labels the cells from the original boundary, then copies each cell's label back to the solid's IN / OUT leaf nodes.
// src: PC_PDB_2019 0x141fd9c60
void hkcdConvexCellsTree3D::reassignSolidGeomLabels(const hkcdPlanarGeometry& originalGeom, hkcdPlanarSolid* solid, const hkArray<PolygonId>& originalBoundaryPolygonIds, hkcdPlanarEntityDebugger* debugger)
{
	markBoundaryCells(originalGeom, originalBoundaryPolygonIds, debugger);
	inferCellsLabels(debugger);

	for (int ni = solid->m_nodes->m_storage.getSize() - 1; ni >= 0; ni--)
	{
		Node& node = solid->accessNode(NodeId(ni));
		if ( (node.m_typeAndFlags == hkcdPlanarSolid::NODE_TYPE_IN) || (node.m_typeAndFlags == hkcdPlanarSolid::NODE_TYPE_OUT) )
		{
			const CellId cellId(node.m_data);
			if ( !cellId.isValid() )
			{
				node.m_typeAndFlags = hkcdPlanarSolid::NODE_TYPE_UNKNOWN;
			}
			else
			{
				Cell& cell = m_cells->accessCell(cellId);
				cell.setUserData(ni);
				node.m_typeAndFlags = cell.isSolid() ? hkcdPlanarSolid::NODE_TYPE_IN : hkcdPlanarSolid::NODE_TYPE_OUT;
			}
		}
	}
}