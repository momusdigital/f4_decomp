// Functions of Scaleform/gfx/GFx_FontResource in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include <Windows.h>
#include <string.h>
#include <stdlib.h>
#include "shared/Member28_Object.h"
#include "shared/MemoryHeap.h"
#include "shared/ObjectSlot.h"
#include "shared/TableEntry.h"
#include "shared/RefCounted.h"
#include "shared/Resource.h"

// @f4 0x142303650  Scaleform/kernel/SF_RefCount.h:438
void Scaleform_RefCountImpl_AddRef(void* object);
void Scaleform_RefCountImpl_Release(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_GFx_ShapeDataBase_operator_assign(ObjectSlot* destination, ObjectSlot* source)
{
    void* sourceObject = source->object;
    if (sourceObject)
        Scaleform_RefCountImpl_AddRef(sourceObject);
    void* destinationObject = destination->object;
    if (destinationObject)
        Scaleform_RefCountImpl_Release(destinationObject);
    destination->object = source->object;
    return destination;
}

// @f4 0x142303a80  Scaleform/kernel/SF_MsgFormat.h:1041
namespace ns_Scaleform_MsgFormat_FormatD1_unsigned_short {
namespace Scaleform {

class MemoryHeap {
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void* Alloc(unsigned __int64 size, unsigned __int64 align, const void* info);
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

class MsgFormat;

struct StackMemPool {
    MemoryHeap* pHeap;        // +0x000
    char Buff[512];           // +0x008
    char* BuffPtr;            // +0x208
    unsigned __int64 BuffSize; // +0x210

    void* Alloc(unsigned __int64 size) {
        if (BuffSize >= size) {
            void* ptr = BuffPtr;
            BuffPtr = reinterpret_cast<char*>(((reinterpret_cast<unsigned __int64>(BuffPtr + size - 1) & ~7ULL) + 8));
            unsigned __int64 used = static_cast<unsigned __int64>(BuffPtr - Buff);
            BuffSize = (used < 512) ? (512 - used) : 0;
            return ptr;
        }
        if (pHeap) {
            return pHeap->Alloc(size, 8, 0);
        }
        return Scaleform_Memory_pGlobalHeap->Alloc(size, 8, 0);
    }
};

class Formatter {
public:
    char pad00[0x60];
    void* operator new(unsigned __int64 size, StackMemPool& pool) {
        return pool.Alloc(size);
    }
    void operator delete(void*, StackMemPool&) {}
};

class LongFormatter : public Formatter {
public:
    LongFormatter(MsgFormat& f, int v) throw();
};

class MsgFormat {
public:
    char pad00[0x09];
    unsigned char DataSize; // +0x09
    char pad0a[0x1d6];
    StackMemPool MemPool;   // +0x1e0

private:
    bool NextFormatter();
    void Bind(Formatter* f, bool allocated);

public:
    void FormatD1(const unsigned short& v);
};

void MsgFormat::FormatD1(const unsigned short& v) {
    while (NextFormatter()) {
        Bind(new (MemPool) LongFormatter(*this, v), true);
    }
    ++DataSize;
}

}
}   // namespace ns_Scaleform_MsgFormat_FormatD1_unsigned_short

// @f4 0x142303b70  Scaleform/kernel/sf_hash.h:374
namespace ns_Scaleform_HashSetBase_GetAlt_ushort {
// src: reasoned name — hash-table lookup returning the payload slot for a 16-bit key.
// Helper resolves a key's stored slot index, or -1 when absent.
int64_t Scaleform_HashSetBase_findIndexCore_ushort_261(void* owner, const uint16_t* key, uint64_t hash);

struct LookupTable {
    uint64_t unk00;
    uint64_t mask;  // offset 8: bucket-index mask
};

struct HashOwner {
    LookupTable* table;  // offset 0
};

void* Scaleform_HashSetBase_GetAlt_ushort(HashOwner* self, const uint16_t* key) {
    LookupTable* tbl = self->table;
    if (tbl) {
        uint64_t hash = tbl->mask & *key;
        int64_t index = Scaleform_HashSetBase_findIndexCore_ushort_261(self, key, hash);
        if (index >= 0)
            return (void*)((index << 4) + 0x18 + (uintptr_t)tbl);
    }
    return 0;
}
}   // namespace ns_Scaleform_HashSetBase_GetAlt_ushort

// @f4 0x142303bb0  Scaleform/kernel/sf_hash.h:374
namespace ns_Scaleform_HashSetBase_GetAlt_FontData {
struct Entry
{
    char pad00[0x20];
    char value[0x8];            // 0x20
};
static_assert(sizeof(Entry) == 0x28, "");

struct Table
{
    char* data;                 // 0x00 (24-byte records)
    void* Scaleform_HashSetBase_GetAlt_FontData();
};

int64_t Scaleform_HashSetBase_findIndexAlt_FontData(Table* table);

void* Table::Scaleform_HashSetBase_GetAlt_FontData()
{
    int64_t index = Scaleform_HashSetBase_findIndexAlt_FontData(this);
    if (index >= 0)
        return data + index * 24 + 0x20;
    return 0;
}
}   // namespace ns_Scaleform_HashSetBase_GetAlt_FontData

// @f4 0x142303be0  Scaleform/gfx/GFx_FontResource.cpp:1027
namespace ns_Scaleform_GFx_GetCharRanges_Scaleform_GFx_FontDataCompactedGfx {
// Scaleform::GFx::Range  // src: PDB 1.10.155
struct Range
{
    unsigned short start;
    unsigned short end;
};

struct RangeLess
{
};

// ArrayDataBase data  // src: PDB 1.10.155
struct RangeArrayData
{
    Range* data;
    uint64_t size;
    uint64_t capacity;
};

// Scaleform::Array<Range,2,ArrayDefaultPolicy>  // src: PDB 1.10.155
struct RangeArray
{
    RangeArrayData data;
};

extern unsigned __int64 Scaleform_Memory_pGlobalHeap;  // Scaleform::Memory::pGlobalHeap  // src: PDB 1.10.155

struct MemoryHeap
{
    virtual void* slot0() = 0;
    virtual void* slot1() = 0;
    virtual void* slot2() = 0;
    virtual void* slot3() = 0;
    virtual void* slot4() = 0;
    virtual void* slot5() = 0;
    virtual void* slot6() = 0;
    virtual void* slot7() = 0;
    virtual void* slot8() = 0;
    virtual void* slot9() = 0;
    virtual void* slot10() = 0;
    virtual void* slot11() = 0;
    virtual void free(void* ptr) = 0;
};

struct CompactedDataBuffer
{
    unsigned char* data;

    unsigned char valueAt(unsigned int pos) const { return data[pos]; }
};

struct PathDataDecoder
{
    CompactedDataBuffer* Data;

    unsigned int readUInt16fixlen(unsigned int pos) const
    {
        return Data->valueAt(pos) | (Data->valueAt(pos + 1) << 8);
    }
};

struct CompactedFontValue
{
    PathDataDecoder Decoder;
    unsigned int NumGlyphs;
    unsigned int GlyphInfoTablePos;
    unsigned int KerningTableSize;
    unsigned int KerningTablePos;

    unsigned int getGlyphCode(unsigned int glyphIndex) const
    {
        unsigned int pos = GlyphInfoTablePos + glyphIndex * (2 + 2 + 4);
        return Decoder.readUInt16fixlen(pos);
    }
};

struct FontDataVtable
{
    char reserved[0x90];
    unsigned int (__fastcall *GetGlyphShapeCount)(void* self);
};

struct FontDataCompactedGfx
{
    FontDataVtable* vftable;
    char reserved[0x58];
    CompactedFontValue compactedFont;
};

extern "C" {
void Scaleform_Alg_QuickSortSliced_Array(RangeArray* array, unsigned int start, uint64_t end, RangeLess comparator);
void Scaleform_GFx_BuildStringFromRanges(void* result, RangeArray* ranges);
void Scaleform_ArrayDataBase_Reserve_Range(RangeArrayData* array, const void* heapAddr, uint64_t newSize);
}

// src: PC_PDB_2019 0x142303be0
void* Scaleform_GFx_GetCharRanges_Scaleform_GFx_FontDataCompactedGfx(void* result, FontDataCompactedGfx* font)
{
    uint64_t count = 0;
    RangeArray ranges;
    ranges.data.data = nullptr;
    ranges.data.size = 0;
    uint64_t capacity = 0;
    ranges.data.capacity = 0;
    unsigned short rangeStart = 0, prevValue = 0;
    bool rangeStarted = false;
    for (unsigned int i = 0; i < font->vftable->GetGlyphShapeCount(font); )
    {
        if (!rangeStarted)
        {
            rangeStart = (unsigned short)font->compactedFont.getGlyphCode(i);
            rangeStarted = true;
        }
        else
        {
            if (prevValue != (unsigned short)font->compactedFont.getGlyphCode(i) - 1)
            {
                uint64_t nextCount = count + 1;
                Range range;
                range.start = rangeStart;
                range.end = prevValue;
                if (nextCount < count)
                {
                    if (nextCount < (capacity >> 1))
                    {
                        Scaleform_ArrayDataBase_Reserve_Range(&ranges.data, &ranges, nextCount);
                        capacity = ranges.data.capacity;
                    }
                }
                else
                {
                    if (nextCount > capacity)
                    {
                        uint64_t wanted = nextCount + (nextCount >> 2);
                        Scaleform_ArrayDataBase_Reserve_Range(&ranges.data, &ranges, wanted);
                        capacity = ranges.data.capacity;
                    }
                }
                count = nextCount;
                ranges.data.size = nextCount;
                Range* slot = &ranges.data.data[nextCount - 1];
                if (slot != nullptr)
                    *slot = range;
                rangeStarted = false;
                continue;
            }
        }
        prevValue = (unsigned short)font->compactedFont.getGlyphCode(i);
        ++i;
    }
    if (rangeStarted)
    {
        uint64_t nextCount = count + 1;
        Range range;
        range.start = rangeStart;
        range.end = prevValue;
        if (nextCount < count)
        {
            if (nextCount < (capacity >> 1))
            {
                Scaleform_ArrayDataBase_Reserve_Range(&ranges.data, &ranges, nextCount);
                capacity = ranges.data.capacity;
            }
        }
        else
        {
            if (nextCount > capacity)
            {
                uint64_t wanted = nextCount + (nextCount >> 2);
                Scaleform_ArrayDataBase_Reserve_Range(&ranges.data, &ranges, wanted);
                capacity = ranges.data.capacity;
            }
        }
        count = nextCount;
        ranges.data.size = nextCount;
        Range* slot = &ranges.data.data[nextCount - 1];
        if (slot != nullptr)
            *slot = range;
    }
    Scaleform_Alg_QuickSortSliced_Array(&ranges, 0, count, RangeLess());
    Scaleform_GFx_BuildStringFromRanges(result, &ranges);
    if (ranges.data.data != nullptr)
    {
        MemoryHeap* heap = (MemoryHeap*)Scaleform_Memory_pGlobalHeap;
        heap->free(ranges.data.data);
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_GetCharRanges_Scaleform_GFx_FontDataCompactedGfx

// @f4 0x142303e00  Scaleform/gfx/GFx_FontResource.cpp:1027
namespace ns_Scaleform_GFx_GetCharRanges_Scaleform_GFx_FontDataCompactedSwf {
// Scaleform::GFx::Range  // src: PDB 1.10.155
struct Range
{
    unsigned short start;
    unsigned short end;
};

struct RangeLess
{
};

// Scaleform::ArrayDataBase<Range, AllocatorGH<Range,2>, ArrayDefaultPolicy>::data  // src: PDB 1.10.155
struct RangeArrayData
{
    Range* data;
    uint64_t size;
    uint64_t capacity;
};

// Scaleform::Array<Range,2,ArrayDefaultPolicy>  // src: PDB 1.10.155
struct RangeArray
{
    RangeArrayData data;
};

extern unsigned __int64 Scaleform_Memory_pGlobalHeap;  // Scaleform::Memory::pGlobalHeap  // src: PDB 1.10.155

struct MemoryHeap
{
    virtual void* slot0() = 0;
    virtual void* slot1() = 0;
    virtual void* slot2() = 0;
    virtual void* slot3() = 0;
    virtual void* slot4() = 0;
    virtual void* slot5() = 0;
    virtual void* slot6() = 0;
    virtual void* slot7() = 0;
    virtual void* slot8() = 0;
    virtual void* slot9() = 0;
    virtual void* slot10() = 0;
    virtual void* slot11() = 0;
    virtual void free(void* ptr) = 0;
};

// Paged compacted data buffer: byte at absolute position pos lives in
// pages[pos >> 12][pos & 0xFFF].  // src: PDB 1.10.155
struct PagedFontData
{
    char reserved[0x20];
    unsigned char** pages;

    unsigned char valueAt(unsigned int pos) const
    {
        return pages[pos >> 12][pos & 0xFFF];
    }
};

struct PathDataDecoder
{
    PagedFontData* Data;

    unsigned int readUInt16fixlen(unsigned int pos) const
    {
        return Data->valueAt(pos) | (Data->valueAt(pos + 1) << 8);
    }
};

struct CompactedFontValue
{
    PathDataDecoder Decoder;
    unsigned int NumGlyphs;
    unsigned int GlyphInfoTablePos;

    unsigned int getGlyphCode(unsigned int glyphIndex) const
    {
        unsigned int pos = GlyphInfoTablePos + glyphIndex * (2 + 2 + 4);
        return Decoder.readUInt16fixlen(pos);
    }
};

struct FontDataVtable
{
    char reserved[0x90];
    unsigned int (__fastcall *GetGlyphShapeCount)(void* self);
};

struct FontDataCompactedSwf
{
    FontDataVtable* vftable;
    char reserved[0x68];
    CompactedFontValue compactedFont;
};

extern "C" {
void Scaleform_Alg_QuickSortSliced_Array(RangeArray* array, unsigned int start, uint64_t end, RangeLess comparator);
void Scaleform_GFx_BuildStringFromRanges(void* result, RangeArray* ranges);
void Scaleform_ArrayDataBase_Reserve_Range(RangeArrayData* array, const void* heapAddr, uint64_t newSize);
}

// Scaleform::GFx::GetCharRanges<Scaleform::GFx::FontDataCompactedSwf>  // src: PC_PDB_2019 0x142303e00
void* Scaleform_GFx_GetCharRanges_Scaleform_GFx_FontDataCompactedSwf(void* result, FontDataCompactedSwf* font)
{
    uint64_t count = 0;
    RangeArray ranges;
    ranges.data.data = nullptr;
    ranges.data.size = 0;
    uint64_t capacity = 0;
    ranges.data.capacity = 0;
    unsigned short rangeStart = 0, prevValue = 0;
    bool rangeStarted = false;
    for (unsigned int i = 0; i < font->vftable->GetGlyphShapeCount(font); )
    {
        if (!rangeStarted)
        {
            rangeStart = (unsigned short)font->compactedFont.getGlyphCode(i);
            rangeStarted = true;
        }
        else
        {
            if (prevValue != (unsigned short)font->compactedFont.getGlyphCode(i) - 1)
            {
                uint64_t nextCount = count + 1;
                Range range;
                range.start = rangeStart;
                range.end = prevValue;
                if (nextCount < count)
                {
                    if (nextCount < (capacity >> 1))
                    {
                        Scaleform_ArrayDataBase_Reserve_Range(&ranges.data, &ranges, nextCount);
                        capacity = ranges.data.capacity;
                    }
                }
                else
                {
                    if (nextCount > capacity)
                    {
                        uint64_t wanted = nextCount + (nextCount >> 2);
                        Scaleform_ArrayDataBase_Reserve_Range(&ranges.data, &ranges, wanted);
                        capacity = ranges.data.capacity;
                    }
                }
                count = nextCount;
                ranges.data.size = nextCount;
                Range* slot = &ranges.data.data[nextCount - 1];
                if (slot != nullptr)
                    *slot = range;
                rangeStarted = false;
                continue;
            }
        }
        prevValue = (unsigned short)font->compactedFont.getGlyphCode(i);
        ++i;
    }
    if (rangeStarted)
    {
        uint64_t nextCount = count + 1;
        Range range;
        range.start = rangeStart;
        range.end = prevValue;
        if (nextCount < count)
        {
            if (nextCount < (capacity >> 1))
            {
                Scaleform_ArrayDataBase_Reserve_Range(&ranges.data, &ranges, nextCount);
                capacity = ranges.data.capacity;
            }
        }
        else
        {
            if (nextCount > capacity)
            {
                uint64_t wanted = nextCount + (nextCount >> 2);
                Scaleform_ArrayDataBase_Reserve_Range(&ranges.data, &ranges, wanted);
                capacity = ranges.data.capacity;
            }
        }
        count = nextCount;
        ranges.data.size = nextCount;
        Range* slot = &ranges.data.data[nextCount - 1];
        if (slot != nullptr)
            *slot = range;
    }
    Scaleform_Alg_QuickSortSliced_Array(&ranges, 0, count, RangeLess());
    Scaleform_GFx_BuildStringFromRanges(result, &ranges);
    if (ranges.data.data != nullptr)
    {
        MemoryHeap* heap = (MemoryHeap*)Scaleform_Memory_pGlobalHeap;
        heap->free(ranges.data.data);
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_GetCharRanges_Scaleform_GFx_FontDataCompactedSwf

// @f4 0x142304090  Scaleform/gfx/GFx_FontResource.cpp:1000
namespace ns_Scaleform_GFx_GetGlyphBounds_Scaleform_GFx_FontDataCompactedGfx {
namespace Scaleform
{
    template <class T, int N>
    class ArrayUnsafeLH_POD
    {
        T* Data;
        unsigned __int64 Size;
    };

    namespace Render
    {
        template <class T>
        class Rect
        {
        public:
            T x1, y1, x2, y2;

            void SetRect(T w, T h)
            {
                x1 = 0;
                y1 = 0;
                x2 = w;
                y2 = h;
            }
        };
    }

    namespace GFx
    {
        template <class A>
        class CompactedFont
        {
        public:
            Render::Rect<float>& GetGlyphBounds(unsigned int glyphIndex, Render::Rect<float>* prect) const;

            char data[0x18];
            unsigned int NumGlyphs;
        };

        class FontDataCompactedGfx
        {
        public:
            virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
            virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
            virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
            virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
            virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
            virtual void v20();
            virtual float GetGlyphWidth() const;
            virtual float GetGlyphHeight() const;

            char pad[0x50 - 8];
            CompactedFont<ArrayUnsafeLH_POD<unsigned char, 261> > Font;
            char pad2[0x94 - 0x6c];
            unsigned int NominalSize;
        };

        template <class FontType>
        Render::Rect<float>& GetGlyphBounds(const FontType& font, unsigned int glyphIndex, Render::Rect<float>& prect);

        // src: PC_PDB_2019 0x142304090
        template <>
        Render::Rect<float>& GetGlyphBounds<FontDataCompactedGfx>(const FontDataCompactedGfx& font, unsigned int glyphIndex, Render::Rect<float>& prect)
        {
            // Q14: mask compare and the repeated fallback block are chosen for the code shape
            if ((glyphIndex & 0xFFFF) == 0xFFFF)
            {
                prect.x1 = prect.y1 = 0;
                prect.SetRect(font.GetGlyphWidth(), font.GetGlyphHeight());
            }
            else if (glyphIndex < font.Font.NumGlyphs)
            {
                font.Font.GetGlyphBounds(glyphIndex, &prect);
            }
            else
            {
                prect.x1 = prect.y1 = 0;
                prect.SetRect(font.GetGlyphWidth(), font.GetGlyphHeight());
            }

            float size = (float)font.NominalSize;
            // Q14: x1, y1, x2, y2 statement order
            prect.x1 = prect.x1 * 1024.0f / size;
            prect.y1 = prect.y1 * 1024.0f / size;
            prect.x2 = prect.x2 * 1024.0f / size;
            prect.y2 = prect.y2 * 1024.0f / size;
            return prect;
        }
    }
}
}   // namespace ns_Scaleform_GFx_GetGlyphBounds_Scaleform_GFx_FontDataCompactedGfx

// @f4 0x142304160  Scaleform/gfx/GFx_FontResource.cpp:1000
namespace ns_Scaleform_GFx_GetGlyphBounds_Scaleform_GFx_FontDataCompactedSwf {
namespace Scaleform
{
    template <class T, int PageSh, int PtrPoolInc, int SID>
    class ArrayPagedLH_POD;

    namespace Render
    {
        template <class T>
        class Rect
        {
        public:
            T x1, y1, x2, y2;

            void SetRect(T x1_, T y1_, T x2_, T y2_)
            {
                x1 = x1_;
                y1 = y1_;
                x2 = x2_;
                y2 = y2_;
            }
        };

        typedef Rect<float> RectF;
    }

    namespace GFx
    {
        // 0x18 bytes: the game's constructor stores a vtable pointer in the first word (its base is abstract),
        // 1 in the second and the address of the owner's base at +0x38 in the third.
        template <class ContainerType>
        class CompactedFont
        {
        public:
            virtual ~CompactedFont();

            uint32_t unk08;
            uint32_t unk0C;
            void* unk10;

            Render::RectF& GetGlyphBounds(unsigned glyphIndex, Render::RectF* prect) const;
        };

        class FontDataCompactedSwf
        {
        public:
            virtual ~FontDataCompactedSwf();
            virtual void unresolved_vfunc_08();
            virtual void unresolved_vfunc_10();
            virtual float GetAdvance(unsigned glyphIndex) const;                            // 0x18
            virtual void unresolved_vfunc_20();
            virtual void unresolved_vfunc_28();
            virtual void unresolved_vfunc_30();
            virtual Render::RectF& GetGlyphBounds(unsigned glyphIndex, Render::RectF* prect) const;   // 0x38: jumps to GetGlyphBounds<FontDataCompactedSwf> below
            virtual void unresolved_vfunc_40();
            virtual void unresolved_vfunc_48();
            virtual void unresolved_vfunc_50();
            virtual void unresolved_vfunc_58();
            virtual void unresolved_vfunc_60();
            virtual void unresolved_vfunc_68();
            virtual void unresolved_vfunc_70();
            virtual void unresolved_vfunc_78();
            virtual void unresolved_vfunc_80();
            virtual unsigned GetCharValue() const;                                          // 0x88
            virtual void unresolved_vfunc_90();
            virtual void unresolved_vfunc_98();
            virtual void unresolved_vfunc_A0();
            virtual float GetNominalGlyphWidth() const;                                     // 0xA8
            virtual float GetNominalGlyphHeight() const;                                    // 0xB0

            uint32_t RefCount;                                                              // 0x08
            uint32_t unk0C;
            uint64_t unk10;
            uint64_t unk18;
            uint32_t unk20;
            uint32_t unk24;
            uint64_t unk28;
            uint32_t unk30;
            uint32_t unk34;
            uint64_t unk38;
            uint64_t unk40;
            uint64_t unk48;
            uint64_t unk50;
            uint64_t unk58;
            CompactedFont<ArrayPagedLH_POD<unsigned char, 12, 256, 261> > CompactedFontValue;   // 0x60
            unsigned NumGlyphs;                                                             // 0x78
            uint32_t unk7C;
            uint64_t unk80;
            uint64_t unk88;
            uint64_t unk90;
            uint64_t unk98;
            uint32_t unkA0;
            unsigned UnitsPerEm;                                                            // 0xA4
        };

        template <class FontDataType>
        Render::RectF& GetGlyphBounds(const FontDataType* font, unsigned glyphIndex, Render::RectF* prect);

        // src: PC_PDB_2019 0x142304160
        template <>
        Render::RectF& GetGlyphBounds<FontDataCompactedSwf>(const FontDataCompactedSwf* font, unsigned glyphIndex, Render::RectF* prect)
        {
            // Q14: the nominal bounds stand in the first and in the last arm, not in one merged else: only with the
            // block spelled out twice does the compiler save rsi and xmm6 in the prologue, as the game's code does.
            if ((glyphIndex & 0xFFFF) == 0xFFFF)
            {
                prect->x1 = prect->y1 = 0;
                prect->SetRect(0, 0, font->GetNominalGlyphWidth(), font->GetNominalGlyphHeight());
            }
            else if (glyphIndex < font->NumGlyphs)
            {
                font->CompactedFontValue.GetGlyphBounds(glyphIndex, prect);
            }
            else
            {
                prect->x1 = prect->y1 = 0;
                prect->SetRect(0, 0, font->GetNominalGlyphWidth(), font->GetNominalGlyphHeight());
            }

            float unitsPerEm = float(font->UnitsPerEm);
            prect->x1 = prect->x1 * 1024.0f / unitsPerEm;
            prect->y1 = prect->y1 * 1024.0f / unitsPerEm;
            prect->x2 = prect->x2 * 1024.0f / unitsPerEm;
            prect->y2 = prect->y2 * 1024.0f / unitsPerEm;
            return *prect;
        }
    }
}
}   // namespace ns_Scaleform_GFx_GetGlyphBounds_Scaleform_GFx_FontDataCompactedSwf

// @f4 0x142304230  Scaleform/gfx/GFx_FontResource.cpp:944
namespace ns_Scaleform_GFx_GetGlyphShape_Scaleform_GFx_FontDataCompactedGfx {
// src: PDB 1.10.155 (class, member, method, parameter, enumerator and local names, layouts, base classes, template
// arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, GetCapacity)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 GetCapacity() const { return Capacity; }

        unsigned __int64 Capacity;
    };

    template <int Id>
    class AllocatorBaseLH
    {
    };

    // src: PDB 1.10.155 (Construct, DestructArray): plain data is copied in and needs no destruction
    template <class T>
    class ConstructorPOD
    {
    public:
        static void Construct(void* place, const T& source) { *static_cast<T*>(place) = source; }
        static void DestructArray(T*, unsigned __int64) {}
    };

    // src: PDB 1.10.155 (bases)
    template <class T, int Id>
    struct AllocatorLH_POD : AllocatorBaseLH<Id>, ConstructorPOD<T>
    {
    };

    // src: PDB 1.10.155 (members, Reserve, ResizeNoConstruct)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);

        // the new size without constructing the added elements: the caller does that
        void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize)
        {
            unsigned __int64 previousSize = Size;
            if (newSize < previousSize)
            {
                Allocation::DestructArray(Data + newSize, previousSize - newSize);
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, Resize, PushBack): the array itself is the address that names its heap
    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
        // plain data: the added elements need no construction
        void Resize(unsigned __int64 newSize) { this->ResizeNoConstruct(this, newSize); }

        void PushBack(const T& value)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            Allocation::Construct(this->Data + this->Size - 1, value);
        }
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, Clear, PushBack)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        void Clear() { Data.Resize(0); }
        void PushBack(const T& value) { Data.PushBack(value); }

        ArrayData<T, Allocation, Sizing> Data;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Id, class Sizing>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, Id>, Sizing> >
    {
    };

    // src: PDB 1.10.155 (members, ValueAt)
    template <class T, class Allocation>
    class ArrayUnsafeBase
    {
    public:
        const T& ValueAt(unsigned __int64 index) const { return Data[index]; }

        T* Data;
        unsigned __int64 Size;
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Id>
    class ArrayUnsafeLH_POD : public ArrayUnsafeBase<T, AllocatorLH_POD<T, Id> >
    {
    };

    namespace Render
    {
        // src: PDB 1.10.155 (enumerators)
        enum ShapePathType
        {
            Shape_EndShape = 0,
            Shape_NewPath = 1,
            Shape_NewLayer = 2
        };

        // src: PDB 1.10.155 (members, constructor)
        struct ShapePosInfo
        {
            ShapePosInfo(unsigned int position)
                : Pos(position), StartX(0), StartY(0), LastX(0), LastY(0), FillBase(0), StrokeBase(0), NumFillBits(0),
                  NumStrokeBits(0), Fill0(0), Fill1(0), Stroke(0), Sfactor(1.0f), Initialized(false)
            {
            }

            unsigned int Pos;
            int StartX;
            int StartY;
            int LastX;
            int LastY;
            unsigned int FillBase;
            unsigned int StrokeBase;
            unsigned int NumFillBits;
            unsigned int NumStrokeBits;
            unsigned int Fill0;
            unsigned int Fill1;
            unsigned int Stroke;
            float Sfactor;
            bool Initialized;
        };

        struct PathDataPackerTypes
        {
        };

        // src: PDB 1.10.155 (base, member, constructor, writers): appends packed path data to a byte array
        template <class Container>
        class PathDataEncoder : public PathDataPackerTypes
        {
        public:
            PathDataEncoder(Container& data) : Data(&data) {}

            unsigned int WriteUInt15(unsigned int value);

            // 6, 14, 22 or 30 bits: the low two bits of the first byte say how many bytes follow
            unsigned int WriteUInt30(unsigned int value)
            {
                if (value < (1 << 6))
                {
                    Data->PushBack((unsigned char)(value << 2));
                    return 1;
                }
                if (value < (1 << 14))
                {
                    Data->PushBack((unsigned char)((value << 2) | 1));
                    Data->PushBack((unsigned char)(value >> 6));
                    return 2;
                }
                if (value < (1 << 22))
                {
                    Data->PushBack((unsigned char)((value << 2) | 2));
                    Data->PushBack((unsigned char)(value >> 6));
                    Data->PushBack((unsigned char)(value >> 14));
                    return 3;
                }
                Data->PushBack((unsigned char)((value << 2) | 3));
                Data->PushBack((unsigned char)(value >> 6));
                Data->PushBack((unsigned char)(value >> 14));
                Data->PushBack((unsigned char)(value >> 22));
                return 4;
            }

            unsigned int WriteSInt30(int value);
            unsigned int WriteHLine(int x);
            unsigned int WriteVLine(int y);
            unsigned int WriteLine(int x, int y);
            unsigned int WriteQuad(int cx, int cy, int ax, int ay);

            // the code that ends a path
            unsigned int WriteEndPath()
            {
                Data->PushBack(15);
                return 1;
            }

            Container* Data;
        };

        // 7 or 15 bits: the low bit of the first byte says whether a second byte follows
        template <class Container>
        inline unsigned int PathDataEncoder<Container>::WriteUInt15(unsigned int value)
        {
            if (value < (1 << 7))
            {
                Data->PushBack((unsigned char)(value << 1));
                return 1;
            }
            Data->PushBack((unsigned char)((value << 1) | 1));
            Data->PushBack((unsigned char)(value >> 7));
            return 2;
        }

        // a signed value as 6, 14, 22 or 30 bits after a 2-bit width code
        template <class Container>
        unsigned int PathDataEncoder<Container>::WriteSInt30(int value)
        {
            if (value >= -32 && value <= 31)
            {
                Data->PushBack((unsigned char)(value << 2));
                return 1;
            }
            if (value >= -8192 && value <= 8191)
            {
                Data->PushBack((unsigned char)((value << 2) | 1));
                Data->PushBack((unsigned char)(value >> 6));
                return 2;
            }
            if (value >= -2097152 && value <= 2097151)
            {
                Data->PushBack((unsigned char)((value << 2) | 2));
                Data->PushBack((unsigned char)(value >> 6));
                Data->PushBack((unsigned char)(value >> 14));
                return 3;
            }
            Data->PushBack((unsigned char)((value << 2) | 3));
            Data->PushBack((unsigned char)(value >> 6));
            Data->PushBack((unsigned char)(value >> 14));
            Data->PushBack((unsigned char)(value >> 22));
            return 4;
        }

        // src: PDB 1.10.155 (members, constructor, methods): writes path records in the shape's units, positions
        // relative to the previous point
        template <class Container>
        class ShapeDataPackedEncoder
        {
        public:
            ShapeDataPackedEncoder(Container* container, float multiplier) : Encoder(*container), Multiplier(multiplier) {}

            void StartPath(ShapePosInfo* pos, ShapePathType type, unsigned int leftStyle, unsigned int rightStyle,
                           unsigned int strokeStyle, float startX, float startY)
            {
                Encoder.WriteUInt15(type);
                Encoder.WriteUInt30(leftStyle);
                Encoder.WriteUInt30(rightStyle);
                Encoder.WriteUInt30(strokeStyle);
                Encoder.WriteSInt30(pos->StartX = pos->LastX = int(startX * Multiplier));
                Encoder.WriteSInt30(pos->StartY = pos->LastY = int(startY * Multiplier));
            }

            void LineTo(ShapePosInfo* pos, float x, float y)
            {
                int stepX = int(x * Multiplier) - pos->LastX;
                int stepY = int(y * Multiplier) - pos->LastY;
                if (stepY == 0)
                    Encoder.WriteHLine(stepX);
                else if (stepX == 0)
                    Encoder.WriteVLine(stepY);
                else
                    Encoder.WriteLine(stepX, stepY);
                pos->LastX += stepX;
                pos->LastY += stepY;
            }

            void QuadTo(ShapePosInfo* pos, float cx, float cy, float ax, float ay)
            {
                int controlX = int(cx * Multiplier) - pos->LastX;
                int controlY = int(cy * Multiplier) - pos->LastY;
                int anchorX = int(ax * Multiplier) - pos->LastX;
                int anchorY = int(ay * Multiplier) - pos->LastY;
                Encoder.WriteQuad(controlX, controlY, anchorX, anchorY);
                pos->LastX += anchorX;
                pos->LastY += anchorY;
            }

            // a closing line back to the start, when the path does not end there
            void ClosePath(ShapePosInfo* pos)
            {
                if (pos->LastX != pos->StartX || pos->LastY != pos->StartY)
                {
                    int stepX = pos->StartX - pos->LastX;
                    int stepY = pos->StartY - pos->LastY;
                    if (stepY == 0)
                        Encoder.WriteHLine(stepX);
                    else if (stepX == 0)
                        Encoder.WriteVLine(stepY);
                    else
                        Encoder.WriteLine(stepX, stepY);
                    pos->LastX += stepX;
                    pos->LastY += stepY;
                }
            }

            void EndPath() { Encoder.WriteEndPath(); }

            PathDataEncoder<Container> Encoder;
            float Multiplier;
        };

        // src: PDB 1.10.155 (slots 0 and 1)
        class ShapeDataInterface
        {
        public:
            virtual ~ShapeDataInterface();
            virtual bool IsEmpty() const;

            uint8_t unknown008[0x8];
        };

        // src: PDB 1.10.155 (base, members, methods): each edit builds an encoder over the container
        template <class Container>
        class ShapeDataPacked : public ShapeDataInterface
        {
        public:
            void StartPath(ShapePosInfo* pos, ShapePathType type, unsigned int leftStyle, unsigned int rightStyle,
                           unsigned int strokeStyle, float startX, float startY)
            {
                ShapeDataPackedEncoder<Container> encoder(pContainer, Multiplier);
                encoder.StartPath(pos, type, leftStyle, rightStyle, strokeStyle, startX, startY);
            }

            void LineTo(ShapePosInfo* pos, float x, float y)
            {
                ShapeDataPackedEncoder<Container> encoder(pContainer, Multiplier);
                encoder.LineTo(pos, x, y);
            }

            void QuadTo(ShapePosInfo* pos, float cx, float cy, float ax, float ay)
            {
                ShapeDataPackedEncoder<Container> encoder(pContainer, Multiplier);
                encoder.QuadTo(pos, cx, cy, ax, ay);
            }

            void ClosePath(ShapePosInfo* pos)
            {
                ShapeDataPackedEncoder<Container> encoder(pContainer, Multiplier);
                encoder.ClosePath(pos);
            }

            void EndPath()
            {
                ShapeDataPackedEncoder<Container> encoder(pContainer, Multiplier);
                encoder.EndPath();
            }

            void EndShape();

            Container* pContainer;
            uint8_t unknown018[0x10];
            unsigned int StartingPos;
            float Multiplier;
            uint8_t unknown030[0x30];
        };

        // src: PDB 1.10.155 (base, members, Clear, IsEmpty): a glyph's outline in its own byte array
        class GlyphShape : public ShapeDataPacked<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >
        {
        public:
            void Clear() { Data.Clear(); }
            virtual bool IsEmpty() const;

            ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> Data;
            unsigned int HintedSize;
            uint8_t unknown07c[0x14];
        };

        // src: PDB 1.10.155 (slot 0)
        class Font
        {
        public:
            virtual ~Font();

            uint8_t unknown008[0x30];
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (enumerators)
        struct PathDataTypes
        {
            enum EdgeType
            {
                Edge_HLine = 0,
                Edge_VLine = 1,
                Edge_Line = 2,
                Edge_Quad = 3
            };
        };

        // src: PDB 1.10.155 (base, members, constructor, ReadRawEdge, ReadEdge)
        template <class Container>
        class PathDataDecoder : public PathDataTypes
        {
        public:
            PathDataDecoder(const Container& data) : Data(&data) {}

            // four bytes, low byte first
            unsigned int ReadUInt32fixlen(unsigned int pos) const
            {
                return Data->ValueAt(pos) | (Data->ValueAt(pos + 1) << 8) | (Data->ValueAt(pos + 2) << 16) |
                       (Data->ValueAt(pos + 3) << 24);
            }

            unsigned int ReadSInt15(unsigned int pos, int* value) const;
            unsigned int ReadUInt15(unsigned int pos, unsigned int* value) const;
            unsigned int ReadUInt30(unsigned int pos, unsigned int* value) const;

            // the edge's bytes as stored: the low 4 bits of the first byte are its code, which gives the byte count
            unsigned int ReadRawEdge(unsigned int pos, unsigned char* raw) const
            {
                *raw = Data->ValueAt(pos++);
                unsigned int extra = Sizes[*raw & 0xF];
                unsigned int i;
                ++raw;
                for (i = 0; i < extra; i++)
                    *raw++ = Data->ValueAt(pos++);
                return extra + 1;
            }

            unsigned int ReadEdge(unsigned int pos, int* edge) const;

            const Container* Data;
            static const unsigned char Sizes[16];
        };

        // 7 or 15 bits, signed: the low bit of the first byte says whether a second byte follows
        template <class Container>
        inline unsigned int PathDataDecoder<Container>::ReadSInt15(unsigned int pos, int* value) const
        {
            int first = (signed char)Data->ValueAt(pos);
            if ((first & 1) == 0)
            {
                *value = first >> 1;
                return 1;
            }
            first = (first >> 1) & 0x7F;
            *value = first | ((signed char)Data->ValueAt(pos + 1) << 7);
            return 2;
        }

        // 7 or 15 bits, unsigned, in the same layout
        template <class Container>
        inline unsigned int PathDataDecoder<Container>::ReadUInt15(unsigned int pos, unsigned int* value) const
        {
            unsigned int first = (unsigned char)Data->ValueAt(pos);
            if ((first & 1) == 0)
            {
                *value = first >> 1;
                return 1;
            }
            first = first >> 1;
            *value = first | ((unsigned char)Data->ValueAt(pos + 1) << 7);
            return 2;
        }

        // 6, 14, 22 or 30 bits: the low two bits of the first byte say how many bytes follow
        template <class Container>
        unsigned int PathDataDecoder<Container>::ReadUInt30(unsigned int pos, unsigned int* value) const
        {
            unsigned int bits = (unsigned char)Data->ValueAt(pos);
            switch (bits & 3)
            {
            case 0:
                *value = bits >> 2;
                return 1;
            case 1:
                bits = bits >> 2;
                *value = bits | (Data->ValueAt(pos + 1) << 6);
                return 2;
            case 2:
                bits = bits >> 2;
                bits = bits | (Data->ValueAt(pos + 1) << 6);
                *value = bits | (Data->ValueAt(pos + 2) << 14);
                return 3;
            }
            bits = bits >> 2;
            bits = bits | (Data->ValueAt(pos + 1) << 6);
            bits = bits | (Data->ValueAt(pos + 2) << 14);
            *value = bits | (Data->ValueAt(pos + 3) << 22);
            return 4;
        }

        // src: PDB 1.10.155 (Sizes): the bytes that follow the first one, by edge code
        template <class Container>
        const unsigned char PathDataDecoder<Container>::Sizes[16] = {1, 2, 1, 2, 1, 2, 3, 4, 2, 3, 4, 5, 6, 7, 8, 9};

        // An edge as its kind and relative coordinates: codes 0-1 horizontal (12 or 20 bits), 2-3 vertical, 4-7 lines
        // (6, 10, 14 or 18 bits per value), 8-15 quadratic curves (5 to 19 bits per value). The value's top part is
        // read signed. Returns the bytes read.
        template <class Container>
        unsigned int PathDataDecoder<Container>::ReadEdge(unsigned int pos, int* edge) const
        {
            unsigned char raw[10];
            unsigned int length = ReadRawEdge(pos, raw);

            switch (raw[0] & 0xF)
            {
            case 0:
                edge[0] = Edge_HLine;
                edge[1] = int(raw[0] >> 4) | ((signed char)raw[1] << 4);
                break;
            case 1:
                edge[0] = Edge_HLine;
                edge[1] = int(raw[0] >> 4) | int(raw[1] << 4) | ((signed char)raw[2] << 12);
                break;
            case 2:
                edge[0] = Edge_VLine;
                edge[1] = int(raw[0] >> 4) | ((signed char)raw[1] << 4);
                break;
            case 3:
                edge[0] = Edge_VLine;
                edge[1] = int(raw[0] >> 4) | int(raw[1] << 4) | ((signed char)raw[2] << 12);
                break;
            case 4:
                edge[0] = Edge_Line;
                edge[1] = int(raw[0] >> 4) | ((signed char)(raw[1] << 6) >> 2);
                edge[2] = (signed char)raw[1] >> 2;
                break;
            case 5:
                edge[0] = Edge_Line;
                edge[1] = int(raw[0] >> 4) | ((signed char)(raw[1] << 2) << 2);
                edge[2] = int(raw[1] >> 6) | ((signed char)raw[2] << 2);
                break;
            case 6:
                edge[0] = Edge_Line;
                edge[1] = int(raw[0] >> 4) | int(raw[1] << 4) | ((signed char)(raw[2] << 6) << 6);
                edge[2] = int(raw[2] >> 2) | ((signed char)raw[3] << 6);
                break;
            case 7:
                edge[0] = Edge_Line;
                edge[1] = int(raw[0] >> 4) | int(raw[1] << 4) | ((signed char)(raw[2] << 2) << 10);
                edge[2] = int(raw[2] >> 6) | int(raw[3] << 2) | ((signed char)raw[4] << 10);
                break;
            case 8:
                edge[0] = Edge_Quad;
                edge[1] = int(raw[0] >> 4) | ((signed char)(raw[1] << 7) >> 3);
                edge[2] = (signed char)(raw[1] << 2) >> 3;
                edge[3] = int(raw[1] >> 6) | ((signed char)(raw[2] << 5) >> 3);
                edge[4] = (signed char)raw[2] >> 3;
                break;
            case 9:
                edge[0] = Edge_Quad;
                edge[1] = int(raw[0] >> 4) | ((signed char)(raw[1] << 5) >> 1);
                edge[2] = int(raw[1] >> 3) | ((signed char)(raw[2] << 6) >> 1);
                edge[3] = int(raw[2] >> 2) | ((signed char)(raw[3] << 7) >> 1);
                edge[4] = (signed char)raw[3] >> 1;
                break;
            case 10:
                edge[0] = Edge_Quad;
                edge[1] = int(raw[0] >> 4) | ((signed char)(raw[1] << 3) << 1);
                edge[2] = int(raw[1] >> 5) | ((signed char)(raw[2] << 2) << 1);
                edge[3] = int(raw[2] >> 6) | ((signed char)(raw[3] << 1) << 1);
                edge[4] = int(raw[3] >> 7) | ((signed char)raw[4] << 1);
                break;
            case 11:
                edge[0] = Edge_Quad;
                edge[1] = int(raw[0] >> 4) | ((signed char)(raw[1] << 1) << 3);
                edge[2] = int(raw[1] >> 7) | int(raw[2] << 1) | ((signed char)(raw[3] << 6) << 3);
                edge[3] = int(raw[3] >> 2) | ((signed char)(raw[4] << 3) << 3);
                edge[4] = int(raw[4] >> 5) | ((signed char)raw[5] << 3);
                break;
            case 12:
                edge[0] = Edge_Quad;
                edge[1] = int(raw[0] >> 4) | int(raw[1] << 4) | ((signed char)(raw[2] << 7) << 5);
                edge[2] = int(raw[2] >> 1) | ((signed char)(raw[3] << 2) << 5);
                edge[3] = int(raw[3] >> 6) | int(raw[4] << 2) | ((signed char)(raw[5] << 5) << 5);
                edge[4] = int(raw[5] >> 3) | ((signed char)raw[6] << 5);
                break;
            case 13:
                edge[0] = Edge_Quad;
                edge[1] = int(raw[0] >> 4) | int(raw[1] << 4) | ((signed char)(raw[2] << 5) << 7);
                edge[2] = int(raw[2] >> 3) | int(raw[3] << 5) | ((signed char)(raw[4] << 6) << 7);
                edge[3] = int(raw[4] >> 2) | int(raw[5] << 6) | ((signed char)(raw[6] << 7) << 7);
                edge[4] = int(raw[6] >> 1) | ((signed char)raw[7] << 7);
                break;
            case 14:
                edge[0] = Edge_Quad;
                edge[1] = int(raw[0] >> 4) | int(raw[1] << 4) | ((signed char)(raw[2] << 3) << 9);
                edge[2] = int(raw[2] >> 5) | int(raw[3] << 3) | ((signed char)(raw[4] << 2) << 9);
                edge[3] = int(raw[4] >> 6) | int(raw[5] << 2) | ((signed char)(raw[6] << 1) << 9);
                edge[4] = int(raw[6] >> 7) | int(raw[7] << 1) | ((signed char)raw[8] << 9);
                break;
            case 15:
                edge[0] = Edge_Quad;
                edge[1] = int(raw[0] >> 4) | int(raw[1] << 4) | ((signed char)(raw[2] << 1) << 11);
                edge[2] = int(raw[2] >> 7) | int(raw[3] << 1) | int(raw[4] << 9) | ((signed char)(raw[5] << 6) << 11);
                edge[3] = int(raw[5] >> 2) | int(raw[6] << 6) | ((signed char)(raw[7] << 3) << 11);
                edge[4] = int(raw[7] >> 5) | int(raw[8] << 3) | ((signed char)raw[9] << 11);
                break;
            }
            return length;
        }

        // src: PDB 1.10.155 (members, methods): walks a glyph's contours and their edges; edges come out with
        // absolute coordinates, horizontal and vertical lines as plain lines
        template <class Container>
        class GlyphPathIterator
        {
        public:
            GlyphPathIterator(const Container& data) : Data(data) {}

            // the glyph's bounds, as four signed 15-bit values
            void ReadBounds(unsigned int pos)
            {
                int value;
                Pos = pos;
                Pos += Data.ReadSInt15(Pos, &value);
                XMin = (short)value;
                Pos += Data.ReadSInt15(Pos, &value);
                YMin = (short)value;
                Pos += Data.ReadSInt15(Pos, &value);
                XMax = (short)value;
                Pos += Data.ReadSInt15(Pos, &value);
                YMax = (short)value;
            }

            // the bounds, the contour count and the first contour's header
            void StartGlyph(unsigned int pos)
            {
                ReadBounds(pos);
                Pos += Data.ReadUInt15(Pos, &NumContours);
                readPathHeader();
            }

            bool IsFinished() const { return NumContours == 0; }
            void AdvancePath()
            {
                --NumContours;
                readPathHeader();
            }

            int GetMoveX() const { return MoveX; }
            int GetMoveY() const { return MoveY; }

            bool IsPathFinished() const { return NumEdges == 0; }

            void ReadEdge(int* edge)
            {
                EdgePos += Data.ReadEdge(EdgePos, edge);
                switch (edge[0])
                {
                case PathDataTypes::Edge_HLine:
                    MoveX += edge[1];
                    edge[0] = PathDataTypes::Edge_Line;
                    edge[1] = MoveX;
                    edge[2] = MoveY;
                    break;
                case PathDataTypes::Edge_VLine:
                    MoveY += edge[1];
                    edge[0] = PathDataTypes::Edge_Line;
                    edge[1] = MoveX;
                    edge[2] = MoveY;
                    break;
                case PathDataTypes::Edge_Line:
                    MoveX += edge[1];
                    MoveY += edge[2];
                    edge[1] = MoveX;
                    edge[2] = MoveY;
                    break;
                case PathDataTypes::Edge_Quad:
                    MoveX += edge[1];
                    MoveY += edge[2];
                    edge[1] = MoveX;
                    edge[2] = MoveY;
                    MoveX += edge[3];
                    MoveY += edge[4];
                    edge[3] = MoveX;
                    edge[4] = MoveY;
                    break;
                }
                if (NumEdges)
                    --NumEdges;

                // a contour stored elsewhere (shared) returns to where the headers continue
                if (NumEdges == 0 && JumpToPos)
                    Pos = EdgePos;
            }

        private:
            void readPathHeader();

            PathDataDecoder<Container> Data;
            unsigned int Pos;
            short XMin;
            short YMin;
            short XMax;
            short YMax;
            int MoveX;
            int MoveY;
            unsigned int NumContours;
            unsigned int NumEdges;
            unsigned int EdgePos;
            bool JumpToPos;
        };

        // A contour's header: its start point and its edge count. An odd stored count is the position of a contour
        // stored elsewhere (shared), whose own count is read there; the edges are then read from that position.
        template <class Container>
        void GlyphPathIterator<Container>::readPathHeader()
        {
            if (NumContours)
            {
                Pos += Data.ReadSInt15(Pos, &MoveX);
                Pos += Data.ReadSInt15(Pos, &MoveY);
                Pos += Data.ReadUInt30(Pos, &NumEdges);

                EdgePos = Pos;
                JumpToPos = true;
                if (NumEdges & 1)
                {
                    EdgePos = NumEdges >> 1;
                    EdgePos += Data.ReadUInt30(EdgePos, &NumEdges);
                    JumpToPos = false;
                }
                NumEdges >>= 1;
            }
        }

        // src: PDB 1.10.155 (members, methods)
        template <class Container>
        class CompactedFont
        {
        public:
            unsigned int GetNumGlyphs() const { return NumGlyphs; }
            unsigned int GetNominalSize() const { return NominalSize; }
            void GetGlyphShape(unsigned int glyphIndex, GlyphPathIterator<Container>* glyph) const;

            uint8_t unknown000[0x10];

        private:
            // each glyph's entry in the info table is 8 bytes: code, advance, then its data position
            unsigned int getGlyphPos(unsigned int glyphIndex) const
            {
                return Decoder.ReadUInt32fixlen(GlyphInfoTablePos + glyphIndex * 8 + 4);
            }

        public:
            const PathDataDecoder<Container> Decoder;
            unsigned int NumGlyphs;
            unsigned int GlyphInfoTablePos;
            uint8_t unknown020[0x24];
            unsigned int NominalSize;
            uint8_t unknown048[0x10];
        };

        template <class Container>
        void CompactedFont<Container>::GetGlyphShape(unsigned int glyphIndex, GlyphPathIterator<Container>* glyph) const
        {
            glyph->StartGlyph(getGlyphPos(glyphIndex));
        }

        // src: PDB 1.10.155 (base, members, GetContainer, GetCompactedFont)
        class FontDataCompactedGfx : public Render::Font
        {
        public:
            const ArrayUnsafeLH_POD<unsigned char, 261>& GetContainer() const { return Container; }
            const CompactedFont<ArrayUnsafeLH_POD<unsigned char, 261> >& GetCompactedFont() const { return CompactedFontValue; }

            ArrayUnsafeLH_POD<unsigned char, 261> Container;
            CompactedFont<ArrayUnsafeLH_POD<unsigned char, 261> > CompactedFontValue;
        };

        // src: PDB 1.10.155 (member, constructor): glyph coordinates are stored for a nominal size and scaled to a
        // 1024-unit em
        struct Normalizer
        {
            Normalizer(unsigned int nominalSize) : NominalSize(nominalSize) {}

            template <class T>
            T Scale(T value) const
            {
                return value * T(1024) / T(NominalSize);
            }

            unsigned int NominalSize;
        };
    }
}

using namespace Scaleform;
using namespace Scaleform::Render;
using namespace Scaleform::GFx;

// GetGlyphShape<FontDataCompactedGfx> (src: PDB 1.10.155 function name; a file-static template, not in the shared map)
// Rebuilds a glyph's outline from the compacted font into the shape, scaled to the 1024-unit em; returns false for a
// glyph index out of range or a glyph without contours.
bool Scaleform_GFx_GetGlyphShape_Scaleform_GFx_FontDataCompactedGfx(const FontDataCompactedGfx& font, unsigned int glyphIndex, GlyphShape* shape)
{
    if (glyphIndex >= font.GetCompactedFont().GetNumGlyphs())
        return false;

    GlyphPathIterator<ArrayUnsafeLH_POD<unsigned char, 261> > glyph(font.GetContainer());
    font.GetCompactedFont().GetGlyphShape(glyphIndex, &glyph);
    Normalizer normalizer(font.GetCompactedFont().GetNominalSize());

    ShapePosInfo position(0);

    shape->Clear();
    while (!glyph.IsFinished())
    {
        shape->StartPath(&position, Shape_NewPath, 1, 0, 0, normalizer.Scale((float)glyph.GetMoveX()),
                         (float)normalizer.Scale(glyph.GetMoveY()));

        int edge[5];
        bool hasEdges = false;
        while (!glyph.IsPathFinished())
        {
            glyph.ReadEdge(edge);
            if (edge[0] == PathDataTypes::Edge_Line)
            {
                shape->LineTo(&position, normalizer.Scale((float)edge[1]), normalizer.Scale((float)edge[2]));
                hasEdges = true;
            }
            else
            {
                shape->QuadTo(&position, normalizer.Scale((float)edge[1]), normalizer.Scale((float)edge[2]),
                              normalizer.Scale((float)edge[3]), normalizer.Scale((float)edge[4]));
                hasEdges = true;
            }
        }

        if (hasEdges)
        {
            shape->ClosePath(&position);
            shape->EndPath();
        }
        glyph.AdvancePath();
    }

    if (!shape->IsEmpty())
    {
        shape->EndShape();
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_GFx_GetGlyphShape_Scaleform_GFx_FontDataCompactedGfx

// @f4 0x1423047f0  Scaleform/gfx/GFx_FontResource.cpp:944
namespace ns_Scaleform_GFx_GetGlyphShape_Scaleform_GFx_FontDataCompactedSwf {
// src: PDB 1.10.155 (class, member, method, parameter, enumerator and local names, layouts, base classes, template
// arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, GetCapacity)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 GetCapacity() const { return Capacity; }

        unsigned __int64 Capacity;
    };

    template <int Id>
    class AllocatorBaseLH
    {
    };

    // src: PDB 1.10.155 (Construct, DestructArray): plain data is copied in and needs no destruction
    template <class T>
    class ConstructorPOD
    {
    public:
        static void Construct(void* place, const T& source) { *static_cast<T*>(place) = source; }
        static void DestructArray(T*, unsigned __int64) {}
    };

    // src: PDB 1.10.155 (bases)
    template <class T, int Id>
    struct AllocatorLH_POD : AllocatorBaseLH<Id>, ConstructorPOD<T>
    {
    };

    // src: PDB 1.10.155 (members, Reserve, ResizeNoConstruct)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);

        // the new size without constructing the added elements: the caller does that
        void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize)
        {
            unsigned __int64 previousSize = Size;
            if (newSize < previousSize)
            {
                Allocation::DestructArray(Data + newSize, previousSize - newSize);
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, Resize, PushBack): the array itself is the address that names its heap
    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
        // plain data: the added elements need no construction
        void Resize(unsigned __int64 newSize) { this->ResizeNoConstruct(this, newSize); }

        void PushBack(const T& value)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            Allocation::Construct(this->Data + this->Size - 1, value);
        }
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, Clear, PushBack)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        void Clear() { Data.Resize(0); }
        void PushBack(const T& value) { Data.PushBack(value); }

        ArrayData<T, Allocation, Sizing> Data;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Id, class Sizing>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, Id>, Sizing> >
    {
    };

    // src: PDB 1.10.155 (members, ValueAt): pages of 1 << PageShift elements
    template <class T, int PageShift, int PtrPoolIncrement, int Id>
    class ArrayPagedLH_POD
    {
    public:
        T ValueAt(unsigned __int64 index) const { return Pages[index >> PageShift][index & ((1 << PageShift) - 1)]; }

        uint8_t unknown000[0x8];
        unsigned __int64 Size;
        unsigned __int64 NumPages;
        unsigned __int64 MaxPages;
        T** Pages;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (enumerators)
        enum ShapePathType
        {
            Shape_EndShape = 0,
            Shape_NewPath = 1,
            Shape_NewLayer = 2
        };

        // src: PDB 1.10.155 (members, constructor)
        struct ShapePosInfo
        {
            ShapePosInfo(unsigned int position)
                : Pos(position), StartX(0), StartY(0), LastX(0), LastY(0), FillBase(0), StrokeBase(0), NumFillBits(0),
                  NumStrokeBits(0), Fill0(0), Fill1(0), Stroke(0), Sfactor(1.0f), Initialized(false)
            {
            }

            unsigned int Pos;
            int StartX;
            int StartY;
            int LastX;
            int LastY;
            unsigned int FillBase;
            unsigned int StrokeBase;
            unsigned int NumFillBits;
            unsigned int NumStrokeBits;
            unsigned int Fill0;
            unsigned int Fill1;
            unsigned int Stroke;
            float Sfactor;
            bool Initialized;
        };

        struct PathDataPackerTypes
        {
        };

        // src: PDB 1.10.155 (base, member, constructor, writers): appends packed path data to a byte array
        template <class Container>
        class PathDataEncoder : public PathDataPackerTypes
        {
        public:
            PathDataEncoder(Container& data) : Data(&data) {}

            unsigned int WriteUInt15(unsigned int value);

            // 6, 14, 22 or 30 bits: the low two bits of the first byte say how many bytes follow
            unsigned int WriteUInt30(unsigned int value)
            {
                if (value < (1 << 6))
                {
                    Data->PushBack((unsigned char)(value << 2));
                    return 1;
                }
                if (value < (1 << 14))
                {
                    Data->PushBack((unsigned char)((value << 2) | 1));
                    Data->PushBack((unsigned char)(value >> 6));
                    return 2;
                }
                if (value < (1 << 22))
                {
                    Data->PushBack((unsigned char)((value << 2) | 2));
                    Data->PushBack((unsigned char)(value >> 6));
                    Data->PushBack((unsigned char)(value >> 14));
                    return 3;
                }
                Data->PushBack((unsigned char)((value << 2) | 3));
                Data->PushBack((unsigned char)(value >> 6));
                Data->PushBack((unsigned char)(value >> 14));
                Data->PushBack((unsigned char)(value >> 22));
                return 4;
            }

            unsigned int WriteSInt30(int value);
            unsigned int WriteHLine(int x);
            unsigned int WriteVLine(int y);
            unsigned int WriteLine(int x, int y);
            unsigned int WriteQuad(int cx, int cy, int ax, int ay);

            // the code that ends a path
            unsigned int WriteEndPath()
            {
                Data->PushBack(15);
                return 1;
            }

            Container* Data;
        };

        // 7 or 15 bits: the low bit of the first byte says whether a second byte follows
        template <class Container>
        inline unsigned int PathDataEncoder<Container>::WriteUInt15(unsigned int value)
        {
            if (value < (1 << 7))
            {
                Data->PushBack((unsigned char)(value << 1));
                return 1;
            }
            Data->PushBack((unsigned char)((value << 1) | 1));
            Data->PushBack((unsigned char)(value >> 7));
            return 2;
        }

        // a signed value as 6, 14, 22 or 30 bits after a 2-bit width code
        template <class Container>
        unsigned int PathDataEncoder<Container>::WriteSInt30(int value)
        {
            if (value >= -32 && value <= 31)
            {
                Data->PushBack((unsigned char)(value << 2));
                return 1;
            }
            if (value >= -8192 && value <= 8191)
            {
                Data->PushBack((unsigned char)((value << 2) | 1));
                Data->PushBack((unsigned char)(value >> 6));
                return 2;
            }
            if (value >= -2097152 && value <= 2097151)
            {
                Data->PushBack((unsigned char)((value << 2) | 2));
                Data->PushBack((unsigned char)(value >> 6));
                Data->PushBack((unsigned char)(value >> 14));
                return 3;
            }
            Data->PushBack((unsigned char)((value << 2) | 3));
            Data->PushBack((unsigned char)(value >> 6));
            Data->PushBack((unsigned char)(value >> 14));
            Data->PushBack((unsigned char)(value >> 22));
            return 4;
        }

        // src: PDB 1.10.155 (members, constructor, methods): writes path records in the shape's units, positions
        // relative to the previous point
        template <class Container>
        class ShapeDataPackedEncoder
        {
        public:
            ShapeDataPackedEncoder(Container* container, float multiplier) : Encoder(*container), Multiplier(multiplier) {}

            void StartPath(ShapePosInfo* pos, ShapePathType type, unsigned int leftStyle, unsigned int rightStyle,
                           unsigned int strokeStyle, float startX, float startY)
            {
                Encoder.WriteUInt15(type);
                Encoder.WriteUInt30(leftStyle);
                Encoder.WriteUInt30(rightStyle);
                Encoder.WriteUInt30(strokeStyle);
                Encoder.WriteSInt30(pos->StartX = pos->LastX = int(startX * Multiplier));
                Encoder.WriteSInt30(pos->StartY = pos->LastY = int(startY * Multiplier));
            }

            void LineTo(ShapePosInfo* pos, float x, float y)
            {
                int stepX = int(x * Multiplier) - pos->LastX;
                int stepY = int(y * Multiplier) - pos->LastY;
                if (stepY == 0)
                    Encoder.WriteHLine(stepX);
                else if (stepX == 0)
                    Encoder.WriteVLine(stepY);
                else
                    Encoder.WriteLine(stepX, stepY);
                pos->LastX += stepX;
                pos->LastY += stepY;
            }

            void QuadTo(ShapePosInfo* pos, float cx, float cy, float ax, float ay)
            {
                int controlX = int(cx * Multiplier) - pos->LastX;
                int controlY = int(cy * Multiplier) - pos->LastY;
                int anchorX = int(ax * Multiplier) - pos->LastX;
                int anchorY = int(ay * Multiplier) - pos->LastY;
                Encoder.WriteQuad(controlX, controlY, anchorX, anchorY);
                pos->LastX += anchorX;
                pos->LastY += anchorY;
            }

            // a closing line back to the start, when the path does not end there
            void ClosePath(ShapePosInfo* pos)
            {
                if (pos->LastX != pos->StartX || pos->LastY != pos->StartY)
                {
                    int stepX = pos->StartX - pos->LastX;
                    int stepY = pos->StartY - pos->LastY;
                    if (stepY == 0)
                        Encoder.WriteHLine(stepX);
                    else if (stepX == 0)
                        Encoder.WriteVLine(stepY);
                    else
                        Encoder.WriteLine(stepX, stepY);
                    pos->LastX += stepX;
                    pos->LastY += stepY;
                }
            }

            void EndPath() { Encoder.WriteEndPath(); }

            PathDataEncoder<Container> Encoder;
            float Multiplier;
        };

        // src: PDB 1.10.155 (slots 0 and 1)
        class ShapeDataInterface
        {
        public:
            virtual ~ShapeDataInterface();
            virtual bool IsEmpty() const;

            uint8_t unknown008[0x8];
        };

        // src: PDB 1.10.155 (base, members, methods): each edit builds an encoder over the container
        template <class Container>
        class ShapeDataPacked : public ShapeDataInterface
        {
        public:
            void StartPath(ShapePosInfo* pos, ShapePathType type, unsigned int leftStyle, unsigned int rightStyle,
                           unsigned int strokeStyle, float startX, float startY)
            {
                ShapeDataPackedEncoder<Container> encoder(pContainer, Multiplier);
                encoder.StartPath(pos, type, leftStyle, rightStyle, strokeStyle, startX, startY);
            }

            void LineTo(ShapePosInfo* pos, float x, float y)
            {
                ShapeDataPackedEncoder<Container> encoder(pContainer, Multiplier);
                encoder.LineTo(pos, x, y);
            }

            void QuadTo(ShapePosInfo* pos, float cx, float cy, float ax, float ay)
            {
                ShapeDataPackedEncoder<Container> encoder(pContainer, Multiplier);
                encoder.QuadTo(pos, cx, cy, ax, ay);
            }

            void ClosePath(ShapePosInfo* pos)
            {
                ShapeDataPackedEncoder<Container> encoder(pContainer, Multiplier);
                encoder.ClosePath(pos);
            }

            void EndPath()
            {
                ShapeDataPackedEncoder<Container> encoder(pContainer, Multiplier);
                encoder.EndPath();
            }

            void EndShape();

            Container* pContainer;
            uint8_t unknown018[0x10];
            unsigned int StartingPos;
            float Multiplier;
            uint8_t unknown030[0x30];
        };

        // src: PDB 1.10.155 (base, members, Clear, IsEmpty): a glyph's outline in its own byte array
        class GlyphShape : public ShapeDataPacked<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >
        {
        public:
            void Clear() { Data.Clear(); }
            virtual bool IsEmpty() const;

            ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> Data;
            unsigned int HintedSize;
            uint8_t unknown07c[0x14];
        };

        // src: PDB 1.10.155 (slot 0)
        class Font
        {
        public:
            virtual ~Font();

            uint8_t unknown008[0x30];
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (enumerators)
        struct PathDataTypes
        {
            enum EdgeType
            {
                Edge_HLine = 0,
                Edge_VLine = 1,
                Edge_Line = 2,
                Edge_Quad = 3
            };
        };

        // src: PDB 1.10.155 (base, members, constructor, ReadRawEdge, ReadEdge)
        template <class Container>
        class PathDataDecoder : public PathDataTypes
        {
        public:
            PathDataDecoder(const Container& data) : Data(&data) {}

            // four bytes, low byte first
            unsigned int ReadUInt32fixlen(unsigned int pos) const
            {
                return Data->ValueAt(pos) | (Data->ValueAt(pos + 1) << 8) | (Data->ValueAt(pos + 2) << 16) |
                       (Data->ValueAt(pos + 3) << 24);
            }

            unsigned int ReadSInt15(unsigned int pos, int* value) const;
            unsigned int ReadUInt15(unsigned int pos, unsigned int* value) const;
            unsigned int ReadUInt30(unsigned int pos, unsigned int* value) const;

            // the edge's bytes as stored: the low 4 bits of the first byte are its code, which gives the byte count
            unsigned int ReadRawEdge(unsigned int pos, unsigned char* raw) const
            {
                *raw = Data->ValueAt(pos++);
                unsigned int extra = Sizes[*raw & 0xF];
                unsigned int i;
                ++raw;
                for (i = 0; i < extra; i++)
                    *raw++ = Data->ValueAt(pos++);
                return extra + 1;
            }

            unsigned int ReadEdge(unsigned int pos, int* edge) const;

            const Container* Data;
            static const unsigned char Sizes[16];
        };

        // 7 or 15 bits, signed: the low bit of the first byte says whether a second byte follows
        template <class Container>
        inline unsigned int PathDataDecoder<Container>::ReadSInt15(unsigned int pos, int* value) const
        {
            int first = (signed char)Data->ValueAt(pos);
            if ((first & 1) == 0)
            {
                *value = first >> 1;
                return 1;
            }
            first = (first >> 1) & 0x7F;
            *value = first | ((signed char)Data->ValueAt(pos + 1) << 7);
            return 2;
        }

        // 7 or 15 bits, unsigned, in the same layout
        template <class Container>
        inline unsigned int PathDataDecoder<Container>::ReadUInt15(unsigned int pos, unsigned int* value) const
        {
            unsigned int first = (unsigned char)Data->ValueAt(pos);
            if ((first & 1) == 0)
            {
                *value = first >> 1;
                return 1;
            }
            first = first >> 1;
            *value = first | ((unsigned char)Data->ValueAt(pos + 1) << 7);
            return 2;
        }

        // 6, 14, 22 or 30 bits: the low two bits of the first byte say how many bytes follow
        template <class Container>
        unsigned int PathDataDecoder<Container>::ReadUInt30(unsigned int pos, unsigned int* value) const
        {
            unsigned int bits = (unsigned char)Data->ValueAt(pos);
            switch (bits & 3)
            {
            case 0:
                *value = bits >> 2;
                return 1;
            case 1:
                bits = bits >> 2;
                *value = bits | (Data->ValueAt(pos + 1) << 6);
                return 2;
            case 2:
                bits = bits >> 2;
                bits = bits | (Data->ValueAt(pos + 1) << 6);
                *value = bits | (Data->ValueAt(pos + 2) << 14);
                return 3;
            }
            bits = bits >> 2;
            bits = bits | (Data->ValueAt(pos + 1) << 6);
            bits = bits | (Data->ValueAt(pos + 2) << 14);
            *value = bits | (Data->ValueAt(pos + 3) << 22);
            return 4;
        }

        // src: PDB 1.10.155 (Sizes): the bytes that follow the first one, by edge code
        template <class Container>
        const unsigned char PathDataDecoder<Container>::Sizes[16] = {1, 2, 1, 2, 1, 2, 3, 4, 2, 3, 4, 5, 6, 7, 8, 9};

        // An edge as its kind and relative coordinates: codes 0-1 horizontal (12 or 20 bits), 2-3 vertical, 4-7 lines
        // (6, 10, 14 or 18 bits per value), 8-15 quadratic curves (5 to 19 bits per value). The value's top part is
        // read signed. Returns the bytes read.
        template <class Container>
        unsigned int PathDataDecoder<Container>::ReadEdge(unsigned int pos, int* edge) const
        {
            unsigned char raw[10];
            unsigned int length = ReadRawEdge(pos, raw);

            switch (raw[0] & 0xF)
            {
            case 0:
                edge[0] = Edge_HLine;
                edge[1] = int(raw[0] >> 4) | ((signed char)raw[1] << 4);
                break;
            case 1:
                edge[0] = Edge_HLine;
                edge[1] = int(raw[0] >> 4) | int(raw[1] << 4) | ((signed char)raw[2] << 12);
                break;
            case 2:
                edge[0] = Edge_VLine;
                edge[1] = int(raw[0] >> 4) | ((signed char)raw[1] << 4);
                break;
            case 3:
                edge[0] = Edge_VLine;
                edge[1] = int(raw[0] >> 4) | int(raw[1] << 4) | ((signed char)raw[2] << 12);
                break;
            case 4:
                edge[0] = Edge_Line;
                edge[1] = int(raw[0] >> 4) | ((signed char)(raw[1] << 6) >> 2);
                edge[2] = (signed char)raw[1] >> 2;
                break;
            case 5:
                edge[0] = Edge_Line;
                edge[1] = int(raw[0] >> 4) | ((signed char)(raw[1] << 2) << 2);
                edge[2] = int(raw[1] >> 6) | ((signed char)raw[2] << 2);
                break;
            case 6:
                edge[0] = Edge_Line;
                edge[1] = int(raw[0] >> 4) | int(raw[1] << 4) | ((signed char)(raw[2] << 6) << 6);
                edge[2] = int(raw[2] >> 2) | ((signed char)raw[3] << 6);
                break;
            case 7:
                edge[0] = Edge_Line;
                edge[1] = int(raw[0] >> 4) | int(raw[1] << 4) | ((signed char)(raw[2] << 2) << 10);
                edge[2] = int(raw[2] >> 6) | int(raw[3] << 2) | ((signed char)raw[4] << 10);
                break;
            case 8:
                edge[0] = Edge_Quad;
                edge[1] = int(raw[0] >> 4) | ((signed char)(raw[1] << 7) >> 3);
                edge[2] = (signed char)(raw[1] << 2) >> 3;
                edge[3] = int(raw[1] >> 6) | ((signed char)(raw[2] << 5) >> 3);
                edge[4] = (signed char)raw[2] >> 3;
                break;
            case 9:
                edge[0] = Edge_Quad;
                edge[1] = int(raw[0] >> 4) | ((signed char)(raw[1] << 5) >> 1);
                edge[2] = int(raw[1] >> 3) | ((signed char)(raw[2] << 6) >> 1);
                edge[3] = int(raw[2] >> 2) | ((signed char)(raw[3] << 7) >> 1);
                edge[4] = (signed char)raw[3] >> 1;
                break;
            case 10:
                edge[0] = Edge_Quad;
                edge[1] = int(raw[0] >> 4) | ((signed char)(raw[1] << 3) << 1);
                edge[2] = int(raw[1] >> 5) | ((signed char)(raw[2] << 2) << 1);
                edge[3] = int(raw[2] >> 6) | ((signed char)(raw[3] << 1) << 1);
                edge[4] = int(raw[3] >> 7) | ((signed char)raw[4] << 1);
                break;
            case 11:
                edge[0] = Edge_Quad;
                edge[1] = int(raw[0] >> 4) | ((signed char)(raw[1] << 1) << 3);
                edge[2] = int(raw[1] >> 7) | int(raw[2] << 1) | ((signed char)(raw[3] << 6) << 3);
                edge[3] = int(raw[3] >> 2) | ((signed char)(raw[4] << 3) << 3);
                edge[4] = int(raw[4] >> 5) | ((signed char)raw[5] << 3);
                break;
            case 12:
                edge[0] = Edge_Quad;
                edge[1] = int(raw[0] >> 4) | int(raw[1] << 4) | ((signed char)(raw[2] << 7) << 5);
                edge[2] = int(raw[2] >> 1) | ((signed char)(raw[3] << 2) << 5);
                edge[3] = int(raw[3] >> 6) | int(raw[4] << 2) | ((signed char)(raw[5] << 5) << 5);
                edge[4] = int(raw[5] >> 3) | ((signed char)raw[6] << 5);
                break;
            case 13:
                edge[0] = Edge_Quad;
                edge[1] = int(raw[0] >> 4) | int(raw[1] << 4) | ((signed char)(raw[2] << 5) << 7);
                edge[2] = int(raw[2] >> 3) | int(raw[3] << 5) | ((signed char)(raw[4] << 6) << 7);
                edge[3] = int(raw[4] >> 2) | int(raw[5] << 6) | ((signed char)(raw[6] << 7) << 7);
                edge[4] = int(raw[6] >> 1) | ((signed char)raw[7] << 7);
                break;
            case 14:
                edge[0] = Edge_Quad;
                edge[1] = int(raw[0] >> 4) | int(raw[1] << 4) | ((signed char)(raw[2] << 3) << 9);
                edge[2] = int(raw[2] >> 5) | int(raw[3] << 3) | ((signed char)(raw[4] << 2) << 9);
                edge[3] = int(raw[4] >> 6) | int(raw[5] << 2) | ((signed char)(raw[6] << 1) << 9);
                edge[4] = int(raw[6] >> 7) | int(raw[7] << 1) | ((signed char)raw[8] << 9);
                break;
            case 15:
                edge[0] = Edge_Quad;
                edge[1] = int(raw[0] >> 4) | int(raw[1] << 4) | ((signed char)(raw[2] << 1) << 11);
                edge[2] = int(raw[2] >> 7) | int(raw[3] << 1) | int(raw[4] << 9) | ((signed char)(raw[5] << 6) << 11);
                edge[3] = int(raw[5] >> 2) | int(raw[6] << 6) | ((signed char)(raw[7] << 3) << 11);
                edge[4] = int(raw[7] >> 5) | int(raw[8] << 3) | ((signed char)raw[9] << 11);
                break;
            }
            return length;
        }

        // src: PDB 1.10.155 (members, methods): walks a glyph's contours and their edges; edges come out with
        // absolute coordinates, horizontal and vertical lines as plain lines
        template <class Container>
        class GlyphPathIterator
        {
        public:
            GlyphPathIterator(const Container& data) : Data(data) {}

            // the glyph's bounds, as four signed 15-bit values
            void ReadBounds(unsigned int pos)
            {
                int value;
                Pos = pos;
                Pos += Data.ReadSInt15(Pos, &value);
                XMin = (short)value;
                Pos += Data.ReadSInt15(Pos, &value);
                YMin = (short)value;
                Pos += Data.ReadSInt15(Pos, &value);
                XMax = (short)value;
                Pos += Data.ReadSInt15(Pos, &value);
                YMax = (short)value;
            }

            // the bounds, the contour count and the first contour's header
            void StartGlyph(unsigned int pos)
            {
                ReadBounds(pos);
                Pos += Data.ReadUInt15(Pos, &NumContours);
                readPathHeader();
            }

            bool IsFinished() const { return NumContours == 0; }
            void AdvancePath()
            {
                --NumContours;
                readPathHeader();
            }

            int GetMoveX() const { return MoveX; }
            int GetMoveY() const { return MoveY; }

            bool IsPathFinished() const { return NumEdges == 0; }

            void ReadEdge(int* edge)
            {
                EdgePos += Data.ReadEdge(EdgePos, edge);
                switch (edge[0])
                {
                case PathDataTypes::Edge_HLine:
                    MoveX += edge[1];
                    edge[0] = PathDataTypes::Edge_Line;
                    edge[1] = MoveX;
                    edge[2] = MoveY;
                    break;
                case PathDataTypes::Edge_VLine:
                    MoveY += edge[1];
                    edge[0] = PathDataTypes::Edge_Line;
                    edge[1] = MoveX;
                    edge[2] = MoveY;
                    break;
                case PathDataTypes::Edge_Line:
                    MoveX += edge[1];
                    MoveY += edge[2];
                    edge[1] = MoveX;
                    edge[2] = MoveY;
                    break;
                case PathDataTypes::Edge_Quad:
                    MoveX += edge[1];
                    MoveY += edge[2];
                    edge[1] = MoveX;
                    edge[2] = MoveY;
                    MoveX += edge[3];
                    MoveY += edge[4];
                    edge[3] = MoveX;
                    edge[4] = MoveY;
                    break;
                }
                if (NumEdges)
                    --NumEdges;

                // a contour stored elsewhere (shared) returns to where the headers continue
                if (NumEdges == 0 && JumpToPos)
                    Pos = EdgePos;
            }

        private:
            void readPathHeader();

            PathDataDecoder<Container> Data;
            unsigned int Pos;
            short XMin;
            short YMin;
            short XMax;
            short YMax;
            int MoveX;
            int MoveY;
            unsigned int NumContours;
            unsigned int NumEdges;
            unsigned int EdgePos;
            bool JumpToPos;
        };

        // A contour's header: its start point and its edge count. An odd stored count is the position of a contour
        // stored elsewhere (shared), whose own count is read there; the edges are then read from that position.
        template <class Container>
        void GlyphPathIterator<Container>::readPathHeader()
        {
            if (NumContours)
            {
                Pos += Data.ReadSInt15(Pos, &MoveX);
                Pos += Data.ReadSInt15(Pos, &MoveY);
                Pos += Data.ReadUInt30(Pos, &NumEdges);

                EdgePos = Pos;
                JumpToPos = true;
                if (NumEdges & 1)
                {
                    EdgePos = NumEdges >> 1;
                    EdgePos += Data.ReadUInt30(EdgePos, &NumEdges);
                    JumpToPos = false;
                }
                NumEdges >>= 1;
            }
        }

        // src: PDB 1.10.155 (members, methods)
        template <class Container>
        class CompactedFont
        {
        public:
            unsigned int GetNumGlyphs() const { return NumGlyphs; }
            unsigned int GetNominalSize() const { return NominalSize; }
            void GetGlyphShape(unsigned int glyphIndex, GlyphPathIterator<Container>* glyph) const;

            uint8_t unknown000[0x10];

        private:
            // each glyph's entry in the info table is 8 bytes: code, advance, then its data position
            unsigned int getGlyphPos(unsigned int glyphIndex) const
            {
                return Decoder.ReadUInt32fixlen(GlyphInfoTablePos + glyphIndex * 8 + 4);
            }

        public:
            const PathDataDecoder<Container> Decoder;
            unsigned int NumGlyphs;
            unsigned int GlyphInfoTablePos;
            uint8_t unknown020[0x24];
            unsigned int NominalSize;
            uint8_t unknown048[0x10];
        };

        template <class Container>
        void CompactedFont<Container>::GetGlyphShape(unsigned int glyphIndex, GlyphPathIterator<Container>* glyph) const
        {
            glyph->StartGlyph(getGlyphPos(glyphIndex));
        }

        // src: PDB 1.10.155 (base, members, GetContainer, GetCompactedFont)
        class FontDataCompactedSwf : public Render::Font
        {
        public:
            const ArrayPagedLH_POD<unsigned char, 12, 256, 261>& GetContainer() const { return Container; }
            const CompactedFont<ArrayPagedLH_POD<unsigned char, 12, 256, 261> >& GetCompactedFont() const
            {
                return CompactedFontValue;
            }

            ArrayPagedLH_POD<unsigned char, 12, 256, 261> Container;
            CompactedFont<ArrayPagedLH_POD<unsigned char, 12, 256, 261> > CompactedFontValue;
        };

        // src: PDB 1.10.155 (member, constructor): glyph coordinates are stored for a nominal size and scaled to a
        // 1024-unit em
        struct Normalizer
        {
            Normalizer(unsigned int nominalSize) : NominalSize(nominalSize) {}

            template <class T>
            T Scale(T value) const
            {
                return value * T(1024) / T(NominalSize);
            }

            unsigned int NominalSize;
        };
    }
}

using namespace Scaleform;
using namespace Scaleform::Render;
using namespace Scaleform::GFx;

// GetGlyphShape<FontDataCompactedSwf> (src: PDB 1.10.155 function name; a file-static template, not in the shared map)
// Rebuilds a glyph's outline from the compacted font into the shape, scaled to the 1024-unit em; returns false for a
// glyph index out of range or a glyph without contours.
bool Scaleform_GFx_GetGlyphShape_Scaleform_GFx_FontDataCompactedSwf(const FontDataCompactedSwf& font, unsigned int glyphIndex, GlyphShape* shape)
{
    if (glyphIndex >= font.GetCompactedFont().GetNumGlyphs())
        return false;

    GlyphPathIterator<ArrayPagedLH_POD<unsigned char, 12, 256, 261> > glyph(font.GetContainer());
    font.GetCompactedFont().GetGlyphShape(glyphIndex, &glyph);
    Normalizer normalizer(font.GetCompactedFont().GetNominalSize());

    ShapePosInfo position(0);

    shape->Clear();
    while (!glyph.IsFinished())
    {
        shape->StartPath(&position, Shape_NewPath, 1, 0, 0, normalizer.Scale((float)glyph.GetMoveX()),
                         (float)normalizer.Scale(glyph.GetMoveY()));

        int edge[5];
        bool hasEdges = false;
        while (!glyph.IsPathFinished())
        {
            glyph.ReadEdge(edge);
            if (edge[0] == PathDataTypes::Edge_Line)
            {
                shape->LineTo(&position, normalizer.Scale((float)edge[1]), normalizer.Scale((float)edge[2]));
                hasEdges = true;
            }
            else
            {
                shape->QuadTo(&position, normalizer.Scale((float)edge[1]), normalizer.Scale((float)edge[2]),
                              normalizer.Scale((float)edge[3]), normalizer.Scale((float)edge[4]));
                hasEdges = true;
            }
        }

        if (hasEdges)
        {
            shape->ClosePath(&position);
            shape->EndPath();
        }
        glyph.AdvancePath();
    }

    if (!shape->IsEmpty())
    {
        shape->EndShape();
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_GFx_GetGlyphShape_Scaleform_GFx_FontDataCompactedSwf

// @f4 0x142304db0  Scaleform/kernel/sf_alg.h:401
namespace ns_Scaleform_Alg_QuickSort_Array {
// The caller's mode, passed as a small value type.  src: reasoned name
struct RangeLess {
    uint8_t m_uMode;   // +0x00
};

// Runs the operation on the object's payload.  src: traced callee
extern "C" void Scaleform_Alg_QuickSortSliced_Array(void* self, uint32_t uFlags, void* pPayload,
                              uint32_t uMode);

// The object holding the payload.  src: reasoned name
struct Self {
    uint8_t m_pad00[0x08];
    void* m_pPayload8;   // +0x08
};

// Runs the operation with the default flags and the caller's mode.
// src: reasoned name
void Scaleform_Alg_QuickSort_Array(Self* arr, RangeLess less)
{
    Scaleform_Alg_QuickSortSliced_Array(arr, 0, arr->m_pPayload8, less.m_uMode);
}
}   // namespace ns_Scaleform_Alg_QuickSort_Array

// @f4 0x142305030  Scaleform/kernel/sf_hash.h:263
namespace ns_Scaleform_HashSetBase_Set_ResourcePtr {
struct Resource;
extern void Scaleform_GFx_Resource_AddRef(Resource*);
extern void Scaleform_GFx_Resource_Release(Resource*);
struct ResourcePtr {
    int kind;
    Resource* resource;
    void Assign(const ResourcePtr& other) {
        if (!other.kind && other.resource) Scaleform_GFx_Resource_AddRef(other.resource);
        if (!kind && resource) Scaleform_GFx_Resource_Release(resource);
        kind = other.kind;
        resource = other.resource;
    }
};
struct NodeRef { const unsigned* id; const ResourcePtr* value; };
struct Entry { intptr_t next; size_t bucket; unsigned id; ResourcePtr value; };
struct Table { size_t count, mask; Entry entries[1]; };
struct HashSet {
    Table* table;
    intptr_t Find(const NodeRef& key, size_t hash) const {
        if (table) {
            size_t bucket = table->mask & hash;
            intptr_t index = bucket;
            const Entry* entry = &table->entries[index];
            if (entry->next != -2 && entry->bucket == bucket) {
                for (;;) {
                    if (entry->bucket == bucket && entry->id == *key.id) return index;
                    index = entry->next;
                    if (index == -1) break;
                    entry = &table->entries[index];
                }
            }
        }
        return -1;
    }
};
extern void Scaleform_HashSetBase_add_ResourcePtr(HashSet*, void*, const NodeRef&, size_t);
// src: PC_PDB_2019 0x142305030
void Scaleform_HashSetBase_Set_ResourcePtr(HashSet* set, void* pmemAddr, const NodeRef& key) {

    size_t size = sizeof(*key.id);
    size_t hash = 5381;
    do {
        hash = hash * 65599 + reinterpret_cast<const unsigned char*>(key.id)[--size];
    } while (size);
    intptr_t index = set->Find(key, hash);
    if (index >= 0) {
        Entry& entry = set->table->entries[index];
        entry.id = *key.id;
        entry.value.Assign(*key.value);
    } else {
        Scaleform_HashSetBase_add_ResourcePtr(set, pmemAddr, key, hash);
    }
}
}   // namespace ns_Scaleform_HashSetBase_Set_ResourcePtr

// @f4 0x142305170  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_HashNode_ushort_IdentityHash_GFx_FontResource {
namespace Scaleform {

template <class T> class IdentityHash {};
template <class T, class U, class H> struct HashNode {
    T first;
    U second;
    HashNode() {}
    HashNode(const HashNode& o) : first(o.first), second(o.second) {}
    struct NodeHashF {};
    struct NodeAltHashF {};
};
template <class T, int Stat> struct AllocatorLH {};

typedef HashNode<unsigned short, unsigned short, IdentityHash<unsigned short> > FontNode;

template <class C, class HashF> class HashsetNodeEntry {
public:
    __int64 NextInChain;
    C Value;
    HashsetNodeEntry(const C& key, __int64 next) : NextInChain(next), Value(key) {}
    HashsetNodeEntry(const HashsetNodeEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 mask) const { return Value.first & mask; }
};

template <class C, class HF, class AF, class A, class E> class HashSetBase {
public:
    struct TableType {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };
    TableType* pTable;

    E& entryAt(unsigned __int64 i) const { return reinterpret_cast<E*>(pTable + 1)[i]; }
private:
    void setRawCapacity(void* pheapAddr, unsigned __int64 newSize);
public:
    template <class CRef> void add(void* pmemAddr, const CRef& key, unsigned __int64 hashValue);
};

typedef HashSetBase<FontNode, FontNode::NodeHashF, FontNode::NodeAltHashF, AllocatorLH<unsigned short, 261>,
                    HashsetNodeEntry<FontNode, FontNode::NodeHashF> >
    FontHashSet;

} // namespace Scaleform

using namespace Scaleform;

// src: PC_PDB_2019 0x142305170
template <>
template <>
void FontHashSet::add<FontNode>(void* pmemAddr, const FontNode& key, unsigned __int64 hashValue)
{
    if (pTable == 0)
        setRawCapacity(pmemAddr, 8);
    else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4)
        setRawCapacity(pmemAddr, (pTable->SizeMask + 1) * 2);

    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    unsigned __int64 index = hashValue;
    HashsetNodeEntry<FontNode, FontNode::NodeHashF>* natural = &entryAt(index);
    if (natural->IsEmpty()) {
        new (natural) HashsetNodeEntry<FontNode, FontNode::NodeHashF>(key, -1);
    } else {
        unsigned __int64 blank = index;
        do {
            blank = (blank + 1) & pTable->SizeMask;
        } while (!entryAt(blank).IsEmpty());
        HashsetNodeEntry<FontNode, FontNode::NodeHashF>* blankEntry = &entryAt(blank);
        if (natural->GetCachedHash(pTable->SizeMask) == index) {
            new (blankEntry) HashsetNodeEntry<FontNode, FontNode::NodeHashF>(*natural);
            natural->Value = key;
            natural->NextInChain = blank;
        } else {
            unsigned __int64 collided = natural->GetCachedHash(pTable->SizeMask);
            HashsetNodeEntry<FontNode, FontNode::NodeHashF>* prev = &entryAt(collided);
            while (prev->NextInChain != (__int64)index)
                prev = &entryAt(prev->NextInChain);
            new (blankEntry) HashsetNodeEntry<FontNode, FontNode::NodeHashF>(*natural);
            prev->NextInChain = blank;
            natural->Value = key;
            natural->NextInChain = -1;
        }
    }
}
}   // namespace ns_Scaleform_HashSetBase_add_HashNode_ushort_IdentityHash_GFx_FontResource

// @f4 0x1423052d0  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_FontData_GFx_FontResource {
// src: PC_PDB_2019 0x1423052d0
// Scaleform/GFx/GFx_FontResource.cpp (template from Scaleform/Kernel/SF_Hash.h)

namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

namespace Alg
{
    unsigned char UpperBit(UPInt val);
}

struct AllocInfo
{
    AllocInfo(unsigned int statId = 0) : StatId(statId) {}

    unsigned int StatId;
};

class SysAllocPaged;
struct HeapDesc;
class LimitHandler;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

namespace Scaleform
{

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C>
class FixedSizeHash
{
public:
    static UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
    {
        const unsigned char* data = (const unsigned char*)data_in;
        UPInt h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (UPInt)data[size];
        }
        return h;
    }

    UPInt operator()(const C& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(C);
        return SDBM_Hash(p, size);
    }
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C>
class IdentityHash
{
public:
    UPInt operator()(const C& data) const { return (UPInt)data; }
};

template <class C, class U, class HashF = FixedSizeHash<C> >
struct HashNode
{
    typedef C FirstType;
    typedef U SecondType;

    struct NodeHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return HashF()(data); }
    };

    HashNode() {}
    HashNode(const C& f, const U& s) : First(f), Second(s) {}
    HashNode(const HashNode& src) : First(src.First), Second(src.Second) {}

    UPInt GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void Free(void* p)
    {
        if (p)
            Scaleform_Memory_pGlobalHeap->Free(p);
    }
};

template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(void* pheap, UPInt size)
    {
        AllocInfo info(SID);
        return (pheap)->Alloc(size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C, class HashF>
class HashsetEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashValue; }
    void SetCachedHash(UPInt hashValue) { HashValue = hashValue; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;
    typedef Allocator AllocatorType;
    typedef Entry EntryType;

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    HashSetBase() : pTable(0) {}

    void Clear();
    void CheckExpand(void* pheapAddr);

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key)
    {
        const UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue);

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }

    void setRawCapacity(void* pheapAddr, UPInt newSize);

    TableType* pTable;
};

}

namespace Scaleform
{
    namespace GFx
    {
        class FontData
        {
        public:
            struct KerningPair
            {
                unsigned short Char1;
                unsigned short Char2;
            };
        };
    }
}

typedef Scaleform::HashNode<Scaleform::GFx::FontData::KerningPair, float, Scaleform::FixedSizeHash<Scaleform::GFx::FontData::KerningPair> > NodeType;
typedef Scaleform::HashSetBase<NodeType, NodeType::NodeHashF, NodeType::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::FontData::KerningPair, 261>,
                               Scaleform::HashsetCachedNodeEntry<NodeType, NodeType::NodeHashF> > HashSetType;

template <>
template <>
void HashSetType::add<NodeType>(void* pmemAddr, const NodeType& key, Scaleform::UPInt hashValue)
{
    CheckExpand(pmemAddr);
    hashValue &= pTable->SizeMask;

    pTable->EntryCount++;

    Scaleform::SPInt index = hashValue;
    EntryType* naturalEntry = &(E(index));

    if (naturalEntry->IsEmpty())
    {
        ::new (naturalEntry) EntryType(key, -1);
    }
    else
    {
        Scaleform::SPInt blankIndex = index;
        do
        {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (!E(blankIndex).IsEmpty());

        EntryType* blankEntry = &E(blankIndex);

        if (naturalEntry->GetCachedHash(pTable->SizeMask) == (Scaleform::UPInt)index)
        {
            ::new (blankEntry) EntryType(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        }
        else
        {
            Scaleform::SPInt collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
            for (;;)
            {
                EntryType* e = &E(collidedIndex);
                if (e->NextInChain == index)
                {
                    ::new (blankEntry) EntryType(*naturalEntry);
                    e->NextInChain = blankIndex;
                    break;
                }
                collidedIndex = e->NextInChain;
            }
            naturalEntry->Value = key;
            naturalEntry->NextInChain = -1;
        }
    }

    naturalEntry->SetCachedHash(hashValue);
}
}   // namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_FontData_GFx_FontResource

// @f4 0x1423055c0  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_HashNode_ushort_IdentityHash_GFx_FontResource_2 {
// src: PC_PDB_2019 0x1423055c0
// Scaleform/GFx/GFx_FontResource.cpp (template from Scaleform/Kernel/SF_Hash.h)

namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

namespace Alg
{
    unsigned char UpperBit(UPInt val);
}

struct AllocInfo
{
    AllocInfo(unsigned int statId = 0) : StatId(statId) {}

    unsigned int StatId;
};

class SysAllocPaged;
struct HeapDesc;
class LimitHandler;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

namespace Scaleform
{

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C>
class FixedSizeHash
{
public:
    static UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
    {
        const unsigned char* data = (const unsigned char*)data_in;
        UPInt h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (UPInt)data[size];
        }
        return h;
    }

    UPInt operator()(const C& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(C);
        return SDBM_Hash(p, size);
    }
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C>
class IdentityHash
{
public:
    UPInt operator()(const C& data) const { return (UPInt)data; }
};

template <class C, class U, class HashF = FixedSizeHash<C> >
struct HashNode
{
    typedef C FirstType;
    typedef U SecondType;

    struct NodeHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return HashF()(data); }
    };

    struct NodeRef
    {
        NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) {}
        NodeRef(const NodeRef& src) : pFirst(src.pFirst), pSecond(src.pSecond) {}

        UPInt GetHash() const { return HashF()(*pFirst); }
        operator const C&() const { return *pFirst; }

        const C* pFirst;
        const U* pSecond;
    };

    HashNode() {}
    HashNode(const C& f, const U& s) : First(f), Second(s) {}
    HashNode(const HashNode& src) : First(src.First), Second(src.Second) {}
    HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}
    void operator=(const NodeRef& src)
    {
        First = *src.pFirst;
        Second = *src.pSecond;
    }

    UPInt GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void Free(void* p)
    {
        if (p)
            Scaleform_Memory_pGlobalHeap->Free(p);
    }
};

template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(void* pheap, UPInt size)
    {
        AllocInfo info(SID);
        return (pheap)->Alloc(size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C, class HashF>
class HashsetEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
    template <class K>
    HashsetCachedNodeEntry(const K& key, SPInt next) : NextInChain(next), Value(key) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashValue; }
    void SetCachedHash(UPInt hashValue) { HashValue = hashValue; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    HashsetNodeEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetNodeEntry(const HashsetNodeEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}
    template <class K>
    HashsetNodeEntry(const K& key, SPInt next) : NextInChain(next), Value(key) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(UPInt) {}
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;
    typedef Allocator AllocatorType;
    typedef Entry EntryType;

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    HashSetBase() : pTable(0) {}

    void Clear();
    void CheckExpand(void* pheapAddr);

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key)
    {
        const UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue);

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }

    void setRawCapacity(void* pheapAddr, UPInt newSize);

    TableType* pTable;
};

}

typedef Scaleform::HashNode<unsigned short, unsigned short, Scaleform::IdentityHash<unsigned short> > NodeType;
typedef Scaleform::HashSetBase<NodeType, NodeType::NodeHashF, NodeType::NodeAltHashF, Scaleform::AllocatorLH<unsigned short, 261>,
                               Scaleform::HashsetNodeEntry<NodeType, NodeType::NodeHashF> > HashSetType;
typedef NodeType::NodeRef KeyType;

template <>
inline void HashSetType::CheckExpand(void* pmemAddr)
{
    if (pTable == 0)
    {
        setRawCapacity(pmemAddr, 8);
    }
    else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4)
    {
        setRawCapacity(pmemAddr, (pTable->SizeMask + 1) * 2);
    }
}

template <>
template <>
void HashSetType::add<KeyType>(void* pmemAddr, const KeyType& key, Scaleform::UPInt hashValue)
{
    CheckExpand(pmemAddr);
    hashValue &= pTable->SizeMask;

    pTable->EntryCount++;

    Scaleform::SPInt index = hashValue;
    EntryType* naturalEntry = &(E(index));

    if (naturalEntry->IsEmpty())
    {
        ::new (naturalEntry) EntryType(key, -1);
    }
    else
    {
        Scaleform::SPInt blankIndex = index;
        do
        {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (!E(blankIndex).IsEmpty());

        EntryType* blankEntry = &E(blankIndex);

        if (naturalEntry->GetCachedHash(pTable->SizeMask) == (Scaleform::UPInt)index)
        {
            ::new (blankEntry) EntryType(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        }
        else
        {
            Scaleform::SPInt collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
            for (;;)
            {
                EntryType* e = &E(collidedIndex);
                if (e->NextInChain == index)
                {
                    ::new (blankEntry) EntryType(*naturalEntry);
                    e->NextInChain = blankIndex;
                    break;
                }
                collidedIndex = e->NextInChain;
            }
            naturalEntry->Value = key;
            naturalEntry->NextInChain = -1;
        }
    }

    naturalEntry->SetCachedHash(hashValue);
}
}   // namespace ns_Scaleform_HashSetBase_add_HashNode_ushort_IdentityHash_GFx_FontResource_2

// @f4 0x142305760  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_FontData_GFx_FontResource_2 {
// src: PC_PDB_2019 0x142305760
// Scaleform::HashSetBase<HashNode<FontData::KerningPair, float, FixedSizeHash<KerningPair> >, ...>::add<NodeRef>

namespace Scaleform
{
namespace GFx
{
struct KerningPair
{
    uint16_t Char1;
    uint16_t Char2;
};
}

struct KerningNode
{
    GFx::KerningPair First;
    float Second;

    struct NodeRef
    {
        const GFx::KerningPair* pFirst;
        const float* pSecond;
    };

    KerningNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}
    KerningNode(const KerningNode& src) : First(src.First), Second(src.Second) {}
    KerningNode& operator=(const NodeRef& src)
    {
        First = *src.pFirst;
        Second = *src.pSecond;
        return *this;
    }
};

struct KerningEntry
{
    intptr_t NextInChain;
    size_t HashValue;
    KerningNode Value;

    KerningEntry(const KerningNode::NodeRef& key, intptr_t next) : NextInChain(next), Value(key) {}
    KerningEntry(const KerningEntry& entry)
        : NextInChain(entry.NextInChain), HashValue(entry.HashValue), Value(entry.Value)
    {
    }

    bool IsEmpty() const { return NextInChain == -2; }
    size_t GetCachedHash(size_t) const { return HashValue; }
    void SetCachedHash(size_t hashValue) { HashValue = hashValue; }
};

struct KerningTable
{
    size_t EntryCount;
    size_t SizeMask;
};

struct KerningHashSet
{
    KerningTable* pTable;

    KerningEntry& E(size_t index)
    {
        return reinterpret_cast<KerningEntry*>(pTable + 1)[index];
    }

    void Scaleform_HashSetBase_setRawCapacity_FontData(void* pheapAddr, size_t newSize); // setRawCapacity

    void CheckExpand(void* pmemAddr)
    {
        if (pTable == 0)
            Scaleform_HashSetBase_setRawCapacity_FontData(pmemAddr, 8);
        else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4)
            Scaleform_HashSetBase_setRawCapacity_FontData(pmemAddr, (pTable->SizeMask + 1) * 2);
    }

    void Scaleform_HashSetBase_add_FontData(void* pmemAddr, const KerningNode::NodeRef& key, size_t hashValue);
};

void KerningHashSet::Scaleform_HashSetBase_add_FontData(void* pmemAddr, const KerningNode::NodeRef& key, size_t hashValue)
{
    CheckExpand(pmemAddr);
    hashValue &= pTable->SizeMask;

    pTable->EntryCount++;

    intptr_t index = hashValue;
    KerningEntry* naturalEntry = &E(index);

    if (naturalEntry->IsEmpty())
    {
        ::new (naturalEntry) KerningEntry(key, -1);
    }
    else
    {
        intptr_t blankIndex = index;
        do
        {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (!E(blankIndex).IsEmpty());

        KerningEntry* blankEntry = &E(blankIndex);

        if (naturalEntry->GetCachedHash(pTable->SizeMask) == static_cast<size_t>(index))
        {
            ::new (blankEntry) KerningEntry(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        }
        else
        {
            intptr_t collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
            for (;;)
            {
                KerningEntry* e = &E(collidedIndex);
                if (e->NextInChain == index)
                {
                    ::new (blankEntry) KerningEntry(*naturalEntry);
                    e->NextInChain = blankIndex;
                    break;
                }
                collidedIndex = e->NextInChain;
            }
            naturalEntry->Value = key;
            naturalEntry->NextInChain = -1;
        }
    }
    naturalEntry->SetCachedHash(hashValue);
}
}
}   // namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_FontData_GFx_FontResource_2

// @f4 0x142305b30  Scaleform/kernel/sf_hash.h:690
namespace ns_Scaleform_HashSetBase_findIndexAlt_FontData {
namespace Scaleform {
inline size_t SDBM_Hash(const void* data_in, size_t size, size_t seed = 5381) {
    const uint8_t* data = (const uint8_t*)data_in;
    size_t h = seed;
    while (size > 0) {
        size--;
        h = (h << 16) + (h << 6) - h + (size_t)data[size];
    }
    return h;
}
template <class C> class FixedSizeHash {
public:
    size_t operator()(const C& data) const { return SDBM_Hash(&data, sizeof(C)); }
};
template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;
    struct NodeHashF {};
    struct NodeAltHashF {
        template <class K> size_t operator()(const K& key) const { return HashF()(key); }
    };
    template <class K> bool operator==(const K& key) const { return First == key; }
};
template <class C, int SID> struct AllocatorLH {};
template <class C, class HashF>
class HashsetCachedNodeEntry {
public:
    bool IsEmpty() const { return NextInChain == -2; }
    size_t GetCachedHash(size_t) const { return HashValue; }
    intptr_t NextInChain;
    size_t HashValue;
    C Value;
};
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType { size_t EntryCount; size_t SizeMask; };
private:
    template <class K> intptr_t findIndexAlt(const K& key) const;
    template <class K> intptr_t findIndexCore(const K& key, size_t hashValue) const {
        size_t index = hashValue;
        const Entry* e = &E(index);
        if (e->IsEmpty() || e->GetCachedHash(pTable->SizeMask) != index)
            return -1;
        for (;;) {
            if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
                return index;
            index = e->NextInChain;
            if (index == (size_t)-1)
                break;
            e = &E(index);
        }
        return -1;
    }
    const Entry& E(size_t index) const { return reinterpret_cast<const Entry*>(pTable + 1)[index]; }
    TableType* pTable;
};
namespace GFx {
class FontData {
public:
    struct KerningPair {
        uint16_t Char0, Char1;
        bool operator==(const KerningPair& k) const { return Char0 == k.Char0 && Char1 == k.Char1; }
    };
};
}
}

using namespace Scaleform;
typedef GFx::FontData::KerningPair KPair;
typedef HashNode<KPair, float, FixedSizeHash<KPair> > KNode;
typedef HashSetBase<KNode, KNode::NodeHashF, KNode::NodeAltHashF, AllocatorLH<KPair, 261>, HashsetCachedNodeEntry<KNode, KNode::NodeHashF> > KHash;

// src: PC_PDB_2019 0x142305b30
template <>
template <>
intptr_t KHash::findIndexAlt<KPair>(const KPair& key) const {
    if (pTable == 0)
        return -1;
    size_t hashValue = KNode::NodeAltHashF()(key) & pTable->SizeMask;
    return findIndexCore(key, hashValue);
}
}   // namespace ns_Scaleform_HashSetBase_findIndexAlt_FontData

// @f4 0x142305bd0  Scaleform/kernel/sf_hash.h:700
uint64_t Scaleform_HashSetBase_findIndexCore_ushort_261(int64_t *self,uint16_t *key,uint64_t hashValue)
{
  int64_t value1;
  uint64_t *value2;
  uint64_t value3;

  value1 = *self;
  value3 = hashValue;
  value2 = (uint64_t *)((hashValue + 1) * 0x10 + value1);
  if ((*value2 != 0xfffffffffffffffe) &&
     (((uint64_t)(uint16_t)value2[1] & *(uint64_t *)(value1 + 8)) == hashValue)) {
    while( true ) {
      if ((((uint64_t)(uint16_t)value2[1] & *(uint64_t *)(value1 + 8)) == hashValue) &&
         ((uint16_t)value2[1] == *key)) {
        return value3;
      }
      value3 = *value2;
      if (value3 == 0xffffffffffffffff) break;
      value2 = (uint64_t *)((value3 + 1) * 0x10 + value1);
    }
  }
  return 0xffffffffffffffff;
}

// @f4 0x142306190  Scaleform/kernel/sf_hash.h:1147
uint64_t Scaleform_GFx_Resource_AddRef(uint64_t);

uint64_t Scaleform_HashNode_ctor_GFx_FontResource(uint64_t self, uint64_t src)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(src);
    *reinterpret_cast<uint32_t*>(self) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(src + 0x8);
    *reinterpret_cast<uint32_t*>(self + 0x8) = value3;
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(src + 0x10);
    *reinterpret_cast<uint64_t*>(self + 0x10) = value5;
    if (value3 != 0) {
        return self;
    }
    if (value5 == 0) {
        return self;
    }
    Scaleform_GFx_Resource_AddRef(value5);
    return self;
}

// @f4 0x1423061d0  Scaleform/kernel/sf_hash.h:1148
uint64_t Scaleform_GFx_Resource_AddRef(uint64_t, uint32_t, uint32_t);

uint64_t Scaleform_HashNode_ctor_GFx_ResourceId_ResourcePtr_ImageResource_FixedSizeHash_NodeRef(uint64_t self, uint64_t src)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(src);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1);
    *reinterpret_cast<uint32_t*>(self) = value2;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(src + 0x8);
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(value4);
    *reinterpret_cast<uint32_t*>(self + 0x8) = value5;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value4 + 0x8);
    *reinterpret_cast<uint64_t*>(self + 0x10) = value7;
    if (value5 != 0) {
        return self;
    }
    if (value7 == 0) {
        return self;
    }
    Scaleform_GFx_Resource_AddRef(value7, value5, value2);
    return self;
}

// @f4 0x1423062c0  Scaleform/kernel/sf_hash.h:1234
uint64_t Scaleform_GFx_Resource_AddRef(uint64_t);

uint64_t Scaleform_HashsetCachedNodeEntry_ctor_ResourceId_ResourcePtr_ImageResource_int64(uint64_t self, uint64_t key, uint64_t next)
{
    *reinterpret_cast<uint64_t*>(self) = next;
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(key);
    *reinterpret_cast<uint32_t*>(self + 0x10) = value2;
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(key + 0x8);
    *reinterpret_cast<uint32_t*>(self + 0x18) = value4;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(key + 0x10);
    *reinterpret_cast<uint64_t*>(self + 0x20) = value6;
    if (value4 != 0) {
        return self;
    }
    if (value6 == 0) {
        return self;
    }
    Scaleform_GFx_Resource_AddRef(value6);
    return self;
}

// @f4 0x142306300  Scaleform/kernel/sf_hash.h:1236
uint64_t Scaleform_GFx_Resource_AddRef(uint64_t, uint32_t, uint32_t);

uint64_t Scaleform_HashsetCachedNodeEntry_ctor_ResourceId_ResourcePtr_ImageResource_NodeRef(uint64_t self, uint64_t keyRef, uint64_t next)
{
    *reinterpret_cast<uint64_t*>(self) = next;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(keyRef);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(value2);
    *reinterpret_cast<uint32_t*>(self + 0x10) = value3;
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(keyRef + 0x8);
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(value5);
    *reinterpret_cast<uint32_t*>(self + 0x18) = value6;
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value5 + 0x8);
    *reinterpret_cast<uint64_t*>(self + 0x20) = value8;
    if (value6 != 0) {
        return self;
    }
    if (value8 == 0) {
        return self;
    }
    Scaleform_GFx_Resource_AddRef(value8, value6, value3);
    return self;
}

// @f4 0x142306340  Scaleform/kernel/sf_hash.h:1232
uint64_t Scaleform_GFx_Resource_AddRef(uint64_t);

uint64_t Scaleform_HashsetCachedNodeEntry_ctor_GFx_ResourceId_ResourcePtr_ImageResource(uint64_t self, uint64_t e)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(e);
    *reinterpret_cast<uint64_t*>(self) = value1;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(e + 0x8);
    *reinterpret_cast<uint64_t*>(self + 0x8) = value3;
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(e + 0x10);
    *reinterpret_cast<uint32_t*>(self + 0x10) = value5;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(e + 0x18);
    *reinterpret_cast<uint32_t*>(self + 0x18) = value7;
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(e + 0x20);
    *reinterpret_cast<uint64_t*>(self + 0x20) = value9;
    if (value7 != 0) {
        return self;
    }
    if (value9 == 0) {
        return self;
    }
    Scaleform_GFx_Resource_AddRef(value9);
    return self;
}

// @f4 0x142306420  Scaleform/kernel/SF_RefCount.h:402
void Scaleform_RefCountImpl_AddRef(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_GFx_ShapeDataBase_ctor_GFx_FontResource(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        Scaleform_RefCountImpl_AddRef(object);
    destination->object = source->object;
    return destination;
}

// @f4 0x142306540  Scaleform/gfx/GFx_ResourceHandle.h:147
uint64_t Scaleform_GFx_Resource_AddRef(uint64_t);

uint64_t Scaleform_GFx_ResourcePtr_Scaleform_GFx_ImageResource_ctor_GFx_FontResource(uint64_t self, uint64_t src)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(src);
    *reinterpret_cast<uint32_t*>(self) = value1;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(src + 0x8);
    *reinterpret_cast<uint64_t*>(self + 0x8) = value3;
    if (value1 != 0) {
        return self;
    }
    if (value3 == 0) {
        return self;
    }
    Scaleform_GFx_Resource_AddRef(value3);
    return self;
}

// @f4 0x142306570  Scaleform/gfx/GFx_ResourceHandle.h:146
uint64_t Scaleform_GFx_Resource_AddRef(uint64_t);

uint64_t Scaleform_GFx_ResourcePtr_Scaleform_GFx_ImageResource_ctor_GFx_FontResource_2(uint64_t self, uint64_t pres)
{
    *reinterpret_cast<uint32_t*>(self) = 0;
    *reinterpret_cast<uint64_t*>(self + 0x8) = pres;
    if (pres == 0) {
        return self;
    }
    Scaleform_GFx_Resource_AddRef(pres);
    return self;
}

// @f4 0x1423067d0  Scaleform/gfx/GFx_FontResource.cpp:200
namespace ns_Scaleform_GFx_FontData_ctor_GFx_FontResource {
extern void* Scaleform_Render_Font_vftable;
extern void* Scaleform_GFx_FontData_vftable;

namespace Scaleform {

// src: PC_PDB_2019 Scaleform::RefCountImplCore
class RefCountImplCore {
public:
    RefCountImplCore() { WriteNoFence(&RefCount, 1); }
    virtual ~RefCountImplCore() {}

    long RefCount;
};

namespace Render {

// src: PC_PDB_2019 Scaleform::Render::Font
class Font {
public:
    Font() : Ascent(0), Descent(0), Leading(0), Flags(0), LowerCaseTop(0), UpperCaseTop(0)
    {
        *reinterpret_cast<void**>(this) = &Scaleform_Render_Font_vftable;
        ReadPointerNoFence(&hRef.pManager);
        WritePointerNoFence(&hRef.pManager, 0);
        ReadPointerNoFence(&hRef.pManager);
        hRef.pData = 0;
    }

    RefCountImplCore RefCountBase;
    float Ascent;
    float Descent;
    float Leading;
    unsigned Flags;
    short LowerCaseTop;
    short UpperCaseTop;
    struct {
        void* pManager;
        void* pData;
    } hRef;
};

}

// src: symbol map
template <class T>
class Ptr {
public:
    Ptr() : pObject(0) {}

    T* pObject;
};

// src: symbol map
template <class T>
class ArrayLH {
public:
    ArrayLH() : Data(0), Size(0), Capacity(0) {}

    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
};

// src: symbol map
template <class T>
class HashLH {
public:
    HashLH() : pTable(0) {}

    T* pTable;
};

namespace GFx {

// Installs the table of the finished font data object before its own members are built.
class FontDataTable : public Render::Font {
public:
    FontDataTable() { *reinterpret_cast<void**>(this) = &Scaleform_GFx_FontData_vftable; }
};

// src: PC_PDB_2019 Scaleform::GFx::FontData
class FontData : public FontDataTable {
public:
    FontData();

    char* Name;
    Ptr<void> pTGData;
    ArrayLH<void*> Glyphs;
    HashLH<void> CodeTable;
    ArrayLH<int> AdvanceTable;
    HashLH<float> KerningPairs;
};

// src: PC_PDB_2019 0x1423067d0
FontData::FontData() : Name(0)
{
}

}
}
}   // namespace ns_Scaleform_GFx_FontData_ctor_GFx_FontResource

// @f4 0x142306850  Scaleform/gfx/GFx_FontResource.cpp:1594
namespace ns_Scaleform_GFx_FontDataBound_ctor {
// src: PC_PDB_2019 0x142306850
// Scaleform::GFx::FontDataBound::FontDataBound(Render::Font* pfont, ResourceBinding* pbinding)
// (Scaleform/GFx/GFx_FontResource.cpp): a font bound to a resource binding; it copies the font's metrics,
// keeps the font, and makes its own copy of the font's texture glyph data whose textures it binds.

extern const void* const Scaleform_Render_Font_vftable[];   // Scaleform::Render::Font vtable
extern const void* const Scaleform_GFx_FontDataBound_vftable[];   // Scaleform::GFx::FontDataBound vtable
extern const void* const Scaleform_GFx_TextureGlyphBinder_vftable[];   // Scaleform::GFx::TextureGlyphBinder vtable

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    // src: Scaleform SDK (AllocInfo)
    struct AllocInfo
    {
        AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

    // src: Scaleform SDK (MemoryHeap; the overloaded virtuals sit in reverse order in the vtable)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena();
        virtual void DestroyArena();
        virtual bool ArenaIsEmpty();
        virtual MemoryHeap* CreateHeap();
        virtual void SetLimitHandler();
        virtual void SetLimit();
        virtual void AddRef();
        virtual void Release();
        virtual void* Alloc(UPInt size, const AllocInfo* info);
        virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info);
        virtual void* Realloc(void* oldPtr, UPInt newSize);
        virtual void Free(void* ptr);
        virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
        virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info);
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

    // src: Scaleform SDK (Memory)
    class Memory
    {
    public:
        static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
        {
            return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
        }
    };

    // src: Scaleform SDK (MemAddressPtr: the address whose heap SF_HEAP_AUTO_NEW allocates from)
    struct MemAddressStub;
    typedef MemAddressStub* MemAddressPtr;

    // src: Scaleform SDK (NewOverrideBase<Stat>, reduced to its auto-heap operator new)
    template <int Stat>
    class NewOverrideBase
    {
    public:
        void* operator new(size_t size, MemAddressPtr addr) { return Memory::AllocAutoHeap(addr, size, AllocInfo(Stat)); }
        void operator delete(void* p, MemAddressPtr addr);
    };

    // src: Scaleform SDK (AtomicPtr: a volatile pointer)
    template <class T>
    class AtomicPtr
    {
    public:
        AtomicPtr() { Store_Release(0); }

        // Reads the previous value, stores the new one, then reads it back.
        void Store_Release(T* val)
        {
            T* old = Value;
            Value = val;
        }

        T* volatile Value;
    };

    // src: Scaleform SDK (RefCountImplCore)
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;   // 08
    };

    // src: PC_PDB_2019 (RefCountVImpl: thread-safe count)
    class __declspec(novtable) RefCountVImpl : public RefCountImplCore
    {
    public:
        // The vtable of the class being built is in place before its members are set.
        RefCountVImpl(const void* const* pvtable) { *reinterpret_cast<const void* const**>(this) = pvtable; }

        void AddRef();
        void Release();
    };

    // src: PC_PDB_2019 (RefCountNTSImpl: count without thread safety)
    class RefCountNTSImpl : public RefCountImplCore
    {
    public:
        void AddRef() const;
        void Release() const;
    };

    // src: Scaleform SDK (Ptr<C>)
    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C* p) { if (p) p->AddRef(); pObject = p; }

        // Takes over a new object's reference.
        Ptr<C>& operator=(C& obj)
        {
            if (pObject)
                pObject->Release();
            pObject = &obj;
            return *this;
        }

        C* operator->() const { return pObject; }

        C* pObject;
    };

namespace Render
{
    class FontCacheHandle;

    // src: Scaleform SDK (FontCacheHandleRef)
    class FontCacheHandleRef
    {
    public:
        FontCacheHandleRef() : pCache(0) {}

        AtomicPtr<FontCacheHandle> pFontHandle;   // 00
        void* pCache;                              // 08
    };
}

namespace GFx
{
    class TextureGlyphData;
}

namespace Render
{
    // src: PC_PDB_2019 (Render::TextureGlyph, 64 bytes; its contents are not used here)
    class TextureGlyph
    {
    public:
        UPInt Data[8];
    };
}

namespace Render
{
    // src: PC_PDB_2019 (Render::Font, reduced)
    class __declspec(novtable) Font : public RefCountVImpl, public NewOverrideBase<75>
    {
    public:
        // Copies the metrics of a font; the derived class passes its own vtable.
        Font(const Font& font, const void* const* pvtable)
            : RefCountVImpl(Scaleform_Render_Font_vftable), Ascent(font.Ascent), Descent(font.Descent), Leading(font.Leading), Flags(font.Flags),
              LowerCaseTop(font.LowerCaseTop), UpperCaseTop(font.UpperCaseTop)
        {
            *reinterpret_cast<const void* const**>(this) = pvtable;
        }

        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void VirtualSlot10();
        virtual GFx::TextureGlyphData* GetTextureGlyphData() const;

        float Ascent;                 // 10
        float Descent;                // 14
        float Leading;                // 18
        unsigned Flags;               // 1c
        short LowerCaseTop;           // 20
        short UpperCaseTop;           // 22
        FontCacheHandleRef hRef;      // 28
    };
}

namespace GFx
{
    class ResourceBinding;


    // src: PC_PDB_2019 (TextureGlyphData, reduced)
    class TextureGlyphData : public RefCountNTSImpl, public NewOverrideBase<0x105>
    {
    public:
        // src: Scaleform SDK (TextureGlyphVisitor)
        class __declspec(novtable) TextureGlyphVisitor
        {
        public:
            virtual ~TextureGlyphVisitor() {}
            virtual void Visit(unsigned index, Render::TextureGlyph* pglyph) = 0;
        };

        TextureGlyphData(const TextureGlyphData& data);

        void VisitTextureGlyphs(TextureGlyphVisitor* pvisitor)
        {
            UPInt count = TextureGlyphCount;
            for (UPInt i = 0; i < count; i++)
                pvisitor->Visit((unsigned)i, &pTextureGlyphs[i]);
        }

        UPInt Unk10;                      // 10
        UPInt Unk18;                      // 18
        Render::TextureGlyph* pTextureGlyphs;   // 20
        UPInt TextureGlyphCount;                // 28
        UPInt TextureGlyphCapacity;             // 30
        void* pImageHash;                       // 38
        void* pPackTextureConfig;               // 40
    };

    // src: PC_PDB_2019 (FontDataBound)
    class __declspec(novtable) FontDataBound : public Render::Font
    {
    public:
        FontDataBound(Render::Font* pfont, ResourceBinding* pbinding) throw();

        Ptr<Render::Font> pFont;            // 38
        Ptr<TextureGlyphData> pTGData;      // 40
    };

    // src: PC_PDB_2019 (TextureGlyphBinder: binds the image resources of each texture glyph)
    class __declspec(novtable) TextureGlyphBinder : public TextureGlyphData::TextureGlyphVisitor
    {
    public:
        TextureGlyphBinder(ResourceBinding* pbinding) : pBinding(pbinding)
        {
            *reinterpret_cast<const void* const**>(this) = Scaleform_GFx_TextureGlyphBinder_vftable;
        }
        virtual void Visit(unsigned index, Render::TextureGlyph* pglyph);

        ResourceBinding* pBinding;   // 08
    };

    FontDataBound::FontDataBound(Render::Font* pfont, ResourceBinding* pbinding) throw()
        : Render::Font(*pfont, Scaleform_GFx_FontDataBound_vftable), pFont(pfont)
    {
        TextureGlyphData* ptgd = pfont->GetTextureGlyphData();
        pTGData = *new ((MemAddressPtr)this) TextureGlyphData(*ptgd);

        TextureGlyphBinder binder(pbinding);
        pTGData->VisitTextureGlyphs(&binder);
    }
}
}
}   // namespace ns_Scaleform_GFx_FontDataBound_ctor

// @f4 0x142306990  Scaleform/gfx/GFx_FontResource.cpp:1439
namespace ns_Scaleform_GFx_FontDataCompactedGfx_ctor {
struct FontDataCompactedGfx
{
    void* volatile m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
    uint8_t pad24[0x4];
    void* volatile m28; // +0x28
    void* m30; // +0x30
    void* Container_Data; // +0x38
    void* m40; // +0x40
    void* m48; // +0x48
    void* m50; // +0x50
    int m58; // +0x58
    uint8_t pad5c[0x4];
    void* volatile m60; // +0x60
    uint8_t pad68[0x10];
    void* CompactedFontValue_Name_Data; // +0x78
    void* m80; // +0x80
    void* m88; // +0x88
};

extern unsigned char Scaleform_RefCountImplCore_vftable[];
extern unsigned char Scaleform_Render_Font_vftable[];
extern unsigned char Scaleform_GFx_CompactedFont_vftable_ArrayUnsafeLH_POD[];
extern unsigned char Scaleform_GFx_FontDataCompactedGfx_vftable[];

FontDataCompactedGfx* Scaleform_GFx_FontDataCompactedGfx_ctor(FontDataCompactedGfx* apThis)
{
    apThis->m0 = Scaleform_RefCountImplCore_vftable;
    void* fontData = Scaleform_GFx_CompactedFont_vftable_ArrayUnsafeLH_POD;
    (&apThis->m8)[0] = 1;
    apThis->m10 = 0;
    apThis->m18 = 0;
    apThis->m20 = 0;
    apThis->m0 = Scaleform_Render_Font_vftable;
    apThis->m28;
    apThis->m28 = 0;
    apThis->m28;
    apThis->m30 = 0;
    apThis->m0 = Scaleform_GFx_FontDataCompactedGfx_vftable;
    (&apThis->Container_Data)[0] = 0;
    (&apThis->m40)[0] = 0;
    (&apThis->m48)[0] = 0;
    apThis->m58 = 1;
    apThis->m50 = fontData;
    (&apThis->m60)[0] = &apThis->Container_Data;
    apThis->CompactedFontValue_Name_Data = 0;
    apThis->m80 = 0;
    apThis->m88 = 0;
    return apThis;
}
}   // namespace ns_Scaleform_GFx_FontDataCompactedGfx_ctor

// @f4 0x142306a10  Scaleform/gfx/GFx_FontResource.cpp:1070
namespace ns_Scaleform_GFx_FontDataCompactedSwf_ctor {
typedef unsigned __int64 Scaleform_UPInt;

// strcpy_s (the game calls it through this unnamed CRT thunk)
extern "C" int strcpy_s_2(char* dest, Scaleform_UPInt size, const char* src);

// Scaleform::Render::Font vftable
extern const void* const Scaleform_Render_Font_vftable[];
// Scaleform::GFx::FontDataCompactedSwf vftable
extern const void* const Scaleform_GFx_FontDataCompactedSwf_vftable[];
// Scaleform::GFx::CompactedFont<ArrayPagedLH_POD<UByte,12,256,261> > vftable
extern const void* const Scaleform_GFx_CompactedFont_vftable_ArrayPagedLH_POD[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void* Alloc(UPInt size, unsigned flags);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountImpl : public RefCountImplCore
    {
    public:
        RefCountImpl() {}
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
    };

    template <class C, int StatType>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    class RefCountNTSImplCore
    {
    public:
        RefCountNTSImplCore() : RefCount(1) {}
        virtual ~RefCountNTSImplCore();

        mutable int RefCount;
    };

    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        RefCountNTSImpl() {}
    };

    template <class C, int StatType>
    class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, StatType>
    {
    public:
        RefCountBaseNTS() {}
    };

    template <class T, int PageSh, int PtrPoolInc, int SID>
    class ArrayPagedLH_POD
    {
    public:
        ArrayPagedLH_POD() : Size(0), NumPages(0), MaxPages(0), Pages(0) {}
        // stand-in: an empty copy, so the FontDataCompactedSwf ctor can store its vftable before Container
        ArrayPagedLH_POD(const ArrayPagedLH_POD&) : Size(0), NumPages(0), MaxPages(0), Pages(0) {}

        void* unk00;
        UPInt Size;
        UPInt NumPages;
        UPInt MaxPages;
        T** Pages;
    };

    template <class T, int SID>
    class ArrayUnsafePOD
    {
    public:
        ArrayUnsafePOD() : Data(0), Size(0), Capacity(0) {}

        T* Data;
        UPInt Size;
        UPInt Capacity;
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}

        C* pObject;
    };

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        UPInt Capacity;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH
    {
    public:
        ArrayLH() : Data(0), Size(0) {}

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class K, class V>
    class HashLH
    {
    public:
        HashLH() : pTable(0) {}

        void* pTable;
    };

    namespace Render
    {
        class FontCacheHandle;

        template <class T>
        class AtomicValueBase
        {
        public:
            AtomicValueBase() {}
            volatile T Value;
        };

        template <class T>
        class AtomicPtrE : public AtomicValueBase<T*>
        {
        public:
            AtomicPtrE() { this->Value = 0; }
        };

        class FontCacheHandleRef
        {
        public:
            FontCacheHandleRef() : pFont(0) {}

            AtomicPtrE<FontCacheHandle> pFontHandle;
            void* pFont;
        };

        // The game's Render::Font vftable (Scaleform_Render_Font_vftable) has no symbol-map name,
        // so the ctor stores it by hand.
        class __declspec(novtable) Font : public RefCountBase<Font, 75>
        {
        public:
            Font(unsigned fontFlags = 0)
                : Ascent(0), Descent(0), Leading(0), Flags(fontFlags), LowerCaseTop(0), UpperCaseTop((*reinterpret_cast<const void* const**>(this) = Scaleform_Render_Font_vftable, (short)0))
            {
            }

            float Ascent;
            float Descent;
            float Leading;
            unsigned int Flags;
            short LowerCaseTop;
            short UpperCaseTop;
            FontCacheHandleRef hRef;
        };
    }

    namespace GFx
    {
        template <class ContainerType>
        class PathDataDecoder
        {
        public:
            PathDataDecoder(const ContainerType& data) : Data(&data) {}

            const ContainerType* Data;
        };

        // The game's CompactedFont vftable (Scaleform_GFx_CompactedFont_vftable_ArrayPagedLH_POD) has no symbol-map name,
        // so the ctor stores it by hand.
        template <class ContainerType>
        class __declspec(novtable) CompactedFont : public RefCountBaseNTS<CompactedFont<ContainerType>, 261>
        {
        public:
            CompactedFont(const ContainerType& fontData) : Decoder((*reinterpret_cast<const void* const**>(this) = Scaleform_GFx_CompactedFont_vftable_ArrayPagedLH_POD, fontData)) {}

            const PathDataDecoder<ContainerType> Decoder;
            unsigned NumGlyphs;
            unsigned GlyphInfoTablePos;
            unsigned KerningTableSize;
            unsigned KerningTablePos;
            ArrayUnsafePOD<char, 2> Name;
            unsigned Flags;
            unsigned NominalSize;
            float Ascent;
            float Descent;
            float Leading;
        };

        // The game's FontDataCompactedSwf vftable (Scaleform_GFx_FontDataCompactedSwf_vftable) has no symbol-map name,
        // so the ctor stores it by hand.
        class __declspec(novtable) FontDataCompactedSwf : public Render::Font
        {
        public:
            typedef ArrayPagedLH_POD<unsigned char, 12, 256, 261> ContainerType;

            FontDataCompactedSwf();

            ContainerType Container;
            CompactedFont<ContainerType> CompactedFontValue;
            unsigned NumGlyphs;
        };

        // src: PC_PDB_2019 0x142306a10
        FontDataCompactedSwf::FontDataCompactedSwf()
            : Container((*reinterpret_cast<const void* const**>(this) = Scaleform_GFx_FontDataCompactedSwf_vftable, ContainerType())), CompactedFontValue(Container), NumGlyphs(0)
        {
        }
    }
}
}   // namespace ns_Scaleform_GFx_FontDataCompactedSwf_ctor

// @f4 0x142306aa0  Scaleform/gfx/GFx_FontResource.cpp:1624
namespace ns_Scaleform_GFx_FontResource_ctor_ResourceKey {
// Scaleform::GFx::Resource vftable
extern const void* const Scaleform_GFx_Resource_vftable[];
// Scaleform::GFx::FontResource vftable
extern const void* const Scaleform_GFx_FontResource_vftable[];

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    template <class T>
    class AtomicValueBase
    {
    public:
        AtomicValueBase() {}
        AtomicValueBase(T v) : Value(v) {}

        volatile T Value;
    };

    template <class T>
    class AtomicInt : public AtomicValueBase<T>
    {
    public:
        AtomicInt() {}
        AtomicInt& operator=(T v)
        {
            this->Value = v;
            return *this;
        }
    };

    template <class C>
    class AtomicPtr : public AtomicValueBase<C*>
    {
    public:
        AtomicPtr() : AtomicValueBase<C*>(0) {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C* p) : pObject(p) { if (p) p->AddRef(); }
        Ptr& operator=(C* p)
        {
            if (p)
                p->AddRef();
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }

        C* pObject;
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    namespace Render
    {
        class Font : public RefCountVImpl
        {
        };
    }

    namespace GFx
    {
        class ResourceLib;

        class ResourceKey
        {
        public:
            ResourceKey();
            ResourceKey& operator=(const ResourceKey& src);

            void* pKeyInterface;
            void* hKeyData;
        };

        // Stand-in without virtuals: the game's Resource vftable (Scaleform_GFx_Resource_vftable) has no
        // symbol-map name, so the ctor stores it by hand.
        class Resource
        {
        public:
            enum ResourceUse
            {
                Use_None = 0
            };

            Resource() : vfptr(Scaleform_GFx_Resource_vftable)
            {
                RefCount.Value = 1;
                pLib = 0;
            }

            const void* const* vfptr;
            AtomicInt<int> RefCount;
            ResourceLib* pLib;
        };

        class ResourceBinding;

        class FontResource : public Resource
        {
        public:
            FontResource(Render::Font* pfont, const ResourceKey& key);

            Ptr<Render::Font> pFont;
            ResourceBinding* pBinding;
            ResourceKey FontKey;
            short LowerCaseTop;
            short UpperCaseTop;
        };

        // src: PC_PDB_2019 0x142306aa0
        FontResource::FontResource(Render::Font* pfont, const ResourceKey& key) : pFont((vfptr = Scaleform_GFx_FontResource_vftable, (Render::Font*)0)), pBinding(0)
        {
            pFont = pfont;
            FontKey = key;
            LowerCaseTop = 0;
            UpperCaseTop = 0;
        }
    }
}
}   // namespace ns_Scaleform_GFx_FontResource_ctor_ResourceKey

// @f4 0x142306b50  Scaleform/gfx/GFx_FontResource.cpp:1616
namespace ns_Scaleform_GFx_FontResource_ctor_ResourceBinding {
// Scaleform::GFx::Resource vftable
extern const void* const Scaleform_GFx_Resource_vftable[];
// Scaleform::GFx::FontResource vftable
extern const void* const Scaleform_GFx_FontResource_vftable[];

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    template <class T>
    class AtomicValueBase
    {
    public:
        AtomicValueBase() {}
        AtomicValueBase(T v) : Value(v) {}

        volatile T Value;
    };

    template <class T>
    class AtomicInt : public AtomicValueBase<T>
    {
    public:
        AtomicInt() {}
        AtomicInt& operator=(T v)
        {
            this->Value = v;
            return *this;
        }
    };

    template <class C>
    class AtomicPtr : public AtomicValueBase<C*>
    {
    public:
        AtomicPtr() : AtomicValueBase<C*>(0) {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C* p) : pObject(p) { if (p) p->AddRef(); }
        Ptr& operator=(C* p)
        {
            if (p)
                p->AddRef();
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }

        C* pObject;
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    namespace Render
    {
        class Font : public RefCountVImpl
        {
        };
    }

    namespace GFx
    {
        class ResourceLib;

        class ResourceKey
        {
        public:
            ResourceKey();
            ResourceKey& operator=(const ResourceKey& src);

            void* pKeyInterface;
            void* hKeyData;
        };

        // Stand-in without virtuals: the game's Resource vftable (Scaleform_GFx_Resource_vftable) has no
        // symbol-map name, so the ctor stores it by hand.
        class Resource
        {
        public:
            enum ResourceUse
            {
                Use_None = 0
            };

            Resource() : vfptr(Scaleform_GFx_Resource_vftable)
            {
                RefCount.Value = 1;
                pLib = 0;
            }

            const void* const* vfptr;
            AtomicInt<int> RefCount;
            ResourceLib* pLib;
        };

        class ResourceBinding;

        class FontResource : public Resource
        {
        public:
            FontResource(Render::Font* pfont, ResourceBinding* pbinding);

            Ptr<Render::Font> pFont;
            ResourceBinding* pBinding;
            ResourceKey FontKey;
            short LowerCaseTop;
            short UpperCaseTop;
        };

        // src: PC_PDB_2019 0x142306b50
        FontResource::FontResource(Render::Font* pfont, ResourceBinding* pbinding) : pFont((vfptr = Scaleform_GFx_FontResource_vftable, (Render::Font*)0)), pBinding(pbinding)
        {
            pFont = pfont;

            LowerCaseTop = 0;
            UpperCaseTop = 0;
        }
    }
}
}   // namespace ns_Scaleform_GFx_FontResource_ctor_ResourceBinding

// @f4 0x142306fc0
namespace ns_Scaleform_ArrayBase_dtor_ShapeDataBase {
struct HeapInterface {
    void (**functions)(HeapInterface* heap, void* block);
};

struct RefPointerArray
{
    void** data;
    size_t count;
};

extern HeapInterface* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImpl_Release(void* object);

// src: reasoned name (releases every element back to front, then frees the storage)
void ReleaseRefPointerArray(RefPointerArray* array)
{
    size_t count = array->count;
    void** entry = &array->data[count - 1];
    while (count) {
        if (*entry)
            Scaleform_RefCountImpl_Release(*entry);
        --entry;
        --count;
    }
    Scaleform_Memory_pGlobalHeap->functions[12](Scaleform_Memory_pGlobalHeap, array->data);
}
}   // namespace ns_Scaleform_ArrayBase_dtor_ShapeDataBase

// @f4 0x142307080
namespace ns_Scaleform_ArrayData_dtor_ShapeDataBase {
struct HeapInterface {
    void (**functions)(HeapInterface* heap, void* block);
};

struct RefPointerArray
{
    void** data;
    size_t count;
};

extern HeapInterface* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImpl_Release(void* object);

// src: reasoned name (releases every element back to front, then frees the storage)
void ReleaseRefPointerArray(RefPointerArray* array)
{
    size_t count = array->count;
    void** entry = &array->data[count - 1];
    while (count) {
        if (*entry)
            Scaleform_RefCountImpl_Release(*entry);
        --entry;
        --count;
    }
    Scaleform_Memory_pGlobalHeap->functions[12](Scaleform_Memory_pGlobalHeap, array->data);
}
}   // namespace ns_Scaleform_ArrayData_dtor_ShapeDataBase

// @f4 0x142307140  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_ShapeDataBase {
struct HeapInterface {
    void (**functions)(HeapInterface* heap, void* block);
};

struct RefPointerArray
{
    void** data;
    size_t count;
};

extern HeapInterface* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImpl_Release(void* object);

// src: reasoned name (releases every element back to front, then frees the storage)
void ReleaseRefPointerArray(RefPointerArray* array)
{
    size_t count = array->count;
    void** entry = &array->data[count - 1];
    while (count) {
        if (*entry)
            Scaleform_RefCountImpl_Release(*entry);
        --entry;
        --count;
    }
    Scaleform_Memory_pGlobalHeap->functions[12](Scaleform_Memory_pGlobalHeap, array->data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_ShapeDataBase

// @f4 0x1423071c0
namespace ns_Scaleform_ArrayLH_dtor_ShapeDataBase {
struct HeapInterface {
    void (**functions)(HeapInterface* heap, void* block);
};

struct RefPointerArray
{
    void** data;
    size_t count;
};

extern HeapInterface* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImpl_Release(void* object);

// src: reasoned name (releases every element back to front, then frees the storage)
void ReleaseRefPointerArray(RefPointerArray* array)
{
    size_t count = array->count;
    void** entry = &array->data[count - 1];
    while (count) {
        if (*entry)
            Scaleform_RefCountImpl_Release(*entry);
        --entry;
        --count;
    }
    Scaleform_Memory_pGlobalHeap->functions[12](Scaleform_Memory_pGlobalHeap, array->data);
}
}   // namespace ns_Scaleform_ArrayLH_dtor_ShapeDataBase

// @f4 0x142307300
namespace ns_Scaleform_GFx_CompactedFont_dtor_ArrayPagedLH_POD {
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

struct Object;

void Scaleform_RefCountNTSImplCore_dtor(Object* object); // base class destructor

struct Object
{
    void Scaleform_GFx_CompactedFont_dtor_ArrayPagedLH_POD();

    uint8_t unk00[0x28];
    void*   buffer; // 0x28
};

// Destructor: frees the buffer, then runs the base destructor.
void Object::Scaleform_GFx_CompactedFont_dtor_ArrayPagedLH_POD()
{
    if (buffer)
    {
        Scaleform_Memory_pGlobalHeap->Free(buffer);
    }
    Scaleform_RefCountNTSImplCore_dtor(this);
}
}   // namespace ns_Scaleform_GFx_CompactedFont_dtor_ArrayPagedLH_POD

// @f4 0x142307330
namespace ns_Scaleform_GFx_CompactedFont_dtor_ArrayUnsafeLH_POD {
uint64_t Scaleform_RefCountNTSImplCore_dtor(uint64_t);
class MemoryHeap {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern uint64_t Scaleform_Memory_pGlobalHeap;

uint64_t Scaleform_GFx_CompactedFont_dtor_ArrayUnsafeLH_POD(uint64_t self)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(self + 0x28);
    if (!(value61 == 0)) {
        const uint64_t value181 = Scaleform_Memory_pGlobalHeap;
        const uint64_t value251 = *reinterpret_cast<const uint64_t*>(value181);
        reinterpret_cast<MemoryHeap*>(value181)->Invoke(value61);
    }
    return Scaleform_RefCountNTSImplCore_dtor(self);
}
}   // namespace ns_Scaleform_GFx_CompactedFont_dtor_ArrayUnsafeLH_POD

// @f4 0x142307360  Scaleform/kernel/sf_hash.h:1284
namespace ns_Scaleform_Hash_dtor_ushort {
struct Element
{
    int64_t unknown000;
    uint8_t CreateArena[8];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
};

struct MemoryHeap
{
    virtual void unknown000() = 0;
    virtual void CreateArena() = 0;
    virtual void DestroyArena() = 0;
    virtual void ArenaIsEmpty() = 0;
    virtual void CreateHeap() = 0;
    virtual void SetLimitHandler() = 0;
    virtual void SetLimit() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void Realloc() = 0;
    virtual void Free(Buffer* buffer) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_Hash_dtor_ushort(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        Buffer* buffer = object->buffer;
        Scaleform_Memory_pGlobalHeap->Free(buffer);
        object->buffer = NULL;
    }
}
}   // namespace ns_Scaleform_Hash_dtor_ushort

// @f4 0x1423073c0  Scaleform/kernel/sf_hash.h:1284
namespace ns_Scaleform_Hash_dtor_FontData {
class MemoryHeap
{
public:
    virtual void Func00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void Func09();
    virtual void Func10();
    virtual void Realloc();
    virtual void Deallocate(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;


struct TableData
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData* data;
};

void Scaleform_Hash_dtor_FontData(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        Scaleform_Memory_pGlobalHeap->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace ns_Scaleform_Hash_dtor_FontData

// @f4 0x142307420  Scaleform/kernel/sf_hash.h:1536
namespace ns_Scaleform_HashIdentityLH_dtor {
struct Element
{
    int64_t unknown000;
    uint8_t CreateArena[8];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
};

struct MemoryHeap
{
    virtual void unknown000() = 0;
    virtual void CreateArena() = 0;
    virtual void DestroyArena() = 0;
    virtual void ArenaIsEmpty() = 0;
    virtual void CreateHeap() = 0;
    virtual void SetLimitHandler() = 0;
    virtual void SetLimit() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void Realloc() = 0;
    virtual void Free(Buffer* buffer) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashIdentityLH_dtor(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        Buffer* buffer = object->buffer;
        Scaleform_Memory_pGlobalHeap->Free(buffer);
        object->buffer = NULL;
    }
}
}   // namespace ns_Scaleform_HashIdentityLH_dtor

// @f4 0x142307480  Scaleform/kernel/sf_hash.h:1414
namespace ns_Scaleform_HashLH_dtor_ushort {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[8];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
};

struct MemoryHeap
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashLH_dtor_ushort(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        Buffer* buffer = object->buffer;
        Scaleform_Memory_pGlobalHeap->unknown060(buffer);
        object->buffer = NULL;
    }
}
}   // namespace ns_Scaleform_HashLH_dtor_ushort

// @f4 0x1423074e0  Scaleform/kernel/sf_hash.h:1414
namespace ns_Scaleform_HashLH_dtor_FontData {
class MemoryHeap
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;


struct TableData
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData* data;
};

void Scaleform_HashLH_dtor_FontData(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        Scaleform_Memory_pGlobalHeap->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace ns_Scaleform_HashLH_dtor_FontData

// @f4 0x142307540  Scaleform/kernel/sf_hash.h:919
namespace ns_Scaleform_HashSet_dtor_ushort_IdentityHash {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[8];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
};

struct MemoryHeap
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashSet_dtor_ushort_IdentityHash(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        Buffer* buffer = object->buffer;
        Scaleform_Memory_pGlobalHeap->unknown060(buffer);
        object->buffer = NULL;
    }
}
}   // namespace ns_Scaleform_HashSet_dtor_ushort_IdentityHash

// @f4 0x1423075a0  Scaleform/kernel/sf_hash.h:919
namespace ns_Scaleform_HashSet_dtor_FontData {
class MemoryHeap
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;


struct TableData
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData* data;
};

void Scaleform_HashSet_dtor_FontData(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        Scaleform_Memory_pGlobalHeap->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace ns_Scaleform_HashSet_dtor_FontData

// @f4 0x142307600  Scaleform/kernel/sf_hash.h:202
namespace ns_Scaleform_HashSetBase_dtor_ushort_IdentityHash {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[8];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
};

struct MemoryHeap
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashSetBase_dtor_ushort_IdentityHash(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        Buffer* buffer = object->buffer;
        Scaleform_Memory_pGlobalHeap->unknown060(buffer);
        object->buffer = NULL;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_ushort_IdentityHash

// @f4 0x142307660  Scaleform/kernel/sf_hash.h:202
namespace ns_Scaleform_HashSetBase_dtor_FontData {
class MemoryHeap
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;


struct TableData
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData* data;
};

void Scaleform_HashSetBase_dtor_FontData(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        Scaleform_Memory_pGlobalHeap->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_FontData

// @f4 0x1423076c0  Scaleform/kernel/sf_hash.h:1480
namespace ns_Scaleform_HashUncachedLH_dtor_ushort {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[8];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
};

struct MemoryHeap
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashUncachedLH_dtor_ushort(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        Buffer* buffer = object->buffer;
        Scaleform_Memory_pGlobalHeap->unknown060(buffer);
        object->buffer = NULL;
    }
}
}   // namespace ns_Scaleform_HashUncachedLH_dtor_ushort

// @f4 0x1423077a0  Scaleform/render/Render_Font.h:133
namespace ns_Scaleform_Render_Font_dtor {
struct FontCacheHandleRef
{
	char data[0x8];
};

struct Font
{
	void** pVtable;
	char pad08[0x20];
	FontCacheHandleRef k28;
};
extern void* Scaleform_Render_Font_vftable[];
void Scaleform_Render_FontCacheHandleRef_releaseFont(void* apThis);
void Scaleform_RefCountImplCore_dtor(Font* apThis);

void Scaleform_Render_Font_dtor(Font* apThis)
{
	apThis->pVtable = Scaleform_Render_Font_vftable;
	Scaleform_Render_FontCacheHandleRef_releaseFont(&apThis->k28);
	Scaleform_RefCountImplCore_dtor(apThis);
}
}   // namespace ns_Scaleform_Render_Font_dtor

// @f4 0x1423077e0  Scaleform/gfx/GFx_FontResource.cpp:215
namespace ns_Scaleform_GFx_FontData_dtor {
struct FontData;
struct MemoryHeap;
struct Object3;
struct Object4;
struct Object5;

struct FontData
{
    void* m0;
    uint8_t pad8[0x20];
    unsigned char m28;
    uint8_t pad29[0xf];
    void* m38;
    void* m40;
    void* m48;
    unsigned __int64 m50;
    uint8_t pad58[0x8];
    Object4* m60;
    void* m68;
    uint8_t pad70[0x10];
    Object3* m80;
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void* vf12(void*);
};

struct Object3
{
    uint8_t pad0[0x8];
    unsigned __int64 m8;
};

struct Object4
{
    uint8_t pad0[0x8];
    unsigned __int64 m8;
};

struct Object5
{
    void* m0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_Render_Font_vftable[];
extern unsigned char Scaleform_GFx_FontData_vftable[];
void Scaleform_RefCountImplCore_dtor(FontData*);
void* Scaleform_RefCountImpl_Release(void*);
void* Scaleform_RefCountNTSImpl_Release(void*);
void* Scaleform_ArrayDataBase_ResizeNoConstruct_ShapeDataBase(void*, void*, int);
void* Scaleform_Render_FontCacheHandleRef_releaseFont(void*);

static inline void FreeMem(void* p)
{
    Scaleform_Memory_pGlobalHeap->vf12(p);
}

void Scaleform_GFx_FontData_dtor(FontData* apArg1)
{
    apArg1->m0 = Scaleform_GFx_FontData_vftable;
    Scaleform_ArrayDataBase_ResizeNoConstruct_ShapeDataBase(&apArg1->m48, &apArg1->m48, 0);
    if (apArg1->m38 != 0)
    {
        FreeMem(apArg1->m38);
        (&apArg1->m38)[0] = 0;
    }
    if (apArg1->m80 != 0)
    {
        unsigned __int64 n = apArg1->m80->m8;
        for (unsigned __int64 i = 0; i <= n; i++)
        {
            if (*(__int64*)((uint8_t*)apArg1->m80 + i * 0x18 + 0x10) != -2)
            {
                *(__int64*)((uint8_t*)apArg1->m80 + i * 0x18 + 0x10) = -2;
            }
        }
        FreeMem(apArg1->m80);
        apArg1->m80 = 0;
    }
    FreeMem(apArg1->m68);
    if (apArg1->m60)
    {
        unsigned __int64 n = apArg1->m60->m8;
        for (unsigned __int64 i = 0; i <= n; i++)
        {
            if (*(__int64*)((uint8_t*)apArg1->m60 + i * 0x10 + 0x10) != -2)
            {
                *(__int64*)((uint8_t*)apArg1->m60 + i * 0x10 + 0x10) = -2;
            }
        }
        FreeMem(apArg1->m60);
        apArg1->m60 = 0;
    }
    void* value14 = (uint8_t*)apArg1->m48 + (apArg1->m50 - 1) * 8;
    unsigned __int64 value15 = apArg1->m50;
    unsigned __int64 cur6 = value15;
    Object5* cur5 = (Object5*)value14;
    while ((cur6) != 0)
    {
        if (cur5->m0 != 0)
        {
            Scaleform_RefCountImpl_Release(cur5->m0);
        }
        cur5 = (Object5*)((uint8_t*)cur5 - 0x8);
        cur6 = cur6 - 1;
    }
    FreeMem(apArg1->m48);
    if (apArg1->m40 != 0)
    {
        Scaleform_RefCountNTSImpl_Release(apArg1->m40);
    }
    apArg1->m0 = Scaleform_Render_Font_vftable;
    Scaleform_Render_FontCacheHandleRef_releaseFont(&apArg1->m28);
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace ns_Scaleform_GFx_FontData_dtor

// @f4 0x142307960
namespace ns_Scaleform_GFx_FontDataBound_dtor {
struct FontDataBound;

struct FontCacheHandleRef
{
	char data[0x10];
};

struct FontDataBound
{
	char* p0;
	char pad08[0x20];
	FontCacheHandleRef hRef;
	unsigned __int64 pFont;
	unsigned __int64 pTGData;
};

extern char Scaleform_Render_Font_vftable[];
void Scaleform_RefCountNTSImpl_Release(unsigned __int64);
void Scaleform_RefCountImpl_Release(unsigned __int64);
void Scaleform_Render_FontCacheHandleRef_releaseFont(void*);
void Scaleform_RefCountImplCore_dtor(FontDataBound*);

void Scaleform_GFx_FontDataBound_dtor(FontDataBound* apThis)
{
	unsigned __int64 u402 = apThis->pTGData;
	if (u402)
	{
	Scaleform_RefCountNTSImpl_Release(u402);
	}
	unsigned __int64 u382 = apThis->pFont;
	if (u382)
	{
	Scaleform_RefCountImpl_Release(u382);
	}
	apThis->p0 = Scaleform_Render_Font_vftable;
	Scaleform_Render_FontCacheHandleRef_releaseFont(&apThis->hRef);
	Scaleform_RefCountImplCore_dtor(apThis);
}
}   // namespace ns_Scaleform_GFx_FontDataBound_dtor

// @f4 0x1423079b0  Scaleform/gfx/GFx_FontResource.cpp:1442
namespace ns_Scaleform_GFx_FontDataCompactedGfx_dtor {
struct FontDataCompactedGfx;
struct MemoryHeap;

struct FontDataCompactedGfx
{
    void* m0; // +0x0
    uint8_t pad8[0x20];
    unsigned char m28; // +0x28
    uint8_t pad29[0xf];
    void* __restrict m38; // +0x38
    uint8_t pad40[0x10];
    unsigned char m50; // +0x50
    uint8_t pad51[0x27];
    void* m78; // +0x78
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern bool Scaleform_Render_Font_vftable[];
extern unsigned char Scaleform_GFx_FontDataCompactedGfx_vftable[];
void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_RefCountNTSImplCore_dtor(void*);
void Scaleform_Render_FontCacheHandleRef_releaseFont(void*);

void Scaleform_GFx_FontDataCompactedGfx_dtor(FontDataCompactedGfx* apArg1)
{
    unsigned char* compacted = &apArg1->m50;
    apArg1->m0 = Scaleform_GFx_FontDataCompactedGfx_vftable;
    if ((&apArg1->m78)[0])
    {
        Scaleform_Memory_pGlobalHeap->vf12((apArg1->m78));
    }
    Scaleform_RefCountNTSImplCore_dtor(compacted);
    Scaleform_Memory_pGlobalHeap->vf12((apArg1->m38));
    apArg1->m0 = Scaleform_Render_Font_vftable;
    Scaleform_Render_FontCacheHandleRef_releaseFont(&apArg1->m28);
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace ns_Scaleform_GFx_FontDataCompactedGfx_dtor

// @f4 0x142307a20  Scaleform/gfx/GFx_FontResource.cpp:1073
namespace ns_Scaleform_GFx_FontDataCompactedSwf_dtor {
struct FontDataCompactedSwf;
struct MemoryHeap;

struct FontDataCompactedSwf
{
    void* m0; // +0x0
    uint8_t pad8[0x20];
    unsigned char m28; // +0x28
    uint8_t pad29[0xf];
    unsigned char m38; // +0x38
    uint8_t pad39[0x27];
    unsigned char m60; // +0x60
    uint8_t pad61[0x27];
    void* m88; // +0x88
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_Render_Font_vftable[];
extern unsigned char Scaleform_GFx_FontDataCompactedSwf_vftable[];
void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_RefCountNTSImplCore_dtor(void*);
void Scaleform_ArrayPagedBase_ClearAndRelease_uchar(void*);
void Scaleform_Render_FontCacheHandleRef_releaseFont(void*);

void Scaleform_GFx_FontDataCompactedSwf_dtor(FontDataCompactedSwf* apArg1)
{
    unsigned char* compacted = &apArg1->m60;
    apArg1->m0 = Scaleform_GFx_FontDataCompactedSwf_vftable;
    if ((&apArg1->m88)[0] != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1->m88);
    }
    Scaleform_RefCountNTSImplCore_dtor(compacted);
    Scaleform_ArrayPagedBase_ClearAndRelease_uchar(&apArg1->m38);
    apArg1->m0 = Scaleform_Render_Font_vftable;
    Scaleform_Render_FontCacheHandleRef_releaseFont(&apArg1->m28);
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace ns_Scaleform_GFx_FontDataCompactedSwf_dtor

// @f4 0x142307a90  Scaleform/gfx/GFx_FontResource.cpp:1701
namespace ns_Scaleform_GFx_FontResource_dtor {
uint64_t Scaleform_RefCountImpl_Release(uint64_t);
class KeyInterface {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Release(uint64_t) = 0;
};

extern unsigned char Scaleform_GFx_FontResource_vftable[];
extern unsigned char Scaleform_GFx_Resource_vftable[];

uint64_t Scaleform_GFx_FontResource_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(Scaleform_GFx_FontResource_vftable);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x28);
    if (value2 == 0) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x18);
        if (value3 == 0) {
            *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(Scaleform_GFx_Resource_vftable);
            return reinterpret_cast<uintptr_t>(Scaleform_GFx_Resource_vftable);
        }
        const uint64_t callResult1 = Scaleform_RefCountImpl_Release(value3);
        *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(Scaleform_GFx_Resource_vftable);
        return reinterpret_cast<uintptr_t>(Scaleform_GFx_Resource_vftable);
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self + 0x30);
    const uint64_t callResult1 = reinterpret_cast<KeyInterface*>(value2)->Release(value4);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(self + 0x18);
    if (value6 == 0) {
        *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(Scaleform_GFx_Resource_vftable);
        return reinterpret_cast<uintptr_t>(Scaleform_GFx_Resource_vftable);
    }
    Scaleform_RefCountImpl_Release(value6);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(Scaleform_GFx_Resource_vftable);
    return reinterpret_cast<uintptr_t>(Scaleform_GFx_Resource_vftable);
}
}   // namespace ns_Scaleform_GFx_FontResource_dtor

// @f4 0x142307ae0
namespace ns_Scaleform_GFx_GFxSystemFontResourceKey_dtor {

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct StringData {
    uint64_t unk00;
    volatile long refCount;
};

struct RefCountBase;
void Scaleform_RefCountImpl_Release(RefCountBase* object);

struct GFxSystemFontResourceKey {
    void Scaleform_RefCountImplCore_dtor();
    void Scaleform_GFx_GFxSystemFontResourceKey_dtor();

    uint8_t unk00[0x10];
    RefCountBase* pFontProvider;
    uintptr_t name;
};

// Releases the name and object, then destroys the base.
void GFxSystemFontResourceKey::Scaleform_GFx_GFxSystemFontResourceKey_dtor() {
    StringData* data = reinterpret_cast<StringData*>(name & ~static_cast<uintptr_t>(3));
    if (!_InterlockedDecrement(&data->refCount)) {
        Scaleform_Memory_pGlobalHeap->Free(data);
    }
    if (pFontProvider) {
        Scaleform_RefCountImpl_Release(pFontProvider);
    }
    Scaleform_RefCountImplCore_dtor();
}
}   // namespace ns_Scaleform_GFx_GFxSystemFontResourceKey_dtor

// @f4 0x142307b70  Scaleform/kernel/SF_RefCount.h:223
namespace ns_Scaleform_RefCountBaseStatImpl_operator_new {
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
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070(uint64_t source, uint64_t object, uint32_t* code);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountBaseStatImpl_operator_new(uint64_t sz, uint64_t adr)
{
    uint32_t code = 0x105;
    Scaleform_Memory_pGlobalHeap->unknown070(adr, sz, &code);
}
}   // namespace ns_Scaleform_RefCountBaseStatImpl_operator_new

// @f4 0x142307c20
namespace ns_Scaleform_HashNode_operator_assign_GFx_FontResource {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned int u0;
	char pad04[0x4];
	unsigned int u8;
	char pad0c[0x4];
	unsigned __int64 u10;
};

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	unsigned int u8;
	char pad0c[0x4];
	unsigned __int64 u10;
};

void Scaleform_GFx_Resource_AddRef(unsigned __int64);
void Scaleform_GFx_Resource_Release(unsigned __int64);

Object* Scaleform_HashNode_operator_assign_GFx_FontResource(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	if (!apArg1->u8)
	{
	unsigned __int64 u102 = apArg1->u10;
	if (u102)
	{
	Scaleform_GFx_Resource_AddRef(u102);
	}
	}
	if (!apThis->u8)
	{
	unsigned __int64 u103 = apThis->u10;
	if (u103)
	{
	Scaleform_GFx_Resource_Release(u103);
	}
	}
	apThis->u8 = apArg1->u8;
	apThis->u10 = apArg1->u10;
	return apThis;
}
}   // namespace ns_Scaleform_HashNode_operator_assign_GFx_FontResource

// @f4 0x142307c80  Scaleform/kernel/sf_hash.h:1149
namespace ns_Scaleform_HashNode_operator_assign_GFx_ResourceId_ResourcePtr_ImageResource_FixedSizeHash_NodeRef {
struct SharedResource;
extern "C" void Scaleform_GFx_Resource_AddRef(SharedResource*);
extern "C" void Scaleform_GFx_Resource_Release(SharedResource*);

struct ResourceHandle {
    uint32_t storageKind;
    SharedResource* resource;

    ResourceHandle& operator=(const ResourceHandle& source)
    {
        if (source.storageKind == 0 && source.resource)
            Scaleform_GFx_Resource_AddRef(source.resource);
        if (storageKind == 0 && resource)
            Scaleform_GFx_Resource_Release(resource);
        storageKind = source.storageKind;
        resource = source.resource;
        return *this;
    }
};

struct ResourceEntry {
    uint32_t id;
    ResourceHandle handle;
};

struct ResourceEntryView {
    const uint32_t* id;
    const ResourceHandle* handle;
};

void Scaleform_HashNode_operator_assign_GFx_ResourceId_ResourcePtr_ImageResource_FixedSizeHash_NodeRef(ResourceEntry* entry, const ResourceEntryView* src)
{
    entry->id = *src->id;
    entry->handle = *src->handle;
}
}   // namespace ns_Scaleform_HashNode_operator_assign_GFx_ResourceId_ResourcePtr_ImageResource_FixedSizeHash_NodeRef

// @f4 0x142307ce0  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_GFx_TextureGlyphData_operator_assign_GFx_FontResource {

struct Holder
{
    RefCounted* object;
};

void Scaleform_RefCountNTSImpl_Release(RefCounted* object);

Holder* Scaleform_Ptr_Scaleform_GFx_TextureGlyphData_operator_assign(Holder* holder, RefCounted* psrc)
{
    if (psrc != NULL)
        ++psrc->refCount;

    RefCounted* previous = holder->object;
    if (previous != NULL)
        Scaleform_RefCountNTSImpl_Release(previous);

    holder->object = psrc;
    return holder;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_TextureGlyphData_operator_assign_GFx_FontResource

// @f4 0x142307d30
namespace ns_Scaleform_RefCountBase_Scaleform_Render_TextureGlyph_2_operator_assign {
// Reference-count aggregate; its two words are volatile in the game object.
struct SavedWords {
    volatile unsigned long long count;
    volatile unsigned long long stats;
};

namespace Scaleform {
namespace Render {
struct TextureGlyph;
}

template <typename T, int Stat>
class RefCountBase : public SavedWords {
public:
    RefCountBase& operator=(const RefCountBase& other);
};
}  // namespace Scaleform

// src: PC_PDB_2019 0x142307d30 Scaleform::RefCountBase<Scaleform::Render::TextureGlyph,2>::operator=
Scaleform::RefCountBase<Scaleform::Render::TextureGlyph, 2>&
Scaleform::RefCountBase<Scaleform::Render::TextureGlyph, 2>::operator=(const RefCountBase& other)
{
    SavedWords saved;
    saved = *this;
    saved = *this;
    return *this;
}
}   // namespace ns_Scaleform_RefCountBase_Scaleform_Render_TextureGlyph_2_operator_assign

// @f4 0x142307d60
namespace ns_Scaleform_RefCountBaseStatImpl_Scaleform_RefCountImpl_2_operator_assign {
struct RefCountImpl
{
    volatile uint64_t field0;
    volatile uint64_t field8;
};

struct RefCountBaseStatImpl
{
    RefCountImpl base;
};

RefCountBaseStatImpl& Scaleform_RefCountBaseStatImpl_Scaleform_RefCountImpl_2_operator_assign(RefCountBaseStatImpl* self, const RefCountBaseStatImpl& other)
{
    RefCountImpl temp;
    temp.field0 = self->base.field0;
    temp.field8 = self->base.field8;
    return *self;
}
}   // namespace ns_Scaleform_RefCountBaseStatImpl_Scaleform_RefCountImpl_2_operator_assign

// @f4 0x142307d80  Scaleform/gfx/GFx_ResourceHandle.h:150
namespace ns_Scaleform_GFx_ResourcePtr_Scaleform_GFx_ImageResource_operator_assign {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
};

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
};

void Scaleform_GFx_Resource_AddRef(unsigned __int64);
void Scaleform_GFx_Resource_Release(unsigned __int64);

Object* Scaleform_GFx_ResourcePtr_Scaleform_GFx_ImageResource_operator_assign(Object* apThis, Arg1* other)
{
	if (!other->u0)
	{
	unsigned __int64 v0 = other->u8;
	if (v0)
	{
	Scaleform_GFx_Resource_AddRef(v0);
	}
	}
	if (!apThis->u0)
	{
	unsigned __int64 v1 = apThis->u8;
	if (v1)
	{
	Scaleform_GFx_Resource_Release(v1);
	}
	}
	apThis->u0 = other->u0;
	apThis->u8 = other->u8;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_ResourcePtr_Scaleform_GFx_ImageResource_operator_assign

// @f4 0x142307dd0
#pragma push_macro("SF_NOVTABLE")
namespace ns_Scaleform_Render_TextureGlyph_operator_assign {
// Scaleform::Render::TextureGlyph vftable (no symbol-map name)
extern const void* const Scaleform_Render_TextureGlyph_vftable[];

#define SF_NOVTABLE __declspec(novtable)

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        void operator=(const RefCountImplCore&) {}

        volatile int RefCount;
    };

    class SF_NOVTABLE RefCountImpl : public RefCountImplCore
    {
    public:
        RefCountImpl() {}
    };

    template <class Base, int StatType>
    class SF_NOVTABLE RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
    };

    template <class C, int StatType>
    class SF_NOVTABLE RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        ~Ptr() { if (pObject) pObject->Release(); }
        const Ptr& operator=(const Ptr& src)
        {
            if (src.pObject)
                src.pObject->AddRef();
            if (pObject)
                pObject->Release();
            pObject = src.pObject;
            return *this;
        }

        C* pObject;
    };

    template <class T, int SID>
    class AllocatorLH
    {
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
    };

    template <class T, class Allocator, class SizePolicy>
    class ArrayBase
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        T& operator[](UPInt index) { return Data.Data[index]; }

        ArrayData<T, Allocator, SizePolicy> Data;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH : public ArrayBase<T, AllocatorLH<T, SID>, SizePolicy>
    {
    };

    namespace Render
    {
        class Image
        {
        public:
            virtual void vf00();
            virtual void AddRef();
            virtual void Release();
        };

        template <class T>
        class __declspec(align(16)) RectData
        {
        public:
            T x1, y1, x2, y2;
        };

        template <class T>
        class Rect : public RectData<T>
        {
        public:
            Rect(T v) { SetRect(v, v, v, v); }
            void SetRect(T l, T t, T r, T b) { this->x1 = l; this->y1 = t; this->x2 = r; this->y2 = b; }
            const Rect& operator=(const Rect& r) { this->SetRect(r.x1, r.y1, r.x2, r.y2); return *this; }
        };

        template <class T>
        class Point
        {
        public:
            Point() {}
            const Point& operator=(const Point& p) { SetPoint(p.x, p.y); return *this; }
            void SetPoint(T x0, T y0) { x = x0; y = y0; }

            T x, y;
        };

        // The game's TextureGlyph vftable (Scaleform_Render_TextureGlyph_vftable) has no symbol-map name, so the ctor stores it by hand.
        struct SF_NOVTABLE TextureGlyph : public RefCountBase<TextureGlyph, 2>
        {
        public:
            TextureGlyph() : UvBounds(0.0f), BindIndex(~0u) { *reinterpret_cast<const void* const**>(this) = Scaleform_Render_TextureGlyph_vftable; }

            Ptr<Image> pImage;
            Rect<float> UvBounds;
            Point<float> UvOrigin;
            unsigned BindIndex;
            TextureGlyph& operator=(const TextureGlyph& __that);
        };
    }

    // src: PC_PDB_2019 0x142307dd0
    Render::TextureGlyph& Render::TextureGlyph::operator=(const TextureGlyph& __that)
    {
        RefCountBase<TextureGlyph, 2>::operator=(__that);
        pImage = __that.pImage;
        UvBounds = __that.UvBounds;
        UvOrigin = __that.UvOrigin;
        BindIndex = __that.BindIndex;
        return *this;
    }
}
}   // namespace ns_Scaleform_Render_TextureGlyph_operator_assign
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x1423082b0
namespace ns_Scaleform_GFx_CompactedFont_scalar_deleting_dtor_ArrayPagedLH_POD {
// 81 B: conditional virtual dispatch on a global object (slot 12), a side-effect
// call, then a second dispatch gated on the flag's low bit; returns self.
struct MemoryHeap {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12(void* arg);
};

struct T {
    unsigned char pad[0x28];
    void* field28;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern void Scaleform_RefCountNTSImplCore_dtor(T* self);

// src: reasoned name (deregister/reset with optional re-dispatch)
void* Scaleform_GFx_CompactedFont_scalar_deleting_dtor_ArrayPagedLH_POD(T* self, int flag)
{
    if (self->field28 != 0)
        Scaleform_Memory_pGlobalHeap->v12(self->field28);
    Scaleform_RefCountNTSImplCore_dtor(self);
    if ((flag & 1) != 0)
        Scaleform_Memory_pGlobalHeap->v12(self);
    return self;
}
}   // namespace ns_Scaleform_GFx_CompactedFont_scalar_deleting_dtor_ArrayPagedLH_POD

// @f4 0x142308310
namespace ns_Scaleform_GFx_CompactedFont_scalar_deleting_dtor_ArrayUnsafeLH_POD {
// 81 B: conditional virtual dispatch on a global object (slot 12), a side-effect
// call, then a second dispatch gated on the flag's low bit; returns self.
struct MemoryHeap {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12(void* arg);
};

struct T {
    unsigned char pad[0x28];
    void* field28;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern void Scaleform_RefCountNTSImplCore_dtor(T* self);

// src: reasoned name (deregister/reset with optional re-dispatch)
void* Scaleform_GFx_CompactedFont_scalar_deleting_dtor_ArrayUnsafeLH_POD(T* self, int flag)
{
    if (self->field28 != 0)
        Scaleform_Memory_pGlobalHeap->v12(self->field28);
    Scaleform_RefCountNTSImplCore_dtor(self);
    if ((flag & 1) != 0)
        Scaleform_Memory_pGlobalHeap->v12(self);
    return self;
}
}   // namespace ns_Scaleform_GFx_CompactedFont_scalar_deleting_dtor_ArrayUnsafeLH_POD

// @f4 0x142308370
uint64_t operator_delete_BGSAIWorldLocation(uint64_t);
uint64_t Scaleform_RefCountImpl_Release(uint64_t);

uint64_t Scaleform_Ptr_Scaleform_GFx_ShapeDataBase_scalar_deleting_dtor(uint64_t arg1, uint32_t arg2)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value131 == 0)) {
        Scaleform_RefCountImpl_Release(value131);
    }
    if (!((static_cast<uint8_t>(arg2) & 1) == 0)) {
        operator_delete_BGSAIWorldLocation(arg1);
    }
    return arg1;
}

// @f4 0x1423083b0
namespace ns_Scaleform_RefCountBase_Scaleform_Render_Font_75_scalar_deleting_dtor {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Size();
	virtual void GetMemoryStats();
	virtual void ContainsBlockImpl();
	virtual void AllocateAlignImpl();
	virtual void DeallocateAlignImpl();
	virtual void TryAllocateImpl();
	virtual void GetName();
	virtual void Allocate();
	virtual void Unknown09();
	virtual void PointerInHeap();
	virtual void TotalSize();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void* apThis);

void* Scaleform_RefCountBase_Scaleform_Render_Font_75_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_RefCountBase_Scaleform_Render_Font_75_scalar_deleting_dtor

// @f4 0x1423083f0
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_GFxSystemFontResourceKey {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Size();
	virtual void GetMemoryStats();
	virtual void ContainsBlockImpl();
	virtual void AllocateAlignImpl();
	virtual void DeallocateAlignImpl();
	virtual void TryAllocateImpl();
	virtual void GetName();
	virtual void Allocate();
	virtual void Unknown09();
	virtual void PointerInHeap();
	virtual void TotalSize();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void* apThis);

void* Scaleform_RefCountBase_scalar_deleting_dtor_GFxSystemFontResourceKey(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_GFxSystemFontResourceKey

// @f4 0x142308430
namespace ns_Scaleform_RefCountBaseNTS_scalar_deleting_dtor_ArrayPagedLH_POD {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void CreateArena();
	virtual void DestroyArena();
	virtual void ArenaIsEmpty();
	virtual void CreateHeap();
	virtual void SetLimitHandler();
	virtual void SetLimit();
	virtual void AddRef();
	virtual void Release();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Realloc();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountNTSImplCore_dtor(void* apThis);

void* Scaleform_RefCountBaseNTS_scalar_deleting_dtor_ArrayPagedLH_POD(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountNTSImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_RefCountBaseNTS_scalar_deleting_dtor_ArrayPagedLH_POD

// @f4 0x142308470
namespace ns_Scaleform_RefCountBaseNTS_scalar_deleting_dtor_ArrayUnsafeLH_POD {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountNTSImplCore_dtor(void* apThis);

void* Scaleform_RefCountBaseNTS_scalar_deleting_dtor_ArrayUnsafeLH_POD(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountNTSImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_RefCountBaseNTS_scalar_deleting_dtor_ArrayUnsafeLH_POD

// @f4 0x1423084b0
namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_261 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void* apThis);

void* Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_261(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_261

// @f4 0x1423084f0
namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_75 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void* apThis);

void* Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_75(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_75

// @f4 0x142308530
namespace ns_Scaleform_Render_Font_scalar_deleting_dtor {
struct Font;
class MemoryHeap;

struct Font
{
	char* p0;
	char pad08[0x20];
	Member28_Object k28;
};

class MemoryHeap
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12(Font*);
};

extern char Scaleform_Render_Font_vftable[];
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_FontCacheHandleRef_releaseFont(void*);
void Scaleform_RefCountImplCore_dtor(Font*);

Font* Scaleform_Render_Font_scalar_deleting_dtor(Font* apThis, unsigned int auiArg1)
{
	apThis->p0 = Scaleform_Render_Font_vftable;
	Scaleform_Render_FontCacheHandleRef_releaseFont(&apThis->k28);
	Scaleform_RefCountImplCore_dtor(apThis);
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	Scaleform_Memory_pGlobalHeap->V12(apThis);
	}
	return apThis;
}
}   // namespace ns_Scaleform_Render_Font_scalar_deleting_dtor

// @f4 0x142308580
namespace ns_Scaleform_GFx_FontData_scalar_deleting_dtor {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_FontData_dtor(void* apThis);

void* Scaleform_GFx_FontData_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_FontData_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_FontData_scalar_deleting_dtor

// @f4 0x1423085c0
namespace ns_Scaleform_GFx_FontDataBound_scalar_deleting_dtor {
// The class's vtable as it stands while its own members are torn down.
// src: reasoned name
extern "C" unsigned char Scaleform_Render_Font_vftable[];

// Refcount releases of the two handle members, the destructor of the sub-object
// at +0x28, and the base-class destructor.  src: reasoned name
extern "C" void Scaleform_RefCountNTSImpl_Release(void* p);
extern "C" void Scaleform_RefCountImpl_Release(void* p);
extern "C" void Scaleform_Render_FontCacheHandleRef_releaseFont(void* p);
extern "C" void Scaleform_RefCountImplCore_dtor(void* p);

// The engine heap that frees the object.  src: reasoned name
typedef struct
{
    void* slot[0x60 / 8];
    void (*Free)(void* self, void* p);
} HeapVtbl;

typedef struct
{
    HeapVtbl* vtbl;   // 0x00
} Heap;

extern "C" Heap* Scaleform_Memory_pGlobalHeap;

// The object being destroyed: a vtable, three handle members and a sub-object.
// src: reasoned name
typedef struct
{
    void* vtbl;        // 0x00
    char pad08[0x20];  // 0x08
    void* sub28;       // 0x28
    char pad30[8];     // 0x30
    void* handle38;    // 0x38
    void* handle40;    // 0x40
} DestroyedObject;

// Tears the object down, returns it and frees it through the heap when the low
// flag bit is set.  src: reasoned name
void* Destroy(DestroyedObject* self, unsigned int flags)
{
    if (self->handle40)
        Scaleform_RefCountNTSImpl_Release(self->handle40);
    if (self->handle38)
        Scaleform_RefCountImpl_Release(self->handle38);
    self->vtbl = Scaleform_Render_Font_vftable;
    Scaleform_Render_FontCacheHandleRef_releaseFont(&self->sub28);
    Scaleform_RefCountImplCore_dtor(self);
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->vtbl->Free(Scaleform_Memory_pGlobalHeap, self);
    return self;
}
}   // namespace ns_Scaleform_GFx_FontDataBound_scalar_deleting_dtor

// @f4 0x142308630
namespace ns_Scaleform_GFx_FontDataCompactedGfx_scalar_deleting_dtor {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_FontDataCompactedGfx_dtor(void* apThis);

void* Scaleform_GFx_FontDataCompactedGfx_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_FontDataCompactedGfx_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_FontDataCompactedGfx_scalar_deleting_dtor

// @f4 0x142308670
namespace ns_Scaleform_GFx_FontDataCompactedSwf_scalar_deleting_dtor {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_FontDataCompactedSwf_dtor(void* apThis);

void* Scaleform_GFx_FontDataCompactedSwf_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_FontDataCompactedSwf_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_FontDataCompactedSwf_scalar_deleting_dtor

// @f4 0x1423086b0
namespace ns_Scaleform_GFx_FontResource_scalar_deleting_dtor {
struct FontResource;
class KeyInterface;
class MemoryHeap;

struct FontResource
{
	char* p0;
	char pad08[0x10];
	unsigned __int64 pFont;
	char pad20[0x8];
	KeyInterface* FontKey_pKeyInterface;
	unsigned __int64 FontKey_hKeyData;
};

class KeyInterface
{

public:
	virtual void V0();
	virtual void AddRef();
	virtual void Release(unsigned __int64);
};

class MemoryHeap
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12(FontResource*);
};

extern char Scaleform_GFx_FontResource_vftable[];
extern char Scaleform_GFx_Resource_vftable[];
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImpl_Release(unsigned __int64);

FontResource* Scaleform_GFx_FontResource_scalar_deleting_dtor(FontResource* apThis, unsigned int auiArg1)
{
	apThis->p0 = Scaleform_GFx_FontResource_vftable;
	KeyInterface* p282 = apThis->FontKey_pKeyInterface;
	if (p282)
	{
	unsigned __int64 u302 = apThis->FontKey_hKeyData;
	p282->Release(apThis->FontKey_hKeyData);
	}
	unsigned __int64 u182 = apThis->pFont;
	if (u182)
	{
	Scaleform_RefCountImpl_Release(u182);
	}
	apThis->p0 = Scaleform_GFx_Resource_vftable;
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	Scaleform_Memory_pGlobalHeap->V12(apThis);
	}
	return apThis;
}
}   // namespace ns_Scaleform_GFx_FontResource_scalar_deleting_dtor

// @f4 0x142308720
namespace ns_Scaleform_GFx_GFxSystemFontResourceKey_scalar_deleting_dtor {
struct Allocator;

struct GFxSystemFontResourceKey {
    void* unk00;
    void* unk08;
    void* pFontProvider;
    uint64_t FontName;
};

struct RefCountedBlock {
    void* unk00;
    long refCount;
};

struct Allocator_Vtbl {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void (*unk60)(Allocator* self, void* memory);
};

struct Allocator {
    Allocator_Vtbl* vtbl;
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountImpl_Release(void* block);
void Scaleform_RefCountImplCore_dtor(GFxSystemFontResourceKey* holder);

GFxSystemFontResourceKey* Scaleform_GFx_GFxSystemFontResourceKey_scalar_deleting_dtor(GFxSystemFontResourceKey* holder, uint32_t freeSelf)
{
    RefCountedBlock* block =
        (RefCountedBlock*)(holder->FontName & 0xfffffffffffffffcULL);

    if (_InterlockedDecrement(&block->refCount) == 0)
        Scaleform_Memory_pGlobalHeap->vtbl->unk60(Scaleform_Memory_pGlobalHeap, block);

    if (holder->pFontProvider != 0)
        Scaleform_RefCountImpl_Release(holder->pFontProvider);

    Scaleform_RefCountImplCore_dtor(holder);

    if (freeSelf & 1)
        Scaleform_Memory_pGlobalHeap->vtbl->unk60(Scaleform_Memory_pGlobalHeap, holder);

    return holder;
}
}   // namespace ns_Scaleform_GFx_GFxSystemFontResourceKey_scalar_deleting_dtor

// @f4 0x142308790
namespace ns_Scaleform_GFx_GFxSystemFontResourceKeyInterface_scalar_deleting_dtor {
void operator_delete_BGSAIWorldLocation(void *object);

extern void *Scaleform_GFx_ResourceKey_KeyInterface_vftable;

struct GFxSystemFontResourceKeyInterface {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
GFxSystemFontResourceKeyInterface *Scaleform_GFx_GFxSystemFontResourceKeyInterface_scalar_deleting_dtor(GFxSystemFontResourceKeyInterface *object, unsigned char flags)
{
    object->vftable = &Scaleform_GFx_ResourceKey_KeyInterface_vftable;
    if (flags & 1)
        operator_delete_BGSAIWorldLocation(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_GFxSystemFontResourceKeyInterface_scalar_deleting_dtor

// @f4 0x1423087c0
extern void* Scaleform_GFx_TextureGlyphData_TextureGlyphVisitor_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_GFx_TextureGlyphBinder_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_GFx_TextureGlyphData_TextureGlyphVisitor_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}

// @f4 0x1423087f0
extern void* Scaleform_GFx_TextureGlyphData_TextureGlyphVisitor_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_GFx_TextureGlyphData_TextureGlyphVisitor_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_GFx_TextureGlyphData_TextureGlyphVisitor_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}

// @f4 0x142308ea0  Scaleform/kernel/sf_hash.h:1300
uint64_t Scaleform_HashSetBase_add_ushort(uint64_t, uint64_t, uint64_t, uint32_t);

uint64_t Scaleform_Hash_Add_ushort(uint64_t self, uint64_t key, uint64_t value)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint16_t value1 = *reinterpret_cast<const uint16_t*>(key);
    localState1.value2 = value;
    localState1.value1 = key;
    const uint64_t callResult1 = Scaleform_HashSetBase_add_ushort(self, self, reinterpret_cast<uintptr_t>(&localState1), static_cast<uint32_t>(value1));
    return callResult1;
}

// @f4 0x142308ed0  Scaleform/kernel/sf_hash.h:1300
namespace ns_Scaleform_Hash_Add_FontData {
namespace Scaleform
{
namespace GFx
{
namespace FontData
{
struct KerningPair
{
    unsigned short Char0;
    unsigned short Char1;
};
} // namespace FontData
} // namespace GFx
} // namespace Scaleform

typedef Scaleform::GFx::FontData::KerningPair KerningPair;

struct NodeRef
{
    const KerningPair* pKey;
    const float* pValue;
};

struct HashSetType
{
    void Scaleform_HashSetBase_add_FontData(void* owner, const NodeRef& e, unsigned __int64 hash);
};

struct HashType
{
    HashSetType mHash;
};

void Scaleform_Hash_Add_FontData(HashType* self, const KerningPair& key, const float& value)
{
    NodeRef e = {&key, &value};
    unsigned __int64 hash = 0x1505;
    unsigned __int64 size = sizeof(KerningPair);
    while (size--)
        hash = hash * 0x1003F + ((const unsigned char*)&key)[size];
    self->mHash.Scaleform_HashSetBase_add_FontData(self, e, hash);
}
}   // namespace ns_Scaleform_Hash_Add_FontData

// @f4 0x142308f20  Scaleform/gfx/GFx_FontResource.cpp:1756
extern void Scaleform_RefCountImpl_AddRef(void* value);

void Scaleform_GFx_GFxSystemFontResourceKeyInterface_AddRef(void*, void* value)
{
    Scaleform_RefCountImpl_AddRef(value);
}

// @f4 0x142308f30  Scaleform/gfx/GFx_FontResource.cpp:113
namespace ns_Scaleform_GFx_TextureGlyphData_AddTexture_ResourceHandle {
uint64_t Scaleform_HashSetBase_Set_ResourcePtr(uint64_t, uint64_t, uint64_t);
uint64_t Scaleform_GFx_Resource_Release(uint64_t);
uint64_t Scaleform_GFx_Resource_AddRef(uint64_t);

struct ResourceHandle {
    uint32_t field0;
    uint8_t unknown4[4];
    uint64_t field8;
};

uint64_t Scaleform_GFx_TextureGlyphData_AddTexture_ResourceHandle(uint64_t self, uint64_t textureId, const ResourceHandle* rh)
{
    struct LocalHelperState1 {
        uint32_t value1;
        uint64_t value2;
    };
    LocalHelperState1 pres;
    struct LocalHelperState2 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState2 localState2;
    pres.value1 = 0;
    pres.value2 = static_cast<uint64_t>(0);
    const uint32_t value351 = rh->field0;
    if (!(value351 != 0)) {
        const uint64_t value401 = rh->field8;
        if (!(value401 == 0)) {
            Scaleform_GFx_Resource_AddRef(value401);
            const uint32_t value12 = pres.value1;
            if (!(value12 != 0)) {
                const uint64_t value22 = pres.value2;
                if (!(value22 == 0)) {
                    Scaleform_GFx_Resource_Release(value22);
                }
            }
        }
    }
    const uint32_t value761 = rh->field0;
    pres.value1 = value761;
    const uint64_t value911 = rh->field8;
    pres.value2 = value911;
    localState2.value1 = textureId;
    localState2.value2 = reinterpret_cast<uintptr_t>(&pres);
    const uint64_t callResult1181 = Scaleform_HashSetBase_Set_ResourcePtr(self + 0x38, self + 0x38, reinterpret_cast<uintptr_t>(&localState2));
    const uint32_t value13 = pres.value1;
    if (value13 != 0) {
        return callResult1181;
    } else {
        const uint64_t value23 = pres.value2;
        if (value23 == 0) {
            return callResult1181;
        } else {
            const uint64_t callResult1401 = Scaleform_GFx_Resource_Release(value23);
            return callResult1401;
        }
    }
}
}   // namespace ns_Scaleform_GFx_TextureGlyphData_AddTexture_ResourceHandle

// @f4 0x142308fe0  Scaleform/gfx/GFx_FontResource.cpp:108
uint64_t Scaleform_HashSetBase_Set_ResourcePtr(uint64_t, uint64_t, uint64_t);
uint64_t Scaleform_GFx_Resource_Release(uint64_t);
uint64_t Scaleform_GFx_Resource_AddRef(uint64_t);

uint64_t Scaleform_GFx_TextureGlyphData_AddTexture_ImageResource(uint64_t self, uint64_t textureId, uint64_t pimageRes)
{
    struct LocalHelperState1 {
        uint32_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    struct LocalHelperState2 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState2 localState2;
    localState1.value1 = 0;
    localState1.value2 = pimageRes;
    if (!(pimageRes == 0)) {
        Scaleform_GFx_Resource_AddRef(pimageRes);
    }
    localState2.value1 = textureId;
    localState2.value2 = reinterpret_cast<uintptr_t>(&localState1);
    const uint64_t callResult691 = Scaleform_HashSetBase_Set_ResourcePtr(self + 0x38, self + 0x38, reinterpret_cast<uintptr_t>(&localState2));
    const uint32_t value12 = localState1.value1;
    if (value12 != 0) {
        return callResult691;
    } else {
        const uint64_t value22 = localState1.value2;
        if (value22 == 0) {
            return callResult691;
        } else {
            const uint64_t callResult911 = Scaleform_GFx_Resource_Release(value22);
            return callResult911;
        }
    }
}

// @f4 0x142309050  Scaleform/gfx/GFx_FontResource.cpp:65
namespace ns_Scaleform_GFx_TextureGlyphData_AddTextureGlyph {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_FontResource.cpp, TextureGlyphData::AddTextureGlyph
// src: Scaleform GFx 4.3.28, Src/Render/Render_GlyphParam.h, TextureGlyph
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_FontResource.h, TextureGlyphData
// src: PC_PDB_2019 0x142309050
// Note: volatile is copied from the library's own declaration: RefCount (Kernel/SF_RefCount.h:70).

namespace Scaleform {

typedef size_t UPInt;

class RefCountImplCore
{
protected:
    volatile int RefCount; // SF_RefCount.h:70
public:
    virtual ~RefCountImplCore();
};

namespace Render {

class Image;

template<class T>
class Ptr
{
public:
    T* pObject;
    Ptr() : pObject(0) {}
    ~Ptr() { if (pObject) pObject->Release(); }
};

__declspec(align(16)) struct RectF
{
    float x1, y1, x2, y2;
};

struct PointF
{
    float x, y;
};

struct TextureGlyph : public RefCountImplCore
{
    Ptr<Image> pImage;
    RectF      UvBounds;
    PointF     UvOrigin;
    unsigned   BindIndex;

    TextureGlyph& operator = (const TextureGlyph& src);
};

} // Render

namespace GFx {

template<class T>
class ArrayLH
{
public:
    T*    pData;
    UPInt Size;
    UPInt Capacity;

    UPInt GetSize() const { return Size; }
    void  Scaleform_ArrayData_Resize_TextureGlyph(UPInt n);
    T&    operator [] (UPInt i) { return pData[i]; }
};

class TextureGlyphData
{
public:
    char RefBase[16];
    char PackTextureConfig[16];
    ArrayLH<Render::TextureGlyph> TextureGlyphs;
    char GlyphsTextures[24];
    bool FileCreation;

    void AddTextureGlyph(unsigned glyphIndex, const Render::TextureGlyph& glyph);
};

void TextureGlyphData::AddTextureGlyph(unsigned glyphIndex, const Render::TextureGlyph& glyph)
{
    if (TextureGlyphs.GetSize() <= glyphIndex)
    {
        TextureGlyphs.Scaleform_ArrayData_Resize_TextureGlyph(glyphIndex + 1);
        if (TextureGlyphs.GetSize() <= glyphIndex)
            return;
    }
    TextureGlyphs[glyphIndex] = glyph;
}

} // GFx
} // Scaleform
}   // namespace ns_Scaleform_GFx_TextureGlyphData_AddTextureGlyph

// @f4 0x142309670  Scaleform/kernel/sf_hash.h:414
namespace ns_Scaleform_HashSetBase_CheckExpand_FontData {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity_FontData(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand_FontData(Container* object, void* pmemAddr)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity_FontData(object, pmemAddr, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity_FontData(object, pmemAddr, capacity * 2 + 2);
}
}   // namespace ns_Scaleform_HashSetBase_CheckExpand_FontData

// @f4 0x1423096c0  Scaleform/kernel/sf_hash.h:414
namespace ns_Scaleform_HashSetBase_CheckExpand_ResourcePtr {
struct HashBuckets
{
    size_t used;
    size_t mask;
};

struct HashTable
{
    HashBuckets* buckets;
};

struct BucketAllocator;
void Scaleform_HashSetBase_setRawCapacity_ResourcePtr(HashTable* table, BucketAllocator* allocator, size_t capacity);

void Scaleform_HashSetBase_CheckExpand_ResourcePtr(HashTable* table, BucketAllocator* pmemAddr)
{
    HashBuckets* buckets = table->buckets;
    if (!buckets)
    {
        return Scaleform_HashSetBase_setRawCapacity_ResourcePtr(table, pmemAddr, 8);
    }
    const size_t mask = buckets->mask;
    if (buckets->used * 5 > mask * 4 + 4)
    {
        return Scaleform_HashSetBase_setRawCapacity_ResourcePtr(table, pmemAddr, mask * 2 + 2);
    }
}
}   // namespace ns_Scaleform_HashSetBase_CheckExpand_ResourcePtr

// @f4 0x142309710  Scaleform/kernel/sf_hash.h:236
namespace ns_Scaleform_HashSetBase_Clear_ushort_IdentityHash {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[8];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
};

struct MemoryHeap
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashSetBase_Clear_ushort_IdentityHash(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        Buffer* buffer = object->buffer;
        Scaleform_Memory_pGlobalHeap->unknown060(buffer);
        object->buffer = NULL;
    }
}
}   // namespace ns_Scaleform_HashSetBase_Clear_ushort_IdentityHash

// @f4 0x142309770  Scaleform/kernel/sf_hash.h:236
namespace ns_Scaleform_HashSetBase_Clear_FontData {
struct ResourceHeap;
struct ResourceHeapDispatch
{
    void* allocationMethods[12];
    void (*free)(ResourceHeap* heap, void* memory);
};

struct ResourceHeap
{
    const ResourceHeapDispatch* dispatch;
    void Free(void* memory) { dispatch->free(this, memory); }
};

extern ResourceHeap* Scaleform_Memory_pGlobalHeap;

struct ResourceHashEntry
{
    static const intptr_t Empty = -2;
    intptr_t next;
    const void* key;
    void* value;

    void Clear()
    {
        if (next != Empty)
            next = Empty;
    }
};

struct ResourceHashStorage
{
    size_t count;
    size_t bucketMask;
    ResourceHashEntry entries[1];
};

struct ResourceHash
{
    ResourceHashStorage* storage;

    void Scaleform_HashSetBase_Clear_FontData();
};

void ResourceHash::Scaleform_HashSetBase_Clear_FontData()
{
    if (storage)
    {
        const size_t mask = storage->bucketMask;
        for (size_t index = 0; index <= mask; ++index)
            storage->entries[index].Clear();

        Scaleform_Memory_pGlobalHeap->Free(storage);
        storage = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_Clear_FontData

// @f4 0x1423097d0  Scaleform/kernel/sf_hash.h:236
namespace ns_Scaleform_HashSetBase_Clear_ResourcePtr {
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct GlobalHeap
{
    static MemoryHeap& get() { return *Scaleform_Memory_pGlobalHeap; }
};

namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, class H> class HashsetCachedNodeEntry {};

namespace GFx {

class ResourceId { public: int64_t id; };

class Resource
{
public:
    void Release();
};
class ImageResource : public Resource {};

template <class T>
class ResourcePtr
{
public:
    ~ResourcePtr() throw()
    {
        if (Type == 0 && pResource)
            pResource->Release();
    }
    int64_t pad;
    int Type;
    T* pResource;
};

}

template <class T> class FixedSizeHash {};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF {};
    struct NodeAltHashF {};
    C First;
    U Second;
};

typedef HashNode<GFx::ResourceId, GFx::ResourcePtr<GFx::ImageResource>, FixedSizeHash<GFx::ResourceId> > ImageNode;

struct SetEntry
{
    int64_t nextInChain;            // 0x00
    ImageNode value;      // 0x08
};

struct SetTable
{
    uint64_t entryCount;            // 0x00
    uint64_t sizeMask;              // 0x08
    SetEntry entries[1];            // 0x10
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    void Clear();

    SetTable* pTable;
};

// src: PC_PDB_2019 0x1423097d0
template <>
void HashSetBase<ImageNode, ImageNode::NodeHashF, ImageNode::NodeAltHashF,
                 AllocatorLH<GFx::ResourceId, 261>, HashsetCachedNodeEntry<ImageNode, ImageNode::NodeHashF> >::Clear()
{
    if (pTable)
    {
        uint64_t mask = pTable->sizeMask;
        for (uint64_t i = 0; i <= mask; ++i)
        {
            SetEntry& entry = pTable->entries[i];
            if (entry.nextInChain != -2)
            {
                entry.value.~HashNode();
                entry.nextInChain = -2;
            }
        }
        GlobalHeap::get().Free(pTable);
        pTable = 0;
    }
}

}
}   // namespace ns_Scaleform_HashSetBase_Clear_ResourcePtr

// @f4 0x142309880  Scaleform/render/Render_Font.h:71
namespace ns_Scaleform_Render_GlyphShape_Clear {
struct ArrayData;
void Scaleform_ArrayDataBase_Reserve_uchar_AllocatorLH_POD(ArrayData* array, ArrayData* allocator, uint64_t size);

struct ArrayData {
    void* data;
    uint64_t size;
    uint64_t capacity;
};

struct GlyphShape {
    void Scaleform_Render_GlyphShape_Clear();

    uint8_t unk00[0x60];
    ArrayData Data;
};

// Empties the array, releasing its storage when it owns more than one slot.
void GlyphShape::Scaleform_Render_GlyphShape_Clear() {
    ArrayData* array = &Data;
    if (array->size > 0 && (array->capacity & ~static_cast<uint64_t>(1)) > 0) {
        Scaleform_ArrayDataBase_Reserve_uchar_AllocatorLH_POD(array, array, 0);
    }
    array->size = 0;
}
}   // namespace ns_Scaleform_Render_GlyphShape_Clear

// @f4 0x1423098c0  Scaleform/kernel/sf_arraypaged.h:155
namespace ns_Scaleform_ArrayPagedBase_ClearAndRelease_uchar {
// The heap the engine allocates from.  src: reasoned name (the global heap the
// allocation helpers in this build share); its Free entry sits at vtable 0x60.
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
};

extern IMemoryHeap* Scaleform_Memory_pGlobalHeap;

struct HeapPointerBlock {
    void* link00;
    void* link08;
    size_t count;
    void* link18;
    void** items;
};

void Scaleform_ArrayPagedBase_ClearAndRelease_uchar(HeapPointerBlock* self)
{
    if (self->count != 0) {
        void** item = self->items + self->count - 1;
        for (; self->count != 0; --item) {
            --self->count;
            Scaleform_Memory_pGlobalHeap->Free(*item);
        }
        --self->count;
        Scaleform_Memory_pGlobalHeap->Free(self->items);
    }
    self->link18 = 0;
    self->count = 0;
    self->link08 = 0;
    self->items = 0;
}
}   // namespace ns_Scaleform_ArrayPagedBase_ClearAndRelease_uchar

// @f4 0x142309950  Scaleform/render/render_shapedatapacked.h:410
namespace ns_Scaleform_Render_ShapeDataPacked_ClosePath {
struct ScrollTarget {
    void* view;
    float scale;
};

void Scaleform_Render_PathDataEncoder_WriteHLine_ArrayLH_POD(ScrollTarget* target, int32_t dx);
void Scaleform_Render_PathDataEncoder_WriteVLine_ArrayLH_POD(ScrollTarget* target, int32_t dy);
void Scaleform_Render_PathDataEncoder_WriteLine_ArrayLH_POD(ScrollTarget* target, int32_t dx, int32_t dy);

struct ShapePosInfo {
    uint32_t unk00;
    int32_t x;
    int32_t y;
    int32_t currentX;
    int32_t currentY;
};

struct ScrollView {
    void Scaleform_Render_ShapeDataPacked_ClosePath(ShapePosInfo* state);

    uint8_t unk00[0x10];
    void* view;
    uint8_t unk18[0x14];
    float scale;
};

// Scrolls by the difference between the wanted and current positions.
void ScrollView::Scaleform_Render_ShapeDataPacked_ClosePath(ShapePosInfo* pos) {
    ScrollTarget encoder;
    encoder.view = view;
    encoder.scale = scale;
    if (pos->currentX == pos->x && pos->currentY == pos->y) {
        return;
    }
    int32_t dx = pos->x - pos->currentX;
    int32_t dy = pos->y - pos->currentY;
    if (dy == 0) {
        Scaleform_Render_PathDataEncoder_WriteHLine_ArrayLH_POD(&encoder, dx);
    } else if (dx == 0) {
        Scaleform_Render_PathDataEncoder_WriteVLine_ArrayLH_POD(&encoder, dy);
    } else {
        Scaleform_Render_PathDataEncoder_WriteLine_ArrayLH_POD(&encoder, dx, dy);
    }
    pos->currentX += dx;
    pos->currentY += dy;
}
}   // namespace ns_Scaleform_Render_ShapeDataPacked_ClosePath

// @f4 0x1423099d0  Scaleform/render/render_shapedatapacked.h:234
void Scaleform_Render_PathDataEncoder_WriteHLine_ArrayLH_POD(uint64_t, uint32_t);
void Scaleform_Render_PathDataEncoder_WriteVLine_ArrayLH_POD(uint64_t, uint32_t);
void Scaleform_Render_PathDataEncoder_WriteLine_ArrayLH_POD(uint64_t, uint32_t, uint32_t);

void Scaleform_Render_ShapeDataPackedEncoder_ClosePath(uint64_t self,int64_t pos)

{
  int value1;
  int value2;

  if ((*(int *)(pos + 0xc) != *(int *)(pos + 4)) ||
     (*(int *)(pos + 0x10) != *(int *)(pos + 8))) {
    value2 = *(int *)(pos + 4) - *(int *)(pos + 0xc);
    value1 = *(int *)(pos + 8) - *(int *)(pos + 0x10);
    if (value1 == 0) {
      Scaleform_Render_PathDataEncoder_WriteHLine_ArrayLH_POD((uint64_t)(self),(uint32_t)(value2));
    }
    else if (value2 == 0) {
      Scaleform_Render_PathDataEncoder_WriteVLine_ArrayLH_POD((uint64_t)(self),(uint32_t)(value1));
    }
    else {
      Scaleform_Render_PathDataEncoder_WriteLine_ArrayLH_POD((uint64_t)(self),(uint32_t)(value2),(uint32_t)(value1));
    }
    *(int *)(pos + 0xc) = *(int *)(pos + 0xc) + value2;
    *(int *)(pos + 0x10) = *(int *)(pos + 0x10) + value1;
  }
  return;
}

// @f4 0x142309aa0  Scaleform/kernel/sf_allocator.h:326
namespace ns_Scaleform_ConstructorMov_Construct_ShapeDataBase {
void Scaleform_RefCountImpl_AddRef(void* value);

struct ReferenceHolder
{
    void* unknown000;
};

void Scaleform_ConstructorMov_Construct_ShapeDataBase(ReferenceHolder* p, ReferenceHolder* source)
{
    if (p == NULL)
        return;
    void* value = source->unknown000;
    if (value != NULL)
        Scaleform_RefCountImpl_AddRef(value);
    p->unknown000 = source->unknown000;
}
}   // namespace ns_Scaleform_ConstructorMov_Construct_ShapeDataBase

// @f4 0x142309ca0  Scaleform/gfx/GFx_FontResource.cpp:1788
namespace ns_Scaleform_GFx_FontResource_CreateFontResourceKey {
// src: Scaleform's memory heap interface (Alloc is virtual 0x50)
class MemoryHeap
{
public:
    virtual void  Unk00();
    virtual void  Unk01();
    virtual void  Unk02();
    virtual void  Unk03();
    virtual void  Unk04();
    virtual void  Unk05();
    virtual void  Unk06();
    virtual void  Unk07();
    virtual void  Unk08();
    virtual void  Unk09();
    virtual void* Alloc(uint64_t size, uint64_t flags); // 0x50
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap; // the global heap
extern uint8_t             GFxSystemFontResourceKeyInterface_Instance[];

struct Scaleform_GFx_FontResource_CreateFontResourceKey_Object;
Scaleform_GFx_FontResource_CreateFontResourceKey_Object* Scaleform_GFx_GFxSystemFontResourceKey_ctor(void* memory, void* a, int32_t b, void* c); // constructor
void                  Scaleform_RefCountImpl_Release(Scaleform_GFx_FontResource_CreateFontResourceKey_Object* object);              // releases a reference

// Reasoned: builds a value holding a newly created object (the value keeps its own reference).
struct Scaleform_GFx_FontResource_CreateFontResourceKey_Value
{
    void                 Scaleform_GFx_ResourceKey_ctor_KeyInterface(void* type, Scaleform_GFx_FontResource_CreateFontResourceKey_Object* object);
    Scaleform_GFx_FontResource_CreateFontResourceKey_Value* Scaleform_GFx_FontResource_CreateFontResourceKey(void* a, int32_t b, void* c);
};

Scaleform_GFx_FontResource_CreateFontResourceKey_Value* Scaleform_GFx_FontResource_CreateFontResourceKey_Value::Scaleform_GFx_FontResource_CreateFontResourceKey(void* pname, int32_t fontFlags, void* pfontProvider)
{
    void* memory = Scaleform_Memory_pGlobalHeap->Alloc(0x28, 0);
    Scaleform_GFx_FontResource_CreateFontResourceKey_Object* object = memory ? Scaleform_GFx_GFxSystemFontResourceKey_ctor(memory, pname, fontFlags, pfontProvider) : NULL;
    Scaleform_GFx_ResourceKey_ctor_KeyInterface(GFxSystemFontResourceKeyInterface_Instance, object);
    if (object)
        Scaleform_RefCountImpl_Release(object);
    return this;
}
}   // namespace ns_Scaleform_GFx_FontResource_CreateFontResourceKey

// @f4 0x142309da0  Scaleform/kernel/sf_allocator.h:365
struct Item;

void Scaleform_RefCountImpl_Release(Item* item) throw();

void Scaleform_ConstructorMov_DestructArray_ShapeDataBase(Item** items, size_t count)
{
    Item** p = items - 1;
    p += count;
    for (size_t i = count; i != 0; --i)
    {
        Item* item = *p;
        if (item)
            Scaleform_RefCountImpl_Release(item);
        --p;
    }
}

// @f4 0x142309ec0  Scaleform/render/render_shapedatapacked.h:416
namespace ns_Scaleform_Render_ShapeDataPacked_EndPath_ArrayLH_POD {
namespace Scaleform {

struct ArrayDefaultPolicy
{
    uint64_t Capacity;
    uint64_t GetCapacity() const { return Capacity; }
};

template <class T, int SID> struct AllocatorLH_POD {};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    T* Data;                // 0x00
    uint64_t Size;          // 0x08
    SizePolicy Policy;      // 0x10

    void Reserve(const void* pheapAddr, uint64_t newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, uint64_t newSize)
    {
        uint64_t oldSize = Size;
        if (newSize < oldSize)
        {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    void PushBack(const T& val)
    {
        uint64_t newSize = Size + 1;
        ResizeNoConstruct(this, newSize);
        Data[newSize - 1] = val;
    }
};

template <class T, int SID, class SizePolicy>
struct ArrayLH_POD
{
    ArrayDataBase<T, AllocatorLH_POD<T, SID>, SizePolicy> Data;
    void PushBack(const T& val) { Data.PushBack(val); }
};

namespace Render {

class ShapeDataInterface
{
public:
    virtual ~ShapeDataInterface();
    long RefCount;      // 0x08
};

template <class ContainerType>
class ShapeDataPacked : public ShapeDataInterface
{
public:
    void EndPath();
    ContainerType* pContainer;      // 0x10
};

// src: PC_PDB_2019 0x142309ec0
template <>
void ShapeDataPacked<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >::EndPath()
{
    pContainer->PushBack(0xf);
}

}
}
}   // namespace ns_Scaleform_Render_ShapeDataPacked_EndPath_ArrayLH_POD

// @f4 0x142309f20  Scaleform/render/render_shapedatapacked.h:249
namespace ns_Scaleform_Render_ShapeDataPackedEncoder_EndPath {
// Reallocates the byte array to the requested capacity.  src: reasoned name
extern "C" void Scaleform_ArrayDataBase_Reserve_uchar_AllocatorLH_POD(void* array, void* dummy, uint64_t capacity);

// A growable byte array: heap block, element count and capacity.  src: reasoned name
struct ByteArray {
    uint8_t* data;      // +0x00
    uint64_t size;      // +0x08
    uint64_t capacity;  // +0x10

    // Makes room for newSize elements, compacting or growing the heap block.
    __forceinline void Resize(uint64_t newSize)
    {
        if (newSize < size) {
            if (newSize < (capacity >> 1))
                Scaleform_ArrayDataBase_Reserve_uchar_AllocatorLH_POD(this, this, newSize);
        } else if (newSize > capacity) {
            Scaleform_ArrayDataBase_Reserve_uchar_AllocatorLH_POD(this, this, newSize + (newSize >> 2));
        }
        size = newSize;
    }

    // Appends one byte.
    void PushBack(uint8_t value)
    {
        Resize(size + 1);
        data[size - 1] = value;
    }
};

// Appends one 0x0f byte to the array reached through the holder.
void Scaleform_Render_ShapeDataPackedEncoder_EndPath(ByteArray** holder)
{
    (*holder)->PushBack(0xf);
}
}   // namespace ns_Scaleform_Render_ShapeDataPackedEncoder_EndPath

// @f4 0x142309f80  Scaleform/render/render_shapedatapacked.h:422
namespace ns_Scaleform_Render_ShapeDataPacked_EndShape_ArrayLH_POD {
struct ArrayData
{
    uint8_t* volatile m0; // +0x0
    uint64_t m8; // +0x8
    uint64_t m10; // +0x10
};

extern "C" void Scaleform_ArrayDataBase_Reserve_uchar_AllocatorLH_POD(ArrayData*, ArrayData*, uint64_t);

void Scaleform_Render_ShapeDataPacked_EndShape(void* shape)
{
    uint64_t oldSize;

    ArrayData* __restrict data;

    data = *(ArrayData**)(((uint8_t*)shape) + 0x10);
    oldSize = data->m8;
    uint64_t newSize = oldSize + 1;
    if (newSize < oldSize) {
        if (newSize < (data->m10 >> 1))
            Scaleform_ArrayDataBase_Reserve_uchar_AllocatorLH_POD(data, data, newSize);
    } else {
        if (newSize > data->m10)
            Scaleform_ArrayDataBase_Reserve_uchar_AllocatorLH_POD(data, data, newSize + (newSize >> 2));
    }
    data->m8 = newSize;
    *(data->m0 + newSize - 1) = 0;
}
}   // namespace ns_Scaleform_Render_ShapeDataPacked_EndShape_ArrayLH_POD

// @f4 0x142309fe0  Scaleform/render/render_shapedatapacked.h:255
namespace ns_Scaleform_Render_ShapeDataPackedEncoder_EndShape_ArrayLH_POD {
namespace Scaleform {

struct ArrayDefaultPolicy
{
    uint64_t Capacity;
    uint64_t GetCapacity() const { return Capacity; }
};

template <class T, int SID> struct AllocatorLH_POD {};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    T* Data;                // 0x00
    uint64_t Size;          // 0x08
    SizePolicy Policy;      // 0x10

    void Reserve(const void* pheapAddr, uint64_t newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, uint64_t newSize)
    {
        uint64_t oldSize = Size;
        if (newSize < oldSize)
        {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    void PushBack(const T& val)
    {
        ResizeNoConstruct(this, Size + 1);
        Data[Size - 1] = val;
    }
};

template <class T, int SID, class SizePolicy>
struct ArrayLH_POD
{
    ArrayDataBase<T, AllocatorLH_POD<T, SID>, SizePolicy> Data;
    void PushBack(const T& val) { Data.PushBack(val); }
};

namespace Render {

template <class ContainerType>
class PathDataEncoder
{
public:
    void WriteChar(char v) { pData->PushBack((unsigned char)v); }
    ContainerType* pData;
};

template <class ContainerType>
class ShapeDataPackedEncoder
{
public:
    void EndShape();
    PathDataEncoder<ContainerType> Encoder;
    float Multiplier;
};

// src: PC_PDB_2019 0x142309fe0
template <>
void ShapeDataPackedEncoder<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >::EndShape()
{
    Encoder.WriteChar(0);
}

}
}
}   // namespace ns_Scaleform_Render_ShapeDataPackedEncoder_EndShape_ArrayLH_POD

// @f4 0x14230a060  Scaleform/kernel/sf_hash.h:1321
namespace ns_Scaleform_Hash_Get_ushort {
// src: PC_PDB_2019 0x14230a060
// Scaleform Hash<UInt16, UInt16>::Get (const): looks the code up (identity hash); when found, optionally copies its
// mapped value out and returns true, otherwise returns false.

namespace Scaleform
{
template <class C>
class IdentityHash
{
public:
    unsigned __int64 operator()(const C& data) const { return (unsigned __int64)data; }
};

template <class T, int SID>
struct AllocatorLH
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };

    struct NodeAltHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return (unsigned __int64)HashF()(data);
        }
    };

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    __int64 NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    template <class K>
    const C* GetAlt(const K& key) const
    {
        const TableType* ptable = pTable;
        if (!ptable)
            return 0;
        __int64 index = findIndexCore(key, AltHashF()(key) & ptable->SizeMask);
        if (index >= 0)
            return &reinterpret_cast<const Entry*>(ptable + 1)[index].Value;
        return 0;
    }

private:
    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const;

    TableType* pTable;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};

template <class C, class U, class HashF, class Allocator, class HashNode, class Entry, class Container>
class Hash
{
public:
    bool Get(const C& key, U* pvalue) const;

    Container mHash;
};

typedef HashNode<unsigned short, unsigned short, IdentityHash<unsigned short> > CodeNode;
typedef HashsetNodeEntry<CodeNode, CodeNode::NodeHashF> CodeEntry;
typedef AllocatorLH<unsigned short, 261> CodeAllocator;
typedef HashSet<CodeNode, CodeNode::NodeHashF, CodeNode::NodeAltHashF, CodeAllocator, CodeEntry> CodeSet;

template <>
bool Hash<unsigned short, unsigned short, IdentityHash<unsigned short>, CodeAllocator, CodeNode, CodeEntry, CodeSet>::Get(
    const unsigned short& key, unsigned short* pvalue) const
{
    const CodeNode* p = mHash.GetAlt(key);
    if (p)
    {
        if (pvalue)
            *pvalue = p->Second;
        return true;
    }
    return false;
}
}
}   // namespace ns_Scaleform_Hash_Get_ushort

// @f4 0x14230a0c0  Scaleform/kernel/sf_hash.h:1321
namespace ns_Scaleform_Hash_Get_FontData {
struct Arg2;
struct Object;
struct Type2_0;

struct Arg2
{
	unsigned int u0;
};

struct Object
{
	Type2_0* p0;
};

struct Type2_0
{
	char pad00[0x4];
	unsigned int u4;
};

unsigned __int64 Scaleform_HashSetBase_findIndexAlt_FontData();

unsigned char Scaleform_Hash_Get_FontData(Object* apThis, void*, Arg2* pvalue)
{
	unsigned __int64 fontData = Scaleform_HashSetBase_findIndexAlt_FontData();
	Type2_0* v2;
	v2 = (Type2_0*)fontData;
	if ((__int64)fontData >= 0)
	{
	Type2_0* v0 = (Type2_0*)&apThis->p0[(fontData * 3) + 4];
	if (v0)
	{
	if (pvalue)
	{
	unsigned int v1 = v0->u4;
	pvalue->u0 = v1;
	}
	return 1;
	}
	v2 = apThis->p0;
	}
	return 0;
}
}   // namespace ns_Scaleform_Hash_Get_FontData

// @f4 0x14230a1c0  Scaleform/gfx/GFx_FontResource.cpp:693
namespace ns_Scaleform_GFx_FontData_GetAdvance {
// src: Scaleform GFx 4.3.28, GFx/GFx_FontResource.cpp, FontData::GetAdvance
namespace Scaleform
{
typedef unsigned __int64 UPInt;

template <class T>
class ArrayStub
{
public:
    T* pData;
    UPInt Size;
    UPInt GetSize() const { return Size; }
    const T& operator[](UPInt i) const { return pData[i]; }
};

namespace Render
{
class Font
{
public:
    virtual ~Font();
    virtual void unk01() const;
    virtual void unk02() const;
    virtual void unk03() const;
    virtual void unk04() const;
    virtual void unk05() const;
    virtual void unk06() const;
    virtual void unk07() const;
    virtual void unk08() const;
    virtual void unk09() const;
    virtual void unk10() const;
    virtual void unk11() const;
    virtual void unk12() const;
    virtual void unk13() const;
    virtual void unk14() const;
    virtual void unk15() const;
    virtual void unk16() const;
    virtual void unk17() const;
    virtual void unk18() const;
    virtual void unk19() const;
    virtual void unk20() const;
    virtual float GetNominalGlyphWidth() const;
    unsigned char FontBase[48];
};
}

namespace GFx
{
class FontData : public Render::Font
{
public:
    struct AdvanceEntry
    {
        float Advance;
        short Left;
        short Pad;
        int Pad2;
    };

    float GetAdvance(unsigned glyphIndex) const;

    char* Name;
    void* pTGData;
    ArrayStub<void*> Glyphs;
    UPInt GlyphsCap;
    void* CodeTable;
    ArrayStub<AdvanceEntry> AdvanceTable;
};

extern bool Logged;

float FontData::GetAdvance(unsigned glyphIndex) const
{
    const FontData* __restrict self = this;

    if ((glyphIndex & 0xFFFF) == 0xFFFF)
        return self->GetNominalGlyphWidth();

    if (self->AdvanceTable.GetSize() == 0)
    {
        if (Logged == false)
        {
            Logged = true;
        }
        return self->GetNominalGlyphWidth();
    }

    if (glyphIndex < self->AdvanceTable.GetSize())
    {
        return self->AdvanceTable[glyphIndex].Advance;
    }
    return 0;
}
}
} // Scaleform
}   // namespace ns_Scaleform_GFx_FontData_GetAdvance

// @f4 0x14230a220  Scaleform/gfx/GFx_FontResource.h:469
namespace ns_Scaleform_GFx_FontDataBound_GetAdvance {
// Scaleform_GFx_FontDataBound_GetAdvance: calls virtual function 3 of the object held at +0x38.
// src: reasoned (name unknown)
class Font {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();  // 18
};

struct FontDataBound {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t hRef_pManager;  // 28
    uint64_t hRef_pFontHandle;  // 30
    Font* inner;  // 38

    void Scaleform_GFx_FontDataBound_GetAdvance();
};

void FontDataBound::Scaleform_GFx_FontDataBound_GetAdvance()
{
    inner->Unk03();
}
}   // namespace ns_Scaleform_GFx_FontDataBound_GetAdvance

// @f4 0x14230a230  Scaleform/gfx/GFx_FontResource.cpp:1513
namespace ns_Scaleform_GFx_FontDataCompactedGfx_GetAdvance {
namespace Scaleform {

typedef unsigned char UInt8;
typedef short SInt16;
typedef unsigned int UInt32;

namespace Render {

// The font interface of the renderer.  src: RTTI
class Font {
public:
    virtual ~Font();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual float GetNominalGlyphWidth() const;
    virtual float GetAdvance(unsigned glyphIndex) const = 0;

    char FontPad[48];
};

}  // namespace Render

// A plain byte array.
template <class T, int SID>
class ArrayUnsafeLH_POD {
public:
    const T& ValueAt(unsigned i) const { return Data[i]; }

    T* Data;
    size_t Size;
    size_t Policy;
};

namespace GFx {

// A font packed into a byte array.
template <class ContainerType>
class CompactedFont {
public:
    SInt16 ReadSInt16(unsigned pos) const
    {
        return Font->ValueAt(pos) | SInt16(Font->ValueAt(pos + 1) << 8);
    }

    UInt32 GetGlyphAdvance(unsigned glyphIndex) const
    {
        return ReadSInt16(GlyphInfoTable + glyphIndex * 8 + 2);
    }

    UInt32 GetNominalSize() const { return NominalSize; }

    char Pad00[16];
    const ContainerType* Font;
    char Pad18[4];
    UInt32 GlyphInfoTable;
    char Pad20[36];
    UInt32 NominalSize;
    char Pad48[8];
};

// A font whose glyph data is stored compacted.
class FontDataCompactedGfx : public Render::Font {
public:
    virtual float GetAdvance(unsigned glyphIndex) const;

    ArrayUnsafeLH_POD<UInt8, 261> Container;
    CompactedFont<ArrayUnsafeLH_POD<UInt8, 261> > CompactedFontValue;
};

// The advance of a glyph, scaled to 1024 units.  src: PC_PDB_2019 0x14230a230
float FontDataCompactedGfx::GetAdvance(unsigned glyphIndex) const
{
    if ((glyphIndex & 0xFFFF) == 0xFFFF)
        return GetNominalGlyphWidth();
    return float(CompactedFontValue.GetGlyphAdvance(glyphIndex)) * 1024.0f / float(CompactedFontValue.GetNominalSize());
}

}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_FontDataCompactedGfx_GetAdvance

// @f4 0x14230a290  Scaleform/gfx/GFx_FontResource.cpp:1378
namespace ns_Scaleform_GFx_FontDataCompactedSwf_GetAdvance {
namespace Scaleform {
typedef unsigned char UByte;
typedef short SInt16;
typedef unsigned short UInt16;
typedef size_t UPInt;

template <class T, int PageSh>
class ArrayPagedBase {
public:
    enum PageConsts {
        PageShift = PageSh,
        PageSize = 1 << PageShift,
        PageMask = PageSize - 1
    };

    const T& operator[](UPInt i) const { return Pages[i >> PageShift][PageMask & i]; }

    void* pHeap;
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T** Pages;
};

namespace Render {

template <class ContainerType>
class PathDataDecoder {
public:
    int ReadSInt16fixlen(unsigned pos) const
    {
        return SInt16(Data[pos + 1] << 8) | Data[pos];
    }

    const ContainerType& Data;
};

template <class ContainerType>
class CompactedFont {
public:
    unsigned GetNumGlyphs() const { return NumGlyphs; }
    unsigned GetNominalSize() const { return NominalSize; }

    const ContainerType& Data;
    PathDataDecoder<ContainerType> Decoder;
    unsigned NumGlyphs;
    unsigned GlyphInfoTable;
    unsigned KerningTable;
    unsigned NumKerningPairs;
    unsigned NumChars;
    unsigned CharTable;
    unsigned NameOffset;
    unsigned NameLength;
    unsigned Flags;
    unsigned FontOffset;
    unsigned FontLength;
    unsigned NominalSize;
};

class Font {
public:
    virtual ~Font();
    virtual void Unk01() throw();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual float GetNominalGlyphWidth() const;
    virtual float GetAdvance(unsigned glyphIndex) const;

    char unk08[0x60];
};
}

namespace GFx {

class FontDataCompactedSwf : public Render::Font {
public:
    typedef ArrayPagedBase<UByte, 12> ContainerType;
    typedef Render::CompactedFont<ContainerType> CompactedFontType;

    virtual float GetAdvance(unsigned glyphIndex) const;

    CompactedFontType CompactFont;
};
}
}

extern float real_44800000;

float Scaleform::GFx::FontDataCompactedSwf::GetAdvance(unsigned glyphIndex) const
{
    if ((glyphIndex & 0xFFFF) == 0xFFFF || glyphIndex >= (&CompactFont.NumGlyphs)[0]) {
        return GetNominalGlyphWidth();
    }

    unsigned offset;
    auto* __restrict fieldPtr1 = &CompactFont.GlyphInfoTable;
    offset = (fieldPtr1)[0] + glyphIndex * 8 + 2;
    uint32_t high = CompactFont.Decoder.Data[offset];

    float result;
    result = (float)((SInt16)((CompactFont.Decoder.Data[offset + 1]) << 8) | high);
    result *= real_44800000;
    result /= ((float)((&CompactFont.NominalSize)[0]));
    return result;
}
}   // namespace ns_Scaleform_GFx_FontDataCompactedSwf_GetAdvance

// @f4 0x14230a370  Scaleform/gfx/GFx_FontCompactor.h:331
uint32_t Scaleform_GFx_CompactedFont_GetAdvanceInt(int64_t self,int glyphIndex)

{

  uint32_t value1;

  value1 = glyphIndex * 8 + 2 + *(int *)(self + 0x1c);

  return (int)(short)((uint16_t)*(uint8_t *)((uint64_t)(value1 + 1) + **(int64_t **)(self + 0x10)) <<

                     8) | (uint32_t)*(uint8_t *)((uint64_t)value1 + **(int64_t **)(self + 0x10));

}

// @f4 0x14230a3a0  Scaleform/gfx/GFx_FontCompactor.h:262
namespace ns_Scaleform_GFx_CompactedFont_GetAscent {
struct Obj {
    char m_pad[0x48];
    float m_value;
};

float Scaleform_GFx_CompactedFont_GetAscent(Obj* self) { return self->m_value; }
}   // namespace ns_Scaleform_GFx_CompactedFont_GetAscent

// @f4 0x14230a3b0  Scaleform/gfx/GFx_FontCompactor.h:142
namespace ns_Scaleform_GFx_GlyphPathIterator_GetBounds_ArrayPagedLH_POD {
// src: reasoned name. Converts four signed 16-bit fields to floats and returns the output.
struct Src
{
    uint8_t pad[0xc]; // 0x00
    int16_t a;   // 0x0c
    int16_t b;   // 0x0e
    int16_t c;   // 0x10
    int16_t d;   // 0x12
};
struct F4 { float w, x, y, z; };
float* Scaleform_GFx_GlyphPathIterator_GetBounds_ArrayPagedLH_POD(Src* src, float* r)
{
    F4 f;
    f.w = (float)src->a;
    f.x = (float)src->b;
    f.y = (float)src->c;
    f.z = (float)src->d;
    r[0] = f.w;
    r[1] = f.x;
    r[2] = f.y;
    r[3] = f.z;
    return r;
}
}   // namespace ns_Scaleform_GFx_GlyphPathIterator_GetBounds_ArrayPagedLH_POD

// @f4 0x14230a400  Scaleform/gfx/GFx_FontCompactor.h:142
namespace ns_Scaleform_GFx_GlyphPathIterator_GetBounds_ArrayUnsafeLH_POD {
// src: reasoned name. Converts four signed 16-bit fields to floats and returns the output.
struct Src
{
    uint8_t pad[0xc]; // 0x00
    int16_t a;   // 0x0c
    int16_t b;   // 0x0e
    int16_t c;   // 0x10
    int16_t d;   // 0x12
};
struct F4 { float w, x, y, z; };
float* Scaleform_GFx_GlyphPathIterator_GetBounds_ArrayUnsafeLH_POD(Src* src, float* r)
{
    F4 f;
    f.w = (float)src->a;
    f.x = (float)src->b;
    f.y = (float)src->c;
    f.z = (float)src->d;
    r[0] = f.w;
    r[1] = f.x;
    r[2] = f.y;
    r[3] = f.z;
    return r;
}
}   // namespace ns_Scaleform_GFx_GlyphPathIterator_GetBounds_ArrayUnsafeLH_POD

// @f4 0x14230a450  Scaleform/kernel/sf_hash.h:1240
namespace ns_Scaleform_HashsetCachedNodeEntry_GetCachedHash_FontData {
// Scaleform_HashsetCachedNodeEntry_GetCachedHash_FontData: returns the pointer field at offset 0x8.
// src: reasoned name from the field access shape.
struct Unk {
    void* f00;
    void* value08;
};

void* Scaleform_HashsetCachedNodeEntry_GetCachedHash_FontData(Unk* self) {
    return self->value08;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_GetCachedHash_FontData

// @f4 0x14230a460  Scaleform/kernel/sf_hash.h:1240
// Stand-in for the owning class; only the field this getter reads is known.
class Unk14230A460 {
public:
    void* unk00;
    void* unk08;

    void* Scaleform_HashsetCachedNodeEntry_GetCachedHash_ResourcePtr();
};

// Returns the pointer held at offset 8 of the object.
void* Unk14230A460::Scaleform_HashsetCachedNodeEntry_GetCachedHash_ResourcePtr()
{
    return unk08;
}

// @f4 0x14230a470  Scaleform/kernel/sf_hash.h:1205
namespace ns_Scaleform_HashsetNodeEntry_GetCachedHash_ushort {
// Object whose 16-bit field at +8 is read through a mask.
struct MaskedFlagsHolder {
    uint64_t unk00;
    uint16_t unk08;
};

static_assert(offsetof(MaskedFlagsHolder, unk08) == 8, "field offset");

// Returns the 16-bit field at +8, zero-extended and masked by the given bits.
uint64_t Scaleform_HashsetNodeEntry_GetCachedHash_ushort(MaskedFlagsHolder* obj, uint64_t maskValue) {
    return obj->unk08 & maskValue;
}
}   // namespace ns_Scaleform_HashsetNodeEntry_GetCachedHash_ushort

// @f4 0x14230a480  Scaleform/kernel/sf_array.h:100
namespace ns_Scaleform_ArrayDataBase_GetCapacity_int {
// Scaleform_ArrayDataBase_GetCapacity_int: 5-byte leaf getter at offset 0x10 (src: reasoned from mov rax,[rcx+0x10]; ret).
struct GetterSelf {
    long long unk00, unk08;
    long long value;
};

long long Scaleform_ArrayDataBase_GetCapacity_int(GetterSelf* self)
{
    return self->value;
}
}   // namespace ns_Scaleform_ArrayDataBase_GetCapacity_int

// @f4 0x14230a490  Scaleform/kernel/sf_array.h:100
namespace ns_Scaleform_ArrayDataBase_GetCapacity_FontData {
// Scaleform_ArrayDataBase_GetCapacity_FontData: returns the pointer field at offset 0x10.
// src: reasoned name from the field access shape.
struct Unk {
    void* f00;
    void* f08;
    void* value10;
};

void* Scaleform_ArrayDataBase_GetCapacity_FontData(Unk* self) {
    return self->value10;
}
}   // namespace ns_Scaleform_ArrayDataBase_GetCapacity_FontData

// @f4 0x14230a4a0  Scaleform/kernel/sf_array.h:100
namespace ns_Scaleform_ArrayDataBase_GetCapacity_Range {
// Scaleform_ArrayDataBase_GetCapacity_Range: returns the pointer field at offset 0x10.
// src: reasoned name from the field access shape.
struct Unk {
    void* f00;
    void* f08;
    void* value10;
};

void* Scaleform_ArrayDataBase_GetCapacity_Range(Unk* self) {
    return self->value10;
}
}   // namespace ns_Scaleform_ArrayDataBase_GetCapacity_Range

// @f4 0x14230a4b0  Scaleform/kernel/sf_array.h:100
namespace ns_Scaleform_ArrayDataBase_GetCapacity_ShapeDataBase {
// Scaleform_ArrayDataBase_GetCapacity_ShapeDataBase: returns the pointer field at offset 0x10.
// src: reasoned name from the field access shape.
struct Unk {
    void* f00;
    void* f08;
    void* value10;
};

void* Scaleform_ArrayDataBase_GetCapacity_ShapeDataBase(Unk* self) {
    return self->value10;
}
}   // namespace ns_Scaleform_ArrayDataBase_GetCapacity_ShapeDataBase

// @f4 0x14230a4c0  Scaleform/render/Render_Font.h:288
extern unsigned char str_empty[];
void Scaleform_String_ctor_char_SF_String_2(void*, void*);

void* Scaleform_Render_Font_GetCharRanges(void* apArg1, void* apArg2)
{
    Scaleform_String_ctor_char_SF_String_2(apArg2, str_empty);
    return apArg2;
}

// @f4 0x14230a700  Scaleform/gfx/GFx_FontResource.h:547
namespace ns_Scaleform_GFx_FontDataBound_GetCharRanges {
struct Object;
class Font;

struct Object
{
	char pad00[0x38];
	Font* p38;
};

class Font
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
};

unsigned __int64 Scaleform_GFx_FontDataBound_GetCharRanges(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->p38->V20();
	return auiArg1;
}
}   // namespace ns_Scaleform_GFx_FontDataBound_GetCharRanges

// @f4 0x14230a720  Scaleform/gfx/GFx_FontResource.cpp:1557
void Scaleform_GFx_GetCharRanges_Scaleform_GFx_FontDataCompactedGfx(void*, void*);

void* Scaleform_GFx_FontDataCompactedGfx_GetCharRanges(void* apArg1, void* apArg2)
{
    Scaleform_GFx_GetCharRanges_Scaleform_GFx_FontDataCompactedGfx(apArg2, apArg1);
    return apArg2;
}

// @f4 0x14230a740  Scaleform/gfx/GFx_FontResource.cpp:1424
void Scaleform_GFx_GetCharRanges_Scaleform_GFx_FontDataCompactedSwf(void*, void*);

void* Scaleform_GFx_FontDataCompactedSwf_GetCharRanges(void* apArg1, void* apArg2)
{
    Scaleform_GFx_GetCharRanges_Scaleform_GFx_FontDataCompactedSwf(apArg2, apArg1);
    return apArg2;
}

// @f4 0x14230a760  Scaleform/render/Render_Font.h:279
// Always returns -1.
int32_t Scaleform_Render_Font_GetCharValue()
{
    return -1;
}

// @f4 0x14230a770  Scaleform/gfx/GFx_FontResource.cpp:674
namespace ns_Scaleform_GFx_FontData_GetCharValue {
// src: PC_PDB_2019 0x14230a770
// Scaleform::GFx::FontData::GetCharValue
namespace Scaleform { namespace GFx {
struct CodeTableNode { unsigned short First; unsigned short Second; };
struct CodeTableEntry { long long NextInChain; CodeTableNode Value; char pad[4]; };
struct CodeTableData { unsigned __int64 EntryCount; unsigned __int64 SizeMask; CodeTableEntry Entries[1]; };
struct CodeTable;
struct ConstIterator {
    const CodeTable* pHash; long long Index;
    inline ConstIterator(const CodeTable* h, long long i) : pHash(h), Index(i) {}

    inline bool IsEnd() const;
    inline const CodeTableNode& operator*() const;
    inline const CodeTableNode* operator->() const;
    inline void operator++();
};
struct CodeTable {
    CodeTableData* pTable;
    inline ConstIterator Begin() const {
        if (!pTable) return ConstIterator(0, 0);
        unsigned __int64 index = 0;
        while (index <= pTable->SizeMask && pTable->Entries[index].NextInChain == -2) ++index;
        return ConstIterator(this, index);
    }
};
inline bool ConstIterator::IsEnd() const { return !pHash || !pHash->pTable || Index > (long long)pHash->pTable->SizeMask; }
inline const CodeTableNode& ConstIterator::operator*() const { return pHash->pTable->Entries[Index].Value; }
inline const CodeTableNode* ConstIterator::operator->() const { return &pHash->pTable->Entries[Index].Value; }
inline void ConstIterator::operator++() {
    if (Index <= (long long)pHash->pTable->SizeMask) {
        ++Index;
        while ((unsigned long long)Index <= pHash->pTable->SizeMask && pHash->pTable->Entries[Index].NextInChain == -2) ++Index;
    }
}
class FontData {
public:
    virtual ~FontData();
    char pad[0x58];
    CodeTable mCodeTable;
    virtual int GetCharValue(unsigned int glyphIndex) const;
};
int FontData::GetCharValue(unsigned int glyphIndex) const {
    ConstIterator tmp = mCodeTable.Begin();
    ConstIterator iter = tmp;
    while (!iter.IsEnd()) {
        if (iter->Second == glyphIndex) return iter->First;
        ++iter;
    }
    return -1;
}
} } // namespaces
}   // namespace ns_Scaleform_GFx_FontData_GetCharValue

// @f4 0x14230a830  Scaleform/gfx/GFx_FontResource.h:536
namespace ns_Scaleform_GFx_FontDataBound_GetCharValue {
struct Font {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void target();
};
struct FontDataBound {
    char m_pad[0x38];
    Font* pFont;
};

void Scaleform_GFx_FontDataBound_GetCharValue(FontDataBound* self) { self->pFont->target(); }
}   // namespace ns_Scaleform_GFx_FontDataBound_GetCharValue

// @f4 0x14230a840  Scaleform/gfx/GFx_FontResource.cpp:1500
namespace ns_Scaleform_GFx_FontDataCompactedGfx_GetCharValue {
struct FontDataCompactedGfx
{
    uint8_t unknown000[0x60];
    uint8_t** CompactedFontValue_Decoder;
    uint32_t CompactedFontValue_NumGlyphs;
    uint32_t CompactedFontValue_GlyphInfoTablePos;
};

uint32_t Scaleform_GFx_FontDataCompactedGfx_GetCharValue(FontDataCompactedGfx* object, uint32_t glyphIndex)
{
    if (glyphIndex < object->CompactedFontValue_NumGlyphs)
    {
        uint32_t offset = object->CompactedFontValue_GlyphInfoTablePos + glyphIndex * 8;
        uint8_t* base = *object->CompactedFontValue_Decoder;
        uint32_t high = base[offset + 1];
        uint32_t low = base[offset];
        return (high << 8) | low;
    }
    return -1;
}
}   // namespace ns_Scaleform_GFx_FontDataCompactedGfx_GetCharValue

// @f4 0x14230a870  Scaleform/gfx/GFx_FontResource.cpp:1365
namespace ns_Scaleform_GFx_FontDataCompactedSwf_GetCharValue {
// src: PC_PDB_2019 0x14230a870

namespace Scaleform
{
    template <class T, int S, int P, int M>
    class ArrayPagedLH_POD
    {
    public:
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        T** Pages;

        const T& operator[](size_t i) const
        {
            return Pages[i >> S][i & ((1 << S) - 1)];
        }
    };

    namespace Render
    {
        class Font
        {
        public:
            virtual ~Font() {}
            uint64_t unk08;
            uint64_t unk10;
            uint64_t unk18;
            uint64_t unk20;
            uint64_t unk28;
            uint64_t unk30;
        };
    }

    namespace GFx
    {
        template <class ContainerType>
        class CompactedFont
        {
        public:
            uint64_t unk00;
            uint64_t unk08;
            const ContainerType* pContainer;
            uint32_t NumGlyphs;
            uint32_t GlyphInfoTablePos;

            unsigned int ReadUInt16(unsigned int pos) const
            {
                unsigned int lo = (*pContainer)[pos];
                unsigned int hi = (*pContainer)[pos + 1];
                return (hi << 8) | lo;
            }

            int GetGlyphCode(unsigned int glyphIndex) const
            {
                if (glyphIndex < NumGlyphs)
                {
                    return (int)ReadUInt16(GlyphInfoTablePos + glyphIndex * 8);
                }
                return -1;
            }
        };

        class FontDataCompactedSwf : public Render::Font
        {
        public:
            ArrayPagedLH_POD<unsigned char, 12, 256, 261> Container;
            CompactedFont<ArrayPagedLH_POD<unsigned char, 12, 256, 261> > CompactedFontValue;

            virtual int GetCharValue(unsigned int glyphIndex) const;
        };

        int FontDataCompactedSwf::GetCharValue(unsigned int glyphIndex) const
        {
            return CompactedFontValue.GetGlyphCode(glyphIndex);
        }
    }
}
}   // namespace ns_Scaleform_GFx_FontDataCompactedSwf_GetCharValue

// @f4 0x14230a8c0  Scaleform/render/Render_Font.h:310
namespace ns_Scaleform_Render_Font_GetCodePage {
struct Font
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int GetCodePage() const;
};
unsigned int Font::GetCodePage() const
{
    return unk1c & 0x300u;
}
}   // namespace ns_Scaleform_Render_Font_GetCodePage

// @f4 0x14230a8d0  Scaleform/gfx/GFx_FontResource.h:434
namespace ns_Scaleform_GFx_FontDataCompactedGfx_GetCompactedFont {
// Scaleform_GFx_FontDataCompactedGfx_GetCompactedFont: returns the address of the sub-object at offset 0x50.
// src: reasoned name from the field access shape.
struct FontDataCompactedGfx {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* hRef_pManager;
    void* hRef_pFontHandle;
    void* Container_Data;
    void* Container_Size;
    void* Container_Capacity;
    char  value50;
    void* GetCompactedFont();
};

void* FontDataCompactedGfx::GetCompactedFont() {
    return &value50;
}
}   // namespace ns_Scaleform_GFx_FontDataCompactedGfx_GetCompactedFont

// @f4 0x14230a8e0  Scaleform/gfx/GFx_FontResource.h:378
namespace ns_Scaleform_GFx_FontDataCompactedSwf_GetCompactedFont {
// Scaleform_GFx_FontDataCompactedSwf_GetCompactedFont: returns the address of the sub-object at offset 0x60.
// src: reasoned name from the field access shape.
struct FontDataCompactedSwf {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* hRef_pManager;
    void* hRef_pFontHandle;
    void* f38;
    void* Container_Size;
    void* Container_NumPages;
    void* Container_MaxPages;
    void* Container_Pages;
    char  value60;
    void* GetCompactedFont();
};

void* FontDataCompactedSwf::GetCompactedFont() {
    return &value60;
}
}   // namespace ns_Scaleform_GFx_FontDataCompactedSwf_GetCompactedFont

// @f4 0x14230a8f0  Scaleform/gfx/GFx_FontResource.h:433
namespace ns_Scaleform_GFx_FontDataCompactedGfx_GetContainer {
// Scaleform_GFx_FontDataCompactedGfx_GetContainer: returns the address of the sub-object at offset 0x38.
// src: reasoned name from the field access shape.
struct FontDataCompactedGfx {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* hRef_pManager;
    void* hRef_pFontHandle;
    char  value38;
    void* GetContainer();
};

void* FontDataCompactedGfx::GetContainer() {
    return &value38;
}
}   // namespace ns_Scaleform_GFx_FontDataCompactedGfx_GetContainer

// @f4 0x14230a900  Scaleform/gfx/GFx_FontResource.h:377
namespace ns_Scaleform_GFx_FontDataCompactedSwf_GetContainer {
// Scaleform_GFx_FontDataCompactedSwf_GetContainer: returns the address of the sub-object at offset 0x38.
// src: reasoned name from the field access shape.
struct FontDataCompactedSwf {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* hRef_pManager;
    void* hRef_pFontHandle;
    char  value38;
    void* GetContainer();
};

void* FontDataCompactedSwf::GetContainer() {
    return &value38;
}
}   // namespace ns_Scaleform_GFx_FontDataCompactedSwf_GetContainer

// @f4 0x14230a910  Scaleform/gfx/gfx_pathdatastorage.h:215
__int64 Scaleform_GFx_PathDataDecoder_GetData_ArrayPagedLH_POD(const __int64* value)
{
    return *value;
}

// @f4 0x14230a920  Scaleform/gfx/gfx_pathdatastorage.h:215
__int64 Scaleform_GFx_PathDataDecoder_GetData_ArrayUnsafeLH_POD(const __int64* value)
{
    return *value;
}

// @f4 0x14230a930  Scaleform/gfx/GFx_FontCompactor.h:263
namespace ns_Scaleform_GFx_CompactedFont_GetDescent {
struct Obj {
    char m_pad[0x4c];
    float m_value;
};

float Scaleform_GFx_CompactedFont_GetDescent(Obj* self) { return self->m_value; }
}   // namespace ns_Scaleform_GFx_CompactedFont_GetDescent

// @f4 0x14230a940  Scaleform/gfx/GFx_Stream.h:150
namespace ns_Scaleform_GFx_Stream_GetFileName {
// Scaleform_GFx_Stream_GetFileName: returns the address of the sub-object at offset 0x30.
// src: reasoned name from the field access shape.
struct Stream {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    char  value30;
    void* GetFileName();
};

void* Stream::GetFileName() {
    return &value30;
}
}   // namespace ns_Scaleform_GFx_Stream_GetFileName

// @f4 0x14230a950  Scaleform/gfx/GFx_FontCompactor.h:267
namespace ns_Scaleform_GFx_CompactedFont_GetFontFlags {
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
int Scaleform_GFx_CompactedFont_GetFontFlags(const Record* record)
{
    return record->unk40;
}
}   // namespace ns_Scaleform_GFx_CompactedFont_GetFontFlags

// @f4 0x14230ad60  Scaleform/gfx/GFx_FontResource.h:477
namespace ns_Scaleform_GFx_FontDataBound_GetGlyphBounds {
// Scaleform_GFx_FontDataBound_GetGlyphBounds: calls virtual function 7 of the object held at +0x38.
// src: reasoned (name unknown)
class Font {
public:
    virtual void Unk00();
    virtual void GetName();
    virtual void GetGlyphIndex();
    virtual void GetAdvance();
    virtual void GetKerningAdjustment();
    virtual void GetGlyphWidth();
    virtual void GetGlyphHeight();
    virtual void Unk07();  // 38
};

struct FontDataBound {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t hRef_pManager;  // 28
    uint64_t hRef_pFontHandle;  // 30
    Font* inner;  // 38

    void Scaleform_GFx_FontDataBound_GetGlyphBounds();
};

void FontDataBound::Scaleform_GFx_FontDataBound_GetGlyphBounds()
{
    inner->Unk07();
}
}   // namespace ns_Scaleform_GFx_FontDataBound_GetGlyphBounds

// @f4 0x14230ad70  Scaleform/gfx/GFx_FontResource.cpp:1546
void Scaleform_GFx_GetGlyphBounds_Scaleform_GFx_FontDataCompactedGfx();

void Scaleform_GFx_FontDataCompactedGfx_GetGlyphBounds(void)
{
    Scaleform_GFx_GetGlyphBounds_Scaleform_GFx_FontDataCompactedGfx();
    return;
}

// @f4 0x14230ad80  Scaleform/gfx/GFx_FontResource.cpp:1413
void Scaleform_GFx_GetGlyphBounds_Scaleform_GFx_FontDataCompactedSwf();

void Scaleform_GFx_FontDataCompactedSwf_GetGlyphBounds(void)
{
    Scaleform_GFx_GetGlyphBounds_Scaleform_GFx_FontDataCompactedSwf();
    return;
}

// @f4 0x14230ade0  Scaleform/gfx/GFx_FontCompactor.h:299
struct Source
{
    uint8_t unknown000[0x10];
    uint8_t** data;
    uint8_t unknown018[0x4];
    uint32_t offset;
};

uint32_t Scaleform_GFx_CompactedFont_GetGlyphCode(Source* object, uint32_t index)
{
    uint32_t position = object->offset + index * 8;
    uint8_t* bytes = *object->data;
    uint32_t high = bytes[position + 1];
    uint32_t low = bytes[position];
    return (high << 8) | low;
}

// @f4 0x14230af70  Scaleform/gfx/GFx_FontResource.cpp:739
namespace ns_Scaleform_GFx_FontData_GetGlyphHeight {
// src: PC_PDB_2019 0x14230af70
extern "C" const float real_41a00000;

// Base font interface. Its virtual slot 22 supplies the glyph-height fallback
// used when the requested glyph has no advance entry.
struct Font {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual float GetGlyphHeightFallback(unsigned int glyphIndex) const;
    virtual float GetGlyphHeight(unsigned int glyphIndex) const;
};

// One advance record; the glyph height is the final 16-bit field.
struct AdvanceEntry {
    uint16_t advance;
    uint16_t bearingX;
    uint16_t bearingY;
    uint16_t width;
    uint16_t leading;
    uint16_t height;
};

namespace Scaleform { namespace GFx {

// src: PC_PDB_2019 0x14230af70
struct FontData : Font {
    char pad38[0x68 - sizeof(void*)];
    AdvanceEntry* advanceData;   // +0x68
    uint64_t advanceCount;       // +0x70
    uint64_t advanceCapacity;
    char pad80[0x88 - 0x80];

    float GetGlyphHeight(unsigned int glyphIndex) const;
};

// src: PC_PDB_2019 0x14230af70
float FontData::GetGlyphHeight(unsigned int glyphIndex) const
{
    if ((glyphIndex & 0xffff) == 0xffff)
        goto fallback;
    if (advanceCount == 0)
        goto fallback;
    {
        size_t index = glyphIndex;
        if (index < advanceCount)
            return (float)advanceData[index].height / real_41a00000;
    }
    return 0.0f;
fallback:
    return GetGlyphHeightFallback(glyphIndex);
}

} }
}   // namespace ns_Scaleform_GFx_FontData_GetGlyphHeight

// @f4 0x14230afc0  Scaleform/gfx/GFx_FontResource.h:475
namespace ns_Scaleform_GFx_FontDataBound_GetGlyphHeight {
// Scaleform_GFx_FontDataBound_GetGlyphHeight: calls virtual function 6 of the object held at +0x38.
// src: reasoned (name unknown)
class Font {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();  // 30
};

struct FontDataBound {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t hRef_pManager;  // 28
    uint64_t hRef_pFontHandle;  // 30
    Font* inner;  // 38

    void Scaleform_GFx_FontDataBound_GetGlyphHeight();
};

void FontDataBound::Scaleform_GFx_FontDataBound_GetGlyphHeight()
{
    inner->Unk06();
}
}   // namespace ns_Scaleform_GFx_FontDataBound_GetGlyphHeight

// @f4 0x14230afd0  Scaleform/gfx/GFx_FontResource.cpp:1539
namespace ns_Scaleform_GFx_FontDataCompactedGfx_GetGlyphHeight {
// Stand-in for the subobject at offset 0x50 whose lookup routine is called below.
struct ValueLookupBlock {
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
};

// The data block this routine works on.  Its virtual table is laid out with the
// forwarding entry at 0xb0; the counter used as the divisor lives at 0x94.
struct FontDataCompactedGfx {
    virtual float virt00() = 0;
    virtual float GetName() = 0;
    virtual float GetGlyphIndex() = 0;
    virtual float GetAdvance() = 0;
    virtual float GetKerningAdjustment() = 0;
    virtual float GetGlyphWidth() = 0;
    virtual float GetGlyphHeight() = 0;
    virtual float GetGlyphBounds() = 0;
    virtual float IsHintedVectorGlyph() = 0;
    virtual float IsHintedRasterGlyph() = 0;
    virtual float GetTextureGlyph() = 0;
    virtual float GetTextureGlyphData() = 0;
    virtual float SetTextureGlyphData() = 0;
    virtual float GetTextureGlyphHeight() = 0;
    virtual float GetPermanentGlyphShape() = 0;
    virtual float GetTemporaryGlyphShape() = 0;
    virtual float GetGlyphRaster() = 0;
    virtual float GetCharValue() = 0;
    virtual float GetGlyphShapeCount() = 0;
    virtual float HasVectorOrRasterGlyphs() = 0;
    virtual float GetCharRanges() = 0;
    virtual float GetNominalGlyphWidth() = 0;
    virtual float GetNominalGlyphHeight() = 0;   // vtable slot at 0xb0

    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t hRef_pManager;
    uint64_t hRef_pFontHandle;
    uint64_t Container_Data;
    uint64_t Container_Size;
    uint64_t Container_Capacity;
    ValueLookupBlock CompactedFontValue;                          // 0x50
    uint64_t field70;
    uint64_t CompactedFontValue_Name_Data;
    uint64_t CompactedFontValue_Name_Size;
    uint64_t CompactedFontValue_Name_Capacity;
    uint32_t CompactedFontValue_Flags;
    uint32_t CompactedFontValue_NominalSize;                                 // 0x94
};

extern "C" float real_44800000;
float Scaleform_GFx_CompactedFont_GetGlyphHeight_ArrayUnsafeLH_POD(ValueLookupBlock* lookup, unsigned short index);

// Scaleform_GFx_FontDataCompactedGfx_GetGlyphHeight: returns the interpolated value, or forwards the lookup to the
// vtable entry when the index is the sentinel 0xffff.
float Scaleform_GFx_FontDataCompactedGfx_GetGlyphHeight(FontDataCompactedGfx* self, unsigned int glyphIndex)
{
    if ((glyphIndex & 0xffff) == 0xffff)
        return self->GetNominalGlyphHeight();

    uint32_t count = self->CompactedFontValue_NominalSize;
    return Scaleform_GFx_CompactedFont_GetGlyphHeight_ArrayUnsafeLH_POD(&self->CompactedFontValue, glyphIndex) * real_44800000 / (float)count;
}
}   // namespace ns_Scaleform_GFx_FontDataCompactedGfx_GetGlyphHeight

// @f4 0x14230b020  Scaleform/gfx/GFx_FontResource.cpp:1405
namespace ns_Scaleform_GFx_FontDataCompactedSwf_GetGlyphHeight {
extern const float real_44800000;  // 1024.0f

// Glyph table reader embedded in the font at +0x60.
struct GlyphTable {
    void* unk00;
    void* unk08;
    void* unk10;
    uint32_t glyphCount;  // +0x18
    uint32_t unk1C;
    float Scaleform_GFx_CompactedFont_GetGlyphHeight_ArrayPagedLH_POD(uint32_t glyphIndex);
};

// Font with an embedded glyph table and a units-per-em value at +0xa4.
class FontDataCompactedSwf {
public:
    virtual ~FontDataCompactedSwf();
    virtual void GetName();
    virtual void GetGlyphIndex();
    virtual void GetAdvance();
    virtual void GetKerningAdjustment();
    virtual void GetGlyphWidth();
    virtual void GetGlyphHeight();
    virtual void GetGlyphBounds();
    virtual void IsHintedVectorGlyph();
    virtual void IsHintedRasterGlyph();
    virtual void GetTextureGlyph();
    virtual void GetTextureGlyphData();
    virtual void SetTextureGlyphData();
    virtual void GetTextureGlyphHeight();
    virtual void GetPermanentGlyphShape();
    virtual void GetTemporaryGlyphShape();
    virtual void GetGlyphRaster();
    virtual void GetCharValue();
    virtual void GetGlyphShapeCount();
    virtual void HasVectorOrRasterGlyphs();
    virtual void GetCharRanges();
    virtual void GetNominalGlyphWidth();
    virtual float GetDefaultAdvance(uint32_t glyphIndex);  // slot 22

    GlyphTable& GetGlyphTable() { return *reinterpret_cast<GlyphTable*>(reinterpret_cast<uint8_t*>(this) + 0x60); }
    uint32_t GetUnitsPerEm() const { return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0xa4); }

    float Scaleform_GFx_FontDataCompactedSwf_GetGlyphHeight(uint32_t glyphIndex);
};

// Advance of a glyph scaled to 1024 units per em; falls back to the default for unknown glyphs.
float FontDataCompactedSwf::Scaleform_GFx_FontDataCompactedSwf_GetGlyphHeight(uint32_t glyphIndex) {
    if ((glyphIndex & 0xFFFF) != 0xFFFF && glyphIndex < GetGlyphTable().glyphCount) {
        uint32_t unitsPerEm = GetUnitsPerEm();
        return GetGlyphTable().Scaleform_GFx_CompactedFont_GetGlyphHeight_ArrayPagedLH_POD(glyphIndex) * real_44800000 / static_cast<float>(unitsPerEm);
    }
    return GetDefaultAdvance(glyphIndex);
}
}   // namespace ns_Scaleform_GFx_FontDataCompactedSwf_GetGlyphHeight

// @f4 0x14230b070  Scaleform/gfx/GFx_FontCompactor.h:307
namespace ns_Scaleform_GFx_CompactedFont_GetGlyphIndex_ArrayPagedLH_POD {
namespace Scaleform { namespace GFx {
struct PagedBytes { char unk00[0x20]; unsigned char** ppPages; };
struct PathDataDecoder { PagedBytes* pData; };
struct CompactedFont
{
    char unk00[0x10];
    PathDataDecoder Decoder;
    unsigned int NumGlyphs;
    unsigned int GlyphInfoTablePos;
    int Scaleform_GFx_CompactedFont_GetGlyphIndex_ArrayPagedLH_POD(unsigned short code) const;
};
// src: PC_PDB_2019 0x14230b070
int CompactedFont::Scaleform_GFx_CompactedFont_GetGlyphIndex_ArrayPagedLH_POD(unsigned short code) const
{
    int hi = NumGlyphs - 1;
    int lo = 0;
    while (lo <= hi)
    {
        int mid = (lo + hi) / 2;
        unsigned char** pages = Decoder.pData->ppPages;
        unsigned int base = GlyphInfoTablePos;
        unsigned long long idx = base + mid * 8;
        unsigned long long idx1 = (unsigned int)(idx + 1);
        unsigned int c = (pages[idx1 >> 12][idx1 & 0xfff] << 8) | pages[idx >> 12][idx & 0xfff];
        if (c == code)
            return mid;
        if (code < c)
            hi = mid - 1;
        else
            lo = mid + 1;
    }
    return -1;
}
}}
}   // namespace ns_Scaleform_GFx_CompactedFont_GetGlyphIndex_ArrayPagedLH_POD

// @f4 0x14230b130  Scaleform/gfx/GFx_FontCompactor.h:307
namespace ns_Scaleform_GFx_CompactedFont_GetGlyphIndex_ArrayUnsafeLH_POD {
// The bytes a table lives in.
struct ByteBlob {
    const uint8_t* bytes;
};

// A sorted table of eight-byte entries inside a blob; each entry starts with a 16-bit key.
struct SortedTable {
    uint32_t ReadKey(uint32_t position) const throw()
    {
        return blob->bytes[position] | (blob->bytes[position + 1] << 8);
    }

    int32_t Scaleform_GFx_CompactedFont_GetGlyphIndex_ArrayUnsafeLH_POD(uint16_t key) const throw();

    uint64_t unk00;
    uint64_t unk08;
    ByteBlob* blob;
    int32_t count;
    uint32_t offset;
};

// Binary search for the entry with the given key; returns its index, or -1 when there is none.
int32_t SortedTable::Scaleform_GFx_CompactedFont_GetGlyphIndex_ArrayUnsafeLH_POD(uint16_t code) const throw()
{
    int32_t high = count - 1;
    int32_t low = 0;
    while (low <= high) {
        int32_t middle = (high + low) / 2;
        uint32_t found = ReadKey(offset + middle * 8);
        if (found == code) {
            return middle;
        }
        if (code < found) {
            high = middle - 1;
        } else {
            low = middle + 1;
        }
    }
    return -1;
}
}   // namespace ns_Scaleform_GFx_CompactedFont_GetGlyphIndex_ArrayUnsafeLH_POD

// @f4 0x14230b1b0  Scaleform/gfx/GFx_FontResource.cpp:664
namespace ns_Scaleform_GFx_FontData_GetGlyphIndex {
// Scaleform::GFx::FontData::GetGlyphIndex: looks a character code up in the code-to-glyph table (-1 if absent).
// src: symbol map (?GetGlyphIndex@FontData@GFx@Scaleform@@UEAAHG@Z)

namespace Scaleform
{
namespace GFx
{

// Identity hash set of UInt16 -> UInt16 pairs (Scaleform HashSetBase layout).
struct CodeHashNode
{
    bool operator==(const unsigned short& key) const { return First == key; }
    size_t GetHash() const { return First; }

    unsigned short First;
    unsigned short Second;
};

struct CodeHashEntry
{
    bool IsEmpty() const { return NextInChain == -2; }
    size_t GetCachedHash(size_t maskValue) const { return Value.GetHash() & maskValue; }

    intptr_t NextInChain;
    CodeHashNode Value;
    uint32_t pad0c;
};

struct CodeHashTable
{
    size_t EntryCount;
    size_t SizeMask;
};

struct CodeHash
{
    const CodeHashEntry& E(size_t index) const
    {
        return ((const CodeHashEntry*)(pTable + 1))[index];
    }

    template <class K>
    intptr_t findIndexCore(const K& key, size_t hashValue) const
    {
        size_t index = hashValue;
        const CodeHashEntry* e = &E(index);

        if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
            return -1;

        for (;;)
        {
            if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
                return index;

            index = e->NextInChain;
            if (index == (size_t)-1)
                break;

            e = &E(index);
        }
        return -1;
    }

    template <class K>
    intptr_t findIndex(const K& key) const
    {
        if (!pTable)
            return -1;
        size_t hashValue = (size_t)key & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

    template <class K>
    const CodeHashNode* Get(const K& key) const
    {
        intptr_t index = findIndex(key);
        if (index >= 0)
            return &E(index).Value;
        return 0;
    }

    CodeHashTable* pTable;
};

class FontData
{
public:
    virtual int GetGlyphIndex(unsigned short code);

    uint8_t unk08[0x60 - 0x08];
    CodeHash CodeTable;
};

int FontData::GetGlyphIndex(unsigned short code)
{
    const CodeHashNode* pnode = CodeTable.Get(code);
    if (pnode)
        return pnode->Second;
    return -1;
}

}
}
}   // namespace ns_Scaleform_GFx_FontData_GetGlyphIndex

// @f4 0x14230b240  Scaleform/gfx/GFx_FontResource.h:467
namespace ns_Scaleform_GFx_FontDataBound_GetGlyphIndex {
// Scaleform_GFx_FontDataBound_GetGlyphIndex: calls virtual function 2 of the object held at +0x38.
// src: reasoned (name unknown)
class Font {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();  // 10
};

struct FontDataBound {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t hRef_pManager;  // 28
    uint64_t hRef_pFontHandle;  // 30
    Font* inner;  // 38

    void Scaleform_GFx_FontDataBound_GetGlyphIndex();
};

void FontDataBound::Scaleform_GFx_FontDataBound_GetGlyphIndex()
{
    inner->Unk02();
}
}   // namespace ns_Scaleform_GFx_FontDataBound_GetGlyphIndex

// @f4 0x14230b250  Scaleform/gfx/GFx_FontResource.cpp:1495
namespace ns_Scaleform_GFx_FontDataCompactedGfx_GetGlyphIndex {
struct FontDataCompactedGfx;

struct FontDataCompactedGfx
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
};

void Scaleform_GFx_CompactedFont_GetGlyphIndex_ArrayUnsafeLH_POD(void*);

void Scaleform_GFx_FontDataCompactedGfx_GetGlyphIndex(FontDataCompactedGfx* apArg1)
{
    Scaleform_GFx_CompactedFont_GetGlyphIndex_ArrayUnsafeLH_POD(&apArg1->m50);
}
}   // namespace ns_Scaleform_GFx_FontDataCompactedGfx_GetGlyphIndex

// @f4 0x14230b260  Scaleform/gfx/GFx_FontResource.cpp:1360
namespace ns_Scaleform_GFx_FontDataCompactedSwf_GetGlyphIndex {
struct FontDataCompactedSwf;

struct FontDataCompactedSwf
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
};

void Scaleform_GFx_CompactedFont_GetGlyphIndex_ArrayPagedLH_POD(void*);

void Scaleform_GFx_FontDataCompactedSwf_GetGlyphIndex(FontDataCompactedSwf* apArg1)
{
    Scaleform_GFx_CompactedFont_GetGlyphIndex_ArrayPagedLH_POD(&apArg1->m60);
}
}   // namespace ns_Scaleform_GFx_FontDataCompactedSwf_GetGlyphIndex

// @f4 0x14230b270  Scaleform/render/Render_Font.h:267
// Always false (a trivial override).
bool Scaleform_Render_Font_GetGlyphRaster()
{
    return false;
}

// @f4 0x14230b280  Scaleform/gfx/GFx_FontResource.h:524
namespace ns_Scaleform_GFx_FontDataBound_GetGlyphRaster {
struct Font {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void target();
};
struct FontDataBound {
    char m_pad[0x38];
    Font* pFont;
};

void Scaleform_GFx_FontDataBound_GetGlyphRaster(FontDataBound* self) { self->pFont->target(); }
}   // namespace ns_Scaleform_GFx_FontDataBound_GetGlyphRaster

// @f4 0x14230b3f0  Scaleform/render/Render_Font.h:283
// Reports that no special handling is requested.
int Scaleform_Render_Font_GetGlyphShapeCount()
{
    return 0;
}

// @f4 0x14230b400  Scaleform/gfx/GFx_FontResource.h:261
namespace ns_Scaleform_GFx_FontData_GetGlyphShapeCount {
struct FontData
{
    uint8_t unk00[0x50];
    uint32_t value; // 0x50
};

// Returns the 32-bit field at offset 0x50.
uint32_t Scaleform_GFx_FontData_GetGlyphShapeCount(const FontData* object)
{
    return object->value;
}
}   // namespace ns_Scaleform_GFx_FontData_GetGlyphShapeCount

// @f4 0x14230b410  Scaleform/gfx/GFx_FontResource.h:542
namespace ns_Scaleform_GFx_FontDataBound_GetGlyphShapeCount {
struct Font {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void a17();
    virtual void target();
};
struct FontDataBound {
    char m_pad[0x38];
    Font* pFont;
};

void Scaleform_GFx_FontDataBound_GetGlyphShapeCount(FontDataBound* self) { self->pFont->target(); }
}   // namespace ns_Scaleform_GFx_FontDataBound_GetGlyphShapeCount

// @f4 0x14230b420  Scaleform/gfx/GFx_FontResource.cpp:1527
namespace ns_Scaleform_GFx_FontDataCompactedGfx_GetGlyphShapeCount {
struct FontDataCompactedGfx
{
    int unk00;
    int unk04;
    int RefCount;
    int unk0c;
    int Ascent;
    int Descent;
    int Leading;
    int Flags;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int CompactedFontValue_RefCount;
    int unk5c;
    int unk60;
    int unk64;
    int CompactedFontValue_NumGlyphs;
};
int Scaleform_GFx_FontDataCompactedGfx_GetGlyphShapeCount(const FontDataCompactedGfx* record)
{
    return record->CompactedFontValue_NumGlyphs;
}
}   // namespace ns_Scaleform_GFx_FontDataCompactedGfx_GetGlyphShapeCount

// @f4 0x14230b430  Scaleform/gfx/GFx_FontResource.cpp:1392
namespace ns_Scaleform_GFx_FontDataCompactedSwf_GetGlyphShapeCount {
struct FontDataCompactedSwf {
    char m_pad[0xb8];
    int NumGlyphs;
};

int Scaleform_GFx_FontDataCompactedSwf_GetGlyphShapeCount(FontDataCompactedSwf* self) { return self->NumGlyphs; }
}   // namespace ns_Scaleform_GFx_FontDataCompactedSwf_GetGlyphShapeCount

// @f4 0x14230b610  Scaleform/gfx/GFx_FontResource.cpp:724
namespace ns_Scaleform_GFx_FontData_GetGlyphWidth {
// One 12-byte array entry.
// src: reasoned name
struct AdvanceEntry
{
    int m_iField0;            // +0x00
    int m_iField4;            // +0x04
    unsigned short m_usField8; // +0x08
    char padA[0x02];
};

struct FontData;

// The virtual slots this function uses.
// src: reasoned name
struct ValueVtable
{
    char pad0[0x18];
    float (*m_pGetDefault)(FontData* aSelf);  // +0x18
    char pad20[0xa8 - 0x20];
    float (*m_pGetSpecial)(FontData* aSelf);  // +0xA8
};

// The object the value is read from.
// src: reasoned name
struct FontData
{
    ValueVtable* m_pVtable;     // +0x00
    char pad8[0x60];
    AdvanceEntry* m_pEntries;     // +0x68
    unsigned long long m_uiCount; // +0x70
};

// The divisor applied to the raw value.
// src: data in the executable
extern "C" float real_41a00000;

// Returns the scaled value for the index, or the object's default.
// src: reasoned name
float Scaleform_GFx_FontData_GetGlyphWidth(FontData* self, unsigned int glyphIndex)
{
    if ((glyphIndex & 0xFFFF) == 0xFFFF)
        return self->m_pVtable->m_pGetSpecial(self);

    if ((unsigned long long)glyphIndex < self->m_uiCount)
    {
        float value = (float)self->m_pEntries[glyphIndex].m_usField8 / real_41a00000;
        if (value != 0.0f)
            return value;
    }

    return self->m_pVtable->m_pGetDefault(self);
}
}   // namespace ns_Scaleform_GFx_FontData_GetGlyphWidth

// @f4 0x14230b660  Scaleform/gfx/GFx_FontResource.h:474
namespace ns_Scaleform_GFx_FontDataBound_GetGlyphWidth {
// Scaleform_GFx_FontDataBound_GetGlyphWidth: calls virtual function 5 of the object held at +0x38.
// src: reasoned (name unknown)
class Font {
public:
    virtual void Unk00();
    virtual void GetName();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();  // 28
};

struct FontDataBound {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t hRef_pManager;  // 28
    uint64_t hRef_pFontHandle;  // 30
    Font* inner;  // 38

    void Scaleform_GFx_FontDataBound_GetGlyphWidth();
};

void FontDataBound::Scaleform_GFx_FontDataBound_GetGlyphWidth()
{
    inner->Unk05();
}
}   // namespace ns_Scaleform_GFx_FontDataBound_GetGlyphWidth

// @f4 0x14230b670  Scaleform/gfx/GFx_FontResource.cpp:1532
namespace ns_Scaleform_GFx_FontDataCompactedGfx_GetGlyphWidth {
extern const float real_44800000;

struct Track
{
    float Scaleform_GFx_CompactedFont_GetGlyphWidth_ArrayUnsafeLH_POD(uint16_t index);
};

class FontDataCompactedGfx
{
public:
    virtual void v0();
    virtual void GetName();
    virtual void GetGlyphIndex();
    virtual void GetAdvance();
    virtual void GetKerningAdjustment();
    virtual void GetGlyphWidth();
    virtual void GetGlyphHeight();
    virtual void GetGlyphBounds();
    virtual void IsHintedVectorGlyph();
    virtual void IsHintedRasterGlyph();
    virtual void GetTextureGlyph();
    virtual void GetTextureGlyphData();
    virtual void SetTextureGlyphData();
    virtual void GetTextureGlyphHeight();
    virtual void GetPermanentGlyphShape();
    virtual void GetTemporaryGlyphShape();
    virtual void GetGlyphRaster();
    virtual void GetCharValue();
    virtual void GetGlyphShapeCount();
    virtual void HasVectorOrRasterGlyphs();
    virtual void GetCharRanges();
    virtual float GetNominalGlyphWidth();

    float Scaleform_GFx_FontDataCompactedGfx_GetGlyphWidth(uint32_t index);

    char pad08[0x50 - 8];
    Track track;             // 0x50
    char pad51[0x94 - 0x51];
    uint32_t CompactedFontValue_NominalSize;                    // 0x94
};

float FontDataCompactedGfx::Scaleform_GFx_FontDataCompactedGfx_GetGlyphWidth(uint32_t glyphIndex)
{
    if ((glyphIndex & 0xffff) == 0xffff)
        return GetNominalGlyphWidth();
    uint32_t n = CompactedFontValue_NominalSize;
    return track.Scaleform_GFx_CompactedFont_GetGlyphWidth_ArrayUnsafeLH_POD(glyphIndex) * real_44800000 / (float)n;
}
}   // namespace ns_Scaleform_GFx_FontDataCompactedGfx_GetGlyphWidth

// @f4 0x14230b6c0  Scaleform/gfx/GFx_FontResource.cpp:1397
namespace ns_Scaleform_GFx_FontDataCompactedSwf_GetGlyphWidth {
extern float real_44800000;

struct Table
{
    float Scaleform_GFx_CompactedFont_GetGlyphWidth_ArrayPagedLH_POD(uint32_t index);
};

class FontDataCompactedSwf
{
public:
    virtual void Slot00(); virtual void GetName(); virtual void GetGlyphIndex(); virtual void GetAdvance();
    virtual void GetKerningAdjustment(); virtual void GetGlyphWidth(); virtual void GetGlyphHeight(); virtual void GetGlyphBounds();
    virtual void IsHintedVectorGlyph(); virtual void IsHintedRasterGlyph(); virtual void GetTextureGlyph(); virtual void GetTextureGlyphData();
    virtual void SetTextureGlyphData(); virtual void GetTextureGlyphHeight(); virtual void GetPermanentGlyphShape(); virtual void GetTemporaryGlyphShape();
    virtual void GetGlyphRaster(); virtual void GetCharValue(); virtual void GetGlyphShapeCount(); virtual void HasVectorOrRasterGlyphs();
    virtual void GetCharRanges();
    virtual float Fallback(uint32_t index);

    char pad08[0x60 - 0x8];
    Table table;          // 0x60
    char pad61[0x78 - 0x61];
    uint32_t CompactedFontValue_NumGlyphs;                 // 0x78
    char pad7c[0xa4 - 0x7c];
    uint32_t CompactedFontValue_NominalSize;               // 0xa4

    float Scaleform_GFx_FontDataCompactedSwf_GetGlyphWidth(uint32_t index);
};

float FontDataCompactedSwf::Scaleform_GFx_FontDataCompactedSwf_GetGlyphWidth(uint32_t glyphIndex)
{
    if ((glyphIndex & 0xffff) == 0xffff || glyphIndex >= CompactedFontValue_NumGlyphs)
        return Fallback(glyphIndex);
    int64_t d = CompactedFontValue_NominalSize;
    return table.Scaleform_GFx_CompactedFont_GetGlyphWidth_ArrayPagedLH_POD(glyphIndex) * real_44800000 / (float)d;
}
}   // namespace ns_Scaleform_GFx_FontDataCompactedSwf_GetGlyphWidth

// @f4 0x14230b7f0  Scaleform/gfx/GFx_FontResource.cpp:1742
uint64_t Scaleform_String_BernsteinHashFunctionCIS(uint64_t, uint64_t, uint32_t);

uint64_t Scaleform_GFx_GFxSystemFontResourceKey_GetHashCode(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x18);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>((value1 & 0xfffffffffffffffcULL));
    const uint64_t callResult1 = Scaleform_String_BernsteinHashFunctionCIS(((value1 & 0xfffffffffffffffcULL) + 12), (value2 & 0x7fffffffffffffffULL), 0x1505);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(self + 0x20);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    return (((static_cast<uint64_t>(value5) ^ (value4 >> 7)) ^ value6) ^ callResult1);
}

// @f4 0x14230b840  Scaleform/gfx/GFx_FontResource.cpp:1765
namespace ns_Scaleform_GFx_GFxSystemFontResourceKeyInterface_GetHashCode {
// A string reached through a tagged pointer: the low two bits of the pointer
// are flags, the leading word holds the length (its top bit is a flag), and
// the characters begin at offset 0x0c.
struct TaggedInlineString {
    uint64_t length;      // +0x00
    uint8_t  reserved[4]; // +0x08
    char     text[1];     // +0x0c
};

// The record whose fields are folded together with the string hash.
struct HashRecord {
    uint8_t             unused[0x10]; // +0x00
    uint64_t            salt;         // +0x10
    TaggedInlineString* name;         // +0x18
    uint32_t            tag;          // +0x20
};

// Case-insensitive djb2-style hash over a byte string.
extern uint64_t Scaleform_String_BernsteinHashFunctionCIS(const char* text, uint64_t length, uint64_t seed);

uint64_t Scaleform_GFx_GFxSystemFontResourceKeyInterface_GetHashCode(void* context, const HashRecord* hdata)
{
    TaggedInlineString* name =
        (TaggedInlineString*)((uintptr_t)hdata->name & ~(uintptr_t)3);
    uint64_t length = name->length & 0x7fffffffffffffffULL;
    uint64_t hash = Scaleform_String_BernsteinHashFunctionCIS(name->text, length, 0x1505ULL);
    uint64_t salt = hdata->salt;
    return hash ^ salt ^ (salt >> 7) ^ (uint64_t)hdata->tag;
}
}   // namespace ns_Scaleform_GFx_GFxSystemFontResourceKeyInterface_GetHashCode

// @f4 0x14230baf0  Scaleform/gfx/GFx_FontResource.cpp:822
namespace ns_Scaleform_GFx_FontData_GetKerningAdjustment {
// src: PC_PDB_2019 0x14230baf0
// Looks the character pair up in the font's kerning table; pairs without an entry
// need no adjustment.

namespace Scaleform
{
    typedef size_t UPInt;
    typedef ptrdiff_t SPInt;
    typedef unsigned char UByte;
    typedef unsigned short UInt16;

    template <class C>
    class FixedSizeHash
    {
    public:
        static UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
        {
            const UByte* data = static_cast<const UByte*>(data_in);
            UPInt h = seed;
            while (size > 0)
            {
                size--;
                h = (h << 16) + (h << 6) - h + static_cast<UPInt>(data[size]);
            }
            return h;
        }

        UPInt operator()(const C& data) const { return SDBM_Hash(&data, sizeof(C)); }
    };

    template <class C, class U, class HashF>
    struct HashNode
    {
        C First;
        U Second;
    };

    template <class C, class HashF>
    class HashsetCachedNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        UPInt GetCachedHash(UPInt maskValue) const
        {
            (void)maskValue;
            return HashValue;
        }

        SPInt NextInChain;
        UPInt HashValue;
        C Value;
    };

    template <class C, class HashF, class Entry>
    class HashSetBase
    {
    public:
        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        template <class K>
        const C* Get(const K& key) const
        {
            SPInt index = findIndex(key);
            if (index >= 0)
                return &E(index).Value;
            return 0;
        }

        template <class K>
        SPInt findIndex(const K& key) const
        {
            if (pTable == 0)
                return -1;
            UPInt hashValue = HashF()(key) & pTable->SizeMask;
            return findIndexCore(key, hashValue);
        }

        template <class K>
        SPInt findIndexCore(const K& key, UPInt hashValue) const
        {
            UPInt index = hashValue;
            const Entry* e = &E(index);
            if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
                return -1;
            for (;;)
            {
                if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value.First == key)
                    return index;
                index = e->NextInChain;
                if (index == static_cast<UPInt>(-1))
                    break;
                e = &E(index);
            }
            return -1;
        }

        const Entry& E(UPInt index) const { return reinterpret_cast<const Entry*>(pTable + 1)[index]; }

        TableType* pTable;
    };

    namespace GFx
    {
        class FontData
        {
        public:
            struct KerningPair
            {
                UInt16 Char1;
                UInt16 Char2;

                bool operator==(const KerningPair& other) const { return Char1 == other.Char1 && Char2 == other.Char2; }
            };

            typedef HashNode<KerningPair, float, FixedSizeHash<KerningPair> > KerningNode;
            typedef HashSetBase<KerningNode, FixedSizeHash<KerningPair>,
                                HashsetCachedNodeEntry<KerningNode, FixedSizeHash<KerningPair> > >
                KerningHash;

            virtual float GetKerningAdjustment(unsigned int LastCode, unsigned int code) const;

            uint8_t fontBase[0x80 - 8];
            KerningHash KerningPairs;
        };

        float FontData::GetKerningAdjustment(unsigned int LastCode, unsigned int code) const
        {
            KerningPair k;
            k.Char1 = static_cast<UInt16>(LastCode);
            k.Char2 = static_cast<UInt16>(code);
            const KerningNode* node = KerningPairs.Get(k);
            if (node)
                return node->Second;
            return 0;
        }
    }
}
}   // namespace ns_Scaleform_GFx_FontData_GetKerningAdjustment

// @f4 0x14230bbc0  Scaleform/gfx/GFx_FontResource.h:471
namespace ns_Scaleform_GFx_FontDataBound_GetKerningAdjustment {
// Scaleform_GFx_FontDataBound_GetKerningAdjustment: calls virtual function 4 of the object held at +0x38.
// src: reasoned (name unknown)
class Font {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();  // 20
};

struct FontDataBound {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t hRef_pManager;  // 28
    uint64_t hRef_pFontHandle;  // 30
    Font* inner;  // 38

    void Scaleform_GFx_FontDataBound_GetKerningAdjustment();
};

void FontDataBound::Scaleform_GFx_FontDataBound_GetKerningAdjustment()
{
    inner->Unk04();
}
}   // namespace ns_Scaleform_GFx_FontDataBound_GetKerningAdjustment

// @f4 0x14230bbd0  Scaleform/gfx/GFx_FontResource.cpp:1521
namespace ns_Scaleform_GFx_FontDataCompactedGfx_GetKerningAdjustment {
struct FontDataCompactedGfx {
    uint8_t unk00[0x50];
    uint8_t body[0x44];
    uint32_t CompactedFontValue_NominalSize;
};

float Scaleform_GFx_CompactedFont_GetKerningAdjustment_ArrayUnsafeLH_POD(void* self, float value);

float Scaleform_GFx_FontDataCompactedGfx_GetKerningAdjustment(FontDataCompactedGfx* self, float lastCode)
{
    float scaled = Scaleform_GFx_CompactedFont_GetKerningAdjustment_ArrayUnsafeLH_POD(&self->body, lastCode);
    int64_t divisor = self->CompactedFontValue_NominalSize;
    return scaled * 1024.0f / (float)divisor;
}
}   // namespace ns_Scaleform_GFx_FontDataCompactedGfx_GetKerningAdjustment

// @f4 0x14230bc10  Scaleform/gfx/GFx_FontResource.cpp:1386
float Scaleform_GFx_CompactedFont_GetKerningAdjustment_ArrayPagedLH_POD(uint64_t);

float Scaleform_GFx_FontDataCompactedSwf_GetKerningAdjustment(uint64_t self)
{
    const float callResult131 = Scaleform_GFx_CompactedFont_GetKerningAdjustment_ArrayPagedLH_POD((self + 0x60));
    const uint32_t value181 = *reinterpret_cast<const uint32_t*>(self + 0xa4);
    const float value271 = 1024.0f;
    return ((callResult131 * value271) / static_cast<float>(static_cast<int64_t>(static_cast<uint64_t>(value181))));
}

// @f4 0x14230bc50  Scaleform/gfx/GFx_FontResource.h:673
namespace ns_Scaleform_GFx_FontResource_GetKey {
struct Object;

struct Object
{
	char pad00[0x28];
	Member28_Object k28;
};

void Scaleform_GFx_ResourceKey_ctor(unsigned __int64, void*);

unsigned __int64 Scaleform_GFx_FontResource_GetKey(Object* apThis, unsigned __int64 auiArg1)
{
	Scaleform_GFx_ResourceKey_ctor(auiArg1, &apThis->k28);
	return auiArg1;
}
}   // namespace ns_Scaleform_GFx_FontResource_GetKey

// @f4 0x14230bc70  Scaleform/gfx/GFx_FontResource.cpp:1760
// Returns zero.
int Scaleform_GFx_GFxSystemFontResourceKeyInterface_GetKeyType() { return 0; }

// @f4 0x14230bc80  Scaleform/gfx/GFx_FontCompactor.h:264
namespace ns_Scaleform_GFx_CompactedFont_GetLeading {
struct Obj {
    char m_pad[0x50];
    float m_value;
};

float Scaleform_GFx_CompactedFont_GetLeading(Obj* self) { return self->m_value; }
}   // namespace ns_Scaleform_GFx_CompactedFont_GetLeading

// @f4 0x14230bc90  Scaleform/gfx/GFx_FontCompactor.h:149
namespace ns_Scaleform_GFx_GlyphPathIterator_GetMoveX_ArrayPagedLH_POD {
struct Record
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
};
int Scaleform_GFx_GlyphPathIterator_GetMoveX_ArrayPagedLH_POD(const Record* record)
{
    return record->unk14;
}
}   // namespace ns_Scaleform_GFx_GlyphPathIterator_GetMoveX_ArrayPagedLH_POD

// @f4 0x14230bca0  Scaleform/gfx/GFx_FontCompactor.h:149
namespace ns_Scaleform_GFx_GlyphPathIterator_GetMoveX_ArrayUnsafeLH_POD {
struct Record
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
};
int Scaleform_GFx_GlyphPathIterator_GetMoveX_ArrayUnsafeLH_POD(const Record* record)
{
    return record->unk14;
}
}   // namespace ns_Scaleform_GFx_GlyphPathIterator_GetMoveX_ArrayUnsafeLH_POD

// @f4 0x14230bcb0  Scaleform/gfx/GFx_FontCompactor.h:150
namespace ns_Scaleform_GFx_GlyphPathIterator_GetMoveY_ArrayPagedLH_POD {
struct Object
{
    uint8_t unk00[0x18];
    uint32_t value; // 0x18
};

// Returns the 32-bit field at offset 0x18.
uint32_t Scaleform_GFx_GlyphPathIterator_GetMoveY_ArrayPagedLH_POD(const Object* object)
{
    return object->value;
}
}   // namespace ns_Scaleform_GFx_GlyphPathIterator_GetMoveY_ArrayPagedLH_POD

// @f4 0x14230bcc0  Scaleform/gfx/GFx_FontCompactor.h:150
namespace ns_Scaleform_GFx_GlyphPathIterator_GetMoveY_ArrayUnsafeLH_POD {
struct Record
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
};
int Scaleform_GFx_GlyphPathIterator_GetMoveY_ArrayUnsafeLH_POD(const Record* record)
{
    return record->unk18;
}
}   // namespace ns_Scaleform_GFx_GlyphPathIterator_GetMoveY_ArrayUnsafeLH_POD

// @f4 0x14230bcd0  Scaleform/gfx/GFx_FontCompactor.h:266
namespace ns_Scaleform_GFx_CompactedFont_GetName_ArrayPagedLH_POD {
// Scaleform_GFx_CompactedFont_GetName_ArrayPagedLH_POD: returns the pointer field at offset 0x28.
// src: reasoned name from the field access shape.
struct Unk {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* value28;
};

void* Scaleform_GFx_CompactedFont_GetName_ArrayPagedLH_POD(Unk* self) {
    return self->value28;
}
}   // namespace ns_Scaleform_GFx_CompactedFont_GetName_ArrayPagedLH_POD

// @f4 0x14230bce0  Scaleform/gfx/GFx_FontCompactor.h:266
namespace ns_Scaleform_GFx_CompactedFont_GetName_ArrayUnsafeLH_POD {
// Scaleform_GFx_CompactedFont_GetName_ArrayUnsafeLH_POD: returns the pointer field at offset 0x28.
// src: reasoned name from the field access shape.
struct Unk {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* value28;
};

void* Scaleform_GFx_CompactedFont_GetName_ArrayUnsafeLH_POD(Unk* self) {
    return self->value28;
}
}   // namespace ns_Scaleform_GFx_CompactedFont_GetName_ArrayUnsafeLH_POD

// @f4 0x14230bcf0  Scaleform/gfx/GFx_FontResource.h:268
namespace ns_Scaleform_GFx_FontData_GetName {
struct FontData {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    void* unk38;
};

void* Scaleform_GFx_FontData_GetName(FontData* self)
{
    return self->unk38;
}
}   // namespace ns_Scaleform_GFx_FontData_GetName

// @f4 0x14230bd00  Scaleform/gfx/GFx_FontResource.h:461
namespace ns_Scaleform_GFx_FontDataBound_GetName {
// Scaleform_GFx_FontDataBound_GetName: calls virtual function 1 of the object held at +0x38.
// src: reasoned (name unknown)
class Font {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct FontDataBound {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t hRef_pManager;  // 28
    uint64_t hRef_pFontHandle;  // 30
    Font* inner;  // 38

    void Scaleform_GFx_FontDataBound_GetName();
};

void FontDataBound::Scaleform_GFx_FontDataBound_GetName()
{
    inner->Unk01();
}
}   // namespace ns_Scaleform_GFx_FontDataBound_GetName

// @f4 0x14230bd10  Scaleform/gfx/GFx_FontResource.cpp:1552
namespace ns_Scaleform_GFx_FontDataCompactedGfx_GetName {
struct FontDataCompactedGfx {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    void* CompactedFontValue_Name_Data;
};

void* Scaleform_GFx_FontDataCompactedGfx_GetName(FontDataCompactedGfx* self)
{
    return self->CompactedFontValue_Name_Data;
}
}   // namespace ns_Scaleform_GFx_FontDataCompactedGfx_GetName

// @f4 0x14230bd20  Scaleform/gfx/GFx_FontResource.cpp:1419
namespace ns_Scaleform_GFx_FontDataCompactedSwf_GetName {
struct FontDataCompactedSwf {
    char m_pad_0x0[0x88];
    void* CompactedFontValue_Name_Data;
};

void* Scaleform_GFx_FontDataCompactedSwf_GetName(FontDataCompactedSwf* self) { return self->CompactedFontValue_Name_Data; }
}   // namespace ns_Scaleform_GFx_FontDataCompactedSwf_GetName

// @f4 0x14230bd30  Scaleform/render/Render_Font.h:292
float Scaleform_Render_Font_GetNominalGlyphHeight()
{
    return 1024.0f;
}

// @f4 0x14230bd40  Scaleform/gfx/GFx_FontResource.h:551
namespace ns_Scaleform_GFx_FontDataBound_GetNominalGlyphHeight {
struct Font {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void a17();
    virtual void a18();
    virtual void a19();
    virtual void a20();
    virtual void a21();
    virtual void target();
};
struct FontDataBound {
    char m_pad[0x38];
    Font* pFont;
};

void Scaleform_GFx_FontDataBound_GetNominalGlyphHeight(FontDataBound* self) { self->pFont->target(); }
}   // namespace ns_Scaleform_GFx_FontDataBound_GetNominalGlyphHeight

// @f4 0x14230bd50  Scaleform/render/Render_Font.h:291
float Scaleform_Render_Font_GetNominalGlyphWidth()
{
    return 512.0f;
}

// @f4 0x14230bd60  Scaleform/gfx/GFx_FontResource.h:550
namespace ns_Scaleform_GFx_FontDataBound_GetNominalGlyphWidth {
struct Font {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void a17();
    virtual void a18();
    virtual void a19();
    virtual void a20();
    virtual void target();
};
struct FontDataBound {
    char m_pad[0x38];
    Font* pFont;
};

void Scaleform_GFx_FontDataBound_GetNominalGlyphWidth(FontDataBound* self) { self->pFont->target(); }
}   // namespace ns_Scaleform_GFx_FontDataBound_GetNominalGlyphWidth

// @f4 0x14230bd70  Scaleform/gfx/GFx_FontCompactor.h:268
namespace ns_Scaleform_GFx_CompactedFont_GetNominalSize_ArrayPagedLH_POD {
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
    int unk44;
};
int Scaleform_GFx_CompactedFont_GetNominalSize_ArrayPagedLH_POD(const Record* record)
{
    return record->unk44;
}
}   // namespace ns_Scaleform_GFx_CompactedFont_GetNominalSize_ArrayPagedLH_POD

// @f4 0x14230bd80  Scaleform/gfx/GFx_FontCompactor.h:268
namespace ns_Scaleform_GFx_CompactedFont_GetNominalSize_ArrayUnsafeLH_POD {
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
    int unk44;
};
int Scaleform_GFx_CompactedFont_GetNominalSize_ArrayUnsafeLH_POD(const Record* record)
{
    return record->unk44;
}
}   // namespace ns_Scaleform_GFx_CompactedFont_GetNominalSize_ArrayUnsafeLH_POD

// @f4 0x14230bd90  Scaleform/gfx/GFx_Loader.h:840
namespace ns_Scaleform_GFx_FontCompactorParams_GetNominalSize {
struct FontCompactorParams
{
    uint8_t unk00[0x18];
    uint32_t NominalSize; // 0x18
    uint32_t GetNominalSize() const;
};

// Returns the 32-bit field at offset 0x18.
uint32_t FontCompactorParams::GetNominalSize() const
{
    return NominalSize;
}
}   // namespace ns_Scaleform_GFx_FontCompactorParams_GetNominalSize

// @f4 0x14230bda0  Scaleform/gfx/GFx_FontResource.h:172
namespace ns_Scaleform_GFx_TextureGlyphData_GetNominalSize {
struct TextureGlyphData
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int GetNominalSize() const;
};
int TextureGlyphData::GetNominalSize() const
{
    return unk10;
}
}   // namespace ns_Scaleform_GFx_TextureGlyphData_GetNominalSize

// @f4 0x14230bdb0  Scaleform/gfx/GFx_FontCompactor.h:251
namespace ns_Scaleform_GFx_CompactedFont_GetNumGlyphs_ArrayPagedLH_POD {
struct Record
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
};
int Scaleform_GFx_CompactedFont_GetNumGlyphs_ArrayPagedLH_POD(const Record* record)
{
    return record->unk18;
}
}   // namespace ns_Scaleform_GFx_CompactedFont_GetNumGlyphs_ArrayPagedLH_POD

// @f4 0x14230bdc0  Scaleform/gfx/GFx_FontCompactor.h:251
namespace ns_Scaleform_GFx_CompactedFont_GetNumGlyphs_ArrayUnsafeLH_POD {
struct Record
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
};
int Scaleform_GFx_CompactedFont_GetNumGlyphs_ArrayUnsafeLH_POD(const Record* record)
{
    return record->unk18;
}
}   // namespace ns_Scaleform_GFx_CompactedFont_GetNumGlyphs_ArrayUnsafeLH_POD

// @f4 0x14230bdd0  Scaleform/gfx/GFx_FontResource.cpp:685
// Scaleform_GFx_FontData_GetPermanentGlyphShape: returns the entry at the index, or null when the index is out of range.

struct IndexedEntries
{
    void* Scaleform_GFx_FontData_GetPermanentGlyphShape(unsigned int a_index) const;

    unsigned char pad00[0x48];
    void** entries;
    unsigned long long count;
};

void* IndexedEntries::Scaleform_GFx_FontData_GetPermanentGlyphShape(unsigned int a_index) const
{
    if (a_index < count) {
        return entries[a_index];
    }
    return 0;
}

// @f4 0x14230bdf0  Scaleform/gfx/GFx_FontResource.h:507
namespace ns_Scaleform_GFx_FontDataBound_GetPermanentGlyphShape {
// Scaleform_GFx_FontDataBound_GetPermanentGlyphShape: calls virtual function 14 of the object held at +0x38.
// src: reasoned (name unknown)
class Font {
public:
    virtual void Unk00();
    virtual void GetName();
    virtual void GetGlyphIndex();
    virtual void GetAdvance();
    virtual void GetKerningAdjustment();
    virtual void GetGlyphWidth();
    virtual void GetGlyphHeight();
    virtual void GetGlyphBounds();
    virtual void IsHintedVectorGlyph();
    virtual void IsHintedRasterGlyph();
    virtual void GetTextureGlyph();
    virtual void GetTextureGlyphData();
    virtual void SetTextureGlyphData();
    virtual void GetTextureGlyphHeight();
    virtual void Unk0E();  // 70
};

struct FontDataBound {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t hRef_pManager;  // 28
    uint64_t hRef_pFontHandle;  // 30
    Font* inner;  // 38

    void Scaleform_GFx_FontDataBound_GetPermanentGlyphShape();
};

void FontDataBound::Scaleform_GFx_FontDataBound_GetPermanentGlyphShape()
{
    inner->Unk0E();
}
}   // namespace ns_Scaleform_GFx_FontDataBound_GetPermanentGlyphShape

// @f4 0x14230be00  Scaleform/gfx/GFx_FontResource.h:421
// Reports that no special handling is requested.
int Scaleform_GFx_FontDataCompactedGfx_GetPermanentGlyphShape()
{
    return 0;
}

// @f4 0x14230be10  Scaleform/gfx/GFx_FontResource.h:365
// Returns zero.
int Scaleform_GFx_FontDataCompactedSwf_GetPermanentGlyphShape() { return 0; }

// @f4 0x14230be20  Scaleform/kernel/SF_RefCount.h:530
namespace ns_Scaleform_Ptr_Scaleform_GFx_GFxSystemFontResourceKey_GetPtr {
struct Object
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t Scaleform_Ptr_Scaleform_GFx_GFxSystemFontResourceKey_GetPtr(const Object* object)
{
    return object->value;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_GFxSystemFontResourceKey_GetPtr

// @f4 0x14230be30  Scaleform/kernel/SF_RefCount.h:530
__int64 Scaleform_Ptr_Scaleform_GFx_ShapeDataBase_GetPtr(const __int64* value)
{
    return *value;
}

// @f4 0x14230be40  Scaleform/kernel/SF_RefCount.h:530
__int64 Scaleform_Ptr_Scaleform_GFx_TextureGlyphData_GetPtr(const __int64* value)
{
    return *value;
}

// @f4 0x14230be50  Scaleform/gfx/GFx_FontResource.h:672
int Scaleform_GFx_FontResource_GetResourceTypeCode(void* self) { return 512; }

// @f4 0x14230be60  Scaleform/kernel/sf_array.h:451
struct C {
    long long unk00;
    void* unk08;
};

void* Scaleform_ArrayBase_GetSize_FontData(C* self)
{
    return self->unk08;
}

// @f4 0x14230be70  Scaleform/kernel/sf_array.h:451
namespace ns_Scaleform_ArrayBase_GetSize_Range {
struct C {
    long long unk00;
    void* unk08;
};

void* Scaleform_ArrayBase_GetSize_Range(C* self)
{
    return self->unk08;
}
}   // namespace ns_Scaleform_ArrayBase_GetSize_Range

// @f4 0x14230be80  Scaleform/kernel/sf_array.h:451
namespace ns_Scaleform_ArrayBase_GetSize_TextureGlyph {
// Scaleform_ArrayBase_GetSize_TextureGlyph: getter at offset 0x8 (src: reasoned from mov rax,[rcx+0x8]; ret).
struct Self {
    long long unk00;
    long long value;
};

long long Scaleform_ArrayBase_GetSize_TextureGlyph(Self* self)
{
    return self->value;
}
}   // namespace ns_Scaleform_ArrayBase_GetSize_TextureGlyph

// @f4 0x14230be90  Scaleform/kernel/sf_array.h:451
// Stand-in for a class whose member at offset 8 is a pointer.
class Class {
public:
    unsigned __int64 unk00;
    void *unk08;

    void *Scaleform_ArrayBase_GetSize_ShapeDataBase();
};

// Returns the pointer member at offset 8.
void *Class::Scaleform_ArrayBase_GetSize_ShapeDataBase() {
    return unk08;
}

// @f4 0x14230bea0  Scaleform/kernel/sf_arraypaged.h:317
namespace ns_Scaleform_ArrayPagedBase_GetSize_uchar {
// Owner type is not in the shared headers yet; layout taken from the field accesses.
class Unk {
public:
    void* unk00;
    void* unk08;

    void* Scaleform_ArrayPagedBase_GetSize_uchar();
};

// Returns the pointer stored at offset 8.
void* Unk::Scaleform_ArrayPagedBase_GetSize_uchar() {
    return unk08;
}
}   // namespace ns_Scaleform_ArrayPagedBase_GetSize_uchar

// @f4 0x14230beb0  Scaleform/kernel/sf_arrayunsafe.h:179
namespace ns_Scaleform_ArrayUnsafeBase_char_Scaleform_AllocatorGH_POD_char_2_GetSize {
// Scaleform_ArrayUnsafeBase_char_Scaleform_AllocatorGH_POD_char_2_GetSize: getter at offset 0x8 (src: reasoned from mov rax,[rcx+0x8]; ret).
struct Self {
    long long unk00;
    long long value;
};

long long Scaleform_ArrayUnsafeBase_char_Scaleform_AllocatorGH_POD_char_2_GetSize(Self* self)
{
    return self->value;
}
}   // namespace ns_Scaleform_ArrayUnsafeBase_char_Scaleform_AllocatorGH_POD_char_2_GetSize

// @f4 0x14230bec0  Scaleform/kernel/sf_arrayunsafe.h:179
// Returns the qword stored at offset 8 of the object.
int64_t Scaleform_ArrayUnsafeBase_GetSize(int64_t *base)
{
    return base[1];
}

// @f4 0x14230bed0  Scaleform/kernel/sf_hash.h:1373
namespace ns_Scaleform_Hash_GetSize {
struct PointerChain {
    PointerChain* next;
};

PointerChain* Scaleform_Hash_GetSize(PointerChain* chain)
{
    if (chain->next == 0)
        return chain->next;
    return chain->next->next;
}
}   // namespace ns_Scaleform_Hash_GetSize

// @f4 0x14230bee0  Scaleform/kernel/sf_hash.h:406
namespace ns_Scaleform_HashSetBase_GetSize_HashNode {
struct PointerChain {
    PointerChain* next;
};

PointerChain* Scaleform_HashSetBase_GetSize_HashNode(PointerChain* chain)
{
    if (chain->next == 0)
        return chain->next;
    return chain->next->next;
}
}   // namespace ns_Scaleform_HashSetBase_GetSize_HashNode

// @f4 0x14230bef0  Scaleform/gfx/gfx_pathdatastorage.h:214
namespace ns_Scaleform_GFx_PathDataDecoder_GetSize_ArrayPagedLH_POD {
struct Node
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int value;
};
struct Record
{
    Node* target;
};
unsigned int Scaleform_GFx_PathDataDecoder_GetSize_ArrayPagedLH_POD(const Record* record)
{
    return record->target->value;
}
}   // namespace ns_Scaleform_GFx_PathDataDecoder_GetSize_ArrayPagedLH_POD

// @f4 0x14230bf00  Scaleform/gfx/gfx_pathdatastorage.h:214
namespace ns_Scaleform_GFx_PathDataDecoder_GetSize_ArrayUnsafeLH_POD {
struct Node
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int value;
};
struct Record
{
    Node* target;
};
unsigned int Scaleform_GFx_PathDataDecoder_GetSize_ArrayUnsafeLH_POD(const Record* record)
{
    return record->target->value;
}
}   // namespace ns_Scaleform_GFx_PathDataDecoder_GetSize_ArrayUnsafeLH_POD

// @f4 0x14230bf10  Scaleform/render/Render_Font.h:258
// Always false (a trivial override).
bool Scaleform_Render_Font_GetTemporaryGlyphShape()
{
    return false;
}

// @f4 0x14230bf20  Scaleform/gfx/GFx_FontResource.h:516
namespace ns_Scaleform_GFx_FontDataBound_GetTemporaryGlyphShape {
// Scaleform_GFx_FontDataBound_GetTemporaryGlyphShape: calls virtual function 15 of the object held at +0x38.
// src: reasoned (name unknown)
class Font {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();  // 78
};

struct FontDataBound {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t hRef_pManager;  // 28
    uint64_t hRef_pFontHandle;  // 30
    Font* inner;  // 38

    void Scaleform_GFx_FontDataBound_GetTemporaryGlyphShape();
};

void FontDataBound::Scaleform_GFx_FontDataBound_GetTemporaryGlyphShape()
{
    inner->Unk0F();
}
}   // namespace ns_Scaleform_GFx_FontDataBound_GetTemporaryGlyphShape

// @f4 0x14230bf30  Scaleform/gfx/GFx_FontResource.cpp:1507
void Scaleform_GFx_GetGlyphShape_Scaleform_GFx_FontDataCompactedGfx(void*, void*, void*, void*);

void Scaleform_GFx_FontDataCompactedGfx_GetTemporaryGlyphShape(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    Scaleform_GFx_GetGlyphShape_Scaleform_GFx_FontDataCompactedGfx(apArg1, apArg2, apArg4, apArg4);
}

// @f4 0x14230bf40  Scaleform/gfx/GFx_FontResource.cpp:1372
void Scaleform_GFx_GetGlyphShape_Scaleform_GFx_FontDataCompactedSwf(void*, void*, void*, void*);

void Scaleform_GFx_FontDataCompactedSwf_GetTemporaryGlyphShape(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    Scaleform_GFx_GetGlyphShape_Scaleform_GFx_FontDataCompactedSwf(apArg1, apArg2, apArg4, apArg4);
}

// @f4 0x14230bf50  Scaleform/render/Render_Font.h:239
// Returns zero.
int Scaleform_Render_Font_GetTextureGlyph() { return 0; }

// @f4 0x14230bf60  Scaleform/gfx/GFx_FontResource.cpp:186
namespace ns_Scaleform_GFx_FontData_GetTextureGlyph {
class ItemContainer;

void* Scaleform_GFx_TextureGlyphData_GetTextureGlyph(ItemContainer* container, uint32_t index);

class ItemContainer {
public:
    uint8_t pad0[0x28];
    uint32_t count;
};

class ItemOwner {
public:
    void* GetItem(uint32_t index);

    uint8_t pad0[0x40];
    ItemContainer* container;
};

void* ItemOwner::GetItem(uint32_t glyphIndex)
{
    ItemContainer* c = container;
    if (c != nullptr && glyphIndex < c->count) {
        return Scaleform_GFx_TextureGlyphData_GetTextureGlyph(c, glyphIndex);
    }
    return nullptr;
}
}   // namespace ns_Scaleform_GFx_FontData_GetTextureGlyph

// @f4 0x14230bf80  Scaleform/gfx/GFx_FontResource.cpp:1606
namespace ns_Scaleform_GFx_FontDataBound_GetTextureGlyph {
struct IndexedList;

extern void* Scaleform_GFx_TextureGlyphData_GetTextureGlyph(IndexedList* list, uint32_t index);

struct IndexedList {
    uint8_t pad0[0x28];
    uint32_t count;
};

class ListOwner {
public:
    void* GetAt(uint32_t index);

    uint8_t pad0[0x40];
    IndexedList* list;
};

void* ListOwner::GetAt(uint32_t glyphIndex)
{
    if (list && glyphIndex < list->count) {
        return Scaleform_GFx_TextureGlyphData_GetTextureGlyph(list, glyphIndex);
    }
    return nullptr;
}
}   // namespace ns_Scaleform_GFx_FontDataBound_GetTextureGlyph

// @f4 0x14230bfa0  Scaleform/gfx/GFx_FontResource.cpp:52
namespace ns_Scaleform_GFx_TextureGlyphData_GetTextureGlyph {
// Scaleform::Render::TextureGlyph vftable
extern const void* const Scaleform_Render_TextureGlyph_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountImpl : public RefCountImplCore
    {
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    };

    template <class C, int StatType>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType>
    {
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}

        C* pObject;
    };

    namespace Render
    {
        class Image
        {
        public:
            virtual ~Image();
            virtual void AddRef();
            virtual void Release();
        };

        template <class T>
        class __declspec(align(16)) Rect
        {
        public:
            Rect() : x1(0), y1(0), x2(0), y2(0) {}
            void SetRect(T l, T t, T r, T b) { x1 = l; y1 = t; x2 = r; y2 = b; }

            T x1, y1, x2, y2;
        };

        template <class T>
        class Point
        {
        public:
            Point() {}
            void SetPoint(T x_, T y_) { x = x_; y = y_; }

            T x, y;
        };

        // The game's TextureGlyph vftable (Scaleform_Render_TextureGlyph_vftable) has no symbol-map name,
        // so the ctor stores it by hand.
        struct __declspec(novtable) TextureGlyph : public RefCountBase<TextureGlyph, 2>
        {
            TextureGlyph() : pImage((*reinterpret_cast<const void* const**>(this) = Scaleform_Render_TextureGlyph_vftable, Ptr<Image>())), BindIndex(~0u) {}

            Ptr<Image> pImage;
            Rect<float> UvBounds;
            Point<float> UvOrigin;
            unsigned int BindIndex;
        };

    }
}

// GetTextureGlyph's dummyTextureGlyph, its init guard ($S4) and its atexit destructor thunk
extern Scaleform::Render::TextureGlyph dummyTextureGlyph;
extern unsigned int S4_GFx_FontResource;
void __cdecl atexit_Scaleform_GFx_TextureGlyphData_GetTextureGlyph_dummyTextureGlyph();

namespace Scaleform
{
    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        const T& operator[](UPInt index) const { return Data.Data[index]; }

        struct
        {
            T* Data;
            UPInt Size;
            SizePolicy Policy;
        } Data;
    };

    template <class C, int StatType>
    class RefCountBaseNTS
    {
    public:
        void* vfptr;
        int RefCount;
    };

    namespace GFx
    {
        // stand-in: only the glyph array is reached here
        class TextureGlyphData : public RefCountBaseNTS<TextureGlyphData, 261>
        {
        public:
            const Render::TextureGlyph& GetTextureGlyph(unsigned int glyphIndex) const;

            void* PackTextureConfig[2];
            ArrayLH<Render::TextureGlyph, 261, ArrayDefaultPolicy> TextureGlyphs;
        };

        // src: PC_PDB_2019 0x14230bfa0
        const Render::TextureGlyph& TextureGlyphData::GetTextureGlyph(unsigned int glyphIndex) const
        {
            if (glyphIndex >= TextureGlyphs.GetSize())
            {
                if (!(S4_GFx_FontResource & 1))
                {
                    S4_GFx_FontResource |= 1;
                    ::new (&dummyTextureGlyph) Render::TextureGlyph();
                    atexit(atexit_Scaleform_GFx_TextureGlyphData_GetTextureGlyph_dummyTextureGlyph);
                }
                return dummyTextureGlyph;
            }
            return TextureGlyphs[glyphIndex];
        }
    }
}
}   // namespace ns_Scaleform_GFx_TextureGlyphData_GetTextureGlyph

// @f4 0x14230c040  Scaleform/render/Render_Font.h:242
// Returns zero.
int Scaleform_Render_Font_GetTextureGlyphData() { return 0; }

// @f4 0x14230c050  Scaleform/gfx/GFx_FontResource.h:276
namespace ns_Scaleform_GFx_FontData_GetTextureGlyphData {
// Scaleform_GFx_FontData_GetTextureGlyphData: getter at offset 0x40 (src: reasoned from mov rax,[rcx+0x40]; ret).
struct FontData {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long value;
};

long long Scaleform_GFx_FontData_GetTextureGlyphData(FontData* self)
{
    return self->value;
}
}   // namespace ns_Scaleform_GFx_FontData_GetTextureGlyphData

// @f4 0x14230c060  Scaleform/gfx/GFx_FontResource.h:498
namespace ns_Scaleform_GFx_FontDataBound_GetTextureGlyphData {
// Scaleform_GFx_FontDataBound_GetTextureGlyphData: getter at offset 0x40 (src: reasoned from mov rax,[rcx+0x40]; ret).
struct FontDataBound {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long value;
};

long long Scaleform_GFx_FontDataBound_GetTextureGlyphData(FontDataBound* self)
{
    return self->value;
}
}   // namespace ns_Scaleform_GFx_FontDataBound_GetTextureGlyphData

// @f4 0x14230c070  Scaleform/render/Render_Font.h:246
float Scaleform_Render_Font_GetTextureGlyphHeight()
{
    return 0.0f;
}

// @f4 0x14230c080  Scaleform/gfx/GFx_FontResource.cpp:193
namespace ns_Scaleform_GFx_FontData_GetTextureGlyphHeight {
extern double real_4090000000000000;
extern double real_4098000000000000;

struct FontData
{
    uint8_t unknown000[0x40];
    struct TextureGlyphData* value;
};

struct TextureGlyphData
{
    uint8_t unknown000[0x10];
    int PackTextureConfig_NominalSize;
};

float Scaleform_GFx_FontData_GetTextureGlyphHeight(FontData* object)
{
    TextureGlyphData* value = object->value;
    if (value != nullptr)
    {
        double converted = (double)value->PackTextureConfig_NominalSize;
        converted = converted * real_4090000000000000;
        converted = converted / real_4098000000000000;
        return (float)converted;
    }
    return 0.0f;
}
}   // namespace ns_Scaleform_GFx_FontData_GetTextureGlyphHeight

// @f4 0x14230c0b0  Scaleform/gfx/GFx_FontResource.h:501
namespace ns_Scaleform_GFx_FontDataBound_GetTextureGlyphHeight {
// Scaleform_GFx_FontDataBound_GetTextureGlyphHeight: calls virtual function 13 of the object held at +0x38.
// src: reasoned (name unknown)
class Font {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();  // 68
};

struct FontDataBound {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t hRef_pManager;  // 28
    uint64_t hRef_pFontHandle;  // 30
    Font* inner;  // 38

    void Scaleform_GFx_FontDataBound_GetTextureGlyphHeight();
};

void FontDataBound::Scaleform_GFx_FontDataBound_GetTextureGlyphHeight()
{
    inner->Unk0D();
}
}   // namespace ns_Scaleform_GFx_FontDataBound_GetTextureGlyphHeight

// @f4 0x14230c0c0  Scaleform/gfx/GFx_FontResource.cpp:103
namespace ns_Scaleform_GFx_TextureGlyphData_GetTextureGlyphScale {
extern float Scaleform_GFx_FontPackParams_GlyphBoundBox;

struct TextureGlyphData
{
    uint8_t unknown000[0x10];
    int32_t PackTextureConfig_NominalSize;
    float GetTextureGlyphScale() const;
};

float TextureGlyphData::GetTextureGlyphScale() const
{
    return Scaleform_GFx_FontPackParams_GlyphBoundBox / (float)PackTextureConfig_NominalSize;
}
}   // namespace ns_Scaleform_GFx_TextureGlyphData_GetTextureGlyphScale

// @f4 0x14230c0e0  Scaleform/gfx/GFx_FontCompactor.h:143
struct ObjectWithWords {
  void *unk00;
  uint32_t unk08;
  int16_t value0c;
  uint16_t unk0e;
  int16_t value10;
};

int Scaleform_GFx_GlyphPathIterator_GetWidth_ArrayPagedLH_POD(const ObjectWithWords *object) {
  return object->value10 - object->value0c;
}

// @f4 0x14230c0f0  Scaleform/gfx/GFx_FontCompactor.h:143
namespace ns_Scaleform_GFx_GlyphPathIterator_GetWidth_ArrayUnsafeLH_POD {
struct F4Struct
{
    uint8_t unknown000[0xc];
    int16_t unknown00c;
    uint8_t unknown00e[2];
    int16_t unknown010;
};

int32_t Scaleform_GFx_GlyphPathIterator_GetWidth_ArrayUnsafeLH_POD(const F4Struct* object)
{
    return object->unknown010 - object->unknown00c;
}
}   // namespace ns_Scaleform_GFx_GlyphPathIterator_GetWidth_ArrayUnsafeLH_POD

// @f4 0x14230c100  Scaleform/render/Render_Font.h:295
namespace ns_Scaleform_Render_Font_HasTextureGlyphs {
class Font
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
    virtual void* unknown058();
public:
    bool HasTextureGlyphs();
};

bool Font::HasTextureGlyphs()
{
    return unknown058() != nullptr;
}
}   // namespace ns_Scaleform_Render_Font_HasTextureGlyphs

// @f4 0x14230c120  Scaleform/render/Render_Font.h:285
// Always true (a trivial override).
bool Scaleform_Render_Font_HasVectorOrRasterGlyphs()
{
    return true;
}

// @f4 0x14230c130  Scaleform/gfx/GFx_FontResource.h:289
namespace ns_Scaleform_GFx_FontData_HasVectorOrRasterGlyphs {
namespace Scaleform
{
namespace GFx
{

struct CodeTableData
{
    size_t EntryCount;
};

struct CodeTableHash
{
    CodeTableData* pTable;

    size_t GetSize() const
    {
        return pTable == 0 ? 0 : pTable->EntryCount;
    }
};

class FontData
{
public:
    virtual ~FontData();
    virtual bool HasVectorOrRasterGlyphs() const;

    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint64_t f30;
    uint64_t f38;
    uint64_t f40;
    uint64_t f48;
    uint64_t f50;
    uint64_t f58;
    CodeTableHash CodeTable;
};

bool FontData::HasVectorOrRasterGlyphs() const
{
    return CodeTable.GetSize() != 0;
}

}
}
}   // namespace ns_Scaleform_GFx_FontData_HasVectorOrRasterGlyphs

// @f4 0x14230c150  Scaleform/gfx/GFx_FontResource.h:544
namespace ns_Scaleform_GFx_FontDataBound_HasVectorOrRasterGlyphs {
struct Font {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void a17();
    virtual void a18();
    virtual void target();
};
struct FontDataBound {
    char m_pad[0x38];
    Font* pFont;
};

void Scaleform_GFx_FontDataBound_HasVectorOrRasterGlyphs(FontDataBound* self) { self->pFont->target(); }
}   // namespace ns_Scaleform_GFx_FontDataBound_HasVectorOrRasterGlyphs

// @f4 0x14230c160  Scaleform/gfx/GFx_FontResource.cpp:1561
namespace ns_Scaleform_GFx_FontDataCompactedGfx_HasVectorOrRasterGlyphs {
// Scaleform_GFx_FontDataCompactedGfx_HasVectorOrRasterGlyphs: whether the 32-bit value at +0x68 is not zero.
// src: reasoned (name unknown)
struct FontDataCompactedGfx {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t hRef_pManager;  // 28
    uint64_t hRef_pFontHandle;  // 30
    uint64_t Container_Data;  // 38
    uint64_t Container_Size;  // 40
    uint64_t Container_Capacity;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t CompactedFontValue_Decoder;  // 60
    uint32_t CompactedFontValue_NumGlyphs;  // 68

    bool Scaleform_GFx_FontDataCompactedGfx_HasVectorOrRasterGlyphs();
};

bool FontDataCompactedGfx::Scaleform_GFx_FontDataCompactedGfx_HasVectorOrRasterGlyphs()
{
    return CompactedFontValue_NumGlyphs != 0;
}
}   // namespace ns_Scaleform_GFx_FontDataCompactedGfx_HasVectorOrRasterGlyphs

// @f4 0x14230c170  Scaleform/gfx/GFx_FontResource.cpp:1428
namespace ns_Scaleform_GFx_FontDataCompactedSwf_HasVectorOrRasterGlyphs {
// Scaleform_GFx_FontDataCompactedSwf_HasVectorOrRasterGlyphs: whether the 32-bit value at +0xB8 is not zero.
// src: reasoned (name unknown)
struct FontDataCompactedSwf {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t hRef_pManager;  // 28
    uint64_t hRef_pFontHandle;  // 30
    uint64_t unk38;  // 38
    uint64_t Container_Size;  // 40
    uint64_t Container_NumPages;  // 48
    uint64_t Container_MaxPages;  // 50
    uint64_t Container_Pages;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t CompactedFontValue_Decoder;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t CompactedFontValue_Name_Data;  // 88
    uint64_t CompactedFontValue_Name_Size;  // 90
    uint64_t CompactedFontValue_Name_Capacity;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint32_t NumGlyphs;  // B8

    bool Scaleform_GFx_FontDataCompactedSwf_HasVectorOrRasterGlyphs();
};

bool FontDataCompactedSwf::Scaleform_GFx_FontDataCompactedSwf_HasVectorOrRasterGlyphs()
{
    return NumGlyphs != 0;
}
}   // namespace ns_Scaleform_GFx_FontDataCompactedSwf_HasVectorOrRasterGlyphs

// @f4 0x14230c180  Scaleform/kernel/sf_hash.h:1238
// Returns whether the 8-byte value pointed to holds the sentinel -2.
char Scaleform_HashsetCachedNodeEntry_IsEmpty_FontData(__int64 *pValue)
{
    return *pValue == -2;
}

// @f4 0x14230c190  Scaleform/kernel/sf_hash.h:1203
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    int64_t f00;        // +0x00

    bool Scaleform_HashsetNodeEntry_IsEmpty_ushort();
};

bool Cls::Scaleform_HashsetNodeEntry_IsEmpty_ushort()
{
    return f00 == -2;
}

// @f4 0x14230c1a0  Scaleform/kernel/sf_hash.h:505
namespace ns_Scaleform_HashSetBase_ConstIterator_IsEnd_ushort {
struct Inner
{
    uint8_t unknown000[8];
    int64_t unknown008;
};

struct Middle
{
    Inner* inner;
};

struct Outer
{
    Middle* middle;
    int64_t unknown008;
};

bool Scaleform_HashSetBase_ConstIterator_IsEnd_ushort(Outer* object)
{
    Middle* middle = object->middle;
    return middle == nullptr ||
           middle->inner == nullptr ||
           object->unknown008 > middle->inner->unknown008;
}
}   // namespace ns_Scaleform_HashSetBase_ConstIterator_IsEnd_ushort

// @f4 0x14230c1c0  Scaleform/kernel/sf_hash.h:505
namespace ns_Scaleform_HashSetBase_ConstIterator_IsEnd_ResourceId {
struct Inner
{
    uint8_t unknown000[8];
    int64_t unknown008;
};

struct Middle
{
    Inner* inner;
};

struct Outer
{
    Middle* middle;
    int64_t unknown008;
};

bool Scaleform_HashSetBase_ConstIterator_IsEnd_ResourceId(Outer* object)
{
    Middle* middle = object->middle;
    return middle == nullptr ||
           middle->inner == nullptr ||
           object->unknown008 > middle->inner->unknown008;
}
}   // namespace ns_Scaleform_HashSetBase_ConstIterator_IsEnd_ResourceId

// @f4 0x14230c1e0  Scaleform/gfx/GFx_FontCompactor.h:146
namespace ns_Scaleform_GFx_GlyphPathIterator_IsFinished_ArrayPagedLH_POD {
// Scaleform_GFx_GlyphPathIterator_IsFinished_ArrayPagedLH_POD: whether the 32-bit value at +0x1C is zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint32_t unk18;  // 18
    uint32_t value;  // 1C

    bool Scaleform_GFx_GlyphPathIterator_IsFinished_ArrayPagedLH_POD();
};

bool Object::Scaleform_GFx_GlyphPathIterator_IsFinished_ArrayPagedLH_POD()
{
    return value == 0;
}
}   // namespace ns_Scaleform_GFx_GlyphPathIterator_IsFinished_ArrayPagedLH_POD

// @f4 0x14230c1f0  Scaleform/gfx/GFx_FontCompactor.h:146
namespace ns_Scaleform_GFx_GlyphPathIterator_IsFinished_ArrayUnsafeLH_POD {
// Scaleform_GFx_GlyphPathIterator_IsFinished_ArrayUnsafeLH_POD: whether the 32-bit value at +0x1C is zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint32_t unk18;  // 18
    uint32_t value;  // 1C

    bool Scaleform_GFx_GlyphPathIterator_IsFinished_ArrayUnsafeLH_POD();
};

bool Object::Scaleform_GFx_GlyphPathIterator_IsFinished_ArrayUnsafeLH_POD()
{
    return value == 0;
}
}   // namespace ns_Scaleform_GFx_GlyphPathIterator_IsFinished_ArrayUnsafeLH_POD

// @f4 0x14230c200  Scaleform/render/Render_Font.h:232
// Always false (a trivial override).
bool Scaleform_Render_Font_IsHintedRasterGlyph()
{
    return false;
}

// @f4 0x14230c210  Scaleform/gfx/GFx_FontResource.h:489
namespace ns_Scaleform_GFx_FontDataBound_IsHintedRasterGlyph {
// Scaleform_GFx_FontDataBound_IsHintedRasterGlyph: calls virtual function 9 of the object held at +0x38.
// src: reasoned (name unknown)
class Font {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();  // 48
};

struct FontDataBound {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t hRef_pManager;  // 28
    uint64_t hRef_pFontHandle;  // 30
    Font* inner;  // 38

    void Scaleform_GFx_FontDataBound_IsHintedRasterGlyph();
};

void FontDataBound::Scaleform_GFx_FontDataBound_IsHintedRasterGlyph()
{
    inner->Unk09();
}
}   // namespace ns_Scaleform_GFx_FontDataBound_IsHintedRasterGlyph

// @f4 0x14230c220  Scaleform/render/Render_Font.h:225
// Always false (a trivial override).
bool Scaleform_Render_Font_IsHintedVectorGlyph()
{
    return false;
}

// @f4 0x14230c230  Scaleform/gfx/GFx_FontResource.h:483
namespace ns_Scaleform_GFx_FontDataBound_IsHintedVectorGlyph {
// Scaleform_GFx_FontDataBound_IsHintedVectorGlyph: calls virtual function 8 of the object held at +0x38.
// src: reasoned (name unknown)
class Font {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();  // 40
};

struct FontDataBound {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t hRef_pManager;  // 28
    uint64_t hRef_pFontHandle;  // 30
    Font* inner;  // 38

    void Scaleform_GFx_FontDataBound_IsHintedVectorGlyph();
};

void FontDataBound::Scaleform_GFx_FontDataBound_IsHintedVectorGlyph()
{
    inner->Unk08();
}
}   // namespace ns_Scaleform_GFx_FontDataBound_IsHintedVectorGlyph

// @f4 0x14230c240  Scaleform/gfx/GFx_LoadProcess.h:254
// Always true (a trivial override).
bool Scaleform_GFx_LoadProcess_IsLoadingFontShapes()
{
    return true;
}

// @f4 0x14230c250  Scaleform/kernel/sf_allocator.h:381
// Always true (a trivial override).
bool Scaleform_ConstructorMov_int_IsMovable()
{
    return true;
}

// @f4 0x14230c260  Scaleform/kernel/sf_allocator.h:381
// Always true (a trivial override).
bool Scaleform_ConstructorMov_Scaleform_GFx_FontData_AdvanceEntry_IsMovable()
{
    return true;
}

// @f4 0x14230c270  Scaleform/kernel/sf_allocator.h:381
// Always true (a trivial override).
bool Scaleform_ConstructorMov_Scaleform_GFx_Range_IsMovable()
{
    return true;
}

// @f4 0x14230c280  Scaleform/kernel/sf_allocator.h:381
// Always true (a trivial override).
bool Scaleform_ConstructorMov_IsMovable_ShapeDataBase()
{
    return true;
}

// @f4 0x14230c290  Scaleform/gfx/GFx_FontCompactor.h:152
namespace ns_Scaleform_GFx_GlyphPathIterator_IsPathFinished_ArrayPagedLH_POD {
// Scaleform_GFx_GlyphPathIterator_IsPathFinished_ArrayPagedLH_POD: whether the 32-bit value at +0x20 is zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t value;  // 20

    bool Scaleform_GFx_GlyphPathIterator_IsPathFinished_ArrayPagedLH_POD();
};

bool Object::Scaleform_GFx_GlyphPathIterator_IsPathFinished_ArrayPagedLH_POD()
{
    return value == 0;
}
}   // namespace ns_Scaleform_GFx_GlyphPathIterator_IsPathFinished_ArrayPagedLH_POD

// @f4 0x14230c2a0  Scaleform/gfx/GFx_FontCompactor.h:152
namespace ns_Scaleform_GFx_GlyphPathIterator_IsPathFinished_ArrayUnsafeLH_POD {
// Scaleform_GFx_GlyphPathIterator_IsPathFinished_ArrayUnsafeLH_POD: whether the 32-bit value at +0x20 is zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t value;  // 20

    bool Scaleform_GFx_GlyphPathIterator_IsPathFinished_ArrayUnsafeLH_POD();
};

bool Object::Scaleform_GFx_GlyphPathIterator_IsPathFinished_ArrayUnsafeLH_POD()
{
    return value == 0;
}
}   // namespace ns_Scaleform_GFx_GlyphPathIterator_IsPathFinished_ArrayUnsafeLH_POD

// @f4 0x14230c2b0  Scaleform/gfx/GFx_FontResource.cpp:1775
struct NamedRecord
{
    char pad00[0x10];
    unsigned __int64 id;          // 0x10
    unsigned __int64 nameTagged;  // 0x18: low two bits are tags, text starts 0xC into the target
    unsigned int kind;            // 0x20
};

struct RecordKey
{
    void* owner;                         // 0x00
    NamedRecord* record;       // 0x08
};

// True when the key belongs to the owner and its record has the same name, id and kind.
bool Scaleform_GFx_GFxSystemFontResourceKeyInterface_KeyEquals(void* owner, NamedRecord* record, RecordKey* key)
{
    if (owner != key->owner)
        return false;
    NamedRecord* other = key->record;
    const char* name = (const char*)((record->nameTagged & ~(unsigned __int64)3) + 0xC);
    const char* otherName = (const char*)((other->nameTagged & ~(unsigned __int64)3) + 0xC);
    return strcmp(name, otherName) == 0
        && record->id == other->id
        && record->kind == other->kind;
}

// @f4 0x14230c320  Scaleform/render/render_shapedatapacked.h:398
namespace ns_Scaleform_Render_ShapeDataPacked_LineTo_ArrayLH_POD {
// src: PC_PDB_2019 0x14230c320
// Scaleform::Render::ShapeDataPacked<ArrayLH_POD<unsigned char,2,ArrayDefaultPolicy> >::LineTo
// (Scaleform/GFx/GFx_FontResource.cpp): scales the end point to integer units and encodes the edge from the
// last point as a horizontal, vertical or general line, then advances the last point.

namespace Scaleform
{
    struct ArrayDefaultPolicy
    {
    };

    template <class T, int SID, class SizePolicy>
    class ArrayLH_POD
    {
    };

    namespace Render
    {
        // src: PC_PDB_2019 (ShapePosInfo, reduced)
        struct ShapePosInfo
        {
            unsigned int Pos;   // 00
            int StartX;         // 04
            int StartY;         // 08
            int LastX;          // 0C
            int LastY;          // 10
        };

        // src: PC_PDB_2019 (PathDataEncoder<Container>); the edge writers are shared with other encoders
        // (identical code folded), so they are called by address
        template <class Container>
        class PathDataEncoder
        {
        public:
            PathDataEncoder(Container* data, float sfactor) : pData(data), Sfactor(sfactor) {}

            unsigned int Scaleform_Render_PathDataEncoder_WriteHLine_ArrayLH_POD(int dx);           // WriteHLine
            unsigned int Scaleform_Render_PathDataEncoder_WriteVLine_ArrayLH_POD(int dy);           // WriteVLine
            unsigned int Scaleform_Render_PathDataEncoder_WriteLine_ArrayLH_POD(int dx, int dy);   // WriteLine

            Container* pData;   // 00
            float Sfactor;      // 08
        };

        // src: PC_PDB_2019 (ShapeDataInterface, reduced)
        class ShapeDataInterface
        {
        public:
            virtual ~ShapeDataInterface();

            int RefCount;   // 08
        };

        // src: PC_PDB_2019 (ShapeDataPacked<Container>, reduced)
        template <class Container>
        class ShapeDataPacked : public ShapeDataInterface
        {
        public:
            virtual void LineTo(ShapePosInfo* pos, float x, float y);

            Container* pContainer;        // 10
            char Decoder[0x10];           // 18 ShapeDataPackedDecoder<Container>, not used here
            unsigned int StartingPos;     // 28
            float Multiplier;             // 2C
        };

        template <class Container>
        void ShapeDataPacked<Container>::LineTo(ShapePosInfo* pos, float x, float y)
        {
            PathDataEncoder<Container> encoder(pContainer, Multiplier);
            int dx = int(x * Multiplier) - pos->LastX;
            int dy = int(y * Multiplier) - pos->LastY;
            if (dy == 0)
                encoder.Scaleform_Render_PathDataEncoder_WriteHLine_ArrayLH_POD(dx);
            else if (dx == 0)
                encoder.Scaleform_Render_PathDataEncoder_WriteVLine_ArrayLH_POD(dy);
            else
                encoder.Scaleform_Render_PathDataEncoder_WriteLine_ArrayLH_POD(dx, dy);
            pos->LastX += dx;
            pos->LastY += dy;
        }

        template class ShapeDataPacked<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >;
    }
}
}   // namespace ns_Scaleform_Render_ShapeDataPacked_LineTo_ArrayLH_POD

// @f4 0x14230c3a0  Scaleform/render/render_shapedatapacked.h:210
namespace ns_Scaleform_Render_ShapeDataPackedEncoder_LineTo_ArrayLH_POD {
struct Object;
struct ShapePosInfo;

struct Object
{
    uint8_t unknown000[0x8];
    float unknown008;
};

struct ShapePosInfo
{
    uint8_t unknown000[0xc];
    int LastX;
    int LastY;
};

uint32_t Scaleform_Render_PathDataEncoder_WriteHLine_ArrayLH_POD(Object*, int);  // ShapeEncoder::WriteHorizontalEdge (src: f4decomp symbol map)
uint32_t Scaleform_Render_PathDataEncoder_WriteLine_ArrayLH_POD(Object*, int, int);
uint32_t Scaleform_Render_PathDataEncoder_WriteVLine_ArrayLH_POD(Object*, int);  // ShapeEncoder::WriteVerticalEdge (src: f4decomp symbol map)

void Scaleform_Render_ShapeDataPackedEncoder_LineTo(Object* object, ShapePosInfo* pos, float x, float y)
{
    int value;
    int count;

    count = (int)(object->unknown008 * x) - pos->LastX;
    value = (int)(object->unknown008 * y) - pos->LastY;
    if (value == 0)
    {
        Scaleform_Render_PathDataEncoder_WriteHLine_ArrayLH_POD(object, count);
    }
    else if (count == 0)
    {
        Scaleform_Render_PathDataEncoder_WriteVLine_ArrayLH_POD(object, value);
    }
    else
    {
        Scaleform_Render_PathDataEncoder_WriteLine_ArrayLH_POD(object, count, value);
    }
    pos->LastX = pos->LastX + count;
    pos->LastY = pos->LastY + value;
}
}   // namespace ns_Scaleform_Render_ShapeDataPackedEncoder_LineTo_ArrayLH_POD

// @f4 0x14230c440  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_int_AllocatorGH {
inline void* operator new(size_t, void* p) throw() { return p; }

struct Array;
void Scaleform_ArrayDataBase_Reserve_int(Array* a, Array* b, uint64_t newCap);

struct Array {
    uint32_t* data;
    uint64_t size;
    uint64_t capacity;

    void Resize(const uint64_t& newSize)
    {
        if (newSize < size) {
            if (newSize < (capacity >> 1))
                Scaleform_ArrayDataBase_Reserve_int(this, this, newSize);
        } else if (newSize > capacity) {
            Scaleform_ArrayDataBase_Reserve_int(this, this, newSize + (newSize >> 2));
        }
        size = newSize;
    }

    void Scaleform_ArrayData_PushBack_int(const uint32_t* value);
};

void Array::Scaleform_ArrayData_PushBack_int(const uint32_t* val)
{
    Resize(size + 1);
    new (&data[size - 1]) uint32_t(*val);
}
}   // namespace ns_Scaleform_ArrayData_PushBack_int_AllocatorGH

// @f4 0x14230c4c0  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_Range {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;
    extern "C++" void Scaleform_ArrayDataBase_Reserve_Range(void *self, void const * pheapAddr, unsigned __int64 newCapacity);
    namespace GFx { namespace { struct Range { unsigned short a; unsigned short b; }; } }


    template<class T, int SID>
    struct AllocatorGH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }

        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = p;
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T;
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity) { Scaleform_ArrayDataBase_Reserve_Range(this, pheapAddr, newCapacity); }

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x14230c4c0
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template void ArrayData<GFx::Range, AllocatorGH<GFx::Range, 2>, ArrayDefaultPolicy>::PushBack(GFx::Range const& val);
}
}   // namespace ns_Scaleform_ArrayData_PushBack_Range

// @f4 0x14230c560  Scaleform/render/render_shapedatapacked.h:404
namespace ns_Scaleform_Render_ShapeDataPacked_QuadTo_ArrayLH_POD {
// Stand-in for the object that supplies the payload and the scale factor.
struct Placement {
    unsigned char pad00[0x10];
    unsigned long long unk10;   // +0x10: payload qword
    unsigned char pad18[0x14];
    float unk2c;                // +0x2c: scale factor
};

// Stand-in for the block whose two accumulated offsets are updated.
struct ShapePosInfo {
    unsigned char pad00[0x0c];
    int LastX;                  // +0x0c
    int LastY;                  // +0x10
};

// Argument block handed to the sink: a qword payload and a float, 16 bytes wide.
struct Payload {
    unsigned long long unk00;
    float unk08;
};

extern void Scaleform_Render_PathDataEncoder_WriteQuad_ArrayLH_POD(Payload* payload, int d, int r, int e, int b);

void Scaleform_Render_ShapeDataPacked_QuadTo_ArrayLH_POD(Placement* self, ShapePosInfo* pos,
                   float cx, float cy, float ax, float ay)
{
    float f = self->unk2c;
    Payload encoder;
    encoder.unk00 = self->unk10;
    encoder.unk08 = f;

    int e = (int)(f * ax) - pos->LastX;
    int b = (int)(f * ay) - pos->LastY;
    int r = (int)(f * cy) - pos->LastY;
    int d = (int)(f * cx) - pos->LastX;

    Scaleform_Render_PathDataEncoder_WriteQuad_ArrayLH_POD(&encoder, d, r, e, b);

    pos->LastX += e;
    pos->LastY += b;
}
}   // namespace ns_Scaleform_Render_ShapeDataPacked_QuadTo_ArrayLH_POD

// @f4 0x14230c5f0  Scaleform/render/render_shapedatapacked.h:222
namespace ns_Scaleform_Render_ShapeDataPackedEncoder_QuadTo_ArrayLH_POD {
// Scaleform::Render::ShapeDataPackedEncoder<Scaleform::ArrayLH_POD<unsigned char,2,
// Scaleform::ArrayDefaultPolicy> >::QuadTo  // src: PDB 1.10.155

// Writes packed path records into its data array.  src: PDB 1.10.155
struct PathDataEncoder {
    void* Data;
};

// PathDataEncoder::WriteQuad  // src: PDB 1.10.155
void Scaleform_Render_PathDataEncoder_WriteQuad_ArrayLH_POD(PathDataEncoder* pEncoder, int x0, int y0, int x1, int y1);

// Scales incoming float coordinates into packed integer units and appends the quads.
// src: PDB 1.10.155
struct ShapeDataPackedEncoder {
    PathDataEncoder Encoder;
    float Multiplier;
};

// Cursor state of the packed path being written.  src: PDB 1.10.155
struct ShapePosInfo {
    unsigned int Pos;
    int StartX;
    int StartY;
    int LastX;
    int LastY;
};

void Scaleform_Render_ShapeDataPackedEncoder_QuadTo(ShapeDataPackedEncoder* pEncoder, ShapePosInfo* pos, float cx, float cy, float ax, float ay)
{
    int endX = (int)(pEncoder->Multiplier * ax) - pos->LastX;
    int endY = (int)(pEncoder->Multiplier * ay) - pos->LastY;

    Scaleform_Render_PathDataEncoder_WriteQuad_ArrayLH_POD(&pEncoder->Encoder,
                  (int)(pEncoder->Multiplier * cx) - pos->LastX,
                  (int)(pEncoder->Multiplier * cy) - pos->LastY,
                  endX,
                  endY);

    pos->LastX += endX;
    pos->LastY += endY;
}
}   // namespace ns_Scaleform_Render_ShapeDataPackedEncoder_QuadTo_ArrayLH_POD

// @f4 0x14230ec60  Scaleform/gfx/gfx_pathdatastorage.h:217
namespace ns_Scaleform_GFx_PathDataDecoder_ReadChar_ArrayPagedLH_POD {
struct Inner
{
    uint8_t unknown000[0x20];
    uint8_t** unknown020;
};

struct Outer
{
    Inner* unknown000;
};

uint8_t Scaleform_GFx_PathDataDecoder_ReadChar(Outer* object, uint32_t pos)
{
    return object->unknown000->unknown020[(uint64_t)pos >> 12][pos & 0xfff];
}
}   // namespace ns_Scaleform_GFx_PathDataDecoder_ReadChar_ArrayPagedLH_POD

// @f4 0x14230ec90  Scaleform/gfx/gfx_pathdatastorage.h:217
// src: reasoned - reads a byte from a doubly indirect array using an unsigned index.
unsigned char GetIndirectArrayByte(const unsigned char* const* const* values, unsigned int index)
{
    return (**values)[index];
}

// @f4 0x14230eca0  Scaleform/gfx/GFx_FontResource.cpp:643
namespace ns_Scaleform_GFx_FontData_ReadCodeTable {
// "reading code table at offset %d\n"
extern const char str_reading_code_table_at_offset_d[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;
    typedef unsigned char UByte;
    typedef unsigned short UInt16;

    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountImpl : public RefCountImplCore
    {
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    };

    template <class C, int StatType>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType>
    {
    };

    template <class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH
    {
    public:
        UPInt GetSize() const { return Size; }

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, int SID>
    struct AllocatorLH
    {
    };

    template <class C>
    class IdentityHash
    {
    public:
        UPInt operator()(const C& data) const { return (UPInt)data; }
    };

    template <class C, class U, class HashF>
    struct HashNode
    {
        struct NodeRef
        {
            const C* pFirst;
            const U* pSecond;

            NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) {}

            UPInt GetHash() const { return HashF()(*pFirst); }
        };

        struct NodeHashF
        {
            UPInt operator()(const HashNode& data) const { return HashF()(data.First); }
            UPInt operator()(const NodeRef& data) const { return data.GetHash(); }
        };

        struct NodeAltHashF
        {
        };

        HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}
        void operator=(const NodeRef& src)
        {
            First = *src.pFirst;
            Second = *src.pSecond;
        }

        C First;
        U Second;
    };

    template <class C, class HashF>
    class HashsetNodeEntry
    {
    public:
        template <class CRef>
        HashsetNodeEntry(const CRef& key, SPInt next) : NextInChain(next), Value(key) {}
        HashsetNodeEntry(const HashsetNodeEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

        bool IsEmpty() const { return NextInChain == -2; }
        UPInt GetCachedHash(UPInt maskValue) const { return HashF()(Value) & maskValue; }
        void SetCachedHash(UPInt) {}

        SPInt NextInChain;
        C Value;
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        UPInt GetSize() const { return pTable == 0 ? 0 : (UPInt)pTable->EntryCount; }

        void SetCapacity(void* pheapAddr, UPInt newSize)
        {
            UPInt newRawSize = (newSize * 5) / 4;
            if (newRawSize <= GetSize())
                return;
            setRawCapacity(pheapAddr, newRawSize);
        }

        template <class CRef>
        void Add(void* pheapAddr, const CRef& key)
        {
            UPInt hashValue = HashF()(key);
            add(pheapAddr, key, hashValue);
        }

    private:
        Entry& E(UPInt index) { return *(((Entry*)(pTable + 1)) + index); }

        void CheckExpand(void* pheapAddr)
        {
            if (pTable == 0)
                setRawCapacity(pheapAddr, 8);
            else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4)
                setRawCapacity(pheapAddr, (pTable->SizeMask + 1) * 2);
        }

        template <class CRef>
        void add(void* pheapAddr, const CRef& key, UPInt hashValue)
        {
            CheckExpand(pheapAddr);
            hashValue &= pTable->SizeMask;
            pTable->EntryCount++;

            SPInt index = (SPInt)hashValue;
            Entry* naturalEntry = &E(index);
            if (naturalEntry->IsEmpty())
            {
                ::new (naturalEntry) Entry(key, -1);
            }
            else
            {
                SPInt blankIndex = index;
                do
                {
                    blankIndex = (blankIndex + 1) & pTable->SizeMask;
                } while (!E(blankIndex).IsEmpty());

                Entry* blankEntry = &E(blankIndex);
                if (naturalEntry->GetCachedHash(pTable->SizeMask) == (UPInt)index)
                {
                    ::new (blankEntry) Entry(*naturalEntry);
                    naturalEntry->Value = key;
                    naturalEntry->NextInChain = blankIndex;
                }
                else
                {
                    SPInt collidedIndex = (SPInt)naturalEntry->GetCachedHash(pTable->SizeMask);
                    for (;;)
                    {
                        Entry* e = &E(collidedIndex);
                        if (e->NextInChain == index)
                        {
                            ::new (blankEntry) Entry(*naturalEntry);
                            e->NextInChain = blankIndex;
                            break;
                        }
                        collidedIndex = e->NextInChain;
                    }
                    naturalEntry->Value = key;
                    naturalEntry->NextInChain = -1;
                }
            }
            naturalEntry->SetCachedHash(hashValue);
        }

        void setRawCapacity(void* pheapAddr, UPInt newSize);

    public:
        TableType* pTable;
    };

    template <class C, class U, class HashF, class Allocator, class HashNodeT, class Entry>
    class Hash
    {
    public:
        typedef HashSetBase<HashNodeT, typename HashNodeT::NodeHashF, typename HashNodeT::NodeAltHashF, Allocator, Entry> Container;

        void SetCapacity(UPInt newSize) { mHash.SetCapacity(this, newSize); }
        void Add(const C& key, const U& value)
        {
            typename HashNodeT::NodeRef e(key, value);
            mHash.Add(this, e);
        }

        Container mHash;
    };

    template <class C, class U, int SID, class HashF = IdentityHash<C> >
    class HashIdentityLH : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode<C, U, HashF>, HashsetNodeEntry<HashNode<C, U, HashF>, typename HashNode<C, U, HashF>::NodeHashF> >
    {
    };

    namespace Render
    {
        class Font : public RefCountBase<Font, 75>
        {
        public:
            float Ascent;
            float Descent;
            float Leading;
            unsigned int Flags;
            short LowerCaseTop;
            short UpperCaseTop;
            void* hRef[2];
        };
    }

    namespace GFx
    {
        class Stream;
        class TextureGlyphData;
        class ShapeDataBase;

        template <class Derived>
        class LogBase
        {
        public:
            virtual ~LogBase();
            void LogParse(const char* pfmt, ...) const;
        };

        class Stream : public LogBase<Stream>
        {
        public:
            int Tell() const { return int(FilePos - DataSize + Pos); }
            void Align() { UnusedBits = 0; }

            UByte ReadU8()
            {
                Align();
                EnsureBufferSize1();
                return pBuffer[Pos++];
            }

            UInt16 ReadU16()
            {
                Align();
                EnsureBufferSize(2);
                UInt16 val = UInt16(pBuffer[Pos] | (pBuffer[Pos + 1] << 8));
                Pos += 2;
                return val;
            }

            bool EnsureBufferSize(int size)
            {
                if (int(DataSize - Pos) < size)
                    return PopulateBuffer(size);
                return true;
            }

            bool EnsureBufferSize1()
            {
                if (int(DataSize - Pos) < 1)
                    return PopulateBuffer1();
                return true;
            }

        private:
            bool PopulateBuffer(int size);
            bool PopulateBuffer1();

        public:
            void* pLog;
            void* pParseControl;
            unsigned ParseFlags;
            void* pInput;
            UByte CurrentByte;
            UByte UnusedBits;
            void* FileName[2];
            int TagStack[2];
            unsigned TagStackEntryCount;
            unsigned Pos;
            unsigned DataSize;
            unsigned FilePos;
            bool ResyncFile;
            UByte* pBuffer;
            unsigned BufferSize;
            UByte BuiltinBuffer[512];
        };

        class FontData : public Render::Font
        {
        public:
            enum
            {
                FF_WideCodes = 0x4000
            };

            struct AdvanceEntry;

            void ReadCodeTable(Stream* in);
            bool AreWideCodes() const { return (Flags & FF_WideCodes) != 0; }

            char* Name;
            Ptr<TextureGlyphData> pTGData;
            ArrayLH<Ptr<ShapeDataBase>, 261> Glyphs;
            HashIdentityLH<UInt16, UInt16, 261> CodeTable;
            ArrayLH<AdvanceEntry, 261> AdvanceTable;
            void* KerningPairs;
        };

        // src: PC_PDB_2019 0x14230eca0
        void FontData::ReadCodeTable(Stream* in)
        {
            in->LogParse(str_reading_code_table_at_offset_d, in->Tell());

            CodeTable.SetCapacity(Glyphs.GetSize());

            if (AreWideCodes())
            {
                for (UPInt i = 0, n = Glyphs.GetSize(); i < n; i++)
                    CodeTable.Add(in->ReadU16(), (UInt16)i);
            }
            else
            {
                for (UPInt i = 0, n = Glyphs.GetSize(); i < n; i++)
                    CodeTable.Add(in->ReadU8(), (UInt16)i);
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_FontData_ReadCodeTable

// @f4 0x14230eee0  Scaleform/gfx/GFx_FontCompactor.h:194
namespace ns_Scaleform_GFx_GlyphPathIterator_ReadEdge_ArrayUnsafeLH_POD {
// Vector-path outline iterator used by the compacted font reader: reads one
// edge of the current glyph outline and moves the pen.   // src: PDB 1.10.155

// Scaleform::GFx::PathDataDecoder<Scaleform::ArrayUnsafeLH_POD<unsigned char,261> >
//   // src: PDB 1.10.155
struct PathDataDecoder
{
    const void* pData;
};

// Scaleform::GFx::GlyphPathIterator<Scaleform::ArrayUnsafeLH_POD<unsigned char,261> >
//   // src: PDB 1.10.155
struct GlyphPathIterator
{
    PathDataDecoder Data;
    unsigned int Pos;
    __int16 XMin;
    __int16 YMin;
    __int16 XMax;
    __int16 YMax;
    int MoveX;
    int MoveY;
    unsigned int NumContours;
    unsigned int NumEdges;
    unsigned int EdgePos;
    bool JumpToPos;
    void ReadEdge(int* edge);
};

// Scaleform::GFx::PathDataDecoder<...>::ReadEdge(unsigned int, int*)  // src: PDB 1.10.155
extern unsigned int Scaleform_GFx_PathDataDecoder_ReadEdge(PathDataDecoder* pdecoder, unsigned int pos, int* edge);

void GlyphPathIterator::ReadEdge(int* edge)
{
    EdgePos += Scaleform_GFx_PathDataDecoder_ReadEdge(&Data, EdgePos, edge);
    switch (*edge)
    {
    case 0:
        MoveX += edge[1];
        *edge = 2;
        edge[1] = MoveX;
        edge[2] = MoveY;
        break;
    case 1:
        MoveY += edge[1];
        *edge = 2;
        edge[1] = MoveX;
        edge[2] = MoveY;
        break;
    case 2:
        MoveX += edge[1];
        MoveY += edge[2];
        edge[1] = MoveX;
        edge[2] = MoveY;
        break;
    case 3:
        MoveX += edge[1];
        MoveY += edge[2];
        edge[1] = MoveX;
        edge[2] = MoveY;
        MoveX += edge[3];
        MoveY += edge[4];
        edge[3] = MoveX;
        edge[4] = MoveY;
        break;
    default:
        break;
    }
    if (NumEdges)
        NumEdges--;
    if (!NumEdges && JumpToPos)
        Pos = EdgePos;
}
}   // namespace ns_Scaleform_GFx_GlyphPathIterator_ReadEdge_ArrayUnsafeLH_POD

// @f4 0x14230fc20  Scaleform/gfx/GFx_FontResource.cpp:586
namespace ns_Scaleform_GFx_FontData_ReadFontInfo {
// src: PC_PDB_2019 0x14230fc20 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, enum values, helpers)
namespace Scaleform
{
    class SysAllocPaged;
    struct AllocInfo;

    // src: PDB 1.10.155 (class and its first slots)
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
        virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info) = 0;
        virtual void* Realloc(void* old, size_t newSize) = 0;
        virtual void Free(void* memory) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (member, GetHeap)
    class StringDH
    {
    public:
        MemoryHeap* GetHeap() const { return pHeap; }

        uint8_t unknown000[0x8];
        MemoryHeap* pHeap;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (members, FontFlags, flag helpers)
        class Font
        {
        public:
            enum FontFlags
            {
                FF_Italic = 1,
                FF_Bold = 2,
                FF_CodePage_Mask = 0x300,
                FF_CodePage_Unicode = 0,
                FF_CodePage_Ansi = 0x100,
                FF_CodePage_ShiftJis = 0x200,
                FF_WideCodes = 0x4000
            };

            virtual ~Font();

            bool IsItalic() const { return (Flags & FF_Italic) != 0; }
            bool IsBold() const { return (Flags & FF_Bold) != 0; }
            FontFlags GetCodePage() const { return FontFlags(Flags & FF_CodePage_Mask); }

            void SetItalic(bool italic)
            {
                if (italic)
                {
                    Flags |= FF_Italic;
                }
                else
                {
                    Flags &= ~FF_Italic;
                }
            }

            void SetBold(bool bold)
            {
                if (bold)
                {
                    Flags |= FF_Bold;
                }
                else
                {
                    Flags &= ~FF_Bold;
                }
            }

            void SetCodePage(FontFlags codePage)
            {
                Flags = (Flags & ~FF_CodePage_Mask) | (codePage & FF_CodePage_Mask);
            }

            void SetWideCodes(bool wide)
            {
                if (wide)
                {
                    Flags |= FF_WideCodes;
                }
                else
                {
                    Flags &= ~FF_WideCodes;
                }
            }

            uint8_t unknown008[0x14];
            unsigned int Flags;
            uint8_t unknown020[0x18];
        };
    }

    namespace GFx
    {
        class Stream;

        // src: PDB 1.10.155 (enum values)
        enum TagType
        {
            Tag_DefineFontInfo = 13,
            Tag_DefineFontInfo2 = 0x3e
        };

        template <class T> class LogBase;

        // src: PDB 1.10.155 (slot 0, LogParse)
        template <>
        class LogBase<Stream>
        {
        public:
            virtual ~LogBase();

            void LogParse(const char* format, ...) const;
        };

        // src: PDB 1.10.155 (base, members, readers)
        class Stream : public LogBase<Stream>
        {
        public:
            void Align() { UnusedBits = 0; }

            bool EnsureBufferSize1()
            {
                Align();
                if (int(DataSize) - int(Pos) < 1)
                {
                    return PopulateBuffer1();
                }
                return true;
            }

            unsigned char ReadU8()
            {
                EnsureBufferSize1();
                return pBuffer[Pos++];
            }

            char* ReadStringWithLength(MemoryHeap* heap);
            bool IsVerboseParse() const;
            MemoryHeap* GetHeap() const { return FileName.GetHeap(); }

            uint8_t unknown008[0x21];
            unsigned char UnusedBits;
            uint8_t unknown02a[0x6];
            StringDH FileName;
            uint8_t unknown040[0xc];
            unsigned int Pos;
            unsigned int DataSize;
            uint8_t unknown054[0xc];
            unsigned char* pBuffer;

        private:
            bool PopulateBuffer1();
        };

        // src: PDB 1.10.155 (base, member)
        class FontData : public Render::Font
        {
        public:
            void ReadFontInfo(Stream* in, TagType tagType);

        private:
            void ReadCodeTable(Stream* in);

        public:
            char* Name;
        };

        void FontData::ReadFontInfo(Stream* in, TagType tagType)
        {
            if (Name)
            {
                Scaleform_Memory_pGlobalHeap->Free(Name);
                Name = 0;
            }
            Name = in->ReadStringWithLength(in->GetHeap());

            unsigned char fontFlags = in->ReadU8();
            unsigned char language = 0;
            if (tagType == Tag_DefineFontInfo2)
            {
                language = in->ReadU8();
            }

            if (fontFlags & 0x10)
            {
                SetCodePage(FF_CodePage_ShiftJis);
            }
            else if (fontFlags & 0x08)
            {
                SetCodePage(FF_CodePage_Ansi);
            }
            else
            {
                SetCodePage(FF_CodePage_Unicode);
            }
            SetItalic((fontFlags & 0x04) != 0);
            SetBold((fontFlags & 0x02) != 0);
            SetWideCodes((fontFlags & 0x01) != 0);

            if (in->IsVerboseParse())
            {
                if (tagType == Tag_DefineFontInfo)
                {
                    in->LogParse("reading DefineFontInfo\n");
                }
                else
                {
                    in->LogParse("reading DefineFontInfo2\n");
                }
                in->LogParse("  Name = %s\n", Name ? Name : "(none)");

                const char* codePageName = "Unicode";
                if (GetCodePage() == FF_CodePage_ShiftJis)
                {
                    codePageName = "ShiftJIS";
                }
                else if (GetCodePage() == FF_CodePage_Ansi)
                {
                    codePageName = "ANSI";
                }
                in->LogParse("  CodePage = %s, Italic = %d, Bold = %d\n", codePageName, IsItalic(), IsBold());
                if (tagType == Tag_DefineFontInfo2)
                {
                    in->LogParse("  LangCode = %d\n", language);
                }
            }

            ReadCodeTable(in);
        }
    }
}
}   // namespace ns_Scaleform_GFx_FontData_ReadFontInfo

// @f4 0x14230fe10  Scaleform/gfx/gfx_pathdatastorage.h:683
namespace ns_Scaleform_GFx_PathDataDecoder_ReadRawEdge_ArrayPagedLH_POD {
extern const uint8_t Scaleform_GFx_PathDataDecoder_Sizes_ArrayPagedLH_POD[];   // extra byte count by low nibble of the first byte

struct PageTable
{
    char pad00[0x20];
    uint8_t** pages;        // 0x20
};

struct Reader
{
    PageTable* table;

    uint8_t ReadByte(uint32_t position)
    {
        return table->pages[position >> 12][position & 0xfff];
    }
};

// Copies one variable-length record starting at position into out; returns its length.
uint32_t Scaleform_GFx_PathDataDecoder_ReadRawEdge(Reader* reader, uint32_t pos, uint8_t* data)
{
    uint8_t first = reader->ReadByte(pos++);
    *data++ = first;
    uint32_t extra = Scaleform_GFx_PathDataDecoder_Sizes_ArrayPagedLH_POD[first & 0xf];
    for (uint32_t i = 0; i < extra; ++i)
        *data++ = reader->ReadByte(pos++);
    return extra + 1;
}
}   // namespace ns_Scaleform_GFx_PathDataDecoder_ReadRawEdge_ArrayPagedLH_POD

// @f4 0x14230fea0  Scaleform/gfx/gfx_pathdatastorage.h:683
namespace ns_Scaleform_GFx_PathDataDecoder_ReadRawEdge_ArrayUnsafeLH_POD {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

extern "C" const unsigned char Scaleform_GFx_PathDataDecoder_Sizes_ArrayUnsafeLH_POD[16];

namespace Scaleform {
struct ArrayDefaultPolicy {};
template <class T, int SID, class SizePolicy>
class ArrayDH {
public:
    const T& operator[](size_t index) const { return Data[index]; }
    T* Data;
    size_t Size;
};

namespace Render {
class PathDataPackerTypes {};

template <class ContainerType>
class PathDataDecoder : public PathDataPackerTypes {
public:
    unsigned ReadRawEdge(unsigned pos, unsigned char* data) const;
    const ContainerType* Data;
};

// src: PC_PDB_2019 0x14230fea0
template <>
unsigned PathDataDecoder<ArrayDH<unsigned char, 2, ArrayDefaultPolicy> >::ReadRawEdge(unsigned pos, unsigned char* data) const
{
    unsigned i;
    data[0] = (*Data)[pos++];
    unsigned nb = Scaleform_GFx_PathDataDecoder_Sizes_ArrayUnsafeLH_POD[data[0] & 0xF];
    ++data;
    for (i = 0; i < nb; ++i) {
        *data++ = (*Data)[pos++];
    }
    return nb + 1;
}
}
}
}   // namespace ns_Scaleform_GFx_PathDataDecoder_ReadRawEdge_ArrayUnsafeLH_POD

// @f4 0x142310270  Scaleform/gfx/gfx_pathdatastorage.h:698
namespace ns_Scaleform_GFx_PathDataDecoder_ReadUInt30_ArrayUnsafeLH_POD {
struct ByteBuffer
{
    const uint8_t* data;
};

// Reads a value packed in 1-4 bytes: the low two bits of the first byte give the extra byte count, the remaining
// bits form the low six bits of the value. Returns the number of bytes read.
struct PackedReader
{
    ByteBuffer* buffer;

    uint32_t Scaleform_GFx_PathDataDecoder_ReadUInt30(uint32_t position, uint32_t* value) const;
};

uint32_t PackedReader::Scaleform_GFx_PathDataDecoder_ReadUInt30(uint32_t pos, uint32_t* v) const
{
    const uint8_t* data = buffer->data;
    uint32_t low = data[pos];
    uint32_t extra = low & 3;
    low >>= 2;
    switch (extra)
    {
    case 0:
        *v = low;
        return 1;
    case 1:
        *v = (data[pos + 1] << 6) | low;
        return 2;
    case 2:
        *v = (((data[pos + 2] << 8) | data[pos + 1]) << 6) | low;
        return 3;
    default:
        *v = (((((data[pos + 3] << 8) | data[pos + 2]) << 8) | data[pos + 1]) << 6) | low;
        return 4;
    }
}
}   // namespace ns_Scaleform_GFx_PathDataDecoder_ReadUInt30_ArrayUnsafeLH_POD

// @f4 0x1423103e0  Scaleform/gfx/GFx_FontResource.cpp:1757
extern void Scaleform_RefCountImpl_Release(void* value);

void Scaleform_GFx_GFxSystemFontResourceKeyInterface_Release(void*, void* value)
{
    Scaleform_RefCountImpl_Release(value);
}

// @f4 0x1423103f0  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_int_AllocatorGH {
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

	// src: PC_PDB_2019 0x1423103f0
	template <>
	void ArrayDataBase<int, AllocatorGH<int, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
			return;
		if (newCapacity < Policy.GetMinCapacity())
			newCapacity = Policy.GetMinCapacity();
		if (newCapacity == 0) {
			if (Data) {
				AllocatorGH<int, 2>::Free(Data);
				Data = 0;
			}
			Policy.SetCapacity(0);
		} else {
			UPInt gran = Policy.GetGranularity();
			newCapacity = (newCapacity + gran - 1) / gran * gran;
			if (Data)
				Data = (int*)AllocatorGH<int, 2>::Realloc(Data, sizeof(int) * newCapacity);
			else
				Data = (int*)AllocatorGH<int, 2>::Alloc(pheapAddr, sizeof(int) * newCapacity);
			Policy.SetCapacity(newCapacity);
		}
	}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_int_AllocatorGH

// @f4 0x142310490  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_FontData {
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
		virtual void v10();
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
		virtual void v13();
		virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
	};
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
	class Memory {
	public:
		static void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(thisPtr, size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
		static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
	};

	template <int Stat>
	class AllocatorBaseLH {
	public:
		static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(Stat)); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	namespace GFx { namespace FontData { struct AdvanceEntry { char data[12]; }; } }

	template <class T, int Stat>
	struct AllocatorLH : AllocatorBaseLH<Stat> {
		static bool IsMovable() { return true; }
	};

	struct ArrayDefaultPolicy {
		UPInt Capacity;
		UPInt GetMinCapacity() const { return 0; }
		UPInt GetGranularity() const { return 4; }
		bool NeverShrinking() const { return false; }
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

	// src: PC_PDB_2019 0x142310490
	template <>
	void ArrayDataBase<GFx::FontData::AdvanceEntry, AllocatorLH<GFx::FontData::AdvanceEntry, 261>, ArrayDefaultPolicy >::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		typedef AllocatorLH<GFx::FontData::AdvanceEntry, 261> Alloc;
		if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
			return;
		if (newCapacity < Policy.GetMinCapacity())
			newCapacity = Policy.GetMinCapacity();
		if (newCapacity == 0) {
			if (Data) {
				Alloc::Free(Data);
				Data = 0;
			}
			Policy.SetCapacity(0);
		} else {
			UPInt gran = Policy.GetGranularity();
			UPInt capacity = (newCapacity + gran - 1) / gran * gran;
			if (Data)
				Data = (GFx::FontData::AdvanceEntry*)Alloc::Realloc(Data, sizeof(GFx::FontData::AdvanceEntry) * capacity);
			else
				Data = (GFx::FontData::AdvanceEntry*)Alloc::Alloc(pheapAddr, sizeof(GFx::FontData::AdvanceEntry) * capacity);
			Policy.SetCapacity(capacity);
		}
	}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_FontData

// @f4 0x142310530  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_Range {
extern "C" { extern void* const Scaleform_Memory_pGlobalHeap; }

namespace Scaleform {
namespace GFx {
namespace { struct Range { unsigned int value; }; }
}}

typedef unsigned __int64 UPInt;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt Capacity;
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    bool NeverShrinking() const { return false; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt c) { Capacity = c; }
};

class Heap {
public:
    virtual void v00()=0; virtual void v01()=0; virtual void v02()=0;
    virtual void v03()=0; virtual void v04()=0; virtual void v05()=0;
    virtual void v06()=0; virtual void v07()=0; virtual void v08()=0;
    virtual void v09()=0;
    virtual void* Alloc(UPInt, unsigned*)=0;
    virtual void* Realloc(void*, UPInt)=0;
    virtual void Free(void*)=0;
};

template<class T, int SID> struct AllocatorGH
{
    static void* Alloc(void const*, UPInt size)
    {
        unsigned flags = 2;
        return ((Heap*)Scaleform_Memory_pGlobalHeap)->Alloc(size, &flags);
    }
    static void* Realloc(void const*, void* p, UPInt size)
    {
        return ((Heap*)Scaleform_Memory_pGlobalHeap)->Realloc(p, size);
    }
    static void Free(void* p) { if (p) ((Heap*)Scaleform_Memory_pGlobalHeap)->Free(p); }
};

template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    T* Data;
    UPInt Size;
    SizePolicy Policy;

    // src: PC_PDB_2019 0x142310530
    void Reserve(void const* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < GetCapacity()) return;
        if (newCapacity < Policy.GetMinCapacity()) newCapacity = Policy.GetMinCapacity();
        if (newCapacity == 0) {
            if (Data) { Allocator::Free(Data); Data = 0; }
            Policy.SetCapacity(0);
        } else {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data) {
                Data = (T*)Allocator::Realloc(pheapAddr, Data, sizeof(T) * newCapacity);
            } else {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }
    UPInt GetCapacity() const { return Policy.GetCapacity(); }
};

} // namespace Scaleform

// src: PC_PDB_2019 0x142310530
template void Scaleform::ArrayDataBase<Scaleform::GFx::Range, Scaleform::AllocatorGH<Scaleform::GFx::Range,2>, Scaleform::ArrayDefaultPolicy>::Reserve(void const*, UPInt);
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_Range

// @f4 0x1423105d0  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_ShapeDataBase {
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
		virtual void v10();
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
		virtual void v13();
		virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
	};
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
	class Memory {
	public:
		static void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(thisPtr, size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
		static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
	};

	template <int Stat>
	class AllocatorBaseLH {
	public:
		static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(Stat)); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	namespace GFx { class ShapeDataBase; }
	template <class T> class Ptr { T* pObject; };

	template <class T, int Stat>
	struct AllocatorLH : AllocatorBaseLH<Stat> {
		static bool IsMovable() { return true; }
	};

	struct ArrayDefaultPolicy {
		UPInt Capacity;
		UPInt GetMinCapacity() const { return 0; }
		UPInt GetGranularity() const { return 4; }
		bool NeverShrinking() const { return false; }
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

	typedef Ptr<GFx::ShapeDataBase> E;
	// src: PC_PDB_2019 0x1423105d0
	template <>
	void ArrayDataBase<E, AllocatorLH<E, 261>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		typedef AllocatorLH<E, 261> Alloc;
		if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
			return;
		if (newCapacity < Policy.GetMinCapacity())
			newCapacity = Policy.GetMinCapacity();
		if (newCapacity == 0) {
			if (Data) {
				Alloc::Free(Data);
				Data = 0;
			}
			Policy.SetCapacity(0);
		} else {
			UPInt gran = Policy.GetGranularity();
			UPInt capacity = (newCapacity + gran - 1) / gran * gran;
			if (Data)
				Data = (E*)Alloc::Realloc(Data, sizeof(E) * capacity);
			else
				Data = (E*)Alloc::Alloc(pheapAddr, sizeof(E) * capacity);
			Policy.SetCapacity(capacity);
		}
	}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_ShapeDataBase

// @f4 0x142310670  Scaleform/kernel/sf_arrayunsafe.h:98
namespace ns_Scaleform_ArrayUnsafeBase_char_Scaleform_AllocatorGH_POD_char_2_Reserve {
class MemoryHeap
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void* Allocate(unsigned long long size, const unsigned int& alignment);
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct Buffer
{
    void* data;
    unsigned long long used;
    unsigned long long capacity;
};

void Scaleform_ArrayUnsafeBase_char_Scaleform_AllocatorGH_POD_char_2_Reserve(Buffer* buffer, unsigned long long cap, unsigned long long extraTail)
{
    if (cap > buffer->capacity)
    {
        if (buffer->data)
            Scaleform_Memory_pGlobalHeap->Deallocate(buffer->data);
        buffer->capacity = cap + extraTail;
        buffer->data = buffer->capacity ? Scaleform_Memory_pGlobalHeap->Allocate(buffer->capacity, 2) : 0;
    }
    buffer->used = 0;
}
}   // namespace ns_Scaleform_ArrayUnsafeBase_char_Scaleform_AllocatorGH_POD_char_2_Reserve

// @f4 0x142310720  Scaleform/kernel/sf_arrayunsafe.h:98
namespace ns_Scaleform_ArrayUnsafeBase_Reserve_AllocatorGH_POD {
// The allocator singleton: a virtual interface whose Allocate and Free slots the buffer uses.  src: reasoned name
class MemoryHeap {
public:
    virtual void unknown00();
    virtual void unknown08();
    virtual void unknown10();
    virtual void unknown18();
    virtual void unknown20();
    virtual void unknown28();
    virtual void unknown30();
    virtual void unknown38();
    virtual void unknown40();
    virtual void unknown48();
    virtual void* Allocate(uint64_t size, int32_t* type);  // 0x50
    virtual void unknown58();
    virtual void Free(void* object);  // 0x60
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

// The block and the write position inside it.  src: reasoned name
struct BufferHead {
    void* data;         // 0x00
    uint64_t length;    // 0x08
};

// A growable byte buffer: the stored block with its write position, and the bytes it can hold.  src: reasoned name
struct ByteBuffer {
    BufferHead head;    // 0x00
    uint64_t capacity;  // 0x10
};

// Empties the buffer and makes sure it can hold the requested number of bytes plus the spare room,
// releasing the old block and allocating a larger one only when the capacity falls short.
// src: reasoned name
void ByteBuffer_Reset(ByteBuffer* self, uint64_t cap, uint64_t extraTail)
{
    if (cap > self->capacity) {
        if (self->head.data)
            Scaleform_Memory_pGlobalHeap->Free(self->head.data);

        uint64_t capacity = cap + extraTail;
        self->capacity = capacity;

        if (capacity != 0) {
            int32_t type = 2;
            self->head.data = Scaleform_Memory_pGlobalHeap->Allocate(capacity, &type);
            self->head.length = 0;
            return;
        }

        memset(&self->head, 0, sizeof(self->head));
        return;
    }

    self->head.length = 0;
}
}   // namespace ns_Scaleform_ArrayUnsafeBase_Reserve_AllocatorGH_POD

// @f4 0x142310890  Scaleform/kernel/sf_array.h:458
namespace ns_Scaleform_ArrayBase_Resize_ShapeDataBase {
struct Object
{
    void** elements;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_ShapeDataBase(Object* object, Object* other, uint64_t count);

void Scaleform_ArrayBase_Resize_ShapeDataBase(Object* object, uint64_t newSize)
{
    uint64_t oldCount = object->count;
    Scaleform_ArrayDataBase_ResizeNoConstruct_ShapeDataBase(object, object, newSize);
    if (newSize > oldCount)
    {
        void** element = object->elements + oldCount;
        uint64_t remaining = newSize - oldCount;
        for (; remaining != 0; --remaining)
        {
            if (element)
                *element = nullptr;
            ++element;
        }
    }
}
}   // namespace ns_Scaleform_ArrayBase_Resize_ShapeDataBase

// @f4 0x1423108f0  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_FontData {
struct UnkArray
{
    void* data;            // 00
    unsigned __int64 size;     // 08
    unsigned __int64 capacity; // 10
};

void Scaleform_ArrayDataBase_Reserve_FontData(UnkArray* a_this, UnkArray* a_array, unsigned __int64 a_capacity);

void Scaleform_ArrayData_Resize_FontData(UnkArray* a_this, unsigned __int64 newSize)
{
    if (newSize < a_this->size) {
        if (newSize < a_this->capacity / 2) {
            Scaleform_ArrayDataBase_Reserve_FontData(a_this, a_this, newSize);
        }
    } else if (newSize > a_this->capacity) {
        Scaleform_ArrayDataBase_Reserve_FontData(a_this, a_this, newSize + newSize / 4);
    }
    a_this->size = newSize;
}
}   // namespace ns_Scaleform_ArrayData_Resize_FontData

// @f4 0x142310970  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_ShapeDataBase {
struct Array
{
    void Scaleform_ArrayDataBase_ResizeNoConstruct_ShapeDataBase(Array* array, uint64_t size); // changes the storage and the size
    void Scaleform_ArrayData_Resize_ShapeDataBase(uint64_t size);

    void**   data; // 0x00
    uint64_t size; // 0x08
};

// Resizes the array; new elements start out null.
void Array::Scaleform_ArrayData_Resize_ShapeDataBase(uint64_t newSize)
{
    uint64_t oldSize = this->size;
    Scaleform_ArrayDataBase_ResizeNoConstruct_ShapeDataBase(this, newSize);
    if (newSize > oldSize)
    {
        void** element = data + oldSize;
        for (uint64_t remaining = newSize - oldSize; remaining != 0; --remaining, ++element)
        {
            new (element) void*(NULL);
        }
    }
}
}   // namespace ns_Scaleform_ArrayData_Resize_ShapeDataBase

// @f4 0x1423109d0  Scaleform/kernel/sf_arrayunsafe.h:122
namespace ns_Scaleform_ArrayUnsafeBase_char_Scaleform_AllocatorGH_POD_char_2_Resize {
struct Object
{
    uint8_t unknown000[0x8];
    uint64_t unknown008;
};

void Scaleform_ArrayUnsafeBase_char_Scaleform_AllocatorGH_POD_char_2_Reserve(Object* object, uint64_t value);

void Scaleform_ArrayUnsafeBase_char_Scaleform_AllocatorGH_POD_char_2_Resize(Object* object, uint64_t size)
{
    Scaleform_ArrayUnsafeBase_char_Scaleform_AllocatorGH_POD_char_2_Reserve(object, size);
    object->unknown008 = size;
}
}   // namespace ns_Scaleform_ArrayUnsafeBase_char_Scaleform_AllocatorGH_POD_char_2_Resize

// @f4 0x142310a00  Scaleform/kernel/sf_arrayunsafe.h:122
namespace ns_Scaleform_ArrayUnsafeBase_Resize_AllocatorGH_POD {
struct Object
{
    uint8_t unknown000[0x8];
    uint64_t unknown008;
};

void Scaleform_ArrayUnsafeBase_Reserve_AllocatorGH_POD(Object* object, uint64_t value);

void Scaleform_ArrayUnsafeBase_Resize_AllocatorGH_POD(Object* object, uint64_t size)
{
    Scaleform_ArrayUnsafeBase_Reserve_AllocatorGH_POD(object, size);
    object->unknown008 = size;
}
}   // namespace ns_Scaleform_ArrayUnsafeBase_Resize_AllocatorGH_POD

// @f4 0x142310a30  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_int_AllocatorGH {
// Sets the element count of a growable buffer, reallocating when it outgrows or shrinks well below its capacity.
struct GrowBuffer
{
    void* data;
    unsigned long long size;
    unsigned long long capacity;
};

void Scaleform_ArrayDataBase_Reserve_int(GrowBuffer* buffer, void* context, unsigned long long newCapacity);

void Scaleform_ArrayDataBase_ResizeNoConstruct_int(GrowBuffer* buffer, void* pheapAddr, unsigned long long newSize)
{
    if (newSize < buffer->size) {
        if (newSize < (buffer->capacity >> 1)) {
            Scaleform_ArrayDataBase_Reserve_int(buffer, pheapAddr, newSize);
        }
    } else if (newSize > buffer->capacity) {
        Scaleform_ArrayDataBase_Reserve_int(buffer, pheapAddr, newSize + (newSize >> 2));
    }
    buffer->size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_int_AllocatorGH

// @f4 0x142310a90  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_FontData {
// Sets the element count of a growable buffer, reallocating when it outgrows or shrinks well below its capacity.
struct GrowBuffer
{
    void* data;
    unsigned long long size;
    unsigned long long capacity;
};

void Scaleform_ArrayDataBase_Reserve_FontData(GrowBuffer* buffer, void* context, unsigned long long newCapacity);

void Scaleform_ArrayDataBase_ResizeNoConstruct_FontData(GrowBuffer* buffer, void* pheapAddr, unsigned long long newSize)
{
    if (newSize < buffer->size) {
        if (newSize < (buffer->capacity >> 1)) {
            Scaleform_ArrayDataBase_Reserve_FontData(buffer, pheapAddr, newSize);
        }
    } else if (newSize > buffer->capacity) {
        Scaleform_ArrayDataBase_Reserve_FontData(buffer, pheapAddr, newSize + (newSize >> 2));
    }
    buffer->size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_FontData

// @f4 0x142310af0  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Range {
// Sets the element count of a growable buffer, reallocating when it outgrows or shrinks well below its capacity.
struct GrowBuffer
{
    void* data;
    unsigned long long size;
    unsigned long long capacity;
};

void Scaleform_ArrayDataBase_Reserve_Range(GrowBuffer* buffer, void* context, unsigned long long newCapacity);

void Scaleform_ArrayDataBase_ResizeNoConstruct_Range(GrowBuffer* buffer, void* pheapAddr, unsigned long long newSize)
{
    if (newSize < buffer->size) {
        if (newSize < (buffer->capacity >> 1)) {
            Scaleform_ArrayDataBase_Reserve_Range(buffer, pheapAddr, newSize);
        }
    } else if (newSize > buffer->capacity) {
        Scaleform_ArrayDataBase_Reserve_Range(buffer, pheapAddr, newSize + (newSize >> 2));
    }
    buffer->size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Range

// @f4 0x142310b50  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_ShapeDataBase {
struct Object;

void Scaleform_RefCountImpl_Release(Object* object); // releases a reference

struct Allocator;

// Releases count entries, last to first.
inline void DestroyEntries(Object** first, uint64_t count)
{
    Object** entry = first + count - 1;
    if (count)
    {
        do
        {
            if (*entry)
            {
                Scaleform_RefCountImpl_Release(*entry);
            }
            --entry;
        } while (--count);
    }
}

// An array of counted pointers.
struct Array
{
    void Scaleform_ArrayDataBase_ResizeNoConstruct_ShapeDataBase(Allocator* allocator, uint64_t newSize);
    void Scaleform_ArrayDataBase_Reserve_ShapeDataBase(Allocator* allocator, uint64_t capacity); // reallocates the storage

    Object** data;     // 0x00
    uint64_t           size;     // 0x08
    uint64_t           capacity; // 0x10
};

// Resizes the array, releasing removed entries and shrinking or growing the storage as needed.
void Array::Scaleform_ArrayDataBase_ResizeNoConstruct_ShapeDataBase(Allocator* pheapAddr, uint64_t newSize)
{
    if (newSize < size)
    {
        DestroyEntries(data + newSize, size - newSize);
        if (newSize < capacity >> 1)
        {
            Scaleform_ArrayDataBase_Reserve_ShapeDataBase(pheapAddr, newSize);
        }
    }
    else if (newSize > capacity)
    {
        Scaleform_ArrayDataBase_Reserve_ShapeDataBase(pheapAddr, newSize + (newSize >> 2));
    }
    size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_ShapeDataBase

// @f4 0x142310c00  Scaleform/gfx/GFx_FontResource.cpp:1838
namespace ns_Scaleform_GFx_FontResource_ResolveTextureGlyphs {
struct FontResource;
class Font;
struct Local8;
class MemoryHeap;

struct FontResource
{
	char pad00[0x18];
	Font* pFont;
	unsigned __int64 pBinding;
    void ResolveTextureGlyphs();
};

class Font
{

public:
	virtual void V0();
	virtual void GetName();
	virtual void GetGlyphIndex();
	virtual void GetAdvance();
	virtual void GetKerningAdjustment();
	virtual void GetGlyphWidth();
	virtual void GetGlyphHeight();
	virtual void GetGlyphBounds();
	virtual void IsHintedVectorGlyph();
	virtual void IsHintedRasterGlyph();
	virtual void GetTextureGlyph();
	virtual unsigned __int64 GetTextureGlyphData();
};

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

class MemoryHeap
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual unsigned __int64 V14(FontResource*, unsigned int, void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
unsigned __int64 Scaleform_GFx_FontDataBound_ctor(unsigned __int64, Font*, unsigned __int64);
void Scaleform_RefCountImpl_Release(Font*);

void FontResource::ResolveTextureGlyphs()
{
	Local8 kLocal8;
	unsigned __int64 r0 = pFont->GetTextureGlyphData();
	if (r0)
	{
	MemoryHeap* v0 = Scaleform_Memory_pGlobalHeap;
	kLocal8.u0 = 0x4b;
	unsigned __int64 r1 = v0->V14(this, 0x48, &kLocal8);
	unsigned __int64 v1;
	if (r1)
	{
	unsigned __int64 u202 = Scaleform_GFx_FontDataBound_ctor(r1, pFont, pBinding);
	v1 = u202;
	}
	else
	{
	v1 = 0;
	}
	Font* p182 = pFont;
	if (p182)
	{
	Scaleform_RefCountImpl_Release(p182);
	}
	pFont = (Font*)v1;
	}
}
}   // namespace ns_Scaleform_GFx_FontResource_ResolveTextureGlyphs

// @f4 0x142310cb0  Scaleform/kernel/sf_hash.h:1295
void Scaleform_HashSetBase_Set_ResourcePtr(uint64_t* object, uint64_t* other, uint64_t* values);

void Scaleform_Hash_Set_ResourcePtr(uint64_t* object, uint64_t first, uint64_t second)
{
    uint64_t values[2] = { first, second };
    Scaleform_HashSetBase_Set_ResourcePtr(object, object, values);
}

// @f4 0x142310dc0  Scaleform/gfx/GFx_ResourceHandle.h:177
namespace ns_Scaleform_GFx_ResourcePtr_Scaleform_GFx_ImageResource_SetFromHandle {
// Takes a reference on a shared payload.
// src: shared symbol map
extern "C" void Scaleform_GFx_Resource_AddRef(void* payload);

// Releases a reference and destroys the payload when the last one goes away.
// src: shared symbol map
extern "C" void Scaleform_GFx_Resource_Release(void* payload);

// A handle: an ownership state word and the payload pointer.
// src: reasoned name
struct Handle {
    int32_t state;  // 0x00
    int32_t pad04;  // 0x04
    void* payload;  // 0x08
};

// Copies a handle, keeping the payload alive across the assignment.
// src: reasoned name
void Handle_Assign(Handle* destination, Handle* src)
{
    if (src->state == 0 && src->payload != NULL)
        Scaleform_GFx_Resource_AddRef(src->payload);

    if (destination->state == 0 && destination->payload != NULL)
        Scaleform_GFx_Resource_Release(destination->payload);

    destination->state = src->state;
    destination->payload = src->payload;
}
}   // namespace ns_Scaleform_GFx_ResourcePtr_Scaleform_GFx_ImageResource_SetFromHandle

// @f4 0x142310e90  Scaleform/render/Render_Font.h:243
// Does nothing (an empty override or callback).
void Scaleform_Render_Font_SetTextureGlyphData()
{
}

// @f4 0x142310ea0  Scaleform/gfx/GFx_FontResource.h:280
namespace ns_Scaleform_GFx_FontData_SetTextureGlyphData {
class RefCountImpl;
void Scaleform_RefCountNTSImpl_Release(RefCountImpl* object);

class RefCountImpl {
public:
    void AddRef() { ++refCount; }
    void Release() { Scaleform_RefCountNTSImpl_Release(this); }

    uint64_t vtable;
    int32_t refCount;
};

// A counted pointer.  src: modding community (Scaleform Ptr)
template <class T>
class Ptr {
public:
    Ptr& operator=(T* incoming) {
        if (incoming) {
            incoming->AddRef();
        }
        if (object) {
            object->Release();
        }
        object = incoming;
        return *this;
    }

    T* object;
};

struct FontData {
    uint8_t unk00[0x40];
    Ptr<RefCountImpl> resource;
};

// Replaces the owner's resource.
void Scaleform_GFx_FontData_SetTextureGlyphData(FontData* owner, RefCountImpl* pvdata) {
    owner->resource = pvdata;
}
}   // namespace ns_Scaleform_GFx_FontData_SetTextureGlyphData

// @f4 0x142311010  Scaleform/render/render_shapedatapacked.h:392
namespace ns_Scaleform_Render_ShapeDataPacked_StartPath_ArrayLH_POD {
struct Object;
struct ShapePosInfo;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    uint8_t pad18[0x14];
    float m2c; // +0x2c
};

struct ShapePosInfo
{
    uint8_t pad0[0x4];
    int StartX; // +0x4
    int StartY; // +0x8
    int LastX; // +0xc
    int LastY; // +0x10
};

struct StackObj20
{
    void* m0; // +0x0
    float m8; // +0x8
};

void Scaleform_Render_PathDataEncoder_WriteUInt30_ArrayLH_POD(void*, int);
void Scaleform_Render_PathDataEncoder_WriteSInt30_ArrayLH_POD(void*, int);
void Scaleform_Render_PathDataEncoder_WriteUInt15_ArrayLH_POD(void*, int, int, int);

void Scaleform_Render_ShapeDataPacked_StartPath_ArrayLH_POD(Object* apArg1, ShapePosInfo* pos, int type, int leftStyle, int rightStyle, int strokeStyle, float startX, float startY)
{
    StackObj20 encoder;
    void* value = apArg1->m10;
    encoder.m8 = apArg1->m2c;
    float value2 = apArg1->m2c;
    encoder.m0 = value;
    Scaleform_Render_PathDataEncoder_WriteUInt15_ArrayLH_POD(&encoder, type, type, leftStyle);
    Scaleform_Render_PathDataEncoder_WriteUInt30_ArrayLH_POD(&encoder, leftStyle);
    Scaleform_Render_PathDataEncoder_WriteUInt30_ArrayLH_POD(&encoder, rightStyle);
    Scaleform_Render_PathDataEncoder_WriteUInt30_ArrayLH_POD(&encoder, strokeStyle);
    pos->LastX = (int)(value2 * startX);
    pos->StartX = (int)(value2 * startX);
    Scaleform_Render_PathDataEncoder_WriteSInt30_ArrayLH_POD(&encoder, (int)(value2 * startX));
    pos->LastY = (int)(value2 * startY);
    pos->StartY = (int)(value2 * startY);
    Scaleform_Render_PathDataEncoder_WriteSInt30_ArrayLH_POD(&encoder, (int)(value2 * startY));
}
}   // namespace ns_Scaleform_Render_ShapeDataPacked_StartPath_ArrayLH_POD

// @f4 0x1423110c0  Scaleform/render/render_shapedatapacked.h:199
namespace ns_Scaleform_Render_ShapeDataPackedEncoder_StartPath_ArrayLH_POD {
struct ShapePosInfo {
    uint32_t Pos;
    int32_t StartX;
    int32_t StartY;
    int32_t LastX;
    int32_t LastY;
};

struct Renderer {
    void Scaleform_Render_ShapeDataPackedEncoder_StartPath(ShapePosInfo* rect, uint32_t mode, uint32_t a, uint32_t b, uint32_t c, float width, float height);
    void Scaleform_Render_PathDataEncoder_WriteUInt15_ArrayLH_POD(uint32_t mode);
    void Scaleform_Render_PathDataEncoder_WriteUInt30_ArrayLH_POD(uint32_t value);
    void Scaleform_Render_PathDataEncoder_WriteSInt30_ArrayLH_POD(int32_t value);

    uint64_t unk00;
    float scale;
};

// Applies the settings and the scaled size.
void Renderer::Scaleform_Render_ShapeDataPackedEncoder_StartPath(ShapePosInfo* pos, uint32_t type, uint32_t leftStyle, uint32_t rightStyle, uint32_t strokeStyle, float startX, float startY) {
    Scaleform_Render_PathDataEncoder_WriteUInt15_ArrayLH_POD(type);
    Scaleform_Render_PathDataEncoder_WriteUInt30_ArrayLH_POD(leftStyle);
    Scaleform_Render_PathDataEncoder_WriteUInt30_ArrayLH_POD(rightStyle);
    Scaleform_Render_PathDataEncoder_WriteUInt30_ArrayLH_POD(strokeStyle);
    int32_t scaledWidth = static_cast<int32_t>(startX * scale);
    pos->LastX = scaledWidth;
    pos->StartX = scaledWidth;
    Scaleform_Render_PathDataEncoder_WriteSInt30_ArrayLH_POD(scaledWidth);
    int32_t scaledHeight = static_cast<int32_t>(startY * scale);
    pos->LastY = scaledHeight;
    pos->StartY = scaledHeight;
    Scaleform_Render_PathDataEncoder_WriteSInt30_ArrayLH_POD(scaledHeight);
}
}   // namespace ns_Scaleform_Render_ShapeDataPackedEncoder_StartPath_ArrayLH_POD

// @f4 0x1423112c0  Scaleform/gfx/GFx_FontResource.cpp:95
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);

void Scaleform_GFx_TextureGlyphData_VisitTextureGlyphs(int64_t self,int64_t *pvisitor)
{
  uint64_t value1;
  uint64_t index;
  int64_t index2;

  value1 = *(uint64_t *)(self + 0x28);
  index = 0;
  if (value1 != 0) {
    index2 = 0;
    do {
      ((Callback3V)(*(uint64_t *)(*pvisitor + 8)))((uint64_t)(pvisitor), (uint64_t)(index & 0xffffffff), (uint64_t)(*(int64_t *)(self + 0x20) + index2));
      index = index + 1;
      index2 = index2 + 0x40;
    } while (index < value1);
  }
  return;
}

// @f4 0x142311330  Scaleform/gfx/GFx_FontResource.cpp:121
namespace ns_Scaleform_GFx_TextureGlyphData_VisitTextures {
struct ResourceBinding;
struct TexturesVisitor {
    virtual ~TexturesVisitor() {}
    virtual void Visit(const uint32_t* id, Resource* resource) = 0;
};

struct ResourceHandle {
    uint64_t typeAndPtr;
    uint64_t data;
};

struct ResourceId {
    uint32_t id;
    uint32_t pad;
};

struct HashEntry {
    int64_t         NextInChain;    // +0, -2 marks an empty slot
    uint64_t        HashValue;      // +8
    ResourceId      First;          // +0x10
    ResourceHandle  Second;         // +0x18
};

struct Table {
    uint64_t    EntryCount;
    uint64_t    SizeMask;
    HashEntry   entries[1];         // +0x10, stride 0x28
};

struct Hash;
struct Iterator {
    const Hash* pHash;
    int64_t     Index;
    Iterator() : pHash(0), Index(0) {}
    Iterator(const Hash* h, int64_t i) : pHash(h), Index(i) {}
    bool IsEnd() const;
    bool operator != (const Iterator& it) const { return !(*this == it); }
    bool operator == (const Iterator& it) const;
    void operator ++ ();
};

struct Hash {
    Table* pTable;
    Iterator Begin() const;
    Iterator End() const;
};

inline Iterator Hash::Begin() const
{
    if (pTable == 0)
        return Iterator();
    uint64_t i0 = 0;
    while (i0 <= pTable->SizeMask && pTable->entries[i0].NextInChain == -2)
        ++i0;
    return Iterator(this, (int64_t)i0);
}

inline Iterator Hash::End() const { return Iterator(); }

inline bool Iterator::IsEnd() const
{
    return pHash == 0 || pHash->pTable == 0 || Index > (int64_t)pHash->pTable->SizeMask;
}

inline bool Iterator::operator == (const Iterator& it) const
{
    if (IsEnd() && it.IsEnd()) return true;
    return pHash == it.pHash && Index == it.Index;
}

inline void Iterator::operator ++ ()
{
    if (Index <= (int64_t)pHash->pTable->SizeMask) {
        ++Index;
        while ((uint64_t)Index <= pHash->pTable->SizeMask &&
               pHash->pTable->entries[Index].NextInChain == -2)
            ++Index;
    }
}

struct TextureGlyphData {
    uint8_t reserved[0x38];
    Hash    glyphsTextures;
    void VisitTextures(TexturesVisitor* pvisitor, ResourceBinding* pbinding);
};

void* Scaleform_GFx_ResourceHandle_GetResource(const ResourceHandle* handle, const ResourceBinding* binding);

// src: the executable's symbol map names this TextureGlyphData::VisitTextures.
void TextureGlyphData::VisitTextures(TexturesVisitor* pvisitor, ResourceBinding* pbinding)
{
    Iterator iter;
    iter = glyphsTextures.Begin();
    for (; !iter.IsEnd(); ++iter) {
        void* pres = Scaleform_GFx_ResourceHandle_GetResource(&iter.pHash->pTable->entries[iter.Index].Second, pbinding);
        uint32_t id = iter.pHash->pTable->entries[iter.Index].First.id;
        pvisitor->Visit(&id, static_cast<Resource*>(pres));
    }
}
}   // namespace ns_Scaleform_GFx_TextureGlyphData_VisitTextures

// @f4 0x1423115d0  Scaleform/render/render_pathdatapacker.h:642
namespace ns_Scaleform_Render_PathDataEncoder_WriteEndPath_ArrayLH_POD {
struct GrowBuffer
{
    uint8_t* data;
    uint64_t count;
    uint64_t capacity;
};

struct BufferOwner
{
    GrowBuffer* buffer;
};

void Scaleform_ArrayDataBase_Reserve_uchar_AllocatorLH_POD(GrowBuffer* buffer, GrowBuffer* owner, uint64_t newCapacity);

int Scaleform_Render_PathDataEncoder_WriteEndPath_ArrayLH_POD(BufferOwner* owner)
{
    GrowBuffer* buffer = owner->buffer;
    uint64_t newCount = buffer->count;
    ++newCount;

    if (newCount < owner->buffer->count)
    {
        if (newCount < buffer->capacity / 2)
            Scaleform_ArrayDataBase_Reserve_uchar_AllocatorLH_POD(buffer, buffer, newCount);
    }
    else
    {
        if (newCount > buffer->capacity)
            Scaleform_ArrayDataBase_Reserve_uchar_AllocatorLH_POD(buffer, buffer, newCount + newCount / 4);
    }

    buffer->count = newCount;
    buffer->data[newCount - 1] = 0xf;
    return 1;
}
}   // namespace ns_Scaleform_Render_PathDataEncoder_WriteEndPath_ArrayLH_POD

// @f4 0x142311640  Scaleform/render/render_pathdatapacker.h:478
namespace ns_Scaleform_Render_PathDataEncoder_WriteHLine_ArrayLH_POD {
struct ByteArray;
void Scaleform_ArrayDataBase_Reserve_uchar_AllocatorLH_POD(ByteArray *array, const void *heapOwner, size_t capacity);

struct ByteArray {
  uint8_t *data;
  size_t size;
  size_t capacity;
  __forceinline uint8_t &AppendSlot() {
    const size_t newSize = size + 1;
    if (newSize < size) {
      if (newSize < (capacity >> 1))
        Reserve(newSize);
    } else if (newSize > capacity) {
      Reserve(newSize + (newSize >> 2));
    }

    size = newSize;
    return data[size - 1];
  }
  void Reserve(size_t requested) { Scaleform_ArrayDataBase_Reserve_uchar_AllocatorLH_POD(this, this, requested); }
};

struct ShapeEncoder {
  ByteArray *bytes;
  unsigned WriteHorizontalEdge(int delta);
};
// src: tags zero and one select horizontal edges in the shape record decoder.
unsigned ShapeEncoder::WriteHorizontalEdge(int x) {
  if (x >= -2048 && x <= 2047) {
    const uint8_t byte0 =
        static_cast<uint8_t>(static_cast<unsigned>(x) << 4);
    bytes->AppendSlot() = byte0;
    const uint8_t byte1 = static_cast<uint8_t>(x >> 4);
    bytes->AppendSlot() = byte1;
    return 2;
  }
  const uint8_t byte0 =
      static_cast<uint8_t>((static_cast<unsigned>(x) << 4) | 1);
  bytes->AppendSlot() = byte0;
  const uint8_t byte1 = static_cast<uint8_t>(x >> 4);
  bytes->AppendSlot() = byte1;
  const uint8_t byte2 = static_cast<uint8_t>(x >> 12);
  bytes->AppendSlot() = byte2;
  const uint8_t byte3 = static_cast<uint8_t>(x >> 20);
  bytes->AppendSlot() = byte3;
  // The long form appends four bytes and reports three.
  return 3;
}
}   // namespace ns_Scaleform_Render_PathDataEncoder_WriteHLine_ArrayLH_POD

// @f4 0x142311870  Scaleform/render/render_pathdatapacker.h:512
namespace ns_Scaleform_Render_PathDataEncoder_WriteLine_ArrayLH_POD {
// src: PC_PDB_2019 0x142311870 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, GetCapacity)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 GetCapacity() const { return Capacity; }

        unsigned __int64 Capacity;
    };

    template <int Id>
    class AllocatorBaseLH
    {
    };

    // src: PDB 1.10.155 (Construct, DestructArray): plain data is copied in and needs no destruction
    template <class T>
    class ConstructorPOD
    {
    public:
        static void Construct(void* place, const T& source) { *static_cast<T*>(place) = source; }
        static void DestructArray(T*, unsigned __int64) {}
    };

    // src: PDB 1.10.155 (bases)
    template <class T, int Id>
    struct AllocatorLH_POD : AllocatorBaseLH<Id>, ConstructorPOD<T>
    {
    };

    // src: PDB 1.10.155 (members, Reserve, ResizeNoConstruct)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);

        // the new size without constructing the added elements: the caller does that
        void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize)
        {
            unsigned __int64 previousSize = Size;
            if (newSize < previousSize)
            {
                Allocation::DestructArray(Data + newSize, previousSize - newSize);
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, PushBack): the array itself is the address that names its heap
    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
        void PushBack(const T& value)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            Allocation::Construct(this->Data + this->Size - 1, value);
        }
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, PushBack)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        void PushBack(const T& value) { Data.PushBack(value); }

        ArrayData<T, Allocation, Sizing> Data;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Id, class Sizing>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, Id>, Sizing> >
    {
    };

    namespace Render
    {
        struct PathDataPackerTypes
        {
        };

        template <class Container> class PathDataEncoder;

        // src: PDB 1.10.155 (base, member, WriteLine)
        template <>
        class PathDataEncoder<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> > : public PathDataPackerTypes
        {
        public:
            unsigned int WriteLine(int x, int y);

            ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy>* Data;
        };

        // Appends one straight edge: a 4-bit edge code, then the two coordinates as signed values of the smallest
        // width that holds both (6, 10, 14 or 30 bits each), packed from the low bits up. Returns the number of
        // bytes written.
        unsigned int PathDataEncoder<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >::WriteLine(int x, int y)
        {
            // src: PDB 1.10.155 (enumerators): masks of 2 and 6 bits
            enum
            {
                m2 = 3,
                m6 = 0x3F
            };

            // 6 bits each: edge code 4, two bytes
            if (x >= -32 && x <= 31 && y >= -32 && y <= 31)
            {
                Data->PushBack((unsigned char)((x << 4) | 4));
                Data->PushBack((unsigned char)(((x >> 4) & m2) | (y << 2)));
                return 2;
            }
            // 10 bits each: edge code 5, three bytes
            if (x >= -512 && x <= 511 && y >= -512 && y <= 511)
            {
                Data->PushBack((unsigned char)((x << 4) | 5));
                Data->PushBack((unsigned char)(((x >> 4) & m6) | (y << 6)));
                Data->PushBack((unsigned char)(y >> 2));
                return 3;
            }
            // 14 bits each: edge code 6, four bytes
            if (x >= -8192 && x <= 8191 && y >= -8192 && y <= 8191)
            {
                Data->PushBack((unsigned char)((x << 4) | 6));
                Data->PushBack((unsigned char)(x >> 4));
                Data->PushBack((unsigned char)(((x >> 12) & m2) | (y << 2)));
                Data->PushBack((unsigned char)(y >> 6));
                return 4;
            }

            // 30 bits each: edge code 7, eight bytes
            Data->PushBack((unsigned char)((x << 4) | 7));
            Data->PushBack((unsigned char)(x >> 4));
            Data->PushBack((unsigned char)(x >> 12));
            Data->PushBack((unsigned char)(x >> 20));
            Data->PushBack((unsigned char)(((x >> 28) & m2) | (y << 2)));
            Data->PushBack((unsigned char)(y >> 6));
            Data->PushBack((unsigned char)(y >> 14));
            Data->PushBack((unsigned char)(y >> 22));
            return 8;
        }
    }
}
}   // namespace ns_Scaleform_Render_PathDataEncoder_WriteLine_ArrayLH_POD

// @f4 0x142311e90  Scaleform/render/render_pathdatapacker.h:550
namespace ns_Scaleform_Render_PathDataEncoder_WriteQuad_ArrayLH_POD {
// src: PC_PDB_2019 0x142311e90 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, GetCapacity)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 GetCapacity() const { return Capacity; }

        unsigned __int64 Capacity;
    };

    template <int Id>
    class AllocatorBaseLH
    {
    };

    // src: PDB 1.10.155 (Construct, DestructArray): plain data is copied in and needs no destruction
    template <class T>
    class ConstructorPOD
    {
    public:
        static void Construct(void* place, const T& source) { *static_cast<T*>(place) = source; }
        static void DestructArray(T*, unsigned __int64) {}
    };

    // src: PDB 1.10.155 (bases)
    template <class T, int Id>
    struct AllocatorLH_POD : AllocatorBaseLH<Id>, ConstructorPOD<T>
    {
    };

    // src: PDB 1.10.155 (members, Reserve, ResizeNoConstruct)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);

        // the new size without constructing the added elements: the caller does that
        void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize)
        {
            unsigned __int64 previousSize = Size;
            if (newSize < previousSize)
            {
                Allocation::DestructArray(Data + newSize, previousSize - newSize);
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, PushBack): the array itself is the address that names its heap
    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
        void PushBack(const T& value)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            Allocation::Construct(this->Data + this->Size - 1, value);
        }
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, PushBack)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        void PushBack(const T& value) { Data.PushBack(value); }

        ArrayData<T, Allocation, Sizing> Data;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Id, class Sizing>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, Id>, Sizing> >
    {
    };

    namespace Render
    {
        struct PathDataPackerTypes
        {
        };

        template <class Container> class PathDataEncoder;

        // src: PDB 1.10.155 (base, member, WriteQuad)
        template <>
        class PathDataEncoder<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> > : public PathDataPackerTypes
        {
        public:
            unsigned int WriteQuad(int cx, int cy, int ax, int ay);

            ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy>* Data;
        };

        // Appends one quadratic curve edge: a 4-bit edge code, then the control point and the anchor point as four
        // signed values of the smallest width that holds all of them (5, 7, 9, 11, 13, 15 or 31 bits each), packed
        // from the low bits up. Returns the number of bytes written.
        unsigned int PathDataEncoder<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >::WriteQuad(int cx, int cy, int ax,
                                                                                               int ay)
        {
            int lowest = cx;
            int highest = cx;
            if (cy < lowest)
                lowest = cy;
            if (cy > highest)
                highest = cy;
            if (ax < lowest)
                lowest = ax;
            if (ax > highest)
                highest = ax;
            if (ay < lowest)
                lowest = ay;
            if (ay > highest)
                highest = ay;

            // src: PDB 1.10.155 (enumerators): masks of 1, 2, 3, 5, 6 and 7 bits
            enum
            {
                m1 = 1,
                m2 = 3,
                m3 = 7,
                m5 = 0x1F,
                m6 = 0x3F,
                m7 = 0x7F
            };

            // 5 bits each: edge code 8, three bytes
            if (lowest >= -16 && highest <= 15)
            {
                Data->PushBack((unsigned char)((cx << 4) | 8));
                Data->PushBack((unsigned char)(((cx >> 4) & m1) | ((cy << 1) & m6) | (ax << 6)));
                Data->PushBack((unsigned char)(((ax >> 2) & m3) | (ay << 3)));
                return 3;
            }
            // 7 bits each: edge code 9, four bytes
            if (lowest >= -64 && highest <= 63)
            {
                Data->PushBack((unsigned char)((cx << 4) | 9));
                Data->PushBack((unsigned char)(((cx >> 4) & m3) | (cy << 3)));
                Data->PushBack((unsigned char)(((cy >> 5) & m2) | (ax << 2)));
                Data->PushBack((unsigned char)(((ax >> 6) & m1) | (ay << 1)));
                return 4;
            }
            // 9 bits each: edge code 10, five bytes
            if (lowest >= -256 && highest <= 255)
            {
                Data->PushBack((unsigned char)((cx << 4) | 10));
                Data->PushBack((unsigned char)(((cx >> 4) & m5) | (cy << 5)));
                Data->PushBack((unsigned char)(((cy >> 3) & m6) | (ax << 6)));
                Data->PushBack((unsigned char)(((ax >> 2) & m7) | (ay << 7)));
                Data->PushBack((unsigned char)(ay >> 1));
                return 5;
            }
            // 11 bits each: edge code 11, six bytes
            if (lowest >= -1024 && highest <= 1023)
            {
                Data->PushBack((unsigned char)((cx << 4) | 11));
                Data->PushBack((unsigned char)(((cx >> 4) & m7) | (cy << 7)));
                Data->PushBack((unsigned char)(cy >> 1));
                Data->PushBack((unsigned char)(((cy >> 9) & m2) | (ax << 2)));
                Data->PushBack((unsigned char)(((ax >> 6) & m5) | (ay << 5)));
                Data->PushBack((unsigned char)(ay >> 3));
                return 6;
            }
            // 13 bits each: edge code 12, seven bytes
            if (lowest >= -4096 && highest <= 4095)
            {
                Data->PushBack((unsigned char)((cx << 4) | 12));
                Data->PushBack((unsigned char)(cx >> 4));
                Data->PushBack((unsigned char)(((cx >> 12) & m1) | (cy << 1)));
                Data->PushBack((unsigned char)(((cy >> 7) & m6) | (ax << 6)));
                Data->PushBack((unsigned char)(ax >> 2));
                Data->PushBack((unsigned char)(((ax >> 10) & m3) | (ay << 3)));
                Data->PushBack((unsigned char)(ay >> 5));
                return 7;
            }
            // 15 bits each: edge code 13, eight bytes
            if (lowest >= -16384 && highest <= 16383)
            {
                Data->PushBack((unsigned char)((cx << 4) | 13));
                Data->PushBack((unsigned char)(cx >> 4));
                Data->PushBack((unsigned char)(((cx >> 12) & m3) | (cy << 3)));
                Data->PushBack((unsigned char)(cy >> 5));
                Data->PushBack((unsigned char)(((cy >> 13) & m2) | (ax << 2)));
                Data->PushBack((unsigned char)(ax >> 6));
                Data->PushBack((unsigned char)(((ax >> 14) & m1) | (ay << 1)));
                Data->PushBack((unsigned char)(ay >> 7));
                return 8;
            }

            // 31 bits each: edge code 14, sixteen bytes
            Data->PushBack((unsigned char)((cx << 4) | 14));
            Data->PushBack((unsigned char)(cx >> 4));
            Data->PushBack((unsigned char)(cx >> 12));
            Data->PushBack((unsigned char)(cx >> 20));
            Data->PushBack((unsigned char)(((cx >> 28) & m3) | (cy << 3)));
            Data->PushBack((unsigned char)(cy >> 5));
            Data->PushBack((unsigned char)(cy >> 13));
            Data->PushBack((unsigned char)(cy >> 21));
            Data->PushBack((unsigned char)(((cy >> 29) & m2) | (ax << 2)));
            Data->PushBack((unsigned char)(ax >> 6));
            Data->PushBack((unsigned char)(ax >> 14));
            Data->PushBack((unsigned char)(ax >> 22));
            Data->PushBack((unsigned char)(((ax >> 30) & m1) | (ay << 1)));
            Data->PushBack((unsigned char)(ay >> 7));
            Data->PushBack((unsigned char)(ay >> 15));
            Data->PushBack((unsigned char)(ay >> 23));
            return 16;
        }
    }
}
}   // namespace ns_Scaleform_Render_PathDataEncoder_WriteQuad_ArrayLH_POD

// @f4 0x142312fb0  Scaleform/render/render_pathdatapacker.h:449
namespace ns_Scaleform_Render_PathDataEncoder_WriteSInt30_ArrayLH_POD {
// src: PC_PDB_2019 0x142312fb0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, GetCapacity)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 GetCapacity() const { return Capacity; }

        unsigned __int64 Capacity;
    };

    template <int Id>
    class AllocatorBaseLH
    {
    };

    // src: PDB 1.10.155 (Construct, DestructArray): plain data is copied in and needs no destruction
    template <class T>
    class ConstructorPOD
    {
    public:
        static void Construct(void* place, const T& original) { *static_cast<T*>(place) = original; }
        static void DestructArray(T*, unsigned __int64) {}
    };

    // src: PDB 1.10.155 (bases)
    template <class T, int Id>
    struct AllocatorLH_POD : AllocatorBaseLH<Id>, ConstructorPOD<T>
    {
    };

    // src: PDB 1.10.155 (members, Reserve, ResizeNoConstruct)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);

        // the new size without constructing the added elements: the caller does that
        void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize)
        {
            unsigned __int64 previousSize = Size;
            if (newSize < previousSize)
            {
                Allocation::DestructArray(Data + newSize, previousSize - newSize);
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, PushBack): the array itself is the address that names its heap
    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
        void PushBack(const T& value)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            Allocation::Construct(this->Data + this->Size - 1, value);
        }
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, PushBack)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        void PushBack(const T& value) { Data.PushBack(value); }

        ArrayData<T, Allocation, Sizing> Data;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Id, class Sizing>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, Id>, Sizing> >
    {
    };

    namespace Render
    {
        struct PathDataPackerTypes
        {
        };

        template <class Container> class PathDataEncoder;

        // src: PDB 1.10.155 (base, member, WriteSInt30)
        template <>
        class PathDataEncoder<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> > : public PathDataPackerTypes
        {
        public:
            unsigned int WriteSInt30(int v);

            ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy>* Data;
        };

        // Appends a signed value as 6, 14, 22 or 30 bits after a 2-bit width code (0 to 3), packed from the low bits
        // up. Returns the number of bytes written.
        unsigned int PathDataEncoder<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >::WriteSInt30(int v)
        {
            // 6 bits: one byte
            if (v >= -32 && v <= 31)
            {
                Data->PushBack((unsigned char)(v << 2));
                return 1;
            }
            // 14 bits: two bytes
            if (v >= -8192 && v <= 8191)
            {
                Data->PushBack((unsigned char)((v << 2) | 1));
                Data->PushBack((unsigned char)(v >> 6));
                return 2;
            }
            // 22 bits: three bytes
            if (v >= -2097152 && v <= 2097151)
            {
                Data->PushBack((unsigned char)((v << 2) | 2));
                Data->PushBack((unsigned char)(v >> 6));
                Data->PushBack((unsigned char)(v >> 14));
                return 3;
            }

            // 30 bits: four bytes
            Data->PushBack((unsigned char)((v << 2) | 3));
            Data->PushBack((unsigned char)(v >> 6));
            Data->PushBack((unsigned char)(v >> 14));
            Data->PushBack((unsigned char)(v >> 22));
            return 4;
        }
    }
}
}   // namespace ns_Scaleform_Render_PathDataEncoder_WriteSInt30_ArrayLH_POD

// @f4 0x142313320  Scaleform/render/render_pathdatapacker.h:391
namespace ns_Scaleform_Render_PathDataEncoder_WriteUInt15_ArrayLH_POD {
struct ByteArray;
void Scaleform_ArrayDataBase_Reserve_uchar_AllocatorLH_POD(ByteArray *array, const void *heapOwner, size_t capacity);

struct ByteArray {
  uint8_t *data;
  size_t size;
  size_t capacity;
  __forceinline uint8_t &AppendSlot() {
    const size_t newSize = size + 1;
    if (newSize < size) {
      if (newSize < (capacity >> 1))
        Reserve(newSize);
    } else if (newSize > capacity) {
      Reserve(newSize + (newSize >> 2));
    }
    uint8_t *buffer = data;
    size = newSize;
    return *(buffer + (size - 1));
  }
  void Reserve(size_t requested) { Scaleform_ArrayDataBase_Reserve_uchar_AllocatorLH_POD(this, this, requested); }
};

struct ShapeEncoder {
  ByteArray *bytes;
  unsigned WriteUnsigned15(unsigned value);
};
// src: bit zero selects a one- or two-byte unsigned field with seven or fifteen
// payload bits.
unsigned ShapeEncoder::WriteUnsigned15(unsigned v) {
  const uint8_t shifted = static_cast<uint8_t>(v << 1);
  unsigned count;
  if (v <= 127) {
    uint8_t byte = shifted;
    bytes->AppendSlot() = byte;
    count = 1;
  } else {
    uint8_t first = static_cast<uint8_t>((v << 1) | 1);
    bytes->AppendSlot() = first;
    uint8_t second = static_cast<uint8_t>(v >> 7);
    bytes->AppendSlot() = second;
    count = 2;
  }
  return count;
}
}   // namespace ns_Scaleform_Render_PathDataEncoder_WriteUInt15_ArrayLH_POD

// @f4 0x142313450  Scaleform/render/render_pathdatapacker.h:495
namespace ns_Scaleform_Render_PathDataEncoder_WriteVLine_ArrayLH_POD {
struct ByteArray;
void Scaleform_ArrayDataBase_Reserve_uchar_AllocatorLH_POD(ByteArray *array, const void *heapOwner, size_t capacity);

struct ByteArray {
  uint8_t *data;
  size_t size;
  size_t capacity;
  __forceinline uint8_t &AppendSlot() {
    const size_t newSize = size + 1;
    if (newSize < size) {
      if (newSize < (capacity >> 1))
        Reserve(newSize);
    } else if (newSize > capacity) {
      Reserve(newSize + (newSize >> 2));
    }

    size = newSize;
    return data[size - 1];
  }
  void Reserve(size_t requested) { Scaleform_ArrayDataBase_Reserve_uchar_AllocatorLH_POD(this, this, requested); }
};

struct ShapeEncoder {
  ByteArray *bytes;
  unsigned WriteVerticalEdge(int delta);
};
// src: tags two and three select vertical edges in the shape record decoder.
unsigned ShapeEncoder::WriteVerticalEdge(int y) {
  if (y >= -2048 && y <= 2047) {
    const uint8_t byte0 =
        static_cast<uint8_t>((static_cast<unsigned>(y) << 4) | 2);
    bytes->AppendSlot() = byte0;
    const uint8_t byte1 = static_cast<uint8_t>(y >> 4);
    bytes->AppendSlot() = byte1;
    return 2;
  }
  const uint8_t byte0 =
      static_cast<uint8_t>((static_cast<unsigned>(y) << 4) | 3);
  bytes->AppendSlot() = byte0;
  const uint8_t byte1 = static_cast<uint8_t>(y >> 4);
  bytes->AppendSlot() = byte1;
  const uint8_t byte2 = static_cast<uint8_t>(y >> 12);
  bytes->AppendSlot() = byte2;
  const uint8_t byte3 = static_cast<uint8_t>(y >> 20);
  bytes->AppendSlot() = byte3;
  // The long form appends four bytes and reports three.
  return 3;
}
}   // namespace ns_Scaleform_Render_PathDataEncoder_WriteVLine_ArrayLH_POD

// @f4 0x142313c20  Scaleform/kernel/sf_hash.h:829
namespace ns_Scaleform_HashSetBase_setRawCapacity_ushort_IdentityHash {
// src: PC_PDB_2019 0x142313c20
// Scaleform/GFx/GFx_FontResource.cpp (template from Scaleform/Kernel/SF_Hash.h)

namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

namespace Alg
{
    unsigned char UpperBit(UPInt val);
}

struct AllocInfo
{
    AllocInfo(unsigned int statId = 0) : StatId(statId) {}

    unsigned int StatId;
};

class SysAllocPaged;
struct HeapDesc;
class LimitHandler;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

namespace Scaleform
{

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C>
class FixedSizeHash
{
public:
    UPInt operator()(const C& data) const;
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C>
class IdentityHash
{
public:
    UPInt operator()(const C& data) const { return (UPInt)data; }
};

template <class C, class U, class HashF = FixedSizeHash<C> >
struct HashNode
{
    typedef C FirstType;
    typedef U SecondType;

    struct NodeHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return HashF()(data); }
    };

    UPInt GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;
    typedef Allocator AllocatorType;
    typedef Entry EntryType;

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    HashSetBase() : pTable(0) {}

    void Clear();

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key)
    {
        const UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue);

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }

    void setRawCapacity(void* pheapAddr, UPInt newSize);

    TableType* pTable;
};

}


typedef Scaleform::HashNode<unsigned short, unsigned short, Scaleform::IdentityHash<unsigned short> > NodeType;
typedef Scaleform::HashSetBase<NodeType, NodeType::NodeHashF, NodeType::NodeAltHashF, Scaleform::AllocatorLH<unsigned short, 261>,
                               Scaleform::HashsetNodeEntry<NodeType, NodeType::NodeHashF> > HashSetType;

template <>
void HashSetType::setRawCapacity(void* pheapAddr, Scaleform::UPInt newSize)
{
    if (newSize == 0)
    {
        Clear();
        return;
    }

    if (newSize < 8)
        newSize = 8;
    else
    {
        int bits = Scaleform::Alg::UpperBit(newSize - 1) + 1;
        newSize = Scaleform::UPInt(1) << bits;
    }

    SelfType newHash;
    newHash.pTable = (TableType*)AllocatorType::Alloc(pheapAddr, sizeof(TableType) + sizeof(EntryType) * newSize);

    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    Scaleform::UPInt i, n;

    for (i = 0; i < newSize; i++)
        newHash.E(i).NextInChain = -2;

    if (pTable)
    {
        for (i = 0, n = pTable->SizeMask; i <= n; i++)
        {
            EntryType* e = &E(i);
            if (e->IsEmpty() == false)
            {
                newHash.Add(pheapAddr, e->Value);
                e->Clear();
            }
        }

        AllocatorType::Free(pTable);
    }

    pTable = newHash.pTable;
    newHash.pTable = 0;
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_ushort_IdentityHash

// @f4 0x142313d50  Scaleform/kernel/sf_hash.h:829
namespace ns_Scaleform_HashSetBase_setRawCapacity_FontData {
// src: PC_PDB_2019 0x142313d50
// Scaleform/GFx/GFx_FontResource.cpp (template from Scaleform/Kernel/SF_Hash.h)

namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

namespace Alg
{
    unsigned char UpperBit(UPInt val);
}

struct AllocInfo
{
    AllocInfo(unsigned int statId = 0) : StatId(statId) {}

    unsigned int StatId;
};

class SysAllocPaged;
struct HeapDesc;
class LimitHandler;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

namespace Scaleform
{

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C>
class FixedSizeHash
{
public:
    static UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
    {
        const unsigned char* data = (const unsigned char*)data_in;
        UPInt h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (UPInt)data[size];
        }
        return h;
    }

    UPInt operator()(const C& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(C);
        return SDBM_Hash(p, size);
    }
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C>
class IdentityHash
{
public:
    UPInt operator()(const C& data) const { return (UPInt)data; }
};

template <class C, class U, class HashF = FixedSizeHash<C> >
struct HashNode
{
    typedef C FirstType;
    typedef U SecondType;

    struct NodeHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return HashF()(data); }
    };

    UPInt GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;
    typedef Allocator AllocatorType;
    typedef Entry EntryType;

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    HashSetBase() : pTable(0) {}

    void Clear();

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key)
    {
        const UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue);

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }

    void setRawCapacity(void* pheapAddr, UPInt newSize);

    TableType* pTable;
};

}


namespace Scaleform
{
    namespace GFx
    {
        class FontData
        {
        public:
            struct KerningPair
            {
                unsigned short Char1;
                unsigned short Char2;
            };
        };
    }
}

typedef Scaleform::HashNode<Scaleform::GFx::FontData::KerningPair, float, Scaleform::FixedSizeHash<Scaleform::GFx::FontData::KerningPair> > NodeType;
typedef Scaleform::HashSetBase<NodeType, NodeType::NodeHashF, NodeType::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::FontData::KerningPair, 261>,
                               Scaleform::HashsetCachedNodeEntry<NodeType, NodeType::NodeHashF> > HashSetType;

template <>
void HashSetType::setRawCapacity(void* pheapAddr, Scaleform::UPInt newSize)
{
    if (newSize == 0)
    {
        Clear();
        return;
    }

    if (newSize < 8)
        newSize = 8;
    else
    {
        int bits = Scaleform::Alg::UpperBit(newSize - 1) + 1;
        newSize = Scaleform::UPInt(1) << bits;
    }

    SelfType newHash;
    newHash.pTable = (TableType*)AllocatorType::Alloc(pheapAddr, sizeof(TableType) + sizeof(EntryType) * newSize);

    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    Scaleform::UPInt i, n;

    for (i = 0; i < newSize; i++)
        newHash.E(i).NextInChain = -2;

    if (pTable)
    {
        for (i = 0, n = pTable->SizeMask; i <= n; i++)
        {
            EntryType* e = &E(i);
            if (e->IsEmpty() == false)
            {
                newHash.Add(pheapAddr, e->Value);
                e->Clear();
            }
        }

        AllocatorType::Free(pTable);
    }

    pTable = newHash.pTable;
    newHash.pTable = 0;
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_FontData

// @f4 0x142313ea0  Scaleform/kernel/sf_hash.h:829
namespace ns_Scaleform_HashSetBase_setRawCapacity_ResourcePtr {
// src: PC_PDB_2019 0x142313ea0
// Scaleform/GFx/GFx_FontResource.cpp (template from Scaleform/Kernel/SF_Hash.h)

namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

namespace Alg
{
    unsigned char UpperBit(UPInt val);
}

struct AllocInfo
{
    AllocInfo(unsigned int statId = 0) : StatId(statId) {}

    unsigned int StatId;
};

class SysAllocPaged;
struct HeapDesc;
class LimitHandler;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

namespace Scaleform
{

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C>
class FixedSizeHash
{
public:
    static UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
    {
        const unsigned char* data = (const unsigned char*)data_in;
        UPInt h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (UPInt)data[size];
        }
        return h;
    }

    UPInt operator()(const C& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(C);
        return SDBM_Hash(p, size);
    }
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C>
class IdentityHash
{
public:
    UPInt operator()(const C& data) const { return (UPInt)data; }
};

template <class C, class U, class HashF = FixedSizeHash<C> >
struct HashNode
{
    typedef C FirstType;
    typedef U SecondType;

    struct NodeHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return HashF()(data); }
    };

    UPInt GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void Free(void* p)
    {
        if (p)
            Scaleform_Memory_pGlobalHeap->Free(p);
    }
};

template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(void* pheap, UPInt size)
    {
        AllocInfo info(SID);
        return (pheap)->Alloc(size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C, class HashF>
class HashsetEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;
    typedef Allocator AllocatorType;
    typedef Entry EntryType;

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    HashSetBase() : pTable(0) {}

    void Clear();

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key)
    {
        const UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue);

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }

    void setRawCapacity(void* pheapAddr, UPInt newSize);

    TableType* pTable;
};

}


namespace Scaleform
{
    class String
    {
    public:
        enum FlagConstants
        {
            HeapTypeMask = 3
        };

        struct DataDesc
        {
            void Release()
            {
                if (_InterlockedDecrement((long*)&RefCount) == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }

            UPInt Size;
            volatile int RefCount;
            char Data[1];
        };

        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~UPInt(HeapTypeMask)); }

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };

    class StringLH : public String
    {
    };

    namespace GFx
    {
        class ResourceId
        {
        public:
            unsigned int Id;
        };
    }
}

namespace Scaleform
{
    namespace GFx
    {
        class Resource
        {
        public:
            void Release();
        };

        class ResourceBindData;
        class ImageResource : public Resource
        {
        };

        class ResourceHandle
        {
        public:
            enum HandleType
            {
                RH_Pointer,
                RH_Index
            };

            ~ResourceHandle()
            {
                if (HType == RH_Pointer && pResource)
                    pResource->Release();
            }

            HandleType HType;
            union
            {
                Resource* pResource;
                unsigned int BindIndex;
            };
        };

        template <class T>
        class ResourcePtr : public ResourceHandle
        {
        };
    }
}

typedef Scaleform::HashNode<Scaleform::GFx::ResourceId, Scaleform::GFx::ResourcePtr<Scaleform::GFx::ImageResource>, Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> > NodeType;
typedef Scaleform::HashSetBase<NodeType, NodeType::NodeHashF, NodeType::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::ResourceId, 261>,
                               Scaleform::HashsetCachedNodeEntry<NodeType, NodeType::NodeHashF> > HashSetType;

template <>
void HashSetType::setRawCapacity(void* pheapAddr, Scaleform::UPInt newSize)
{
    if (newSize == 0)
    {
        Clear();
        return;
    }

    if (newSize < 8)
        newSize = 8;
    else
    {
        int bits = Scaleform::Alg::UpperBit(newSize - 1) + 1;
        newSize = Scaleform::UPInt(1) << bits;
    }

    SelfType newHash;
    newHash.pTable = (TableType*)AllocatorType::Alloc(pheapAddr, sizeof(TableType) + sizeof(EntryType) * newSize);

    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    Scaleform::UPInt i, n;

    for (i = 0; i < newSize; i++)
        newHash.E(i).NextInChain = -2;

    if (pTable)
    {
        for (i = 0, n = pTable->SizeMask; i <= n; i++)
        {
            EntryType* e = &E(i);
            if (e->IsEmpty() == false)
            {
                newHash.Add(pheapAddr, e->Value);
                e->Clear();
            }
        }

        AllocatorType::Free(pTable);
    }

    pTable = newHash.pTable;
    newHash.pTable = 0;
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_ResourcePtr

// @f4 0x142b244e0  Scaleform/kernel/SF_RefCount.h:402
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Scaleform_Render_Matrix3x4_float_Identity;

// Sets the global matrix to identity.
void init_Scaleform_Render_Matrix3x4_float_Identity_GFx_FontResource()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}

// @f4 0x142b24520  Scaleform/gfx/GFx_FontResource.cpp:1772
void atexit_Scaleform_GFx_GFxSystemFontResourceKeyInterface_Instance();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_GFx_GFxSystemFontResourceKeyInterface_Instance()
{
    atexit_atonexit(atexit_Scaleform_GFx_GFxSystemFontResourceKeyInterface_Instance);
}

// @f4 0x142c01810
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_GFx_ResourceKey_KeyInterface_vftable;
extern void* GFxSystemFontResourceKeyInterface_Instance;

void atexit_Scaleform_GFx_GFxSystemFontResourceKeyInterface_Instance()
{
    GFxSystemFontResourceKeyInterface_Instance = &Scaleform_GFx_ResourceKey_KeyInterface_vftable;
}

// @f4 0x142c01820
namespace ns_atexit_Scaleform_GFx_TextureGlyphData_GetTextureGlyph_dummyTextureGlyph {
class RefCountVImpl {
public:
    virtual void Unk00();
    virtual void AddRef();
    virtual void Release();  // slot 2
};
extern RefCountVImpl* dummyTextureGlyph_pImage_pObject;
extern char dummyTextureGlyph[];
void Scaleform_RefCountImplCore_dtor(void* object);

// Releases the global object at 0x146591a20 (if any), then runs Scaleform_RefCountImplCore_dtor on 0x146591a10.
void atexit_Scaleform_GFx_TextureGlyphData_GetTextureGlyph_dummyTextureGlyph()
{
    if (dummyTextureGlyph_pImage_pObject) {
        dummyTextureGlyph_pImage_pObject->Release();
    }
    Scaleform_RefCountImplCore_dtor(dummyTextureGlyph);
}
}   // namespace ns_atexit_Scaleform_GFx_TextureGlyphData_GetTextureGlyph_dummyTextureGlyph
