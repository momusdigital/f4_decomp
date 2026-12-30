// Functions of Havok/common/internal/geometryprocessing/collisiongeometryoptimizer/hkgpCgo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/_RTL_CRITICAL_SECTION.h"

// @f4 0x14197de40  Havok/common/internal/geometryprocessing/collisiongeometryoptimizer/hkgpCgo.cpp:14
namespace ns_hkgpCgo_optimize {
struct hkGeometry;
class hkgpCgoInternal;
struct hkgpCgo {
  struct ClusterData;
  struct IProgress {
    virtual ~IProgress();
    virtual bool step(const hkgpCgoInternal &, float, int, int) = 0;
  };
  struct Config {
    int m_semantic, m_combinator;
    float m_maxDistance, m_maxShrink, m_maxAngle, m_minEdgeRatio,
        m_maxAngleDrift;
    float m_weldDistance, m_updateThreshold, m_degenerateTolerance;
    int m_maxVertices;
    hkBool m_inverseOrientation, m_proportionalShrinking, m_multiPass,
        m_multiThreaded;
    hkBool m_protectNakedBoundaries, m_protectMaterialBoundaries,
        m_decimateComponents;
    void *m_tracker;
    int m_solverAccuracy;
    float m_minDistance, m_minConvergence;
    hkBool m_project, m_buildClusters, m_useAccumulatedError, m_useLegacySolver;
  };
  static void optimize(const Config &, hkGeometry &, IProgress *,
                       hkArray<ClusterData> *);
};

struct hkGeometry : hkReferencedObject {
  struct Triangle {
    int a, b, c, material;
  };
  hkArray<hkVector4f> m_vertices;
  hkArray<Triangle> m_triangles;
};
class hkgpCgoInternal {
public:
  hkgpCgo::Config m_config;
  struct EdgeInfo {
    char m_geometry[32];
    float m_error;
  };
  void *m_cstMetric;
  hkGeometry *m_geometry;
  struct MeshList {
    void *first, *last;
    int count;
  };
  struct IndexedMesh {
    void *vtable, *allocator;
    MeshList vertices, triangles;
    char edgeMapAndSets[80];
  } m_topology;
  struct VertexInfo;
  struct TriangleInfo;
  struct Set;
  hkArray<VertexInfo> m_vertices;
  hkArray<TriangleInfo> m_triangles;
  hkArray<EdgeInfo> m_edgesStorage;
  struct EdgeTree {
    hkArray<void *> nodes;
    hkVector4f bounds[2];
  } m_edgesTree;
  hkArray<EdgeInfo *> m_invalidEdges;
  hkArray<Set> m_sets;
  struct JobQueue {
    char queueState[168];
  } m_jobQueue;
  struct CriticalSection {
    char section[40];
  } m_lock;
  hkgpCgoInternal();
  ~hkgpCgoInternal();
  void load(hkGeometry *);
  void analyze(hkArray<hkgpCgo::ClusterData> &) const;
  EdgeInfo *getBestEdge();
  bool collapseEdge(EdgeInfo *);
  bool update();
  void bake();
};
// src: PC_PDB_2019 0x14197de40
void hkgpCgo::optimize(const hkgpCgo::Config &config, hkGeometry &geometry,
                       IProgress *progress, hkArray<ClusterData> *clusters) {
  bool first = true, repeat = true;
  while (repeat) {
    int count = geometry.m_triangles.getSize();
    hkgpCgoInternal cgo;
    cgo.m_config = config;
    cgo.load(&geometry);
    if (first && clusters)
      cgo.analyze(*clusters);
    repeat = false;
    first = false;
    while (cgo.getBestEdge() &&
           cgo.getBestEdge()->m_error < config.m_maxDistance &&
           cgo.m_topology.vertices.count > config.m_maxVertices) {
      float previous = cgo.getBestEdge()->m_error;
      while (cgo.getBestEdge() &&
             cgo.getBestEdge()->m_error < config.m_maxDistance &&
             cgo.m_topology.vertices.count > config.m_maxVertices) {
        if (progress && !progress->step(cgo, cgo.getBestEdge()->m_error,
                                        cgo.m_topology.vertices.count,
                                        cgo.m_triangles.getSize()))
          break;
        cgo.collapseEdge(cgo.getBestEdge());
        if (cgo.getBestEdge()) {
          float next = cgo.getBestEdge()->m_error;
          if (config.m_updateThreshold > 0 &&
              next - previous > config.m_updateThreshold)
            break;
          previous = next;
        }
      }
      cgo.update();
    }
    cgo.bake();
    if (geometry.m_triangles.getSize() < count && config.m_multiPass)
      repeat = true;
  }
}
}   // namespace ns_hkgpCgo_optimize

// @f4 0x14197e8c0  Havok/common/internal/geometryprocessing/collisiongeometryoptimizer/hkgpCgoInternals.h:230
namespace ns_hkgpCgoInternal_dtor {
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION *);
class hkCriticalSection {
  char m_section[40];
public:
  ~hkCriticalSection() { DeleteCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_section)); }
};
class hkgpJobQueue { char m_jobState[168]; public: ~hkgpJobQueue(); };
class hkgpIndexedMesh { char m_meshState[136]; public: virtual ~hkgpIndexedMesh(); };
class hkgpCgoInternal {
public:
  struct VertexInfo { char m_vertexState[64]; ~VertexInfo(); };
  struct TriangleInfo { hkVector4f m_plane; char m_edgeState[48]; };
  struct EdgeInfo { char m_edgeState[48]; };
  struct TreeNode { char m_nodeState[24]; };
  struct Set { void *m_data; };
  char m_config[80];
  void *m_cstMetric, *m_geometry;
  hkgpIndexedMesh m_topology;
  hkArray<VertexInfo> m_vertices;
  hkArray<TriangleInfo> m_triangles;
  hkArray<EdgeInfo> m_edgesStorage;
  struct EdgeTree { hkArray<TreeNode> m_nodes; char m_treeState[32]; } m_edgesTree;
  hkArray<EdgeInfo *> m_invalidEdges;
  hkArray<Set> m_sets;
  hkgpJobQueue m_jobQueue;
  hkCriticalSection m_lock;
  void reset();
  ~hkgpCgoInternal();
};
// src: PC_PDB_2019 0x14197e8c0
hkgpCgoInternal::~hkgpCgoInternal() { reset(); }
}   // namespace ns_hkgpCgoInternal_dtor
