// Functions of Havok/geometry/collide/datastructures/planar/geometry/hkcdPlanarGeometry in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "havok_base.h"
#include "types/hkcdPlanarEntityDebugger.h"
#include "types/hkcdPlanarEntity.h"
#include "types/_LIST_ENTRY.h"
#include "types/_RTL_CRITICAL_SECTION.h"
#include "types/_RTL_CRITICAL_SECTION_DEBUG.h"
#include "types/hkCriticalSection.h"

// @f4 0x141f062d0  Havok/geometry/collide/datastructures/planar/geometry/hkcdPlanarGeometry.cpp:28
namespace ns_hkcdPlanarGeometry_ctor_int {
class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject {};
class hkcdPlanarEntity : public hkReferencedObject {
public:
    hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;
    explicit hkcdPlanarEntity(hkcdPlanarEntityDebugger* debugger):m_debugger(debugger){}
    virtual ~hkcdPlanarEntity();
};
namespace hkcdPlanarGeometryPrimitives {
template<int Bits> class Collection : public hkReferencedObject {
public:
    hkArray<int> m_storage;
    unsigned int m_primaryBitmap;
    unsigned int m_secondaryBitmaps[26];
    unsigned int m_freeBlocks[26][32];
    void create(int count);
};
}
class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<28> {
public:
    hkcdPlanarGeometryPolygonCollection();
};
extern "C" hkcdPlanarGeometryPolygonCollection* hkcdPlanarGeometryPolygonCollection_ctor(hkcdPlanarGeometryPolygonCollection*);
class hkcdPlanarGeometry : public hkcdPlanarEntity {
public:
    struct VertexStorage : public hkReferencedObject,public hkArray<hkVector4d> {
        using hkReferencedObject::operator new;
        using hkReferencedObject::operator delete;
    };
    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
    hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;
    hkRefPtr<VertexStorage> m_vertices;
    hkcdPlanarGeometry(hkcdPlanarGeometryPlanesCollection* planesCollection,int initialPolyCapacity,hkcdPlanarEntityDebugger* debugger);
    virtual ~hkcdPlanarGeometry();
};

// src: PC_PDB_2019 0x141f062d0
hkcdPlanarGeometry::hkcdPlanarGeometry(hkcdPlanarGeometryPlanesCollection* planesCollection,
    int initialPolyCapacity,hkcdPlanarEntityDebugger* debugger)
    :hkcdPlanarEntity(debugger),m_planes(planesCollection),m_polys(0),m_vertices(0) {
    void* memory=
        hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(hkcdPlanarGeometryPolygonCollection));
    hkcdPlanarGeometryPolygonCollection* polygons;
    if(memory) polygons=hkcdPlanarGeometryPolygonCollection_ctor(static_cast<hkcdPlanarGeometryPolygonCollection*>(memory));
    else polygons=0;
    m_polys.setAndDontIncrementRefCount(polygons);
    m_vertices.setAndDontIncrementRefCount(new VertexStorage());
    if(initialPolyCapacity) m_polys->create(initialPolyCapacity);
}

}   // namespace ns_hkcdPlanarGeometry_ctor_int

// @f4 0x141f06580  Havok/geometry/collide/datastructures/planar/geometry/hkcdPlanarGeometry.cpp:55
namespace ns_hkcdPlanarGeometry_ctor {
namespace hkcdPlanarGeometryPrimitives {
    template <int Bits> class Collection;
    template <> class Collection<28> : public hkReferencedObject {
    public:
        // The collection constructor and copy routine manage this storage.
        unsigned char m_collectionStorage[3456];
        void copy(const Collection& other);
    };
}
class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject {};
class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<28> {};
hkcdPlanarGeometryPolygonCollection* hkcdPlanarGeometryPolygonCollection_ctor(hkcdPlanarGeometryPolygonCollection* collection);

class hkcdPlanarEntity : public hkReferencedObject {
public:
    hkcdPlanarEntity(const hkcdPlanarEntity& other) : hkReferencedObject(other), m_entityData(other.m_entityData) {}
    hkRefPtr<hkReferencedObject> m_entityData;
};
class hkcdPlanarGeometry : public hkcdPlanarEntity {
public:
    struct VertexStorage : public hkReferencedObject, public hkArray<hkVector4d> {
        using hkReferencedObject::operator new;
        using hkReferencedObject::operator delete;
    };
    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
    hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;
    hkRefPtr<VertexStorage> m_vertices;
    hkcdPlanarGeometry(const hkcdPlanarGeometry& other);
};

// src: PC_PDB_2019 0x141f06580
hkcdPlanarGeometry::hkcdPlanarGeometry(const hkcdPlanarGeometry& other)
    : hkcdPlanarEntity(other), m_planes(other.m_planes) {
    void* polygonMemory = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(hkcdPlanarGeometryPolygonCollection));
    hkcdPlanarGeometryPolygonCollection* polygons = polygonMemory
        ? hkcdPlanarGeometryPolygonCollection_ctor(static_cast<hkcdPlanarGeometryPolygonCollection*>(polygonMemory)) : 0;
    m_polys.setAndDontIncrementRefCount(polygons);
    m_vertices.setAndDontIncrementRefCount(new VertexStorage());
    m_polys->copy(*other.m_polys);
    m_vertices->append(*other.m_vertices);
}
}   // namespace ns_hkcdPlanarGeometry_ctor

// @f4 0x141f067c0  Havok/geometry/collide/datastructures/planar/geometry/hkcdPlanarGeometry.cpp:80
namespace ns_hkcdPlanarGeometry_dtor {
// src: PC_PDB_2019 0x141f067c0



template <class T>
struct hkRefPtr {
    T* m_pntr;

    __forceinline ~hkRefPtr() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    __forceinline void setNull() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }
};

class hkcdPlanarGeometry : public hkReferencedObject {
public:
    virtual ~hkcdPlanarGeometry();
    hkRefPtr<hkReferencedObject> m_unk10; // +0x10
    hkRefPtr<hkReferencedObject> m_unk18; // +0x18
    hkRefPtr<hkReferencedObject> m_unk20; // +0x20
    hkRefPtr<hkReferencedObject> m_unk28; // +0x28
};

hkcdPlanarGeometry::~hkcdPlanarGeometry() {
    m_unk18.setNull();
    m_unk20.setNull();
}
}   // namespace ns_hkcdPlanarGeometry_dtor

// @f4 0x141f0ade0  Havok/geometry/collide/datastructures/planar/geometry/hkcdPlanarGeometry.cpp:496
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdPlanarGeometry_clipPolygon {
// src: PC_PDB_2019 0x141f0ade0
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkCriticalSection;
class hkcdPlanarGeometryPolygonCollection;

// src: Havok 2014.1.0 hkAlgorithm.h (hkSort.h)
namespace hkAlgorithm
{
	template<typename T>
	__forceinline void __cdecl swap(T& x, T& y)
	{
		T t(x);
		x = y;
		y = t;
	}
}

// src: Havok 2014.1.0 hkcdPlanarGeometryPlanesCollection.h, hkcdPlanarGeometryPlanesCollection.inl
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

	protected:
		hkVector4 m_offsetAndScale;
		hkArray<Plane> m_planes;
		mutable OrientationCache* m_cache;
		hkCriticalSection* m_criticalAccess;
};


// src: Havok 2013.2 hkcdPlanarGeometry.h, hkcdPlanarGeometry.inl
class hkcdPlanarGeometry : public hkcdPlanarEntity
{
	public:
		struct VertexStorage;
		typedef hkcdPlanarGeometryPrimitives::Plane Plane;
		typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;
		typedef hkcdPlanarGeometryPlanesCollection PlanesCollection;
		typedef hkcdPlanarGeometryPlanesCollection::OrientationCache OrientationCache;
		typedef hkcdPlanarGeometryPredicates::Orientation Orientation;

		__forceinline const PlanesCollection* getPlanesCollection() const { return m_planes; }

		hkUint32 clipPolygon(PlaneId supportPlaneId, PlaneId*& boundsIn, PlaneId*& boundsOut, int numBounds, const PlaneId* clippingPlanesIn, int numClippingPlanesIn);

	protected:
		hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
		hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;
		hkRefPtr<VertexStorage> m_vertices;
};

// src: Havok 2013.2 hkcdPlanarGeometry.cpp (hkcdPlanarGeometry::clipPolygon)
hkUint32 hkcdPlanarGeometry::clipPolygon(PlaneId supportPlaneId, PlaneId*& boundsIn, PlaneId*& boundsOut, int numBounds, const PlaneId* clippingPlanesIn, int numClippingPlanesIn)
{
	const PlanesCollection* planeCollection = getPlanesCollection();
	OrientationCache* orientationCache		= planeCollection->getOrientationCache();

	// Put input data in out, as it will be swapped in the loop
	hkAlgorithm::swap(boundsIn, boundsOut);
	int numNewBounds	= numBounds;
	numBounds			= 0;
	Plane supportPlane;	planeCollection->getPlane(supportPlaneId, supportPlane);

	hkInplaceArray<Orientation, 128> orientations;

	// Split polygon with each clipping plane
	for (int ci = 0; ci < numClippingPlanesIn; ci++)
	{
		// Input data is in polyOut, swap
		hkAlgorithm::swap(boundsIn, boundsOut);
		hkAlgorithm::swap(numNewBounds, numBounds);

		// Reset new polygon
		numNewBounds = 0;
		if ( !numBounds )
		{
			return 0;	// Empty polygon, nothing to do!
		}

		// Clip current polygon with the current plane
		const PlaneId splitPlaneId(clippingPlanesIn[ci].value() & hkcdPlanarGeometryPrimitives::PLANE_ID_MASK);
		if ( hkcdPlanarGeometryPrimitives::coplanarPlaneIds(supportPlaneId, splitPlaneId) )
		{
			// Check if the polygons have similar orientation
			if ( hkcdPlanarGeometryPrimitives::sameOrientationPlaneIds(supportPlaneId, splitPlaneId) )
			{
				hkAlgorithm::swap(boundsIn, boundsOut);
				hkAlgorithm::swap(numNewBounds, numBounds);
				continue;	// Plane does not affect current polygon
			}

			// Polygon is fully clipped, nothing is inside the plane!
			return 0;
		}

		{
			// Compute all orientations
			orientations.setSize(numBounds);
			{
				Plane boundPrev;			planeCollection->getPlane(boundsIn[numBounds - 1], boundPrev);
				Plane splitPlane;			planeCollection->getPlane(splitPlaneId, splitPlane);
				hkIntVector vPlaneIds;		vPlaneIds.set(supportPlaneId.value(), boundsIn[numBounds - 1].value(), 0, splitPlaneId.value());

				for (int crt = 0; crt < numBounds; crt++)
				{
					// Compute orientation predicate
					const PlaneId boundCrtId	= boundsIn[crt];
					Plane boundCrt;				planeCollection->getPlane(boundCrtId, boundCrt);
					vPlaneIds.setComponent<2>	(boundCrtId.value());
					orientations[crt]			= hkcdPlanarGeometryPredicates::orientation(supportPlane, boundPrev, boundCrt, splitPlane, vPlaneIds, orientationCache);
					vPlaneIds.setPermutation<hkVectorPermutation::XZZW>(vPlaneIds);
					boundPrev					= boundCrt;
				}
			}

			PlaneId boundCrtId	= boundsIn[numBounds - 1];
			Orientation oPrev	= orientations[numBounds - 2];
			Orientation oCrt	= orientations[numBounds - 1];
			for (int next = 0; next < numBounds; next++)
			{
				// Compute orientation predicate
				PlaneId boundNextId		= boundsIn[next];
				const Orientation oNext = orientations[next];

				// Add a plane to the boundary based on the orientations
				if ( oCrt == hkcdPlanarGeometryPredicates::BEHIND )
				{
					// Codes *-*
					boundsOut[numNewBounds++] = boundCrtId;
				}
				else if ( oCrt == hkcdPlanarGeometryPredicates::IN_FRONT_OF )
				{
					// Codes *+*
					if ( oNext == hkcdPlanarGeometryPredicates::BEHIND )
					{
						// Code *+-
						boundsOut[numNewBounds++] = splitPlaneId;
						boundsOut[numNewBounds++] = boundCrtId;
					}
				}
				else if ( oNext == hkcdPlanarGeometryPredicates::BEHIND )	// Codes *0*
				{
					// Codes *0-
					if ( oPrev != hkcdPlanarGeometryPredicates::BEHIND )
					{
						// Codes 00-, +0-
						boundsOut[numNewBounds++] = splitPlaneId;
					}
					boundsOut[numNewBounds++] = boundCrtId;
				}

				oPrev	= oCrt;
				oCrt	= oNext;
				boundCrtId	= boundNextId;
			}
		}
	}

	return numNewBounds;
}
}   // namespace ns_hkcdPlanarGeometry_clipPolygon
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f0dac0  Havok/geometry/collide/datastructures/planar/geometry/hkcdPlanarGeometry.cpp:90
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdPlanarGeometry_weldPlanes {
// src: rebuilt from the listing and PDB layouts (hkcdPlanarGeometry.cpp is not in the SDK)

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

namespace hkcdPlanarGeometryPrimitives {
    template<int V0> class Collection;
}
class hkcdPlanarGeometry;
class hkcdPlanarGeometryPlanesCollection;
class hkcdPlanarGeometryPolygonCollection;
namespace hkcdPlanarGeometryPrimitives {
    struct hkcdPlanarGeometryPrimitives_Plane;
}
class hkcdPlanarGeometry : public hkcdPlanarEntity
{
public:
    struct VertexStorage;
    struct VertexStorage : public hkReferencedObject, public hkArray<hkVector4d,hkContainerHeapAllocator>
    {
        virtual ~VertexStorage();   // slot 0 (+0x0)
    };
    void weldPlanes(hkArray<int,hkContainerHeapAllocator> * planeRemapTable);   // the target
    void setPlanesCollection(hkcdPlanarGeometryPlanesCollection * newPlanes, int const * __restrict planeRemapTable);   // callee 0x141f0f820
    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;   // 0x18
    hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;   // 0x20
    hkRefPtr<hkcdPlanarGeometry::VertexStorage> m_vertices;   // 0x28
};
class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
public:
    virtual ~hkcdPlanarGeometryPlanesCollection();   // slot 0 (+0x0)
    hkcdPlanarGeometryPlanesCollection(hkcdPlanarGeometryPlanesCollection const & other);   // callee 0x141f229d0
    void weldPlanes(hkArray<int,hkContainerHeapAllocator> * planesRemapTableOut);   // callee 0x141f24170
    hkVector4f m_offsetAndScale;   // 0x10
    hkArray<hkcdPlanarGeometryPrimitives::hkcdPlanarGeometryPrimitives_Plane,hkContainerHeapAllocator> m_planes;   // 0x20
    hkcdPlanarGeometryPredicates::OrientationCacheBase<12>* m_cache;   // 0x30
    hkCriticalSection* m_criticalAccess;   // 0x38
};
namespace hkcdPlanarGeometryPrimitives {
    struct hkcdPlanarGeometryPrimitives_Plane
    {
        hkInt64Vector4 m_iEqn;   // 0x0
        hkVector4d m_dEqn;   // 0x20
    };
}
namespace hkcdPlanarGeometryPrimitives {
    template<> class Collection<28> : public hkReferencedObject
    {
    public:
        hkArray<int,hkContainerHeapAllocator> m_storage;   // 0x10
        unsigned int m_primaryBitmap;   // 0x20
        unsigned int m_secondaryBitmaps[26];   // 0x24
        unsigned int m_freeBlocks[26][32];   // 0x8c
    };
}
class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<28>
{
public:
};

// Local volatile-qualified refcount helpers (lever: the SDK declares the count volatile).
namespace {
    struct RefAccess : public hkReferencedObject {
        static void del(const hkReferencedObject* o) { static_cast<const RefAccess*>(o)->deleteThisReferencedObject(); }
    };
    __forceinline bool casV(hkUint32 volatile* address, const hkUint32& oldValue, const hkUint32& newValue)
    {   // SDK hkAtomicPrimitives.h:22 (compareAndSwap takes T volatile*), hkAtomicPrimitives_Win32.inl:33 and :38
        return _InterlockedCompareExchange((long volatile*)address, (long)newValue, (long)oldValue) == (long)oldValue;
    }
    __forceinline void addRefV(const hkReferencedObject* o)
    {
        if (o->getMemorySizeAndFlags() != 0)
        {
            hkUint32 volatile* addr = (hkUint32 volatile*)((char*)o + 8);   // SDK hkReferencedObject.inl:105
            hkUint32 oldVal, newVal;
            do {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) + 1) & 0xFFFF);
            } while (!casV(addr, oldVal, newVal));
        }
    }
    __forceinline void removeRefV(const hkReferencedObject* o)
    {
        if (o->getMemorySizeAndFlags() != 0)
        {
            hkUint32 volatile* addr = (hkUint32 volatile*)((char*)o + 8);   // SDK hkReferencedObject.inl:133
            hkUint32 oldVal, newVal;
            do {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (!casV(addr, oldVal, newVal));
            if ((newVal & 0xFFFF) == 0) RefAccess::del(o);
        }
    }
}

void hkcdPlanarGeometry::weldPlanes(hkArray<int,hkContainerHeapAllocator>* planeRemapTable)
{
    hkcdPlanarGeometryPlanesCollection oldPlanes(*m_planes);
    hkArray<int,hkContainerHeapAllocator> remapTable;
    hkArray<int,hkContainerHeapAllocator>* remap = planeRemapTable ? planeRemapTable : &remapTable;
    m_planes->weldPlanes(remap);
    hkcdPlanarGeometryPlanesCollection* newPlanes = m_planes;
    addRefV(newPlanes);
    hkReferencedObject* op = &oldPlanes;
    addRefV(op);
    hkcdPlanarGeometryPlanesCollection* prev = m_planes;
    if (prev) removeRefV(prev);
    m_planes.unsetAndDontDecrementRefCount();
    m_planes.setAndDontIncrementRefCount(&oldPlanes);
    setPlanesCollection(newPlanes, remap->begin());
    removeRefV(newPlanes);
}
}   // namespace ns_hkcdPlanarGeometry_weldPlanes
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f1da10  Havok/geometry/collide/datastructures/planar/memory/hkcdPlanarGeometryPlanesCollection.inl:124
namespace ns_hkcdPlanarGeometryPlanesCollection_getOrientationCache {
// src: PC_PDB_2019 0x141f1da10

typedef struct
{
    // vptr + refcount (hkReferencedObject) occupy +0x00..+0x10
    char m_base[0x10];
    hkVector4f m_offsetAndScale;                 // +0x10
    char m_planes[0x10];                         // +0x20 (hkArray<Plane>)
    mutable hkcdPlanarGeometryPredicates::OrientationCacheBase<12>* m_cache;  // +0x30
    void* m_criticalAccess;                      // +0x38

    hkcdPlanarGeometryPredicates::OrientationCacheBase<12>* getOrientationCache() const;
} hkcdPlanarGeometryPlanesCollection;

hkcdPlanarGeometryPredicates::OrientationCacheBase<12>*
hkcdPlanarGeometryPlanesCollection::getOrientationCache() const
{
    if (!m_cache)
    {
        m_cache = new hkcdPlanarGeometryPredicates::OrientationCacheBase<12>();
    }
    return m_cache;
}
}   // namespace ns_hkcdPlanarGeometryPlanesCollection_getOrientationCache
