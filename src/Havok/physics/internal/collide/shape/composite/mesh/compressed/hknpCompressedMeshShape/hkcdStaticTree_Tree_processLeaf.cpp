#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hknpCollisionQueryContext.h"

extern const unsigned hknpShapeKeyPath_usedBitsMaskTable[];
namespace hknpCollisionQueryType {
enum Enum { AABB = 5 };
}
class hknpBody;
class hknpShape {};
class hknpWorld;
struct hknpBodyIdPair;
struct hknpShapeKeyMask : hkBaseObject {
  virtual void setShapeKeyEnabled(unsigned key, bool enabled);
  virtual bool commitChanges();
  virtual bool isShapeKeyEnabled(unsigned key) const;
};
struct hknpMaterialId {
  unsigned short m_value;
  hknpMaterialId() : m_value(0xffff) {}
  explicit hknpMaterialId(unsigned short v) : m_value(v) {}
};
struct hknpQueryFilterData {
  hknpMaterialId m_materialId;
  hkPadSpu<unsigned> m_collisionFilterInfo;
  hkPadSpu<hkUint64> m_userData;
};
struct hknpShapeQueryInfo {
  hkPadSpu<const hknpBody *> m_body;
  hkPadSpu<const hknpShape *> m_rootShape;
  hkPadSpu<const hknpShape *> m_parentShape;
  struct ShapeKeyPath {
    unsigned m_key;
    int m_size;
  } m_shapeKeyPath;
  hkPadSpu<const hkTransformf *> m_shapeToWorld;
  hkPadSpu<const hknpShapeKeyMask *> m_shapeKeyMask;
};
struct hknpCollisionFilter : hkReferencedObject {
  struct FilterInput {
    FilterInput() {
      m_filterData.m_materialId = hknpMaterialId(0xffff);
      m_filterData.m_collisionFilterInfo = 0;
      m_filterData.m_userData = 0;
    }
    hknpQueryFilterData m_filterData;
    const hknpBody *m_body;
    const hknpShape *m_rootShape;
    const hknpShape *m_parentShape;
    unsigned m_shapeKey;
    const hknpShape *m_shape;
  };
  virtual int filterBodyPairs(const hknpWorld &world, hknpBodyIdPair *pairs,
                              int numPairs) const;
  virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum type,
                                  bool swapped, const FilterInput &a,
                                  const FilterInput &b) const;
};
struct hknpShapeTagCodec : hkReferencedObject {
  virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum,
                                         const hknpBody *, const hknpShape *,
                                         hknpQueryFilterData *) const;
  virtual void decode(unsigned short tag, hknpCollisionQueryType::Enum type,
                      const hknpBody *body, const hknpShape *root,
                      const hknpShape *parent, unsigned key,
                      const hknpShape *child, hknpQueryFilterData *data) const;
};
struct hknpAabbQuery {
  const hknpCollisionFilter *m_filter;
  hknpQueryFilterData m_filterData;
};
class hknpCompressedMeshShape : public hknpShape {
public:
  char m_shapeData[0x68];
  struct {
    hkArray<unsigned> m_words;
    int m_numBits;
    bool get(int i) const {
      return ((m_words.begin()[hkLong(int(i)) >> 5] >> (i & 31)) & 1) != 0;
    }
  } m_quadIsFlat;
};
namespace hkcdStaticTree {
struct Codec3Axis4 {
  unsigned char m_xyz[3], m_data;
};
class DynamicStorage4 {};
template <class Storage> class Tree {
public:
  struct Slot {
    hkAabb m_aabb;
    int m_index;
  };
  struct NodeContext : Slot {
    const Codec3Axis4 *m_node;
  };
  template <class Query>
  void processLeaf(Query &q, const NodeContext &leaf) const;
};
} // namespace hkcdStaticTree
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4> Tree4;
class hkcdStaticMeshTreeBase {
public:
  char m_volumeTree[0x30];
  int m_numPrimitiveKeys, m_bitsPerKey;
  struct Section {
    char m_geometry[0x54];
    unsigned m_dataRuns;
  };
  struct Primitive {
    unsigned char m_indices[4];
  };
};
struct hknpCompressedMeshShapeTreeDataRun {
  unsigned short m_value;
  unsigned char m_index, m_count;
};
struct MeshDecoder {
  hkVector4f m_sharedParms[2], m_packedParms[2];
  const hkcdStaticMeshTreeBase *m_mesh;
  const hkcdStaticMeshTreeBase::Section *m_section;
  const hkcdStaticMeshTreeBase::Primitive *m_primitives;
  const void *m_packedVertices, *m_sharedVertices, *m_sharedVerticesIndex;
  const hknpCompressedMeshShapeTreeDataRun *m_primitiveDataRuns;
  int m_firstSharedIndex, m_sectionIndex, m_nodeSectionIndex;
};
class hkcdSimdTree {
public:
  struct LeafCollector {
    virtual ~LeafCollector() {}
    virtual void addLeaves(const unsigned *leaves, int count) = 0;
  };
};
class hknpCompressedMeshShapeInternals {
public:
  struct BaseUnaryQuery {
    MeshDecoder m_decoder;
    int m_bitsShift;
    const void *m_mask;
  };
  template <class Collector>
  struct AabbOverlaps : hkcdSimdTree::LeafCollector, BaseUnaryQuery {
    hknpCollisionQueryContext *m_queryContext;
    const hknpAabbQuery *m_query;
    const hknpShapeQueryInfo *m_queryShapeInfo;
    const hknpCompressedMeshShape *m_targetShape;
    const hknpShapeQueryInfo *m_targetShapeInfo;
    const hknpShapeTagCodec *m_shapeTagCodec;
    const hknpQueryFilterData *m_targetShapeFilterData;
    Collector *m_collector;

    unsigned processLeafNmp(const Tree4::NodeContext &leaf, hkAabb *nmpAabb);
  };
};
typedef hknpCompressedMeshShapeInternals::AabbOverlaps<hkArray<unsigned>>
    MeshQuery;
namespace hkcdTreeQueriesStacks {
template <int N, class Slot> struct Dynamic {};
} // namespace hkcdTreeQueriesStacks
template <template <int, class> class Stack, int N, int Flags>
struct hkcdTreeQueries {
  template <class Q> struct AabbOverlapsNearMissAabbWrapper {
    Q &m_query;
    hkAabb m_aabb;
    template <class Leaf> void processLeaf(const Leaf &leaf);
  };
};
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> Queries;
typedef Queries::AabbOverlapsNearMissAabbWrapper<MeshQuery> OverlapWrapper;
// src: PC_PDB_2019 0x14159eb30
template <>
template <>
void Tree4::processLeaf<OverlapWrapper>(OverlapWrapper &wrapper,
                                        const NodeContext &leaf) const {
  MeshQuery &q = wrapper.m_query;
  unsigned index = leaf.m_node->m_data >> 1;
  const hkcdStaticMeshTreeBase::Primitive &primitive =
      q.m_decoder.m_primitives[index];
  int d = primitive.m_indices[3], c = primitive.m_indices[2],
      b = primitive.m_indices[1];
  int type;
  if (d == c)
    type = c == b ? 3 : 1;
  else {
    if (primitive.m_indices[0] == 0xde && b == 0xad && c == 0xde && d == b)
      return;
    type = 2;
  }
  unsigned primitiveKey =
      (unsigned(q.m_decoder.m_sectionIndex) << 8) | (index * 2);
  int count = 1;
  if (type == 2 && (!q.m_targetShape->m_quadIsFlat.m_numBits ||
                    !q.m_targetShape->m_quadIsFlat.get(primitiveKey >> 1)))
    count = 2;
  for (int i = 0; i < count; ++i, ++primitiveKey) {
    unsigned subKey = primitiveKey;
    if (q.m_targetShapeInfo->m_shapeKeyMask &&
        !q.m_targetShapeInfo->m_shapeKeyMask->isShapeKeyEnabled(
            subKey << q.m_bitsShift))
      continue;
    const hknpShapeQueryInfo &target = *q.m_targetShapeInfo;
    int newSize =
        target.m_shapeKeyPath.m_size + q.m_decoder.m_mesh->m_bitsPerKey;
    unsigned key = (((subKey + 1) << (sizeof(unsigned) * 8 - newSize)) - 1) |
                   (hknpShapeKeyPath_usedBitsMaskTable[target.m_shapeKeyPath.m_size] &
                    target.m_shapeKeyPath.m_key);
    if (q.m_queryContext->m_shapeTagCodec) {
      const hknpShapeTagCodec *codec = q.m_shapeTagCodec;
      const hknpCompressedMeshShapeTreeDataRun *runs =
          q.m_decoder.m_primitiveDataRuns;
      const hknpCompressedMeshShapeTreeDataRun *found = 0;
      int lo = 0, hi = (q.m_decoder.m_section->m_dataRuns & 255) - 1;
      int span;
      while ((span = hi - lo + 1) > 4) {
        int mid = (lo + hi) >> 1;
        const hknpCompressedMeshShapeTreeDataRun &run = runs[mid];
        int offset = index - run.m_index;
        if (offset >= 0) {
          if (offset < run.m_count) {
            found = runs + mid;
            goto haveRun;
          }
          lo = mid + 1;
        } else
          hi = mid;
      }
      {
        const hknpCompressedMeshShapeTreeDataRun *run = runs + lo;
        for (int j = 0; j < span; ++j, ++run) {
          int offset = index - run->m_index;
          if (offset >= 0 && offset < run->m_count) {
            found = run;
            break;
          }
        }
      }
    haveRun:
      unsigned short tag = found->m_value;
      hknpQueryFilterData data = *q.m_targetShapeFilterData;
      codec->decode(
          tag, hknpCollisionQueryType::AABB, q.m_targetShapeInfo->m_body,
          q.m_targetShapeInfo->m_rootShape, q.m_targetShape, key, 0, &data);
      const hknpCollisionFilter *filter = q.m_query->m_filter;
      if (filter) {
        hknpCollisionFilter::FilterInput a;
        a.m_filterData.m_materialId = q.m_query->m_filterData.m_materialId;
        a.m_filterData.m_collisionFilterInfo =
            q.m_query->m_filterData.m_collisionFilterInfo;
        a.m_filterData.m_userData = q.m_query->m_filterData.m_userData;
        a.m_body = q.m_queryShapeInfo->m_body;
        a.m_rootShape = q.m_queryShapeInfo->m_rootShape;
        a.m_parentShape = q.m_queryShapeInfo->m_parentShape;
        a.m_shapeKey = q.m_queryShapeInfo->m_shapeKeyPath.m_key;
        a.m_shape = 0;
        hknpCollisionFilter::FilterInput b;
        b.m_filterData.m_materialId = data.m_materialId;
        b.m_filterData.m_collisionFilterInfo = data.m_collisionFilterInfo;
        b.m_filterData.m_userData = data.m_userData;
        b.m_body = q.m_targetShapeInfo->m_body;
        b.m_rootShape = q.m_targetShapeInfo->m_rootShape;
        b.m_shapeKey = key;
        b.m_parentShape = q.m_targetShape;
        b.m_shape = 0;
        if (!q.m_query->m_filter->isCollisionEnabled(
                hknpCollisionQueryType::AABB, true, a, b))
          continue;
      }
    }
    q.m_collector->pushBack(key);
  }
}
