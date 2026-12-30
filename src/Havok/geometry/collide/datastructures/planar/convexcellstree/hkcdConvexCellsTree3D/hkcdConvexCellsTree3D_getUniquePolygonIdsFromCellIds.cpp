#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkcdPlanarEntityDebugger.h"
#include "types/hkcdPlanarEntity.h"

// Havok 2014.1 hkcdPlanarEntity.h, hkcdPlanarGeometryPrimitivesCollection.h, hkcdPlanarGeometryPolygonCollection.h,
// hkcdPlanarGeometry.h, hkcdConvexCellsCollection.h, hkcdConvexCellsTree.h, hkcdConvexCellsTree3D.h, only what this function uses.
class hkcdPlanarGeometryPlanesCollection;


namespace hkcdPlanarGeometryPrimitives
{
	template <int LogMaxN>
	class Collection : public hkReferencedObject
	{
		public:

			enum
			{
				INVALID_BLOCK_ADDR	= 0,
				END_PAYLOAD_BIT		= LogMaxN			+ 1,
				END_PAYLOAD_FLAG	= 1 << END_PAYLOAD_BIT,
				BLOCK_FLAGS_MASK	= (hkUint32)(-1 << END_PAYLOAD_BIT),
				PAYLOAD_MASK		= ~BLOCK_FLAGS_MASK,
			};

		protected:

			hkArray<int> m_storage;
	};
}

class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_BIT>
{
	public:

		struct PolygonIdDiscriminant {};
		typedef hkHandle<hkUint32, INVALID_BLOCK_ADDR, PolygonIdDiscriminant> PolygonId;

		struct Polygon
		{
			public:

				__forceinline hkUint32 getMaterialId() const	{ return m_materialId & PAYLOAD_MASK; }
				__forceinline void setMaterialId(int mtlId)		{ m_materialId = (mtlId & PAYLOAD_MASK) | (m_materialId & BLOCK_FLAGS_MASK); }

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
};

class hkcdPlanarGeometry : public hkcdPlanarEntity
{
	public:

		typedef hkcdPlanarGeometryPolygonCollection::Polygon Polygon;
		typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;

		__forceinline Polygon& accessPolygon(PolygonId polyId)	{ return m_polys->accessPolygon(polyId); }

	protected:

		hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
		hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;
};

class hkcdConvexCellsCollection : public hkcdPlanarGeometryPrimitives::Collection<hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_BIT>
{
	public:

		struct CellIdDiscriminant {};
		typedef hkHandle<hkUint32, INVALID_BLOCK_ADDR, CellIdDiscriminant> CellId;
		typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;

		struct Cell
		{
			enum
			{
				USER_DATA_OFFSET		= 0,
				FLAGS_OFFSET			= 1,
				BOUNDARY_POLY_OFFSET	= 2,
			};

			__forceinline PolygonId getBoundaryPolygonId(int i) const	{ return PolygonId((&m_flags)[1 + i] & PAYLOAD_MASK); }

		protected:

			hkUint32 m_userData;
			hkUint32 m_flags;
		};

		__forceinline const Cell& getCell(CellId cellId) const
		{
			return *reinterpret_cast<const Cell*>(&m_storage[cellId.value()]);
		}

		__forceinline int getNumBoundaryPolygons(CellId cellId) const
		{
			const int* polys = &m_storage[cellId.value() + hkcdConvexCellsCollection::Cell::FLAGS_OFFSET];
			int count = 0;
			while ( !(polys[count++] & END_PAYLOAD_FLAG) ) {}
			return count - 1;
		}
};

template <class CellType, class CellIdType, class CellStorage>
class hkcdConvexCellsTree : public hkcdPlanarEntity
{
	public:

		typedef CellType					Cell;
		typedef CellIdType					CellId;

	protected:

		hkRefPtr<CellStorage> m_cells;
		hkRefPtr<hkcdPlanarGeometry> m_mesh;
};

class hkcdConvexCellsTree3D : public hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell, hkcdConvexCellsCollection::CellId, hkcdConvexCellsCollection>
{
	public:

		typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;
		typedef hkcdPlanarGeometryPolygonCollection::Polygon Polygon;

		enum PolygonSurfaceType
		{
			POLY_VISITED_FLAG			= 0x10,
		};

		void getUniquePolygonIdsFromCellIds(const hkArray<CellId>& cellIdsIn, hkArray<PolygonId>& polygonIdsOut);

		__forceinline const Cell& getCell(CellId cellId) const	{ return m_cells->getCell(cellId); }
};

// Collects each boundary polygon of the given cells once, using a visited bit on the polygon.
// src: PC_PDB_2019 0x141fd9480
void hkcdConvexCellsTree3D::getUniquePolygonIdsFromCellIds(const hkArray<CellId>& cellIdsIn, hkArray<PolygonId>& polygonIdsOut)
{
	// Count the polygons
	int numPolys = 0;
	for (int c = cellIdsIn.getSize() - 1; c >= 0; c--)
	{
		numPolys += m_cells->getNumBoundaryPolygons(cellIdsIn[c]);
	}
	polygonIdsOut.reserve(numPolys);

	// Collect the unvisited polygons
	for (int c = cellIdsIn.getSize() - 1; c >= 0; c--)
	{
		const int numCellPolys = m_cells->getNumBoundaryPolygons(cellIdsIn[c]);
		const Cell& cell = getCell(cellIdsIn[c]);
		for (int k = 0; k < numCellPolys; k++)
		{
			const PolygonId polyId = cell.getBoundaryPolygonId(k);
			Polygon& poly = m_mesh->accessPolygon(polyId);
			if ( !(poly.getMaterialId() & POLY_VISITED_FLAG) )
			{
				polygonIdsOut.pushBack(polyId);
				poly.setMaterialId(poly.getMaterialId() | POLY_VISITED_FLAG);
			}
		}
	}

	// Clear the visited bits
	for (int c = cellIdsIn.getSize() - 1; c >= 0; c--)
	{
		const int numCellPolys = m_cells->getNumBoundaryPolygons(cellIdsIn[c]);
		const Cell& cell = getCell(cellIdsIn[c]);
		for (int k = 0; k < numCellPolys; k++)
		{
			const PolygonId polyId = cell.getBoundaryPolygonId(k);
			Polygon& poly = m_mesh->accessPolygon(polyId);
			poly.setMaterialId(poly.getMaterialId() & (~POLY_VISITED_FLAG));
		}
	}
}
