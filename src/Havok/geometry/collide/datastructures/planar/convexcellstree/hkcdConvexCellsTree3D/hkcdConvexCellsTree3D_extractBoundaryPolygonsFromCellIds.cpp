#include "hkPlanarPrelude.h"
#include "havok_base.h"

namespace hkcdPlanarGeometryPrimitives {
template <int Bits> class Collection : public hkReferencedObject {
public:
  hkArray<hkUint32> m_storage;
  unsigned blockAlloc(unsigned &allocSizeOut);
};
} // namespace hkcdPlanarGeometryPrimitives

typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

class hkcdConvexCellsCollection
    : public hkcdPlanarGeometryPrimitives::Collection<28> {
public:
  struct CellIdDiscriminant;
  typedef hkHandle<unsigned, 0, CellIdDiscriminant> CellId;
  struct Cell {
    unsigned m_userData, m_flags;
    hkBool32 solid() const { return m_flags & 2; }
    hkBool32 empty() const { return m_flags & 1; }
  };
  const Cell &getCell(CellId id) const {
    return *reinterpret_cast<const Cell *>(&m_storage[int(id.value())]);
  }
};

class hkcdPlanarGeometryPolygonCollection
    : public hkcdPlanarGeometryPrimitives::Collection<28> {
public:
  struct PolygonIdDiscriminant;
  typedef hkHandle<unsigned, 0, PolygonIdDiscriminant> PolygonId;
  enum { Payload = 0x1fffffff, End = 0x20000000, Flip = 0x10000000 };
  struct Polygon {
    hkUint32 m_materialId, m_posCellId, m_negCellId, m_supportId;
    __forceinline void setMaterialId(int mtlId) {
      m_materialId = (mtlId & Payload) | (m_materialId & ~Payload);
    }
    __forceinline void setSupportPlaneId(PlaneId pid) {
      m_supportId = (m_supportId & ~Payload) | (pid.valueUnchecked() & Payload);
    }
    __forceinline hkUint32 getPosCellId() const { return m_posCellId & Payload; }
    __forceinline hkUint32 getNegCellId() const { return m_negCellId & Payload; }
    __forceinline PlaneId getSupportPlaneId() const { return PlaneId(m_supportId & Payload); }
    __forceinline PlaneId getBoundaryPlaneId(int i) const {
      return PlaneId((&m_supportId)[1 + (i << 1)] & Payload);
    }
    __forceinline void setBoundaryPlaneId(int i, PlaneId pid) {
      hkUint32 &p = (&m_supportId)[1 + (i << 1)];
      p = (p & ~Payload) | (pid.valueUnchecked() & Payload);
    }
    __forceinline hkUint32 getVertexId(int i) const {
      return (&m_supportId)[2 + (i << 1)] & Payload;
    }
    __forceinline void setVertexId(int i, hkUint32 vid) {
      hkUint32 &v = (&m_supportId)[2 + (i << 1)];
      v = (v & ~Payload) | (vid & Payload);
    }
  };
  __forceinline const Polygon &getPolygon(PolygonId id) const {
    return *reinterpret_cast<const Polygon *>(&m_storage[id.value()]);
  }
  __forceinline Polygon &accessPolygon(PolygonId id) {
    return *reinterpret_cast<Polygon *>(&m_storage[id.value()]);
  }
  __forceinline int getNumBoundaryPlanes(PolygonId polyId) const {
    const int *planes = (const int *)&m_storage[polyId.value() + 3];
    int count = 0;
    while (!(planes[count] & End))
      count += 2;
    return (count >> 1);
  }
  __forceinline PolygonId alloc(PlaneId supportPlaneId, hkUint32 materialId, int numBoundaryPlanes) {
    const int numDataElem = numBoundaryPlanes << 1;
    hkUint32 allocSize = hkMath::max2<hkUint32>(4, (sizeof(Polygon) / sizeof(int)) + numDataElem);
    const PolygonId polyId(blockAlloc(allocSize));
    Polygon &poly = accessPolygon(polyId);
    poly.setMaterialId(materialId);
    poly.setSupportPlaneId(supportPlaneId);
    hkUint32 *planes = &poly.m_supportId;
    planes[numDataElem] |= End;
    return polyId;
  }
};
typedef hkcdPlanarGeometryPolygonCollection Polygons;
typedef Polygons::PolygonId PolygonId;
typedef hkcdConvexCellsCollection::CellId CellId;
class hkcdPlanarGeometryPlanesCollection;
class hkcdPlanarGeometry {
public:
  char planarEntity[24];
  hkcdPlanarGeometryPlanesCollection* m_planes;
  Polygons *m_polys;
  __forceinline PolygonId addPolygon(PlaneId supportPlane, hkUint32 material, int numBounds) {
    const PolygonId newPolyId = m_polys->alloc(supportPlane, material, numBounds);
    Polygons::Polygon &newPoly = m_polys->accessPolygon(newPolyId);
    for (int i = 0; i < numBounds; i++)
      newPoly.setVertexId(i, 0xffffffff);
    return newPolyId;
  }
  void recomputeVerticesCache(int);
};
class hkcdConvexCellsTree3D {
  char planarEntity[24];
  hkcdConvexCellsCollection *m_cells;
  hkcdPlanarGeometry *m_mesh;

public:
  void getUniquePolygonIdsFromCellIds(const hkArray<CellId> &,
                                      hkArray<PolygonId> &);
  void
  extractBoundaryPolygonsFromCellIds(const hkArray<CellId> &cellIdsIn,
                                     hkcdPlanarGeometry &geomOut,
                                     hkArray<PolygonId> &boundaryPolygonIdsOut);
};

// src: PC_PDB_2019 0x141fd90c0
void hkcdConvexCellsTree3D::extractBoundaryPolygonsFromCellIds(
    const hkArray<CellId> &cellIdsIn, hkcdPlanarGeometry &geomOut,
    hkArray<PolygonId> &boundaryPolygonIdsOut) {
  hkArray<PolygonId> polyToCheckIds;
  getUniquePolygonIdsFromCellIds(cellIdsIn, polyToCheckIds);
  boundaryPolygonIdsOut.reserve(polyToCheckIds.getSize() / 2);
  for (int i = polyToCheckIds.getSize() - 1; i >= 0; --i) {
    PolygonId id = polyToCheckIds[i];
    Polygons *source = m_mesh->m_polys;
    const Polygons::Polygon &p = source->getPolygon(id);
    CellId pos(p.getPosCellId()), neg(p.getNegCellId());
    if (!pos.isValid() || !neg.isValid())
      continue;
    const hkcdConvexCellsCollection::Cell &positive = m_cells->getCell(pos);
    const hkcdConvexCellsCollection::Cell &negative = m_cells->getCell(neg);
    if (!(positive.solid() && negative.empty()) &&
        !(positive.empty() && negative.solid()))
      continue;
    PlaneId original = p.getSupportPlaneId();
    PlaneId plane;
    bool flip = !positive.solid();
    if (flip)
      plane = hkcdPlanarGeometryPrimitives::getOppositePlaneId(original);
    else
      plane = original;
    int count = source->getNumBoundaryPlanes(id);
    PolygonId created = geomOut.addPolygon(plane, 0, count);
    Polygons::Polygon &out = geomOut.m_polys->accessPolygon(created);
    if (flip) {
      for (int j = count - 1; j >= 0; --j) {
        out.setBoundaryPlaneId(j, p.getBoundaryPlaneId(count - 1 - j));
        out.setVertexId(j, p.getVertexId(count - 1 - j));
      }
    } else {
      for (int j = 0; j < count; ++j) {
        out.setBoundaryPlaneId(j, p.getBoundaryPlaneId(j));
        out.setVertexId(j, p.getVertexId(count - 1 - j));
      }
    }
    boundaryPolygonIdsOut.pushBack(created);
  }
  geomOut.recomputeVerticesCache(0);
}
