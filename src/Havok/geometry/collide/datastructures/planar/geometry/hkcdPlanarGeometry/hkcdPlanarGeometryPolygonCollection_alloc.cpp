#include "f4_common.h"
#include "hkPlanarPrelude.h"

// Havok 2014.1 hkcdPlanarGeometryPrimitivesCollection.h
namespace hkcdPlanarGeometryPrimitives
{
	template <int LogMaxN>
	class Collection : public hkReferencedObject
	{
		public:
			enum
			{
				LOG_MIN_BLOCK_SIZE	= 2,
				MIN_BLOCK_SIZE		= (1 << LOG_MIN_BLOCK_SIZE),
				INVALID_BLOCK_ADDR	= 0,
				END_PAYLOAD_BIT		= LogMaxN + 1,
				END_PAYLOAD_FLAG	= 1 << END_PAYLOAD_BIT,
				BLOCK_FLAGS_MASK	= (hkUint32)(-1 << END_PAYLOAD_BIT),
				PAYLOAD_MASK		= ~BLOCK_FLAGS_MASK,
			};

			hkUint32 blockAlloc(hkUint32& blockSize);

		protected:

			hkArray<int> m_storage;
	};
}

// Havok 2014.1 hkcdPlanarGeometryPolygonCollection.h
class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_BIT>
{
	public:

		struct PolygonIdDiscriminant {};
		typedef hkHandle<hkUint32, INVALID_BLOCK_ADDR, PolygonIdDiscriminant> PolygonId;
		typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

		struct Polygon
		{
			friend class hkcdPlanarGeometryPolygonCollection;

			public:

				__forceinline void setMaterialId(int mtlId)
				{
					m_materialId = (mtlId & PAYLOAD_MASK) | (m_materialId & BLOCK_FLAGS_MASK);
				}

				__forceinline void setSupportPlaneId(PlaneId pid)
				{
					m_supportId = (m_supportId & BLOCK_FLAGS_MASK) | (pid.valueUnchecked() & PAYLOAD_MASK);
				}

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

		PolygonId alloc(PlaneId supportPlaneId, hkUint32 materialId, int numBoundaryPlanes);
};

// src: PC_PDB_2019 0x141f18400
hkcdPlanarGeometryPolygonCollection::PolygonId hkcdPlanarGeometryPolygonCollection::alloc(PlaneId supportPlaneId, hkUint32 materialId, int numBoundaryPlanes)
{
	// Allocate polygon storage
	const int numDataElem	= numBoundaryPlanes << 1;
	hkUint32 allocSize		= hkMath::max2<hkUint32>(MIN_BLOCK_SIZE, (sizeof(Polygon) / sizeof(int)) + numDataElem);
	const PolygonId polyId(blockAlloc(allocSize));

	// Set it up
	Polygon& poly = accessPolygon(polyId);
	poly.setMaterialId(materialId);
	poly.setSupportPlaneId(supportPlaneId);

	// Get planes and mark the last one
	hkUint32* planes = &poly.m_supportId;
	planes[numDataElem] |= END_PAYLOAD_FLAG;

	return polyId;
}
