// Functions of Scaleform/kernel/heappt/HeapPT_Granulator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <cstring>
#include <stddef.h>
#include "shared/Pointer.h"

// @f4 0x14241d590  Scaleform/kernel/sf_list.h:362
struct Object;

struct Object
{
	char pad00[0x8];
	Object* p8;
	Object* p10;
};

Object* Scaleform_List2_ctor(Object* apThis)
{
	apThis->p8 = apThis;
	apThis->p10 = apThis;
	return apThis;
}

// @f4 0x14241d5a0  Scaleform/kernel/sf_list.h:133
// Stand-in (Q5 flagged until include/ has the class).
struct Cls {
    void* f00;              // +0x00
    void* f08;              // +0x08

    Cls* Scaleform_List_Scaleform_HeapPT_HdrPage_Scaleform_HeapPT_HdrPage_ctor();
};

Cls* Cls::Scaleform_List_Scaleform_HeapPT_HdrPage_Scaleform_HeapPT_HdrPage_ctor()
{
    f00 = this;
    f08 = this;
    return this;
}

// @f4 0x14241d5b0  Scaleform/kernel/sf_radixtree.h:66
Pointer* Scaleform_RadixTree_ctor_TreeSeg(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x14241d6e0  Scaleform/kernel/heappt/HeapPT_Granulator.cpp:238
namespace ns_Scaleform_HeapPT_Granulator_Alloc {
struct TreeSeg
{
    char pad00[0x30];
    int64_t count;      // 0x30
};

struct Table;

void* Scaleform_HeapPT_AllocLite_Alloc(Table* table, void* a, void* b, TreeSeg** out);

struct Granulator
{
    char pad00[0x98];
    char table[8];      // 0x98

    void* Acquire(void* a, void* b)
    {
        TreeSeg* found;
        void* result = Scaleform_HeapPT_AllocLite_Alloc((Table*)table, a, b, &found);
        if (result)
            ++found->count;
        return result;
    }
    bool Scaleform_HeapPT_Granulator_allocSegment(void* a, void* b);
    void* Scaleform_HeapPT_Granulator_Alloc(void* a, void* b);
};

void* Granulator::Scaleform_HeapPT_Granulator_Alloc(void* size, void* alignSize)
{
    void* result = Acquire(size, alignSize);
    if (result)
        return result;
    if (!Scaleform_HeapPT_Granulator_allocSegment(size, alignSize))
        return 0;
    result = Acquire(size, alignSize);
    if (result)
        return result;
    if (!Scaleform_HeapPT_Granulator_allocSegment(size, alignSize))
        return 0;
    return Acquire(size, alignSize);
}
}   // namespace ns_Scaleform_HeapPT_Granulator_Alloc

// @f4 0x14241d7e0  Scaleform/kernel/sf_radixtree.h:266
namespace ns_Scaleform_RadixTree_FindLeEq_TreeSeg {
namespace Scaleform
{
    typedef size_t UPInt;

    namespace HeapPT
    {
        struct HdrPage;

        struct TreeSeg
        {
            TreeSeg*       AddrParent;
            TreeSeg*       AddrChild[2];
            HdrPage*       Headers;
            unsigned char* Buffer;
            UPInt          Size;
            UPInt          UseCount;
            unsigned long  AlignShift;
            unsigned long  HeadBytes;
        };

        class Granulator
        {
        public:
            // Orders the segment tree by buffer address.
            struct SegTreeAccessor
            {
                static UPInt GetKey(const TreeSeg* n) { return UPInt(n->Buffer); }
                static const TreeSeg* GetChild(const TreeSeg* n, UPInt i) { return n->AddrChild[i]; }
            };
        };
    }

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
        // src: PC_PDB_2019 0x14241d7e0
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

    template const HeapPT::TreeSeg* RadixTree<HeapPT::TreeSeg, HeapPT::Granulator::SegTreeAccessor>::FindLeEq(UPInt key) const;
}
}   // namespace ns_Scaleform_RadixTree_FindLeEq_TreeSeg

// @f4 0x14241d890  Scaleform/kernel/heappt/HeapPT_Granulator.cpp:280
namespace ns_Scaleform_HeapPT_Granulator_Free {
struct TreeSeg {
    char pad00[0x30];
    int64_t refCount;       // 0x30
};

struct Granulator {
    char pad00[0x88];
    char first[0x10];       // 0x88
    char second[0x10];      // 0x98

    bool Scaleform_HeapPT_Granulator_Free(void* a, void* b, void* c);
};

TreeSeg* Scaleform_RadixTree_FindLeEq_HeapPT(void* self);
void Scaleform_HeapPT_AllocLite_Free(void* self, TreeSeg* node, void* a, void* b, void* c);
bool Scaleform_HeapPT_Granulator_freeSegment(Granulator* self, TreeSeg* node);

bool Granulator::Scaleform_HeapPT_Granulator_Free(void* ptr, void* size, void* alignSize)
{
    TreeSeg* node = Scaleform_RadixTree_FindLeEq_HeapPT(first);
    Scaleform_HeapPT_AllocLite_Free(second, node, ptr, size, alignSize);
    if (--node->refCount == 0)
        return Scaleform_HeapPT_Granulator_freeSegment(this, node);
    return true;
}
}   // namespace ns_Scaleform_HeapPT_Granulator_Free

// @f4 0x14241dac0  Scaleform/kernel/heappt/HeapPT_Granulator.cpp:298
namespace ns_Scaleform_HeapPT_Granulator_ReallocInPlace {
// Resizing a granulator block in place: the lite allocator tries first; when the
// segment itself has to shrink or grow the system allocator reallocates it and
// the footprint and segment bounds follow.

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned int     UInt32;
typedef unsigned short   UPIntHalf;
typedef unsigned char    UByte;

class SysAllocPaged
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual bool ReallocSegment(void* oldPtr, UPInt oldSize, UPInt newSize, UPInt alignSize);
};

template <class T, class Accessor>
class RadixTree
{
public:
    const T* FindLeEq(UPInt key) const;

    void* Root;
};

namespace HeapPT {

struct HdrPage;

struct TreeSeg
{
    void* unk00;
    void* unk08;
    void* unk10;
    HdrPage* Headers;
    UByte* Buffer;
    UPInt Size;
    void* unk30;
    unsigned AlignShift;
    unsigned HeadBytes;
};

class AllocLite
{
public:
    enum ReallocResult
    {
        ReallocSucceeded,
        ReallocShrinkedAtTail,
        ReallocFailed,
        ReallocFailedAtTail
    };

    ReallocResult ReallocInPlace(TreeSeg* seg, void* oldPtr, UPInt oldSize, UPInt newSize, UPInt alignSize);
    bool TrimAt(TreeSeg* seg, UByte* ptr);
    void Extend(TreeSeg* seg, UPInt incSize);
    UPInt GetMinSize() const { return MinSize; }

    void* unk00;
    UPInt MinSize;
};

class Granulator
{
public:
    struct SegTreeAccessor
    {
    };

    bool ReallocInPlace(void* oldPtr, UPInt oldSize, UPInt newSize, UPInt alignSize);

private:
    bool hasHeaders(const TreeSeg* seg) const
    {
        return (UByte*)seg->Headers + HdrPageSize == seg->Buffer;
    }

    UByte* getSegBase(TreeSeg* seg)
    {
        UPInt  hdrSize = hasHeaders(seg) ? HdrPageSize : 0;
        return seg->Buffer - hdrSize - seg->HeadBytes;
    }

    UPInt getSegSize(const TreeSeg* seg) const
    {
        UPInt  hdrSize = hasHeaders(seg) ? HdrPageSize : 0;
        UPInt  tailBytes = seg->HeadBytes ? Allocator.GetMinSize() - seg->HeadBytes : 0;
        return seg->Size + hdrSize + seg->HeadBytes + tailBytes;
    }

public:
    SysAllocPaged* pSysAlloc;
    UPInt Granularity;
    UPInt HdrPageSize;
    UPInt HdrCapacity;
    UPInt MinAlign;
    UPInt MaxAlign;
    bool HasRealloc;
    unsigned char unk31[0x07];
    void* unk38[8];
    unsigned char unk78[0x10];
    RadixTree<TreeSeg, SegTreeAccessor> UsedSeg;
    UPInt Footprint;
    AllocLite Allocator;
};

// src: PC_PDB_2019 0x14241dac0
bool Granulator::ReallocInPlace(void* oldPtr, UPInt oldSize, UPInt newSize, UPInt alignSize)
{
    if (alignSize < Allocator.GetMinSize())
        alignSize = Allocator.GetMinSize();

    bool ret = false;
    TreeSeg* seg = (TreeSeg*)UsedSeg.FindLeEq(UPInt(oldPtr));

    AllocLite::ReallocResult res =
        Allocator.ReallocInPlace(seg, oldPtr, oldSize, newSize, alignSize);

    if (!HasRealloc)
    {
        return res < AllocLite::ReallocFailed;
    }

    if (res == AllocLite::ReallocSucceeded)
    {
        return true;
    }

    UByte* segBase    = getSegBase(seg);
    UPInt  oldSegSize = getSegSize(seg);
    UPInt  newSegSize;

    UPInt buffer = UPInt(segBase);
    UPInt oldEnd = UPInt(oldPtr) - buffer + oldSize;
    UPInt newEnd = UPInt(oldPtr) - buffer + newSize;
    oldEnd = (oldEnd + alignSize-1) & ~(alignSize-1);
    newEnd = (newEnd + alignSize-1) & ~(alignSize-1);
    oldEnd = (oldEnd + Granularity-1) / Granularity * Granularity;
    newEnd = (newEnd + Granularity-1) / Granularity * Granularity;

    if (res == AllocLite::ReallocShrinkedAtTail)
    {
        if (newEnd < oldEnd)
        {
            newSegSize = buffer + newEnd - UPInt(segBase);
            Allocator.TrimAt(seg, (UByte*)(buffer + newEnd));
            if (pSysAlloc->ReallocSegment(segBase, oldSegSize, newSegSize,
                                          UPInt(1) << seg->AlignShift))
            {
                Footprint -= oldSegSize - newSegSize;
            }
            else
            {
                Allocator.Extend(seg, oldSegSize - newSegSize);
            }
        }
        return true;
    }

    if (res == AllocLite::ReallocFailedAtTail)
    {
        while (newEnd <= oldEnd)
        {
            newEnd += Granularity;
        }
        newSegSize = buffer + newEnd - UPInt(segBase);
        if (pSysAlloc->ReallocSegment(segBase, oldSegSize, newSegSize,
                                      UPInt(1) << seg->AlignShift))
        {
            Footprint += newSegSize - oldSegSize;
            Allocator.Extend(seg, newSegSize - oldSegSize);
            Allocator.ReallocInPlace(seg, oldPtr, oldSize, newSize, alignSize);
            return true;
        }
    }

    return ret;
}

}  // namespace HeapPT
}  // namespace Scaleform
}   // namespace ns_Scaleform_HeapPT_Granulator_ReallocInPlace

// @f4 0x14241ddd0  Scaleform/kernel/sf_radixtree.h:157
struct TreeNode
{
    TreeNode* parent;
    TreeNode* child[2];
};

struct Tree
{
    TreeNode* root;

    void Scaleform_RadixTree_Remove_TreeSeg(TreeNode* node);
};

void Tree::Scaleform_RadixTree_Remove_TreeSeg(TreeNode* node)
{
    TreeNode** link = &node->child[1];
    TreeNode* leaf = *link;
    if (!leaf)
    {
        link = &node->child[0];
        leaf = *link;
    }
    if (leaf)
    {
        while (true)
        {
            TreeNode** next = &leaf->child[1];
            TreeNode* n = *next;
            if (!n)
            {
                next = &leaf->child[0];
                n = *next;
                if (!n)
                {
                    break;
                }
            }
            link = next;
            leaf = n;
        }
        *link = nullptr;
    }
    TreeNode* parent = node->parent;
    if (parent)
    {
        if (node == root)
        {
            root = leaf;
        }
        else
        {
            parent->child[parent->child[0] != node] = leaf;
        }
        if (leaf)
        {
            leaf->parent = parent;
            TreeNode* left = node->child[0];
            if (left)
            {
                leaf->child[0] = left;
                left->parent = leaf;
            }
            TreeNode* right = node->child[1];
            if (right)
            {
                leaf->child[1] = right;
                right->parent = leaf;
            }
        }
    }
    node->child[1] = nullptr;
    node->child[0] = nullptr;
    node->parent = nullptr;
}

// @f4 0x14241dee0  Scaleform/kernel/heappt/HeapPT_Granulator.cpp:403
void Scaleform_HeapPT_AllocLite_VisitMem(unsigned __int64, unsigned __int64, unsigned int);

void Scaleform_HeapPT_Granulator_VisitMem(unsigned __int64 auiArg0, unsigned __int64 auiArg1, void*, unsigned int auiArg3)
{
	Scaleform_HeapPT_AllocLite_VisitMem(auiArg0 + 0x98, auiArg1, (unsigned int)auiArg3);
}

// @f4 0x14241def0  Scaleform/kernel/heappt/HeapPT_Granulator.cpp:427
// Stand-in owner for the target (Q5 flagged until include/ has the class): an unknown
// body, the heap block whose data pointer is passed along, and the spin lock subobject.
class Scaleform_HeapPT_Granulator_VisitSegments_class {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    BSTArrayHeapAllocator m_heap;   // +0x88 (data at +0x88, capacity at +0x90)
    BSSpinLock m_lock;              // +0x98

    void Scaleform_HeapPT_Granulator_VisitSegments(void* arg2, uint32_t arg3, uint32_t arg4);
};

void Scaleform_HeapPT_Granulator_visitSegments(Scaleform_HeapPT_Granulator_VisitSegments_class* self, void* data, void* arg2, uint32_t arg3);
void Scaleform_HeapPT_AllocLite_VisitUnused(BSSpinLock* lock, void* arg2, uint32_t arg4);

// Hands the heap block's data to the first routine with the owner as context, then runs
// the second routine on the lock member, forwarding the saved arguments.
void Scaleform_HeapPT_Granulator_VisitSegments_class::Scaleform_HeapPT_Granulator_VisitSegments(void* self, uint32_t visitor, uint32_t catSeg)
{
    Scaleform_HeapPT_Granulator_visitSegments(this, m_heap.data, self, visitor);
    return Scaleform_HeapPT_AllocLite_VisitUnused(&m_lock, self, catSeg);
}

// @f4 0x14241df40  Scaleform/kernel/heappt/HeapPT_Granulator.cpp:81
namespace ns_Scaleform_HeapPT_Granulator_allocSegment {
extern const unsigned char Scaleform_Alg_UpperBitTable[256];

namespace Scaleform {

typedef unsigned char UByte;
typedef unsigned int UInt32;
typedef unsigned __int64 UPInt;

namespace Alg {
    inline UByte UpperBit(UPInt val) {
        if (val & 0xFFFFFFFF00000000ULL) {
            if (val & 0xFFFF000000000000ULL) {
                if (val & 0xFF00000000000000ULL) {
                    return (UByte)(Scaleform_Alg_UpperBitTable[val >> 56] + 56);
                }
                return (UByte)(Scaleform_Alg_UpperBitTable[(val >> 48) & 0xFF] + 48);
            }
            if (val & 0x0000FF0000000000ULL) {
                return (UByte)(Scaleform_Alg_UpperBitTable[(val >> 40) & 0xFF] + 40);
            }
            return (UByte)(Scaleform_Alg_UpperBitTable[(val >> 32) & 0xFF] + 32);
        }
        if (val & 0x00000000FFFF0000ULL) {
            if (val & 0x00000000FF000000ULL) {
                return (UByte)(Scaleform_Alg_UpperBitTable[(val >> 24) & 0xFF] + 24);
            }
            return (UByte)(Scaleform_Alg_UpperBitTable[(val >> 16) & 0xFF] + 16);
        }
        if (val & 0x000000000000FF00ULL) {
            return (UByte)(Scaleform_Alg_UpperBitTable[(val >> 8) & 0xFF] + 8);
        }
        return Scaleform_Alg_UpperBitTable[val & 0xFF];
    }
}

class SysAllocPaged {
public:
    virtual ~SysAllocPaged() {}
    virtual bool InitHeapEngine(const void* params) = 0;
    virtual bool ShutdownHeapEngine() = 0;
    virtual void GetInfo(void* info) const = 0;
    virtual void* Alloc(UPInt size, UPInt align) = 0;
};

template <class T>
struct ListNode {
    T* pPrev;
    T* pNext;
};

template <class T, class B = T>
class List {
public:
    ListNode<T> Root;

    void PushBack(T* elem) {
        elem->pPrev = Root.pPrev;
        elem->pNext = (T*)&Root;
        Root.pPrev->pNext = elem;
        Root.pPrev = elem;
    }
};

template <class T, class Accessor>
class List2 {
public:
    T Root;

    bool IsEmpty() const {
        return Accessor::GetNext(&Root) == &Root;
    }

    T* GetFirst() {
        return Accessor::GetNext(&Root);
    }

    void PushBack(T* elem) {
        Accessor::SetPrev(elem, Accessor::GetPrev(&Root));
        Accessor::SetNext(elem, &Root);
        Accessor::SetNext(Accessor::GetPrev(&Root), elem);
        Accessor::SetPrev(&Root, elem);
    }

    static void Remove(T* elem) {
        Accessor::SetNext(Accessor::GetPrev(elem), Accessor::GetNext(elem));
        Accessor::SetPrev(Accessor::GetNext(elem), Accessor::GetPrev(elem));
    }
};

template <class T, class Accessor>
class RadixTree {
public:
    T* Root;

    T* Insert(T* n) {
        Accessor::SetChild(n, 1, 0);
        Accessor::SetChild(n, 0, 0);
        Accessor::SetParent(n, 0);
        T* p = (T*)&Root;
        if (Root == 0) {
            Root = n;
        } else {
            p = *(T**)p;
            UPInt key = Accessor::GetKey(n);
            UPInt bits = key;
            for (;;) {
                if (Accessor::GetKey(p) == key) {
                    return p;
                }
                UPInt side = bits >> (sizeof(UPInt) * 8 - 1);
                bits <<= 1;
                T** c = &p->AddrChild[side];
                if (*c == 0) {
                    *c = n;
                    break;
                }
                p = *c;
            }
        }
        Accessor::SetParent(n, p);
        return 0;
    }
};

namespace HeapPT {

struct HdrPage : ListNode<HdrPage> {
    UPInt UseCount;
};

struct TreeSeg {
    TreeSeg* AddrParent;
    TreeSeg* AddrChild[2];
    HdrPage* Headers;
    UByte* Buffer;
    UPInt Size;
    UPInt UseCount;
    UInt32 AlignShift;
    UInt32 HeadBytes;
};

class AllocLite {
public:
    UPInt MinShift;
    UPInt MinSize;
    UPInt MinMask;
    void* SizeTree;
    void* AddrTree;
    UPInt FreeBlocks;

    UPInt GetMinSize() const { return MinSize; }
    void InitSegment(TreeSeg* seg);
};

class Granulator {
public:
    struct SegListAccessor {
        static void SetPrev(TreeSeg* self, TreeSeg* what) { self->AddrChild[0] = what; }
        static void SetNext(TreeSeg* self, TreeSeg* what) { self->AddrChild[1] = what; }
        static TreeSeg* GetPrev(const TreeSeg* self) { return self->AddrChild[0]; }
        static TreeSeg* GetNext(const TreeSeg* self) { return self->AddrChild[1]; }
    };

    struct SegTreeAccessor {
        static UPInt GetKey(const TreeSeg* n) { return (UPInt)n->Buffer; }
        static TreeSeg* GetChild(const TreeSeg* n, UPInt i) { return n->AddrChild[i]; }
        static void SetChild(TreeSeg* n, UPInt i, TreeSeg* c) { n->AddrChild[i] = c; }
        static void SetParent(TreeSeg* n, TreeSeg* p) { n->AddrParent = p; }
    };

    SysAllocPaged* pSysAlloc;
    UPInt Granularity;
    UPInt HdrPageSize;
    UPInt HdrCapacity;
    UPInt MinAlign;
    UPInt MaxAlign;
    bool HasRealloc;
    List<HdrPage, HdrPage> HdrList;
    List2<TreeSeg, SegListAccessor> FreeSeg;
    RadixTree<TreeSeg, SegTreeAccessor> UsedSeg;
    UPInt Footprint;
    AllocLite Allocator;

private:
    bool allocSegment(unsigned __int64 size, unsigned __int64 alignSize);
};

// src: PC_PDB_2019 0x14241df40
bool Granulator::allocSegment(unsigned __int64 size, unsigned __int64 alignSize) {
    if (alignSize < MinAlign) {
        alignSize = MinAlign;
    }

    UPInt hdrSize = FreeSeg.IsEmpty() ? HdrPageSize : 0;
    UPInt minSize = Allocator.GetMinSize();
    UPInt allocAlign = alignSize;
    if (allocAlign < minSize) {
        allocAlign = minSize;
    }
    if (allocAlign > MaxAlign) {
        allocAlign = MaxAlign;
    }

    UPInt extraAlign = (alignSize > MaxAlign) ? alignSize : 0;
    UPInt extraHead = (allocAlign < minSize) ? minSize : 0;
    if (extraAlign <= extraHead) {
        extraAlign = 0;
    }

    UPInt allocSize = size + hdrSize + extraAlign;
    allocSize = (allocSize + alignSize - 1) & ~(alignSize - 1);
    allocSize = ((allocSize + Granularity - 1) / Granularity) * Granularity;
    allocSize += extraHead;
    allocSize = (allocSize + minSize - 1) & ~(minSize - 1);

    UByte* ptr = (UByte*)pSysAlloc->Alloc(allocSize, allocAlign);
    if (!ptr) {
        return false;
    }

    UByte* start = (UByte*)(((UPInt)ptr + minSize - 1) & ~(minSize - 1));
    UByte* end = (UByte*)(((UPInt)(ptr + allocSize)) & ~(minSize - 1));

    if (hdrSize) {
        memset(start, 0, hdrSize);
        HdrPage* hdrPage = (HdrPage*)start;
        hdrPage->UseCount = 0;
        for (UPInt i = 0; i < HdrCapacity; ++i) {
            TreeSeg* seg = (TreeSeg*)(start + ((sizeof(HdrPage) + sizeof(TreeSeg) - 1) & ~(sizeof(TreeSeg) - 1)) + i * sizeof(TreeSeg));
            seg->Headers = hdrPage;
            FreeSeg.PushBack(seg);
        }
        HdrList.PushBack(hdrPage);
    }

    UByte* buf = start + hdrSize;
    TreeSeg* seg = FreeSeg.GetFirst();
    FreeSeg.Remove(seg);
    ++seg->Headers->UseCount;
    seg->Buffer = buf;
    seg->Size = (UPInt)(end - buf);
    seg->UseCount = 0;
    seg->AlignShift = Alg::UpperBit(allocAlign);
    seg->HeadBytes = (UInt32)(start - ptr);

    UsedSeg.Insert(seg);
    Allocator.InitSegment(seg);
    Footprint += allocSize;
    return true;
}

} // namespace HeapPT
} // namespace Scaleform
}   // namespace ns_Scaleform_HeapPT_Granulator_allocSegment

// @f4 0x14241e180  Scaleform/kernel/heappt/HeapPT_Granulator.cpp:177
namespace ns_Scaleform_HeapPT_Granulator_freeSegment {
// Releasing a granulator segment: detach it from the used-segment tree and the
// free list, hand the payload stack back to the lite allocator, then release the
// underlying system block. A header page is released once its last segment goes.

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char    UByte;

template<class T>
struct ListNode
{
    T* pPrev;
    T* pNext;
};

template<class T>
class List
{
public:
    List()
    {
        Root.pNext = Root.pPrev = (T*)&Root;
    }

    void PushBack(T* p)
    {
        p->pPrev        = Root.pPrev;
        p->pNext        = (T*)&Root;
        Root.pPrev->pNext = p;
        Root.pPrev        = p;
    }

    static void Remove(T* p)
    {
        p->pPrev->pNext = p->pNext;
        p->pNext->pPrev = p->pPrev;
    }

private:
    ListNode<T> Root;
};

template<class T, class Accessor>
class List2
{
public:
    List2()
    {
        Accessor::SetPrev(&Root, &Root);
        Accessor::SetNext(&Root, &Root);
    }

    void PushFront(T* p)
    {
        Accessor::SetNext(p, Accessor::GetNext(&Root));
        Accessor::SetPrev(p, &Root);
        Accessor::SetPrev(Accessor::GetNext(&Root), p);
        Accessor::SetNext(&Root, p);
    }

    static void Remove(T* p)
    {
        Accessor::SetNext(Accessor::GetPrev(p), Accessor::GetNext(p));
        Accessor::SetPrev(Accessor::GetNext(p), Accessor::GetPrev(p));
    }

private:
    T Root;
};

class SysAllocPaged
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual bool Free(void* ptr, UPInt size, UPInt alignSize);
};

template<class T, class Accessor>
class RadixTree
{
public:
    enum { KeyBits = 8 * sizeof(UPInt) };

    const T* FindEqual(UPInt key) const
    {
        const T* node = Root;
        UPInt bits = key;
        while (node && Accessor::GetKey(node) != key)
        {
            node = Accessor::GetChild(node, (bits >> (KeyBits - 1)) & 1);
            bits <<= 1;
        }
        return node;
    }

    void Remove(T* node);

    T* Root;
};

namespace HeapPT {

struct HdrPage;

struct HdrPage : ListNode<HdrPage>
{
    UPInt UseCount;
    UPInt Filler[5];
};

struct TreeSeg
{
    TreeSeg* AddrParent;
    TreeSeg* AddrChild[2];
    HdrPage* Headers;
    UByte*   Buffer;
    UPInt    Size;
    UPInt    UseCount;
    unsigned long AlignShift;
    unsigned long HeadBytes;
};

class AllocLite
{
public:
    void ReleaseSegment(TreeSeg* seg);
    UPInt GetMinSize() const { return MinSize; }

    void* unk00;
    UPInt MinSize;
};

class Granulator
{
public:
    struct SegListAccessor
    {
        static void SetPrev(TreeSeg* self, TreeSeg* what) { self->AddrChild[0] = what; }
        static void SetNext(TreeSeg* self, TreeSeg* what) { self->AddrChild[1] = what; }
        static const TreeSeg* GetPrev(const TreeSeg* self) { return self->AddrChild[0]; }
        static const TreeSeg* GetNext(const TreeSeg* self) { return self->AddrChild[1]; }
        static TreeSeg* GetPrev(TreeSeg* self) { return self->AddrChild[0]; }
        static TreeSeg* GetNext(TreeSeg* self) { return self->AddrChild[1]; }
    };

    struct SegTreeAccessor
    {
        static UPInt GetKey(const TreeSeg* n) { return UPInt(n->Buffer); }
        static TreeSeg* GetChild(TreeSeg* n, UPInt i) { return n->AddrChild[i]; }
        static const TreeSeg* GetChild(const TreeSeg* n, UPInt i) { return n->AddrChild[i]; }
        static TreeSeg** GetChildPtr(TreeSeg* n, UPInt i) { return &n->AddrChild[i]; }

        static TreeSeg* GetParent(TreeSeg* n) { return n->AddrParent; }
        static const TreeSeg* GetParent(const TreeSeg* n) { return n->AddrParent; }

        static void SetParent(TreeSeg* n, TreeSeg* p) { n->AddrParent = p; }
        static void SetChild(TreeSeg* n, UPInt i, TreeSeg* c) { n->AddrChild[i] = c; }
        static void ClearLinks(TreeSeg* n)
        {
            n->AddrParent = n->AddrChild[0] = n->AddrChild[1] = 0;
        }
    };

    bool freeSegment(TreeSeg* seg);

private:
    bool hasHeaders(const TreeSeg* seg) const
    {
        return (UByte*)seg->Headers + HdrPageSize == seg->Buffer;
    }

    UByte* getSegBase(TreeSeg* seg)
    {
        UPInt  hdrSize = hasHeaders(seg) ? HdrPageSize : 0;
        return seg->Buffer - hdrSize - seg->HeadBytes;
    }

    UPInt getSegSize(const TreeSeg* seg) const
    {
        UPInt  hdrSize = hasHeaders(seg) ? HdrPageSize : 0;
        UPInt  tailBytes = seg->HeadBytes ? Allocator.GetMinSize() - seg->HeadBytes : 0;
        return seg->Size + hdrSize + seg->HeadBytes + tailBytes;
    }

public:
    SysAllocPaged* pSysAlloc;
    UPInt Granularity;
    UPInt HdrPageSize;
    UPInt HdrCapacity;
    UPInt MinAlign;
    UPInt MaxAlign;
    bool HasRealloc;
    unsigned char unk31[0x07];
    List<HdrPage> HdrList;
    List2<TreeSeg, SegListAccessor> FreeSeg;
    RadixTree<TreeSeg, SegTreeAccessor> UsedSeg;
    UPInt Footprint;
    AllocLite Allocator;
};

// src: PC_PDB_2019 0x14241e180
bool Granulator::freeSegment(TreeSeg* seg)
{
    HdrPage* hdrPage = seg->Headers;

    bool ret = true;
    UPInt segSize;
    if (!hasHeaders(seg))
    {
        UsedSeg.Remove(seg);
        FreeSeg.PushFront(seg);
        --hdrPage->UseCount;

        segSize = getSegSize(seg);
        Allocator.ReleaseSegment(seg);
        Footprint -= segSize;
        ret = pSysAlloc->Free(getSegBase(seg), segSize,
                              UPInt(1) << UPInt(seg->AlignShift));
    }

    if (hdrPage->UseCount == 1)
    {
        TreeSeg* hdrSeg = (TreeSeg*)UsedSeg.FindEqual(UPInt(hdrPage) + HdrPageSize);
        if (hdrSeg->UseCount == 0)
        {
            UsedSeg.Remove(hdrSeg);
            FreeSeg.PushFront(hdrSeg);

            UByte* hptr = (UByte*)hdrPage;
            for (UPInt i = 0; i < HdrCapacity; ++i)
            {
                seg = (TreeSeg*)(hptr + sizeof(HdrPage) + i * sizeof(TreeSeg));
                FreeSeg.Remove(seg);
            }

            HdrList.Remove(hdrPage);
            segSize = getSegSize(hdrSeg);
            Allocator.ReleaseSegment(hdrSeg);
            Footprint -= segSize;
            ret = pSysAlloc->Free(getSegBase(hdrSeg), segSize,
                                  UPInt(1) << UPInt(hdrSeg->AlignShift));
        }
    }
    return ret;
}

}  // namespace HeapPT
}  // namespace Scaleform
}   // namespace ns_Scaleform_HeapPT_Granulator_freeSegment

// @f4 0x14241e460  Scaleform/kernel/heappt/HeapPT_Granulator.cpp:413
namespace ns_Scaleform_HeapPT_Granulator_visitSegments {
// Scaleform HeapPT granulator segment visitor.

namespace Scaleform
{
namespace HeapPT
{

// Receives the granule ranges of every segment.
class MemVisitor
{
public:
    virtual ~MemVisitor() {}
    virtual void Visit(int type, void* pdata, size_t size, uintptr_t addr) = 0;
};

// One granulator segment; segments form a list and may carry a child list.
struct Segment
{
    uint8_t Unk00[8];    // +0x00
    Segment* pChildren;  // +0x08
    Segment* pNext;      // +0x10
    uintptr_t Offset;    // +0x18
    uintptr_t Limit;     // +0x20
    uintptr_t Address;   // +0x28
};

struct Granulator
{
    uint8_t Unk00[0x10];  // +0x00
    uintptr_t BaseAddress;

    void visitSegments(Segment* psegment, MemVisitor* pvisitor, unsigned int type);
};

// src: PDB 1.10.155
void Granulator::visitSegments(Segment* node, MemVisitor* visitor, unsigned int cat)
{
    if (!node)
        return;

    do
    {
        visitSegments(node->pChildren, visitor, cat);

        uintptr_t limit = node->Limit;
        uintptr_t start = node->Offset + BaseAddress;
        uintptr_t adjust = 0;

        if (start == limit)
            adjust = BaseAddress;

        size_t size = (limit - adjust + 0xFFF) & ~(uintptr_t)0xFFF;
        uintptr_t address = (node->Address + adjust) & ~(uintptr_t)0xFFF;

        visitor->Visit(cat, 0, size, address);

        node = node->pNext;
    } while (node);
}

}  // namespace HeapPT
}  // namespace Scaleform
}   // namespace ns_Scaleform_HeapPT_Granulator_visitSegments
