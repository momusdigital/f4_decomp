// Functions of Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree in the original source (src: PDB 1.10.155).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdSimdTree
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141847080  Havok/geometry/internal/types/hkcdFourAabb.inl:22
#pragma push_macro("HK_MASKTOCMP_F")
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdSimdTree
struct hkcdFourAabb {
    hkVector4f m_lx, m_hx, m_ly, m_hy, m_lz, m_hz;
    void getAabb(int index, hkAabb* __restrict aabb) const;
};
// src: PC_PDB_2019 0x141847080
void hkcdFourAabb::getAabb(int index, hkAabb* __restrict aabb) const {
    aabb->m_min.set(m_lx.getComponent(index), m_ly.getComponent(index), m_lz.getComponent(index), hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    aabb->m_max.set(m_hx.getComponent(index), m_hy.getComponent(index), m_hz.getComponent(index), hkSimdFloat32::getConstant<HK_QUADREAL_0>());
}

#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x1418474f0  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.inl:1482
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hkcdDynamicSimdTree_refitBranch {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdSimdTree
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdFourAabb {
    hkVector4f m_lx, m_hx, m_ly, m_hy, m_lz, m_hz;

    __forceinline void setSelect(hkVector4fComparisonParameter childMask,
                                 const hkcdFourAabb& childCompoundT,
                                 const hkcdFourAabb& current)
    {
        m_lx.setSelect(childMask, childCompoundT.m_lx, current.m_lx);
        m_hx.setSelect(childMask, childCompoundT.m_hx, current.m_hx);
        m_ly.setSelect(childMask, childCompoundT.m_ly, current.m_ly);
        m_hy.setSelect(childMask, childCompoundT.m_hy, current.m_hy);
        m_lz.setSelect(childMask, childCompoundT.m_lz, current.m_lz);
        m_hz.setSelect(childMask, childCompoundT.m_hz, current.m_hz);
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
    hkArray<Location> m_nodesParents;

    int refitBranch(int nodeIndex);
};

// src: PC_PDB_2019 0x1418474f0
int hkcdDynamicSimdTree::refitBranch(int nodeIndex)
{
    const Location* parents = m_nodesParents.begin();
    Location parentLocation = parents[nodeIndex];
    if (parentLocation.isValid()) {
        Node* nodes = m_nodes.begin();
        Node* parent = &nodes[int(parentLocation.m_node)];
        do {
            const hkcdFourAabb current = {
                parent->m_lx, parent->m_hx, parent->m_ly,
                parent->m_hy, parent->m_lz, parent->m_hz
            };
            const Node& child = nodes[int(parent->m_data[parentLocation.m_child] >> 1)];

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

            updatedParent.setSelect(childMask, childCompoundT, current);

            hkVector4fComparison cx, cy, cz, cxy, cxyz;
            cx.setAnd(updatedParent.m_lx.equal(current.m_lx), updatedParent.m_hx.equal(current.m_hx));
            cy.setAnd(updatedParent.m_hy.equal(current.m_hy), updatedParent.m_ly.equal(current.m_ly));
            cz.setAnd(updatedParent.m_hz.equal(current.m_hz), updatedParent.m_lz.equal(current.m_lz));
            cxy.setAnd(cx, cy);
            cxyz.setAnd(cxy, cz);
            if (cxyz.allAreSet())
                return parentLocation.m_node;

            parentLocation = parents[int(parentLocation.m_node)];
            static_cast<hkcdFourAabb&>(*parent) = updatedParent;
            parent = &nodes[int(parentLocation.m_node)];
        } while (parentLocation.isValid());
    }
    return nodeIndex;
}
}   // namespace ns_hkcdDynamicSimdTree_refitBranch
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
