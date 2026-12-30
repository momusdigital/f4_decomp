// src: Scaleform GFx 4.3.28, Src/GFx/GFx_StaticText.cpp, StaticTextSnapshotData::Add
// src: PC_PDB_2019 0x1422fea30
#include "f4_common.h"

namespace Scaleform { namespace Render { namespace Text {

typedef unsigned __int64 UPInt;
#define GFX_TEXT_GUTTER 40.0f

template <typename T> T PixelsToFixp(T x) { return T((x) * T(20.)); }

struct RectF
{
    float x1, y1, x2, y2;
    float Width() const { return x2 - x1; }
    void  SetWidth(float w) { x2 = x1 + w; }
    RectF& Offset(float x, float y) { x1 += x; x2 += x; y1 += y; y2 += y; return *this; }
};

class Font
{
public:
    virtual void vslot0();
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual RectF& GetGlyphBounds(unsigned glyphIndex, RectF* prect) const;
    virtual void vslot8();
    virtual void vslot9();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual void vslot15();
    virtual void vslot16();
    virtual int GetCharValue(unsigned glyphIndex) const;
    static bool IsMissingGlyph(unsigned glyphIndex) { return (glyphIndex & 0xFFFF) == 0xFFFF; }
    float GetDescent() const { return Descent; }
    float GetAscent()  const { return Ascent;  }
private:
    char  pad[8];
    float Ascent;
    float Descent;
};

class FontHandle
{
public:
    Font* GetFont() const { return pFont; }
    void  Scaleform_RefCountImpl_Release() const;
private:
    char  pad[48];
    Font* pFont;
};

struct ImageDesc
{
    char  pad[24];
    float BaseLineX, BaseLineY;
    float ScreenWidth, ScreenHeight;
    void  Scaleform_RefCountNTSImpl_Release() const;
    float GetScreenWidth()  const { return ScreenWidth; }
    float GetScreenHeight() const { return ScreenHeight; }
    float GetBaseLineX() const { return BaseLineX; }
    float GetBaseLineY() const { return BaseLineY; }
};

class Highlighter;

struct HighlightInfo
{
    unsigned BackgroundColor;
    unsigned TextColor;
    unsigned UnderlineColor;
    unsigned char Flags;
    HighlightInfo() { Reset(); }
    void Reset() { BackgroundColor = TextColor = UnderlineColor = 0; Flags = 0; }
};

struct HighlightDesc
{
    UPInt         StartPos;
    UPInt         Length;
    __int64       Offset;
    UPInt         AdjStartPos;
    UPInt         GlyphNum;
    unsigned      Id;
    HighlightInfo Info;
    HighlightDesc() : StartPos((UPInt)-1), Length(0), Offset(-1), AdjStartPos(0), GlyphNum(0), Id(0) {}
};

class HighlighterPosIterator
{
    const Highlighter*  pManager;
    UPInt               CurAdjStartPos;
    UPInt               NumGlyphs;
    HighlightDesc       CurDesc;
public:
    HighlighterPosIterator() { CurAdjStartPos = NumGlyphs = 0; }
};

class GlyphEntry
{
    unsigned short Index;
    unsigned short Advance;
    unsigned short LenAndFontSize;
    unsigned short Flags;
public:
    unsigned GetIndex() const { return (Index < 65535) ? Index : ~0u; }
    float GetFontSize() const
    {
        unsigned fsz = LenAndFontSize & 0xFFF;
        if (!(Flags & 0x0010))
            return float(fsz);
        return float(fsz)/16.f;
    }
    bool HasFmtImage() const    { return (Flags & 0x0800) != 0; }
    bool IsNewLineChar() const  { return (Flags & 0x0100) != 0; }
    bool IsNegAdvance() const { return (Flags & 0x0040) != 0; }
    int  GetAdvance() const { return (!IsNegAdvance()) ? Advance : -(int)(Advance); }
};

union FormatDataEntry
{
    FontHandle* pFont;
    ImageDesc*  pImage;
    unsigned    ColorV;
};

class GlyphIterator
{
    GlyphEntry*             pGlyphs;
    GlyphEntry*             pEndGlyphs;
    FormatDataEntry*        pNextFormatData;
    HighlighterPosIterator  HighlighterIter;
    unsigned                ColorV, OrigColor, UnderlineColor, SelectionColor;
    FontHandle*             pFontHandle;
    ImageDesc*              pImage;
    unsigned                UnderlineStyle;
    unsigned                Delta;
public:
    void Scaleform_Render_Text_LineBuffer_GlyphIterator_UpdateDesc();
    void Scaleform_Render_Text_LineBuffer_GlyphIterator_operator_inc();
    GlyphIterator(void* pglyphs, unsigned glyphsCount, FormatDataEntry* pfmtData) :
        ColorV(0), OrigColor(0), UnderlineColor(0), SelectionColor(0), pFontHandle(0), pImage(0), UnderlineStyle(0),
        Delta(0)
    {
        pGlyphs         = reinterpret_cast<GlyphEntry*>(pglyphs);
        pEndGlyphs      = pGlyphs + glyphsCount;
        pNextFormatData = pfmtData;
        Scaleform_Render_Text_LineBuffer_GlyphIterator_UpdateDesc();
    }
    ~GlyphIterator()
    {
        if (pImage) pImage->Scaleform_RefCountNTSImpl_Release();
        if (pFontHandle) pFontHandle->Scaleform_RefCountImpl_Release();
    }
    bool         IsFinished() const { return !pGlyphs || pGlyphs >= pEndGlyphs; }
    Font*        GetFont()  const { if (pFontHandle) return pFontHandle->GetFont(); return 0; }
    GlyphEntry&  GetGlyph() const { return *pGlyphs; }
    ImageDesc*   GetImage() const { return pImage; }
    void         operator++() { Scaleform_Render_Text_LineBuffer_GlyphIterator_operator_inc(); }
};

struct LineData32
{
    unsigned          GlyphsCount;
    unsigned          TextPos;
    int               OffsetX, OffsetY;
    unsigned          Width, Height;
    unsigned          ParagraphId;
    unsigned          TextLength;
    unsigned short    ParagraphModId;
    unsigned short    BaseLineOffset;
    short             Leading;
    unsigned GetTextPos() const { return TextPos; }
    unsigned GetNumGlyphs() const { return GlyphsCount; }
    GlyphEntry* GetGlyphs() const { return reinterpret_cast<GlyphEntry*>(((unsigned char*)this) + 38); }
    float GetBaseLineOffset() const { return float(BaseLineOffset); }
    int  GetOffsetX() const { return OffsetX; }
    int  GetOffsetY() const { return OffsetY; }
};

struct LineData8
{
    unsigned        ParagraphId;
    unsigned        TextPosAndLength;
    int             OffsetX, OffsetY;
    unsigned short  Width, Height;
    unsigned short  ParagraphModId;
    unsigned short  BaseLineOffset;
    unsigned char   GlyphsCount;
    signed char     Leading;
    unsigned GetTextPos() const
    {
        unsigned v = TextPosAndLength & 0xFFFFFFu;
        return (v == 0xFFFFFFu) ? ~0u : v;
    }
    unsigned GetNumGlyphs() const { return GlyphsCount; }
    GlyphEntry* GetGlyphs() const { return reinterpret_cast<GlyphEntry*>(((unsigned char*)this) + 26); }
    float GetBaseLineOffset() const { return float(BaseLineOffset); }
    int  GetOffsetX() const { return OffsetX; }
    int  GetOffsetY() const { return OffsetY; }
};

class Line
{
    unsigned MemSize;
    union
    {
        LineData32  Data32;
        LineData8   Data8;
    };
public:
    inline bool IsData8() const  { return (MemSize & 0x80000000u) != 0; }
    unsigned GetTextPos() const      { return (IsData8()) ? Data8.GetTextPos() : Data32.GetTextPos(); }
    unsigned GetNumGlyphs() const      { return (IsData8()) ? Data8.GetNumGlyphs() : Data32.GetNumGlyphs(); }
    GlyphEntry* GetGlyphs() const { return (IsData8()) ? Data8.GetGlyphs() : Data32.GetGlyphs(); }
    FormatDataEntry* Scaleform_Render_Text_LineBuffer_Line_GetFormatData() const;
    float GetBaseLineOffset() const         { return (IsData8()) ? Data8.GetBaseLineOffset() : Data32.GetBaseLineOffset(); }
    int  GetOffsetX() const { return (IsData8()) ? Data8.GetOffsetX() : Data32.GetOffsetX(); }
    int  GetOffsetY() const { return (IsData8()) ? Data8.GetOffsetY() : Data32.GetOffsetY(); }
    GlyphIterator Begin() const { return GlyphIterator(GetGlyphs(), GetNumGlyphs(), Scaleform_Render_Text_LineBuffer_Line_GetFormatData()); }
};

class LineBuffer;

class LineBufferIterator
{
    friend class LineBuffer;
    LineBuffer*         pLineBuffer;
    const Highlighter*  pHighlight;
    unsigned            CurrentPos;
    float               YOffset;
    bool                StaticText;
public:
    LineBufferIterator(LineBuffer& lb);
    inline bool IsFinished() const;
    inline Line& operator*() const;
    inline LineBufferIterator& operator++();
};

class LineBuffer
{
public:
    inline LineBufferIterator Begin();
    Line** Lines;
    UPInt  LinesSize;
};

inline LineBufferIterator::LineBufferIterator(LineBuffer& lb) :
    pLineBuffer(&lb), pHighlight(0), CurrentPos(0), YOffset(0), StaticText(false) {}
inline LineBufferIterator LineBuffer::Begin() { return LineBufferIterator(*this); }
inline LineBufferIterator& LineBufferIterator::operator++()
{
    if (CurrentPos < pLineBuffer->LinesSize)
        ++CurrentPos;
    return *this;
}
inline bool LineBufferIterator::IsFinished() const
{
    return !pLineBuffer || CurrentPos >= pLineBuffer->LinesSize || (int)CurrentPos < 0;
}
inline Line& LineBufferIterator::operator*() const
{
    return *pLineBuffer->Lines[CurrentPos];
}


}}}

inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) { }

namespace Scaleform {

typedef unsigned __int64 UPInt;

class String
{
public:
    void Scaleform_String_AppendChar(unsigned ch);
    void AppendChar(unsigned ch) { Scaleform_String_AppendChar(ch); }
};

namespace GFx {

class StaticTextCharacter
{
public:
    virtual ~StaticTextCharacter();
    void AddRef() { ++RefCount; }
    void Scaleform_RefCountNTSImpl_Release() const;
    void Release() const { Scaleform_RefCountNTSImpl_Release(); }
    int RefCount;
    char pad[0xb4];
    Render::Text::LineBuffer TextGlyphRecords;
};

class StaticTextSnapshotData
{
public:
    struct CharRef
    {
        StaticTextCharacter* pChar;
        UPInt                CharCount;
        CharRef() {}
        CharRef(const CharRef& src)
        {
            if (src.pChar) src.pChar->AddRef();
            pChar = src.pChar;
            CharCount = src.CharCount;
        }
        ~CharRef() { if (pChar) pChar->Release(); }
    };

    class ArrayCharRefs
    {
    public:
        void Scaleform_ArrayDataBase_ResizeNoConstruct_StaticTextSnapshotData(const void* pheapAddr, UPInt newSize);
        void PushBack(const CharRef& val)
        {
            Scaleform_ArrayDataBase_ResizeNoConstruct_StaticTextSnapshotData(this, Size + 1);
            new (&Data[Size - 1]) CharRef(val);
        }
        CharRef* Data;
        UPInt    Size;
    };

    void Add(StaticTextCharacter* pstChar);

    ArrayCharRefs StaticTextCharRefs;
    char          pad[8];
    String        SnapshotString;
};

void StaticTextSnapshotData::Add(StaticTextCharacter* pstChar)
{
    using namespace Render::Text;
    CharRef cRef;
    cRef.pChar = pstChar;
    if (pstChar) pstChar->AddRef();
    cRef.CharCount = 0;
    float xoffset = 0;
    bool bfirst = true;

    for (LineBufferIterator iter = pstChar->TextGlyphRecords.Begin(); !iter.IsFinished(); ++iter)
    {
        Line& line = (*iter);
        float lineXOffset = float(line.GetOffsetX());
        if (!bfirst && lineXOffset == xoffset)
            SnapshotString.AppendChar('\n');
        else if (bfirst)
            xoffset = lineXOffset;
        GlyphIterator glyphIt = line.Begin();
        Font* pfont = glyphIt.GetFont();
        if (!pfont) continue;
        for (; !glyphIt.IsFinished(); ++glyphIt)
        {
            GlyphEntry& glyph = glyphIt.GetGlyph();
            unsigned idx = glyph.GetIndex();
            int ucs2 = pfont->GetCharValue(idx);
            if (ucs2 == -1) continue;
            cRef.CharCount++;
            SnapshotString.AppendChar(ucs2);
        }
        bfirst = false;
    }

    StaticTextCharRefs.PushBack(cRef);
}

}}
