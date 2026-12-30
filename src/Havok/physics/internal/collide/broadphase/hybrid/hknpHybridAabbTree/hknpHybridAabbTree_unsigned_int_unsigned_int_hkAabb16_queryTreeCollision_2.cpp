#define NDEBUG
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#include "f4_common.h"
#include "hkPlanarPrelude.h"

#include "hkAabb16.h"

// src: PC_PDB_2019 0x14191a320 Mathisto edec9b8
template<class Index, class Key, class Bounds> class hknpHybridAabbTree
{
public:
    struct Node
    {
        struct NodeDataType { Index m_childIdx[2]; };
        struct NodeLeafType { Index m_leafArrayIdx, m_leafFlg; };
        __declspec(align(16)) Bounds m_volume;
        union { NodeDataType m_nodeData; NodeLeafType m_leafData; };
        int m_totalNumberOfLeafs;
        bool isLeaf() const { return m_leafData.m_leafFlg == 0x7fffffff; }
    };
    struct NodeManager
    {
        hkArray<Node> m_nodes;
        hkArray<Index> m_freeList;
    };
    struct LeafData
    {
        int m_numAabbs;
        unsigned m_age;
        __declspec(align(16)) Bounds m_aabbs[31];
    };
    struct PtrPair
    {
        void* m_a;
        void* m_b;
        PtrPair() {}
        PtrPair(const Node* a, const Node* b) : m_a(const_cast<Node*>(a)), m_b(const_cast<Node*>(b)) {}
    };
    NodeManager m_nodeManager;
    Index m_rootNodeIdx;
    int m_numLeaves, m_numObjects;
    hkArray<LeafData> m_leafDatas;
    hkArray<Index> m_freeLeafDataIdx;
    int m_numObjPerLeaf;

    const Node* getRootNode() const
    {
        return m_rootNodeIdx == 0x7fffffff ? 0 : &m_nodeManager.m_nodes[int(m_rootNodeIdx)];
    }
    const Node* getChild(const Node* n, int side) const
    {
        const Node* child = &m_nodeManager.m_nodes[int(n->m_nodeData.m_childIdx[side])];
        hkMath::prefetch128(child);
        return child;
    }
    static __forceinline unsigned xy(const unsigned short* coord)
    {
        unsigned value;
        memcpy(&value,coord,sizeof(value));
        return value;
    }
    static __forceinline bool disjoint(const Bounds& a, const Bounds& b)
    {
        unsigned dz = (a.m_max[2]-b.m_min[2]) | (b.m_max[2]-a.m_min[2]);
        unsigned dxy = (xy(a.m_max)-xy(b.m_min)) | (xy(b.m_max)-xy(a.m_min));
        return ((dz | dxy) & 0x80008000u) != 0;
    }
    static void queryTreeCollision(const hknpHybridAabbTree* treeA, const hknpHybridAabbTree* treeB,
                                   hkArray<PtrPair>* __restrict leafPairsOut);
};
typedef hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16> Tree;
static_assert(sizeof(Tree)==88 && sizeof(Tree::Node)==32 && sizeof(Tree::LeafData)==512,"Tree");
static_assert(sizeof(hkInplaceArray<Tree::PtrPair,128>)==2064,"Pair stack");

template<> void Tree::queryTreeCollision(const Tree* treeA, const Tree* treeB,
                                          hkArray<PtrPair>* __restrict leafPairsOut)
{
    const Node* rootA = treeA->getRootNode();
    const Node* rootB = treeB->getRootNode();
    if (!rootA || !rootB) return;
    if (rootA == rootB && rootA->isLeaf())
    {
        leafPairsOut->expandOne() = PtrPair(rootA,rootA);
        return;
    }

    int stackCapacity = 128;
    hkInplaceArray<PtrPair,128> stack(stackCapacity);
    int stackSize = 0;
    stack[stackSize++] = PtrPair(rootA,rootB);
    while (stackSize)
    {
        const PtrPair& pair = stack[--stackSize];
        const Node* pairA = static_cast<const Node*>(pair.m_a);
        const Node* pairB = static_cast<const Node*>(pair.m_b);
        while (!disjoint(pairA->m_volume,pairB->m_volume))
        {
            if (stackSize >= stackCapacity-3)
            {
                stackCapacity *= 2;
                stack.setSize(stackCapacity);
            }
            if (pairA == pairB)
            {
                for (;;)
                {
                    const Node* ca = treeA->getChild(pairA,0);
                    const Node* cb = treeA->getChild(pairA,1);
                    if (cb->isLeaf())
                        leafPairsOut->expandOne() = PtrPair(cb,cb);
                    else
                        stack[stackSize++] = PtrPair(cb,cb);
                    stack[stackSize++] = PtrPair(ca,cb);
                    if (ca->isLeaf())
                    {
                        leafPairsOut->expandOne() = PtrPair(ca,ca);
                        break;
                    }
                    pairA = ca;
                }
                break;
            }
            if (pairA->isLeaf())
            {
                if (pairB->isLeaf())
                {
                    leafPairsOut->expandOne() = PtrPair(pairA,pairB);
                    break;
                }
                const Node* cb0 = treeB->getChild(pairB,0);
                const Node* cb1 = treeB->getChild(pairB,1);
                stack[stackSize++] = PtrPair(pairA,cb0);
                pairB = cb1;
            }
            else if (pairB->isLeaf())
            {
                const Node* ca0 = treeA->getChild(pairA,0);
                const Node* ca1 = treeA->getChild(pairA,1);
                stack[stackSize++] = PtrPair(ca0,pairB);
                pairA = ca1;
            }
            else
            {
                const Node* ca0 = treeA->getChild(pairA,0);
                const Node* cb0 = treeB->getChild(pairB,0);
                const Node* ca1 = treeA->getChild(pairA,1);
                const Node* cb1 = treeB->getChild(pairB,1);
                stack[stackSize++] = PtrPair(ca1,cb1);
                stack[stackSize++] = PtrPair(ca0,cb1);
                stack[stackSize++] = PtrPair(ca1,cb0);
                pairA = ca0;
                pairB = cb0;
            }
        }
    }
}

