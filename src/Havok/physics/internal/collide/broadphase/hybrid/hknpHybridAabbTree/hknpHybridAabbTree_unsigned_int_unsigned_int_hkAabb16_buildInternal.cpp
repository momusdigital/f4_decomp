#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"

// hkAabb16::setExtents
void hkAabb16_setExtents(hkAabb16* result, const hkAabb16* aabbs, int count);

namespace hkAlgorithm {
    template<class T> class less {};
    template<class T, class L> void quickSortRecursive(T* array, int low, int high, L comparer);
    // src: PC_PDB_2019 0x141797aa0
    template<class T, class L> inline void quickSort(T* array, int count, L comparer) {
        if (count > 1) quickSortRecursive(array, 0, count - 1, comparer);
    }
}

static inline void getCenter(const hkAabb16& box, unsigned int* center) {
    center[0] = (box.m_max[0] >> 1) + (box.m_min[0] >> 1);
    center[1] = (box.m_max[1] >> 1) + (box.m_min[1] >> 1);
    center[2] = (box.m_max[2] >> 1) + (box.m_min[2] >> 1);
}
static inline void getExtent(const hkAabb16& box, unsigned int* extent) {
    for (int k = 0; k < 3; ++k) extent[k] = box.m_max[k] - box.m_min[k];
}
static inline void includePoint(hkAabb16& box, const unsigned int* point) {
    for (int k = 0; k < 3; ++k) {
        const unsigned short value = static_cast<unsigned short>(point[k]);
        box.m_max[k] = box.m_max[k] > value ? box.m_max[k] : value;
    }
    for (uint32_t k = 0; k < 3; ++k) {
        const unsigned short value = static_cast<unsigned short>(point[k]);
        box.m_min[k] = box.m_min[k] < value ? box.m_min[k] : value;
    }
}

// src: PC_PDB_2019 OptimizeStruct<unsigned int,unsigned int,hkAabb16>
static inline void setEmpty(hkAabb16& box) {
    box.m_min[0] = box.m_min[1] = box.m_min[2] = 0xffff;
    box.m_key = 0;
    box.m_max[0] = box.m_max[1] = box.m_max[2] = 0;
    box.m_key1 = 0;
}

static __forceinline int splitInto2(const hkAabb16* volumes, int* idxArray, int startIdx, int numObjs,
                             int axis, unsigned int mid, hkAabb16* childCSpace) {
    int split = startIdx;
    hkLong i = startIdx;
    hkLong j = startIdx + numObjs - 1;
    do {
        unsigned int low[3];
        getCenter(volumes[idxArray[i]], low);
        while (low[axis] <= mid) {
            ++i;
            ++split;
            includePoint(childCSpace[0], low);
            getCenter(volumes[idxArray[i]], low);
        }
        unsigned int high[3];
        getCenter(volumes[idxArray[j]], high);
        while (high[axis] > mid) {
            --j;
            includePoint(childCSpace[1], high);
            getCenter(volumes[idxArray[j]], high);
        }
        if (i >= j) break;
        const int previous = idxArray[i];
        idxArray[i] = idxArray[j];
        idxArray[j] = previous;
        includePoint(childCSpace[0], high);
        includePoint(childCSpace[1], low);
        ++i;
        --j;
        ++split;
    } while (i <= j);
    return split;
}

template<class K, class D, class A>
struct __declspec(align(16)) OptimizeStruct {
    A m_centerSpace;
    int m_leafStartIdx;
    int m_numLeaves;
    K m_internalNodeIdx;
    int m_childIdx;
};

static __forceinline void setKey(hkAabb16& box, unsigned int value) {
    box.m_key = static_cast<unsigned short>(value);
    box.m_key1 = static_cast<unsigned short>(value >> 16);
}

template<class K, class D, class A>
class hknpHybridAabbTree {
public:
    struct __declspec(align(16)) Node {
        struct NodeDataType { K m_childIdx[2u]; };
        struct NodeLeafType { K m_leafArrayIdx; K m_leafFlg; };
        A m_volume;
        union { NodeDataType m_nodeData; NodeLeafType m_leafData; };
        int m_totalNumberOfLeafs;
        __forceinline void setChild(int child, K idx) { m_nodeData.m_childIdx[child] = idx; }
        __forceinline void setLeafData(K idx) { m_leafData.m_leafArrayIdx = idx; m_leafData.m_leafFlg = 0x7fffffff; }
    };
    class NodeManager {
    public:
        Node* newNode(K& index);
        __forceinline Node& getNode(K idx) { return m_nodes[idx]; }
        hkArray<Node> m_nodes;
        hkArray<K> m_freeList;
    };
    struct LeafData {
        int m_numAabbs;
        unsigned int m_age;
        __declspec(align(16)) A m_aabbs[31];
        void clear() { m_numAabbs = 0; m_age = 0; }
        __forceinline void calcLeafAabb(A& box) const { hkAabb16_setExtents(&box, m_aabbs, m_numAabbs); }
        __forceinline void addFooter() {
            for (int footer = 0; footer < 2; ++footer) {
                A& end = m_aabbs[m_numAabbs + footer];
                end.m_min[0] = 0xffff; end.m_min[1] = end.m_min[2] = 0x7fff;
                end.m_max[0] = end.m_max[1] = end.m_max[2] = 0;
            }
        }
    };
    typedef OptimizeStruct<K,D,A> Entry;
    static void quickSortAabbs(A* aabbs, int count) {
        hkAlgorithm::quickSort(aabbs, count, hkAlgorithm::less<A>());
    }
    __forceinline int allocateLeafDataIdx() {
        ++m_numLeaves;
        if (!m_freeLeafDataIdx.isEmpty()) {
            const int index = m_freeLeafDataIdx.back();
            m_freeLeafDataIdx.popBack();
            m_leafDatas[index].clear();
            return index;
        }
        const int index = m_leafDatas.getSize();
        m_leafDatas.expandOne();
        m_leafDatas[index].clear();
        return index;
    }
private:
    int buildInternal(K rootIdx, A& rootSpace, A* volumes, D* userDatas, int* idxArray, int numObjects);
    NodeManager m_nodeManager;
    K m_rootNodeIdx;
    int m_numLeaves;
    int m_numObjects;
    hkArray<LeafData> m_leafDatas;
    hkArray<K> m_freeLeafDataIdx;
    int m_numObjPerLeaf;
};

typedef hknpHybridAabbTree<unsigned int, uint32_t, hkAabb16> HybridTree;
static_assert(sizeof(HybridTree) == 88, "tree layout");
static_assert(sizeof(HybridTree::Node) == 32, "node layout");
static_assert(sizeof(HybridTree::LeafData) == 512, "leaf layout");
static_assert(sizeof(HybridTree::Entry) == 32, "stack entry layout");

// src: PC_PDB_2019 0x141917810
template<>
int hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::buildInternal(
    uint32_t rootIdx, hkAabb16& rootSpace, hkAabb16* volumes,
    unsigned int* userDatas, int* idxArray, int numObjects) {
    hkInplaceArrayAligned16<Entry,64> leafStack(0);
    {
        hkInplaceArrayAligned16<Entry,64> stack(0);
        Entry& initial = *stack.expandByUnchecked(1);
        // Both box arrays and rootSpace use aligned 16-byte Havok storage.
        reinterpret_cast<hkIntVector&>(initial.m_centerSpace) = reinterpret_cast<const hkIntVector&>(rootSpace);
        initial.m_leafStartIdx = 0;
        initial.m_numLeaves = numObjects;
        initial.m_internalNodeIdx = rootIdx;
        while (!stack.isEmpty()) {
            const Entry os = stack[stack.getSize() - 1];
            stack.popBack();
            if (os.m_numLeaves < m_numObjPerLeaf) {
                leafStack.pushBack(os);
                continue;
            }
            __declspec(align(16)) hkAabb16 childCSpace[2];
            setEmpty(childCSpace[0]);
            setEmpty(childCSpace[1]);
            unsigned int center[3], extent[3];
            getCenter(os.m_centerSpace, center);
            getExtent(os.m_centerSpace, extent);
            int axis = extent[0] < extent[1] ? 1 : 0;
            if (extent[axis] < extent[2]) axis = 2;

            const unsigned int mid = center[axis];
            int split;
            if (extent[axis] > 1) {
                split = splitInto2(volumes, idxArray, os.m_leafStartIdx, os.m_numLeaves, axis, mid, childCSpace);
            } else {
                childCSpace[0] = os.m_centerSpace;
                childCSpace[1] = os.m_centerSpace;
                split = os.m_leafStartIdx + (os.m_numLeaves >> 1);
            }
            int numChildren[2];
            numChildren[0] = split - os.m_leafStartIdx;
            numChildren[1] = os.m_numLeaves - numChildren[0];
            const int& leafLimit = m_numObjPerLeaf;
            Entry childOs[2];
            {
                unsigned int firstIdx;
                m_nodeManager.newNode(firstIdx);
                childOs[0].m_internalNodeIdx = firstIdx;
                childOs[0].m_numLeaves = numChildren[0];
                m_nodeManager.getNode(os.m_internalNodeIdx).setChild(0, firstIdx);
            }
            childOs[0].m_leafStartIdx = os.m_leafStartIdx;
            unsigned int secondIdx;
            m_nodeManager.newNode(secondIdx);
            childOs[1].m_leafStartIdx = os.m_leafStartIdx + numChildren[0];
            childOs[1].m_internalNodeIdx = secondIdx;
            m_nodeManager.getNode(os.m_internalNodeIdx).setChild(1, secondIdx);
            childOs[1].m_numLeaves = numChildren[1];
            childOs[1].m_centerSpace = childCSpace[1];
            if (childOs[1].m_numLeaves < leafLimit) leafStack.pushBack(childOs[1]);
            else stack.pushBack(childOs[1]);
            childOs[0].m_centerSpace = childCSpace[0];
            if (childOs[0].m_numLeaves < leafLimit) leafStack.pushBack(childOs[0]);
            else stack.pushBack(childOs[0]);
        }
    }
    const int numLeaves = leafStack.getSize();
    for (int istack = 0; istack < leafStack.getSize(); istack++) {
        const Entry& leafOs = leafStack[istack];
        const int thisLeafIdx = allocateLeafDataIdx();
        m_nodeManager.getNode(leafOs.m_internalNodeIdx).setLeafData(thisLeafIdx);
        LeafData& leafData = m_leafDatas[thisLeafIdx];

        leafData.m_numAabbs = leafOs.m_numLeaves;
        const int idxStart = leafOs.m_leafStartIdx;
        int* ids = idxArray + idxStart;
        for (int i = 0; i < leafData.m_numAabbs; ++i) {
            const int id = ids[i];
            reinterpret_cast<hkIntVector&>(leafData.m_aabbs[i]) = reinterpret_cast<const hkIntVector&>(volumes[id]);
            setKey(leafData.m_aabbs[i], userDatas[id]);
        }
        leafData.calcLeafAabb(m_nodeManager.getNode(leafOs.m_internalNodeIdx).m_volume);
        leafData.addFooter();
        quickSortAabbs(leafData.m_aabbs, leafData.m_numAabbs);
    }
    return numLeaves;
}
