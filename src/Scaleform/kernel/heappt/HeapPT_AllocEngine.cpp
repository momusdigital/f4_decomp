// Functions of Scaleform/kernel/heappt/HeapPT_AllocEngine in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>

// @f4 0x1422f46f0  Scaleform/kernel/sf_list.h:133
namespace ns_Scaleform_List_ctor_Heap {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* Scaleform_List_ctor_Heap(Object* apArg1)
{
    apArg1->m0 = apArg1;
    apArg1->m8 = apArg1;
    return apArg1;
}
}   // namespace ns_Scaleform_List_ctor_Heap

// @f4 0x1422f4700  Scaleform/kernel/sf_list.h:133
namespace ns_Scaleform_List_ctor_HeapPT {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* Scaleform_List_ctor_HeapPT(Object* apArg1)
{
    apArg1->m0 = apArg1;
    apArg1->m8 = apArg1;
    return apArg1;
}
}   // namespace ns_Scaleform_List_ctor_HeapPT

// @f4 0x1422f4a60  Scaleform/kernel/heappt/HeapPT_AllocEngine.cpp:800
namespace ns_Scaleform_HeapPT_AllocEngine_Alloc {
struct AllocEngine
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t shift;
    uint64_t limit;
    uint8_t unk28[0x6c0];
    uint8_t checkFlag;
    uint8_t unk6e9[0x1f];
    uint64_t threshold;
    void Alloc(uint64_t size, uint64_t count);
};

extern uint32_t TinyPow2AllocType[];

void Scaleform_HeapPT_AllocEngine_Alloc_2(AllocEngine* allocator, uint64_t size, uint64_t count);
uint64_t Scaleform_HeapPT_AllocEngine_allocTiny(AllocEngine* allocator, uint32_t index);
void Scaleform_HeapPT_AllocEngine_allocBitSet(AllocEngine* allocator, uint64_t value, uint64_t blockSize);
void Scaleform_HeapPT_AllocEngine_allocSysDirect(AllocEngine* allocator, uint64_t value, uint64_t blockSize);

void AllocEngine::Alloc(uint64_t size, uint64_t alignSize)
{
    uint64_t limit = this->limit;
    if (alignSize - 1 <= limit)
        return Scaleform_HeapPT_AllocEngine_Alloc_2(this, size, alignSize);

    uint64_t minimum = 32;
    if (size < minimum)
        size = minimum;

    uint64_t blockSize = alignSize;
    uint64_t nextBlock = limit + 1;
    if (alignSize < nextBlock)
        blockSize = nextBlock;
    if (size < blockSize)
        size = blockSize;

    uint64_t value = (blockSize - 1 + size) & ~(blockSize - 1);

    if (checkFlag != 0 && value <= (8ULL << shift)) {
        if (Scaleform_HeapPT_AllocEngine_allocTiny(this, TinyPow2AllocType[(value - 1) >> shift]) != 0)
            return;
        if (Scaleform_HeapPT_AllocEngine_allocTiny(this, TinyPow2AllocType[(value - 1) >> shift]) != 0)
            return;
    }

    if (value < threshold)
        Scaleform_HeapPT_AllocEngine_allocBitSet(this, value, blockSize);
    else
        Scaleform_HeapPT_AllocEngine_allocSysDirect(this, value, blockSize);
}
}   // namespace ns_Scaleform_HeapPT_AllocEngine_Alloc

// @f4 0x1422f4b60  Scaleform/kernel/heappt/HeapPT_AllocEngine.cpp:752
namespace ns_Scaleform_HeapPT_AllocEngine_Alloc_2 {
namespace Scaleform { namespace HeapPT {
typedef unsigned __int64 UPInt;
class AllocEngine {
public:
    void* Alloc(UPInt size);
private:
    void* allocTiny(unsigned idx);
    void* allocBitSet(UPInt size);
    void* allocSysDirect(UPInt size, UPInt alignSize);
public:
    void* pHeap;              // 00
    void* pSysAlloc;          // 08
    void* pBookkeeper;        // 10
    UPInt MinAlignShift;      // 18
    UPInt MinAlignMask;       // 20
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
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4a0;
    uint64_t unk4a8;
    uint64_t unk4b0;
    uint64_t unk4b8;
    uint64_t unk4c0;
    uint64_t unk4c8;
    uint64_t unk4d0;
    uint64_t unk4d8;
    uint64_t unk4e0;
    uint64_t unk4e8;
    uint64_t unk4f0;
    uint64_t unk4f8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5a0;
    uint64_t unk5a8;
    uint64_t unk5b0;
    uint64_t unk5b8;
    uint64_t unk5c0;
    uint64_t unk5c8;
    uint64_t unk5d0;
    uint64_t unk5d8;
    uint64_t unk5e0;
    uint64_t unk5e8;
    uint64_t unk5f0;
    uint64_t unk5f8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    uint64_t unk698;
    uint64_t unk6a0;
    uint64_t unk6a8;
    uint64_t unk6b0;
    uint64_t unk6b8;
    uint64_t unk6c0;
    uint64_t unk6c8;
    uint64_t unk6d0;
    uint64_t unk6d8;
    uint64_t unk6e0;
    bool AllowTinyBlocks;     // 6e8
    bool AllowDynaSize;       // 6e9
    bool Valid;               // 6ea
    bool HasRealloc;          // 6eb
    UPInt SysGranularity;     // 6f0
    UPInt Granularity;        // 6f8
    UPInt Reserve;            // 700
    UPInt Threshold;          // 708
};
}}

using namespace Scaleform::HeapPT;

// src: PC_PDB_2019 0x1422f4b60
void* AllocEngine::Alloc(UPInt size) {
    if (size < 32)
        size = 32;
    size = (size + MinAlignMask) & ~MinAlignMask;
    if (AllowTinyBlocks && size <= (UPInt(8) << MinAlignShift)) {
        void* ptr = allocTiny(unsigned((size - 1) >> MinAlignShift));
        if (ptr)
            return ptr;
        ptr = allocTiny(unsigned((size - 1) >> MinAlignShift));
        if (ptr)
            return ptr;
    }
    if (size < Threshold)
        return allocBitSet(size);
    return allocSysDirect(size, 0x1000);
}
}   // namespace ns_Scaleform_HeapPT_AllocEngine_Alloc_2

// @f4 0x1422f4c20  Scaleform/kernel/heappt/HeapPT_AllocEngine.cpp:898
namespace ns_Scaleform_HeapPT_AllocEngine_Free {
namespace Scaleform {
namespace Heap {
struct HeapSegment {
    void* pPrev; void* pNext; unsigned __int64 SelfSize;
    unsigned long SegType; unsigned long Alignment; unsigned __int64 UseCount;
    void* pHeap; unsigned __int64 DataSize; unsigned char* pData;
};
}
namespace HeapPT {
class AllocBitSet2 { public: void Free(Heap::HeapSegment*, void*); private: char m[0x640]; };
struct TinyBlock { void* pHead; void* pTail; };
class AllocEngine {
    void freeSegment(Heap::HeapSegment*); void freeSegmentBitSet(Heap::HeapSegment*); void freeSegmentTiny(Heap::HeapSegment*);
public: void Free(Heap::HeapSegment*, void*);
private:
    char m_pad18[0x18]; unsigned __int64 MinAlignShift; char m_pad20[8];
public: AllocBitSet2 Allocator;
private:
    TinyBlock TinyBlocks[8]; bool b1,b2,b3,b4; char pad2[4];
    unsigned __int64 SysGranularity, Granularity, Reserve, Threshold, SysDirectThreshold, Footprint, TinyFreeSpace, SysDirectSpace;
};
}
}
extern "C" void* Scaleform_HeapPT_GlobalRoot;
extern "C" void* imp_EnterCriticalSection;
extern "C" void* imp_LeaveCriticalSection;

// src: PC_PDB_2019 0x1422f4c20
void Scaleform::HeapPT::AllocEngine::Free(Scaleform::Heap::HeapSegment* seg, void* ptr)
{
    if (seg->SegType <= 7) {
        *(void**)((char*)ptr + 0x10) = seg;
        TinyBlock* block = (TinyBlock*)((char*)this + 0x668 + ((unsigned __int64)seg->SegType * 0x10));
        void* tail = block->pTail;
        *(void**)ptr = block;
        *((void**)ptr + 1) = tail;
        *((void**)(block->pTail)) = ptr;
        block->pTail = ptr;
        unsigned int amount = (unsigned int)(seg->SegType + 1) << (unsigned __int64)MinAlignShift;
        *(unsigned __int64*)((char*)this + 0x720) += amount;
        if (--seg->UseCount == 0) return freeSegmentTiny(seg);
        return;
    }
    if (seg->SegType == 10) {
        Allocator.Free(seg, ptr);
        if (--seg->UseCount == 0) return freeSegmentBitSet(seg);
        return;
    }
    SysDirectSpace -= seg->DataSize;
    void* root = Scaleform_HeapPT_GlobalRoot;
    ((void (*)(void*))imp_EnterCriticalSection)((char*)root + 0x888);
    freeSegment(seg);
    ((void (*)(void*))imp_LeaveCriticalSection)((char*)root + 0x888);
}
}   // namespace ns_Scaleform_HeapPT_AllocEngine_Free

// @f4 0x1422f4d80  Scaleform/kernel/heappt/HeapPT_AllocEngine.cpp:155
namespace ns_Scaleform_HeapPT_AllocEngine_FreeAll {
// src: PC_PDB_2019 0x1422f4d80

namespace Scaleform {

class MemoryHeapPT;

class SysAllocPaged {
public:
    virtual ~SysAllocPaged() {}
    virtual void vfunc1() {}
    virtual void vfunc2() {}
    virtual void vfunc3() {}
    virtual void vfunc4() {}
    virtual void Free(void* ptr, size_t size, size_t align) = 0;
    virtual void vfunc6() {}
    virtual void vfunc7() {}
    virtual void FreeSegment(void* ptr, size_t size, size_t align) = 0;
};

template <class T, class Base = T>
class List {
public:
    struct Node {
        T* pPrev;
        T* pNext;
    };

    bool IsEmpty() const { return Root.pNext == &Root; }
    bool IsNull(const T* node) const { return node == reinterpret_cast<const T*>(&Root); }
    T* GetFirst() { return Root.pNext; }
    static void Remove(T* node) {
        node->pPrev->pNext = node->pNext;
        node->pNext->pPrev = node->pPrev;
    }

    Node Root;
};

namespace Heap {

class HeapSegment {
public:
    HeapSegment* pPrev;
    HeapSegment* pNext;
    size_t SelfSize;
    unsigned int UseCount;
    unsigned int AlignShift;
    size_t HeadBytes;
    char pad28[8];
    size_t DataSize;
    char* pData;
};

} // namespace Heap

namespace HeapPT {

class PageTable {
public:
    void UnmapRange(void* ptr, size_t size);
};

extern "C" {
    extern PageTable* Scaleform_HeapPT_GlobalPageTable;
}

class Bookkeeper {
public:
    void Free(void* ptr, size_t size);
};

class FreeBin {
public:
    void Reset();
    char pad00[0x10];
};

class AllocBitSet2 {
public:
    char pad00[0x10];
    FreeBin Bin;
    char pad20[0x610];
};

class LimitHandler {
public:
    virtual ~LimitHandler() {}
    virtual void vfunc1() {}
    virtual void OnFreeSegment(MemoryHeapPT* heap, size_t size) = 0;
};

class AllocEngine {
public:
    struct TinyBlock {
        TinyBlock* pPrev;
        TinyBlock* pNext;
    };

    void FreeAll();

    MemoryHeapPT* pHeap;
    SysAllocPaged* pSysAlloc;
    Bookkeeper* pBookkeeper;
    unsigned __int64 MinAlignShift;
    unsigned __int64 MinAlignMask;
    AllocBitSet2 Allocator;
    List<Heap::HeapSegment, Heap::HeapSegment> SegmentList;
    List<TinyBlock, TinyBlock> TinyBlocks[8];
    bool AllowTinyBlocks;
    bool AllowDynaSize;
    bool Valid;
    bool HasRealloc;
    unsigned __int64 SysGranularity;
    unsigned __int64 Granularity;
    unsigned __int64 Reserve;
    unsigned __int64 Threshold;
    unsigned __int64 SysDirectThreshold;
    unsigned __int64 Footprint;
    unsigned __int64 TinyFreeSpace;
    unsigned __int64 SysDirectSpace;
    Heap::HeapSegment* pCachedBSeg;
    Heap::HeapSegment* pCachedTSeg;
    unsigned __int64 Limit;
    LimitHandler* pLimHandler;
};

void AllocEngine::FreeAll() {
    for (Heap::HeapSegment* seg = SegmentList.GetFirst(); !SegmentList.IsNull(seg); seg = SegmentList.GetFirst()) {
        size_t dataSize = seg->DataSize;
        if (pLimHandler) {
            pLimHandler->OnFreeSegment(pHeap, dataSize);
        }
        Footprint -= dataSize;
        Scaleform_HeapPT_GlobalPageTable->UnmapRange(seg->pData, dataSize);

        size_t align = static_cast<size_t>(1) << seg->AlignShift;
        if (seg->HeadBytes & 0x80000000U) {
            Footprint -= (seg->HeadBytes & ~0x80000000U);
            pSysAlloc->FreeSegment(
                seg->pData - (seg->HeadBytes & ~0x80000000U),
                dataSize + (seg->HeadBytes & ~0x80000000U),
                align);
        } else {
            pSysAlloc->Free(seg->pData, dataSize, align > 4096 ? align : 4096);
        }

        List<Heap::HeapSegment, Heap::HeapSegment>::Remove(seg);
        pBookkeeper->Free(seg, seg->SelfSize);
    }
    Allocator.Bin.Reset();
}

} } // namespace Scaleform::HeapPT
}   // namespace ns_Scaleform_HeapPT_AllocEngine_FreeAll

// @f4 0x1422f4f70  Scaleform/kernel/heappt/HeapPT_AllocEngine.cpp:964
namespace ns_Scaleform_HeapPT_AllocEngine_GetFootprint {
struct AllocEngine;

struct AllocEngine
{
    uint8_t pad0[0x718];
    void* m718; // +0x718
    void* GetFootprint();
};


void* AllocEngine::GetFootprint()
{
    return m718;
}
}   // namespace ns_Scaleform_HeapPT_AllocEngine_GetFootprint

// @f4 0x1422f4f80  Scaleform/kernel/heappt/HeapPT_AllocEngine.cpp:1091
extern uint64_t Scaleform_HeapPT_AllocEngine_calcDynaSize(void);

void Scaleform_HeapPT_AllocEngine_GetHeapOtherStats(int64_t self,int64_t *otherStats)
{
  int64_t value1;
  int64_t value2;

  value2 = 0;
  *otherStats = 0;
  otherStats[1] = 0;
  value1 = Scaleform_HeapPT_AllocEngine_calcDynaSize();
  otherStats[2] = value1;
  otherStats[3] = *(int64_t *)(self + 0x728);
  for (value1 = *(int64_t *)(self + 0x660); value1 != self + 0x658;
      value1 = *(int64_t *)(value1 + 8)) {
    *otherStats = *otherStats + 1;
    value2 = value2 + *(int64_t *)(value1 + 0x10);
    otherStats[1] = value2;
  }
  return;
}

// @f4 0x1422f5010  Scaleform/kernel/heappt/HeapPT_AllocEngine.cpp:938
namespace ns_Scaleform_HeapPT_AllocEngine_GetUsableSize_Heap {
struct HeapSegment {
    uint8_t unk00[0x18];
    uint32_t kind;
    uint8_t unk1c[0x30 - 0x1c];
    uint64_t value;
};

struct AllocEngine {
    uint8_t unk00[0x18];
    uint64_t shift;
    uint8_t unk20[0x28 - 0x20];
    uint8_t tail28;
    uint64_t GetUsableSize(HeapSegment* param);
};

extern uint64_t Scaleform_HeapPT_AllocBitSet2_GetUsableSize(void* arg);

uint64_t AllocEngine::GetUsableSize(HeapSegment* seg)
{
    uint32_t kind = seg->kind;
    if (kind <= 7)
        return (uint64_t)(kind + 1) << shift;

    if (kind == 0xa)
        return Scaleform_HeapPT_AllocBitSet2_GetUsableSize(&tail28);

    return seg->value;
}
}   // namespace ns_Scaleform_HeapPT_AllocEngine_GetUsableSize_Heap

// @f4 0x1422f5040  Scaleform/kernel/heappt/HeapPT_AllocEngine.cpp:957
namespace ns_Scaleform_HeapPT_AllocEngine_GetUsableSize {
extern void* Scaleform_HeapPT_GlobalPageTable;
extern "C" unsigned long long Scaleform_HeapPT_AllocBitSet2_GetUsableSize(void*, const void*, const void*);
struct Holder { char pad[0x18]; unsigned long long shift; };
unsigned long long Measure(Holder* self, unsigned long long ptr) {

    void** root = (void**)Scaleform_HeapPT_GlobalPageTable;
    unsigned long long a = (ptr >> 0x34) * 2;
    void* p = root[a + 1];
    unsigned long long b = ((ptr >> 0x28) & 0xfff) * 2;
    p = *(void**)((char*)p + b * 8);
    unsigned long long c = ((ptr >> 0x1c) & 0xfff) * 2;
    p = *(void**)((char*)p + c * 8);
    unsigned long long d = ((ptr >> 0x14) & 0xff) * 2;
    p = *(void**)((char*)p + d * 8);
    unsigned long long e = ((ptr >> 0xc) & 0xff);
    p = *(void**)((char*)p + e * 8);
    unsigned int v = *(unsigned int*)((char*)p + 0x18);
    if (v <= 7) return ((unsigned long long)(unsigned int)(v + 1)) << self->shift;
    if (v == 0xa) return Scaleform_HeapPT_AllocBitSet2_GetUsableSize((char*)self + 0x28, p, (const void*)ptr);
    return *(unsigned long long*)((char*)p + 0x30);
}
}   // namespace ns_Scaleform_HeapPT_AllocEngine_GetUsableSize

// @f4 0x1422f50d0  Scaleform/kernel/heappt/HeapPT_AllocEngine.cpp:970
struct Layout
{
    uint8_t unk00[0x28];
    uint64_t shift;
    uint8_t unk30[0x650 - 0x30];
    uint64_t base;
    uint8_t unk658[0x718 - 0x658];
    uint64_t total;
    uint64_t reserved;
};

uint64_t Scaleform_HeapPT_AllocEngine_GetUsedSpace(Layout* self)
{
    return self->total - (self->base << self->shift) - self->reserved;
}

// @f4 0x1422f5100  Scaleform/kernel/sf_list.h:154
namespace ns_Scaleform_List_IsNull_Heap {
// src: PC_PDB_2019 0x1422f5100
//
// Scaleform::List::IsNull: a node pointer names the list's root when it points
// at the list header itself, which is where the root node sits.

namespace Scaleform
{
// One link of a list: the node before it and the node after it.
template <class T>
class ListNode
{
public:
	ListNode<T>* pNext;   // +0
	ListNode<T>* pPrev;   // +8
};

namespace Heap
{
class HeapSegment;
}

namespace HeapPT
{
namespace AllocEngine
{
// One of the allocator's small blocks; it is a list node itself.
struct TinyBlock : ListNode<TinyBlock>
{
	Heap::HeapSegment* pSegment;   // +16
};
}
}

// The intrusive list: the root node comes first.
template <class T, class U>
class List
{
public:
	bool IsNull(const T* p) const
	{
		return p == (const T*)&Root;
	}

	ListNode<U> Root;   // +0
};

// The unit instantiates the list for the allocator's small blocks.
template class List<HeapPT::AllocEngine::TinyBlock, HeapPT::AllocEngine::TinyBlock>;
}
}   // namespace ns_Scaleform_List_IsNull_Heap

// @f4 0x1422f5110  Scaleform/kernel/sf_list.h:154
namespace ns_Scaleform_List_IsNull_HeapPT {
// src: PC_PDB_2019 0x1422f5110

namespace Scaleform
{
    namespace HeapPT
    {
        class AllocEngine
        {
        public:
            // One tiny heap block. Only its address is compared here.
            struct TinyBlock
            {
                uint8_t m_data[0x18];
            };
        };
    }

    // An intrusive list: its root node sits at offset 0 and doubles as the end sentinel.
    template <class T, class S>
    class List
    {
    public:
        // src: PC_PDB_2019 0x1422f5110
        bool IsNull(T const* p) const
        {
            return p == reinterpret_cast<T const*>(&m_root);
        }

    private:
        uint8_t m_root[16];
    };

    template bool List<HeapPT::AllocEngine::TinyBlock, HeapPT::AllocEngine::TinyBlock>::IsNull(
        HeapPT::AllocEngine::TinyBlock const* p) const;
}
}   // namespace ns_Scaleform_List_IsNull_HeapPT

// @f4 0x1422f5120  Scaleform/kernel/sf_list.h:170
namespace ns_Scaleform_List_PushBack_HeapPT {
struct ListNode {
    ListNode* next;
    ListNode* prev;
};

void Scaleform_List_PushBack_HeapPT(ListNode* node, ListNode* p)
{
    ListNode* next = node->next;

    p->prev = node;
    p->next = next;

    next = node->next;
    next->prev = p;
    node->next = p;
}
}   // namespace ns_Scaleform_List_PushBack_HeapPT

// @f4 0x1422f5140  Scaleform/kernel/sf_list.h:162
void Scaleform_List_PushFront_Heap(int64_t self,int64_t *p)
{
  int64_t value1;

  value1 = *(int64_t *)(self + 8);
  *p = self;
  p[1] = value1;
  **(uint64_t **)(self + 8) = (uint64_t)p;
  *(int64_t **)(self + 8) = p;
  return;
}

// @f4 0x1422f5160  Scaleform/kernel/sf_list.h:162
void Scaleform_List_PushFront_HeapPT(int64_t self,int64_t *p)
{
  int64_t value1;

  value1 = *(int64_t *)(self + 8);
  *p = self;
  p[1] = value1;
  **(uint64_t **)(self + 8) = (uint64_t)p;
  *(int64_t **)(self + 8) = p;
  return;
}

// @f4 0x1422f5180  Scaleform/kernel/heappt/HeapPT_AllocEngine.cpp:856
namespace ns_Scaleform_HeapPT_AllocEngine_Realloc_Heap {
namespace Scaleform {
namespace Heap {

struct HeapSegment
{
    void* pNext;
    void* pPrev;
    unsigned __int64 SelfSize;
    unsigned long SegType;
    unsigned long Alignment;
    unsigned __int64 UseCount;
    void* pHeap;
    unsigned __int64 DataSize;
    unsigned char* pData;
};

} // namespace Heap

namespace HeapPT {

struct AllocBitSet2
{
    void* ReallocInPlace(Heap::HeapSegment* seg, void* oldPtr, unsigned __int64 newSize, unsigned __int64* oldSize);
    unsigned __int64 GetAlignShift(const Heap::HeapSegment* seg, const void* ptr, unsigned __int64 size) const;
};

class AllocEngine
{
public:
    void* Realloc(Heap::HeapSegment* seg, void* oldPtr, unsigned __int64 newSize);

    void* pHeap;
    void* pSysAlloc;
    void* pBookkeeper;
    unsigned __int64 MinAlignShift;
    unsigned __int64 MinAlignMask;
    AllocBitSet2 Allocator;

private:
    void* reallocGeneral(Heap::HeapSegment* seg, void* oldPtr, unsigned __int64 oldSize, unsigned __int64 newSize,
                         unsigned __int64 allocType);
    void* reallocSysDirect(Heap::HeapSegment* seg, void* oldPtr, unsigned __int64 newSize);
};

} // namespace HeapPT
} // namespace Scaleform

extern unsigned int TinyPow2AllocType[];

// src: PC_PDB_2019 0x1422f5180
void* Scaleform::HeapPT::AllocEngine::Realloc(Scaleform::Heap::HeapSegment* seg, void* oldPtr, unsigned __int64 newSize)
{
    unsigned __int64 oldSize = 0;
    if (newSize < 0x20)
        newSize = 0x20;
    const unsigned __int64 mask = MinAlignMask;
    const unsigned __int64 alignedSize = (newSize + mask) & ~mask;
    const unsigned long segType = seg->SegType;

    if (segType <= 7)
    {
        oldSize = (unsigned __int64)((segType + 1) << MinAlignShift);
        if (alignedSize <= oldSize)
            return oldPtr;
        const unsigned __int64 allocType = TinyPow2AllocType[segType] + MinAlignShift;
        return reallocGeneral(seg, oldPtr, oldSize, alignedSize, allocType);
    }

    if (segType == 10)
    {
        void* const inPlace = Allocator.ReallocInPlace(seg, oldPtr, alignedSize, &oldSize);
        if (inPlace)
            return inPlace;
        const unsigned __int64 alignShift = Allocator.GetAlignShift(seg, oldPtr, oldSize);
        return reallocGeneral(seg, oldPtr, oldSize, alignedSize, alignShift);
    }

    return reallocSysDirect(seg, oldPtr, alignedSize);
}
}   // namespace ns_Scaleform_HeapPT_AllocEngine_Realloc_Heap

// @f4 0x1422f52a0  Scaleform/kernel/heappt/HeapPT_AllocEngine.cpp:924
namespace ns_Scaleform_HeapPT_AllocEngine_Realloc {
namespace Scaleform {

namespace Heap {
struct HeapSegment;
}

namespace HeapPT {

struct PageLevel5 { Heap::HeapSegment* seg[256]; };
struct PageLevel4 { struct { PageLevel5* next; void* aux; } e[256]; };
struct PageLevel3 { struct { PageLevel4* next; void* aux; } e[4096]; };
struct PageLevel2 { struct { PageLevel3* next; void* aux; } e[4096]; };
struct PageLevel1 { struct { void* aux; PageLevel2* next; } e[4096]; };

}
}

extern Scaleform::HeapPT::PageLevel1* Scaleform_HeapPT_GlobalPageTable;

namespace Scaleform { namespace HeapPT {

class AllocEngine
{
public:
    void* Realloc(void* oldPtr, unsigned __int64 newSize);
    void* Realloc(Heap::HeapSegment* seg, void* oldPtr, unsigned __int64 newSize);
};

// src: PC_PDB_2019 0x1422f52a0
void* AllocEngine::Realloc(void* oldPtr, unsigned __int64 newSize)
{
    unsigned __int64 a = (unsigned __int64)oldPtr;
    Heap::HeapSegment* seg = Scaleform_HeapPT_GlobalPageTable->e[a >> 52].next->e[(a >> 40) & 0xfff].next->e[(a >> 28) & 0xfff].next->e[(a >> 20) & 0xff].next->seg[(a >> 12) & 0xff];
    return Realloc(seg, oldPtr, newSize);
}

} }
}   // namespace ns_Scaleform_HeapPT_AllocEngine_Realloc

// @f4 0x1422f5320  Scaleform/kernel/heappt/HeapPT_AllocEngine.cpp:976
namespace ns_Scaleform_HeapPT_AllocEngine_ReleaseCachedMem {
struct AllocEngine;
struct HeapSegment;
struct Object3;

struct AllocEngine
{
    uint8_t pad0[0x28];
    unsigned char m28; // +0x28
    uint8_t pad29[0x707];
    HeapSegment* m730; // +0x730
    Object3* m738; // +0x738
    int ReleaseCachedMem();
};

struct HeapSegment
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

void Scaleform_HeapPT_AllocEngine_freeSegment(AllocEngine*, void*);
void Scaleform_HeapPT_AllocEngine_freeSegmentTiny(AllocEngine*, void*);
void Scaleform_HeapPT_AllocBitSet2_ReleaseSegment(void*, void*);

int AllocEngine::ReleaseCachedMem()
{
    if (m730 != 0)
    {
        if (m730->m20 == 0)
        {
            Scaleform_HeapPT_AllocBitSet2_ReleaseSegment(&m28, m730);
            Scaleform_HeapPT_AllocEngine_freeSegment(this, m730);
        }
    }
    if (m738 != 0)
    {
        if (m738->m20 == 0)
        {
            Scaleform_HeapPT_AllocEngine_freeSegmentTiny(this, m738);
        }
    }
    m730 = 0;
    m738 = 0;
    return 0;
}
}   // namespace ns_Scaleform_HeapPT_AllocEngine_ReleaseCachedMem

// @f4 0x1422f53e0  Scaleform/kernel/heappt/HeapPT_AllocEngine.cpp:168
extern uint64_t Scaleform_HeapPT_AllocEngine_calcDynaSize(void);

uint64_t Scaleform_HeapPT_AllocEngine_SetLimit(int64_t self,int64_t lim)
{
  uint64_t calcDynaSize;

  calcDynaSize = Scaleform_HeapPT_AllocEngine_calcDynaSize();
  return *(uint64_t *)(self + 0x740) = ((lim + -1 + calcDynaSize) / calcDynaSize) * calcDynaSize;
}

// @f4 0x1422f5430  Scaleform/kernel/heappt/HeapPT_AllocEngine.cpp:995
namespace ns_Scaleform_HeapPT_AllocEngine_VisitMem {
// src: PC_PDB_2019 0x1422f5430 (function name, class names)
// src: PDB 1.10.155 (members, parameter names, layouts, base classes, virtual slots, enum values, helpers)
namespace Scaleform
{
    class MemoryHeapPT;

    // src: PDB 1.10.155 (members; the PDB's two-member unions as the used member plus a gap)
    template <class T>
    struct ListNode
    {
        uint8_t unknown000[0x8];
        union
        {
            T* pNext;
            uint8_t unknown008[0x8];
        };
    };

    // src: PDB 1.10.155 (member, GetFirst, IsNull)
    template <class T, class B>
    class List
    {
    public:
        const T* GetFirst() const { return Root.pNext; }
        bool IsNull(const T* node) const { return node == &Root; }

        ListNode<B> Root;
    };

    namespace Heap
    {
        // src: PDB 1.10.155 (base, members)
        struct HeapSegment : public ListNode<HeapSegment>
        {
            unsigned __int64 SelfSize;
            unsigned long SegType;
            unsigned long Alignment;
            unsigned __int64 UseCount;
            MemoryHeapPT* pHeap;
            unsigned __int64 DataSize;
            unsigned char* pData;
        };

        // src: PDB 1.10.155 (slots, Category, VisitingFlags)
        class MemVisitor
        {
        public:
            enum Category
            {
                Cat_SystemDirect = 6,
                Cat_AllocBitSet = 7,
                Cat_AllocBitSetFree = 8,
                Cat_AllocTiny = 9,
                Cat_AllocTinyFree = 10
            };

            enum VisitingFlags
            {
                VF_SysAlloc = 1,
                VF_Starter = 2,
                VF_Bookkeeper = 4,
                VF_Heap = 0x10,
                VF_HeapFree = 0x20
            };

            virtual ~MemVisitor();
            virtual void Visit(const HeapSegment* segment, unsigned __int64 start, unsigned __int64 size, Category kind) = 0;
        };
    }

    // src: PDB 1.10.155 (slots)
    class SysAllocPaged
    {
    public:
        virtual ~SysAllocPaged();
        virtual bool initHeapEngine(const void*);
        virtual bool shutdownHeapEngine();
        virtual void unknown018() = 0;
        virtual void unknown020() = 0;
        virtual void unknown028() = 0;
        virtual void unknown030();
        virtual void unknown038();
        virtual void unknown040();
        virtual void unknown048();
        virtual void unknown050();
        virtual void unknown058();
        virtual void unknown060();
        virtual void VisitMem(Heap::MemVisitor* visitor) const;
    };

    namespace HeapPT
    {
        // src: PDB 1.10.155 (VisitMem)
        class Starter
        {
        public:
            void VisitMem(Heap::MemVisitor* visitor) const;   // Starter::VisitMem (src: PDB 1.10.155)
        };

        // src: PDB 1.10.155 (member, VisitMem)
        class PageTable
        {
        public:
            void VisitMem(Heap::MemVisitor* visitor) { pStarter->VisitMem(visitor); }

            Starter* pStarter;
        };

        extern PageTable* Scaleform_HeapPT_GlobalPageTable;   // the global page table (no map name)

        // src: PDB 1.10.155 (VisitMem)
        class Bookkeeper
        {
        public:
            void VisitMem(Heap::MemVisitor* visitor, unsigned int flags) const;
        };

        // src: PDB 1.10.155 (VisitMem)
        class FreeBin
        {
        public:
            void VisitMem(Heap::MemVisitor* visitor, unsigned __int64 shift, Heap::MemVisitor::Category kind) const;

            uint8_t unknown000[0x620];
        };

        // src: PDB 1.10.155 (members, VisitMem)
        class AllocBitSet2
        {
        public:
            void VisitMem(Heap::MemVisitor* visitor, Heap::MemVisitor::Category kind) const
            {
                Bin.VisitMem(visitor, MinAlignShift, kind);
            }

            unsigned __int64 MinAlignShift;
            unsigned __int64 MinAlignMask;
            FreeBin Bin;
        };

        // src: PDB 1.10.155 (members, TinyBlock, VisitMem)
        class AllocEngine
        {
        public:
            struct TinyBlock : public ListNode<TinyBlock>
            {
                Heap::HeapSegment* pSegment;
            };

            void VisitMem(Heap::MemVisitor* visitor, unsigned int flags) const;

            MemoryHeapPT* pHeap;
            SysAllocPaged* pSysAlloc;
            Bookkeeper* pBookkeeper;
            unsigned __int64 MinAlignShift;
            unsigned __int64 MinAlignMask;
            AllocBitSet2 Allocator;
            List<Heap::HeapSegment, Heap::HeapSegment> SegmentList;
            List<TinyBlock, TinyBlock> TinyBlocks[8];
        };

        void AllocEngine::VisitMem(Heap::MemVisitor* visitor, unsigned int flags) const
        {
            if (flags & Heap::MemVisitor::VF_SysAlloc)
            {
                pSysAlloc->VisitMem(visitor);
            }
            if (flags & Heap::MemVisitor::VF_Starter)
            {
                Scaleform_HeapPT_GlobalPageTable->VisitMem(visitor);
            }
            if (flags & Heap::MemVisitor::VF_Bookkeeper)
            {
                pBookkeeper->VisitMem(visitor, flags);
            }
            if (!(flags & Heap::MemVisitor::VF_Heap))
            {
                return;
            }

            for (const Heap::HeapSegment* segment = SegmentList.GetFirst(); !SegmentList.IsNull(segment); segment = segment->pNext)
            {
                // segment types 0-7 hold tiny blocks of (type + 1) alignment units, 9 is a direct system block,
                // 10 a bit-set block (8, the bookkeeper's, never shows up here)
                switch (segment->SegType)
                {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                {
                    visitor->Visit(segment, (unsigned __int64)segment->pData, segment->DataSize, Heap::MemVisitor::Cat_AllocTiny);
                    unsigned __int64 blockSize = (segment->SegType + 1) << MinAlignShift;
                    unsigned __int64 rest = segment->DataSize % blockSize;
                    if (rest)
                    {
                        // the end of the segment too small for one more block stays free
                        unsigned __int64 start = (unsigned __int64)segment->pData + segment->DataSize / blockSize * blockSize;
                        visitor->Visit(segment, start, rest, Heap::MemVisitor::Cat_AllocTinyFree);
                    }
                    break;
                }
                case 9:
                    visitor->Visit(segment, (unsigned __int64)segment->pData, segment->DataSize, Heap::MemVisitor::Cat_SystemDirect);
                    break;
                case 10:
                    visitor->Visit(segment, (unsigned __int64)segment->pData, segment->DataSize, Heap::MemVisitor::Cat_AllocBitSet);
                    break;
                }
            }

            if (flags & Heap::MemVisitor::VF_HeapFree)
            {
                Allocator.VisitMem(visitor, Heap::MemVisitor::Cat_AllocBitSetFree);
                for (unsigned __int64 bin = 0; bin < 8; ++bin)
                {
                    const List<TinyBlock, TinyBlock>& blocks = TinyBlocks[bin];
                    for (const TinyBlock* tiny = blocks.GetFirst(); !blocks.IsNull(tiny); tiny = tiny->pNext)
                    {
                        visitor->Visit(tiny->pSegment, (unsigned __int64)tiny, (bin + 1) << MinAlignShift,
                                       Heap::MemVisitor::Cat_AllocTinyFree);
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_HeapPT_AllocEngine_VisitMem

// @f4 0x1422f55f0  Scaleform/kernel/heappt/HeapPT_AllocEngine.cpp:1076
typedef void (*Callback5V)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
extern void Scaleform_HeapPT_FreeBin_VisitUnused(uint64_t, uint64_t, uint64_t, uint64_t);

void Scaleform_HeapPT_AllocEngine_VisitSegments(int64_t self,int64_t *visitor)
{
  int64_t value1;

  for (value1 = *(int64_t *)(self + 0x660); value1 != self + 0x658;
      value1 = *(int64_t *)(value1 + 8)) {
    ((Callback5V)(*(uint64_t *)(*visitor + 8)))((uint64_t)(visitor), (uint64_t)(5), (uint64_t)(*(uint64_t *)(value1 + 0x28)), (uint64_t)(*(uint64_t *)(value1 + 0x38)), (uint64_t)(*(int64_t *)(value1 + 0x30) + 0xfffU & 0xfffffffffffff000));
  }
  Scaleform_HeapPT_FreeBin_VisitUnused((uint64_t)(self + 0x38), (uint64_t)(visitor), (uint64_t)(*(uint64_t *)(self + 0x28)), (uint64_t)(0x85));
  return;
}

// @f4 0x1422f5690  Scaleform/kernel/heappt/HeapPT_AllocEngine.cpp:511
namespace ns_Scaleform_HeapPT_AllocEngine_allocBitSet {
namespace Scaleform {

namespace Heap {
struct HeapSegment
{
    char pad[0x20];
    unsigned __int64 UseCount;
};
}

namespace HeapPT {

struct AllocBitSet2
{
    void* Alloc(unsigned __int64 size, unsigned __int64 alignSize, Heap::HeapSegment** pseg);
    char pad[1584];
};

class AllocEngine
{
public:
    void* allocBitSet(unsigned __int64 size, unsigned __int64 alignSize);

private:
    Heap::HeapSegment* allocSegmentBitSet(unsigned __int64 size, unsigned __int64 alignSize,
                                          unsigned __int64 dynaSize, bool* limHandlerOK);
    unsigned __int64 calcDynaSize() const;
public:

    char pad0[0x28];
    AllocBitSet2 Allocator;                 // 0x28
    char pad1[0x6f8 - 0x28 - 1584];
    unsigned __int64 Granularity;           // 0x6f8
};

// src: PC_PDB_2019 0x1422f5690
void* AllocEngine::allocBitSet(unsigned __int64 size, unsigned __int64 alignSize)
{
    bool limHandlerOK = false;
    do
    {
        Heap::HeapSegment* seg;
        void* ptr = Allocator.Alloc(size, alignSize, &seg);
        if (ptr)
        {
            ++seg->UseCount;
            return ptr;
        }
        if (!allocSegmentBitSet(size, alignSize, calcDynaSize(), &limHandlerOK))
        {
            if (!limHandlerOK)
                return 0;
            allocSegmentBitSet(size, alignSize, Granularity, &limHandlerOK);
        }
    } while (limHandlerOK);
    return 0;
}

}
}
}   // namespace ns_Scaleform_HeapPT_AllocEngine_allocBitSet

// @f4 0x1422f5750  Scaleform/kernel/heappt/HeapPT_AllocEngine.cpp:490
int64_t Scaleform_HeapPT_AllocBitSet2_Alloc(uint64_t *a1, uint64_t a2, int64_t *a3);
uint64_t Scaleform_HeapPT_AllocEngine_calcDynaSize(int64_t a1);
int64_t Scaleform_HeapPT_AllocEngine_allocSegmentBitSet(int64_t a1, int64_t a2, uint64_t a3, uint64_t a4, char *a5);

int64_t Scaleform_HeapPT_AllocEngine_allocBitSet_2(int64_t self, uint64_t size)
{
  int64_t seg;
  char ok[8];
  ok[0] = '\0';
  do {
    int64_t alloc = Scaleform_HeapPT_AllocBitSet2_Alloc((uint64_t *)(self + 0x28), size, &seg);
    if (alloc != 0) {
      *(int64_t *)(seg + 0x20) = *(int64_t *)(seg + 0x20) + 1;
      return alloc;
    }
    uint64_t mask = *(uint64_t *)(self + 0x20);
    int64_t allocSegmentBitSet = Scaleform_HeapPT_AllocEngine_allocSegmentBitSet(self, size, mask + 1, Scaleform_HeapPT_AllocEngine_calcDynaSize(self), ok);
    if (allocSegmentBitSet == 0) {
      if (ok[0] == '\0') {
        return 0;
      }
      Scaleform_HeapPT_AllocEngine_allocSegmentBitSet(self, size, mask + 1, *(uint64_t *)(self + 0x6f8), ok);
    }
  } while (ok[0] != '\0');
  return 0;
}

// @f4 0x1422f59e0  Scaleform/kernel/heappt/HeapPT_AllocEngine.cpp:317
namespace ns_Scaleform_HeapPT_AllocEngine_allocSegmentBitSet {
// src: PC_PDB_2019 0x1422f59e0
// Scaleform::HeapPT::AllocEngine::allocSegmentBitSet (Scaleform/Kernel/HeapPT/HeapPT_AllocEngine.cpp):
// under the global heap lock, rounds the request up to the alignment and granularity, then allocates a
// bit-set segment with room for its 2-bits-per-unit bit set and initialises it for the bit-set allocator.

struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* criticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* criticalSection);

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef unsigned int UInt32;

    // src: Scaleform (LockSafe: a critical section with a scoped locker)
    class LockSafe
    {
    public:
        class Locker
        {
        public:
            Locker(LockSafe* lock) : pLock(lock) { EnterCriticalSection((_RTL_CRITICAL_SECTION*)&pLock->cs); }
            ~Locker() { LeaveCriticalSection((_RTL_CRITICAL_SECTION*)&pLock->cs); }

            LockSafe* pLock;
        };

        char cs[0x28];   // 00 CRITICAL_SECTION
    };

    enum HeapSegType
    {
        Heap_SegmentBitSet = 10,
    };

    enum
    {
        Heap_PageSize = 0x1000,
    };

    namespace Heap
    {
        struct HeapSegment;
    }

    namespace HeapPT
    {
        // src: PC_PDB_2019 (HeapRoot, reduced)
        class HeapRoot
        {
        public:
            LockSafe* GetLock() { return &RootLock; }

            char unk000[0x888];
            LockSafe RootLock;   // 888
        };

        // src: PC_PDB_2019 (AllocBitSet2)
        class AllocBitSet2
        {
        public:
            void InitSegment(Heap::HeapSegment* seg);

            UPInt GetBitSetBytes(UPInt dataSize) const
            {
                UPInt units = (((UPInt)1 << MinAlignShift) - 1 + dataSize) >> MinAlignShift;
                return ((units + 15) >> 4) * sizeof(UInt32);
            }

            UPInt MinAlignShift;   // 00
        };

        // src: PC_PDB_2019 (AllocEngine, reduced)
        class AllocEngine
        {
        public:
            Heap::HeapSegment* allocSegmentBitSet(UPInt size, UPInt alignSize, UPInt granularity, bool* limHandlerOK) throw();

        private:
            Heap::HeapSegment* allocSegment(unsigned int segType, UPInt dataSize, UPInt alignSize, UPInt bitSetBytes, bool* limHandlerOK);

            void* pHeap;               // 00
            void* pSysAlloc;           // 08
            void* pBookkeeper;         // 10
            UPInt MinAlignShift;       // 18
            UPInt MinAlignMask;        // 20
            AllocBitSet2 Allocator;    // 28
        };
    }
}

extern Scaleform::HeapPT::HeapRoot* Scaleform_HeapPT_GlobalRoot;   // Scaleform::HeapPT::GlobalRoot

namespace Scaleform { namespace HeapPT {

Heap::HeapSegment* AllocEngine::allocSegmentBitSet(UPInt size, UPInt alignSize, UPInt granularity, bool* limHandlerOK) throw()
{
    LockSafe::Locker lock(Scaleform_HeapPT_GlobalRoot->GetLock());

    UPInt minAlign = MinAlignMask + 1;
    UPInt align = (alignSize > minAlign) ? alignSize : minAlign;
    UPInt extraSize = (align > Heap_PageSize) ? align : 0;
    size = (size - 1 + align + extraSize) & ~(align - 1);
    size = (size + granularity - 1) / granularity * granularity;

    Heap::HeapSegment* seg = allocSegment(Heap_SegmentBitSet, size, Heap_PageSize,
                                          Allocator.GetBitSetBytes(size), limHandlerOK);
    if (seg)
        Allocator.InitSegment(seg);
    return seg;
}

}}
}   // namespace ns_Scaleform_HeapPT_AllocEngine_allocSegmentBitSet

// @f4 0x1422f5ae0  Scaleform/kernel/heappt/HeapPT_AllocEngine.cpp:477
namespace ns_Scaleform_HeapPT_AllocEngine_allocSegmentBitSet_2 {
struct AllocEngine {
    uint8_t unk000[0x6f8];
    void* unk6f8;
    void* allocSegmentBitSet(void* size, void* alignSize, uint8_t* flag);
};

void* Scaleform_HeapPT_AllocEngine_calcDynaSize(void* self);
void* Scaleform_HeapPT_AllocEngine_allocSegmentBitSet(void* self, void* arg2, void* arg3, void* arg4, uint8_t* flag);

void* AllocEngine::allocSegmentBitSet(void* size, void* alignSize, uint8_t* limHandlerOK)
{
    void* result = Scaleform_HeapPT_AllocEngine_calcDynaSize(this);
    void* found = Scaleform_HeapPT_AllocEngine_allocSegmentBitSet(this, size, alignSize, result, limHandlerOK);
    if (found != 0)
        return found;
    if (*limHandlerOK != 0)
        return Scaleform_HeapPT_AllocEngine_allocSegmentBitSet(this, size, alignSize, unk6f8, limHandlerOK);
    return 0;
}
}   // namespace ns_Scaleform_HeapPT_AllocEngine_allocSegmentBitSet_2

// @f4 0x1422f5b60  Scaleform/kernel/heappt/HeapPT_AllocEngine.cpp:308
namespace ns_Scaleform_HeapPT_AllocEngine_allocSegmentLocked {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* cs);

namespace Scaleform
{
	class Lock
	{
	public:
		class Locker
		{
		public:
			Locker(Lock* lock) : pLock(lock) { EnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(&pLock->cs)); }
			~Locker() { LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(&pLock->cs)); }
			Lock* pLock;
		};
		uint8_t cs[0x28];
	};

	namespace HeapPT
	{
		struct HeapRoot
		{
			uint8_t unk000[0x888];
			Lock RootLock;  // 888
		};
	}
}

extern Scaleform::HeapPT::HeapRoot* Scaleform_HeapPT_GlobalRoot;  // HeapPT::GlobalRoot

namespace Scaleform
{
	namespace Heap { struct HeapSegment; }

	namespace HeapPT
	{
		class AllocEngine
		{
		public:
			Heap::HeapSegment* allocSegmentLocked(unsigned segType, size_t dataSize, size_t alignSize, size_t bookkeepingSize, bool* limHandlerOK);

		private:
			Heap::HeapSegment* allocSegment(unsigned segType, size_t dataSize, size_t alignSize, size_t bookkeepingSize, bool* limHandlerOK) throw();
		};

		// src: PC_PDB_2019 0x1422f5b60
		Heap::HeapSegment* AllocEngine::allocSegmentLocked(unsigned segType, size_t dataSize, size_t alignSize, size_t bookkeepingSize, bool* limHandlerOK)
		{
			Lock::Locker locker(&Scaleform_HeapPT_GlobalRoot->RootLock);
			return allocSegment(segType, dataSize, alignSize, bookkeepingSize, limHandlerOK);
		}
	}
}
}   // namespace ns_Scaleform_HeapPT_AllocEngine_allocSegmentLocked

// @f4 0x1422f5e40  Scaleform/kernel/heappt/HeapPT_AllocEngine.cpp:532
namespace ns_Scaleform_HeapPT_AllocEngine_allocSegmentTiny {
extern "C" {
    __declspec(dllimport) void __stdcall EnterCriticalSection(void* pLock);
    __declspec(dllimport) void __stdcall LeaveCriticalSection(void* pLock);
}

struct LockBlock {
    unsigned __int64 unk0, unk8, unk10, unk18, unk20, unk28, unk30, unk38;
    unsigned __int64 unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    unsigned __int64 unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    unsigned __int64 unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8;
    unsigned __int64 unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    unsigned __int64 unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    unsigned __int64 unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8;
    unsigned __int64 unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8;
    unsigned __int64 unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    unsigned __int64 unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    unsigned __int64 unk280, unk288, unk290, unk298, unk2a0, unk2a8, unk2b0, unk2b8;
    unsigned __int64 unk2c0, unk2c8, unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8;
    unsigned __int64 unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    unsigned __int64 unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    unsigned __int64 unk380, unk388, unk390, unk398, unk3a0, unk3a8, unk3b0, unk3b8;
    unsigned __int64 unk3c0, unk3c8, unk3d0, unk3d8, unk3e0, unk3e8, unk3f0, unk3f8;
    unsigned __int64 unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    unsigned __int64 unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    unsigned __int64 unk480, unk488, unk490, unk498, unk4a0, unk4a8, unk4b0, unk4b8;
    unsigned __int64 unk4c0, unk4c8, unk4d0, unk4d8, unk4e0, unk4e8, unk4f0, unk4f8;
    unsigned __int64 unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    unsigned __int64 unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    unsigned __int64 unk580, unk588, unk590, unk598, unk5a0, unk5a8, unk5b0, unk5b8;
    unsigned __int64 unk5c0, unk5c8, unk5d0, unk5d8, unk5e0, unk5e8, unk5f0, unk5f8;
    unsigned __int64 unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    unsigned __int64 unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    unsigned __int64 unk680, unk688, unk690, unk698, unk6a0, unk6a8, unk6b0, unk6b8;
    unsigned __int64 unk6c0, unk6c8, unk6d0, unk6d8, unk6e0, unk6e8, unk6f0, unk6f8;
    unsigned __int64 unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    unsigned __int64 unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    unsigned __int64 unk780, unk788, unk790, unk798, unk7a0, unk7a8, unk7b0, unk7b8;
    unsigned __int64 unk7c0, unk7c8, unk7d0, unk7d8, unk7e0, unk7e8, unk7f0, unk7f8;
    unsigned __int64 unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    unsigned __int64 unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    unsigned __int64 unk880;
    unsigned char section;
};

extern "C" LockBlock* Scaleform_HeapPT_GlobalRoot;

// The heap lock, by address.
struct LockRef {
    void* pLock;
};

namespace Scaleform {
namespace Heap {
struct HeapSegment {
    unsigned __int64 unk00, unk08, unk10, unk18, unk20, unk28;
    unsigned __int64 Size;
    void* pFirst;
};
}

namespace HeapPT {

struct TinyBlock {
    TinyBlock* pNext;
    TinyBlock* pPrev;
    Heap::HeapSegment* pSegment;
};

struct TinyList {
    TinyBlock* pFirst;
    unsigned __int64 reserved;
};

class AllocEngine {
    unsigned __int64 unk00, unk08, unk10;
    unsigned __int64 MinAlignShift;
    unsigned __int64 unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    unsigned __int64 unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    unsigned __int64 unka0, unka8, unkb0, unkb8, unkc0, unkc8, unkd0, unkd8;
    unsigned __int64 unke0, unke8, unkf0, unkf8, unk100, unk108, unk110, unk118;
    unsigned __int64 unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158;
    unsigned __int64 unk160, unk168, unk170, unk178, unk180, unk188, unk190, unk198;
    unsigned __int64 unk1a0, unk1a8, unk1b0, unk1b8, unk1c0, unk1c8, unk1d0, unk1d8;
    unsigned __int64 unk1e0, unk1e8, unk1f0, unk1f8, unk200, unk208, unk210, unk218;
    unsigned __int64 unk220, unk228, unk230, unk238, unk240, unk248, unk250, unk258;
    unsigned __int64 unk260, unk268, unk270, unk278, unk280, unk288, unk290, unk298;
    unsigned __int64 unk2a0, unk2a8, unk2b0, unk2b8, unk2c0, unk2c8, unk2d0, unk2d8;
    unsigned __int64 unk2e0, unk2e8, unk2f0, unk2f8, unk300, unk308, unk310, unk318;
    unsigned __int64 unk320, unk328, unk330, unk338, unk340, unk348, unk350, unk358;
    unsigned __int64 unk360, unk368, unk370, unk378, unk380, unk388, unk390, unk398;
    unsigned __int64 unk3a0, unk3a8, unk3b0, unk3b8, unk3c0, unk3c8, unk3d0, unk3d8;
    unsigned __int64 unk3e0, unk3e8, unk3f0, unk3f8, unk400, unk408, unk410, unk418;
    unsigned __int64 unk420, unk428, unk430, unk438, unk440, unk448, unk450, unk458;
    unsigned __int64 unk460, unk468, unk470, unk478, unk480, unk488, unk490, unk498;
    unsigned __int64 unk4a0, unk4a8, unk4b0, unk4b8, unk4c0, unk4c8, unk4d0, unk4d8;
    unsigned __int64 unk4e0, unk4e8, unk4f0, unk4f8, unk500, unk508, unk510, unk518;
    unsigned __int64 unk520, unk528, unk530, unk538, unk540, unk548, unk550, unk558;
    unsigned __int64 unk560, unk568, unk570, unk578, unk580, unk588, unk590, unk598;
    unsigned __int64 unk5a0, unk5a8, unk5b0, unk5b8, unk5c0, unk5c8, unk5d0, unk5d8;
    unsigned __int64 unk5e0, unk5e8, unk5f0, unk5f8, unk600, unk608, unk610, unk618;
    unsigned __int64 unk620, unk628, unk630, unk638, unk640, unk648, unk650, unk658;
    unsigned __int64 unk660;
    TinyList TinyBlocks[8];
    unsigned __int64 unk6e8, unk6f0, unk6f8, unk700, unk708, unk710, unk718;
    unsigned __int64 TinyFreeSpace;
    unsigned __int64 unk728, unk730, unk738, unk740, unk748;

    Heap::HeapSegment* allocSegment(unsigned int sizeIdx, unsigned __int64 bytes,
                                    unsigned __int64 alignment, unsigned __int64 flags,
                                    bool* pLimHandlerOK);
    void* allocSegmentTiny(unsigned int sizeIdx);
};

// src: PC_PDB_2019 0x1422f5e40
void* AllocEngine::allocSegmentTiny(unsigned int sizeIdx)
{
    bool limHandlerOK;
    LockRef lock = { &Scaleform_HeapPT_GlobalRoot->section };
    EnterCriticalSection(lock.pLock);

    unsigned int blockSize = (sizeIdx + 1) << MinAlignShift;
    unsigned __int64 bytes = (unsigned __int64)blockSize * 4;
    unsigned __int64 allocSize = bytes > 0x1000 ? bytes : 0x1000;
    allocSize = (allocSize + 0xFFF) & ~0xFFFull;

    Heap::HeapSegment* pSeg = allocSegment(sizeIdx, allocSize, 0x1000, 0, &limHandlerOK);
    void* pResult;
    if (pSeg) {
        unsigned __int64 count = pSeg->Size / blockSize;
        TinyBlock* pBlock = (TinyBlock*)pSeg->pFirst;
        TinyList* pList = &TinyBlocks[sizeIdx];
        if (count) {
            do {
                pBlock->pSegment = pSeg;
                pBlock->pNext = pList->pFirst;
                pBlock->pPrev = (TinyBlock*)pList;
                pList->pFirst->pPrev = pBlock;
                pList->pFirst = pBlock;
                pBlock = (TinyBlock*)((unsigned char*)pBlock + blockSize);
            } while (--count);
        }
        TinyFreeSpace += pSeg->Size;
        pResult = pSeg->pFirst;
    } else pResult = 0;
    LeaveCriticalSection(lock.pLock);
    return pResult;
}

} }
}   // namespace ns_Scaleform_HeapPT_AllocEngine_allocSegmentTiny

// @f4 0x1422f5f50  Scaleform/kernel/heappt/HeapPT_AllocEngine.cpp:408
namespace ns_Scaleform_HeapPT_AllocEngine_allocSysDirect {
namespace Scaleform {
namespace HeapPT {
class AllocEngine;
}
}
namespace Scaleform {
namespace HeapPT {
class AllocEngine {
private:
    void * allocSysDirect(unsigned __int64 dataSize, unsigned __int64 alignSize);
};
}
}

extern int64_t Scaleform_HeapPT_GlobalRoot;
uint8_t * Scaleform_HeapPT_AllocEngine_allocSegment(uint8_t *, uint32_t, uint64_t, uint64_t, uint64_t, bool *);
uint8_t * Scaleform_HeapPT_AllocEngine_allocSegmentNoGranulator(uint8_t *, uint64_t, uint64_t, bool *);
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(uint8_t *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(uint8_t *);

// src: PC_PDB_2019 0x1422f5f50
void * Scaleform::HeapPT::AllocEngine::allocSysDirect(unsigned __int64 dataSize, unsigned __int64 alignSize)
{
    uint8_t *self = (uint8_t *)this;
    uint64_t v1;
    int64_t v2;
    uint8_t *v3;
    bool limHandlerOK [8];

    limHandlerOK[0] = false;
    if ((*(uint64_t *)(self + 0x710) != 0) && (dataSize >= *(uint64_t *)(self + 0x710))) {
        do {
            v3 = Scaleform_HeapPT_AllocEngine_allocSegmentNoGranulator(self,dataSize,alignSize,limHandlerOK);
            if (v3 != (uint8_t *)0x0) {
                *(int64_t *)(self + 0x728) = *(int64_t *)(self + 0x728) + *(int64_t *)(v3 + 0x30);
                return (void *)(*(uint8_t **)(v3 + 0x38));
            }
        } while (limHandlerOK[0] != false);
    }
    v1 = *(uint64_t *)(self + 0x6f0);
    limHandlerOK[0] = false;
    do {
        v2 = Scaleform_HeapPT_GlobalRoot;
        EnterCriticalSection((uint8_t *)(Scaleform_HeapPT_GlobalRoot + 0x888));
        v3 = Scaleform_HeapPT_AllocEngine_allocSegment(self,9,(((v1 - 1) + ((alignSize - 1) + dataSize & ~(alignSize - 1))) / v1) * v1,alignSize,0,limHandlerOK);
        LeaveCriticalSection((uint8_t *)(v2 + 0x888));
        if (v3 != (uint8_t *)0x0) {
            *(int64_t *)(self + 0x728) = *(int64_t *)(self + 0x728) + *(int64_t *)(v3 + 0x30);
            return (void *)(*(uint8_t **)(v3 + 0x38));
        }
    } while (limHandlerOK[0] != false);
    return (void *)((uint8_t *)0x0);
}
}   // namespace ns_Scaleform_HeapPT_AllocEngine_allocSysDirect

// @f4 0x1422f6090  Scaleform/kernel/heappt/HeapPT_AllocEngine.cpp:608
namespace ns_Scaleform_HeapPT_AllocEngine_allocTiny {
namespace Scaleform {
namespace Heap {
struct HeapSegment
{
    char pad00[0x20];
    uint64_t UseCount;      // 0x20
};
}

namespace HeapPT {

struct TinyBlock
{
    TinyBlock* pPrev;               // 0x00
    TinyBlock* pNext;               // 0x08
    Heap::HeapSegment* pSegment;    // 0x10
};

struct TinyList
{
    TinyBlock* pPrev;
    TinyBlock* pNext;

    TinyBlock* GetFirst() const { return pNext; }
    bool IsNull(const TinyBlock* p) const { return p == (const TinyBlock*)this; }
};

class AllocEngine
{
private:
    void* allocTiny(unsigned int sizeIdx);
    void* allocSegmentTiny(unsigned int sizeIdx);

    char pad00[0x18];
    uint64_t MinAlignShift;             // 0x18
    char pad20[0x668 - 0x20];
    TinyList TinyBlocks[8];           // 0x668
    char pad6e8[0x720 - 0x6e8];
    uint64_t TinyFreeSpace;             // 0x720
};

// src: PC_PDB_2019 0x1422f6090
void* AllocEngine::allocTiny(unsigned int sizeIdx)
{
    TinyBlock* block = TinyBlocks[sizeIdx].GetFirst();
    if (TinyBlocks[sizeIdx].IsNull(block))
    {
        block = (TinyBlock*)allocSegmentTiny(sizeIdx);
        if (!block)
            return 0;
    }
    block->pPrev->pNext = block->pNext;
    block->pNext->pPrev = block->pPrev;
    block->pSegment->UseCount++;
    TinyFreeSpace -= (sizeIdx + 1) << MinAlignShift;
    return block;
}

}
}
}   // namespace ns_Scaleform_HeapPT_AllocEngine_allocTiny

// @f4 0x1422f6120  Scaleform/kernel/heappt/HeapPT_AllocEngine.cpp:447
namespace ns_Scaleform_HeapPT_AllocEngine_calcDynaSize {
namespace Scaleform {
namespace Alg {
unsigned char UpperBit(unsigned __int64 value);
}

namespace HeapPT {

// src: PC_PDB_2019 0x1422f6120
class AllocEngine {
    char pad0[0x28];
    unsigned __int64 Shift;
    char pad1[0x620];
    unsigned __int64 Base;
    char pad2[0x91];
    bool AllowDynaSize;
    char pad3[0x0e];
    unsigned __int64 Granularity;
    char pad4[0x18];
    unsigned __int64 Footprint;
    unsigned __int64 TinyFreeSpace;
    char pad5[0x30];

    unsigned __int64 calcDynaSize() const;
};

unsigned __int64 AllocEngine::calcDynaSize() const
{
    if (AllowDynaSize) {
        unsigned __int64 base = Base;
        unsigned __int64 footprint = Footprint;
        unsigned __int64 granularity = Granularity;
        unsigned __int64 shift = Shift;

        unsigned __int64 units = (footprint - (base << shift) - TinyFreeSpace + 16) >> 4;
        unsigned __int64 dyna = (granularity - 1) + units;
        dyna = (dyna / granularity) * granularity;

        unsigned char topBit = Scaleform::Alg::UpperBit(dyna);
        unsigned __int64 result = 1ULL << topBit;
        if (result < granularity)
            result = granularity;
        if (result > granularity * 4)
            result = granularity * 4;
        return result;
    }
    return Granularity;
}

} // namespace HeapPT
} // namespace Scaleform
}   // namespace ns_Scaleform_HeapPT_AllocEngine_calcDynaSize

// @f4 0x1422f61d0  Scaleform/kernel/heappt/HeapPT_AllocEngine.cpp:341
namespace ns_Scaleform_HeapPT_AllocEngine_freeSegment {
namespace Scaleform {

class MemoryHeapPT;

class SysAllocPaged
{
public:
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Slot4();
    virtual bool Free(void* ptr, uint64_t size, uint64_t align);                // 0x28
    virtual void Slot6(); virtual void Slot7();
    virtual bool FreePartial(void* ptr, uint64_t size, uint64_t align);   // 0x40
};

namespace Heap {

struct HeapSegment
{
    HeapSegment* pPrev;                 // 0x00
    HeapSegment* pNext;                 // 0x08
    uint64_t SelfSize;                  // 0x10
    uint32_t SegType;                   // 0x18
    uint32_t Alignment;                 // 0x1c
    uint64_t UseCount;                  // 0x20
    MemoryHeapPT* pHeap;                // 0x28
    uint64_t DataSize;                  // 0x30
    uint8_t* pData;                     // 0x38
};

}

namespace HeapPT {

class PageTable
{
public:
    void UnmapRange(void* addr, uint64_t size);
};

class Bookkeeper
{
public:
    void Free(void* ptr, uint64_t size);
};

class LimitHandler
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void OnFree(MemoryHeapPT* heap, uint64_t size);                     // 0x10
};

}}

extern Scaleform::HeapPT::PageTable* Scaleform_HeapPT_GlobalPageTable;

namespace Scaleform { namespace HeapPT {

class AllocEngine
{
public:
    void freeSegment(Heap::HeapSegment* seg);

    MemoryHeapPT* pHeap;                // 0x00
    SysAllocPaged* pSysAlloc;           // 0x08
    Bookkeeper* pBookkeeper;            // 0x10
    char pad18[0x718 - 0x18];
    uint64_t Footprint;                 // 0x718
    char pad720[0x748 - 0x720];
    LimitHandler* pLimHandler;          // 0x748
};

// src: PC_PDB_2019 0x1422f61d0
void AllocEngine::freeSegment(Heap::HeapSegment* seg)
{
    uint64_t dataSize = seg->DataSize;
    if (pLimHandler)
        pLimHandler->OnFree(pHeap, dataSize);
    Footprint -= dataSize;
    Scaleform_HeapPT_GlobalPageTable->UnmapRange(seg->pData, dataSize);
    uint64_t alignment = (uint64_t)1 << seg->Alignment;
    if (seg->UseCount & 0x80000000)
    {
        Footprint -= seg->UseCount & 0x7FFFFFFF;
        pSysAlloc->FreePartial(seg->pData - (seg->UseCount & 0x7FFFFFFF), (seg->UseCount & 0x7FFFFFFF) + dataSize, alignment);
    }
    else
    {
        pSysAlloc->Free(seg->pData, dataSize, alignment > 0x1000 ? alignment : 0x1000);
    }
    seg->pPrev->pNext = seg->pNext;
    seg->pNext->pPrev = seg->pPrev;
    pBookkeeper->Free(seg, seg->SelfSize);
}

}}
}   // namespace ns_Scaleform_HeapPT_AllocEngine_freeSegment

// @f4 0x1422f62c0  Scaleform/kernel/heappt/HeapPT_AllocEngine.cpp:379
namespace ns_Scaleform_HeapPT_AllocEngine_freeSegmentBitSet {
// src: PC_PDB_2019 0x1422f62c0
// Scaleform::HeapPT::AllocEngine::freeSegmentBitSet (Scaleform/Kernel/HeapPT/HeapPT_AllocEngine.cpp): under the global
// heap lock, releases the cached empty bit-set segment, then either caches the freed segment or releases it to the
// system when the footprint stays above the reserve.

struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* criticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* criticalSection);

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    // src: Scaleform (LockSafe: a critical section with a scoped locker)
    class LockSafe
    {
    public:
        class Locker
        {
        public:
            Locker(LockSafe* lock) : pLock(lock) { EnterCriticalSection((_RTL_CRITICAL_SECTION*)&pLock->cs); }
            ~Locker() { LeaveCriticalSection((_RTL_CRITICAL_SECTION*)&pLock->cs); }

            LockSafe* pLock;
        };

        char cs[0x28];   // 00 CRITICAL_SECTION
    };

    class MemoryHeapPT;
    class SysAllocPaged;

    namespace Heap
    {
        // src: PC_PDB_2019 (HeapSegment, 64 bytes)
        struct HeapSegment
        {
            HeapSegment*  pPrev;      // 00
            HeapSegment*  pNext;      // 08
            UPInt         SelfSize;   // 10
            unsigned long SegType;    // 18
            unsigned long Alignment;  // 1C
            UPInt         UseCount;   // 20
            MemoryHeapPT* pHeap;      // 28
            UPInt         DataSize;   // 30
            unsigned char* pData;     // 38
        };
    }

    namespace HeapPT
    {
        // src: PC_PDB_2019 (HeapRoot, reduced)
        class HeapRoot
        {
        public:
            LockSafe* GetLock() { return &RootLock; }

            char unk000[0x888];
            LockSafe RootLock;   // 888
        };

        struct BinLNode;

        // src: Scaleform (ListBin: the mask of non-empty lists and their roots)
        struct ListBin
        {
            UPInt     Mask;        // 00
            BinLNode* Roots[64];   // 08
        };

        // src: Scaleform (FreeBin)
        class FreeBin
        {
        public:
            UPInt GetTotalFreeSpace(UPInt shift) const { return FreeBlocks << shift; }

            ListBin ListBin1;     // 000
            ListBin ListBin2;     // 208
            ListBin ListBin3;     // 410
            UPInt   FreeBlocks;   // 618
        };

        // src: PC_PDB_2019 (AllocBitSet2)
        class AllocBitSet2
        {
        public:
            void ReleaseSegment(Heap::HeapSegment* seg);

            UPInt GetTotalFreeSpace() const { return Bin.GetTotalFreeSpace(MinAlignShift); }

            UPInt   MinAlignShift;   // 00
            UPInt   MinAlignMask;    // 08
            FreeBin Bin;             // 10
        };

        class Bookkeeper;

        // src: PC_PDB_2019 (AllocEngine, reduced)
        class AllocEngine
        {
        private:
            void freeSegment(Heap::HeapSegment* seg);
            void freeSegmentBitSet(Heap::HeapSegment* seg) throw();

            MemoryHeapPT*  pHeap;               // 000
            SysAllocPaged* pSysAlloc;           // 008
            Bookkeeper*    pBookkeeper;         // 010
            UPInt          MinAlignShift;       // 018
            UPInt          MinAlignMask;        // 020
            AllocBitSet2   Allocator;           // 028
            Heap::HeapSegment* SegmentList[2];  // 658
            char           TinyBlocks[0x80];    // 668
            bool           AllowTinyBlocks;     // 6E8
            bool           AllowDynaSize;       // 6E9
            bool           Valid;               // 6EA
            bool           HasRealloc;          // 6EB
            UPInt          SysGranularity;      // 6F0
            UPInt          Granularity;         // 6F8
            UPInt          Reserve;             // 700
            UPInt          Threshold;           // 708
            UPInt          SysDirectThreshold;  // 710
            UPInt          Footprint;           // 718
            UPInt          TinyFreeSpace;       // 720
            UPInt          SysDirectSpace;      // 728
            Heap::HeapSegment* pCachedBSeg;     // 730
            Heap::HeapSegment* pCachedTSeg;     // 738
        };
    }
}

extern Scaleform::HeapPT::HeapRoot* Scaleform_HeapPT_GlobalRoot;   // Scaleform::HeapPT::GlobalRoot

namespace Scaleform { namespace HeapPT {

void AllocEngine::freeSegmentBitSet(Heap::HeapSegment* seg) throw()
{
    LockSafe::Locker lock(Scaleform_HeapPT_GlobalRoot->GetLock());

    if (pCachedBSeg && pCachedBSeg != seg && pCachedBSeg->UseCount == 0)
    {
        Allocator.ReleaseSegment(pCachedBSeg);
        freeSegment(pCachedBSeg);
    }
    pCachedBSeg = 0;

    // Space in use by bit-set blocks (everything that is neither free nor tiny).
    UPInt bitSetUsed = Footprint - Allocator.GetTotalFreeSpace() - TinyFreeSpace;
    if (bitSetUsed && seg->DataSize <= Granularity * 4)
    {
        pCachedBSeg = seg;
    }
    else if (Footprint >= Reserve + seg->DataSize)
    {
        Allocator.ReleaseSegment(seg);
        freeSegment(seg);
    }
}

}}
}   // namespace ns_Scaleform_HeapPT_AllocEngine_freeSegmentBitSet

// @f4 0x1422f63b0  Scaleform/kernel/heappt/HeapPT_AllocEngine.cpp:371
extern uint64_t Scaleform_HeapPT_GlobalRoot;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern void Scaleform_HeapPT_AllocEngine_freeSegment(uint64_t, uint64_t);

void Scaleform_HeapPT_AllocEngine_freeSegmentLocked(uint64_t self,uint64_t seg)
{
  int64_t value1;

  value1 = Scaleform_HeapPT_GlobalRoot;
  EnterCriticalSection((void *)(Scaleform_HeapPT_GlobalRoot + 0x888));
  Scaleform_HeapPT_AllocEngine_freeSegment((uint64_t)(self), (uint64_t)(seg));
                     LeaveCriticalSection((void *)(value1 + 0x888));
  return;
}

// @f4 0x1422f6520  Scaleform/kernel/heappt/HeapPT_AllocEngine.cpp:642
void* Scaleform_HeapPT_AllocEngine_Alloc(void* allocator, size_t count, size_t flags);
void Scaleform_HeapPT_AllocEngine_Free(void* allocator, void* destination, const void* source);

void* Scaleform_HeapPT_AllocEngine_reallocGeneral(void* allocator, void* destination, const void* source, size_t sourceSize, size_t capacity, size_t index)
{
    void* result = Scaleform_HeapPT_AllocEngine_Alloc(allocator, capacity, (size_t)1 << index);
    if (result != 0)
    {
        size_t copySize = sourceSize < capacity ? sourceSize : capacity;
        memcpy(result, source, copySize);
        Scaleform_HeapPT_AllocEngine_Free(allocator, destination, source);
    }
    return result;
}

// @f4 0x1422f6820  Scaleform/kernel/heappt/HeapPT_AllocEngine.cpp:567
namespace ns_Scaleform_HeapPT_AllocEngine_releaseSegmentTiny {
namespace Scaleform {

typedef uint64_t UPInt;

template <class T>
struct ListNode {
    T* pPrev;
    T* pNext;

    void RemoveNode() {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
    }
};

// List head: a sentinel node (member name is a guess).
template <class T, class B>
class List {
    ListNode<B> Root;
};

class MemoryHeap {
public:
    struct LimitHandler {
        virtual ~LimitHandler() {}
        virtual bool OnExceedLimit(MemoryHeap* heap, UPInt overLimit) = 0;
        virtual void OnFreeSegment(MemoryHeap* heap, UPInt freeingSize) = 0;
    };
};

class MemoryHeapPT : public MemoryHeap {
};

class SysAllocPaged {
public:
    struct Info;

    virtual ~SysAllocPaged() {}
    virtual bool initHeapEngine(const void* heapDesc);
    virtual bool shutdownHeapEngine();
    virtual void GetInfo(Info* i) const = 0;
    virtual void* Alloc(UPInt size, UPInt align) = 0;
    virtual bool Free(void* ptr, UPInt size, UPInt align) = 0;
    virtual bool ReallocInPlace(void* oldPtr, UPInt oldSize, UPInt newSize, UPInt align);
    virtual void* AllocSysDirect(UPInt size, UPInt alignment, UPInt* actualSize, UPInt* actualAlign);
    virtual bool FreeSysDirect(void* ptr, UPInt size, UPInt alignment);
};

namespace Heap {

struct HeapSegment : public ListNode<HeapSegment> {
    UPInt SelfSize;
    unsigned long SegType;
    unsigned long Alignment;
    UPInt UseCount;
    MemoryHeapPT* pHeap;
    UPInt DataSize;
    unsigned char* pData;
};

}

namespace HeapPT {

class PageTable {
public:
    void UnmapRange(void* start, UPInt size);
};

class Bookkeeper {
public:
    void Free(void* mem, UPInt size);
};

// Layout read from the FreeBin and AllocBitSet2 constructors; member names are reasoned.
class FreeBin {
    UPInt uiBinMask1;
    unsigned char* apBinRoots1[64];
    UPInt uiBinMask2;
    unsigned char* apBinRoots2[64];
    UPInt uiBinMask3;
    unsigned char* apBinRoots3[64];
    UPInt uiFreeBlockCount;
};

class AllocBitSet2 {
    UPInt uiAlignShift;
    UPInt uiAlignMask;
    FreeBin Bin;
};

class AllocEngine {
public:
    // Free tiny block linked in a TinyBlocks list.
    struct TinyBlock : public ListNode<TinyBlock> {
    };

private:
    void releaseSegmentTiny(Heap::HeapSegment* seg);

    MemoryHeapPT* pHeap;
    SysAllocPaged* pSysAlloc;
    Bookkeeper* pBookkeeper;
    UPInt uiAlignShift;
    UPInt uiAlignMask;
    AllocBitSet2 Allocator;
    List<Heap::HeapSegment, Heap::HeapSegment> SegmentList;
    List<TinyBlock, TinyBlock> TinyBlocks[8];
    bool AllowTinyBlocks;
    bool AllowDynaSize;
    bool Valid;
    bool HasRealloc;
    UPInt SysGranularity;
    UPInt Granularity;
    UPInt Reserve;
    UPInt Threshold;
    UPInt SysDirectThreshold;
    UPInt Footprint;
    UPInt TinyFreeSpace;
    UPInt SysDirectSpace;
    Heap::HeapSegment* pCachedBSeg;
    Heap::HeapSegment* pCachedTSeg;
    UPInt Limit;
    void* pLimHandler;
};

}
}

// global Scaleform page table pointer (symbol not bound in the map)
extern Scaleform::HeapPT::PageTable* Scaleform_HeapPT_GlobalPageTable;

// src: PC_PDB_2019 0x1422f6820
void Scaleform::HeapPT::AllocEngine::releaseSegmentTiny(Heap::HeapSegment* seg)
{
    UPInt blockSize = (UPInt)((seg->SegType + 1) << uiAlignShift);
    UPInt numBlocks = seg->DataSize / blockSize;
    unsigned char* block = seg->pData;
    for (UPInt i = 0; i < numBlocks; ++i)
    {
        ((TinyBlock*)block)->RemoveNode();
        block += blockSize;
    }

    TinyFreeSpace -= seg->DataSize;
    UPInt dataSize = seg->DataSize;
    if (pLimHandler)
        ((MemoryHeap::LimitHandler*)pLimHandler)->OnFreeSegment(pHeap, dataSize);
    Footprint -= dataSize;
    Scaleform_HeapPT_GlobalPageTable->UnmapRange(seg->pData, dataSize);

    UPInt alignment = (UPInt)1 << seg->Alignment;
    if (seg->UseCount & 0x80000000)
    {
        Footprint -= seg->UseCount & 0x7FFFFFFF;
        pSysAlloc->FreeSysDirect(seg->pData - (seg->UseCount & 0x7FFFFFFF), dataSize + (seg->UseCount & 0x7FFFFFFF), alignment);
    }
    else
    {
        pSysAlloc->Free(seg->pData, dataSize, alignment > 0x1000 ? alignment : 0x1000);
    }

    seg->RemoveNode();
    pBookkeeper->Free(seg, seg->SelfSize);
}
}   // namespace ns_Scaleform_HeapPT_AllocEngine_releaseSegmentTiny
