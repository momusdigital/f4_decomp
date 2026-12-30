#define g_vectorfConstants g_vectorfConstants_2
#include "hkPlanarPrelude.h"

#include "havok_base.h"

template<> void hkArrayBase<int>::_append(hkMemoryAllocator&, const int*, int);

class hkFourTransposedPointsf;

class hkgpConvexHull;
class hkgpConvexHullImpl {
public:
  struct HullVertex {
    HullVertex *m_next;
    HullVertex *m_prev;
    hkVector4f m_source;
    int m_x[3];
    int m_id;
    int m_userData;
    int m_index;
  };
  struct HullTriangle {
    HullTriangle *m_next;
    HullTriangle *m_prev;
    HullVertex *m_vertices[3];
    hkUlong m_links[3];
    struct {
      int m_c[3];
      hkInt64 m_d;
      int m_index;
    } m_plane;
  };
  struct {
    hkBool m_allowLowerDimensions, m_alwaysComputeProjectionPlane;
    float m_minCosAngle;
    hkBool m_setSourceIndices, m_buildIndices, m_buildMassProperties,
        m_sortInputs, m_internalInputs, m_checkForDegeneratedMassProperties,
        m_ensurePlaneEnclosing;
  } m_config;
  hkgpConvexHull* m_hull;
  struct Mesh {
    void *vtable;
    int referenceInfo[2];
    struct VertexList {
      void *allocator;
      HullVertex *first;
      int count;
    } vertices;
    struct TriangleList {
      void *allocator;
      HullTriangle *first;
      int count;
    } triangles;
  } m_mesh;
  hkArray<HullVertex> m_pendings;
  hkArray<hkVector4f> m_planes;
  hkArray<hkFourTransposedPointsf> m_supportCache;
  hkVector4f m_centroids[2];
  hkAabb m_boundingBoxes[2];
  hkVector4f m_projectionAxis, m_projectionPlane, m_origin, m_scale, m_scaleInv;
  hkTransformf m_localTransform;
  hkVector4f m_inertia;
  hkMatrix3f m_inertiaMatrix;
  hkSimdFloat32 m_volume, m_surface;
  int m_dimensions, m_pid;
  unsigned m_uid;
  bool m_hasMassProperties, m_degeneratedMassProperties, m_hasIndexing;
  void generatePlanesPerVertex(hkArray<int>& startPlaneOffsetOut, hkArray<int>& planeIndicesOut) const;
};
extern const char str_Y_NightlyJobs_06_23_Mon_05_Source_Common[];
// src: PC_PDB_2019 0x141829dd0
void hkgpConvexHullImpl::generatePlanesPerVertex(hkArray<int>& startPlaneOffsetOut, hkArray<int>& planeIndicesOut) const {
  if (!m_hasIndexing) {
    char text[512];
    hkErrStream message(text, sizeof(text));
    message << "No index available (" << m_uid
            << ") hkgpConvexHull::buildIndices need to be called before this "
               "operation.";
    if (hkError::messageError(0x79f9d886, text, str_Y_NightlyJobs_06_23_Mon_05_Source_Common, 358))
      __debugbreak();
  }

  const int numVertices = m_mesh.vertices.count;
  hkArray<hkArray<int> > planesPerVertex;
  planesPerVertex.setSize(numVertices);
  for (const HullTriangle* triangle = m_mesh.triangles.first; triangle; triangle = triangle->m_next) {
    const int plane = triangle->m_plane.m_index;
    for (int i = 0; i < 3; ++i) {
      hkArray<int>& planes = planesPerVertex[triangle->m_vertices[i]->m_index];
      if (planes.indexOf(plane) < 0) planes.pushBack(plane);
    }
  }
  planeIndicesOut.clear();
  startPlaneOffsetOut.setSize(numVertices + 1);
  startPlaneOffsetOut[0] = 0;
  for (int i = 0; i < numVertices; ++i) {
    planeIndicesOut.append(planesPerVertex[i]);
    startPlaneOffsetOut[i + 1] = planeIndicesOut.getSize();
  }
}
