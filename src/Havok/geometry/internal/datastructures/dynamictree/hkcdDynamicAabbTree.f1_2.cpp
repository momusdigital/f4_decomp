// Functions of Havok/geometry/internal/datastructures/dynamictree/hkcdDynamicAabbTree in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f3b620  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.inl:1118
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
// src: rebuilt from the listing and PDB layouts
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

namespace hkcdDynamicTree {
    template<class T0> struct Tree;
    template<class T0> struct CodecRaw;
    template<class T0> struct DefaultDynamicStorage;
    template<int V0, class T1, class T2> struct DynamicStorage;
    struct AnisotropicMetric;
    struct CodecRawUint;
    struct DynamicStorage32;
    template<> struct CodecRaw<unsigned int>
    {
        hkAabb m_aabb;   // 0x0
        unsigned int m_parent;   // 0x20
        unsigned int m_children[2];   // 0x24
    };
    struct CodecRawUint : public hkcdDynamicTree::CodecRaw<unsigned int>
    {
    };
    struct AnisotropicMetric
    {
    };
    template<> struct DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUint> : public hkcdDynamicTree::AnisotropicMetric
    {
        hkArray<hkcdDynamicTree::CodecRawUint,hkContainerHeapAllocator> m_nodes;   // 0x0
        unsigned int m_firstFree;   // 0x10
    };
    template<> struct DefaultDynamicStorage<hkcdDynamicTree::CodecRawUint> : public hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUint>
    {
    };
    struct DynamicStorage32 : public hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecRawUint>
    {
    };
    template<> struct Tree<hkcdDynamicTree::DynamicStorage32> : public hkcdDynamicTree::DynamicStorage32
    {
    protected:
        unsigned int internalRemove(unsigned int leafIndex, hkAabb const & aabb);   // the target
    public:
        unsigned int m_numLeaves;   // 0x18
        unsigned int m_path;   // 0x1c
        unsigned int m_root;   // 0x20
    };
}

namespace hkcdDynamicTree {
typedef Tree<DynamicStorage32> PtrTree;
typedef CodecRawUint Node;

static inline Node* getNode(PtrTree* t, unsigned int i) { return t->m_nodes.begin() + i; }
static inline unsigned int getIndex(PtrTree* t, const Node* n) { return (unsigned int)(n - t->m_nodes.begin()); }
static inline void releaseNode(PtrTree* t, unsigned int i) {
    *reinterpret_cast<unsigned int*>(&t->m_nodes[(int)i]) = t->m_firstFree;
    t->m_firstFree = i;
}
static inline int internalIndex(PtrTree* t, unsigned int parent, unsigned int child) {
    return getNode(t, parent)->m_children[1] == child;
}
static inline void replaceChild(PtrTree* t, unsigned int parent, unsigned int oldChild, unsigned int newChild) {
    getNode(t, parent)->m_children[internalIndex(t, parent, oldChild)] = newChild;
}
static inline hkBool32 updateAabbFromChildrenAndCheckContainement(PtrTree* t, unsigned int index, const hkAabb& aabb) {
    Node* n = getNode(t, index);
    hkAabb u;
    u.m_min = getNode(t, n->m_children[0])->m_aabb.m_min;
    u.m_max = getNode(t, n->m_children[0])->m_aabb.m_max;
    const Node* c1 = getNode(t, n->m_children[1]);
    u.m_min.setMin(u.m_min, c1->m_aabb.m_min);
    u.m_max.setMax(u.m_max, c1->m_aabb.m_max);
    n->m_aabb = u;
    return u.contains(aabb);
}

// src: rebuilt from the listing and PDB layouts (hkcddynamictree.inl internalRemove)
unsigned int Tree<DynamicStorage32>::internalRemove(unsigned int leafIndex, const hkAabb& aabb) {
    PtrTree* t = this;
    if (leafIndex != m_root) {
        Node* leaf = getNode(t, leafIndex);
        Node* parent = getNode(t, leaf->m_parent);
        Node* sibling = getNode(t, parent->m_children[1 - internalIndex(t, leaf->m_parent, leafIndex)]);
        if (parent->m_parent) {
            sibling->m_parent = parent->m_parent;
            replaceChild(t, parent->m_parent, leaf->m_parent, getIndex(t, sibling));
            releaseNode(t, leaf->m_parent);
            parent = getNode(t, sibling->m_parent);
            do {
                unsigned int newParent = parent->m_parent;
                unsigned int index = getIndex(t, parent);
                if (updateAabbFromChildrenAndCheckContainement(t, index, aabb))
                    return index;
                parent = newParent ? getNode(t, newParent) : 0;
            } while (parent);
        } else {
            releaseNode(t, m_root);
            m_root = getIndex(t, sibling);
            sibling->m_parent = 0;
        }
    } else {
        m_root = 0;
    }
    return m_root;
}
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
