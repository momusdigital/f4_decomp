// Functions of bscore/HeapBlocks in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include <cstdint>

// @f4 0x141b1f5f0  bscore/HeapBlocks.cpp:25
// src: REASONED initializes selected object fields from the argument and defaults.
void InitializeFieldsFromArgumentAt0And10And18And8(uint8_t* fields, uint64_t value) {
    *reinterpret_cast<uint64_t*>(fields + 0) = value;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
    *reinterpret_cast<uint64_t*>(fields + 24) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
}

// @f4 0x141b1f610  bscore/HeapBlocks.cpp:43
class Slot {
public:
    uint64_t tag;
    uint64_t first;
    uint64_t second;
    uint64_t third;
};

void HeapBlock_InitAsFree(Slot* obj, uint64_t value)
{
    obj->tag = value | 0x4000000000000000ULL;
    obj->second = 0;
    obj->third = 0;
    obj->first = 0;
}

// @f4 0x141b1f640  bscore/HeapBlocks.cpp:69
// Returns zero.
int HeapBlock_VerifyMemoryCommitted()
{
    return 0;
}

// @f4 0x141b1f650  bscore/HeapBlocks.cpp:533
namespace ns_HeapBlockFreeHead_TreeInsert {
class HeapBlock {
public:
    uint64_t uiMemSize;
    HeapBlock* pPrevious;
    union {
        HeapBlock* previousFree; // inferred from the equal-size list
    } FreeOrUsed;
    HeapBlock* pNextFree;
};

struct TaggedRBNode_141b1ffe0;
struct TaggedRBNode_141b20130;
bool FixupTaggedRBInsertLeft_141b1ffe0(TaggedRBNode_141b1ffe0*&, TaggedRBNode_141b1ffe0*&,
    TaggedRBNode_141b1ffe0*&, TaggedRBNode_141b1ffe0*);
bool FixupTaggedRBInsertRight_141b20130(TaggedRBNode_141b20130*&, TaggedRBNode_141b20130*&,
    TaggedRBNode_141b20130*&, TaggedRBNode_141b20130*);

class HeapBlockFreeHead : public HeapBlock {
public:
    uint64_t uiParentPtrAndBlackBit;
    HeapBlockFreeHead* pLeftChild;
    HeapBlockFreeHead* pRightChild;
    HeapBlockFreeHead** ppRoot;

    static void TreeInsert(HeapBlockFreeHead*& arpTreeRoot, HeapBlock* apInsertBlock);
};

// src: PC_PDB_2019 0x141b1f650
void HeapBlockFreeHead::TreeInsert(HeapBlockFreeHead*& arpTreeRoot, HeapBlock* apInsertBlock)
{
    const uint64_t headBit = 1ULL << 63;
    const uint64_t sizeMask = (1ULL << 61) - 1;
    HeapBlockFreeHead* pcurrent = arpTreeRoot;
    if (!pcurrent) {
        HeapBlockFreeHead* head = static_cast<HeapBlockFreeHead*>(apInsertBlock);
        head->uiParentPtrAndBlackBit = 1;
        head->ppRoot = &arpTreeRoot;
        head->uiMemSize |= headBit;
        head->pLeftChild = 0;
        head->pRightChild = 0;
        arpTreeRoot = head;
        return;
    }

    const uint64_t size = apInsertBlock->uiMemSize & sizeMask;
    HeapBlockFreeHead* pparent;
    HeapBlockFreeHead* parentForFixup;
    bool linked = false;
    do {
        const uint64_t currentSize = pcurrent->uiMemSize & sizeMask;
        pparent = pcurrent;
        parentForFixup = pcurrent;
        if (size < currentSize)
            pcurrent = pcurrent->pLeftChild;
        else if (size > currentSize)
            pcurrent = pcurrent->pRightChild;
        else {
            apInsertBlock->FreeOrUsed.previousFree = pcurrent;
            HeapBlock* next = pcurrent->pNextFree;
            linked = true;
            apInsertBlock->pNextFree = next;
            if (apInsertBlock->pNextFree)
                apInsertBlock->pNextFree->FreeOrUsed.previousFree = apInsertBlock;
            pcurrent->pNextFree = apInsertBlock;
        }
    } while (pcurrent && !linked);
    if (linked)
        return;

    HeapBlockFreeHead* head = static_cast<HeapBlockFreeHead*>(apInsertBlock);
    HeapBlockFreeHead* headForFixup = head;
    head->uiMemSize |= headBit;
    head->pLeftChild = 0;
    head->pRightChild = 0;
    head->uiParentPtrAndBlackBit = reinterpret_cast<uint64_t>(pparent) & ~1ULL;
    headForFixup->ppRoot = &arpTreeRoot;
    if (size < (pparent->uiMemSize & sizeMask))
        pparent->pLeftChild = head;
    else
        pparent->pRightChild = head;

    if (~pparent->uiParentPtrAndBlackBit & 1) {
        for (;;) {
            HeapBlockFreeHead* grandparent = reinterpret_cast<HeapBlockFreeHead*>(pparent->uiParentPtrAndBlackBit & ~1ULL);
            bool done;
            if (pparent == grandparent->pLeftChild) {
                typedef TaggedRBNode_141b1ffe0 Node;
                done = FixupTaggedRBInsertLeft_141b1ffe0(reinterpret_cast<Node*&>(arpTreeRoot),
                    reinterpret_cast<Node*&>(headForFixup), reinterpret_cast<Node*&>(parentForFixup), reinterpret_cast<Node*>(grandparent));
            } else {
                typedef TaggedRBNode_141b20130 Node;
                done = FixupTaggedRBInsertRight_141b20130(reinterpret_cast<Node*&>(arpTreeRoot),
                    reinterpret_cast<Node*&>(headForFixup), reinterpret_cast<Node*&>(parentForFixup), reinterpret_cast<Node*>(grandparent));
            }
            if (done)
                break;
            pparent = parentForFixup;
        }
    }
}
}   // namespace ns_HeapBlockFreeHead_TreeInsert

// @f4 0x141b1f780  bscore/HeapBlocks.cpp:639
namespace ns_HeapBlockFreeHead_TreeRemove {
struct HeapBlock {
  size_t flags;
  HeapBlock *previous;
};
struct FreeListBlock : HeapBlock {
  FreeListBlock *prev, *next;
  void unlink() {
    FreeListBlock *p = prev, *n = next;
    if (p)
      p->next = n;
    if (n)
      n->prev = p;
    prev = 0;
    next = 0;
  }
};
struct FreeTreeNode : FreeListBlock {
  unsigned __int64 parentAndColor;
  FreeTreeNode *left, *right;
  FreeTreeNode **rootSlot;

  bool black() const { return (parentAndColor & 1) != 0; }
  void color(bool value) {
    if (value)
      parentAndColor |= 1;
    else
      parentAndColor &= ~1ull;
  }
  FreeTreeNode *parent() const {
    return reinterpret_cast<FreeTreeNode *>(parentAndColor & ~1ull);
  }
  void parent(FreeTreeNode *p) {
    parentAndColor &= 1;
    parentAndColor |= reinterpret_cast<unsigned __int64>(p);
  }
};
extern void ReplaceTreeNode(FreeTreeNode **, FreeTreeNode *, FreeTreeNode *);
extern bool RebalanceAfterRemove_LeftRight(FreeTreeNode **, FreeTreeNode *&, FreeTreeNode *&);
extern bool RebalanceAfterRemove_RightLeft(FreeTreeNode **, FreeTreeNode *&, FreeTreeNode *&);

// src: MemoryHeap teardown removes a free block from its list or tree.
void HeapBlockFreeHead_TreeRemove(FreeListBlock *entry) {
  if ((entry->flags & (3ull << 62)) != (3ull << 62)) {
    entry->unlink();
    return;
  }
  FreeTreeNode *block = static_cast<FreeTreeNode *>(entry);
  FreeTreeNode **rootSlot = block->rootSlot;
  if (block->next) {
    ReplaceTreeNode(rootSlot, block, static_cast<FreeTreeNode *>(block->next));
    block->unlink();
    return;
  }
  if (block->prev) {
    ReplaceTreeNode(rootSlot, block, static_cast<FreeTreeNode *>(block->prev));
    block->unlink();
    return;
  }
  FreeTreeNode *replacement = block;
  bool removedBlack = block->black();
  FreeTreeNode *child, *parent;
  FreeTreeNode *nextChild, *pparent;
  FreeTreeNode *left = block->left, *right;
  if (!left)
    nextChild = child = block->right;
  else if (!(right = block->right))
    nextChild = child = left;
  else {
    replacement = right;
    while (replacement->left)
      replacement = replacement->left;
    nextChild = child = replacement->right;
  }
  if (replacement == block) {
    pparent = parent = block->parent();
    if (child)
      child->parent(parent);
    if (parent) {
      if (block == parent->left)
        parent->left = child;
      else
        parent->right = child;
    } else
      *rootSlot = child;
  } else {
    left->parent(replacement);
    replacement->left = left;
    if (right == replacement)
      pparent = parent = replacement;
    else {
      pparent = parent = replacement->parent();
      if (child)
        child->parent(parent);
      parent->left = child;
      replacement->right = right;
      right->parent(replacement);
    }
    FreeTreeNode *oldParent = block->parent();
    if (oldParent) {
      if (block == oldParent->left)
        oldParent->left = replacement;
      else
        oldParent->right = replacement;
    } else
      *rootSlot = replacement;
    replacement->parent(oldParent);
    bool wasBlack = replacement->black();
    replacement->color(removedBlack);
    removedBlack = wasBlack;
  }
  block->flags &= ~(1ull << 63);
  if (removedBlack) {
    // The fixup updates both cursors. On completion only the child needs
    // recoloring.
    bool done = false;
    while (!done && child != *rootSlot && (!child || child->black())) {
      if (child == parent->left)
        done = RebalanceAfterRemove_LeftRight(rootSlot, nextChild, pparent);
      else
        done = RebalanceAfterRemove_RightLeft(rootSlot, nextChild, pparent);
      if (done)
        child = nextChild;
      else {
        parent = pparent;
        child = nextChild;
      }
    }
    if (child)
      child->color(true);
  }
}
}   // namespace ns_HeapBlockFreeHead_TreeRemove

// @f4 0x141b1f9f0  bscore/HeapBlocks.cpp:830
// A node of the free-block tree.  src: reasoned name
class HeapBlockFreeHead {
public:
    // Finds the smallest block whose key is at least `key`.  src: PC_PDB_2019 0x141b1f9f0
    static HeapBlockFreeHead* TreeSearch(HeapBlockFreeHead* node, uint64_t key);

    uint64_t m_uField0;            // +0x00
    uint8_t m_pad008[0x20];
    HeapBlockFreeHead* m_pLeft;    // +0x28
    HeapBlockFreeHead* m_pRight;   // +0x30
};

// Best-fit lookup: the smallest key at or above `key`.
HeapBlockFreeHead* HeapBlockFreeHead::TreeSearch(HeapBlockFreeHead* node, uint64_t key)
{
    HeapBlockFreeHead* found = 0;
    uint64_t best = (uint64_t)-1;

    while (node)
    {
        if (best == key)
            break;

        uint64_t k = node->m_uField0 & 0x1fffffffffffffffULL;

        if (key <= k && k < best)
        {
            found = node;
            best = k;
        }

        if (key < k)
            node = node->m_pLeft;
        else if (key > k)
            node = node->m_pRight;
    }

    return found;
}

// @f4 0x141b1fa50  bscore/HeapBlocks.cpp:861
void Iterate_RightLeft();

void HeapBlockFreeHead_GetPredecessor(void)
{
    Iterate_RightLeft();
    return;
}

// @f4 0x141b1fa60  bscore/HeapBlocks.cpp:870
void Iterate_LeftRight();

void HeapBlockFreeHead_GetSuccessor(void)
{
    Iterate_LeftRight();
    return;
}

// @f4 0x141b1fa70  bscore/HeapBlocks.cpp:478
namespace ns_ReplaceTreeNode {
struct Tree_141b1fa70;

struct Node_141b1fa70
{
    uint64_t header;            // 0x00: top bit = linked flag
    char pad08[0x18];
    uint64_t parentAndColor;    // 0x20
    Node_141b1fa70* left;       // 0x28
    Node_141b1fa70* right;      // 0x30
    Tree_141b1fa70* tree;       // 0x38

    bool IsRed() const { return (parentAndColor & 1) != 0; }
    Node_141b1fa70* Parent() const { return (Node_141b1fa70*)(parentAndColor & ~(uint64_t)1); }
    void SetColor(bool red) { parentAndColor = red ? (parentAndColor | 1) : (parentAndColor & ~(uint64_t)1); }
    void SetParent(Node_141b1fa70* p) { parentAndColor = (parentAndColor & 1) | (uint64_t)p; }
};

struct Tree_141b1fa70
{
    Node_141b1fa70* root;
};

void ReplaceTreeNode(Tree_141b1fa70* arpTreeRoot, Node_141b1fa70* apOldNode, Node_141b1fa70* apNewBlock)
{
    apNewBlock->header |= 0x8000000000000000ULL;
    apNewBlock->SetColor(apOldNode->IsRed());
    Node_141b1fa70* parent = apOldNode->Parent();
    apNewBlock->SetParent(parent);
    if (!parent)
        arpTreeRoot->root = apNewBlock;
    else if (parent->left == apOldNode)
        parent->left = apNewBlock;
    else
        parent->right = apNewBlock;
    apNewBlock->left = apOldNode->left;
    if (apNewBlock->left)
        apNewBlock->left->SetParent(apNewBlock);
    apNewBlock->right = apOldNode->right;
    if (apNewBlock->right)
        apNewBlock->right->SetParent(apNewBlock);
    apNewBlock->tree = arpTreeRoot;
    apOldNode->header &= 0x7fffffffffffffffULL;
}
}   // namespace ns_ReplaceTreeNode

// @f4 0x141b1fb10  bscore/BSCoreUtils.h:112
// src: REASONED exchanges the selected fields after reading both values.
void ExchangeQwordFieldsAt0And0_141b1fb10(uint64_t* a, uint64_t* b) {
    const uint64_t first = a[0];
    const uint64_t second = b[0];
    b[0] = first;
    a[0] = second;
}

// @f4 0x141b1fb20  bscore/HeapBlocks.cpp:440
// src: REASONED finds the neighboring node in tree order, ignoring the tagged parent color.
const uintptr_t* FindNextTreeNodeWithParentTagAt20(const uintptr_t* node) {
    const uintptr_t* result = nullptr;
    if (node) {
        const uintptr_t* branch = reinterpret_cast<const uintptr_t*>(node[6]);
        if (branch) {
            const uintptr_t* child = reinterpret_cast<const uintptr_t*>(branch[5]);
            if (child) {
                do {
                    node = child;
                    child = reinterpret_cast<const uintptr_t*>(child[5]);
                } while (child);
                return node;
            }
            return branch;
        }
        const uintptr_t* parent = reinterpret_cast<const uintptr_t*>(node[4] & ~uintptr_t(1));
        while (parent && !result) {
            if (parent[5] == reinterpret_cast<uintptr_t>(node)) {
                result = parent;
            } else {
                node = parent;
                parent = reinterpret_cast<const uintptr_t*>(parent[4] & ~uintptr_t(1));
            }
        }
    }
    return result;
}

// @f4 0x141b1fb90  bscore/HeapBlocks.cpp:440
namespace ns_Iterate_RightLeft {
// A node of a binary search tree. The parent link carries a flag in its lowest bit.
struct TreeNode
{
    uint64_t pChange;
    uint64_t RefCount;
    uint64_t pNative;
    uint64_t pRenderer;
    uintptr_t parentAndFlag;
    TreeNode* left;
    TreeNode* right;

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndFlag & ~static_cast<uintptr_t>(1)); }
};

// Returns the node that comes just before this one in order: the rightmost node of the left subtree, or else the
// nearest ancestor reached from its right side.
TreeNode* Iterate_RightLeft(TreeNode* apNode)
{
    TreeNode* result = 0;
    if (apNode)
    {
        TreeNode* child = apNode->left;
        if (child)
        {
            TreeNode* next = child->right;
            if (next)
            {
                do
                {
                    child = next;
                    next = next->right;
                } while (next);
                return child;
            }
            return child;
        }

        TreeNode* parent = apNode->GetParent();
        while (parent && result == 0)
        {
            if (parent->right == apNode)
            {
                result = parent;
            }
            else
            {
                apNode = parent;
                parent = parent->GetParent();
            }
        }
    }
    return result;
}
}   // namespace ns_Iterate_RightLeft

// @f4 0x141b1fc00  bscore/HeapBlocks.cpp:380
class HeapBlockFreeHead_141b1fc00 {
public:
    uint8_t pad00[0x20];
    uint64_t uiParentPtrAndBlackBit;
    HeapBlockFreeHead_141b1fc00* pLeftChild;
    HeapBlockFreeHead_141b1fc00* pRightChild;
    HeapBlockFreeHead_141b1fc00** ppRoot;

    __forceinline bool IsBlack() const {
        return (uiParentPtrAndBlackBit & 1ULL) != 0;
    }

    __forceinline bool IsRed() const {
        return !(uiParentPtrAndBlackBit & 1ULL);
    }

    __forceinline void SetBlack() {
        uiParentPtrAndBlackBit |= 1ULL;
    }

    __forceinline void SetRed() {
        uiParentPtrAndBlackBit &= ~1ULL;
    }

    __forceinline void SetBlack(bool abBlack) {
        uiParentPtrAndBlackBit = abBlack
            ? (uiParentPtrAndBlackBit | 1ULL)
            : (uiParentPtrAndBlackBit & ~1ULL);
    }

    __forceinline HeapBlockFreeHead_141b1fc00* GetParent() const {
        return reinterpret_cast<HeapBlockFreeHead_141b1fc00*>(uiParentPtrAndBlackBit & ~1ULL);
    }

    __forceinline void SetParent(HeapBlockFreeHead_141b1fc00* apParent) {
        uiParentPtrAndBlackBit &= 1ULL;
        uiParentPtrAndBlackBit |= reinterpret_cast<uint64_t>(apParent);
    }
};

struct LeftRight_141b1fc00 {
    static __forceinline HeapBlockFreeHead_141b1fc00*& Left(HeapBlockFreeHead_141b1fc00* apNode) {
        return apNode->pLeftChild;
    }
    static __forceinline HeapBlockFreeHead_141b1fc00*& Right(HeapBlockFreeHead_141b1fc00* apNode) {
        return apNode->pRightChild;
    }
};

struct RightLeft_141b1fc00 {
    static __forceinline HeapBlockFreeHead_141b1fc00*& Left(HeapBlockFreeHead_141b1fc00* apNode) {
        return apNode->pRightChild;
    }
    static __forceinline HeapBlockFreeHead_141b1fc00*& Right(HeapBlockFreeHead_141b1fc00* apNode) {
        return apNode->pLeftChild;
    }
};

template <typename Dir>
static __forceinline void Rotate_141b1fc00(HeapBlockFreeHead_141b1fc00*& arpTreeRoot, HeapBlockFreeHead_141b1fc00* apNode) {
    HeapBlockFreeHead_141b1fc00* pPivot = Dir::Right(apNode);
    HeapBlockFreeHead_141b1fc00* pParent = apNode->GetParent();
    HeapBlockFreeHead_141b1fc00* pSub = Dir::Left(pPivot);
    Dir::Left(pPivot) = apNode;
    apNode->SetParent(pPivot);
    Dir::Right(apNode) = pSub;
    if (pSub) {
        pSub->SetParent(apNode);
    }
    if (!pParent) {
        arpTreeRoot = pPivot;
    } else if (Dir::Left(pParent) == apNode) {
        Dir::Left(pParent) = pPivot;
    } else {
        Dir::Right(pParent) = pPivot;
    }
    pPivot->SetParent(pParent);
}

// Rebalances the heap block free-head red-black tree after removing a node (LeftRight direction).
// src: PC_PDB_2019 0x141b1fc00
bool RebalanceAfterRemove_LeftRight_141b1fc00(
    HeapBlockFreeHead_141b1fc00*& arpTreeRoot,
    HeapBlockFreeHead_141b1fc00*& arpChild,
    HeapBlockFreeHead_141b1fc00*& arpParent) {
    HeapBlockFreeHead_141b1fc00* pSibling = LeftRight_141b1fc00::Right(arpParent);
    if (pSibling->IsRed()) {
        pSibling->SetBlack();
        arpParent->SetRed();
        Rotate_141b1fc00<LeftRight_141b1fc00>(arpTreeRoot, arpParent);
        pSibling = LeftRight_141b1fc00::Right(arpParent);
    }
    HeapBlockFreeHead_141b1fc00* pNear = LeftRight_141b1fc00::Left(pSibling);
    HeapBlockFreeHead_141b1fc00* pFar = LeftRight_141b1fc00::Right(pSibling);
    bool bDone = false;
    if ((!pNear || pNear->IsBlack()) && (!pFar || pFar->IsBlack())) {
        pSibling->SetRed();
        arpChild = arpParent;
        arpParent = arpParent->GetParent();
    } else {
        if (!pFar || pFar->IsBlack()) {
            pNear->SetBlack();
            pSibling->SetBlack(false);
            Rotate_141b1fc00<RightLeft_141b1fc00>(arpTreeRoot, pSibling);
            pSibling = LeftRight_141b1fc00::Right(arpParent);
        }
        pSibling->SetBlack(arpParent->IsBlack());
        arpParent->SetBlack();
        if (LeftRight_141b1fc00::Right(pSibling)) {
            LeftRight_141b1fc00::Right(pSibling)->SetBlack();
        }
        Rotate_141b1fc00<LeftRight_141b1fc00>(arpTreeRoot, arpParent);
        bDone = true;
    }
    return bDone;
}

// @f4 0x141b1fdf0  bscore/HeapBlocks.cpp:380
class HeapBlockFreeHead_141b1fdf0 {
public:
    uint8_t pad00[0x20];
    uint64_t uiParentPtrAndBlackBit;
    HeapBlockFreeHead_141b1fdf0* pLeftChild;
    HeapBlockFreeHead_141b1fdf0* pRightChild;
    HeapBlockFreeHead_141b1fdf0** ppRoot;

    __forceinline bool IsBlack() const {
        return (uiParentPtrAndBlackBit & 1ULL) != 0;
    }

    __forceinline bool IsRed() const {
        return !(uiParentPtrAndBlackBit & 1ULL);
    }

    __forceinline void SetBlack() {
        uiParentPtrAndBlackBit |= 1ULL;
    }

    __forceinline void SetRed() {
        uiParentPtrAndBlackBit &= ~1ULL;
    }

    __forceinline void SetBlack(bool abBlack) {
        uiParentPtrAndBlackBit = abBlack
            ? (uiParentPtrAndBlackBit | 1ULL)
            : (uiParentPtrAndBlackBit & ~1ULL);
    }

    __forceinline HeapBlockFreeHead_141b1fdf0* GetParent() const {
        return reinterpret_cast<HeapBlockFreeHead_141b1fdf0*>(uiParentPtrAndBlackBit & ~1ULL);
    }

    __forceinline void SetParent(HeapBlockFreeHead_141b1fdf0* apParent) {
        uiParentPtrAndBlackBit &= 1ULL;
        uiParentPtrAndBlackBit |= reinterpret_cast<uint64_t>(apParent);
    }
};

struct LeftRight_141b1fdf0 {
    static __forceinline HeapBlockFreeHead_141b1fdf0*& Left(HeapBlockFreeHead_141b1fdf0* apNode) {
        return apNode->pLeftChild;
    }
    static __forceinline HeapBlockFreeHead_141b1fdf0*& Right(HeapBlockFreeHead_141b1fdf0* apNode) {
        return apNode->pRightChild;
    }
};

struct RightLeft_141b1fdf0 {
    static __forceinline HeapBlockFreeHead_141b1fdf0*& Left(HeapBlockFreeHead_141b1fdf0* apNode) {
        return apNode->pRightChild;
    }
    static __forceinline HeapBlockFreeHead_141b1fdf0*& Right(HeapBlockFreeHead_141b1fdf0* apNode) {
        return apNode->pLeftChild;
    }
};

template <typename Dir>
static __forceinline void Rotate_141b1fdf0(HeapBlockFreeHead_141b1fdf0*& arpTreeRoot, HeapBlockFreeHead_141b1fdf0* apNode) {
    HeapBlockFreeHead_141b1fdf0* pPivot = Dir::Right(apNode);
    HeapBlockFreeHead_141b1fdf0* pParent = apNode->GetParent();
    HeapBlockFreeHead_141b1fdf0* pSub = Dir::Left(pPivot);
    Dir::Left(pPivot) = apNode;
    apNode->SetParent(pPivot);
    Dir::Right(apNode) = pSub;
    if (pSub) {
        pSub->SetParent(apNode);
    }
    if (!pParent) {
        arpTreeRoot = pPivot;
    } else if (Dir::Left(pParent) == apNode) {
        Dir::Left(pParent) = pPivot;
    } else {
        Dir::Right(pParent) = pPivot;
    }
    pPivot->SetParent(pParent);
}

// Rebalances the heap block free-head red-black tree after removing a node (RightLeft direction).
// src: PC_PDB_2019 0x141b1fdf0
bool RebalanceAfterRemove_RightLeft_141b1fdf0(
    HeapBlockFreeHead_141b1fdf0*& arpTreeRoot,
    HeapBlockFreeHead_141b1fdf0*& arpChild,
    HeapBlockFreeHead_141b1fdf0*& arpParent) {
    HeapBlockFreeHead_141b1fdf0* pSibling = RightLeft_141b1fdf0::Right(arpParent);
    if (pSibling->IsRed()) {
        pSibling->SetBlack();
        arpParent->SetRed();
        Rotate_141b1fdf0<RightLeft_141b1fdf0>(arpTreeRoot, arpParent);
        pSibling = RightLeft_141b1fdf0::Right(arpParent);
    }
    HeapBlockFreeHead_141b1fdf0* pNear = RightLeft_141b1fdf0::Left(pSibling);
    HeapBlockFreeHead_141b1fdf0* pFar = RightLeft_141b1fdf0::Right(pSibling);
    bool bDone = false;
    if ((!pNear || pNear->IsBlack()) && (!pFar || pFar->IsBlack())) {
        pSibling->SetRed();
        arpChild = arpParent;
        arpParent = arpParent->GetParent();
    } else {
        if (!pFar || pFar->IsBlack()) {
            pNear->SetBlack();
            pSibling->SetBlack(false);
            Rotate_141b1fdf0<LeftRight_141b1fdf0>(arpTreeRoot, pSibling);
            pSibling = RightLeft_141b1fdf0::Right(arpParent);
        }
        pSibling->SetBlack(arpParent->IsBlack());
        arpParent->SetBlack();
        if (RightLeft_141b1fdf0::Right(pSibling)) {
            RightLeft_141b1fdf0::Right(pSibling)->SetBlack();
        }
        Rotate_141b1fdf0<RightLeft_141b1fdf0>(arpTreeRoot, arpParent);
        bDone = true;
    }
    return bDone;
}

// @f4 0x141b1ffe0  bscore/HeapBlocks.cpp:318
namespace ns_ResolveInsertUpwards_LeftRight {
struct TaggedRBNode_141b1ffe0 {
    uint64_t entryField0;
    uint64_t entryField1;
    uint64_t entryField2;
    uint64_t entryField3;
    uintptr_t parentAndColor;
    TaggedRBNode_141b1ffe0* left;
    TaggedRBNode_141b1ffe0* right;

    TaggedRBNode_141b1ffe0* GetParent() const {
        return reinterpret_cast<TaggedRBNode_141b1ffe0*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_141b1ffe0* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

static inline void RotateInner(TaggedRBNode_141b1ffe0*& root, TaggedRBNode_141b1ffe0* node) {
    TaggedRBNode_141b1ffe0* y = node->right;
    TaggedRBNode_141b1ffe0* p = node->GetParent();
    TaggedRBNode_141b1ffe0* yl = y->left;
    y->left = node;
    node->SetParent(y);
    node->right = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->left == node) {
        p->left = y;
    } else {
        p->right = y;
    }
    y->SetParent(p);
}

static inline void RotateOuter(TaggedRBNode_141b1ffe0*& root, TaggedRBNode_141b1ffe0* node) {
    TaggedRBNode_141b1ffe0* y = node->left;
    TaggedRBNode_141b1ffe0* p = node->GetParent();
    TaggedRBNode_141b1ffe0* yr = y->right;
    y->right = node;
    node->SetParent(y);
    node->left = yr;
    if (yr != 0) {
        yr->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->right == node) {
        p->right = y;
    } else {
        p->left = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree insert fixup, left case)
bool FixupTaggedRBInsertLeft_141b1ffe0(TaggedRBNode_141b1ffe0*& arpTreeRoot, TaggedRBNode_141b1ffe0*& apNode, TaggedRBNode_141b1ffe0*& apParent, TaggedRBNode_141b1ffe0* apGrandparent) {
    TaggedRBNode_141b1ffe0* uncle = apGrandparent->right;
    if (uncle != 0 && uncle->IsRed()) {
        apParent->parentAndColor |= 1;
        uncle->parentAndColor |= 1;
        apParent = apGrandparent->GetParent();
        if (apParent == 0) {
            return true;
        }
        apNode = apGrandparent;
        apGrandparent->parentAndColor &= ~static_cast<uintptr_t>(1);
        return (apParent->parentAndColor & 1) ? true : false;
    } else {
        if (apNode == apParent->right) {
            RotateInner(arpTreeRoot, apParent);
            TaggedRBNode_141b1ffe0* tmp = apParent;
            apParent = apNode;
            apNode = tmp;
        }
        apParent->parentAndColor |= 1;
        apGrandparent->SetBlackMasked(false);
        RotateOuter(arpTreeRoot, apGrandparent);
        return true;
    }
}
}   // namespace ns_ResolveInsertUpwards_LeftRight

// @f4 0x141b20130  bscore/HeapBlocks.cpp:318
namespace ns_ResolveInsertUpwards_RightLeft {
struct TaggedRBNode {
    uint64_t entryField0;
    uint64_t entryField1;
    uint64_t entryField2;
    uint64_t entryField3;
    uintptr_t parentAndColor;
    TaggedRBNode* left;
    TaggedRBNode* right;

    TaggedRBNode* GetParent() const {
        return reinterpret_cast<TaggedRBNode*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

static inline void RotateInner(TaggedRBNode*& root, TaggedRBNode* node) {
    TaggedRBNode* y = node->left;
    TaggedRBNode* p = node->GetParent();
    TaggedRBNode* yl = y->right;
    y->right = node;
    node->SetParent(y);
    node->left = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->right == node) {
        p->right = y;
    } else {
        p->left = y;
    }
    y->SetParent(p);
}

static inline void RotateOuter(TaggedRBNode*& root, TaggedRBNode* node) {
    TaggedRBNode* y = node->right;
    TaggedRBNode* p = node->GetParent();
    TaggedRBNode* yr = y->left;
    y->left = node;
    node->SetParent(y);
    node->right = yr;
    if (yr != 0) {
        yr->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->left == node) {
        p->left = y;
    } else {
        p->right = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree insert fixup, right case)
bool FixupTaggedRBInsertRight(TaggedRBNode*& arpTreeRoot, TaggedRBNode*& apNode, TaggedRBNode*& apParent, TaggedRBNode* apGrandparent) {
    TaggedRBNode* uncle = apGrandparent->left;
    if (uncle != 0 && uncle->IsRed()) {
        apParent->parentAndColor |= 1;
        uncle->parentAndColor |= 1;
        apParent = apGrandparent->GetParent();
        if (apParent == 0) {
            return true;
        }
        apNode = apGrandparent;
        apGrandparent->parentAndColor &= ~static_cast<uintptr_t>(1);
        return (apParent->parentAndColor & 1) ? true : false;
    } else {
        if (apNode == apParent->left) {
            RotateInner(arpTreeRoot, apParent);
            TaggedRBNode* tmp = apParent;
            apParent = apNode;
            apNode = tmp;
        }
        apParent->parentAndColor |= 1;
        apGrandparent->SetBlackMasked(false);
        RotateOuter(arpTreeRoot, apGrandparent);
        return true;
    }
}
}   // namespace ns_ResolveInsertUpwards_RightLeft
