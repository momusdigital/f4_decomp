#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkcdPlanarEntityDebugger.h"
#include "types/hkcdPlanarEntity.h"

namespace hkcdPlanarGeometryPrimitives {
template <int NumBits>
class Collection : public hkReferencedObject {
protected:
    enum { END_OF_BLOCK = 0x20000000 };
    hkArray<hkUint32> m_storage;
};
}

class hkcdConvexCellsCollection : public hkcdPlanarGeometryPrimitives::Collection<28> {
public:
    struct Cell;
    struct CellIdDiscriminant;
    typedef hkHandle<hkUint32, 0, CellIdDiscriminant> CellId;

    __forceinline const hkUint32* getCell(CellId cellId) const
    {
        return m_storage.begin() + static_cast<int>(cellId.value());
    }

    __forceinline int getNumPolygons(CellId cellId) const
    {
        const hkUint32* word = m_storage.begin() + static_cast<int>(cellId.value() + 1);
        int numWords = 0;
        hkUint32 flags;
        do {
            flags = *word & END_OF_BLOCK;
            ++numWords;
            ++word;
        } while (!flags);
        return numWords - 1;
    }

    enum { FIRST_POLYGON = 2 };
};

class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<28> {
public:
    enum { POLYGON_ID_MASK = 0x1fffffff, SUPPORT_PLANE = 3, FIRST_BOUNDARY_PLANE = 4, BOUNDARY_STRIDE = 2 };

    struct PolygonIdDiscriminant;
    typedef hkHandle<hkUint32, 0, PolygonIdDiscriminant> PolygonId;

    __forceinline const hkUint32* getPolygon(PolygonId polygonId) const
    {
        return &m_storage[polygonId.value()];
    }

    __forceinline int getNumBoundaryPlanes(PolygonId polygonId) const
    {
        const int firstWord = polygonId.value() + SUPPORT_PLANE;
        hkUint32 flags = m_storage[firstWord];
        const hkUint32* word = m_storage.begin() + firstWord;
        int numWords = 0;
        while (!(flags & END_OF_BLOCK)) {
            word += BOUNDARY_STRIDE;
            numWords += BOUNDARY_STRIDE;
            flags = *word;
        }
        return numWords >> 1;
    }
};

class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject {
public:
    typedef hkcdPlanarGeometryPrimitives::Plane Plane;

    __forceinline void getPlane(hkcdPlanarGeometryPrimitives::PlaneId planeId, Plane& planeOut) const
    {
        using namespace hkcdPlanarGeometryPrimitives;
        const Plane& plane = m_planes[planeId.value() & ~FLIPPED_PLANE_FLAG];
        if (planeId.value() & FLIPPED_PLANE_FLAG) {
            planeOut.setOpposite(plane);
        } else {
            planeOut = plane;
        }
    }

    hkVector4f m_offsetAndScale;
    hkArray<Plane> m_planes;
};


class hkcdPlanarGeometry : public hkcdPlanarEntity {
public:
    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
    hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polygons;
};

template <class Cell, class CellId, class Cells>
class hkcdConvexCellsTree : public hkcdPlanarEntity {
protected:
    hkRefPtr<Cells> m_cells;
    hkRefPtr<hkcdPlanarGeometry> m_mesh;
};

struct hkGeometry : public hkReferencedObject {
    struct Triangle {
        __forceinline void set(int a, int b, int c, int material)
        {
            m_a = a;
            m_b = b;
            m_c = c;
            m_material = material;
        }

        int m_a;
        int m_b;
        int m_c;
        int m_material;
    };

    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
};

class hkFindUniquePositionsUtil {
public:
    int addPosition(const hkVector4f& position);

    struct Entry {
        int m_index;
        int m_next;
    };

    hkArray<hkVector4f> m_positions;
    hkMap<hkUint64, hkUint64> m_positionMap;
    hkArray<Entry> m_entries;
};

class hkcdConvexCellsTree3D
    : public hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell,
                               hkcdConvexCellsCollection::CellId, hkcdConvexCellsCollection> {
public:
    void extractCellGeometry(hkcdConvexCellsCollection::CellId cellId, hkGeometry& geometryOut) const;
};

extern "C" void hkArray_hkVector4f_hkContainerHeapAllocator_swap(hkArray<hkVector4f>& vertices, hkArray<hkVector4f>& positions);
extern "C" const __m128 g_vectorfConstants_3_m128_f32_0;

// src: PC_PDB_2019 0x141fd6e90
void hkcdConvexCellsTree3D::extractCellGeometry(hkcdConvexCellsCollection::CellId cellId,
                                              hkGeometry& cellGeomOut) const
{
    using namespace hkcdPlanarGeometryPrimitives;
    typedef hkcdPlanarGeometryPolygonCollection Polygons;

    hkArray<int> polyIb;
    const hkUint32* cell = m_cells->getCell(cellId);
    hkFindUniquePositionsUtil vtxWelder;
    const int numPolygons = m_cells->getNumPolygons(cellId);
    const hkcdPlanarGeometryPlanesCollection* planeCollection = m_mesh->m_planes;

    for (int polygonIndex = 0; polygonIndex < numPolygons; ++polygonIndex) {
        const Polygons::PolygonId polygonId(cell[hkcdConvexCellsCollection::FIRST_POLYGON + polygonIndex] &
                                            Polygons::POLYGON_ID_MASK);
        const Polygons* polygons = m_mesh->m_polygons;
        const hkUint32* polygon = polygons->getPolygon(polygonId);
        const int numVertices = polygons->getNumBoundaryPlanes(polygonId);
        polyIb.setSize(numVertices);

        Plane planes[3];
        planeCollection->getPlane(PlaneId(polygon[Polygons::SUPPORT_PLANE] & PLANE_ID_MASK), planes[0]);
        int previous = numVertices - 1;
        for (int vertexIndex = 0; vertexIndex < numVertices; ++vertexIndex) {
            planeCollection->getPlane(
                PlaneId(polygon[Polygons::FIRST_BOUNDARY_PLANE + Polygons::BOUNDARY_STRIDE * previous] & PLANE_ID_MASK),
                planes[1]);
            planeCollection->getPlane(
                PlaneId(polygon[Polygons::FIRST_BOUNDARY_PLANE + Polygons::BOUNDARY_STRIDE * vertexIndex] & PLANE_ID_MASK),
                planes[2]);

            hkIntVector fixedPoint;
            hkcdPlanarGeometryPredicates::approximateIntersection(planes, fixedPoint);
            const hkVector4f offsetAndScale = planeCollection->m_offsetAndScale;
            hkSimdFloat32 invScale;
            invScale.setDiv<HK_ACC_FULL, HK_DIV_IGNORE>(hkSimdFloat32::convert(g_vectorfConstants_3_m128_f32_0), offsetAndScale.getComponent<3>());

            hkVector4f fv;
            fixedPoint.convertS32ToF32(fv);
            fv.setAddMul(offsetAndScale, fv, invScale);
            polyIb[vertexIndex] = vtxWelder.addPosition(fv);
            previous = vertexIndex;
        }

        int first = 0;
        for (int vertexIndex = 1; vertexIndex < numVertices; ++vertexIndex) {
            if (polyIb[vertexIndex] < polyIb[first]) {
                first = vertexIndex;
            }
        }

        // Start the triangle fan at the lowest shared vertex index.
        int next = first + 1;
        if (next == numVertices) {
            next = 0;
        }
        int last = next + 1;
        if (last == numVertices) {
            last = 0;
        }
        hkLong third = last;
        hkLong second = next;
        const hkLong vertexCount = numVertices;
        for (int triangleIndex = 2; triangleIndex < numVertices; ++triangleIndex) {
            const int material = static_cast<int>(cellId.value());
            const int& c = polyIb.begin()[third];
            const int& b = polyIb.begin()[second];
            const int& a = polyIb[first];
            hkArray<hkGeometry::Triangle>& triangles = cellGeomOut.m_triangles;
            if (triangles.getSize() == triangles.getCapacity()) {
                hkArrayUtil::_reserveMore(hkContainerHeapAllocator::s_alloc, &triangles, sizeof(hkGeometry::Triangle));
            }
            int size = triangles.getSize();
            hkGeometry::Triangle& triangle = triangles.begin()[size++];
            triangles.setSizeUnchecked(size);
            triangle.set(a, b, c, material);
            ++second;
            if (second == vertexCount) {
                second = 0;
            }
            third = second + 1;
            if (third == vertexCount) {
                third = 0;
            }
        }
    }

    hkArray_hkVector4f_hkContainerHeapAllocator_swap(cellGeomOut.m_vertices, vtxWelder.m_positions);
}
