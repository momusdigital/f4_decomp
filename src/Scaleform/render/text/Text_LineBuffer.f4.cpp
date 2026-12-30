// Functions of Scaleform/render/text/Text_LineBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1423ea600  Scaleform/render/text/Text_LineBuffer.cpp:795
namespace ns_Scaleform_Render_Text_LineBuffer_FindFirstFontInfo {
namespace Scaleform
{
    class RefCountVImpl
    {
    public:
        void AddRef();
        void Release();
    };

    class RefCountNTSImpl
    {
    public:
        void Release() const;
    };

    template <class C>
    class Ptr
    {
    public:
        C* pObject;

        Ptr() : pObject(0) {}
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }
        C* GetPtr() const { return pObject; }
    };

    namespace Render
    {
        class Font;

        namespace Text
        {
            class FontManagerBase;

            class FontHandle : public RefCountVImpl
            {
            public:
                uint64_t RefCountData;
                FontManagerBase* pFontManager;
                uint32_t OverridenFontFlags;
                uint32_t Reserved;
                uint64_t FontName;
                float FontScaleFactor;
                uint32_t AlignmentPad;
                Ptr<Font> pFont;
            };

            class ImageDesc : public RefCountNTSImpl
            {
            };

            class Highlighter;

            struct HighlightInfo
            {
                uint32_t BackgroundColor;
                uint32_t TextColor;
                uint32_t UnderlineColor;
                uint8_t Flags;

                HighlightInfo()
                    : BackgroundColor(0), TextColor(0), UnderlineColor(0), Flags(0)
                {
                }
            };

            struct HighlightDesc
            {
                size_t StartPos;
                size_t Length;
                size_t Offset;
                size_t AdjStartPos;
                size_t GlyphNum;
                uint32_t Id;
                HighlightInfo Info;

                HighlightDesc()
                    : StartPos(static_cast<size_t>(-1))
                    , Length(0)
                    , Offset(static_cast<size_t>(-1))
                    , AdjStartPos(0)
                    , GlyphNum(0)
                    , Id(0)
                {
                }
            };

            class HighlighterPosIterator
            {
            public:
                const Highlighter* pManager;
                size_t CurTextPos;
                size_t NumGlyphs;
                HighlightDesc CurDesc;

                HighlighterPosIterator()
                {
                    NumGlyphs = 0;
                    CurTextPos = 0;
                }

                void operator+=(size_t p);
            };

            extern "C" bool Scaleform_Render_Text_HighlighterPosIterator_IsFinished(const HighlighterPosIterator* self);

            class LineBuffer
            {
            public:
                struct GlyphEntry
                {
                    uint16_t Index;
                    uint16_t Advance;
                    uint16_t LenAndFontSize;
                    uint16_t Flags;

                    uint32_t GetLength() const { return (LenAndFontSize & 0xf000) >> 12; }
                    bool IsFmtHasFont() const { return ((Flags >> 13) & 1) != 0; }
                };

                union FormatDataEntry
                {
                    FontHandle* pFont;
                    ImageDesc* pImage;
                    uint32_t Color;
                };

                struct LineData8
                {
                    uint32_t TextPos;
                    int32_t OffsetX;
                    int32_t OffsetY;
                    uint32_t Width;
                    uint32_t Height;
                    uint32_t BaseLineAndLeading;
                    uint8_t GlyphsCount;
                    uint8_t FormatDataCount;
                    GlyphEntry Glyphs[1];
                };

                struct LineData32
                {
                    uint32_t GlyphsCount;
                    uint32_t TextPos;
                    int32_t OffsetX;
                    int32_t OffsetY;
                    uint32_t Width;
                    uint32_t Height;
                    uint32_t BaseLine;
                    uint32_t Leading;
                    uint16_t TextLength;
                    uint16_t FormatDataCount;
                    uint16_t Flags;
                    GlyphEntry Glyphs[1];
                };

                struct Line
                {
                    uint32_t MemSize;
                    union
                    {
                        LineData8 Data8;
                        LineData32 Data32;
                    };

                    bool IsData8() const { return ((MemSize >> 31) & 1) != 0; }

                    uint32_t GetNumGlyphs() const
                    {
                        return IsData8() ? static_cast<uint32_t>(Data8.GlyphsCount) : Data32.GlyphsCount;
                    }

                    GlyphEntry* GetGlyphs() const
                    {
                        return IsData8()
                            ? const_cast<GlyphEntry*>(Data8.Glyphs)
                            : const_cast<GlyphEntry*>(Data32.Glyphs);
                    }

                    FormatDataEntry* GetFormatData() const
                    {
                        uint8_t* p = reinterpret_cast<uint8_t*>(GetGlyphs() + GetNumGlyphs());
                        size_t delta = ((reinterpret_cast<uintptr_t>(p) + 7) & ~static_cast<uintptr_t>(7))
                                     - reinterpret_cast<uintptr_t>(p);
                        return reinterpret_cast<FormatDataEntry*>(p + delta);
                    }
                };

                class GlyphIterator
                {
                    GlyphEntry* pGlyphs;
                    GlyphEntry* pEndGlyphs;
                    FormatDataEntry* pNextFormatData;
                    HighlighterPosIterator HighlighterIter;
                    uint32_t ColorV;
                    uint32_t OrigColor;
                    uint32_t UnderlineColor;
                    uint32_t SelectionColor;
                    Ptr<FontHandle> pFontHandle;
                    Ptr<ImageDesc> pImage;
                    uint32_t UnderlineStyle;
                    uint32_t Delta;

                    void UpdateDesc();

                public:
                    GlyphIterator(GlyphEntry* pglyphs, uint32_t numGlyphs, FormatDataEntry* pfmtData)
                        : ColorV(0)
                        , OrigColor(0)
                        , UnderlineColor(0)
                        , SelectionColor(0)
                        , UnderlineStyle(0)
                        , Delta(0)
                    {
                        pGlyphs = pglyphs;
                        pEndGlyphs = pglyphs + numGlyphs;
                        pNextFormatData = pfmtData;
                        UpdateDesc();
                    }

                    bool IsFinished() const { return !pGlyphs || pGlyphs >= pEndGlyphs; }
                    const GlyphEntry& GetGlyph() const { return *pGlyphs; }
                    FontHandle* GetFont() const { return pFontHandle.GetPtr(); }

                    void operator++()
                    {
                        if (!Delta)
                            Delta = pGlyphs->GetLength();
                        ++pGlyphs;
                        if (pGlyphs->GetLength() > 0 && Delta)
                        {
                            if (!Scaleform_Render_Text_HighlighterPosIterator_IsFinished(&HighlighterIter))
                            {
                                HighlighterIter += Delta;
                                Delta = 0;
                            }
                        }
                        UpdateDesc();
                    }
                };

                Line** LinesData;
                size_t LinesSize;
                size_t LinesCap;
                uint64_t LinesPolicy;
                uint64_t GeomVisibleRect0;
                uint64_t GeomVisibleRect1;
                uint64_t GeomTranslation;
                uint64_t GeomDimensions;
                uint64_t GeomScroll;
                uint64_t GeomFlags;
                uint32_t LineAllocator;
                uint32_t LastHScrollOffset;

                FontHandle* FindFirstFontInfo() const;
            };
        }
    }
}

// src: PC_PDB_2019 0x1423ea600
Scaleform::Render::Text::FontHandle* Scaleform::Render::Text::LineBuffer::FindFirstFontInfo() const
{
    for (size_t i = 0, n = LinesSize; i < n; ++i)
    {
        const Line* pline = LinesData[i];
        GlyphIterator git(pline->GetGlyphs(), pline->GetNumGlyphs(), pline->GetFormatData());
        for (; !git.IsFinished(); ++git)
        {
            const GlyphEntry& ge = git.GetGlyph();
            if (ge.IsFmtHasFont())
                return git.GetFont();
        }
    }
    return 0;
}
}   // namespace ns_Scaleform_Render_Text_LineBuffer_FindFirstFontInfo

// @f4 0x1423eb990  Scaleform/render/text/Text_LineBuffer.cpp:424
namespace ns_Scaleform_Render_Text_LineBuffer_Scale {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_LineBuffer.cpp, LineBuffer::Scale
// src: PC_PDB_2019 0x1423eb990

namespace Scaleform {

typedef size_t       UPInt;
typedef unsigned int UInt32;
typedef unsigned short UInt16;
typedef unsigned char UByte;

class RefCountNTSImpl {
public:
    void Release() const;
};
class RefCountVImpl {
public:
    void Release();
};

template<class T> class Ptr {
public:
    T* pObject;
    Ptr() : pObject(0) {}
    ~Ptr() { if (pObject) pObject->Release(); }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
};

namespace Alg {
template<class T> inline const T Abs(const T v) { return (v >= 0) ? v : -v; }
}

namespace Render {

class Font {
public:
    virtual ~Font();
};

namespace Text {

class Highlighter;

struct HighlightInfo {
    unsigned BackgroundColor;
    unsigned TextColor;
    unsigned UnderlineColor;
    UByte    Flags;
    HighlightInfo() { BackgroundColor = TextColor = UnderlineColor = 0; Flags = 0; }
};

struct HighlightDesc {
    UPInt         StartPos;
    UPInt         Length;
    ptrdiff_t     Offset;
    UPInt         AdjStartPos;
    UPInt         GlyphNum;
    unsigned      Id;
    HighlightInfo Info;
    HighlightDesc() : StartPos((UPInt)-1), Length(0), Offset(-1), AdjStartPos(0), GlyphNum(0), Id(0) {}
};

class HighlighterPosIterator {
    const Highlighter* pManager;
    UPInt              CurAdjStartPos;
    UPInt              NumGlyphs;
    HighlightDesc      CurDesc;
public:
    HighlighterPosIterator() { CurAdjStartPos = NumGlyphs = 0; }
    bool IsFinished() const;
    void operator+=(UPInt delta);
};

class FontHandle : public RefCountVImpl {
public:
    char    pad[0x30];
    Font*   pFont;
    Font* GetFont() const { return pFont; }
};
class ImageDesc : public RefCountNTSImpl {
};

class LineBuffer
{
public:
    class GlyphEntry
    {
        UInt16 Index;
        UInt16 Advance;
        UInt16 LenAndFontSize;
        UInt16 Flags;
        enum
        {
            Mask_Length     = 0xF,
            Shift_Length    = 12,
            Mask_FontSize   = 0xFFF,
            Shift_FontSize  = 0,
            Flags_NextFormat    = 0x4000,
            Flags_FmtHasFont    = 0x2000,
            Flags_FmtHasColor   = 0x1000,
            Flags_FmtHasImage   = 0x0800,
            Flags_Underline     = 0x0400,
            Flags_NegAdvance    = 0x0040,
            Flags_FractionalFontSize = 0x0010
        };
        void SetNegAdvance()      { Flags |= Flags_NegAdvance; }
        void ClearNegAdvance()    { Flags &= ~Flags_NegAdvance; }
        bool IsNegAdvance() const { return (Flags & Flags_NegAdvance) != 0; }
    public:
        unsigned GetLength() const   { return (LenAndFontSize >> Shift_Length) & Mask_Length; }
        void SetFontSize(unsigned fs)
        {
            LenAndFontSize = (UInt16)
                ((LenAndFontSize & (~(Mask_FontSize << Shift_FontSize))) |
                 ((fs & Mask_FontSize) << Shift_FontSize));
        }
        void SetFontSize(float fs)
        {
            if (fs < 256.f)
            {
                unsigned fxpSize = (unsigned)(fs * 16.f);
                if (fxpSize & 0xF)
                {
                    Flags |= Flags_FractionalFontSize;
                    SetFontSize((unsigned)fxpSize);
                    return;
                }
            }
            Flags &= ~Flags_FractionalFontSize;
            SetFontSize((unsigned)fs);
        }
        float GetFontSize() const
        {
            unsigned fsz = (LenAndFontSize >> Shift_FontSize) & Mask_FontSize;
            if (!(Flags & Flags_FractionalFontSize))
                return float(fsz);
            return float(fsz) / 16.f;
        }
        bool IsNextFormat() const  { return (Flags & Flags_NextFormat) != 0; }
        void SetAdvance(int v)
        {
            if (v >= 0)
            {
                Advance = (UInt16)v;
                ClearNegAdvance();
            }
            else
            {
                Advance = (UInt16)Alg::Abs(v);
                SetNegAdvance();
            }
        }
        int GetAdvance() const { return (!IsNegAdvance()) ? Advance : -(int)(Advance); }
    };

    union FormatDataEntry
    {
        FontHandle* pFont;
        ImageDesc*  pImage;
        UInt32      ColorV;
    };

    class GlyphIterator
    {
        GlyphEntry*             pGlyphs;
        GlyphEntry*             pEndGlyphs;
        FormatDataEntry*        pNextFormatData;
        HighlighterPosIterator  HighlighterIter;
        UInt32                  ColorV, OrigColor, UnderlineColor, SelectionColor;
        Ptr<FontHandle>         pFontHandle;
        Ptr<ImageDesc>          pImage;
        unsigned                UnderlineStyle;
        unsigned                Delta;

        void UpdateDesc();
    public:
        GlyphIterator(void* pglyphs, unsigned glyphsCount, FormatDataEntry* pfmtData) :
            ColorV(0), OrigColor(0), UnderlineColor(0), SelectionColor(0), UnderlineStyle(0),
            Delta(0)
        {
            pGlyphs         = reinterpret_cast<GlyphEntry*>(pglyphs);
            pEndGlyphs      = pGlyphs + glyphsCount;
            pNextFormatData = pfmtData;
            UpdateDesc();
        }

        bool         IsFinished() const { return !pGlyphs || pGlyphs >= pEndGlyphs; }
        void         operator++()
        {
            if (!IsFinished())
            {
                if (Delta == 0)
                    Delta = pGlyphs->GetLength();
                ++pGlyphs;
                if (pGlyphs->GetLength() > 0 && Delta > 0 && !HighlighterIter.IsFinished())
                {
                    HighlighterIter += Delta;
                    Delta = 0;
                }
                UpdateDesc();
            }
        }
        GlyphEntry&  GetGlyph() const { return *pGlyphs; }
    };

    struct LineData32
    {
        UInt32 GlyphsCount;
        UInt32 TextPos;
        int    OffsetX, OffsetY;
        UInt32 Width, Height;
        UInt32 ParagraphId;
        UInt32 TextLength;
        UInt16 ParagraphModId;
        UInt16 BaseLineOffset;
        short  Leading;
        unsigned GetNumGlyphs() const { return GlyphsCount; }
        static unsigned GetLineStructSize()
        {
            struct _a { UInt32 b; UInt16 a; };
            return sizeof(LineData32) - (sizeof(_a) - (sizeof(UInt32) + sizeof(UInt16)));
        }
        GlyphEntry* GetGlyphs() const { return reinterpret_cast<GlyphEntry*>(((UByte*)this) + GetLineStructSize()); }
        void  SetBaseLineOffset(float baseLine) { BaseLineOffset = (UInt16)baseLine; }
        float GetBaseLineOffset() const         { return float(BaseLineOffset); }
        void  SetLeading(int leading) { Leading = (short)leading; }
        int   GetLeading() const       { return int(Leading); }
        void SetDimensions(int w, int h)
        {
            Width = UInt32(w);
            Height = UInt32(h);
        }
        int  GetWidth() const  { return int(Width);  }
        int  GetHeight() const { return int(Height); }
        int  GetOffsetX() const { return OffsetX; }
        int  GetOffsetY() const { return OffsetY; }
        void SetOffsetX(int x)  { OffsetX = x; }
        void SetOffsetY(int y)  { OffsetY = y; }
    };
    struct LineData8
    {
        UInt32 ParagraphId;
        UInt32 TextPosAndLength;
        int    OffsetX, OffsetY;
        UInt16 Width, Height;
        UInt16 ParagraphModId;
        UInt16 BaseLineOffset;
        UByte  GlyphsCount;
        signed char Leading;
        unsigned GetNumGlyphs() const { return GlyphsCount; }
        static unsigned GetLineStructSize()
        {
            struct _a { UInt32 b; UInt16 a; };
            return sizeof(LineData8) - (sizeof(_a) - (sizeof(UInt32) + sizeof(UInt16)));
        }
        GlyphEntry* GetGlyphs() const { return reinterpret_cast<GlyphEntry*>(((UByte*)this) + GetLineStructSize()); }
        void  SetBaseLineOffset(float baseLine) { BaseLineOffset = (UInt16)baseLine; }
        float GetBaseLineOffset() const         { return float(BaseLineOffset); }
        void  SetLeading(int leading) { Leading = (signed char)leading; }
        int   GetLeading() const       { return int(Leading); }
        void SetDimensions(int w, int h)
        {
            Width = UInt16(w);
            Height = UInt16(h);
        }
        int  GetWidth() const  { return int(Width);  }
        int  GetHeight() const { return int(Height); }
        int  GetOffsetX() const { return OffsetX; }
        int  GetOffsetY() const { return OffsetY; }
        void SetOffsetX(int x) { OffsetX = x; }
        void SetOffsetY(int y) { OffsetY = y; }
    };

    class Line
    {
        UInt32 MemSize;
        union
        {
            LineData32 Data32;
            LineData8  Data8;
        };
    public:
        inline bool IsData8() const  { return (MemSize & 0x80000000u) != 0; }
        inline bool IsData32() const { return !IsData8(); }
        unsigned GetNumGlyphs() const      { return (IsData8()) ? Data8.GetNumGlyphs() : Data32.GetNumGlyphs(); }
        GlyphEntry* GetGlyphs() const { return (IsData8()) ? Data8.GetGlyphs() : Data32.GetGlyphs(); }
        FormatDataEntry* GetFormatData() const
        {
            UByte* p = reinterpret_cast<UByte*>(GetGlyphs() + GetNumGlyphs());
            UPInt pi = ((UPInt)p);
            UPInt delta = ((pi + sizeof(FormatDataEntry*) - 1) & ~(sizeof(FormatDataEntry*) - 1)) - pi;
            return reinterpret_cast<FormatDataEntry*>(p + delta);
        }
        void  SetBaseLineOffset(float baseLine) { (IsData8()) ? Data8.SetBaseLineOffset(baseLine) : Data32.SetBaseLineOffset(baseLine); }
        float GetBaseLineOffset() const         { return (IsData8()) ? Data8.GetBaseLineOffset() : Data32.GetBaseLineOffset(); }
        void  SetLeading(int leading) { (IsData8()) ? Data8.SetLeading(leading) : Data32.SetLeading(leading); }
        int   GetLeading() const       { return (IsData8()) ? Data8.GetLeading() : Data32.GetLeading(); }
        void SetDimensions(int w, int h)   { (IsData8()) ? Data8.SetDimensions(w, h) : Data32.SetDimensions(w, h); }
        int  GetWidth() const  { return (IsData8()) ? Data8.GetWidth() : Data32.GetWidth(); }
        int  GetHeight() const { return (IsData8()) ? Data8.GetHeight() : Data32.GetHeight(); }
        int  GetOffsetX() const { return (IsData8()) ? Data8.GetOffsetX() : Data32.GetOffsetX(); }
        int  GetOffsetY() const { return (IsData8()) ? Data8.GetOffsetY() : Data32.GetOffsetY(); }
        void SetOffsetX(int x) { (IsData8()) ? Data8.SetOffsetX(x) : Data32.SetOffsetX(x); }
        void SetOffsetY(int y) { (IsData8()) ? Data8.SetOffsetY(y) : Data32.SetOffsetY(y); }
        GlyphIterator Begin() const { return GlyphIterator(GetGlyphs(), GetNumGlyphs(), GetFormatData()); }
    };

    class Iterator
    {
        friend class LineBuffer;
        LineBuffer* pLineBuffer;
        const Highlighter* pHighlight;
        unsigned    CurrentPos;
        float       YOffset;
        bool        StaticText;
        Iterator(LineBuffer& lb) :
            pLineBuffer(&lb), pHighlight(0), CurrentPos(0), YOffset(0), StaticText(false) {}
    public:
        bool IsFinished() const
        {
            return !pLineBuffer || CurrentPos >= pLineBuffer->LinesSize || (int)CurrentPos < 0;
        }
        Iterator& operator++()
        {
            if (CurrentPos < pLineBuffer->LinesSize)
                ++CurrentPos;
            return *this;
        }
        Line& operator*() const { return *pLineBuffer->pLines[CurrentPos]; }
    };

    Line**  pLines;
    UPInt   LinesSize;
    char    pad[0x44 - 0x10];
    UByte   GeomFlags;

    Iterator Begin() { return Iterator(*this); }
    void InvalidateCache() { GeomFlags |= 0x01; }
    void Scale(float scaleFactor);
};

void LineBuffer::Scale(float scaleFactor)
{
    Iterator it = Begin();
    for (;!it.IsFinished(); ++it)
    {
        Line& line = *it;

        float newLeading    = float(line.GetLeading())*scaleFactor;
        float newW          = float(line.GetWidth())*scaleFactor;
        float newH          = float(line.GetHeight())*scaleFactor;
        line.SetLeading(int(newLeading));
        line.SetDimensions(int(newW), int(newH));
        line.SetBaseLineOffset(line.GetBaseLineOffset()*scaleFactor);
        line.SetOffsetX(int(float(line.GetOffsetX())*scaleFactor));
        line.SetOffsetY(int(float(line.GetOffsetY())*scaleFactor));

        GlyphIterator git = line.Begin();
        for(; !git.IsFinished(); ++git)
        {
            GlyphEntry& ge = git.GetGlyph();
            float newAdv = float(ge.GetAdvance())*scaleFactor;
            ge.SetAdvance(int(newAdv));
            ge.SetFontSize(ge.GetFontSize()*scaleFactor);
        }
    }
    InvalidateCache();
}

}}}
}   // namespace ns_Scaleform_Render_Text_LineBuffer_Scale
