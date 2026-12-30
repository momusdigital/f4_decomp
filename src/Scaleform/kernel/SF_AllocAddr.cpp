// Functions of Scaleform/kernel/SF_AllocAddr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <string.h>
#include "shared/Member10_Object.h"
#include "shared/Member8_Object.h"
#include "shared/Pointer.h"

// @f4 0x14243e420  Scaleform/kernel/sf_list.h:133
struct Object
{
    Object* Scaleform_List_Scaleform_AllocAddrNode_Scaleform_AllocAddrNode_ctor();

    Object* next; // 0x00
    Object* prev; // 0x08
};

// Constructor: an empty circular list (the head points at itself).
Object* Object::Scaleform_List_Scaleform_AllocAddrNode_Scaleform_AllocAddrNode_ctor()
{
    next = this;
    prev = this;
    return this;
}

// @f4 0x14243e430  Scaleform/kernel/sf_radixtree.h:66
Pointer* Scaleform_RadixTree_ctor_AllocAddrNode_AllocAddr_AddrAccessor(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x14243e440  Scaleform/kernel/sf_radixtree.h:66
Pointer* Scaleform_RadixTree_ctor_AllocAddrNode_AllocAddr_SizeAccessor(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x14243e450
Pointer* Scaleform_RadixTreeMulti_ctor_AllocAddrNode(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x14243e460  Scaleform/kernel/SF_AllocAddr.cpp:30
// src: REASONED initializes selected object fields from the argument and defaults.
uint8_t* InitializeFieldsFromArgumentAt0And8And10(uint8_t* fields, uint64_t value) {
    *reinterpret_cast<uint64_t*>(fields + 0) = value;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
    return fields;
}

// @f4 0x14243e480  Scaleform/kernel/SF_AllocAddr.cpp:35
namespace ns_Scaleform_AllocAddr_ctor_uint64 {
namespace Scaleform {

class MemoryHeap
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void* Alloc(uint64_t size, const void* info);
};

struct AllocAddrNode;

struct TreeRoot
{
    AllocAddrNode* Root;
    TreeRoot() : Root(0) {}
};

class AllocAddr
{
public:
    AllocAddr(MemoryHeap* nodeHeap, uint64_t start, uint64_t size);
private:
    void pushNode(AllocAddrNode* node, uint64_t start, uint64_t size);

    MemoryHeap* pNodeHeap;
    TreeRoot AddrTree;
    TreeRoot SizeTree;
};

// src: PC_PDB_2019 0x14243e480
AllocAddr::AllocAddr(MemoryHeap* nodeHeap, uint64_t start, uint64_t size)
    : pNodeHeap(nodeHeap)
{
    pushNode((AllocAddrNode*)pNodeHeap->Alloc(0x50, 0), start, size);
}

}
}   // namespace ns_Scaleform_AllocAddr_ctor_uint64

// @f4 0x14243e4e0  Scaleform/kernel/SF_AllocAddr.cpp:42
void Scaleform_AllocAddr_destroyAll();

void Scaleform_AllocAddr_dtor(void)
{
    Scaleform_AllocAddr_destroyAll();
    return;
}

// @f4 0x14243e4f0  Scaleform/kernel/SF_AllocAddr.cpp:265
void Scaleform_AllocAddr_Free();

void Scaleform_AllocAddr_AddSegment(void)
{
    Scaleform_AllocAddr_Free();
    return;
}

// @f4 0x14243e500  Scaleform/kernel/SF_AllocAddr.cpp:191
namespace ns_Scaleform_AllocAddr_Alloc_SF_AllocAddr {
namespace Scaleform
{
typedef unsigned __int64 UPInt;

class MemoryHeap;

struct AllocAddrNode
{
    AllocAddrNode* pPrev;
    AllocAddrNode* pNext;
    AllocAddrNode* AddrParent;
    AllocAddrNode* AddrChild[2];
    AllocAddrNode* SizeParent;
    AllocAddrNode* SizeChild[2];
    UPInt Addr;
    UPInt Size;
};

template <class T, class Accessor>
class RadixTree
{
public:
    const T* FindGrEq(UPInt key) const;
    void Remove(T* node);

    T* Root;
};

template <class T, class Accessor>
class RadixTreeMulti
{
public:
    const T* FindGrEq(UPInt key) const { return Tree.FindGrEq(key); }

    void Remove(T* node)
    {
        if (node->pPrev != node)
        {
            T* prev = node->pPrev;
            T* next = node->pNext;
            next->pPrev = prev;
            prev->pNext = next;
            T* parent = node->SizeParent;
            if (parent)
            {
                if (node == Tree.Root)
                    Tree.Root = prev;
                else
                    parent->SizeChild[parent->SizeChild[0] != node] = prev;
                prev->SizeParent = parent;
                T* child;
                if ((child = node->SizeChild[0]) != 0)
                {
                    prev->SizeChild[0] = child;
                    child->SizeParent = prev;
                }
                if ((child = node->SizeChild[1]) != 0)
                {
                    prev->SizeChild[1] = child;
                    child->SizeParent = prev;
                }
            }
            node->SizeChild[1] = 0;
            node->SizeChild[0] = 0;
            node->SizeParent = 0;
        }
        else
        {
            Tree.Remove(node);
        }
    }

    RadixTree<T, Accessor> Tree;
};

class AllocAddr
{
public:
    struct SizeAccessor;
    struct AddrAccessor;

    UPInt Alloc(UPInt size);
    UPInt Alloc(UPInt size, UPInt align);
    void splitNode(AllocAddrNode* node, UPInt addr, UPInt size);

    MemoryHeap* pNodeHeap;
    RadixTreeMulti<AllocAddrNode, SizeAccessor> SizeTree;
    RadixTree<AllocAddrNode, AddrAccessor> AddrTree;
};

// src: PC_PDB_2019 0x14243e500
UPInt AllocAddr::Alloc(UPInt size, UPInt align)
{
    if (align < 2)
        return Alloc(size);

    AllocAddrNode* node = const_cast<AllocAddrNode*>(SizeTree.FindGrEq(size));
    while (node)
    {
        AllocAddrNode* first = node;
        UPInt nextSize = node->Size + 1;
        do
        {
            UPInt start = (node->Addr + align - 1) & ~(align - 1);
            if (start + size < node->Addr + node->Size)
            {
                SizeTree.Remove(node);
                AddrTree.Remove(node);
                splitNode(node, start, size);
                return start;
            }
            node = node->pNext;
        } while (node != first);
        node = const_cast<AllocAddrNode*>(SizeTree.FindGrEq(nextSize));
    }
    return ~UPInt(0);
}
}
}   // namespace ns_Scaleform_AllocAddr_Alloc_SF_AllocAddr

// @f4 0x14243e670  Scaleform/kernel/SF_AllocAddr.cpp:176
uint64_t Scaleform_RadixTree_FindGrEq_AllocAddrNode_AllocAddr(uint64_t);
void Scaleform_RadixTreeMulti_Remove_AllocAddrNode(uint64_t, uint64_t);
void Scaleform_RadixTree_Remove_AllocAddrNode_AllocAddr_AddrAccessor(uint64_t, uint64_t);
void Scaleform_AllocAddr_splitNode(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t Scaleform_AllocAddr_Alloc(int64_t self,uint64_t size)

{
  uint64_t value1;
  int64_t value2;

  value2 = Scaleform_RadixTree_FindGrEq_AllocAddrNode_AllocAddr((uint64_t)(self + 8));
  if (value2 != 0) {
    value2 = *(int64_t *)(value2 + 8);
    Scaleform_RadixTreeMulti_Remove_AllocAddrNode((uint64_t)(self + 8),(uint64_t)(value2));
    if (value2 != 0) {
      Scaleform_RadixTree_Remove_AllocAddrNode_AllocAddr_AddrAccessor((uint64_t)(self + 0x10),(uint64_t)(value2));
      value1 = *(uint64_t *)(value2 + 0x40);
      Scaleform_AllocAddr_splitNode((uint64_t)(self),(uint64_t)(value2),(uint64_t)(value1),(uint64_t)(size));
      return value1;
    }
  }
  return 0xffffffffffffffff;
}

// @f4 0x14243e740  Scaleform/kernel/sf_radixtree.h:203
namespace ns_Scaleform_RadixTree_FindGrEq_AllocAddrNode_AllocAddr_AddrAccessor {
// Node of a radix tree keyed by block size.
struct AllocAddrNode
{
    uint8_t unk00[0x18];
    AllocAddrNode* child[2];  // 0x18
    uint8_t unk28[0x18];
    size_t size;             // 0x40
};

struct SizeTree
{
    AllocAddrNode* root;

    const AllocAddrNode* Scaleform_RadixTree_FindGrEq_AddrAccessor(size_t size) const;
};

// Returns the node with the smallest size not below size (null when there is none).
const AllocAddrNode* SizeTree::Scaleform_RadixTree_FindGrEq_AddrAccessor(size_t size) const
{
    const AllocAddrNode* best = 0;
    size_t bestRemainder = ~size_t(0);
    const AllocAddrNode* node = root;
    if (node) {
        const AllocAddrNode* rightmost = 0;
        size_t key = size;
        for (;;) {
            size_t remainder = node->size - size;
            if (node->size >= size && remainder < bestRemainder) {
                best = node;
                bestRemainder = remainder;
                if (remainder == 0)
                    return best;
            }
            const AllocAddrNode* right = node->child[1];
            node = node->child[(key >> (sizeof(size_t) * 8 - 1)) & 1];
            if (right != 0 && right != node)
                rightmost = right;
            if (node == 0) {
                node = rightmost;
                break;
            }
            key <<= 1;
        }
        while (node) {
            size_t remainder = node->size - size;
            if (node->size >= size && remainder < bestRemainder) {
                bestRemainder = remainder;
                best = node;
            }
            node = node->child[node->child[0] == 0];
        }
    }
    return best;
}
}   // namespace ns_Scaleform_RadixTree_FindGrEq_AllocAddrNode_AllocAddr_AddrAccessor

// @f4 0x14243e7f0  Scaleform/kernel/sf_radixtree.h:203
namespace ns_Scaleform_RadixTree_FindGrEq_AllocAddrNode_AllocAddr_SizeAccessor {
namespace Scaleform
{
    typedef size_t UPInt;

    struct AllocAddrNode
    {
        AllocAddrNode* pPrev;
        AllocAddrNode* pNext;
        AllocAddrNode* AddrParent;
        AllocAddrNode* AddrChild[2];
        AllocAddrNode* SizeParent;
        AllocAddrNode* SizeChild[2];
        UPInt          Addr;
        UPInt          Size;
    };

    class AllocAddr
    {
    public:
        struct AddrAccessor
        {
            static UPInt GetKey(const AllocAddrNode* n) { return n->Addr; }
            static const AllocAddrNode* GetChild(const AllocAddrNode* n, UPInt i) { return n->AddrChild[i]; }
        };

        struct SizeAccessor
        {
            static UPInt GetKey(const AllocAddrNode* n) { return n->Size; }
            static const AllocAddrNode* GetChild(const AllocAddrNode* n, UPInt i) { return n->SizeChild[i]; }
        };
    };

    template<class T, class Accessor>
    class RadixTree
    {
    public:
        // The node with the smallest key >= key, or null.
        // src: PC_PDB_2019 0x14243e7f0
        const T* FindGrEq(UPInt key) const
        {
            const T* node = Root;
            const T* best = 0;
            UPInt bestDist = ~UPInt(0);
            if (node)
            {
                const T* rst = 0;
                UPInt bits = key;
                for (;;)
                {
                    UPInt nodeKey = Accessor::GetKey(node);
                    UPInt dist = nodeKey - key;
                    if (nodeKey >= key && dist < bestDist)
                    {
                        best = node;
                        bestDist = dist;
                        if (dist == 0)
                        {
                            return node;
                        }
                    }
                    const T* rt = Accessor::GetChild(node, 1);
                    node = Accessor::GetChild(node, bits >> (8 * sizeof(UPInt) - 1));
                    if (rt && rt != node)
                    {
                        rst = rt;
                    }
                    if (node == 0)
                    {
                        break;
                    }
                    bits <<= 1;
                }
                for (node = rst; node; node = Accessor::GetChild(node, Accessor::GetChild(node, 0) == 0))
                {
                    UPInt nodeKey = Accessor::GetKey(node);
                    UPInt dist = nodeKey - key;
                    if (nodeKey >= key && dist < bestDist)
                    {
                        bestDist = dist;
                        best = node;
                    }
                }
            }
            return best;
        }


        // The node with the largest key <= key, or null.
        const T* FindLeEq(UPInt key) const
        {
            const T* node = Root;
            const T* best = 0;
            UPInt bestDist = ~UPInt(0);
            if (node)
            {
                const T* lst = 0;
                UPInt bits = key;
                for (;;)
                {
                    UPInt nodeKey = Accessor::GetKey(node);
                    UPInt dist = key - nodeKey;
                    if (nodeKey <= key && dist < bestDist)
                    {
                        best = node;
                        bestDist = dist;
                        if (dist == 0)
                        {
                            return node;
                        }
                    }
                    const T* lt = Accessor::GetChild(node, 0);
                    node = Accessor::GetChild(node, bits >> (8 * sizeof(UPInt) - 1));
                    if (lt && lt != node)
                    {
                        lst = lt;
                    }
                    if (node == 0)
                    {
                        break;
                    }
                    bits <<= 1;
                }
                for (node = lst; node; node = Accessor::GetChild(node, Accessor::GetChild(node, 1) != 0))
                {
                    UPInt nodeKey = Accessor::GetKey(node);
                    UPInt dist = key - nodeKey;
                    if (nodeKey <= key && dist < bestDist)
                    {
                        bestDist = dist;
                        best = node;
                    }
                }
            }
            return best;
        }


        T* Root;
    };

    template const AllocAddrNode* RadixTree<AllocAddrNode, AllocAddr::SizeAccessor>::FindGrEq(UPInt key) const;
}
}   // namespace ns_Scaleform_RadixTree_FindGrEq_AllocAddrNode_AllocAddr_SizeAccessor

// @f4 0x14243e8a0  Scaleform/kernel/sf_radixtree.h:266
namespace ns_Scaleform_RadixTree_FindLeEq_AllocAddrNode {
namespace Scaleform
{
    typedef size_t UPInt;

    struct AllocAddrNode
    {
        AllocAddrNode* pPrev;
        AllocAddrNode* pNext;
        AllocAddrNode* AddrParent;
        AllocAddrNode* AddrChild[2];
        AllocAddrNode* SizeParent;
        AllocAddrNode* SizeChild[2];
        UPInt          Addr;
        UPInt          Size;
    };

    class AllocAddr
    {
    public:
        struct AddrAccessor
        {
            static UPInt GetKey(const AllocAddrNode* n) { return n->Addr; }
            static const AllocAddrNode* GetChild(const AllocAddrNode* n, UPInt i) { return n->AddrChild[i]; }
        };

        struct SizeAccessor
        {
            static UPInt GetKey(const AllocAddrNode* n) { return n->Size; }
            static const AllocAddrNode* GetChild(const AllocAddrNode* n, UPInt i) { return n->SizeChild[i]; }
        };
    };

    template<class T, class Accessor>
    class RadixTree
    {
    public:
        // The node with the smallest key >= key, or null.
        const T* FindGrEq(UPInt key) const
        {
            const T* node = Root;
            const T* best = 0;
            UPInt bestDist = ~UPInt(0);
            if (node)
            {
                const T* rst = 0;
                UPInt bits = key;
                for (;;)
                {
                    UPInt nodeKey = Accessor::GetKey(node);
                    UPInt dist = nodeKey - key;
                    if (nodeKey >= key && dist < bestDist)
                    {
                        best = node;
                        bestDist = dist;
                        if (dist == 0)
                        {
                            return node;
                        }
                    }
                    const T* rt = Accessor::GetChild(node, 1);
                    node = Accessor::GetChild(node, bits >> (8 * sizeof(UPInt) - 1));
                    if (rt && rt != node)
                    {
                        rst = rt;
                    }
                    if (node == 0)
                    {
                        break;
                    }
                    bits <<= 1;
                }
                for (node = rst; node; node = Accessor::GetChild(node, Accessor::GetChild(node, 0) == 0))
                {
                    UPInt nodeKey = Accessor::GetKey(node);
                    UPInt dist = nodeKey - key;
                    if (nodeKey >= key && dist < bestDist)
                    {
                        bestDist = dist;
                        best = node;
                    }
                }
            }
            return best;
        }


        // The node with the largest key <= key, or null.
        // src: PC_PDB_2019 0x14243e8a0
        const T* FindLeEq(UPInt key) const
        {
            const T* node = Root;
            const T* best = 0;
            UPInt bestDist = ~UPInt(0);
            if (node)
            {
                const T* lst = 0;
                UPInt bits = key;
                for (;;)
                {
                    UPInt nodeKey = Accessor::GetKey(node);
                    UPInt dist = key - nodeKey;
                    if (nodeKey <= key && dist < bestDist)
                    {
                        best = node;
                        bestDist = dist;
                        if (dist == 0)
                        {
                            return node;
                        }
                    }
                    const T* lt = Accessor::GetChild(node, 0);
                    node = Accessor::GetChild(node, bits >> (8 * sizeof(UPInt) - 1));
                    if (lt && lt != node)
                    {
                        lst = lt;
                    }
                    if (node == 0)
                    {
                        break;
                    }
                    bits <<= 1;
                }
                for (node = lst; node; node = Accessor::GetChild(node, Accessor::GetChild(node, 1) != 0))
                {
                    UPInt nodeKey = Accessor::GetKey(node);
                    UPInt dist = key - nodeKey;
                    if (nodeKey <= key && dist < bestDist)
                    {
                        bestDist = dist;
                        best = node;
                    }
                }
            }
            return best;
        }


        T* Root;
    };

    template const AllocAddrNode* RadixTree<AllocAddrNode, AllocAddr::AddrAccessor>::FindLeEq(UPInt key) const;
}
}   // namespace ns_Scaleform_RadixTree_FindLeEq_AllocAddrNode

// @f4 0x14243e950  Scaleform/kernel/SF_AllocAddr.cpp:235
namespace ns_Scaleform_AllocAddr_Free {
// src: PC_PDB_2019 0x14243e950
namespace Scaleform {

struct AllocAddrNode
{
    char pad[0x40];
    unsigned __int64 Addr;  // +0x40
    unsigned __int64 Size;  // +0x48
};

template <class T, class Accessor> class RadixTree
{
public:
    const T* FindLeEq(unsigned __int64 key) const;
    const T* FindGrEq(unsigned __int64 key) const;
    void* Root;
};

class AllocAddr
{
public:
    struct AddrAccessor {};
    void* pHeap;
    void* SizeTree;
    RadixTree<AllocAddrNode, AddrAccessor> AddrTree; // +0x10

    unsigned __int64 Free(unsigned __int64 addr, unsigned __int64 size);
private:
    unsigned __int64 mergeNodes(AllocAddrNode* prev, AllocAddrNode* next, unsigned __int64 addr, unsigned __int64 size);
};

unsigned __int64 AllocAddr::Free(unsigned __int64 addr, unsigned __int64 size)
{
    if (size == 0)
        return 0;
    AllocAddrNode* prev = (AllocAddrNode*)AddrTree.FindLeEq(addr);
    unsigned __int64 end = addr + size;
    AllocAddrNode* next = (AllocAddrNode*)AddrTree.FindGrEq(end);
    if (!prev || prev->Addr + prev->Size != addr)
        prev = 0;
    if (!next || next->Addr != end)
        next = 0;
    return mergeNodes(prev, next, addr, size);
}

}
}   // namespace ns_Scaleform_AllocAddr_Free

// @f4 0x14243ea60  Scaleform/kernel/SF_AllocAddr.cpp:292
namespace ns_Scaleform_AllocAddr_GetFreeSize {
namespace Scaleform {
struct FreeNode {
    unsigned char treeLinks[0x18];
    FreeNode* child[2];
    unsigned char sizeTree[0x20];
    size_t size;
};
class AllocAddr {
public:
    size_t GetFreeSize() const;
    unsigned char allocator[0x10];
    FreeNode* root;
};
}
// src: recursive accumulation of the two address-tree branches
static inline void Scaleform_calcTreeSize(const Scaleform::FreeNode* node, size_t& total) {
    if (node) {
        total += node->size;
        Scaleform_calcTreeSize(node->child[0], total);
        Scaleform_calcTreeSize(node->child[1], total);
    }
}
// src: PC_PDB_2019 0x14243ea60
size_t Scaleform::AllocAddr::GetFreeSize() const {
    size_t size = 0;
    Scaleform_calcTreeSize(root, size);
    return size;
}
}   // namespace ns_Scaleform_AllocAddr_GetFreeSize

// @f4 0x14243ebe0  Scaleform/kernel/sf_radixtree.h:334
namespace ns_Scaleform_RadixTreeMulti_Insert_AllocAddrNode {
namespace Scaleform
{
typedef size_t UPInt;

struct AllocAddrNode
{
    AllocAddrNode* pPrev;
    AllocAddrNode* pNext;
    AllocAddrNode* AddrParent;
    AllocAddrNode* AddrChild[2];
    AllocAddrNode* SizeParent;
    AllocAddrNode* SizeChild[2];
    UPInt Addr;
    UPInt Size;
};

class AllocAddr
{
public:
    struct SizeAccessor
    {
        static UPInt GetKey(const AllocAddrNode* n) { return n->Size; }
        static AllocAddrNode** GetChildPtr(AllocAddrNode* n, UPInt i) { return &n->SizeChild[i]; }
        static void SetParent(AllocAddrNode* n, AllocAddrNode* p) { n->SizeParent = p; }
        static void ClearLinks(AllocAddrNode* n) { n->SizeParent = n->SizeChild[0] = n->SizeChild[1] = 0; }
    };
};

template <class T, class Accessor>
class RadixTreeMulti
{
public:
    void Insert(T* node);

    T* Root;
};

template <class T, class Accessor>
void RadixTreeMulti<T, Accessor>::Insert(T* node)
{
    node->pPrev = node;
    node->pNext = node;
    Accessor::ClearLinks(node);
    if (Root == 0) {
        Root = node;
        Accessor::SetParent(node, (T*)&Root);
        return;
    }

    T* tree = Root;
    UPInt key = Accessor::GetKey(node);
    UPInt bits = key;
    T** link;
    while (Accessor::GetKey(tree) != key) {
        link = Accessor::GetChildPtr(tree, bits >> (sizeof(UPInt) * 8 - 1));
        bits <<= 1;
        if (*link == 0) {
            *link = node;
            Accessor::SetParent(node, tree);
            return;
        }
        tree = *link;
    }
    node->pNext = tree->pNext;
    node->pPrev = tree;
    tree->pNext = node;
    node->pNext->pPrev = node;
}

// src: PC_PDB_2019 0x14243ebe0
template void RadixTreeMulti<AllocAddrNode, AllocAddr::SizeAccessor>::Insert(AllocAddrNode* node);
}  // namespace Scaleform
}   // namespace ns_Scaleform_RadixTreeMulti_Insert_AllocAddrNode

// @f4 0x14243ec60  Scaleform/kernel/sf_list.h:151
// A node whose back link at +0x08 may point at the node itself.
struct SelfLinkedNode {
    void* unk00;
    SelfLinkedNode* unk08;
};

// True when the node's back link points at the node itself.
bool Scaleform_List_Scaleform_AllocAddrNode_Scaleform_AllocAddrNode_IsEmpty(SelfLinkedNode* node) {
    return node->unk08 == node;
}

// @f4 0x14243ec70  Scaleform/kernel/sf_radixtree.h:386
namespace ns_Scaleform_RadixTreeMulti_PullBestGrEq_AllocAddrNode {
struct Result0;

struct Result0
{
	char pad00[0x8];
	unsigned __int64 u8;
};

Result0* Scaleform_RadixTree_FindGrEq_AllocAddrNode_AllocAddr();
void Scaleform_RadixTreeMulti_Remove_AllocAddrNode(unsigned __int64, unsigned __int64);

unsigned __int64 Scaleform_RadixTreeMulti_PullBestGrEq_AllocAddrNode(unsigned __int64 auiArg0)
{
	Result0* allocAddr = Scaleform_RadixTree_FindGrEq_AllocAddrNode_AllocAddr();
	unsigned __int64 v1;
	v1 = (unsigned __int64)allocAddr;
	if (allocAddr)
	{
	unsigned __int64 v0 = allocAddr->u8;
	Scaleform_RadixTreeMulti_Remove_AllocAddrNode(auiArg0, v0);
	v1 = v0;
	}
	return v1;
}
}   // namespace ns_Scaleform_RadixTreeMulti_PullBestGrEq_AllocAddrNode

// @f4 0x14243ed50  Scaleform/kernel/sf_radixtree.h:157
namespace ns_Scaleform_RadixTree_Remove_AllocAddrNode_AllocAddr_AddrAccessor {
struct AllocAddrNode
{
    char pad00[0x10];
    AllocAddrNode* parent;         // 0x10
    AllocAddrNode* children[2];    // 0x18 left, 0x20 right
};

struct Tree
{
    AllocAddrNode* root;

    void Scaleform_RadixTree_Remove_AllocAddrNode_AllocAddr_AddrAccessor(AllocAddrNode* node);
};

void Tree::Scaleform_RadixTree_Remove_AllocAddrNode_AllocAddr_AddrAccessor(AllocAddrNode* node)
{
    AllocAddrNode** slot = &node->children[1];
    AllocAddrNode* leaf = *slot;
    if (!leaf)
    {
        slot = &node->children[0];
        leaf = *slot;
    }
    if (leaf)
    {
        while (true)
        {
            AllocAddrNode** next = &leaf->children[1];
            AllocAddrNode* child = *next;
            if (!child)
            {
                next = &leaf->children[0];
                child = *next;
                if (!child)
                    break;
            }
            slot = next;
            leaf = child;
        }
        *slot = 0;
    }
    AllocAddrNode* parent = node->parent;
    if (parent)
    {
        if (node == root)
            root = leaf;
        else
            parent->children[parent->children[0] != node] = leaf;
        if (leaf)
        {
            leaf->parent = parent;
            AllocAddrNode* left = node->children[0];
            if (left)
            {
                leaf->children[0] = left;
                left->parent = leaf;
            }
            AllocAddrNode* right = node->children[1];
            if (right)
            {
                leaf->children[1] = right;
                right->parent = leaf;
            }
        }
    }
    node->children[1] = 0;
    node->children[0] = 0;
    node->parent = 0;
}
}   // namespace ns_Scaleform_RadixTree_Remove_AllocAddrNode_AllocAddr_AddrAccessor

// @f4 0x14243ee70  Scaleform/kernel/sf_radixtree.h:157
namespace ns_Scaleform_RadixTree_Remove_AllocAddrNode_AllocAddr_SizeAccessor {
struct AllocAddrNode
{
    float minimum[4];
    float maximum[4];
    uintptr_t payload;
    AllocAddrNode* parent;
    AllocAddrNode* children[2];
};

struct BoundsTree
{
    AllocAddrNode* root;
};

void Scaleform_RadixTree_Remove_AllocAddrNode_AllocAddr_SizeAccessor(BoundsTree* tree, AllocAddrNode* node)
{
    AllocAddrNode* replacement = node->children[1];
    AllocAddrNode* const empty = 0;
    AllocAddrNode** link = &node->children[1];
    if (replacement == empty)
    {
        replacement = node->children[0];
        link = &node->children[0];
    }
    if (replacement != empty)
    {
        for (;;)
        {
            AllocAddrNode** nextLink = &replacement->children[1];
            AllocAddrNode* next = *nextLink;
            if (!next)
            {
                nextLink = &replacement->children[0];
                next = *nextLink;
            }
            if (next == empty)
                break;
            link = nextLink;
            replacement = next;
        }
        *link = empty;
    }

    AllocAddrNode* parent = node->parent;
    if (parent)
    {
        if (node == tree->root)
            tree->root = replacement;
        else
            parent->children[parent->children[0] != node] = replacement;

        if (replacement != empty)
        {
            replacement->parent = parent;
            AllocAddrNode* left = node->children[0];
            if (left)
            {
                replacement->children[0] = left;
                left->parent = replacement;
            }
            AllocAddrNode* right = node->children[1];
            if (right)
            {
                replacement->children[1] = right;
                right->parent = replacement;
            }
        }
    }

    node->children[1] = empty;
    node->children[0] = empty;
    node->parent = empty;
}
}   // namespace ns_Scaleform_RadixTree_Remove_AllocAddrNode_AllocAddr_SizeAccessor

// @f4 0x14243ef30  Scaleform/kernel/sf_radixtree.h:353
uint64_t Scaleform_RadixTree_Remove_AllocAddrNode_AllocAddr_SizeAccessor(uint64_t, uint64_t, uint64_t);

void Scaleform_RadixTreeMulti_Remove_AllocAddrNode(uint64_t self, uint64_t node)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(node);
    if (!(value1 == node)) {
        const uint64_t value81 = *reinterpret_cast<const uint64_t*>(node + 0x8);
        *reinterpret_cast<uint64_t*>(value81) = value1;
        *reinterpret_cast<uint64_t*>(value1 + 0x8) = value81;
        const uint64_t value221 = *reinterpret_cast<const uint64_t*>(node + 0x28);
        if (!(value221 == 0)) {
            const uint64_t value311 = *reinterpret_cast<const uint64_t*>(self);
            if (!(node != value311)) {
                *reinterpret_cast<uint64_t*>(self) = value1;
            } else {
                const uint64_t value411 = *reinterpret_cast<const uint64_t*>(value221 + 0x30);
                *reinterpret_cast<uint64_t*>(value221 + (((static_cast<uint64_t>(0) & 0xffffffffffffff00ULL) | static_cast<uint8_t>(value411 != node)) * 8) + 0x30) = value1;
            }
            *reinterpret_cast<uint64_t*>(value1 + 0x28) = value221;
            const uint64_t value601 = *reinterpret_cast<const uint64_t*>(node + 0x30);
            if (!(value601 == 0)) {
                *reinterpret_cast<uint64_t*>(value1 + 0x30) = value601;
                *reinterpret_cast<uint64_t*>(value601 + 0x28) = value1;
            }
            const uint64_t value771 = *reinterpret_cast<const uint64_t*>(node + 0x38);
            if (!(value771 == 0)) {
                *reinterpret_cast<uint64_t*>(value1 + 0x38) = value771;
                *reinterpret_cast<uint64_t*>(value771 + 0x28) = value1;
            }
        }
        *reinterpret_cast<uint64_t*>(node + 0x38) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(node + 0x30) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(node + 0x28) = static_cast<uint64_t>(0);
    } else {
        Scaleform_RadixTree_Remove_AllocAddrNode_AllocAddr_SizeAccessor(self, node, value1);
    }
}

// @f4 0x14243efa0  Scaleform/kernel/SF_AllocAddr.cpp:271
namespace ns_Scaleform_AllocAddr_RemoveSegment {
struct AllocAddr;

struct AllocAddr
{
	char pad00[0x8];
	Member8_Object k8;
	Member10_Object k10;
    void RemoveSegment(unsigned __int64 auiArg1, unsigned __int64 auiArg2);
};

unsigned __int64 Scaleform_RadixTree_FindLeEq_AllocAddrNode(void*);
void Scaleform_RadixTreeMulti_Remove_AllocAddrNode(void*, unsigned __int64);
void Scaleform_RadixTree_Remove_AllocAddrNode_AllocAddr_AddrAccessor(void*, unsigned __int64);
void Scaleform_AllocAddr_splitNode(AllocAddr*, unsigned __int64, unsigned __int64, unsigned __int64);

void AllocAddr::RemoveSegment(unsigned __int64 addr, unsigned __int64 size)
{
	unsigned __int64 k102 = Scaleform_RadixTree_FindLeEq_AllocAddrNode(&k10);
	unsigned __int64 v0 = k102;
	Scaleform_RadixTreeMulti_Remove_AllocAddrNode(&k8, v0);
	Scaleform_RadixTree_Remove_AllocAddrNode_AllocAddr_AddrAccessor(&k10, v0);
	Scaleform_AllocAddr_splitNode(this, v0, addr, size);
}
}   // namespace ns_Scaleform_AllocAddr_RemoveSegment

// @f4 0x14243f060  Scaleform/kernel/SF_AllocAddr.cpp:281
namespace ns_Scaleform_calcTreeSize {
extern "C" void Scaleform_calcTreeSize(void* self, uint64_t* out);

struct Node {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

extern "C" void Scaleform_calcTreeSize(void* self, uint64_t* size)
{
    Node* node = static_cast<Node*>(self);
    if (node == nullptr) {
        return;
    }
    do {
        *size += node->unk48;
        Scaleform_calcTreeSize(node->unk18, size);
        node = reinterpret_cast<Node*>(node->unk20);
    } while (node != nullptr);
}
}   // namespace ns_Scaleform_calcTreeSize

// @f4 0x14243f0b0  Scaleform/kernel/SF_AllocAddr.cpp:59
namespace ns_Scaleform_AllocAddr_destroyAll {
namespace Scaleform
{

class MemoryHeap
{
public:
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Free(void* pAddress);
};

// Node of the alloc-address radix tree.  // src: reasoned
struct AllocAddrNode
{
    AllocAddrNode* pPrev;
    AllocAddrNode* pNext;
    AllocAddrNode* pSizeChild;      // not used here
    AllocAddrNode* pAddrChild[2];
};

// Intrusive doubly linked list with an embedded root sentinel.  // src: reasoned
template <class T>
class List
{
public:
    struct Node
    {
        T* pPrev;
        T* pNext;
    };

    Node Root;

    List()
    {
        Root.pPrev = (T*)&Root;
        Root.pNext = (T*)&Root;
    }

    bool IsEmpty() const
    {
        return Root.pNext == (T*)&Root;
    }

    T* GetFirst() const
    {
        return Root.pNext;
    }

    void PushBack(T* pNode)
    {
        pNode->pPrev = Root.pPrev;
        pNode->pNext = (T*)&Root;
        Root.pPrev->pNext = pNode;
        Root.pPrev = pNode;
    }

    static void Remove(T* pNode)
    {
        pNode->pPrev->pNext = pNode->pNext;
        pNode->pNext->pPrev = pNode->pPrev;
    }
};

// Binary radix tree over its root node.  // src: reasoned
struct RadixTree
{
    AllocAddrNode* Root;
};

static void Scaleform_linearizeTree(AllocAddrNode* pNode, List<AllocAddrNode>* pList)
{
    if (pNode != nullptr)
    {
        Scaleform_linearizeTree(pNode->pAddrChild[0], pList);
        switch ((uintptr_t)pNode & 15)
        {
            case 0: pList->PushBack(pNode); break;
            case 1: pList->PushBack(pNode); break;
            case 2: pList->PushBack(pNode); break;
            case 3: pList->PushBack(pNode); break;
            case 4: pList->PushBack(pNode); break;
            case 5: pList->PushBack(pNode); break;
            case 6: pList->PushBack(pNode); break;
            case 7: pList->PushBack(pNode); break;
            case 8: pList->PushBack(pNode); break;
            case 9: pList->PushBack(pNode); break;
            case 10: pList->PushBack(pNode); break;
            case 11: pList->PushBack(pNode); break;
            case 12: pList->PushBack(pNode); break;
            case 13: pList->PushBack(pNode); break;
            case 14: pList->PushBack(pNode); break;
            default: pList->PushBack(pNode); break;
        }
        Scaleform_linearizeTree(pNode->pAddrChild[1], pList);
    }
}

class AllocAddr
{
public:
    void destroyAll();

private:
    MemoryHeap* pNodeHeap;
    RadixTree SizeTree;
    RadixTree AddrTree;
};

// src: PC_PDB_2019 0x14243f0b0
void AllocAddr::destroyAll()
{
    List<AllocAddrNode> nodes;

    AllocAddrNode* pRoot = AddrTree.Root;
    if (pRoot != nullptr)
    {
        Scaleform_linearizeTree(pRoot->pAddrChild[0], &nodes);
        nodes.PushBack(pRoot);
        Scaleform_linearizeTree(pRoot->pAddrChild[1], &nodes);
    }
    AddrTree.Root = nullptr;
    SizeTree.Root = nullptr;

    while (!nodes.IsEmpty())
    {
        AllocAddrNode* pNode = nodes.GetFirst();
        List<AllocAddrNode>::Remove(pNode);
        pNodeHeap->Free(pNode);
    }
}

} // namespace Scaleform
}   // namespace ns_Scaleform_AllocAddr_destroyAll

// @f4 0x14243f170  Scaleform/kernel/SF_AllocAddr.cpp:48
namespace ns_Scaleform_linearizeTree {
// One node of the tree: the forward link, the back link, the first child and
// the next sibling.  src: reasoned name
struct AllocAddrNode {
    AllocAddrNode* m_pNext0;      // +0x00
    void* m_pPrev8;      // +0x08
    uint8_t m_pad10[0x08];
    AllocAddrNode* m_pChild18;    // +0x18
    AllocAddrNode* m_pSibling20;  // +0x20
};

// The list the nodes are relinked into.  src: reasoned name
struct NodeList {
    AllocAddrNode* m_pHead;   // +0x00
};

// Flattens the tree into the list, children before their parent.
// src: reasoned name
extern "C" void Scaleform_linearizeTree(AllocAddrNode* root, NodeList* nodes)
{
    if (root == NULL)
        return;

    do
    {
        Scaleform_linearizeTree(root->m_pChild18, nodes);

        root->m_pNext0 = nodes->m_pHead;
        root->m_pPrev8 = nodes;
        nodes->m_pHead->m_pPrev8 = root;
        nodes->m_pHead = root;
        root = root->m_pSibling20;
    } while (root != NULL);
}
}   // namespace ns_Scaleform_linearizeTree

// @f4 0x14243f1d0  Scaleform/kernel/SF_AllocAddr.cpp:131
namespace ns_Scaleform_AllocAddr_mergeNodes {
// src: PC_PDB_2019 0x14243f1d0 (function name, class names)
// src: PDB 1.10.155 (members, parameter names, layouts, base classes, template arguments, virtual slots, helper names)
namespace Scaleform
{
    struct AllocInfo;
    class SysAllocPaged;

    // src: PDB 1.10.155 (virtual slots up to Free)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t arena, SysAllocPaged* allocator) = 0;
        virtual void DestroyArena(size_t arena) = 0;
        virtual bool ArenaIsEmpty(size_t arena) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
        virtual void SetLimitHandler(LimitHandler* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const AllocInfo* info = 0) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info = 0) = 0;
        virtual void* Realloc(void* old, size_t newSize) = 0;
        virtual void Free(void* memory) = 0;
    };

    // src: PDB 1.10.155 (members)
    struct AllocAddrNode
    {
        uint8_t unknown000[0x40];
        unsigned __int64 Addr;
        unsigned __int64 Size;
    };

    // src: PDB 1.10.155 (Remove)
    template <class NodeT, class KeyT>
    class RadixTree
    {
    public:
        void Remove(NodeT* item);

        NodeT* Root;
    };

    // src: PDB 1.10.155 (Remove)
    template <class NodeT, class KeyT>
    class RadixTreeMulti
    {
    public:
        void Remove(NodeT* item);

        NodeT* Root;
    };

    // src: PDB 1.10.155 (members, SizeAccessor, AddrAccessor, mergeNodes, pushNode, pullNode)
    class AllocAddr
    {
    public:
        struct SizeAccessor;
        struct AddrAccessor;

        unsigned __int64 mergeNodes(AllocAddrNode* prev, AllocAddrNode* next, unsigned __int64 addr, unsigned __int64 size);

    private:
        void pushNode(AllocAddrNode* node, unsigned __int64 addr, unsigned __int64 size);

        // a free block leaves both trees
        void pullNode(AllocAddrNode* block)
        {
            SizeTree.Remove(block);
            AddrTree.Remove(block);
        }

        MemoryHeap* pNodeHeap;
        RadixTreeMulti<AllocAddrNode, SizeAccessor> SizeTree;
        RadixTree<AllocAddrNode, AddrAccessor> AddrTree;
    };

    unsigned __int64 AllocAddr::mergeNodes(AllocAddrNode* prev, AllocAddrNode* next, unsigned __int64 addr, unsigned __int64 size)
    {
        // the freed range joins whichever free neighbours touch it; the result is the size of the joined block
        unsigned __int64 total;
        if (prev && next)
        {
            total = prev->Size + size + next->Size;
            pullNode(prev);
            pullNode(next);
            pushNode(prev, prev->Addr, total);
            pNodeHeap->Free(next);
        }
        else if (prev)
        {
            total = prev->Size + size;
            pullNode(prev);
            pushNode(prev, prev->Addr, total);
        }
        else if (next)
        {
            total = next->Size + size;
            pullNode(next);
            pushNode(next, addr, total);
        }
        else
        {
            total = size;
            next = static_cast<AllocAddrNode*>(pNodeHeap->Alloc(sizeof(AllocAddrNode)));
            pushNode(next, addr, size);
        }
        return total;
    }
}
}   // namespace ns_Scaleform_AllocAddr_mergeNodes

// @f4 0x14243f320  Scaleform/kernel/SF_AllocAddr.cpp:93
namespace ns_Scaleform_AllocAddr_pullBest {
struct AllocAddr;
struct Result0;

struct AllocAddr
{
	char pad00[0x8];
	Member8_Object k8;
	Member10_Object k10;
    unsigned __int64 pullBest();
};

struct Result0
{
	char pad00[0x8];
	unsigned __int64 u8;
};

Result0* Scaleform_RadixTree_FindGrEq_AllocAddrNode_AllocAddr(void*);
void Scaleform_RadixTreeMulti_Remove_AllocAddrNode(void*, unsigned __int64);
void Scaleform_RadixTree_Remove_AllocAddrNode_AllocAddr_AddrAccessor(void*, unsigned __int64);

unsigned __int64 AllocAddr::pullBest()
{
	Result0* r0 = Scaleform_RadixTree_FindGrEq_AllocAddrNode_AllocAddr(&k8);
	unsigned __int64 v1;
	v1 = (unsigned __int64)r0;
	if (r0)
	{
	unsigned __int64 v0 = r0->u8;
	Scaleform_RadixTreeMulti_Remove_AllocAddrNode(&k8, v0);
	if (v0)
	{
	Scaleform_RadixTree_Remove_AllocAddrNode_AllocAddr_AddrAccessor(&k10, v0);
	}
	v1 = v0;
	}
	return v1;
}
}   // namespace ns_Scaleform_AllocAddr_pullBest

// @f4 0x14243f380  Scaleform/kernel/SF_AllocAddr.cpp:85
namespace ns_Scaleform_AllocAddr_pullNode {
struct AllocAddr;

struct AllocAddr
{
	char pad00[0x8];
	Member8_Object k8;
	Member10_Object k10;
    void pullNode(unsigned __int64 auiArg1);
};

void Scaleform_RadixTreeMulti_Remove_AllocAddrNode(void*);
void Scaleform_RadixTree_Remove_AllocAddrNode_AllocAddr_AddrAccessor(void*, unsigned __int64);

void AllocAddr::pullNode(unsigned __int64 node)
{
	Scaleform_RadixTreeMulti_Remove_AllocAddrNode(&k8);
	Scaleform_RadixTree_Remove_AllocAddrNode_AllocAddr_AddrAccessor(&k10, node);
}
}   // namespace ns_Scaleform_AllocAddr_pullNode

// @f4 0x14243f3b0  Scaleform/kernel/SF_AllocAddr.cpp:75
namespace ns_Scaleform_AllocAddr_pushNode {
// src: PC_PDB_2019 0x14243f3b0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member, method and template names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    class MemoryHeap;

    // src: PDB 1.10.155 (class template, its two links)
    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    // src: PDB 1.10.155 (struct, base, members): a free block, linked by address and by size
    struct AllocAddrNode : public ListNode<AllocAddrNode>
    {
        AllocAddrNode* AddrParent;
        AllocAddrNode* AddrChild[2];
        AllocAddrNode* SizeParent;
        AllocAddrNode* SizeChild[2];
        unsigned __int64 Addr;
        unsigned __int64 Size;
    };

    // src: PDB 1.10.155 (class template, member Root, Insert): a binary tree keyed on the bits of a word, high bit first
    template <class Item, class Access>
    class RadixTree
    {
    public:
        // links the node in; a node already there with the same key is left alone
        Item* Insert(Item* node)
        {
            Item** rootLink = &Root;

            Access::ClearLinks(node);

            if (Root == 0)
            {
                *rootLink = node;
                Access::SetParent(node, reinterpret_cast<Item*>(rootLink));
            }
            else
            {
                unsigned __int64 nodeKey = Access::GetKey(node);
                unsigned __int64 remaining = nodeKey;
                Item* current = *rootLink;
                for (;;)
                {
                    if (Access::GetKey(current) == nodeKey)
                    {
                        return current;
                    }
                    Item** slot = Access::GetChildPtr(current, (remaining >> 63) & 1);
                    remaining <<= 1;

                    if (*slot != 0)
                    {
                        current = *slot;
                    }
                    else
                    {
                        *slot = node;
                        Access::SetParent(node, current);
                        break;
                    }
                }
            }
            return 0;
        }

        Item* Root;
    };

    // src: PDB 1.10.155 (class template, Insert)
    template <class Item, class Access>
    class RadixTreeMulti
    {
    public:
        void Insert(Item* node);

        unsigned char unknown000[8];
    };

    // src: PDB 1.10.155 (class, members pNodeHeap, SizeTree and AddrTree, the nested accessors, pushNode)
    class AllocAddr
    {
    public:
        struct SizeAccessor
        {
        };

        // src: PDB 1.10.155 (struct, GetKey, GetChildPtr, SetParent, ClearLinks): the address tree's links
        struct AddrAccessor
        {
            static unsigned __int64 GetKey(const AllocAddrNode* node) { return node->Addr; }
            static AllocAddrNode** GetChildPtr(AllocAddrNode* node, unsigned __int64 i) { return &node->AddrChild[i]; }
            static void SetParent(AllocAddrNode* node, AllocAddrNode* parent) { node->AddrParent = parent; }
            static void ClearLinks(AllocAddrNode* node) { node->AddrParent = node->AddrChild[0] = node->AddrChild[1] = 0; }
        };

        MemoryHeap* pNodeHeap;
        RadixTreeMulti<AllocAddrNode, SizeAccessor> SizeTree;
        RadixTree<AllocAddrNode, AddrAccessor> AddrTree;

    private:
        void pushNode(AllocAddrNode* node, unsigned __int64 addr, unsigned __int64 size);
    };

    void AllocAddr::pushNode(AllocAddrNode* node, unsigned __int64 addr, unsigned __int64 size)
    {
        node->Addr = addr;
        node->Size = size;
        SizeTree.Insert(node);
        AddrTree.Insert(node);
    }
}
}   // namespace ns_Scaleform_AllocAddr_pushNode

// @f4 0x14243f450  Scaleform/kernel/SF_AllocAddr.cpp:105
namespace ns_Scaleform_AllocAddr_splitNode {
namespace Scaleform {

class MemoryHeap
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09();
    virtual void* Alloc(size_t size, size_t flags);     // 0x50
    virtual void v11();
    virtual void Free(void* ptr);                       // 0x60
};

struct AllocAddrNode
{
    char pad00[0x40];
    uint64_t Addr;      // 0x40
    uint64_t Size;      // 0x48
};

class AllocAddr
{
public:
    void splitNode(AllocAddrNode* node, uint64_t addr, uint64_t size);

    MemoryHeap* pNodeHeap;      // 0x00
private:
    void pushNode(AllocAddrNode* node, uint64_t addr, uint64_t size);
};

// src: PC_PDB_2019 0x14243f450
void AllocAddr::splitNode(AllocAddrNode* node, uint64_t addr, uint64_t size)
{
    uint64_t freeBytesBefore = addr - node->Addr;
    uint64_t freeBytesAfter = node->Addr + node->Size - addr - size;
    if (freeBytesBefore)
    {
        pushNode(node, node->Addr, freeBytesBefore);
        if (freeBytesAfter)
        {
            AllocAddrNode* newNode = (AllocAddrNode*)pNodeHeap->Alloc(sizeof(AllocAddrNode), 0);
            pushNode(newNode, addr + size, freeBytesAfter);
        }
    }
    else
    {
        if (freeBytesAfter)
            pushNode(node, addr + size, freeBytesAfter);
        else
            pNodeHeap->Free(node);
    }
}

}
}   // namespace ns_Scaleform_AllocAddr_splitNode

// @f4 0x142440140
// Reverses the byte order of a 16-bit value when size is 2, and of a 32-bit value otherwise.  src: reasoned name
unsigned int SwapByteOrder(unsigned int value, int size)
{
    if (size == 2) {
        return (value >> 8 & 0xFF) | (value & 0xFF) << 8;
    }
    return ((value & 0xFF0000 | value >> 16) >> 8) | ((value & 0xFF00 | value << 16) << 8);
}

// @f4 0x142440330
namespace f4m_142440330 {
// src: expat 2.1.0 xmltok.c (the version string "expat_2.1.0" is in the executable).
// The UTF-8 name tables live at fixed addresses in the image:
// namePages is namePages (256 bytes of page indices) and namingBitmap is namingBitmap.

extern const unsigned char namePages[];
extern const int namingBitmap[];

struct ENCODING;

int utf8_isName3(const ENCODING *enc, const char *p)
{
  const unsigned char *byte = (const unsigned char *)p;
  return namingBitmap[(namePages[((byte[0] & 0xF) << 4) + ((byte[1] >> 2) & 0xF)] << 3) + ((byte[1] & 3) << 1) + ((byte[2] >> 5) & 1)] & (1 << (byte[2] & 0x1F));
}
}   // namespace f4m_142440330

// @f4 0x1424403f0
namespace f4m_1424403f0 {
struct encoding;
extern const unsigned char nmstrtPages[]; /* nmstrtPages */
extern const unsigned namingBitmap[];      /* namingBitmap */

/* src: Expat 2.1.0 xmltok.c, UTF8_GET_NAMING3 */
int utf8_isNmstrt3(const struct encoding* enc, const char* p)
{
    const unsigned char* bytes = (const unsigned char*)p;
    return namingBitmap[(nmstrtPages[((bytes[0] & 0xF) << 4)
                                       + ((bytes[1] >> 2) & 0xF)] << 3)
                         + ((bytes[1] & 3) << 1) + ((bytes[2] >> 5) & 1)]
           & (1 << (bytes[2] & 0x1F));
}
}   // namespace f4m_1424403f0

// @f4 0x142443f00
void little2_toUtf16(void* self, const uint8_t** fromNext, const uint8_t* fromEnd, char** toNext, char* toEnd)
{
    const uint8_t* from = *fromNext;
    if (fromEnd - from > ((toEnd - *toNext) & ~(int64_t)1))
    {
        if ((fromEnd[-1] & 0xf8) == 0xd8)
            fromEnd -= 2;
    }
    if (from != fromEnd)
    {
        do
        {
            char* to = *toNext;
            if (to == toEnd)
                break;
            const uint8_t* p = *fromNext;
            *(uint16_t*)to = (uint16_t)((p[1] << 8) | p[0]);
            *toNext += 2;
            *fromNext += 2;
        } while (*fromNext != fromEnd);
    }
}
