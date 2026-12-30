// Functions of Scaleform/render/text/Text_LineBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <limits.h>
#include <math.h>
#include <string.h>
#include <stddef.h>
#include "shared/TargetStruct.h"

// @f4 0x1423e8f50  Scaleform/kernel/sf_alg.h:564
void Scaleform_Alg_LowerBoundSliced_LineBuffer_Line(void* apThis, int aiA, void* apB, void* apC, void* apD);

void Scaleform_Alg_LowerBound_LineBuffer_Line(void** apThis, void* apA, void* apB)
{
	Scaleform_Alg_LowerBoundSliced_LineBuffer_Line(apThis, 0, apThis[1], apA, apB);
}

// @f4 0x1423e8f70  Scaleform/kernel/sf_alg.h:564
class Obj
{
public:
    uint64_t Scaleform_Alg_LowerBoundSliced_float(int zero, void* field, void* a, void* b);
    uint64_t Scaleform_Alg_LowerBound_float(void* a, void* b);

    void* pad;
    void* field;
};

uint64_t Obj::Scaleform_Alg_LowerBound_float(void* a, void* b)
{
    return Scaleform_Alg_LowerBoundSliced_float(0, field, a, b);
}

// @f4 0x1423e8f90  Scaleform/kernel/sf_alg.h:515
namespace ns_Scaleform_Alg_LowerBoundSliced_LineBuffer_Line {
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

template <class T, int Stat>
struct AllocatorLH {};

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData {
    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class Data>
class ArrayBase : public Data
{
public:
};

template <class T, int Stat, class SizePolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Stat>, SizePolicy> >
{
public:
    const T& operator[](UPInt index) const { return this->Data[index]; }
};

namespace Render { namespace Text {
class LineBuffer { public: class Line; };
} }

namespace Alg {

// src: PC_PDB_2019 0x1423e8f90
template <class Array, class Value, class Less>
UPInt LowerBoundSliced(const Array& arr, UPInt start, UPInt end, const Value& val, Less less)
{
    SPInt len = end - start;
    SPInt half;
    SPInt middle;
    while (len > 0)
    {
        half = len >> 1;
        middle = start + half;
        if (less(arr[middle], val))
        {
            start = middle + 1;
            len = len - half - 1;
        }
        else
        {
            len = half;
        }
    }
    return start;
}

template UPInt LowerBoundSliced<ArrayLH<Render::Text::LineBuffer::Line*, 2, ArrayDefaultPolicy>, unsigned int, int (*)(const Render::Text::LineBuffer::Line*, int)>(const ArrayLH<Render::Text::LineBuffer::Line*, 2, ArrayDefaultPolicy>&, UPInt, UPInt, const unsigned int&, int (*)(const Render::Text::LineBuffer::Line*, int));

} }
}   // namespace ns_Scaleform_Alg_LowerBoundSliced_LineBuffer_Line

// @f4 0x1423e9030  Scaleform/kernel/sf_alg.h:515
extern "C" void* Scaleform_Alg_LowerBoundSliced_float(void* self, int64_t lo, int64_t hi, float* key, int (*cmp)(void*, float));

extern "C" void* Scaleform_Alg_LowerBoundSliced_float(void* self, int64_t lo, int64_t hi, float* key, int (*cmp)(void*, float))
{
    int64_t count = hi - lo;
    int64_t pos = lo;
    if (count > 0) {
        do {
            void** data = *reinterpret_cast<void***>(self);
            float k = *key;
            int64_t half = count >> 1;
            int64_t mid = half + pos;
            if (cmp(data[mid], k)) {
                pos = mid + 1;
                count = count + (-1 - half);
            } else {
                count = half;
            }
        } while (count > 0);
    }
    return reinterpret_cast<void*>(pos);
}

// @f4 0x1423e9190  Scaleform/render/text/Text_LineBuffer.h:334
// src: PC_PDB_2019 0x1423e9190 (declaration types; members are read and written at byte offsets)

uint64_t Scaleform_Render_Text_Highlighter_GetPosIterator(uint64_t, uint8_t*, uint64_t, uint64_t);
void Scaleform_Render_Text_LineBuffer_GlyphIterator_UpdateDesc(uint8_t*);

uint64_t Scaleform_Render_Text_LineBuffer_GlyphIterator_ctor_Highlighter(uint8_t* self, uint64_t pglyphs, uint32_t glyphsCount, uint64_t pfmtData, uint64_t highlighter, uint64_t lineStartPos)
{
    uint64_t l68[12];
    uint64_t posIterator;
    *(uint64_t*)(self + 0x30) = 0xffffffffffffffffull;
    *(uint64_t*)(self + 0x40) = 0xffffffffffffffffull;
    *(uint64_t*)(self + 0x38) = (uint64_t)0;
    *(uint64_t*)(self + 0x48) = (uint64_t)0;
    *(uint64_t*)(self + 0x50) = (uint64_t)0;
    *(uint64_t*)(self + 0x58) = (uint64_t)0;
    *(uint64_t*)(self + 0x60) = (uint64_t)0;
    ((uint8_t*)(self + 0x68))[0] = (uint8_t)0x0;
    *(uint64_t*)(self + 0x28) = (uint64_t)0;
    *(uint64_t*)(self + 0x20) = (uint64_t)0;
    *(uint64_t*)(self + 0x70) = (uint64_t)0;
    *(uint64_t*)(self + 0x78) = (uint64_t)0;
    *(uint64_t*)(self + 0x80) = (uint64_t)0;
    *(uint64_t*)(self + 0x88) = (uint64_t)0;
    *(uint64_t*)(self + 0x90) = (uint64_t)0;
    posIterator = Scaleform_Render_Text_Highlighter_GetPosIterator(highlighter, ((uint8_t*)l68), lineStartPos, 0xffffffffffffffffull);
    *(uint64_t*)(self + 0x18) = *(uint64_t*)((uint8_t*)(uint8_t*)posIterator);
    *(uint64_t*)(self + 0x20) = *(uint64_t*)((uint8_t*)(uint8_t*)posIterator + 0x8);
    *(uint64_t*)(self + 0x28) = *(uint64_t*)((uint8_t*)(uint8_t*)posIterator + 0x10);
    *(uint64_t*)(self + 0x30) = *(uint64_t*)((uint8_t*)(uint8_t*)posIterator + 0x18);
    *(uint64_t*)(self + 0x38) = *(uint64_t*)((uint8_t*)(uint8_t*)posIterator + 0x20);
    *(uint64_t*)(self + 0x40) = *(uint64_t*)((uint8_t*)(uint8_t*)posIterator + 0x28);
    *(uint64_t*)(self + 0x48) = *(uint64_t*)((uint8_t*)(uint8_t*)posIterator + 0x30);
    *(uint64_t*)(self + 0x50) = *(uint64_t*)((uint8_t*)(uint8_t*)posIterator + 0x38);
    *(uint32_t*)(self + 0x58) = *(uint32_t*)((uint8_t*)(uint8_t*)posIterator + 0x40);
    *(uint32_t*)(self + 0x5c) = *(uint32_t*)((uint8_t*)(uint8_t*)posIterator + 0x44);
    *(uint32_t*)(self + 0x60) = *(uint32_t*)((uint8_t*)(uint8_t*)posIterator + 0x48);
    *(uint32_t*)(self + 0x64) = *(uint32_t*)((uint8_t*)(uint8_t*)posIterator + 0x4c);
    ((uint8_t*)(self + 0x68))[0] = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)posIterator + 0x50);
    *(uint64_t*)(self + 0x8) = (pglyphs + ((uint64_t)glyphsCount * (uint64_t)8));
    *(uint64_t*)(self) = pglyphs;
    *(uint64_t*)(self + 0x10) = pfmtData;
    Scaleform_Render_Text_LineBuffer_GlyphIterator_UpdateDesc(self);
    return (uint64_t)self;
}

// @f4 0x1423e92e0  Scaleform/render/text/Text_LineBuffer.cpp:211
namespace ns_Scaleform_Render_Text_LineBuffer_ctor {
namespace Scaleform {

struct ArrayDefaultPolicy
{
    size_t Capacity;
    ArrayDefaultPolicy() : Capacity(0) {}
};

template <class T, unsigned Stat, class Policy>
class ArrayLH
{
    T* Data;
    size_t Size;
    Policy SizePolicy;

public:
    ArrayLH() : Data(0), Size(0) {}
};

namespace Render {

template <class T>
class Rect
{
    T x1, y1, x2, y2;

public:
    Rect() : x1(0), y1(0), x2(0), y2(0) {}

    void SetRect(T x, T y, T width, T height)
    {
        x1 = x;
        y1 = y;
        x2 = x + width;
        y2 = y + height;
    }
};

namespace Text {

class LineBuffer
{
    class Line;

    struct Geometry
    {
        char LayoutState[8];
        unsigned FirstVisibleLine;
        char ScrollState[12];
        Rect<float> VisibleRect;
        unsigned HScrollOffset;
        unsigned char Flags;

        Geometry() : FirstVisibleLine(0), HScrollOffset(0), Flags(0) {}
    };

    ArrayLH<Line*, 2, ArrayDefaultPolicy> Lines;
    Geometry Geom;
    char TextLayoutState[12];
    unsigned LastVisibleLine;

public:
    LineBuffer();
};
// src: PC_PDB_2019 0x1423e92e0
LineBuffer::LineBuffer()
{
    Geom.VisibleRect.SetRect(0, 0, 0, 0);
    LastVisibleLine = ~0u;
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Text_LineBuffer_ctor

// @f4 0x1423e9320  Scaleform/render/text/Text_LineBuffer.h:70
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields0And10And18And20And24(uint8_t* fields) {
    *reinterpret_cast<uint32_t*>(fields + 0) = 0;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
    *reinterpret_cast<uint64_t*>(fields + 24) = 0;
    *reinterpret_cast<uint32_t*>(fields + 32) = 0;
    fields[36] = 0;
    return fields;
}

// @f4 0x1423e9340
namespace ns_Scaleform_ArrayBase_dtor_LineBuffer {
class MemoryHeap
{
public:
    virtual void unknown000();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unknown048();
    virtual void unknown050();
    virtual void Realloc();
    virtual void Free(uint64_t value);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayBase_dtor_LineBuffer(const uint64_t& source)
{
    uint64_t value = source;
    Scaleform_Memory_pGlobalHeap->Free(value);
}
}   // namespace ns_Scaleform_ArrayBase_dtor_LineBuffer

// @f4 0x1423e9360
namespace ns_Scaleform_ArrayData_dtor_LineBuffer {
class MemoryHeap
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(uint64_t value);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayData_dtor_LineBuffer(const uint64_t& source)
{
    uint64_t value = source;
    Scaleform_Memory_pGlobalHeap->unknown060(value);
}
}   // namespace ns_Scaleform_ArrayData_dtor_LineBuffer

// @f4 0x1423e9380  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_LineBuffer {
class MemoryHeap
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(uint64_t value);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_dtor_LineBuffer(const uint64_t& source)
{
    uint64_t value = source;
    Scaleform_Memory_pGlobalHeap->unknown060(value);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_LineBuffer

// @f4 0x1423e93a0
namespace ns_Scaleform_ArrayLH_dtor_LineBuffer {
class MemoryHeap
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(uint64_t value);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayLH_dtor_LineBuffer(const uint64_t& source)
{
    uint64_t value = source;
    Scaleform_Memory_pGlobalHeap->unknown060(value);
}
}   // namespace ns_Scaleform_ArrayLH_dtor_LineBuffer

// @f4 0x1423e93c0  Scaleform/render/text/Text_LineBuffer.cpp:217
namespace ns_Scaleform_Render_Text_LineBuffer_dtor {
extern "C" void Scaleform_Render_Text_LineBuffer_RemoveLines(void* self, uint32_t a, uint32_t b);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Flags {
    uint8_t value;
    void Set(uint8_t mask) { value |= mask; }
};

struct LineBuffer {
    void* unk00;
    uint32_t unk08;
    uint8_t unk0c[0x38];
    Flags unk44;
};

extern "C" void Scaleform_Render_Text_LineBuffer_dtor(LineBuffer* self)
{
    self->unk44.Set(1);
    uint32_t count = self->unk08;
    Scaleform_Render_Text_LineBuffer_RemoveLines(self, 0, count);
    void* global = Scaleform_Memory_pGlobalHeap;
    void** vtbl = *reinterpret_cast<void***>(global);
    void* arg = self->unk00;
    reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(global, arg);
}
}   // namespace ns_Scaleform_Render_Text_LineBuffer_dtor

// @f4 0x1423e94d0  Scaleform/render/text/Text_LineBuffer.cpp:92
namespace ns_Scaleform_Render_Text_LineBuffer_GlyphIterator_operator_inc {
extern "C" bool Scaleform_Render_Text_HighlighterPosIterator_IsFinished(void* self);
extern "C" void Scaleform_Render_Text_HighlighterPosIterator_operator_add_assign(void* self, uint32_t count);
extern "C" void Scaleform_Render_Text_LineBuffer_GlyphIterator_UpdateDesc(void* self);

struct Cls {
    uint8_t* unk00;
    uint8_t* unk08;
    uint8_t unk10[8];
    uint8_t unk18[0x7c];
    uint32_t unk94;
};

extern "C" void Scaleform_Render_Text_LineBuffer_GlyphIterator_operator_inc(Cls* self)
{
    uint8_t* rcx = self->unk00;
    if (rcx != nullptr && rcx < self->unk08) {
        if (self->unk94 == 0) {
            self->unk94 = static_cast<uint32_t>(*reinterpret_cast<uint16_t*>(rcx + 4)) >> 0xc;
        }
        uint8_t* rax = rcx + 8;
        self->unk00 = rax;
        if ((*reinterpret_cast<uint16_t*>(rax + 4) & 0xf000U) > 0 && self->unk94 > 0) {
            if (!Scaleform_Render_Text_HighlighterPosIterator_IsFinished(&self->unk18)) {
                Scaleform_Render_Text_HighlighterPosIterator_operator_add_assign(&self->unk18, self->unk94);
                self->unk94 = 0;
            }
        }
        Scaleform_Render_Text_LineBuffer_GlyphIterator_UpdateDesc(self);
    }
}
}   // namespace ns_Scaleform_Render_Text_LineBuffer_GlyphIterator_operator_inc

// @f4 0x1423e95e0  Scaleform/render/text/Text_LineBuffer.cpp:26
namespace ns_Scaleform_Render_Text_LineBuffer_TextLineAllocator_AllocLine {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_LineBuffer.cpp (AllocLine), Text_LineBuffer.h (Line, LineData8, LineData32)
// Scaleform licence: Use of this software is subject to the Autodesk license agreement supplied with the SDK.

namespace Scaleform {
namespace Render {
namespace Text {

struct HeapAllocInfo {
    int32_t flags;
};

class IMemoryHeap {
public:
    virtual void* Allocate(size_t size, uint32_t alignment);
    virtual void* Reallocate(void* memory, size_t size, uint32_t alignment);
    virtual size_t GetSize();
    virtual size_t GetFreeSize();
    virtual size_t GetLargestFreeBlock();
    virtual size_t GetTotalFreeSize();
    virtual void SetFull();
    virtual void ClearFull();
    virtual const char* GetName();
    virtual void SetName(const char* name);
    virtual void* GetHandle();
    virtual void* GetParent();
    virtual void Free(void* memory);
    virtual void* Slot68();
    virtual void* AllocAutoHeap(const void* owner, size_t size, HeapAllocInfo* info);
};

extern IMemoryHeap* Scaleform_Memory_pGlobalHeap;

class LineBuffer
{
public:
    enum LineType
    {
        Line8,
        Line32
    };

    struct LineData32
    {
        uint32_t GlyphsCount;
        uint32_t TextPos;
        int32_t OffsetX, OffsetY;
        uint32_t Width, Height;
        uint32_t ParagraphId;
        uint32_t TextLength;
        uint16_t ParagraphModId;
        uint16_t BaseLineOffset;
        int16_t Leading;

        void Init()
        {
            GlyphsCount = 0;
            TextPos = 0;
            BaseLineOffset = 0;
            Leading = 0;
            OffsetX = OffsetY = 0;
            Width = Height = 0;
            TextLength = 0;
        }
    };

    struct LineData8
    {
        uint32_t ParagraphId;
        uint32_t TextPosAndLength;
        int32_t OffsetX, OffsetY;
        uint16_t Width, Height;
        uint16_t ParagraphModId;
        uint16_t BaseLineOffset;
        uint8_t GlyphsCount;
        int8_t Leading;

        void Init()
        {
            GlyphsCount = 0;
            TextPosAndLength = 0;
            BaseLineOffset = 0;
            Leading = 0;
            OffsetX = OffsetY = 0;
            Width = Height = 0;
        }
    };

    class Line
    {
        uint32_t MemSize;
        enum Flags
        {
            Flags_Data8         = 0x80000000u,
            Flags_Initialized   = 0x40000000u,
            Flags_RightToLeft   = 0x20000000u,

            Mask_MemSize        = 0x07FFFFFFu,
            Shift_MemSize       = 0,

            Mask_Alignment      = 0x3,
            Shift_Alignment     = 27
        };
        union
        {
            LineData32  Data32;
            LineData8   Data8;
        };

    public:
        void InitLine8()  { MemSize &= Mask_MemSize; MemSize |= Flags_Data8; MemSize |= Flags_Initialized;  Data8.Init(); }
        void InitLine32() { MemSize &= Mask_MemSize; MemSize |= Flags_Initialized; Data32.Init(); }
        void SetMemSize(unsigned len)
        {
            MemSize =
                (MemSize & (~(Mask_MemSize << Shift_MemSize))) |
                ((len & Mask_MemSize) << Shift_MemSize);
        }
    };

    class TextLineAllocator
    {
    public:
        Line* AllocLine(unsigned size, LineBuffer::LineType lineType);
    };
};

LineBuffer::Line* LineBuffer::TextLineAllocator::AllocLine(unsigned size, LineBuffer::LineType lineType)
{
    Line* pline = (Line*)Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, size, 0);
    pline->SetMemSize(size);
    if (lineType == Line8)
        pline->InitLine8();
    else
        pline->InitLine32();
    return pline;
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Text_LineBuffer_TextLineAllocator_AllocLine

// @f4 0x1423e9670  Scaleform/render/text/Text_LineBuffer.h:740
namespace ns_Scaleform_Render_Text_LineBuffer_Line_Begin_Highlighter {
namespace Scaleform {
namespace Render {
namespace Text {

class Highlighter {};

class LineBuffer {
public:
    union FormatDataEntry {
        unsigned long long raw;
    };

    class GlyphIterator {
    public:
        unsigned char pad[0x40];
        GlyphIterator(void* pglyphs, unsigned int numGlyphs, FormatDataEntry* pfmtData);
        GlyphIterator(void* pglyphs, unsigned int numGlyphs, FormatDataEntry* pfmtData, const Highlighter& highlighter, unsigned long long lineStartPos);
    };

    struct LineData8 {
        unsigned int Pad0 : 31;
        unsigned int IsData8Flag : 1;
        unsigned int Pad4;
        unsigned int TextPos;
        unsigned char PadC[0x10];
        unsigned char NumGlyphs; // +0x1c
        unsigned char Pad1D;
        unsigned char Glyphs[1]; // +0x1e
    };

    struct LineData32 {
        unsigned int Pad0 : 31;
        unsigned int IsData8Flag : 1;
        unsigned int NumGlyphs;  // +0x04
        unsigned int TextPos;    // +0x08
        unsigned char PadC[0x1e];
        unsigned char Glyphs[1]; // +0x2a
    };

    class Line {
    public:
        union {
            LineData8 Data8;
            LineData32 Data32;
        };

        bool IsData8() const { return Data8.IsData8Flag != 0; }

        unsigned int GetNumGlyphs() const {
            return IsData8() ? static_cast<unsigned int>(Data8.NumGlyphs) : Data32.NumGlyphs;
        }

        void* GetGlyphs() const {
            return IsData8() ? const_cast<unsigned char*>(Data8.Glyphs) : const_cast<unsigned char*>(Data32.Glyphs);
        }

        unsigned int GetTextPos() const {
            if (IsData8()) {
                unsigned int pos = Data8.TextPos & 0xffffffu;
                return (pos == 0xffffffu) ? ~0u : pos;
            }
            return Data32.TextPos;
        }

        FormatDataEntry* GetFormatData() const {
            unsigned char* p = static_cast<unsigned char*>(GetGlyphs()) + static_cast<unsigned long long>(GetNumGlyphs()) * 8;
            unsigned long long aligned = (reinterpret_cast<unsigned long long>(p) + 7) & ~7ull;
            unsigned long long delta = aligned - reinterpret_cast<unsigned long long>(p);
            return reinterpret_cast<FormatDataEntry*>(p + delta);
        }

        GlyphIterator Begin(const Highlighter* phighlighter) const;
    };
};

LineBuffer::GlyphIterator LineBuffer::Line::Begin(const Highlighter* phighlighter) const {
    if (phighlighter)
        return GlyphIterator(GetGlyphs(), GetNumGlyphs(), GetFormatData(), *phighlighter, GetTextPos());
    return GlyphIterator(GetGlyphs(), GetNumGlyphs(), GetFormatData());
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Text_LineBuffer_Line_Begin_Highlighter

// @f4 0x1423e97d0  Scaleform/render/text/Text_LineBuffer.cpp:240
// Byte offset of the index's slot past a header.
uint64_t Scaleform_Render_Text_LineBuffer_CalcLineSize(uint32_t count, uint32_t index, int wide)
{
    uint32_t size = count * 8 + 0xb + (wide == 0 ? 0x1a : 0x26);
    return ((uint64_t)size & ~7u) + (uint64_t)index * 8;
}

// @f4 0x1423e9800  Scaleform/kernel/sf_array.h:457
namespace ns_Scaleform_ArrayBase_Clear_LineBuffer {
struct MemoryHeap
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* pointer);
};

struct Object
{
    void* pointer;
    uint64_t unknown008;
    uint64_t unknown010;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayBase_Clear_LineBuffer(Object* object)
{
    if (object->unknown008 <= 0ull || (object->unknown010 & ~1ull) <= 0ull)
    {
        object->unknown008 = 0ull;
        return;
    }
    if (object->pointer != NULL)
    {
        Scaleform_Memory_pGlobalHeap->unknown060(object->pointer);
        object->pointer = NULL;
    }
    object->unknown010 = 0ull;
    object->unknown008 = 0ull;
}
}   // namespace ns_Scaleform_ArrayBase_Clear_LineBuffer

// @f4 0x1423ea7d0  Scaleform/render/text/Text_LineBuffer.cpp:353
namespace ns_Scaleform_Render_Text_LineBuffer_FindLineAtOffset {
// src: PC_PDB_2019 0x1423ea7d0 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, template arguments, helpers)
namespace Scaleform
{
    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Id>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (members)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, operator[])
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        const T& operator[](unsigned __int64 index) const { return Data.Data[index]; }
        T& operator[](unsigned __int64 index) { return Data.Data[index]; }

        ArrayData<T, Allocation, Sizing> Data;
    };

    template <class T, int Id, class Sizing>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Id>, Sizing> >
    {
    };

    namespace Alg
    {
        // a binary search for the first element of [start, end) that is not less than the value
        template <class List, class Item, class Compare>
        unsigned __int64 LowerBoundSliced(const List& list, unsigned __int64 start, unsigned __int64 end,
                                          const Item& value, Compare less)
        {
            __int64 first = static_cast<__int64>(start);
            __int64 count = static_cast<__int64>(end - start);
            while (count > 0)
            {
                __int64 half = count >> 1;
                __int64 middle = first + half;
                if (less(list[middle], value))
                {
                    first = middle + 1;
                    count = count - half - 1;
                }
                else
                {
                    count = half;
                }
            }
            return static_cast<unsigned __int64>(first);
        }

        // the same search over the whole list
        template <class List, class Item, class Compare>
        unsigned __int64 LowerBound(const List& list, const Item& value, Compare less)
        {
            return LowerBoundSliced(list, 0, list.GetSize(), value, less);
        }
    }

    namespace Render
    {
        // src: PDB 1.10.155 (members)
        template <class T>
        class Point
        {
        public:
            T x;
            T y;
        };

        namespace Text
        {
            class Highlighter;

            // src: PDB 1.10.155 (members, IsStaticText)
            struct LineBufferGeometry
            {
                bool IsStaticText() const { return (Flags & 4) != 0; }   // the static-text bit

                unsigned int FirstVisibleLinePos;
                uint8_t unknown004[0x20];
                unsigned char Flags;
                uint8_t unknown025[0xb];
            };

            // src: PDB 1.10.155 (members, nested types, helpers)
            class LineBuffer
            {
            public:
                // src: PDB 1.10.155 (members, GetWidth, GetHeight, GetOffsetX, GetOffsetY, GetLeading)
                struct LineData32
                {
                    int GetLeading() const { return int(Leading); }
                    int GetWidth() const { return int(Width); }
                    int GetHeight() const { return int(Height); }
                    int GetOffsetX() const { return OffsetX; }
                    int GetOffsetY() const { return OffsetY; }

                    unsigned long GlyphsCount;
                    unsigned long TextPos;
                    long OffsetX;
                    long OffsetY;
                    unsigned long Width;
                    unsigned long Height;
                    unsigned long ParagraphId;
                    unsigned long TextLength;
                    unsigned short ParagraphModId;
                    unsigned short BaseLineOffset;
                    short Leading;
                };

                // src: PDB 1.10.155 (members, GetWidth, GetHeight, GetOffsetX, GetOffsetY, GetLeading)
                struct LineData8
                {
                    int GetLeading() const { return int(Leading); }
                    int GetWidth() const { return int(Width); }
                    int GetHeight() const { return int(Height); }
                    int GetOffsetX() const { return OffsetX; }
                    int GetOffsetY() const { return OffsetY; }

                    unsigned long ParagraphId;
                    unsigned long TextPosAndLength;
                    long OffsetX;
                    long OffsetY;
                    unsigned short Width;
                    unsigned short Height;
                    unsigned short ParagraphModId;
                    unsigned short BaseLineOffset;
                    unsigned char GlyphsCount;
                    char Leading;
                };

                // src: PDB 1.10.155 (members, IsData8 and the getters that pick the line's format)
                class Line
                {
                public:
                    bool IsData8() const { return (MemSize & 0x80000000u) != 0; }   // the short-format bit

                    int GetLeading() const { return IsData8() ? Data8.GetLeading() : Data32.GetLeading(); }
                    int GetWidth() const { return IsData8() ? Data8.GetWidth() : Data32.GetWidth(); }
                    int GetHeight() const { return IsData8() ? Data8.GetHeight() : Data32.GetHeight(); }
                    int GetOffsetX() const { return IsData8() ? Data8.GetOffsetX() : Data32.GetOffsetX(); }
                    int GetOffsetY() const { return IsData8() ? Data8.GetOffsetY() : Data32.GetOffsetY(); }

                    unsigned long MemSize;
                    union
                    {
                        LineData32 Data32;
                        LineData8 Data8;
                        uint8_t unknown000[0x28];
                    };
                };

                // src: PDB 1.10.155 (Compare, Less)
                struct LineYOffsetComparator
                {
                    static int Compare(const Line* line, float offsetY)
                    {
                        float top = (float)line->GetOffsetY();
                        if (offsetY >= top && offsetY < top + line->GetHeight() + line->GetLeading())
                        {
                            return 0;
                        }
                        return int(top - offsetY);
                    }
                    static int Less(const Line* line, float offsetY)
                    {
                        return Compare(line, offsetY) < 0;
                    }
                };

                // src: PDB 1.10.155 (members, constructors)
                class Iterator
                {
                    friend class LineBuffer;

                    Iterator(LineBuffer& buffer, unsigned int pos, float offsetY = 0)
                        : pLineBuffer(&buffer), pHighlight(0), CurrentPos(pos), YOffset(offsetY),
                          StaticText(buffer.IsStaticText())
                    {
                    }

                public:
                    Iterator() : pLineBuffer(0), pHighlight(0), CurrentPos(0), YOffset(0), StaticText(false) {}
                    Iterator(const Iterator& other)
                        : pLineBuffer(other.pLineBuffer), pHighlight(other.pHighlight), CurrentPos(other.CurrentPos),
                          YOffset(other.YOffset), StaticText(other.StaticText)
                    {
                    }

                private:
                    LineBuffer* pLineBuffer;
                    const Highlighter* pHighlight;
                    unsigned int CurrentPos;
                    float YOffset;
                    bool StaticText;
                };

                bool IsStaticText() const { return Geom.IsStaticText(); }

                Iterator FindLineAtOffset(const Point<float>& p);

                ArrayLH<Line*, 2, ArrayDefaultPolicy> Lines;
                uint8_t unknown018[0x8];
                LineBufferGeometry Geom;
                uint8_t unknown050[0x10];
            };

            LineBuffer::Iterator LineBuffer::FindLineAtOffset(const Point<float>& p)
            {
                if (Lines.GetSize() > 0)
                {
                    unsigned __int64 i = Alg::LowerBound(Lines, p.y, LineYOffsetComparator::Less);
                    if (i == Lines.GetSize())
                    {
                        --i;
                    }
                    Line* line = Lines[(unsigned int)i];
                    int firstOffsetY = line->GetOffsetY();
                    while (line)
                    {
                        if (p.y >= line->GetOffsetY() &&
                            p.y < line->GetOffsetY() + line->GetHeight() + line->GetLeading())
                        {
                            if (p.x >= line->GetOffsetX() && p.x < line->GetOffsetX() + line->GetWidth())
                            {
                                return Iterator(*this, (unsigned int)i);
                            }
                            if (++i == Lines.GetSize())
                            {
                                break;
                            }
                            line = Lines[(unsigned int)i];
                            if (line->GetOffsetY() != firstOffsetY)
                            {
                                break;
                            }
                        }
                        else
                        {
                            break;
                        }
                    }
                }
                return Iterator();
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_Text_LineBuffer_FindLineAtOffset

// @f4 0x1423ea9b0  Scaleform/render/text/Text_LineBuffer.cpp:337
namespace ns_Scaleform_Render_Text_LineBuffer_FindLineAtYOffset {
namespace Scaleform
{
    typedef ptrdiff_t SPInt;
    typedef size_t UPInt;

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template <class T, int SID, class SizePolicy>
    class ArrayLH
    {
    public:
        T* Data;
        UPInt Size;
        SizePolicy Policy;
        UPInt AllocatorPad;

        UPInt GetSize() const { return Size; }
        T& operator[](UPInt index) { return Data[index]; }
        const T& operator[](UPInt index) const { return Data[index]; }
    };

    namespace Render
    {
        namespace Text
        {
            class Highlighter;

            struct LineBufferGeometry
            {
                uint64_t field00;
                uint64_t field08;
                uint64_t field10;
                uint64_t field18;
                uint32_t field20;
                uint8_t Flags; // +0x24 -> +0x44 in LineBuffer
                uint8_t pad25;
                uint16_t pad26;
                uint64_t field28;
            };

            class LineBuffer
            {
            public:
                struct LineData8
                {
                    uint32_t MemSize;       // +0x00
                    uint32_t field04;       // +0x04
                    uint64_t field08;       // +0x08
                    int32_t OffsetY;        // +0x10
                    uint16_t Width;         // +0x14
                    uint16_t Height;        // +0x16
                    uint32_t TextPos;       // +0x18
                    uint8_t TextLength;     // +0x1c
                    int8_t Leading;         // +0x1d
                };

                struct LineData32
                {
                    uint32_t MemSize;       // +0x00
                    uint32_t field04;       // +0x04
                    uint64_t field08;       // +0x08
                    int32_t OffsetY;        // +0x10
                    uint32_t Width;         // +0x14
                    uint32_t Height;        // +0x18
                    uint32_t TextPos;       // +0x1c
                    uint32_t TextLength;    // +0x20
                    uint32_t BaseLineOffset;// +0x24
                    int16_t Leading;        // +0x28
                };

                class Line
                {
                public:
                    union
                    {
                        LineData8 Data8;
                        LineData32 Data32;
                    };

                    bool IsData8() const { return (Data8.MemSize & 0x80000000u) != 0; }
                    int32_t GetOffsetY() const { return IsData8() ? Data8.OffsetY : Data32.OffsetY; }
                    int32_t GetHeight() const { return IsData8() ? static_cast<int32_t>(Data8.Height) : static_cast<int32_t>(Data32.Height); }
                    int32_t GetLeading() const { return IsData8() ? static_cast<int32_t>(Data8.Leading) : static_cast<int32_t>(Data32.Leading); }
                };

                struct TextLineAllocator
                {
                    uint32_t AllocatorData;
                };

                class Iterator
                {
                public:
                    LineBuffer* pLineBuffer;        // +0x00
                    const Highlighter* pHighlight;  // +0x08
                    unsigned int CurrentPos;        // +0x10
                    float YOffset;                  // +0x14
                    bool StaticText;                // +0x18

                    Iterator()
                        : pLineBuffer(0)
                        , pHighlight(0)
                        , CurrentPos(0)
                        , YOffset(0.0f)
                        , StaticText(false)
                    {
                    }

                    Iterator(LineBuffer& lineBuffer, unsigned int pos, float yOffset)
                        : pLineBuffer(&lineBuffer)
                        , pHighlight(0)
                        , CurrentPos(pos)
                        , YOffset(yOffset)
                        , StaticText(lineBuffer.IsStaticText())
                    {
                    }
                };

                ArrayLH<Line*, 2, ArrayDefaultPolicy> Lines; // +0x00
                LineBufferGeometry Geom;                     // +0x20
                TextLineAllocator LineAllocator;             // +0x50
                unsigned int LastHScrollOffset;              // +0x54

                bool IsStaticText() const { return (Geom.Flags & 4) != 0; }

                Iterator FindLineAtYOffset(float yoff);
            };

            struct LineYOffsetComparator
            {
                static int Compare(const LineBuffer::Line* p1, float yoff)
                {
                    float y = static_cast<float>(p1->GetOffsetY());
                    if (yoff >= y && yoff < y + static_cast<float>(p1->GetHeight()) + static_cast<float>(p1->GetLeading()))
                    {
                        return 0;
                    }
                    return static_cast<int>(y - yoff);
                }

                static bool Less(const LineBuffer::Line* p1, float yoff)
                {
                    return Compare(p1, yoff) < 0;
                }
            };

            // src: PC_PDB_2019 0x1423ea9b0
            LineBuffer::Iterator LineBuffer::FindLineAtYOffset(float yoff)
            {
                if (Lines.GetSize() > 0)
                {
                    SPInt len = static_cast<SPInt>(Lines.GetSize());
                    UPInt first = 0;
                    while (len > 0)
                    {
                        SPInt half = len >> 1;
                        UPInt middle = first + half;
                        if (LineYOffsetComparator::Less(Lines[middle], yoff))
                        {
                            first = middle + 1;
                            len = len - half - 1;
                        }
                        else
                        {
                            len = half;
                        }
                    }

                    if (first == Lines.GetSize())
                    {
                        --first;
                    }

                    Line* pline = Lines[static_cast<unsigned int>(first)];
                    if (yoff >= static_cast<float>(pline->GetOffsetY()) &&
                        yoff < static_cast<float>(pline->GetOffsetY() + pline->GetHeight() + pline->GetLeading()))
                    {
                        return Iterator(*this, static_cast<unsigned int>(first), 0.0f);
                    }
                }
                return Iterator();
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_Text_LineBuffer_FindLineAtYOffset

// @f4 0x1423eab20  Scaleform/render/text/Text_LineBuffer.cpp:322
namespace ns_Scaleform_Render_Text_LineBuffer_FindLineByTextPos {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_LineBuffer.cpp, LineBuffer::FindLineByTextPos
// src: PC_PDB_2019 0x1423eab20

namespace Scaleform {

typedef size_t UPInt;
typedef ptrdiff_t SPInt;
typedef unsigned int UInt32;
typedef int SInt32;
typedef unsigned short UInt16;
typedef short SInt16;
typedef unsigned char UInt8;
typedef signed char SInt8;

namespace Alg
{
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
}

namespace Render {

template<class T> class __declspec(align(16)) Rect
{
public:
    T c[4];
};
typedef Rect<float> RectF;

namespace Text {

struct LineBufferGeometry
{
    unsigned    FirstVisibleLinePos;
    RectF       VisibleRect;
    unsigned    HScrollOffset;
    enum
    {
        Flag_InvalidCache       = 0x01,
        Flag_BatchHasUnderline  = 0x02,
        Flag_StaticText         = 0x04
    };
    UInt8    Flags;

    bool IsStaticText() const       { return (Flags & Flag_StaticText) != 0; }
};

class LineBuffer
{
public:
    struct LineData32
    {
        UInt32                  GlyphsCount;
        UInt32                  TextPos;
        SInt32                  OffsetX, OffsetY;
        UInt32                  Width, Height;
        UInt32                  ParagraphId;
        UInt32                  TextLength;
        UInt16                  ParagraphModId;
        UInt16                  BaseLineOffset;
        SInt16                  Leading;

        unsigned GetTextPos() const         { return TextPos; }
        unsigned GetTextLength() const { return TextLength; }
    };
    struct LineData8
    {
        UInt32  ParagraphId;
        UInt32  TextPosAndLength;
        SInt32  OffsetX, OffsetY;
        UInt16  Width, Height;
        UInt16  ParagraphModId;
        UInt16  BaseLineOffset;
        UInt8   GlyphsCount;
        SInt8   Leading;
        enum
        {
            Mask_TextPos = 0xFFFFFFu,
            Shift_TextPos = 0,

            Mask_TextLength = 0xFF,
            Shift_TextLength = 24
        };
        unsigned GetTextPos() const
        {
            unsigned v = (TextPosAndLength >> Shift_TextPos) & Mask_TextPos;
            return (v == Mask_TextPos) ? ~0u : v;
        }
        unsigned GetTextLength() const { return (TextPosAndLength >> Shift_TextLength) & Mask_TextLength; }
    };

    class Line
    {
        UInt32 MemSize;
        enum Flags
        {
            Flags_Data8         = 0x80000000u,
            Flags_Initialized   = 0x40000000u,
            Flags_RightToLeft   = 0x20000000u,

            Mask_MemSize        = 0x07FFFFFFu,
            Shift_MemSize       = 0,

            Mask_Alignment      = 0x3,
            Shift_Alignment     = 27
        };
        union
        {
            LineData32  Data32;
            LineData8   Data8;
        };
    public:
        inline bool IsData8() const  { return (MemSize & Flags_Data8) != 0; }
        inline bool IsData32() const { return !IsData8(); }

        unsigned GetTextPos() const
        {
            return IsData8() ? Data8.GetTextPos() : Data32.GetTextPos();
        }
        unsigned GetTextLength() const
        {
            return IsData8() ? Data8.GetTextLength() : Data32.GetTextLength();
        }
    };

    template<class T> class ArrayLH
    {
    public:
        T*    Data;
        UPInt Size;
        UPInt Policy;
        UPInt GetSize() const { return Size; }
        T& operator[](UPInt index) const { return Data[index]; }
    };

    class Iterator
    {
        friend class LineBuffer;

        LineBuffer*         pLineBuffer;
        const void*         pHighlight;
        unsigned            CurrentPos;
        float               YOffset;
        bool                StaticText;

        Iterator(LineBuffer& lb, unsigned pos, float yoffset = 0):
            pLineBuffer(&lb), pHighlight(0), CurrentPos(pos), YOffset(yoffset), StaticText(lb.IsStaticText()) {}
    public:
        Iterator():pLineBuffer(0), pHighlight(0), CurrentPos(0), YOffset(0), StaticText(false) {}
        Iterator(const Iterator& it):
            pLineBuffer(it.pLineBuffer), pHighlight(it.pHighlight), CurrentPos(it.CurrentPos), YOffset(it.YOffset),
            StaticText(it.StaticText) {}
    };

    struct LineIndexComparator
    {
        static int Compare(const Line* p1, int index)
        {
            int si1 = p1->GetTextPos();
            if (index >= si1 && index < (int)(si1 + p1->GetTextLength()))
                return 0;
            return si1 - index;
        }
        static int Less(const Line* p1, int index)
        {
            return Compare(p1, index) < 0;
        }
    };

    ArrayLH<Line*>      Lines;
    char                pad[8];
    LineBufferGeometry  Geom;
    UInt32              LineAllocator;
    UInt32              LastHScrollOffset;

    bool IsStaticText() const { return Geom.IsStaticText(); }

    Iterator FindLineByTextPos(UPInt textPos);
};

LineBuffer::Iterator LineBuffer::FindLineByTextPos(UPInt textPos)
{
    if (Lines.GetSize() > 0)
    {
        UPInt i = Alg::LowerBound(Lines, (unsigned)textPos, LineIndexComparator::Less);
        if (i == Lines.GetSize())
            --i;
        Line* pline = Lines[(unsigned)i];
        unsigned lineTextPos = pline->GetTextPos();
        if (textPos >= lineTextPos && textPos <= lineTextPos + pline->GetTextLength())
            return Iterator(*this, (unsigned)i);
    }
    return Iterator();
}

}}}
}   // namespace ns_Scaleform_Render_Text_LineBuffer_FindLineByTextPos

// @f4 0x1423eac70  Scaleform/render/text/Text_LineBuffer.cpp:38
namespace ns_Scaleform_Render_Text_LineBuffer_TextLineAllocator_FreeLine {
struct MemoryHeap
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void Free(void* block); // slot 12
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_Render_Text_LineBuffer_Line_Release(void* block);

struct TextLineAllocator
{
    void Scaleform_Render_Text_LineBuffer_TextLineAllocator_FreeLine(void* block);
};

// Destroys the block, then returns it to the allocator.
void TextLineAllocator::Scaleform_Render_Text_LineBuffer_TextLineAllocator_FreeLine(void* ptr)
{
    if (ptr)
    {
        Scaleform_Render_Text_LineBuffer_Line_Release(ptr);
        Scaleform_Memory_pGlobalHeap->Free(ptr);
    }
}
}   // namespace ns_Scaleform_Render_Text_LineBuffer_TextLineAllocator_FreeLine

// @f4 0x1423eacb0  Scaleform/render/text/Text_LineBuffer.cpp:174
// Record header: the top bit of the first word selects the short layout
// (byte count at +0x1c, items from +0x1e) or the long one (dword count at +0x04, items from +0x2a).
struct PackedRecord {
    uint32_t unk00 : 31;
    uint32_t isShort : 1;  // bit 31
    uint32_t longCount;    // +0x04
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint8_t shortCount;    // +0x1c
    uint8_t unk1D;
    uint8_t shortItems[12];  // +0x1e
    uint8_t longItems[6];    // +0x2a

    bool IsShort() const { return isShort; }
    uint8_t* GetItems() { return IsShort() ? shortItems : longItems; }
    static void* AlignUp(uintptr_t address) { return reinterpret_cast<void*>((address + 7) & ~static_cast<uintptr_t>(7)); }
    void* Scaleform_Render_Text_LineBuffer_Line_GetFormatData();
};

// Returns the 8-byte aligned end of the record's item table.
void* PackedRecord::Scaleform_Render_Text_LineBuffer_Line_GetFormatData() {
    uint8_t* start = GetItems();
    if (IsShort())
        return AlignUp(reinterpret_cast<uintptr_t>(reinterpret_cast<uint64_t*>(start) + shortCount));
    return AlignUp(reinterpret_cast<uintptr_t>(reinterpret_cast<uint64_t*>(start) + longCount));
}

// @f4 0x1423eacf0  Scaleform/render/text/Text_LineBuffer.cpp:222
namespace ns_Scaleform_Render_Text_LineBuffer_GetLine {
struct LineBuffer
{
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10[0x34];
    uint8_t unk44;
};

extern "C" uint64_t Scaleform_Render_Text_LineBuffer_GetLine(LineBuffer* self, uint32_t lineIdx)
{
    if (lineIdx >= self->unk08)
    {
        return 0;
    }

    uint64_t* array = (uint64_t*)self->unk00;
    uint64_t value = array[lineIdx];
    self->unk44 |= 1;
    return value;
}
}   // namespace ns_Scaleform_Render_Text_LineBuffer_GetLine

// @f4 0x1423ead10  Scaleform/render/text/Text_LineBuffer.cpp:231

extern "C" uint64_t Scaleform_Render_Text_LineBuffer_GetLine_2(TargetStruct* self, uint32_t index)
{
    if (index >= self->unk08)
    {
        return 0;
    }

    uint64_t* array = (uint64_t*)self->unk00;
    return array[index];
}

// @f4 0x1423ead30  Scaleform/render/text/Text_LineBuffer.cpp:453
namespace ns_Scaleform_Render_Text_LineBuffer_GetMinLineHeight {
namespace Scaleform {
namespace Render {
namespace Text {
class LineBuffer {
public:
    class Line {
    public:
        uint32_t sizeAndFlags;
        union {
            struct { uint8_t pad04[0x12]; uint16_t height; } compactLine;
            struct { uint8_t pad04[0x14]; int height; } fullLine;
        };
        enum { Compact = 1 };
        uint8_t HeaderFlags() const { return static_cast<uint8_t>(sizeAndFlags >> 31); }
        bool IsCompact() const { return (HeaderFlags() & Compact) != 0; }
        int GetHeight() const { return IsCompact() ? compactLine.height : fullLine.height; }
    };

    struct LineArray {
        Line** data;
        size_t size;
        size_t GetSize() const { return size; }
        Line* operator[](size_t index) const { return data[index]; }
    } Lines;
    uint8_t pad10[0x34];
    uint8_t geometryFlags;

    class Iterator {
    public:
        Iterator(const LineBuffer* buffer, unsigned int index)
            : buffer(buffer), context(0), index(index), offset(0), isStatic((buffer->geometryFlags & 4) != 0)
        {}
        bool IsFinished() const {
            return !buffer || index >= buffer->Lines.GetSize() || static_cast<int>(index) < 0;
        }
        Line* operator->() const { return buffer->Lines[index]; }
        Iterator& operator++() {
            if (index < buffer->Lines.size)
                ++index;
            return *this;
        }
        const LineBuffer* buffer;
        const void* context;
        unsigned int index;
        float offset;
        bool isStatic;
    };
    Iterator Begin() const { return Iterator(this, 0); }
    unsigned int GetSize() const { return static_cast<unsigned int>(Lines.GetSize()); }
    int GetMinLineHeight() const;
};

template<class T>
inline T Minimum(T candidate, const T& current)
{
    if (candidate < current)
        return candidate;
    return current;
}

// src: PC_PDB_2019 0x1423ead30
int LineBuffer::GetMinLineHeight() const
{
    if (GetSize() == 0)
        return 0;
    int minHeight = INT_MAX;
    for (Iterator it = Begin(); !it.IsFinished(); ++it) {
        minHeight = Minimum(it->GetHeight(), minHeight);
    }
    return minHeight;
}
}}}
}   // namespace ns_Scaleform_Render_Text_LineBuffer_GetMinLineHeight

// @f4 0x1423ead90  Scaleform/render/text/Text_LineBuffer.h:371
namespace ns_Scaleform_Render_Text_LineBuffer_GlyphIterator_GetSelectionColor {
// A four-byte value returned through memory.
struct Value
{
    Value(const Value& other) : value(other.value) {}

    uint32_t value;
};

struct GlyphIterator
{
    Value Scaleform_Render_Text_LineBuffer_GlyphIterator_GetSelectionColor() const;

    uint8_t unk00[0x7C];
    Value value; // 0x7C
};

// Returns a copy of the value.
Value GlyphIterator::Scaleform_Render_Text_LineBuffer_GlyphIterator_GetSelectionColor() const
{
    return value;
}
}   // namespace ns_Scaleform_Render_Text_LineBuffer_GlyphIterator_GetSelectionColor

// @f4 0x1423eada0  Scaleform/render/text/Text_LineBuffer.h:368
namespace ns_Scaleform_Render_Text_LineBuffer_GlyphIterator_GetUnderlineColor {
// A four-byte value returned through memory.
struct Value
{
    Value(const Value& other) : value(other.value) {}

    uint32_t value;
};

struct GlyphIterator
{
    Value Scaleform_Render_Text_LineBuffer_GlyphIterator_GetUnderlineColor() const;

    uint8_t unk00[0x78];
    Value value; // 0x78
};

// Returns a copy of the value.
Value GlyphIterator::Scaleform_Render_Text_LineBuffer_GlyphIterator_GetUnderlineColor() const
{
    return value;
}
}   // namespace ns_Scaleform_Render_Text_LineBuffer_GlyphIterator_GetUnderlineColor

// @f4 0x1423eadb0  Scaleform/render/text/Text_LineBuffer.h:369
namespace ns_Scaleform_Render_Text_LineBuffer_GlyphIterator_GetUnderlineStyle {
struct GlyphIterator {
    char m_pad[0x90];
    int m_value;
    int GetUnderlineStyle();
};

int GlyphIterator::GetUnderlineStyle() { return m_value; }
}   // namespace ns_Scaleform_Render_Text_LineBuffer_GlyphIterator_GetUnderlineStyle

// @f4 0x1423eadc0  Scaleform/render/text/Text_LineBuffer.cpp:278
namespace ns_Scaleform_Render_Text_LineBuffer_GetVScrollOffsetInFixp {
namespace Scaleform {
namespace Render {
namespace Text {
class LineBuffer {
    enum { Data8Flag = 0x80000000u };

    struct LineData8 {
        unsigned ParagraphId;
        unsigned TextPos : 24;
        unsigned TextLength : 8;
        int OffsetX;
        int OffsetY;
    };

    struct LineData32 {
        unsigned NumGlyphs;
        unsigned TextPos;
        int OffsetX;
        int OffsetY;
    };

    class Line {
        unsigned MemSizeAndFlags;
        union {
            LineData8 Data8;
            LineData32 Data32;
        };

    public:
        bool IsData8() const { return (MemSizeAndFlags & Data8Flag) != 0; }
        int GetOffsetY() const { return IsData8() ? Data8.OffsetY : Data32.OffsetY; }
    };

    struct {
        Line** Data;
        size_t Size;
        size_t Capacity;
    } Lines;

    unsigned GetFirstVisibleLine() const
    {
        return *reinterpret_cast<const unsigned*>(reinterpret_cast<const char*>(this) + 0x20);
    }

    class ConstIterator {
        const LineBuffer* Buffer;
        unsigned Index;

    public:
        ConstIterator(const LineBuffer* buffer, unsigned index) : Buffer(buffer), Index(index) {}

        bool IsFinished() const
        {
            return !Buffer || Index >= Buffer->Lines.Size || static_cast<int>(Index) < 0;
        }

        const Line* operator->() const { return Buffer->Lines.Data[Index]; }
    };

public:
    unsigned GetVScrollOffsetInFixp() const;
};

// src: PC_PDB_2019 0x1423eadc0
unsigned LineBuffer::GetVScrollOffsetInFixp() const
{
    const unsigned firstVisible = GetFirstVisibleLine();
    if (firstVisible == 0 || firstVisible >= Lines.Size)
        return 0;

    const ConstIterator visible(this, firstVisible);
    const ConstIterator first(this, 0);
    if (visible.IsFinished() || first.IsFinished())
        return 0;

    const unsigned visibleY = visible->GetOffsetY();
    const unsigned firstY = first->GetOffsetY();
    return visibleY - firstY;
}
}
}
}
}   // namespace ns_Scaleform_Render_Text_LineBuffer_GetVScrollOffsetInFixp

// @f4 0x1423eae00  Scaleform/render/text/Text_Core.h:129
// Reasoned: the length of a 2D vector made of the floats at 0x30 and 0x40.
struct Scaleform_Render_Text_ImageDesc_GetXScale_Object
{
    float Scaleform_Render_Text_ImageDesc_GetXScale() const;

    uint8_t unk00[0x30];
    float   a;  // 0x30
    uint8_t pad[0x40 - 0x30 - 4];
    float   b;  // 0x40
};

float Scaleform_Render_Text_ImageDesc_GetXScale_Object::Scaleform_Render_Text_ImageDesc_GetXScale() const
{
    return sqrtf(a * a + b * b);
}

// @f4 0x1423eae20  Scaleform/render/text/Text_Core.h:130
// Reasoned: the length of a 2D vector made of the floats at 0x34 and 0x44.
struct Scaleform_Render_Text_ImageDesc_GetYScale_Object
{
    float Scaleform_Render_Text_ImageDesc_GetYScale() const;

    uint8_t unk00[0x34];
    float   a;  // 0x34
    uint8_t pad[0x44 - 0x34 - 4];
    float   b;  // 0x44
};

float Scaleform_Render_Text_ImageDesc_GetYScale_Object::Scaleform_Render_Text_ImageDesc_GetYScale() const
{
    return sqrtf(a * a + b * b);
}

// @f4 0x1423eae40  Scaleform/render/text/Text_LineBuffer.h:239
namespace ns_Scaleform_Render_Text_LineBuffer_GlyphEntry_HasFmtColor {
// An object with packed flags at +0x6.  src: reasoned name
struct GlyphEntry {
    char unknown000[0x6];
    uint16_t Flags;

    uint32_t Scaleform_Render_Text_LineBuffer_GlyphEntry_HasFmtColor() const;
};

// The 1-bit field at bit 12.
uint32_t GlyphEntry::Scaleform_Render_Text_LineBuffer_GlyphEntry_HasFmtColor() const
{
    return (Flags >> 12) & 1;
}
}   // namespace ns_Scaleform_Render_Text_LineBuffer_GlyphEntry_HasFmtColor

// @f4 0x1423eae50  Scaleform/render/text/Text_LineBuffer.h:235
namespace ns_Scaleform_Render_Text_LineBuffer_GlyphEntry_HasFmtFont {
// An object with packed flags at +0x6.  src: reasoned name
struct GlyphEntry {
    char unknown000[0x6];
    uint16_t Flags;

    uint32_t Scaleform_Render_Text_LineBuffer_GlyphEntry_HasFmtFont() const;
};

// The 1-bit field at bit 13.
uint32_t GlyphEntry::Scaleform_Render_Text_LineBuffer_GlyphEntry_HasFmtFont() const
{
    return (Flags >> 13) & 1;
}
}   // namespace ns_Scaleform_Render_Text_LineBuffer_GlyphEntry_HasFmtFont

// @f4 0x1423eae60  Scaleform/render/text/Text_LineBuffer.h:356
namespace ns_Scaleform_Render_Text_LineBuffer_GlyphIterator_HasImage {
struct GlyphIterator {
    char m_pad_0x0[0x88];
    void* m_value;
    bool HasImage();
};

bool GlyphIterator::HasImage() { return m_value != 0; }
}   // namespace ns_Scaleform_Render_Text_LineBuffer_GlyphIterator_HasImage

// @f4 0x1423eae70  Scaleform/render/text/Text_LineBuffer.cpp:197
namespace ns_Scaleform_Render_Text_LineBuffer_Line_HasNewLine {
namespace Scaleform { namespace Render { namespace Text {

#pragma pack(push, 1)

class LineBuffer
{
public:
    struct Element
    {
        unsigned int   Char;
        unsigned short StyleFlags;
        unsigned char  Pad;
        unsigned char  Flags;
    };

    struct LineData32
    {
        unsigned int  TextLength;
        unsigned char Gap[0x22];
        Element       Data[1];
    };

    struct LineData8
    {
        unsigned char Gap[0x18];
        unsigned char TextLength;
        unsigned char Pad;
        Element       Data[1];
    };

    class Line
    {
    public:
        unsigned int MemSize : 31;
        unsigned int Use8Bit : 1;

        union
        {
            LineData32 Data32;
            LineData8  Data8;
        };

        bool HasNewLine() const;
    };
};

#pragma pack(pop)

// src: PC_PDB_2019 0x1423eae70
bool LineBuffer::Line::HasNewLine() const
{
    const bool use8 = Use8Bit != 0;
    unsigned int length = use8 ? Data8.TextLength : Data32.TextLength;
    if (length != 0)
    {
        const Element* data = use8 ? Data8.Data : Data32.Data;
        const unsigned int last = length - 1;
        return (data[last].Flags & 1) && (data[last].StyleFlags & 0xf000);
    }
    return false;
}

}}}
}   // namespace ns_Scaleform_Render_Text_LineBuffer_Line_HasNewLine

// @f4 0x1423eaec0  Scaleform/render/text/Text_LineBuffer.h:558
void Scaleform_Render_Text_LineBuffer_LineData8_Init(void* ptr)
{
    *(int32_t*)((uint8_t*)ptr + 0x16) = 0;
    memset((uint8_t*)ptr + 4, 0, 16);
}

// @f4 0x1423eaee0  Scaleform/render/text/Text_LineBuffer.h:663
namespace ns_Scaleform_Render_Text_LineBuffer_Line_InitLine8 {
namespace Scaleform
{
namespace Render
{
namespace Text
{

// Stand-ins for the Scaleform::Render::Text types not published in the shared
// headers (Q5 debt).  Layouts follow the 2019-10-20 symbols: Line is 44 bytes
// with MemSize at 0 and both data records at 4.
class LineBuffer
{
public:
    struct LineData32 // 38 bytes
    {
        unsigned long GlyphsCount;
        unsigned long TextPos;
        long OffsetX, OffsetY;
        unsigned long Width, Height;
        unsigned long ParagraphId;
        unsigned long TextLength;
        unsigned short ParagraphModId;
        unsigned short BaseLineOffset;
        short Leading;
    };

    struct LineData8 // 26 bytes
    {
        unsigned long ParagraphId;
        unsigned long TextPosAndLength; // index of the first char / length in the top octet
        long OffsetX, OffsetY;
        unsigned short Width, Height;
        unsigned short ParagraphModId;
        unsigned short BaseLineOffset;
        unsigned char GlyphsCount;
        signed char Leading;

        void Init()
        {
            GlyphsCount = 0;
            TextPosAndLength = 0;
            BaseLineOffset = 0;
            Leading = 0;
            OffsetX = OffsetY = 0;
            Width = Height = 0;
        }
    };

    class Line
    {
        unsigned long MemSize;

        enum Flags
        {
            Flags_Data8 = 0x80000000,       // if set, Data8 is in use
            Flags_Initialized = 0x40000000,
            Flags_RightToLeft = 0x20000000,

            Mask_MemSize = 0x07FFFFFF,
            Shift_MemSize = 0
        };

        union
        {
            LineData32 Data32;
            LineData8 Data8;
        };

    public:
        void InitLine8();
    };
};

// src: PC_PDB_2019 0x1423eaee0
void LineBuffer::Line::InitLine8()
{
    MemSize &= Mask_MemSize;
    MemSize |= Flags_Data8;
    MemSize |= Flags_Initialized;

    Data8.Init();
}

}}}
}   // namespace ns_Scaleform_Render_Text_LineBuffer_Line_InitLine8

// @f4 0x1423eaf00  Scaleform/kernel/sf_array.h:597
namespace ns_Scaleform_ArrayBase_InsertAt_LineBuffer {
struct Buffer
{
    void** items;
    uint64_t count;
};

extern "C" void Scaleform_ArrayData_Resize_LineBuffer(Buffer* object, uint64_t count);
extern "C" void memmove_2(void* destination, const void* source, uint64_t size);

void Scaleform_ArrayBase_InsertAt_LineBuffer(Buffer* object, uint64_t index, void* const& val)
{
    Scaleform_ArrayData_Resize_LineBuffer(object, object->count + 1);
    uint64_t count = object->count;
    if (index < count - 1)
    {
        void** items = object->items;
        memmove_2(&items[index + 1], &items[index], (count - index - 1) * 8);
    }
    void** slot = &object->items[index];
    if (slot != NULL)
        *slot = val;
}
}   // namespace ns_Scaleform_ArrayBase_InsertAt_LineBuffer

// @f4 0x1423eaf70  Scaleform/render/text/Text_LineBuffer.cpp:257
namespace ns_Scaleform_Render_Text_LineBuffer_InsertNewLine {
// src: PC_PDB_2019 0x1423eaf70
namespace Scaleform { namespace Render { namespace Text {

class LineBuffer
{
public:
    enum LineType { Line8, Line32 };

    // A line header; the top bit of the first word says whether the compact 8-bit layout is used.
    struct Line
    {
        unsigned MemSize : 31;
        unsigned Data8 : 1;
        unsigned NumGlyphs32;        // 0x04
        uint8_t unknown08[0x14];
        uint8_t NumGlyphs8;          // 0x1c

        bool IsData8() const { return Data8 != 0; }
        void SetNumGlyphs(unsigned numGlyphs)
        {
            if (IsData8())
                NumGlyphs8 = (uint8_t)numGlyphs;
            else
                NumGlyphs32 = numGlyphs;
        }
    };

    struct TextLineAllocator
    {
        uint8_t unknown00[8];
    };

    struct LineArray
    {
        Line** Data;     // 0x00
        size_t Size;     // 0x08
        size_t Policy;   // 0x10
    };

    static unsigned CalcLineSize(unsigned glyphCount, unsigned formatDataElementsCount, LineType lineType)
    {
        unsigned size = (lineType == Line8) ? 0x1a : 0x26;
        size += glyphCount * 8 + 4;
        size = (size + 7) & ~7u;
        size += formatDataElementsCount * 8;
        return size;
    }

    Line* InsertNewLine(unsigned lineIdx, unsigned glyphCount, unsigned formatDataElementsCount, LineType lineType);

    LineArray Lines;                     // 0x00
    uint8_t unknown18[0x38];
    TextLineAllocator LineAllocator;     // 0x50
};

}}}

using Scaleform::Render::Text::LineBuffer;

LineBuffer::Line* Scaleform_Render_Text_LineBuffer_TextLineAllocator_AllocLine(LineBuffer::TextLineAllocator* allocator, unsigned size, LineBuffer::LineType lineType);  // AllocLine
void Scaleform_ArrayData_Resize_LineBuffer(LineBuffer::LineArray* lines, size_t newSize);  // ArrayData::Resize
void* memmove_2(void* destination, const void* source, size_t count);  // memmove (CRT thunk)

namespace Scaleform { namespace Render { namespace Text {

LineBuffer::Line* LineBuffer::InsertNewLine(unsigned lineIdx, unsigned glyphCount, unsigned formatDataElementsCount, LineType lineType)
{
    unsigned size = CalcLineSize(glyphCount, formatDataElementsCount, lineType);
    Line* line = Scaleform_Render_Text_LineBuffer_TextLineAllocator_AllocLine(&LineAllocator, size, lineType);
    if (!line)
        return 0;
    line->SetNumGlyphs(glyphCount);

    size_t index = lineIdx;
    Scaleform_ArrayData_Resize_LineBuffer(&Lines, Lines.Size + 1);
    if (index < Lines.Size - 1)
        memmove_2(Lines.Data + index + 1, Lines.Data + index, (Lines.Size - 1 - index) * sizeof(Line*));
    new (Lines.Data + index) Line*(line);
    return line;
}

}}}
}   // namespace ns_Scaleform_Render_Text_LineBuffer_InsertNewLine

// @f4 0x1423eb0f0  Scaleform/render/text/Text_LineBuffer.cpp:382
namespace ns_Scaleform_Render_Text_LineBuffer_IsLineVisible_float {
struct ShortLineData
{
    int32_t offsetY;
    uint16_t unk04;
    uint16_t height;
};

struct LongLineData
{
    int32_t offsetY;
    uint32_t unk04;
    uint32_t height;
};

struct TextLine
{
    uint32_t memSize;
    uint32_t unk04;
    uint64_t unk08;
    union
    {
        ShortLineData shortData;
        LongLineData longData;
    };

    bool IsShortFormat() const { return (memSize >> 31) & 1; }
    int32_t GetOffsetY() const { return IsShortFormat() ? shortData.offsetY : longData.offsetY; }
    int32_t GetHeight() const { return IsShortFormat() ? shortData.height : longData.height; }
};

struct TextRect
{
    float left;
    float top;
    float right;
    float bottom;
};

extern const float real_41a00000;

struct LineBuffer
{
    TextLine** lines;
    uint64_t size;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t firstVisibleLine;
    uint32_t unk24;
    uint64_t unk28;
    TextRect visibleRect;

    int IsLineVisible(uint32_t index, float offset) const;
};

int LineBuffer::IsLineVisible(uint32_t lineIndex, float yOffset) const
{
    const TextLine* line = lines[lineIndex];
    if (lineIndex == firstVisibleLine)
        return static_cast<float>(line->GetOffsetY()) + yOffset <= visibleRect.bottom - visibleRect.top + real_41a00000;
    if (lineIndex > firstVisibleLine)
    {
        if (static_cast<float>(line->GetOffsetY() + line->GetHeight()) + yOffset <= visibleRect.bottom - visibleRect.top + real_41a00000)
            return 1;
    }
    return 0;
}
}   // namespace ns_Scaleform_Render_Text_LineBuffer_IsLineVisible_float

// @f4 0x1423eb180  Scaleform/kernel/sf_allocator.h:381
// Always true (a trivial override).
bool Scaleform_ConstructorMov_Scaleform_Render_Text_LineBuffer_Line_IsMovable()
{
    return true;
}

// @f4 0x1423eb190  Scaleform/render/text/Text_LineBuffer.h:231
namespace ns_Scaleform_Render_Text_LineBuffer_GlyphEntry_IsNextFormat {
// An object with packed flags at +0x6.  src: reasoned name
struct GlyphEntry {
    char unknown000[0x6];
    uint16_t Flags;

    uint32_t Scaleform_Render_Text_LineBuffer_GlyphEntry_IsNextFormat() const;
};

// The 1-bit field at bit 14.
uint32_t GlyphEntry::Scaleform_Render_Text_LineBuffer_GlyphEntry_IsNextFormat() const
{
    return (Flags >> 14) & 1;
}
}   // namespace ns_Scaleform_Render_Text_LineBuffer_GlyphEntry_IsNextFormat

// @f4 0x1423eb1a0  Scaleform/render/text/Text_LineBuffer.cpp:396
namespace ns_Scaleform_Render_Text_LineBuffer_IsPartiallyVisible {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_LineBuffer.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1423eb1a0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
typedef long                SInt32;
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
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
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
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
public:
    inline T Height() const    { return y2-y1; }
};
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
    float y1, x2, y2;
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
typedef Matrix2x4<float> Matrix2F;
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
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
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
class Font : public RefCountBase<Font, StatRender_Font_Mem>
{
};
}}
namespace Scaleform {
namespace Render {
namespace Text {
class FontHandle : public RefCountBase<FontHandle, StatRender_Text_Mem>
{
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
template <typename T> T PixelsToFixp(T x) { return T((x) * T(20.)); }
struct ImageDesc : public RefCountBaseNTS<ImageDesc, StatRender_Text_Mem>
{
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
struct HighlightInfo : public NewOverrideBase<StatRender_Text_Mem>
{
};
}}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
}}
namespace Scaleform {
namespace Render {
namespace Text {
struct LineBufferGeometry
{
    unsigned    FirstVisibleLinePos;
    RectF       VisibleRect;
};
class LineBuffer
{
public:
    struct LineData32
    {
        UInt32                  GlyphsCount;
        UInt32                  TextPos;
        SInt32                  OffsetX, OffsetY;
        UInt32                  Width, Height;
        int  GetWidth() const  { return int(Width);  }
        int  GetHeight() const { return int(Height); }
        int  GetOffsetY() const { return OffsetY; }
    };
    struct LineData8
    {
        UInt32  ParagraphId;
        UInt32  TextPosAndLength;
        SInt32  OffsetX, OffsetY;
        UInt16  Width, Height;
        int  GetWidth() const  { return int(Width);  }
        int  GetHeight() const { return int(Height); }
        int  GetOffsetY() const { return OffsetY; }
    };
    class Line
    {
        UInt32 MemSize;
        enum Flags
        {
            Flags_Data8         = 0x80000000u,
            Flags_Initialized   = 0x40000000u,
            Flags_RightToLeft   = 0x20000000u,
            Mask_MemSize        = 0x07FFFFFFu,
            Shift_MemSize       = 0,
            Mask_Alignment      = 0x3,
            Shift_Alignment     = 27
        };
        union
        {
            LineData32  Data32;
            LineData8   Data8;
        };
    public:
        inline bool IsData8() const  { return (MemSize & Flags_Data8) != 0; }
        int  GetWidth() const  { return (IsData8()) ? Data8.GetWidth() : Data32.GetWidth(); }
        int  GetHeight() const { return (IsData8()) ? Data8.GetHeight() : Data32.GetHeight(); }
        int  GetOffsetY() const { return (IsData8()) ? Data8.GetOffsetY() : Data32.GetOffsetY(); }
    };
public:
    unsigned GetSize() const { return (unsigned)Lines.GetSize(); }
    bool IsPartiallyVisible(float yOffset) const;
public:
    ArrayLH<Line*>          Lines;
    LineBufferGeometry      Geom;
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
bool LineBuffer::IsPartiallyVisible(float yOffset) const
{
    if (Geom.FirstVisibleLinePos < GetSize())
    {
        const Line& line = *Lines[Geom.FirstVisibleLinePos];
        if (line.GetWidth() != 0 && line.GetHeight() != 0)
        {
			float lh     = (float)line.GetHeight();
			float vrectH = Geom.VisibleRect.Height() + Render::Text::PixelsToFixp(2.f)/2;
			float yf     = (float)line.GetOffsetY() + yOffset;
            if (yf <= vrectH && (yf + lh) > vrectH)
			{
                return true;
			}
        }
    }
    return false;
}
}}}
}   // namespace ns_Scaleform_Render_Text_LineBuffer_IsPartiallyVisible

// @f4 0x1423eb230  Scaleform/render/text/Text_LineBuffer.h:370
namespace ns_Scaleform_Render_Text_LineBuffer_GlyphIterator_IsSelected {
struct GlyphIterator
{
    bool Scaleform_Render_Text_LineBuffer_GlyphIterator_IsSelected() const;

    uint8_t unk00[0x7C];
    uint32_t UnderlineStyle; // 0x7C
};

// Compares the field with zero.
bool GlyphIterator::Scaleform_Render_Text_LineBuffer_GlyphIterator_IsSelected() const
{
    return UnderlineStyle != 0;
}
}   // namespace ns_Scaleform_Render_Text_LineBuffer_GlyphIterator_IsSelected

// @f4 0x1423eb240  Scaleform/render/text/Text_LineBuffer.h:254
namespace ns_Scaleform_Render_Text_LineBuffer_GlyphEntry_IsUnderline {
// An object with packed flags at +0x6.  src: reasoned name
struct GlyphEntry {
    char unknown000[0x6];
    uint16_t Flags;

    uint32_t Scaleform_Render_Text_LineBuffer_GlyphEntry_IsUnderline() const;
};

// The 1-bit field at bit 10.
uint32_t GlyphEntry::Scaleform_Render_Text_LineBuffer_GlyphEntry_IsUnderline() const
{
    return (Flags >> 10) & 1;
}
}   // namespace ns_Scaleform_Render_Text_LineBuffer_GlyphEntry_IsUnderline

// @f4 0x1423eb250  Scaleform/render/text/Text_LineBuffer.h:357
namespace ns_Scaleform_Render_Text_LineBuffer_GlyphIterator_IsUnderline {
// Scaleform_Render_Text_LineBuffer_GlyphIterator_IsUnderline: whether the 32-bit value at +0x90 is not zero.
// src: reasoned (name unknown)
struct GlyphIterator {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint32_t value;  // 90

    bool Scaleform_Render_Text_LineBuffer_GlyphIterator_IsUnderline();
};

bool GlyphIterator::Scaleform_Render_Text_LineBuffer_GlyphIterator_IsUnderline()
{
    return value != 0;
}
}   // namespace ns_Scaleform_Render_Text_LineBuffer_GlyphIterator_IsUnderline

// @f4 0x1423eb260  Scaleform/render/text/Text_LineBuffer.h:271
namespace ns_Scaleform_Render_Text_LineBuffer_GlyphEntry_IsWordWrapSeparator {
// An object with packed flags at +0x6.  src: reasoned name
struct GlyphEntry {
    char unknown000[0x6];
    uint16_t bits;

    uint32_t Scaleform_Render_Text_LineBuffer_GlyphEntry_IsWordWrapSeparator() const;
};

// The 1-bit field at bit 3.
uint32_t GlyphEntry::Scaleform_Render_Text_LineBuffer_GlyphEntry_IsWordWrapSeparator() const
{
    return (bits >> 3) & 1;
}
}   // namespace ns_Scaleform_Render_Text_LineBuffer_GlyphEntry_IsWordWrapSeparator

// @f4 0x1423eb270  Scaleform/render/text/Text_LineBuffer.h:762
namespace ns_Scaleform_Render_Text_LineBuffer_LineIndexComparator_Less {
namespace Scaleform { namespace Render { namespace Text {

struct Line
{
    uint32_t Misc : 31;
    uint32_t Data8Flag : 1;
    uint32_t Pad4;
    union { uint32_t TextPos; uint8_t PosBytes[4]; };
    char pad0c[0x14];
    uint32_t TextLength32;

    bool IsData8() const { return Data8Flag ? true : false; }
    int GetTextPos() const
    {
        if (IsData8())
        {
            unsigned p = TextPos & 0xFFFFFF;
            return (p == 0xFFFFFF) ? -1 : (int)p;
        }
        return (int)TextPos;
    }
    int GetTextLength() const { return IsData8() ? PosBytes[3] : (int)TextLength32; }
};

class LineBuffer
{
public:
    struct LineIndexComparator
    {
        static int Compare(const Line& p1, int index)
    {
        int pos = p1.GetTextPos();
        if (index >= pos && index < pos + p1.GetTextLength())
            return 0;
        return pos - index;
    }
    static int Less(const Line& p1, int index);
    };
};

// src: PC_PDB_2019 0x1423eb270
int LineBuffer::LineIndexComparator::Less(const Line& p1, int index)
{
    return Compare(p1, index) < 0;
}

}}}
}   // namespace ns_Scaleform_Render_Text_LineBuffer_LineIndexComparator_Less

// @f4 0x1423eb2d0  Scaleform/render/text/Text_LineBuffer.h:778
namespace ns_Scaleform_Render_Text_LineBuffer_LineYOffsetComparator_Less {
namespace Scaleform
{
    typedef unsigned char UInt8;
    typedef signed char SInt8;
    typedef unsigned short UInt16;
    typedef short SInt16;
    typedef unsigned int UInt32;
    typedef int SInt32;

    namespace Render
    {
        namespace Text
        {
            class LineBuffer
            {
            public:
                struct LineData32
                {
                    UInt32 GlyphsCount;
                    UInt32 TextPos;
                    SInt32 OffsetX;
                    SInt32 OffsetY;
                    UInt32 Width;
                    UInt32 Height;
                    UInt32 BaseLineOffset;
                    UInt32 ParagraphId;
                    UInt32 ParagraphModId;
                    SInt16 Leading;
                };

                struct LineData8
                {
                    UInt32 GlyphsCount;
                    UInt32 TextPos;
                    SInt32 OffsetX;
                    SInt32 OffsetY;
                    UInt16 Width;
                    UInt16 Height;
                    UInt16 BaseLineOffset;
                    UInt16 ParagraphId;
                    UInt8 ParagraphModId;
                    SInt8 Leading;
                };

                class Line
                {
                public:
                    enum
                    {
                        Mask_Data8 = 0x80000000u
                    };

                    bool IsData8() const { return (MemSize & Mask_Data8) != 0; }
                    SInt32 GetOffsetY() const { return IsData8() ? Data8.OffsetY : Data32.OffsetY; }
                    UInt32 GetHeight() const { return IsData8() ? Data8.Height : Data32.Height; }
                    SInt32 GetLeading() const { return IsData8() ? Data8.Leading : Data32.Leading; }

                    UInt32 MemSize;
                    union
                    {
                        LineData32 Data32;
                        LineData8 Data8;
                    };
                };

                struct LineYOffsetComparator
                {
                    static int Compare(const Line* p1, float yoffset)
                    {
                        float top = float(p1->GetOffsetY());
                        if (yoffset >= top && yoffset < top + float(SInt32(p1->GetHeight())) + float(p1->GetLeading()))
                            return 0;
                        return int(top - yoffset);
                    }

                    static int Less(const Line* p1, float yoffset);
                };
            };
        }
    }
}

// src: PC_PDB_2019 0x1423eb2d0
int Scaleform::Render::Text::LineBuffer::LineYOffsetComparator::Less(const Line* p1, float yoffset)
{
    return Compare(p1, yoffset) < 0;
}
}   // namespace ns_Scaleform_Render_Text_LineBuffer_LineYOffsetComparator_Less

// @f4 0x1423eb340  Scaleform/render/text/Text_LineBuffer.cpp:813
// src: reasoned name unknown; kept as the placeholder (Scaleform::Render::Text::LoadTextFieldParamFromTextFilter).
// Copies a text filter's blur and drop-shadow settings into text field parameters (sizes in 1/16 fixed point).

struct TextFilter
{
    uint8_t unk00[0x10];
    float blurX;
    float blurY;
    float blurStrength;
    uint8_t unk1c[0x24 - 0x1c];
    float shadowBlur;
    uint32_t unk28;
    uint32_t shadowOffsetX;
    uint32_t shadowOffsetY;
    float shadowStrength;
    uint32_t shadowColor;
    uint32_t unk3c;
    union
    {
        uint16_t shadowFlags;
        uint8_t shadowFlagsLow;
    };
};

struct TextFieldParam
{
    uint8_t unk00[0xc];
    uint16_t textFlags;
    uint16_t blurX;
    uint16_t blurY;
    uint16_t blurStrength;
    uint8_t unk14[0x24 - 0x14];
    uint16_t shadowFlags;
    uint16_t shadowBlurX;
    uint16_t shadowBlurY;
    uint16_t shadowStrength;
    uint8_t unk2c[0x30 - 0x2c];
    uint32_t shadowColor;
    uint32_t shadowOffsetX;
    uint32_t shadowOffsetY;
};

inline uint16_t ToFixed(float value)
{
    return (uint16_t)(unsigned)(value * 16.0f + 0.5f);
}

void Scaleform_Render_Text_LoadTextFieldParamFromTextFilter(TextFieldParam& params, const TextFilter& filter)
{
    params.blurX = ToFixed(filter.blurX);
    params.blurY = ToFixed(filter.blurY);
    params.textFlags = 0x80;
    params.blurStrength = ToFixed(filter.blurStrength);
    if (!(filter.shadowFlagsLow & 1))
    {
        params.shadowFlags = filter.shadowFlags & 0xfffe;
        params.shadowBlurX = ToFixed(filter.shadowBlur);
        params.shadowBlurY = ToFixed(filter.shadowBlur);
        params.shadowStrength = ToFixed(filter.shadowStrength);
        params.shadowColor = filter.shadowColor;
        params.shadowOffsetX = filter.shadowOffsetX;
        params.shadowOffsetY = filter.shadowOffsetY;
    }
}

// @f4 0x1423eb410  Scaleform/render/text/Text_LineBuffer.cpp:512
namespace ns_Scaleform_Render_Text_RecalculateRectToFit16Bit {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_LineBuffer.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1423eb410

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
template <class T>
class Rect : public RectData<T>
{
public:
    inline T Width() const     { return x2-x1; }
    inline T Height() const    { return y2-y1; }
    inline void SetWidth(T width)      { x2 = (x1+width); }
    inline void SetHeight(T height)    { y2 = (y1+height); }
};
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
    float y1, x2, y2;
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
 public:
    inline Matrix2x4&  PrependScaling(T sx, T sy);
    inline Matrix2x4&  PrependTranslation(T sx, T sy);
};
template<typename T>
inline Matrix2x4<T>&      Matrix2x4<T>::PrependTranslation(T dx, T dy)
{
    M[0][3] += M[0][0] * dx + M[0][1] * dy;
    M[1][3] += M[1][0] * dx + M[1][1] * dy;
    return *this;
}
typedef Matrix2x4<float> Matrix2F;
template<>
class Matrix2x4Data<float>
{
public:
    static const unsigned Rows = 2;
    __declspec(align(16)) float M[Rows][4];
};
}}
namespace Scaleform {
namespace Render {
namespace Text {
void RecalculateRectToFit16Bit(Matrix2F& matrix, const RectF& srcRect, RectF* pdestRect)
{
    matrix.PrependTranslation(srcRect.x1, srcRect.y1);
    float xscale = 1, width = srcRect.Width();
    if (width > 32767)
    {
        xscale = width / 32767;
        width = 32767;
    }
    float yscale = 1, height = srcRect.Height();
    if (height > 32767)
    {
        yscale = height / 32767;
        height = 32767;
    }
    matrix.PrependScaling(xscale, yscale);
    pdestRect->y1 = pdestRect->x1 = 0;
    pdestRect->SetWidth(width);
    pdestRect->SetHeight(height);
}
}}}
}   // namespace ns_Scaleform_Render_Text_RecalculateRectToFit16Bit

// @f4 0x1423eb4e0  Scaleform/render/text/Text_LineBuffer.cpp:183
namespace ns_Scaleform_Render_Text_LineBuffer_Line_Release {
void Scaleform_Render_Text_LineBuffer_ReleasePartOfLine(void* begin, uint32_t count, void* end);

struct Line
{
    uint32_t flags;             // 0x00
    uint32_t size;              // 0x04
    char pad08[0x14];
    uint8_t smallSize;          // 0x1c
    char pad1d[1];
    char smallData[0xc];        // 0x1e
    char heapData[8];           // 0x2a

    bool HasData() const { return (flags >> 30) & 1; }
    bool IsSmall() const { return (flags >> 31) & 1; }
    char* Begin() { return IsSmall() ? smallData : heapData; }
    uint32_t Count() const { return IsSmall() ? smallSize : size; }

    void Scaleform_Render_Text_LineBuffer_Line_Release();
};

void Line::Scaleform_Render_Text_LineBuffer_Line_Release()
{
    if (HasData())
    {
        char* first = Begin();
        uint32_t count = Count();
        char* last = Begin() + (uint64_t)Count() * 8;
        Scaleform_Render_Text_LineBuffer_ReleasePartOfLine(first, count, (void*)(((uint64_t)last + 7) & ~7ull));
        if (IsSmall())
            smallSize = 0;
        else
            size = 0;
    }
}
}   // namespace ns_Scaleform_Render_Text_LineBuffer_Line_Release

// @f4 0x1423eb560  Scaleform/render/text/Text_LineBuffer.cpp:48
uint64_t Scaleform_RefCountNTSImpl_Release(uint64_t);
uint64_t Scaleform_RefCountImpl_Release(uint64_t);

void Scaleform_Render_Text_LineBuffer_ReleasePartOfLine(uint64_t pglyphs, uint64_t n, uint64_t pnextFormatData)
{
    if (static_cast<uint32_t>(n) == 0) {
        return;
    } else {
        uint64_t loopValue1 = pnextFormatData;
        uint64_t loopValue2 = pglyphs + 0x6;
        uint64_t loopValue3 = static_cast<uint64_t>(static_cast<uint32_t>(n));
        for (;;) {
            const uint16_t value321 = *reinterpret_cast<const uint16_t*>(loopValue2);
            if (!((static_cast<uint8_t>(((static_cast<uint64_t>(static_cast<uint32_t>(static_cast<uint16_t>(static_cast<uint32_t>(value321)))) & 0xffffffffffff0000ULL) | (static_cast<uint16_t>(static_cast<uint32_t>(static_cast<uint16_t>(static_cast<uint32_t>(value321)))) >> 14))) & 1) == 0)) {
                if (!((static_cast<uint8_t>(((static_cast<uint64_t>(static_cast<uint32_t>(value321)) & 0xffffffffffff0000ULL) | (static_cast<uint16_t>(static_cast<uint32_t>(value321)) >> 13))) & 1) == 0)) {
                    const uint64_t value551 = *reinterpret_cast<const uint64_t*>(loopValue1);
                    Scaleform_RefCountImpl_Release(value551);
                    loopValue1 = (loopValue1 + 8);
                }
                const uint16_t value671 = *reinterpret_cast<const uint16_t*>(loopValue2);
                if (!((static_cast<uint8_t>(((static_cast<uint64_t>(static_cast<uint32_t>(static_cast<uint16_t>(static_cast<uint32_t>(value671)))) & 0xffffffffffff0000ULL) | (static_cast<uint16_t>(static_cast<uint32_t>(static_cast<uint16_t>(static_cast<uint32_t>(value671)))) >> 12))) & 1) == 0)) {
                    loopValue1 = (loopValue1 + 8);
                }
                if (!((static_cast<uint8_t>(((static_cast<uint64_t>(static_cast<uint32_t>(value671)) & 0xffffffffffff0000ULL) | (static_cast<uint16_t>(static_cast<uint32_t>(value671)) >> 11))) & 1) == 0)) {
                    const uint64_t value941 = *reinterpret_cast<const uint64_t*>(loopValue1);
                    Scaleform_RefCountNTSImpl_Release(value941);
                    loopValue1 = (loopValue1 + 8);
                }
            }
            loopValue2 = (loopValue2 + 8);
            loopValue3 = (loopValue3 - 1);
            if (loopValue3 != 0) {
                continue;
            } else {
                return;
            }
        }
    }
}

// @f4 0x1423eb5f0  Scaleform/render/text/Text_LineBuffer.cpp:268
namespace ns_Scaleform_Render_Text_LineBuffer_RemoveLines {
extern "C" void* memmove(void* dst, const void* src, size_t size);

namespace Scaleform {
class MemoryHeap {
    struct VTable {
        void* beforeFree[12];
        void (*Free)(MemoryHeap*, void*);
    };
    const VTable* methods;
public:
    void Free(void* allocation) { methods->Free(this, allocation); }
};
}
extern "C" Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform { namespace Render { namespace Text {
class LineBuffer {
    class Line {
    public:
        void Release();
    };
    struct LineArray {
        Line** Data;
        size_t Size;
        size_t Capacity;

        void RemoveMultipleAt(size_t index, size_t count)
        {
            if (Size == count) {
                if (Size && 0 < (Capacity >> 1)) {
                    if (Data) {
                        Scaleform_Memory_pGlobalHeap->Free(Data);
                        Data = 0;
                    }
                    Capacity = 0;
                }
                Size = 0;
            } else {
                memmove(Data + index, Data + index + count,
                        (Size - index - count) * sizeof(*Data));
                Size -= count;
            }
        }
    } Lines;

    class Iterator {
        LineBuffer* Buffer;
        int Index;
    public:
        Iterator(LineBuffer* buffer, int index) : Buffer(buffer), Index(index) {}
        bool IsFinished() const
        {
            return !Buffer || static_cast<unsigned>(Index) >= Buffer->Lines.Size || Index < 0;
        }
        Line* operator*() const { return Buffer->Lines.Data[static_cast<unsigned>(Index)]; }
        void operator++()
        {
            if (static_cast<unsigned>(Index) < Buffer->Lines.Size)
                ++Index;
        }
    };
public:
    void RemoveLines(unsigned index, unsigned count);
};

// src: PC_PDB_2019 0x1423eb5f0
void LineBuffer::RemoveLines(unsigned lineIdx, unsigned num)
{
    Iterator line(this, lineIdx);
    for (unsigned i = 0; i < num && !line.IsFinished(); ++i) {
        Line* entry = *line;
        if (entry) {
            entry->Release();
            Scaleform_Memory_pGlobalHeap->Free(entry);
        }
        ++line;
    }
    Lines.RemoveMultipleAt(lineIdx, num);
}
}}}
}   // namespace ns_Scaleform_Render_Text_LineBuffer_RemoveLines

// @f4 0x1423eb700  Scaleform/kernel/sf_array.h:558
namespace ns_Scaleform_ArrayBase_RemoveMultipleAt_Text {
struct MemoryHeap {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual __int64 s12(__int64, __int64, __int64);
};

extern unsigned char Scaleform_Memory_pGlobalHeap[];
extern "C" void* memmove(void*, const void*, __int64);

void Scaleform_ArrayBase_RemoveMultipleAt_Text(__int64 self, __int64 index, __int64 num)
{
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1001;
    __int64 v1026;
    __int64 v1027;
    __int64 v1028;
    __int64 v1029;
    __int64 v1030;
    __int64 v1031;
    __int64 v1032;
    __int64 t3;
    __int64 t10;
    __int64 t11;
    v1004 = (__int64)((__int64)(num));
    v1005 = (__int64)(*(__int64*)((char*)((__int64)(self)) + 8));
    v1006 = (__int64)((__int64)(index));
    v1007 = (__int64)((__int64)(self));
    if (v1005 == v1004) {
        v1008 = (unsigned int)((unsigned int)0);
        if (v1005 != (__int64)0) {
            t3 = (__int64)((__int64)*(__int64*)((char*)((__int64)(self)) + 16) & (__int64)(-2));
            if ((unsigned __int64)(t3) > (unsigned __int64)0) {
                v1009 = (__int64)(*(__int64*)((char*)((__int64)(self))));
                if (v1009 != (__int64)0) {
                    v1010 = (__int64)((__int64)(*(__int64*)Scaleform_Memory_pGlobalHeap));
                    v1011 = (__int64)(*(__int64*)((char*)(v1010)));
                    v1001 = (__int64)((MemoryHeap*)(v1010))->s12((__int64)(v1009), (__int64)(v1005), (__int64)(v1006));
                    *(__int64*)((char*)(v1007)) = (__int64)(v1008);
                }
                *(__int64*)((char*)(v1007) + 16) = (__int64)(v1008);
            }
        }
        do {
            *(__int64*)((char*)(v1007) + 8) = (__int64)(v1008);
            v1004 = (__int64)((__int64)0);
        } while (v1004 != (__int64)0);
        return;
    }
    v1026 = (__int64)(*(__int64*)((char*)((__int64)(self))));
    v1027 = (__int64)(v1005 - (__int64)(index));
    v1028 = (__int64)((__int64)(index) + v1004);
    t10 = (__int64)(v1028 << (int)3);
    v1029 = (__int64)(v1026 + t10);
    v1030 = (__int64)(v1027 - v1004);
    t11 = (__int64)(v1006 << (int)3);
    v1031 = (__int64)(v1026 + t11);
    v1032 = (__int64)(v1030 << (unsigned char)3);
    memmove((void*)v1031, (void*)v1029, v1032);
    *(__int64*)((char*)(v1007) + 8) -= v1004;
    return;
}
}   // namespace ns_Scaleform_ArrayBase_RemoveMultipleAt_Text

// @f4 0x1423eb790  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_LineBuffer {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Virtual10();
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
namespace Render {
namespace Text {
class LineBuffer
{
public:
    class Line;
};
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1423eb790
template <>
void ArrayDataBase<Scaleform::Render::Text::LineBuffer::Line*, AllocatorLH<Scaleform::Render::Text::LineBuffer::Line*, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Render::Text::LineBuffer::Line*, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Render::Text::LineBuffer::Line**)Allocator::Realloc(Data, sizeof(Scaleform::Render::Text::LineBuffer::Line*) * newCapacity);
        } else {
            Data = (Scaleform::Render::Text::LineBuffer::Line**)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Render::Text::LineBuffer::Line*) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_LineBuffer

// @f4 0x1423eb840  Scaleform/render/text/Text_LineBuffer.cpp:75
namespace ns_Scaleform_Render_Text_LineBuffer_GlyphInserter_ResetTo {
struct FontHandle;  // src: PDB 1.10.155
struct ImageDesc;   // src: PDB 1.10.155

// Scaleform::Render::Text::LineBuffer::GlyphEntry  // src: PDB 1.10.155
struct GlyphEntry
{
    unsigned short Index;
    unsigned short Advance;
    unsigned short LenAndFontSize;
    unsigned short Flags;
};

// Scaleform::Render::Text::LineBuffer::FormatDataEntry  // src: PDB 1.10.155
union FormatDataEntry
{
    FontHandle* pFont;
    ImageDesc* pImage;
    unsigned int ColorV;
};

// Scaleform::Render::Text::LineBuffer::GlyphInserter  // src: PDB 1.10.155
struct GlyphInserter
{
    GlyphEntry* pGlyphs;
    FormatDataEntry* pNextFormatData;
    unsigned int GlyphIndex;
    unsigned int GlyphsCount;
    unsigned int FormatDataIndex;
    void ResetTo(const GlyphInserter* other);
};

void Scaleform_Render_Text_LineBuffer_ReleasePartOfLine(GlyphEntry*, unsigned int, FormatDataEntry*);

// Scaleform::Render::Text::LineBuffer::GlyphInserter::ResetTo  // src: PDB 1.10.155
void GlyphInserter::ResetTo(const GlyphInserter* savedPos)
{
    if (savedPos->GlyphIndex < GlyphIndex && GlyphsCount > 0)
    {
        Scaleform_Render_Text_LineBuffer_ReleasePartOfLine(&savedPos->pGlyphs[savedPos->GlyphIndex],
                      GlyphIndex - savedPos->GlyphIndex,
                      savedPos->pNextFormatData + savedPos->FormatDataIndex);
    }
    pGlyphs = savedPos->pGlyphs;
    pNextFormatData = savedPos->pNextFormatData;
    GlyphIndex = savedPos->GlyphIndex;
    GlyphsCount = savedPos->GlyphsCount;
    FormatDataIndex = savedPos->FormatDataIndex;
}
}   // namespace ns_Scaleform_Render_Text_LineBuffer_GlyphInserter_ResetTo

// @f4 0x1423eb8b0  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_LineBuffer {
extern "C" void Scaleform_ArrayDataBase_Reserve_LineBuffer(void* self, void* param_rdx, uint64_t param_r8);

struct Scaleform_ArrayData_Resize_UserDataState_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void Scaleform_ArrayData_Resize_LineBuffer(Scaleform_ArrayData_Resize_UserDataState_Struct* self, uint64_t newSize)
{
    if (newSize < self->unk08)
    {
        if (newSize < (self->unk10 >> 1))
        {
            Scaleform_ArrayDataBase_Reserve_LineBuffer(self, self, newSize);
            self->unk08 = newSize;
            return;
        }
    }
    else if (newSize > self->unk10)
    {
        Scaleform_ArrayDataBase_Reserve_LineBuffer(self, self, newSize + (newSize >> 2));
        self->unk08 = newSize;
        return;
    }
    self->unk08 = newSize;
}
}   // namespace ns_Scaleform_ArrayData_Resize_LineBuffer

// @f4 0x1423eb930  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_LineBuffer {
extern "C" void Scaleform_ArrayDataBase_Reserve_LineBuffer(void* self, void* alloc, size_t cap);
struct GArr {
    void* data;
    size_t size;
    size_t cap;
    void Scaleform_ArrayDataBase_ResizeNoConstruct_LineBuffer(void* alloc, size_t newSize);
};
void GArr::Scaleform_ArrayDataBase_ResizeNoConstruct_LineBuffer(void* pheapAddr, size_t newSize) {
    if (newSize < size) {
        if (newSize >= (cap >> 1)) {
            size = newSize;
            return;
        }
        Scaleform_ArrayDataBase_Reserve_LineBuffer(this, pheapAddr, newSize);
    } else {
        if (newSize <= cap) {
            size = newSize;
            return;
        }
        Scaleform_ArrayDataBase_Reserve_LineBuffer(this, pheapAddr, newSize + (newSize >> 2));
    }
    size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_LineBuffer

// @f4 0x1423ebdc0  Scaleform/render/text/Text_LineBuffer.cpp:311
struct ValueObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t value;      // 0x20
    uint32_t unk24;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t unk40;
    uint8_t changed;     // 0x44
};

// Stores a new value and records that it changed.
void Scaleform_Render_Text_LineBuffer_SetFirstVisibleLine(ValueObject* object, uint32_t value)
{
    uint32_t* valueSlot = &object->value;
    *valueSlot = value;
    object->changed |= 1;
}

// @f4 0x1423ebdd0  Scaleform/render/text/Text_LineBuffer.cpp:317
struct Record
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
};
void Scaleform_Render_Text_LineBuffer_SetHScrollOffset(Record* record, int value)
{
    record->unk40 = value;
}

// @f4 0x1423ebde0  Scaleform/render/Render_TextLayout.h:241
namespace ns_Scaleform_Render_TextLayout_Builder_SetParam {
struct Value
{
    uint64_t elements[8];
};

void Scaleform_Render_TextLayout_Builder_SetParam(Value* destination, const Value* p)
{
    *destination = *p;
}
}   // namespace ns_Scaleform_Render_TextLayout_Builder_SetParam

// @f4 0x1423ebe20  Scaleform/render/text/Text_LineBuffer.cpp:108
namespace ns_Scaleform_Render_Text_LineBuffer_GlyphIterator_UpdateDesc {
// src: PC_PDB_2019 0x1423ebe20 (function name, class names)
// src: PDB 1.10.155 (member and helper names, layouts, base classes, slots, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (slot 0, member, AddRef, Release)
    class RefCountNTSImpl
    {
    public:
        virtual ~RefCountNTSImpl();

        void AddRef() const { RefCount++; }
        void Release() const;

        mutable int RefCount;
    };

    // src: PDB 1.10.155 (AddRef, Release)
    class RefCountImpl
    {
    public:
        void AddRef();   // RefCountImpl::AddRef (src: PDB 1.10.155)
        void Scaleform_RefCountImpl_Release();   // RefCountImpl::Release (src: PDB 1.10.155)
    };

    template <class T> class Ptr;

    namespace Render
    {
        // src: PDB 1.10.155 (member, constructor, ToColor32)
        class Color
        {
        public:
            Color(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
            {
                Raw = ((unsigned long)a << 24) | ((unsigned long)r << 16) | ((unsigned long)g << 8) | b;
            }

            unsigned long ToColor32() const { return Raw; }

            unsigned long Raw;
        };

        namespace Text
        {
            class FontHandle : public RefCountImpl
            {
            };

            class ImageDesc : public RefCountNTSImpl
            {
            };

            // src: PDB 1.10.155 (UnderlineStyle values, members, flag tests and getters)
            // The flag bits are literals: the PDB names no constants for them.
            struct HighlightInfo
            {
                enum UnderlineStyle
                {
                    Underline_None = 0,
                    Underline_Single = 1
                };

                UnderlineStyle GetUnderlineStyle() const { return UnderlineStyle(Flags & 0x7); }
                bool HasUnderlineStyle() const { return GetUnderlineStyle() != 0; }
                bool HasBackgroundColor() const { return (Flags & 0x8) != 0; }
                bool HasTextColor() const { return (Flags & 0x10) != 0; }
                bool HasUnderlineColor() const { return (Flags & 0x20) != 0; }

                Color GetBackgroundColor() const { return HasBackgroundColor() ? BackgroundColor : Color(0, 0, 0, 0); }
                Color GetTextColor() const { return HasTextColor() ? TextColor : Color(0, 0, 0, 0); }
                Color GetUnderlineColor() const { return HasUnderlineColor() ? UnderlineColor : Color(0, 0, 0, 0); }

                Color BackgroundColor;
                Color TextColor;
                Color UnderlineColor;
                unsigned char Flags;
            };

            // src: PDB 1.10.155 (members)
            struct HighlightDesc
            {
                unsigned __int64 StartPos;
                uint8_t unknown008[0x24];
                HighlightInfo Info;
            };

            // src: PDB 1.10.155 (members, IsFinished, operator*)
            class HighlighterPosIterator
            {
            public:
                bool IsFinished() const;   // HighlighterPosIterator::IsFinished (src: PDB 1.10.155)
                const HighlightDesc& operator*() const { return CurDesc; }

                uint8_t unknown000[0x18];
                HighlightDesc CurDesc;
            };
        }
    }

    // src: PDB 1.10.155 (member, operator=)
    template <>
    class Ptr<Render::Text::FontHandle>
    {
    public:
        // forced inline, as the library declares it
        __forceinline const Ptr& operator=(Render::Text::FontHandle* p)
        {
            if (p)
            {
                p->AddRef();
            }
            if (pObject)
            {
                pObject->Scaleform_RefCountImpl_Release();
            }
            pObject = p;
            return *this;
        }

        Render::Text::FontHandle* pObject;
    };

    // src: PDB 1.10.155 (member, operator=)
    template <>
    class Ptr<Render::Text::ImageDesc>
    {
    public:
        // forced inline, as the library declares it
        __forceinline const Ptr& operator=(Render::Text::ImageDesc* p)
        {
            if (p)
            {
                p->AddRef();
            }
            if (pObject)
            {
                pObject->Release();
            }
            pObject = p;
            return *this;
        }

        Render::Text::ImageDesc* pObject;
    };

    namespace Render
    {
        namespace Text
        {
            // src: PDB 1.10.155 (GlyphEntry, FormatDataEntry, GlyphIterator and their members)
            class LineBuffer
            {
            public:
                // The glyph flag bits are literals: the PDB names no constants for them.
                struct GlyphEntry
                {
                    unsigned int GetLength() const { return (LenAndFontSize >> 12) & 0xf; }
                    bool IsNextFormat() const { return (Flags & 0x4000) != 0; }
                    bool HasFmtFont() const { return (Flags & 0x2000) != 0; }
                    bool HasFmtColor() const { return (Flags & 0x1000) != 0; }
                    bool HasFmtImage() const { return (Flags & 0x0800) != 0; }
                    bool IsUnderline() const { return (Flags & 0x0400) != 0; }
                    bool IsWordWrapSeparator() const { return (Flags & 0x0008) != 0; }

                    unsigned short Index;
                    unsigned short Advance;
                    unsigned short LenAndFontSize;
                    unsigned short Flags;
                };

                union FormatDataEntry
                {
                    FontHandle* pFont;
                    ImageDesc* pImage;
                    unsigned long ColorV;
                    uint8_t unknown000[0x8];
                };

                class GlyphIterator
                {
                public:
                    bool IsFinished() const { return !pGlyphs || pGlyphs >= pEndGlyphs; }

                    GlyphEntry* pGlyphs;
                    GlyphEntry* pEndGlyphs;
                    FormatDataEntry* pNextFormatData;
                    HighlighterPosIterator HighlighterIter;
                    unsigned long ColorV;
                    unsigned long OrigColor;
                    unsigned long UnderlineColor;
                    unsigned long SelectionColor;
                    Ptr<FontHandle> pFontHandle;
                    Ptr<ImageDesc> pImage;
                    HighlightInfo::UnderlineStyle UnderlineStyle;
                    unsigned int Delta;

                private:
                    void UpdateDesc();
                };
            };

            void LineBuffer::GlyphIterator::UpdateDesc()
            {
                pImage = 0;
                if (!IsFinished())
                {
                    // a glyph that starts a new format carries its font, colour and image in the format data
                    if (pGlyphs->IsNextFormat())
                    {
                        if (pGlyphs->HasFmtFont())
                        {
                            pFontHandle = pNextFormatData->pFont;
                            ++pNextFormatData;
                        }
                        if (pGlyphs->HasFmtColor())
                        {
                            OrigColor = ColorV = pNextFormatData->ColorV;
                            ++pNextFormatData;
                        }
                        if (pGlyphs->HasFmtImage())
                        {
                            pImage = pNextFormatData->pImage;
                            ++pNextFormatData;
                        }
                    }
                    if (pGlyphs->IsUnderline())
                    {
                        UnderlineStyle = HighlightInfo::Underline_Single;
                        UnderlineColor = ColorV;
                    }
                    else
                    {
                        UnderlineStyle = HighlightInfo::Underline_None;
                    }

                    if (!HighlighterIter.IsFinished())
                    {
                        // the highlighter's colours and underline override the glyph's own
                        const HighlightDesc& desc = *HighlighterIter;

                        ColorV = OrigColor;
                        if (pGlyphs->GetLength() > 0 || pGlyphs->IsWordWrapSeparator())
                        {
                            if (desc.Info.HasTextColor())
                            {
                                ColorV = desc.Info.GetTextColor().ToColor32();
                            }

                            if (desc.Info.HasUnderlineStyle())
                            {
                                UnderlineStyle = desc.Info.GetUnderlineStyle();
                            }
                            if (desc.Info.HasUnderlineColor())
                            {
                                UnderlineColor = desc.Info.GetUnderlineColor().ToColor32();
                            }
                            else
                            {
                                UnderlineColor = ColorV;
                            }
                            if (desc.Info.HasBackgroundColor())
                            {
                                SelectionColor = desc.Info.GetBackgroundColor().ToColor32();
                            }
                            else
                            {
                                SelectionColor = 0;
                            }
                        }
                    }
                    else
                    {
                        SelectionColor = 0;
                        if (pGlyphs->IsUnderline())
                        {
                            UnderlineColor = ColorV;
                            UnderlineStyle = HighlightInfo::Underline_Single;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_Text_LineBuffer_GlyphIterator_UpdateDesc
