// Functions of Havok/geometry/collide/datastructures/planar/geometry/hkcdPlanarGeometry in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <cstdint>
#include <Windows.h>
#include <new>
#include <string.h>
#include <xmmintrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HashSlot.h"
#include "shared/HkReferencedObject.h"
#include "shared/StackAlloc.h"
#include "shared/ThreadData.h"
#include "shared/ValueBuffer.h"
#include "shared/hkFixedArray.h"
#include "shared/hkObj.h"
#include "shared/hkBitFieldStorage.h"
#include "shared/HashTable.h"
#include "types/hkcdPlanarEntityDebugger.h"
#include "types/hkcdPlanarEntity.h"

// @f4 0x141f064b0  Havok/geometry/collide/datastructures/planar/geometry/hkcdPlanarGeometry.cpp:45
namespace ns_hkcdPlanarGeometry_ctor_hkcdPlanarGeometryPolygonCollection {
class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometryPlanesCollection;
class hkcdPlanarGeometryPolygonCollection;
struct hkcdPlanarGeometry
{
    void* m0;
    unsigned int m8;
    uint8_t padc[0x4];
    void* m10;
    void* m18;
    void* m20;
    void* m28;
};

extern unsigned char hkcdPlanarEntity_vftable[];
extern unsigned char hkcdPlanarGeometry_vftable[];

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

void* hkcdPlanarGeometry_ctor_hkcdPlanarGeometryPolygonCollection(hkcdPlanarGeometry* apArg1, hkcdPlanarGeometryPlanesCollection* planesCollection, hkcdPlanarGeometryPolygonCollection* polygonCollection, hkcdPlanarEntityDebugger* debugger)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hkcdPlanarEntity_vftable;
    if (debugger != 0)
    {
        HkAddReference(debugger);
    }
    apArg1->m10 = debugger;
    apArg1->m0 = hkcdPlanarGeometry_vftable;
    if (planesCollection != 0)
    {
        HkAddReference(planesCollection);
    }
    apArg1->m18 = planesCollection;
    if (polygonCollection != 0)
    {
        HkAddReference(polygonCollection);
    }
    apArg1->m20 = polygonCollection;
    (&apArg1->m28)[0] = 0;
    return apArg1;
}
}   // namespace ns_hkcdPlanarGeometry_ctor_hkcdPlanarGeometryPolygonCollection

// @f4 0x141f06780  Havok/geometry/collide/datastructures/planar/geometry/hkcdPlanarGeometry.cpp:69
namespace ns_hkcdPlanarGeometry_ctor_hkFinishLoadedObjectFlag {
void hkcdPlanarGeometry_recomputeVerticesCache(void* object, int flags);

extern const char hkcdPlanarGeometry_vftable;

struct hkcdPlanarGeometry {
    const void* vtable;
    uint8_t unk08[8];
    uint64_t* slot10;
    uint8_t unk18[0x10];
    uint64_t* slot28;
};

hkcdPlanarGeometry* hkcdPlanarGeometry_ctor_hkFinishLoadedObjectFlag(hkcdPlanarGeometry* object, int flag)
{
    const void** vtableSlot = &object->vtable;
    object->slot10 = 0;
    *vtableSlot = &hkcdPlanarGeometry_vftable;
    object->slot28 = 0;
    if (flag != 0)
        hkcdPlanarGeometry_recomputeVerticesCache(object, 0);
    return object;
}
}   // namespace ns_hkcdPlanarGeometry_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f06980  Havok/geometry/collide/datastructures/planar/geometry/hkcdPlanarGeometry.cpp:1285
namespace ns_hkcdPlanarGeometry_getAllPolygons {
// The container heap allocator instance, by its placeholder (havok_base.h).
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

// Collects the ids of all polygons of the geometry.

namespace hkcdPlanarGeometryPrimitives
{
    // src: RTTI (hkcdPlanarGeometryPrimitives::Collection<28>)
    template <int NBITS>
    class Collection : public hkReferencedObject
    {
    public:
        enum
        {
            IS_FREE_FLAG = 0x80000000,   // src: reasoned name
            END_FLAG = 0x40000000,       // src: reasoned name
            PADDING = 4                  // src: reasoned name
        };

        // Returns the address of the allocated element after the given one, or 0 when there is none.
        // src: reasoned name
        hkUint32 getNextElement(hkUint32 elementAddr) const
        {
            const hkUint32 maxAddr = m_storage.getSize() - PADDING;
            do
            {
                const hkUint32* element = &m_storage[elementAddr];
                if (!(element[0] & IS_FREE_FLAG))
                {
                    while (!(m_storage[elementAddr++] & END_FLAG))
                    {
                    }
                }
                else
                {
                    elementAddr += element[2];
                }
            } while (elementAddr < maxAddr && (m_storage[elementAddr] & IS_FREE_FLAG));
            return (elementAddr < maxAddr) ? elementAddr : 0;
        }

        hkArray<hkUint32, hkContainerHeapAllocator> m_storage;  // src: reasoned name
    };
}

// src: RTTI (class name)
class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<28>
{
public:
    struct PolygonIdDiscriminant;
    typedef hkHandle<hkUint32, 0, PolygonIdDiscriminant> PolygonId;

    // src: reasoned name
    PolygonId getFirstPolygonId() const
    {
        return PolygonId(getNextElement(0));
    }

    // src: reasoned name
    PolygonId getNextPolygonId(PolygonId polygonId) const
    {
        return PolygonId(getNextElement(polygonId.m_value));
    }
};

class hkcdPlanarGeometryPlanesCollection;

// src: RTTI (class name)

// src: RTTI (class name)
class hkcdPlanarGeometry : public hkcdPlanarEntity
{
public:
    void getAllPolygons(hkArray<hkcdPlanarGeometryPolygonCollection::PolygonId>& polygonsOut) const;

    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;     // src: PC_PDB_2019
    hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;     // src: PC_PDB_2019
};

// src: PC_PDB_2019 0x141f06980
void hkcdPlanarGeometry::getAllPolygons(hkArray<hkcdPlanarGeometryPolygonCollection::PolygonId>& polygonsOut) const
{
    for (hkcdPlanarGeometryPolygonCollection::PolygonId polygonId = m_polys->getFirstPolygonId(); polygonId.m_value;
         polygonId = m_polys->getNextPolygonId(polygonId))
    {
        // pushBack through the heap allocator, passed by its placeholder: the instance has no name in the symbol map.
        polygonsOut._pushBack(hkContainerHeapAllocator_s_alloc, polygonId);
    }
}
}   // namespace ns_hkcdPlanarGeometry_getAllPolygons

// @f4 0x141f0ba40  Havok/geometry/collide/datastructures/planar/geometry/hkcdPlanarGeometry.cpp:1273
namespace ns_hkcdPlanarGeometry_removePolygons {
// src: PC_PDB_2019 0x141f0ba40
// hkcdPlanarGeometry::removePolygons: free the storage block of every given polygon, last one first.




namespace hkcdPlanarGeometryPrimitives
{
    template <int NBITS>
    class Collection : public hkReferencedObject
    {
    public:
        void blockFree(unsigned int blockAddr, unsigned int blockSize);

        hkArray<unsigned int> m_storage;
    };
}

class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<28>
{
public:
    struct PolygonIdDiscriminant;
    typedef hkHandle<unsigned int, 0, PolygonIdDiscriminant> PolygonId;

    enum
    {
        END_PAYLOAD_FLAG = 0x20000000
    };

    // Number of words used by a polygon: its words up to and including the one marked with the end flag.
    unsigned int getPolygonSize(PolygonId polyId) const
    {
        const unsigned int polyAddr = polyId.value();
        const unsigned int* ptr = m_storage.begin() + polyAddr;
        unsigned int endAddr = polyAddr;
        unsigned int isLast;
        do
        {
            isLast = *ptr & END_PAYLOAD_FLAG;
            endAddr++;
            ptr++;
        } while (!isLast);
        return endAddr - polyAddr;
    }

    void destroyPolygon(PolygonId polyId) { blockFree(polyId.value(), getPolygonSize(polyId)); }
};

struct hkcdPlanarGeometryPlanesCollection;


class hkcdPlanarGeometry : public hkcdPlanarEntity
{
public:
    typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;
    struct VertexStorage;

    void removePolygons(const hkArray<PolygonId>& polygonIds);

    hkcdPlanarGeometryPlanesCollection* m_planes;
    hkcdPlanarGeometryPolygonCollection* m_polys;
    VertexStorage* m_vertices;
};

void hkcdPlanarGeometry::removePolygons(const hkArray<PolygonId>& polygonIds)
{
    for (int k = polygonIds.getSize() - 1; k >= 0; k--)
    {
        m_polys->destroyPolygon(polygonIds[k]);
    }
}
}   // namespace ns_hkcdPlanarGeometry_removePolygons

// @f4 0x141f0bab0  Havok/geometry/collide/datastructures/planar/geometry/hkcdPlanarGeometry.cpp:1439
namespace ns_hkcdPlanarGeometry_keepPolygons {
namespace hkcdPlanarGeometryPrimitives
{
template <int DataBits>
class Collection : public hkReferencedObject
{
public:
    void blockFree(hkUint32 index, hkUint32 size);

protected:
    enum : hkUint32
    {
        FREE_BLOCK = 0x80000000u,
        BLOCK_END = 0x40000000u,
        PAYLOAD_END = 0x20000000u
    };
    enum { SENTINEL_SIZE = 4 };
    __forceinline int getPrevAllocatedBlock(int index) const
    {
        do
        {
            const hkUint32 block = index;
            if (m_storage[block - 1] & FREE_BLOCK)
            {
                index -= m_storage[block - 2];
            }
            else
            {
                for (index -= 2; index >= 0 && !(m_storage[index] & BLOCK_END); --index)
                {
                }
                ++index;
            }
        } while (index > 0 && (m_storage[index] & FREE_BLOCK));
        return index;
    }

    __forceinline hkUint32 getPayloadSize(hkUint32 index) const
    {
        int end = index;
        const hkUint32* p = m_storage.begin() + index;
        do
        {
            ++end;
        } while (!(*p++ & PAYLOAD_END));
        return static_cast<hkUint32>(end - index);
    }

    hkArray<hkUint32, hkContainerHeapAllocator> m_storage;
};
}

class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<28>
{
public:
    struct PolygonIdDiscriminant;
    typedef hkHandle<hkUint32, 0, PolygonIdDiscriminant> PolygonId;

    __forceinline PolygonId getLastPolygon() const
    {
        return PolygonId(getPrevAllocatedBlock(m_storage.getSize() - SENTINEL_SIZE));
    }

    __forceinline PolygonId getPrevPolygon(PolygonId polygon) const
    {
        return PolygonId(getPrevAllocatedBlock(polygon.value()));
    }

    __forceinline void freePolygon(PolygonId polygon)
    {
        const hkUint32 index = polygon.value();
        blockFree(index, getPayloadSize(index));
    }
};

class hkcdPlanarGeometryPlanesCollection;


class hkcdPlanarGeometry : public hkcdPlanarEntity
{
public:
    typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;
    void keepPolygons(const hkArray<PolygonId, hkContainerHeapAllocator>& polygonsToKeep);

private:
    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
    hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polygons;
};

// src: PC_PDB_2019 0x141f0bab0
void hkcdPlanarGeometry::keepPolygons(const hkArray<PolygonId, hkContainerHeapAllocator>& polygonIds)
{
    PolygonId polygon = m_polygons->getLastPolygon();
    int keepIndex = polygonIds.getSize() - 1;
    while (keepIndex >= 0)
    {
        if (!polygon.isValid())
        {
            return;
        }

        const PolygonId keep = polygonIds[keepIndex];
        if (keep > polygon)
        {
            --keepIndex;
        }
        else if (keep == polygon)
        {
            --keepIndex;
            polygon = m_polygons->getPrevPolygon(polygon);
        }
        else
        {
            const PolygonId removed = polygon;
            polygon = m_polygons->getPrevPolygon(polygon);
            m_polygons->freePolygon(removed);
        }
    }

    while (polygon.isValid())
    {
        const PolygonId removed = polygon;
        polygon = m_polygons->getPrevPolygon(polygon);
        m_polygons->freePolygon(removed);
    }
}
}   // namespace ns_hkcdPlanarGeometry_keepPolygons

// @f4 0x141f0f5e0  Havok/geometry/collide/datastructures/planar/geometry/hkcdPlanarGeometry.cpp:1523
namespace ns_hkcdPlanarGeometry_collectUsedMaterialIds {
// Marks in a bit field every material id that a polygon of the geometry uses.

typedef unsigned int hkUint32;


// src: Havok (class name)



// src: Havok (class name)
template <class Storage>
class hkBitFieldBase
{
public:
    // Sets one bit.
    void set(int index)
    {
        m_storage.m_words[index >> 5] |= (1 << (index & 31));
    }

    Storage m_storage;   // src: Havok
};

// src: Havok (class name)
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > >
{
};

// src: Havok (class name)
template <class TYPE, TYPE INVALID_VALUE, class DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};




namespace hkcdPlanarGeometryPrimitives
{
    // src: RTTI (hkcdPlanarGeometryPrimitives::Collection<28>)
    template <int NBITS>
    class Collection : public hkReferencedObject
    {
    public:
        enum
        {
            IS_FREE_FLAG = 0x80000000,   // src: reasoned name
            END_FLAG = 0x40000000,       // src: reasoned name
            PADDING = 4                  // src: reasoned name
        };

        // Returns the address of the allocated element after the given one, or 0 when there is none.
        // src: reasoned name
        hkUint32 getNextElement(hkUint32 elementAddr) const
        {
            const hkUint32 maxAddr = m_storage.getSize() - PADDING;
            do
            {
                const hkUint32* element = &m_storage[elementAddr];
                if (!(element[0] & IS_FREE_FLAG))
                {
                    while (!(m_storage[elementAddr++] & END_FLAG))
                    {
                    }
                }
                else
                {
                    elementAddr += element[2];
                }
            } while (elementAddr < maxAddr && (m_storage[elementAddr] & IS_FREE_FLAG));
            return (elementAddr < maxAddr) ? elementAddr : 0;
        }

        hkArray<hkUint32, hkContainerHeapAllocator> m_storage;  // src: reasoned name
    };
}

// src: RTTI (class name)
class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<28>
{
public:
    struct PolygonIdDiscriminant;
    typedef hkHandle<hkUint32, 0, PolygonIdDiscriminant> PolygonId;

    enum
    {
        INVALID_MATERIAL_ID = 0x0FFFFFFF,   // src: reasoned name
        MATERIAL_MASK = 0x1FFFFFFF          // src: reasoned name
    };

    // src: reasoned name
    PolygonId getFirstPolygonId() const
    {
        PolygonId id = { getNextElement(0) };
        return id;
    }

    // src: reasoned name
    PolygonId getNextPolygonId(PolygonId polygonId) const
    {
        PolygonId id = { getNextElement(polygonId.m_value) };
        return id;
    }

    // src: reasoned name
    hkUint32 getMaterialId(PolygonId polygonId) const
    {
        return m_storage[polygonId.m_value] & MATERIAL_MASK;
    }
};

class hkcdPlanarGeometryPlanesCollection;

// src: RTTI (class name)

// src: RTTI (class name)
class hkcdPlanarGeometry : public hkcdPlanarEntity
{
public:
    void collectUsedMaterialIds(hkBitField& usedMatIdsOut) const;

    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;     // src: PC_PDB_2019
    hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;     // src: PC_PDB_2019
};

// src: PC_PDB_2019 0x141f0f5e0
void hkcdPlanarGeometry::collectUsedMaterialIds(hkBitField& usedMatIdsOut) const
{
    for (hkcdPlanarGeometryPolygonCollection::PolygonId polygonId = m_polys->getFirstPolygonId(); polygonId.m_value;
         polygonId = m_polys->getNextPolygonId(polygonId))
    {
        const hkUint32 materialId = m_polys->getMaterialId(polygonId);
        if (materialId < hkcdPlanarGeometryPolygonCollection::INVALID_MATERIAL_ID)
        {
            usedMatIdsOut.set(materialId);
        }
    }
}
}   // namespace ns_hkcdPlanarGeometry_collectUsedMaterialIds

// @f4 0x141f10cf0  Havok/geometry/collide/datastructures/planar/geometry/hkcdPlanarGeometry.cpp:1112
namespace ns_hkcdPlanarGeometry_computePolygonApproxVertices {


struct hkcdPlanarGeometryPlanesCollection;

// Polygons are kept in one int array: a fixed header, then the boundary planes
// with the approx vertex computed for each corner next to them.
// src: PDB 1.10.155
struct hkcdPlanarGeometryPolygonCollection : public hkReferencedObject
{
	struct PolygonIdDiscriminant {};
	struct VertexIdDiscriminant {};

	typedef hkHandle<hkUint32, 0, PolygonIdDiscriminant> PolygonId;
	typedef hkHandle<hkUint32, 0x1FFFFFFF, VertexIdDiscriminant> VertexId;

	struct Polygon
	{
		enum
		{
			POSITIVE_CELL_ID_OFFSET = 1,
			NEGATIVE_CELL_ID_OFFSET = 2,
			SUPPORT_PLANE_ID_OFFSET = 3,
			BOUNDARY_PLANES_OFFSET  = 4,
		};

		// Set in the vertex id slot that follows the last boundary plane.
		enum { END_OF_POLYGON_FLAG = 0x20000000 };

		hkcdPlanarGeometryPrimitives::PlaneId getSupportPlaneId() const
		{
			return hkcdPlanarGeometryPrimitives::PlaneId((int)(m_supportId & hkcdPlanarGeometryPrimitives::PLANE_ID_MASK));
		}

		hkcdPlanarGeometryPrimitives::PlaneId getBoundaryPlaneId(int i) const
		{
			return hkcdPlanarGeometryPrimitives::PlaneId((int)((&m_supportId)[2 * i + 1] & hkcdPlanarGeometryPrimitives::PLANE_ID_MASK));
		}

		VertexId getVertexId(int i) const
		{
			return VertexId((int)((&m_supportId)[2 * i + 2] & hkcdPlanarGeometryPrimitives::PLANE_ID_MASK));
		}

		void setVertexId(int i, VertexId vertexId)
		{
			hkUint32& slot = (&m_supportId)[2 * i + 2];
			slot = (slot & ~(hkUint32)hkcdPlanarGeometryPrimitives::PLANE_ID_MASK) | (vertexId.m_value & hkcdPlanarGeometryPrimitives::PLANE_ID_MASK);
		}

		hkUint32 m_materialId;
		hkUint32 m_posCellId;
		hkUint32 m_negCellId;
		hkUint32 m_supportId;
	};

	hkArray<int, hkContainerHeapAllocator> m_storage;
};

// src: PDB 1.10.155
class hkCriticalSection;
struct hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
	// Returns the plane of the given id, negated when the id has the flipped bit set.
	__forceinline void getPlane(hkcdPlanarGeometryPrimitives::PlaneId planeId, hkcdPlanarGeometryPrimitives::Plane& planeOut) const
	{
		const hkcdPlanarGeometryPrimitives::Plane& plane = m_planes[(int)planeId.m_value & ~(int)hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG];
		if (planeId.m_value & hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG)
		{
			planeOut.setOpposite(plane);
		}
		else
		{
			planeOut = plane;
		}
	}

	hkVector4f m_offsetAndScale;
	hkArray<hkcdPlanarGeometryPrimitives::Plane, hkContainerHeapAllocator> m_planes;
	hkcdPlanarGeometryPredicates::OrientationCacheBase<12>* m_cache;
	hkCriticalSection* m_criticalAccess;
};

// src: PDB 1.10.155
struct hkcdPlanarGeometry : public hkcdPlanarEntity
{
	typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;
	typedef hkcdPlanarGeometryPolygonCollection::VertexId VertexId;
	typedef hkcdPlanarGeometryPolygonCollection::Polygon Polygon;
	typedef hkcdPlanarGeometryPrimitives::Plane Plane;
	typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

	struct VertexStorage : public hkReferencedObject, public hkArray<hkVector4d, hkContainerHeapAllocator>
	{
	};

	// Fills in the approx position of every corner of the given polygon.
	void computePolygonApproxVertices(const PolygonId& polyId);

	hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
	hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;
	hkRefPtr<VertexStorage> m_vertices;
};

// src: PC_PDB_2019 0x141f10cf0
void hkcdPlanarGeometry::computePolygonApproxVertices(const PolygonId& polyId)
{
	Plane planes[3];

	int* const storage = m_polys.val()->m_storage.begin();
	Polygon* const poly = (Polygon*)(storage + (int)polyId.m_value);

	// Each corner of the polygon has its boundary plane id followed by the id of
	// the approx vertex computed for it; the flag in a vertex id slot ends the list.
	// Q14: the slot counter runs in ints and is halved afterwards.
	const int* vertexSlot = storage + ((int)polyId.m_value + Polygon::SUPPORT_PLANE_ID_OFFSET);
	int numBounds = 0;
	while ((*vertexSlot & Polygon::END_OF_POLYGON_FLAG) == 0)
	{
		vertexSlot += 2;
		numBounds += 2;
	}
	numBounds >>= 1;

	const hkcdPlanarGeometryPlanesCollection* const planeCollection = m_planes.val();
	const PlaneId supportPlaneId = poly->getSupportPlaneId();

	// The corner of the last boundary is shared with the first one.
	PlaneId prevPlaneId = poly->getBoundaryPlaneId(numBounds - 1);

	planeCollection->getPlane(supportPlaneId, planes[0]);

	for (int bound = 0; bound < numBounds; ++bound)
	{
		const PlaneId planeId = poly->getBoundaryPlaneId(bound);
		if (poly->getVertexId(bound).m_value == VertexId::InvalidValue)
		{
			planeCollection->getPlane(prevPlaneId, planes[1]);
			planeCollection->getPlane(planeId, planes[2]);

			hkVector4d& approxVertex = m_vertices.val()->expandOne();
			hkcdPlanarGeometryPredicates::approximateIntersectionFast(planes, approxVertex);

			poly->setVertexId(bound, VertexId(m_vertices.val()->getSize() - 1));
		}
		prevPlaneId = planeId;
	}
}
}   // namespace ns_hkcdPlanarGeometry_computePolygonApproxVertices

// @f4 0x141f13100  Havok/geometry/collide/datastructures/planar/geometry/hkcdPlanarGeometry.cpp:1071
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdPlanarGeometryPolygonCollection;


class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
public:
    hkVector4f m_offsetAndScale;
};

class hkcdPlanarGeometry : public hkcdPlanarEntity
{
    struct VertexStorage : public hkReferencedObject
    {
        hkArray<hkVector4d> uiUnknown10; // meaning unknown
    };

    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
    hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;
    hkRefPtr<VertexStorage> m_vertices;

public:
    void transformVerticesCache(const hkQTransform& transform, bool rotate);
};

// src: PC_PDB_2019 0x141f13100
void hkcdPlanarGeometry::transformVerticesCache(const hkQTransform& transform, bool rotate)
{
    hkRotationd r;
    r.setIdentity();
    hkVector4f scaled = transform.getTranslation();
    scaled.mul(m_planes->m_offsetAndScale.getComponent<3>());
    hkVector4d offset;
    scaled.store<4, HK_IO_BYTE_ALIGNED>(reinterpret_cast<hkDouble64*>(&offset));
    if (rotate)
    {
        hkQuaterniond q;
        hkVector4d tmp;
        transform.getRotation().getImag().store<4, HK_IO_BYTE_ALIGNED>(reinterpret_cast<hkDouble64*>(&tmp));
        tmp.store<4, HK_IO_BYTE_ALIGNED>(reinterpret_cast<hkDouble64*>(&q.m_vec));
        hkRotationd rotation;
        rotation.set(q);
        r = rotation;
    }
    hkTransformd matrix(r, offset);
    hkArray<hkVector4d>& vertices = m_vertices->uiUnknown10;
    hkVector4dUtil::transformPoints(matrix, vertices.begin(), vertices.getSize(), vertices.begin()); // Q14: preserve separate source and destination address calculations
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f132d0  Havok/geometry/collide/datastructures/planar/geometry/hkcdPlanarGeometry.cpp:1017
namespace ns_hkcdPlanarGeometry_copyVerticesCacheFrom {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct Object;
struct hkMemoryAllocator;
struct Object3;
struct hkcdPlanarGeometry;
struct Object5;
struct VertexStorage;
struct Object7;

struct Object
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m58; // +0x58
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual Object3* blockAlloc(int);
};

struct Object3
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    int m18; // +0x18
    unsigned int m1c; // +0x1c
};

struct hkcdPlanarGeometry
{
    void copyVerticesCacheFrom(Object5* other);
    uint8_t pad0[0x28];
    void* m_vertices_m_pntr; // +0x28
};

struct Object5
{
    uint8_t pad0[0x28];
    VertexStorage* m28; // +0x28
};

struct VertexStorage
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object7
{
    void* m0; // +0x0
    int m8; // +0x8
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkcdPlanarGeometry_VertexStorage_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkArrayBase_hkVector4d_append(void*, void*, void*, int);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

// src: PC_PDB_2019 0x141f132d0
void hkcdPlanarGeometry::copyVerticesCacheFrom(Object5* other)
{
    Object* result = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Object3* result2 = result->m58->blockAlloc(0x20);
    Object3* value4;
    if (result2 != 0)
    {
        result2->m8 = 0xffff0001;
        result2->m10 = 0;
        result2->m18 = 0;
        result2->m1c = 0x80000000;
        result2->m0 = hkcdPlanarGeometry_VertexStorage_vftable;
        value4 = result2;
    }
    else
    {
        value4 = 0;
    }
    if (this->m_vertices_m_pntr != 0 && this->m_vertices_m_pntr != value4)
    {
        HkRemoveReference(this->m_vertices_m_pntr);
    }
    this->m_vertices_m_pntr = value4;
    Object7* value5 = 0;
    if (other->m28 != 0)
    {
        value5 = (Object7*)&other->m28->m10;
    }
    hkArrayBase_hkVector4d_append(&value4->m10, hkContainerHeapAllocator_s_alloc, value5->m0, value5->m8);
}
}   // namespace ns_hkcdPlanarGeometry_copyVerticesCacheFrom

// @f4 0x141f133d0  Havok/common/base/memory/allocator/hkMemoryAllocator.h:187
namespace ns_hkMemoryAllocator_bufAlloc_hkcdPlanarGeometryPrimitives {
struct hkMemoryAllocator {
    virtual void unknown000();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* bufAlloc(int* value);
};

void* hkMemoryAllocator_bufAlloc_hkcdPlanarGeometryPrimitives(hkMemoryAllocator* object, int& reqNumInOut)
{
    int scaled = reqNumInOut * 4;
    void* result = object->bufAlloc(&scaled);
    reqNumInOut = scaled / 4;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkcdPlanarGeometryPrimitives

// @f4 0x141f134f0  Havok/common/base/math/functions/hkmathfuncs.h:1117
namespace ns_hkMath_countLeadingZeros_unsigned_int64 {
typedef uint32_t hkUint32;
typedef uint64_t hkUint64;

// 0x55 / 0x33 / 0x0f in every byte (hkMath's popcount masks)
extern __declspec(align(16)) const hkUint32 xmm_55555555555555555555555555555555[4];
extern __declspec(align(16)) const hkUint32 xmm_33333333333333333333333333333333[4];
extern __declspec(align(16)) const hkUint32 xmm_0f0f0f0f0f0f0f0f0f0f0f0f0f0f0f0f[4];

namespace hkMath
{
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline int countBitsSet(hkUint32 x)
    {
        const __m128i m1 = *reinterpret_cast<const __m128i*>(xmm_55555555555555555555555555555555);
        const __m128i m2 = *reinterpret_cast<const __m128i*>(xmm_33333333333333333333333333333333);
        __m128i x0 = _mm_cvtsi32_si128(int(x));
        __m128i y = _mm_srli_epi16(x0, 1);
        x0 = _mm_and_si128(x0, m1);
        y = _mm_and_si128(y, m1);
        x0 = _mm_add_epi8(y, x0);
        y = _mm_srli_epi16(x0, 2);
        x0 = _mm_and_si128(x0, m2);
        y = _mm_and_si128(y, m2);
        x0 = _mm_add_epi8(y, x0);
        y = _mm_srli_epi16(x0, 4);
        x0 = _mm_add_epi8(y, x0);
        x0 = _mm_and_si128(x0, *reinterpret_cast<const __m128i*>(xmm_0f0f0f0f0f0f0f0f0f0f0f0f0f0f0f0f));
        x0 = _mm_sad_epu8(x0, _mm_setzero_si128());
        __m128i v = _mm_add_epi32(_mm_shuffle_epi32(x0, 0x4e), x0);
        return _mm_cvtsi128_si32(v);
    }

    template<typename T>
    int countLeadingZeros(T x);

    template<>
    __forceinline int countLeadingZeros<hkUint32>(hkUint32 x)
    {
        x |= x >> 1;
        x |= x >> 2;
        x |= x >> 4;
        x |= x >> 8;
        x |= x >> 16;
        return 32 - countBitsSet(x);
    }

    // Number of leading zero bits of a 64-bit value (64 for zero).
    // src: PC_PDB_2019 0x141f134f0
    template<>
    int countLeadingZeros<hkUint64>(hkUint64 x)
    {
        const int lo = countLeadingZeros<hkUint32>(hkUint32(x));
        const int hi = countLeadingZeros<hkUint32>(hkUint32(x >> 32));
        return (hi < 32) ? hi : 32 + lo;
    }
}
}   // namespace ns_hkMath_countLeadingZeros_unsigned_int64

// @f4 0x141f13670  Havok/geometry/collide/datastructures/planar/utils/hkcdMathErrorBoundsCalculator.inl:263
namespace ns_hkcdMathErrorBoundsCalculator_Vector_dot_3 {
// src: PC_PDB_2019 0x141f13670
void hkcdMathErrorBoundsCalculator_Vector_dot3(const hkcdMathErrorBoundsCalculator::Vector& vA, const hkcdMathErrorBoundsCalculator::Vector& vB, hkcdMathErrorBoundsCalculator::Scalar& dotAB)
{
	hkcdMathErrorBoundsCalculator::Vector mAB;
	mAB.setMul(vA, vB);
	hkcdMathErrorBoundsCalculator::Scalar d;

	mAB.getComponent<0>(dotAB);
	mAB.getComponent<1>(d);
	dotAB.setAdd(d, dotAB);
	mAB.getComponent<2>(d);
	dotAB.setAdd(d, dotAB);
}
}   // namespace ns_hkcdMathErrorBoundsCalculator_Vector_dot_3

// @f4 0x141f13880  Havok/common/base/math/largeint/hkInt128Vector4.inl:212
namespace ns_hkInt128Vector4_dot_3_hkcdPlanarGeometry {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    unsigned char m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    unsigned char m20; // +0x20
};

void hkSimdInt_256_setAdd(void*, void*, void*);
void hkSimdInt_256_setMul_hkcdPlanarGeometry(void*, void*, void*);

void* hkInt128Vector4_dot_3_hkcdPlanarGeometry(Object2* apArg1, void* apArg2, Object* v)
{
    unsigned char tmp[32];
    hkSimdInt_256_setMul_hkcdPlanarGeometry(apArg2, apArg1, v);
    hkSimdInt_256_setMul_hkcdPlanarGeometry(tmp, &apArg1->m10, &v->m10);
    hkSimdInt_256_setAdd(apArg2, apArg2, tmp);
    hkSimdInt_256_setMul_hkcdPlanarGeometry(tmp, &apArg1->m20, &v->m20);
    hkSimdInt_256_setAdd(apArg2, apArg2, tmp);
    return apArg2;
}
}   // namespace ns_hkInt128Vector4_dot_3_hkcdPlanarGeometry

// @f4 0x141f13900  Havok/common/base/math/largeint/hkInt128Vector4.inl:200
namespace ns_hkInt128Vector4_dot_3_hkInt64Vector4 {
extern void hkSimdInt_256_setAdd(uint64_t, uint64_t, uint64_t);
extern void hkSimdInt_256_setMul_int64(uint64_t, uint64_t, uint64_t);

uint64_t hkInt128Vector4_dot_3_hkInt64Vector4(int64_t argument1,uint64_t argument2,uint64_t *v)
{
  uint8_t vy [32];
  uint8_t vz [32];

  hkSimdInt_256_setMul_int64((uint64_t)(argument2), (uint64_t)(argument1), (uint64_t)(*v));
  hkSimdInt_256_setMul_int64((uint64_t)(vy), (uint64_t)(argument1 + 0x10), (uint64_t)(v[1]));
  hkSimdInt_256_setMul_int64((uint64_t)(vz), (uint64_t)(argument1 + 0x20), (uint64_t)(v[2]));
  hkSimdInt_256_setAdd((uint64_t)(argument2), (uint64_t)(argument2), (uint64_t)(vy));
  hkSimdInt_256_setAdd((uint64_t)(argument2), (uint64_t)(argument2), (uint64_t)(vz));
  return argument2;
}
}   // namespace ns_hkInt128Vector4_dot_3_hkInt64Vector4

// @f4 0x141f13ad0  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_VertexIdDiscriminant {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter TLS slot
template <typename T>
T* hkAllocateStack(int n, const char* what = 0) {
    (void)what;
    hkLifoAllocator& a = hkMemoryRouter::getInstance().stack();
    return static_cast<T*>(a.fastBlockAlloc((n * static_cast<int>(sizeof(T)) + 127) & ~127));
}
class hkcdPlanarGeometryPolygonCollection { public: struct VertexIdDiscriminant; };
typedef hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant> VertexId;

// src: PC_PDB_2019 0x141f13ad0
template VertexId* hkAllocateStack<VertexId>(int n, const char* what);
}   // namespace ns_hkAllocateStack_VertexIdDiscriminant

// @f4 0x141f13b20  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hkcdPlanarGeometryPrimitives {
// src: PC_PDB_2019 0x14159bb20 (twin 0x141f13b20)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc* self, int size);

void* hkAllocateStack_hkcdPlanarGeometryPrimitives(int n, const char*) {
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 4 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(s, sz);
}
}   // namespace ns_hkAllocateStack_hkcdPlanarGeometryPrimitives

// @f4 0x141f13b70  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hkcdPlanarGeometryPredicates_Orientation {
// src: PC_PDB_2019 0x14159bb20 (twin 0x141f13b70)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc* self, int size);

void* hkAllocateStack_hkcdPlanarGeometryPredicates_Orientation(int n, const char*) {
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 4 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(s, sz);
}
}   // namespace ns_hkAllocateStack_hkcdPlanarGeometryPredicates_Orientation

// @f4 0x141f13bc0  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_VertexIdDiscriminant {
// src: PC_PDB_2019 0x14159bc10 (twin 0x141f13bc0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct hkLifoAllocator {
    uint64_t f0[2];
    int m_slabSize;
    int f14;
    char* m_cur;
    char* m_end;
    void* m_firstNonLifoEnd;
};

extern "C" void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* ptr, int size);

void hkDeallocateStack_VertexIdDiscriminant(void* ptr, int n) {
    int sz = (n * 4 + 0x7f) & ~0x7f;
    hkLifoAllocator* s = reinterpret_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->m_slabSize && (static_cast<char*>(ptr) + aligned) == s->m_cur && s->m_firstNonLifoEnd != ptr) {
        s->m_cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace ns_hkDeallocateStack_VertexIdDiscriminant

// @f4 0x141f13c30  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hkcdPlanarGeometryPrimitives {
// src: PC_PDB_2019 0x14159bc10 (twin 0x141f13c30)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct hkLifoAllocator {
    uint64_t f0[2];
    int m_slabSize;
    int f14;
    char* m_cur;
    char* m_end;
    void* m_firstNonLifoEnd;
};

extern "C" void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* ptr, int size);

void hkDeallocateStack_hkcdPlanarGeometryPrimitives(void* ptr, int n) {
    int sz = (n * 4 + 0x7f) & ~0x7f;
    hkLifoAllocator* s = reinterpret_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->m_slabSize && (static_cast<char*>(ptr) + aligned) == s->m_cur && s->m_firstNonLifoEnd != ptr) {
        s->m_cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace ns_hkDeallocateStack_hkcdPlanarGeometryPrimitives

// @f4 0x141f13ca0  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hkcdPlanarGeometryPredicates_Orientation {
// src: PC_PDB_2019 0x14159bc10 (twin 0x141f13ca0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct hkLifoAllocator {
    uint64_t f0[2];
    int m_slabSize;
    int f14;
    char* m_cur;
    char* m_end;
    void* m_firstNonLifoEnd;
};

extern "C" void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* ptr, int size);

void hkDeallocateStack_hkcdPlanarGeometryPredicates_Orientation(void* ptr, int n) {
    int sz = (n * 4 + 0x7f) & ~0x7f;
    hkLifoAllocator* s = reinterpret_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->m_slabSize && (static_cast<char*>(ptr) + aligned) == s->m_cur && s->m_firstNonLifoEnd != ptr) {
        s->m_cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace ns_hkDeallocateStack_hkcdPlanarGeometryPredicates_Orientation

// @f4 0x141f15880  Havok/common/base/math/largeint/hkInt128Vector4.inl:174
namespace ns_hkInt128Vector4_setMul_3_hkSimdInt {
struct hkInt64Vector4;
struct hkInt128Vector4;

struct hkInt64Vector4
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

struct hkInt128Vector4
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    unsigned char m20; // +0x20
    void setMul(void* apArg2, hkInt64Vector4* apArg3);
};

void hkSimdInt_128_setMul(void*, void*, void*);

void hkInt128Vector4::setMul(void* sA, hkInt64Vector4* vB)
{
    hkSimdInt_128_setMul(this, sA, vB->m0);
    hkSimdInt_128_setMul(&m10, sA, vB->m8);
    hkSimdInt_128_setMul(&m20, sA, vB->m10);
}
}   // namespace ns_hkInt128Vector4_setMul_3_hkSimdInt

// @f4 0x141f16430  Havok/common/base/math/largeint/hkInt128Vector4.inl:182
namespace ns_hkInt128Vector4_setSub_3 {
struct hkInt128Vector4;
struct Object2;
struct Object3;

struct hkInt128Vector4
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    unsigned char m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    unsigned char m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    unsigned char m20; // +0x20
};

void hkSimdInt_128_setSub(void*, void*, void*);

void hkInt128Vector4_setSub_3(Object3* apArg1, Object2* vA, hkInt128Vector4* vB)
{
    hkSimdInt_128_setSub(apArg1, vA, vB);
    hkSimdInt_128_setSub(&apArg1->m10, &vA->m10, &vB->m10);
    hkSimdInt_128_setSub(&apArg1->m20, &vA->m20, &vB->m20);
}
}   // namespace ns_hkInt128Vector4_setSub_3

// @f4 0x141f16480  Havok/common/base/math/largeint/sse/hksseint64vector4.inl:578
// The low 32 bits of each 64-bit lane.
static inline __m128i lowHalves(__m128i v)
{
    return _mm_srli_epi64(_mm_slli_epi64(v, 32), 32);
}

// Full 128-bit products of the unsigned 64-bit lanes 1 and 3 of origA and origB: lane 3 goes to zw, lane 1 to xy,
// each as (high, low).
// hkInt64Vector4::setUnsignedMul_128<2> (PC_PDB_2019): hkInt64Vector4 is only declared in the shared header, so the
// vectors are taken as their hkQuadUlong storage.
void hkInt64Vector4_setUnsignedMul_128_2(hkQuadUlong* result, const hkQuadUlong& origA, const hkQuadUlong& origB)
{
    const __m128i a = _mm_castpd_si128(_mm_unpackhi_pd(_mm_castsi128_pd(origA.zw), _mm_castsi128_pd(origA.xy)));
    const __m128i b = _mm_castpd_si128(_mm_unpackhi_pd(_mm_castsi128_pd(origB.zw), _mm_castsi128_pd(origB.xy)));

    const __m128i ll = _mm_mul_epu32(b, a);
    const __m128i aHi = _mm_srli_epi64(a, 32);
    const __m128i bHi = _mm_srli_epi64(b, 32);
    const __m128i hh = _mm_mul_epu32(bHi, aHi);
    const __m128i hl = _mm_mul_epu32(aHi, b);
    const __m128i lh = _mm_mul_epu32(bHi, a);

    const __m128i mid = _mm_add_epi64(_mm_add_epi64(lowHalves(lh), lowHalves(hl)), _mm_srli_epi64(ll, 32));
    const __m128i high = _mm_add_epi64(_mm_add_epi64(_mm_add_epi64(hh, _mm_srli_epi64(hl, 32)), _mm_srli_epi64(lh, 32)),
                                       _mm_srli_epi64(mid, 32));
    const __m128i low = _mm_or_si128(lowHalves(ll), _mm_slli_epi64(mid, 32));

    result->xy = _mm_castps_si128(_mm_shuffle_ps(_mm_castsi128_ps(high), _mm_castsi128_ps(low), 0xee));
    result->zw = _mm_castps_si128(_mm_shuffle_ps(_mm_castsi128_ps(high), _mm_castsi128_ps(low), 0x44));
}

// @f4 0x141f16620  Havok/common/base/math/largeint/hkInt128Vector4.inl:190
namespace ns_hkInt128Vector4_subMul_3 {
extern void hkSimdInt_128_setMul(uint64_t, uint64_t, uint64_t);
extern void hkSimdInt_128_setSub(uint64_t, uint64_t, uint64_t);

void hkInt128Vector4_subMul_3(int64_t self,uint64_t sA,uint64_t *vB)
{
  uint8_t ab [16];
  uint8_t buffer38 [16];
  uint8_t buffer28 [32];

  hkSimdInt_128_setMul((uint64_t)(ab), (uint64_t)(sA), (uint64_t)(*vB));
  hkSimdInt_128_setMul((uint64_t)(buffer38), (uint64_t)(sA), (uint64_t)(vB[1]));
  hkSimdInt_128_setMul((uint64_t)(buffer28), (uint64_t)(sA), (uint64_t)(vB[2]));
  hkSimdInt_128_setSub((uint64_t)(self), (uint64_t)(self), (uint64_t)(ab));
  hkSimdInt_128_setSub((uint64_t)(self + 0x10), (uint64_t)(self + 0x10), (uint64_t)(buffer38));
  hkSimdInt_128_setSub((uint64_t)(self + 0x20), (uint64_t)(self + 0x20), (uint64_t)(buffer28));
  return;
}
}   // namespace ns_hkInt128Vector4_subMul_3

// @f4 0x141f166e0  Havok/geometry/collide/datastructures/planar/predicates/hkcdPlanarGeometryPredicates.inl:392
namespace ns_hkcdPlanarGeometryPredicates_OrientationCacheBase_12_ctor {
class Allocator;

struct Scratch
{
    __m128i* data;
    int count;
    union {
        uint32_t initFlags;
        int flags;
    };
    __m128i unk10;
    void* unk20;
};

extern __m128i xmm_03204b2f04f9ffb70127409f0466f45d;
extern __m128i xmm_ffffffffffffffffffffffffffffffff;
extern Allocator hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

Scratch* hkcdPlanarGeometryPredicates_OrientationCacheBase_12_ctor(Scratch* scratch)
{
    uint32_t local;
    __m128i initialValue = xmm_03204b2f04f9ffb70127409f0466f45d;
    scratch->initFlags = 0x80000000;
    (&scratch->data)[0] = 0;
    scratch->count = 0;
    scratch->unk20 = 0;
    __m128i pattern = xmm_ffffffffffffffffffffffffffffffff;
    scratch->unk10 = initialValue;

    int masked = scratch->flags & 0x3fffffff;
    if (masked < 0x1000)
    {
        int doubled = masked + masked;
        int capacity = doubled > 0x1000 ? doubled : 0x1000;
        hkArrayUtil_reserve((HashSlot*)&local, &hkContainerHeapAllocator_s_alloc, (HashTable*)scratch, capacity, 16);
    }

    int index = scratch->count;
    int remaining = 0x1000 - index;
    __m128i* p = scratch->data + index;
    int64_t n = remaining;
    if (remaining > 0)
    {
        do
        {
            if (p)
                *p = pattern;
            ++p;
            --n;
        } while (n != 0);
    }
    scratch->count = 0x1000;
    return scratch;
}
}   // namespace ns_hkcdPlanarGeometryPredicates_OrientationCacheBase_12_ctor

// @f4 0x141f167c0  Havok/common/base/container/array/hkarray.inl:540
namespace ns_hkArray_ctor_hkHandle_uint_268435455_hkcdPlanarGeometryPrimitives_PlaneIdDiscriminant_hkContainerHeapAllocator_int {
// The heap every buffer's block comes from.
class Allocator;

extern Allocator hkContainerHeapAllocator_s_alloc;

// The heap's interface as this function uses it: a virtual buffer request that
// takes the wanted byte count and writes back the byte count it handed out.
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* bufAlloc(int& byteCount);
};

// A block of 32-bit items with its item count and its capacity, whose top bit
// says the block is not the array's to free.
struct ItemArray {
    enum { kNotOwned = 0x80000000 };

    // Requests room for count items; count comes back as the room really given.
    static uint32_t* Allocate(hkMemoryAllocator& heap, int& count)
    {
        int byteCount = count * static_cast<int>(sizeof(uint32_t));
        uint32_t* block = static_cast<uint32_t*>(heap.bufAlloc(byteCount));
        count = byteCount / static_cast<int>(sizeof(uint32_t));
        return block;
    }

    uint32_t* data;
    int size;
    int capacityAndFlags;
};

// Builds an array of count items in a block from the heap and returns it.
ItemArray* hkArray_ctor_hkcdPlanarGeometryPrimitives(ItemArray* array, int n)
{
    array->data = 0;
    array->size = 0;
    array->capacityAndFlags = static_cast<int>(ItemArray::kNotOwned);
    int size = n;
    uint32_t* block = n != 0
        ? ItemArray::Allocate(*reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc), n)
        : 0;
    array->size = size;
    array->data = block;
    array->capacityAndFlags = n != 0 ? n : static_cast<int>(ItemArray::kNotOwned);
    return array;
}
}   // namespace ns_hkArray_ctor_hkHandle_uint_268435455_hkcdPlanarGeometryPrimitives_PlaneIdDiscriminant_hkContainerHeapAllocator_int

// @f4 0x141f16a60  Havok/common/base/container/localarray/hklocalbuffer.h:69
namespace ns_hkLocalBuffer_ctor_hkcdPlanarGeometryPolygonCollection {
// src: PC_PDB_2019 0x141f16a60
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
class hkLifoAllocator {
public:
  char pad[0x10];
  int m_slabSize;
  char* m_cur;
  char* m_end;
  void* callSlab(int size) { return allocateFromNewSlab(size); }
protected:
  void* allocateFromNewSlab(int size);
};
struct hkLocalBuffer { void* m_data; int m_size; };
hkLocalBuffer* hkLocalBuffer_ctor_hkcdPlanarGeometryPolygonCollection(hkLocalBuffer* self, int capacity, const char* what)
{
  hkLifoAllocator* a = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
  int sz = (capacity * 4 + 0x7f) & 0xffffff80;
  char* cur = a->m_cur;
  char* next = cur + sz;
  void* p;
  if (sz > a->m_slabSize || next > a->m_end)
    p = a->callSlab(sz);
  else {
    a->m_cur = next;
    p = cur;
  }
  self->m_data = p;
  self->m_size = capacity;
  return self;
}
}   // namespace ns_hkLocalBuffer_ctor_hkcdPlanarGeometryPolygonCollection

// @f4 0x141f16ac0  Havok/common/base/container/localarray/hklocalbuffer.h:69
namespace ns_hkLocalBuffer_ctor_hkcdPlanarGeometryPrimitives {
// src: PC_PDB_2019 0x141f16ac0
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
class hkLifoAllocator {
public:
  char pad[0x10];
  int m_slabSize;
  char* m_cur;
  char* m_end;
  void* callSlab(int size) { return allocateFromNewSlab(size); }
protected:
  void* allocateFromNewSlab(int size);
};
struct hkLocalBuffer { void* m_data; int m_size; };
hkLocalBuffer* hkLocalBuffer_ctor_hkcdPlanarGeometryPrimitives(hkLocalBuffer* self, int capacity, const char* what)
{
  hkLifoAllocator* a = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
  int sz = (capacity * 4 + 0x7f) & 0xffffff80;
  char* cur = a->m_cur;
  char* next = cur + sz;
  void* p;
  if (sz > a->m_slabSize || next > a->m_end)
    p = a->callSlab(sz);
  else {
    a->m_cur = next;
    p = cur;
  }
  self->m_data = p;
  self->m_size = capacity;
  return self;
}
}   // namespace ns_hkLocalBuffer_ctor_hkcdPlanarGeometryPrimitives

// @f4 0x141f16b20  Havok/common/base/container/localarray/hklocalbuffer.h:69
namespace ns_hkLocalBuffer_hkcdPlanarGeometryPredicates_Orientation_ctor {
// src: PC_PDB_2019 0x141f16b20
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
class hkLifoAllocator {
public:
  char pad[0x10];
  int m_slabSize;
  char* m_cur;
  char* m_end;
  void* callSlab(int size) { return allocateFromNewSlab(size); }
protected:
  void* allocateFromNewSlab(int size);
};
struct hkLocalBuffer { void* m_data; int m_size; };
hkLocalBuffer* hkLocalBuffer_hkcdPlanarGeometryPredicates_Orientation_ctor(hkLocalBuffer* self, int capacity, const char* what)
{
  hkLifoAllocator* a = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
  int sz = (capacity * 4 + 0x7f) & 0xffffff80;
  char* cur = a->m_cur;
  char* next = cur + sz;
  void* p;
  if (sz > a->m_slabSize || next > a->m_end)
    p = a->callSlab(sz);
  else {
    a->m_cur = next;
    p = cur;
  }
  self->m_data = p;
  self->m_size = capacity;
  return self;
}
}   // namespace ns_hkLocalBuffer_hkcdPlanarGeometryPredicates_Orientation_ctor

// @f4 0x141f16ef0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_VertexIdDiscriminant {
// The heap every buffer's block comes from: an object with a virtual free entry.
class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// Frees the buffer's block and marks the buffer empty.
void hkArray_dtor_hkcdPlanarGeometryPolygonCollection(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_dtor_VertexIdDiscriminant

// @f4 0x141f16f50  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkFindUniquePositionsUtil_Entry_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141f16f50)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkFindUniquePositionsUtil_Entry_hkContainerHeapAllocator_dtor

// @f4 0x141f16fb0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkIntVector_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141f16fb0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkIntVector_hkContainerHeapAllocator_dtor

// @f4 0x141f17010  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkVector4d_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141f17010)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkVector4d_hkContainerHeapAllocator_dtor

// @f4 0x141f17070  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hkcdPlanarGeometryPredicates {
// src: PC_PDB_2019 0x140060630 (twin 0x141f17070)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_hkcdPlanarGeometryPredicates

// @f4 0x141f17120  Havok/common/base/container/array/hkarray.h:389
namespace ns_hkInplaceArray_dtor_VertexIdDiscriminant {
// src: PC_PDB_2019 0x140060630 (twin 0x141f17120)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkInplaceArray_dtor_VertexIdDiscriminant

// @f4 0x141f17180  Havok/common/base/container/array/hkarray.h:389
namespace ns_hkInplaceArray_dtor_268435455_hkcdPlanarGeometryPrimitives {
// src: PC_PDB_2019 0x140060630 (twin 0x141f17180)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkInplaceArray_dtor_268435455_hkcdPlanarGeometryPrimitives

// @f4 0x141f171e0  Havok/common/base/container/array/hkarray.h:389
namespace ns_hkInplaceArray_dtor_hkcdPlanarGeometryPredicates {
// src: PC_PDB_2019 0x140060630 (twin 0x141f171e0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
};


template struct hkArray<Elem>;
}   // namespace ns_hkInplaceArray_dtor_hkcdPlanarGeometryPredicates

// @f4 0x141f17240  Havok/common/base/container/localarray/hklocalbuffer.h:76
namespace ns_hkLocalBuffer_dtor_hkcdPlanarGeometryPolygonCollection {
extern DWORD hkMemoryRouter_s_memoryRouter;

class hkLifoAllocator
{
public:
    class Implementation;
    Implementation* m_impl;
    void* m_slabAllocator;
    int m_slabSize;
    char* m_cur;
    char* m_end;
    char* m_firstNonLifoEnd;

protected:
    void slowBlockFree(void* p, int numBytes);

public:
    void blockFree(void* p, int numBytes)
    {
        int alignedSize = (numBytes + 15) & ~15;
        if (numBytes <= m_slabSize &&
            static_cast<char*>(p) + alignedSize == m_cur &&
            m_firstNonLifoEnd != p)
            m_cur = static_cast<char*>(p);
        else
            slowBlockFree(p, alignedSize);
    }
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    ~hkLocalBuffer();
};

namespace hkcdPlanarGeometryPolygonCollection
{
    struct VertexIdDiscriminant
    {
    };
}

template <typename T, unsigned int N, typename D>
struct hkHandle
{
    unsigned int m_id;
};

// src: PC_PDB_2019 0x141f17240
template <>
hkLocalBuffer<hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant> >::~hkLocalBuffer()
{
    int numBytes = (m_size * static_cast<int>(sizeof(hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant>)) + 127) & ~127;
    hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant>* p = m_data;
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator->blockFree(p, numBytes);
}
}   // namespace ns_hkLocalBuffer_dtor_hkcdPlanarGeometryPolygonCollection

// @f4 0x141f172b0  Havok/common/base/container/localarray/hklocalbuffer.h:76
namespace ns_hkLocalBuffer_dtor_hkcdPlanarGeometryPrimitives {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter TLS slot
template <typename T>
inline void hkDeallocateStack(T* p, int n) {
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * static_cast<int>(sizeof(T)) + 127) & ~127);
}
template <class T>
class hkLocalBuffer : public hkFixedArray<T> {
public:
    ~hkLocalBuffer();
};
namespace hkcdPlanarGeometryPrimitives { struct PlaneIdDiscriminant {}; }
template <class T, T INVALID, class D> struct hkHandle { T m_value; };
typedef hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;

// src: PC_PDB_2019 0x141f172b0
template <>
hkLocalBuffer<PlaneId>::~hkLocalBuffer() {
    hkDeallocateStack(this->m_data, this->m_size);
}
}   // namespace ns_hkLocalBuffer_dtor_hkcdPlanarGeometryPrimitives

// @f4 0x141f17320  Havok/common/base/container/localarray/hklocalbuffer.h:76
namespace ns_hkLocalBuffer_hkcdPlanarGeometryPredicates_Orientation_dtor {
extern "C" __declspec(dllimport) void* TlsGetValue(uint32_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;


class hkLifoAllocator {
public:
    void* m_field00;
    void* m_field08;
    int m_slabLimit;
    char* m_top;
    void* m_field20;
    char* m_bottom;

protected:
    template <class T> friend class hkLocalBuffer;
    void slowBlockFree(void* block, int size);
};


template <class T>
class hkLocalBuffer : public hkFixedArray<T> {
public:
    ~hkLocalBuffer();
};

// src: PC_PDB_2019 0x141f17320
template <>
hkLocalBuffer<hkcdPlanarGeometryPredicates::Orientation>::~hkLocalBuffer()
{
    int count = this->m_size;
    char* data = (char*)this->m_data;
    int bytes = (count * 4 + 127) & ~127;
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int alignedBytes = (bytes + 15) & ~15;
    if (bytes <= allocator->m_slabLimit && data + alignedBytes == allocator->m_top && allocator->m_bottom != data) {
        allocator->m_top = data;
    } else {
        allocator->slowBlockFree(data, alignedBytes);
    }
}
}   // namespace ns_hkLocalBuffer_hkcdPlanarGeometryPredicates_Orientation_dtor

// @f4 0x141f17390  Havok/common/base/container/pointermap/hkpointermap.h:123
namespace ns_hkPointerMap_unsigned_int_int_hkContainerHeapAllocator_dtor {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_unsigned_int_int_hkContainerHeapAllocator_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}
}   // namespace ns_hkPointerMap_unsigned_int_int_hkContainerHeapAllocator_dtor

// @f4 0x141f173c0  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkcdPlanarGeometry_VertexStorage_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hkcdPlanarGeometry_VertexStorage_dtor

// @f4 0x141f17420  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkcdPlanarGeometryPlanesCollection_dtor {


template <class T>
class hkRefPtr {
public:
    ~hkRefPtr();
    T* m_pntr;
};

class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject {};

// src: PC_PDB_2019 0x141f17420
template <>
hkRefPtr<hkcdPlanarGeometryPlanesCollection>::~hkRefPtr() {
    if (m_pntr)
        m_pntr->removeReference();
    m_pntr = 0;
}
}   // namespace ns_hkRefPtr_hkcdPlanarGeometryPlanesCollection_dtor

// @f4 0x141f17480  Havok/geometry/collide/datastructures/planar/geometry/hkcdPlanarGeometry.h:38
namespace ns_hkcdPlanarGeometry_VertexStorage_dtor {
struct VertexStorage;
struct hkMemoryAllocator;

struct VertexStorage
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m_data; // +0x10
    int m_size; // +0x18
    int m_capacityAndFlags; // +0x1c
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void*, int);
};

extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkcdPlanarGeometry_VertexStorage_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];

void* hkcdPlanarGeometry_VertexStorage_dtor(VertexStorage* apArg1)
{
    apArg1->m0 = hkcdPlanarGeometry_VertexStorage_vftable;
    int value = (&apArg1->m_capacityAndFlags)[0];
    apArg1->m_size = 0;
    if (value >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m_data, (value & 0x3fffffff) * 0x20);
    }
    apArg1->m_data = 0;
    apArg1->m_capacityAndFlags = 0x80000000;
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkcdPlanarGeometry_VertexStorage_dtor

// @f4 0x141f174f0
namespace ns_hkFindUniquePositionsUtil_dtor {
struct hkFindUniquePositionsUtil;
struct hkMemoryAllocator;

class hkVector4f;
struct hkFindUniquePositionsUtil
{
    hkVector4f* m_positions_m_data; // +0x0
    int m_positions_m_size; // +0x8
    int m_positions_m_capacityAndFlags; // +0xc
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    void* m_entries_m_data; // +0x20
    int m_entries_m_size; // +0x28
    int m_entries_m_capacityAndFlags; // +0x2c
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void*, int);
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkFindUniquePositionsUtil_dtor(hkFindUniquePositionsUtil* apArg1)
{
    int value = apArg1->m_entries_m_capacityAndFlags;
    apArg1->m_entries_m_size = 0;
    if (value >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m_entries_m_data, (value & 0x3fffffff) * 8);
    }
    apArg1->m_entries_m_data = 0;
    apArg1->m_entries_m_capacityAndFlags = 0x80000000;
    hkMapBase_clearAndDeallocate_uint64(&apArg1->m10, &hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(&apArg1->m10);
    int value5 = apArg1->m_positions_m_capacityAndFlags;
    apArg1->m_positions_m_size = 0;
    if (value5 >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m_positions_m_data, (value5 & 0x3fffffff) * 0x10);
    }
    apArg1->m_positions_m_data = 0;
    apArg1->m_positions_m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkFindUniquePositionsUtil_dtor

// @f4 0x141f175a0  Havok/geometry/collide/datastructures/planar/predicates/hkcdPlanarGeometryPredicates.h:65
namespace ns_hkcdPlanarGeometryPredicates_OrientationCacheBase_12_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkcdPlanarGeometryPredicates_OrientationCacheBase_12_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x30));
  return;
}
}   // namespace ns_hkcdPlanarGeometryPredicates_OrientationCacheBase_12_operator_new

// @f4 0x141f175d0  Havok/geometry/collide/datastructures/planar/geometry/hkcdPlanarGeometry.h:35
namespace ns_hkcdPlanarGeometry_VertexStorage_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkcdPlanarGeometry_VertexStorage_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkcdPlanarGeometry_VertexStorage_operator_new

// @f4 0x141f17600  Havok/geometry/collide/datastructures/planar/geometry/hkcdPlanarGeometry.h:35
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkcdPlanarGeometry_VertexStorage_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141f17650  Havok/geometry/collide/datastructures/planar/geometry/hkcdPlanarGeometry.h:22
namespace ns_hkcdPlanarGeometry_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkcdPlanarGeometry_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkcdPlanarGeometry_operator_delete

// @f4 0x141f176e0  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hkcdPlanarGeometry_VertexStorage_operator_assign {
// src: PC_PDB_2019 0x141f176e0


namespace hkcdPlanarGeometry
{
    // The planar geometry's vertex storage; only the base reference handling is used here.
    struct VertexStorage : public hkReferencedObject
    {
    };
}

// A counted pointer to a Havok object.
template <typename T>
class hkRefPtr
{
public:
    void operator=(T* e);

    T* m_pntr;
};

template <typename T>
void hkRefPtr<T>::operator=(T* e)
{
    if (e != 0)
        e->addReference();
    if (m_pntr != 0)
        m_pntr->removeReference();
    m_pntr = e;
}

template class hkRefPtr<hkcdPlanarGeometry::VertexStorage>;
}   // namespace ns_hkRefPtr_hkcdPlanarGeometry_VertexStorage_operator_assign

// @f4 0x141f17770  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hkcdPlanarGeometryPlanesCollection_operator_assign {

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141f17770
template <>
void hkRefPtr<Obj>::operator=(Obj* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkcdPlanarGeometryPlanesCollection_operator_assign

// @f4 0x141f17990
namespace ns_hkcdPlanarGeometry_VertexStorage_scalar_deleting_dtor {
struct VertexStorage;
struct hkMemoryAllocator;
struct Object3;
struct Object4;

struct VertexStorage
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void*, int);
};

struct Object3
{
    uint8_t pad0[0x58];
    Object4* m58; // +0x58
};

struct Object4
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkcdPlanarGeometry_VertexStorage_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

void* hkcdPlanarGeometry_VertexStorage_scalar_deleting_dtor(VertexStorage* apArg1, int apArg2)
{
    apArg1->m0 = hkcdPlanarGeometry_VertexStorage_vftable;
    int value = (&apArg1->m1c)[0];
    apArg1->m18 = 0;
    if (value >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m10, (value & 0x3fffffff) * 0x20);
    }
    apArg1->m10 = 0;
    apArg1->m1c = 0x80000000;
    apArg1->m0 = hkBaseObject_vftable;
    if ((apArg2 & 1) != 0)
    {
        int value3 = 0x20;
        if (apArg1->ma != 0xffff)
        {
            value3 = apArg1->ma;
        }
        Object3* result2 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result2->m58->blockFree(apArg1, value3);
    }
    return apArg1;
}
}   // namespace ns_hkcdPlanarGeometry_VertexStorage_scalar_deleting_dtor

// @f4 0x141f17a40
namespace ns_hkcdPlanarGeometry_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkcdPlanarGeometry_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkcdPlanarGeometry_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkcdPlanarGeometry_scalar_deleting_dtor

// @f4 0x141f17aa0  Havok/common/base/container/array/hkarray.inl:406
namespace ns_hkArrayBase_hkVector4d_append {



class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    template<typename T>
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }
};



template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // src: PC_PDB_2019 0x141f17aa0
    void _append(hkMemoryAllocator& alloc, const T* a, int numtoinsert)
    {
        const int newsize = m_size + numtoinsert;
        if (newsize > getCapacity())
        {
            _reserve(alloc, newsize);
        }
        hkArrayUtil::copy<T>(m_data + m_size, a, numtoinsert);
        m_size = newsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkVector4d>::_append(hkMemoryAllocator& alloc, const hkVector4d* a, int numtoinsert);
}   // namespace ns_hkArrayBase_hkVector4d_append

// @f4 0x141f17b50  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_VertexIdDiscriminant {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141f17b50)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint32_t f;
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_clearAndDeallocate_VertexIdDiscriminant

// @f4 0x141f17bb0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkFindUniquePositionsUtil_Entry_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

void hkArrayBase_hkFindUniquePositionsUtil_Entry_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        alloc->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkFindUniquePositionsUtil_Entry_clearAndDeallocate

// @f4 0x141f17c10  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkIntVector_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141f17c10)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hkIntVector_clearAndDeallocate

// @f4 0x141f17c70  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkVector4d_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141f17c70)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hkVector4d_clearAndDeallocate

// @f4 0x141f17cd0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkcdPlanarGeometryPredicates_Orientation_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141f17cd0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint32_t f;
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hkcdPlanarGeometryPredicates_Orientation_clearAndDeallocate

// @f4 0x141f17d30  Havok/common/base/container/array/hkarray.inl:351
namespace ns_hkArrayBase_expandBy_hkcdPlanarGeometryPrimitives {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Appends n uninitialized elements and returns the first (POD).
    // src: PC_PDB_2019 0x141f17d30
    T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

namespace hkcdPlanarGeometryPrimitives
{
    struct PlaneIdDiscriminant;
}

typedef hkHandle<unsigned int, 0x0FFFFFFF, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;

template PlaneId* hkArrayBase<PlaneId>::_expandBy(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_expandBy_hkcdPlanarGeometryPrimitives

// @f4 0x141f17da0  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkVector4d_expandOne {
struct LocalEntryArray;

struct hkVector4d
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct EntryArray
{
    hkVector4d* data;
    int32_t size;
    uint32_t flags;
};
void hkArrayUtil_reserveMore(void*, LocalEntryArray*, uint32_t);

hkVector4d* hkArrayBase_hkVector4d_expandOne(EntryArray* array, void* alloc)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, reinterpret_cast<LocalEntryArray*>(array), 0x20);

    return array->data + array->size++;
}
}   // namespace ns_hkArrayBase_hkVector4d_expandOne

// @f4 0x141f17df0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkcdPlanarGeometryPrimitives_Plane_pushBack {



namespace hkcdPlanarGeometryPrimitives
{
    __declspec(align(16)) struct Plane
    {
        unsigned char m_data[64];
    };
}

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
public:
    void _pushBack(hkMemoryAllocator& alloc, const Element& t);
};

// src: PC_PDB_2019 0x141f17df0
template <>
void hkArrayBase<hkcdPlanarGeometryPrimitives::Plane>::_pushBack(hkMemoryAllocator& alloc, const hkcdPlanarGeometryPrimitives::Plane& t)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(hkcdPlanarGeometryPrimitives::Plane));
    }
    new (m_data + m_size) hkcdPlanarGeometryPrimitives::Plane(t);
    ++m_size;
}
}   // namespace ns_hkArrayBase_hkcdPlanarGeometryPrimitives_Plane_pushBack

// @f4 0x141f17e60  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_reserve_VertexIdDiscriminant {
struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_reserve_VertexIdDiscriminant(HashTable* table, HashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve(slot, alloc, table, n, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_reserve_VertexIdDiscriminant

// @f4 0x141f17eb0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkIntVector_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141f17eb0
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkIntVector_reserve

// @f4 0x141f17f00  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkVector4d_reserve {
struct HashSlot;
struct HashTable;

struct LocalHashSlot
{
    uint32_t value;
};

struct LocalHashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

LocalHashSlot* hkArrayBase_hkVector4d_reserve(LocalHashTable* table, LocalHashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve((HashSlot*)slot, alloc, (HashTable*)table, n, 0x20);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkVector4d_reserve

// @f4 0x141f17f50  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkcdPlanarGeometryPredicates_Orientation_reserve {
struct HashSlot;
struct HashTable;

struct LocalHashSlot
{
    uint32_t value;
};

struct LocalHashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

LocalHashSlot* hkArrayBase_hkcdPlanarGeometryPredicates_Orientation_reserve(LocalHashTable* table, LocalHashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve((HashSlot*)slot, alloc, (HashTable*)table, n, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkcdPlanarGeometryPredicates_Orientation_reserve

// @f4 0x141f17fb0  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_setSize_VertexIdDiscriminant {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[4];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141f17fb0
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_setSize_VertexIdDiscriminant

// @f4 0x141f18010  Havok/common/base/container/array/hkarray.inl:319
namespace ns_hkArrayBase_hkIntVector_setSize_hkcdPlanarGeometry {



class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copy-constructs n elements from tcopy (the non-POD path).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Resizes to n elements, filling new ones with a copy of fill.
    // src: PC_PDB_2019 0x141f18010
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        const int numToAdd = n - m_size;
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, numToAdd, fill);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};



template void hkArrayBase<hkIntVector>::_setSize(hkMemoryAllocator& alloc, int n, hkIntVector const& fill);
}   // namespace ns_hkArrayBase_hkIntVector_setSize_hkcdPlanarGeometry

// @f4 0x141f180a0  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkVector4d_setSize {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[32];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141f180a0
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_hkVector4d_setSize

// @f4 0x141f18100  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkcdPlanarGeometryPredicates_Orientation_setSize {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[4];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141f18100
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_hkcdPlanarGeometryPredicates_Orientation_setSize

// @f4 0x141f18160  Havok/common/base/math/vector/hkVector4d.inl:673
// src: PC_PDB_2019 0x141f18160
void _setTransformedPos(hkVector4d& out, const hkTransformd& t, const hkVector4d& v)
{
    out._setTransformedPos(t,v);
}

// @f4 0x141f18240  Havok/common/base/math/largeint/hksimdint.inl:192
namespace ns_hkSimdInt_256_addMul {
extern void hkSimdInt_256_setAdd(uint64_t, uint64_t, uint64_t);
extern void hkSimdInt_256_setMul_hkcdPlanarGeometry(uint64_t);

void hkSimdInt_256_addMul(uint64_t self)
{
  uint8_t tmp [32];

  hkSimdInt_256_setMul_hkcdPlanarGeometry((uint64_t)(tmp));
  hkSimdInt_256_setAdd((uint64_t)(self), (uint64_t)(self), (uint64_t)(tmp));
  return;
}
}   // namespace ns_hkSimdInt_256_addMul

// @f4 0x141f18270  Havok/geometry/collide/datastructures/planar/memory/hkcdPlanarGeometryPlanesCollection.inl:59
namespace ns_hkcdPlanarGeometryPlanesCollection_addPlane {
class hkMemoryAllocator { public: virtual void Slot0(); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator singleton

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
};


template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void pushBack(const T& t)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
        T* p = m_data + m_size;
        if (p) *p = t;
        m_size++;
    }
};


namespace hkcdPlanarGeometryPrimitives
{
    struct PlaneIdDiscriminant;
    __declspec(align(16)) struct Plane
    {
        __declspec(align(16)) __int64 m_iEqn[4];
        __declspec(align(16)) double m_dEqn[4];
    };
}

class hkcdPlanarGeometryPlanesCollection
{
public:
    hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>
        addPlane(const hkcdPlanarGeometryPrimitives::Plane& plane);

    char pad[0x20];
    hkArray<hkcdPlanarGeometryPrimitives::Plane> m_planes;
};

// src: PC_PDB_2019 0x141f18270
hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>
hkcdPlanarGeometryPlanesCollection::addPlane(const hkcdPlanarGeometryPrimitives::Plane& plane)
{
    hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> id;
    id.m_value = (unsigned int)m_planes.m_size;
    m_planes.pushBack(plane);
    return id;
}
}   // namespace ns_hkcdPlanarGeometryPlanesCollection_addPlane

// @f4 0x141f18530  Havok/geometry/collide/datastructures/planar/predicates/hkcdPlanarGeometryPredicates.inl:101
namespace ns_hkcdPlanarGeometryPredicates_approximateIntersection {
template <int N> class hkSimdInt;

template <>
class hkSimdInt<256>
{
public:
    static int computeDiv32(const hkSimdInt<256>& num, const hkSimdInt<256>& den);

    __m128i m_hi;
    __m128i m_lo;
};


struct hkcdPlanarGeometryPrimitives
{
    struct Plane
    {
        __m128i m_quad;
    };
};

class hkcdPlanarGeometryPredicates
{
public:
    static void approximateIntersection(const hkcdPlanarGeometryPrimitives::Plane (&planes)[3], hkIntVector& intersectionOut);
    static void computeIntersectionDeterminants(const hkcdPlanarGeometryPrimitives::Plane (&planes)[3],
        hkSimdInt<256>* detX, hkSimdInt<256>* detY, hkSimdInt<256>* detZ, hkSimdInt<256>* detW);
};

// src: PC_PDB_2019 0x141f18530
void hkcdPlanarGeometryPredicates::approximateIntersection(const hkcdPlanarGeometryPrimitives::Plane (&planes)[3], hkIntVector& intersectionOut)
{
    hkSimdInt<256> detX, detW, detZ, detY;
    computeIntersectionDeterminants(planes, &detX, &detY, &detZ, &detW);
    const int z = hkSimdInt<256>::computeDiv32(detZ, detW);
    const int x = hkSimdInt<256>::computeDiv32(detX, detW);
    const int y = hkSimdInt<256>::computeDiv32(detY, detW);
    intersectionOut.m_quad = _mm_set_epi32(z, z, y, x);
}
}   // namespace ns_hkcdPlanarGeometryPredicates_approximateIntersection

// @f4 0x141f18890  Havok/geometry/collide/datastructures/planar/predicates/hkcdPlanarGeometryPredicates.inl:245
namespace ns_hkcdPlanarGeometryPredicates_approximateOrientation {
// src: PC_PDB_2019 0x141f18890

extern "C" const __m128d g_vectordConstants_3_xy_m128d_f64_0;

class __declspec(align(32)) hkSimdDouble64 {
public:
    __m128d m_real;
    inline hkSimdDouble64() {}
    inline hkSimdDouble64(__m128d x) : m_real(x) {}
};

struct __declspec(align(32)) hkQuadDouble64 {
    __m128d m_quad[2];
};

class __declspec(align(32)) hkVector4d {
public:
    hkQuadDouble64 m_quad;
};

namespace hkcdPlanarGeometryPrimitives {
    typedef struct {
        char m_iEqn[32];
        hkVector4d m_dEqn;
    } Plane;
}

typedef struct {
    enum Orientation {
        ORIENTATION_ON_PLANE = 0,
        ORIENTATION_FRONT = 1,
        ORIENTATION_BACK = 2
    };

    static Orientation approximateOrientation(hkVector4d const& p, hkcdPlanarGeometryPrimitives::Plane const& plane);
} hkcdPlanarGeometryPredicates;

hkcdPlanarGeometryPredicates::Orientation hkcdPlanarGeometryPredicates::approximateOrientation(
    hkVector4d const& p,
    hkcdPlanarGeometryPrimitives::Plane const& plane)
{
    hkQuadDouble64 q;
    q.m_quad[0] = p.m_quad.m_quad[0];
    q.m_quad[1] = _mm_move_sd(g_vectordConstants_3_xy_m128d_f64_0, p.m_quad.m_quad[1]);
    __m128d r1 = _mm_mul_pd(plane.m_dEqn.m_quad.m_quad[1], q.m_quad[1]);
    __m128d r0 = _mm_mul_pd(plane.m_dEqn.m_quad.m_quad[0], q.m_quad[0]);
    __m128d sum = _mm_add_pd(r1, r0);
    hkSimdDouble64 d = _mm_add_pd(_mm_shuffle_pd(sum, sum, 1), sum);
    __m128d zero = _mm_setzero_pd();
    if (_mm_ucomilt_sd(d.m_real, zero)) return ORIENTATION_BACK;
    if (_mm_ucomineq_sd(d.m_real, zero)) return ORIENTATION_FRONT;
    return ORIENTATION_ON_PLANE;
}
}   // namespace ns_hkcdPlanarGeometryPredicates_approximateOrientation

// @f4 0x141f19900  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_VertexIdDiscriminant {
// src: PC_PDB_2019 0x140060630 (twin 0x141f19900)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_VertexIdDiscriminant

// @f4 0x141f19960  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkFindUniquePositionsUtil {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// Heap allocator instance used by hkContainerHeapAllocator.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkFindUniquePositionsUtil {
    struct Entry {
        int m_positionIndex;
        int m_nextEntryIndex;
    };
};

template <class T> class hkArrayBase {
public:
    T* m_data;              // +0x00
    int m_size;             // +0x08
    int m_capacityAndFlags; // +0x0C
};

struct hkContainerHeapAllocator {};

template <class T, class Allocator> class hkArray : public hkArrayBase<T> {
public:
    void clearAndDeallocate();
};

// Empties the array and frees its buffer unless the storage is not owned.
template <>
void hkArray<hkFindUniquePositionsUtil::Entry, hkContainerHeapAllocator>::clearAndDeallocate()
// src: PC_PDB_2019 0x141f19960
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(hkFindUniquePositionsUtil::Entry)));
    }
    m_data = 0;
    m_capacityAndFlags = static_cast<int>(0x80000000);
}
}   // namespace ns_hkArray_clearAndDeallocate_hkFindUniquePositionsUtil

// @f4 0x141f199c0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkIntVector_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x141f199c0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkIntVector_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141f19a20  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkVector4d_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x141f19a20)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkVector4d_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141f19a80  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkcdPlanarGeometryPredicates {
// src: PC_PDB_2019 0x140060630 (twin 0x141f19a80)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hkcdPlanarGeometryPredicates

// @f4 0x141f19af0  Havok/geometry/collide/datastructures/planar/predicates/hkcdPlanarGeometryPredicates.inl:257
namespace ns_hkcdPlanarGeometryPredicates_computeApproxDet3 {
// An out-of-line copy of the prelude's inline hkcdPlanarGeometryPredicates::computeApproxDet3 (the real name already
// belongs to the inline in the shared header).
// src: PC_PDB_2019 0x141f19af0
hkBool32 hkcdPlanarGeometryPredicates_computeApproxDet3(const hkcdPlanarGeometryPrimitives::Plane& planeA, const hkcdPlanarGeometryPrimitives::Plane& planeB,
                       const hkcdPlanarGeometryPrimitives::Plane& planeC, hkVector4dComparison& det3LessZero,
                       hkVector4dComparison& det3EqualZero)
{
    hkVector4d nBC;             nBC.setCross(planeB.getApproxEquation(), planeC.getApproxEquation());
    const hkSimdDouble64 det3   = nBC.dot<3>(planeA.getApproxEquation());
    hkSimdDouble64 absDet3;     absDet3.setAbs(det3);

    det3LessZero    = det3.lessZero();
    det3EqualZero.set<hkVector4ComparisonMask::MASK_NONE>();
    return absDet3.isGreaterEqual(hkSimdDouble64::fromFloat((19.0f * 0.000000059604644775390625f)));
}
}   // namespace ns_hkcdPlanarGeometryPredicates_computeApproxDet3

// @f4 0x141f1cf70  Havok/common/base/math/vector/hkVector4d.inl:1085
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

// src: PC_PDB_2019 0x141f1cf70
hkSimdDouble64& hkVector4dDistanceTo(const hkVector4d& point, hkSimdDouble64& result, const hkVector4d& other)
{
    result = point.distanceTo(other);
    return result;
}
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141f1d000  Havok/common/base/math/vector/hkVector4d.inl:541
namespace ns_hkVector4d_distanceToSquared {
class hkQuadDouble64
{
public:
    __m128d m_lo;
    __m128d m_hi;
};

class hkSimdDouble64
{
public:
    hkSimdDouble64() {}
    hkSimdDouble64(__m128d real) : m_real(real) {}
    __m128d m_real;
};

class hkVector4d
{
public:
    hkQuadDouble64 m_quad;

    hkSimdDouble64 distanceToSquared(const hkVector4d& p) const;
};

// src: PC_PDB_2019 0x141f1d000
hkSimdDouble64 hkVector4d::distanceToSquared(const hkVector4d& p) const
{
    __declspec(align(32)) double w[4];
    w[0] = 0.0;
    w[1] = 0.0;
    w[2] = 0.0;
    w[3] = 0.0;
    __m128d lo = _mm_sub_pd(m_quad.m_lo, p.m_quad.m_lo);
    __m128d hi = _mm_sub_pd(m_quad.m_hi, p.m_quad.m_hi);
    lo = _mm_mul_pd(lo, lo);
    hi = _mm_mul_pd(hi, hi);
    __m128d r = _mm_unpacklo_pd(lo, lo);
    __m128d y = _mm_unpackhi_pd(lo, lo);
    __m128d z = _mm_unpacklo_pd(hi, hi);
    r = _mm_add_pd(r, y);
    r = _mm_add_pd(r, z);
    return hkSimdDouble64(r);
}
}   // namespace ns_hkVector4d_distanceToSquared

// @f4 0x141f1d150  Havok/common/base/container/array/hkarray.h:352
namespace ns_hkArray_expandBy_PlaneIdDiscriminant {
// src: placeholder name hkArray_expandBy_hkHandle (the real member is an hkArray method; shape and callee from local disassembly)
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator &allocator, void *array, int numElem, int sizeElem); };
struct hkElemStub { char bytes[4]; };
struct hkArrayStub {
    hkElemStub *data; int size; int capacityAndFlags;
    hkElemStub *hkArray_expandBy_hkHandle(int n);
};
hkElemStub *hkArrayStub::hkArray_expandBy_hkHandle(int n)
{
    int oldSize = size;
    int newSize = oldSize + n;
    int cap = capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int want = cap * 2;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newSize < want ? want : newSize, 4);
    }
    hkElemStub *p = data + oldSize;
    size += n;
    return p;
}
}   // namespace ns_hkArray_expandBy_PlaneIdDiscriminant

// @f4 0x141f1d1c0  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hkVector4d_hkContainerHeapAllocator_expandOne {
struct hkVector4d
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct EntryArray
{
    hkVector4d* data;
    int32_t size;
    uint32_t flags;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lock, EntryArray* array, uint32_t count);

hkVector4d* hkArray_hkVector4d_hkContainerHeapAllocator_expandOne(EntryArray* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x20);

    return array->data + array->size++;
}
}   // namespace ns_hkArray_hkVector4d_hkContainerHeapAllocator_expandOne

// @f4 0x141f1d680  Havok/geometry/collide/datastructures/planar/memory/hkcdPlanarGeometryPolygonCollection.inl:146
namespace ns_hkcdPlanarGeometryPolygonCollection_freePolygon {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

namespace hkcdPlanarGeometryPrimitives {
template <int NumBits>
class Collection : public hkReferencedObject {
public:
    void blockFree(unsigned index, unsigned count);

protected:
    enum { EndOfBlock = 0x20000000 };
    hkArray<unsigned, hkContainerHeapAllocator> m_storage;
};
}

class hkcdConvexCellsCollection : public hkcdPlanarGeometryPrimitives::Collection<28> {
public:
    struct CellIdDiscriminant;
    typedef hkHandle<unsigned, 0, CellIdDiscriminant> CellId;
    void freeCell(CellId cell);
};

// src: PC_PDB_2019 0x141f1d680
void hkcdConvexCellsCollection::freeCell(CellId polyId)
{
    const unsigned first = polyId.value();
    unsigned end = first;
    const unsigned* words = m_storage.begin() + first;
    unsigned flags;
    do {
        flags = *words++ & EndOfBlock;
        ++end;
    } while (!flags);
    blockFree(first, end - first);
}
}   // namespace ns_hkcdPlanarGeometryPolygonCollection_freePolygon

// @f4 0x141f1db20  Havok/geometry/collide/datastructures/planar/memory/hkcdPlanarGeometryPlanesCollection.inl:13
namespace ns_hkcdPlanarGeometryPlanesCollection_getPlane {
// src: Havok 2014.1 SDK (hk2014_1_0_r1), Source/Geometry/Collide/DataStructures/Planar/Memory/hkcdPlanarGeometryPlanesCollection.inl:13
// getPlane. Types from the shared hkPlanarPrelude.h; the collection class is not in any shared header, so only what getPlane
// touches is declared here, at the offsets the game uses: the planes array at +0x20 (the game's `add rax, [rcx + 0x20]`).
// Written as a free function taking the object pointer: the same call a const member makes (this in rcx, the plane id in edx,
// the output reference in r8), and it keeps the target out of line, which the game's copy is.

typedef hkcdPlanarGeometryPrimitives::Plane Plane;

class hkcdPlanarGeometryPlanesCollection
{
public:
    typedef hkHandle<hkUint32, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;

    char m_pad[0x20];          // hkReferencedObject (0x10) and m_offsetAndScale (0x10), untouched by getPlane
    hkArray<Plane> m_planes;   // +0x20
public:
    void getPlane(hkcdPlanarGeometryPlanesCollection::PlaneId planeId, Plane& planeOut) const;
};

void hkcdPlanarGeometryPlanesCollection::getPlane(hkcdPlanarGeometryPlanesCollection::PlaneId planeId,
                   Plane& planeOut) const
{
    const int idx = planeId.value() & (~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG);
    const Plane& p = m_planes[idx];

    if (planeId.value() & hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG)
    {
        planeOut.setOpposite(p);
    }
    else
    {
        planeOut = p;
    }
}
}   // namespace ns_hkcdPlanarGeometryPlanesCollection_getPlane

// @f4 0x141f1dfc0  Havok/common/base/math/largeint/sse/hkssesimdint128.inl:71
extern const __m128i xmm_80000000800000008000000080000000;

void hkSimdInt_128_increment(__m128i* value)
{
    __m128i sign = xmm_80000000800000008000000080000000;
    __m128i v = *value;

    __m128i carry = _mm_srli_si128(sign, 12);
    carry = _mm_srli_epi32(carry, 31);
    carry = _mm_add_epi64(carry, v);

    __m128i xored = _mm_xor_si128(v, sign);
    __m128i carryXor = _mm_xor_si128(carry, sign);

    __m128i gt1 = _mm_cmpgt_epi32(xored, carryXor);
    __m128i gt2 = _mm_cmpgt_epi32(carryXor, xored);

    __m128i shuffled2 = _mm_shuffle_epi32(gt2, 0xf5);
    __m128i shuffled1 = _mm_shuffle_epi32(gt1, 0xb1);
    __m128i combined = _mm_or_si128(shuffled1, gt1);
    __m128i masked = _mm_andnot_si128(shuffled2, combined);

    __m128i shifted = _mm_srli_epi64(masked, 0x3f);
    shifted = _mm_slli_si128(shifted, 8);
    __m128i result = _mm_add_epi64(shifted, carry);

    *value = result;
}

// @f4 0x141f1e460  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_Plane {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

namespace hkcdPlanarGeometryPrimitives
{
    __declspec(align(16)) struct Plane
    {
        unsigned char m_data[64];
    };
}


template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    void pushBack(const Element& e);
};

// src: PC_PDB_2019 0x141f1e460
template <>
void hkArray<hkcdPlanarGeometryPrimitives::Plane, hkContainerHeapAllocator>::pushBack(const hkcdPlanarGeometryPrimitives::Plane& e)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
    {
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkcdPlanarGeometryPrimitives::Plane));
    }
    new (m_data + m_size) hkcdPlanarGeometryPrimitives::Plane(e);
    ++m_size;
}
}   // namespace ns_hkArray_pushBack_Plane

// @f4 0x141f1e570  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_hkVector4d_hkContainerHeapAllocator_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[32];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x141f1e570
template <>
hkResult hkArray<Elem, LocalAlloc>::reserve(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        return hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArray_hkVector4d_hkContainerHeapAllocator_reserve

// @f4 0x141f1ef30  Havok/geometry/collide/datastructures/planar/utils/hkcdMathErrorBoundsCalculator.inl:70
namespace ns_hkcdMathErrorBoundsCalculator_Scalar_setAdd {
struct hkcdMathErrorBoundsCalculator {
    struct Scalar {
        __m128d m_val;
        __m128d m_err;
        void setAdd(Scalar const& vA, Scalar const& vB);
    };
};

// src: PC_PDB_2019 0x141f1ef30
void hkcdMathErrorBoundsCalculator::Scalar::setAdd(hkcdMathErrorBoundsCalculator::Scalar const& vA, hkcdMathErrorBoundsCalculator::Scalar const& vB)
{
    __m128d sum = _mm_add_pd(vA.m_val, vB.m_val);
    this->m_val = sum;

    __declspec(align(32)) double buf[2];
    _mm_store_sd(buf, sum);
    uint64_t mag;
    memcpy(&mag, buf, sizeof(mag));
    mag &= 0x7ff0000000000000ULL;
    mag -= 0x340000000000000ULL;
    if ((int64_t)mag < 0) mag = 0;
    memcpy(buf, &mag, sizeof(mag));
    __m128d err = _mm_shuffle_pd(_mm_load_sd(buf), _mm_load_sd(buf), 0);
    this->m_err = err;
    this->m_err = _mm_add_pd(vA.m_err, this->m_err);
    this->m_err = _mm_add_pd(vB.m_err, this->m_err);
}
}   // namespace ns_hkcdMathErrorBoundsCalculator_Scalar_setAdd

// @f4 0x141f1efb0  Havok/geometry/collide/datastructures/planar/utils/hkcdMathErrorBoundsCalculator.inl:164
namespace ns_hkcdMathErrorBoundsCalculator_Vector_setAdd {
// src: PC_PDB_2019 0x141f1efb0

// hkcdMathErrorBoundsCalculator::Vector::setAdd
void hkcdMathErrorBoundsCalculator_Vector_setAdd(hkcdMathErrorBoundsCalculator::Vector& result,
                   const hkcdMathErrorBoundsCalculator::Vector& vA,
                   const hkcdMathErrorBoundsCalculator::Vector& vB)
{
	result.m_val.setAdd(vA.m_val, vB.m_val);
	hkcdMathErrorBoundsCalculator::ulp(result.m_val, result.m_err);
	result.m_err.add(vA.m_err);
	result.m_err.add(vB.m_err);
}
}   // namespace ns_hkcdMathErrorBoundsCalculator_Vector_setAdd

// @f4 0x141f1f140  Havok/common/base/types/hkrefptr.inl:139
namespace ns_hkRefPtr_hkcdPlanarGeometry_VertexStorage_setAndDontIncrementRefCount {


struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void Reserved1();
    virtual void getClassType();
    virtual void DestroyObject();

    union {
        uint32_t m_memSizeAndRefCount;
        struct {
            uint16_t m_refCount;
            uint16_t m_sizeAndFlags;
        };
    };

    void removeReference()
    {
        uint32_t oldValue;
        uint32_t newValue;
        do {
            oldValue = m_memSizeAndRefCount;
            newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffffu);
        } while ((uint32_t)_InterlockedCompareExchange((long*)&m_memSizeAndRefCount, (long)newValue, (long)oldValue) != oldValue);
        if ((newValue & 0xffffu) == 0) {
            DestroyObject();
        }
    }
};

namespace hkcdPlanarGeometry {

struct VertexStorage : hkReferencedObject, hkArray<hkVector4d, hkContainerHeapAllocator> {
};

}  // namespace hkcdPlanarGeometry

template <typename T>
struct hkRefPtr {
    T* m_pntr;

    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x141f1f140
template <>
void hkRefPtr<hkcdPlanarGeometry::VertexStorage>::setAndDontIncrementRefCount(hkcdPlanarGeometry::VertexStorage* e)
{
    if (m_pntr != nullptr && m_pntr != e) {
        hkcdPlanarGeometry::VertexStorage* old = m_pntr;
        if (old->m_sizeAndFlags != 0) {
            old->removeReference();
        }
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkcdPlanarGeometry_VertexStorage_setAndDontIncrementRefCount

// @f4 0x141f1f980  Havok/geometry/collide/datastructures/planar/utils/hkcdMathErrorBoundsCalculator.inl:253
namespace ns_hkcdMathErrorBoundsCalculator_Vector_setFlipSign {
// void hkcdMathErrorBoundsCalculator::Vector::setFlipSign(hkcdMathErrorBoundsCalculator::Vector const& v, hkVector4dComparison const& m)
// src: PC_PDB_2019 0x141f1f980
struct hkVector4d
{
    __m128d xy;
    __m128d zw;
};

struct hkVector4dComparison
{
    __m128d xy;
    __m128d zw;
};

struct Vector
{
    hkVector4d m_val;
    hkVector4d m_err;
    void hkcdMathErrorBoundsCalculator_Vector_setFlipSign(const Vector& v, const hkVector4dComparison& m);
};

void Vector::hkcdMathErrorBoundsCalculator_Vector_setFlipSign(const Vector& v, const hkVector4dComparison& m)
{
    const __m128i s0 = _mm_slli_epi64(_mm_srli_epi64(_mm_castpd_si128(m.xy), 63), 63);
    const __m128i s1 = _mm_slli_epi64(_mm_srli_epi64(_mm_castpd_si128(m.zw), 63), 63);
    m_val.xy = _mm_xor_pd(_mm_castsi128_pd(s0), v.m_val.xy);
    m_val.zw = _mm_xor_pd(_mm_castsi128_pd(s1), v.m_val.zw);
    m_err = v.m_err;
}
}   // namespace ns_hkcdMathErrorBoundsCalculator_Vector_setFlipSign

// @f4 0x141f1fa20  Havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometryprimitivescollection.inl:30
namespace ns_hkcdPlanarGeometryPrimitives_Collection_Block_setFree {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkcdPlanarGeometryPrimitives
{
    namespace Collection_28
    {
        struct Block
        {
            uint32_t unknown000;
            uint32_t unknown004;
            uint32_t unknown008;
        };
    }
}

void hkcdPlanarGeometryPrimitives_Collection_Block_setFree(hkcdPlanarGeometryPrimitives::Collection_28::Block* object)
{
    uint32_t index = object->unknown008;
    object->unknown000 |= 0x80000000;
    index--;
    ((&object->unknown000)[index]) |= 0x80000000;
}
}   // namespace ns_hkcdPlanarGeometryPrimitives_Collection_Block_setFree

// @f4 0x141f1faa0  Havok/common/base/math/largeint/sse/hkssesimdint128.inl:40
namespace ns_hkSimdInt_128_setFromUint64 {
struct Object {
    uint64_t first;
    uint64_t second;
};

void hkSimdInt_128_setFromUint64(Object* out, uint64_t value)
{
    uint64_t stored = value;
    __m128i v = _mm_loadl_epi64((__m128i*)&stored);
    v = _mm_unpacklo_epi64(v, _mm_setzero_si128());
    _mm_store_si128((__m128i*)out, v);
}
}   // namespace ns_hkSimdInt_128_setFromUint64

// @f4 0x141f1fac0  Havok/common/base/math/matrix/hkTransformd.inl:125
namespace ns_hkTransformd_setIdentity {


class hkRotationd
{
public:
    hkVector4d m_col0;
    hkVector4d m_col1;
    hkVector4d m_col2;
};

class hkTransformd
{
public:
    void setIdentity();

    hkRotationd m_rotation;
    hkVector4d m_translation;
};

extern const hkVector4d g_vectordConstants_29_xy_m128d_f64_0;
extern const hkVector4d g_vectordConstants_30_xy_m128d_f64_0;
extern const hkVector4d g_vectordConstants_31_xy_m128d_f64_0;

// src: PC_PDB_2019 0x141f1fac0
void hkTransformd::setIdentity()
{
    m_rotation.m_col0 = g_vectordConstants_29_xy_m128d_f64_0;
    m_rotation.m_col1 = g_vectordConstants_30_xy_m128d_f64_0;
    m_rotation.m_col2 = g_vectordConstants_31_xy_m128d_f64_0;
    m_translation.m_quad.xy = _mm_setzero_pd();
    m_translation.m_quad.zw = _mm_setzero_pd();
}
}   // namespace ns_hkTransformd_setIdentity

// @f4 0x141f1fb10  Havok/geometry/collide/datastructures/planar/memory/hkcdPlanarGeometryPolygonCollection.inl:18
namespace ns_hkcdPlanarGeometryPolygonCollection_Polygon_setMaterialId {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace hkcdPlanarGeometryPolygonCollection
{
struct Polygon
{
    uint32_t m_materialId;
    uint32_t m_posCellId;
    uint32_t m_negCellId;
    uint32_t m_supportId;
};
}

void hkcdPlanarGeometryPolygonCollection_Polygon_setMaterialId(hkcdPlanarGeometryPolygonCollection::Polygon* const object, int mtlId)
{
    object->m_materialId &= 0xe0000000;
    object->m_materialId |= mtlId & 0x1fffffff;
}
}   // namespace ns_hkcdPlanarGeometryPolygonCollection_Polygon_setMaterialId

// @f4 0x141f20820  Havok/common/base/math/largeint/hksimdint.inl:241
void hkSimdInt_128_setShiftLeft(__m128i* output, const __m128i* input, uint32_t count);
void hkSimdInt_128_setShiftRight(__m128i* output, const __m128i* input, uint32_t count);

struct WideValue {
    __m128 low;
    __m128 high;
};

struct WideIntValue {
    __m128i low;
    __m128i high;
};

struct Work {
    __m128i first;
    __m128i second;
    __m128i part0;
    __m128i part1;
};

void hkSimdInt_256_setShiftLeft(WideIntValue* result, const WideValue* value, int shift)
{
    Work work;
    int count;
    __m128 low2 = _mm_load_ps((const float*)&value->low);
    __m128 high2 = _mm_load_ps((const float*)&value->high);

    _mm_store_ps((float*)&work.part0, low2);
    _mm_store_si128(&work.part1, _mm_castps_si128(high2));

    if (shift > 128) {
        count = shift - 128;
        if (shift > count) {
            work.part0 = work.part1;
            work.part1 = _mm_setzero_si128();
        }
    } else {
        count = shift;
    }

    hkSimdInt_128_setShiftLeft(&work.second, &work.part0, count);
    hkSimdInt_128_setShiftRight(&work.first, &work.part1, 128 - count);
    result->low = _mm_or_si128(work.first, work.second);
    hkSimdInt_128_setShiftLeft(&result->high, &work.part1, count);
}

// @f4 0x141f20f30  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_setSize_VertexIdDiscriminant {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[4];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141f20f30
template <>
void hkArray<Elem, LocalAlloc>::setSize(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = size;
}
}   // namespace ns_hkArray_setSize_VertexIdDiscriminant

// @f4 0x141f20f90  Havok/common/base/container/array/hkarray.h:349
namespace ns_hkArray_hkIntVector_hkContainerHeapAllocator_setSize_hkcdPlanarGeometry {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;



class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};



template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    void setSize(int size, const Element& fill);
};

// src: PC_PDB_2019 0x141f20f90
template <>
void hkArray<hkIntVector, hkContainerHeapAllocator>::setSize(int size, const hkIntVector& fill)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        int doubled = capacity + capacity;
        int newCapacity = (size < doubled) ? doubled : size;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newCapacity, sizeof(hkIntVector));
    }
    int count = size - m_size;
    hkIntVector* dest = m_data + m_size;
    for (int i = 0; i < count; ++i)
    {
        new (dest + i) hkIntVector(fill);
    }
    m_size = size;
}
}   // namespace ns_hkArray_hkIntVector_hkContainerHeapAllocator_setSize_hkcdPlanarGeometry

// @f4 0x141f21020  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hkVector4d_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[32];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141f21020
template <>
void hkArray<Elem, LocalAlloc>::setSize(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = size;
}
}   // namespace ns_hkArray_hkVector4d_hkContainerHeapAllocator_setSize

// @f4 0x141f21080  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_setSize_hkcdPlanarGeometryPredicates {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[4];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141f21080
template <>
void hkArray<Elem, LocalAlloc>::setSize(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = size;
}
}   // namespace ns_hkArray_setSize_hkcdPlanarGeometryPredicates

// @f4 0x141f210e0  Havok/common/base/math/largeint/hksimdint.inl:182
namespace ns_hkSimdInt_256_setSub {
extern const __m128i xmm_ffffffffffffffffffffffffffffffff;

struct hkSimdInt128 {
    __m128i value;
};

struct hkSimdInt256 {
    hkSimdInt128 m_hi;
    hkSimdInt128 m_lo;
};

extern "C" void hkSimdInt_256_increment(hkSimdInt256* obj);
extern "C" void hkSimdInt_256_setAdd(hkSimdInt256* obj, const hkSimdInt256& a, const hkSimdInt256& b);

// src: PC_PDB_2019 0x141f210e0
void hkSimdInt_256_setSub(hkSimdInt256* obj, const hkSimdInt256& a, const hkSimdInt256& b)
{
    hkSimdInt256 negB;
    __m128i hi = _mm_load_si128(&reinterpret_cast<const __m128i*>(&b)[0]);
    __m128i lo = _mm_load_si128(&reinterpret_cast<const __m128i*>(&b)[1]);
    __m128i mask = xmm_ffffffffffffffffffffffffffffffff;
    hi = _mm_andnot_si128(hi, mask);
    lo = _mm_andnot_si128(lo, mask);
    _mm_store_si128(&reinterpret_cast<__m128i*>(&negB)[0], hi);
    _mm_store_si128(&reinterpret_cast<__m128i*>(&negB)[1], lo);
    hkSimdInt_256_increment(&negB);
    hkSimdInt_256_setAdd(obj, a, negB);
}
}   // namespace ns_hkSimdInt_256_setSub

// @f4 0x141f21c30  Havok/common/base/math/largeint/sse/hkssesimdint128.inl:276
struct BitField {
    uint8_t data[16];
};

void hkSimdInt128Impl_Shr_53_1_shr(const BitField* source, BitField* dest)
{
    __m128i value = _mm_load_si128((const __m128i*)source->data);
    value = _mm_srli_si128(value, 6);
    __m128i high = _mm_slli_epi64(value, 0x3b);
    __m128i low = _mm_srli_epi64(value, 5);
    __m128 highShuffled = _mm_shuffle_ps(_mm_castsi128_ps(high), _mm_setzero_ps(), 0x4e);
    __m128i result = _mm_or_si128(_mm_castps_si128(highShuffled), low);
    _mm_store_si128((__m128i*)dest->data, result);
}

// @f4 0x141f21cc0  Havok/common/base/math/largeint/sse/hksseint64vector4.inl:740
namespace ns_hkInt64Vector4_storeXy {

struct hkSimdInt128
{
    __m128i m_quad;
};

// src: PC_PDB_2019 0x141f21cc0
void hkInt64Vector4_storeXy(const hkInt64Vector4* self, hkSimdInt128& x)
{
    __m128d v = _mm_load_pd((const double*)&self->m_quad);
    v = _mm_shuffle_pd(v, v, 1);
    _mm_store_si128(&x.m_quad, _mm_castpd_si128(v));
}
}   // namespace ns_hkInt64Vector4_storeXy

// @f4 0x141f21cd0  Havok/common/base/math/largeint/sse/hksseint64vector4.inl:749
namespace ns_hkInt64Vector4_storeZw {

class hkInt64Vector4
{
public:
    // src: PC_PDB_2019 0x141f21cd0
    void storeZw(hkSimdInt<128>& x) const;

private:
    __m128i m_quadLow;  // 0x00
    __m128d m_quadHigh; // 0x10
};

void hkInt64Vector4::storeZw(hkSimdInt<128>& x) const
{
    x.m_quad = _mm_castpd_si128(_mm_shuffle_pd(m_quadHigh, m_quadHigh, 1));
}
}   // namespace ns_hkInt64Vector4_storeZw

// @f4 0x141f21e30  Havok/geometry/collide/datastructures/planar/utils/hkcdMathErrorBoundsCalculator.inl:46
// src: PC_PDB_2019 0x141f21e30
struct SimdDouble
{
    double value;
    double pad;
};

union BitsVec
{
    uint64_t u;
    __m128d v;
};

void hkcdMathErrorBoundsCalculator_ulp(const SimdDouble* xIn, SimdDouble* ulpOut)
{
    __declspec(align(32)) __m128d slot;
    __m128d x = _mm_load_pd((const double*)xIn);
    double low = _mm_cvtsd_f64(x);
    uint64_t bits;
    memcpy(&bits, &low, 8);
    BitsVec* p = (BitsVec*)&slot;
    p->u = bits;
    uint64_t exponent = bits & 0x7ff0000000000000ULL;
    uint64_t result = exponent - 0x0340000000000000ULL;
    if ((int64_t)result < 0)
        result = 0;
    p->u = result;
    x = _mm_load_sd((const double*)&slot);
    x = _mm_shuffle_pd(x, x, 0);
    _mm_store_pd((double*)ulpOut, x);
}
