// Functions of Scaleform/render/text/Text_DocView in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1422861a0  Scaleform/render/text/Text_DocView.cpp:2217
#pragma push_macro("GFX_EDIT_HSCROLL_DELTA")
#pragma push_macro("GFX_MIN_LINE_HEIGHT_FOR_AUTOSIZE")
#pragma push_macro("GFX_TEXT_GUTTER")
#pragma push_macro("SF_MAX_FLOAT")
namespace ns_Scaleform_Render_Text_DocView_Format {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_DocView.cpp, DocView::Format
// src: PC_PDB_2019 0x1422861a0

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64          SPInt;
typedef unsigned int     UInt32;
typedef int              SInt32;
typedef unsigned short   UInt16;
typedef short            SInt16;
typedef unsigned char    UInt8;
typedef signed char      SInt8;
typedef unsigned char    UByte;

#define SF_MAX_FLOAT 3.402823466e+38f

namespace Alg {
template <typename T> inline const T Min(const T a, const T b) { return (a < b) ? a : b; }
template <typename T> inline const T Max(const T a, const T b) { return (b < a) ? a : b; }
template <typename T> inline int IRound(const T a) { return (a > 0.0) ? (int)(a + 0.5) : (int)(a - 0.5); }
}

class MemoryHeap
{
public:
    virtual ~MemoryHeap() {}
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void Pad4() = 0;
    virtual void Pad5() = 0;
    virtual void Pad6() = 0;
    virtual void Pad7() = 0;
    virtual void Pad8() = 0;
    virtual void Pad9() = 0;
    virtual void* Alloc(UPInt size, UPInt info) = 0;
    virtual void Pad11() = 0;
    virtual void Free(void* ptr) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

class Log;

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl() {}
    void Release();
    int RefCount;
};

template<class C>
class Ptr
{
protected:
    C* pObject;
public:
    Ptr() : pObject(0) {}
    ~Ptr() { if (pObject) pObject->Release(); }
    operator C*() const { return pObject; }
    C* operator->() const { return pObject; }
    C* GetPtr() const { return pObject; }
};

struct AllocatorDH
{
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template<class C, class U>
struct HashNode
{
    C First;
    U Second;
};

template<class C>
class HashsetNodeEntry
{
public:
    SPInt NextInChain;
    C     Value;
    bool  IsEmpty() const { return NextInChain == -2; }
    void  Clear()
    {
        Value.~C();
        NextInChain = -2;
    }
    void  Free() { Clear(); }
};

template<class C, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };
    TableType* pTable;

    ~HashSetBase()
    {
        if (pTable)
        {
            for (UPInt i = 0, n = pTable->SizeMask; i <= n; i++)
            {
                Entry* e = &E(i);
                if (!e->IsEmpty())
                    e->Free();
            }
            Allocator::Free(pTable);
            pTable = 0;
        }
    }
    Entry& E(UPInt index) { return *(((Entry*)(pTable + 1)) + index); }
};

template<class C, class U>
class HashIdentityDH
{
public:
    HashSetBase<HashNode<C, U>, AllocatorDH, HashsetNodeEntry<HashNode<C, U> > > mHash;
};

template<class T>
class ArrayLH
{
public:
    struct DataType
    {
        T*    Data;
        UPInt Size;
        UPInt Capacity;
    } Data;
    UPInt GetSize() const { return Data.Size; }
    T& operator[](UPInt index) { return Data.Data[index]; }
    const T& operator[](UPInt index) const { return Data.Data[index]; }

    class Iterator
    {
        ArrayLH<T>* pArray;
        SPInt       CurIndex;
    public:
        Iterator(ArrayLH<T>* parr, SPInt idx = 0) : pArray(parr), CurIndex(idx) {}
        Iterator& operator++()
        {
            if (pArray)
            {
                if (CurIndex < (SPInt)pArray->GetSize())
                    ++CurIndex;
            }
            return *this;
        }
        T& operator*() const { return (*pArray)[CurIndex]; }
        bool IsFinished() const { return !pArray || CurIndex < 0 || CurIndex >= (int)pArray->GetSize(); }
    };
    Iterator Begin() { return Iterator(this); }
};

namespace Render {

namespace Text {
template <typename T> inline T PixelsToFixp(T x) { return T((x) * T(20.)); }
}
#define GFX_TEXT_GUTTER         Render::Text::PixelsToFixp(2.f)
#define GFX_MIN_LINE_HEIGHT_FOR_AUTOSIZE PixelsToFixp(6)
#define GFX_EDIT_HSCROLL_DELTA PixelsToFixp(60)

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

template <class T>
class Rect : public RectData<T>
{
public:
    using RectData<T>::x1;
    using RectData<T>::y1;
    using RectData<T>::x2;
    using RectData<T>::y2;

    inline Rect(const Rect<T>& rc) { SetRect(rc); }
    inline void SetRect(T l, T t, T r, T b) { x1 = l; y1 = t; x2 = r; y2 = b; }
    inline void SetRect(const Rect<T>& rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
    inline T Width() const  { return x2 - x1; }
    inline T Height() const { return y2 - y1; }
    inline void SetWidth(T width)   { x2 = (x1 + width); }
    inline void SetHeight(T height) { y2 = (y1 + height); }
    inline Rect<T>& Contract(T l, T t, T r, T b) { x1 += l; x2 -= r; y1 += t; y2 -= b; return *this; }
    inline Rect<T>& Contract(T val) { return Contract(val, val, val, val); }
    inline const Rect<T>& operator = (const Rect<T>& r) { SetRect(r); return *this; }
    inline bool operator != (const Rect<T>& r) const { return ((x1 != r.x1) || (x2 != r.x2) || (y1 != r.y1) || (y2 != r.y2)); }
};

typedef Rect<float> RectF;

class Font
{
public:
    enum FontFlags { FF_PixelAligned = 0x8000 };
    virtual ~Font() {}
    bool IsPixelAligned() const { return (Flags & FF_PixelAligned) != 0; }
    void*    Pad08;
    void*    Pad10;
    UInt32   Pad18;
    unsigned Flags;
};

namespace Text {

class TextFormat;
class CompositionStringBase;

class FontHandle : public RefCountVImpl
{
public:
    void*    Pad10;
    void*    Pad18;
    void*    Pad20;
    void*    Pad28;
    Font*    pFont;
    Font* GetFont() const { return pFont; }
};

class Paragraph
{
public:
    void*   pVtbl;
    void*   Pad08;
    void*   Pad10;
    void*   Pad18;
    void*   Pad20;
    void*   Pad28;
    void*   Pad30;
    UPInt   StartIndex;
    UInt32  UniqueId;
    UInt16  ModCounter;
    UPInt GetStartIndex() const { return StartIndex; }
    UPInt GetLength() const;
    UInt32 GetId() const        { return UniqueId; }
    UInt16 GetModCounter() const{ return ModCounter; }
};

class ParagraphPtrWrapper
{
    mutable Paragraph* pPara;
public:
    operator Paragraph*() const { return pPara; }
};

class StyledText
{
public:
    virtual ~StyledText() {}
    int RefCount;
    void* pTextAllocator;
    typedef ArrayLH<ParagraphPtrWrapper> ParagraphArrayType;
    typedef ParagraphArrayType::Iterator ParagraphsIterator;
    ParagraphArrayType Paragraphs;
    ParagraphsIterator GetParagraphIterator() { return Paragraphs.Begin(); }
};

class Highlighter
{
public:
    void UpdateGlyphIndices(const CompositionStringBase* pcs);
};

class EditorKitBase
{
public:
    virtual ~EditorKitBase() {}
    virtual void AddDrawCursorInfo(void* bld) = 0;
    virtual bool IsReadOnly() const = 0;
    virtual bool HasCompositionString() const = 0;
    virtual UPInt TextPos2GlyphOffset(UPInt textPos) = 0;
    virtual UPInt TextPos2GlyphPos(UPInt textPos) = 0;
    virtual UPInt GlyphPos2TextPos(UPInt glyphPos) = 0;
    virtual CompositionStringBase* GetCompositionString() = 0;
    int RefCount;
};

struct LineBufferGeometry
{
    unsigned    FirstVisibleLinePos;
    RectF       VisibleRect;
    unsigned    HScrollOffset;
    enum
    {
        Flag_InvalidCache       = 0x01,
        Flag_BatchHasUnderline  = 0x02,
        Flag_StaticText         = 0x04,
        Flag_Readability        = 0x08,
        Flag_CheckPreciseScale  = 0x10,
        Flag_NoClipping         = 0x20
    };
    UInt8    Flags;

    void InvalidateCache()          { Flags |= Flag_InvalidCache; }
    bool IsStaticText() const       { return (Flags & Flag_StaticText) != 0; }
    void SetNoClipping()            { Flags |= Flag_NoClipping; }
    void ClearNoClipping()          { Flags &= ~Flag_NoClipping; }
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
        void     SetTextPos(unsigned tp)    { TextPos = tp; }
        unsigned GetNumGlyphs() const       { return GlyphsCount; }
        unsigned GetTextLength() const { return TextLength; }
        int   GetLeading() const       { return int(Leading); }
        int  GetWidth() const  { return int(Width);  }
        int  GetHeight() const { return int(Height); }
        int  GetOffsetX() const { return OffsetX; }
        int  GetOffsetY() const { return OffsetY; }
        void SetOffsetX(int x)  { OffsetX = x; }
        void SetOffsetY(int y)  { OffsetY = y; }
        unsigned GetParagraphId() const        { return ParagraphId; }
        UInt16   GetParagraphModId() const     { return ParagraphModId; }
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
        void SetTextPos(unsigned tp)
        {
            TextPosAndLength =
                (TextPosAndLength & (~(Mask_TextPos << Shift_TextPos))) |
                ((tp & Mask_TextPos) << Shift_TextPos);
        }
        unsigned GetNumGlyphs() const { return GlyphsCount; }
        unsigned GetTextLength() const { return (TextPosAndLength >> Shift_TextLength) & Mask_TextLength; }
        int   GetLeading() const       { return int(Leading); }
        int  GetWidth() const  { return int(Width);  }
        int  GetHeight() const { return int(Height); }
        int  GetOffsetX() const { return OffsetX; }
        int  GetOffsetY() const { return OffsetY; }
        void SetOffsetX(int x) { OffsetX = x; }
        void SetOffsetY(int y) { OffsetY = y; }
        unsigned GetParagraphId() const         { return ParagraphId; }
        UInt16   GetParagraphModId() const      { return ParagraphModId; }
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
        enum Alignment
        {
            Align_Left   = 0,
            Align_Right  = 1,
            Align_Center = 2
        };
        inline bool IsData8() const  { return (MemSize & Flags_Data8) != 0; }
        Alignment GetAlignment() const { return (Alignment)((MemSize >> Shift_Alignment) & Mask_Alignment);}
        unsigned GetTextPos() const      { return (IsData8()) ? Data8.GetTextPos() : Data32.GetTextPos(); }
        void     SetTextPos(unsigned tp) { (IsData8()) ? Data8.SetTextPos(tp) : Data32.SetTextPos(tp); }
        unsigned GetNumGlyphs() const      { return (IsData8()) ? Data8.GetNumGlyphs() : Data32.GetNumGlyphs(); }
        unsigned GetTextLength() const   { return (IsData8()) ? Data8.GetTextLength() : Data32.GetTextLength(); }
        int   GetLeading() const       { return (IsData8()) ? Data8.GetLeading() : Data32.GetLeading(); }
        int  GetWidth() const  { return (IsData8()) ? Data8.GetWidth() : Data32.GetWidth(); }
        int  GetHeight() const { return (IsData8()) ? Data8.GetHeight() : Data32.GetHeight(); }
        int  GetOffsetX() const { return (IsData8()) ? Data8.GetOffsetX() : Data32.GetOffsetX(); }
        int  GetOffsetY() const { return (IsData8()) ? Data8.GetOffsetY() : Data32.GetOffsetY(); }
        void SetOffsetX(int x) { (IsData8()) ? Data8.SetOffsetX(x) : Data32.SetOffsetX(x); }
        void SetOffsetY(int y) { (IsData8()) ? Data8.SetOffsetY(y) : Data32.SetOffsetY(y); }
        unsigned GetParagraphId() const       { return (IsData8()) ? Data8.GetParagraphId() : Data32.GetParagraphId(); }
        UInt16   GetParagraphModId() const    { return (IsData8()) ? Data8.GetParagraphModId() : Data32.GetParagraphModId(); }
    };

    class Iterator
    {
        friend class LineBuffer;

        LineBuffer*         pLineBuffer;
        const Highlighter*  pHighlight;
        unsigned            CurrentPos;
        float               YOffset;
        bool                StaticText;

        Iterator(LineBuffer& lb):
            pLineBuffer(&lb), pHighlight(0), CurrentPos(0), YOffset(0), StaticText(lb.IsStaticText()) {}
        Iterator(LineBuffer& lb, unsigned pos, float yoffset = 0):
            pLineBuffer(&lb), pHighlight(0), CurrentPos(pos), YOffset(yoffset), StaticText(lb.IsStaticText()) {}
    public:
        Iterator(const Iterator& it):
            pLineBuffer(it.pLineBuffer), pHighlight(it.pHighlight), CurrentPos(it.CurrentPos), YOffset(it.YOffset),
            StaticText(it.StaticText) {}

        bool IsFinished() const
        {
            return !pLineBuffer || CurrentPos >= pLineBuffer->Lines.GetSize() || (int)CurrentPos < 0;
        }
        Iterator& operator++()
        {
            if (CurrentPos < pLineBuffer->Lines.GetSize())
                ++CurrentPos;
            return *this;
        }
        Iterator& operator--()
        {
            if ((int)CurrentPos >= 0)
                --CurrentPos;
            return *this;
        }
        Line& operator*() const
        {
            return (*pLineBuffer)[CurrentPos];
        }
        void Remove(unsigned num = 1)
        {
            if(!IsFinished())
            {
                pLineBuffer->RemoveLines(CurrentPos, num);
            }
        }
        Iterator operator+(unsigned delta) const
        {
            return Iterator(*pLineBuffer, CurrentPos + delta, YOffset);
        }
        unsigned GetIndex() const { return ((int)CurrentPos >= 0) ? unsigned(CurrentPos) : ~0u; }
    };

    Line& operator[](unsigned pos)
    {
        return *Lines[pos];
    }
    unsigned GetSize() const { return (unsigned)Lines.GetSize(); }

    Iterator Begin()                        { return Iterator(*this); }

    void     SetVisibleRect(const RectF& bnd) { Geom.VisibleRect = bnd; }
    void     RemoveLines(unsigned lineIdx, unsigned num);
    void        SetFirstVisibleLine(unsigned line);
    unsigned    GetFirstVisibleLineIndex() const { return Geom.FirstVisibleLinePos; }
    void        SetHScrollOffset(unsigned offset);
    unsigned    GetHScrollOffset() const { return Geom.HScrollOffset; }
    void InvalidateCache()          { Geom.InvalidateCache(); }
    bool IsStaticText() const       { return Geom.IsStaticText(); }
    void Scale(float scaleFactor);
    int  GetMinLineHeight() const;
    FontHandle* FindFirstFontInfo() const;
    void CheckIntegrity() const {}

    ArrayLH<Line*>          Lines;
    LineBufferGeometry      Geom;

    class TextLineAllocator
    {
    public:
        void FreeLine(Line* ptr);
    } LineAllocator;

    unsigned                LastHScrollOffset;
};

template <class T>
struct CachedPrimValue
{
    T       Value;
    UInt16  FormatCounter;
};

class DocView;

class GFxLineCursor
{
public:
    void*       pPrevGrec;
    void*       pLastFont;
    unsigned    LastCharCode;
    unsigned    LastGlyphIndex;
    float       LastAdvance;
    int         LastGlyphWidth;
    int         FirstGlyphWidth;
    UInt32      LastColor;
    void*       pComposStr;
    UPInt       ComposStrPosition;
    UPInt       ComposStrLength;
    UPInt       ComposStrCurPos;
    DocView*    pDocView;
    const Paragraph* pParagraph;
    int         LineWidth;
    int         LineWidthWithoutTrailingSpaces;
    unsigned    LineLength;
    float       MaxFontAscent;
    float       MaxFontDescent;
    float       MaxFontLeading;
    UPInt       CharIterData[13];
    UPInt       CharInfoHolderData[3];
    int         Indent;
    int         LeftMargin;
    int         RightMargin;
    UPInt       GlyphInsData[3];
    unsigned    NumOfSpaces;
    unsigned    NumOfTrailingSpaces;
    float       FontScaleFactor;
    UPInt       RLCharIterData[5];
    bool        RightToLeft;
    bool        LastKerning;
    bool        LineHasNewLine;
    UPInt       NumChars;

    ~GFxLineCursor();
};

class DocView
{
public:
    class DocumentText : public StyledText {};
    class DocumentListener
    {
    protected:
        enum
        {
            Mask_OnLineFormat       = 0x01,
            Mask_OnScroll           = 0x02,
            Mask_OnMaxScrollChanged = 0x04,
            Mask_OnViewChanged      = 0x08,
            Mask_BidirectionalText  = 0x10
        };
        int             RefCount;
        int             RefCountPad;
        UInt8           HandlersMask;
    public:
        bool DoesHandleOnMaxScrollChanged() const { return (HandlersMask & Mask_OnMaxScrollChanged) != 0; }
        bool DoesHandleOnViewChanged() const { return (HandlersMask & Mask_OnViewChanged) != 0; }

        virtual ~DocumentListener() {}
        virtual bool    View_OnLineFormat(DocView&, void*) { return false; }
        virtual bool    View_PrepareBidiText(DocView&, const wchar_t*, UPInt, wchar_t*, unsigned*, bool*) { return false; }
        virtual void    View_OnHScroll(DocView& , unsigned) { }
        virtual void    View_OnVScroll(DocView& , unsigned) { }
        virtual void    View_OnMaxScrollChanged(DocView&) {  }
        virtual void    View_OnChanged(DocView&)                  {}
    };
    struct HighlightDescLoc
    {
        Highlighter         HighlightManager;
    };
    class ImageSubstitutor;
    typedef HashIdentityDH<const TextFormat*, Ptr<FontHandle> > FontCache;
    struct FindFontInfo
    {
        FontCache*          pFontCache;
        const TextFormat*   pCurrentFormat;
        const TextFormat*   pPrevFormat;
        void*               pReserved;
        Ptr<FontHandle>     pCurrentFont;
    };

    enum ViewAlignment
    {
        Align_Left   = 0,
        Align_Right  = 1,
        Align_Center = 2
    };
    enum ViewVAlignment
    {
        VAlign_None   = 0,
        VAlign_Top    = 1,
        VAlign_Bottom = 2,
        VAlign_Center = 3
    };
    enum ViewTextAutoSize
    {
        TAS_None   = 0,
        TAS_Shrink = 1,
        TAS_Fit    = 2
    };
    enum
    {
        Align_Mask   = 0x3,
        Align_Shift  = 0,
        VAlign_Mask   = 0x3,
        VAlign_Shift  = 2,
        TAS_Mask  = 0x3,
        TAS_Shift = 4
    };
    enum UseType { UseInternally, UseExternally };
    enum
    {
        Flags_AutoSizeX     = 0x1,
        Flags_AutoSizeY     = 0x2,
        Flags_Multiline     = 0x4,
        Flags_WordWrap      = 0x8
    };
    enum
    {
        RTFlags_ReformatReq         = 0x1,
        RTFlags_CompleteReformatReq = 0x2,
        RTFlags_BitmapFontUsed      = 0x20
    };

    void*                       pVtbl;
    int                         RefCount;
    Ptr<DocumentText>           pDocument;
    Ptr<FontHandle>             pFontManager;
    Ptr<DocumentListener>       pDocumentListener;
    HighlightDescLoc*           pHighlight;
    ImageSubstitutor*           pImageSubstitutor;
    UPInt                       BeginSelection;
    UPInt                       EndSelection;
    LineBuffer                  mLineBuffer;
    RectF                       ViewRect;
    UInt32                      TextWidth;
    UInt32                      TextHeight;
    UInt32                      MaxLength;
    CachedPrimValue<unsigned>   MaxVScroll;
    Ptr<EditorKitBase>          pEditorKit;
    void*                       Filter[10];
    Ptr<Log>                    pLog;
    UInt32                      BorderColor;
    UInt32                      BackgroundColor;
    UInt16                      FormatCounter;
    UInt16                      FontScaleFactor;
    float                       Outline;
    UInt8                       Flags;
    UInt8                       AlignProps;
    UInt8                       FlagsEx;
    UInt8                       RTFlags;

    void Format();

    StyledText* GetStyledText() const { return pDocument; }
    void ClearReformatReq()   { RTFlags &= (~(RTFlags_ReformatReq | RTFlags_CompleteReformatReq)); }
    bool IsCompleteReformatReq() const{ return (RTFlags & RTFlags_CompleteReformatReq) != 0; }
    bool IsReformatReq() const{ return (RTFlags & (RTFlags_ReformatReq | RTFlags_CompleteReformatReq)) != 0; }
    void SetCompleteReformatReq()   { RTFlags |= RTFlags_CompleteReformatReq; }
    void SetBitmapFontFlag()     { RTFlags |= RTFlags_BitmapFontUsed; }
    void ClearBitmapFontFlag()   { RTFlags &= (~RTFlags_BitmapFontUsed); }
    bool IsAutoSizeX() const{ return (Flags & Flags_AutoSizeX) != 0; }
    bool IsAutoSizeY() const{ return (Flags & Flags_AutoSizeY) != 0; }
    bool IsMultiline() const{ return (Flags & Flags_Multiline) != 0; }
    bool IsWordWrap() const { return (Flags & Flags_WordWrap) != 0; }
    ViewAlignment GetAlignment() const { return ViewAlignment((AlignProps >> Align_Shift) & Align_Mask); }
    ViewVAlignment GetVAlignment() const { return ViewVAlignment((AlignProps >> VAlign_Shift) & VAlign_Mask); }
    ViewTextAutoSize GetTextAutoSize() const { return ViewTextAutoSize((AlignProps >> TAS_Shift) & TAS_Mask); }
    const RectF& GetTextRect() const { return mLineBuffer.Geom.VisibleRect; }
    EditorKitBase* GetEditorKit()             { return pEditorKit; }
    const EditorKitBase* GetEditorKit() const { return pEditorKit; }
    bool HasEditorKit() const                 { return (pEditorKit.GetPtr() != 0); }
    DocumentListener* GetDocumentListener() const { return pDocumentListener; }
    bool IsReadOnly() const
    {
        return !HasEditorKit() || GetEditorKit()->IsReadOnly();
    }
    UPInt TextPos2GlyphOffset(UPInt textPos)
    {
        if (pEditorKit)
            return pEditorKit->TextPos2GlyphOffset(textPos);
        return textPos;
    }
    unsigned GetMaxHScrollValue() const;
    unsigned GetMaxVScrollValue() const { return MaxVScroll.Value; }
    unsigned GetHScrollOffsetValue() const { return mLineBuffer.GetHScrollOffset(); }
    unsigned GetVScrollOffsetValue() const { return mLineBuffer.GetFirstVisibleLineIndex(); }
    unsigned GetMaxHScroll();

    unsigned GetMaxVScroll();
    unsigned GetBottomVScroll();
    bool SetHScrollOffset(unsigned hscroll);
    bool SetVScrollOffset(unsigned vscroll);
    void SetViewRect(const RectF& rect, UseType ut)
    {
        if (rect != ViewRect)
        {
            ViewRect = rect;
            RectF textRect = ViewRect;
            textRect.Contract(GFX_TEXT_GUTTER);
            mLineBuffer.SetVisibleRect(textRect);
            if (ut == UseExternally)
            {
                SetCompleteReformatReq();
            }
        }
    }
};

class ParagraphFormatter
{
    DocView*                        pDocView;
    const Paragraph*                pParagraph;
    const void*                     pParaFormat;
    LineBuffer::Line*               pTempLine;
    GFxLineCursor                   LineCursor;
    DocView::FontCache              FontCache;
    DocView::FindFontInfo           FindFontInfo;
    GFxLineCursor                   StartPoint, HalfPoint, WordWrapPoint;
    float                           TextRectWidth;

    unsigned                        TabStopsNum, TabStopsIndex;
    unsigned                        DeltaText;
    int                             Pass;
    bool                            HyphenationRequested;
    unsigned                        RequestedWordWrapPos;
    bool                            HasLineFormatHandler;

    wchar_t                         TextBufForCustomFormat[256];
    wchar_t*                        pTextBufForCustomFormat;
    UPInt                           TextBufLen;

    unsigned                        NewLen;
    unsigned                        NewSize;
    wchar_t*                        NewParaText;
    unsigned*                       IndexMap;
    bool*                           MirroredBits;

    Font*                           pFont;
    Ptr<FontHandle>                 pFontHandle;
    float                           Scale;
    int                             GlyphIndex;
    float                           GlyphAdvance;
    int                             LastAdvance;
    int                             GlyphWidth;
    int                             AdjLineWidth;
    int                             NewLineWidth;
    float                           FontSize;
    bool                            isSpace;
    bool                            isNbsp;
public:
    LineBuffer::Iterator*           pLinesIter;
    UByte                           TempLineBuff[1024];
    LineBuffer::Line*               pDynLine;
    int                             NextOffsetY;

    int                             ParaYOffset;
    Log*                            pLog;

    int                             ParaWidth;
    int                             ParaHeight;
    unsigned                        ParaLines;
    bool                            NeedRecenterLines;
    bool                            ForceVerticalCenterAutoSize;

    ParagraphFormatter(DocView*, Log* plog);
    ~ParagraphFormatter()
    {
        if (pDynLine)
            pDocView->mLineBuffer.LineAllocator.FreeLine(pDynLine);
        AllocatorDH::Free(NewParaText);
        AllocatorDH::Free(IndexMap);
        AllocatorDH::Free(MirroredBits);
    }
    void Format(const Paragraph& paragraph);
};

void DocView::Format()
{
    RectF _textRect = ViewRect;
    _textRect.Contract(GFX_TEXT_GUTTER);
    mLineBuffer.SetVisibleRect(_textRect);

    StyledText* pstyledText = GetStyledText();
    if (!pstyledText)
        return;

    unsigned oldMaxHScroll = GetMaxHScrollValue();
    unsigned oldMaxVScroll = GetMaxVScrollValue();

    if (GetTextAutoSize() != TAS_None)
        SetCompleteReformatReq();

    StyledText::ParagraphsIterator paraIter = pstyledText->GetParagraphIterator();
    LineBuffer::Iterator linesIt = mLineBuffer.Begin();

    ParagraphFormatter formatter(this, pLog);
    int textWidth = 0, textHeight = 0;

    while(!paraIter.IsFinished())
    {
        const Paragraph* ppara = *paraIter;
        if (!linesIt.IsFinished())
        {
            LineBuffer::Line& curLine = *linesIt;

            if (!IsCompleteReformatReq() &&
                ppara->GetId() == curLine.GetParagraphId() &&
                ppara->GetModCounter() == curLine.GetParagraphModId())
            {
                UPInt pos = TextPos2GlyphOffset(ppara->GetStartIndex());
                for(; !linesIt.IsFinished(); ++linesIt)
                {
                    LineBuffer::Line& curLine = *linesIt;
                    if (ppara->GetId() != curLine.GetParagraphId())
                        break;
                    curLine.SetTextPos((unsigned)pos);
                    int oldX = (int)curLine.GetOffsetX();
                    int oldY = (int)curLine.GetOffsetY();

                    pos += curLine.GetTextLength();
                    curLine.SetOffsetY(formatter.NextOffsetY);

                    textWidth  =  Alg::Max(textWidth, curLine.GetWidth());
                    if (ppara->GetLength() != 0 || (HasEditorKit() && !GetEditorKit()->IsReadOnly()))
                        textHeight =  int(formatter.NextOffsetY + curLine.GetHeight());

                    formatter.NextOffsetY += curLine.GetHeight() + curLine.GetLeading();

                    if (IsAutoSizeX())
                    {
                        switch(curLine.GetAlignment())
                        {
                        case LineBuffer::Line::Align_Right:
                            curLine.SetOffsetX(Alg::Max(0, Alg::IRound(GetTextRect().Width()) - curLine.GetWidth()));
                            formatter.NeedRecenterLines = true;
                            break;
                        case LineBuffer::Line::Align_Center:
                            curLine.SetOffsetX(Alg::Max(0, Alg::IRound(GetTextRect().Width() / 2) - curLine.GetWidth() / 2));
                            formatter.NeedRecenterLines = true;
                            break;

                        default: break;
                        }
                    }
                    if (oldX != (int)curLine.GetOffsetX() || oldY != (int)curLine.GetOffsetY())
                        mLineBuffer.InvalidateCache();
                }
                ++paraIter;
                continue;
            }
            else
            {
                bool paraWasRemoved = (curLine.GetTextPos() == ~0u);
                if (paraWasRemoved)
                {
                    unsigned l = 0;
                    UInt32 paraId = curLine.GetParagraphId();
                    for(LineBuffer::Iterator it = linesIt; !it.IsFinished(); ++l, ++it)
                    {
                        LineBuffer::Line& curLine = *it;
                        if (curLine.GetParagraphId() != paraId)
                            break;
                    }
                    if (l > 0)
                    {
                        linesIt.Remove(l);
                        mLineBuffer.InvalidateCache();
                    }
                    continue;
                }
                else if ((ppara->GetId() == curLine.GetParagraphId() && ppara->GetModCounter() != curLine.GetParagraphModId()))
                {
                    unsigned l = 0;
                    for(LineBuffer::Iterator it = linesIt; !it.IsFinished(); ++l, ++it)
                    {
                        LineBuffer::Line& curLine = *it;
                        if (curLine.GetParagraphId() != ppara->GetId())
                            break;
                    }
                    linesIt.Remove(l);
                    mLineBuffer.InvalidateCache();
                }
            }
        }

        formatter.pLinesIter     = &linesIt;
        formatter.ParaYOffset    = formatter.NextOffsetY;
        formatter.Format(*ppara);
        mLineBuffer.InvalidateCache();

        textWidth  =  Alg::Max(textWidth, formatter.ParaWidth);

        if (ppara->GetLength() != 0 || (HasEditorKit() && !GetEditorKit()->IsReadOnly()))
            textHeight = int(formatter.ParaYOffset + formatter.ParaHeight);

        ++paraIter;
    }
    if (!linesIt.IsFinished())
    {
        linesIt.Remove(mLineBuffer.GetSize() - linesIt.GetIndex());
        mLineBuffer.InvalidateCache();
    }

    TextWidth = (UInt32)textWidth;
    TextHeight = (UInt32)textHeight;

    ++FormatCounter;

    ClearReformatReq();

    bool valignApplied = false;
    ViewVAlignment valign = GetVAlignment();
    if (IsAutoSizeX() || IsAutoSizeY() || formatter.ForceVerticalCenterAutoSize)
    {
        RectF newViewRect = ViewRect;
        if (IsAutoSizeX())
        {
            float newW = TextWidth + GFX_TEXT_GUTTER*2;

            switch(GetAlignment())
            {
            case Align_Center:
                newViewRect.x1 += newViewRect.Width()/2 - newW/2;
                break;
            case Align_Right:
                newViewRect.x1 = newViewRect.x2 - newW;
                break;

            default: break;
            }
            newViewRect.SetWidth(newW);
        }

        if (IsAutoSizeY() || formatter.ForceVerticalCenterAutoSize)
        {
            float newH = TextHeight + GFX_TEXT_GUTTER*2;
            if ((valign == VAlign_None && formatter.ForceVerticalCenterAutoSize) || valign == VAlign_Center)
            {
                newViewRect.y1 += newViewRect.Height()/2 - newH/2;
            }
            else if (valign == VAlign_Bottom)
            {
                newViewRect.y1 = newViewRect.y2 - newH;
            }
            newViewRect.SetHeight(newH);
            valignApplied = true;
        }

        if (newViewRect != ViewRect)
        {
            SetViewRect(newViewRect, UseInternally);
        }
    }

    ViewTextAutoSize tas;
    if ((tas = GetTextAutoSize()) != TAS_None)
    {
        RectF maxTextRect = ViewRect;
        maxTextRect.Contract(GFX_TEXT_GUTTER);

        if (!IsMultiline() && valign == VAlign_None)
        {
            valign = VAlign_Center;
        }
        float scale = 1.f;
        float hscale = 1.f, vscale = 1.f;
        if (tas == TAS_Shrink)
        {
            if (textWidth > maxTextRect.Width())
            {
                hscale = maxTextRect.Width()/textWidth;
            }
            if (textHeight > maxTextRect.Height())
            {
                vscale = maxTextRect.Height()/textHeight;
            }
            scale = Alg::Min(vscale, hscale);
        }
        else if (tas == TAS_Fit)
        {
            hscale = vscale = SF_MAX_FLOAT;
            if (textWidth >= 20)
                hscale = maxTextRect.Width()/textWidth;
            if (textHeight >= 20)
                vscale = maxTextRect.Height()/textHeight;
            scale = Alg::Min(vscale, hscale);
            if (scale == SF_MAX_FLOAT)
                scale = 1.0f;
        }
        if (scale != 1.f)
        {
            int minLineH = mLineBuffer.GetMinLineHeight();
            if (minLineH > 0)
            {
                float fmlh = float(minLineH);
                if (fmlh*scale < GFX_MIN_LINE_HEIGHT_FOR_AUTOSIZE)
                    scale = GFX_MIN_LINE_HEIGHT_FOR_AUTOSIZE/fmlh;
            }
            TextWidth  = (UInt32)(textWidth  * scale);
            TextHeight = (UInt32)(textHeight * scale);
            mLineBuffer.Scale(scale);
        }
    }

    bool needOnScroller = false;
    unsigned maxVScroll = GetMaxVScroll();
    if(GetVScrollOffsetValue() > maxVScroll)
    {
        SetVScrollOffset(maxVScroll);
    }
    else if (maxVScroll != oldMaxVScroll)
    {
        needOnScroller = true;
    }

    if (!valignApplied && valign != VAlign_None && !IsAutoSizeY())
    {
        RectF maxTextRect = ViewRect;
        maxTextRect.Contract(GFX_TEXT_GUTTER);

        RectF newTextRect = GetTextRect();
        float textHeight = float(TextHeight);
        if (textHeight < maxTextRect.Height())
        {
            switch(valign)
            {
            case VAlign_Top:
                newTextRect = maxTextRect;
                break;
            case VAlign_Center:
                newTextRect.y1 = maxTextRect.y1 + (maxTextRect.Height()/2 - textHeight/2);
                break;
            case VAlign_Bottom:
                newTextRect.y1 = maxTextRect.y2 - textHeight;
                break;
            default: break;
            }
            mLineBuffer.SetVisibleRect(newTextRect);
        }
        else
        {
            newTextRect = maxTextRect;
            if (valign == VAlign_Center || valign == VAlign_Bottom)
            {
                float visTextHeight = 0;
                LineBuffer::Iterator linesIt = mLineBuffer.Begin() + GetBottomVScroll();
                for(int i = 0; !linesIt.IsFinished(); --linesIt, ++i)
                {
                    LineBuffer::Line& curLine = *linesIt;
                    int lh = curLine.GetHeight();
                    if (i != 0)
                        lh += curLine.GetLeading();
                    if (visTextHeight + float(lh) <= maxTextRect.Height())
                        visTextHeight += lh;
                    else
                        break;
                }
                if (valign == VAlign_Bottom)
                    newTextRect.y1 = maxTextRect.y2 - visTextHeight;
                else
                    newTextRect.y1 = maxTextRect.y1 + (maxTextRect.Height()/2 - visTextHeight/2);
            }
            mLineBuffer.SetVisibleRect(newTextRect);
        }
    }
    if (formatter.NeedRecenterLines)
    {
        LineBuffer::Iterator linesIt = mLineBuffer.Begin();
        for(; !linesIt.IsFinished(); ++linesIt)
        {
            LineBuffer::Line& curLine = *linesIt;
            switch(curLine.GetAlignment())
            {
            case LineBuffer::Line::Align_Right:
                curLine.SetOffsetX(Alg::Max(0, Alg::IRound(GetTextRect().Width()) - curLine.GetWidth()));
                break;
            case LineBuffer::Line::Align_Center:
                curLine.SetOffsetX(Alg::Max(0, Alg::IRound(GetTextRect().Width() / 2) - curLine.GetWidth() / 2));
                break;

            default: break;
            }
        }
    }

    unsigned maxHScroll = GetMaxHScroll();
    if(GetHScrollOffsetValue() > maxHScroll)
    {
        SetHScrollOffset(maxHScroll);
    }
    else if (maxHScroll != oldMaxHScroll)
    {
        needOnScroller = true;
    }
    if (pDocumentListener)
    {
        if (needOnScroller && pDocumentListener->DoesHandleOnMaxScrollChanged())
            pDocumentListener->View_OnMaxScrollChanged(*this);
        if (pDocumentListener->DoesHandleOnViewChanged())
            pDocumentListener->View_OnChanged(*this);
    }

    if (IsReadOnly() &&
        TextWidth <= ViewRect.Width() && TextHeight <= ViewRect.Height() &&
        GetHScrollOffsetValue() == 0)
    {
        mLineBuffer.Geom.SetNoClipping();
    }
    else
        mLineBuffer.Geom.ClearNoClipping();

    mLineBuffer.CheckIntegrity();

    if (pHighlight)
    {
        pHighlight->HighlightManager.UpdateGlyphIndices
            ((HasEditorKit()) ? GetEditorKit()->GetCompositionString() : 0);
    }

    ClearBitmapFontFlag();
    if (mLineBuffer.Lines.GetSize() > 0 && mLineBuffer.Lines[0]->GetNumGlyphs() > 0)
    {
        FontHandle* pfont;
        if ((pfont = mLineBuffer.FindFirstFontInfo()) != 0)
        {
            if (pfont->GetFont()->IsPixelAligned())
            {
                SetBitmapFontFlag();
            }
        }
    }
}

inline bool DocView::SetHScrollOffset(unsigned hscroll)
{
    bool rv = false;
    unsigned maxHScroll = GetMaxHScroll();
    if (hscroll > maxHScroll)
        hscroll = maxHScroll;
    if (mLineBuffer.GetHScrollOffset() != hscroll)
    {
        mLineBuffer.SetHScrollOffset(hscroll);
        if (GetDocumentListener())
        {
            GetDocumentListener()->View_OnHScroll(*this, hscroll);
        }
        rv = true;
    }
    return rv;
}
inline bool DocView::SetVScrollOffset(unsigned vscroll)
{
    bool rv = false;
    unsigned maxVScroll = GetMaxVScroll();
    if (vscroll > maxVScroll)
        vscroll = maxVScroll;
    if (mLineBuffer.GetFirstVisibleLineIndex() != vscroll)
    {
        mLineBuffer.SetFirstVisibleLine(vscroll);
        if (GetDocumentListener())
        {
            GetDocumentListener()->View_OnVScroll(*this, vscroll);
        }
        rv = true;
    }
    return rv;
}

inline unsigned DocView::GetMaxHScrollValue() const
{
    if (IsWordWrap())
        return 0;
    int editorDelta = (!IsReadOnly()) ? GFX_EDIT_HSCROLL_DELTA : 0;
    unsigned v = unsigned(Alg::Max(0.f, ((TextWidth > 0) ? float(TextWidth) : 0) -
        GetTextRect().Width() + editorDelta));
    return v;
}

inline unsigned DocView::GetMaxHScroll()
{
    if (IsReformatReq())
    {
        Format();
        ClearReformatReq();
    }
    return GetMaxHScrollValue();
}

}}} // Scaleform::Render::Text
}   // namespace ns_Scaleform_Render_Text_DocView_Format
#pragma pop_macro("GFX_EDIT_HSCROLL_DELTA")
#pragma pop_macro("GFX_MIN_LINE_HEIGHT_FOR_AUTOSIZE")
#pragma pop_macro("GFX_TEXT_GUTTER")
#pragma pop_macro("SF_MAX_FLOAT")

// @f4 0x1422872d0  Scaleform/render/text/Text_DocView.cpp:1813
namespace ns_Scaleform_Render_Text_ParagraphFormatter_Format {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_DocView.cpp, ParagraphFormatter::Format
// src: PC_PDB_2019 0x1422872d0

extern "C" float floorf(float);

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned short   UInt16;
typedef short            SInt16;
typedef unsigned char    UInt8;
typedef unsigned int     UInt32;

class MemoryHeap
{
public:
    virtual ~MemoryHeap() {}
    virtual void  Slot1() {}
    virtual void  Slot2() {}
    virtual void  Slot3() {}
    virtual void  Slot4() {}
    virtual void  Slot5() {}
    virtual void  Slot6() {}
    virtual void  Slot7() {}
    virtual void  Slot8() {}
    virtual void  Slot9() {}
    virtual void* Alloc(size_t size, void* info);
    virtual void  Slot11() {}
    virtual void  Free(void* p);
};

}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap
extern const unsigned short Scaleform_UnicodeSpaceBits[];   // UnicodeSpaceBits
extern const unsigned short Scaleform_UnicodeNonSpacingMarksBits[];   // UnicodeNonSpacingMarksBits

namespace Scaleform {

inline int UnicodeCharIs(const UInt16* table, wchar_t charCode)
{
    unsigned offset = table[charCode >> 8];
    if (offset == 0) return 0;
    if (offset == 1) return 1;
    return (table[offset + ((charCode >> 4) & 15)] & (1 << (charCode & 15))) != 0;
}
inline int SFiswspace (wchar_t charCode) { return UnicodeCharIs(Scaleform_UnicodeSpaceBits,  charCode); }
inline int SFisNonSpacingMark(wchar_t charCode) { return UnicodeCharIs(Scaleform_UnicodeNonSpacingMarksBits, charCode); }

namespace Alg {
template <typename T> inline const T Max(const T a, const T b) { return (b < a) ? a : b; }
template <typename T> inline int IRound(const T a) { return (a > 0.0) ? (int)(a + 0.5) : (int)(a - 0.5); }
}

class String
{
public:
    struct DataDesc
    {
        size_t Size;
        long   RefCount;
        char   Data[1];
    };
    // union and GetData copied from GFx 4.3.28 Kernel/SF_String.h:120-137
    enum HeapType
    {
        HT_Global   = 0,
        HT_Local    = 1,
        HT_Dynamic  = 2,
        HT_Mask     = 3
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;
    inline DataDesc*   GetData() const
    {
        DataDescUnion u;
        u.pData    = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }
    String();
    String(const String& src);
    ~String()
    {
        DataDesc* d = GetData();
        if (_InterlockedDecrement(&d->RefCount) == 0)
            Scaleform_Memory_pGlobalHeap->Free(d);
    }
    operator const char*() const        { return GetData()->Data; }
    const char* ToCStr() const          { return GetData()->Data; }
    UPInt GetLength() const;
};

class StringBuffer
{
public:
    char*       pData;
    UPInt       Size;
    UPInt       BufferSize;
    UPInt       GrowSize;
    bool        LengthIsSize;
    MemoryHeap* pHeap;
    StringBuffer(MemoryHeap* pheap);
    ~StringBuffer();
    const char* ToCStr() const { return (pData == 0) ? "" : pData; }
};

class Log
{
public:
    void LogError(const char* pfmt, ...);
};

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl() {}
    int RefCount;
    void AddRef();
    void Release();
};

class RefCountNTSImpl
{
public:
    virtual ~RefCountNTSImpl() {}
    mutable int RefCount;
    void AddRef() const { RefCount++; }
    void Release() const;
};

template<class C>
class Ptr {
public:
    C* pObject;
    Ptr() : pObject(0) { }
    Ptr(C* pobj) { if (pobj) pobj->AddRef(); pObject = pobj; }
    Ptr(C& robj) : pObject(&robj) { }
    ~Ptr() { if (pObject) pObject->Release(); }
    Ptr<C>& operator=(C* p)
    {
        if (p) p->AddRef();
        if (pObject) pObject->Release();
        pObject = p;
        return *this;
    }
    Ptr<C>& operator=(const Ptr<C>& src)
    {
        if (src.pObject) src.pObject->AddRef();
        if (pObject) pObject->Release();
        pObject = src.pObject;
        return *this;
    }
    C* operator->() const { return pObject; }
    C* GetPtr() const { return pObject; }
    operator C*() const { return pObject; }
};

namespace Render {

template <class T> class Point
{
public:
    T x;
    T y;
    inline Point()                     { }
    inline Point(T x2, T y2)           { SetPoint(x2,y2); }
    inline Point(const Point<T> &pt)   { SetPoint(pt); }
    inline void SetPoint(T x2, T y2)           { x=x2; y=y2; }
    inline void SetPoint(const Point<T> &pt)   { SetPoint(pt.x, pt.y); }
    inline const Point<T>& operator = (const Point<T> &pt) { SetPoint(pt); return *this; }
};
typedef Point<float> PointF;

template<typename T> class Matrix2x4Data
{
public:
    __declspec(align(16)) T M[2][4];
};

template<typename T> class Matrix2x4 : public Matrix2x4Data<T>
{
public:
    using Matrix2x4Data<T>::M;
    void Transform(Point<T>* result, const Point<T>& p) const
    {
        result->x = M[0][0] * p.x + M[0][1] * p.y + M[0][3];
        result->y = M[1][0] * p.x + M[1][1] * p.y + M[1][3];
    }
    inline Point<T> Transform(const Point<T>& p) const
    {
        Point<T> pt;
        Transform(&pt, p);
        return pt;
    }
};
typedef Matrix2x4<float> Matrix2F;

template<class T> class RectData
{
public:
    T x1, y1, x2, y2;
};
template<> class RectData<float>
{
public:
    __declspec(align(16)) float x1;
    float y1, x2, y2;
};
template<class T> class Rect : public RectData<T>
{
public:
    using RectData<T>::x1;
    using RectData<T>::y1;
    using RectData<T>::x2;
    using RectData<T>::y2;
    inline Rect( )                                         { SetRect(0, 0, 0, 0); }
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
    bool IsEmpty() const { return (x1 >= x2) || (y1 >= y2); }
};
typedef Rect<float> RectF;

class Font
{
public:
    virtual ~Font() {}
    virtual const char* GetName() const = 0;
    virtual int    GetGlyphIndex(UInt16 code) = 0;
    virtual float  GetAdvance(unsigned glyphIndex) const = 0;
    virtual float  GetKerningAdjustment(unsigned lastCode, unsigned thisCode) const = 0;
    virtual float  GetGlyphWidth(unsigned glyphIndex) const = 0;
    virtual float  GetGlyphHeight(unsigned glyphIndex) const = 0;
    virtual RectF& GetGlyphBounds(unsigned glyphIndex, RectF* prect) const = 0;
    virtual void   f08() = 0;
    virtual void   f09() = 0;
    virtual void   f10() = 0;
    virtual void   f11() = 0;
    virtual void   f12() = 0;
    virtual void   f13() = 0;
    virtual void   f14() = 0;
    virtual void   f15() = 0;
    virtual void   f16() = 0;
    virtual void   f17() = 0;
    virtual unsigned GetGlyphShapeCount() const = 0;
    virtual void   f19() = 0;
    virtual String GetCharRanges() const = 0;
};

namespace Text {

template <typename T> inline T PixelsToFixp(T x) { return T(x * 20); }
template <typename T> inline T FixpToPixels(T x) { return T(x / 20); }

class FontHandle : public RefCountVImpl
{
    char  Pad[0x18];
    float FontScaleFactor;
    Font* pFont;
public:
    Font* GetFont() const { return pFont; }
    float GetFontScaleFactor() const { return FontScaleFactor; }
};

struct ImageDesc : public RefCountNTSImpl
{
    char      Pad[0x10];
    float     ScreenWidth;
    float     ScreenHeight;
    char      Pad2[0x8];
    Matrix2F  Matrix;
    float GetScreenWidth() const  { return ScreenWidth; }
    float GetScreenHeight() const { return ScreenHeight; }
};

struct HTMLImageTagDesc : public ImageDesc {};

class TextFormat
{
    char                Pad[0x20];
public:
    String              Url;
private:
    char                Pad28[0x18];
    UInt32              ColorV;
    SInt16              LetterSpacing;
    UInt16              FontSizeV;
    UInt8               FormatFlags;
    UInt16              PresentMask;
public:
    enum
    {
        Format_Bold =       0x1,
        Format_Italic =     0x2,
        Format_Underline =  0x4,
        Format_Kerning =    0x8
    };
    enum
    {
        PresentMask_LetterSpacing = 2,
        PresentMask_Url           = 0x100,
        PresentMask_ImageDesc     = 0x200,
        PresentMask_SingleFontName= 0x1000
    };
    bool IsBold() const { return (FormatFlags & Format_Bold) != 0; }
    bool IsItalic() const { return (FormatFlags & Format_Italic) != 0; }
    bool IsUnderline() const { return (FormatFlags & Format_Underline) != 0; }
    bool IsKerning() const { return (FormatFlags & Format_Kerning) != 0; }
    UInt32 GetColor32() const     { return ColorV; }
    bool IsLetterSpacingSet() const { return (PresentMask & PresentMask_LetterSpacing) != 0; }
    SInt16 GetLetterSpacing() const { return FixpToPixels(LetterSpacing); }
    const String& GetFontList() const;
    bool IsSingleFontNameSet() const { return (PresentMask & PresentMask_SingleFontName) != 0; }
    bool IsImageDescSet() const { return (PresentMask & PresentMask_ImageDesc) != 0; }
    HTMLImageTagDesc* GetImageDesc() const;
    float GetFontSize() const { return FontSizeV * 0.05f; }
    bool IsUrlSet() const { return (PresentMask & PresentMask_Url) != 0 && Url.GetLength() != 0; }
};

class ParagraphFormat
{
    void*     pAllocator;
    unsigned  RefCount;
    unsigned* pTabStops;
    UInt16    BlockIndent;
    SInt16    Indent;
    SInt16    Leading;
    UInt16    LeftMargin;
    UInt16    RightMargin;
    UInt16    PresentMask;
    enum
    {
        PresentMask_Bullet = 0x80,
        Mask_Bullet        = 0x8000
    };
public:
    bool IsBulletSet() const { return (PresentMask & PresentMask_Bullet) != 0; }
    bool IsBullet() const    { return IsBulletSet() && (PresentMask & Mask_Bullet) != 0; }
    unsigned GetBlockIndent() const { return BlockIndent; }
    int      GetIndent() const { return Indent; }
    unsigned GetLeftMargin() const { return LeftMargin; }
    unsigned GetRightMargin() const { return RightMargin; }
    const unsigned* GetTabStops(unsigned* pnum) const;
};

class Paragraph
{
public:
    struct CharacterInfo
    {
        TextFormat*  pFormat;
        UPInt        Index;
        wchar_t      Character;
    };
    class CharactersIterator
    {
    public:
        CharacterInfo   PlaceHolder;
        const void*     pFormatInfo;
        void*           FormatIterator[2];
        const struct TextBuffer { void* pText; UPInt Size; }* pText;
        UPInt           CurTextIndex;
        bool IsFinished() const { return pText == 0 || CurTextIndex >= pText->Size; }
        CharacterInfo& operator*();
        CharacterInfo* operator->() { return &operator*(); }
        const wchar_t* GetRemainingTextPtr(UPInt* plen) const;
    };
    char     Pad[0x38];
    UPInt    StartIndex;
    UPInt GetStartIndex() const { return StartIndex; }
};

class TextAllocator
{
public:
    void FreeText(wchar_t* pstr) { Scaleform_Memory_pGlobalHeap->Free(pstr); }
};

class StyledText
{
public:
    char  Pad[0x40];
    UInt8 RTFlags;
    enum { RTFlags_NewLine0D = 2 };
    TextAllocator* Scaleform_Render_Text_StyledText_GetAllocator() const;
    TextAllocator* GetAllocator() const { return Scaleform_Render_Text_StyledText_GetAllocator(); }
    unsigned char NewLineChar() const { return (RTFlags & RTFlags_NewLine0D) ? '\r' : '\n'; }
};

class FontManagerBase
{
public:
    struct FontSearchPathInfo
    {
        FontSearchPathInfo(int indent = 0) : Indent(indent), Info(Scaleform_Memory_pGlobalHeap) {}
        int             Indent;
        StringBuffer    Info;
    };
    virtual ~FontManagerBase() {}
    virtual FontHandle* CreateFontHandle(const char* pfontName, unsigned matchFontFlags,
        bool allowListOfFonts = true, FontSearchPathInfo* searchInfo = 0) = 0;
    FontHandle* CreateFontHandle(const char* pfontName, bool bold, bool italic, bool device,
        bool allowListOfFonts = true, FontSearchPathInfo* searchInfo = 0)
    {
        unsigned matchFontFlags = ((bold) ? 2 : 0) |
            ((italic) ? 1 : 0) |
            ((device) ? 0x10 : 0);
        return CreateFontHandle(pfontName, matchFontFlags, allowListOfFonts, searchInfo);
    }
};

class DocView;

class DocumentListener
{
public:
    virtual ~DocumentListener() {}
    virtual void l01(); virtual void l02(); virtual void l03(); virtual void l04();
    virtual void l05(); virtual void l06(); virtual void l07(); virtual void l08();
    virtual void l09(); virtual void l10(); virtual void l11(); virtual void l12();
    virtual void l13();
    virtual String GetCharacterPath();
};

class DocView
{
public:
    struct FindFontInfo
    {
        void*               pFontCache;
        const TextFormat*   pCurrentFormat;
        const TextFormat*   pPrevFormat;
        Ptr<FontHandle>     pCurrentFont;
    };
    class ImageSubstitutor
    {
    public:
        ImageDesc* FindImageDesc(const wchar_t* pstr, UPInt maxlen, UPInt* ptextLen);
    };
    enum
    {
        Flags_WordWrap      = 0x8,
        Flags_UseDeviceFont = 0x20
    };
    enum
    {
        RTFlags_HasFontScaleFactor  = 0x4,
        RTFlags_FontErrorDetected   = 0x10,
        RTFlags_HasBidirectionalText= 0x40
    };

    char                Pad0[0x10];
    StyledText*         pDocument;
    FontManagerBase*    pFontManager;
    DocumentListener*   pDocumentListener;
    char                Pad28[8];
    ImageSubstitutor*   pImageSubstitutor;
    char                Pad38[0x142 - 0x38];
    UInt16              FontScaleFactor;
    char                Pad144[4];
    UInt8               Flags;
    char                Pad149[2];
    UInt8               RTFlags;

    void ClearBidirectionalTextRTFlag()   { RTFlags &= (~RTFlags_HasBidirectionalText); }
    bool IsWordWrap() const { return (Flags & Flags_WordWrap) != 0; }
    bool HasFontScaleFactor() const { return (RTFlags & RTFlags_HasFontScaleFactor) != 0; }
    float GetFontScaleFactor() const { return FontScaleFactor * 0.05f; }
    bool DoesUseDeviceFont() const{ return (Flags & Flags_UseDeviceFont) != 0; }
    unsigned char NewLineChar() const { return pDocument->NewLineChar(); }
    FontManagerBase* GetFontManager() const { return pFontManager; }
    DocumentListener* GetDocumentListener() const { return pDocumentListener; }
    TextAllocator* GetAllocator() { return pDocument->GetAllocator(); }
protected:
    FontHandle* FindFont(FindFontInfo* pfontInfo, bool quietMode);
    friend class ParagraphFormatter;
};

class CompositionStringBase : public RefCountVImpl
{
public:
    virtual UPInt GetPosition() const =0;
    virtual UPInt GetLength() const   =0;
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
            Mask_Length     = 0xF,
            Shift_Length    = 12,
            Mask_FontSize   = 0xFFF,
            Shift_FontSize  = 0
        };
        enum
        {
            Flags_NextFormat    = 0x4000,
            Flags_FmtHasFont    = 0x2000,
            Flags_FmtHasColor   = 0x1000,
            Flags_FmtHasImage   = 0x0800,
            Flags_Underline     = 0x0400,
            Flags_InvisibleChar = 0x0200,
            Flags_NewLineChar   = 0x0100,
            Flags_Url           = 0x0080,
            Flags_NegAdvance    = 0x0040,
            Flags_FractionalFontSize = 0x0010,
            Flags_WordWrapSeparator  = 0x0008,
            Flags_ComposStrGlyph = 0x0004,
            Flags_SpaceChar      = 0x0002
        };
        UInt16  Flags;

        void SetNegAdvance()      { Flags |= Flags_NegAdvance; }
        void ClearNegAdvance()    { Flags &= ~Flags_NegAdvance; }
    public:
        void Init() { Index = 0; Advance = 0; LenAndFontSize = 0; Flags = 0; }
        void SetIndex(unsigned index)
        {
            Index = (UInt16)index;
        }
        unsigned GetLength() const   { return (LenAndFontSize >> Shift_Length) & Mask_Length; }
        // The game departs from 4.3.28 here (Text_LineBuffer.h:152 has one statement and an unsigned len):
        // the listing loads the length as a 16-bit value and clears then sets the field in two steps.
        void SetLength(UInt16 len)
        {
            LenAndFontSize &= ~(Mask_Length << Shift_Length);
            LenAndFontSize |= (len & Mask_Length) << Shift_Length;
        }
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
        void SetAdvance(int v)
        {
            if (v >= 0)
            {
                Advance = (UInt16)v;
                ClearNegAdvance();
            }
            else
            {
                Advance = (UInt16)(v < 0 ? -v : v);
                SetNegAdvance();
            }
        }
        void SetNextFormat()    { Flags |= Flags_NextFormat; }
        void SetFmtHasFont()    { Flags |= Flags_FmtHasFont; }
        void SetFmtHasColor()   { Flags |= Flags_FmtHasColor; }
        void SetFmtHasImage()   { Flags |= Flags_FmtHasImage; }
        void SetComposStrGlyph()       { Flags |= Flags_ComposStrGlyph; }
        void SetUnderline()      { Flags |= Flags_Underline; }
        void ClearUnderline()    { Flags &= ~Flags_Underline; }
        void SetInvisibleChar()       { Flags |= Flags_InvisibleChar; }
        void SetNewLineChar()       { Flags |= Flags_NewLineChar; }
        void SetUrl()      { Flags |= Flags_Url; }
        void ClearUrl()    { Flags &= ~Flags_Url; }
        void SetSpaceChar()       { Flags |= Flags_SpaceChar; }
    };

    union FormatDataEntry
    {
        FontHandle*             pFont;
        ImageDesc*              pImage;
        UInt32                  ColorV;
    };

    class Line;

    class GlyphInserter
    {
        GlyphEntry*         pGlyphs;
        FormatDataEntry*    pNextFormatData;
        unsigned            GlyphIndex;
        unsigned            GlyphsCount;
        unsigned            FormatDataIndex;
    public:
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
        void AddColor(UInt32 color)
        {
            pGlyphs[GlyphIndex].SetNextFormat();
            pGlyphs[GlyphIndex].SetFmtHasColor();
            pNextFormatData[FormatDataIndex++].ColorV = color;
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
};

class RightToLeftIterator
{
public:
    const Paragraph*    pParagraph;
    const wchar_t*      ParaText;
    const unsigned*     IndexMap;
    const bool*         MirroredBits;
    unsigned            ParaLen;
    int                 Index;
    unsigned            VIndex;
    Paragraph::CharacterInfo PlaceHolder;
    bool IsFinished() const { return Index < 0; }
    const wchar_t* GetRemainingTextPtr(UPInt * plen) const
    {
        *plen = 0;
        return 0;
    }
};

class WordWrapHelper
{
public:
    enum { WWT_All = 7 };
    static bool IsLineBreakOpportunityAt(unsigned wwMode, wchar_t prevChar, wchar_t curChar);
    static bool IsWhiteSpaceChar(wchar_t c)
    {
        return SFiswspace(c) != 0;
    }
};

class GFxLineCursor
{
public:
    LineBuffer::GlyphEntry*     pPrevGrec;
    Ptr<FontHandle>             pLastFont;
    unsigned                    LastCharCode;
    unsigned                    LastGlyphIndex;
    float                       LastAdvance;
    int                         LastGlyphWidth;
    int                         FirstGlyphWidth;
    UInt32                      LastColor;
    Ptr<CompositionStringBase>  pComposStr;
    UPInt                       ComposStrPosition;
    UPInt                       ComposStrLength;
    UPInt                       ComposStrCurPos;
    DocView*                    pDocView;
    const Paragraph*            pParagraph;
    int                         LineWidth;
    int                         LineWidthWithoutTrailingSpaces;
    unsigned                    LineLength;
    float                       MaxFontAscent;
    float                       MaxFontDescent;
    float                       MaxFontLeading;
    Paragraph::CharactersIterator CharIter;
    Paragraph::CharacterInfo    CharInfoHolder;
    int                         Indent;
    int                         LeftMargin;
    int                         RightMargin;
    LineBuffer::GlyphInserter   GlyphIns;
    unsigned                    NumOfSpaces;
    unsigned                    NumOfTrailingSpaces;
    float                       FontScaleFactor;
    RightToLeftIterator         RLCharIter;
    bool                        RightToLeft;
    bool                        LastKerning;
    bool                        LineHasNewLine;
    UPInt                       NumChars;

    GFxLineCursor& operator=(const GFxLineCursor& o);
    const Paragraph::CharacterInfo& operator*();
    void operator+=(unsigned n);
    void TrackFontParams(Font* pfont, float scale);

    bool IsRightToLeft() const { return RightToLeft; }
    bool IsFinished() const
    {
        return (!RightToLeft) ? CharIter.IsFinished() : RLCharIter.IsFinished();
    }
    bool IsInsideComposStr() const
    {
        if (pComposStr && pComposStr->GetLength() > 0)
        {
            UPInt curTextPos = const_cast<Paragraph::CharactersIterator&>(CharIter)->Index + pParagraph->GetStartIndex();
            if (curTextPos >= pComposStr->GetPosition())
            {
                if (ComposStrCurPos < pComposStr->GetLength())
                {
                    return true;
                }
            }
        }
        return false;
    }
    float GetPrevGlyphAdvanceAdj(wchar_t c) const
    {
        if (pPrevGrec)
        {
            return pLastFont->GetFont()->GetKerningAdjustment(LastCharCode, c);
        }
        return 0;
    }
    const wchar_t* GetRemainingTextPtr(UPInt* remlen) const
    {
        if (IsRightToLeft())
            return RLCharIter.GetRemainingTextPtr(remlen);
        return CharIter.GetRemainingTextPtr(remlen);
    }
};

class ParagraphFormatter
{
public:
    DocView*                    pDocView;
    const Paragraph*            pParagraph;
    const ParagraphFormat*      pParaFormat;
    LineBuffer::Line*           pTempLine;
    GFxLineCursor               LineCursor;
    char                        FontCache[0x10];
    DocView::FindFontInfo       FindFontInfo;
    GFxLineCursor               StartPoint;
    GFxLineCursor               HalfPoint;
    GFxLineCursor               WordWrapPoint;
    float                       TextRectWidth;
    unsigned                    TabStopsNum;
    unsigned                    TabStopsIndex;
    unsigned                    DeltaText;
    int                         Pass;
    bool                        HyphenationRequested;
    unsigned                    RequestedWordWrapPos;
    bool                        HasLineFormatHandler;
    wchar_t                     TextBufForCustomFormat[256];
    wchar_t*                    pTextBufForCustomFormat;
    UPInt                       TextBufLen;
    unsigned                    NewLen;
    unsigned                    NewSize;
    wchar_t*                    NewParaText;
    unsigned*                   IndexMap;
    bool*                       MirroredBits;
    Font*                       pFont;
    Ptr<FontHandle>             pFontHandle;
    float                       Scale;
    int                         GlyphIndex;
    float                       GlyphAdvance;
    int                         LastAdvance;
    int                         GlyphWidth;
    int                         AdjLineWidth;
    int                         NewLineWidth;
    float                       FontSize;
    bool                        isSpace;
    bool                        isNbsp;
    void*                       pLinesIter;
    UInt8                       TempLineBuff[1024];
    LineBuffer::Line*           pDynLine;
    int                         NextOffsetY;
    int                         ParaYOffset;
    Log*                        pLog;

    void  InitParagraph(const Paragraph& paragraph);
    float GetActualFontSize()
    {
        float fontSize = FindFontInfo.pCurrentFormat->GetFontSize();
        if (FindFontInfo.pCurrentFont->GetFontScaleFactor() != 1.0f)
        {
            fontSize *= FindFontInfo.pCurrentFont->GetFontScaleFactor();
        }
        if (pDocView->HasFontScaleFactor())
            fontSize *= pDocView->GetFontScaleFactor();
        return fontSize;
    }
    bool  CheckWordWrap();
    void  FinalizeLine();
    void  Format(const Paragraph& paragraph);
};

void ParagraphFormatter::Format(const Paragraph& paragraph)
{
    pDocView->ClearBidirectionalTextRTFlag();
    InitParagraph(paragraph);

    LineCursor.LeftMargin = 0;
    if (pParaFormat->IsBullet())
    {
        LineBuffer::GlyphEntry& grec = LineCursor.GlyphIns.GetGlyph();

        const Paragraph::CharacterInfo& chInfo = *LineCursor;
        FindFontInfo.pCurrentFormat = chInfo.pFormat;
        if (FindFontInfo.pCurrentFormat)
        {
            Ptr<FontHandle> pfontHandle = pDocView->FindFont(&FindFontInfo, false);

            int glyphIndex = pfontHandle->GetFont()->GetGlyphIndex(0x2022);
            grec.SetIndex(glyphIndex);
            grec.SetAdvance(PixelsToFixp<int>(15));
            float fontSize = GetActualFontSize()*2/3;
            grec.SetFontSize(fontSize);
            grec.SetLength(0);

            UInt32 color = FindFontInfo.pCurrentFormat->GetColor32();
            LineCursor.GlyphIns.AddFont(pfontHandle);
            LineCursor.GlyphIns.AddColor(color);
            ++LineCursor.GlyphIns;

            LineCursor.pLastFont    = pfontHandle;
            LineCursor.LastColor    = color;
        }
        LineCursor.LeftMargin   = PixelsToFixp<int>(20) + PixelsToFixp<int>(15);
        LineCursor.LineWidth    = LineCursor.LeftMargin;
        LineCursor.Indent       = -PixelsToFixp<int>(15);
    }
    else
        LineCursor.Indent  = PixelsToFixp<int>(pParaFormat->GetIndent());
    LineCursor.LeftMargin  += PixelsToFixp<int>(pParaFormat->GetLeftMargin() + pParaFormat->GetBlockIndent());
    LineCursor.RightMargin = PixelsToFixp<int>(pParaFormat->GetRightMargin());
    const unsigned* const ptabStops = pParaFormat->GetTabStops(&TabStopsNum);

    Ptr<ImageDesc> pimgDesc;
    for(;!LineCursor.IsFinished(); LineCursor += DeltaText)
    {
        const Paragraph::CharacterInfo& chInfo = *LineCursor;

        if (Pass == 1 && pDocView->IsWordWrap() && !pimgDesc)
        {
            wchar_t lastChar = (wchar_t)LineCursor.LastCharCode;
            if (WordWrapHelper::IsLineBreakOpportunityAt(WordWrapHelper::WWT_All, lastChar, chInfo.Character))
            {
                WordWrapPoint = LineCursor;
            }
        }

        if (Pass == 1 && HasLineFormatHandler)
        {
            float w = TextRectWidth;
            if (LineCursor.LineWidth == 0 && !StartPoint.pDocView)
                StartPoint = LineCursor;
            if (LineCursor.LineWidth > w/2)
            {
                if (!HalfPoint.pDocView)
                    HalfPoint = LineCursor;
            }
        }

        DeltaText = 1;

        pimgDesc = 0;
        if (pDocView->pImageSubstitutor)
        {
            UPInt  remlen;
            const wchar_t* premainingStr = LineCursor.GetRemainingTextPtr(&remlen);
            UPInt  textLen;
            pimgDesc = pDocView->pImageSubstitutor->FindImageDesc(premainingStr, remlen, &textLen);
            if (pimgDesc)
            {
                DeltaText = (unsigned)textLen;
            }
        }

        if (!pimgDesc)
        {
            if (chInfo.pFormat && chInfo.pFormat->IsImageDescSet() && chInfo.Character != 0)
            {
                pimgDesc = chInfo.pFormat->GetImageDesc();
            }
        }

        pFont = 0;
        Scale = 1.f;
        FontSize = -1;
        if (!pimgDesc)
        {
            isNbsp  = (chInfo.Character == 0xA0);
            isSpace = (chInfo.Character == 0 || (!isNbsp && WordWrapHelper::IsWhiteSpaceChar(chInfo.Character)));

            if (FindFontInfo.pCurrentFont && FindFontInfo.pCurrentFormat == chInfo.pFormat)
            {
                pFontHandle = FindFontInfo.pCurrentFont;
            }
            else
            {
                FindFontInfo.pCurrentFormat = chInfo.pFormat;
                bool quietMode = (chInfo.Character == 0);

                pFontHandle = pDocView->FindFont(&FindFontInfo, quietMode);
                if (!pFontHandle)
                    continue;
            }
            pFont = pFontHandle->GetFont();
            FontSize = GetActualFontSize();
            Scale = PixelsToFixp(FontSize) / 1024.0f;
            if (chInfo.Character == pDocView->NewLineChar() || chInfo.Character == '\0')
            {
                GlyphIndex = pFont->GetGlyphIndex(' ');
                GlyphAdvance = pFont->GetAdvance(GlyphIndex) / 2 * Scale;
            }
            else if (chInfo.Character != '\t')
            {
                GlyphIndex = pFont->GetGlyphIndex((UInt16)chInfo.Character);
                if (GlyphIndex == -1)
                {
                    if (isNbsp)
                    {
                        GlyphIndex = pFont->GetGlyphIndex(' ');
                    }
                    if (GlyphIndex == -1)
                    {
                        if (pLog && !(pDocView->RTFlags & DocView::RTFlags_FontErrorDetected))
                        {
                            FontManagerBase::FontSearchPathInfo searchInfo(1);
                            Ptr<FontHandle> h = *pDocView->GetFontManager()->
                                CreateFontHandle(FindFontInfo.pCurrentFormat->GetFontList(),
                                FindFontInfo.pCurrentFormat->IsBold(),
                                FindFontInfo.pCurrentFormat->IsItalic(),
                                pDocView->DoesUseDeviceFont(), !FindFontInfo.pCurrentFormat->IsSingleFontNameSet(), &searchInfo);

                            String charPath   = pDocView->GetDocumentListener()? pDocView->GetDocumentListener()->GetCharacterPath(): String();
                            String charRanges = pFont->GetCharRanges();
                            unsigned glyphsCount   = pFont->GetGlyphShapeCount();
                            pLog->LogError("Missing \"%s\" glyph \'%c\' (0x%x) in \"%s\".\n"
                                "Font has %u glyphs, ranges %s.\nSearch log: \n%s",
                                FindFontInfo.pCurrentFormat->GetFontList().ToCStr(), (char)chInfo.Character, chInfo.Character,
                                charPath.ToCStr(), glyphsCount,
                                charRanges.ToCStr(), searchInfo.Info.ToCStr());
                            pDocView->RTFlags |= DocView::RTFlags_FontErrorDetected;
                        }
                    }
                }

                GlyphAdvance = pFont->GetAdvance(GlyphIndex) * Scale;

                if (SFisNonSpacingMark(chInfo.Character))
                {
                    GlyphAdvance = 0;
                }
            }
            else
            {
                GlyphIndex   = -1;
                GlyphAdvance = 0;
            }

            if (LineCursor.pPrevGrec && !LineCursor.IsRightToLeft())
            {
                float prevGlyphAdvanceAdj = 0;
                if (LineCursor.LastKerning)
                    prevGlyphAdvanceAdj = LineCursor.GetPrevGlyphAdvanceAdj(chInfo.Character) * Scale;

                LastAdvance = Alg::IRound(LineCursor.LastAdvance + prevGlyphAdvanceAdj);
            }
            else
            {
                LastAdvance = Alg::IRound(LineCursor.LastAdvance);
            }
            GlyphWidth   = Alg::IRound(GlyphAdvance);
            AdjLineWidth = (isSpace) ? 0 : GlyphWidth;
        }
        else
        {
            FindFontInfo.pCurrentFormat = chInfo.pFormat;
            GlyphWidth      = Alg::IRound(pimgDesc->GetScreenWidth());
            GlyphAdvance    = GlyphWidth + 40.f;
            LastAdvance     = Alg::IRound(LineCursor.LastAdvance);
            AdjLineWidth    = GlyphWidth;
            GlyphIndex      = ~0u;
            isSpace         = false;
            isNbsp          = false;
        }

        NewLineWidth = LineCursor.LineWidth + LastAdvance;

        if (LineCursor.pPrevGrec)
        {
            LineCursor.pPrevGrec->SetAdvance(LastAdvance);
        }

        if (CheckWordWrap())
            continue;

        LineBuffer::GlyphEntry& grec = LineCursor.GlyphIns.GetGlyph();
        grec.SetIndex(GlyphIndex);
        if (LineCursor.IsInsideComposStr())
            grec.SetComposStrGlyph();

        if (pimgDesc)
        {
            LineCursor.GlyphIns.AddImage(pimgDesc);
            grec.SetLength(DeltaText);
            LineCursor.LastKerning = false;

            Render::PointF p(0,0);
            p = pimgDesc->Matrix.Transform(p);
            LineCursor.MaxFontAscent  = Alg::Max(LineCursor.MaxFontAscent,  -p.y);
            LineCursor.MaxFontDescent = Alg::Max(LineCursor.MaxFontDescent, pimgDesc->GetScreenHeight() - -p.y);

            LineCursor.NumOfTrailingSpaces = 0;
            LineCursor.LineWidthWithoutTrailingSpaces = NewLineWidth + AdjLineWidth;

            if (FindFontInfo.pCurrentFormat->IsUrlSet())
                grec.SetUrl();
            else
                grec.ClearUrl();
        }
        else
        {
            UInt32 color  = FindFontInfo.pCurrentFormat->GetColor32();
            grec.SetFontSize(FontSize);

            if (pFontHandle != LineCursor.pLastFont)
                LineCursor.GlyphIns.AddFont(pFontHandle);
            if (color != LineCursor.LastColor)
                LineCursor.GlyphIns.AddColor(color);

            if (chInfo.Character == pDocView->NewLineChar() || chInfo.Character == '\0')
            {
                if (chInfo.Character == '\0')
                    grec.SetLength(0);
                else
                    grec.SetLength(1);
                grec.SetInvisibleChar();
                grec.SetNewLineChar();
                GlyphWidth = 0;
                LineCursor.LineHasNewLine = true;

                if (chInfo.Index == 0)
                    LineCursor.TrackFontParams(pFont, Scale);
            }
            else
            {
                if (isSpace || isNbsp)
                {
                    grec.SetSpaceChar();
                    if (GlyphIndex < 0)
                        grec.SetInvisibleChar();
                    else
                    {
                        RectF bnd;
                        pFont->GetGlyphBounds(GlyphIndex, &bnd);
                        if (bnd.IsEmpty())
                            grec.SetInvisibleChar();
                    }
                    ++LineCursor.NumOfSpaces;
                    if (isSpace)
                        ++LineCursor.NumOfTrailingSpaces;
                    else
                    {
                        LineCursor.NumOfTrailingSpaces = 0;
                        LineCursor.LineWidthWithoutTrailingSpaces = NewLineWidth + AdjLineWidth;
                    }
                }
                else
                {
                    LineCursor.NumOfTrailingSpaces = 0;
                    LineCursor.LineWidthWithoutTrailingSpaces = NewLineWidth + AdjLineWidth;
                }
                grec.SetLength(1);

                LineCursor.TrackFontParams(pFont, Scale);
            }
            if (FindFontInfo.pCurrentFormat->IsUnderline())
                grec.SetUnderline();
            else
                grec.ClearUnderline();
            if (FindFontInfo.pCurrentFormat->IsUrlSet())
                grec.SetUrl();
            else
                grec.ClearUrl();

            LineCursor.pLastFont        = pFontHandle;
            LineCursor.LastColor        = color;
            LineCursor.LastKerning      = FindFontInfo.pCurrentFormat->IsKerning();
        }

        if (chInfo.Character == '\t')
        {
            if (TabStopsIndex < TabStopsNum)
            {
                int nextTabStopPos = PixelsToFixp<int>(ptabStops[TabStopsIndex]);
                ++TabStopsIndex;
                if (nextTabStopPos > NewLineWidth)
                {
                    GlyphAdvance = float(nextTabStopPos - NewLineWidth);
                }
            }
            else
            {
                float tabStopSize = PixelsToFixp(floorf((FontSize*2 + 8)/8)*8);
                float nextTabStopPos = floorf((NewLineWidth + tabStopSize)/tabStopSize)*tabStopSize;
                GlyphAdvance = nextTabStopPos - NewLineWidth;
            }
        }

        LineCursor.LineLength += grec.GetLength();

        LineCursor.pPrevGrec        = &grec;
        LineCursor.LastCharCode     = chInfo.Character;
        LineCursor.LineWidth        = NewLineWidth;

        LineCursor.LastGlyphIndex   = GlyphIndex;
        LineCursor.LastAdvance      = GlyphAdvance;
        if (FindFontInfo.pCurrentFormat->IsLetterSpacingSet())
            LineCursor.LastAdvance  += PixelsToFixp((float)FindFontInfo.pCurrentFormat->GetLetterSpacing());
        LineCursor.LastGlyphWidth   = GlyphWidth;

        if (LineCursor.GlyphIns.GetGlyphIndex() == 0)
            LineCursor.FirstGlyphWidth   = GlyphWidth;

        ++LineCursor.GlyphIns;
    }

    if (pTempLine)
    {
        FinalizeLine();
    }
    if (pTextBufForCustomFormat && pTextBufForCustomFormat != TextBufForCustomFormat)
        pDocView->GetAllocator()->FreeText(pTextBufForCustomFormat);
}

}}}
}   // namespace ns_Scaleform_Render_Text_ParagraphFormatter_Format

// @f4 0x14228a8e0  Scaleform/render/text/Text_DocView.cpp:1567
#pragma push_macro("SF_INLINE")
namespace ns_Scaleform_Render_Text_ParagraphFormatter_HandleCustomWordWrap {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_DocView.cpp, ParagraphFormatter::HandleCustomWordWrap
// src: PC_PDB_2019 0x14228a8e0

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned short   UInt16;
typedef unsigned char    UInt8;
typedef unsigned int     UInt32;

#define SF_INLINE __forceinline

namespace Alg {
template <typename T> SF_INLINE const T Max(const T a, const T b) { return (b < a) ? a : b; }
template <typename T> SF_INLINE const T Abs(const T v) { return (v >= 0) ? v : -v; }
template <typename T> SF_INLINE int IRound(const T a) { return (a > 0.0) ? (int)(a + 0.5) : (int)(a - 0.5); }
}

class MemoryHeap
{
public:
    virtual ~MemoryHeap() {}
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void Pad4() = 0;
    virtual void Pad5() = 0;
    virtual void Pad6() = 0;
    virtual void Pad7() = 0;
    virtual void Pad8() = 0;
    virtual void Pad9() = 0;
    virtual void* Alloc(UPInt size, UPInt info) = 0;
    virtual void Pad11() = 0;
    virtual void Free(void* ptr) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl() {}
    void Scaleform_RefCountImpl_Release();
    void Release() { Scaleform_RefCountImpl_Release(); }
};

template<class T> class Ptr
{
public:
    T* pObject;
    Ptr() : pObject(0) {}
    Ptr(T* p) : pObject(p) {}
    ~Ptr() { if (pObject) pObject->Release(); }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
};

template<class T> struct Rect
{
    T x1, y1, x2, y2;
};

struct __declspec(align(16)) RectF
{
    float x1, y1, x2, y2;
};

namespace Render {

class Font
{
public:
    virtual ~Font() {}
    virtual const char* GetName() const = 0;
    virtual int    GetGlyphIndex(UInt16 code) = 0;
    virtual float  GetAdvance(unsigned glyphIndex) const = 0;
    virtual float  GetKerningAdjustment(unsigned lastCode, unsigned thisCode) const = 0;
    virtual float  GetGlyphWidth(unsigned glyphIndex) const = 0;
    virtual float  GetGlyphHeight(unsigned glyphIndex) const = 0;
    virtual RectF& GetGlyphBounds(unsigned glyphIndex, RectF* prect) const = 0;
};

namespace Text {

class FontHandle : public RefCountVImpl
{
    char  Pad[0x28];
    Font* pFont;
public:
    Font* GetFont() const { return pFont; }
};

class CompositionStringBase : public RefCountVImpl {};

class TextFormat
{
    void*    Pad0;
    unsigned RefCount;
public:
    ~TextFormat();
    static void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    void Release()
    {
        if (--RefCount == 0)
            delete this;
    }
};

class TextAllocator
{
    char        Pad[0x30];
    MemoryHeap* pHeap;
public:
    void* AllocRaw(UPInt numBytes)
    {
        return pHeap->Alloc(numBytes, 0);
    }
    void FreeRaw(void* pstr)
    {
        Scaleform_Memory_pGlobalHeap->Free(pstr);
    }
};

class StyledText
{
public:
    TextAllocator* Scaleform_Render_Text_StyledText_GetAllocator() const;
    TextAllocator* GetAllocator() const { return Scaleform_Render_Text_StyledText_GetAllocator(); }
};

class ParagraphFormat
{
public:
    enum AlignType
    {
        Align_Left    = 0,
        Align_Right   = 1,
        Align_Justify = 2,
        Align_Center  = 3
    };
private:
    void*     pAllocator;
    unsigned  RefCount;
    unsigned* pTabStops;
    UInt16    BlockIndent;
    short     Indent;
    short     Leading;
    UInt16    LeftMargin;
    UInt16    RightMargin;
    enum
    {
        Mask_Align            = 0x600,
        Shift_Align           = 9
    };
    UInt16 PresentMask;
public:
    AlignType GetAlignment() const     { return (AlignType)((PresentMask & Mask_Align) >> Shift_Align); }
};

class Paragraph
{
    char     Pad[0x38];
    UPInt    StartIndex;
public:
    UPInt GetStartIndex() const { return StartIndex; }
};

class DocView;

struct LineFormatDesc
{
    const wchar_t*  pParaText;
    UPInt           ParaTextLen;
    float*          pWidths;
    UPInt           LineStartPos;
    UPInt           NumCharsInLine;
    float           VisibleRectWidth;
    float           CurrentLineWidth;
    float           LineWidthBeforeWordWrap;
    float           DashSymbolWidth;
    enum
    {
        Align_Left      = 0,
        Align_Right     = 1,
        Align_Center    = 2,
        Align_Justify   = 3
    };
    UInt8           Alignment;
    UPInt           ProposedWordWrapPoint;
    bool            UseHyphenation;
};

class DocumentListener
{
public:
    virtual ~DocumentListener() {}
    virtual bool View_OnLineFormat(DocView& view, LineFormatDesc& desc) = 0;
};

class DocView
{
    char                Pad0[0x10];
public:
    StyledText*         pDocument;
private:
    char                Pad1[8];
public:
    DocumentListener*   pDocumentListener;
    TextAllocator* GetAllocator() { return pDocument->GetAllocator(); }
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
            Mask_Length     = 0xF,
            Shift_Length    = 12,
            Mask_FontSize   = 0xFFF,
            Shift_FontSize  = 0,
            Flags_NegAdvance = 0x0040,
            Flags_FractionalFontSize = 0x0010
        };
        UInt16  Flags;

        void SetNegAdvance()      { Flags |= Flags_NegAdvance; }
        void ClearNegAdvance()    { Flags &= ~Flags_NegAdvance; }
        bool IsNegAdvance() const { return (Flags & Flags_NegAdvance) != 0; }
    public:
        void Init() { Index = 0; Advance = 0; LenAndFontSize = 0; Flags = 0; }
        void SetIndex(unsigned index)
        {
            Index = (UInt16)index;
        }
        unsigned GetLength() const   { return (LenAndFontSize >> Shift_Length) & Mask_Length; }
        void SetLength(unsigned len)
        {
            LenAndFontSize = (UInt16)
                ((LenAndFontSize & (~(Mask_Length << Shift_Length))) |
                 ((len & Mask_Length) << Shift_Length));
        }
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
        int  GetAdvance() const { return (!IsNegAdvance()) ? Advance : -(int)(Advance); }
    };

    class Line
    {
        UInt32 MemSize;
        union
        {
            struct
            {
                UInt32 GlyphsCount;
                UInt32 TextPos;
            } Data32;
            struct
            {
                UInt32 ParagraphId;
                UInt32 TextPosAndLength;
            } Data8;
        };
        enum { Flags_Data8 = 0x80000000u, Mask_TextPos = 0xFFFFFFu };
        bool IsData8() const { return (MemSize & Flags_Data8) != 0; }
    public:
        unsigned GetTextPos() const
        {
            if (IsData8())
            {
                unsigned v = Data8.TextPosAndLength & Mask_TextPos;
                return (v == Mask_TextPos) ? ~0u : v;
            }
            return Data32.TextPos;
        }
    };

    class GlyphInserter
    {
        GlyphEntry*         pGlyphs;
        void*               pNextFormatData;
        unsigned            GlyphIndex;
        unsigned            GlyphsCount;
        unsigned            FormatDataIndex;
    public:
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
        void ResetTo(const GlyphInserter& savedPos);
        GlyphEntry* GetReadyGlyphs(unsigned* pnumGlyphs)
        {
            *pnumGlyphs = GlyphIndex;
            return pGlyphs;
        }
    };
};

struct CharacterInfo
{
    Ptr<TextFormat>     pFormat;
    UPInt               Index;
    wchar_t             Character;
};

class CharactersIterator
{
    CharacterInfo   PlaceHolder;
    const void*     pFormatInfo;
    void*           FormatIterator[2];
    const struct TextBuffer { void* pText; UPInt Size; }* pText;
    UPInt           CurTextIndex;
public:
    bool IsFinished() const { return pText == 0 || CurTextIndex >= pText->Size; }
};

class RightToLeftIterator
{
    const Paragraph*    pParagraph;
    const wchar_t*      ParaText;
    const unsigned*     IndexMap;
    const bool*         MirroredBits;
    unsigned            ParaLen;
    int                 Index;
    unsigned            VIndex;
    CharacterInfo       PlaceHolder;
public:
    bool IsFinished() const { return Index < 0; }
};

class GFxLineCursor
{
public:
    LineBuffer::GlyphEntry*     pPrevGrec;
    Ptr<FontHandle>             pLastFont;
    unsigned                    LastCharCode;
    unsigned                    LastGlyphIndex;
    float                       LastAdvance;
    int                         LastGlyphWidth;
    int                         FirstGlyphWidth;
    UInt32                      LastColor;
    Ptr<CompositionStringBase>  pComposStr;
    UPInt                       ComposStrPosition;
    UPInt                       ComposStrLength;
    UPInt                       ComposStrCurPos;
    DocView*                    pDocView;
    const Paragraph*            pParagraph;
    int                         LineWidth;
    int                         LineWidthWithoutTrailingSpaces;
    unsigned                    LineLength;
    float                       MaxFontAscent;
    float                       MaxFontDescent;
    float                       MaxFontLeading;
    CharactersIterator          CharIter;
    CharacterInfo               CharInfoHolder;
    int                         Indent;
    int                         LeftMargin;
    int                         RightMargin;
    LineBuffer::GlyphInserter   GlyphIns;
    unsigned                    NumOfSpaces;
    unsigned                    NumOfTrailingSpaces;
    float                       FontScaleFactor;
    RightToLeftIterator         RLCharIter;
    bool                        RightToLeft;
    bool                        LastKerning;
    bool                        LineHasNewLine;
    UPInt                       NumChars;

    ~GFxLineCursor() {}
    GFxLineCursor& operator=(const GFxLineCursor& o);

    bool IsFinished() const
    {
        return (!RightToLeft) ? CharIter.IsFinished() : RLCharIter.IsFinished();
    }
};

GFxLineCursor Scaleform_Render_Text_GFxLineCursor_ctor_Text_DocView();

class ParagraphFormatter
{
    DocView*                    pDocView;
    const Paragraph*            pParagraph;
    const ParagraphFormat*      pParaFormat;
    LineBuffer::Line*           pTempLine;
    GFxLineCursor               LineCursor;
    char                        Pad1[0x1b0 - 0x180];
    GFxLineCursor               StartPoint;
    GFxLineCursor               HalfPoint;
    GFxLineCursor               WordWrapPoint;
    float                       TextRectWidth;
    char                        Pad2[0x5dc - 0x5d4];
    unsigned                    DeltaText;
    int                         Pass;
    bool                        HyphenationRequested;
    unsigned                    RequestedWordWrapPos;
    bool                        HasLineFormatHandler;
    char                        Pad3[0x7f0 - 0x5ed];
    wchar_t*                    pTextBufForCustomFormat;
    UPInt                       TextBufLen;
    char                        Pad4[0x820 - 0x800];
    Font*                       pFont;
    char                        Pad5[0x830 - 0x828];
    float                       Scale;
    char                        Pad6[0x848 - 0x834];
    int                         NewLineWidth;
    float                       FontSize;
public:
    bool HandleCustomWordWrap();
};

bool ParagraphFormatter::HandleCustomWordWrap()
{
    if (!LineCursor.pLastFont)
        return false;

    if (Pass == 1 && HasLineFormatHandler)
    {
        float lwBeforeWW;
        Font* pfont;
        UPInt wordWrapPos;
        if (WordWrapPoint.IsFinished())
        {
            lwBeforeWW  = (float)LineCursor.LineWidth;
            pfont       = LineCursor.pLastFont->GetFont();
            wordWrapPos = LineCursor.NumChars;
        }
        else
        {
            lwBeforeWW  = (float)WordWrapPoint.LineWidth;
            pfont       = WordWrapPoint.pLastFont->GetFont();
            wordWrapPos = WordWrapPoint.NumChars;
        }
        LineFormatDesc desc;
        desc.pParaText      = pTextBufForCustomFormat;
        desc.ParaTextLen    = TextBufLen;
        desc.LineStartPos   = pTempLine->GetTextPos() - pParagraph->GetStartIndex();
        desc.NumCharsInLine = LineCursor.NumChars;
        switch(pParaFormat->GetAlignment())
        {
        case ParagraphFormat::Align_Left:
            desc.Alignment = LineFormatDesc::Align_Left;
            break;
        case ParagraphFormat::Align_Right:
            desc.Alignment = LineFormatDesc::Align_Right;
            break;
        case ParagraphFormat::Align_Center:
            desc.Alignment = LineFormatDesc::Align_Center;
            break;
        case ParagraphFormat::Align_Justify:
            desc.Alignment = LineFormatDesc::Align_Justify;
            break;
        default:;
        }

        desc.VisibleRectWidth = (float)TextRectWidth;
        desc.CurrentLineWidth = (float)LineCursor.LineWidth;
        desc.LineWidthBeforeWordWrap = lwBeforeWW;
        int dashGlyphIndex    = pfont->GetGlyphIndex('-');
        if (dashGlyphIndex > 0)
            desc.DashSymbolWidth  = pfont->GetGlyphWidth(dashGlyphIndex);

        desc.ProposedWordWrapPoint  = wordWrapPos;
        float widths[256], *pwidths = widths;
        if (desc.NumCharsInLine + 1 > sizeof(widths)/sizeof(widths[0]))
        {
            pwidths = (float*)pDocView->GetAllocator()->AllocRaw(sizeof(float)*(desc.NumCharsInLine + 1));
        }
        unsigned i = 0;
        unsigned numGlyphs;
        LineBuffer::GlyphEntry* pglyphs = LineCursor.GlyphIns.GetReadyGlyphs(&numGlyphs);
        float deltaW = 0;
        for (; i < numGlyphs; ++i)
        {
            if (pglyphs[i].GetLength() == 0)
                deltaW += pglyphs[i].GetAdvance();
            else
                break;
        }
        desc.pWidths                    = pwidths;
        desc.VisibleRectWidth           -= deltaW;
        desc.CurrentLineWidth           -= deltaW;
        desc.LineWidthBeforeWordWrap    -= deltaW;
        float curW = 0;
        UPInt p;
        for (p = 0; i < numGlyphs; ++i)
        {
            pwidths[p] = curW;
            curW += (float)pglyphs[i].GetAdvance();
            unsigned l = pglyphs[i].GetLength();
            if (l > 1)
            {
                for (unsigned j = 0; j < l; ++j)
                {
                    pTextBufForCustomFormat[p + j] = 160;
                    pwidths[p + j] = 0;
                }
            }
            p += l;
        }
        pwidths[p] = curW;
        desc.UseHyphenation = false;
        bool handlerSucceeded = pDocView->pDocumentListener->View_OnLineFormat(*pDocView, desc);
        if (handlerSucceeded)
        {
            HyphenationRequested = desc.UseHyphenation;

            if (desc.ProposedWordWrapPoint == 0)
                desc.ProposedWordWrapPoint = 1;

            if (desc.ProposedWordWrapPoint != wordWrapPos)
            {
                if (!WordWrapPoint.IsFinished() && desc.ProposedWordWrapPoint > WordWrapPoint.NumChars)
                {
                    LineCursor.GlyphIns.ResetTo(WordWrapPoint.GlyphIns);
                    LineCursor = WordWrapPoint;
                }
                else if (!HalfPoint.IsFinished() && desc.ProposedWordWrapPoint > HalfPoint.NumChars)
                {
                    LineCursor.GlyphIns.ResetTo(HalfPoint.GlyphIns);
                    LineCursor = HalfPoint;
                }
                else
                {
                    LineCursor.GlyphIns.ResetTo(StartPoint.GlyphIns);
                    LineCursor = StartPoint;
                }
                Pass = 2;
                RequestedWordWrapPos = (unsigned)desc.ProposedWordWrapPoint;
                DeltaText = 0;
            }
        }
        if (pwidths != widths)
            pDocView->GetAllocator()->FreeRaw(pwidths);
        StartPoint = HalfPoint = Scaleform_Render_Text_GFxLineCursor_ctor_Text_DocView();

        if (handlerSucceeded && Pass == 2)
            return true;
    }
    else if (Pass == 2)
    {
        WordWrapPoint = Scaleform_Render_Text_GFxLineCursor_ctor_Text_DocView();
        Pass = 1;
    }

    if (HyphenationRequested)
    {
        LineBuffer::GlyphEntry& grec = LineCursor.GlyphIns.GetGlyph();
        int lastAdvance = Alg::IRound(LineCursor.LastAdvance);
        if (LineCursor.pPrevGrec)
        {
            LineCursor.pPrevGrec->SetAdvance(lastAdvance);
        }
        int dashGlyphIndex = LineCursor.pLastFont->GetFont()->GetGlyphIndex('-');
        grec.SetIndex(dashGlyphIndex);
        grec.SetLength(0);
        grec.SetFontSize(FontSize);
        LineCursor.LineWidth        = NewLineWidth;
        float dashGlyphAdvance = LineCursor.pLastFont->GetFont()->GetAdvance(dashGlyphIndex) * Scale;
        RectF dashGlyphBounds = {0, 0, 0, 0};
        int   dashGlyphWidth   = Alg::IRound(Alg::Max(
                pFont->GetGlyphBounds(dashGlyphIndex, &dashGlyphBounds).x2 * Scale + 20, dashGlyphAdvance));
        LineCursor.LastAdvance      = (float)dashGlyphWidth;
        LineCursor.LastGlyphWidth   = dashGlyphWidth;
        LineCursor.LastGlyphIndex   = dashGlyphIndex;
        LineCursor.NumOfTrailingSpaces = 0;
        LineCursor.LineWidthWithoutTrailingSpaces = NewLineWidth + dashGlyphWidth;
        HyphenationRequested = false;
        LineCursor.pPrevGrec = &grec;
        ++LineCursor.GlyphIns;
    }
    return false;
}

}}}
}   // namespace ns_Scaleform_Render_Text_ParagraphFormatter_HandleCustomWordWrap
#pragma pop_macro("SF_INLINE")
