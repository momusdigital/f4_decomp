// src: PC_PDB_2019 0x141f0a170 (names, layouts, locals)
// src: Havok 2013.2 source (hkcdPlanarGeometry.cpp:699-753, check2dIntersection; the game's static two-geometry form per Havok 2014.1.0 hkcdPlanarGeometry.h:77)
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

	static bool __cdecl check2dIntersection(const hkcdPlanarGeometry& geomA, const PolygonId& polygonIdA, const hkcdPlanarGeometry& geomB, const PolygonId& polygonIdB);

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

//
//	Returns true if the two coplanar polygons intersect

bool hkcdPlanarGeometry::check2dIntersection(const hkcdPlanarGeometry& geom1, const PolygonId& polygonId1, const hkcdPlanarGeometry& geom2, const PolygonId& polygonId2)
{
	const PlanesCollection* planeCollection = geom1.getPlanesCollection();
	OrientationCache* orientationCache		= planeCollection->getOrientationCache();

	// Check if a separating plane can be found for the two polygons
	int numBounds[2];
	const Polygon* poly[2];
	numBounds[0]					= geom1.getNumBoundaryPlanes(polygonId1);
	poly[0]							= &(geom1.getPolygon(polygonId1));
	numBounds[1]					= geom2.getNumBoundaryPlanes(polygonId2);
	poly[1]							= &(geom2.getPolygon(polygonId2));
	bool foundBehind[2]				= { false, false };
	bool foundInFrontOf[2]			= { false, false };
	bool foundOnPlane[2]			= { false, false };
	const PlaneId supportPlaneId	= poly[0]->getSupportPlaneId();
	Plane supportPlane;				planeCollection->getPlane(supportPlaneId, supportPlane);

	// Gather all the possible separating planes (boundaries of A and B)
	hkArray<PlaneId> separatingPlanesIds(numBounds[0] + numBounds[1]);
	int nbSepPlanes = 0;
	for (int l = 0 ; l < 2 ; l++)
	{
		for (int b = 0 ; b < numBounds[l] ; b++)
		{
			separatingPlanesIds[nbSepPlanes] = poly[l]->getBoundaryPlaneId(b);
			nbSepPlanes++;
		}
	}

	// Classify the vertices of A and B against the separating planes
	for (int s = 0 ; s < nbSepPlanes ; s++)
	{
		PlaneId separatingPlaneId	= separatingPlanesIds[s];
		Plane separatingPlane;		planeCollection->getPlane(separatingPlaneId, separatingPlane);

		// Do two checks: planes of poly A against vertices of poly B and planes of poly B against vertices of poly A
		for (int l = 0 ; l < 2 ; l++)
		{
			foundBehind[l] = false;
			foundInFrontOf[l] = false;
			foundOnPlane[l] = false;

			// Check if all the vertices of poly B are on the same side of the plane
			PlaneId boundPrevId		= poly[l]->getBoundaryPlaneId(numBounds[l] - 1);
			Plane boundPrev;		planeCollection->getPlane(boundPrevId, boundPrev);
			hkIntVector vPlaneIds;	vPlaneIds.set(supportPlaneId.value(), boundPrevId.value(), 0, separatingPlaneId.value());

			for (int crt = 0; crt < numBounds[l]; crt++)
			{
				// Compute orientation predicate
				const PlaneId boundCrtId		= poly[l]->getBoundaryPlaneId(crt);
				Plane boundCrt;					planeCollection->getPlane(boundCrtId, boundCrt);
				vPlaneIds.setComponent<2>		(boundCrtId.value());
				const Orientation orientations	= hkcdPlanarGeometryPredicates::orientation(supportPlane, boundPrev, boundCrt, separatingPlane, vPlaneIds, orientationCache);
				boundPrevId						= boundCrtId;
				boundPrev						= boundCrt;
				vPlaneIds.setPermutation<hkVectorPermutation::XZZW>(vPlaneIds);

				if ( orientations == hkcdPlanarGeometryPredicates::BEHIND )			{	foundBehind[l] = true;		}
				if ( orientations == hkcdPlanarGeometryPredicates::IN_FRONT_OF )	{	foundInFrontOf[l] = true;	}
				if ( orientations == hkcdPlanarGeometryPredicates::ON_PLANE )		{	foundOnPlane[l] = true;		}
			}
		}

		// A separating plane has been found, the two polygons do not overlap
		if ( (!foundInFrontOf[0] && !foundBehind[1]) || (!foundBehind[0] && !foundInFrontOf[1]) )
		{
			return false;
		}
	}

	return true;
}
