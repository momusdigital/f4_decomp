// Functions of Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpCompressedMeshShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hknpQueryFilterData.h"
#include "types/hknpShapeKeyMask.h"

// @f4 0x14157c800  Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpCompressedMeshShape.cpp:346
struct hknpCompressedMeshShapeTree {
  char m_nodes[16];
  hkAabb m_domain;
  int m_numPrimitiveKeys, m_bitsPerKey;
};
struct hkcdSimdTree {
  struct Node {
    char bounds[112];
    __m128 lx, hx;
  };
  struct LeafCollector {
    virtual ~LeafCollector() {}
    virtual void addLeaves(const unsigned *, int) = 0;
  };
  int m_storage;
  Node *m_nodes;
};
struct hknpCompressedMeshShapeData {
  char m_reference[16];
  hknpCompressedMeshShapeTree m_tree;
  char m_sections[0xb0 - 0x10 - sizeof(hknpCompressedMeshShapeTree)];
  hkcdSimdTree m_simdTree;
};
struct hknpCollisionQueryContext {
  void *m_dispatcher, *m_shapeTagCodec;
};
struct hknpAabbQuery {
  char m_filter[32];
  hkAabb m_aabb;
};
struct hknpShapeQueryInfo {
  char m_shapeInfo[40];
  hknpShapeKeyMask* m_shapeKeyMask;
};
class hknpCompressedMeshShape {
  char m_shape[0x58];
  hknpCompressedMeshShapeData *m_data;

public:
  virtual void queryAabbImpl(hknpCollisionQueryContext *, const hknpAabbQuery &,
                             const hknpShapeQueryInfo &,
                             const hknpQueryFilterData &,
                             const hknpShapeQueryInfo &, hkArray<unsigned> *,
                             hkAabb *) const;
};
extern const __m128 hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint64;
struct MeshDecoder {
  __m128 m_sharedParms[2], m_packedParms[2];
  const hknpCompressedMeshShapeTree *m_mesh;
  const void *m_section, *m_primitives, *m_packedVertices, *m_sharedVertices,
      *m_sharedVerticesIndex, *m_primitiveDataRuns;
  int m_firstSharedIndex, m_sectionIndex, m_nodeSectionIndex;
  MeshDecoder() {
    m_sharedParms[0] = _mm_setzero_ps();
    m_sharedParms[1] = _mm_setzero_ps();
    m_packedParms[0] = _mm_setzero_ps();
    m_packedParms[1] = _mm_setzero_ps();
    m_mesh = 0;
    m_section = 0;
    m_primitives = 0;
    m_packedVertices = 0;
    m_sharedVertices = 0;
    m_sharedVerticesIndex = 0;
    m_primitiveDataRuns = 0;
    m_firstSharedIndex = 0;
    m_sectionIndex = -1;
    m_nodeSectionIndex = -1;
  }
  void initialize(const hknpCompressedMeshShapeTree &tree) {
    m_mesh = &tree;
    m_sharedParms[1] =
        _mm_sub_ps(tree.m_domain.m_max.m_quad, tree.m_domain.m_min.m_quad);
    m_sharedParms[0] = tree.m_domain.m_min.m_quad;
    m_sharedParms[1] = _mm_mul_ps(m_sharedParms[1], hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint64);
  }
};
class hknpCompressedMeshShapeInternals {
public:
  template <class T> struct AabbOverlaps : hkcdSimdTree::LeafCollector {
    MeshDecoder m_decoder;
    int m_bitsShift;
    void *m_mask;
    hknpCollisionQueryContext *m_queryContext;
    const hknpAabbQuery *m_query;
    const hknpShapeQueryInfo *m_queryShapeInfo;
    const hknpCompressedMeshShape *m_targetShape;
    const hknpShapeQueryInfo *m_targetShapeInfo;
    void *m_shapeTagCodec;
    const hknpQueryFilterData *m_targetShapeFilterData;
    T *m_collector;
    virtual void addLeaves(const unsigned *, int);
  };
};
typedef hknpCompressedMeshShapeInternals::AabbOverlaps<hkArray<unsigned>>
    MeshQuery;
extern void hkcdTreeQueries_aabbOverlapsNearMiss_hknpCompressedMeshShapeTree_hknpCompressedMeshShapeInternals_hkArray(const hknpCompressedMeshShapeTree &, const hkAabb &,
                          void *, hkAabb &);
extern void hkcdSimdTree_aabbOverlaps_OutOfLine(const hkcdSimdTree *, const hkAabb &, void *,
                          unsigned);
extern void hkcdTreeQueries_unary_hknpCompressedMeshShapeTree_hkArray(const hknpCompressedMeshShapeTree &, void *, void *);
struct TreeSlot {
  hkAabb m_bounds;
  int m_index;
};
template <class T> class hkLocalArray : public hkArray<T> {
  T *m_localMemory;
  int m_initialCapacity;

public:
  __forceinline hkLocalArray(int n) : m_initialCapacity(n) {
    this->m_data = n ? hkAllocateStack<T>(n) : 0;
    this->m_capacityAndFlags = n | this->DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data)
      this->clear();
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }
};
struct OverlapWrapper {
  MeshQuery &m_query;
  hkAabb m_aabb;
};
// src: PC_PDB_2019 0x14157c800
void hknpCompressedMeshShape::queryAabbImpl(
    hknpCollisionQueryContext *queryContext, const hknpAabbQuery &query,
    const hknpShapeQueryInfo &queryShapeInfo,
    const hknpQueryFilterData &targetShapeFilterData,
    const hknpShapeQueryInfo &targetShapeInfo, hkArray<unsigned> *hits,
    hkAabb *nmpInOut) const {
  MeshQuery cmsQuery;
  const hknpCompressedMeshShapeTree &tree = m_data->m_tree;
  cmsQuery.m_decoder.initialize(tree);
  cmsQuery.m_bitsShift = 32 - tree.m_bitsPerKey;
  cmsQuery.m_mask = targetShapeInfo.m_shapeKeyMask;
  cmsQuery.m_queryContext = queryContext;
  cmsQuery.m_query = &query;
  cmsQuery.m_queryShapeInfo = &queryShapeInfo;
  cmsQuery.m_targetShape = this;
  cmsQuery.m_targetShapeInfo = &targetShapeInfo;
  cmsQuery.m_shapeTagCodec = queryContext->m_shapeTagCodec;
  cmsQuery.m_targetShapeFilterData = &targetShapeFilterData;
  cmsQuery.m_collector = hits;
  if (nmpInOut)
    hkcdTreeQueries_aabbOverlapsNearMiss_hknpCompressedMeshShapeTree_hknpCompressedMeshShapeInternals_hkArray(tree, query.m_aabb, &cmsQuery, *nmpInOut);
  else if (_mm_movemask_ps(_mm_cmple_ps(m_data->m_simdTree.m_nodes->lx,
                                        m_data->m_simdTree.m_nodes->hx)))
    hkcdSimdTree_aabbOverlaps_OutOfLine(&m_data->m_simdTree, query.m_aabb, &cmsQuery, 1);
  else {
    OverlapWrapper wrapper = {cmsQuery, query.m_aabb};
    hkLocalArray<TreeSlot> stack(64);
    hkcdTreeQueries_unary_hknpCompressedMeshShapeTree_hkArray(tree, &stack, &wrapper);
  }
}

// @f4 0x1415e34a0  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.inl:833
namespace hkcdDynamicTree {
template <class Index> struct CodecRaw {
  hkAabb m_aabb;
  Index m_parent, m_children[2];
  const hkAabb &getAabb() const { return m_aabb; }
  Index getParent() const { return m_parent; }
  void setAabb(const hkAabb &bounds) { m_aabb = bounds; }
  void setParent(Index p) { m_parent = p; }
  void setChild(int i, Index v) { m_children[i] = v; }
  Index getChild(int i) const { return m_children[i]; }
  hkBool32 isInternal() const { return static_cast<hkBool32>(m_children[0]); }
};
struct CodecRawUlong : CodecRaw<hkUlong> {};
struct AnisotropicMetric {};
template <int Fixed, class Metric, class Node> struct DynamicStorage : Metric {
  hkArray<Node> m_nodes;
  hkUlong m_firstFree;
  hkResult reserveNodes(int);
  void releaseAll() {
    m_nodes.clearAndDeallocate();
    m_firstFree = 0;
  }
  hkUlong allocateNode() {
    if (!m_firstFree)
      reserveNodes(1);
    hkUlong result = m_firstFree;
    const Node &first = m_nodes[static_cast<int>(m_firstFree)];
    m_firstFree = *reinterpret_cast<const hkUlong *>(&first.m_aabb);
    return result;
  }
  void releaseNode(hkUlong id) {
    *reinterpret_cast<hkUlong *>(&m_nodes[static_cast<int>(id)]) = m_firstFree;
    m_firstFree = id;
  }
};
struct DynamicStoragePtr : DynamicStorage<0, AnisotropicMetric, CodecRawUlong> {
};
template <class Storage> struct Tree : Storage {
  unsigned m_numLeaves, m_path;
  hkUlong m_root;
  const CodecRawUlong *getNode(hkUlong index, bool useCache = true) const {
    return m_nodes.begin() + index;
  }
  CodecRawUlong *getNode(hkUlong index, bool useCache = true) {
    return m_nodes.begin() + index;
  }
  hkUlong nextLeftNode(hkUlong current, hkUlong root) {
    if (!current)
      return 0;
    if (getNode(current)->isInternal())
      return getNode(current)->m_children[0];
    hkUlong previous = current, parent = getNode(current)->m_parent;
    while (parent != root && getNode(parent)->m_children[1] == previous) {
      previous = parent;
      parent = getNode(previous)->m_parent;
    }
    hkUlong sibling = parent ? getNode(parent)->m_children[1] : previous;
    return parent == root && sibling == previous ? 0 : sibling;
  }
  __forceinline void collectNodes(hkUlong node, hkArray<hkUlong> &nodes) {
    if (node) {
      nodes.pushBack(node);
      if (getNode(node)->isInternal()) {
        for (hkUlong current = getNode(node)->m_children[0]; current;
             current = nextLeftNode(current, node))
          nodes.pushBack(current);
      }
    }
  }
  void cloneNode(hkUlong id, const CodecRawUlong &source) {
    hkAabb bounds = source.getAabb();
    CodecRawUlong *dest = getNode(id);
    hkUlong parent = source.getParent();
    hkUlong left = source.getChild(0);
    hkUlong right = source.getChild(1);
    dest->setAabb(bounds);
    dest->setParent(parent);
    dest->setChild(0, left);
    dest->setChild(1, right);
  }
  void clear() {
    Storage::releaseAll();
    m_root = 0;
    m_numLeaves = 0;
    m_path = 0;
  }
  void detachBranch(hkUlong node, hkUlong leafData, Tree &branchOut);
};
template <>
// src: PC_PDB_2019 0x1415e34a0
void Tree<DynamicStoragePtr>::detachBranch(hkUlong node, hkUlong leafData,
                                           Tree &branchOut) {
  branchOut.clear();
  hkArray<hkUlong> nodes;
  collectNodes(node, nodes);
  hkPointerMap<int, int> indexMap;
  indexMap.reserve(nodes.getSize());
  for (int i = 0; i < nodes.getSize(); ++i) {
    hkUlong oldIndex = nodes[i];
    hkUlong newIndex = branchOut.allocateNode();
    CodecRawUlong *nodePtr = getNode(oldIndex);
    int leaf = !nodePtr->isInternal();
    indexMap.insert(static_cast<int>(nodes[i]), static_cast<int>(newIndex));
    branchOut.cloneNode(newIndex, *nodePtr);
    branchOut.m_numLeaves += leaf;
    m_numLeaves -= leaf;
    if (i)
      releaseNode(oldIndex);
    else {
      ++m_numLeaves;
      nodePtr->setChild(1, leafData);
      nodePtr->setChild(0, 0);
      branchOut.m_root = newIndex;
    }
  }
  for (int i = 0; i < nodes.getSize(); ++i) {
    CodecRawUlong &n = *branchOut.getNode(
        indexMap.getValue(indexMap.findKey(static_cast<int>(nodes[i]))));
    n.setParent(indexMap.getWithDefault(static_cast<int>(n.getParent()), 0));
    if (n.isInternal()) {
      n.setChild(0, indexMap.getValue(
                        indexMap.findKey(static_cast<int>(n.getChild(0)))));
      n.setChild(1, indexMap.getValue(
                        indexMap.findKey(static_cast<int>(n.getChild(1)))));
    }
  }
}
} // namespace hkcdDynamicTree
