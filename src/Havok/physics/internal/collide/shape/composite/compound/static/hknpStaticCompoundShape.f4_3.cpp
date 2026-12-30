// Functions of Havok/physics/internal/collide/shape/composite/compound/static/hknpStaticCompoundShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpSparseCompactMap.h"
#include "types/hknpCompositeShape.h"
#include "types/hknpShapeSignals.h"

// @f4 0x141543740  Havok/physics/internal/collide/shape/composite/compound/static/hknpStaticCompoundShape.cpp:27
#pragma push_macro("g_vectorfConstants")
#define g_vectorfConstants g_vectorfConstants_2
namespace hkcdDynamicTree {
template <class Index> struct CodecRaw {
    hkAabb m_aabb;
    Index m_parent, m_children[2];
    void setChild(int side, Index value) { m_children[side] = value; }
    unsigned isInternal() const { return static_cast<unsigned>(m_children[0]); }
    void setAabb(const hkAabb &aabb) { m_aabb = aabb; }
    Index getChild(int side) const { return m_children[side]; }
    void include(const hkAabb &box) { m_aabb.includeAabb(box); }
    void getAabb(hkAabb &out) const { out = m_aabb; }
};
struct CodecRawUlong : CodecRaw<hkUlong> {};
struct AnisotropicMetric {
    struct MetricData {
        hkVector4f m_center, m_extent;
    };
    template <class Node>
    int metricSelect(const MetricData &, const Node *__restrict, const Node *__restrict) const;
};
template <class Node>
inline int AnisotropicMetric::metricSelect(const MetricData &metricData, const Node *__restrict x,
                                           const Node *__restrict y) const {
    hkVector4f cx, ex, cy, ey;
    hkAabb xAabb, yAabb;
    x->getAabb(xAabb);
    y->getAabb(yAabb);
    xAabb.getCenter2(cx);
    xAabb.getExtents(ex);
    cx.sub(metricData.m_center);
    ex.add(metricData.m_extent);
    yAabb.getCenter2(cy);
    yAabb.getExtents(ey);
    cy.sub(metricData.m_center);
    ey.add(metricData.m_extent);
    const hkSimdFloat32 xCost = cx.lengthSquared<3>() * ex.horizontalAdd<3>();

    const hkSimdFloat32 yCost = cy.lengthSquared<3>() * ey.horizontalAdd<3>();
    return (xCost > yCost) ? 1 : 0;
}
template <int fixed, class Metric, class Node> struct DynamicStorage : Metric {
    hkArray<Node> m_nodes;
    hkUlong m_firstFree;
    hkResult reserveNodes(int);
    hkUlong allocateNode() {
        if (!m_firstFree)
            reserveNodes(1);
        hkUlong newNode = m_firstFree;
        // A free node stores its next link in the first word of the bounds.
        m_firstFree = reinterpret_cast<const hkUlong *>(&m_nodes[static_cast<int>(m_firstFree)])[0];
        return newNode;
    }
};
struct DynamicStoragePtr : DynamicStorage<0, AnisotropicMetric, CodecRawUlong> {};
template <class Storage> struct Tree : Storage {
    unsigned m_numLeaves, m_path;
    hkUlong m_root;

    CodecRawUlong *getNode(hkUlong index, bool = true) { return m_nodes.begin() + index; }
    hkUlong getIndex(const CodecRawUlong *n) const { return static_cast<hkUlong>(n - m_nodes.begin()); }

  protected:
    __forceinline void internalInsert(hkUlong leafIndex, hkUlong insertionPoint, const hkAabb &leafAabb) {
        if (insertionPoint) {
            hkUlong branchIndex = allocateNode();
            CodecRawUlong *sibling = getNode(insertionPoint);
            CodecRawUlong *newParent = getNode(branchIndex);
            while (sibling->isInternal()) {
                MetricData metric;
                metric.m_center.setAdd(leafAabb.m_max, leafAabb.m_min);
                metric.m_extent.setSub(leafAabb.m_max, leafAabb.m_min);
                CodecRawUlong *left = getNode(sibling->getChild(0)), *right = getNode(sibling->getChild(1));
                CodecRawUlong *children[2] = {left, right};
                sibling->include(leafAabb);
                sibling = children[metricSelect(metric, children[0], children[1])];
            }
            hkUlong parent = getIndex(newParent);
            if (sibling->m_parent) {
                hkUlong side = getNode(sibling->m_parent)->m_children[1] == getIndex(sibling);
                getNode(sibling->m_parent)->m_children[side] = parent;
            } else {
                m_root = parent;
            }
            newParent->m_parent = sibling->m_parent;
            newParent->m_children[0] = getIndex(sibling);
            newParent->m_children[1] = leafIndex;
            sibling->m_parent = parent;
            getNode(leafIndex)->m_parent = parent;
            hkAabb mergedAabb = sibling->m_aabb;
            mergedAabb.includeAabb(leafAabb);
            newParent->m_aabb = mergedAabb;
        } else {
            m_root = leafIndex;
            getNode(leafIndex)->m_parent = 0;
        }
    }
    __forceinline void internalInsert(hkUlong leafIndex, hkUlong insertionPoint) {
        const hkAabb leafAabb = getNode(leafIndex)->m_aabb;
        internalInsert(leafIndex, insertionPoint, leafAabb);
    }

  public:
    Tree() { clear(); }
    void clear() {
        m_nodes.clearAndDeallocate();
        m_firstFree = 0;
        m_root = 0;
        m_path = 0;
        m_numLeaves = 0;
    }
    void compactIndices();
    hkResult rebuildBranchSAH(hkUlong, hkBool, int, int);
    hkResult rebuildSAH(hkBool minimize = true, int bins = 32, int threshold = 16) {
        return rebuildBranchSAH(m_root, minimize, bins, threshold);
    }
    void rebuild() {
        if (rebuildSAH() == HK_SUCCESS)
            compactIndices();
    }
    template <class T> __forceinline hkUlong insert(const hkAabb &aabb, T data) {
        hkUlong leaf = allocateNode();
        CodecRawUlong *added = getNode(leaf);
        added->setChild(0, 0);
        added->setChild(1, static_cast<hkUlong>(data));
        added->setAabb(aabb);
        internalInsert(leaf, m_root);
        ++m_numLeaves;
        return leaf;
    }
};
}
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> DynamicTree;
namespace hkcdStaticTree {
struct Codec3Axis6 {
    hkUint8 m_xyz[3], m_hiData;
    hkUint16 m_loData;
    int getData() const { return m_loData | (m_hiData << 16); }
};
class DynamicStorage6 {
  public:
    hkArray<Codec3Axis6> m_nodes;
};
template <class Storage> class Tree : public Storage {
  public:
    hkAabb m_domain;
    Tree() { m_domain.setEmpty(); }
    template <class Dynamic> void convertFromDynamicTree(const Dynamic &);
};
class DefaultTreeStorage6 : public Tree<DynamicStorage6> {};
}
struct hknpShapeInstance {
    hkTransformf m_transform;
    hkVector4f m_scale;
    hkRefPtr<const hknpShape> m_shape;
    hkUint16 m_shapeTag, m_destructionTag;
    hkUint8 tagData[4];
    hkUint8 m_isFree;
    hkUint8 m_padding[25];
    void calculateAabb(hkAabb &) const;
    __forceinline void setLeafIndex(int leaf) { m_transform.getTranslation().setInt24W(leaf); }
};
template <class T> struct hkFreeListArrayElement {
    T m_pod;
};
template <class T, class Handle, int Growth, class Operations> struct hkFreeListArray {
    hkArray<hkFreeListArrayElement<T>> m_elements;
    int m_firstFree;
};
typedef hkHandle<short, 32767, struct hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;
class hknpCompoundShape : public hknpCompositeShape {
  protected:
    hkFreeListArray<hknpShapeInstance, hknpShapeInstanceId, 8, hknpShapeInstance> m_instances;
    hkAabb m_aabb;
    hkBool m_isMutable;
    hknpShapeSignals m_mutationSignals;
};
class hknpStaticCompoundShapeTree : public hkcdStaticTree::DefaultTreeStorage6 {};
struct hknpStaticCompoundShapeData : hkReferencedObject {
    hknpStaticCompoundShapeTree m_aabbTree;
};
class hknpStaticCompoundShape : public hknpCompoundShape {
    hknpStaticCompoundShapeData *m_boundingVolumeData;

  protected:
    void buildBoundingVolume();
    struct Iterator {
        const hknpStaticCompoundShape &shape;
        int index;
        Iterator(const hknpStaticCompoundShape &s) : shape(s), index(-1) { next(); }
        void next() {
            while (++index < shape.m_instances.m_elements.getSize())
                if (!shape.m_instances.m_elements[static_cast<short>(index)].m_pod.m_isFree)
                    return;
            index = -1;
        }
        short getIndex() const { return static_cast<short>(index); }
        const hknpShapeInstance &get() const { return shape.m_instances.m_elements[getIndex()].m_pod; }
    };
};
template <class T> class hkLocalArray : public hkArray<T> {
  public:
    __forceinline hkLocalArray(int capacity) {
        m_initialCapacity = capacity;
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    __forceinline ~hkLocalArray() {
        if (m_localMemory == this->m_data) {
            this->m_size = 0;
        }
        hkDeallocateStack(m_localMemory, m_initialCapacity);
    }

    T *m_localMemory;
    int m_initialCapacity;
};

static_assert(sizeof(hknpCompoundShape) == 192, "compound shape size");
static_assert(sizeof(hknpShapeInstance) == 128, "instance stride");
static_assert(sizeof(hknpStaticCompoundShapeData) == 64, "bounding volume data size");

// src: PC_PDB_2019 0x141543740
void hknpStaticCompoundShape::buildBoundingVolume() {
    m_boundingVolumeData = new hknpStaticCompoundShapeData;
    hknpStaticCompoundShapeTree &tree = m_boundingVolumeData->m_aabbTree;
    if (m_instances.m_elements.getSize() > 0) {
        DynamicTree dTree;
        dTree.reserveNodes(2 * m_instances.m_elements.getSize());
        int numInstances = 0;
        for (Iterator it(*this); it.index != -1; it.next()) {
            hkAabb aabb;
            it.get().calculateAabb(aabb);
            dTree.insert(aabb, it.getIndex());
            ++numInstances;
        }
        dTree.rebuild();
        tree.convertFromDynamicTree(dTree);
        hkLocalArray<int> leaves(numInstances);
        for (int i = 0, last = 0; i <= last; ++i) {
            const hkcdStaticTree::Codec3Axis6 &node = tree.m_nodes[i];
            if (node.m_hiData & 128) {
                int child = i + 2 * (((node.m_hiData & 127) << 16) | node.m_loData);
                last = hkMath::max2(last, child);
            } else
                leaves.pushBack(i);
        }
        for (int i = 0, count = leaves.getSize(); i < count; ++i) {
            int leaf = leaves[i];
            const hkcdStaticTree::Codec3Axis6 &node = tree.m_nodes[leaf];
            m_instances.m_elements[static_cast<short>(node.getData())].m_pod.setLeafIndex(leaf);
        }
    }
}
#pragma pop_macro("g_vectorfConstants")
