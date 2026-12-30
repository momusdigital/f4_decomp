// Functions of Scaleform/render/text/Text_Highlight in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <new>

// @f4 0x1423e74b0  Scaleform/kernel/sf_alg.h:564
void Scaleform_Alg_LowerBoundSliced_HighlightDesc(void* apThis, int aiA, void* apB, void* apC, void* apD);

void Scaleform_Alg_LowerBound_HighlightDesc(void** apThis, void* apA, void* apB)
{
	Scaleform_Alg_LowerBoundSliced_HighlightDesc(apThis, 0, apThis[1], apA, apB);
}

// @f4 0x1423e74d0  Scaleform/kernel/sf_alg.h:515
extern "C" void* Scaleform_Alg_LowerBoundSliced_HighlightDesc(void* self, int64_t first, int64_t last, int* value, int (*comp)(void*, int));

extern "C" void* Scaleform_Alg_LowerBoundSliced_HighlightDesc(void* self, int64_t first, int64_t last, int* value, int (*comp)(void*, int))
{
    int64_t count = last - first;
    if (count > 0) {
        do {
            int64_t half = count >> 1;
            int64_t mid = half + first;
            void* elem = reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(self)) + (mid << 6);
            if (comp(elem, *value)) {
                first = mid + 1;
                count += -1 - half;
            } else {
                count = half;
            }
        } while (count > 0);
    }
    return reinterpret_cast<void*>(first);
}

// @f4 0x1423e76e0  Scaleform/render/text/Text_Highlight.cpp:100
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields0And8And10And18And20And28And30(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
    *reinterpret_cast<uint32_t*>(fields + 24) = 0;
    *reinterpret_cast<uint64_t*>(fields + 32) = 0;
    *reinterpret_cast<uint64_t*>(fields + 40) = 0;
    *reinterpret_cast<uint16_t*>(fields + 48) = 0;
    return fields;
}

// @f4 0x1423e7700  Scaleform/render/text/Text_Highlight.cpp:516
namespace ns_Scaleform_Render_Text_HighlighterPosIterator_ctor {
// src: PC_PDB_2019 0x1423e7700
extern "C" void Scaleform_Render_Text_HighlighterPosIterator_InitCurDesc(void* self);

struct Reader
{
    volatile void* source;    // 0x00
    volatile void* buffer;    // 0x08
    volatile uint64_t size;   // 0x10
    volatile int64_t position;// 0x18
    volatile void* chunk;     // 0x20
    volatile int64_t chunkEnd;// 0x28
    volatile void* fields[4]; // 0x30..0x47
    volatile uint8_t failed;  // 0x50

    Reader* init(void* s, void* b, uint64_t n);
};

Reader* Reader::init(void* pmanager, void* startPos, uint64_t len)
{
    source = pmanager;
    buffer = startPos;
    size = len;
    position = -1;
    chunkEnd = -1;
    chunk = 0;
    fields[0] = 0;
    fields[1] = 0;
    fields[2] = 0;
    fields[3] = 0;
    failed = 0;
    Scaleform_Render_Text_HighlighterPosIterator_InitCurDesc(this);
    return this;
}
}   // namespace ns_Scaleform_Render_Text_HighlighterPosIterator_ctor

// @f4 0x1423e7750  Scaleform/render/text/Text_Highlight.cpp:436
namespace ns_Scaleform_Render_Text_HighlighterRangeIterator_ctor {
namespace Scaleform
{
namespace Render
{
namespace Text
{
class Highlighter
{
public:
    unsigned char m_pad_0000[56];
};

class HighlightDesc
{
public:
    HighlightDesc();

    unsigned __int64 StartPos;                              // +0x00
    unsigned __int64 EndPos;                                // +0x08
    unsigned __int64 StyleId;                               // +0x10
    unsigned __int64 Length;                                // +0x18
    unsigned __int64 RangeStart;                            // +0x20
    unsigned __int64 RangeEnd;                              // +0x28
    unsigned __int64 Overlap;                               // +0x30
    bool Valid;                                             // +0x38
    unsigned char m_pad_0039[7];                            // +0x39
};

class HighlighterRangeIterator
{
public:
    HighlighterRangeIterator(Highlighter const* pmanager, unsigned __int64 startPos, unsigned int flags);

private:
    void InitCurDesc();

public:
    Highlighter const* pManager;                            // +0x00
    unsigned __int64 CurTextPos;                            // +0x08
    unsigned __int64 CurRangeIndex;                         // +0x10
    HighlightDesc CurDesc;                                  // +0x18
    unsigned int Flags;                                     // +0x58
};
}
}
}

// src: PC_PDB_2019 0x1423e7750
Scaleform::Render::Text::HighlightDesc::HighlightDesc()
    : StartPos(~static_cast<unsigned __int64>(0))
    , EndPos(0)
    , StyleId(~static_cast<unsigned __int64>(0))
    , Length(0)
    , RangeStart(0)
    , RangeEnd(0)
    , Overlap(0)
    , Valid(false)
{
}

Scaleform::Render::Text::HighlighterRangeIterator::HighlighterRangeIterator(Scaleform::Render::Text::Highlighter const* pmanager,
                                                                          unsigned __int64 startPos, unsigned int flags)
    : pManager(pmanager)
    , CurTextPos(startPos)
    , CurRangeIndex(0)
    , CurDesc()
    , Flags(flags)
{
    InitCurDesc();
}
}   // namespace ns_Scaleform_Render_Text_HighlighterRangeIterator_ctor

// @f4 0x1423e78c0  Scaleform/render/text/Text_Highlight.cpp:492
struct Src {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
    uint32_t unk4c;
    uint8_t unk50;
};

struct Dst {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    uint8_t unk38;
};

extern "C" Dst* Scaleform_Render_Text_HighlighterRangeIterator_operator_mul(Src* self, Dst* out)
{
    out->unk00 = self->unk18;
    out->unk08 = self->unk20;
    out->unk10 = self->unk28;
    out->unk18 = self->unk30;
    out->unk20 = self->unk38;
    out->unk28 = self->unk40;
    out->unk2c = self->unk44;
    out->unk30 = self->unk48;
    out->unk34 = self->unk4c;
    out->unk38 = self->unk50;
    return out;
}

// @f4 0x1423e7910  Scaleform/render/text/Text_Highlight.cpp:546
extern "C" {
    extern void Scaleform_Render_Text_HighlighterPosIterator_InitCurDesc(void* rcx);
}

struct Scaleform_Render_Text_HighlighterPosIterator_operator_inc_Object
{
    uint8_t unk00[0x8];
    void* ptr;
    void* end;
};

extern "C" void Scaleform_Render_Text_HighlighterPosIterator_operator_inc(Scaleform_Render_Text_HighlighterPosIterator_operator_inc_Object* self)
{
    void* current = self->ptr;
    if (current < self->end)
    {
        void* next = (void*)((uintptr_t)current + 1);
        self->ptr = next;
        Scaleform_Render_Text_HighlighterPosIterator_InitCurDesc(self);
    }
}

// @f4 0x1423e7930  Scaleform/render/text/Text_Highlight.cpp:497
extern "C" void Scaleform_Render_Text_HighlighterRangeIterator_InitCurDesc(void* obj);

struct TargetStruct
{
    void* vtable;
    uint8_t unk08[0x08];
    void* unk10;
    uint8_t unk18[0x20];
    void* unk38;
};

extern "C" void Scaleform_Render_Text_HighlighterRangeIterator_operator_inc(TargetStruct* self)
{
    void* vtable = self->vtable;
    void** vtable_ptr = (void**)vtable;
    void* val = vtable_ptr[1];

    if (self->unk10 < val)
    {
        if (self->unk38 != nullptr)
        {
            Scaleform_Render_Text_HighlighterRangeIterator_InitCurDesc(self);
        }
    }
}

// @f4 0x1423e7950  Scaleform/render/text/Text_Highlight.cpp:555
extern "C" {
    extern void Scaleform_Render_Text_HighlighterPosIterator_InitCurDesc(void* rcx);
}

struct Scaleform_Render_Text_HighlighterPosIterator_operator_add_assign_Object
{
    uint8_t unk00[0x8];
    void* ptr_a;
    void* ptr_b;
};

extern "C" void Scaleform_Render_Text_HighlighterPosIterator_operator_add_assign(Scaleform_Render_Text_HighlighterPosIterator_operator_add_assign_Object* rcx, uint64_t rdx)
{
    void* rax = rcx->ptr_a;
    if (rax < rcx->ptr_b)
    {
        if (rdx != 0)
        {
            void* new_ptr = (void*)((uintptr_t)rax + rdx);
            rcx->ptr_a = new_ptr;
            Scaleform_Render_Text_HighlighterPosIterator_InitCurDesc(rcx);
        }
    }
}

// @f4 0x1423e7970  Scaleform/render/text/Text_Highlight.cpp:248
namespace ns_Scaleform_Render_Text_Highlighter_Add {
namespace Scaleform { namespace Render { namespace Text {
struct HighlightDesc
{
    unsigned long long StartPos;
    unsigned long long Length;
    long long Offset;
    unsigned long long AdjStartPos;
    unsigned long long GlyphNum;
    unsigned int Id;
    unsigned int Info;
    char unk30[16];
};
class Highlighter
{
public:
    HighlightDesc* Data;
    unsigned long long Size;
    unsigned long long Policy;
    unsigned int LastId;
    unsigned long long CorrectionPos;
    unsigned long long CorrectionLen;
    bool Valid;
    char HasUnderline;
    HighlightDesc* CreateNewHighlighter(HighlightDesc* p);
    void Add(HighlightDesc& merge);
};
// src: PC_PDB_2019 0x1423e7970
void Highlighter::Add(HighlightDesc& merge)
{
    unsigned long long mergeEnd = merge.StartPos + merge.Length;
    bool merged = false;
    unsigned long long n = Size;
    for (unsigned long long i = 0; i < n; ++i)
    {
        HighlightDesc& desc = Data[i];
        unsigned long long descEnd = desc.StartPos + desc.Length;
        if (desc.StartPos <= merge.StartPos && merge.StartPos <= descEnd)
        {
            if (mergeEnd > descEnd)
            {
                merged = true;
                desc.Length += mergeEnd - descEnd;
                desc.GlyphNum = desc.Length;
                Valid = false;
                HasUnderline = 0;
            }
        }
        else if (desc.StartPos > merge.StartPos && desc.StartPos < mergeEnd)
        {
            unsigned long long d = desc.StartPos - merge.StartPos;
            merged = true;
            desc.StartPos -= d;
            desc.AdjStartPos = desc.StartPos;
            desc.Length += d;
            desc.GlyphNum = desc.Length;
            Valid = false;
            HasUnderline = 0;
            if (descEnd <= mergeEnd)
            {
                desc.Length += mergeEnd - descEnd;
                desc.GlyphNum = desc.Length;
            }
        }
    }
    if (!merged)
        CreateNewHighlighter(&merge);
}
}}}
}   // namespace ns_Scaleform_Render_Text_Highlighter_Add

// @f4 0x1423e7c50  Scaleform/render/text/Text_Highlight.cpp:123
namespace ns_Scaleform_Render_Text_Highlighter_CreateHighlighter {
struct HighlightDesc {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t key;
    uint32_t unk2c;
    uint64_t unk30;
    uint64_t unk38;
};

struct Highlighter {
    HighlightDesc* entries;
    int64_t count;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
    uint8_t unk30_hi;
    HighlightDesc* CreateHighlighter(HighlightDesc* item);
};

void* Scaleform_Render_Text_Highlighter_GetHighlighterPtr(Highlighter* container, uint32_t key);
void Scaleform_ArrayBase_InsertAt_HighlightDesc(Highlighter* container, int64_t index, HighlightDesc* item);

HighlightDesc* Highlighter::CreateHighlighter(HighlightDesc* desc)
{
    unk30 = 0x0; unk30_hi = 0x0;
    uint32_t key = desc->key;
    if (!Scaleform_Render_Text_Highlighter_GetHighlighterPtr(this, key))
    {
        int64_t count = this->count;
        int64_t low = 0;
        while (count > 0)
        {
            int64_t half = count >> 1;
            int64_t mid = half + low;
            if ((int32_t)(entries[mid].key - key) < 0)
            {
                low = mid + 1;
                count = count - half - 1;
            }
            else
            {
                count = half;
            }
        }
        Scaleform_ArrayBase_InsertAt_HighlightDesc(this, low, desc);
        return &entries[low];
    }
    return 0;
}
}   // namespace ns_Scaleform_Render_Text_Highlighter_CreateHighlighter

// @f4 0x1423e7d10  Scaleform/render/text/Text_Highlight.cpp:104
namespace ns_Scaleform_Render_Text_Highlighter_CreateNewHighlighter {
// src: PC_PDB_2019 0x1423e7d10
// Scaleform::Render::Text::Highlighter::CreateNewHighlighter

namespace Scaleform
{
namespace Render
{
namespace Text
{
struct HighlightDesc
{
    uint64_t StartPos;
    uint64_t Length;
    uint64_t AdjStartPos;
    uint64_t GlyphNum;
    uint64_t Info0;
    uint32_t Id;          // +0x28
    uint32_t Info1;
    uint64_t Info2;
    uint64_t Info3;
};

struct HighlightArray
{
    HighlightDesc* Data;
    size_t Size;
    size_t Policy;

    size_t GetSize() const { return Size; }
    const HighlightDesc& operator[](size_t index) const { return Data[index]; }
    HighlightDesc& operator[](size_t index) { return Data[index]; }

    void Scaleform_ArrayBase_InsertAt_HighlightDesc(size_t index, const HighlightDesc& val); // ArrayBase::InsertAt
};

inline bool IdLess(const HighlightDesc& desc, unsigned id)
{
    return static_cast<int>(desc.Id - id) < 0;
}

inline size_t LowerBoundSliced(const HighlightArray& arr, size_t start, size_t end, unsigned val)
{
    intptr_t first = static_cast<intptr_t>(start);
    intptr_t len = static_cast<intptr_t>(end - start);
    intptr_t half;
    intptr_t middle;
    while (len > 0)
    {
        half = len >> 1;
        middle = first + half;
        if (IdLess(arr[middle], val))
        {
            first = middle + 1;
            len = len - half - 1;
        }
        else
            len = half;
    }
    return static_cast<size_t>(first);
}

inline size_t LowerBound(const HighlightArray& arr, unsigned val)
{
    return LowerBoundSliced(arr, 0, arr.GetSize(), val);
}

class Highlighter
{
public:
    HighlightArray Highlighters; // +0x00
    unsigned LastId;             // +0x18
    uint32_t CorrectionData;
    uint64_t CursorData;
    uint64_t StateData;
    bool Valid;                  // +0x30
    bool HasUnderline;           // +0x31

    const HighlightDesc* GetHighlighterPtr(unsigned id) const
    {
        size_t i = LowerBound(Highlighters, id);
        if (i < Highlighters.GetSize() && Highlighters[i].Id == id)
            return &Highlighters[i];
        return 0;
    }

    HighlightDesc* CreateNewHighlighter(HighlightDesc* pdesc);
};

HighlightDesc* Highlighter::CreateNewHighlighter(HighlightDesc* pdesc)
{
    Valid = false;
    HasUnderline = false;
    unsigned id;
    do
    {
        id = ++LastId;
    } while (GetHighlighterPtr(id) != 0);
    pdesc->Id = id;
    size_t i = LowerBound(Highlighters, id);
    Highlighters.Scaleform_ArrayBase_InsertAt_HighlightDesc(i, *pdesc);
    return &Highlighters[i];
}
}
}
}
}   // namespace ns_Scaleform_Render_Text_Highlighter_CreateNewHighlighter

// @f4 0x1423e7e20  Scaleform/render/text/Text_Highlight.cpp:168
namespace ns_Scaleform_Render_Text_Highlighter_FreeHighlighter {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_Highlight.cpp line 167 (Highlighter::FreeHighlighter)
// src: IdComparator (Text_Highlight.cpp line 24); Alg::LowerBoundSliced (Kernel/SF_Alg.h); ArrayLH::RemoveAt (Kernel/SF_Array.h line 575)
// src: PC_PDB_2019 0x1423e7e20
typedef unsigned long long UPInt;
typedef long long SPInt;
typedef signed char SInt8;

extern "C" void* memmove(void*, const void*, UPInt);

namespace Scaleform {

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    ArrayDefaultPolicy(const ArrayDefaultPolicy&) : Capacity(0) {}
    UPInt Capacity;
};

template<class T, int SID> struct AllocatorLH
{
};

template<class T, class Alloc, class Policy> class ArrayData
{
public:
    typedef T ValueType;
    void Resize(UPInt newSize);
    void RemoveAt(UPInt index)
    {
        if (Size == 1)
        {
            Resize(0);
        }
        else
        {
            memmove(Data + index, Data + index + 1, (Size - 1 - index) * sizeof(T));
            --Size;
        }
    }
    UPInt GetSize() const { return Size; }
    const T& operator[](UPInt i) const { return Data[i]; }
    T& operator[](UPInt i) { return Data[i]; }

    T*    Data;
    UPInt Size;
    Policy SizePolicy;
};

namespace Render { namespace Text {

struct HighlightDesc
{
    UPInt StartPos;
    UPInt Length;
    SPInt Offset;
    UPInt AdjStartPos;
    UPInt GlyphNum;
    unsigned Id;
    unsigned unk2c;
    UPInt unk30;
    UPInt unk38;
};

struct IdComparator
{
    static int Compare(const HighlightDesc& p1, unsigned id)
    {
        return (int)p1.Id - (int)id;
    }
    static int Less(const HighlightDesc& p1, unsigned id)
    {
        return Compare(p1, id) < 0;
    }
};

class Highlighter
{
public:
    bool FreeHighlighter(unsigned id);
    void Invalidate() { Valid = false; HasUnderline = 0; }

private:
    ArrayData<HighlightDesc, AllocatorLH<HighlightDesc, 2>, ArrayDefaultPolicy> Highlighters;
    UPInt unk18, unk20, unk28;
    bool  Valid;
    SInt8 HasUnderline;
};

} // Text
} // Render

namespace Alg {

template<class Array, class Value, class Less>
UPInt LowerBoundSliced(const Array& arr, UPInt start, UPInt end, const Value& val, Less less)
{
    SPInt first = (SPInt)start;
    SPInt len   = (SPInt)(end - start);
    SPInt half;
    SPInt middle;

    while (len > 0)
    {
        half = len >> 1;
        middle = first + half;
        if (less(arr[middle], val))
        {
            first = middle + 1;
            len   = len - half - 1;
        }
        else
        {
            len = half;
        }
    }
    return (UPInt)first;
}

template<class Array, class Value, class Less>
UPInt LowerBound(const Array& arr, const Value& val, Less less)
{
    return LowerBoundSliced(arr, 0, arr.GetSize(), val, less);
}

} // Alg

namespace Render { namespace Text {

bool Highlighter::FreeHighlighter(unsigned id)
{
    UPInt i = Alg::LowerBound(Highlighters, id, IdComparator::Less);
    if (i < Highlighters.GetSize() && Highlighters[i].Id == id)
    {
        Highlighters.RemoveAt(i);
        Invalidate();
        return true;
    }
    return false;
}

} // Text
} // Render

} // Scaleform
}   // namespace ns_Scaleform_Render_Text_Highlighter_FreeHighlighter

// @f4 0x1423e7f00  Scaleform/render/text/Text_Highlight.cpp:148
namespace ns_Scaleform_Render_Text_Highlighter_GetHighlighter {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_Highlight.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1423e7f00
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
}
namespace Scaleform { namespace Alg {
template<class Array, class Value, class Less>
UPInt LowerBoundSliced(const Array& arr, UPInt start, UPInt end, const Value& val, Less less)
{
    SPInt first = (SPInt)start;
    SPInt len   = (SPInt)(end - start);
    SPInt half;
    SPInt middle;
    while(len > 0)
    {
        half = len >> 1;
        middle = first + half;
        if(less(arr[middle], val))
        {
            first = middle + 1;
            len   = len - half - 1;
        }
        else
        {
            len = half;
        }
    }
    return (UPInt)first;
}
template<class Array, class Value, class Less>
UPInt LowerBound(const Array& arr, const Value& val, Less less)
{
    return LowerBoundSliced(arr, 0, arr.GetSize(), val, less);
}
}}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
}}
namespace Scaleform { namespace Render {
class Color
{
public:
    struct Rgb32
    {
    };
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };
    inline Color()                                                            { }
    inline Color(const Color &c)                                              { SetColor(c); }
    inline Color(UInt32 raw32)                                                { SetColor(raw32); }
    inline void            SetColor(const Color &c)                            { Raw = c.Raw; }
    inline void            SetColor(UInt32 raw)                                { Raw = raw; }
    inline const Color&   operator =  (const Color &c)        { Raw = c.Raw; return *this; }
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform {
namespace Render {
namespace Text {
struct HighlightInfo : public NewOverrideBase<StatRender_Text_Mem>
{
    Color       BackgroundColor;
    Color       TextColor;
    Color       UnderlineColor;
    UByte       Flags;
    HighlightInfo()                  { Reset(); }
    void Reset() { BackgroundColor = TextColor = UnderlineColor = 0; Flags = 0; }
};
struct HighlightDesc
{
    UPInt                   StartPos;
    UPInt                   Length;
    SPInt                   Offset;
    UPInt                   AdjStartPos;
    UPInt                   GlyphNum;
    unsigned                Id;
    HighlightInfo           Info;
    HighlightDesc():
        StartPos(Scaleform::UInt64(0xFFFFFFFFFFFFFFFF)),Length(0),Offset(-1),AdjStartPos(0),GlyphNum(0),Id(0) {}
};
class Highlighter : public NewOverrideBase<StatRender_Text_Mem>
{
protected:
    ArrayLH<HighlightDesc>  Highlighters;
public:
    HighlightDesc GetHighlighter(unsigned id) const;
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
struct IdComparator
{
    static int Compare(const HighlightDesc& p1, unsigned id)
    {
        return (int)p1.Id - (int)id;
    }
    static int Less(const HighlightDesc& p1, unsigned id)
    {
        return Compare(p1, id) < 0;
    }
};
HighlightDesc Highlighter::GetHighlighter(unsigned id) const
{
    UPInt i = Alg::LowerBound(Highlighters, id, IdComparator::Less);
    if (i < Highlighters.GetSize() && Highlighters[i].Id == id)
        return Highlighters[i];
    return HighlightDesc();
}
}}}
}   // namespace ns_Scaleform_Render_Text_Highlighter_GetHighlighter

// @f4 0x1423e8010  Scaleform/render/text/Text_Highlight.cpp:139
namespace ns_Scaleform_Render_Text_Highlighter_GetHighlighterPtr {
// One record of a sorted table: 64 bytes, ordered by the 32-bit key kept at +0x28. Nothing
// else about the record is read here, so the bytes around the key are left as they are (Q5).
struct HighlightDesc
{
    uint8_t opaque00[0x28]; // +0x00
    int32_t key;            // +0x28
    uint8_t opaque2c[0x14]; // +0x2c
};

// The table itself: a block of records and how many there are.
struct Highlighter
{
    HighlightDesc* records; // +0x00
    size_t Highlighters_Data_Size;         // +0x08
    HighlightDesc* GetHighlighterPtr(int32_t key);
};

// The record carrying `key`, or nothing when the table holds no such key. The records are
// ordered by key, so the search is the usual halving one over the record indices: each step
// compares the record in the middle of what is left and keeps the half that can still hold
// the key, and the first index whose key is not less than the one wanted is the only
// candidate left.
HighlightDesc*Highlighter::GetHighlighterPtr(int32_t id)
{
    size_t first = 0;
    ptrdiff_t remaining = Highlighters_Data_Size;

    while (remaining > 0) {
        ptrdiff_t half = remaining >> 1;
        size_t middle = first + half;

        // Ordering is by the difference of the keys, which is what decides the half to keep.
        if (records[middle].key - id < 0) {
            first = middle + 1;
            remaining -= half + 1;
        } else {
            remaining = half;
        }
    }

    // Only the record at that index can carry the key, and it does only if its key equals it.
    if (first < Highlighters_Data_Size && records[first].key == id) {
        return &records[first];
    }
    return 0;
}
}   // namespace ns_Scaleform_Render_Text_Highlighter_GetHighlighterPtr

// @f4 0x1423e8090  Scaleform/render/text/Text_Highlight.cpp:180
// permuter: matched under flags: /O2 /GS /MD /GR

extern void Scaleform_Render_Text_HighlighterPosIterator_InitCurDesc(uint64_t);

uint64_t * Scaleform_Render_Text_Highlighter_GetPosIterator(uint64_t argument1,uint64_t * argument2,uint64_t argument3,uint64_t argument4)
{
  *argument2 = argument1;
  *(argument2 + 1) = argument3;
  *(argument2 + 2) = argument4;
  argument2[3] = 0xffffffffffffffff;
  argument2[5] = 0xffffffffffffffff;
  argument2[4u] = 0;
  argument2[6] = 0;
  argument2[7] = 0;
  argument2[8] = 0;
  argument2[9] = 0;
  *(uint8_t *)(argument2 + 10) = 0;
  Scaleform_Render_Text_HighlighterPosIterator_InitCurDesc((uint64_t)(argument2));
  return argument2;
}

// @f4 0x1423e80e0  Scaleform/render/text/Text_Highlight.cpp:185
namespace ns_Scaleform_Render_Text_Highlighter_GetRangeIterator {
namespace Scaleform { namespace Render { namespace Text {

typedef unsigned __int64 UPInt;

struct HighlightDesc
{
    HighlightDesc() throw()
        : Id(UPInt(-1)), Flags(0), StartPos(UPInt(-1)), Length(0), Info0(0), Info1(0), Info2(0), Valid(false)
    {
    }
    UPInt Id;           // 0x00
    UPInt Flags;        // 0x08
    UPInt StartPos;     // 0x10
    UPInt Length;       // 0x18
    UPInt Info0;        // 0x20
    UPInt Info1;        // 0x28
    UPInt Info2;        // 0x30
    bool Valid;         // 0x38
};

class Highlighter;

class HighlighterRangeIterator
{
public:
    HighlighterRangeIterator(const Highlighter* pmanager, UPInt startPos, unsigned int flags) throw()
        : pManager(pmanager), CurTextPos(startPos), CurRangeIndex(0), Flags(flags)
    {
        InitCurDesc();
    }

private:
    void InitCurDesc() throw();

    const Highlighter* pManager;    // 0x00
    UPInt CurTextPos;               // 0x08
    UPInt CurRangeIndex;            // 0x10
    HighlightDesc CurDesc;          // 0x18
    unsigned int Flags;             // 0x58
};

class Highlighter
{
public:
    HighlighterRangeIterator GetRangeIterator(UPInt startPos, unsigned int flags) const;
};

// src: PC_PDB_2019 0x1423e80e0
HighlighterRangeIterator Highlighter::GetRangeIterator(UPInt startPos, unsigned int flags) const
{
    return HighlighterRangeIterator(this, startPos, flags);
}

} } }
}   // namespace ns_Scaleform_Render_Text_Highlighter_GetRangeIterator

// @f4 0x1423e81c0  Scaleform/render/text/Text_Highlight.cpp:226
namespace ns_Scaleform_Render_Text_Highlighter_HasUnderlineHighlight {
namespace Scaleform { namespace Render {
class Color { public: uint32_t raw; };
namespace Text {
struct HighlightInfo {
    Color background, text, underline;
    unsigned char flags;
};
struct HighlightDesc {
    size_t start, length;
    ptrdiff_t offset;
    size_t adjustedStart, glyphCount;
    unsigned id;
    HighlightInfo info;
};
class Highlighter {
    HighlightDesc* highlights;
    size_t count;
    signed char& UnderlineCache() const {
        return *reinterpret_cast<signed char*>(reinterpret_cast<char*>(const_cast<Highlighter*>(this)) + 0x31);
    }
public:
    bool HasUnderlineHighlight() const;
};

// src: PC_PDB_2019 0x1423e81c0
bool Highlighter::HasUnderlineHighlight() const
{
    if (!UnderlineCache()) {
        UnderlineCache() = -1;
        for (size_t i = 0; i < count; ++i) {
            if (highlights[i].info.flags & 7) {
                UnderlineCache() = 1;
                break;
            }
        }
    }
    return UnderlineCache() == 1;
}
}}}
}   // namespace ns_Scaleform_Render_Text_Highlighter_HasUnderlineHighlight

// @f4 0x1423e8210  Scaleform/render/text/Text_Highlight.h:111
bool Scaleform_Render_Text_HighlightInfo_HasUnderlineStyle(const void* self)
{
    return (*(static_cast<const unsigned char*>(self) + 0xc) & 0x7u) != 0;
}

// @f4 0x1423e8220  Scaleform/render/text/Text_Highlight.cpp:521
namespace ns_Scaleform_Render_Text_HighlighterPosIterator_InitCurDesc {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_Highlight.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1423e8220
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform { namespace Render {
class Color
{
public:
    struct Rgb32
    {
        UByte   Blue;
        UByte   Green;
        UByte   Red;
        UByte   Alpha;
    };
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };
    inline Color()                                                            { }
    inline Color(UInt32 raw32)                                                { SetColor(raw32); }
    inline Color(UByte red, UByte green, UByte blue, UByte a8=0)              { SetColor(red, green, blue, a8); }
    inline void            SetColor(UInt32 raw)                                { Raw = raw; }
    inline void            SetColor(UByte r, UByte g, UByte b, UByte a=0)      { SetRGBA(r, g, b, a); }
    inline void            SetRGB (UByte r, UByte g, UByte b);
    inline void            SetRGBA(UByte r, UByte g, UByte b, UByte a);
    inline void            SetAlpha(UByte a)       { Channels.Alpha = a; }
    inline void            SetRed  (UByte r)       { Channels.Red   = r; }
    inline void            SetGreen(UByte g)       { Channels.Green = g; }
    inline void            SetBlue (UByte b)       { Channels.Blue  = b; }
    inline const Color&   operator =  (const Color &c)        { Raw = c.Raw; return *this; }
};
inline void        Color::SetRGB(UByte r, UByte g, UByte b)
{
    SetRed(r);
    SetGreen(g);
    SetBlue(b);
}
inline void        Color::SetRGBA(UByte r, UByte g, UByte b, UByte a)
{
    SetRGB(r, g, b);
    SetAlpha(a);
}
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform {
namespace Render {
namespace Text {
class Highlighter;
struct HighlightInfo : public NewOverrideBase<StatRender_Text_Mem>
{
    enum UnderlineStyle
    {
        Underline_None   = 0,
        Underline_Single = 1,
        Underline_Thick  = 2,
        Underline_Dotted = 3,
        Underline_DottedThick    = 4,
        Underline_DitheredSingle = 5,
        Underline_DitheredThick  = 6
    };
    enum
    {
        Flag_UnderlineStyle     = 0x7,
        Flag_Background         = 0x8,
        Flag_TextColor          = 0x10,
        Flag_UnderlineColor     = 0x20
    };
    Color       BackgroundColor;
    Color       TextColor;
    Color       UnderlineColor;
    UByte       Flags;
    HighlightInfo()                  { Reset(); }
    void Reset() { BackgroundColor = TextColor = UnderlineColor = 0; Flags = 0; }
    void Prepend(const HighlightInfo& mergee);
    UnderlineStyle GetUnderlineStyle() const { return UnderlineStyle(Flags & Flag_UnderlineStyle); }
    bool  HasUnderlineStyle() const { return GetUnderlineStyle() != 0; }
    void  ClearUnderlineStyle() { Flags &= ~Flag_UnderlineStyle; }
    void  SetUnderlineStyle(UnderlineStyle us) { ClearUnderlineStyle(); Flags |= (us & Flag_UnderlineStyle); }
    void SetBackgroundColor(const Color& backgr) { Flags |= Flag_Background; BackgroundColor = backgr; }
    Color GetBackgroundColor() const             { return (HasBackgroundColor()) ? BackgroundColor : Color(0, 0, 0, 0); }
    bool HasBackgroundColor() const               { return (Flags & Flag_Background) != 0; }
    void SetTextColor(const Color& color) { Flags |= Flag_TextColor; TextColor = color; }
    Color GetTextColor() const             { return (HasTextColor()) ? TextColor : Color(0, 0, 0, 0); }
    bool HasTextColor() const               { return (Flags & Flag_TextColor) != 0; }
    void SetUnderlineColor(const Color& color) { Flags |= Flag_UnderlineColor; UnderlineColor = color; }
    Color GetUnderlineColor() const            { return (HasUnderlineColor()) ? UnderlineColor : Color(0, 0, 0, 0); }
    bool HasUnderlineColor() const              { return (Flags & Flag_UnderlineColor) != 0; }
};
struct HighlightDesc
{
    UPInt                   StartPos;
    UPInt                   Length;
    SPInt                   Offset;
    UPInt                   AdjStartPos;
    UPInt                   GlyphNum;
    unsigned                Id;
    HighlightInfo           Info;
    HighlightDesc():
        StartPos(Scaleform::UInt64(0xFFFFFFFFFFFFFFFF)),Length(0),Offset(-1),AdjStartPos(0),GlyphNum(0),Id(0) {}
    bool ContainsIndex(UPInt index) const
    {
        return (GlyphNum > 0) ? (index >= AdjStartPos && index < AdjStartPos + GlyphNum) : false;
    }
};
class HighlighterPosIterator
{
    const Highlighter*  pManager;
    UPInt               CurAdjStartPos;
    UPInt               NumGlyphs;
    HighlightDesc       CurDesc;
    void InitCurDesc();
public:
    bool IsFinished() const;
};
class Highlighter : public NewOverrideBase<StatRender_Text_Mem>
{
    friend class HighlighterPosIterator;
protected:
    ArrayLH<HighlightDesc>  Highlighters;
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
// @f4-second-body 0x1423e87f0
void HighlightInfo::Prepend(const HighlightInfo& mergee)
{
    if (mergee.HasUnderlineStyle())
    {
        SetUnderlineStyle(mergee.GetUnderlineStyle());
    }
    if (mergee.HasBackgroundColor())
        SetBackgroundColor(mergee.GetBackgroundColor());
    if (mergee.HasTextColor())
        SetTextColor(mergee.GetTextColor());
    if (mergee.HasUnderlineColor())
        SetUnderlineColor(mergee.GetUnderlineColor());
}
void HighlighterPosIterator::InitCurDesc()
{
    if (!IsFinished())
    {
        HighlightDesc desc;
        for (UPInt i = 0, n = pManager->Highlighters.GetSize(); i < n; ++i)
        {
            const HighlightDesc& curd = pManager->Highlighters[i];
            if (curd.ContainsIndex(CurAdjStartPos))
                desc.Info.Prepend(curd.Info);
        }
        CurDesc = desc;
        CurDesc.GlyphNum   = 1;
    }
    else
    {
        CurDesc.Info.Reset();
        CurDesc.GlyphNum   = 0;
    }
    CurDesc.AdjStartPos = CurAdjStartPos;
    CurDesc.Id          = 0;
}
bool HighlighterPosIterator::IsFinished() const
{
    return CurAdjStartPos >= NumGlyphs;
}
}}}
}   // namespace ns_Scaleform_Render_Text_HighlighterPosIterator_InitCurDesc

// @f4 0x1423e8320  Scaleform/render/text/Text_Highlight.cpp:441
#pragma push_macro("SF_MAX_UPINT")
namespace ns_Scaleform_Render_Text_HighlighterRangeIterator_InitCurDesc {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_Highlight.cpp, HighlighterRangeIterator::InitCurDesc
// src: PC_PDB_2019 0x1423e8320

namespace Scaleform { namespace Render { namespace Text {

typedef size_t UPInt;
typedef ptrdiff_t SPInt;
typedef unsigned char UByte;
#define SF_MAX_UPINT (~(UPInt)0)

struct Color
{
    unsigned Raw;
    Color& operator=(unsigned v) { Raw = v; return *this; }
};

namespace Alg
{
    template <typename T> inline const T PMin(const T a, const T b) { return (a < b) ? a : b; }
}

struct HighlightInfo
{
    enum
    {
        Flag_UnderlineStyle = 0x7,
        Flag_Background     = 0x8,
        Flag_TextColor      = 0x10,
        Flag_UnderlineColor = 0x20
    };
    Color BackgroundColor;
    Color TextColor;
    Color UnderlineColor;
    UByte Flags;

    HighlightInfo() { Reset(); }
    void Reset() { BackgroundColor = TextColor = UnderlineColor = 0; Flags = 0; }

    UByte GetUnderlineStyle() const { return Flags & Flag_UnderlineStyle; }
    bool  HasUnderlineStyle() const { return GetUnderlineStyle() != 0; }
    void  SetUnderlineStyle(UByte us) { Flags &= ~Flag_UnderlineStyle; Flags |= (us & Flag_UnderlineStyle); }

    void SetBackgroundColor(const Color& c) { Flags |= Flag_Background; BackgroundColor = c.Raw; }
    bool HasBackgroundColor() const { return (Flags & Flag_Background) != 0; }
    void SetTextColor(const Color& c) { Flags |= Flag_TextColor; TextColor = c.Raw; }
    bool HasTextColor() const { return (Flags & Flag_TextColor) != 0; }
    void SetUnderlineColor(const Color& c) { Flags |= Flag_UnderlineColor; UnderlineColor = c.Raw; }
    bool HasUnderlineColor() const { return (Flags & Flag_UnderlineColor) != 0; }

    void Prepend(const HighlightInfo& mergee)
    {
        if (mergee.HasUnderlineStyle())
            SetUnderlineStyle(mergee.GetUnderlineStyle());
        if (mergee.HasBackgroundColor())
            SetBackgroundColor(mergee.BackgroundColor);
        if (mergee.HasTextColor())
            SetTextColor(mergee.TextColor);
        if (mergee.HasUnderlineColor())
            SetUnderlineColor(mergee.UnderlineColor);
    }
};

struct HighlightDesc
{
    UPInt         StartPos;
    UPInt         Length;
    SPInt         Offset;
    UPInt         AdjStartPos;
    UPInt         GlyphNum;
    unsigned      Id;
    HighlightInfo Info;

    HighlightDesc() : StartPos(SF_MAX_UPINT), Length(0), Offset(-1), AdjStartPos(0), GlyphNum(0), Id(0) {}

    bool ContainsIndex(UPInt index) const
    {
        return (GlyphNum > 0) ? (index >= AdjStartPos && index < AdjStartPos + GlyphNum) : false;
    }
    bool IsEmpty() const { return Length == 0; }
    HighlightDesc& operator=(const HighlightDesc& o)
    {
        StartPos = o.StartPos; Length = o.Length; Offset = o.Offset; AdjStartPos = o.AdjStartPos; GlyphNum = o.GlyphNum; Id = o.Id;
        Info.BackgroundColor = o.Info.BackgroundColor; Info.TextColor = o.Info.TextColor; Info.UnderlineColor = o.Info.UnderlineColor; Info.Flags = o.Info.Flags;
        return *this;
    }
};

class Highlighter
{
    friend class HighlighterRangeIterator;
public:
    struct DescArray
    {
        HighlightDesc* Data;
        UPInt          Size;
        UPInt GetSize() const { return Size; }
        HighlightDesc& operator[](UPInt i) { return Data[i]; }
        const HighlightDesc& operator[](UPInt i) const { return Data[i]; }
    };
    DescArray Highlighters;
};

class HighlighterRangeIterator
{
    const Highlighter* pManager;
    UPInt              CurTextPos;
    UPInt              CurRangeIndex;
    HighlightDesc      CurDesc;
    unsigned           Flags;
public:
    void InitCurDesc();
};

void HighlighterRangeIterator::InitCurDesc()
{
    UPInt nearestNextPos;
    HighlightDesc desc;
    do
    {
        nearestNextPos = SF_MAX_UPINT;
        for (UPInt i = 0, n = pManager->Highlighters.GetSize(); i < n; ++i)
        {
            const HighlightDesc& curd = pManager->Highlighters[i];

            if ((curd.Info.Flags & Flags) != 0)
            {
                if (curd.ContainsIndex(CurTextPos))
                {
                    if (desc.IsEmpty())
                    {
                        desc = curd;
                        desc.GlyphNum -= CurTextPos - desc.AdjStartPos;
                        desc.AdjStartPos = CurTextPos;
                        if (desc.AdjStartPos + desc.GlyphNum > nearestNextPos)
                        {
                            desc.GlyphNum = nearestNextPos - desc.AdjStartPos;
                            nearestNextPos = desc.AdjStartPos + desc.GlyphNum;
                        }
                    }
                    else
                    {
                        if ((curd.Info.Flags & Flags) != Flags)
                        {
                            desc.Info.Prepend(curd.Info);
                            desc.GlyphNum = Alg::PMin(curd.AdjStartPos + curd.GlyphNum, desc.AdjStartPos + desc.GlyphNum) - desc.AdjStartPos;
                            nearestNextPos = desc.AdjStartPos + desc.GlyphNum;
                        }
                    }
                }
                if (curd.AdjStartPos > CurTextPos)
                {
                    nearestNextPos = Alg::PMin(nearestNextPos, curd.AdjStartPos);
                    if (!desc.IsEmpty() && desc.AdjStartPos + desc.GlyphNum > nearestNextPos)
                        desc.GlyphNum = nearestNextPos - desc.AdjStartPos;
                }
            }
        }
        CurDesc = desc;
        CurTextPos = nearestNextPos;
    } while (desc.IsEmpty() && nearestNextPos != SF_MAX_UPINT);
}

}}}
}   // namespace ns_Scaleform_Render_Text_HighlighterRangeIterator_InitCurDesc
#pragma pop_macro("SF_MAX_UPINT")

// @f4 0x1423e8530  Scaleform/kernel/sf_array.h:597
namespace ns_Scaleform_ArrayBase_InsertAt_HighlightDesc {
extern "C" void Scaleform_ArrayData_Resize_HighlightDesc(void* self, uint64_t count);
extern "C" void* memmove_2(void* dest, const void* src, uint64_t count);

struct HighlightDesc {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    uint8_t unk38;
    uint8_t unk39[7];
};

struct Cls {
    HighlightDesc* data;
    uint64_t size;
};

extern "C" void Scaleform_ArrayBase_InsertAt_HighlightDesc(Cls* self, uint64_t index, const HighlightDesc* val)
{
    Scaleform_ArrayData_Resize_HighlightDesc(self, self->size + 1);
    uint64_t count = self->size;
    if (index < count - 1) {
        uint64_t n = count - index - 1;
        HighlightDesc* dest = reinterpret_cast<HighlightDesc*>(
            reinterpret_cast<uint8_t*>(self->data) + (index << 6));
        memmove_2(dest + 1, dest, n << 6);
    }
    HighlightDesc* slot = reinterpret_cast<HighlightDesc*>(
        reinterpret_cast<uint8_t*>(self->data) + (index << 6));
    if (slot != nullptr) {
        slot->unk00 = val->unk00;
        slot->unk08 = val->unk08;
        slot->unk10 = val->unk10;
        slot->unk18 = val->unk18;
        slot->unk20 = val->unk20;
        slot->unk28 = val->unk28;
        slot->unk2c = val->unk2c;
        slot->unk30 = val->unk30;
        slot->unk34 = val->unk34;
        slot->unk38 = val->unk38;
    }
}
}   // namespace ns_Scaleform_ArrayBase_InsertAt_HighlightDesc

// @f4 0x1423e85e0  Scaleform/render/text/Text_Highlight.cpp:416
namespace ns_Scaleform_Render_Text_Highlighter_IsAnyCharSelected {
struct HighlightDesc
{
    uint64_t start;
    uint64_t length;
    uint8_t unknown010[0x30];
};

struct Highlighter
{
    HighlightDesc* entries;
    uint64_t count;
    bool IsAnyCharSelected(uint64_t position, uint64_t size);
};

bool Highlighter::IsAnyCharSelected(uint64_t selectStart, uint64_t selectEnd)
{
    uint64_t count = this->count;
    uint64_t index = 0;
    if (count != 0)
    {
        HighlightDesc* entry = entries;
        do
        {
            uint64_t start = entry->start;
            if (start > selectStart)
            {
                if (start < selectEnd)
                    return true;
            }
            else
            {
                uint64_t end = entry->length + start;
                if (selectStart < end)
                    return true;
                if (start >= selectStart)
                {
                    if (start < selectEnd)
                        return true;
                }
            }
            ++index;
            ++entry;
        } while (index < count);
    }
    return false;
}
}   // namespace ns_Scaleform_Render_Text_Highlighter_IsAnyCharSelected

// @f4 0x1423e8650  Scaleform/render/text/Text_Highlight.cpp:68
namespace ns_Scaleform_Render_Text_HighlightInfo_IsEqualWithFlags {
// src: PC_PDB_2019 0x1423e8650

namespace Scaleform {
namespace Render {

// Four packed channels compared as one 32-bit word.
struct Color
{
    Color() { G = 0; B = 0; R = 0; A = 0; }
    unsigned int Value() const { return *(const unsigned int*)this; }
    bool operator==(Color c) const { return Value() == c.Value(); }
    bool operator!=(Color c) const { return Value() != c.Value(); }

    unsigned char R;
    unsigned char G;
    unsigned char B;
    unsigned char A;
};

namespace Text {

struct HighlightInfo
{
    bool IsEqualWithFlags(const HighlightInfo& right, unsigned int flags);

    Color BackgroundColor;
    Color TextColor;
    Color UnderlineColor;
    unsigned char Flags;
};

bool HighlightInfo::IsEqualWithFlags(const HighlightInfo& right, unsigned int flags)
{
    // The three colour presence bits are compared as a group.
    if (flags & 7)
    {
        if (((Flags ^ right.Flags) & 7) != 0)
            return false;
    }

    if (flags & 8)
    {
        unsigned char theirs = (right.Flags >> 3) & 1;
        unsigned char mine = (Flags >> 3) & 1;
        if (mine != theirs)
            return false;
        Color rc = theirs ? right.BackgroundColor : Color();
        if ((mine ? BackgroundColor : Color()) != rc)
            return false;
    }

    if (flags & 0x10)
    {
        unsigned char theirs = (right.Flags >> 4) & 1;
        unsigned char mine = (Flags >> 4) & 1;
        if (mine != theirs)
            return false;
        Color rc = theirs ? right.TextColor : Color();
        if ((mine ? TextColor : Color()) != rc)
            return false;
    }

    if (flags & 0x20)
    {
        unsigned char theirs = (right.Flags >> 5) & 1;
        unsigned char mine = (Flags >> 5) & 1;
        if (mine != theirs)
            return false;
        Color rc = theirs ? right.UnderlineColor : Color();
        if ((mine ? UnderlineColor : Color()) != rc)
            return false;
    }

    return true;
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Text_HighlightInfo_IsEqualWithFlags

// @f4 0x1423e87a0  Scaleform/render/text/Text_Highlight.cpp:564
// Reasoned: whether the cursor (0x08) has reached the end (0x10).
struct Scaleform_Render_Text_HighlighterPosIterator_IsFinished_Reader
{
    bool Scaleform_Render_Text_HighlighterPosIterator_IsFinished() const;

    uint64_t       unk00;
    const uint8_t* cursor; // 0x08
    const uint8_t* end;    // 0x10
};

bool Scaleform_Render_Text_HighlighterPosIterator_IsFinished_Reader::Scaleform_Render_Text_HighlighterPosIterator_IsFinished() const
{
    return cursor >= end;
}

// @f4 0x1423e87b0  Scaleform/render/text/Text_Highlight.cpp:506
struct Scaleform_Render_Text_HighlighterRangeIterator_IsFinished_Data
{
    uint64_t unk00;
    uint64_t size; // 0x08
};

// Reasoned: whether the position (0x10) is at the end of the data, or nothing is pending (0x38).
struct Scaleform_Render_Text_HighlighterRangeIterator_IsFinished_Reader
{
    bool Scaleform_Render_Text_HighlighterRangeIterator_IsFinished() const;

    Scaleform_Render_Text_HighlighterRangeIterator_IsFinished_Data* data;     // 0x00
    uint64_t            unk08;
    uint64_t            position; // 0x10
    uint8_t             unk18[0x20];
    void*               pending;  // 0x38
};

bool Scaleform_Render_Text_HighlighterRangeIterator_IsFinished_Reader::Scaleform_Render_Text_HighlighterRangeIterator_IsFinished() const
{
    if (position >= data->size || !pending)
        return true;
    return false;
}

// @f4 0x1423e87d0  Scaleform/kernel/sf_allocator.h:381
// Always true (a trivial override).
bool Scaleform_ConstructorMov_Scaleform_Render_Text_HighlightDesc_IsMovable()
{
    return true;
}

// @f4 0x1423e87e0  Scaleform/render/text/Text_Highlight.cpp:31
// Reasoned: whether the stamp at 0x28 is before the given one (wrap-around compare).
struct Scaleform_Render_Text_IdComparator_Less_Object
{
    int32_t Scaleform_Render_Text_IdComparator_Less(int32_t stamp) const;

    uint8_t unk00[0x28];
    int32_t current; // 0x28
};

int32_t Scaleform_Render_Text_IdComparator_Less_Object::Scaleform_Render_Text_IdComparator_Less(int32_t stamp) const
{
    return current - stamp < 0;
}

// @f4 0x1423e87f0  Scaleform/render/text/Text_Highlight.cpp:54
namespace ns_Scaleform_Render_Text_HighlightInfo_Prepend {
namespace Scaleform {

template <int Stat>
class NewOverrideBase
{
};

namespace Render {

class Color
{
public:
    Color(const Color& c) : Raw(c.Raw) {}
    Color& operator=(const Color& c) { Raw = c.Raw; return *this; }
    unsigned int Raw;
};

namespace Text {

struct HighlightInfo : public NewOverrideBase<74>
{
    enum
    {
        Flag_UnderlineStyle_Mask = 0x7,
        Flag_Background          = 0x8,
        Flag_TextColor           = 0x10,
        Flag_UnderlineColor      = 0x20
    };
    enum UnderlineStyle
    {
        Underline_None = 0,
        Underline_Single = 1,
        Underline_Thick = 2,
        Underline_Dotted = 3,
        Underline_DitheredSingle = 4,
        Underline_DitheredThick = 5
    };

    Color BackgroundColor;
    Color TextColor;
    Color UnderlineColor;
    unsigned char Flags;

    UnderlineStyle GetUnderlineStyle() const { return (UnderlineStyle)(Flags & Flag_UnderlineStyle_Mask); }
    bool HasUnderlineStyle() const { return (Flags & Flag_UnderlineStyle_Mask) != 0; }
    Color GetBackgroundColor() const { return BackgroundColor; }
    bool HasBackgroundColor() const { return (Flags & Flag_Background) != 0; }
    Color GetTextColor() const { return TextColor; }
    bool HasTextColor() const { return (Flags & Flag_TextColor) != 0; }
    Color GetUnderlineColor() const { return UnderlineColor; }
    bool HasUnderlineColor() const { return (Flags & Flag_UnderlineColor) != 0; }
    void SetUnderlineStyle(UnderlineStyle us) { Flags &= ~Flag_UnderlineStyle_Mask; Flags |= (us & Flag_UnderlineStyle_Mask); }
    void SetBackgroundColor(const Color& c) { Flags |= Flag_Background; BackgroundColor = c; }
    void SetTextColor(const Color& c) { Flags |= Flag_TextColor; TextColor = c; }
    void SetUnderlineColor(const Color& c) { Flags |= Flag_UnderlineColor; UnderlineColor = c; }

    void Prepend(const HighlightInfo& mergee);
};

// src: PC_PDB_2019 0x1423e87f0
void HighlightInfo::Prepend(const HighlightInfo& mergee)
{
    if (mergee.HasUnderlineStyle())
        SetUnderlineStyle(mergee.GetUnderlineStyle());
    if (mergee.HasBackgroundColor())
        SetBackgroundColor(mergee.GetBackgroundColor());
    if (mergee.HasTextColor())
        SetTextColor(mergee.GetTextColor());
    if (mergee.HasUnderlineColor())
        SetUnderlineColor(mergee.GetUnderlineColor());
}

}}}
}   // namespace ns_Scaleform_Render_Text_HighlightInfo_Prepend

// @f4 0x1423e8840  Scaleform/kernel/sf_array.h:503
void Scaleform_ArrayData_PushBack_HighlightDesc();

void Scaleform_ArrayBase_PushBack_HighlightDesc(void)
{
    Scaleform_ArrayData_PushBack_HighlightDesc();
    return;
}

// @f4 0x1423e8850  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_HighlightDesc {
// Scaleform is built against the static C runtime: memmove is called directly, not through the import table, so this
// unit declares it itself instead of including the CRT headers (f4_common.h includes <string.h>, whose dllimport
// declaration gives the import-table call). Placement new is declared here for the same reason.
extern "C" void* __cdecl memmove(void* dst, const void* src, size_t count);

inline void* __cdecl operator new(size_t, void* where) { return where; }
inline void __cdecl operator delete(void*, void*) {}

// Scaleform array storage (SF_Array.h) for text highlight descriptors.
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char UByte;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

class RefCountNTSImpl
{
public:
    virtual ~RefCountNTSImpl();
    void AddRef() const { ++RefCount; }
    void Release() const;

    mutable int RefCount;
};

template <class C>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    Ptr(const Ptr& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    C* pObject;
};

template <class T>
struct ConstructorMov
{
    static void Construct(void* p) { ::new (p) T(); }
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void CopyArrayBackward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
};

template <class T, int SID = 2>
struct AllocatorGH : ConstructorMov<T>
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorDH : ConstructorMov<T>
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap(pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorDH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap(pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Construct(void* p) {}
    static void Construct(void* p, const T& source) { *p = source; }
    static void ConstructArray(void*, UPInt) {}
    static void Destruct(T*) {}
    static void DestructArray(T*, UPInt) {}
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void CopyArrayBackward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
};

template <class T, int SID = 2>
struct AllocatorLH : ConstructorMov<T>
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;
    typedef Allocator AllocatorType;

    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity < Policy.GetMinCapacity())
            newCapacity = Policy.GetMinCapacity();

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }

    const void* pHeap;
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::BaseType::ValueType ValueType;

    void Clear() { Data.ResizeNoConstruct(&Data, 0); }

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    void InsertAt(UPInt index, const ValueType& val)
    {
        Data.Resize(Data.Size + 1);
        if (index < Data.Size - 1)
        {
            ArrayData::AllocatorType::CopyArrayBackward(Data.Data + index + 1, Data.Data + index, Data.Size - 1 - index);
        }
        ArrayData::AllocatorType::Construct(Data.Data + index, val);
    }

    void InsertMultipleAt(UPInt index, UPInt num, const ValueType& val)
    {
        Data.Resize(Data.Size + num);
        if (index < Data.Size - num)
        {
            ArrayData::AllocatorType::CopyArrayBackward(Data.Data + index + num, Data.Data + index, Data.Size - num - index);
        }
        for (UPInt i = 0; i < num; ++i)
            ArrayData::AllocatorType::Construct(Data.Data + index + i, val);
    }

    void RemoveAt(UPInt index)
    {
        if (Data.Size == 1)
        {
            Clear();
        }
        else
        {
            ArrayData::AllocatorType::Destruct(Data.Data + index);
            ArrayData::AllocatorType::CopyArrayForward(Data.Data + index, Data.Data + index + 1, Data.Size - 1 - index);
            --Data.Size;
        }
    }

    void RemoveMultipleAt(UPInt index, UPInt num)
    {
        if (Data.Size == num)
        {
            Clear();
        }
        else
        {
            ArrayData::AllocatorType::DestructArray(Data.Data + index, num);
            ArrayData::AllocatorType::CopyArrayForward(Data.Data + index, Data.Data + index + num, Data.Size - num - index);
            Data.Size -= num;
        }
    }

    ArrayData Data;
};

namespace Render {
class Color
{
public:
    Color() : Raw(0) {}
    Color(const Color& c) : Raw(c.Raw) {}

    unsigned Raw;
};

namespace Text {
struct HighlightInfo
{
    HighlightInfo() : Flags(0), Style(0) {}

    unsigned Flags;   // field names not known
    Color BackgroundColor;
    Color TextColor;
    Color UnderlineColor;
    unsigned char Style;
};

struct HighlightDesc
{
    HighlightDesc() : StartPos(~UPInt(0)), Length(0), Offset(~UPInt(0)), AdjStartPos(0), AdjLength(0) {}

    UPInt StartPos;
    UPInt Length;
    UPInt Offset;
    UPInt AdjStartPos;
    UPInt AdjLength;
    HighlightInfo Info;
};
} }

// src: PC_PDB_2019 0x1423e8850
template void ArrayData<Render::Text::HighlightDesc, AllocatorGH<Render::Text::HighlightDesc, 2>, ArrayDefaultPolicy>::PushBack(const Render::Text::HighlightDesc& val);

}
}   // namespace ns_Scaleform_ArrayData_PushBack_HighlightDesc

// @f4 0x1423e8ae0  Scaleform/kernel/sf_array.h:578
namespace ns_Scaleform_ArrayBase_RemoveAt_HighlightDesc {
extern "C" void* memmove_2(void* dest, const void* src, size_t count);
extern "C" void Scaleform_ArrayData_Resize_HighlightDesc(void* self, uint32_t index);

struct Scaleform_ArrayBase_RemoveAt_HighlightDesc_Struct {
    uint8_t* data;
    uint64_t count;
};

extern "C" void Scaleform_ArrayBase_RemoveAt_HighlightDesc(Scaleform_ArrayBase_RemoveAt_HighlightDesc_Struct* self, uint64_t index)
{
    uint64_t count = self->count;
    if (count == 1) {
        Scaleform_ArrayData_Resize_HighlightDesc(self, 0);
        return;
    }
    uint8_t* dest = self->data + (index << 6);
    uint64_t remaining = count - index - 1;
    memmove_2(dest, dest + 0x40, remaining << 6);
    --self->count;
}
}   // namespace ns_Scaleform_ArrayBase_RemoveAt_HighlightDesc

// @f4 0x1423e8b30  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_Text_HighlightDesc_AllocatorGH {
namespace Scaleform {
	typedef unsigned __int64 UPInt;

	struct AllocInfo {
		unsigned StatId;
		AllocInfo(unsigned statId = 0) : StatId(statId) {}
	};

	class MemoryHeap {
	public:
		virtual void v0();
		virtual void v1();
		virtual void v2();
		virtual void v3();
		virtual void v4();
		virtual void v5();
		virtual void v6();
		virtual void v7();
		virtual void v8();
		virtual void v9();
		virtual void* Alloc(UPInt size, const AllocInfo* info);
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
	};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
	class Memory {
	public:
		static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
		static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
	};

	template <int Stat>
	class AllocatorBaseGH {
	public:
		static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(Stat)); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	template <class T, int Stat>
	struct AllocatorGH : AllocatorBaseGH<Stat> {
		static bool IsMovable() { return true; }
	};

	namespace Render { namespace Text { struct HighlightDesc { char data[64]; }; } }

	struct ArrayDefaultPolicy {
		UPInt Capacity;
		UPInt GetMinCapacity() const { return 0; }
		UPInt GetGranularity() const { return 4; }
		bool NeverShrinking() const { return 0; }
		UPInt GetCapacity() const { return Capacity; }
		void SetCapacity(UPInt capacity) { Capacity = capacity; }
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase {
		T* Data;
		UPInt Size;
		SizePolicy Policy;

		void Reserve(const void* pheapAddr, UPInt newCapacity);
	};

	// src: PC_PDB_2019 0x1423e8b30
	template <>
	void ArrayDataBase<Render::Text::HighlightDesc, AllocatorGH<Render::Text::HighlightDesc, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
			return;
		if (newCapacity < Policy.GetMinCapacity())
			newCapacity = Policy.GetMinCapacity();
		if (newCapacity == 0) {
			if (Data) {
				AllocatorGH<Render::Text::HighlightDesc, 2>::Free(Data);
				Data = 0;
			}
			Policy.SetCapacity(0);
		} else {
			UPInt gran = Policy.GetGranularity();
			newCapacity = (newCapacity + gran - 1) / gran * gran;
			if (Data)
				Data = (Render::Text::HighlightDesc*)AllocatorGH<Render::Text::HighlightDesc, 2>::Realloc(Data, sizeof(Render::Text::HighlightDesc) * newCapacity);
			else
				Data = (Render::Text::HighlightDesc*)AllocatorGH<Render::Text::HighlightDesc, 2>::Alloc(pheapAddr, sizeof(Render::Text::HighlightDesc) * newCapacity);
			Policy.SetCapacity(newCapacity);
		}
	}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_Text_HighlightDesc_AllocatorGH

// @f4 0x1423e8bd0  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_Render_Text_HighlightDesc {
namespace Scaleform {

typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class T, int SID = 2>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap(pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

}

namespace Scaleform { namespace Render { namespace Text { struct HighlightDesc { char pad[64]; }; }}}
namespace Scaleform {

// src: PC_PDB_2019 0x1423e8bd0
template void ArrayDataBase<Render::Text::HighlightDesc, AllocatorLH<Render::Text::HighlightDesc, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity);

}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_Render_Text_HighlightDesc

// @f4 0x1423e8c70  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_HighlightDesc {
// Scaleform is built against the static C runtime: memmove is called directly, not through the import table, so this
// unit declares it itself instead of including the CRT headers (f4_common.h includes <string.h>, whose dllimport
// declaration gives the import-table call). Placement new is declared here for the same reason.
extern "C" void* __cdecl memmove(void* dst, const void* src, size_t count);

inline void* __cdecl operator new(size_t, void* where) { return where; }
inline void __cdecl operator delete(void*, void*) {}

// Scaleform array storage (SF_Array.h) for text highlight descriptors.
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char UByte;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

class RefCountNTSImpl
{
public:
    virtual ~RefCountNTSImpl();
    void AddRef() const { ++RefCount; }
    void Release() const;

    mutable int RefCount;
};

template <class C>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    Ptr(const Ptr& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    C* pObject;
};

template <class T>
struct ConstructorMov
{
    static void Construct(void* p) { ::new (p) T(); }
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = (UByte*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void CopyArrayBackward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
};

template <class T, int SID = 2>
struct AllocatorGH : ConstructorMov<T>
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorDH : ConstructorMov<T>
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap(pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorDH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap(pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Construct(void* p) {}
    static void Construct(void* p, const T& source) { *p = source; }
    static void ConstructArray(void*, UPInt) {}
    static void Destruct(T*) {}
    static void DestructArray(T*, UPInt) {}
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void CopyArrayBackward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
};

template <class T, int SID = 2>
struct AllocatorLH : ConstructorMov<T>
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;
    typedef Allocator AllocatorType;

    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity < Policy.GetMinCapacity())
            newCapacity = Policy.GetMinCapacity();

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }

    const void* pHeap;
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::BaseType::ValueType ValueType;

    void Clear() { Data.ResizeNoConstruct(&Data, 0); }

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    void InsertAt(UPInt index, const ValueType& val)
    {
        Data.Resize(Data.Size + 1);
        if (index < Data.Size - 1)
        {
            ArrayData::AllocatorType::CopyArrayBackward(Data.Data + index + 1, Data.Data + index, Data.Size - 1 - index);
        }
        ArrayData::AllocatorType::Construct(Data.Data + index, val);
    }

    void InsertMultipleAt(UPInt index, UPInt num, const ValueType& val)
    {
        Data.Resize(Data.Size + num);
        if (index < Data.Size - num)
        {
            ArrayData::AllocatorType::CopyArrayBackward(Data.Data + index + num, Data.Data + index, Data.Size - num - index);
        }
        for (UPInt i = 0; i < num; ++i)
            ArrayData::AllocatorType::Construct(Data.Data + index + i, val);
    }

    void RemoveAt(UPInt index)
    {
        if (Data.Size == 1)
        {
            Clear();
        }
        else
        {
            ArrayData::AllocatorType::Destruct(Data.Data + index);
            ArrayData::AllocatorType::CopyArrayForward(Data.Data + index, Data.Data + index + 1, Data.Size - 1 - index);
            --Data.Size;
        }
    }

    void RemoveMultipleAt(UPInt index, UPInt num)
    {
        if (Data.Size == num)
        {
            Clear();
        }
        else
        {
            ArrayData::AllocatorType::DestructArray(Data.Data + index, num);
            ArrayData::AllocatorType::CopyArrayForward(Data.Data + index, Data.Data + index + num, Data.Size - num - index);
            Data.Size -= num;
        }
    }

    ArrayData Data;
};

namespace Render {
class Color
{
public:
    Color() : Raw(0) {}
    Color(const Color& c) : Raw(c.Raw) {}

    unsigned Raw;
};

namespace Text {
struct HighlightInfo
{
    HighlightInfo() : Flags(0), Style(0) {}

    unsigned Flags;   // field names not known
    Color BackgroundColor;
    Color TextColor;
    Color UnderlineColor;
    unsigned char Style;
};

struct HighlightDesc
{
    HighlightDesc() : StartPos(~UPInt(0)), Length(0), Offset(~UPInt(0)), AdjStartPos(0), AdjLength(0) {}

    UPInt StartPos;
    UPInt Length;
    UPInt Offset;
    UPInt AdjStartPos;
    UPInt AdjLength;
    HighlightInfo Info;
};
} }

// src: PC_PDB_2019 0x1423e8c70
template void ArrayData<Render::Text::HighlightDesc, AllocatorLH<Render::Text::HighlightDesc, 2>, ArrayDefaultPolicy>::Resize(UPInt newSize);

}
}   // namespace ns_Scaleform_ArrayData_Resize_HighlightDesc

// @f4 0x1423e8d20  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Text_HighlightDesc_AllocatorGH {
extern "C" void Scaleform_ArrayDataBase_Reserve_Text_HighlightDesc_AllocatorGH(void* self, void* alloc, size_t cap);
struct GArr {
    void* data;
    size_t size;
    size_t cap;
    void Scaleform_ArrayDataBase_ResizeNoConstruct_Text_HighlightDesc_AllocatorGH(void* alloc, size_t newSize);
};
void GArr::Scaleform_ArrayDataBase_ResizeNoConstruct_Text_HighlightDesc_AllocatorGH(void* pheapAddr, size_t newSize) {
    if (newSize < size) {
        if (newSize >= (cap >> 1)) {
            size = newSize;
            return;
        }
        Scaleform_ArrayDataBase_Reserve_Text_HighlightDesc_AllocatorGH(this, pheapAddr, newSize);
    } else {
        if (newSize <= cap) {
            size = newSize;
            return;
        }
        Scaleform_ArrayDataBase_Reserve_Text_HighlightDesc_AllocatorGH(this, pheapAddr, newSize + (newSize >> 2));
    }
    size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Text_HighlightDesc_AllocatorGH

// @f4 0x1423e8d80  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Render_Text_HighlightDesc {
extern "C" void Scaleform_ArrayDataBase_Reserve_Render_Text_HighlightDesc(void* self, void* alloc, size_t cap);
struct GArr {
    void* data;
    size_t size;
    size_t cap;
    void Scaleform_ArrayDataBase_ResizeNoConstruct_Render_Text_HighlightDesc(void* alloc, size_t newSize);
};
void GArr::Scaleform_ArrayDataBase_ResizeNoConstruct_Render_Text_HighlightDesc(void* pheapAddr, size_t newSize) {
    if (newSize < size) {
        if (newSize >= (cap >> 1)) {
            size = newSize;
            return;
        }
        Scaleform_ArrayDataBase_Reserve_Render_Text_HighlightDesc(this, pheapAddr, newSize);
    } else {
        if (newSize <= cap) {
            size = newSize;
            return;
        }
        Scaleform_ArrayDataBase_Reserve_Render_Text_HighlightDesc(this, pheapAddr, newSize + (newSize >> 2));
    }
    size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Render_Text_HighlightDesc

// @f4 0x1423e8de0  Scaleform/render/text/Text_Highlight.cpp:156
// rewrite: w16 (insights R1880)

// src: PC_PDB_2019 0x1423e8de0 (declaration types; members are read and written at byte offsets)

uint8_t* Scaleform_Render_Text_Highlighter_GetHighlighterPtr(uint8_t*, uint32_t);

bool Scaleform_Render_Text_Highlighter_SetHighlighter(uint8_t* self, uint32_t id, uint8_t* info)
{
    uint8_t* highlighterPtr;
    highlighterPtr = Scaleform_Render_Text_Highlighter_GetHighlighterPtr(self, id);
    if (((uint64_t)highlighterPtr != (uint64_t)0)) {
        *(uint32_t*)(highlighterPtr + 0x2c) = *(uint32_t*)(info);
        *(uint32_t*)(highlighterPtr + 0x30) = *(uint32_t*)(info + 0x4);
        *(uint32_t*)(highlighterPtr + 0x34) = *(uint32_t*)(info + 0x8);
        *(uint8_t*)(highlighterPtr + 0x38) = (uint8_t)*(uint8_t*)(info + 0xc);
        *(uint8_t*)(self + 0x30) = (uint8_t)0x0; *(uint8_t*)((self + 0x30) + 1) = (uint8_t)0x0;
        return true;
    } else {
        return false;
    }
}

// @f4 0x1423e8e30  Scaleform/render/text/Text_Highlight.cpp:405
// 64-byte record; the dword at +0x2C is set for every record at once.
struct Record {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    uint32_t unk2C;
    uint64_t unk30;
    uint64_t unk38;
};

// Array of records with two state bytes after it.
struct RecordList {
    void Scaleform_Render_Text_Highlighter_SetSelectColor(const uint32_t& value);

    Record* records;
    size_t count;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
    uint8_t unk31;
};

// Stores value into every record, then clears both state bytes.
void RecordList::Scaleform_Render_Text_Highlighter_SetSelectColor(const uint32_t& value)
{
    size_t total = count;
    for (size_t i = 0; i < total; ++i)
        records[i].unk2C = value;
    unk30 = 0;
    unk31 = 0;
}

// @f4 0x1423e8e60  Scaleform/render/text/Text_Highlight.h:125
namespace ns_Scaleform_Render_Text_HighlightInfo_SetUnderlineColor {
struct HighlightInfo;
struct Color;

struct HighlightInfo
{
	char pad00[0x8];
	unsigned int u8;
	unsigned char uc;
    void SetUnderlineColor(Color* apArg1);
};

struct Color
{
	unsigned int u0;
};

void HighlightInfo::SetUnderlineColor(Color* color)
{
	uc = uc | 0x20;
	unsigned int v0 = color->u0;
	u8 = v0;
}
}   // namespace ns_Scaleform_Render_Text_HighlightInfo_SetUnderlineColor

// @f4 0x1423e8e70  Scaleform/render/text/Text_Highlight.h:113
// Reasoned: a 3-bit field in the low bits of the byte at 0x0c.
struct Scaleform_Render_Text_HighlightInfo_SetUnderlineStyle_Object
{
    void Scaleform_Render_Text_HighlightInfo_SetUnderlineStyle(uint8_t value);

    uint8_t unk00[0xc];
    uint8_t mode : 3; // 0x0c
    uint8_t unkHigh : 5;
};

void Scaleform_Render_Text_HighlightInfo_SetUnderlineStyle_Object::Scaleform_Render_Text_HighlightInfo_SetUnderlineStyle(uint8_t value)
{
    mode = value;
}

// @f4 0x1423e8e80  Scaleform/render/text/Text_Highlight.cpp:190
namespace ns_Scaleform_Render_Text_Highlighter_UpdateGlyphIndices {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_Highlight.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1423e8e80
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef char                SInt8;
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned long       UInt32;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class RefCountImplCore
{
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
}}
namespace Scaleform { namespace Render {
class Color
{
public:
    struct Rgb32
    {
    };
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform {
namespace Render {
namespace Text {
class CompositionStringBase;
struct HighlightInfo : public NewOverrideBase<StatRender_Text_Mem>
{
    Color       BackgroundColor;
    Color       TextColor;
    Color       UnderlineColor;
    UByte       Flags;
};
struct HighlightDesc
{
    UPInt                   StartPos;
    UPInt                   Length;
    SPInt                   Offset;
    UPInt                   AdjStartPos;
    UPInt                   GlyphNum;
    unsigned                Id;
    HighlightInfo           Info;
    bool ContainsPos(UPInt pos) const
    {
        return (Length > 0) ? (pos >= StartPos && pos < StartPos + Length) : false;
    }
};
class Highlighter : public NewOverrideBase<StatRender_Text_Mem>
{
protected:
    ArrayLH<HighlightDesc>  Highlighters;
    unsigned                        LastId;
    UPInt                           CorrectionPos;
    UPInt                           CorrectionLen;
    bool                            Valid;
    mutable SInt8                   HasUnderline;
public:
    void UpdateGlyphIndices(const CompositionStringBase* pcs);
    void Invalidate() { Valid = false; HasUnderline = 0; }
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class CompositionStringBase : public RefCountBase<CompositionStringBase, StatRender_Text_Mem>
{
public:
	virtual UPInt GetPosition() const =0;
	virtual UPInt GetLength() const   =0;
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
void Highlighter::UpdateGlyphIndices(const CompositionStringBase* pcs)
{
    CorrectionPos = CorrectionLen = 0;
    if (pcs)
    {
        CorrectionPos = pcs->GetPosition();
        CorrectionLen = pcs->GetLength();
    }
    Invalidate();
    for(UPInt i = 0, n = Highlighters.GetSize(); i < n; ++i)
    {
        HighlightDesc& desc = Highlighters[i];
        desc.AdjStartPos = desc.StartPos;
        desc.GlyphNum   = desc.Length;
        if (CorrectionLen > 0)
        {
            if (desc.ContainsPos(CorrectionPos))
            {
                if (desc.Offset >= 0)
                    desc.AdjStartPos += desc.Offset;
                else
                    desc.GlyphNum += CorrectionLen;
            }
            else if (desc.StartPos > CorrectionPos)
            {
                desc.AdjStartPos += CorrectionLen;
            }
        }
    }
}
}}}
}   // namespace ns_Scaleform_Render_Text_Highlighter_UpdateGlyphIndices
