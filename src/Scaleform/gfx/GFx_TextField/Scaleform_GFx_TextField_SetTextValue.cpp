#include "f4_common.h"
#include <string.h>
#include <new>

// src: PC_PDB_2019 0x142299a50 (function name, parameter names, the locals translateInfo, txtFmt, paraFmt, imageInfoArray, ptextFmt and pparaFmt)
// src: PDB 1.10.155 (class, struct, member and layout names of the stand-in types; the gaps and virtual slots are named by offset)
namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void AddRef();
    virtual void Release();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void Free(void* p);
    virtual void unknown068();
    virtual void unknown070();
    virtual MemoryHeap* GetAllocHeap(const void* ptr);
};

// The library's global heap pointer has no name in the shared map.
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

class Memory
{
public:
    static MemoryHeap* GetHeapByAddress(const void* ptr) { return Scaleform_Memory_pGlobalHeap->GetAllocHeap(ptr); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <int Tag>
class NewOverrideBase
{
};

class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

    volatile int RefCount;
};

class RefCountImpl : public RefCountImplCore
{
public:
    virtual ~RefCountImpl();

    void Release();
};

class RefCountNTSImplCore
{
public:
    virtual ~RefCountNTSImplCore();

    int RefCount;
};

class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
    virtual ~RefCountNTSImpl();

    void AddRef() const { const_cast<RefCountNTSImpl*>(this)->RefCount++; }
    void Release() const;
};

template <class ParentT, int Tag>
class RefCountBaseStatImpl : public ParentT
{
public:
    virtual ~RefCountBaseStatImpl();
};

template <class OwnerT, int Tag>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Tag>
{
public:
    virtual ~RefCountBase();
};

template <class OwnerT, int Tag>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Tag>
{
public:
    virtual ~RefCountBaseNTS();
};

template <class Obj>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    Ptr(Obj& robj) : pObject(&robj) {}
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    operator Obj*() const { return pObject; }
    Obj* operator->() const { return pObject; }
    Obj& operator*() const { return *pObject; }
    Obj* GetPtr() const { return pObject; }

    Obj* pObject;
};

template <class Obj>
class AutoPtr
{
public:
    Obj* operator->() const { return pObject; }
    operator Obj*() const { return pObject; }

    Obj* pObject;
};

class String
{
public:
    struct DataDesc
    {
        UPInt Size;
        volatile long RefCount;
        char Data[1];
    };

    union
    {
        DataDesc* pData;
        UPInt HeapTypeBits;
    };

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
        UPInt HeapTypeBits;
    } DataDescUnion;

    DataDesc* GetData() const
    {
        DataDescUnion u;
        u.pData = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~static_cast<UPInt>(HT_Mask));
        return u.pData;
    }
    const char* ToCStr() const { return GetData()->Data; }
    operator const char*() const { return ToCStr(); }

    void operator=(const char* str);
    bool operator==(const char* str) const { return strcmp(ToCStr(), str) == 0; }
};

class StringLH : public String
{
public:
    void operator=(const char* str) { String::operator=(str); }
};

class StringDH : public String
{
public:
    MemoryHeap* pHeap;
};

class WStringBuffer
{
public:
    struct ReserveHeader
    {
        wchar_t* pBuffer;
        UPInt Size;

        ReserveHeader() : pBuffer(0), Size(0) {}
        ReserveHeader(wchar_t* pbuffer, UPInt size) : pBuffer(pbuffer), Size(size) {}
        ReserveHeader(const ReserveHeader& other) : pBuffer(other.pBuffer), Size(other.Size) {}
    };

    template <unsigned int Count>
    struct Reserve : public ReserveHeader
    {
        wchar_t Buffer[Count];
        Reserve() : ReserveHeader(Buffer, Count) {}
    };

    WStringBuffer(const ReserveHeader& reserve) : pText(reserve.pBuffer), Length(0), Reserved(reserve) {}
    ~WStringBuffer();

    bool Resize(UPInt size);
    const wchar_t* ToWStr() const { return (pText != 0) ? pText : L""; }
    wchar_t* GetBuffer() const { return pText; }
    void StripTrailingNewLines();

    wchar_t* pText;
    UPInt Length;
    ReserveHeader Reserved;
};

namespace UTF8Util
{
SPInt GetLength(const char* putf8str, SPInt size = -1);
UPInt DecodeString(wchar_t* pbuff, const char* putf8str, SPInt bytesLen = -1);
}

struct ArrayDefaultPolicy
{
    UPInt Capacity;
};

template <class T>
class ConstructorMov
{
public:
    static void Construct(void* p) { ::new (p) T; }
    static void ConstructArray(void* p, UPInt count)
    {
        T* pdata = static_cast<T*>(p);
        for (UPInt i = 0; i < count; ++i)
            Construct(pdata + i);
    }
    static void DestructArray(T* pdata, UPInt count);
};

template <int Tag>
struct AllocatorBaseGH
{
};

template <int Tag>
struct AllocatorBaseDH
{
    static void Free(void* p) { Memory::Free(p); }
};

template <class T, int Tag>
struct AllocatorGH : public AllocatorBaseGH<Tag>, public ConstructorMov<T>
{
};

template <class T, int Tag>
struct AllocatorDH : public AllocatorBaseDH<Tag>, public ConstructorMov<T>
{
};

template <class T, class Alloc, class Policy>
class ArrayDataBase
{
public:
    ~ArrayDataBase()
    {
        Alloc::DestructArray(Data, Size);
        Alloc::Free(Data);
    }

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;
    UPInt Size;
    Policy Pol;
};

template <class T, class Alloc, class Policy>
class ArrayData : public ArrayDataBase<T, Alloc, Policy>
{
public:
    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        this->ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Alloc::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
};

template <class T, int Tag, class Policy>
class ArrayDataDH : public ArrayDataBase<T, AllocatorDH<T, Tag>, Policy>
{
public:
    ArrayDataDH(MemoryHeap* pheap)
    {
        this->Data = 0;
        this->Size = 0;
        this->Pol.Capacity = 0;
        pHeap = pheap;
    }

    const MemoryHeap* pHeap;
};

template <class Store>
class ArrayBase
{
public:
    ArrayBase(MemoryHeap* pheap) : Data(pheap) {}
    ArrayBase() {}
    UPInt GetSize() const { return Data.Size; }
    void Resize(UPInt newSize) { Data.Resize(newSize); }

    Store Data;
};

template <class T, int Tag, class Policy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, Tag, Policy> >
{
public:
    ArrayDH(MemoryHeap* pheap) : ArrayBase<ArrayDataDH<T, Tag, Policy> >(pheap) {}
};

template <class T, int Tag, class Policy>
class ArrayGH : public ArrayBase<ArrayData<T, AllocatorGH<T, Tag>, Policy> >
{
};

class Range
{
public:
    Range() : Index(0), Length(0) {}

    SPInt Index;
    UPInt Length;
};

template <class T>
class RangeData : public Range
{
public:
    RangeData() : Range() {}

    T Data;
};

template <class T>
class RangeDataArray
{
public:
    void RemoveAll() { Ranges.Resize(0); }

    ArrayGH<RangeData<T>, 2, ArrayDefaultPolicy> Ranges;
};

namespace Render
{
class Image;
class FilterSet;
class TreeNode
{
};

class TreeText : public TreeNode
{
public:
    void NotifyLayoutChanged();
};

namespace Text
{
class StyleManagerBase
{
};

class Allocator;
class HTMLImageTagDesc;
class FontHandle;

struct ImageDesc : public RefCountBaseNTS<ImageDesc, 74>
{
public:
    unsigned char gap0010[0x40];
};

class TextFormat : public NewOverrideBase<74>
{
public:
    TextFormat(MemoryHeap* pheap);
    ~TextFormat();

    TextFormat Merge(const TextFormat& fmt) const;
    TextFormat& operator=(const TextFormat& fmt);

    Allocator* pAllocator;
    unsigned int RefCount;
    StringDH FontList;
    StringDH Url;
    Ptr<HTMLImageTagDesc> pImageDesc;
    Ptr<FontHandle> pFontHandle;
    unsigned long ColorV;
    short LetterSpacing;
    unsigned short FontSize;
    unsigned char FormatFlags;
    unsigned short PresentMask;
};

class ParagraphFormat : public NewOverrideBase<74>
{
public:
    ParagraphFormat()
        : pAllocator(0), RefCount(1), pTabStops(0), BlockIndent(0), Indent(0), Leading(0), LeftMargin(0), RightMargin(0),
          PresentMask(0)
    {
    }
    ~ParagraphFormat();

    ParagraphFormat Merge(const ParagraphFormat& fmt) const;
    ParagraphFormat& operator=(const ParagraphFormat& fmt);

    Allocator* pAllocator;
    unsigned int RefCount;
    unsigned int* pTabStops;
    unsigned short BlockIndent;
    short Indent;
    short Leading;
    unsigned short LeftMargin;
    unsigned short RightMargin;
    unsigned short PresentMask;
};

class StyledText : public RefCountBaseNTS<StyledText, 74>
{
public:
    struct HTMLImageTagInfo : public NewOverrideBase<74>
    {
        Ptr<ImageDesc> pTextImageDesc;
        StringDH Url;
        StringDH Id;
        unsigned int Width;
        unsigned int Height;
        int VSpace;
        int HSpace;
        unsigned int ParaId;
        unsigned char Alignment;
    };

    typedef ArrayDH<HTMLImageTagInfo, 2, ArrayDefaultPolicy> HTMLImageTagInfoArray;

    void GetText(WStringBuffer* pbuff) const;
    UPInt GetLength() const;
    bool GetTextAndParagraphFormat(const TextFormat** pptextFmt, const ParagraphFormat** ppparaFmt, UPInt pos);
    void SetDefaultTextFormat(const TextFormat* ptextFmt);
    void SetDefaultParagraphFormat(const ParagraphFormat* pparaFmt);
    bool MayHaveUrl() const { return (RTFlags & 1) != 0; }
    const TextFormat* GetDefaultTextFormat() const { return pDefaultTextFormat; }
    const ParagraphFormat* GetDefaultParagraphFormat() const { return pDefaultParagraphFormat; }

    unsigned char gap0010[0x20];
    Ptr<ParagraphFormat> pDefaultParagraphFormat;
    Ptr<TextFormat> pDefaultTextFormat;
    unsigned char RTFlags;
};

class EditorKitBase
{
public:
    virtual ~EditorKitBase();
    virtual void unknown008();
    virtual bool IsReadOnly() const;
};

class DocView : public RefCountBase<DocView, 74>
{
public:
    void ParseHtml(const char* phtml, UPInt htmlLen, bool condenseWhite, StyledText::HTMLImageTagInfoArray* pimageInfoArray,
                   const StyleManagerBase* pstyleMgr, const TextFormat* ptxtFmt, const ParagraphFormat* pparaFmt);
    void ParseHtml(const wchar_t* phtml, UPInt htmlLen, bool condenseWhite, StyledText::HTMLImageTagInfoArray* pimageInfoArray,
                   const StyleManagerBase* pstyleMgr, const TextFormat* ptxtFmt, const ParagraphFormat* pparaFmt);

    StyledText* GetStyledText() const { return pDocument; }
    bool HasEditorKit() const { return pEditorKit.GetPtr() != 0; }
    bool MayHaveUrl() const { return pDocument->MayHaveUrl(); }
    UPInt GetLength() const { return pDocument->GetLength(); }

    Ptr<StyledText> pDocument;
    unsigned char gap0018[0xc0];
    Ptr<EditorKitBase> pEditorKit;
};
}
}

namespace GFx
{
class ResourceBinding;

class TextFieldDef
{
public:
    enum
    {
        Flags_ReadOnly = 0x8
    };

    bool IsReadOnly() const { return (Flags & Flags_ReadOnly) != 0; }

    unsigned char gap0000[0x80];
    unsigned short Flags;
};

class ASStringNode
{
public:
    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;
    unsigned char gap0008[0x10];
    unsigned int RefCount;
};

class ASConstString
{
public:
    const char* ToCStr() const { return pNode->pData; }

    ASStringNode* pNode;
};

class ASString : public ASConstString
{
public:
    ~ASString() { pNode->Release(); }
};

namespace Text
{
class StyleManager : public Render::Text::StyleManagerBase
{
};

class EditorKit : public Render::Text::EditorKitBase
{
public:
    UPInt GetCursorPos() const;
    void SetCursorPos(UPInt pos, bool selectionEnd);
};
}

class State : public RefCountBase<State, 2>
{
public:
    enum StateType
    {
        State_Translator = 1
    };

    StateType SType;
};

class Translator : public State
{
public:
    enum TranslateCaps
    {
        Cap_ReceiveHtml = 0x1,
        Cap_StripTrailingNewLines = 0x2
    };

    virtual unsigned GetCaps() const;

    class TranslateInfo
    {
    public:
        TranslateInfo() : pKey(0), pResult(0), pInstanceName(0), Flags(0) {}

        const wchar_t* pKey;
        WStringBuffer* pResult;
        const char* pInstanceName;
        enum
        {
            Flag_Translated = 0x01,
            Flag_ResultHtml = 0x02,
            Flag_SourceHtml = 0x04
        };
        unsigned char Flags;
    };

    virtual void Translate(TranslateInfo* ptranslateInfo);
    virtual bool OnWordWrapping(void* pdesc);
    virtual bool OnBidirectionalText(const wchar_t* ptext, UPInt len, wchar_t* pbuf, unsigned* pmask, bool* pflag);

    bool CanReceiveHtml() const { return (GetCaps() & Cap_ReceiveHtml) != 0; }
    bool NeedStripNewLines() const { return (GetCaps() & Cap_StripTrailingNewLines) != 0; }

    unsigned int WWMode;
};

class StateBag
{
public:
    virtual StateBag* GetStateBagImpl() const;
    virtual void unknown008();
    virtual void unknown010();
    virtual State* GetStateAddRef(State::StateType type) const;

    Ptr<Translator> GetTranslator() const { return *(Translator*)GetStateAddRef(State::State_Translator); }
};

class ASMovieRootBase;

class Movie : public RefCountBase<Movie, 327>, public StateBag
{
public:
    virtual ~Movie();

    Ptr<ASMovieRootBase> pASMovieRoot;
};

class MovieImpl : public Movie
{
};

class ASMovieRootBase : public RefCountBase<ASMovieRootBase, 327>
{
public:
    MovieImpl* GetMovieImpl() const { return pMovieImpl; }

    MovieImpl* pMovieImpl;
};

class AvmTextFieldBase;

class AvmDisplayObjBase
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual AvmTextFieldBase* ToAvmTextFieldBase() = 0;
};

class AvmTextFieldBase : public AvmDisplayObjBase
{
public:
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual const Text::StyleManager* GetStyleSheet() const = 0;
    virtual bool HasStyleSheet() const = 0;
    virtual void NotifyChanged() = 0;
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void UpdateVariable() = 0;
};

class WeakPtrProxy;

class RefCountWeakSupportImpl : public RefCountNTSImpl
{
public:
    virtual ~RefCountWeakSupportImpl();

    WeakPtrProxy* pWeakProxy;
};

template <class OwnerT, int Tag>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Tag>
{
public:
    virtual ~RefCountBaseWeakSupport();
};

template <class OwnerT>
class LogBase
{
public:
    virtual ~LogBase();
};

class ResourceId
{
public:
    unsigned int Id;
};

class InteractiveObject;

class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>, public LogBase<DisplayObjectBase>
{
public:
    struct GeomDataType;
    struct PerspectiveDataType;
    struct IndirectTransformDataType;

    virtual ~DisplayObjectBase();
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
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();

    Render::TreeNode* GetRenderNode() const;
    MovieImpl* GetMovieImpl() const { return pASRoot->GetMovieImpl(); }
    bool HasAvmObject() const { return AvmObjOffset != 0; }
    AvmDisplayObjBase* GetAvmObjImpl() const
    {
        return reinterpret_cast<AvmDisplayObjBase*>(const_cast<unsigned*>(reinterpret_cast<const unsigned*>(this)) + AvmObjOffset);
    }

    ASMovieRootBase* pASRoot;
    ResourceId Id;
    int Depth;
    unsigned int CreateFrame;
    InteractiveObject* pParent;
    float LastHitTestX;
    float LastHitTestY;
    Ptr<Render::TreeNode> pRenNode;
    GeomDataType* pGeomData;
    PerspectiveDataType* pPerspectiveData;
    IndirectTransformDataType* pIndXFormData;
    unsigned short ClipDepth;
    unsigned short Flags;
    unsigned char BlendMode;
    unsigned char AvmObjOffset;
};

class DisplayObject : public DisplayObjectBase
{
public:
    virtual ~DisplayObject();

    enum
    {
        Mask_TimelineObject = 0x01,
        Mask_InstanceBasedName = 0x02
    };

    ASString GetName() const;
    bool HasInstanceBasedName() const { return (Flags & Mask_InstanceBasedName) != 0; }
    bool IsTimelineObjectFlagSet() const { return (Flags & Mask_TimelineObject) != 0; }

    unsigned char gap0070[0x18];
    unsigned short Flags;
    unsigned char gap008a[6];
};

class InteractiveObject : public DisplayObject
{
public:
    unsigned char gap0090[0x48];
};

class TextField : public InteractiveObject
{
public:
    enum
    {
        Flags_Html = 0x2,
        Flags_NoTranslate = 0x8,
        Flags_CondenseWhite = 0x10,
        Flags_OriginalIsHtml = 0x1000,
        Flags_NeedUpdateGeomData = 0x2000,
        Flags_NeedUpdateLayout = 0x10000
    };

    struct CSSHolderBase : public NewOverrideBase<323>
    {
        virtual ~CSSHolderBase();

        struct UrlZone
        {
            UrlZone() : HitCount(0), OverCount(0) {}

            Ptr<Render::Text::StyledText> SavedFmt;
            unsigned HitCount;
            unsigned OverCount;
        };
        RangeDataArray<UrlZone> UrlZones;
        struct MouseStateType
        {
            unsigned UrlZoneIndex;
            bool OverBit;
            bool HitBit;
        } MouseState[1];
    };

    virtual ~TextField();

    bool SetTextValue(const char* pnewText, bool html, bool notifyVariable = true);

    const Text::StyleManager* GetStyleSheet() const;
    bool HasStyleSheet() const;
    bool IsReadOnly() const;
    void NotifyChanged();
    void SetDirtyFlag();
    void ClearUrlZones();
    void CollectUrlZones();
    void ProcessImageTags(Render::Text::StyledText::HTMLImageTagInfoArray& imageInfoArray);
    void GetInitialFormats(Render::Text::TextFormat* ptxtFmt, Render::Text::ParagraphFormat* pparaFmt);

    bool IsNoTranslate() const { return (Flags & Flags_NoTranslate) != 0; }
    bool IsCondenseWhite() const { return (Flags & Flags_CondenseWhite) != 0; }
    bool IsNeedUpdateLayoutFlag() const { return (Flags & Flags_NeedUpdateLayout) != 0; }
    void ClearNeedUpdateLayoutFlag() { Flags &= ~Flags_NeedUpdateLayout; }
    void SetHtml(bool v) { (v) ? Flags |= Flags_Html : Flags &= (~Flags_Html); }
    void SetOriginalHtml(bool v) { (v) ? Flags |= Flags_OriginalIsHtml : Flags &= (~Flags_OriginalIsHtml); }
    bool IsOriginalHtml() const { return (Flags & Flags_OriginalIsHtml) != 0; }
    AvmTextFieldBase* GetAvmTextField() const { return GetAvmObjImpl()->ToAvmTextFieldBase(); }
    Text::EditorKit* GetEditorKit() const { return static_cast<Text::EditorKit*>(pDocument->pEditorKit.GetPtr()); }
    TextFieldDef* GetTextFieldDef() const { return pDef; }
    void SetNeedUpdateGeomData()
    {
        Flags |= Flags_NeedUpdateGeomData;
        SetDirtyFlag();
    }
    const Render::Text::TextFormat* GetDefaultTextFormat() const { return pDocument->GetStyledText()->GetDefaultTextFormat(); }
    const Render::Text::ParagraphFormat* GetDefaultParagraphFormat() const
    {
        return pDocument->GetStyledText()->GetDefaultParagraphFormat();
    }

    Ptr<TextFieldDef> pDef;
    Ptr<Render::Text::DocView> pDocument;
    ResourceBinding* pBinding;
    Ptr<Render::FilterSet> pFilters;
    unsigned int Alignment;
    unsigned long Flags;
    StringLH OriginalTextValue;
    AutoPtr<CSSHolderBase> pCSSData;
    unsigned char gap0110[0x38];
};
}
}

using namespace Scaleform;
using namespace Scaleform::Render;
using namespace Scaleform::GFx;

// The two DocView::SetText overloads the game keeps as separate functions have no map name.
void Scaleform_Render_Text_DocView_SetText_wchar_t(Render::Text::DocView* pview, const wchar_t* ptext, UPInt len);
void Scaleform_Render_Text_DocView_SetText_char(Render::Text::DocView* pview, const char* ptext, UPInt len);

// src: PC_PDB_2019 0x142295270 (function name)
// @f4-second-body 0x142295270
bool TextField::HasStyleSheet() const
{
    if (HasAvmObject())
        return GetAvmTextField()->HasStyleSheet();
    return false;
}

// src: PC_PDB_2019 0x142294720 (function name)
// @f4-second-body 0x142294720
const GFx::Text::StyleManager* TextField::GetStyleSheet() const
{
    if (HasAvmObject())
        return GetAvmTextField()->GetStyleSheet();
    return NULL;
}

// src: PC_PDB_2019 0x142295830 (function name)
// @f4-second-body 0x142295830
bool TextField::IsReadOnly() const
{
    return (GetEditorKit()) ? GetEditorKit()->IsReadOnly() : GetTextFieldDef()->IsReadOnly();
}

// src: PC_PDB_2019 0x1422982b0 (function name)
// @f4-second-body 0x1422982b0
void TextField::SetDirtyFlag()
{
    static_cast<TreeText*>(GetRenderNode())->NotifyLayoutChanged();
}

// src: PC_PDB_2019 0x142295c80 (function name)
// @f4-second-body 0x142295c80
void TextField::NotifyChanged()
{
    if (HasAvmObject())
        GetAvmTextField()->NotifyChanged();
    SetDirtyFlag();
}

// ClearUrlZones has no map name: the game keeps no out-of-line copy (inlined here).
void TextField::ClearUrlZones()
{
    if (pCSSData)
    {
        memset(pCSSData->MouseState, 0, sizeof(pCSSData->MouseState));
        pCSSData->UrlZones.RemoveAll();
    }
}

bool TextField::SetTextValue(const char* pnewText, bool html, bool notifyVariable)
{
    if (OriginalTextValue == pnewText && !IsNeedUpdateLayoutFlag())
        return false;
    else
        ClearNeedUpdateLayoutFlag();

    if (HasStyleSheet())
    {
        html = true;
        SetHtml(true);
    }

    OriginalTextValue = pnewText;
    SetOriginalHtml(html);
    pnewText = OriginalTextValue.ToCStr();

    bool doNotifyChanged = false;
    bool translated = false;
    if (!IsNoTranslate())
    {
        Ptr<Translator> ptrans = GetMovieImpl()->GetTranslator();
        if (ptrans)
        {
            class TranslateInfo : public Translator::TranslateInfo
            {
            public:
                WStringBuffer::Reserve<512> Res1, Res2;
                WStringBuffer ResultBuf;
                WStringBuffer KeyBuf;

                TranslateInfo(const char* instanceName) : ResultBuf(Res1), KeyBuf(Res2)
                {
                    pResult = &ResultBuf;
                    pInstanceName = instanceName;
                }

                void SetKey(const char* pkey)
                {
                    int nchars = (int)UTF8Util::GetLength(pkey);
                    KeyBuf.Resize(nchars + 1);
                    UTF8Util::DecodeString(KeyBuf.GetBuffer(), pkey);
                    pKey = KeyBuf.GetBuffer();
                }
                void SetKey() { pKey = KeyBuf.GetBuffer(); }

                bool IsResultHtml() const { return (Flags & Flag_ResultHtml) != 0; }
                bool IsTranslated() const { return (Flags & Flag_Translated) != 0; }

                void SetKeyHtml() { Flags |= Flag_SourceHtml; }
            } translateInfo((!HasInstanceBasedName()) ? GetName().ToCStr() : "");

            if (!html || ptrans->CanReceiveHtml())
            {
                translateInfo.SetKey(pnewText);
                if (html)
                    translateInfo.SetKeyHtml();
                ptrans->Translate(&translateInfo);
            }
            else
            {
                pDocument->ParseHtml(pnewText, ~(UPInt)0, IsCondenseWhite(), NULL, GetStyleSheet(), NULL, NULL);
                pDocument->GetStyledText()->GetText(&translateInfo.KeyBuf);
                if (ptrans->NeedStripNewLines())
                    translateInfo.KeyBuf.StripTrailingNewLines();
                translateInfo.SetKey();
                ptrans->Translate(&translateInfo);
            }
            translated = translateInfo.IsTranslated();
            if (translated)
            {
                if (translateInfo.IsResultHtml())
                {
                    Render::Text::TextFormat txtFmt(Memory::GetHeapByAddress(this));
                    Render::Text::ParagraphFormat paraFmt;
                    GetInitialFormats(&txtFmt, &paraFmt);

                    if (!IsTimelineObjectFlagSet())
                    {
                        txtFmt = txtFmt.Merge(*GetDefaultTextFormat());
                        paraFmt = paraFmt.Merge(*GetDefaultParagraphFormat());
                    }

                    Render::Text::StyledText::HTMLImageTagInfoArray imageInfoArray(Memory::GetHeapByAddress(this));
                    pDocument->ParseHtml(translateInfo.ResultBuf.ToWStr(), ~(UPInt)0, IsCondenseWhite(), &imageInfoArray,
                                         GetStyleSheet(), &txtFmt, &paraFmt);
                    if (imageInfoArray.GetSize() > 0)
                    {
                        ProcessImageTags(imageInfoArray);
                    }
                }
                else
                {
                    const Render::Text::TextFormat* ptextFmt;
                    const Render::Text::ParagraphFormat* pparaFmt;
                    pDocument->GetStyledText()->GetTextAndParagraphFormat(&ptextFmt, &pparaFmt, 0);
                    pDocument->GetStyledText()->SetDefaultTextFormat(ptextFmt);
                    pDocument->GetStyledText()->SetDefaultParagraphFormat(pparaFmt);

                    // DocView::SetText(const wchar_t*, size_t): no map name
                    Scaleform_Render_Text_DocView_SetText_wchar_t(pDocument.GetPtr(), translateInfo.ResultBuf.ToWStr(), ~(UPInt)0);
                }
                doNotifyChanged = true;
            }
        }
    }

    if (!translated)
    {
        if (html)
        {
            Render::Text::TextFormat txtFmt(Memory::GetHeapByAddress(this));
            Render::Text::ParagraphFormat paraFmt;
            GetInitialFormats(&txtFmt, &paraFmt);

            if (!IsTimelineObjectFlagSet())
            {
                txtFmt = txtFmt.Merge(*GetDefaultTextFormat());
                paraFmt = paraFmt.Merge(*GetDefaultParagraphFormat());
            }

            Render::Text::StyledText::HTMLImageTagInfoArray imageInfoArray(Memory::GetHeapByAddress(this));
            pDocument->ParseHtml(pnewText, ~(UPInt)0, IsCondenseWhite(), &imageInfoArray, GetStyleSheet(), &txtFmt, &paraFmt);
            if (imageInfoArray.GetSize() > 0)
            {
                ProcessImageTags(imageInfoArray);
            }
        }
        else
        {
            // DocView::SetText(const char*, size_t): no map name
            Scaleform_Render_Text_DocView_SetText_char(pDocument.GetPtr(), pnewText, ~(UPInt)0);
        }
    }

    if (pDocument->HasEditorKit())
    {
        if (!IsReadOnly())
        {
            UPInt docLen = pDocument->GetLength();
            if (GetEditorKit()->GetCursorPos() > docLen)
                GetEditorKit()->SetCursorPos(docLen, false);
        }
    }

    if (HasStyleSheet() && pDocument->MayHaveUrl())
    {
        CollectUrlZones();
    }
    else
    {
        ClearUrlZones();
    }

    if (notifyVariable && HasAvmObject())
        GetAvmTextField()->UpdateVariable();

    if (doNotifyChanged)
        NotifyChanged();

    SetNeedUpdateGeomData();
    return true;
}
