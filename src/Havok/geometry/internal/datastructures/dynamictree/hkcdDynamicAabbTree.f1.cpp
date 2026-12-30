// Functions of Havok/geometry/internal/datastructures/dynamictree/hkcdDynamicAabbTree in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f35840  Havok/geometry/internal/datastructures/dynamictree/hkcdDynamicAabbTree.cpp:80
namespace hkcdDynamicTree {

struct AnisotropicMetric {
    static int metricSelect(hkVector4fParameter extent, hkVector4fParameter center,
                            const hkAabb& aabbA, const hkAabb& aabbB) {
        hkAabb boxA = aabbA; hkAabb boxB = aabbB;
        hkVector4f sumA; sumA.setAdd(boxA.m_max, boxA.m_min); sumA.sub(center);
        hkVector4f extA; extA.setSub(boxA.m_max, boxA.m_min); extA.add(extent);
        hkVector4f sumB; sumB.setAdd(boxB.m_max, boxB.m_min); sumB.sub(center);
        hkVector4f extB; extB.setSub(boxB.m_max, boxB.m_min); extB.add(extent);
        hkSimdFloat32 costA = extA.horizontalAdd<3>() * sumA.lengthSquared<3>();
        hkSimdFloat32 costB = extB.horizontalAdd<3>() * sumB.lengthSquared<3>();
        return costA.isGreater(costB) ? 1 : 0;
    }
};

template <typename T>
struct CodecRaw {
    hkAabb m_aabb;
    hkUint32 m_parent;
    hkUint32 m_children[2];
};

struct CodecRawUint : public CodecRaw<unsigned int> {};

template <int N, typename Metric, typename Codec>
struct DynamicStorage : public Metric {
    hkArray<Codec, hkContainerHeapAllocator> m_nodes;
    hkUint32 m_firstFree;

    hkResult reserveNodes(int numNodes);

    hkUint32 getIndex(const Codec* node) const {
        return static_cast<hkUint32>(node - m_nodes.begin());
    }

    Codec* getNode(hkUint32 handle) {
        return m_nodes.begin() + handle;
    }

    void releaseNode(int handle) {
        *reinterpret_cast<hkUint32*>(&m_nodes[handle]) = m_firstFree;
        m_firstFree = static_cast<hkUint32>(handle);
    }

    hkUint32 allocateNode() {
        if (!m_firstFree) {
            reserveNodes(1);
        }
        hkUint32 handle = m_firstFree;
        m_firstFree = *reinterpret_cast<hkUint32*>(&m_nodes[static_cast<int>(handle)]);
        return handle;
    }
};

template <typename Codec>
struct DefaultDynamicStorage : public DynamicStorage<0, AnisotropicMetric, Codec> {};

struct DynamicStorage32 : public DefaultDynamicStorage<CodecRawUint> {};

template <typename Storage>
struct Tree : public Storage {
    hkUint32 m_numLeaves;
    hkUint32 m_path;
    hkUint32 m_root;
};

class DefaultTree48Storage : public Tree<DynamicStorage32> {};

} // namespace hkcdDynamicTree

class hkcdDynamicAabbTree : public hkReferencedObject {
public:
    void update(unsigned int handle, const hkAabb& aabb);

    hkBool m_shouldDeleteTree;
    void* m_treePtr;
};

// src: PC_PDB_2019 0x141f35840
void hkcdDynamicAabbTree::update(unsigned int handle, const hkAabb& aabb)
{
    hkcdDynamicTree::DefaultTree48Storage* tree = static_cast<hkcdDynamicTree::DefaultTree48Storage*>(m_treePtr);
    hkcdDynamicTree::CodecRawUint* nodes = tree->m_nodes.begin();
    int rootHandle = static_cast<int>(tree->m_root);
    hkAabb oldAabb = nodes[handle].m_aabb;

    if (handle != static_cast<unsigned int>(rootHandle)) {
        hkcdDynamicTree::CodecRawUint* parent = nodes + nodes[handle].m_parent;
        hkUint32 siblingHandle = parent->m_children[1 - (parent->m_children[1] == handle)];
        hkcdDynamicTree::CodecRawUint* sibling = nodes + siblingHandle;
        if (parent->m_parent) {
            sibling->m_parent = parent->m_parent;
            hkUint32 gpHandle = parent->m_parent;
            hkUint32 sibIdx = tree->getIndex(sibling);
            tree->m_nodes.begin()[gpHandle].m_children[tree->m_nodes.begin()[gpHandle].m_children[1] == nodes[handle].m_parent] = sibIdx;
            tree->releaseNode(static_cast<int>(nodes[handle].m_parent));

            hkcdDynamicTree::CodecRawUint* p = tree->getNode(sibling->m_parent);
            do {
                hkUint32 parentHandle = p->m_parent;
                hkUint32 curHandle = tree->getIndex(p);
                hkcdDynamicTree::CodecRawUint* cur = tree->getNode(curHandle);
                hkAabb combined = tree->getNode(cur->m_children[0])->m_aabb;
                combined.includeAabb(tree->getNode(cur->m_children[1])->m_aabb);
                cur->m_aabb = combined;
                hkVector4fComparison minOk = combined.m_min.lessEqual(oldAabb.m_min);
                hkVector4fComparison maxOk = oldAabb.m_max.lessEqual(combined.m_max);
                hkVector4fComparison both;
                both.setAnd(maxOk, minOk);
                if (both.allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
                    break;
                }
                p = parentHandle ? tree->getNode(parentHandle) : 0;
            } while (p);
        } else {
            tree->releaseNode(rootHandle);
            tree->m_root = tree->getIndex(sibling);
            sibling->m_parent = 0;
        }
    } else {
        tree->m_root = 0;
    }

    tree->m_nodes.begin()[handle].m_aabb = aabb;
    hkAabb leafAabb = tree->m_nodes.begin()[handle].m_aabb;

    hkUint32 curRoot = tree->m_root;
    if (curRoot) {
        hkUint32 newParentHandle = tree->allocateNode();
        hkcdDynamicTree::CodecRawUint* newParent = tree->getNode(newParentHandle);

        hkcdDynamicTree::CodecRawUint* node = tree->getNode(curRoot);
        hkUint32 child0 = node->m_children[0];
        if (child0) {
            hkVector4f center;
            center.setAdd(leafAabb.m_max, leafAabb.m_min);
            hkVector4f extent;
            extent.setSub(leafAabb.m_max, leafAabb.m_min);
            do {
                hkcdDynamicTree::CodecRawUint* children[2];
                children[0] = tree->getNode(child0);
                children[1] = tree->getNode(node->m_children[1]);
                node->m_aabb.includeAabb(leafAabb);
                node = children[hkcdDynamicTree::AnisotropicMetric::metricSelect(extent, center, children[0]->m_aabb, children[1]->m_aabb)];
                child0 = node->m_children[0];
            } while (child0);
        }

        hkUint32 npHandle = tree->getIndex(newParent);
        if (node->m_parent) {
            hkUint32 pHandle = node->m_parent;
            hkUint32 nodeHandle = tree->getIndex(node);
            tree->m_nodes.begin()[pHandle].m_children[tree->m_nodes.begin()[pHandle].m_children[1] == nodeHandle] = npHandle;
        } else {
            tree->m_root = npHandle;
        }
        newParent->m_parent = node->m_parent;
        newParent->m_children[0] = tree->getIndex(node);
        newParent->m_children[1] = handle;
        node->m_parent = npHandle;
        tree->m_nodes.begin()[handle].m_parent = npHandle;
        hkAabb newAabb = node->m_aabb;
        newAabb.includeAabb(leafAabb);
        newParent->m_aabb = newAabb;
    } else {
        tree->m_root = handle;
        tree->m_nodes.begin()[handle].m_parent = 0;
    }
}
