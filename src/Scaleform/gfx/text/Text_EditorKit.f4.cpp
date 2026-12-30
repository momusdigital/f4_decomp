// Functions of Scaleform/gfx/text/Text_EditorKit in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1423ec540  Scaleform/gfx/text/Text_EditorKit.cpp:27
namespace ns_Scaleform_GFx_Text_EditorKit_ctor {
extern char Scaleform_GFx_Text_EditorKit_vftable[];
void Scaleform_RefCountImpl_AddRef(void*);
void Scaleform_RefCountImpl_Release(void*);

namespace Scaleform {

class RefCountImplCore {
protected:
    volatile int RefCount;
public:
    RefCountImplCore() : RefCount(1) {}
    virtual ~RefCountImplCore();
};

class __declspec(novtable) RefCountImpl : public RefCountImplCore {
public:
    RefCountImpl() { *reinterpret_cast<void**>(this) = Scaleform_GFx_Text_EditorKit_vftable; }
    void AddRef() { Scaleform_RefCountImpl_AddRef(this); }
    void Release() { Scaleform_RefCountImpl_Release(this); }
};

template <class C>
class Ptr {
public:
    C* pObject;
    Ptr() : pObject(0) {}
    Ptr(C* p) { if (p) p->AddRef(); pObject = p; }
    Ptr<C>& operator=(C* p) {
        if (p) p->AddRef();
        if (pObject) pObject->Release();
        pObject = p;
        return *this;
    }
};

template <class C>
class AutoPtr {
public:
    C* pObject;
    bool Owner;
    AutoPtr(C* p = 0, bool owner = true) : pObject(p), Owner(owner) {}
};

namespace Render {

template <class T>
class Size {
public:
    T Width, Height;
    Size(T w, T h) : Width(w), Height(h) {}
};

template <class T>
class Point {
public:
    T x, y;
    Point() {}
};

template <class T>
class Rect {
public:
    T x1, y1, x2, y2;
    Rect() : x1(0), y1(0), x2(0), y2(0) {}
    void SetRect(T l, T t, const Size<T>& sz) { x1 = l; y1 = t; x2 = l + sz.Width; y2 = t + sz.Height; }
};

class Color {
public:
    unsigned int Raw;
    Color() {}
    Color(unsigned int c) : Raw(c) {}
    Color& operator=(unsigned int c) { Raw = c; return *this; }
};

namespace Text {

template <class T>
class __declspec(align(16)) CachedValue {
public:
    T Value;
    unsigned short FormatCounter;
    CachedValue() : FormatCounter(0) {}
};

class __declspec(novtable) EditorKitBase : public RefCountImpl {
};

class DocView : public RefCountImpl {
public:
    char pad[0xd8 - 0x10];
    Ptr<EditorKitBase> pEditorKit;
    void SetEditorKit(EditorKitBase* p) { pEditorKit = p; }
};

} // namespace Text
} // namespace Render

namespace GFx {
class Clipboard : public RefCountImpl {};
class TextKeyMap : public RefCountImpl {};
namespace Text {
class CompositionString : public RefCountImpl {};

class __declspec(novtable) EditorKit : public Scaleform::Render::Text::EditorKitBase {
public:
    struct RestrictParams;
    Ptr<Render::Text::DocView> pDocView;
    Ptr<Clipboard> pClipboard;
    Ptr<TextKeyMap> pKeyMap;
    Ptr<CompositionString> pComposStr;
    AutoPtr<RestrictParams> pRestrict;
    unsigned __int64 CursorPos;
    Render::Color CursorColor;
    int SelectPos;
    Render::Text::CachedValue<Render::Rect<float> > CursorRect;
    double CursorTimer;
    double LastAdvanceTime;
    float LastHorizCursorPos;
    Render::Point<float> LastMousePos;
    unsigned long LastClickTime;
    unsigned long ActiveSelectionBkColor;
    unsigned long ActiveSelectionTextColor;
    unsigned long InactiveSelectionBkColor;
    unsigned long InactiveSelectionTextColor;
    unsigned short Flags;

    EditorKit(Render::Text::DocView* pdocview);
};

// src: PC_PDB_2019 0x1423ec540
EditorKit::EditorKit(Render::Text::DocView* pdocview)
    : pDocView(pdocview)
{
    Flags = 0;
    CursorTimer = 0;
    CursorPos = 0;
    CursorColor = 0xFF000000;
    LastAdvanceTime = 0;
    LastHorizCursorPos = -1;
    LastClickTime = 0;
    CursorRect.Value.SetRect(0, 0, Render::Size<float>(0, 0));
    ActiveSelectionBkColor = 0xFF000000;
    ActiveSelectionTextColor = 0xFFFFFFFF;
    InactiveSelectionBkColor = 0xFF808080;
    InactiveSelectionTextColor = 0xFFFFFFFF;
    pdocview->SetEditorKit(this);
}
} // namespace Text
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_Text_EditorKit_ctor

// @f4 0x1423ed5a0  Scaleform/gfx/text/Text_EditorKit.cpp:184
#pragma push_macro("GFX_TEXT_GUTTER")
namespace ns_Scaleform_GFx_Text_EditorKit_CalcCursorRectInLineBuffer {
// src: Scaleform GFx 4.3.28, Src/GFx/Text/Text_EditorKit.cpp, EditorKit::CalcCursorRectInLineBuffer
// src: PC_PDB_2019 0x1423ed5a0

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
    unsigned GetLength() const   { return (LenAndFontSize >> 12) & 0xF; }
    bool IsComposStrGlyph() const  { return (Flags & 0x0004) != 0; }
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
    void UpdateDesc();
    void Scaleform_Render_Text_LineBuffer_GlyphIterator_operator_inc();
    GlyphIterator(void* pglyphs, unsigned glyphsCount, FormatDataEntry* pfmtData) :
        ColorV(0), OrigColor(0), UnderlineColor(0), SelectionColor(0), pFontHandle(0), pImage(0), UnderlineStyle(0),
        Delta(0)
    {
        pGlyphs         = reinterpret_cast<GlyphEntry*>(pglyphs);
        pEndGlyphs      = pGlyphs + glyphsCount;
        pNextFormatData = pfmtData;
        UpdateDesc();
    }
    ~GlyphIterator()
    {
        if (pImage) pImage->Scaleform_RefCountNTSImpl_Release();
        if (pFontHandle) pFontHandle->Scaleform_RefCountImpl_Release();
    }
    bool         IsFinished() const { return !pGlyphs || pGlyphs >= pEndGlyphs; }
    Font*        GetFont()  const { return (pFontHandle) ? pFontHandle->GetFont() : 0; }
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
    int  GetOffsetY() const { return OffsetY; }
    int  GetHeight() const { return int(Height); }
    int  GetOffsetX() const { return OffsetX; }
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
    int  GetOffsetY() const { return OffsetY; }
    int  GetHeight() const { return int(Height); }
    int  GetOffsetX() const { return OffsetX; }
};

class Line
{
public:
    enum Alignment { Align_Left, Align_Right, Align_Center, Align_Justify };
private:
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
    FormatDataEntry* GetFormatData() const;
    float GetBaseLineOffset() const         { return (IsData8()) ? Data8.GetBaseLineOffset() : Data32.GetBaseLineOffset(); }
    int  GetOffsetY() const { return (IsData8()) ? Data8.GetOffsetY() : Data32.GetOffsetY(); }
    Alignment GetAlignment() const { return (Alignment)((MemSize >> 27) & 3); }
    int  GetHeight() const { return (IsData8()) ? Data8.GetHeight() : Data32.GetHeight(); }
    int  GetOffsetX() const { return (IsData8()) ? Data8.GetOffsetX() : Data32.GetOffsetX(); }
    GlyphIterator Begin() const { return GlyphIterator(GetGlyphs(), GetNumGlyphs(), GetFormatData()); }
};

class LineBuffer
{
public:
    Line& operator [] (UPInt index) const { return *Lines[index]; }
    Line** Lines;
    UPInt  LinesSize;
};

class DocView
{
public:
    bool ForceReformat();
    unsigned GetLineIndexOfChar(UPInt charIndex);
    const LineBuffer& GetLineBuffer() const { return mLineBuffer; }
private:
    char        pad0[80];
    LineBuffer  mLineBuffer;
};

} } }

namespace Scaleform { namespace GFx { namespace Text {

using namespace Scaleform::Render::Text;

template<class T> class Ptr
{
public:
    T* operator -> () const { return pObject; }
    T* pObject;
};

class EditorKitBase
{
public:
    virtual ~EditorKitBase();
    char pad[8];
};

class EditorKit : public EditorKitBase
{
public:
    bool CalcCursorRectInLineBuffer(UPInt charIndex, RectF* pcursorRect, unsigned* plineIndex, unsigned* pglyphIndex,
                                    bool avoidComposStr, Line::Alignment* plineAlignment);
private:
    Ptr<DocView> pDocView;
};

bool EditorKit::CalcCursorRectInLineBuffer
(UPInt charIndex, RectF* pcursorRect, unsigned* plineIndex, unsigned* pglyphIndex, bool avoidComposStr,
 Line::Alignment* plineAlignment)
{
    pDocView->ForceReformat();
    unsigned lineIndex = pDocView->GetLineIndexOfChar(charIndex);

    if (lineIndex != ~0u)
    {
        const Line& line = pDocView->GetLineBuffer()[lineIndex];
        if (plineAlignment)
            *plineAlignment = line.GetAlignment();

        UPInt posInLine = charIndex - line.GetTextPos();
        int   xoffset = 0;

        GlyphIterator git = line.Begin();
        unsigned nGlyph = 0;

        for(;!git.IsFinished(); ++git)
        {
            const GlyphEntry& ge = git.GetGlyph();
            if (ge.GetLength() != 0 || ge.IsNewLineChar())
                break;
            xoffset += ge.GetAdvance();
            ++nGlyph;
        }
        for(unsigned i = 0;i < posInLine && !git.IsFinished(); ++git)
        {
            const GlyphEntry& ge = git.GetGlyph();
            xoffset += ge.GetAdvance();

            if (!avoidComposStr || !ge.IsComposStrGlyph())
                i += ge.GetLength();
            ++nGlyph;
        }
        float w = 0;
        if (!git.IsFinished())
        {
            w = float(git.GetGlyph().GetAdvance());
        }
        pcursorRect->x1 = line.GetOffsetX() + float(xoffset);
        pcursorRect->y1  = float(line.GetOffsetY());
        pcursorRect->x2  = pcursorRect->x1 + w;
        pcursorRect->y2 = pcursorRect->y1  + line.GetHeight();
        if (plineIndex)
            *plineIndex = lineIndex;
        if (pglyphIndex)
            *pglyphIndex = nGlyph;
        return true;
    }
    return false;
}

} } }
}   // namespace ns_Scaleform_GFx_Text_EditorKit_CalcCursorRectInLineBuffer
#pragma pop_macro("GFX_TEXT_GUTTER")

// @f4 0x1423ee670  Scaleform/gfx/text/Text_EditorKit.cpp:257
namespace ns_Scaleform_GFx_Text_EditorKit_GetGlyphEntryAtIndex {
// src: Scaleform GFx 4.3.28, Src/GFx/Text/Text_EditorKit.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1423ee670
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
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
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
public:
     void    Release();
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
     void    Release() const;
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
protected:
    C   *pObject;
public:
    inline Ptr() : pObject(0)
    { }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline C* operator -> ()  const        { return pObject; }
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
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
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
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
    inline Color(UInt32 raw32)                                                { SetColor(raw32); }
    inline void            SetColor(UInt32 raw)                                { Raw = raw; }
};
}}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
};
template<class C, class HashF>
class HashsetNodeEntry
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashDH
    : public Hash<C, U, HashF, AllocatorDH<C, SID>, HashNode, Entry,
                HashSetDH<HashNode, typename HashNode::NodeHashF,
                    typename HashNode::NodeAltHashF, SID, Entry> >
{
};
}
namespace Scaleform {
namespace Render {
namespace Text {
class FontHandle : public RefCountBase<FontHandle, StatRender_Text_Mem>
{
protected:
    friend class FontManagerBase;
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
struct ImageDesc : public RefCountBaseNTS<ImageDesc, StatRender_Text_Mem>
{
};
class TextFormat : public NewOverrideBase<StatRender_Text_Mem>
{
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class StyledText : public RefCountBaseNTS<StyledText, StatRender_Text_Mem>
{
};
}}}
namespace Scaleform { namespace Render {
class TextLayout : public RefCountBase<TextLayout, StatRender_Text_Mem>
{
};
}}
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
class HighlighterPosIterator
{
    const Highlighter*  pManager;
    UPInt               CurAdjStartPos;
    UPInt               NumGlyphs;
    HighlightDesc       CurDesc;
public:
    HighlighterPosIterator() { CurAdjStartPos = NumGlyphs = 0; }
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
struct LineBufferGeometry
{
    RectF       VisibleRect;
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
    public:
        unsigned GetLength() const   { return (LenAndFontSize >> Shift_Length) & Mask_Length; }
        bool IsNewLineChar() const  { return (Flags & Flags_NewLineChar) != 0; }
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
        HighlightInfo::UnderlineStyle UnderlineStyle;
        unsigned                Delta;
        void UpdateDesc();
    public:
        GlyphIterator(void* pglyphs, unsigned glyphsCount, FormatDataEntry* pfmtData) :
            ColorV(0), OrigColor(0), UnderlineColor(0), SelectionColor(0), UnderlineStyle(HighlightInfo::Underline_None),
            Delta(0)
        {
            pGlyphs         = reinterpret_cast<GlyphEntry*>(pglyphs);
            pEndGlyphs      = pGlyphs + glyphsCount;
            pNextFormatData = pfmtData;
            UpdateDesc();
        }
        bool                IsFinished() const { return !pGlyphs || pGlyphs >= pEndGlyphs; }
        void                operator++();
        GlyphEntry&         GetGlyph() const { return *pGlyphs; }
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
        static unsigned GetLineStructSize()
        {
            struct _a { UInt32 b; UInt16 a; };
            return sizeof(LineData32) - (sizeof(_a) - (sizeof(UInt32) + sizeof(UInt16)));
        }
        unsigned GetTextPos() const         { return TextPos; }
        unsigned GetNumGlyphs() const       { return GlyphsCount; }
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
        enum
        {
            Mask_TextPos = 0xFFFFFFu,
            Shift_TextPos = 0,
            Mask_TextLength = 0xFF,
            Shift_TextLength = 24
        };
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
        unsigned GetNumGlyphs() const { return GlyphsCount; }
        GlyphEntry* GetGlyphs() const { return reinterpret_cast<GlyphEntry*>(((UByte*)this) + GetLineStructSize()); }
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
        unsigned GetTextPos() const      { return (IsData8()) ? Data8.GetTextPos() : Data32.GetTextPos(); }
        unsigned GetNumGlyphs() const      { return (IsData8()) ? Data8.GetNumGlyphs() : Data32.GetNumGlyphs(); }
        GlyphEntry* GetGlyphs() const { return (IsData8()) ? Data8.GetGlyphs() : Data32.GetGlyphs(); }
        FormatDataEntry* GetFormatData() const;
        GlyphIterator Begin() const { return GlyphIterator(GetGlyphs(), GetNumGlyphs(), GetFormatData()); }
    };
public:
    const Line*     GetLine(unsigned lineIdx) const;
public:
    LineBufferGeometry      Geom;
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class CompositionStringBase : public RefCountBase<CompositionStringBase, StatRender_Text_Mem>
{
};
class EditorKitBase : public RefCountBase<EditorKitBase, StatRender_Text_Mem>
{
};
class DocView : public RefCountBase<DocView, StatRender_Text_Mem>
{
public:
    class DocumentListener : public RefCountBaseNTS<DocumentListener, StatRender_Text_Mem>
    {
    };
    struct ImageSubstitutor : public NewOverrideBase<StatRender_Text_Mem>
    {
    };
public:
    unsigned GetLineIndexOfChar(UPInt indexOfChar);
public:
    const LineBuffer& GetLineBuffer() const { return mLineBuffer; }
    class DocumentText : public StyledText
    {
    };
protected:
    Ptr<DocumentText>       pDocument;
    Ptr<FontManagerBase>    pFontManager;
    Ptr<DocumentListener>   pDocumentListener;
    struct HighlightDescLoc : public NewOverrideBase<StatRender_Text_Mem>
    {
    } *pHighlight;
    ImageSubstitutor*       pImageSubstitutor;
    UPInt                   BeginSelection, EndSelection;
    Text::LineBuffer        mLineBuffer;
};
}}}
namespace Scaleform {
namespace GFx {
namespace Text {
using namespace Render::Text;
class EditorKit : public Render::Text::EditorKitBase
{
protected:
    Ptr<DocView>        pDocView;
    const LineBuffer::GlyphEntry* GetGlyphEntryAtIndex(UPInt charIndex, UPInt* ptextPos);
};
}}}
namespace Scaleform { namespace GFx { namespace Text {
const LineBuffer::GlyphEntry* EditorKit::GetGlyphEntryAtIndex(UPInt charIndex, UPInt* ptextPos)
{
    unsigned lineIndex = pDocView->GetLineIndexOfChar(charIndex);
    if (lineIndex != ~0u)
    {
        const LineBuffer::Line* pline = pDocView->GetLineBuffer().GetLine(lineIndex);
        if (!pline)
            return 0;
        unsigned textPos   = pline->GetTextPos();
        UPInt    posInLine = charIndex - textPos;
        LineBuffer::GlyphIterator git = pline->Begin();
        const LineBuffer::GlyphEntry* pge = 0;
        for(;!git.IsFinished(); ++git)
        {
            const LineBuffer::GlyphEntry& ge = git.GetGlyph();
            if (ge.GetLength() != 0 || ge.IsNewLineChar())
                break;
        }
        unsigned prevLen = 0;
        for(unsigned i = 0; i <= posInLine; ++git)
        {
            textPos += prevLen;
            if (git.IsFinished())
                break;
            pge = &git.GetGlyph();
            prevLen = pge->GetLength();
            i += prevLen;
        }
        if (ptextPos)
            *ptextPos = textPos;
        return pge;
    }
    return 0;
}
}}}
}   // namespace ns_Scaleform_GFx_Text_EditorKit_GetGlyphEntryAtIndex

// @f4 0x1423efe00  Scaleform/gfx/text/Text_EditorKit.cpp:1419
namespace ns_Scaleform_GFx_Text_EditorKit_ParseRestrict {
// src: PC_PDB_2019 0x1423efe00 (function name, class names)
// src: PDB 1.10.155 (members, parameter and helper names, layouts, virtual slots, local pstr)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, constructor)
    struct AllocInfo
    {
        AllocInfo(unsigned int statId, const char*, unsigned int) : StatId(statId) {}

        unsigned int StatId;
    };

    class SysAllocPaged;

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
        virtual void* Realloc(void* memory, size_t newSize) = 0;
        virtual void Free(void* memory) = 0;
        virtual void* AllocAutoHeap(const void* address, size_t size, const AllocInfo* info) = 0;
        virtual void* AllocAutoHeap(const void* address, size_t size, size_t align, const AllocInfo* info) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (AllocAutoHeap)
    class Memory
    {
    public:
        static void* AllocAutoHeap(const void* address, size_t size, const AllocInfo& info)
        {
            return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(address, size, &info);
        }
    };

    // src: PDB 1.10.155 (type of the address argument of operator new)
    struct MemAddressStub
    {
    };

    // src: PDB 1.10.155 (operator new next to an address)
    template <int Id>
    class NewOverrideBase
    {
    public:
        static void* operator new(unsigned __int64 size, MemAddressStub* address)
        {
            return Memory::AllocAutoHeap(address, size, AllocInfo(Id, 0, 0));
        }
        static void operator delete(void* memory, MemAddressStub* address);
        static void operator delete(void* memory);
    };

    // src: PDB 1.10.155 (member, constructor)
    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (members, constructor, GetSize)
    template <class T, int Id = 2, class Sizing = ArrayDefaultPolicy>
    class ArrayLH
    {
    public:
        ArrayLH() : Data(0), Size(0) {}

        unsigned __int64 GetSize() const { return Size; }

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (members, SetRange)
    class Range
    {
    public:
        Range(__int64 index, unsigned __int64 length) { SetRange(index, length); }

        void SetRange(__int64 index, unsigned __int64 length)
        {
            Index = index;
            Length = length;
        }

        __int64 Index;
        unsigned __int64 Length;
    };

    // src: PDB 1.10.155 (base, member, constructor)
    template <class T>
    class RangeData : public Range
    {
    public:
        RangeData(__int64 index, unsigned __int64 length, const T& data) : Range(index, length), Data(data) {}

        T Data;
    };

    // src: PDB 1.10.155 (member, Count, SetRange, ClearRange)
    template <class T, class ArrayType>
    class RangeDataArray
    {
    public:
        unsigned __int64 Count() const { return Ranges.GetSize(); }

        void SetRange(__int64 index, unsigned __int64 length, const T& data)
        {
            SetRange(RangeData<T>(index, length, data));
        }
        void SetRange(const RangeData<T>& range);
        void ClearRange(__int64 index, unsigned __int64 length);

        ArrayType Ranges;
    };

    // src: PDB 1.10.155 (constructor, size)
    class StringLH
    {
    public:
        StringLH();
        ~StringLH();

        uint8_t unknown000[0x8];
    };

    // src: PDB 1.10.155 (members, assignment from a pointer, operator bool)
    template <class Elem>
    class AutoPtr
    {
    public:
        AutoPtr& operator=(Elem* p);
        Elem* operator->() const { return pObject; }
        operator bool() const { return pObject != 0; }

        Elem* pObject;
        bool Owner;
    };

    // src: PDB 1.10.155 (DecodeNextChar_Advance0, DecodeNextChar)
    namespace UTF8Util
    {
        unsigned long DecodeNextChar_Advance0(const char** cursor);

        inline unsigned long DecodeNextChar(const char** cursor)
        {
            unsigned long decoded = DecodeNextChar_Advance0(cursor);
            if (decoded == 0)
            {
                (*cursor)--;
            }
            return decoded;
        }
    }

    namespace GFx
    {
        namespace Text
        {
            // src: PDB 1.10.155 (members, RestrictParams layout, ParseRestrict)
            class EditorKit
            {
            public:
                struct RestrictParams : public NewOverrideBase<325>
                {
                    RangeDataArray<void*, ArrayLH<RangeData<void*> > > RestrictRanges;
                    StringLH RestrictString;
                };

                bool ParseRestrict(const char* restrStr, unsigned __int64 restrStrLen);

                uint8_t unknown000[0x30];
                AutoPtr<RestrictParams> pRestrict;
            };

            bool EditorKit::ParseRestrict(const char* restrStr, unsigned __int64 restrStrLen)
            {
                if (!(pRestrict = new (reinterpret_cast<MemAddressStub*>(this)) RestrictParams()))
                {
                    return false;
                }
                void* noData = 0;

                const char* pstr = restrStr;
                bool excluding = false;
                const char* end = pstr + restrStrLen;
                unsigned long rangeStart = 0;
                unsigned long lastChar = 0;
                while (pstr < end)
                {
                    unsigned long c = UTF8Util::DecodeNextChar(&pstr);
                    if (c == '^')
                    {
                        excluding = !excluding;
                        continue;
                    }
                    else if (c == '\\')
                    {
                        if (pstr >= end)
                        {
                            break;
                        }
                        c = UTF8Util::DecodeNextChar(&pstr);
                    }
                    else if (c == '-')
                    {
                        rangeStart = lastChar;
                        continue;
                    }

                    if (!rangeStart)
                    {
                        rangeStart = c;
                    }
                    if (c < rangeStart)
                    {
                        c = rangeStart;
                    }

                    if (!excluding)
                    {
                        pRestrict->RestrictRanges.SetRange(static_cast<__int64>(rangeStart), c - rangeStart + 1, noData);
                    }
                    else
                    {
                        if (pRestrict->RestrictRanges.Count() == 0)
                        {
                            pRestrict->RestrictRanges.SetRange(0, 0x10000, noData);
                        }
                        pRestrict->RestrictRanges.ClearRange(static_cast<__int64>(rangeStart), c - rangeStart + 1);
                    }

                    lastChar = c;
                    rangeStart = 0;
                }
                return true;
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_Text_EditorKit_ParseRestrict

// @f4 0x1423effd0  Scaleform/gfx/text/Text_EditorKit.cpp:1216
namespace ns_Scaleform_GFx_Text_EditorKit_PasteFromClipboard {
// src: PC_PDB_2019 0x1423effd0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct and member names, layouts and virtual slots of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class MemoryHeap, the virtual slot at +0x60 is the heap's free; every slot is named by its vtable offset)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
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
        virtual void* unknown058(void*, size_t) = 0;
        virtual void unknown060(void*) = 0;
    };

    // The library's global heap pointer has no name in the shared map.
    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

    // src: PDB 1.10.155 (the library's atomic layers: AtomicOps over its union of the value and the raw word, then the raw 4-byte
    // operations; the pointer parameters are volatile where the PDB prototypes declare them, the members they take are volatile too).
    // Written after the Scaleform GFx 4.3 source, in our own words.
    typedef volatile long* InterlockTPtr;

    struct AtomicOpsRaw_4ByteImpl
    {
        static long ExchangeAdd_NoSync(volatile long* p, long val) { return _InterlockedExchangeAdd(p, val); }
    };
    template<class Impl> struct AtomicOpsRaw_DefImpl : public Impl
    {
    };
    template<int Bytes> struct AtomicOpsRaw;
    template<> struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
    {
    };
    // src: PDB 1.10.155 (class template, the exchange-add through the union of the value and the raw word)
    template <class T>
    class AtomicOps
    {
        typedef AtomicOpsRaw<sizeof(T)> Raw;
        union ValueAndRaw
        {
            T asValue;
            long asRaw;
        };

    public:
        static T ExchangeAdd_NoSync(volatile T* dest, T delta)
        {
            ValueAndRaw amount;
            amount.asValue = delta;
            amount.asRaw = Raw::ExchangeAdd_NoSync(reinterpret_cast<InterlockTPtr>(dest), amount.asRaw);
            return amount.asValue;
        }
    };

    // src: PDB 1.10.155 (class String: the destructor releases the shared data block, DataDesc with RefCount)
    class String
    {
    public:
        struct DataDesc
        {
            size_t Size;
            volatile long RefCount;
            char Data[1];

            void Release()
            {
                if ((AtomicOps<long>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                    Scaleform_Memory_pGlobalHeap->unknown060(this);
            }
        };

        ~String() { GetData()->Release(); }

        // the data pointer's low bits hold the heap type
        enum HeapType
        {
            HT_Global = 0,
            HT_Local = 1,
            HT_Dynamic = 2,
            HT_Mask = 3
        };

        typedef union
        {
            DataDesc* pData;
            size_t HeapTypeBits;
        } DataDescUnion;

        DataDesc* GetData() const
        {
            DataDescUnion word;

            word.pData = pData;
            word.HeapTypeBits = (word.HeapTypeBits & ~static_cast<size_t>(HT_Mask));
            return word.pData;
        }

        unsigned long GetCharAt(size_t index) const;

    private:
        union
        {
            DataDesc* pData;
            size_t HeapTypeBits;
        };
    };

    // src: PDB 1.10.155 (WStringBuffer: the text pointer, the length and the reserve header)
    class WStringBuffer
    {
    public:
        struct ReserveHeader
        {
            wchar_t* pBuffer;
            size_t Size;

            ReserveHeader() : pBuffer(0), Size(0) {}
        };

        WStringBuffer() : pText(0), Length(0) {}
        ~WStringBuffer();

        const wchar_t* ToWStr() const { return pText ? pText : L""; }
        size_t GetLength() const { return Length; }

        wchar_t* pText;
        size_t Length;
        ReserveHeader Reserved;
    };

    int SFtowupper(wchar_t charCode);
    int SFtowlower(wchar_t charCode);

    // src: PDB 1.10.155 (class RefCountNTSImpl: vptr and the non-atomic count; Release stays in the library)
    class RefCountNTSImpl
    {
    public:
        virtual ~RefCountNTSImpl();
        void AddRef() const { ++RefCount; }
        void Release() const;

        mutable unsigned RefCount;
    };

    // src: PDB 1.10.155 (class template Ptr: the smart pointer; built from a pointer it takes a reference)
    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(T* p) : pObject(p) { if (p) p->AddRef(); }
        ~Ptr() { if (pObject) pObject->Release(); }

        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }

        T* pObject;
    };

    // src: PDB 1.10.155 (class template AutoPtr: pointer and owner flag)
    template <class T>
    class AutoPtr
    {
    public:
        T* operator->() const { return pObject; }
        operator bool() const { return pObject != 0; }

        T* pObject;
        bool Owner;
    };

    // src: PDB 1.10.155 (struct RangeData and the array class the restrict ranges use: element array with data pointer, count, capacity)
    template <class T>
    class RangeData
    {
    public:
        __int64 Index;
        size_t Length;
        T Data;
    };
    struct ArrayDefaultPolicy
    {
        size_t Capacity;
    };
    template <class Item, int Tag, class PolicyType>
    class ArrayLH
    {
    public:
        size_t GetSize() const { return Size; }

        Item* Data;
        size_t Size;
        PolicyType Policy;
    };

    // src: PDB 1.10.155 (class template RangeDataArray: FindRangeIndex, Count, GetIteratorAt, and its Iterator)
    template <class Held, class Store>
    class RangeDataArray
    {
    public:
        size_t FindRangeIndex(__int64 index) const;

        size_t Count() const { return Ranges.GetSize(); }

        class Iterator
        {
        public:
            Iterator() : pArray(0), Index(-1) {}
            Iterator(RangeDataArray& array, size_t found) : pArray(&array), Index(0)
            {
                if ((__int64)found < 0)
                    Index = 0;
                else if (found >= array.Count())
                    Index = (__int64)array.Count() - 1;
                else
                    Index = (__int64)found;
            }

            bool IsFinished() const { return Index < 0 || (size_t)Index >= pArray->Count(); }

            RangeDataArray* pArray;
            __int64 Index;
        };

        Iterator GetIteratorAt(__int64 index);

        Store Ranges;
    };

    // src: PC_PDB_2019 0x1423ee860 (function name, parameter name; kept copy)
    // the library defines it after the class
    template <class Held, class Store>
    typename RangeDataArray<Held, Store>::Iterator RangeDataArray<Held, Store>::GetIteratorAt(__int64 index)
    {
        size_t found = FindRangeIndex(index);
        if (found != (size_t)-1)
            return Iterator(*this, found);
        return Iterator();
    }

    namespace Render
    {
        namespace Text
        {
            class EditorKitBase;

            // src: PDB 1.10.155 (class StyledText: reference counted text document; GetLength and GetText stay in the library)
            class StyledText : public RefCountNTSImpl
            {
            public:
                size_t GetLength() const;
                void GetText(WStringBuffer* pBuffer) const;

                unsigned char unknown010[0x38];
            };

            // src: PDB 1.10.155 (class DocView: the document, the listener and the edit commands)
            class DocView
            {
            public:
                class DocumentText : public StyledText
                {
                public:
                    unsigned char unknown048[8];
                };

                // src: PDB 1.10.155 (class DocumentListener: only the two editor hooks used here are named, the others by vtable offset)
                class DocumentListener
                {
                public:
                    virtual ~DocumentListener();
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
                    virtual bool Editor_OnInsertingText(EditorKitBase&, size_t, size_t, const wchar_t*);
                    virtual bool Editor_OnRemovingText(EditorKitBase&, size_t, size_t);
                };

                enum CommandType
                {
                    Cmd_InsertChar = 0,
                    Cmd_InsertPlainText = 1,
                    Cmd_InsertStyledText = 2,
                    Cmd_DeleteChar = 3,
                    Cmd_DeleteText = 4,
                    Cmd_ReplaceTextByChar = 5,
                    Cmd_ReplaceTextByPlainText = 6,
                    Cmd_ReplaceTextByStyledText = 7,
                    Cmd_BackspaceChar = 8
                };

                struct InsertStyledTextCommand
                {
                    size_t PosAt;
                    const StyledText* pText;

                    InsertStyledTextCommand(size_t at, const StyledText* ptext) : PosAt(at), pText(ptext) {}
                };
                struct ReplaceTextByStyledTextCommand
                {
                    size_t BeginPos;
                    size_t EndPos;
                    const StyledText* pText;

                    ReplaceTextByStyledTextCommand(size_t from, size_t to, const StyledText* ptext)
                        : BeginPos(from), EndPos(to), pText(ptext) {}
                };
                struct InsertPlainTextCommand
                {
                    size_t PosAt;
                    const wchar_t* pStr;
                    size_t Length;

                    InsertPlainTextCommand(size_t at, const wchar_t* chars, size_t length) : PosAt(at), pStr(chars), Length(length) {}
                };
                struct ReplaceTextByPlainTextCommand
                {
                    size_t BeginPos;
                    size_t EndPos;
                    const wchar_t* pStr;
                    size_t Length;

                    ReplaceTextByPlainTextCommand(size_t from, size_t to, const wchar_t* chars, size_t length)
                        : BeginPos(from), EndPos(to), pStr(chars), Length(length) {}
                };
                struct DeleteCharCommand
                {
                    size_t PosAt;

                    DeleteCharCommand(size_t at) : PosAt(at) {}
                };
                struct ReplaceTextByCharCommand
                {
                    size_t BeginPos;
                    size_t EndPos;
                    wchar_t CharCode;

                    ReplaceTextByCharCommand(size_t from, size_t to, wchar_t charCode)
                        : BeginPos(from), EndPos(to), CharCode(charCode) {}
                };

                size_t EditCommand(CommandType, const void*);
                String GetText() const;

                unsigned char unknown000[0x10];
                Ptr<DocumentText> pDocument;            // +0x10
                unsigned char unknown018[8];
                Ptr<DocumentListener> pDocumentListener; // +0x20
            };

            // src: PDB 1.10.155 (class EditorKitBase: vptr, count; the slot at 0x10 is named, the others by offset)
            class EditorKitBase
            {
            public:
                virtual ~EditorKitBase();
                virtual void unknown008() = 0;
                virtual bool IsReadOnly() const = 0;

                unsigned char unknown008b[8];
            };
        }
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (class Clipboard: the plain and styled text getters; the other slots by offset)
        class Clipboard
        {
        public:
            virtual ~Clipboard();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual const WStringBuffer& GetText();
            virtual Render::Text::StyledText* GetStyledText();
            virtual bool ContainsRichText() const;
        };

        namespace Text
        {
            // src: PDB 1.10.155 (class EditorKit: the document, the clipboard, the restrict parameters and the flags)
            class EditorKit : public Render::Text::EditorKitBase
            {
            public:
                struct RestrictParams
                {
                    RangeDataArray<void*, ArrayLH<RangeData<void*>, 2, ArrayDefaultPolicy> > RestrictRanges;
                    unsigned char unknown018[8];
                };

                void ClearShiftPressed() { Flags &= ~0x40; }
                bool CheckRestrict(wchar_t wcharCode) const;
                size_t PasteFromClipboard(size_t startPos, size_t endPos, bool useRichClipboard);

                Ptr<Render::Text::DocView> pDocView;    // +0x10
                Ptr<Clipboard> pClipboard;              // +0x18
                unsigned char unknown020[0x10];
                AutoPtr<RestrictParams> pRestrict;      // +0x30
                unsigned char unknown040[0x60];
                unsigned short Flags;                   // +0xa0
            };

            // src: PC_PDB_2019 0x1423eda20
            // @f4-second-body 0x1423eda20
            bool EditorKit::CheckRestrict(wchar_t wcharCode) const
            {
                if (pRestrict)
                    return !pRestrict->RestrictRanges.GetIteratorAt(wcharCode).IsFinished();
                return true;
            }

            size_t EditorKit::PasteFromClipboard(size_t startPos, size_t endPos, bool useRichClipboard)
            {
                size_t pastedEnd = (size_t)-1;
                if (!IsReadOnly() && pClipboard)
                {
                    if (endPos < startPos)
                    {
                        size_t saved = endPos;
                        endPos = startPos;
                        startPos = saved;
                    }

                    if (useRichClipboard && pClipboard->ContainsRichText())
                    {
                        Ptr<Render::Text::StyledText> richText = pClipboard->GetStyledText();
                        if (richText && richText->GetLength() != 0)
                        {
                            ClearShiftPressed();
                            if (startPos == endPos)
                            {
                                if (pDocView->pDocumentListener)
                                {
                                    WStringBuffer buf;
                                    richText->GetText(&buf);
                                    if (!pDocView->pDocumentListener->Editor_OnInsertingText(*this, startPos, buf.GetLength(), buf.ToWStr()))
                                        return (size_t)-1;
                                }
                                Render::Text::DocView::InsertStyledTextCommand cmd(startPos, richText);
                                pastedEnd = startPos + pDocView->EditCommand(Render::Text::DocView::Cmd_InsertStyledText, &cmd);
                            }
                            else
                            {
                                if (pDocView->pDocumentListener)
                                {
                                    WStringBuffer buf;
                                    richText->GetText(&buf);
                                    if (!pDocView->pDocumentListener->Editor_OnRemovingText(*this, startPos, endPos - startPos)
                                        || !pDocView->pDocumentListener->Editor_OnInsertingText(*this, startPos, buf.GetLength(), buf.ToWStr()))
                                        return (size_t)-1;
                                }
                                Render::Text::DocView::ReplaceTextByStyledTextCommand cmd(startPos, endPos, richText);
                                pastedEnd = startPos + pDocView->EditCommand(Render::Text::DocView::Cmd_ReplaceTextByStyledText, &cmd);
                            }
                        }
                    }
                    else
                    {
                        const WStringBuffer& text = pClipboard->GetText();
                        if (text.GetLength() > 0)
                        {
                            ClearShiftPressed();
                            if (startPos == endPos)
                            {
                                if (pDocView->pDocumentListener
                                    && !pDocView->pDocumentListener->Editor_OnInsertingText(*this, startPos, text.GetLength(), text.ToWStr()))
                                    return (size_t)-1;
                                Render::Text::DocView::InsertPlainTextCommand cmd(startPos, text.ToWStr(), text.GetLength());
                                pastedEnd = startPos + pDocView->EditCommand(Render::Text::DocView::Cmd_InsertPlainText, &cmd);
                            }
                            else
                            {
                                if (pDocView->pDocumentListener
                                    && (!pDocView->pDocumentListener->Editor_OnRemovingText(*this, startPos, endPos - startPos)
                                        || !pDocView->pDocumentListener->Editor_OnInsertingText(*this, startPos, text.GetLength(), text.ToWStr())))
                                    return (size_t)-1;
                                Render::Text::DocView::ReplaceTextByPlainTextCommand cmd(startPos, endPos, text.ToWStr(), text.GetLength());
                                pastedEnd = startPos + pDocView->EditCommand(Render::Text::DocView::Cmd_ReplaceTextByPlainText, &cmd);
                            }
                        }
                    }

                    if (pRestrict)
                    {
                        size_t docLength = pDocView->pDocument->GetLength();
                        String s = pDocView->GetText();
                        for (size_t charIndex = 0, docPos = 0; charIndex < docLength; ++charIndex, ++docPos)
                        {
                            unsigned long code = s.GetCharAt(charIndex);
                            if (!CheckRestrict((wchar_t)code))
                            {
                                int upperCode = SFtowupper((wchar_t)code);
                                int lowerCode = SFtowlower((wchar_t)code);
                                int substitute = (code != (unsigned long)upperCode) ? upperCode : lowerCode;
                                if (CheckRestrict((wchar_t)substitute))
                                {
                                    Render::Text::DocView::ReplaceTextByCharCommand cmd(docPos, docPos + 1, (wchar_t)substitute);
                                    pDocView->EditCommand(Render::Text::DocView::Cmd_ReplaceTextByChar, &cmd);
                                }
                                else
                                {
                                    Render::Text::DocView::DeleteCharCommand cmd(docPos);
                                    pDocView->EditCommand(Render::Text::DocView::Cmd_DeleteChar, &cmd);
                                    --docPos;
                                }
                            }
                        }
                    }
                }

                return pastedEnd;
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_Text_EditorKit_PasteFromClipboard
