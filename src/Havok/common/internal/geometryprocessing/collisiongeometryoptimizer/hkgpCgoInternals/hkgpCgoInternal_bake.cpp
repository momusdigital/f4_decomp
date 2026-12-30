#include "hkPlanarPrelude.h"
#include "havok_base.h"
template <>
void hkArrayBase<hkVector4f>::_append(hkMemoryAllocator &, const hkVector4f *,
                                      int);
struct hkGeometry : public hkReferencedObject {
  struct Triangle {
    int m_a, m_b, m_c, m_material;
    void set(int a, int b, int c, int material) {
      m_a = a;
      m_b = b;
      m_c = c;
      m_material = material;
    }
  };
  hkArray<hkVector4f> m_vertices;
  hkArray<Triangle> m_triangles;
};
namespace hkTrait {
template <> struct IsPodType<hkGeometry::Triangle> : public TypeIsPod {};
} // namespace hkTrait
namespace hkgpIndexedMeshDefinitions {
struct IndexedMeshVertex {
  void *m_next, *m_prev;
  hkUlong m_index;
};
struct Triangle {
  Triangle *m_next, *m_prev;
  IndexedMeshVertex *m_vertices[3];
  char edgeState[36];
  int m_material;
};
} // namespace hkgpIndexedMeshDefinitions
struct hkgpIndexedMesh {
  typedef hkgpIndexedMeshDefinitions::Triangle Triangle;
  char vertices[48];
  Triangle *m_triangles;
  int m_numTriangles;
  struct TriangleIterator {
    Triangle *m_current;
    TriangleIterator(Triangle *t) : m_current(t) {}
    operator const TriangleIterator *() const { return m_current ? this : 0; }
    void operator++() { m_current = m_current->m_next; }
  };
};
class hkgpCgoInternal {
public:
  class ICustomMetric {
  public:
    virtual ~ICustomMetric();
    virtual void initialize();
    virtual void beforeBake();
  };
  char m_config[80];
  ICustomMetric *m_cstMetric;
  hkGeometry *m_geometry;
  hkgpIndexedMesh m_topology;
  void load(hkGeometry *);
  void bake();
};
// src: PC_PDB_2019 0x1419efa80
void hkgpCgoInternal::bake() {
  if (m_cstMetric)
    m_cstMetric->beforeBake();
  hkPointerMap<hkUlong, hkUlong> vertices;
  vertices.reserve(m_geometry->m_vertices.getSize());
  hkArray<hkVector4f> positions;
  positions.append(m_geometry->m_vertices);
  m_geometry->m_vertices.clearAndDeallocate();
  m_geometry->m_triangles.clearAndDeallocate();
  m_geometry->m_triangles.reserve(m_topology.m_numTriangles);
  for (hkgpIndexedMesh::TriangleIterator ti(m_topology.m_triangles); ti; ++ti) {
    hkGeometry::Triangle &t = m_geometry->m_triangles.expandOne();
    int vi[3] = {0, 0, 0};
    for (int j = 0; j < 3; ++j) {
      int old = (int)ti.m_current->m_vertices[j]->m_index;
      int index = (int)vertices.getWithDefault(old, -1);
      if (index < 0) {
        index = m_geometry->m_vertices.getSize();
        m_geometry->m_vertices.pushBack(positions[old]);
        vertices.insert(old, index);
      }
      vi[j] = index;
    }
    t.set(vi[0], vi[1], vi[2], ti.m_current->m_material);
  }
  load(m_geometry);
}
