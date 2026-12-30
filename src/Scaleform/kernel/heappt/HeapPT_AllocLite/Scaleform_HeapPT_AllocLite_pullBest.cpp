#include "f4_common.h"

namespace Scaleform {

typedef size_t UPInt;

// A node of an intrusive circular list.
template <class T>
struct ListNode {
    T* pPrev;
    T* pNext;
};

// A binary radix tree keyed by the accessor's key.
template <class T, class Accessor>
class RadixTree {
public:
    void Remove(T* node);
    const T* FindGrEq(UPInt key) const;

    T* Root;
};

// A radix tree whose nodes each head a circular list of nodes with the same key.
template <class T, class Accessor>
class RadixTreeMulti {
public:
    // Takes the node out of its list; when it is the one linked into the tree, its list neighbour takes its place.
    void Remove(T* node)
    {
        T* head = node->pPrev;
        if (head != node) {
            T* next = node->pNext;
            next->pPrev = head;
            head->pNext = next;
            T* parent = Accessor::GetParent(node);
            if (parent) {
                if (node == Tree.Root) {
                    Tree.Root = head;
                } else {
                    Accessor::SetChild(parent, Accessor::GetChild(parent, 0) != node, head);
                }
                Accessor::SetParent(head, parent);
                T* child;
                if ((child = Accessor::GetChild(node, 0)) != 0) {
                    Accessor::SetChild(head, 0, child);
                    Accessor::SetParent(child, head);
                }
                if ((child = Accessor::GetChild(node, 1)) != 0) {
                    Accessor::SetChild(head, 1, child);
                    Accessor::SetParent(child, head);
                }
            }
            Accessor::ClearLinks(node);
        } else {
            Tree.Remove(node);
        }
    }

    // The same removal, compiled out of line.
    void Scaleform_RadixTreeMulti_Remove_HeapPT(T* node);

    const T* FindBestGrEq(UPInt key) const { return Tree.FindGrEq(key); }

    // Finds the smallest node whose key is at least the given one and removes a node of its list.
    T* PullBestGrEq(UPInt key)
    {
        T* best = const_cast<T*>(Tree.FindGrEq(key));
        if (best) {
            best = best->pNext;
            Scaleform_RadixTreeMulti_Remove_HeapPT(best);
        }
        return best;
    }

    RadixTree<T, Accessor> Tree;
};

namespace HeapPT {

struct TreeSeg;

// A free block, linked into the size tree and the address tree at once.
struct DualTNode : ListNode<DualTNode> {
    DualTNode* Parent;
    DualTNode* Child[2];
    DualTNode* AddrParent;
    DualTNode* AddrChild[2];
    TreeSeg* ParentSeg;
    UPInt Size;
};

enum { Heap_MinSize = 0x80 };

class AllocLite {
public:
    struct SizeAccessor {
        static UPInt GetKey(const DualTNode* node) { return node->Size; }
        static DualTNode* GetParent(DualTNode* node) { return node->Parent; }
        static DualTNode* GetChild(DualTNode* node, UPInt index) { return node->Child[index]; }
        static void SetParent(DualTNode* node, DualTNode* parent) { node->Parent = parent; }
        static void SetChild(DualTNode* node, UPInt index, DualTNode* child) { node->Child[index] = child; }
        static void ClearLinks(DualTNode* node) { node->Parent = node->Child[0] = node->Child[1] = 0; }
    };

    struct AddrAccessor {
        static UPInt GetKey(const DualTNode* node) { return reinterpret_cast<UPInt>(node); }
    };

private:
    // Whether the block can hold the request once its start is rounded up to the alignment, leaving either
    // no gap in front or one large enough to stay a free block.
    static bool alignmentIsOK(const DualTNode* node, UPInt size, UPInt shift, UPInt alignMask)
    {
        UPInt aligned = (reinterpret_cast<UPInt>(node) + alignMask) & ~alignMask;
        UPInt headBytes = aligned - reinterpret_cast<UPInt>(node);
        while (headBytes && headBytes < Heap_MinSize) {
            aligned += alignMask + 1;
            headBytes += alignMask + 1;
        }
        return aligned + size <= reinterpret_cast<UPInt>(node) + (node->Size << shift);
    }

    DualTNode* pullBest(UPInt blocks)
    {
        DualTNode* best = SizeTree.PullBestGrEq(blocks);
        if (best) {
            AddrTree.Remove(best);
            FreeBlocks -= best->Size;
        }
        return best;
    }

    DualTNode* pullBest(UPInt blocks, UPInt alignMask);

    UPInt MinShift;
    UPInt MinSize;
    UPInt MinMask;
    RadixTreeMulti<DualTNode, SizeAccessor> SizeTree;
    RadixTree<DualTNode, AddrAccessor> AddrTree;
    UPInt FreeBlocks;
};

// Takes the smallest free block that fits the request at the given alignment out of both trees.
// src: PC_PDB_2019 0x142122280
DualTNode* AllocLite::pullBest(UPInt blocks, UPInt alignMask)
{
    if (alignMask <= MinMask) {
        return pullBest(blocks);
    }

    DualTNode* node = const_cast<DualTNode*>(SizeTree.FindBestGrEq(blocks));
    DualTNode* head = node;
    if (node) {
        UPInt shift = MinShift;
        UPInt size = blocks << shift;
        do {
            do {
                if (alignmentIsOK(node, size, shift, alignMask)) {
                    SizeTree.Remove(node);
                    AddrTree.Remove(node);
                    FreeBlocks -= node->Size;
                    return node;
                }
                node = node->pNext;
            } while (node != head);
            node = const_cast<DualTNode*>(SizeTree.FindBestGrEq(node->Size + 1));
            head = node;
        } while (node);
    }
    return node;
}

} // namespace HeapPT
} // namespace Scaleform
