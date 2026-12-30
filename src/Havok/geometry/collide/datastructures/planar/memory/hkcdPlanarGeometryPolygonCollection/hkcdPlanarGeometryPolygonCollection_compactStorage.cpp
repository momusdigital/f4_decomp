#include "f4_common.h"
#include "hkPlanarPrelude.h"

// Havok 2014.1 hkcdPlanarGeometryPrimitivesCollection.h, hkcdPlanarGeometryPolygonCollection.h, only what this function uses.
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
					reinterpret_cast<int*>(this)[m_size - 1] &= ~FREE_BLOCK_FLAG;
				}

				__forceinline int isFree() const		{ return (m_prevBlockAddr & FREE_BLOCK_FLAG); }
				__forceinline int isAllocated() const	{ return !isFree(); }

				__forceinline void setSize(int size)
				{
					m_size = size;
					reinterpret_cast<int*>(this)[size - 2] = size;
					reinterpret_cast<int*>(this)[size - 1] |= END_BLOCK_FLAG;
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

class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_BIT>
{
	public:

		struct PolygonIdDiscriminant {};
		typedef hkHandle<hkUint32, INVALID_BLOCK_ADDR, PolygonIdDiscriminant> PolygonId;
		typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

		struct Polygon
		{
			friend class hkcdPlanarGeometryPolygonCollection;

			enum
			{
				MATERIAL_ID_OFFSET		= 0,
				POSITIVE_CELL_ID_OFFSET	= 1,
				NEGATIVE_CELL_ID_OFFSET	= 2,
				SUPPORT_PLANE_ID_OFFSET	= 3,
				BOUNDARY_PLANES_OFFSET	= 4,
			};

			__forceinline hkUint32 getMaterialId() const	{ return m_materialId & PAYLOAD_MASK; }
			__forceinline void setMaterialId(int mtlId)		{ m_materialId = (mtlId & PAYLOAD_MASK) | (m_materialId & BLOCK_FLAGS_MASK); }
			__forceinline PlaneId getSupportPlaneId() const	{ return PlaneId(m_supportId & PAYLOAD_MASK); }
			__forceinline void setSupportPlaneId(PlaneId pid)	{ m_supportId = (m_supportId & BLOCK_FLAGS_MASK) | (pid.valueUnchecked() & PAYLOAD_MASK); }
			__forceinline PlaneId getBoundaryPlaneId(int i) const	{ return PlaneId((&m_supportId)[1 + (i << 1)] & PAYLOAD_MASK); }
			__forceinline void setBoundaryPlaneId(int i, PlaneId pid)
			{
				hkUint32& p = (&m_supportId)[1 + (i << 1)];
				p = (p & BLOCK_FLAGS_MASK) | (pid.valueUnchecked() & PAYLOAD_MASK);
			}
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

		void compactStorage();

		__forceinline const Polygon& getPolygon(PolygonId polyId) const
		{
			return *reinterpret_cast<const Polygon*>(&m_storage[polyId.value()]);
		}

		__forceinline int getNumBoundaryPlanes(PolygonId polyId) const
		{
			const int* planes = &m_storage[polyId.value() + Polygon::SUPPORT_PLANE_ID_OFFSET];

			int count = 0;
			while ( !(planes[count] & END_PAYLOAD_FLAG) )
			{
				count += 2;
			}
			return (count >> 1);
		}

		__forceinline PolygonId getFirstPolygonId() const				{ return getNextPolygonId(PolygonId(INVALID_BLOCK_ADDR)); }
		__forceinline PolygonId getNextPolygonId(PolygonId polyId) const	{ return PolygonId(getNextAllocatedAddress(polyId.valueUnchecked())); }
};

// hkArray<int>::swap, a folded out-of-line COMDAT the shared map does not name.
extern "C" void hkArray_int_hkContainerHeapAllocator_swap(hkArray<int>* self, hkArray<int>* other);

// Copies every allocated polygon into a new tightly packed buffer, resets the free lists and swaps the buffers.
// src: PC_PDB_2019 0x141f2a880
void hkcdPlanarGeometryPolygonCollection::compactStorage()
{
	hkArray<int> newStorage;

	// Copy the reserved first block
	newStorage.setSize(MIN_BLOCK_SIZE);
	for (int k = MIN_BLOCK_SIZE - 1; k >= 0; k--)
	{
		newStorage[k] = m_storage[k];
	}

	// Copy all polygons
	for (PolygonId srcPolyId = getFirstPolygonId(); srcPolyId.isValid(); srcPolyId = getNextPolygonId(srcPolyId))
	{
		const Polygon& srcPoly	= getPolygon(srcPolyId);
		const int numBounds		= getNumBoundaryPlanes(srcPolyId);
		const int allocSize		= numBounds + (sizeof(Polygon) / sizeof(int));
		const int dstPolyId		= newStorage.getSize();
		newStorage.setSize(dstPolyId + allocSize, 0);

		Block* block = reinterpret_cast<Block*>(&newStorage[dstPolyId]);
		block->setSize(allocSize);
		block->setAllocated();

		Polygon& dstPoly = *reinterpret_cast<Polygon*>(&newStorage[dstPolyId]);
		dstPoly.setMaterialId(srcPoly.getMaterialId());
		dstPoly.setNegCellId(srcPoly.getNegCellId());
		dstPoly.setPosCellId(srcPoly.getPosCellId());
		dstPoly.setSupportPlaneId(srcPoly.getSupportPlaneId());

		hkUint32* planes = &dstPoly.m_supportId;
		planes[numBounds] |= END_PAYLOAD_FLAG;

		for (int k = numBounds - 1; k >= 0; k--)
		{
			dstPoly.setBoundaryPlaneId(k, srcPoly.getBoundaryPlaneId(k));
		}
	}

	// Copy the last block
	{
		int* dst = newStorage.expandBy(MIN_BLOCK_SIZE);
		const int* src = &m_storage[m_storage.getSize() - MIN_BLOCK_SIZE];
		for (int k = MIN_BLOCK_SIZE - 1; k >= 0; k--)
		{
			dst[k] = src[k];
		}
	}

	// Reset the free lists
	m_primaryBitmap = 0;
	for (int i = 0; i < NUM_SECONDARY_BMPS; i++)
	{
		m_secondaryBitmaps[i] = 0;
		for (int j = 0; j < MAX_DIVISIONS; j++)
		{
			m_freeBlocks[i][j] = 0;
		}
	}

	hkArray_int_hkContainerHeapAllocator_swap(&m_storage, &newStorage);
	m_storage.optimizeCapacity(0);
}
