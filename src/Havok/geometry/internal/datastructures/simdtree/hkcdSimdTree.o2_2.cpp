// Functions of Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree in the original source (src: PDB 1.10.155).
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdSimdTree
#include "f4_common.h"
#include "hkPlanarPrelude.h"
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_hkcdSimdTree[16*4]; }

// @f4 0x141839340  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:1288
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hkcdDynamicSimdTree_getLeafAabb {
// This unit's copy of the comparison mask table.
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdSimdTree


struct hkcdSimdTree
{
	struct Node
	{
		hkVector4f m_lx;
		hkVector4f m_hx;
		hkVector4f m_ly;
		hkVector4f m_hy;
		hkVector4f m_lz;
		hkVector4f m_hz;
		hkUint32 m_data[4];

		__forceinline void getAabb(int i, hkAabb* __restrict aabb) const
		{
			aabb->m_min.set(m_lx.getComponent(i), m_ly.getComponent(i), m_lz.getComponent(i), hkSimdFloat32::getConstant<HK_QUADREAL_0>());
			aabb->m_max.set(m_hx.getComponent(i), m_hy.getComponent(i), m_hz.getComponent(i), hkSimdFloat32::getConstant<HK_QUADREAL_0>());
		}
	};

	hkUint8 m_pad00[0x08];
	Node* m_nodes;
	hkUint8 m_pad10[0x08];
};

struct hkcdDynamicSimdTree : public hkcdSimdTree
{
	struct Location
	{
		hkUint32 m_node : 30;
		hkUint32 m_slot : 2;
	};

	hkUint8 m_pad18[0x248 - 0x18];
	Location* m_leavesLocations;

	void getLeafAabb(int leaf, hkAabb* __restrict aabb) const;
};

// src: PC_PDB_2019 0x141839340
void hkcdDynamicSimdTree::getLeafAabb(int leaf, hkAabb* __restrict aabb) const
{
	const Location& location = m_leavesLocations[leaf];
	m_nodes[location.m_node].getAabb(location.m_slot, aabb);
}
}   // namespace ns_hkcdDynamicSimdTree_getLeafAabb
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141839a20  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:1382
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hkcdDynamicSimdTree_refitLeaf {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdSimdTree

struct hkcdFourAabb {
    hkVector4f m_lx, m_hx, m_ly, m_hy, m_lz, m_hz;

    __forceinline void setAabb(int lane, const hkAabb &box) {
        m_lx.setComponent(lane, box.m_min.getComponent<0>());
        m_hx.setComponent(lane, box.m_max.getComponent<0>());
        m_ly.setComponent(lane, box.m_min.getComponent<1>());
        m_hy.setComponent(lane, box.m_max.getComponent<1>());
        m_lz.setComponent(lane, box.m_min.getComponent<2>());
        m_hz.setComponent(lane, box.m_max.getComponent<2>());
    }
};

class hkcdSimdTree : public hkBaseObject {
public:
    struct TransposedAabb : hkcdFourAabb {};
    struct Node : hkcdFourAabb {
        hkUint32 m_data[4];
    };
    hkArray<Node> m_nodes;
};

class hkcdDynamicSimdTree : public hkcdSimdTree {
public:
    struct Location {
        unsigned m_node : 30;
        unsigned m_child : 2;

        bool isValid() const { return m_node != 0; }
    };

    hkInplaceArray<int, 64> m_freeLeaves, m_freeNodes;
    hkArray<Location> m_nodesParents, m_leavesLocations;

    int refitLeaf(int leaf, const hkAabb &aabb);

    __forceinline int refitBranch(int nodeIndex) {

        Location parentLocation = m_nodesParents[nodeIndex];
        if (parentLocation.isValid()) {

            Node *parent = &m_nodes.begin()[int(parentLocation.m_node)];
            do {
                const hkcdFourAabb current = *parent;
                const unsigned &childData = parent->m_data[parentLocation.m_child];
                const Node &child = m_nodes.begin()[int(childData >> 1)];

                TransposedAabb childCompoundT;
                hkcdFourAabb updatedParent;
                childCompoundT.m_lx.setAll(child.m_lx.horizontalMin<4>());
                hkVector4fComparison childMask;
                childMask.set(static_cast<hkVector4ComparisonMask::Mask>(1 << parentLocation.m_child));
                childCompoundT.m_hx.setAll(child.m_hx.horizontalMax<4>());
                childCompoundT.m_ly.setAll(child.m_ly.horizontalMin<4>());
                childCompoundT.m_hy.setAll(child.m_hy.horizontalMax<4>());
                childCompoundT.m_lz.setAll(child.m_lz.horizontalMin<4>());
                childCompoundT.m_hz.setAll(child.m_hz.horizontalMax<4>());
                updatedParent.m_lx.setSelect(childMask, childCompoundT.m_lx, current.m_lx);
                updatedParent.m_hx.setSelect(childMask, childCompoundT.m_hx, current.m_hx);
                updatedParent.m_ly.setSelect(childMask, childCompoundT.m_ly, current.m_ly);
                updatedParent.m_hy.setSelect(childMask, childCompoundT.m_hy, current.m_hy);
                updatedParent.m_lz.setSelect(childMask, childCompoundT.m_lz, current.m_lz);
                updatedParent.m_hz.setSelect(childMask, childCompoundT.m_hz, current.m_hz);

                hkVector4fComparison cx, cy, cz, cxy, cxyz;
                cx.setAnd(updatedParent.m_hx.equal(current.m_hx), updatedParent.m_lx.equal(current.m_lx));
                cy.setAnd(updatedParent.m_hy.equal(current.m_hy), updatedParent.m_ly.equal(current.m_ly));
                cz.setAnd(updatedParent.m_hz.equal(current.m_hz), updatedParent.m_lz.equal(current.m_lz));
                cxy.setAnd(cy, cx);
                cxyz.setAnd(cxy, cz);
                if (cxyz.allAreSet())
                    return parentLocation.m_node;

                parentLocation = m_nodesParents[int(parentLocation.m_node)];
                static_cast<hkcdFourAabb &>(*parent) = updatedParent;
                parent = &m_nodes.begin()[int(parentLocation.m_node)];
            } while (parentLocation.isValid());
        }
        return nodeIndex;
    }
};

// src: PC_PDB_2019 0x141839a20
int hkcdDynamicSimdTree::refitLeaf(int leaf, const hkAabb &aabb) {
    const Location location = m_leavesLocations[leaf];
    Node &node = m_nodes[location.m_node];
    node.setAabb(location.m_child, aabb);
    return refitBranch(location.m_node);
}
}   // namespace ns_hkcdDynamicSimdTree_refitLeaf
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141839da0  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:1391
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdDynamicSimdTree_refitAllLeaves {
#define g_vectorfConstants g_vectorfConstants_2
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdSimdTree

extern const int hkcdSimdTreeUtils_Tables_g_maskToBitCount[16];

static __forceinline int compactAndCount(const hkVector4fComparison &comp, const hkIntVector &values,
                                         hkIntVector &leaves) {
    hkIntVector compactedValues = values;
    hkVector4f sortKeys;
    sortKeys.load<4>(&hkVector4f::getConstant<HK_QUADREAL_8421>().m_quad.m128_f32[0]);
    sortKeys.zeroIfFalse(comp);
    {
        hkVector4f low, high, otherValues;
        hkIntVector otherIndices;
        low.setPermutation<hkVectorPermutation::XXZZ>(sortKeys);
        high.setPermutation<hkVectorPermutation::YYWW>(sortKeys);
        const hkVector4fComparison swap = low.less(high);
        otherIndices.setPermutation<hkVectorPermutation::YXWZ>(compactedValues);
        otherValues.setPermutation<hkVectorPermutation::YXWZ>(sortKeys);
        sortKeys.setSelect(swap, otherValues, sortKeys);
        compactedValues.setSelect(swap, otherIndices, compactedValues);
    }
    {
        hkVector4f low, high, otherValues;
        hkIntVector otherIndices;
        low.setPermutation<hkVectorPermutation::XYXY>(sortKeys);
        high.setPermutation<hkVectorPermutation::ZWZW>(sortKeys);
        const hkVector4fComparison swap = low.less(high);
        otherIndices.setPermutation<hkVectorPermutation::ZWXY>(compactedValues);
        otherValues.setPermutation<hkVectorPermutation::ZWXY>(sortKeys);
        sortKeys.setSelect(swap, otherValues, sortKeys);
        compactedValues.setSelect(swap, otherIndices, compactedValues);
    }
    {
        hkVector4f low, high;
        hkIntVector otherIndices;
        low.setPermutation<hkVectorPermutation::XYYW>(sortKeys);
        high.setPermutation<hkVectorPermutation::XZZW>(sortKeys);
        const hkVector4fComparison swap = low.less(high);
        otherIndices.setPermutation<hkVectorPermutation::XZYW>(compactedValues);
        compactedValues.setSelect(swap, otherIndices, compactedValues);
    }
    leaves = compactedValues;
    return hkcdSimdTreeUtils_Tables_g_maskToBitCount[comp.getMask()];
}
struct hkcdFourAabb {
    hkVector4f m_lx, m_hx, m_ly, m_hy, m_lz, m_hz;

    __forceinline void setAabb(int lane, const hkAabb &box) {
        m_lx.setComponent(lane, box.m_min.getComponent<0>());
        m_hx.setComponent(lane, box.m_max.getComponent<0>());
        m_ly.setComponent(lane, box.m_min.getComponent<1>());
        m_hy.setComponent(lane, box.m_max.getComponent<1>());
        m_lz.setComponent(lane, box.m_min.getComponent<2>());
        m_hz.setComponent(lane, box.m_max.getComponent<2>());
    }
};

class hkcdSimdTree : public hkBaseObject {
  public:
    struct TransposedAabb : hkcdFourAabb {};
    struct Node : hkcdFourAabb {
        hkUint32 m_data[4];
    };
    hkArray<Node> m_nodes;
};

class hkcdDynamicSimdTree : public hkcdSimdTree {
  public:
    struct AabbProvider {
        virtual ~AabbProvider();
        virtual void getAabbs(const int *leaves, int count, hkAabb *boxes) const = 0;
    };
    struct Location {
        unsigned m_node : 30;
        unsigned m_child : 2;

        bool isValid() const { return m_node != 0; }
    };

    hkInplaceArray<int, 64> m_freeLeaves, m_freeNodes;
    hkArray<Location> m_nodesParents, m_leavesLocations;

    int refitAllLeaves(int nodeIndex, const AabbProvider *aabbProvider, int *refitNodeOut);

    __forceinline int refitBranch(int nodeIndex) {

        Location parentLocation = m_nodesParents[nodeIndex];
        if (parentLocation.isValid()) {

            Node *parent = &m_nodes.begin()[int(parentLocation.m_node)];
            do {
                const hkcdFourAabb current = *parent;
                const unsigned &childData = parent->m_data[parentLocation.m_child];
                const Node &child = m_nodes.begin()[int(childData >> 1)];

                TransposedAabb childCompoundT;
                hkcdFourAabb updatedParent;
                const hkSimdFloat32 xMin = child.m_lx.horizontalMin<4>();
                hkVector4fComparison childMask;
                childMask.set(static_cast<hkVector4ComparisonMask::Mask>(1 << parentLocation.m_child));
                childCompoundT.m_lx.setAll(xMin);
                childCompoundT.m_hx.setAll(child.m_hx.horizontalMax<4>());
                childCompoundT.m_ly.setAll(child.m_ly.horizontalMin<4>());
                childCompoundT.m_hy.setAll(child.m_hy.horizontalMax<4>());
                childCompoundT.m_lz.setAll(child.m_lz.horizontalMin<4>());
                childCompoundT.m_hz.setAll(child.m_hz.horizontalMax<4>());
                updatedParent.m_lx.setSelect(childMask, childCompoundT.m_lx, current.m_lx);
                updatedParent.m_hx.setSelect(childMask, childCompoundT.m_hx, current.m_hx);
                updatedParent.m_ly.setSelect(childMask, childCompoundT.m_ly, current.m_ly);
                updatedParent.m_hy.setSelect(childMask, childCompoundT.m_hy, current.m_hy);
                updatedParent.m_lz.setSelect(childMask, childCompoundT.m_lz, current.m_lz);
                updatedParent.m_hz.setSelect(childMask, childCompoundT.m_hz, current.m_hz);

                hkVector4fComparison cx, cy, cz, cxy, cxyz;
                cx.setAnd(updatedParent.m_hx.equal(current.m_hx),
                          updatedParent.m_lx.equal(current.m_lx));
                cy.setAnd(updatedParent.m_hy.equal(current.m_hy),
                          updatedParent.m_ly.equal(current.m_ly));
                cz.setAnd(updatedParent.m_hz.equal(current.m_hz),
                          updatedParent.m_lz.equal(current.m_lz));
                cxy.setAnd(cy, cx);
                cxyz.setAnd(cxy, cz);
                if (cxyz.allAreSet())
                    return parentLocation.m_node;

                parentLocation = m_nodesParents[int(parentLocation.m_node)];
                static_cast<hkcdFourAabb &>(*parent) = updatedParent;
                parent = &m_nodes.begin()[int(parentLocation.m_node)];
            } while (parentLocation.isValid());
        }
        return nodeIndex;
    }
};
// src: PC_PDB_2019 0x141839da0
int hkcdDynamicSimdTree::refitAllLeaves(int nodeIndex, const AabbProvider *aabbProvider,
                                        int *refitNodeOut) {
    int refitRootBase;
    int &refitOut = refitNodeOut ? *refitNodeOut : refitRootBase;
    refitOut = 0;
    if (nodeIndex < 1)
        return 0;
    Node &node = m_nodes[nodeIndex];
    hkIntVector values, masks, leavesValues, leaves;
    values.load<4>(node.m_data);
    masks.setShiftLeft32<31>(values);
    leavesValues.setShiftRight32<1>(values);
    const hkVector4fComparison valid = masks.lessZeroS32();
    if (masks.equalZeroS32().allAreSet())
        return 0;
    int numLeaves = compactAndCount(valid, leavesValues, leaves);
    hkAabb aabbs[4];
    aabbProvider->getAabbs(leaves.m_quad.m128i_i32, numLeaves, aabbs);
    for (int i = 0; i < numLeaves; ++i)
        node.setAabb(m_leavesLocations[leaves.m_quad.m128i_i32[i]].m_child, aabbs[i]);
    refitOut = refitBranch(nodeIndex);
    return numLeaves;
}
}   // namespace ns_hkcdDynamicSimdTree_refitAllLeaves
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141846ac0  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:606
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hkcdSimdTreeUtils_Build_createChildren {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdSimdTree

struct hkcdFourAabb {
  hkVector4f m_lx, m_hx, m_ly, m_hy, m_lz, m_hz;
};
struct hkcdSimdTree {
  struct Node : hkcdFourAabb {
    hkUint32 m_data[4];
  };
  struct IParallelBuild;
  struct BuildContext {
    virtual ~BuildContext();
    IParallelBuild *m_parallel;
    int m_numLevelToUnfold, m_log2ClusterSize, m_singlePassThreshold;
    bool m_refitOnly;
    hkArray<hkVector4f> m_points;
  };
};
namespace hkcdSimdTreeUtils {
struct Build {
  struct Range {
    int m_origin, m_size, m_root;
  };
  static void createChildren(const hkcdSimdTree::BuildContext &, const Range *, int,
                             const hkcdSimdTree::Node *, hkcdSimdTree::Node *__restrict,
                             hkcdSimdTree::Node *__restrict &, Range *__restrict, int &);
};
} // namespace hkcdSimdTreeUtils
extern const hkVector4ComparisonMask::Mask hkcdSimdTreeUtils_Build_createChildren_masks_cst[];
extern const hkIntVector g_intVectorConstants_1_0;
extern const hkIntVector g_intVectorConstants_2_0;

// src: PC_PDB_2019 0x141846ac0
void hkcdSimdTreeUtils::Build::createChildren(const hkcdSimdTree::BuildContext &context,
                                              const Range *subRanges, int numSubRanges,
                                              const hkcdSimdTree::Node *nodeBase,
                                              hkcdSimdTree::Node *__restrict root,
                                              hkcdSimdTree::Node *__restrict &children,
                                              Range *__restrict rangeStack, int &stackSize) {

  const int log2ClusterSize = context.m_log2ClusterSize;
  const int clusterSize = 1 << log2ClusterSize;
  const hkVector4f *points = context.m_points.begin();
  hkIntVector rootData;
  rootData.setZero();
  for (int i = 0; i < numSubRanges; ++i) {
    const Range &range = subRanges[i];
    int subRangeSizeInClusters = (range.m_size + clusterSize - 1) >> log2ClusterSize;
    if (subRangeSizeInClusters > 1) {
      int childIndex = int(children - nodeBase);
      rootData.setComponent(i, childIndex << 1);
      if (subRangeSizeInClusters <= 4 && log2ClusterSize == 0) {
        hkIntVector data;
        data.set(points[range.m_origin].getInt24W(), points[range.m_origin + 1].getInt24W(),
                 points[range.m_origin + 2].getInt24W(), points[range.m_origin + 3].getInt24W());
        data.setShiftLeft32<1>(data);
        data.setOr(data, g_intVectorConstants_2_0);
        hkVector4fComparison mask;
        mask.set(hkcdSimdTreeUtils_Build_createChildren_masks_cst[range.m_size]);
        data.setSelect(mask, data, g_intVectorConstants_1_0);
        data.store<4>(children->m_data);
      } else {
        Range next = {range.m_origin, range.m_size, childIndex};
        rangeStack[stackSize++] = next;
      }
      ++children;
    } else {
      unsigned data = log2ClusterSize ? ((range.m_origin << log2ClusterSize) | (range.m_size - 1))
                                      : points[range.m_origin].getInt24W();
      rootData.setComponent(i, (data << 1) | 1);
    }
  }
  rootData.store<4>(root->m_data);
}
}   // namespace ns_hkcdSimdTreeUtils_Build_createChildren
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141846d30  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.cpp:664
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hkcdSimdTreeUtils_Build_createInternals {
// This unit's copy of the comparison mask table.
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdSimdTree


namespace hkcdSimdTree
{
	struct Node
	{
		hkVector4f m_bounds[6];
		hkUint32 m_data[4];
	};
}

namespace hkcdSimdTreeUtils
{
	struct Build
	{
		struct Range
		{
			__forceinline Range() {}
			__forceinline Range(int origin, int size, int root) : m_origin(origin), m_size(size), m_root(root) {}

			int m_origin;
			int m_size;
			int m_root;
		};

		static void createInternals(const Range* subRanges, int numSubRanges, const hkcdSimdTree::Node* nodeBase, hkcdSimdTree::Node* __restrict root, hkcdSimdTree::Node* __restrict& children, Range* __restrict rangeStack, int& stackSize);
	};
}

// src: PC_PDB_2019 0x141846d30
void hkcdSimdTreeUtils::Build::createInternals(const Range* subRanges, int numSubRanges, const hkcdSimdTree::Node* nodeBase, hkcdSimdTree::Node* __restrict root, hkcdSimdTree::Node* __restrict& children, Range* __restrict rangeStack, int& stackSize)
{
	hkIntVector rootData;
	rootData.setZero();
	for (int i = 0; i < numSubRanges; i++)
	{
		const int childIndex = int(children - nodeBase);
		rootData.setComponent(i, childIndex * 2);
		rangeStack[stackSize++] = Range(subRanges[i].m_origin, subRanges[i].m_size, childIndex);
		children++;
	}
	rootData.store<4>(root->m_data);
}
}   // namespace ns_hkcdSimdTreeUtils_Build_createInternals
#pragma pop_macro("HK_MASKTOCMP_F")
