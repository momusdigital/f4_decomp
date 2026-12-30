#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkcdPlanarEntityDebugger.h"
#include "types/hkcdPlanarEntity.h"

class hkcdPlanarGeometryPlanesCollection;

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
		struct VertexIdDiscriminant {};
		typedef hkHandle<hkUint32, PAYLOAD_MASK, VertexIdDiscriminant> VertexId;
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

				__forceinline void setVertexId(int i, VertexId vid)
				{
					hkUint32& v = (&m_supportId)[2 + (i << 1)];
					v = (v & BLOCK_FLAGS_MASK) | (vid.valueUnchecked() & PAYLOAD_MASK);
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

		// Havok 2014.1 hkcdPlanarGeometryPolygonCollection.inl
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


// Havok 2014.1 hkcdPlanarGeometry.h
class hkcdPlanarGeometry : public hkcdPlanarEntity
{
	public:

		typedef hkcdPlanarGeometryPlanesCollection				PlanesCollection;
		typedef hkcdPlanarGeometryPrimitives::PlaneId			PlaneId;
		typedef hkcdPlanarGeometryPolygonCollection::Polygon	Polygon;
		typedef hkcdPlanarGeometryPolygonCollection::PolygonId	PolygonId;
		typedef hkcdPlanarGeometryPolygonCollection::VertexId	VertexId;

		PolygonId addPolygon(PlaneId supportPlane, hkUint32 material, int numBounds);

		__forceinline Polygon& accessPolygon(PolygonId polyId)
		{
			return m_polys->accessPolygon(polyId);
		}

	protected:

		hkRefPtr<PlanesCollection> m_planes;
		hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;
};

// src: PC_PDB_2019 0x141f18300
hkcdPlanarGeometry::PolygonId hkcdPlanarGeometry::addPolygon(PlaneId supportPlane, hkUint32 material, int numBounds)
{
	const PolygonId newPolyId	= m_polys->alloc(supportPlane, material, numBounds);
	Polygon& newPoly			= accessPolygon(newPolyId);

	// init the vertices ids
	for (int i = 0 ; i < numBounds ; i++)
	{
		newPoly.setVertexId(i, VertexId::invalid());
	}
	return newPolyId;
}
