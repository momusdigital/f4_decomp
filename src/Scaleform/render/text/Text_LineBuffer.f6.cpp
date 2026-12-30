// Functions of Scaleform/render/text/Text_LineBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>

// @f4 0x1423e99c0  Scaleform/render/text/Text_LineBuffer.cpp:553
#pragma push_macro("GFX_TEXT_GUTTER")
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_LineBuffer.cpp:550, LineBuffer::CreateVisibleTextLayout

extern "C" float sqrtf(float x);

namespace Scaleform {

typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32; // src: Kernel/SF_Types.h:481
typedef signed char         SInt8;
typedef short               SInt16;
typedef int                 SInt32;
typedef unsigned __int64    UPInt;
typedef __int64             SPInt;

enum StatBasicValues
{
    StatGroup_Default = 0,
    StatGroup_Core    = 16,
    Stat_Mem          = StatGroup_Default + 1,
    Stat_Default_Mem  = Stat_Mem + 1,
};

enum StatGroup
{
    StatGroup_Renderer = 1 << 6,
};

} // Scaleform

namespace Scaleform {

enum GStatRenderer
{
    StatRender_Default            = StatGroup_Renderer,
    StatRender_Mem                = StatRender_Default + 1,
    StatRender_MeshStaging_Mem    = StatRender_Mem + 1,
    StatRender_RenderPipeline_Mem = StatRender_Mem + 2,
    StatRender_MeshCacheMgmt_Mem  = StatRender_Mem + 3,
    StatRender_Context_Mem        = StatRender_Mem + 4,
    StatRender_NodeData_Mem       = StatRender_Mem + 5,
    StatRender_TreeCache_Mem      = StatRender_Mem + 6,
    StatRender_TextureManager_Mem = StatRender_Mem + 7,
    StatRender_MatrixPool_Mem     = StatRender_Mem + 8,
    StatRender_Text_Mem           = StatRender_Mem + 9,
    StatRender_Font_Mem           = StatRender_Mem + 10
};

} // Scaleform

namespace Scaleform {

// src: Kernel/SF_Log.h:62
enum LogMessageType
{
    LogMessage_Text    = 0x00000,
    LogMessage_Warning = 0x20000,
};

// src: Kernel/SF_Log.h:83
enum LogChannel
{
    LogChannel_General = 0x1000,
    LogChannel_Debug   = 0x2000,
};

// src: Kernel/SF_Log.h:100
class LogMessageId
{
    int Id;
public:
    LogMessageId(int id = 0) : Id(id) { }
    LogMessageId(const LogMessageId& other) : Id(other.Id) { }
};

// src: Kernel/SF_Log.h:120
enum LogConstants
{
    Log_Warning = LogChannel_General | LogMessage_Warning,
};

void LogDebugMessage(LogMessageId id, const char* fmt, ...);

} // Scaleform

namespace Scaleform {

// src: Kernel/SF_RefCount.h:67
class RefCountImplCore
{
protected:
    volatile int RefCount; // src: Kernel/SF_RefCount.h:70
public:
    RefCountImplCore() : RefCount(1) { }
    virtual ~RefCountImplCore();
};

// src: Kernel/SF_RefCount.h:103
class RefCountNTSImplCore
{
protected:
    mutable int RefCount;
public:
    RefCountNTSImplCore() : RefCount(1) { }
    virtual ~RefCountNTSImplCore();
};

// src: Kernel/SF_RefCount.h:143
class RefCountImpl : public RefCountImplCore
{
public:
    void AddRef();
    void Release();
};

// src: Kernel/SF_RefCount.h:166
class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
    void AddRef() const { RefCount++; }
    void Release() const;
};

template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
public:
    RefCountBaseStatImpl() { }
};

// src: Kernel/SF_RefCount.h:242
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
public:
    RefCountBase() : RefCountBaseStatImpl<RefCountImpl, Stat>() { }
};

// src: Kernel/SF_RefCount.h:272
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
public:
    RefCountBaseNTS() : RefCountBaseStatImpl<RefCountNTSImpl, Stat>() { }
};

// src: Kernel/SF_RefCount.h:364
template<class C>
class Ptr
{
protected:
    C* pObject;
public:
    Ptr() : pObject(0) { }
    Ptr(C* pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    Ptr(const Ptr<C>& src)
    {
        if (src.pObject) src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    const Ptr<C>& operator = (const Ptr<C>& src)
    {
        if (src.pObject) src.pObject->AddRef();
        if (pObject) pObject->Release();
        pObject = src.pObject;
        return *this;
    }
    const Ptr<C>& operator = (C* psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }
    C* GetPtr() const { return pObject; }
    C& operator * () const { return *pObject; }
    C* operator -> () const { return pObject; }
    operator C* () const { return pObject; }
};

} // Scaleform

namespace Scaleform { namespace Render {

// src: Render/Render_Color.h:70
class Color
{
public:
    struct Rgb32
    {
        UInt8 Blue;
        UInt8 Green;
        UInt8 Red;
        UInt8 Alpha;
    };
    union
    {
        Rgb32  Channels;
        UInt32 Raw;
    };
    Color() { }
    Color(const Color& c) { SetColor(c); }
    Color(UInt32 raw32) { SetColor(raw32); }
    const Color& operator = (const Color& c) { Raw = c.Raw; return *this; }
    bool operator == (Color c) const { return Raw == c.Raw; }
    bool operator != (Color c) const { return Raw != c.Raw; }
    void SetColor(const Color& c) { Raw = c.Raw; }
    void SetColor(UInt32 raw) { Raw = raw; }
    UInt32 ToColor32() const { return Raw; }
};

// src: Render/Render_Types2D.h:186
template<class T>
class Point
{
public:
    T x;
    T y;
    Point() { }
    Point(T x2, T y2) { SetPoint(x2, y2); }
    Point(const Point& pt) { SetPoint(pt); }
    void SetPoint(T x2, T y2) { x = x2; y = y2; }
    void SetPoint(const Point& pt) { SetPoint(pt.x, pt.y); }
    Point& Offset(T x2, T y2) { x += x2; y += y2; return *this; }
    Point& Offset(const Point& pt) { return Offset(pt.x, pt.y); }
    const Point& operator = (const Point& pt) { SetPoint(pt); return *this; }
    const Point& operator += (const Point& pt) { return Offset(pt); }
    const Point& operator -= (const Point& pt) { return Offset(-pt.x, -pt.y); }
    const Point operator - () const { return Point(-x, -y); }
};
typedef Point<float> PointF;

// src: Render/Render_Types2D.h:336
template <class T>
class RectData
{
public:
    T x1, y1, x2, y2;
};

template <>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
    float y1, x2, y2;
};

// src: Render/Render_Types2D.h:344
template <class T>
class Rect : public RectData<T>
{
public:
    using RectData<T>::x1;
    using RectData<T>::y1;
    using RectData<T>::x2;
    using RectData<T>::y2;

    Rect() { SetRect(0, 0, 0, 0); }
    Rect(const Rect<T>& rc) { SetRect(rc); }
    Rect(T left, T top, T right, T bottom) { SetRect(left, top, right, bottom); }

    void SetRect(T l, T t, T r, T b) { x1 = l; y1 = t; x2 = r; y2 = b; }
    void SetRect(const Rect<T>& rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }

    Point<T> TopLeft() const { return Point<T>(x1, y1); }

    T Width() const  { return x2 - x1; }
    T Height() const { return y2 - y1; }

    Rect<T>& Offset(T x, T y)              { x1 += x; x2 += x; y1 += y; y2 += y; return *this; }
    Rect<T>& Offset(const Point<T>& pt)    { return Offset(pt.x, pt.y); }
    Rect<T>& Expand(T l, T t, T r, T b)    { x1 -= l; x2 += r; y1 -= t; y2 += b; return *this; }
    Rect<T>& Expand(T h, T v)              { return Expand(h, v, h, v); }
    Rect<T>& Union(T left, T top, T right, T bottom);
    void UnionRect(Rect<T>* pdest, const Rect<T>& r) const;
    Rect<T>& Union(const Rect<T>& r)       { return Union(r.x1, r.y1, r.x2, r.y2); }

    const Rect<T>& operator = (const Rect<T>& r) { SetRect(r); return *this; }
    const Rect<T>& operator += (const Point<T>& pt) { return Offset(pt); }
    Rect<T>& operator -= (const Point<T>& pt)       { return Offset(-pt); }
};
typedef Rect<float> RectF;

template <class T>
void Rect<T>::UnionRect(Rect<T>* pdest, const Rect<T>& r) const
{
    pdest->x1 = (x1 > r.x1) ? r.x1 : x1;
    pdest->x2 = (x2 > r.x2) ? x2 : r.x2;
    pdest->y1 = (y1 > r.y1) ? r.y1 : y1;
    pdest->y2 = (y2 > r.y2) ? y2 : r.y2;
}

template <class T>
Rect<T>& Rect<T>::Union(T left, T top, T right, T bottom)
{
    Rect<T> ur;
    UnionRect(&ur, Rect<T>(left, top, right, bottom));
    SetRect(ur);
    return *this;
}

// src: Render/Render_Types2D.h:1138
template <typename T>
class Matrix2x4Data
{
public:
    __declspec(align(16)) T M[2][4];
};

// src: Render/Render_Matrix2x4.h:975
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
public:
    using Matrix2x4Data<T>::M;
    T GetXScale() const { return sqrtf(M[0][0] * M[0][0] + M[1][0] * M[1][0]); }
    T GetYScale() const { return sqrtf(M[1][1] * M[1][1] + M[0][1] * M[0][1]); }
};
typedef Matrix2x4<float> Matrix2F;

class Image;

// src: Render/Render_Font.h:103
class Font : public RefCountBase<Font, StatRender_Font_Mem>
{
public:
    enum FontFlags
    {
        FF_Italic = 0x0001,
        FF_Bold   = 0x0002,
    };
    virtual ~Font();
    virtual const char* GetName() const = 0;
    virtual int    GetGlyphIndex(UInt16 code) = 0;
    virtual float  GetAdvance(unsigned glyphIndex) const = 0;
    virtual float  GetKerningAdjustment(unsigned lastCode, unsigned thisCode) const = 0;
    virtual float  GetGlyphWidth(unsigned glyphIndex) const = 0;
    virtual float  GetGlyphHeight(unsigned glyphIndex) const = 0; // src: Render/Render_Font.h:206
    virtual RectF& GetGlyphBounds(unsigned glyphIndex, RectF* prect) const = 0;
};

// src: Render/Render_GlyphParam.h:55
enum TextUnderlineStyle
{
    TextUnderline_Single,
    TextUnderline_Thick,
    TextUnderline_Dotted,
    TextUnderline_DottedThick,
    TextUnderline_Dithered,
    TextUnderline_DitheredThick
};

class FontCacheHandle;

// src: Render/Render_GlyphParam.h:77
struct GlyphParam
{
    FontCacheHandle* pFont;
    UInt16           GlyphIndex;
    UInt16           FontSize;
    UInt16           Flags;
    UInt16           BlurX;
    UInt16           BlurY;
    UInt16           BlurStrength;
};

// src: Render/Render_GlyphParam.h:170
struct TextFieldParam
{
    enum { ShadowDisabled = 0x01 };

    GlyphParam TextParam;
    GlyphParam ShadowParam;
    UInt32     ShadowColor;
    float      ShadowOffsetX;
    float      ShadowOffsetY;
};

}} // Scaleform::Render

namespace Scaleform { namespace Render {

// src: Render/Render_TextLayout.h:222
class TextLayout
{
public:
    class Builder
    {
    public:
        void SetClipBox(const RectF& b)        { ClipBox = b; }
        void SetParam(const TextFieldParam& p) { Param = p; }

        void AddChar(unsigned glyphIndex, float advance, bool invisible, bool fauxBold, bool fauxItalic);
        void AddImage(Image* img, float scaleX, float scaleY, float baseLine, float advance);
        void AddSelection(const RectF& r, UInt32 color);
        void AddUnderline(float x, float y, float len, TextUnderlineStyle style, UInt32 color);
        void AddRefCntData(RefCountImpl*);
        void ChangeColor(UInt32 color);
        void ChangeFont(Font* f, float size);
        void SetNewLine(float x, float y);

    private:
        TextFieldParam Param;
        RectF          Bounds;
        RectF          ClipBox;
    };
};

}} // Scaleform::Render

namespace Scaleform {

// src: Kernel/SF_Array.h:33
struct ArrayDefaultPolicy
{
};

// src: Render/Text/Text_LineBuffer.cpp:47 (array storage reduced to its data/size/policy fields)
template<class T>
class ArrayLH
{
public:
    T*                 Data;
    UPInt              Size;
    ArrayDefaultPolicy Policy;

    UPInt GetSize() const { return Size; }
    const T& operator [] (UPInt index) const { return Data[index]; }
    T& operator [] (UPInt index) { return Data[index]; }
};

} // Scaleform

namespace Scaleform { namespace Render { namespace Text {

template <typename T> T PixelsToFixp(T x) { return T((x) * T(20.)); }

#define GFX_TEXT_GUTTER PixelsToFixp(2.f)

// src: Render/Text/Text_Highlight.h:48
struct HighlightInfo
{
    enum UnderlineStyle
    {
        Underline_None           = 0,
        Underline_Single         = 1,
        Underline_Thick          = 2,
        Underline_Dotted         = 3,
        Underline_DottedThick    = 4,
        Underline_DitheredSingle = 5,
        Underline_DitheredThick  = 6
    };
    Color BackgroundColor;
    Color TextColor;
    Color UnderlineColor;
    UInt8 Flags;
};

// src: Render/Text/Text_Highlight.h:121
struct HighlightDesc
{
    UPInt        StartPos;
    UPInt        Length;
    SPInt        Offset;
    UPInt        AdjStartPos;
    UPInt        GlyphNum;
    unsigned     Id;
    HighlightInfo Info;
};

class Highlighter;

// src: Render/Text/Text_Highlight.h:167 (IsFinished at 0x1423e87a0, bound by address below)
bool Scaleform_Render_Text_HighlighterPosIterator_IsFinished(const void* piter);

// src: Render/Text/Text_Highlight.h:150
class HighlighterPosIterator
{
    const Highlighter* pManager;
    UPInt              CurAdjStartPos;
    UPInt              NumGlyphs;
    HighlightDesc      CurDesc;
public:
    void operator += (UPInt p);
    bool IsFinished() const { return Scaleform_Render_Text_HighlighterPosIterator_IsFinished(this); }
};

// src: Render/Text/Text_Highlight.h:194
class Highlighter
{
public:
    bool HasUnderlineHighlight() const;
};

// src: Render/Text/Text_Core.h:85
struct ImageDesc : public RefCountBaseNTS<ImageDesc, StatRender_Text_Mem>
{
    Ptr<Image> pImage;
    float      BaseLineX, BaseLineY;
    float      ScreenWidth, ScreenHeight;
    Matrix2F   Matrix;

    float GetScreenWidth() const { return ScreenWidth; }
    float GetXScale() const { return Matrix.GetXScale(); }
    float GetYScale() const { return Matrix.GetYScale(); }
};

class FontManagerBase;

// src: Kernel/SF_String.h:440 (storage reduced)
class StringLH
{
    void* pData;
public:
    StringLH() : pData(0) { }
};

// src: Render/Text/Text_FontManager.h:29
class FontHandle : public RefCountBase<FontHandle, StatRender_Text_Mem>
{
protected:
    FontManagerBase* pFontManager;
    unsigned         OverridenFontFlags;
    StringLH         FontName;
    float            FontScaleFactor;
    Ptr<Font>        pFont;
public:
    enum FontFlags
    {
        FF_Italic = Font::FF_Italic,
        FF_Bold   = Font::FF_Bold,
    };
    virtual ~FontHandle();
    Font* GetFont() const { return pFont; }
    bool IsFauxBold() const   { return (OverridenFontFlags & FF_Bold) != 0; }
    bool IsFauxItalic() const { return (OverridenFontFlags & FF_Italic) != 0; }
};

// src: Render/Text/Text_LineBuffer.h:41
struct LineBufferGeometry
{
    unsigned FirstVisibleLinePos;
    RectF    VisibleRect;
    unsigned HScrollOffset;
    enum
    {
        Flag_StaticText = 0x04,
        Flag_NoClipping = 0x20
    };
    UInt8 Flags;

    bool IsStaticText() const  { return (Flags & Flag_StaticText) != 0; }
    bool IsNoClipping() const  { return (Flags & Flag_NoClipping) != 0; }
};

class LineBuffer
{
public:
    // src: Render/Text/Text_LineBuffer.h:103
    class GlyphEntry
    {
        UInt16 Index;
        UInt16 Advance;
        UInt16 LenAndFontSize;
        enum
        {
            Mask_Length     = 0xF,
            Shift_Length    = 12,
            Mask_FontSize   = 0xFFF,
            Shift_FontSize  = 0,
            Flags_FractionalFontSize = 0x0010,
            Flags_NegAdvance = 0x0040,
            Flags_Underline     = 0x0400,
            Flags_InvisibleChar = 0x0200,
            Flags_NewLineChar   = 0x0100
        };
        UInt16 Flags;
        bool IsNegAdvance() const { return (Flags & Flags_NegAdvance) != 0; }
    public:
        unsigned GetLength() const { return (LenAndFontSize >> Shift_Length) & Mask_Length; }
        unsigned GetIndex() const { return (Index < 65535) ? Index : ~0u; }
        float GetFontSize() const
        {
            unsigned fsz = (LenAndFontSize >> Shift_FontSize) & Mask_FontSize;
            if (!(Flags & Flags_FractionalFontSize))
                return float(fsz);
            return float(fsz) / 16.f;
        }
        bool IsUnderline() const      { return (Flags & Flags_Underline) != 0; }
        bool IsCharInvisible() const  { return (Flags & Flags_InvisibleChar) != 0; }
        bool IsNewLineChar() const    { return (Flags & Flags_NewLineChar) != 0; }
        int  GetAdvance() const { return (!IsNegAdvance()) ? Advance : -(int)(Advance); }
    };

    union FormatDataEntry
    {
        FontHandle* pFont;
        ImageDesc*  pImage;
        UInt32      ColorV;
    };

    // src: Render/Text/Text_LineBuffer.h:285
    class GlyphIterator
    {
        GlyphEntry*        pGlyphs;
        GlyphEntry*        pEndGlyphs;
        FormatDataEntry*   pNextFormatData;
        HighlighterPosIterator HighlighterIter;
        UInt32             ColorV, OrigColor, UnderlineColor, SelectionColor;
        Ptr<FontHandle>    pFontHandle;
        Ptr<ImageDesc>     pImage;
        HighlightInfo::UnderlineStyle UnderlineStyle;
        unsigned           Delta;

        void UpdateDesc();
    public:
        bool IsFinished() const { return !pGlyphs || pGlyphs >= pEndGlyphs; }
        void operator ++()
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
        Font* GetFont() const { return (pFontHandle) ? pFontHandle->GetFont() : NULL; }
        FontHandle* GetFontHandle() const { return pFontHandle; }
        bool IsFauxBold() const   { return (pFontHandle) ? pFontHandle->IsFauxBold() : false; }
        bool IsFauxItalic() const { return (pFontHandle) ? pFontHandle->IsFauxItalic() : false; }
        Color GetColor() const { return Color(ColorV); }
        const GlyphEntry& GetGlyph() const { return *pGlyphs; }
        ImageDesc* GetImage() const { return pImage; }
        bool HasImage() const { return !!pImage; }
        bool IsUnderline() const { return UnderlineStyle != HighlightInfo::Underline_None; }
        Color GetUnderlineColor() const { return Color(UnderlineColor); }
        HighlightInfo::UnderlineStyle GetUnderlineStyle() const { return UnderlineStyle; }
        bool IsSelected() const { return SelectionColor != 0; }
        Color GetSelectionColor() const { return Color(SelectionColor); }
    };

    // src: Render/Text/Text_LineBuffer.h:444
    struct LineData32
    {
        UInt32  GlyphsCount;
        UInt32  TextPos;
        SInt32  OffsetX, OffsetY;
        UInt32  Width, Height;
        UInt32  ParagraphId;
        UInt32  TextLength;
        UInt16  ParagraphModId;
        UInt16  BaseLineOffset;
        SInt16  Leading;

        float GetBaseLineOffset() const { return float(BaseLineOffset); }
        int   GetLeading() const        { return int(Leading); }
        int   GetNonNegLeading() const  { return Leading > 0 ? int(Leading) : 0; }
        int   GetHeight() const         { return int(Height); }
        int   GetOffsetX() const        { return OffsetX; }
        int   GetOffsetY() const        { return OffsetY; }
    };

    // src: Render/Text/Text_LineBuffer.h:518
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

        float GetBaseLineOffset() const { return float(BaseLineOffset); }
        int   GetLeading() const        { return int(Leading); }
        int   GetNonNegLeading() const  { return Leading > 0 ? int(Leading) : 0; }
        int   GetHeight() const         { return int(Height); }
        int   GetOffsetX() const        { return OffsetX; }
        int   GetOffsetY() const        { return OffsetY; }
    };

    // src: Render/Text/Text_LineBuffer.h:612
    class Line
    {
        UInt32 MemSize;
        enum Flags
        {
            Flags_Data8 = 0x80000000u,
        };
        union
        {
            LineData32 Data32;
            LineData8  Data8;
        };
    public:
        bool IsData8() const { return (MemSize & Flags_Data8) != 0; }

        float GetBaseLineOffset() const { return (IsData8()) ? Data8.GetBaseLineOffset() : Data32.GetBaseLineOffset(); }
        float GetAscent() const         { return GetBaseLineOffset(); }
        int   GetNonNegLeading() const  { return (IsData8()) ? Data8.GetNonNegLeading() : Data32.GetNonNegLeading(); }
        int   GetHeight() const         { return (IsData8()) ? Data8.GetHeight() : Data32.GetHeight(); }
        int   GetOffsetX() const        { return (IsData8()) ? Data8.GetOffsetX() : Data32.GetOffsetX(); }
        int   GetOffsetY() const        { return (IsData8()) ? Data8.GetOffsetY() : Data32.GetOffsetY(); }

        GlyphIterator Begin(const Highlighter* phighlighter) const;
    };

    class Iterator
    {
        LineBuffer*         pLineBuffer;
        const Highlighter*  pHighlight;
        unsigned            CurrentPos;
        float               YOffset;
        bool                StaticText;
    public:
        Iterator() : pLineBuffer(NULL), pHighlight(NULL), CurrentPos(0), YOffset(0), StaticText(false) { }
        Iterator(LineBuffer& lb, unsigned pos, float yoffset = 0) :
            pLineBuffer(&lb), pHighlight(NULL), CurrentPos(pos), YOffset(yoffset), StaticText(lb.IsStaticText()) { }

        bool IsFinished() const
        {
            return !pLineBuffer || CurrentPos >= pLineBuffer->Lines.GetSize() || (int)CurrentPos < 0;
        }
        bool IsVisible() const
        {
            if (!IsFinished())
            {
                if (StaticText) return true;
                return pLineBuffer->IsLineVisible(CurrentPos, YOffset);
            }
            return false;
        }
        Iterator& operator ++()
        {
            if (CurrentPos < pLineBuffer->Lines.GetSize())
                ++CurrentPos;
            return *this;
        }
        Line& operator *() const
        {
            return (*pLineBuffer)[CurrentPos];
        }
    };

    class ConstIterator
    {
        const LineBuffer*   pLineBuffer;
        const Highlighter*  pHighlight;
        unsigned            CurrentPos;
        float               YOffset;
        bool                StaticText;
    public:
        ConstIterator() : pLineBuffer(NULL), pHighlight(NULL), CurrentPos(0), YOffset(0), StaticText(0) { }
        ConstIterator(const LineBuffer& lb) :
            pLineBuffer(&lb), CurrentPos(0), YOffset(0), StaticText(lb.IsStaticText()) { }
        ConstIterator(const LineBuffer& lb, unsigned pos, float yoffset = 0) :
            pLineBuffer(&lb), CurrentPos(pos), YOffset(yoffset), StaticText(lb.IsStaticText()) { }

        bool IsFinished() const
        {
            return !pLineBuffer || CurrentPos >= pLineBuffer->Lines.GetSize() || (int)CurrentPos < 0;
        }
        const Line& operator *() const
        {
            return (*pLineBuffer)[CurrentPos];
        }
        const Line* operator ->() const
        {
            return &(*pLineBuffer)[CurrentPos];
        }
    };

    Line& operator [] (unsigned pos)             { return *Lines[pos]; }
    const Line& operator [] (unsigned pos) const { return *Lines[pos]; }
    unsigned GetSize() const { return (unsigned)Lines.GetSize(); }

    // src: Render/Text/Text_LineBuffer.cpp:277
    unsigned GetVScrollOffsetInFixp() const
    {
        int yOffset = 0;
        if (Geom.FirstVisibleLinePos != 0)
        {
            ConstIterator visIt   = BeginVisible(0);
            ConstIterator linesIt = Begin();
            if (!visIt.IsFinished() && !linesIt.IsFinished())
            {
                yOffset = visIt->GetOffsetY() - linesIt->GetOffsetY();
            }
        }
        return unsigned(yOffset);
    }

    Iterator BeginVisible(float yoffset)             { return Iterator(*this, Geom.FirstVisibleLinePos, yoffset); }
    ConstIterator BeginVisible(float yoffset) const  { return ConstIterator(*this, Geom.FirstVisibleLinePos, yoffset); }
    ConstIterator Begin() const                      { return ConstIterator(*this); }

    bool IsStaticText() const  { return Geom.IsStaticText(); }
    bool IsPartiallyVisible(float yOffset) const;
    bool IsLineVisible(unsigned lineIndex, float yOffset) const;

    void CreateVisibleTextLayout(Render::TextLayout::Builder& bld,
                                 const Highlighter* phighlighter,
                                 const Render::TextFieldParam& textFieldParam);

    ArrayLH<Line*>     Lines;
    LineBufferGeometry Geom;

    class TextLineAllocator
    {
    } LineAllocator;
    unsigned LastHScrollOffset;
};

inline bool LineBuffer::IsLineVisible(unsigned lineIndex, float yOffset) const
{
    const Line& line = *Lines[lineIndex];
    if (lineIndex == Geom.FirstVisibleLinePos)
    {
        return (line.GetOffsetY() + yOffset <= Geom.VisibleRect.Height() + GFX_TEXT_GUTTER/2);
    }
    return lineIndex > Geom.FirstVisibleLinePos &&
        (line.GetOffsetY() + line.GetHeight() + yOffset <= Geom.VisibleRect.Height() + GFX_TEXT_GUTTER/2);
}

// src: Render/Text/Text_LineBuffer.cpp:534
static TextUnderlineStyle ConvertUnderlineStyle(HighlightInfo::UnderlineStyle st)
{
    switch(st)
    {
    case HighlightInfo::Underline_Single:           return TextUnderline_Single; break;
    case HighlightInfo::Underline_Thick:            return TextUnderline_Thick; break;
    case HighlightInfo::Underline_Dotted:           return TextUnderline_Dotted; break;
    case HighlightInfo::Underline_DottedThick:      return TextUnderline_DottedThick; break;
    case HighlightInfo::Underline_DitheredSingle:   return TextUnderline_Dithered; break;
    case HighlightInfo::Underline_DitheredThick:    return TextUnderline_DitheredThick; break;
    default:;
    }
    return TextUnderline_Single;
}

// src: Render/Text/Text_LineBuffer.cpp:550
void LineBuffer::CreateVisibleTextLayout(Render::TextLayout::Builder& bld,
                                         const Highlighter* phighlighter,
                                         const Render::TextFieldParam& textFieldParam)
{
    float yOffset = -float(GetVScrollOffsetInFixp());

    Iterator linesIt = BeginVisible(yOffset);
    RectF glyphBounds;
    bool hasUnderline = false;
    if (phighlighter)
    {
        hasUnderline = phighlighter->HasUnderlineHighlight();
    }
    Color prevColor(0u);
    Font* prevFont = NULL;
    float prevFontSize = 0;
    bool  maskApplied;

    if (!IsStaticText() && !Geom.IsNoClipping() && IsPartiallyVisible(yOffset))
    {
        bld.SetClipBox(Geom.VisibleRect);
        maskApplied = true;
    }
    else
        maskApplied = false;
    for(; linesIt.IsVisible(); ++linesIt)
    {
        Line& line = *linesIt;
        PointF offset;
        offset.x = (float)line.GetOffsetX();
        offset.y = (float)line.GetOffsetY();
        offset += Geom.VisibleRect.TopLeft();
        offset.y += yOffset + line.GetBaseLineOffset();
        GlyphIterator glyphIt = line.Begin(phighlighter);
        bool firstVisible = true;

        Color prevSelectionColor(0u);
        RectF selectionRect(0,0,0,0);

        HighlightInfo::UnderlineStyle prevUnderlineStyle = HighlightInfo::Underline_None;
        Color                         prevUnderlineColor(0u);

        int     underlineLen = 0;
        PointF  underlineBeginPt(0,0);
        float descent = float(line.GetHeight() - line.GetBaseLineOffset());

        for (int advance = 0; !glyphIt.IsFinished(); ++glyphIt, offset.x += advance)
        {
            const GlyphEntry& glyph = glyphIt.GetGlyph();

            advance = glyph.GetAdvance();

            float       scale       = 1.0f;
            float       approxSymW  = 0;
            unsigned    index       = glyph.GetIndex();
            ImageDesc*  pimage      = NULL;
            Font*       pfont       = NULL;
            float       fontSize    = -1;
            Color       selectionColor = glyphIt.GetSelectionColor();

            if (glyphIt.HasImage())
            {
                pimage = glyphIt.GetImage();
                approxSymW = pimage->GetScreenWidth();
            }
            else
            {
                fontSize = (float)PixelsToFixp(glyph.GetFontSize());
                scale = fontSize / 1024.0f;

                pfont = glyphIt.GetFont();

                if (!IsStaticText())
                {
                    if (index == ~0u)
                        approxSymW = float(advance) * scale;
                    else
                        approxSymW = pfont->GetGlyphBounds(index, &glyphBounds).x2 * scale;
                }
                else
                {
                    approxSymW = 0;
                }
            }
            float adjox = offset.x - Geom.HScrollOffset;

            if (!IsStaticText())
            {
                if (adjox + approxSymW <= Geom.VisibleRect.x1)
                    continue;

                if (int(adjox) >= int(Geom.VisibleRect.x2))
                    break;
            }
            hasUnderline = glyphIt.IsUnderline();

            if (firstVisible)
            {
                bld.SetNewLine(adjox, offset.y);
                firstVisible = false;
            }

            if (!glyph.IsCharInvisible() &&
                !maskApplied && !IsStaticText() && !Geom.IsNoClipping() &&
                ((adjox < Geom.VisibleRect.x1 && adjox + approxSymW > Geom.VisibleRect.x1) ||
                (adjox < Geom.VisibleRect.x2 && adjox + approxSymW > Geom.VisibleRect.x2)))
            {
                RectF r(Geom.VisibleRect);
                r.Expand(0, GFX_TEXT_GUTTER);
                bld.SetClipBox(r);
                maskApplied = true;
            }

            if (pimage)
            {
                if (pimage->pImage)
                {
                    float yscale = pimage->GetYScale();
                    bld.AddImage(pimage->pImage, pimage->GetXScale(), yscale,
                                 pimage->BaseLineY, float(advance));
                }
                else
                    LogDebugMessage(Log_Warning, "An image in TextLayout is NULL");
                continue;
            }

            Color color(glyphIt.GetColor());
            if (color != prevColor)
            {
                bld.ChangeColor(color.ToColor32());
            }
            if (pfont != prevFont || fontSize != prevFontSize)
            {
                bld.ChangeFont(pfont, fontSize);

                FontHandle* fh = glyphIt.GetFontHandle();
                bld.AddRefCntData(fh);
            }

            if (!glyph.IsNewLineChar())
            {
                if (prevUnderlineColor != glyphIt.GetUnderlineColor() || prevUnderlineStyle != glyphIt.GetUnderlineStyle())
                {
                    if (prevUnderlineColor != 0)
                    {
                        bld.AddUnderline(underlineBeginPt.x - float(Geom.HScrollOffset),
                            underlineBeginPt.y + descent/2, float(underlineLen),
                            ConvertUnderlineStyle(prevUnderlineStyle), prevUnderlineColor.ToColor32());
                    }
                    underlineBeginPt = offset;
                    underlineLen     = advance;
                }
                else if (glyphIt.GetUnderlineColor() != 0)
                {
                    underlineLen += advance;
                }
            }
            else
            {
                if (prevUnderlineColor != 0)
                {
                    bld.AddUnderline(underlineBeginPt.x - float(Geom.HScrollOffset),
                        underlineBeginPt.y + descent/2, float(underlineLen),
                        ConvertUnderlineStyle(prevUnderlineStyle), prevUnderlineColor.ToColor32());
                }
                underlineLen = 0;
                hasUnderline = false;
            }

            if (glyphIt.IsSelected() || prevSelectionColor != 0)
            {
                RectF glyphRect(0, 0,  float(advance), float(line.GetHeight() + line.GetNonNegLeading()));
                PointF rectOff(offset.x, offset.y - float(line.GetAscent()));
                glyphRect += rectOff;
                if (selectionColor != prevSelectionColor)
                {
                    if (prevSelectionColor != 0)
                    {
                        RectF sr(selectionRect);
                        sr -= PointF(float(Geom.HScrollOffset), 0);
                        bld.AddSelection(sr, prevSelectionColor.ToColor32());
                    }
                    selectionRect = glyphRect;
                }
                else if (selectionColor != 0)
                {
                    selectionRect.Union(glyphRect);
                }
            }

            bld.AddChar(index, float(advance), glyph.IsCharInvisible(), glyphIt.IsFauxBold(), glyphIt.IsFauxItalic());
            prevColor           = color;
            prevFont            = pfont;
            prevFontSize        = fontSize;
            prevSelectionColor  = selectionColor;
            if (hasUnderline)
            {
                prevUnderlineColor  = glyphIt.GetUnderlineColor();
                prevUnderlineStyle  = glyphIt.GetUnderlineStyle();
            }
            else
            {
                prevUnderlineColor = Color(0u);
                prevUnderlineStyle = HighlightInfo::Underline_None;
            }
        }
        if (prevUnderlineColor != 0)
        {
            bld.AddUnderline(underlineBeginPt.x - float(Geom.HScrollOffset), underlineBeginPt.y + descent/2,
                float(underlineLen), ConvertUnderlineStyle(prevUnderlineStyle), prevUnderlineColor.ToColor32());
        }
        if (prevSelectionColor != 0)
        {
            selectionRect -= PointF(float(Geom.HScrollOffset), 0);
            bld.AddSelection(selectionRect, prevSelectionColor.ToColor32());
        }
    }
    bld.SetParam(textFieldParam);
}

}}}
#pragma pop_macro("GFX_TEXT_GUTTER")
