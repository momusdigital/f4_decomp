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

				enum
				{
					SUPPORT_PLANE_ID_OFFSET	= 3,
				};

				__forceinline hkUint32 getMaterialId() const
				{
					return m_materialId & PAYLOAD_MASK;
				}

				__forceinline void setMaterialId(int mtlId)
				{
					m_materialId = (mtlId & PAYLOAD_MASK) | (m_materialId & BLOCK_FLAGS_MASK);
				}

				__forceinline PlaneId getSupportPlaneId() const
				{
					return PlaneId(m_supportId & PAYLOAD_MASK);
				}

				__forceinline void setSupportPlaneId(PlaneId pid)
				{
					m_supportId = (m_supportId & BLOCK_FLAGS_MASK) | (pid.valueUnchecked() & PAYLOAD_MASK);
				}

				__forceinline PlaneId getBoundaryPlaneId(int i) const
				{
					return PlaneId((&m_supportId)[1 + (i << 1)] & PAYLOAD_MASK);
				}

				__forceinline void setBoundaryPlaneId(int i, PlaneId pid)
				{
					hkUint32& p = (&m_supportId)[1 + (i << 1)];
					p = (p & BLOCK_FLAGS_MASK) | (pid.valueUnchecked() & PAYLOAD_MASK);
				}

				__forceinline VertexId getVertexId(int i) const
				{
					return VertexId((&m_supportId)[2 + (i << 1)] & PAYLOAD_MASK);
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

		__forceinline const Polygon& getPolygon(PolygonId polyId) const
		{
			return *reinterpret_cast<const Polygon*>(&m_storage[polyId.value()]);
		}

		__forceinline Polygon& accessPolygon(PolygonId polyId)
		{
			return *reinterpret_cast<Polygon*>(&m_storage[polyId.value()]);
		}

		// Havok 2014.1 hkcdPlanarGeometryPolygonCollection.inl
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

		struct VertexStorage : public hkReferencedObject, public hkArray<hkVector4d>
		{
			// HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_GEOMETRY)
			__forceinline void* __cdecl operator new(hk_size_t nbytes)
			{
				hkReferencedObject* b = static_cast<hkReferencedObject*>(hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes)));
				return b;
			}
			__forceinline void __cdecl operator delete(void* p, hk_size_t nbytes)
			{
				hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
				hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
			}

			virtual ~VertexStorage()
			{}
		};

		void appendGeometryPolygons(const hkcdPlanarGeometry& srcGeom, const hkArray<PolygonId>& srcPolygonIds, bool flipWinding, hkArray<PolygonId>& dstPolygonIds, int materialOffset = 0);

		// Havok 2014.1 hkcdPlanarGeometry.inl
		__forceinline PolygonId addPolygon(PlaneId supportPlane, hkUint32 material, int numBounds)
		{
			const PolygonId newPolyId	= m_polys->alloc(supportPlane, material, numBounds);
			Polygon& newPoly			= accessPolygon(newPolyId);

			for (int i = 0 ; i < numBounds ; i++)
			{
				newPoly.setVertexId(i, VertexId::invalid());
			}
			return newPolyId;
		}

		__forceinline const Polygon& getPolygon(PolygonId polyId) const
		{
			return m_polys->getPolygon(polyId);
		}

		__forceinline Polygon& accessPolygon(PolygonId polyId)
		{
			return m_polys->accessPolygon(polyId);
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

// Copies the given polygons of srcGeom (and their cached vertices) into this geometry, optionally reversing the winding.
// src: PC_PDB_2019 0x141f0eeb0
void hkcdPlanarGeometry::appendGeometryPolygons(const hkcdPlanarGeometry& srcGeom, const hkArray<PolygonId>& srcPolygonIds, bool flipWinding, hkArray<PolygonId>& dstPolygonIds, int materialOffset)
{
	const int numPolys = srcPolygonIds.getSize();
	dstPolygonIds.setSize(numPolys);

	if ( !m_vertices )
	{
		m_vertices.setAndDontIncrementRefCount(new VertexStorage());
	}

	hkInplaceArray<int, 128> bounds;
	hkInplaceArray<int, 128> vertIds;
	const int dir = flipWinding ? 1 : -1;

	for (int k = 0; k < numPolys; k++)
	{
		const PolygonId srcPolyId	= srcPolygonIds[k];
		const Polygon& srcPoly		= srcGeom.getPolygon(srcPolyId);
		const int numBounds			= srcGeom.getNumBoundaryPlanes(srcPolyId);
		const PlaneId supportId		= srcPoly.getSupportPlaneId();
		const hkUint32 materialId	= srcPoly.getMaterialId();

		bounds.setSize(numBounds);
		vertIds.setSize(numBounds);

		const int lastBound = numBounds - 1;
		int dstIdx = flipWinding ? 0 : lastBound;
		int srcVtx = 0;
		for (int i = lastBound, j = 0; i >= 0; i--, j++)
		{
			if ( srcVtx == -1 )
			{
				srcVtx = numBounds - 1;
			}

			bounds[dstIdx] = srcPoly.getBoundaryPlaneId(i).valueUnchecked();

			hkVector4d& v = m_vertices->expandOne();
			v = (*srcGeom.m_vertices)[srcPoly.getVertexId(srcVtx).valueUnchecked()];
			srcVtx -= dir;
			vertIds[j] = m_vertices->getSize() - 1;

			dstIdx += dir;
		}

		const PlaneId dstSupportId = flipWinding ? hkcdPlanarGeometryPrimitives::getOppositePlaneId(supportId) : supportId;
		const PolygonId dstPolyId = addPolygon(dstSupportId, materialId + materialOffset, numBounds);
		Polygon& dstPoly = accessPolygon(dstPolyId);
		dstPolygonIds[k] = dstPolyId;
		for (int i = numBounds - 1; i >= 0; i--)
		{
			dstPoly.setBoundaryPlaneId(i, PlaneId(bounds[i]));
			dstPoly.setVertexId(i, VertexId(vertIds[i]));
		}
	}
}
