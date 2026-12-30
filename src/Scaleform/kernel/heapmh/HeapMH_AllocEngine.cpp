// Functions of Scaleform/kernel/heapmh/HeapMH_AllocEngine in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <windows.h>
#include <new>
#include <stdint.h>
#include <Windows.h>
#include "shared/Member18_Object.h"

// @f4 0x14211ebe0  Scaleform/kernel/heapmh/HeapMH_AllocEngine.cpp:37
namespace ns_Scaleform_HeapMH_AllocEngineMH_ctor {
namespace Scaleform
{
class SysAlloc
{
public:
    unsigned char m_pad_0000[8];
};

class MemoryHeapMH
{
public:
    unsigned char m_pad_0000[216];
};

namespace HeapMH
{
class PageMH
{
public:
    unsigned char m_pad_0000[8];
};

// An empty intrusive list points at itself in both directions.
template <class T>
class List
{
public:
    List() : m_pNext(this), m_pPrev(this)
    {
    }

    List* m_pNext;                                          // +0x00
    List* m_pPrev;                                          // +0x08
};

class AllocBitSet2MH
{
public:
    AllocBitSet2MH();

    unsigned char m_pad_0000[520];
};

class AllocEngineMH
{
public:
    AllocEngineMH(SysAlloc* sysAlloc, MemoryHeapMH* heap, unsigned __int64 minAlignSize, unsigned __int64 limit);

    SysAlloc* pSysAlloc;                                    // +0x000
    MemoryHeapMH* pHeap;                                    // +0x008
    unsigned __int64 MinAlignSize;                          // +0x010
    AllocBitSet2MH Allocator;                               // +0x018
    List<PageMH> Pages;                                     // +0x220
    unsigned __int64 Footprint;                             // +0x230
    unsigned __int64 UsedSpace;                             // +0x238
    unsigned __int64 Limit;                                 // +0x240
    void* pLimHandler;                                      // +0x248
    unsigned __int64 UseCount;                              // +0x250
};
}
}

// src: PC_PDB_2019 0x14211ebe0
Scaleform::HeapMH::AllocEngineMH::AllocEngineMH(Scaleform::SysAlloc* sysAlloc, Scaleform::MemoryHeapMH* heap,
                                               unsigned __int64 minAlignSize, unsigned __int64 limit)
    : pSysAlloc(sysAlloc)
    , pHeap(heap)
    , MinAlignSize(minAlignSize < 8 ? 8 : minAlignSize)
    , Allocator()
    , Pages()
    , Footprint(0)
    , UsedSpace(0)
    , Limit(limit)
    , pLimHandler(0)
    , UseCount(0)
{
}
}   // namespace ns_Scaleform_HeapMH_AllocEngineMH_ctor

// @f4 0x14211ec50  Scaleform/kernel/SF_Atomic.h:1145
// Reference: saved FNV scoped-critical-section holder pattern. Target specifically calls LeaveCriticalSection, not enter.
struct UnlockScope {CRITICAL_SECTION* section;UnlockScope* Scaleform_LockSafe_TmpUnlocker_ctor(CRITICAL_SECTION*);};
UnlockScope* UnlockScope::Scaleform_LockSafe_TmpUnlocker_ctor(CRITICAL_SECTION* value){section=value;LeaveCriticalSection(section);return this;}

// @f4 0x14211ec90  Scaleform/kernel/heapmh/HeapMH_Root.h:222
namespace ns_Scaleform_HeapMH_RootMH_AddToGlobalTree {
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char UByte;

class SysAlloc;
class MemoryHeapMH;

template <class T, class Accessor>
class RadixTree {
public:
    bool Insert(T* node)
    {
        T** pRoot = &Root;
        if (Root == 0) {
            *pRoot = node;
            Accessor::SetParent(node, (T*)pRoot);
            return true;
        }
        UPInt key = Accessor::GetKey(node);
        T* pn = *pRoot;
        for (; Accessor::GetKey(pn) != Accessor::GetKey(node);) {
            T** pp = &Accessor::GetChildRef(pn, key >> (sizeof(UPInt) * 8 - 1));
            key <<= 1;
            if (*pp == 0) {
                *pp = node;
                Accessor::SetParent(node, pn);
                return true;
            }
            pn = *pp;
        }
        return false;
    }

    T* Root;
};

namespace HeapMH {

    struct NodeMH {
        NodeMH* Parent;
        NodeMH* Child[2];
        UPInt pHeap;
        UPInt Align;
    };

    struct TreeNodeAccessor {
        static UPInt GetKey(const NodeMH* n) { return UPInt(n); }
        static NodeMH*& GetChildRef(NodeMH* n, UPInt i) { return n->Child[i]; }
        static void SetChild(NodeMH* n, UPInt i, NodeMH* c) { n->Child[i] = c; }
        static void SetParent(NodeMH* n, NodeMH* p) { n->Parent = p; }
    };

    class RootMH {
    public:
        NodeMH* AddToGlobalTree(UByte* ptr, UPInt size, UPInt align, MemoryHeapMH* heap);

        SysAlloc* pSysAlloc;
        uint64_t RootLock0, RootLock1, RootLock2, RootLock3, RootLock4;
        uint64_t FreePages0, FreePages1;
        unsigned int TableCount;
        RadixTree<NodeMH, TreeNodeAccessor> HeapTree;
    };

    // src: PC_PDB_2019 0x14211ec90
    NodeMH* RootMH::AddToGlobalTree(UByte* ptr, UPInt size, UPInt align, MemoryHeapMH* heap)
    {
        NodeMH* node = (NodeMH*)(ptr + size);
        switch (align) {
        case 1:
        case 2:
        case 4:
            node->pHeap = UPInt(heap);
            break;
        case 8:
            node->pHeap = UPInt(heap) | 1;
            break;
        case 16:
            node->pHeap = UPInt(heap) | 2;
            break;
        default:
            node->pHeap = UPInt(heap) | 3;
            node->Align = align;
            break;
        }
        node->Parent = node->Child[0] = node->Child[1] = 0;
        HeapTree.Insert(node);
        return node;
    }

}
}
}   // namespace ns_Scaleform_HeapMH_RootMH_AddToGlobalTree

// @f4 0x14211ef80  Scaleform/kernel/heapmh/HeapMH_AllocEngine.cpp:230
namespace ns_Scaleform_HeapMH_AllocEngineMH_Free_NodeMH {
namespace Scaleform {

class SysAlloc
{
public:
    virtual ~SysAlloc();
    virtual bool InitHeapEngine(const void* heapDesc);
    virtual void ShutdownHeapEngine();
    virtual void* Alloc(unsigned __int64 size, unsigned __int64 align);
    virtual bool Free(void* ptr, unsigned __int64 size, unsigned __int64 align);
};

template<class T, class Accessor> class RadixTree
{
public:
    void Remove(T* node);
};

namespace HeapMH {

struct NodeMH
{
    NodeMH* Parent;
    NodeMH* Child[2];
    unsigned __int64 pHeap;
    unsigned __int64 Align;

    unsigned __int64 GetAlign() const
    {
        if ((pHeap & 3) < 3)
            return unsigned __int64(1) << ((pHeap & 3) + 2);
        return Align;
    }
};

struct TreeNodeAccessor;

struct RootMH
{
    void* pSysAlloc;
    unsigned char Lock[0x40];
    RadixTree<NodeMH, TreeNodeAccessor> TreeNodes;

    void RemoveNode(NodeMH* node) { TreeNodes.Remove(node); }
};

struct AllocBitSet2MH
{
    unsigned char Storage[0x208];
};

struct PageList
{
    void* pFirst;
    void* pLast;
};

class AllocEngineMH
{
public:
    SysAlloc* pSysAlloc;
    void* pHeap;
    unsigned __int64 MinAlignSize;
    AllocBitSet2MH Allocator;
    PageList Pages;
    unsigned __int64 Footprint;
    unsigned __int64 UsedSpace;
    unsigned __int64 Limit;
    void* pLimHandler;
    unsigned __int64 UseCount;

    void Free(NodeMH* node, void* ptr, bool);
};

}
}

extern Scaleform::HeapMH::RootMH* Scaleform_HeapMH_GlobalRootMH;

// src: PC_PDB_2019 0x14211ef80
void Scaleform::HeapMH::AllocEngineMH::Free(NodeMH* node, void* ptr, bool)
{
    Scaleform_HeapMH_GlobalRootMH->RemoveNode(node);
    unsigned __int64 align = node->GetAlign();
    unsigned __int64 headerSize = (align <= 16) ? 0x20 : 0x28;
    unsigned __int64 size = (unsigned char*)node + headerSize - (unsigned char*)ptr;
    UseCount--;
    Footprint -= size;
    UsedSpace -= size - headerSize;
    pSysAlloc->Free(ptr, size, align);
}
}   // namespace ns_Scaleform_HeapMH_AllocEngineMH_Free_NodeMH

// @f4 0x14211f020  Scaleform/kernel/heapmh/HeapMH_AllocEngine.cpp:211
namespace ns_Scaleform_HeapMH_AllocEngineMH_Free_PageMH {
namespace Scaleform {
namespace HeapMH {

struct PageMH { char pad[0x20]; };

struct MagicHeader
{
    uint16_t Magic;
    uint16_t UseCount;
};

struct MagicHeadersInfo
{
    MagicHeader* pHeader1;
    MagicHeader* pHeader2;
    char pad[0x20];
    PageMH* pPage;
};

class AllocBitSet2MH
{
public:
    void Free(PageMH* page, void* ptr, MagicHeadersInfo* headers, uint64_t* oldSize);
    char pad[0x208];
};

class AllocEngineMH
{
public:
    void Free(PageMH* page, void* ptr, bool globalLocked);
private:
    void freePage(PageMH* page, bool globalLocked);

    void* pSysAlloc;
    void* pHeap;
    uint64_t MinAlignSize;
    AllocBitSet2MH Allocator;
    char Pages[16];
    uint64_t Footprint;
    uint64_t UsedSpace;
    uint64_t Limit;
    void* pLimHandler;
    uint64_t UseCount;
};

// src: PC_PDB_2019 0x14211f020
void AllocEngineMH::Free(PageMH* page, void* ptr, bool globalLocked)
{
    MagicHeadersInfo headers;
    uint64_t oldSize;
    Allocator.Free(page, ptr, &headers, &oldSize);
    UsedSpace -= oldSize;
    unsigned int useCount = 0;
    MagicHeader* h1 = headers.pHeader1;
    if (h1)
    {
        h1->UseCount--;
        useCount = h1->UseCount;
    }
    MagicHeader* h2 = headers.pHeader2;
    if (h2)
    {
        h2->UseCount--;
        useCount = h2->UseCount;
    }
    if (useCount == 0)
        freePage(page, globalLocked);
    UseCount--;
}
}
}
}   // namespace ns_Scaleform_HeapMH_AllocEngineMH_Free_PageMH

// @f4 0x14211f0c0  Scaleform/kernel/heapmh/HeapMH_AllocEngine.cpp:246
namespace ns_Scaleform_HeapMH_AllocEngineMH_Free {
extern "C" void* Scaleform_HeapMH_RootMH_ResolveAddress(void* self);
extern "C" void Scaleform_HeapMH_AllocEngineMH_Free_PageMH(void* self, void* a, void* b, uint8_t c);
extern "C" void Scaleform_HeapMH_AllocEngineMH_Free_NodeMH(void* self, void* a, void* b, uint8_t c);
extern "C" void* Scaleform_RadixTree_FindGrEq_HeapMH(void* self, void* key);
extern "C" void* Scaleform_HeapMH_GlobalRootMH;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);

extern "C" void Scaleform_HeapMH_AllocEngineMH_Free(void* self, void* ptr, bool globalLocked)
{
    void* found = Scaleform_HeapMH_RootMH_ResolveAddress(Scaleform_HeapMH_GlobalRootMH);
    if (found != nullptr) {
        Scaleform_HeapMH_AllocEngineMH_Free_PageMH(self, found, ptr, globalLocked);
        return;
    }
    if (globalLocked != 0) {
        void* global = Scaleform_HeapMH_GlobalRootMH;
        EnterCriticalSection(reinterpret_cast<uint8_t*>(global) + 8);
        void* v = Scaleform_RadixTree_FindGrEq_HeapMH(reinterpret_cast<uint8_t*>(Scaleform_HeapMH_GlobalRootMH) + 0x48, ptr);
        Scaleform_HeapMH_AllocEngineMH_Free_NodeMH(self, v, ptr, 1);
        LeaveCriticalSection(reinterpret_cast<uint8_t*>(global) + 8);
        return;
    }
    void* v = Scaleform_RadixTree_FindGrEq_HeapMH(reinterpret_cast<uint8_t*>(Scaleform_HeapMH_GlobalRootMH) + 0x48, ptr);
    Scaleform_HeapMH_AllocEngineMH_Free_NodeMH(self, v, ptr, 0);
}
}   // namespace ns_Scaleform_HeapMH_AllocEngineMH_Free

// @f4 0x14211f1a0  Scaleform/kernel/heapmh/HeapMH_AllocEngine.cpp:47
// Does nothing (an empty override or callback).
void Scaleform_HeapMH_AllocEngineMH_FreeAll()
{
}

// @f4 0x14211f1b0  Scaleform/kernel/heapmh/HeapMH_Root.h:121
struct Tagged {
    uint64_t kind : 2;
    uint64_t rest : 62;
};

struct Obj {
    char pad[0x18];
    Tagged tag;
    uint64_t size;

    uint64_t Scaleform_HeapMH_NodeMH_GetAlign();
};

uint64_t Obj::Scaleform_HeapMH_NodeMH_GetAlign()
{
    if (tag.kind < 3)
        return 1ull << (tag.kind + 2);
    return size;
}

// @f4 0x14211f1e0  Scaleform/kernel/heapmh/HeapMH_Root.h:154
unsigned __int64 Scaleform_HeapMH_TreeNodeAccessor_GetChild(const unsigned __int64* values, unsigned __int64 index)
{
    return values[index + 1];
}

// @f4 0x14211f1f0  Scaleform/kernel/heapmh/HeapMH_Root.h:156
namespace ns_Scaleform_HeapMH_TreeNodeAccessor_GetChildPtr {
struct NodeMH
{
    uint64_t* Scaleform_HeapMH_TreeNodeAccessor_GetChildPtr(uint64_t index);

    uint8_t unk00[0x8];
    uint64_t items[1]; // 0x08
};

// The address of the item at the index.
uint64_t* NodeMH::Scaleform_HeapMH_TreeNodeAccessor_GetChildPtr(uint64_t i)
{
    return &items[i];
}
}   // namespace ns_Scaleform_HeapMH_TreeNodeAccessor_GetChildPtr

// @f4 0x14211f200  Scaleform/kernel/heapmh/HeapMH_Root.h:107
extern "C" uint32_t Scaleform_HeapMH_NodeMH_GetNodeSize(uint64_t unk_rcx)
{
    uint32_t result = 0x28;
    if (unk_rcx <= 0x10U)
    {
        result = 0x20;
    }
    return result;
}

// @f4 0x14211f220  Scaleform/kernel/heapmh/HeapMH_AllocEngine.cpp:284
// The cell this writes: three adjacent fields, each as wide as a pointer. Both ends are cleared and
// the middle one takes the pointer that is handed in.
struct Cell {
    void* field_00;  // +0x00: cleared
    void* field_08;  // +0x08: takes the pointer handed in
    void* field_10;  // +0x10: cleared
};

// Clears both ends of the cell and puts the given pointer in its middle slot. The cell is the last
// argument; the first argument is not looked at here.
void Scaleform_HeapMH_AllocEngineMH_GetPageInfo_NodeMH(void* context, void* value, Cell* cell)
{
    cell->field_00 = 0;
    cell->field_10 = 0;

    void*& slot = cell->field_08;
    slot = value;
}

// @f4 0x14211f230  Scaleform/kernel/heapmh/HeapMH_AllocEngine.cpp:270
struct Scaleform_HeapMH_AllocEngineMH_GetPageInfo_PageMH_Record
{
    void* value;  // 0x00
    void* second; // 0x08
    void* third;  // 0x10
};

// Reasoned: fills a record with the value in its first slot (the owner is not used).
struct Scaleform_HeapMH_AllocEngineMH_GetPageInfo_PageMH_Owner
{
    void Scaleform_HeapMH_AllocEngineMH_GetPageInfo_PageMH(void* value, Scaleform_HeapMH_AllocEngineMH_GetPageInfo_PageMH_Record* record) const;
};

void Scaleform_HeapMH_AllocEngineMH_GetPageInfo_PageMH_Owner::Scaleform_HeapMH_AllocEngineMH_GetPageInfo_PageMH(void* value, Scaleform_HeapMH_AllocEngineMH_GetPageInfo_PageMH_Record* record) const
{
    record->second = NULL;
    record->third = NULL;
    new (&record->value) void*(value);
}

// @f4 0x14211f240  Scaleform/kernel/heapmh/HeapMH_AllocEngine.cpp:309
struct Range {
    void*    unk00;
    uint8_t* end;
    uint64_t length;
};

struct Owner {
    void Scaleform_HeapMH_AllocEngineMH_GetPageInfoWithSize_NodeMH(uint8_t* end, uint8_t* begin, Range* range) const;
};

void Owner::Scaleform_HeapMH_AllocEngineMH_GetPageInfoWithSize_NodeMH(uint8_t* end, uint8_t* begin, Range* range) const
{
    memset(&range->unk00, 0, 8);
    range->length = end - begin;
    range->end = end;
}

// @f4 0x14211f260  Scaleform/kernel/heapmh/HeapMH_AllocEngine.cpp:295
namespace ns_Scaleform_HeapMH_AllocEngineMH_GetPageInfoWithSize_PageMH {
struct Object;
struct Arg3;

struct Object
{
	char pad00[0x18];
	Member18_Object k18;
};

struct Arg3
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
};

unsigned __int64 Scaleform_HeapMH_AllocBitSet2MH_GetUsableSize(void*);

void Scaleform_HeapMH_AllocEngineMH_GetPageInfoWithSize_PageMH(Object* apThis, unsigned __int64 page, void*, Arg3* info)
{
	info->u0 = 0;
	info->u8 = 0;
	info->u10 = 0;
	unsigned __int64 k182 = Scaleform_HeapMH_AllocBitSet2MH_GetUsableSize(&apThis->k18);
	unsigned __int64 v0 = k182;
	info->u0 = page;
	info->u10 = v0;
}
}   // namespace ns_Scaleform_HeapMH_AllocEngineMH_GetPageInfoWithSize_PageMH

// @f4 0x14211f510  Scaleform/kernel/heapmh/HeapMH_AllocEngine.cpp:549
namespace ns_Scaleform_HeapMH_AllocEngineMH_ReallocGeneral {
struct PageInfoMH;
struct AllocEngineMH;

struct PageInfoMH
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

struct AllocEngineMH
{
    uint8_t unknown000[0x18];
    uint8_t unknown018[0x8];
    void* ReallocGeneral(void* object, void* node, uint64_t value, PageInfoMH* object2, bool flag);
};

void* Scaleform_HeapMH_AllocEngineMH_Alloc_2(AllocEngineMH*, uint64_t, PageInfoMH*, bool);  // Scaleform::HeapMH::AllocEngineMH::Alloc (src: PDB 1.10.155)
void Scaleform_HeapMH_AllocEngineMH_Free_PageMH(AllocEngineMH*, void*, void*, bool);  // Scaleform::HeapMH::AllocEngineMH::Free (src: PDB 1.10.155)
uint64_t Scaleform_HeapMH_AllocBitSet2MH_GetUsableSize(uint8_t*, void*, void*);  // Scaleform::HeapMH::AllocBitSet2MH::GetUsableSize (src: PDB 1.10.155)
void memcpy_2(void*, void*, uint64_t);

void* AllocEngineMH::ReallocGeneral(void* page, void* oldPtr, uint64_t newSize, PageInfoMH* newInfo, bool globalLocked)
{
    void* item;
    uint64_t count;
    uint64_t index;

    item = Scaleform_HeapMH_AllocEngineMH_Alloc_2(this, newSize, newInfo, globalLocked);
    if (item != NULL)
    {
        count = Scaleform_HeapMH_AllocBitSet2MH_GetUsableSize(unknown018, page, oldPtr);
        index = newInfo->unknown010;
        if (count < newInfo->unknown010)
        {
            index = count;
        }
        memcpy_2(item, oldPtr, index);
        Scaleform_HeapMH_AllocEngineMH_Free_PageMH(this, page, oldPtr, globalLocked);
    }
    return item;
}
}   // namespace ns_Scaleform_HeapMH_AllocEngineMH_ReallocGeneral

// @f4 0x14211f650  Scaleform/kernel/heapmh/HeapMH_AllocEngine.cpp:453
namespace ns_Scaleform_HeapMH_AllocEngineMH_ReallocInPage {
namespace Scaleform {
namespace HeapMH {

struct NodeMH;

struct PageMH
{
    void* pPrev;
    void* pNext;
    void* pHeap;
    unsigned char* Start;
};

struct PageInfoMH_11f650
{
    PageMH* Page;
    NodeMH* Node;
    unsigned __int64 UsableSize;
};

struct MagicHeadersInfo_11f650
{
    unsigned __int64 field00;
    unsigned __int64 field08;
    unsigned __int64 field10;
    unsigned __int64 field18;
    unsigned __int64 field20;
    unsigned __int64 field28;
    PageMH* Page;
};

extern "C" void* Scaleform_HeapMH_AllocBitSet2MH_ReallocInPlace(void* allocator, PageMH* page, void* oldPtr, unsigned __int64 newSize, unsigned __int64* oldSize, MagicHeadersInfo_11f650* headers);

class AllocEngineMH_11f650
{
public:
    void* ReallocInPage(PageMH* page, void* oldPtr, unsigned __int64 newSize, PageInfoMH_11f650* newInfo, bool formal);

    unsigned char pad00[0x18];
    void* Allocator;
    unsigned char pad220[0x218];
    unsigned __int64 UsedSpace;
};

// src: PC_PDB_2019 0x14211f650
void* AllocEngineMH_11f650::ReallocInPage(PageMH* page, void* oldPtr, unsigned __int64 newSize, PageInfoMH_11f650* newInfo, bool formal)
{
    void* result = 0;
    if (newSize < 0x800)
    {
        MagicHeadersInfo_11f650 headers;
        unsigned __int64 oldSize;
        unsigned __int64 alignedSize = (newSize + 0xF) & ~0xFui64;
        result = Scaleform_HeapMH_AllocBitSet2MH_ReallocInPlace(&Allocator, page, oldPtr, alignedSize, &oldSize, &headers);
        void* savedResult = result;
        if (result)
        {
            newInfo->UsableSize = alignedSize;
            unsigned __int64 delta = alignedSize - oldSize;
            newInfo->Page = headers.Page;
            newInfo->Node = 0;
            UsedSpace += delta;
            result = savedResult;
        }
    }
    return result;
}

}
}
}   // namespace ns_Scaleform_HeapMH_AllocEngineMH_ReallocInPage

// @f4 0x14211f740  Scaleform/kernel/sf_radixtree.h:157
namespace ns_Scaleform_RadixTree_Remove_HeapMH {
struct NodeMH {
    NodeMH* Parent;
    NodeMH* left;
    NodeMH* right;
};

struct Tree {
    NodeMH* root;
};

extern "C" void Scaleform_RadixTree_Remove_HeapMH(Tree* self, NodeMH* node)
{
    NodeMH* r8 = node->right;
    NodeMH** r9 = &node->right;
    if (r8 == nullptr) {
        r8 = node->left;
        r9 = &node->left;
        if (r8 == nullptr) {
            goto done;
        }
    }
    for (;;) {
        NodeMH** rax = &r8->right;
        NodeMH* rcx = r8->right;
        if (rcx == nullptr) {
            rax = &r8->left;
            rcx = r8->left;
            if (rcx == nullptr) {
                break;
            }
        }
        r9 = rax;
        r8 = rcx;
    }
    *r9 = nullptr;

done:
    NodeMH* rcx = node->Parent;
    if (rcx != nullptr) {
        if (node == self->root) {
            self->root = r8;
        } else {
            uint64_t al = (rcx->left != node) ? 1 : 0;
            *reinterpret_cast<NodeMH**>(reinterpret_cast<uint8_t*>(rcx) + al * 8 + 8) = r8;
        }
        if (r8 != nullptr) {
            r8->Parent = rcx;
            NodeMH* rax = node->left;
            if (rax != nullptr) {
                r8->left = rax;
                rax->Parent = r8;
            }
            rax = node->right;
            if (rax != nullptr) {
                r8->right = rax;
                rax->Parent = r8;
            }
        }
    }
    node->right = nullptr;
    node->left = nullptr;
    node->Parent = nullptr;
}
}   // namespace ns_Scaleform_RadixTree_Remove_HeapMH

// @f4 0x14211f9a0  Scaleform/kernel/heapmh/HeapMH_AllocEngine.cpp:169
namespace ns_Scaleform_HeapMH_AllocEngineMH_allocFromPage {
// The result of a table lookup: two counted handles and a payload.  src: reasoned name
struct MagicHeadersInfo {
    void* first;       // +0x00
    void* second;      // +0x08
    char pad10[0x20];  // +0x10
    void* payload;     // +0x30
};

// The record handed back to the caller.  src: reasoned name
struct Outcome {
    void* value0;      // +0x00
    void* value8;      // +0x08
    uintptr_t size10;  // +0x10
};

struct AllocEngineMH;

// Looks a size up in the object's table.  src: reasoned name
extern "C" void* Scaleform_HeapMH_AllocBitSet2MH_Alloc(void* table, uintptr_t size, void* argument, MagicHeadersInfo* lookup);

// Grows the object's table and reports whether to retry.  src: reasoned name
extern "C" void Scaleform_HeapMH_AllocEngineMH_allocPageLocked(AllocEngineMH* self, bool* retry);
extern "C" void Scaleform_HeapMH_AllocEngineMH_allocPageUnlocked(AllocEngineMH* self, bool* retry);

// The allocator state that owns the block table.  src: reasoned name
struct AllocEngineMH {
    char pad00[0x18];     // +0x000
    char table[1];        // +0x018
    char pad19[0x21f];    // +0x019
    uintptr_t total238;   // +0x238
    char pad240[0x10];    // +0x240
    uint64_t count250;    // +0x250
};

// Adds one to the 16-bit reference count at +2 of a handle.  src: reasoned name
inline void AddHandleRef(void* handle)
{
    ++*(uint16_t*)((char*)handle + 2);
}

// Reserves a block of the given size, growing the table until it fits.
// src: reasoned name
void* ReserveBlock(AllocEngineMH* self, uintptr_t size, void* alignSize, Outcome* info, bool globalLocked)
{
    MagicHeadersInfo headers;
    bool retry = false;
    void* result;

    do {
        result = Scaleform_HeapMH_AllocBitSet2MH_Alloc(&self->table, size, alignSize, &headers);
        if (result != NULL)
            break;

        if (globalLocked)
            Scaleform_HeapMH_AllocEngineMH_allocPageLocked(self, &retry);
        else
            Scaleform_HeapMH_AllocEngineMH_allocPageUnlocked(self, &retry);
    } while (retry);

    if (result == NULL)
        return NULL;

    if (headers.first != NULL)
        AddHandleRef(headers.first);
    if (headers.second != NULL)
        AddHandleRef(headers.second);

    info->size10 = size;
    info->value8 = NULL;
    info->value0 = headers.payload;

    ++self->count250;
    self->total238 += size;
    return result;
}
}   // namespace ns_Scaleform_HeapMH_AllocEngineMH_allocFromPage

// @f4 0x14211fa80  Scaleform/kernel/heapmh/HeapMH_AllocEngine.cpp:127
namespace ns_Scaleform_HeapMH_AllocEngineMH_allocFromPage_2 {
namespace Scaleform {
namespace HeapMH {

struct PageMH;
struct NodeMH;

struct PageInfoMH
{
    PageMH* Page;
    NodeMH* Node;
    uint64_t UsableSize;
};

struct MagicHeader
{
    uint16_t Magic;
    uint16_t UseCount;
};

struct MagicHeadersInfo
{
    MagicHeader* pHeader1;
    MagicHeader* pHeader2;
    unsigned char pad10[0x20];
    PageMH* pPage;
};

class AllocBitSet2MH
{
public:
    void* Alloc(uint64_t size, MagicHeadersInfo* headers);
};

class AllocEngineMH
{
public:
    void* allocFromPage(uint64_t size, PageInfoMH* info, bool globalLocked);

private:
    PageMH* allocPageLocked(bool* limHandlerOK);
    PageMH* allocPageUnlocked(bool* limHandlerOK);

    void* pSysAlloc;
    void* pHeap;
    uint64_t MinAlignSize;
    AllocBitSet2MH Allocator;
    unsigned char pad220[0x230];
    uint64_t UseCount;
    unsigned char pad258[0x348];
};

// src: PC_PDB_2019 0x14211fa80
void* AllocEngineMH::allocFromPage(uint64_t size, PageInfoMH* info, bool globalLocked)
{
    bool limHandlerOK = false;
    MagicHeadersInfo headers;
    void* ptr;

    while (true)
    {
        ptr = Allocator.Alloc(size, &headers);
        if (ptr)
            break;

        if (globalLocked)
            allocPageLocked(&limHandlerOK);
        else
            allocPageUnlocked(&limHandlerOK);

        if (limHandlerOK)
            continue;
        return 0;
    }

    if (headers.pHeader1)
        ++headers.pHeader1->UseCount;
    if (headers.pHeader2)
        ++headers.pHeader2->UseCount;

    info->UsableSize = size;
    info->Node = 0;
    info->Page = headers.pPage;
    ++UseCount;
    *((uint64_t*)this + 0x47) += size;
    return ptr;
}

}
}
}   // namespace ns_Scaleform_HeapMH_AllocEngineMH_allocFromPage_2

// @f4 0x14211fd80  Scaleform/kernel/heapmh/HeapMH_AllocEngine.cpp:108
namespace ns_Scaleform_HeapMH_AllocEngineMH_freePage {
struct PageMH
{
    PageMH* pPrev;
    PageMH* pNext;
    uint8_t pad10[0x8];
    unsigned char* Start;
};

struct RootMH
{
    uint8_t pad0[0x8];
    unsigned char m8;
};

extern RootMH* Scaleform_HeapMH_GlobalRootMH;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*) throw();
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*) throw();
void Scaleform_HeapMH_RootMH_FreePage(void*, void*) throw();
void Scaleform_HeapMH_AllocBitSet2MH_ReleasePage(void*, void*) throw();

struct AllocEngineMH
{
    uint8_t pad0[0x18];
    unsigned char Allocator;
    uint8_t pad19[0x217];
    uint64_t Footprint;

    void freePage(PageMH* page, bool globalLocked);
};

struct LockGuard
{
    void* lock;
    LockGuard(void* l) throw() : lock(l) { EnterCriticalSection(lock); }
    ~LockGuard() throw() { LeaveCriticalSection(lock); }
};

void AllocEngineMH::freePage(PageMH* page, bool globalLocked)
{
    if (globalLocked)
    {
        Scaleform_HeapMH_AllocBitSet2MH_ReleasePage(&Allocator, page->Start);
        page->pPrev->pNext = page->pNext;
        page->pNext->pPrev = page->pPrev;
        Scaleform_HeapMH_RootMH_FreePage(Scaleform_HeapMH_GlobalRootMH, page);
    }
    else
    {
        LockGuard guard(&Scaleform_HeapMH_GlobalRootMH->m8);
        Scaleform_HeapMH_AllocBitSet2MH_ReleasePage(&Allocator, page->Start);
        page->pPrev->pNext = page->pNext;
        page->pNext->pPrev = page->pPrev;
        Scaleform_HeapMH_RootMH_FreePage(Scaleform_HeapMH_GlobalRootMH, page);
    }
    Footprint -= 0x1000;
}
}   // namespace ns_Scaleform_HeapMH_AllocEngineMH_freePage
