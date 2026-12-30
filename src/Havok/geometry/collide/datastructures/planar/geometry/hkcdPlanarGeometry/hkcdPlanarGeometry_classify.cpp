// src: PC_PDB_2019 0x141f06eb0 (names, layouts)
// src: Havok 2013.2 source (hkcdPlanarGeometry.cpp:369-421, classify; vertex fast path as in the game)
// src: Havok 2014.1.0 (hkcdPlanarGeometry.h/.inl, hkcdPlanarGeometryPolygonCollection.h/.inl, hkcdPlanarGeometryPlanesCollection.h/.inl)
#define g_vectordConstants g_vectordConstants_2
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

	hkcdPlanarGeometryPredicates::Orientation classify(PolygonId polygonId, PlaneId planeId) const;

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
//	Classifies a triangle w.r.t. a plane

hkcdPlanarGeometryPredicates::Orientation hkcdPlanarGeometry::classify(PolygonId polygonId, PlaneId planeId) const
{
	const PlanesCollection* planeCollection = getPlanesCollection();
	OrientationCache* orientationCache		= planeCollection->getOrientationCache();

	// Get polygon and test for coplanarity
	const Polygon& polygon		= getPolygon(polygonId);
	const PlaneId polySupportId = polygon.getSupportPlaneId();
	if ( hkcdPlanarGeometryPrimitives::coplanarPlaneIds(polySupportId, planeId) )
	{
		return hkcdPlanarGeometryPredicates::ON_PLANE;	// Early-out
	}

	// Classify each vertex of the polygon w.r.t the plane
	hkUint32 numBehind = 0, numInFront = 0, numCoplanar = 0;
	const hkUint32 numPolyVerts = getNumBoundaryPlanes(polygonId);
	PlaneId prevBoundId			= polygon.getBoundaryPlaneId(numPolyVerts - 1);
	Plane splitPlane;			planeCollection->getPlane(planeId, splitPlane);
	Plane s;					planeCollection->getPlane(polySupportId, s);
	Plane prevBound;			planeCollection->getPlane(prevBoundId, prevBound);
	hkIntVector vPlaneIds;		vPlaneIds.set(polySupportId.value(), prevBoundId.value(), 0, planeId.value());

	for (hkUint32 crtVtx = 0; crtVtx < numPolyVerts; crtVtx++ )
	{
		const PlaneId crtBoundId	= polygon.getBoundaryPlaneId(crtVtx);
		// Not in the 2013.2 text: the game's loop reads the vertex and calls the 7-argument orientation (listing +0x7f0..+0xaf5),
		// as the 2014.1 predicates .inl does; the 2013.2 loop alone compiles to 2709 B against 2977 B.
		const VertexId crtVtxId		= polygon.getVertexId(crtVtx);
		const hkVector4d& vtx		= (*m_vertices)[crtVtxId.value()];
		Plane crtBound;				planeCollection->getPlane(crtBoundId, crtBound);
		vPlaneIds.setComponent<2>	(crtBoundId.value());

		// Try to get the orientation from cache
		const Orientation ori = hkcdPlanarGeometryPredicates::orientation(vtx, s, prevBound, crtBound, splitPlane, vPlaneIds, orientationCache);
		switch ( ori )
		{
		case hkcdPlanarGeometryPredicates::BEHIND:		numBehind++;	if ( numInFront )	{	return hkcdPlanarGeometryPredicates::INTERSECT;	}	break;
		case hkcdPlanarGeometryPredicates::IN_FRONT_OF:	numInFront++;	if ( numBehind )	{	return hkcdPlanarGeometryPredicates::INTERSECT;	}	break;
		case hkcdPlanarGeometryPredicates::ON_PLANE:	numCoplanar++;	break;
		default:	break;
		}

		prevBoundId = crtBoundId;
		prevBound	= crtBound;
		vPlaneIds.setPermutation<hkVectorPermutation::XZZW>(vPlaneIds);
	}

	// Return decision
	if ( numBehind && numInFront )	{	return hkcdPlanarGeometryPredicates::INTERSECT;		}
	if ( numInFront )				{	return hkcdPlanarGeometryPredicates::IN_FRONT_OF;	}
	if ( numBehind )				{	return hkcdPlanarGeometryPredicates::BEHIND;		}

	return hkcdPlanarGeometryPredicates::ON_PLANE;
}
