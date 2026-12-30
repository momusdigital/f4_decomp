// Functions of Scaleform/gfx/GFx_TextField in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142295ef0  Scaleform/gfx/GFx_TextField.cpp:1261
namespace ns_Scaleform_GFx_TextField_OnFocus {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_TextField.cpp, TextField::OnFocus
// src: PC_PDB_2019 0x142295ef0

namespace Scaleform {

typedef unsigned char      UInt8;
typedef unsigned int       UInt32;
typedef unsigned long long UPInt;
typedef long long          SPInt;

class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    void Release();
};

template<class T> class Ptr {
public:
    T* pObject;
    Ptr(const T& r) : pObject(const_cast<T*>(&r)) {}
    ~Ptr() { if (pObject) pObject->Release(); }
    operator T*() const { return pObject; }
};

namespace Render {

class TreeNode {};
class TreeText : public TreeNode { public: void NotifyLayoutChanged(); };

template<class T> class RectData {
public:
    T x1, y1, x2, y2;
};
template<> class __declspec(align(16)) RectData<float> {
public:
    float x1, y1, x2, y2;
};
template<class T> class Rect : public RectData<T> {
public:
    void SetRect(T a, T b, T c, T d) { x1 = a; y1 = b; x2 = c; y2 = d; }
    Rect() { SetRect(0, 0, 0, 0); }
    Rect(T a, T b, T c, T d) { SetRect(a, b, c, d); }
    Rect(const Rect<T>& r) { SetRect(r.x1, r.y1, r.x2, r.y2); }
    Rect<T>& operator=(const Rect<T>& r) { SetRect(r.x1, r.y1, r.x2, r.y2); return *this; }
};
typedef Rect<float> RectF;

template<class T> class __declspec(align(16)) Matrix2x4Data {
public:
    T M[2][4];
};
template<class T> class Matrix2x4 : public Matrix2x4Data<T> {
public:
    Matrix2x4() { SetIdentity(); }
    Matrix2x4(const Matrix2x4& m) { SetMatrix(m); }
    void SetMatrix(const Matrix2x4& m)
    {
        M[0][0] = m.M[0][0]; M[0][1] = m.M[0][1]; M[0][2] = m.M[0][2]; M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0]; M[1][1] = m.M[1][1]; M[1][2] = m.M[1][2]; M[1][3] = m.M[1][3];
    }
    void SetIdentity()
    {
        M[0][0] = 1.0f; M[0][1] = 0.0f; M[0][2] = 0.0f; M[0][3] = 0.0f;
        M[1][0] = 0.0f; M[1][1] = 1.0f; M[1][2] = 0.0f; M[1][3] = 0.0f;
    }
};
typedef Matrix2x4<float> Matrix2F;

inline float TwipsToPixels(float x) { return x * 0.05f; }
inline RectF TwipsToPixels(const RectF& x)
{
    return RectF(TwipsToPixels(x.x1), TwipsToPixels(x.y1), TwipsToPixels(x.x2), TwipsToPixels(x.y2));
}

namespace Text {

class StyledText
{
public:
    UPInt GetLength() const;
};

class DocView;
class EditorKitBase
{
public:
    virtual ~EditorKitBase();
    virtual void AddDrawCursorInfo();
    virtual bool IsReadOnly() const;
    char     pad[0x8];
    DocView* pDocView;
    char     pad2[0xa0 - 0x18];
    unsigned short Flags;
    bool IsSelectable() const { return (Flags & 0x2) != 0; }
    bool HasCursor() const { return !IsReadOnly(); }
};

class DocView
{
public:
    void SetSelection(UPInt startPos, UPInt endPos, bool highlight = true);
    char           pad0[0x10];
    StyledText*    pStyledText;
    char           pad1[0xd8 - 0x18];
    EditorKitBase* pEditorKit;
    char           pad2[0x148 - 0xe0];
    UInt8          Flags;
    bool HasEditorKit() const { return pEditorKit != 0; }
    EditorKitBase* GetEditorKit() const { return pEditorKit; }
    bool IsMultiline() const { return (Flags & 0x4) != 0; }
    UPInt GetLength() const { return pStyledText->GetLength(); }
};

}
}

namespace GFx {

namespace Text {
class EditorKit : public Render::Text::EditorKitBase
{
public:
    void OnSetFocus();
    void OnKillFocus();
    void ClearSelection();
};
inline void EditorKit::ClearSelection() { pDocView->SetSelection(0, 0); }
}

class InteractiveObject;

enum FocusMovedType
{
    GFx_FocusMovedByMouse     = 1,
    GFx_FocusMovedByKeyboard  = 2,
    GFx_FocusMovedByAS        = 3
};

class State : public RefCountVImpl
{
};

class VirtualKeyboardInterface : public State
{
public:
    virtual void OnInputTextfieldFocusIn(bool multiline, const Render::RectF& textBox);
    virtual void OnInputTextfieldFocusOut();
};

class StateBag
{
public:
    virtual StateBag* GetStateBagImpl() const;
    virtual ~StateBag();
    virtual void SetState(int state, State* pstate);
    virtual State* GetStateAddRef(int state) const;
    Ptr<VirtualKeyboardInterface> GetVirtualKeyboardInterface() const
    {
        return *(VirtualKeyboardInterface*) GetStateAddRef(9);
    }
};

class MovieBase
{
public:
    virtual void vm0();
    char pad[8];
};

class MovieImpl : public MovieBase, public StateBag
{
public:
};

class ASRootStandIn
{
public:
    virtual ~ASRootStandIn();
    char       pad[0x8];
    MovieImpl* pMovieImpl;
};

class TextFieldDef
{
public:
    char           pad[0x80];
    unsigned short Flags;
    bool WasStatic() const   { return (Flags & 0x1000) != 0; }
    bool IsReadOnly() const  { return (Flags & 0x8) != 0; }
    bool IsSelectable() const { return (Flags & 0x20) != 0; }
};

class DisplayObjectBase
{
public:
    virtual ~DisplayObjectBase();
    virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60();
    virtual Render::RectF GetBounds(const Render::Matrix2F& t) const;
    virtual void v62(); virtual void v63(); virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79(); virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83(); virtual void v84(); virtual void v85(); virtual void v86(); virtual void v87(); virtual void v88();
    void GetWorldMatrix(Render::Matrix2F* pmat) const;
    Render::Matrix2F GetWorldMatrix() const { Render::Matrix2F m; GetWorldMatrix(&m); return m; }
    Render::TreeNode* GetRenderNode() const;
    MovieImpl* GetMovieImpl() const { return pASRoot->pMovieImpl; }

    char           pad0[0x18];
    ASRootStandIn* pASRoot;
    char           pad1[0xd8 - 0x28];
};

class InteractiveObject : public DisplayObjectBase
{
public:
    enum FocusEventType { KillFocus = 0, SetFocus = 1 };
    virtual bool IsFocusEnabled(FocusMovedType fmt = GFx_FocusMovedByKeyboard) const;
    virtual void OnFocus(FocusEventType event, InteractiveObject* oldOrNewFocusCh, unsigned controllerIdx, FocusMovedType fmt);
    bool IsInPlayList() const;
    void Scaleform_GFx_InteractiveObject_AddToPlayList();
    void AddToPlayList() { Scaleform_GFx_InteractiveObject_AddToPlayList(); }
    template <class T> void ModifyOptimizedPlayListLocal();
};

class TextField : public InteractiveObject
{
public:
    enum
    {
        Flags_AlwaysShowSelection = 0x200,
        Flags_NoAutoSelection     = 0x400,
        Flags_ForceOneTimeAdvance = 0x4000
    };

    virtual void OnFocus(FocusEventType event, InteractiveObject* oldOrNewFocusCh, unsigned controllerIdx, FocusMovedType fmt);
    void SetSelection(SPInt startIndex, SPInt endIndex);
    void ResetBlink(bool state, bool resetTimer);

    TextFieldDef*          GetTextFieldDef() const { return pDef; }
    GFx::Text::EditorKit*  GetEditorKit() const { return static_cast<GFx::Text::EditorKit*>(pDocument->GetEditorKit()); }
    bool IsSelectable() const
    {
        return (GetEditorKit()) ? GetEditorKit()->IsSelectable() : GetTextFieldDef()->IsSelectable();
    }
    bool IsReadOnly() const
    {
        return (GetEditorKit()) ? GetEditorKit()->IsReadOnly() : GetTextFieldDef()->IsReadOnly();
    }
    bool IsNoAutoSelection() const { return (Flags2 & Flags_NoAutoSelection) != 0; }
    bool DoesAlwaysShowSelection() const { return (Flags2 & Flags_AlwaysShowSelection) != 0; }
    bool IsMultiline() const { return pDocument->IsMultiline(); }
    void SetForceOneTimeAdvance(bool v = true) { (v) ? Flags2 |= Flags_ForceOneTimeAdvance : Flags2 &= (~Flags_ForceOneTimeAdvance); }
    void SetDirtyFlag()
    {
        static_cast<Render::TreeText*>(GetRenderNode())->NotifyLayoutChanged();
    }

    TextFieldDef*          pDef;
    Render::Text::DocView* pDocument;
    char                   pad6[0xfc - 0xe8];
    UInt32                 Flags2;
    char                   pad7[0x128 - 0x100];
    unsigned               FocusedControllerIdx;
};

void TextField::OnFocus(FocusEventType event, InteractiveObject* oldOrNewFocusCh,
                        unsigned controllerIdx, FocusMovedType fmt)
{
    if (pDef->WasStatic())
        return;

    if (IsSelectable())
    {
        if (event == InteractiveObject::SetFocus)
        {
            if (!IsNoAutoSelection() && fmt == GFx_FocusMovedByKeyboard)
            {
                UPInt len = pDocument->GetLength();
                SetSelection(0, (SPInt)len);
            }
            FocusedControllerIdx = controllerIdx;
            if (pDocument->HasEditorKit())
            {
                GetEditorKit()->OnSetFocus();
                SetDirtyFlag();

                VirtualKeyboardInterface* vki = GetMovieImpl()->GetVirtualKeyboardInterface();
                if (vki)
                {
                    Render::RectF worldRect = Render::TwipsToPixels(GetBounds(GetWorldMatrix()));
                    vki->OnInputTextfieldFocusIn(IsMultiline(), worldRect);
                }
            }
        }
        else if (event == InteractiveObject::KillFocus)
        {
            FocusedControllerIdx = ~0u;
            if (pDocument->HasEditorKit())
            {
                if (!DoesAlwaysShowSelection())
                    GetEditorKit()->ClearSelection();

                GetEditorKit()->OnKillFocus();
                SetDirtyFlag();

                VirtualKeyboardInterface* vki = GetMovieImpl()->GetVirtualKeyboardInterface();
                if (vki)
                    vki->OnInputTextfieldFocusOut();
            }
        }
    }

    if (!IsReadOnly() || IsSelectable())
    {
        if (event == InteractiveObject::SetFocus)
        {
            ResetBlink(1, 1);
        }
        else
        {
            ResetBlink(0, 0);
        }

        InteractiveObject::OnFocus(event, oldOrNewFocusCh, controllerIdx, fmt);

        if (pDocument->HasEditorKit() && GetEditorKit()->HasCursor())
        {
            SetForceOneTimeAdvance();
            if (!IsInPlayList())
                AddToPlayList();
            ModifyOptimizedPlayListLocal<TextField>();
        }
    }
    else
    {
        if (event == InteractiveObject::KillFocus || IsFocusEnabled(fmt))
            InteractiveObject::OnFocus(event, oldOrNewFocusCh, controllerIdx, fmt);
    }
}

}
}
}   // namespace ns_Scaleform_GFx_TextField_OnFocus

// @f4 0x142296640  Scaleform/gfx/GFx_TextField.cpp:1668
namespace ns_Scaleform_GFx_TextField_ProcessImageTags {
// src: PC_PDB_2019 0x142296640 (function name, parameter name, the locals resBindData, dimr, pimgRes and cinfo)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; the gaps and virtual slots are named by offset)
namespace Scaleform
{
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
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual MemoryHeap* GetAllocHeap(const void* ptr);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

class Memory
{
public:
    static MemoryHeap* GetHeapByAddress(const void* ptr) { return Scaleform_Memory_pGlobalHeap->GetAllocHeap(ptr); }
};

template <int Tag>
class NewOverrideBase
{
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

    void AddRef();
    void Release();
};

class RefCountVImpl : public RefCountImplCore
{
public:
    virtual ~RefCountVImpl();
    virtual void AddRef();
    virtual void Release();
};

class WeakPtrProxy;

class RefCountWeakSupportImpl : public RefCountNTSImpl
{
public:
    virtual ~RefCountWeakSupportImpl();

    WeakPtrProxy* pWeakProxy;
};

template <class ParentT, int Tag>
class RefCountBaseStatImpl : public ParentT
{
public:
    virtual ~RefCountBaseStatImpl();
};

template <class OwnerT, int Tag>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Tag>
{
public:
    virtual ~RefCountBaseWeakSupport();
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

template <class OwnerT, int Tag>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Tag>
{
public:
    virtual ~RefCountBaseV();
};

template <class Obj>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    Ptr(Obj& robj) : pObject(&robj) {}
    Ptr(Obj* pobj)
    {
        if (pobj)
            pobj->AddRef();
        pObject = pobj;
    }
    Ptr(const Ptr<Obj>& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    Obj* operator->() const { return pObject; }
    Obj& operator*() const { return *pObject; }
    operator Obj*() const { return pObject; }
    Obj* GetPtr() const { return pObject; }

    const Ptr<Obj>& operator=(Obj* psrc)
    {
        if (psrc)
            psrc->AddRef();
        if (pObject)
            pObject->Release();
        pObject = psrc;
        return *this;
    }
    const Ptr<Obj>& operator=(Obj& src)
    {
        if (pObject)
            pObject->Release();
        pObject = &src;
        return *this;
    }
    const Ptr<Obj>& operator=(const Ptr<Obj>& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = src.pObject;
        return *this;
    }

    Obj* pObject;
};

class String
{
public:
    struct DataDesc
    {
        unsigned __int64 Size;
        volatile long RefCount;
        char Data[1];
    };

    union
    {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };

    typedef union
    {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    } DataDescUnion;

    DataDesc* GetData() const
    {
        DataDescUnion u;
        u.pData = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~static_cast<unsigned __int64>(3));
        return u.pData;
    }
    const char* ToCStr() const { return GetData()->Data; }
    operator const char*() const { return ToCStr(); }

};

class StringDH : public String
{
public:
    MemoryHeap* pHeap;
};

enum LogMessageType
{
    Log_Warning = 0x21000
};

class LogMessageId
{
public:
    LogMessageId(const LogMessageId& src) : Id(src.Id) {}
    LogMessageId(int id) : Id(id) {}

    int Id;
};

class Log : public RefCountBase<Log, 2>
{
public:
    virtual void unknown008();

    void LogWarning(const char* fmt, ...);
};

void LogDebugMessage(LogMessageId id, const char* fmt, ...);

struct ArrayDefaultPolicy
{
    unsigned __int64 Capacity;
};

template <class Elem>
struct ArrayDataBase
{
    typedef Elem value_type;

    Elem* Data;
    unsigned __int64 Size;
    ArrayDefaultPolicy Policy;
};

template <class Elem>
struct ArrayDataDH : public ArrayDataBase<Elem>
{
    const MemoryHeap* pHeap;
};

template <class Store>
class ArrayBase
{
public:
    typename Store::value_type& operator[](unsigned __int64 index) { return Data.Data[index]; }
    unsigned __int64 GetSize() const { return Data.Size; }

    Store Data;
};

template <class Elem, int Tag, class Policy>
class ArrayDH : public ArrayBase<ArrayDataDH<Elem> >
{
};

namespace Render
{
template <class Num>
struct RectData
{
    Num Left;
    Num Top;
    Num Right;
    Num Bottom;
};

template <class Num>
struct Rect : public RectData<Num>
{
    Num Width() const { return this->Right - this->Left; }
    Num Height() const { return this->Bottom - this->Top; }
};

template <class Num>
Num TwipsToPixels(Num x) { return Num((x) / Num(20.)); }
template <class Num>
Num PixelsToTwips(Num x) { return Num((x) * Num(20.)); }
template <>
inline float TwipsToPixels(float x) { return x * 0.05f; }

template <class Num>
struct Matrix2x4Data
{
    Num M[2][4];
};

template <class Num>
struct Matrix2x4 : public Matrix2x4Data<Num>
{
    inline Matrix2x4<Num>& AppendScaling(Num sx, Num sy);
    inline Matrix2x4<Num>& AppendTranslation(Num dx, Num dy);
};

template <class Num>
inline Matrix2x4<Num>& Matrix2x4<Num>::AppendScaling(Num sx, Num sy)
{
    this->M[0][0] *= sx;
    this->M[0][1] *= sx;
    this->M[0][2] *= sx;
    this->M[0][3] *= sx;
    this->M[1][0] *= sy;
    this->M[1][1] *= sy;
    this->M[1][2] *= sy;
    this->M[1][3] *= sy;
    return *this;
}

template <class Num>
inline Matrix2x4<Num>& Matrix2x4<Num>::AppendTranslation(Num dx, Num dy)
{
    this->M[0][3] += dx;
    this->M[1][3] += dy;
    return *this;
}

enum ImageUse
{
    ImageUse_Wrap = 1
};

class ImageBase : public RefCountBaseV<ImageBase, 3>
{
public:
    enum ImageType
    {
        Type_ImageBase = 0
    };

    virtual ImageType GetImageType() const;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual Rect<unsigned long> GetRect() const;
};

class Image : public ImageBase
{
public:
    unsigned char gap0010[0x18];
};

class ImageSource : public ImageBase
{
public:
};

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
struct ImageDesc : public RefCountBaseNTS<ImageDesc, 74>
{
    Ptr<Image> pImage;
    float BaseLineX;
    float BaseLineY;
    float ScreenWidth;
    float ScreenHeight;
    unsigned char gap0028[8];
    Matrix2x4<float> Matrix;
};

class DocView : public RefCountBase<DocView, 74>
{
public:
    enum
    {
        RTFlags_CompleteReformatReq = 2
    };

    void SetCompleteReformatReq() { RTFlags |= RTFlags_CompleteReformatReq; }

    unsigned char gap0010[0x13b];
    unsigned char RTFlags;
};

class StyledText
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

    typedef HTMLImageTagInfo value_type;
};
}
}

namespace GFx
{
class MovieImpl;
class MovieDefImpl;
class ResourceBinding;
class FileOpener;
class ImageFileHandlerRegistry;

class ResourceWeakLib
{
public:
    MemoryHeap* GetImageHeap() { return pImageHeap; }

    unsigned char gap0000[0x48];
    Ptr<MemoryHeap> pImageHeap;
};

class LoaderImpl : public RefCountBase<LoaderImpl, 2>
{
public:
    static bool IsProtocolImage(const String& url, bool* bilinear = 0, bool* sync = 0);

    ResourceWeakLib* GetWeakLib() { return pWeakResourceLib; }

    unsigned char gap0010[0x18];
    Ptr<ResourceWeakLib> pWeakResourceLib;
};

class Resource : public NewOverrideBase<2>
{
public:
    enum ResourceType
    {
        RT_None = 0,
        RT_Image,
        RT_SpriteDef = 0x84
    };

    enum ResourceUse
    {
        Use_None = 0,
        Use_Bitmap = 1
    };

    virtual ~Resource();
    virtual void unknown008();
    virtual unsigned int GetResourceTypeCode() const;
    virtual void unknown018();

    void AddRef();
    void Release();

    ResourceType GetResourceType() const { return (ResourceType)((GetResourceTypeCode() & 0xFF00) >> 8); }

    long RefCount;
    void* pLib;
};

struct ResourceBindData
{
    ResourceBindData() : pResource(0), pBinding(0) {}

    Ptr<Resource> pResource;
    ResourceBinding* pBinding;
};

class State : public RefCountBase<State, 2>
{
public:
    enum StateType
    {
        State_FileOpener = 12,
        State_ImageCreator = 14,
        State_ImageFileHandlerRegistry = 15
    };

    StateType SType;
};

class FileOpenerBase : public State
{
};

class FileOpener : public FileOpenerBase
{
};

class ImageFileHandlerRegistry : public State
{
};

class Movie
{
public:
    virtual ~Movie();
};

class ImageCreateInfo
{
public:
    enum CreateType
    {
        Create_Protocol,
        Create_FileImage,
        Create_ExportImage,
        Create_SourceImage
    };

    ImageCreateInfo(CreateType type, MemoryHeap* heap = 0, unsigned imageUse = Render::ImageUse_Wrap,
        Resource::ResourceUse resourceUse = Resource::Use_Bitmap)
        : Type(type), pHeap(heap), Use(imageUse), RUse(resourceUse), pLog(0), pFileOpener(0), pIFHRegistry(0), pMovie(0)
    {
    }

    void SetStates(Log* log, FileOpener* opener, ImageFileHandlerRegistry* registry)
    {
        pFileOpener = opener;
        pLog = log;
        pIFHRegistry = registry;
    }

    CreateType Type;
    MemoryHeap* pHeap;
    unsigned int Use;
    Resource::ResourceUse RUse;
    Log* pLog;
    FileOpener* pFileOpener;
    ImageFileHandlerRegistry* pIFHRegistry;
    Movie* pMovie;
};

class ImageCreator : public State
{
public:
    virtual Render::Image* LoadProtocolImage(const ImageCreateInfo& info, const String& url);
    virtual Render::Image* LoadImageFile(const ImageCreateInfo& info, const String& url);
    virtual void unknown018();
    virtual Render::Image* CreateImage(const ImageCreateInfo& info, Render::ImageSource* source);
    virtual void unknown028();

    void* pTextureManager;
};

class StateBag
{
public:
    virtual StateBag* GetStateBagImpl() const;
    virtual void unknown008();
    virtual void unknown010();
    virtual State* GetStateAddRef(State::StateType type) const;
    virtual void unknown020();

    inline Ptr<ImageCreator> GetImageCreator() const;
    Ptr<FileOpenerBase> GetFileOpener() const { return *(FileOpenerBase*)GetStateAddRef(State::State_FileOpener); }
    inline Ptr<ImageFileHandlerRegistry> GetImageFileHandlerRegistry() const;
    Ptr<Log> GetLog() const;
};

inline Ptr<ImageCreator> StateBag::GetImageCreator() const
{
    return *(ImageCreator*)GetStateAddRef(State::State_ImageCreator);
}

inline Ptr<ImageFileHandlerRegistry> StateBag::GetImageFileHandlerRegistry() const
{
    return *(ImageFileHandlerRegistry*)GetStateAddRef(State::State_ImageFileHandlerRegistry);
}

class MovieDef : public Resource, public StateBag
{
};

class MovieDefImpl : public MovieDef
{
public:
    ResourceWeakLib* GetWeakLib() const { return pLoaderImpl->GetWeakLib(); }

    void* pStateBag;
    Ptr<LoaderImpl> pLoaderImpl;
    void* pBindStates;
    void* pBindData;
};

class ImageResource : public Resource
{
public:
    Render::ImageBase* GetImage() { return pImage; }

    Render::ImageBase* pImage;
    unsigned char gap0020[0x48];
};

class ASMovieRootBase : public RefCountBase<ASMovieRootBase, 327>
{
public:
    MovieImpl* GetMovieImpl() const { return pMovieImpl; }

    MovieImpl* pMovieImpl;
};

class MovieImpl : public Movie
{
public:
    bool FindExportedResource(MovieDefImpl* md, ResourceBindData* data, const String& name);
    Ptr<ImageResource> GetImageResourceByLinkageId(MovieDefImpl* md, const char* linkageId);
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
class DisplayObject;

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
    virtual MovieDefImpl* GetResourceMovieDef() const;
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual Log* GetLog() const;
    virtual void unknown268();

    Render::TreeNode* GetRenderNode() const;
    MovieImpl* GetMovieImpl() const { return pASRoot->GetMovieImpl(); }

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

    unsigned char gap0070[0x20];
};

class InteractiveObject : public DisplayObject
{
public:
    virtual ~InteractiveObject();

    unsigned char gap0090[0x48];
};

class TextField : public InteractiveObject
{
public:
    virtual ~TextField();

    void ProcessImageTags(ArrayDH<Render::Text::StyledText::HTMLImageTagInfo, 2, ArrayDefaultPolicy>& imageInfoArray);
    void SetDirtyFlag();

    void* pDef;
    Ptr<Render::Text::DocView> pDocument;
    unsigned char gap00e8[0x60];
};
}
}

using namespace Scaleform;
using namespace Scaleform::Render;
using namespace Scaleform::GFx;

// src: PC_PDB_2019 0x1422982b0 (function name)
// @f4-second-body 0x1422982b0
void TextField::SetDirtyFlag()
{
    static_cast<TreeText*>(GetRenderNode())->NotifyLayoutChanged();
}

void TextField::ProcessImageTags(ArrayDH<Text::StyledText::HTMLImageTagInfo, 2, ArrayDefaultPolicy>& imageInfoArray)
{
    unsigned __int64 n = imageInfoArray.GetSize();

    if (n > 0)
        SetDirtyFlag();

    for (unsigned __int64 i = 0; i < n; ++i)
    {
        Text::StyledText::HTMLImageTagInfo& imgTagInfo = imageInfoArray[i];

        ResourceBindData resBindData;
        Ptr<MovieDefImpl> md = GetResourceMovieDef();
        if (md)
        {
            bool userImageProtocol = LoaderImpl::IsProtocolImage(imgTagInfo.Url);
            if (!userImageProtocol)
            {
                if (!GetMovieImpl()->FindExportedResource(md, &resBindData, imgTagInfo.Url))
                {
                    if (GetLog())
                        GetLog()->LogWarning("ProcessImageTags: can't find a resource for export name '%s'\n", imgTagInfo.Url.ToCStr());
                    continue;
                }
            }
            if (userImageProtocol || resBindData.pResource->GetResourceType() == Resource::RT_Image)
            {
                Ptr<Image> img;
                if (!userImageProtocol)
                {
                    Ptr<ImageResource> pimgRes = GetMovieImpl()->GetImageResourceByLinkageId(GetResourceMovieDef(), imgTagInfo.Url);
                    if (!pimgRes)
                    {
                        if (GetLog())
                            GetLog()->LogWarning("ProcessImageTags: can't load the image '%s'\n", imgTagInfo.Url.ToCStr());
                        continue;
                    }
                    if (pimgRes->GetImage()->GetImageType() != ImageBase::Type_ImageBase)
                        img = static_cast<Image*>(pimgRes->GetImage());
                    else
                    {
                        if (!md->GetImageCreator())
                            LogDebugMessage(Log_Warning, "ImageCreator is null in ProcessImageTags");
                        else
                        {
                            ImageCreateInfo cinfo(ImageCreateInfo::Create_SourceImage, Memory::GetHeapByAddress(this));
                            img = *md->GetImageCreator()->CreateImage(cinfo, static_cast<ImageSource*>(pimgRes->GetImage()));
                        }
                    }
                }
                else
                {
                    MemoryHeap* pimageHeap = md->GetWeakLib()->GetImageHeap();
                    ImageCreateInfo cinfo(ImageCreateInfo::Create_FileImage, pimageHeap, 0);
                    cinfo.SetStates(md->GetLog(), static_cast<FileOpener*>(md->GetFileOpener().GetPtr()), md->GetImageFileHandlerRegistry());
                    cinfo.pMovie = GetMovieImpl();

                    ImageCreator* pcreator = md->GetImageCreator();
                    if (pcreator)
                        img = *pcreator->LoadProtocolImage(cinfo, imgTagInfo.Url);
                    else
                        LogDebugMessage(Log_Warning, "Image resource creation failed - ImageCreator not installed");
                }
                if (!img)
                {
                    LogDebugMessage(Log_Warning, "Image '%s' wasn't created in ProcessImageTags", imgTagInfo.Url.ToCStr());
                    continue;
                }
                Rect<unsigned long> dimr = img->GetRect();
                imgTagInfo.pTextImageDesc->pImage = img;
                float origWidth = (float)dimr.Width(), origHeight = (float)dimr.Height();
                float screenWidth = 0, screenHeight = 0;
                if (imgTagInfo.Width)
                    screenWidth = float(imgTagInfo.Width);
                else
                    screenWidth = (float)PixelsToTwips(dimr.Width());

                if (imgTagInfo.Height)
                    screenHeight = float(imgTagInfo.Height);
                else
                    screenHeight = (float)PixelsToTwips(dimr.Height());

                float baseLineY = PixelsToTwips(origHeight);
                baseLineY += imgTagInfo.VSpace;
                imgTagInfo.pTextImageDesc->ScreenWidth = screenWidth;
                imgTagInfo.pTextImageDesc->ScreenHeight = screenHeight;
                imgTagInfo.pTextImageDesc->BaseLineY = TwipsToPixels(baseLineY);
                imgTagInfo.pTextImageDesc->Matrix.AppendTranslation(0, -imgTagInfo.pTextImageDesc->BaseLineY);
                imgTagInfo.pTextImageDesc->Matrix.AppendScaling(screenWidth / origWidth, screenHeight / origHeight);

                pDocument->SetCompleteReformatReq();
            }
            else if (resBindData.pResource->GetResourceType() == Resource::RT_SpriteDef)
            {
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_TextField_ProcessImageTags

// @f4 0x142296cc0  Scaleform/gfx/GFx_TextField.cpp:1065
namespace ns_Scaleform_GFx_TextField_PropagateMouseEvent {
// permuter: matched under flags: /O2 /GS /MD /GR
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_TextField.cpp, TextField::PropagateMouseEvent (GFX_ENABLE_CSS branches)
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_RefCount.h (Ptr, WeakPtr, WeakPtrProxy), SF_Range.h (Range)
// src: PC_PDB_2019 0x142296cc0

class IMemoryHeap {
public:
    virtual void* v00(); virtual void* Size(); virtual void* GetMemoryStats(); virtual void* ContainsBlockImpl();
    virtual void* AllocateAlignImpl(); virtual void* DeallocateAlignImpl(); virtual void* TryAllocateImpl(); virtual void* GetName();
    virtual void* Allocate(); virtual void* Deallocate(); virtual void* PointerInHeap(); virtual void* TotalSize();
    virtual void Free(void* memory);
};
extern IMemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

typedef unsigned char  UByte;
typedef unsigned char  UInt8;
typedef signed char    SInt8;
typedef unsigned short UInt16;
typedef unsigned long  UInt32;
typedef size_t         UPInt;
typedef long long      SPInt;

class RefCountNTSImpl {
public:
    virtual ~RefCountNTSImpl();
    mutable int RefCount;
    int  GetRefCount() const { return RefCount;  }
    void AddRef() const { ++RefCount; }
    void Release() const;
};

template<class C>
class Ptr {
public:
    C* pObject;
    Ptr() : pObject(0) {}
    Ptr(C* pobj) { if (pobj) pobj->AddRef(); pObject = pobj; }
    Ptr(C& r) : pObject(&r) {}
    Ptr(const Ptr<C>& p) { if (p.pObject) p.pObject->AddRef(); pObject = p.pObject; }
    ~Ptr() { if (pObject) pObject->Release(); }
    C* GetPtr() const { return pObject; }
    C& operator*() const { return *pObject; }
    C* operator->() const { return pObject; }
    operator C*() const { return pObject; }
    void Clear() { if (pObject) pObject->Release(); pObject = 0; }
};

class WeakPtrProxy
{
public:
    void AddRef() { RefCount++; }
    void Release()
    {
        RefCount--;
        if (RefCount == 0)
            delete this;
    }
    bool IsAlive() const { return (pObject != 0); }
    RefCountNTSImpl* GetObject() const { return pObject; }
    static void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    int              RefCount;
    RefCountNTSImpl* pObject;
};

template<class C>
class WeakPtr
{
public:
    operator Ptr<C>() const
    {
        return Ptr<C>(GetObjectThroughProxy());
    }
private:
    C* GetObjectThroughProxy() const
    {
        C* pobject = 0;

        if (pProxy)
        {
            if (pProxy->IsAlive())
            {
                pobject = (C*)pProxy->GetObject();
                if (pobject->GetRefCount() == 0)
                    pobject = 0;
            }
            else
            {
                pProxy.Clear();
            }
        }
        return pobject;
    }
    mutable Ptr<WeakPtrProxy> pProxy;
};

class Range
{
public:
    SPInt Index;
    UPInt Length;
    Range() : Index(0), Length(0) {}
    SPInt LastIndex() const { return Index + Length - 1; }
    SPInt FirstIndex() const { return Index; }
    bool Intersects(const Range& r) const { return (r.LastIndex() >= FirstIndex()) && (LastIndex() >= r.FirstIndex()); }
};

template<class T>
class RangeData : public Range
{
public:
    T Data;
};

template<class T>
class ArrayStub
{
public:
    T* pData;
    UPInt Size;
    UPInt Capacity;
    UPInt GetSize() const { return Size; }
};

template<class T>
class RangeDataArray
{
public:
    ArrayStub<RangeData<T> > Ranges;
    UPInt Count() const { return Ranges.GetSize(); }
    RangeData<T>& operator[](UPInt position) { return Ranges.pData[position]; }
    const RangeData<T>& operator[](UPInt position) const { return Ranges.pData[position]; }
};

namespace Render {

template<class T>
class Point {
public:
    T x, y;
    Point() { }
    Point(T x1, T y1) : x(x1), y(y1) { }
    Point(const Point<T>& p) : x(p.x), y(p.y) { }
};
typedef Point<float> PointF;

template <class T>
class Matrix2x4
{
public:
    __declspec(align(16)) T M[2][4];
    Matrix2x4() { SetIdentity(); }
    void SetIdentity()
    {
        M[0][0] = 1.0f;
        M[0][1] = 0.0f;
        M[0][2] = 0.0f;
        M[0][3] = 0.0f;
        M[1][0] = 0.0f;
        M[1][1] = 1.0f;
        M[1][2] = 0.0f;
        M[1][3] = 0.0f;
    }
    void TransformByInverse(Point<T>* result, const Point<T>& p) const;
};
typedef Matrix2x4<float> Matrix2F;

}

namespace GFx {

class InteractiveObject;
class TextField;
class MovieImpl;

template <unsigned bit>
bool G_IsBitSet(unsigned long value)
{
    return ((value >> bit) & 1) != 0;
}

class EventId
{
public:
    enum IdCode
    {
        Event_Invalid,
        Event_MouseMove         = 0x000008,
        Event_MouseDown         = 0x000010,
        Event_MouseUp           = 0x000020,
        Event_ReleaseOutside    = 0x001000,
        Event_RollOut           = 0x004000
    };

    UInt32              Id;
    UInt32              WcharCode;
    UInt32              KeyCode;
    union
    {
        UByte           AsciiCode;
        UInt8           ButtonId;
        unsigned        TouchID;
    };
    UInt8               RollOverCnt;
    union
    {
        SInt8           ControllerIndex;
        SInt8           MouseIndex;
        SInt8           KeyboardIndex;
    };
    UInt8               KeysState;
    SInt8               MouseWheelDelta;
};

namespace Text {

class StyledText
{
public:
    char  pad[0x40];
    UInt8 Flags;
    bool  MayHaveUrl() const { return (Flags & 1) != 0; }
};

class EditorKit
{
public:
    void OnMouseDown(float x, float y, int buttonsState);
    void OnMouseUp(float x, float y, int buttonsState);
    void OnMouseMove(float x, float y);
    char           pad[0xa0];
    unsigned short Flags;
    bool IsMouseCaptured() const { return G_IsBitSet<5>(Flags); }
};

class DocView
{
public:
    char        pad0[0x10];
    StyledText* pDocument;
    char        pad1[0xd8 - 0x18];
    EditorKit*  pEditorKit;
    bool        HasEditorKit() const    { return 0 != pEditorKit; }
    EditorKit*  GetEditorKit() const    { return pEditorKit; }
};

}

class MouseState
{
public:
    WeakPtr<InteractiveObject> TopmostEntity;
    char        pad0[0x30 - 8];
    unsigned    CurButtonsState;
    unsigned    PrevButtonsState;
    Render::PointF LastPosition;
    char        pad1[0x50 - 0x40];
    enum MouseButtonMask { MouseButton_Left = 1 };
    unsigned GetButtonsState() const { return CurButtonsState; }
    Render::PointF GetLastPosition() const { return LastPosition; }
    Ptr<InteractiveObject> GetTopmostEntity() const
    {
        return *const_cast<WeakPtr<InteractiveObject>* >(&TopmostEntity);
    }
};

class MovieImpl
{
public:
    char       pad0[0x21d0];
    MouseState mMouseState[1];

    const MouseState* GetMouseState(unsigned mouseIndex) const
    {
        return mouseIndex >= 1 ? 0 : &mMouseState[mouseIndex];
    }
    MouseState* GetMouseState(unsigned mouseIndex)
    {
        if (mouseIndex >= 1)
            return 0;
        return &mMouseState[mouseIndex];
    }
    void ChangeMouseCursorType(unsigned mouseIndex, unsigned cursorType);
};

class ASRootStandIn
{
public:
    char       pad[0x10];
    MovieImpl* pMovieImpl;
    MovieImpl* GetMovieImpl() const { return pMovieImpl; }
};

class AvmTextFieldBase;

class AvmDisplayObjBase
{
public:
    virtual ~AvmDisplayObjBase();
    virtual void Size();
    virtual void GetMemoryStats();
    virtual void ContainsBlockImpl();
    virtual AvmTextFieldBase* ToAvmTextFieldBase();
};

class AvmTextFieldBase : public AvmDisplayObjBase
{
public:
    virtual void s05(); virtual void s06(); virtual void s07(); virtual void s08(); virtual void s09(); virtual void s10();
    virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16();
    virtual void s17(); virtual void s18(); virtual void s19(); virtual void s20(); virtual void s21(); virtual void s22();

    virtual bool HasStyleSheet() const;
};

class TextFieldDef
{
public:
    char           pad[0x80];
    unsigned short Flags;
    bool WasStatic() const { return G_IsBitSet<12>(Flags); }
};

class DisplayObjectBase : public RefCountNTSImpl
{
public:
    virtual ~DisplayObjectBase();
    virtual void Size();
    virtual void GetMemoryStats();
    virtual void ContainsBlockImpl();
    virtual void AllocateAlignImpl();
    virtual void DeallocateAlignImpl();
    virtual void TryAllocateImpl();
    virtual void GetName();
    virtual void Allocate();
    virtual void Deallocate();
    virtual void PointerInHeap();
    virtual void TotalSize();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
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
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v3a();
    virtual bool GetVisible() const;
    virtual void v3c();
    virtual void v3d();
    virtual void v3e();
    virtual void v3f();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void PropagateMouseEventBase(const EventId& id);
    virtual void v49();
    virtual void v4a();
    virtual void v4b();
    virtual void v4c();
    virtual void v4d();
    virtual void v4e();
    virtual void v4f();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v5a();
    virtual void v5b();
    virtual void v5c();
    virtual void v5d();
    virtual void v5e();
    virtual void v5f();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v6a();
    virtual void v6b();
    virtual void v6c();
    virtual void v6d();
    virtual void v6e();
    virtual void v6f();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    void GetWorldMatrix(Render::Matrix2F* pmat) const;
    bool HasAvmObject() const { return AvmObjOffset != 0; }
    AvmDisplayObjBase* GetAvmObjImpl()
    {
        return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<UInt32*>(this) + AvmObjOffset);
    }
    MovieImpl* GetMovieImpl() const { return pASRoot->GetMovieImpl(); }

    char           pad0[0x10];
    ASRootStandIn* pASRoot;
    char           pad1[0x6d - 0x28];
    UInt8          AvmObjOffset;
    char           pad2[0xd8 - 0x6e];
};

class InteractiveObject : public DisplayObjectBase
{
public:
    void DoMouseDrag(unsigned mouseIndex);
    bool IsInPlayList() const;
    void Scaleform_GFx_InteractiveObject_AddToPlayList();
    void AddToPlayList() { Scaleform_GFx_InteractiveObject_AddToPlayList(); }
    template <class T>
    void ModifyOptimizedPlayListLocal();
};

class TextField : public InteractiveObject
{
public:
    enum LinkEvent { Link_press, Link_release, Link_rollover, Link_rollout };

    enum
    {
        Flags_Html          = 0x2,
        Flags_HandCursor    = 0x20
    };

    struct UrlZone
    {
        void* SavedFmt;
        unsigned HitCount;
        unsigned OverCount;
    };
    struct CSSHolderBase
    {
        virtual ~CSSHolderBase() {}
        virtual char HasASStyleSheet() const;
        RangeDataArray<UrlZone> UrlZones;
        struct MouseStateType
        {
            unsigned UrlZoneIndex;
            bool OverBit;
            bool HitBit;
        } MouseState[1];
    };

    virtual unsigned GetCursorType() const;
    virtual void PropagateMouseEvent(const EventId& id);

    bool IsHtml() const         { return G_IsBitSet<1>(Flags); }
    void SetHandCursor(bool v = true) { (v) ? Flags |= Flags_HandCursor : Flags &= (~Flags_HandCursor); }
    void ClearHandCursor()            { SetHandCursor(false); }
    bool IsHandCursor() const         { return G_IsBitSet<5>(Flags); }
    AvmTextFieldBase* GetAvmTextField()
    {
        return GetAvmObjImpl()->ToAvmTextFieldBase();
    }
    const AvmTextFieldBase* GetAvmTextField() const
    {
        return const_cast<TextField*>(this)->GetAvmObjImpl()->ToAvmTextFieldBase();
    }
    Text::EditorKit* GetEditorKit() const { return pDocument->GetEditorKit(); }
    bool ChangeUrlFormat(LinkEvent event, unsigned mouseIndex, const Range* purlRange = 0);
    bool HasStyleSheet() const
    {
        if (HasAvmObject())
            return GetAvmTextField()->HasStyleSheet();
        return false;
    }
    bool IsUrlUnderMouseCursor(unsigned mouseIndex, Render::PointF* pPnt = 0, Range* purlRangePos = 0);
    bool IsUrlTheSame(unsigned mouseIndex, const Range& urlRange)
{
        bool rv = true;
        if (pCSSData != nullptr)
        {
            for (unsigned i = 0, zonesNum = (unsigned)pCSSData->UrlZones.Count(); zonesNum > i; ++i)
            {
                if (pCSSData->UrlZones[i].Intersects(urlRange))
                {
                    if (pCSSData->MouseState[mouseIndex].UrlZoneIndex != i + 1)
                    {
                        rv = false;
                        break;
                    }
                }
            }
        }
        return rv;
    }

    void NotifyChanged();

    Ptr<TextFieldDef> pDef;
    Ptr<Text::DocView> pDocument;
    char            pad5[0xfc - 0xe8];
    UInt32          Flags;
    char            pad6[0x108 - 0x100];
    CSSHolderBase*  pCSSData;
};

void TextField::PropagateMouseEvent(const EventId& id)
{
    MovieImpl* proot = GetMovieImpl();
    if (!proot || pDef->WasStatic())
        return;

    if (id.Id == EventId::Event_MouseMove)
    {
        InteractiveObject::DoMouseDrag(id.MouseIndex);
    }

    Ptr<InteractiveObject> ptopMostChar = proot->GetMouseState(id.MouseIndex)->GetTopmostEntity();
    bool notifyChanged = false;

    if ((ptopMostChar != this || id.Id == EventId::Event_RollOut) &&
        HasStyleSheet() && IsHtml() && pDocument->pDocument->MayHaveUrl())
    {
        notifyChanged = ChangeUrlFormat(Link_release, id.MouseIndex) || notifyChanged;
        notifyChanged = ChangeUrlFormat(Link_rollout, id.MouseIndex) || notifyChanged;
    }

    if (ptopMostChar == this ||
        (pDocument->HasEditorKit() && GetEditorKit()->IsMouseCaptured()))
    {
        if (!GetVisible())
            return;
        switch(id.Id)
        {
        case EventId::Event_MouseDown:
            {
                if (HasStyleSheet() && IsHtml() && pDocument->pDocument->MayHaveUrl())
                {
                    const MouseState* pms = proot->GetMouseState(id.MouseIndex);

                    Range urlRange;
                    if (IsUrlUnderMouseCursor(id.MouseIndex, 0, &urlRange) &&
                        pCSSData && pCSSData->HasASStyleSheet() && (pms->GetButtonsState() & MouseState::MouseButton_Left))
                    {
                        notifyChanged = ChangeUrlFormat(Link_press, id.MouseIndex, &urlRange) || notifyChanged;
                    }
                }
                if (pDocument->HasEditorKit())
                {
                    const MouseState* __restrict pms = proot->GetMouseState(id.MouseIndex);

                    Render::PointF b;
                    Render::Matrix2F  m;
                    GetWorldMatrix(&m);

                    Render::PointF lp = pms->GetLastPosition();
                    m.TransformByInverse(&b, lp);
                    GetEditorKit()->OnMouseDown(b.x, b.y, pms->GetButtonsState());

                    if (!IsInPlayList())
                        AddToPlayList();
                    ModifyOptimizedPlayListLocal<TextField>();
                }
            }
            break;
        case EventId::Event_MouseUp:
        case EventId::Event_ReleaseOutside:
            {
                if (HasStyleSheet() && IsHtml() && pDocument->pDocument->MayHaveUrl())
                {
                    const MouseState* __restrict pms = proot->GetMouseState(id.MouseIndex);

                    Range urlRange;
                    if (IsUrlUnderMouseCursor(id.MouseIndex, 0, &urlRange) &&
                        pCSSData && pCSSData->HasASStyleSheet() && !(pms->GetButtonsState() & MouseState::MouseButton_Left))
                    {
                        notifyChanged = ChangeUrlFormat(Link_release, id.MouseIndex, &urlRange) || notifyChanged;
                    }
                    notifyChanged = ChangeUrlFormat(Link_release, id.MouseIndex) || notifyChanged;
                }
                if (pDocument->HasEditorKit())
                {
                    const MouseState* __restrict pms = proot->GetMouseState(id.MouseIndex);

                    Render::PointF b;
                    Render::Matrix2F  m;
                    GetWorldMatrix(&m);

                    Render::PointF lp = pms->GetLastPosition();
                    m.TransformByInverse(&b, lp);
                    GetEditorKit()->OnMouseUp(b.x, b.y, pms->GetButtonsState());

                    if (!IsInPlayList())
                        AddToPlayList();
                    ModifyOptimizedPlayListLocal<TextField>();
                }
            }
            break;
        case EventId::Event_MouseMove:
            {
                const MouseState* pms = proot->GetMouseState(id.MouseIndex);
                if (pDocument->HasEditorKit())
                {
                    Render::PointF b;
                    Render::Matrix2F  m;
                    GetWorldMatrix(&m);

                    Render::PointF lp = pms->GetLastPosition();
                    m.TransformByInverse(&b, lp);
                    GetEditorKit()->OnMouseMove(b.x, b.y);
                }
                if (HasStyleSheet() && IsHtml() && pDocument->pDocument->MayHaveUrl())
                {
                    Range urlRange;
                    bool urlIsUnderCursor = IsUrlUnderMouseCursor(id.MouseIndex, 0, &urlRange);

                    if (urlIsUnderCursor)
                    {
                        if (!IsUrlTheSame(id.MouseIndex, urlRange))
                        {
                            notifyChanged = ChangeUrlFormat(Link_release, id.MouseIndex) || notifyChanged;
                            notifyChanged = ChangeUrlFormat(Link_rollout, id.MouseIndex) || notifyChanged;
                        }
                        notifyChanged = ChangeUrlFormat(
                            (pms->GetButtonsState() & MouseState::MouseButton_Left) ? Link_press : Link_rollover,
                            id.MouseIndex, &urlRange) || notifyChanged;
                        SetHandCursor(true);
                    }
                    else
                    {
                        notifyChanged = ChangeUrlFormat(Link_release, id.MouseIndex) || notifyChanged;
                        notifyChanged = ChangeUrlFormat(Link_rollout, id.MouseIndex) || notifyChanged;
                        ClearHandCursor();
                    }
                    proot->ChangeMouseCursorType(id.MouseIndex, GetCursorType());
                }
                else
                {
                    if (IsHtml() && pDocument->pDocument->MayHaveUrl())
                    {
                        SetHandCursor(IsUrlUnderMouseCursor(id.MouseIndex));
                        proot->ChangeMouseCursorType(id.MouseIndex, GetCursorType());
                    }
                    else if (IsHandCursor())
                    {
                        notifyChanged = ChangeUrlFormat(Link_rollout, id.MouseIndex) || notifyChanged;
                        ClearHandCursor();
                        proot->ChangeMouseCursorType(id.MouseIndex, GetCursorType());
                    }
                }
            }
            break;
        default: break;
        }
    }
    if (notifyChanged)
        NotifyChanged();
    PropagateMouseEventBase(id);
}

}}
}   // namespace ns_Scaleform_GFx_TextField_PropagateMouseEvent

// @f4 0x142298370  Scaleform/gfx/GFx_TextField.cpp:152
namespace ns_Scaleform_GFx_TextField_SetFilters {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_TextField.cpp, TextField::SetFilters (with TextField::SetTextFilters and DocView::SetFilters inlined)
// src: PC_PDB_2019 0x142298370

extern void* Scaleform_Render_Text_TextFilter_vftable;

namespace Scaleform {

typedef unsigned char UByte;
typedef unsigned int UInt32;
typedef size_t UPInt;

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl() {}
    void AddRef();
    void Release();
};

class RefCountNTSImplCore;
void Scaleform_RefCountNTSImplCore_dtor(RefCountNTSImplCore* self);

class RefCountNTSImplCore
{
public:
    ~RefCountNTSImplCore() { Scaleform_RefCountNTSImplCore_dtor(this); }
    void* vtable;
    unsigned RefCount;
};

class RefCountBaseNTS : public RefCountNTSImplCore
{
public:
    RefCountBaseNTS() { RefCount = 1; vtable = &Scaleform_Render_Text_TextFilter_vftable; }
    RefCountBaseNTS& operator = (const RefCountBaseNTS&) { return *this; }
};

template<class C> class Ptr
{
public:
    const Ptr<C>& operator = (C* psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }
    C* GetPtr() const { return pObject; }
    operator C* () const { return pObject; }
    C* operator -> () const { return pObject; }
private:
    C* pObject;
};

namespace Render {

class Filter;
class FilterSet;
unsigned Scaleform_Render_FilterSet_GetFilterCount(const FilterSet* fs);

class FilterSet : public RefCountVImpl
{
public:
    unsigned GetFilterCount() const { return Scaleform_Render_FilterSet_GetFilterCount(this); }
    const Filter* GetFilter(UPInt index) const;
};

struct PointF
{
    float x, y;
    PointF(float ax, float ay) : x(ax), y(ay) {}
    PointF& operator = (const PointF& o) { x = o.x; y = o.y; return *this; }
    bool operator == (const PointF& o) const { return x == o.x && y == o.y; }
};

struct Color
{
    union
    {
        UInt32 Raw;
        struct { UByte Blue, Green, Red, Alpha; } Channels;
    };
    void SetRGBA(unsigned r, unsigned g, unsigned b, unsigned a)
    {
        Channels.Red = (UByte)r;
        Channels.Green = (UByte)g;
        Channels.Blue = (UByte)b;
        Channels.Alpha = (UByte)a;
    }
    bool operator == (const Color& c) const { return Raw == c.Raw; }
};

struct BlurFilterParams
{
    unsigned            Mode;
    unsigned            Passes;
    float               BlurX, BlurY;
    PointF              Offset;
    float               Strength;
    Color               Colors[2];

    BlurFilterParams()
        : Mode(0), Passes(1), BlurX(100), BlurY(100), Offset(0,0), Strength(1)
    {
        Colors[0].SetRGBA(0,0,0,0xFF);
        Colors[1].SetRGBA(0,0,0,0);
    }

    bool operator==(const BlurFilterParams& b) const
    {
        return (Mode == b.Mode && BlurX == b.BlurX && BlurY == b.BlurY && Passes == b.Passes);
    }

    BlurFilterParams& operator = (const BlurFilterParams& b)
    {
        Mode = b.Mode;
        Passes = b.Passes;
        BlurX = b.BlurX;
        BlurY = b.BlurY;
        float sx = b.Offset.x, sy = b.Offset.y;
        Offset.x = sx;
        Offset.y = sy;
        Strength = b.Strength;
        Colors[0] = b.Colors[0];
        Colors[1] = b.Colors[1];
        return *this;
    }

    bool EqualsAll(const BlurFilterParams& b) const;
};

namespace Text {

struct TextFilter : public RefCountBaseNTS
{
    float            BlurX, BlurY;
    float            BlurStrength;
    BlurFilterParams ShadowParams;
    unsigned         ShadowFlags;
    float            ShadowAngle, ShadowDistance;
    UByte            ShadowAlpha;

    TextFilter()
    {
        SetDefaultShadow();
    }

    void SetDefaultShadow();
    void LoadFilterDesc(const Filter* filter);

    bool operator==(const TextFilter& f)
    {
        return  BlurX         ==  f.BlurX &&
                BlurY         ==  f.BlurY &&
                BlurStrength  ==  f.BlurStrength &&
                ShadowParams.EqualsAll(f.ShadowParams) &&
                ShadowFlags   ==  f.ShadowFlags &&
                ShadowAlpha   ==  f.ShadowAlpha &&
                ShadowAngle   ==  f.ShadowAngle &&
                ShadowDistance==  f.ShadowDistance &&
                ShadowAngle   ==  f.ShadowAngle;
    }
};

class DocView
{
public:
    bool SetFilters(const TextFilter& f) { if ( Filter == f ) { return false; } Filter = f; return true; }
private:
    char       pad[0xe0];
    TextFilter Filter;
};

}

class TreeNode
{
public:
    virtual ~TreeNode() {}
};

class TreeText : public TreeNode
{
public:
    void NotifyLayoutChanged();
};

}

namespace GFx {

class DisplayObjectBase
{
public:
    virtual ~DisplayObjectBase() {}
    Render::TreeNode* GetRenderNode() const;
private:
    char pad[0xd0];
};

class TextField : public DisplayObjectBase
{
public:
    virtual void SetFilters(const Render::FilterSet* filters);

private:
    void SetTextFilters(const Render::Text::TextFilter& f)
    {
        if (pDocument)
        {
            if (pDocument->SetFilters(f))
                SetDirtyFlag();
        }
    }

    void SetDirtyFlag()
    {
        static_cast<Render::TreeText*>(GetRenderNode())->NotifyLayoutChanged();
    }

    void*                                    pDef;
    Ptr<Render::Text::DocView>               pDocument;
    void*                                    pBinding;
    Ptr<Render::FilterSet>                   pFilters;
};

}

}

namespace Scaleform { namespace GFx {

// src: PC_PDB_2019 0x142298370
void TextField::SetFilters(const Render::FilterSet* filters)
{
    using namespace Render;
    using namespace Render::Text;
    if (!filters)
        return;

    pFilters = const_cast<FilterSet*>(filters);
    TextFilter tf;
    for (unsigned i = 0; i< filters->GetFilterCount(); i++)
    {
        const Filter* filter = filters->GetFilter(i);
        if ( filter )
            tf.LoadFilterDesc(filter);
    }

    SetTextFilters(tf);
}

}}
}   // namespace ns_Scaleform_GFx_TextField_SetFilters
