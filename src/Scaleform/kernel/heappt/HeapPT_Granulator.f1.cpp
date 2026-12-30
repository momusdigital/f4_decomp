// Functions of Scaleform/kernel/heappt/HeapPT_Granulator in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14241d5c0  Scaleform/kernel/heappt/HeapPT_Granulator.cpp:43
namespace ns_Scaleform_HeapPT_Granulator_ctor {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapPT/HeapPT_Granulator.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14241d5c0
extern "C" void* memset(void* dst, int value, size_t count);
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned long       UInt32;
}
namespace Scaleform {
class SysAllocBase
{
protected:
    virtual ~SysAllocBase() ;
    virtual bool initHeapEngine(const void* heapDesc) ;
    virtual bool shutdownHeapEngine() ;
};
class SysAllocPaged : public SysAllocBase
{
public:
    struct Info
    {
        UPInt   MinAlign;
        UPInt   MaxAlign;
        UPInt   Granularity;
        UPInt   SysDirectThreshold;
        UPInt   MaxHeapGranularity;
        bool    HasRealloc;
    };
    virtual void    GetInfo(Info* i) const = 0;
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
template<class T, class B = T> class List
{
public:
    typedef T ValueType;
    List()
    {
        Root.pNext = Root.pPrev = (ValueType*)&Root;
    }
private:
    ListNode<B> Root;
};
template<class T, class Accessor> class List2
{
public:
    typedef T ValueType;
    inline static void SetPrev(ValueType* self, ValueType* what)  { Accessor::SetPrev(self, what);  }
    inline static void SetNext(ValueType* self, ValueType* what)  { Accessor::SetNext(self, what);  }
    List2()
    {
        SetPrev(&Root, &Root);
        SetNext(&Root, &Root);
    }
private:
    ValueType Root;
};
}
namespace Scaleform {
template<class T, class Accessor> class RadixTree
{
public:
    RadixTree() : Root(0) {}
    T*  Root;
};
}
namespace Scaleform {
namespace Heap {
typedef UInt32 UPIntHalf;
enum HeapConstants
{
    Heap_AllowTinyBlocks           = 0x10,
    Heap_AllowDynaSize             = 0x20,
    Heap_StarterGranularity        = 32*1024,
    Heap_StarterHeaderPageSize     = 8*1024,
    Heap_GranulatorHeaderPageSize  = 8*1024,
    Heap_BookkeeperGranularity     = 32*1024,
    Heap_Lv1_PageShift     = 12,
    Heap_Lv2_PageShift     = 20,
    Heap_Lv3_PageShift     = 28,
    Heap_Lv4_PageShift     = 40,
    Heap_Lv5_PageShift     = 52,
    Heap_Lv6_PageShift     = 64,
    Heap_Lv1_TableSize     = 1 << (Heap_Lv2_PageShift - Heap_Lv1_PageShift),
    Heap_Lv2_TableSize     = 1 << (Heap_Lv3_PageShift - Heap_Lv2_PageShift),
    Heap_Lv3_TableSize     = 1 << (Heap_Lv4_PageShift - Heap_Lv3_PageShift),
    Heap_Lv4_TableSize     = 1 << (Heap_Lv5_PageShift - Heap_Lv4_PageShift),
    Heap_Lv5_TableSize     = 1 << (Heap_Lv6_PageShift - Heap_Lv5_PageShift),
    Heap_Root_TableSize    = Heap_Lv5_TableSize,
    Heap_Root_PageShift    = Heap_Lv5_PageShift,
    Heap_PageShift         = Heap_Lv1_PageShift,
    Heap_PageSize          = 1 << Heap_PageShift,
    Heap_PageMask          =      Heap_PageSize-1,
    Heap_SegmentTiny1      = 0,
    Heap_SegmentTiny2      = 1,
    Heap_SegmentTiny3      = 2,
    Heap_SegmentTiny4      = 3,
    Heap_SegmentTiny5      = 4,
    Heap_SegmentTiny6      = 5,
    Heap_SegmentTiny7      = 6,
    Heap_SegmentTiny8      = 7,
    Heap_SegmentBookkeeper = 8,
    Heap_SegmentSystem     = 9,
    Heap_SegmentBitSet     = 10,
    Heap_SegmentUndefined  = 16,
    Heap_MinShift          = 5,
    Heap_MinSize           = 1 << Heap_MinShift,
    Heap_MinMask           =      Heap_MinSize-1,
    Heap_TinyBinSize      = 8,
    Heap_DummyValue
};
}}
namespace Scaleform {
namespace HeapPT {
using namespace Heap;
struct HdrPage;
struct TreeSeg
{
    TreeSeg*    AddrParent;
    TreeSeg*    AddrChild[2];
    HdrPage*    Headers;
    UByte*      Buffer;
    UPInt       Size;
    UPInt       UseCount;
    UPIntHalf   AlignShift;
};
class AllocLite
{
public:
    AllocLite(UPInt minSize);
};
}}
namespace Scaleform { namespace HeapPT {
struct HdrPage : ListNode<HdrPage>
{
    UPInt   UseCount;
    UPInt   Filler[5];
};
class Granulator
{
    typedef TreeSeg Segment;
public:
    struct SegListAccessor
    {
        static void  SetPrev(Segment* self, Segment* what) { self->AddrChild[0] = what; }
        static void  SetNext(Segment* self, Segment* what) { self->AddrChild[1] = what; }
    };
    struct SegTreeAccessor
    {
    };
    typedef List<HdrPage>                           HdrListType;
    typedef List2<Segment, SegListAccessor>         SegListType;
    typedef RadixTree<Segment, SegTreeAccessor>     SegTreeType;
public:
    Granulator(SysAllocPaged* sysAlloc,
               UPInt minSize     = 256,
               UPInt granularity = 64*1024,
               UPInt hdrPageSize = Heap_PageSize);
private:
    SysAllocPaged*      pSysAlloc;
    UPInt               Granularity;
    UPInt               HdrPageSize;
    UPInt               HdrCapacity;
    UPInt               MinAlign;
    UPInt               MaxAlign;
    bool                HasRealloc;
    HdrListType         HdrList;
    SegListType         FreeSeg;
    SegTreeType         UsedSeg;
    UPInt               Footprint;
    AllocLite           Allocator;
};
}}
namespace Scaleform { namespace HeapPT {
Granulator::Granulator(SysAllocPaged* sysAlloc,
                       UPInt minSize,
                       UPInt granularity,
                       UPInt hdrPageSize) :
    pSysAlloc(sysAlloc),
    Granularity(granularity),
    HdrPageSize(hdrPageSize),
    HdrCapacity((hdrPageSize - sizeof(HdrPage)) / sizeof(Segment)),
    MinAlign(0),
    MaxAlign(0),
    HasRealloc(false),
    HdrList(),
    FreeSeg(),
    UsedSeg(),
    Footprint(0),
    Allocator(minSize)
{
    SysAllocPaged::Info i;
    memset(&i, 0, sizeof(SysAllocPaged::Info));
    pSysAlloc->GetInfo(&i);
    if (i.Granularity < Heap_PageSize)
        i.Granularity = Heap_PageSize;
    MinAlign = i.MinAlign;
    MaxAlign = i.MaxAlign;
    if (MinAlign == 0)
        MinAlign = 1;
    if (MaxAlign == 0)
        MaxAlign = UPInt(1) << (8*sizeof(UPInt)-1);
    HasRealloc = i.HasRealloc;
    Granularity = (Granularity + i.Granularity-1) / i.Granularity * i.Granularity;
}
}}
}   // namespace ns_Scaleform_HeapPT_Granulator_ctor
