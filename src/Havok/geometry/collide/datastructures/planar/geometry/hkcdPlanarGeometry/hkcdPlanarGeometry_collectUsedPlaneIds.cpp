#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkcdPlanarEntityDebugger.h"
#include "types/hkcdPlanarEntity.h"

// Havok 2014.1 hkBitField.h/.inl, hkcdPlanarGeometryPrimitivesCollection.h/.inl, hkcdPlanarGeometryPolygonCollection.h/.inl,
// hkcdPlanarEntity.h, hkcdPlanarGeometry.h, only what this function uses.
template <class Storage>
struct hkBitFieldStorage
{
	public:
		__forceinline int getOffset() const	{	return 0;	}

	public:
		Storage m_words;
		int m_numBits;
};

typedef hkBitFieldStorage< hkArray<hkUint32> >	hkBitFieldArrayStorage;

template <class Storage>
class hkBitFieldBase
{
	public:
		__forceinline void set(int index);

	public:
		Storage m_storage;
};

template <class Storage>
__forceinline void hkBitFieldBase<Storage>::set(int index)
{
	const int wordIdx = (index >> 5) - m_storage.getOffset();
	m_storage.m_words[wordIdx] |= (1 << (index & 31));
}

class hkBitField : public hkBitFieldBase< hkBitFieldArrayStorage >
{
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

		__forceinline const Polygon& getPolygon(PolygonId polyId) const
		{
			return *reinterpret_cast<const Polygon*>(&m_storage[polyId.value()]);
		}

		__forceinline Polygon& accessPolygon(PolygonId polyId)
		{
			return *reinterpret_cast<Polygon*>(&m_storage[polyId.value()]);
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


class hkcdPlanarGeometryPlanesCollection;


class hkcdPlanarGeometry : public hkcdPlanarEntity
{
	public:

		typedef hkcdPlanarGeometryPlanesCollection				PlanesCollection;
		typedef hkcdPlanarGeometryPrimitives::PlaneId			PlaneId;
		typedef hkcdPlanarGeometryPolygonCollection::Polygon	Polygon;
		typedef hkcdPlanarGeometryPolygonCollection::PolygonId	PolygonId;

		void collectUsedPlaneIds(hkBitField& usedPlaneIdsOut) const;

	protected:

		hkRefPtr<PlanesCollection> m_planes;
		hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;
};

// Marks the support and boundary plane of every polygon in the bit field.
// src: PC_PDB_2019 0x141f0f440
void hkcdPlanarGeometry::collectUsedPlaneIds(hkBitField& usedPlaneIdsOut) const
{
	for (PolygonId polyId = m_polys->getFirstPolygonId(); polyId.isValid(); polyId = m_polys->getNextPolygonId(polyId))
	{
		const Polygon& poly		= m_polys->getPolygon(polyId);
		const int numBounds		= m_polys->getNumBoundaryPlanes(polyId);

		usedPlaneIdsOut.set(poly.getSupportPlaneId().value() & (~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG));
		for (int k = 0; k < numBounds; k++)
		{
			usedPlaneIdsOut.set(poly.getBoundaryPlaneId(k).value() & (~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG));
		}
	}
}