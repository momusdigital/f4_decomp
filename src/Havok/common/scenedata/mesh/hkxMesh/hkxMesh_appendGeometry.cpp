#include "hkPlanarPrelude.h"
#include "havok_base.h"

struct hkGeometry : hkReferencedObject {
  struct Triangle {
    hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod &) const;
    int m_a, m_b, m_c, m_material;
  };
  hkArray<hkVector4f> m_vertices;
  hkArray<Triangle> m_triangles;
};
template <>
void hkArrayBase<hkVector4f>::_insertAt(hkMemoryAllocator &, int,
                                        hkVector4f const *, int);
template <>
void hkArrayBase<hkGeometry::Triangle>::_insertAt(hkMemoryAllocator &, int,
                                                  hkGeometry::Triangle const *,
                                                  int);
class hkxMaterial;
class hkxMeshSection : public hkReferencedObject {
public:
  hkReferencedObject *m_vertexBuffer;
  hkArray<hkReferencedObject *> m_indexBuffers;
  hkxMaterial *m_material;
  void appendGeometry(hkGeometry &, int);
};
class hkxMesh : public hkReferencedObject {
  hkArray<hkRefPtr<hkxMeshSection>> m_sections;

public:
  void appendGeometry(hkGeometry &, hkArray<hkxMaterial *> *) const;
};
// src: PC_PDB_2019 0x141a88240
void hkxMesh::appendGeometry(hkGeometry &geometryInOut,
                             hkArray<hkxMaterial *> *materialsInOut) const {
  int materialIndex = -1;
  for (int i = 0; i < m_sections.getSize(); ++i) {
    int vertexBase = geometryInOut.m_vertices.getSize();
    if (materialsInOut) {
      hkxMaterial *material = m_sections[i]->m_material;
      materialIndex = materialsInOut->indexOf(material);
      if (materialIndex == -1) {
        materialIndex = materialsInOut->getSize();
        materialsInOut->pushBack(material);
      }
    }
    hkGeometry sectionGeometry;
    m_sections[i]->appendGeometry(sectionGeometry, materialIndex);
    for (int j = 0; j < sectionGeometry.m_triangles.getSize(); ++j) {
      sectionGeometry.m_triangles[j].m_a += vertexBase;
      sectionGeometry.m_triangles[j].m_b += vertexBase;
      sectionGeometry.m_triangles[j].m_c += vertexBase;
    }
    geometryInOut.m_vertices.insertAt(vertexBase,
                                      sectionGeometry.m_vertices.begin(),
                                      sectionGeometry.m_vertices.getSize());
    geometryInOut.m_triangles.insertAt(geometryInOut.m_triangles.getSize(),
                                       sectionGeometry.m_triangles.begin(),
                                       sectionGeometry.m_triangles.getSize());
  }
}
