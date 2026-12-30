// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_DocView.cpp, ParagraphFormatter::TreatBidirectionalTextInLine
// src: PC_PDB_2019 0x14228e120
#include "f4_common.h"

void* AllocateDefaultAlignedBytes(unsigned long long size);
void FreeDefaultAlignedAllocation(void* p);

inline void* operator new[](size_t size) { return AllocateDefaultAlignedBytes(size); }
inline void operator delete[](void* p) { FreeDefaultAlignedAllocation(p); }

namespace Scaleform {

typedef unsigned long UInt32;
typedef unsigned short UInt16;
typedef unsigned char UByte;
typedef size_t UPInt;
typedef ptrdiff_t SPInt;

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl();
    void AddRef();
    void Release();
    int RefCount;
};

class RefCountNTSImpl
{
public:
    virtual ~RefCountNTSImpl();
    void Release() const;
    void AddRef() { ++RefCount; }
    int RefCount;
};

template<class C> class Ptr
{
public:
    C* pObject;
    Ptr() : pObject(0) { }
    ~Ptr() { if (pObject) pObject->Release(); }
    Ptr<C>& operator = (C* p)
    {
        if (p) p->AddRef();
        if (pObject) pObject->Release();
        pObject = p;
        return *this;
    }
    Ptr<C>& operator = (const Ptr<C>& p) { return operator = (p.pObject); }
    operator C* () const { return pObject; }
    C* operator -> () const { return pObject; }
};

namespace Render {

class Font;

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
    inline Color(UInt32 raw32) { Raw = raw32; }
    inline Color() { }
    inline Color& operator = (UInt32 raw32) { Raw = raw32; return *this; }
    inline UInt32 ToColor32() const { return Raw; }
};

namespace Text {

class FontHandle : public RefCountVImpl { };
class ImageDesc : public RefCountNTSImpl { };

struct HighlightInfo
{
    Color       BackgroundColor;
    Color       TextColor;
    Color       UnderlineColor;
    UByte       Flags;

    HighlightInfo() { Reset(); }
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
        StartPos((UPInt)-1),Length(0),Offset(-1),AdjStartPos(0),GlyphNum(0),Id(0) {}
};

class Highlighter;

class HighlighterPosIterator
{
    const Highlighter*  pManager;
    UPInt               CurAdjStartPos;
    UPInt               NumGlyphs;
    HighlightDesc       CurDesc;
public:
    HighlighterPosIterator() { CurAdjStartPos = NumGlyphs = 0; }
};

class LineBuffer
{
public:
    class GlyphEntry
    {
    protected:
        UInt16  Index;
        UInt16  Advance;
        UInt16  LenAndFontSize;

        enum
        {
            Flags_NextFormat    = 0x4000,
            Flags_FmtHasFont    = 0x2000,
            Flags_FmtHasColor   = 0x1000,
            Flags_FmtHasImage   = 0x0800,
            Flags_NegAdvance    = 0x0040
        };
        UInt16  Flags;

        void ClearNegAdvance()    { Flags &= ~Flags_NegAdvance; }
        bool IsNegAdvance() const { return (Flags & Flags_NegAdvance) != 0; }
    public:
        GlyphEntry() { Init(); }

        void Init() { Index = 0; Advance = 0; LenAndFontSize = 0; Flags = 0; }

        void SetNextFormat()       { Flags |= Flags_NextFormat; }
        void SetFmtHasFont()       { Flags |= Flags_FmtHasFont; }
        void SetFmtHasColor()      { Flags |= Flags_FmtHasColor; }
        void SetFmtHasImage()      { Flags |= Flags_FmtHasImage; }
        void ClearFmtData() { Flags &= ~(Flags_NextFormat|Flags_FmtHasFont|Flags_FmtHasColor|Flags_FmtHasImage); }

        int  GetAdvance() const { return (!IsNegAdvance()) ? Advance : -(int)(Advance); }
    };

    union FormatDataEntry
    {
        FontHandle*             pFont;
        ImageDesc*              pImage;
        UInt32                  ColorV;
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

        bool                IsFinished() const { return !pGlyphs || pGlyphs >= pEndGlyphs; }
        void                operator++();
        FontHandle*         GetFontHandle()  const  { return pFontHandle; }
        Color               GetColor() const { return Color(ColorV); }
        GlyphEntry&         GetGlyph() const { return *pGlyphs; }
        ImageDesc*          GetImage() const { return pImage; }
    };

    class GlyphInserter
    {
        GlyphEntry*         pGlyphs;
        FormatDataEntry*    pNextFormatData;
        unsigned            GlyphIndex;
        unsigned            GlyphsCount;
        unsigned            FormatDataIndex;
    public:
        GlyphInserter(GlyphEntry* pglyphs, unsigned glyphsCount, FormatDataEntry* pfmtData) :
            pGlyphs(pglyphs), pNextFormatData(pfmtData),
            GlyphIndex(0), GlyphsCount(glyphsCount), FormatDataIndex(0)
        {}
        bool IsFinished() const { return !pGlyphs || GlyphIndex >= GlyphsCount; }
        void operator++()
        {
            if (!IsFinished())
            {
                ++GlyphIndex;
            }
        }
        GlyphEntry& GetGlyph()
        {
            GlyphEntry& pg = pGlyphs[GlyphIndex];
            pg.Init();
            return pg;
        }
        void AddFont(FontHandle* pfont)
        {
            pGlyphs[GlyphIndex].SetNextFormat();
            pGlyphs[GlyphIndex].SetFmtHasFont();
            pNextFormatData[FormatDataIndex++].pFont = pfont;
            pfont->AddRef();
        }
        void AddColor(Color color)
        {
            pGlyphs[GlyphIndex].SetNextFormat();
            pGlyphs[GlyphIndex].SetFmtHasColor();
            pNextFormatData[FormatDataIndex++].ColorV = color.ToColor32();
        }
        void AddImage(ImageDesc* pimage)
        {
            pGlyphs[GlyphIndex].SetNextFormat();
            pGlyphs[GlyphIndex].SetFmtHasImage();
            pNextFormatData[FormatDataIndex++].pImage = pimage;
            pimage->AddRef();
        }
        unsigned GetGlyphIndex() const { return GlyphIndex; }
    };

    class Line
    {
    public:
        UInt32 MemSize;
        UByte  Data[0x26];
        inline bool IsData8() const { return (MemSize & 0x80000000) != 0; }
        GlyphEntry* GetGlyphs() const
        {
            return IsData8() ? reinterpret_cast<GlyphEntry*>(const_cast<UByte*>(Data + 0x1a))
                             : reinterpret_cast<GlyphEntry*>(const_cast<UByte*>(Data + 0x26));
        }
        FormatDataEntry* GetFormatData() const;
    };

    static void ReleasePartOfLine(GlyphEntry* pglyphs, unsigned glyphsCount, FormatDataEntry* pfmtData);
};

struct GFxLineCursor
{
    char     pad0[0x20];
    int      FirstGlyphWidth;
    char     pad1[0x58 - 0x24];
    int      LineWidth;
    int      LineWidthWithoutTrailingSpaces;
    char     pad2[0xd8 - 0x60];
    LineBuffer::GlyphInserter GlyphIns;
    char     pad3[0x160 - 0xd8 - sizeof(LineBuffer::GlyphInserter)];
};

class ParagraphFormatter
{
public:
    void TreatBidirectionalTextInLine();

    void*                   pDocView;
    const void*             pParagraph;
    const void*             pParaFormat;
    LineBuffer::Line*       pTempLine;
    GFxLineCursor           LineCursor;
};

void ParagraphFormatter::TreatBidirectionalTextInLine()
{
    LineCursor.LineWidth = LineCursor.LineWidthWithoutTrailingSpaces = 0;

    unsigned glyphsCount         = LineCursor.GlyphIns.GetGlyphIndex();

    struct FormatDataEntry_
    {
        LineBuffer::GlyphEntry  Glyph;
        Ptr<FontHandle>         pFont;
        Ptr<ImageDesc>          pImage;
        UInt32                  ColorV;
    };
    FormatDataEntry_* absFmt = new FormatDataEntry_[glyphsCount];
    {
        LineCursor.LineWidth =  LineCursor.FirstGlyphWidth;
        LineBuffer::GlyphIterator srcGI(pTempLine->GetGlyphs(), glyphsCount, pTempLine->GetFormatData());
        unsigned i;
        for (i = 0; !srcGI.IsFinished(); ++i, ++srcGI)
        {
            absFmt[i].Glyph = srcGI.GetGlyph();
            absFmt[i].pFont = srcGI.GetFontHandle();
            absFmt[i].pImage= srcGI.GetImage();
            absFmt[i].ColorV= srcGI.GetColor().ToColor32();

            if (i != 0)
                LineCursor.LineWidth += absFmt[i].Glyph.GetAdvance();
        }
    }
    LineCursor.LineWidthWithoutTrailingSpaces = LineCursor.LineWidth;
    LineBuffer::ReleasePartOfLine(pTempLine->GetGlyphs(), glyphsCount, pTempLine->GetFormatData());

    LineBuffer::GlyphInserter dstGI(pTempLine->GetGlyphs(), glyphsCount, pTempLine->GetFormatData());

    FontHandle* prevFont = NULL;
    ImageDesc*  prevImg = NULL;
    UInt32      prevColor = 0;
    for (int s = int(glyphsCount) - 1; s >= 0; --s, ++dstGI)
    {
        LineBuffer::GlyphEntry& ge = dstGI.GetGlyph();
        ge = absFmt[s].Glyph;
        ge.ClearFmtData();
        if (absFmt[s].pImage && prevImg != absFmt[s].pImage)
        {
            dstGI.AddImage(absFmt[s].pImage);
            prevImg = absFmt[s].pImage;
        }
        else
        {
            if (absFmt[s].pFont && prevFont != absFmt[s].pFont)
            {
                dstGI.AddFont(absFmt[s].pFont);
                prevFont = absFmt[s].pFont;
            }
            if (prevColor != absFmt[s].ColorV)
            {
                dstGI.AddColor(Color(absFmt[s].ColorV));
                prevColor = absFmt[s].ColorV;
            }
        }
        absFmt[s].pFont = NULL;
        absFmt[s].pImage= NULL;
    }
    delete [] absFmt;
}

} } }
