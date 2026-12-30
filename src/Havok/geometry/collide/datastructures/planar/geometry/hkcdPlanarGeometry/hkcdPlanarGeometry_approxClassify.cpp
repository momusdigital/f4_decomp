#define g_vectordConstants g_vectordConstants_2
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"

// src: Havok 2014.1.0 (Geometry/Collide/DataStructures/Planar/Memory/hkcdPlanarGeometryPlanesCollection.h:21-165, .inl:12-25)
class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
public:
	typedef hkcdPlanarGeometryPrimitives::Plane Plane;
	typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;
	typedef hkcdPlanarGeometryPredicates::Orientation Orientation;

	__forceinline void getPlane(PlaneId planeId, Plane& planeOut) const
	{
		const int idx = planeId.value() & (~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG);
		const Plane& p = m_planes[idx];

		if ( planeId.value() & hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG )
		{
			planeOut.setOpposite(p);
		}
		else
		{
			planeOut = p;
		}
	}

protected:
	hkVector4 m_offsetAndScale;
	hkArray<Plane> m_planes;
};

// src: Havok 2014.1.0 (Geometry/Collide/DataStructures/Planar/Memory/hkcdPlanarGeometryPrimitivesCollection.h:18-168)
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
			END_PAYLOAD_BIT		= LogMaxN + 1,
			END_BLOCK_BIT		= END_PAYLOAD_BIT + 1,
			FREE_BLOCK_BIT		= END_BLOCK_BIT + 1,
			END_PAYLOAD_FLAG	= 1 << END_PAYLOAD_BIT,
			END_BLOCK_FLAG		= 1 << END_BLOCK_BIT,
			FREE_BLOCK_FLAG		= 1 << FREE_BLOCK_BIT,
			BLOCK_FLAGS_MASK	= (hkUint32)(-1 << END_PAYLOAD_BIT),
			PAYLOAD_MASK		= ~BLOCK_FLAGS_MASK,
		};

	protected:
		hkArray<int> m_storage;
	};
}

// src: Havok 2014.1.0 (Geometry/Collide/DataStructures/Planar/Memory/hkcdPlanarGeometryPolygonCollection.h:17-125, .inl:26-163)
class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_BIT>
{
public:
	struct PolygonId_Discriminant;
	typedef hkHandle<hkUint32, INVALID_BLOCK_ADDR, PolygonId_Discriminant> PolygonId;
	struct VertexId_Discriminant;
	typedef hkHandle<hkUint32, PAYLOAD_MASK, VertexId_Discriminant> VertexId;
	typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

	struct Polygon
	{
		enum
		{
			MATERIAL_ID_OFFSET		= 0,
			POSITIVE_CELL_ID_OFFSET	= 1,
			NEGATIVE_CELL_ID_OFFSET	= 2,
			SUPPORT_PLANE_ID_OFFSET	= 3,
			BOUNDARY_PLANES_OFFSET	= 4,
		};

		__forceinline PlaneId getSupportPlaneId() const
		{
			return PlaneId(m_supportId & PAYLOAD_MASK);
		}

		__forceinline VertexId getVertexId(int i) const
		{
			return VertexId((&m_supportId)[2 + (i << 1)] & PAYLOAD_MASK);
		}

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
};

// src: Havok 2014.1.0 (Geometry/Collide/DataStructures/Planar/hkcdPlanarEntity.h:22-106)
class hkcdPlanarEntityDebugger;

class hkcdPlanarEntity : public hkReferencedObject
{
public:
	typedef hkcdPlanarGeometryPrimitives::Plane					Plane;
	typedef hkcdPlanarGeometryPrimitives::PlaneId				PlaneId;
	typedef hkcdPlanarGeometryPolygonCollection::Polygon		Polygon;
	typedef hkcdPlanarGeometryPolygonCollection::PolygonId		PolygonId;
	typedef hkcdPlanarGeometryPredicates::Orientation			Orientation;
	typedef hkcdPlanarGeometryPlanesCollection					PlanesCollection;

protected:
	hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;
};

// src: Havok 2014.1.0 (Geometry/Collide/DataStructures/Planar/Geometry/hkcdPlanarGeometry.h:18-181, .inl:22-38)
class hkcdPlanarGeometry : public hkcdPlanarEntity
{
public:
	typedef hkcdPlanarGeometryPolygonCollection::VertexId VertexId;

	struct VertexStorage : public hkReferencedObject, public hkArray<hkVector4d>
	{
		virtual ~VertexStorage();
	};

	hkcdPlanarGeometryPredicates::Orientation approxClassify(PolygonId polygonId, PlaneId planeId) const;

	__forceinline const Polygon& getPolygon(PolygonId polyId) const
	{
		return m_polys->getPolygon(polyId);
	}

	__forceinline int getNumBoundaryPlanes(PolygonId polyId) const
	{
		return m_polys->getNumBoundaryPlanes(polyId);
	}

protected:
	hkRefPtr<PlanesCollection> m_planes;
	hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;
	hkRefPtr<VertexStorage> m_vertices;
};

hkcdPlanarGeometryPredicates::Orientation hkcdPlanarGeometry::approxClassify(PolygonId polygonId, PlaneId planeId) const
{
	const Polygon& poly = getPolygon(polygonId);
	if ( hkcdPlanarGeometryPrimitives::coplanarPlaneIds(poly.getSupportPlaneId(), planeId) )
	{
		return hkcdPlanarGeometryPredicates::ON_PLANE;
	}

	Plane plane;
	m_planes->getPlane(planeId, plane);

	int numBehind = 0;
	int numInFront = 0;
	int numOnPlane = 0;
	const hkUint32 numBounds = (hkUint32)getNumBoundaryPlanes(polygonId);

	for (hkUint32 i = 0; i < numBounds; i++)
	{
		const VertexId vId = poly.getVertexId(i);
		const hkVector4d& v = (*m_vertices)[vId.value()];
		const Orientation ori = hkcdPlanarGeometryPredicates::approximateOrientation(v, plane);
		switch (ori)
		{
		case hkcdPlanarGeometryPredicates::ON_PLANE:
			numOnPlane++;
			break;
		case hkcdPlanarGeometryPredicates::IN_FRONT_OF:
			numInFront++;
			if (numBehind)
			{
				return hkcdPlanarGeometryPredicates::INTERSECT;
			}
			break;
		case hkcdPlanarGeometryPredicates::BEHIND:
			numBehind++;
			if (numInFront)
			{
				return hkcdPlanarGeometryPredicates::INTERSECT;
			}
			break;
		default:
			break;
		}
	}

	if (numBehind && !numInFront)
	{
		return hkcdPlanarGeometryPredicates::BEHIND;
	}
	if (numInFront && !numBehind)
	{
		return hkcdPlanarGeometryPredicates::IN_FRONT_OF;
	}
	if (numBehind && numInFront)
	{
		return hkcdPlanarGeometryPredicates::INTERSECT;
	}
	return hkcdPlanarGeometryPredicates::ON_PLANE;
}
