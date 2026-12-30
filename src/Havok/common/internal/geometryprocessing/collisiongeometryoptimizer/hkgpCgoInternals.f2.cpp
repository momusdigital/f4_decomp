// Functions of Havok/common/internal/geometryprocessing/collisiongeometryoptimizer/hkgpCgoInternals in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1419f4fb0  Havok/common/base/algorithm/sort/hkSort.inl:92
namespace ns_hkAlgorithm_quickSortRecursive_float_hkAlgorithm_less_float {
namespace hkAlgorithm
{
    template<typename T>
    inline void swap(T& x, T& y)
    {
        T t(x);
        x = y;
        y = t;
    }

    template<typename T>
    class less
    {
    public:
        bool operator()(const T& a, const T& b) { return a < b; }
    };

    // Sorts pArr[d..h] (inclusive): partition around the middle element, recurse left, loop right.
    // src: PC_PDB_2019 0x1419f4fb0
    template<typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess)
    {
        int i;
        int j;
        T str;
    begin:
        j = h;
        i = d;
        str = pArr[(d + h) >> 1];
        do
        {
            while (cmpLess(pArr[i], str))
            {
                i++;
            }
            while (cmpLess(str, pArr[j]))
            {
                j--;
            }
            if (j >= i)
            {
                if (j != i)
                {
                    swap(pArr[j], pArr[i]);
                }
                j--;
                i++;
            }
        } while (i <= j);

        if (d < j)
        {
            quickSortRecursive(pArr, d, j, cmpLess);
        }
        if (i < h)
        {
            d = i;
            goto begin;
        }
    }

    template void quickSortRecursive<float, less<float> >(float* pArr, int d, int h, less<float> cmpLess);
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_float_hkAlgorithm_less_float

// @f4 0x1419f5080  Havok/common/base/algorithm/sort/hkSort.inl:92
namespace ns_hkAlgorithm_quickSortRecursive_hkgpCgo {
namespace hkgpCgo {
struct ClusterData {
    float m_errorRange[2];
    int m_numVertices;
};
}
namespace hkAlgorithm {
template<class T> class less {};
template<class T, class L> void quickSortRecursive(T*, int, int, L);
// src: PC_PDB_2019 0x1419f5080
// src: Havok 2014.1.0 SDK
template<> void quickSortRecursive<hkgpCgo::ClusterData, less<hkgpCgo::ClusterData> >(hkgpCgo::ClusterData* pArr, int d, int h, less<hkgpCgo::ClusterData> cmpLess)
{
    int i, j;
    __declspec(align(16)) hkgpCgo::ClusterData str;
begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];
    do {
        while (pArr[j].m_errorRange[0] < str.m_errorRange[0]) { j++; }
        while (str.m_errorRange[0] < pArr[i].m_errorRange[0]) { i--; }
        if (i >= j) {
            if (i != j) {
                __declspec(align(16)) hkgpCgo::ClusterData zal;
                hkgpCgo::ClusterData& pi = pArr[i];
                hkgpCgo::ClusterData& pj = pArr[j];
                zal = pi; pi = pj; pj = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);
    if (d < i) quickSortRecursive(pArr, d, i, cmpLess);
    if (j < h) { d = j; goto begin; }
}
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_hkgpCgo

// @f4 0x1419f52b0  Havok/common/base/algorithm/sort/hkSort.inl:92
namespace ns_hkAlgorithm_quickSortRecursive_Set {
namespace hkgpCgoInternal
{
    struct Set
    {
        bool operator>(const Set& other) const { return m_error > other.m_error; }

        float m_error;
        int   m_index;
    };
}

namespace hkAlgorithm
{
    template<typename T>
    inline void swap(T& x, T& y)
    {
        T t(x);
        x = y;
        y = t;
    }

    template<typename T>
    class less
    {
    public:
        bool operator()(const T& a, const T& b) { return a < b; }
    };

    template<typename T>
    class greater
    {
    public:
        bool operator()(const T& a, const T& b) { return a > b; }
    };

    // Sorts pArr[d..h] (inclusive): partition around the middle element, recurse left, loop right.
    // src: PC_PDB_2019 0x1419f52b0
    template<typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess)
    {
        int i;
        int j;
        T str;
    begin:
        j = h;
        i = d;
        str = pArr[(d + h) >> 1];
        do
        {
            while (cmpLess(pArr[i], str))
            {
                i++;
            }
            while (cmpLess(str, pArr[j]))
            {
                j--;
            }
            if (j >= i)
            {
                if (j != i)
                {
                    swap(pArr[j], pArr[i]);
                }
                j--;
                i++;
            }
        } while (i <= j);

        if (d < j)
        {
            quickSortRecursive(pArr, d, j, cmpLess);
        }
        if (i < h)
        {
            d = i;
            goto begin;
        }
    }

    typedef hkgpCgoInternal::Set Set;
    template void quickSortRecursive<Set, greater<Set> >(Set* pArr, int d, int h, greater<Set> cmpLess);
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_Set

// @f4 0x1419f6630  Havok/common/base/container/tree/hksortedtree.inl:253
namespace ns_hkSortedTree_insertNode_hkgpCgoInternal {
struct hkgpEdge
{
    char pad00[0x40];
    uint64_t m_sortKey;             // 0x40
};

namespace hkgpCgoInternal
{
    struct EdgeInfo
    {
        hkgpEdge* m_edge;           // 0x00
        int m_id;                   // 0x08
        char pad0c[0x20 - 0x0c];
        float m_cost;               // 0x20
    };
}

template <class K, class V, class I, int N>
class hkSortedTree;

template <>
class hkSortedTree<hkgpCgoInternal::EdgeInfo*, hkgpCgoInternal::EdgeInfo, int, 16>
{
public:
    typedef hkgpCgoInternal::EdgeInfo* Key;

    struct Node
    {
        Key m_key;                  // 0x00
        int m_children[2];          // 0x08
        int m_parent;               // 0x10
        int pad14;
    };

    void insertNode(int nodeIndex);

    static int compareKeys(hkgpCgoInternal::EdgeInfo* a, hkgpCgoInternal::EdgeInfo* b)
    {
        if (a == b)
            return 0;
        if (a->m_cost < b->m_cost)
            return -1;
        if (a->m_cost > b->m_cost)
            return 1;
        if (a->m_id < b->m_id)
            return -1;
        if (a->m_id > b->m_id)
            return 1;
        uint64_t ka = a->m_edge->m_sortKey;
        uint64_t kb = b->m_edge->m_sortKey;
        if (ka < kb)
            return -1;
        return ka > kb;
    }

    Node* m_nodes;                  // 0x00
    int m_size;                     // 0x08
    int m_capacityAndFlags;         // 0x0c
    int pad10;
    int m_root;                     // 0x14
};

// src: PC_PDB_2019 0x1419f6630
void hkSortedTree<hkgpCgoInternal::EdgeInfo*, hkgpCgoInternal::EdgeInfo, int, 16>::insertNode(int nodeIndex)
{
    Node* nodes = m_nodes;
    Node& newNode = nodes[nodeIndex];
    if (m_root != 0)
    {
        Key key = newNode.m_key;
        int cur = m_root;
        int side;
        Node* node;
        for (;;)
        {
            node = &nodes[cur];
            int c = compareKeys(key, node->m_key);
            side = c >= 0;
            int child = node->m_children[side];
            if (child == 0)
                break;
            cur = child;
        }
        node->m_children[side] = nodeIndex;
        newNode.m_parent = cur;
        newNode.m_children[0] = 0;
        newNode.m_children[1] = 0;
    }
    else
    {
        m_root = nodeIndex;
        newNode.m_children[1] = 0;
        newNode.m_parent = 0;
        newNode.m_children[0] = 0;
    }
}
}   // namespace ns_hkSortedTree_insertNode_hkgpCgoInternal
