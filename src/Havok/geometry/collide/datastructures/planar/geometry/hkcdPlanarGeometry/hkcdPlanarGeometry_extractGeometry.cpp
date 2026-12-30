// src: PC_PDB_2019 0x141f0be50
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"
#include "types/hkCriticalSection.h"
#include "types/hkcdPlanarEntityDebugger.h"
#include "types/hkcdPlanarEntity.h"


// src: Havok 2014.1.0 hkGeometry.h (Triangle is declared POD there)
struct hkGeometry : public hkReferencedObject
{
	struct Triangle
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;	// HK_DECLARE_POD_TYPE()

		void set(int a, int b, int c, int material = -1) { m_a = a; m_b = b; m_c = c; m_material = material; }

		int m_a;
		int m_b;
		int m_c;
		int m_material;
	};

	hkArray<hkVector4> m_vertices;
	hkArray<Triangle> m_triangles;
};

// src: Havok 2014.1.0 hkFindUniquePositionsUtil.h
class hkFindUniquePositionsUtil
{
	public:
		struct Entry
		{
			int m_positionIndex;
			int m_nextEntryIndex;
		};

		int addPosition(const hkVector4& pos);

		hkArray<hkVector4> m_positions;
		hkPointerMap<hkUint32, int> m_hashMap;
		hkArray<Entry> m_entries;
};

// src: Havok 2014.1.0 hkcdPlanarGeometryPlanesCollection.h, hkcdPlanarGeometryPlanesCollection.inl
class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
	public:
		typedef hkcdPlanarGeometryPrimitives::Plane Plane;
		typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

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

		__forceinline void convertFixedPosition(hkIntVectorParameter vSrc, hkVector4& vDst) const
		{
			hkSimdReal invScale;	invScale.setReciprocal<HK_ACC_FULL, HK_DIV_IGNORE>(m_offsetAndScale.getComponent<3>());
			hkVector4 v;			vSrc.convertS32ToF32(v);
			v.mul(invScale);
			vDst.setAdd(v, m_offsetAndScale);
		}

	protected:
		hkVector4 m_offsetAndScale;
		hkArray<Plane> m_planes;
		hkcdPlanarGeometryPredicates::OrientationCacheBase<12>* m_cache;
		hkCriticalSection* m_criticalAccess;
};

// src: Havok 2014.1.0 hkcdPlanarGeometryPrimitivesCollection.h, hkcdPlanarGeometryPrimitivesCollection.inl
namespace hkcdPlanarGeometryPrimitives
{
template <int NBITS>
class Collection : public hkReferencedObject
{
	public:
		enum
		{
			END_BLOCK_BIT		= 30,
			END_BLOCK_FLAG		= 1 << END_BLOCK_BIT,
			FREE_BLOCK_BIT		= 31,
			FREE_BLOCK_FLAG		= (int)0x80000000,
			MIN_BLOCK_SIZE		= 4,
			INVALID_BLOCK_ADDR	= 0,
		};

		struct Block
		{
			__forceinline int isAllocated() const { return !isFree(); }
			__forceinline int isFree() const { const unsigned int f = (m_prevBlockAddr & FREE_BLOCK_FLAG); return f; }
			__forceinline unsigned int getSize() const { return m_size; }

			unsigned int m_prevBlockAddr;
			unsigned int m_nextBlockAddr;
			unsigned int m_size;
			unsigned int m_endTerminator;
		};

		__forceinline const Block* getFreeBlock(unsigned int blockAddr) const { return reinterpret_cast<const Block*>(&m_storage[blockAddr]); }

		__forceinline unsigned int getNextAllocatedAddress(unsigned int blockAddr) const
		{
			const unsigned int maxAddr = m_storage.getSize() - MIN_BLOCK_SIZE;
			do
			{
				const Block* block = getFreeBlock(blockAddr);
				if ( block->isAllocated() )
				{
					while ( !(m_storage[blockAddr++] & END_BLOCK_FLAG) ) {}
				}
				else
				{
					const unsigned int blockSize = block->getSize();
					blockAddr += blockSize;
				}
			} while ( (blockAddr < maxAddr) && getFreeBlock(blockAddr)->isFree() );

			return (blockAddr < maxAddr) ? blockAddr : (int)INVALID_BLOCK_ADDR;
		}

	protected:
		hkArray<int> m_storage;
		hkUint32 m_primaryBitmap;
		hkUint32 m_secondaryBitmaps[26];
		hkUint32 m_freeBlocks[26][32];
};
}

// src: Havok 2014.1.0 hkcdPlanarGeometryPolygonCollection.h, hkcdPlanarGeometryPolygonCollection.inl
class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<28>
{
	public:
		struct PolygonIdDiscriminant {};
		typedef hkHandle<hkUint32, 0, PolygonIdDiscriminant> PolygonId;
		typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

		enum
		{
			END_PAYLOAD_BIT		= 29,
			END_PAYLOAD_FLAG	= 1 << END_PAYLOAD_BIT,
			BLOCK_FLAGS_MASK	= (unsigned int)(-1 << END_PAYLOAD_BIT),
			PAYLOAD_MASK		= ~BLOCK_FLAGS_MASK,
		};

		struct Polygon
		{
			__forceinline PlaneId getSupportPlaneId() const { return PlaneId(m_supportId & PAYLOAD_MASK); }
			__forceinline PlaneId getBoundaryPlaneId(int i) const { return PlaneId((&m_supportId)[1 + (i << 1)] & PAYLOAD_MASK); }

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

		__forceinline PolygonId getNextPolygonId(PolygonId polyId) const
		{
			return PolygonId(getNextAllocatedAddress(polyId.valueUnchecked()));
		}

		__forceinline PolygonId getFirstPolygonId() const
		{
			return getNextPolygonId(PolygonId(INVALID_BLOCK_ADDR));
		}
};


// src: Havok 2013.2 hkcdPlanarGeometry.h, hkcdPlanarGeometry.inl
class hkcdPlanarGeometry : public hkcdPlanarEntity
{
	public:
		struct VertexStorage;
		typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;
		typedef hkcdPlanarGeometryPolygonCollection::Polygon Polygon;
		typedef hkcdPlanarGeometryPrimitives::Plane Plane;

		virtual void extractGeometry(hkGeometry& geomOut) const;

		__forceinline const Polygon& getPolygon(PolygonId polyId) const { return m_polys->getPolygon(polyId); }
		__forceinline int getNumBoundaryPlanes(PolygonId polyId) const { return m_polys->getNumBoundaryPlanes(polyId); }

	protected:
		hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
		hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;
		hkRefPtr<VertexStorage> m_vertices;
};

// src: PC_PDB_2019 (hkArray<hkVector4f,hkContainerHeapAllocator>::swap, bound by address)
extern "C" void hkArray_hkVector4f_hkContainerHeapAllocator_swap(hkArray<hkVector4>* self, hkArray<hkVector4>& other);

// src: Havok 2013.2 hkcdPlanarGeometry.cpp (hkcdPlanarGeometry::extractGeometry)
void hkcdPlanarGeometry::extractGeometry(hkGeometry& geomOut) const
{
	hkFindUniquePositionsUtil vtxWelder;
	hkArray<int> polyIb;

	// Triangulate all polygons, they are convex!
	for (PolygonId polyId = m_polys->getFirstPolygonId(); polyId.isValid(); polyId = m_polys->getNextPolygonId(polyId))
	{
		const Polygon& poly = getPolygon(polyId);

		// Compute all vertices
		const int numPolyVerts = getNumBoundaryPlanes(polyId);
		polyIb.setSize(numPolyVerts);

		Plane planes[3];	m_planes->getPlane(poly.getSupportPlaneId(), planes[0]);
							m_planes->getPlane(poly.getBoundaryPlaneId(numPolyVerts - 1), planes[1]);
		for (int crt = 0; crt < numPolyVerts; crt++)
		{
			m_planes->getPlane(poly.getBoundaryPlaneId(crt), planes[2]);
			hkIntVector iv;		hkcdPlanarGeometryPredicates::approximateIntersection(planes, iv);
			hkVector4 fv;		m_planes->convertFixedPosition(iv, fv);
			polyIb[crt]			= vtxWelder.addPosition(fv);
			planes[1]			= planes[2];
		}

		// Triangulate. The polygon is convex
		for (int k = 2; k < numPolyVerts; k++)
		{
			hkGeometry::Triangle& tri = geomOut.m_triangles.expandOne();
			tri.set(polyIb[0], polyIb[k - 1], polyIb[k], polyId.value());
		}
	}

	// geomOut.m_vertices.swap(vtxWelder.m_positions)
	hkArray_hkVector4f_hkContainerHeapAllocator_swap(&geomOut.m_vertices, vtxWelder.m_positions);
}
