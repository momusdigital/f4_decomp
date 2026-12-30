#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkcdPlanarEntityDebugger.h"
#include "types/hkcdPlanarEntity.h"

// Havok 2014.1 hkcdPlanarGeometryPrimitivesCollection.h/.inl, hkcdPlanarEntity.h, hkcdPlanarGeometryPolygonCollection.h/.inl,
// hkcdConvexCellsCollection.h/.inl, hkcdPlanarGeometry.h/.inl, hkcdConvexCellsTree.h, hkcdConvexCellsTree3D.h/.inl,
// only what this function uses.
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
				__forceinline int isFree() const		{ return (m_prevBlockAddr & FREE_BLOCK_FLAG); }
				__forceinline int isAllocated() const	{ return !isFree(); }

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


class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_BIT>
{
	public:

		struct PolygonIdDiscriminant {};
		typedef hkHandle<hkUint32, INVALID_BLOCK_ADDR, PolygonIdDiscriminant> PolygonId;

		struct Polygon
		{
			__forceinline hkUint32 getNegCellId() const		{ return m_negCellId & PAYLOAD_MASK; }
			__forceinline hkUint32 getPosCellId() const		{ return m_posCellId & PAYLOAD_MASK; }

		protected:

			hkUint32 m_materialId;
			hkUint32 m_posCellId;
			hkUint32 m_negCellId;
			hkUint32 m_supportId;
		};

		__forceinline const Polygon& getPolygon(PolygonId polyId) const
		{
			return *reinterpret_cast<const Polygon*>(&m_storage[polyId.value()]);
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

		protected:

			hkUint32 m_userData;
			hkUint32 m_flags;
		};

		__forceinline const Cell& getCell(CellId cellId) const
		{
			return *reinterpret_cast<const Cell*>(&m_storage[cellId.value()]);
		}

		__forceinline int getNumBoundaryPolygons(CellId cellId) const
		{
			const int* polys = &m_storage[cellId.value() + hkcdConvexCellsCollection::Cell::FLAGS_OFFSET];
			int count = 0;
			while ( !(polys[count++] & END_PAYLOAD_FLAG) ) {}
			return count - 1;
		}

		__forceinline CellId getFirstCellId() const				{ return getNextCellId(CellId(INVALID_BLOCK_ADDR)); }
		__forceinline CellId getNextCellId(CellId cellId) const	{ return CellId(getNextAllocatedAddress(cellId.valueUnchecked())); }
};

class hkcdPlanarGeometry : public hkcdPlanarEntity
{
	public:

		typedef hkcdPlanarGeometryPolygonCollection::Polygon Polygon;
		typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;

		__forceinline const Polygon& getPolygon(PolygonId polyId) const	{ return m_polys->getPolygon(polyId); }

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
		typedef hkcdPlanarGeometryPolygonCollection::Polygon	Polygon;
		typedef hkcdPlanarGeometryPolygonCollection::PolygonId	PolygonId;

	protected:

		hkRefPtr<CellStorage> m_cells;
		hkRefPtr<hkcdPlanarGeometry> m_mesh;
};

class hkcdConvexCellsTree3D : public hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell, hkcdConvexCellsCollection::CellId, hkcdConvexCellsCollection>
{
	public:

		__forceinline const Cell& getCell(CellId cellId) const	{ return m_cells->getCell(cellId); }

	protected:

		CellId findOutputCell();
};

// Returns the first leaf cell that has a boundary polygon with no cell on one side.
// src: PC_PDB_2019 0x141fda9c0
hkcdConvexCellsTree3D::CellId hkcdConvexCellsTree3D::findOutputCell()
{
	for (CellId cellId = m_cells->getFirstCellId(); cellId.isValid(); cellId = m_cells->getNextCellId(cellId))
	{
		const Cell& cell = getCell(cellId);
		if ( cell.isLeaf() )
		{
			const int numBoundaryPolys = m_cells->getNumBoundaryPolygons(cellId);
			for (int k = 0; k < numBoundaryPolys; k++)
			{
				const Polygon& poly = m_mesh->getPolygon(cell.getBoundaryPolygonId(k));
				if ( !poly.getNegCellId() || !poly.getPosCellId() )
				{
					return cellId;
				}
			}
		}
	}

	return CellId::invalid();
}
