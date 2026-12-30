// src: PC_PDB_2019 0x141f11bf0 (names, line map), 0x141f06eb0 (layouts)
// src: Havok 2014.1.0 (hkcdPlanarGeometry.h/.inl, hkcdPlanarGeometryPolygonCollection.h/.inl, hkcdPlanarGeometryPlanesCollection.h/.inl)
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#include "hkPlanarPrelude.h"

class hkcdPlanarEntityDebugger;

namespace hkcdPlanarGeometryPrimitives
{
	// src: Havok 2014.1.0 hkcdPlanarGeometryPrimitivesCollection.h:19
	template <int LogMaxN>
	class Collection : public hkReferencedObject
	{
	public:
		enum
		{
			END_PAYLOAD_BIT		= LogMaxN + 1,
			END_PAYLOAD_FLAG	= 1 << END_PAYLOAD_BIT,
			BLOCK_FLAGS_MASK	= (hkUint32)(-1 << END_PAYLOAD_BIT),
			PAYLOAD_MASK		= ~BLOCK_FLAGS_MASK,
		};

		hkArray<int> m_storage;
		hkUint32 m_primaryBitmap;
		hkUint32 m_secondaryBitmaps[26];
		hkUint32 m_freeBlocks[26][32];
	};
}

// src: Havok 2014.1.0 hkcdPlanarGeometryPolygonCollection.h:17, .inl:12-44,153-163
class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_BIT>
{
public:
	struct PolygonIdDiscriminant;
	typedef hkHandle<hkUint32, 0, PolygonIdDiscriminant> PolygonId;
	struct VertexIdDiscriminant;
	typedef hkHandle<hkUint32, PAYLOAD_MASK, VertexIdDiscriminant> VertexId;
	typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

	struct Polygon
	{
		__forceinline PlaneId getSupportPlaneId() const
		{
			return PlaneId(m_supportId & PAYLOAD_MASK);
		}

		__forceinline VertexId getVertexId(int i) const
		{
			return VertexId((&m_supportId)[2 + (i << 1)] & PAYLOAD_MASK);
		}

		__forceinline PlaneId getBoundaryPlaneId(int i) const
		{
			return PlaneId((&m_supportId)[1 + (i << 1)] & PAYLOAD_MASK);
		}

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
		const int* planes = &m_storage[polyId.value() + 3];

		int count = 0;
		while ( !(planes[count] & END_PAYLOAD_FLAG) )
		{
			count += 2;
		}
		return (count >> 1);
	}
};

// src: Havok 2014.1.0 hkcdPlanarGeometryPlanesCollection.h:21, .inl:12-25,122-130
class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
public:
	typedef hkcdPlanarGeometryPrimitives::Plane Plane;
	typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;
	typedef hkcdPlanarGeometryPredicates::OrientationCacheBase<12> OrientationCache;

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

	__forceinline OrientationCache* getOrientationCache() const
	{
		if ( !m_cache )
		{
			m_cache = new OrientationCache();
		}

		return m_cache;
	}

	hkVector4f m_offsetAndScale;
	hkArray<Plane> m_planes;
	mutable OrientationCache* m_cache;
	class hkCriticalSection* m_criticalAccess;
};

// src: Havok 2014.1.0 hkcdPlanarEntity.h:22-70
class hkcdPlanarEntity : public hkReferencedObject
{
public:
	typedef hkcdPlanarGeometryPrimitives::Plane						Plane;
	typedef hkcdPlanarGeometryPrimitives::PlaneId					PlaneId;
	typedef hkcdPlanarGeometryPolygonCollection::Polygon			Polygon;
	typedef hkcdPlanarGeometryPolygonCollection::PolygonId			PolygonId;
	typedef hkcdPlanarGeometryPredicates::Orientation				Orientation;
	typedef hkcdPlanarGeometryPlanesCollection::OrientationCache	OrientationCache;
	typedef hkcdPlanarGeometryPlanesCollection						PlanesCollection;

	hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;
};

// src: Havok 2014.1.0 hkcdPlanarGeometry.h:18-181, .inl:22-50
class hkcdPlanarGeometry : public hkcdPlanarEntity
{
public:
	typedef hkcdPlanarGeometryPolygonCollection::VertexId VertexId;

	struct VertexStorage : public hkReferencedObject, public hkArray<hkVector4d>
	{
		virtual ~VertexStorage();
	};

	void checkPolygonConvexity(const PolygonId& polyId);

	__forceinline const PlanesCollection* getPlanesCollection() const
	{
		return m_planes;
	}

	__forceinline const Polygon& getPolygon(PolygonId polyId) const
	{
		return m_polys->getPolygon(polyId);
	}

	__forceinline int getNumBoundaryPlanes(PolygonId polyId) const
	{
		return m_polys->getNumBoundaryPlanes(polyId);
	}

	hkRefPtr<PlanesCollection> m_planes;
	hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;
	hkRefPtr<VertexStorage> m_vertices;
};

extern const char str_DataStructures_Planar_Geometry_hkcdPlana[];

// src: PC_PDB_2019 0x141f11bf0 (names: polyId, vPlaneIds, splitPlane, supportPlane, boundPrev, boundCrt, reportBuf, ostr; line map 1181-1216)
// src: Havok 2014.1.0 hkcdPlanarGeometry.h:141 (declaration); body rebuilt from the listing, laid out as classify (Havok 2013.2 hkcdPlanarGeometry.cpp:369-421)
void hkcdPlanarGeometry::checkPolygonConvexity(const PolygonId& polyId)
{
	const Polygon& polygon		= getPolygon(polyId);
	const int numBounds			= getNumBoundaryPlanes(polyId);
	const PlanesCollection* planeCollection = getPlanesCollection();
	OrientationCache* orientationCache		= planeCollection->getOrientationCache();

	for (int k = 0; k < numBounds; k++)
	{
		const PlaneId splitPlaneId	= polygon.getBoundaryPlaneId(k);
		PlaneId prevBoundId			= polygon.getBoundaryPlaneId(numBounds - 1);
		Plane boundPrev;			planeCollection->getPlane(prevBoundId, boundPrev);
		const PlaneId supportId		= polygon.getSupportPlaneId();
		Plane supportPlane;			planeCollection->getPlane(supportId, supportPlane);
		Plane splitPlane;			planeCollection->getPlane(splitPlaneId, splitPlane);
		hkIntVector vPlaneIds;		vPlaneIds.set(supportId.value(), prevBoundId.value(), 0, splitPlaneId.value());

		for (int i = 0; i < numBounds; i++)
		{
			const VertexId crtVtxId		= polygon.getVertexId(i);
			const PlaneId crtBoundId	= polygon.getBoundaryPlaneId(i);
			const hkVector4d& vtx		= (*m_vertices)[crtVtxId.value()];
			Plane boundCrt;				planeCollection->getPlane(crtBoundId, boundCrt);
			vPlaneIds.setComponent<2>	(crtBoundId.value());

			const Orientation ori = hkcdPlanarGeometryPredicates::orientation(vtx, supportPlane, boundPrev, boundCrt, splitPlane, vPlaneIds, orientationCache);
			if ( ori == hkcdPlanarGeometryPredicates::IN_FRONT_OF )
			{
				{
					char reportBuf[512];
					hkErrStream ostr(reportBuf, sizeof(reportBuf));
					ostr << "Polygon not convex!!!!";
					hkError::messageReport(-1, reportBuf, str_DataStructures_Planar_Geometry_hkcdPlana, 1208);
				}
				__debugbreak();
			}

			boundPrev = boundCrt;
			vPlaneIds.setPermutation<hkVectorPermutation::XZZW>(vPlaneIds);
		}
	}
}
