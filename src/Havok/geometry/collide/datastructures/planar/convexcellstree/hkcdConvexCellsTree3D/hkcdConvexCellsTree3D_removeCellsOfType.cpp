#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkcdPlanarEntityDebugger.h"
#include "types/hkcdPlanarEntity.h"

// Havok 2014.1 hkSort.h, only what this function uses.
namespace hkAlgorithm
{
	template<typename T>
	class less
	{
		public:

			__forceinline hkBool32 operator() ( const T& a, const T& b )
			{
				return ( a < b );
			}
	};

	template <typename T>
	class eq
	{
		public:

			__forceinline hkBool32 operator() (const T& a, const T& b)
			{
				return (a == b);
			}
	};

	template< typename T, typename L >
	void __cdecl quickSortRecursive(T *pArr, int d, int h, L cmpLess);

	template<typename T, typename L>
	__forceinline void __cdecl quickSort(T *pArr, int iSize, L cmpLess)
	{
		if (iSize > 1)
		{
			int	low = 0;
			int high = iSize - 1;
			quickSortRecursive(pArr,low,high, cmpLess);
		}
	}

	template<typename T>
	__forceinline void __cdecl quickSort(T *pArr, int iSize)
	{
		quickSort( pArr, iSize, less<T>() );
	}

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
				elements[++prev] = elements[crt];
			}
		}

		return prev + 1;
	}

	template <typename T>
	__forceinline int removeDuplicatesFromSortedList(T* elements, int numElements)
	{
		return removeDuplicatesFromSortedList(elements, numElements, eq<T>());
	}
}

// Havok 2014.1 hkcdPlanarEntity.h, hkcdPlanarGeometryPrimitivesCollection.h, hkcdPlanarGeometryPolygonCollection.h,
// hkcdPlanarGeometry.h, hkcdConvexCellsCollection.h, hkcdConvexCellsTree.h, hkcdConvexCellsTree3D.h, only what this function uses.
class hkcdPlanarGeometryPlanesCollection;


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

			__forceinline void blockFree(hkUint32 blockAddr)
			{
				blockFree(blockAddr, computePayloadSize(blockAddr));
			}

			void blockFree(hkUint32 blockAddr, hkUint32 payloadLen);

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

			__forceinline int isPrevPhysicalBlockFree(hkUint32 blockAddr) const
			{
				const hkUint32 prevBlockEnd = m_storage[blockAddr - 1];
				return (int)(prevBlockEnd & FREE_BLOCK_FLAG);
			}

			__forceinline hkUint32 getPrevFreePhysicalBlockSize(hkUint32 blockAddr) const
			{
				return m_storage[blockAddr - 2];
			}

			__forceinline hkUint32 computePayloadSize(hkUint32 blockAddr) const
			{
				hkUint32 nextBlockAddr = blockAddr;
				while ( !(m_storage[nextBlockAddr++] & END_PAYLOAD_FLAG) ) {}
				return nextBlockAddr - blockAddr;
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

			__forceinline hkUint32 getPrevAllocatedAddress(int blockAddr) const
			{
				do
				{
					if ( isPrevPhysicalBlockFree((hkUint32)blockAddr) )
					{
						const hkUint32 prevBlockSize = getPrevFreePhysicalBlockSize(blockAddr);
						blockAddr -= prevBlockSize;
					}
					else
					{
						blockAddr -= 2;
						while ( !((blockAddr < INVALID_BLOCK_ADDR) || (m_storage[blockAddr] & END_BLOCK_FLAG)) )
						{
							blockAddr--;
						}
						blockAddr++;
					}
				} while ( (blockAddr > INVALID_BLOCK_ADDR) && getFreeBlock(blockAddr)->isFree() );

				return blockAddr;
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
};

class hkcdPlanarGeometry : public hkcdPlanarEntity
{
	public:

		typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;

		void removePolygons(const hkArray<PolygonId>& polygonIds);

	protected:

		hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
		hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;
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
			enum
			{
				USER_DATA_OFFSET		= 0,
				FLAGS_OFFSET			= 1,
				BOUNDARY_POLY_OFFSET	= 2,
			};

			__forceinline PolygonId getBoundaryPolygonId(int i) const	{ return PolygonId((&m_flags)[1 + i] & PAYLOAD_MASK); }
			__forceinline int isEmpty() const	{ return (m_flags & CELL_EMPTY_MASK); }
			__forceinline int isSolid() const	{ return (m_flags & CELL_SOLID_MASK); }
			__forceinline Labels getLabel() const
			{
				return isEmpty() ? CELL_EMPTY : (isSolid() ? CELL_SOLID : CELL_UNKNOWN);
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

		__forceinline void freeCell(CellId cellId)
		{
			blockFree(cellId.value());
		}

		__forceinline CellId getFirstCellId() const				{ return getNextCellId(CellId(INVALID_BLOCK_ADDR)); }
		__forceinline CellId getLastCellId() const				{ return getPrevCellId(CellId(m_storage.getSize() - MIN_BLOCK_SIZE)); }
		__forceinline CellId getNextCellId(CellId cellId) const	{ return CellId(getNextAllocatedAddress(cellId.valueUnchecked())); }
		__forceinline CellId getPrevCellId(CellId cellId) const	{ return CellId(getPrevAllocatedAddress(cellId.valueUnchecked())); }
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

		typedef hkcdConvexCellsCollection::Labels		CellLabel;
		typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;

		void removeCellsOfType(CellLabel cellLabel);

		__forceinline const Cell& getCell(CellId cellId) const	{ return m_cells->getCell(cellId); }
};

// Removes all cells with the given label, and the mesh polygons that only those cells use.
// src: PC_PDB_2019 0x141fd8910
void hkcdConvexCellsTree3D::removeCellsOfType(CellLabel cellLabel)
{
	hkArray<PolygonId> polysToKeep;
	hkArray<PolygonId> polysToDelete;

	// Collect the boundary polygons of the cells, split by label
	for (CellId cellId = m_cells->getFirstCellId(); cellId.isValid(); cellId = m_cells->getNextCellId(cellId))
	{
		const Cell& cell = getCell(cellId);
		hkArray<PolygonId>& polyIds = (cell.getLabel() == cellLabel) ? polysToDelete : polysToKeep;

		const int numPolys = m_cells->getNumBoundaryPolygons(cellId);
		PolygonId* dst = polyIds.expandBy(numPolys);
		for (int k = numPolys - 1; k >= 0; k--)
		{
			dst[k] = cell.getBoundaryPolygonId(k);
		}
	}

	// Sort and remove duplicates
	const int numKeep = polysToKeep.getSize();
	hkAlgorithm::quickSort(polysToKeep.begin(), numKeep);
	const int numRemove = polysToDelete.getSize();
	hkAlgorithm::quickSort(polysToDelete.begin(), numRemove);
	const int numUniqueKeep = hkAlgorithm::removeDuplicatesFromSortedList(polysToKeep.begin(), numKeep);
	polysToKeep.setSize(numUniqueKeep);
	const int numUniqueRemove = hkAlgorithm::removeDuplicatesFromSortedList(polysToDelete.begin(), numRemove);
	polysToDelete.setSize(numUniqueRemove);

	// Do not remove polygons still used by the cells we keep
	for (int i = numUniqueKeep - 1, j = numUniqueRemove - 1; (i >= 0) && (j >= 0); )
	{
		const PolygonId keepId = polysToKeep[i];
		const PolygonId removeId = polysToDelete[j];
		if ( keepId > removeId )
		{
			i--;
		}
		else if ( keepId == removeId )
		{
			polysToDelete.removeAt(j);
			i--;
			j--;
		}
		else
		{
			j--;
		}
	}

	m_mesh->removePolygons(polysToDelete);

	// Free the cells
	for (CellId cellId = m_cells->getLastCellId(); cellId.isValid(); )
	{
		const Cell& cell = getCell(cellId);
		const CellId prevCellId = m_cells->getPrevCellId(cellId);
		if ( cell.getLabel() == cellLabel )
		{
			m_cells->freeCell(cellId);
		}
		cellId = prevCellId;
	}
}
