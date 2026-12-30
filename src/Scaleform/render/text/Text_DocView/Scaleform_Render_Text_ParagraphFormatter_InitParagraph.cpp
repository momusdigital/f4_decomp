// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_DocView.cpp, ParagraphFormatter::InitParagraph
// src: PC_PDB_2019 0x14228b630
#include "f4_common.h"

inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) {}

namespace Scaleform {

typedef size_t UPInt;
typedef unsigned short UInt16;
typedef unsigned long UInt32;
typedef unsigned char UByte;
typedef unsigned char UInt8;
typedef signed char SInt8;
typedef short SInt16;
typedef long SInt32;

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl();
    void AddRef();
    void Release();
    int RefCount;
};

template<class C> class Ptr
{
public:
    C* pObject;
    Ptr() : pObject(0) {}
    inline C* GetPtr() const { return pObject; }
    const Ptr<C>& operator=(C* p)
    {
        if (p) p->AddRef();
        if (pObject) pObject->Release();
        pObject = p;
        return *this;
    }
};

template<class C> struct PodPtr
{
    C* pObject;
    inline C* GetPtr() const { return pObject; }
    const PodPtr<C>& operator=(C* p)
    {
        if (p) p->AddRef();
        if (pObject) pObject->Release();
        pObject = p;
        return *this;
    }
};

namespace Render {

template<class T> struct RectData { T x1, y1, x2, y2; };
template<class T> class Rect : public RectData<T>
{
public:
    using RectData<T>::x1;
    using RectData<T>::x2;
    inline T Width() const { return x2 - x1; }
};
typedef Rect<float> RectF;

namespace Text {

class FontHandle;
struct ImageDesc;
class Paragraph;
class DocView;

template <typename T> T FixpToPixels(T x) { return T((x) / T(20.)); }
template <> inline float FixpToPixels(float x) { return x * 0.05f; }

class ParagraphFormat
{
public:
    char   pad[0x22];
    UInt16 PresentMask;
    enum
    {
        PresentMask_Bullet = 0x80,
        Mask_Bullet        = 0x8000
    };
    bool IsBulletSet() const { return (PresentMask & PresentMask_Bullet) != 0; }
    bool IsBullet() const    { return IsBulletSet() && (PresentMask & Mask_Bullet) != 0; }
};

class Paragraph
{
public:
    char                pad0[8];
    UPInt               Size;
    char                pad1[0x18 - 0x10];
    ParagraphFormat*    pFormat;
    char                pad2[0x38 - 0x20];
    UPInt               StartIndex;
    inline UPInt GetSize() const { return Size; }
    inline UPInt GetStartIndex() const { return StartIndex; }
    inline const ParagraphFormat* GetFormat() const { return pFormat; }
};

class CompositionString : public RefCountVImpl
{
public:
    virtual UPInt GetPosition() const;
    virtual UPInt GetLength() const;
};

class EditorKitBase
{
public:
    virtual ~EditorKitBase();
    virtual void EKSlot1();
    virtual void EKSlot2();
    virtual bool HasCompositionString() const;
    virtual UPInt TextPos2GlyphOffset(UPInt textPos);
    virtual void EKSlot5();
    virtual void EKSlot6();
    virtual CompositionString* GetCompositionString();
};

class LineBuffer
{
public:
    enum LineType { Line8, Line32 };

    class GlyphEntry
    {
        UInt16 Index;
        UInt16 Advance;
        UInt16 LenAndFontSize;
    };

    union FormatDataEntry
    {
        FontHandle* pFont;
        ImageDesc*  pImage;
        UInt32      ColorV;
    };

    struct GlyphInserterData
    {
        GlyphEntry*         pGlyphs;
        FormatDataEntry*    pNextFormatData;
        unsigned            GlyphIndex;
        unsigned            GlyphsCount;
        unsigned            FormatDataIndex;
    };
    class GlyphInserter : public GlyphInserterData
    {
    public:
        GlyphInserter()
        {
            pGlyphs = 0; pNextFormatData = 0; GlyphIndex = 0; GlyphsCount = 0; FormatDataIndex = 0;
        }
        GlyphInserter(GlyphEntry* pglyphs, unsigned glyphsCount, FormatDataEntry* pfmtData)
        {
            pGlyphs = pglyphs; pNextFormatData = pfmtData;
            GlyphIndex = 0; GlyphsCount = glyphsCount; FormatDataIndex = 0;
        }
        GlyphInserter(const GlyphInserter& gi) { operator=(gi); }
        GlyphInserter& operator=(const GlyphInserter& gi)
        {
            pGlyphs         = gi.pGlyphs;
            pNextFormatData = gi.pNextFormatData;
            GlyphIndex      = gi.GlyphIndex;
            GlyphsCount     = gi.GlyphsCount;
            FormatDataIndex = gi.FormatDataIndex;
            return *this;
        }
    };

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
        static unsigned GetLineStructSize()
        {
            struct _a { UInt32 b; UInt16 a; };
            return sizeof(LineData32) - (sizeof(_a) - (sizeof(UInt32) + sizeof(UInt16)));
        }
        unsigned GetTextPos() const         { return TextPos; }
        void     SetTextPos(unsigned tp)    { TextPos = tp; }
        unsigned GetNumGlyphs() const       { return GlyphsCount; }
        void     SetNumGlyphs(unsigned tp)  { GlyphsCount = tp; }
        GlyphEntry* GetGlyphs() const { return reinterpret_cast<GlyphEntry*>(((UByte*)this) + GetLineStructSize()); }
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
            Shift_TextPos = 0
        };

        void Init()
        {
            GlyphsCount = 0;
            TextPosAndLength = 0;
            BaseLineOffset = 0;
            Leading = 0;
            OffsetX = OffsetY = 0;
            Width = Height = 0;
        }
        static unsigned GetLineStructSize()
        {
            struct _a { UInt32 b; UInt16 a; };
            return sizeof(LineData8) - (sizeof(_a) - (sizeof(UInt32) + sizeof(UInt16)));
        }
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
        void     SetNumGlyphs(unsigned tp) { GlyphsCount = (UInt8)tp; }
        GlyphEntry* GetGlyphs() const { return reinterpret_cast<GlyphEntry*>(((UByte*)this) + GetLineStructSize()); }
    };

    class Line
    {
        UInt32 MemSize;
        enum Flags
        {
            Flags_Data8         = 0x80000000u,
            Flags_Initialized   = 0x40000000u,
            Mask_MemSize        = 0x07FFFFFFu,
            Shift_MemSize       = 0
        };
        union
        {
            LineData32  Data32;
            LineData8   Data8;
        };

    public:
        Line() : MemSize(0) {}

        void InitLine32() { MemSize &= Mask_MemSize; MemSize |= Flags_Initialized; Data32.Init(); }
        void ClearInitialized()    { MemSize &= ~Flags_Initialized; }
        inline bool IsData8() const  { return (MemSize & Flags_Data8) != 0; }

        void SetMemSize(unsigned len)
        {
            MemSize =
                (MemSize & (~(Mask_MemSize << Shift_MemSize))) |
                ((len & Mask_MemSize) << Shift_MemSize);
        }
        unsigned GetMemSize() const { return (MemSize >> Shift_MemSize) & Mask_MemSize; }

        unsigned GetTextPos() const      { return (IsData8()) ? Data8.GetTextPos() : Data32.GetTextPos(); }
        void     SetTextPos(unsigned tp) { (IsData8()) ? Data8.SetTextPos(tp) : Data32.SetTextPos(tp); }
        unsigned GetNumGlyphs() const      { return (IsData8()) ? Data8.GetNumGlyphs() : Data32.GetNumGlyphs(); }
        void     SetNumGlyphs(unsigned tp) { (IsData8()) ? Data8.SetNumGlyphs(tp) : Data32.SetNumGlyphs(tp); }
        GlyphEntry* GetGlyphs() const { return (IsData8()) ? Data8.GetGlyphs() : Data32.GetGlyphs(); }
        FormatDataEntry* GetFormatData() const;
    };

    class TextLineAllocator
    {
    public:
        Line* AllocLine(unsigned size, LineType lineType);
        void  FreeLine(Line* pline);
    };

    static unsigned CalcLineSize(unsigned glyphCount, unsigned fmtDataElemCount, LineType lineType);

    RectF             VisibleRect;
    char              padLB[16];
    TextLineAllocator LineAllocator;
};

class DocView
{
public:
    char                pad0[0x80];
    LineBuffer          mLineBuffer;
    char                pad1[0xd8 - 0x80 - sizeof(LineBuffer)];
    Ptr<EditorKitBase>  pEditorKit;
    char                pad2[0x142 - 0xe0];
    UInt16              FontScaleFactor;

    float GetFontScaleFactor() const { return FixpToPixels((float)FontScaleFactor); }
    const RectF& GetTextRect() const { return mLineBuffer.VisibleRect; }
    EditorKitBase* GetEditorKit() { return pEditorKit.GetPtr(); }
    bool HasEditorKit() const { return (pEditorKit.GetPtr() != 0); }
    UPInt TextPos2GlyphOffset(UPInt textPos)
    {
        if (HasEditorKit())
            return GetEditorKit()->TextPos2GlyphOffset(textPos);
        return textPos;
    }
};

class GFxLineCursor
{
public:
    enum NoInitType { NoInit };
    GFxLineCursor(NoInitType) {}
    GFxLineCursor(DocView* pdoc, const Paragraph* pparagraph);
    ~GFxLineCursor();
    GFxLineCursor& operator=(const GFxLineCursor& src);
    GFxLineCursor& Scaleform_Render_Text_GFxLineCursor_ctor_Text_DocView();

    char                    pad0[0x28];
    Ptr<CompositionString>  pComposStr;
    UPInt                   ComposStrPosition;
    UPInt                   ComposStrLength;
    char                    pad1[0xd8 - 0x40];
    LineBuffer::GlyphInserter GlyphIns;
    char                    pad2[0x100 - 0xf8];
    float                   FontScaleFactor;
    char                    pad3[352 - 0x104];
};

class ParagraphFormatter
{
public:
    void InitParagraph(const Paragraph& paragraph);
    void InitBidiText();
    void InitCustomWordWrapping();

private:
    enum { GFX_LINE_ALLOC_DELTA = 100 };

    DocView*                pDocView;
    const Paragraph*        pParagraph;
    const ParagraphFormat*  pParaFormat;
    LineBuffer::Line*       pTempLine;
    GFxLineCursor           LineCursor;
    char                    pad0[0x1b0 - 0x20 - sizeof(GFxLineCursor)];
    GFxLineCursor           StartPoint;
    GFxLineCursor           HalfPoint;
    GFxLineCursor           WordWrapPoint;
    float                   TextRectWidth;
    unsigned                TabStopsNum;
    unsigned                TabStopsIndex;
    unsigned                DeltaText;
    int                     Pass;
    bool                    HyphenationRequested;
    unsigned                RequestedWordWrapPos;
    char                    pad1[0x850 - 0x5ec];
    bool                    isSpace;
    char                    pad2[0x860 - 0x851];
    UByte                   TempLineBuff[1024];
    LineBuffer::Line*       pDynLine;
    char                    pad3[0xc78 - 0xc68];
    int                     ParaWidth;
    int                     ParaHeight;
    unsigned                ParaLines;
};

// src: PC_PDB_2019 0x14228b630
void ParagraphFormatter::InitParagraph(const Paragraph& paragraph)
{
    pParagraph = &paragraph;
    pParaFormat = pParagraph->GetFormat();
    LineCursor = GFxLineCursor(pDocView, &paragraph);
    {
        __declspec(align(16)) char blankBuf[sizeof(GFxLineCursor)];
        GFxLineCursor& blank = *reinterpret_cast<GFxLineCursor*>(blankBuf);
        StartPoint = HalfPoint = WordWrapPoint = blank.Scaleform_Render_Text_GFxLineCursor_ctor_Text_DocView();
        blank.~GFxLineCursor();
    }
    LineCursor.FontScaleFactor = pDocView->GetFontScaleFactor();

    if (pDocView->HasEditorKit() && pDocView->GetEditorKit()->HasCompositionString())
    {
        LineCursor.pComposStr           = pDocView->GetEditorKit()->GetCompositionString();
        LineCursor.ComposStrPosition    = LineCursor.pComposStr.GetPtr()->GetPosition();
        LineCursor.ComposStrLength      = LineCursor.pComposStr.GetPtr()->GetLength();
    }

    InitCustomWordWrapping();

    InitBidiText();

    UPInt maxGlyphCount = paragraph.GetSize() + LineCursor.ComposStrLength;
    if (pParaFormat->IsBullet())
        ++maxGlyphCount;
    unsigned linesz = LineBuffer::CalcLineSize
        ((unsigned)maxGlyphCount, (unsigned)maxGlyphCount*2, LineBuffer::Line32);
    if (linesz < sizeof(TempLineBuff))
    {
        pTempLine = ::new (TempLineBuff) LineBuffer::Line();
        pTempLine->SetMemSize(linesz);
    }
    else if (pDynLine)
    {
        if (linesz >= pDynLine->GetMemSize())
        {
            pDocView->mLineBuffer.LineAllocator.FreeLine(pDynLine);
            pDynLine = pDocView->mLineBuffer.LineAllocator.AllocLine
                (linesz + GFX_LINE_ALLOC_DELTA, LineBuffer::Line32);
        }
        pTempLine = pDynLine;
    }
    else
        pTempLine = pDynLine = pDocView->mLineBuffer.LineAllocator.AllocLine
        (linesz + GFX_LINE_ALLOC_DELTA, LineBuffer::Line32);
    pTempLine->InitLine32();
    pTempLine->ClearInitialized();
    pTempLine->SetNumGlyphs((unsigned)maxGlyphCount);

    pTempLine->SetTextPos(unsigned(pDocView->TextPos2GlyphOffset(paragraph.GetStartIndex())));

    LineCursor.GlyphIns = LineBuffer::GlyphInserter
        (pTempLine->GetGlyphs(), pTempLine->GetNumGlyphs(), pTempLine->GetFormatData());

    ParaHeight              = ParaWidth = 0;
    ParaLines               = 0;

    DeltaText               = 1;
    Pass                    = 1;
    HyphenationRequested    = false;
    RequestedWordWrapPos    = 0;
    isSpace                 = false;
    TextRectWidth           = pDocView->GetTextRect().Width();
    TabStopsNum = 0, TabStopsIndex = 0;
}

}}}
