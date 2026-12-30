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

// Havok 2014.1 hkcdVertexGeometry.h
class hkcdVertexGeometry
{
	public:

		class VPolygonCollectionBase : public hkcdPlanarGeometryPrimitives::Collection<hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_BIT>
		{
			public:

				struct VPolygonIdDiscriminant {};
				typedef hkHandle<hkUint32, INVALID_BLOCK_ADDR, VPolygonIdDiscriminant> VPolygonId;

				VPolygonId alloc(hkUint32 materialId, hkUint32 userData, int numEdges);
		};

		struct VPolygon
		{
			public:

				friend class VPolygonCollectionBase;

				__forceinline void setMaterialId(int mtlId)
				{
					m_materialId = (mtlId & VPolygonCollectionBase::PAYLOAD_MASK) | (m_materialId & VPolygonCollectionBase::BLOCK_FLAGS_MASK);
				}

				__forceinline void setUserData(hkUint32 userData)
				{
					m_userData = (m_userData & VPolygonCollectionBase::BLOCK_FLAGS_MASK) | (userData & VPolygonCollectionBase::PAYLOAD_MASK);
				}

			protected:

				hkUint32 m_materialId;
				hkUint32 m_userData;
		};
};

// src: PC_PDB_2019 0x141fe7d30
hkcdVertexGeometry::VPolygonCollectionBase::VPolygonId hkcdVertexGeometry::VPolygonCollectionBase::alloc(hkUint32 materialId, hkUint32 userData, int numEdges)
{
	// Allocate polygon storage
	hkUint32 allocSize = hkMath::max2<hkUint32>(MIN_BLOCK_SIZE, (sizeof(VPolygon) / sizeof(int)) + numEdges);
	const VPolygonId polyId(blockAlloc(allocSize));

	// Set it up
	VPolygon& poly = *reinterpret_cast<VPolygon*>(&m_storage[polyId.value()]);
	poly.setMaterialId(materialId);
	poly.setUserData(userData);

	// Get edges and mark the last one
	hkUint32* edges = &poly.m_userData;
	edges[numEdges] |= END_PAYLOAD_FLAG;

	return polyId;
}
