// Functions of Scaleform/gfx/GFx_FontResource in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <string.h>

// @f4 0x142304dd0  Scaleform/kernel/sf_alg.h:171
namespace ns_Scaleform_Alg_QuickSortSliced_Array {
namespace {
struct Range {
    uint16_t Index;
    uint16_t Length;
};

struct RangeLess {
    bool operator()(const Range& a, const Range& b) const { return a.Index < b.Index; }
};

template <class T>
struct Array {
    T* Data;
    uint64_t Size;
    uint64_t Policy;
    T& operator[](int64_t i) { return Data[i]; }
};

inline void Swap(Range& a, Range& b)
{
    Range tmp = a;
    a = b;
    b = tmp;
}
}

void Scaleform_Alg_QuickSortSliced_Array(Array<Range>& arr, uint64_t start, uint64_t end, RangeLess less)
{
    const int64_t Threshold = 9;
    if (end - start < 2)
        return;

    int64_t stack[80];
    int64_t* top = stack;
    int64_t base = (int64_t)start;
    int64_t limit = (int64_t)end;

    for (;;) {
        int64_t len = limit - base;
        int64_t i, j, pivot;
        if (len > Threshold) {
            pivot = base + len / 2;
            Swap(arr[base], arr[pivot]);

            i = base + 1;
            j = limit - 1;

            if (less(arr[j], arr[i]))
                Swap(arr[j], arr[i]);
            if (less(arr[base], arr[i]))
                Swap(arr[base], arr[i]);
            if (less(arr[j], arr[base]))
                Swap(arr[j], arr[base]);

            for (;;) {
                do i++; while (less(arr[i], arr[base]));
                do j--; while (less(arr[base], arr[j]));
                if (i > j)
                    break;
                Swap(arr[i], arr[j]);
            }
            Swap(arr[base], arr[j]);

            if (j - base > limit - i) {
                top[0] = base;
                top[1] = j;
                base = i;
            } else {
                top[0] = i;
                top[1] = limit;
                limit = j;
            }
            top += 2;
        } else {
            j = base;
            i = j + 1;
            for (; i < limit; j = i, i++) {
                for (; less(arr[j + 1], arr[j]); j--) {
                    Swap(arr[j + 1], arr[j]);
                    if (j == base)
                        break;
                }
            }
            if (top > stack) {
                top -= 2;
                base = top[0];
                limit = top[1];
            } else {
                break;
            }
        }
    }
}
}   // namespace ns_Scaleform_Alg_QuickSortSliced_Array

// @f4 0x14230abd0  Scaleform/gfx/GFx_FontResource.cpp:760
namespace ns_Scaleform_GFx_FontData_GetGlyphBounds {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    namespace Render
    {
        // src: Scaleform SDK (RectData<T>: the four edges)
        template <class T>
        struct RectData
        {
            T x1, y1, x2, y2;
        };

        // src: Scaleform SDK (Rect<T>)
        template <class T>
        class Rect : public RectData<T>
        {
        public:
            Rect() {}
            explicit Rect(T val) { SetRect(val, val, val, val); }

            void SetRect(T l, T t, T r, T b)
            {
                this->x1 = l;
                this->y1 = t;
                this->x2 = r;
                this->y2 = b;
            }
            void SetRectWH(T x, T y, T w, T h)
            {
                this->x1 = x;
                this->y1 = y;
                this->x2 = x + w;
                this->y2 = y + h;
            }
            void SetWidth(T w) { this->x2 = this->x1 + w; }
            void SetHeight(T h) { this->y2 = this->y1 + h; }
            T Width() const { return this->x2 - this->x1; }
            T Height() const { return this->y2 - this->y1; }
            bool IsNormal() const { return this->x2 >= this->x1 && this->y2 >= this->y1; }
        };

        // src: Scaleform SDK (Render::Font; only the virtuals used here)
        class Font
        {
        public:
            virtual ~Font();
            virtual void VirtualSlot01();
            virtual void VirtualSlot02();
            virtual void VirtualSlot03();
            virtual void VirtualSlot04();
            virtual float GetGlyphWidth(unsigned glyphIndex) const = 0;
            virtual float GetGlyphHeight(unsigned glyphIndex) const = 0;
            virtual Rect<float>& GetGlyphBounds(unsigned glyphIndex, Rect<float>* prect) const = 0;
        };
    }

    namespace GFx
    {
        // src: Scaleform SDK (ShapeDataBase)
        class ShapeDataBase
        {
        public:
            void ComputeBound(Render::Rect<float>* pbound) const;
        };

        // src: Scaleform SDK (FontData; only the parts used here)
        class FontData : public Render::Font
        {
        public:
            // src: Scaleform SDK (FontData::AdvanceEntry: advance plus the glyph box in twips)
            struct AdvanceEntry
            {
                float Advance;           // 00
                short Left;              // 04
                short Top;               // 06
                unsigned short Width;    // 08
                unsigned short Height;   // 0a
            };

            virtual float GetGlyphWidth(unsigned glyphIndex) const;
            virtual float GetGlyphHeight(unsigned glyphIndex) const;
            virtual Render::Rect<float>& GetGlyphBounds(unsigned glyphIndex, Render::Rect<float>* prect) const;

            char pad08[0x48 - 0x08];
            ShapeDataBase** pGlyphs;             // 48 ArrayLH<Ptr<ShapeDataBase>> data
            UPInt GlyphsSize;                    // 50
            char pad58[0x68 - 0x58];
            AdvanceEntry* pAdvanceTable;         // 68 ArrayLH<AdvanceEntry> data
            UPInt AdvanceTableSize;              // 70
        };
    }
}

using namespace Scaleform;

// Twips per pixel (20.0f).
extern const float real_41a00000;

// src: PC_PDB_2019 0x14230abd0 (Scaleform/GFx/GFx_FontResource.cpp)
// The glyph's bounds: from the advance table when present (in twips), else from its shape.
Render::Rect<float>& GFx::FontData::GetGlyphBounds(unsigned glyphIndex, Render::Rect<float>* prect) const
{
    if ((glyphIndex & 0xFFFF) == 0xFFFF)
    {
        prect->x1 = prect->y1 = 0;
        prect->SetWidth(GetGlyphWidth(glyphIndex));
        prect->SetHeight(GetGlyphHeight(glyphIndex));
    }
    else if (glyphIndex < AdvanceTableSize)
    {
        const float fTwips = real_41a00000;
        const AdvanceEntry& e = pAdvanceTable[glyphIndex];
        float w = float(e.Width) / fTwips;
        if (w == 0)
            w = e.Advance;
        float h = float(e.Height) / fTwips;
        prect->x1 = float(e.Left) / fTwips;
        prect->y1 = float(e.Top) / fTwips;
        prect->SetWidth(w);
        prect->SetHeight(h);
    }
    else
    {
        prect->SetRectWH(0, 0, 0, 0);
        if (glyphIndex < GlyphsSize)
        {
            ShapeDataBase* pshape = pGlyphs[glyphIndex];
            if (pshape)
            {
                // The game zeroes the 16-byte bounds with one aligned SSE store.
                __declspec(align(16)) Render::Rect<float> bounds;
                _mm_store_ps(&bounds.x1, _mm_setzero_ps());
                pshape->ComputeBound(&bounds);
                if (bounds.IsNormal())
                    prect->SetRectWH(bounds.x1, bounds.y1, bounds.Width(), bounds.Height());
            }
        }
    }
    return *prect;
}
}   // namespace ns_Scaleform_GFx_FontData_GetGlyphBounds

// @f4 0x14230efa0  Scaleform/gfx/gfx_pathdatastorage.h:757
namespace ns_Scaleform_GFx_PathDataDecoder_ReadEdge_ArrayPagedLH_POD {
extern "C" {
extern const uint8_t Scaleform_GFx_PathDataDecoder_Sizes_ArrayPagedLH_POD[16];
}

struct PathData {
    uint64_t pad[4];
    uint8_t** pages;
    const uint8_t& ValueAt(size_t idx) const { return pages[idx >> 12][idx & 0xfff]; }
};

struct PathDataDecoder {
    const PathData* pData;

    uint32_t ReadRawEdge(uint32_t pos, uint8_t* data) const {
        *data++ = pData->ValueAt(pos++);
        uint32_t nb = Scaleform_GFx_PathDataDecoder_Sizes_ArrayPagedLH_POD[data[-1] & 0xf];
        for (uint32_t i = 0; i < nb; ++i) {
            *data++ = pData->ValueAt(pos++);
        }
        return nb + 1;
    }

    // Decodes a variable-length encoded GFx path edge into integer coordinates.
    // src: PC_PDB_2019 0x14230efa0
    uint32_t ReadEdge(uint32_t idx, int32_t* edge) const;
};

uint32_t PathDataDecoder::ReadEdge(uint32_t pos, int32_t* data) const {
    uint8_t buff[16];
    uint32_t nb = ReadRawEdge(pos, buff);
    switch (buff[0] & 0xf) {
    case 0:
        data[0] = 0;
        data[1] = (buff[0] >> 4) | (static_cast<int8_t>(buff[1]) << 4);
        break;
    case 1:
        data[0] = 0;
        data[1] = (buff[0] >> 4) | (buff[1] << 4) | (static_cast<int8_t>(buff[2]) << 12);
        break;
    case 2:
        data[0] = 1;
        data[1] = (buff[0] >> 4) | (static_cast<int8_t>(buff[1]) << 4);
        break;
    case 3:
        data[0] = 1;
        data[1] = (buff[0] >> 4) | (buff[1] << 4) | (static_cast<int8_t>(buff[2]) << 12);
        break;
    case 4:
        data[0] = 2;
        data[1] = ((buff[0] >> 2) | (static_cast<int8_t>(buff[1] << 6))) >> 2;
        data[2] = static_cast<int8_t>(buff[1]) >> 2;
        break;
    case 5:
        data[0] = 2;
        data[1] = (buff[0] >> 4) | (static_cast<int8_t>(buff[1] << 2) << 2);
        data[2] = (buff[1] >> 6) | (static_cast<int8_t>(buff[2]) << 2);
        break;
    case 6:
        data[0] = 2;
        data[1] = (buff[0] >> 4) | (buff[1] << 4) | (static_cast<int8_t>(buff[2] << 6) << 6);
        data[2] = (buff[2] >> 2) | (static_cast<int8_t>(buff[3]) << 6);
        break;
    case 7:
        data[0] = 2;
        data[1] = (buff[0] >> 4) | (buff[1] << 4) | (static_cast<int8_t>(buff[2] << 2) << 10);
        data[2] = (buff[2] >> 6) | (buff[3] << 2) | (static_cast<int8_t>(buff[4]) << 10);
        break;
    case 8:
        data[0] = 3;
        data[1] = ((buff[0] >> 1) | (static_cast<int8_t>(buff[1] << 7))) >> 3;
        data[2] = static_cast<int8_t>(buff[1] << 2) >> 3;
        data[3] = ((buff[1] >> 3) | (static_cast<int8_t>(buff[2] << 5))) >> 3;
        data[4] = static_cast<int8_t>(buff[2]) >> 3;
        break;
    case 9:
        data[0] = 3;
        data[1] = ((buff[0] >> 3) | (static_cast<int8_t>(buff[1] << 5))) >> 1;
        data[2] = ((buff[1] >> 2) | (static_cast<int8_t>(buff[2] << 6))) >> 1;
        data[3] = ((buff[2] >> 1) | (static_cast<int8_t>(buff[3] << 7))) >> 1;
        data[4] = static_cast<int8_t>(buff[3]) >> 1;
        break;
    case 10:
        data[0] = 3;
        data[1] = (buff[0] >> 4) | (static_cast<int8_t>(buff[1] << 3) << 1);
        data[2] = (buff[1] >> 5) | (static_cast<int8_t>(buff[2] << 2) << 1);
        data[3] = (buff[2] >> 6) | (static_cast<int8_t>(buff[3] << 1) << 1);
        data[4] = (buff[3] >> 7) | (static_cast<int8_t>(buff[4]) << 1);
        break;
    case 11:
        data[0] = 3;
        data[1] = (buff[0] >> 4) | (static_cast<int8_t>(buff[1] << 1) << 3);
        data[2] = (buff[1] >> 7) | (buff[2] << 1) | (static_cast<int8_t>(buff[3] << 6) << 3);
        data[3] = (buff[3] >> 2) | (static_cast<int8_t>(buff[4] << 3) << 3);
        data[4] = (buff[4] >> 5) | (static_cast<int8_t>(buff[5]) << 3);
        break;
    case 12:
        data[0] = 3;
        data[1] = (buff[0] >> 4) | (buff[1] << 4) | (static_cast<int8_t>(buff[2] << 7) << 5);
        data[2] = (buff[2] >> 1) | (static_cast<int8_t>(buff[3] << 2) << 5);
        data[3] = (buff[3] >> 6) | (buff[4] << 2) | (static_cast<int8_t>(buff[5] << 5) << 5);
        data[4] = (buff[5] >> 3) | (static_cast<int8_t>(buff[6]) << 5);
        break;
    case 13:
        data[0] = 3;
        data[1] = (buff[0] >> 4) | (buff[1] << 4) | (static_cast<int8_t>(buff[2] << 5) << 7);
        data[2] = (buff[2] >> 3) | (buff[3] << 5) | (static_cast<int8_t>(buff[4] << 6) << 7);
        data[3] = (buff[4] >> 2) | (buff[5] << 6) | (static_cast<int8_t>(buff[6] << 7) << 7);
        data[4] = (buff[6] >> 1) | (static_cast<int8_t>(buff[7]) << 7);
        break;
    case 14:
        data[0] = 3;
        data[1] = (buff[0] >> 4) | (buff[1] << 4) | (static_cast<int8_t>(buff[2] << 3) << 9);
        data[2] = (buff[2] >> 5) | (buff[3] << 3) | (static_cast<int8_t>(buff[4] << 2) << 9);
        data[3] = (buff[4] >> 6) | (buff[5] << 2) | (static_cast<int8_t>(buff[6] << 1) << 9);
        data[4] = (buff[6] >> 7) | (buff[7] << 1) | (static_cast<int8_t>(buff[8]) << 9);
        break;
    case 15:
        data[0] = 3;
        data[1] = (buff[0] >> 4) | (buff[1] << 4) | (static_cast<int8_t>(buff[2] << 1) << 11);
        data[2] = (buff[2] >> 7) | (buff[3] << 1) | (buff[4] << 9) | (static_cast<int8_t>(buff[5] << 6) << 11);
        data[3] = (buff[5] >> 2) | (buff[6] << 6) | (static_cast<int8_t>(buff[7] << 3) << 11);
        data[4] = (buff[7] >> 5) | (buff[8] << 3) | (static_cast<int8_t>(buff[9]) << 11);
        break;
    }
    return nb;
}
}   // namespace ns_Scaleform_GFx_PathDataDecoder_ReadEdge_ArrayPagedLH_POD

// @f4 0x14230f5f0  Scaleform/gfx/gfx_pathdatastorage.h:757
namespace ns_Scaleform_GFx_PathDataDecoder_ReadEdge_ArrayUnsafeLH_POD {
extern "C" {
extern const uint8_t Scaleform_GFx_PathDataDecoder_Sizes_ArrayUnsafeLH_POD[16];
}

struct PathData {
    const uint8_t* data;
    const uint8_t& ValueAt(size_t idx) const { return data[idx]; }
};

struct PathDataDecoder {
    const PathData* pData;

    uint32_t ReadRawEdge(uint32_t pos, uint8_t* data) const {
        *data++ = pData->ValueAt(pos++);
        uint32_t nb = Scaleform_GFx_PathDataDecoder_Sizes_ArrayUnsafeLH_POD[data[-1] & 0xf];
        for (uint32_t i = 0; i < nb; ++i) {
            *data++ = pData->ValueAt(pos++);
        }
        return nb + 1;
    }

    // Decodes a variable-length encoded GFx path edge into integer coordinates.
    // src: PC_PDB_2019 0x14230f5f0
    uint32_t ReadEdge(uint32_t idx, int32_t* edge) const;
};

uint32_t PathDataDecoder::ReadEdge(uint32_t pos, int32_t* data) const {
    uint8_t buff[16];
    uint32_t nb = ReadRawEdge(pos, buff);
    switch (buff[0] & 0xf) {
    case 0:
        data[0] = 0;
        data[1] = (buff[0] >> 4) | (static_cast<int8_t>(buff[1]) << 4);
        break;
    case 1:
        data[0] = 0;
        data[1] = (buff[0] >> 4) | (buff[1] << 4) | (static_cast<int8_t>(buff[2]) << 12);
        break;
    case 2:
        data[0] = 1;
        data[1] = (buff[0] >> 4) | (static_cast<int8_t>(buff[1]) << 4);
        break;
    case 3:
        data[0] = 1;
        data[1] = (buff[0] >> 4) | (buff[1] << 4) | (static_cast<int8_t>(buff[2]) << 12);
        break;
    case 4:
        data[0] = 2;
        data[1] = ((buff[0] >> 2) | (static_cast<int8_t>(buff[1] << 6))) >> 2;
        data[2] = static_cast<int8_t>(buff[1]) >> 2;
        break;
    case 5:
        data[0] = 2;
        data[1] = (buff[0] >> 4) | (static_cast<int8_t>(buff[1] << 2) << 2);
        data[2] = (buff[1] >> 6) | (static_cast<int8_t>(buff[2]) << 2);
        break;
    case 6:
        data[0] = 2;
        data[1] = (buff[0] >> 4) | (buff[1] << 4) | (static_cast<int8_t>(buff[2] << 6) << 6);
        data[2] = (buff[2] >> 2) | (static_cast<int8_t>(buff[3]) << 6);
        break;
    case 7:
        data[0] = 2;
        data[1] = (buff[0] >> 4) | (buff[1] << 4) | (static_cast<int8_t>(buff[2] << 2) << 10);
        data[2] = (buff[2] >> 6) | (buff[3] << 2) | (static_cast<int8_t>(buff[4]) << 10);
        break;
    case 8:
        data[0] = 3;
        data[1] = ((buff[0] >> 1) | (static_cast<int8_t>(buff[1] << 7))) >> 3;
        data[2] = static_cast<int8_t>(buff[1] << 2) >> 3;
        data[3] = ((buff[1] >> 3) | (static_cast<int8_t>(buff[2] << 5))) >> 3;
        data[4] = static_cast<int8_t>(buff[2]) >> 3;
        break;
    case 9:
        data[0] = 3;
        data[1] = ((buff[0] >> 3) | (static_cast<int8_t>(buff[1] << 5))) >> 1;
        data[2] = ((buff[1] >> 2) | (static_cast<int8_t>(buff[2] << 6))) >> 1;
        data[3] = ((buff[2] >> 1) | (static_cast<int8_t>(buff[3] << 7))) >> 1;
        data[4] = static_cast<int8_t>(buff[3]) >> 1;
        break;
    case 10:
        data[0] = 3;
        data[1] = (buff[0] >> 4) | (static_cast<int8_t>(buff[1] << 3) << 1);
        data[2] = (buff[1] >> 5) | (static_cast<int8_t>(buff[2] << 2) << 1);
        data[3] = (buff[2] >> 6) | (static_cast<int8_t>(buff[3] << 1) << 1);
        data[4] = (buff[3] >> 7) | (static_cast<int8_t>(buff[4]) << 1);
        break;
    case 11:
        data[0] = 3;
        data[1] = (buff[0] >> 4) | (static_cast<int8_t>(buff[1] << 1) << 3);
        data[2] = (buff[1] >> 7) | (buff[2] << 1) | (static_cast<int8_t>(buff[3] << 6) << 3);
        data[3] = (buff[3] >> 2) | (static_cast<int8_t>(buff[4] << 3) << 3);
        data[4] = (buff[4] >> 5) | (static_cast<int8_t>(buff[5]) << 3);
        break;
    case 12:
        data[0] = 3;
        data[1] = (buff[0] >> 4) | (buff[1] << 4) | (static_cast<int8_t>(buff[2] << 7) << 5);
        data[2] = (buff[2] >> 1) | (static_cast<int8_t>(buff[3] << 2) << 5);
        data[3] = (buff[3] >> 6) | (buff[4] << 2) | (static_cast<int8_t>(buff[5] << 5) << 5);
        data[4] = (buff[5] >> 3) | (static_cast<int8_t>(buff[6]) << 5);
        break;
    case 13:
        data[0] = 3;
        data[1] = (buff[0] >> 4) | (buff[1] << 4) | (static_cast<int8_t>(buff[2] << 5) << 7);
        data[2] = (buff[2] >> 3) | (buff[3] << 5) | (static_cast<int8_t>(buff[4] << 6) << 7);
        data[3] = (buff[4] >> 2) | (buff[5] << 6) | (static_cast<int8_t>(buff[6] << 7) << 7);
        data[4] = (buff[6] >> 1) | (static_cast<int8_t>(buff[7]) << 7);
        break;
    case 14:
        data[0] = 3;
        data[1] = (buff[0] >> 4) | (buff[1] << 4) | (static_cast<int8_t>(buff[2] << 3) << 9);
        data[2] = (buff[2] >> 5) | (buff[3] << 3) | (static_cast<int8_t>(buff[4] << 2) << 9);
        data[3] = (buff[4] >> 6) | (buff[5] << 2) | (static_cast<int8_t>(buff[6] << 1) << 9);
        data[4] = (buff[6] >> 7) | (buff[7] << 1) | (static_cast<int8_t>(buff[8]) << 9);
        break;
    case 15:
        data[0] = 3;
        data[1] = (buff[0] >> 4) | (buff[1] << 4) | (static_cast<int8_t>(buff[2] << 1) << 11);
        data[2] = (buff[2] >> 7) | (buff[3] << 1) | (buff[4] << 9) | (static_cast<int8_t>(buff[5] << 6) << 11);
        data[3] = (buff[5] >> 2) | (buff[6] << 6) | (static_cast<int8_t>(buff[7] << 3) << 11);
        data[4] = (buff[7] >> 5) | (buff[8] << 3) | (static_cast<int8_t>(buff[9]) << 11);
        break;
    }
    return nb;
}
}   // namespace ns_Scaleform_GFx_PathDataDecoder_ReadEdge_ArrayUnsafeLH_POD

// @f4 0x142313670  Scaleform/gfx/GFx_FontResource.cpp:1655
namespace ns_Scaleform_GFx_FontResource_calcLowerUpperTop {
extern const char str_Font_s_s_s_has_no_hinting_chars_any_of_H[];

namespace Scaleform {

class Log {
public:
    void LogWarning(const char* pfmt, ...);
};

namespace Render {

template <class T>
struct __declspec(align(16)) Rect {
    T x1;
    T y1;
    T x2;
    T y2;
};

typedef Rect<float> RectF;

class Font {
public:
    virtual ~Font();
    virtual const char* GetName() const;
    virtual int GetGlyphIndex(uint16_t code) const;
    virtual bool IsHintedVectorGlyph(unsigned int glyphIndex, unsigned int hintedSize) const;
    virtual bool IsHintedRasterGlyph(unsigned int glyphIndex, unsigned int hintedSize) const;
    virtual const void* GetPermanentFontData() const;
    virtual void GetGlyphShape(unsigned int glyphIndex, unsigned int glyphSize);
    virtual RectF& GetGlyphBounds(unsigned int glyphIndex, RectF* prect) const;

    uint64_t m_refCountAndPad08;
    uint64_t m_unk10;
    uint32_t m_unk18;
    uint32_t Flags;

    bool IsItalic() const { return (Flags & 1) != 0; }
    bool IsBold() const { return (Flags & 2) != 0; }
};

} // namespace Render

namespace GFx {

class FontResource {
private:
    void calcLowerUpperTop(Log* log);
    uint16_t calcTopBound(uint16_t code);

    uint64_t m_vtable;
    uint64_t m_refCountAndLib;
    uint64_t m_unk10;
    Render::Font* pFont;
    void* pBinding;
    uint64_t m_fontKey0;
    uint64_t m_fontKey1;
    int16_t LowerCaseTop;
    int16_t UpperCaseTop;
};

// src: PC_PDB_2019 0x142313670
void FontResource::calcLowerUpperTop(Log* log)
{
    if (pFont && LowerCaseTop == 0 && UpperCaseTop == 0) {
        char upperCaseCandidates[] = "HEFTUVWXZ";
        char lowerCaseCandidates[] = "zxvwy";

        for (char* p = upperCaseCandidates; *p; ++p) {
            uint16_t upperTop = calcTopBound(static_cast<unsigned char>(*p));
            if (upperTop != 0) {
                for (char* q = lowerCaseCandidates; *q; ++q) {
                    Render::RectF bounds = { 0.0f, 0.0f, 0.0f, 0.0f };
                    int glyphIndex = pFont->GetGlyphIndex(static_cast<unsigned char>(*q));
                    if (glyphIndex != -1) {
                        pFont->GetGlyphBounds(static_cast<unsigned int>(glyphIndex), &bounds);
                        uint16_t lowerTop = static_cast<uint16_t>(static_cast<uint32_t>(-bounds.y1));
                        if (lowerTop != 0) {
                            UpperCaseTop = static_cast<int16_t>(upperTop);
                            LowerCaseTop = static_cast<int16_t>(lowerTop);
                            return;
                        }
                    }
                }
                break;
            }
        }
    }

    if (log) {
        log->LogWarning(
            str_Font_s_s_s_has_no_hinting_chars_any_of_H,
            pFont->GetName(),
            pFont->IsBold() ? " Bold" : "",
            pFont->IsItalic() ? " Italic" : "");
    }
    UpperCaseTop = -1;
    LowerCaseTop = -1;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_FontResource_calcLowerUpperTop

// @f4 0x142313810  Scaleform/gfx/GFx_FontResource.cpp:1633
namespace ns_Scaleform_GFx_FontResource_calcTopBound {
namespace Scaleform {
template <class T> struct __declspec(align(16)) Rect {
    T Coords[4];
    Rect() { Coords[0] = 0; Coords[1] = 0; Coords[2] = 0; Coords[3] = 0; }

};
namespace Render {
struct Font {
    virtual void slot0();
    virtual void slot1();
    virtual int GetGlyphIndex(unsigned short code);
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void GetGlyphBounds(unsigned int glyphIndex, Rect<float>* prect);
};
}
namespace GFx {
struct FontResource {
    char base[24];
    Render::Font* pFont;
    unsigned short calcTopBound(unsigned short code);
};

// src: PC_PDB_2019 0x142313810
unsigned short FontResource::calcTopBound(unsigned short code)
{
    Rect<float> bounds;
    int glyphIndex = pFont->GetGlyphIndex(code);
    if (glyphIndex != -1) {
        pFont->GetGlyphBounds(glyphIndex, &bounds);
        return (unsigned short)-bounds.Coords[1];
    }
    return 0;
}
}
}
}   // namespace ns_Scaleform_GFx_FontResource_calcTopBound
