#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkcdPlanarEntityDebugger.h"
#include "types/hkcdPlanarGeometry.h"
#include "types/hkcdPlanarEntity.h"

// Havok 2014.1 hkcdPlanarGeometryPrimitivesCollection.h/.inl, hkcdPlanarEntity.h, hkcdPlanarSolid.h/.inl, hkcdConvexCellsCollection.h/.inl,
// hkcdConvexCellsTree.h, hkcdConvexCellsTree3D.h/.inl, only what this function uses.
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

		protected:

			struct Block
			{
				__forceinline void setAllocated()
				{
					m_prevBlockAddr &= ~FREE_BLOCK_FLAG;
					this[m_size - 1] &= ~FREE_BLOCK_FLAG;
				}

				__forceinline int isFree() const		{ return (m_prevBlockAddr & FREE_BLOCK_FLAG); }
				__forceinline int isAllocated() const	{ return !isFree(); }

				__forceinline void setSize(int size)
				{
					m_size = size;
					this[size - 2] = size;
					this[size - 1] |= END_BLOCK_FLAG;
				}

				__forceinline hkUint32 getSize() const	{ return m_size; }

				hkUint32 m_prevBlockAddr;
				hkUint32 m_nextBlockAddr;
				hkUint32 m_size;
				hkUint32 m_endTerminator;
			};

			__forceinline const Block* getFreeBlock(hkUint32 polyId) const
			{
				return reinterpret_cast<const Block*>(&m_storage[polyId]);
			}

			__forceinline hkUint32 getNextAllocatedAddress(hkUint32 blockAddr) const
			{
				const hkUint32 maxAddr	= m_storage.getSize() - MIN_BLOCK_SIZE;

				do
				{
					const Block* block = getFreeBlock(blockAddr);
					if ( block->isAllocated() )
					{
						while ( !(m_storage[blockAddr++] & END_BLOCK_FLAG) ) {}
					}
					else
					{
						const hkUint32 blockSize = block->getSize();
						blockAddr += blockSize;
					}
				} while ( (blockAddr < maxAddr) && getFreeBlock(blockAddr)->isFree() );

				return (blockAddr < maxAddr) ? blockAddr : (int)INVALID_BLOCK_ADDR;
			}

		protected:

			hkArray<int> m_storage;
			hkUint32 m_primaryBitmap;
			hkUint32 m_secondaryBitmaps[NUM_SECONDARY_BMPS];
			hkUint32 m_freeBlocks[NUM_SECONDARY_BMPS][MAX_DIVISIONS];
	};
}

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
			__forceinline const Node& getNode(NodeId nodeId) const	{ return m_storage[nodeId.value()]; }

			protected:

			hkArray<Node> m_storage;
			NodeId m_firstFreeNodeId;
		};

		__forceinline const Node& getNode(NodeId nodeId) const	{ return m_nodes->getNode(nodeId); }

		__forceinline NodeTypes getNodeLabel(NodeId nodeId) const
		{
			const Node& node = getNode(nodeId);
			return (hkcdPlanarSolid::NodeTypes)node.m_typeAndFlags;
		}

	protected:

		hkRefPtr<NodeStorage> m_nodes;
		hkRefPtr<const hkcdPlanarGeometryPlanesCollection> m_planes;
		NodeId m_rootNodeId;
};

class hkcdConvexCellsCollection : public hkcdPlanarGeometryPrimitives::Collection<hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_BIT>
{
	public:

		struct CellIdDiscriminant {};
		typedef hkHandle<hkUint32, INVALID_BLOCK_ADDR, CellIdDiscriminant> CellId;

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
			__forceinline bool isLeaf() const	{ return (m_flags & CELL_LEAF_MASK); }
			__forceinline void setEmpty()		{ m_flags &= ~CELL_SOLID_MASK;	m_flags |= CELL_EMPTY_MASK; }
			__forceinline void setSolid()		{ m_flags &= ~CELL_EMPTY_MASK;	m_flags |= CELL_SOLID_MASK; }
			__forceinline void setLabel(Labels l)
			{
				if ( l == CELL_SOLID )	{	setSolid();	}
				else					{	setEmpty();	}
			}
			__forceinline hkUint32 getUserData() const	{ return m_userData & PAYLOAD_MASK; }

		protected:

			hkUint32 m_userData;
			hkUint32 m_flags;
		};

		__forceinline Cell& accessCell(CellId cellId)
		{
			return *reinterpret_cast<Cell*>(&m_storage[cellId.value()]);
		}

		__forceinline CellId getFirstCellId() const				{ return getNextCellId(CellId(INVALID_BLOCK_ADDR)); }
		__forceinline CellId getNextCellId(CellId cellId) const	{ return CellId(getNextAllocatedAddress(cellId.valueUnchecked())); }
};

template <class CellType, class CellIdType, class CellStorage>
class hkcdConvexCellsTree : public hkcdPlanarEntity
{
	public:

		typedef CellType					Cell;
		typedef CellIdType					CellId;

	protected:

		hkRefPtr<CellStorage> m_cells;
		hkRefPtr<hkcdPlanarGeometry> m_mesh;
};

class hkcdConvexCellsTree3D : public hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell, hkcdConvexCellsCollection::CellId, hkcdConvexCellsCollection>
{
	public:

		void relabelCellsFromSolid(const hkcdPlanarSolid* solid);

		__forceinline Cell& accessCell(CellId cellId)	{ return m_cells->accessCell(cellId); }
};

// Copies the in / out label of each leaf cell's solid node onto the cell.
// src: PC_PDB_2019 0x141fd9af0
void hkcdConvexCellsTree3D::relabelCellsFromSolid(const hkcdPlanarSolid* solid)
{
	for (CellId cellId = m_cells->getFirstCellId(); cellId.isValid(); cellId = m_cells->getNextCellId(cellId))
	{
		Cell& cell = accessCell(cellId);
		if ( cell.isLeaf() )
		{
			const hkcdPlanarSolid::NodeId nodeId(cell.getUserData());
			if ( nodeId.isValid() )
			{
				cell.setLabel((solid->getNodeLabel(nodeId) == hkcdPlanarSolid::NODE_TYPE_IN) ? hkcdConvexCellsCollection::CELL_SOLID : hkcdConvexCellsCollection::CELL_EMPTY);
			}
		}
	}
}