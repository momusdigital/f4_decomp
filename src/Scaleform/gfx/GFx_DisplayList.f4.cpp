// Functions of Scaleform/gfx/GFx_DisplayList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <string.h>

// @f4 0x142205f40  Scaleform/gfx/GFx_DisplayList.cpp:208
namespace ns_Scaleform_GFx_DisplayList_GetDisplayObjectByName {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    unsigned int RefCount;
    unsigned int HashFlags;
    unsigned int Size;
};

extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* pNode);
extern "C" void Scaleform_GFx_ASStringNode_ResolveLowercase_Impl(ASStringNode* pNode);

class ASString {
public:
    ASStringNode* pNode;

    ASString() {}
    ~ASString() {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(node);
        }
    }

    bool Compare_CaseInsensitive_Resolved(const ASString& str) const {
        if (!pNode->pLower)
            Scaleform_GFx_ASStringNode_ResolveLowercase_Impl(pNode);
        return str.pNode->pLower == pNode->pLower;
    }
};

class DisplayObject;

class DisplayObjectBase {
public:
    char pad[0x6b];
    unsigned char Flags;
};

class DisplayObject : public DisplayObjectBase {
public:
    ASString GetName() const;
};

class DisplayList {
public:
    struct DisplayEntry {
        DisplayObjectBase* pCharacter;
        unsigned int TreeIndex;
        unsigned int MaskTreeIndex;
    };

    struct DisplayArrayData {
        DisplayEntry* Data;
        unsigned __int64 Size;
        unsigned __int64 Policy;
    };

    struct DisplayArray {
        DisplayArrayData Data;
    };

    DisplayArray DisplayObjectArray;
    void* DepthToIndexMap;
    mutable DisplayObject* pCachedChar;
    unsigned short ModId;
    unsigned char Flags;

    // src: PC_PDB_2019 0x142205f40
    DisplayObject* GetDisplayObjectByName(const ASString& name, bool caseSensitive) const;
};

// src: PC_PDB_2019 0x142205f40
DisplayObject* DisplayList::GetDisplayObjectByName(const ASString& name, bool caseSensitive) const
{
    if (name.pNode->Size == 0)
        return nullptr;

    DisplayObjectBase* pCharacter = nullptr;

    if (caseSensitive) {
        if (pCachedChar && pCachedChar->GetName().pNode == name.pNode)
            return pCachedChar;

        const unsigned __int64 size = DisplayObjectArray.Data.Size;
        for (unsigned __int64 i = 0; i < size; ++i) {
            DisplayObjectBase* pEntryChar = DisplayObjectArray.Data.Data[i].pCharacter;
            if (pEntryChar && (pEntryChar->Flags & 1) != 0 &&
                ((DisplayObject*)pEntryChar)->GetName().pNode == name.pNode) {
                pCharacter = pEntryChar;
                break;
            }
        }
    } else {
        if (!name.pNode->pLower)
            Scaleform_GFx_ASStringNode_ResolveLowercase_Impl(name.pNode);

        if (pCachedChar && pCachedChar->GetName().Compare_CaseInsensitive_Resolved(name))
            return pCachedChar;

        const unsigned __int64 size = DisplayObjectArray.Data.Size;
        for (unsigned __int64 i = 0; i < size; ++i) {
            DisplayObjectBase* pEntryChar = DisplayObjectArray.Data.Data[i].pCharacter;
            if (pEntryChar && (pEntryChar->Flags & 1) != 0 &&
                ((DisplayObject*)pEntryChar)->GetName().Compare_CaseInsensitive_Resolved(name)) {
                pCharacter = pEntryChar;
                break;
            }
        }
    }

    if (pCharacter) {
        pCachedChar = (DisplayObject*)pCharacter;
    } else {
        pCachedChar = nullptr;
    }
    return pCachedChar;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_DisplayList_GetDisplayObjectByName

// @f4 0x1422065a0  Scaleform/gfx/GFx_DisplayList.cpp:922
#ifdef __clang__
namespace ns_Scaleform_Render_TreeContainer_GetAt {
    void* Scaleform_Render_TreeContainer_GetAt(void*, unsigned __int64);
}
#endif
namespace ns_Scaleform_GFx_DisplayList_InsertIntoRenderTree {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_DisplayList.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1422065a0
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
}
namespace Scaleform {
    typedef double  Double;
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
class   WeakPtrProxy;
class RefCountImplCore
{
protected:
    int    RefCount;
};
class RefCountNTSImplCore
{
protected:
    mutable int    RefCount;
public:
     virtual ~RefCountNTSImplCore();
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
protected:
    mutable WeakPtrProxy*   pWeakProxy;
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
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr(C &robj) : pObject(&robj)
    { }
    inline Ptr(C *pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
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
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform { namespace Alg {
template <typename T>   inline const T PMin(const T a, const T b)
{
    typedef char assertion_failed___FILE___74[2*!!(sizeof(T) == sizeof(UPInt))-1] ;;
    return (a < b) ? a : b;
}
}}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx {
class InteractiveObject;
}}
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
typedef Point<float> PointF;
typedef Rect<float>  RectF;
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
typedef Matrix2x4<float> Matrix2F;
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix4x4;
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
    typedef Matrix3x4<float> Matrix3F;
}}
namespace Scaleform { namespace Render {
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform {
namespace GFx {
using Render::RectF;
using Render::PointF;
using Render::Matrix2F;
using Render::Matrix3F;
using Render::Matrix4F;
}}
namespace Scaleform { namespace GFx {
class ResourceId
{
};
class FileTypeConstants
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
};
}}
namespace Scaleform {
namespace GFx {
class MovieDefImpl;
class CharacterDef : public Resource
{
};
}}
namespace Scaleform {
namespace GFx {
    class MovieImpl;
    class LoadProcess;
}
}
namespace Scaleform {
namespace GFx {
struct  TagInfo;
class StateBag : public FileTypeConstants
{
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
public:
    virtual ~LogBase () ;
};
}}
namespace Scaleform { namespace Render {
class FilterSet;
enum BlendMode
{
    Blend_None          = 0,
    Blend_Normal        = 1,
    Blend_Layer         = 2,
    Blend_Multiply      = 3,
    Blend_Screen        = 4,
    Blend_Lighten       = 5,
    Blend_Darken        = 6,
    Blend_Difference    = 7,
    Blend_Add           = 8,
    Blend_Subtract      = 9,
    Blend_Invert        = 10,
    Blend_Alpha         = 11,
    Blend_Erase         = 12,
    Blend_Overlay       = 13,
    Blend_HardLight     = 14,
    Blend_Overwrite,
    Blend_OverwriteAll,
    Blend_FullAdditive,
    Blend_FilterBlend,
    Blend_Ignore,
    Blend_Count,
    Blend_Invalid,
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
    template<class C> struct NonlocalCloneArg;
}
    using ContextImpl::Context;
    using ContextImpl::ContextData_ImplMixin;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
struct EntryPage;
struct SnapshotPage;
class EntryData;
class EntryChange;
class Entry
{
protected:
    union {
        Entry*      pPrev;
        EntryChange*pChange;
    };
    union {
        Entry*      pNext;
        UPInt       RefCount;
    };
    void            destroyHelper();
public:
    inline const EntryData* GetReadOnlyDataBase() const;
    inline void         AddRef()      { RefCount++; }
    inline void         Release()     { if (--RefCount == 0) destroyHelper(); }
};
class EntryData
{
public:
    enum EntryType
    {
        ET_Base,
        ET_Root,
        ET_Container,
        ET_Shape,
        ET_Mesh,
        ET_Text
    };
};
class EntryRef
{
    EntryPage* pPage;
    unsigned   Index;
public:
    inline EntryRef(const Entry* pentry);
    inline EntryData*       GetData() const;
};
struct EntryPageBase : public ListNode<EntryPageBase>
{
    SnapshotPage*   pSnapshotPage;
};
enum {
    EntryPageAllocAlign = 0x1000,
    EntryPageAllocSize  = 0x1000 - sizeof(void*),
    PageEntryCount      = (EntryPageAllocSize - sizeof(EntryPageBase)) / sizeof(Entry)
};
struct EntryPage : public EntryPageBase
{
    Entry           Entries[PageEntryCount];
};
struct SnapshotPage : public ListNode<SnapshotPage>
{
    EntryData*      pData[PageEntryCount];
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
    typedef ContextImpl::EntryData      EntryData;
    template<class T>
    T*      CreateEntry();
};
const EntryData* Entry::GetReadOnlyDataBase() const
{
    return EntryRef(this).GetData();
}
EntryRef::EntryRef(const Entry* pentry)
{
    pPage = (EntryPage*)( ((UPInt)pentry) & ~(UPInt)(EntryPageAllocAlign-1) );
    Index = unsigned(pentry - &pPage->Entries[0]);
}
EntryData* EntryRef::GetData() const
{
    return pPage->pSnapshotPage->pData[Index];
}
template <class C, class B>
class ContextData_ImplMixin : public B
{
};
}}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
public:
    class NodeData : public Context::EntryData
    {
    };
    void        SetMaskNode(TreeNode* node);
};
class TreeNodeArray
{
public:
    enum {
        FixedStoreSize = 2,
        FirstNodeSize  = 2,
        RoundMultiple  = 4,
        RoundMask      = RoundMultiple-1
    };
    struct ArrayData
    {
        TreeNode*       pNodes[FirstNodeSize];
    };
    union  {
        TreeNode*  pNodes[FixedStoreSize];
        UPInt      pData[FixedStoreSize];
    };
    static bool       hasArrayDataBit(UPInt data)  { return (data & 1) != 0; }
    static ArrayData* toArrayData(UPInt data)      { return (ArrayData*)(data & ~(UPInt)1); }
    bool        hasArrayData() const  { return hasArrayDataBit(pData[0]); }
    ArrayData*  getArrayData() const  { return toArrayData(pData[0]); }
public:
    TreeNode* GetAt(UPInt index) const
    {
        TreeNode*const* nodes;
        if (hasArrayData())
        {
            ArrayData* data = getArrayData();
            nodes = data->pNodes;
        }
        else
        {
            nodes = pNodes;
        }
        return nodes[index];
    }
};
class TreeContainer : public TreeNode
{
public:
    class NodeData : public ContextData_ImplMixin<NodeData, TreeNode::NodeData>
    {
    public:
        TreeNodeArray Children;
    };
     inline const NodeData* GetReadOnlyData() const { return (const NodeData*)Entry::GetReadOnlyDataBase(); }
    bool        Insert(UPInt index, TreeNode* pnode);
    void        Remove(UPInt index, UPInt count);
    TreeNode* GetAt(UPInt index) const
    {
#ifdef __clang__
        // The reduced Entry and SnapshotPage above omit the page metadata.
        // Use the same out-of-line lookup as the original call at 0x142206732.
        return static_cast<TreeNode*>(ns_Scaleform_Render_TreeContainer_GetAt::
            Scaleform_Render_TreeContainer_GetAt(const_cast<TreeContainer*>(this), index));
#else
        return GetReadOnlyData()->Children.GetAt(index);
#endif
    }
};
}}
namespace Scaleform {
namespace GFx {
class Movie : public RefCountBase<Movie, StatMV_Other_Mem>, public StateBag
{
};
}}
namespace Scaleform {
namespace GFx {
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, StatMV_Other_Mem>
{
protected:
    MovieImpl*          pMovieImpl;
public:
    inline MovieImpl* GetMovieImpl() const  { return pMovieImpl; }
    virtual void SetMovie(MovieImpl* pmovie);
};
}}
namespace Scaleform {
namespace GFx {
using Render::FilterSet;
class FontManager;
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
                          public LogBase<DisplayObjectBase>
{
public:
    enum
    {
        INVALID_DEPTH                   = -1
    };
    typedef Matrix2F                    Matrix;
    typedef Render::BlendMode           BlendType;
    struct GeomDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
    struct IndirectTransformDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
    struct PerspectiveDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
protected:
    enum FlagMasks
    {
        Mask_Scale9GridExists   = 0x01,
        Mask_TopmostLevel       = 0x02,
        Mask_HitTestNegative    = 0x04,
        Mask_HitTestPositive    = 0x08,
        Mask_HitTest            = Mask_HitTestNegative | Mask_HitTestPositive,
        Mask_Unloaded           = 0x10,
        Mask_JustLoaded         = 0x20,
        Mask_MarkedForRemove    = 0x40,
        Mask_InteractiveObject  = 0x80,
        Mask_ScriptableObject   = 0x100,
        Mask_DisplayObjContainer= 0x200,
        Mask_Sprite             = 0x400,
        Mask_MovieClip          = 0x800,
        Mask_Unloading          = 0x1000,
        Mask_Loaded             = 0x2000,
        Mask_Visible            = 0x4000,
        Mask_IndirectTransform  = 0x8000
    };
    virtual Ptr<Render::TreeNode>   CreateRenderNode(Render::Context& context) const =0;
public:
    int                     GetDepth() const                    { return Depth; }
    virtual const Matrix&   GetMatrix() const;
    virtual void            SetMatrix(const Matrix& m);
    virtual const Matrix3F& GetMatrix3D() const;
    virtual void            SetMatrix3D(const Matrix3F& m);
    virtual bool            GetProjectionMatrix3D(Matrix4F *m, bool bInherit=false) const;
    virtual void            SetProjectionMatrix3D(const Matrix4F& m);
    virtual void            ClearProjectionMatrix3D();
    virtual bool            GetViewMatrix3D(Matrix3F *m, bool bInherit=false) const;
    virtual void            SetViewMatrix3D(const Matrix3F& m);
    virtual void            ClearViewMatrix3D();
    virtual void            UpdateViewAndPerspective();
    virtual void            UpdateTransform3D();
    virtual bool            Has3D() ;
	virtual BlendType       GetBlendMode() const;
	virtual void            SetBlendMode(BlendType blend);
    virtual float           GetRatio() const ;
    virtual void            SetRatio(float)  ;
    UInt16                  GetClipDepth() const                { return ClipDepth; }
    virtual void            SetScale9Grid(const RectF& rect);
    virtual void            PropagateScale9GridExists() ;
    virtual void            SetX(Double x);
    virtual Double          GetX() const;
    virtual void            SetY(Double y);
    virtual Double          GetY() const;
    virtual void            SetZ(Double yz);
    virtual Double          GetZ() const;
    virtual void            SetXScale(Double xscale);
    virtual Double          GetXScale() const;
    virtual void            SetYScale(Double yscale);
    virtual Double          GetYScale() const;
    virtual void            SetZScale(Double zscale);
    virtual Double          GetZScale() const;
    virtual void            SetRotation(Double rotation);
    virtual Double          GetRotation() const;
    virtual void            SetXRotation(Double xrotation);
    virtual Double          GetXRotation() const;
    virtual void            SetYRotation(Double yrotation);
    virtual Double          GetYRotation() const;
    virtual void            SetFOV(Double fovdeg);
    virtual Double          GetFOV() const;
    virtual void            SetFocalLength(Double focalLength);
    virtual Double          GetFocalLength() const;
    virtual void            SetProjectionCenter(PointF projCenter);
    virtual PointF          GetProjectionCenter() const;
    virtual void            SetWidth(Double width);
    virtual Double          GetWidth() const;
    virtual void            SetHeight(Double height);
    virtual Double          GetHeight() const;
    virtual Double          GetMouseX() const ;
    virtual Double          GetMouseY() const ;
    virtual bool            GetAcceptAnimMoves() const          ;
    virtual bool            GetContinueAnimationFlag() const    ;
    virtual void            SetAcceptAnimMoves(bool accept)     ;
    virtual bool            GetCacheAsBitmap() const;
    virtual void            SetCacheAsBitmap(bool enable);
    virtual void            SetFilters(const FilterSet* filters);
    virtual const FilterSet*GetFilters() const;
    virtual void            SetVisible(bool visible)            ;
    virtual bool            GetVisible() const                  ;
    virtual void            ForceShutdown () ;
    virtual RectF           GetBounds(const Matrix &t) const     ;
    virtual RectF           GetRectBounds(const Matrix &t) const ;
    virtual bool            PointTestLocal(const Render::PointF &pt, UInt8 hitTestMask = 0) const;
    struct TopMostDescr
    {
    };
    enum TopMostResult
    {
        TopMost_Found           = 1,
        TopMost_FoundNothing    = 2,
        TopMost_Continue        = 3
    };
    virtual TopMostResult       GetTopMostMouseEntity(const Render::PointF &pt, TopMostDescr* pdescr);
    virtual CharacterDef*   GetCharacterDef() const            = 0;
    virtual MovieDefImpl*   GetResourceMovieDef() const ;
    virtual FontManager*    GetFontManager() const      ;
    virtual InteractiveObject* GetTopParent(bool ignoreLockRoot = false) const;
    Render::TreeNode*       GetRenderNode() const;
    virtual Render::TreeContainer* GetRenderContainer() ;
    Render::Context&        GetRenderContext() const;
public:
    bool HasIndirectTransform() const { return (Flags & Mask_IndirectTransform) != 0; }
    MovieImpl*        GetMovieImpl() const    { return pASRoot->GetMovieImpl(); }
protected:
    ASMovieRootBase*        pASRoot;
    ResourceId              Id;
    int                     Depth;
    unsigned                CreateFrame;
    union
    {
        InteractiveObject*  pParent;
        DisplayObjectBase*  pParentChar;
    };
    mutable float           LastHitTestX;
    mutable Ptr<Render::TreeNode> pRenNode;
    GeomDataType*           pGeomData;
    PerspectiveDataType*    pPerspectiveData;
    IndirectTransformDataType* pIndXFormData;
    UInt16                  ClipDepth;
    mutable UInt16          Flags;
};
}}
namespace Scaleform { namespace GFx {
class DisplayList : public NewOverrideBase<StatMV_MovieClip_Mem>
{
public:
    enum
    {
        INVALID_DEPTH                   = DisplayObjectBase::INVALID_DEPTH,
        THRESHOLD_CNT                   = 10
    };
    class DisplayEntry
    {
    private:
        DisplayObjectBase*          pCharacter;
    public:
        unsigned                    TreeIndex;
        unsigned                    MaskTreeIndex;
    public:
        DisplayObjectBase* GetDisplayObject() const
        {
            return pCharacter;
        }
        int     GetDepth() const            { return GetDisplayObject()->GetDepth(); }
        int     GetClipDepth() const        { return GetDisplayObject()->GetClipDepth(); }
        bool    IsInRenderTree() const { return TreeIndex != ~0u; }
        bool    IsMaskedTreeNode() const { return MaskTreeIndex != ~0u; }
    };
private:
    ArrayLH<DisplayEntry>  DisplayObjectArray;
private:
    void InsertIntoRenderTree(DisplayObjectBase* owner, UPInt index);
};
}}
namespace Scaleform {
namespace GFx {
class MovieImpl : public Movie
{
public:
    void                UpdateTransformParent(DisplayObjectBase* obj, DisplayObjectBase* transfParent);
};
}}
namespace Scaleform { namespace GFx {
void    DisplayList::InsertIntoRenderTree(DisplayObjectBase* owner, UPInt index)
{
    DisplayEntry& di = DisplayObjectArray[index];
    if (di.GetDisplayObject()->HasIndirectTransform())
    {
        owner->GetMovieImpl()->UpdateTransformParent(di.GetDisplayObject(), owner);
        return;
    }
    Render::TreeContainer* pcontainerNode = owner->GetRenderContainer();
    DisplayObjectBase* ch = di.GetDisplayObject();
    Ptr<Render::TreeNode> renNode = ch->GetRenderNode();
    bool masked = false;
    if (index == 0)
        di.TreeIndex = 0;
    else
    {
        SPInt prevIdx = (SPInt)Alg::PMin(index - 1, DisplayObjectArray.GetSize()-1);
        while (prevIdx >= 0 && (!DisplayObjectArray[prevIdx].IsInRenderTree()))
            --prevIdx;
        if (prevIdx < 0)
            di.TreeIndex = 0;
        else
        {
            const DisplayEntry& prevDE = DisplayObjectArray[prevIdx];
            if (prevDE.GetClipDepth() != 0 || prevDE.MaskTreeIndex != ~0u)
            {
                UPInt maskEntryIdx = prevIdx;
                UPInt alreadyMaskedEntries = 0;
                while (maskEntryIdx > 0 && (DisplayObjectArray[maskEntryIdx].IsMaskedTreeNode() || !DisplayObjectArray[maskEntryIdx].IsInRenderTree()))
                {
                    if (DisplayObjectArray[maskEntryIdx].IsInRenderTree())
                        ++alreadyMaskedEntries;
                    --maskEntryIdx;
                }
                const DisplayEntry& maskEntry = DisplayObjectArray[maskEntryIdx];
                if (ch->GetDepth() <= maskEntry.GetClipDepth() &&
                    (ch->GetDepth() > maskEntry.GetDepth() || ch->GetDepth() == INVALID_DEPTH))
                {
                    masked = true;
                    di.TreeIndex     = maskEntry.TreeIndex;
                    di.MaskTreeIndex = (unsigned)alreadyMaskedEntries;
                    Render::TreeContainer* maskNode = static_cast<Render::TreeContainer*>(pcontainerNode->GetAt(maskEntry.TreeIndex));
                    if (ch->GetClipDepth() == 0)
                    {
                        maskNode->Insert(di.MaskTreeIndex, renNode);
                    }
                    else
                    {
                        Ptr<Render::TreeContainer> node = *owner->GetRenderContext().CreateEntry<Render::TreeContainer>();
                        node->SetMaskNode(renNode);
                        maskNode->Insert(di.MaskTreeIndex, node);
                    }
                    for (UPInt i = index + 1; i < DisplayObjectArray.GetSize() &&
                        DisplayObjectArray[i].GetDepth() <= maskEntry.GetClipDepth() &&
                        DisplayObjectArray[i].GetDepth() > maskEntry.GetDepth(); ++i)
                    {
                        if (DisplayObjectArray[i].IsInRenderTree())
                        {
                            ++DisplayObjectArray[i].MaskTreeIndex;
                        }
                    }
                }
            }
            if (!masked)
            {
                di.TreeIndex = prevDE.TreeIndex + 1;
            }
        }
    }
    int treeIndexDelta = 1;
    if (!masked)
    {
        UPInt updateFromIndex = index + 1;
        if (ch->GetClipDepth() != 0)
        {
            Ptr<Render::TreeContainer> maskNode = *owner->GetRenderContext().CreateEntry<Render::TreeContainer>();
            maskNode->SetMaskNode(renNode);
            if (index + 1 < DisplayObjectArray.GetSize())
            {
                unsigned tidx = DisplayObjectArray[index + 1].TreeIndex;
                while (!DisplayObjectArray[index + 1].IsInRenderTree())
                {
                    ++updateFromIndex;
                    ++index;
                    if (index + 1 < DisplayObjectArray.GetSize())
                        tidx = DisplayObjectArray[index + 1].TreeIndex;
                    else
                        break;
                }
                if (tidx != ~0u)
                {
                    for (UPInt i = index + 1, j = 0;
                        i < DisplayObjectArray.GetSize() &&
                        DisplayObjectArray[i].GetDepth() <= ch->GetClipDepth() &&
                        DisplayObjectArray[i].GetDepth() > ch->GetDepth(); ++i)
                    {
                        DisplayEntry& de = DisplayObjectArray[i];
                        ++updateFromIndex;
                        if (!de.IsInRenderTree())
                        {
                            continue;
                        }
                        if (de.GetClipDepth() != 0)
                            break;
                        Ptr<Render::TreeNode> tnode = pcontainerNode->GetAt(tidx);
                        pcontainerNode->Remove(tidx, 1);
                        de.TreeIndex     = di.TreeIndex;
                        de.MaskTreeIndex = (unsigned)j;
                        maskNode->Insert(de.MaskTreeIndex, tnode);
                        --treeIndexDelta;
                        ++j;
                    }
                }
            }
            pcontainerNode->Insert(di.TreeIndex, maskNode);
        }
        else
        {
            pcontainerNode->Insert(di.TreeIndex, renNode);
        }
        for (UPInt i = updateFromIndex; i < DisplayObjectArray.GetSize(); ++i)
        {
            DisplayEntry& de = DisplayObjectArray[i];
            if (de.TreeIndex != ~0u)
            {
                de.TreeIndex += treeIndexDelta;
            }
        }
    }
}
}}
}   // namespace ns_Scaleform_GFx_DisplayList_InsertIntoRenderTree

// @f4 0x142206aa0  Scaleform/gfx/GFx_DisplayList.cpp:717
namespace ns_Scaleform_GFx_DisplayList_MarkAllEntriesForRemoval {
// src: PC_PDB_2019 0x142206aa0
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_DisplayList.cpp line 716 (DisplayList::MarkAllEntriesForRemoval)
// Layouts: GFx_DisplayList.h (DisplayList, DisplayEntry), GFx_DisplayObject.h (DisplayObjectBase), SF_RefCount.h (Ptr)

namespace Scaleform {

typedef size_t UPInt;

namespace GFx {

class DisplayObjectBase
{
public:
    UPInt       Stub0;
    int         RefCount;
    int         Stub1;
    UPInt       Stub2[3];
    int         Stub3;
    int         Depth;
    unsigned    CreateFrame;
    char        Stub4[54];
    unsigned short Flags;

    void Scaleform_RefCountNTSImpl_Release();
};

template<class C>
class Ptr
{
protected:
    C* pObject;

public:
    Ptr() : pObject(0) { }
    Ptr(C* p) : pObject(p) { if (pObject) pObject->RefCount++; }
    ~Ptr() { if (pObject) pObject->Scaleform_RefCountNTSImpl_Release(); }
    C* operator->() const { return pObject; }
    C* GetPtr() const { return pObject; }
};

class DisplayList
{
public:
    class DisplayEntry
    {
    public:
        DisplayObjectBase* pCharacter;
        unsigned           TreeIndex;
        unsigned           MaskTreeIndex;

        DisplayObjectBase* GetDisplayObject() const { return pCharacter; }
        void MarkForRemove(bool f) { if (f) pCharacter->Flags |= 0x40; }
    };

    template<class T>
    struct ArrayStub
    {
        T*    pData;
        UPInt Size;
        UPInt Capacity;

        UPInt GetSize() const { return Size; }
        T& operator[](UPInt i) { return pData[i]; }
    };

    void MarkAllEntriesForRemoval(DisplayObjectBase* owner, unsigned targetFrame);
    void RemoveFromRenderTree(DisplayObjectBase* owner, UPInt index);

    ArrayStub<DisplayEntry> DisplayObjectArray;
};

void DisplayList::MarkAllEntriesForRemoval(DisplayObjectBase* owner, unsigned targetFrame)
{
    UPInt i, n = DisplayObjectArray.GetSize();
    for (i = 0; i < n; i++)
    {
        DisplayEntry& de = DisplayObjectArray[i];
        Ptr<DisplayObjectBase> ch = de.GetDisplayObject();

        int depth = ch->Depth;
        if (!ch.GetPtr() || (depth >= 0 && depth < 16384 && ch->CreateFrame > targetFrame))
        {
            de.MarkForRemove(true);
            RemoveFromRenderTree(owner, i);
        }
    }
}

} // namespace GFx

} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_DisplayList_MarkAllEntriesForRemoval

// @f4 0x142207360  Scaleform/gfx/GFx_DisplayList.cpp:433
namespace ns_Scaleform_GFx_DisplayList_ReplaceDisplayObject {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_DisplayList.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142207360
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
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
class   WeakPtrProxy;
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
protected:
    mutable int    RefCount;
public:
     virtual ~RefCountNTSImplCore();
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
    inline void    AddRef() const { RefCount++; }
     void    Release() const;
};
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
protected:
    mutable WeakPtrProxy*   pWeakProxy;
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
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr(C *pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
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
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx {
class EventId;
class InteractiveObject;
}}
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
typedef Point<float> PointF;
typedef Rect<float>  RectF;
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
public:
    static const unsigned Rows = 2;
    T   M[Rows][4];
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
typedef Matrix2x4<float> Matrix2F;
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix4x4;
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
    typedef Matrix3x4<float> Matrix3F;
}}
namespace Scaleform { namespace Render {
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform { namespace Render {
class Cxform
{
public:
    __declspec(align(16)) float M[2][4];
};
}}
namespace Scaleform {
namespace GFx {
using Render::Cxform;
using Render::RectF;
using Render::PointF;
using Render::Matrix2F;
using Render::Matrix3F;
using Render::Matrix4F;
}}
namespace Scaleform {
class   AcquireInterface
{
};
class   Waitable : public RefCountBase<Waitable, Stat_Default_Mem>
{
};
}
namespace Scaleform { namespace GFx {
class ResourceId
{
};
class FileTypeConstants
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
};
}}
namespace Scaleform {
namespace GFx {
class MovieDefImpl;
class CharacterDef : public Resource
{
};
}}
namespace Scaleform {
namespace GFx {
    class MovieImpl;
    class LoadProcess;
}
}
namespace Scaleform {
namespace GFx {
struct  TagInfo;
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
public:
    virtual ~LogBase () ;
};
}}
namespace Scaleform { namespace Render {
class FilterSet;
enum BlendMode
{
    Blend_None          = 0,
    Blend_Normal        = 1,
    Blend_Layer         = 2,
    Blend_Multiply      = 3,
    Blend_Screen        = 4,
    Blend_Lighten       = 5,
    Blend_Darken        = 6,
    Blend_Difference    = 7,
    Blend_Add           = 8,
    Blend_Subtract      = 9,
    Blend_Invert        = 10,
    Blend_Alpha         = 11,
    Blend_Erase         = 12,
    Blend_Overlay       = 13,
    Blend_HardLight     = 14,
    Blend_Overwrite,
    Blend_OverwriteAll,
    Blend_FullAdditive,
    Blend_FilterBlend,
    Blend_Ignore,
    Blend_Count,
    Blend_Invalid,
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class EntryData;
class Entry
{
};
class EntryData
{
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
};
}}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
};
class TreeContainer : public TreeNode
{
};
}}
namespace Scaleform {
namespace GFx {
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, StatMV_Other_Mem>
{
};
}}
namespace Scaleform {
namespace GFx {
using Render::FilterSet;
class FontManager;
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
                          public LogBase<DisplayObjectBase>
{
public:
    typedef Matrix2F                    Matrix;
    typedef Render::BlendMode           BlendType;
    struct GeomDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
    struct IndirectTransformDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
    struct PerspectiveDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
protected:
    enum FlagMasks
    {
        Mask_Scale9GridExists   = 0x01,
        Mask_TopmostLevel       = 0x02,
        Mask_HitTestNegative    = 0x04,
        Mask_HitTestPositive    = 0x08,
        Mask_HitTest            = Mask_HitTestNegative | Mask_HitTestPositive,
        Mask_Unloaded           = 0x10,
        Mask_JustLoaded         = 0x20,
        Mask_MarkedForRemove    = 0x40,
        Mask_InteractiveObject  = 0x80,
        Mask_ScriptableObject   = 0x100,
        Mask_DisplayObjContainer= 0x200,
        Mask_Sprite             = 0x400,
        Mask_MovieClip          = 0x800,
        Mask_Unloading          = 0x1000,
        Mask_Loaded             = 0x2000,
        Mask_Visible            = 0x4000,
        Mask_IndirectTransform  = 0x8000
    };
    virtual Ptr<Render::TreeNode>   CreateRenderNode(Render::Context& context) const =0;
public:
    int                     GetDepth() const                    { return Depth; }
    void                    SetDepth(int d)                     { Depth = d; }
    virtual const Matrix&   GetMatrix() const;
    virtual void            SetMatrix(const Matrix& m);
    virtual const Matrix3F& GetMatrix3D() const;
    virtual void            SetMatrix3D(const Matrix3F& m);
    virtual bool            GetProjectionMatrix3D(Matrix4F *m, bool bInherit=false) const;
    virtual void            SetProjectionMatrix3D(const Matrix4F& m);
    virtual void            ClearProjectionMatrix3D();
    virtual bool            GetViewMatrix3D(Matrix3F *m, bool bInherit=false) const;
    virtual void            SetViewMatrix3D(const Matrix3F& m);
    virtual void            ClearViewMatrix3D();
    virtual void            UpdateViewAndPerspective();
    virtual void            UpdateTransform3D();
    virtual bool            Has3D() ;
    const Cxform&           GetCxform() const;
    void                    SetCxform(const Cxform& cx);
	virtual BlendType       GetBlendMode() const;
	virtual void            SetBlendMode(BlendType blend);
    virtual float           GetRatio() const ;
    virtual void            SetRatio(float)  ;
    void                    SetClipDepth(UInt16 d)              { ClipDepth = d; }
    virtual void            SetScale9Grid(const RectF& rect);
    virtual void            PropagateScale9GridExists() ;
    virtual void            SetX(Double x);
    virtual Double          GetX() const;
    virtual void            SetY(Double y);
    virtual Double          GetY() const;
    virtual void            SetZ(Double yz);
    virtual Double          GetZ() const;
    virtual void            SetXScale(Double xscale);
    virtual Double          GetXScale() const;
    virtual void            SetYScale(Double yscale);
    virtual Double          GetYScale() const;
    virtual void            SetZScale(Double zscale);
    virtual Double          GetZScale() const;
    virtual void            SetRotation(Double rotation);
    virtual Double          GetRotation() const;
    virtual void            SetXRotation(Double xrotation);
    virtual Double          GetXRotation() const;
    virtual void            SetYRotation(Double yrotation);
    virtual Double          GetYRotation() const;
    virtual void            SetFOV(Double fovdeg);
    virtual Double          GetFOV() const;
    virtual void            SetFocalLength(Double focalLength);
    virtual Double          GetFocalLength() const;
    virtual void            SetProjectionCenter(PointF projCenter);
    virtual PointF          GetProjectionCenter() const;
    virtual void            SetWidth(Double width);
    virtual Double          GetWidth() const;
    virtual void            SetHeight(Double height);
    virtual Double          GetHeight() const;
    virtual Double          GetMouseX() const ;
    virtual Double          GetMouseY() const ;
    virtual bool            GetAcceptAnimMoves() const          ;
    virtual bool            GetContinueAnimationFlag() const    ;
    virtual void            SetAcceptAnimMoves(bool accept)     ;
    virtual bool            GetCacheAsBitmap() const;
    virtual void            SetCacheAsBitmap(bool enable);
    virtual void            SetFilters(const FilterSet* filters);
    virtual const FilterSet*GetFilters() const;
    virtual void            SetVisible(bool visible)            ;
    virtual bool            GetVisible() const                  ;
    virtual void            ForceShutdown () ;
    virtual RectF           GetBounds(const Matrix &t) const     ;
    virtual RectF           GetRectBounds(const Matrix &t) const ;
    virtual bool            PointTestLocal(const Render::PointF &pt, UInt8 hitTestMask = 0) const;
    struct TopMostDescr
    {
    };
    enum TopMostResult
    {
        TopMost_Found           = 1,
        TopMost_FoundNothing    = 2,
        TopMost_Continue        = 3
    };
    virtual TopMostResult       GetTopMostMouseEntity(const Render::PointF &pt, TopMostDescr* pdescr);
    virtual CharacterDef*   GetCharacterDef() const            = 0;
    virtual MovieDefImpl*   GetResourceMovieDef() const ;
    virtual FontManager*    GetFontManager() const      ;
    virtual InteractiveObject* GetTopParent(bool ignoreLockRoot = false) const;
    virtual Render::TreeContainer* GetRenderContainer() ;
    virtual void            Restart()                               ;
    virtual void            AdvanceFrame(bool nextFrame, float framePos = 0.0f);
    virtual bool            OnEvent(const EventId& ) ;
    virtual void            OnEventLoad()               ;
    virtual bool            OnUnloading();
protected:
    virtual void            OnEventUnload();
public:
    void                    OnUnload()
    {
        OnEventUnload();
    }
    inline void          MarkForRemove(bool remove)
    {
        if (remove) Flags |= Mask_MarkedForRemove;
        else        Flags &= ~Mask_MarkedForRemove;
    }
protected:
    ASMovieRootBase*        pASRoot;
    ResourceId              Id;
    int                     Depth;
    unsigned                CreateFrame;
    union
    {
        InteractiveObject*  pParent;
        DisplayObjectBase*  pParentChar;
    };
    mutable float           LastHitTestX;
    mutable Ptr<Render::TreeNode> pRenNode;
    GeomDataType*           pGeomData;
    PerspectiveDataType*    pPerspectiveData;
    IndirectTransformDataType* pIndXFormData;
    UInt16                  ClipDepth;
    mutable UInt16          Flags;
};
class DisplayObject : public DisplayObjectBase
{
};
}}
namespace Scaleform { namespace GFx {
struct CharPosInfoFlags
{
    enum
    {
        Flags_HasDepth          = 0x001,
        Flags_HasCharacterId    = 0x002,
        Flags_HasMatrix         = 0x004,
        Flags_HasCxform         = 0x008,
        Flags_HasRatio          = 0x010,
        Flags_HasFilters        = 0x020,
        Flags_HasClipDepth      = 0x040,
        Flags_HasBlendMode      = 0x080,
        Flags_HasClassName      = 0x100,
        Flags_HasVisibility     = 0x200,
    };
    UInt16               Flags;
    inline bool HasMatrix() const      { return (Flags & Flags_HasMatrix) != 0; }
    inline bool HasCxform() const      { return (Flags & Flags_HasCxform) != 0; }
    inline bool HasBlendMode() const   { return (Flags & Flags_HasBlendMode) != 0; }
    inline bool HasVisibility() const  { return (Flags & Flags_HasVisibility) != 0; }
};
class CharPosInfo
{
public:
    Cxform              ColorTransform;
    Matrix2F            Matrix_1;
    Ptr<Render::FilterSet> pFilters;
    float               Ratio;
    int                 Depth;
    ResourceId          CharacterId;
    const char*         ClassName;
    UInt16              ClipDepth;
    CharPosInfoFlags    Flags;
    UInt8               BlendMode;
    UInt8               Visible;
    inline bool HasMatrix() const      { return Flags.HasMatrix(); }
    inline bool HasCxform() const      { return Flags.HasCxform(); }
    inline bool HasBlendMode() const   { return Flags.HasBlendMode(); }
    inline bool HasVisibility() const  { return Flags.HasVisibility(); }
};
}}
namespace Scaleform { namespace GFx {
class DisplayList : public NewOverrideBase<StatMV_MovieClip_Mem>
{
public:
    enum AddFlags
    {
        Flags_ReplaceIfDepthIsOccupied  = 0x1,
        Flags_DeadOnArrival             = 0x2,
        Flags_PlaceObject               = 0x4
    };
    class DisplayEntry
    {
    private:
        DisplayObjectBase*          pCharacter;
    public:
        unsigned                    TreeIndex;
    public:
        void    SetDisplayObject(DisplayObjectBase* pch)
        {
            DisplayObjectBase* prevch = GetDisplayObject();
            if (prevch)
                prevch->Release();
            pCharacter = pch;
            if (pch)
                pch->AddRef();
        }
        DisplayObjectBase* GetDisplayObject() const
        {
            return pCharacter;
        }
        int     GetDepth() const            { return GetDisplayObject()->GetDepth(); }
        void    MarkForRemove(bool remove)
        {
            GetDisplayObject()->MarkForRemove(remove);
        }
        void    ClearMarkForRemove() { MarkForRemove(false); }
        bool    IsInRenderTree() const { return TreeIndex != ~0u; }
    };
private:
    ArrayLH<DisplayEntry>  DisplayObjectArray;
    struct  DepthToIndexContainer : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
	mutable DepthToIndexContainer *DepthToIndexMap;
    mutable DisplayObject*   pCachedChar;
    UInt16                   ModId;
    enum
    {
        Flags_DepthToIndexInvalid       = 0x1,
        Flags_MayContainForeignElems    = 0x2
    };
	mutable UInt8                 Flags;
private:
    void            CheckAndInvalidateDepthMappings()
    {
        if ((Flags & Flags_MayContainForeignElems) != 0)
            Flags |= Flags_DepthToIndexInvalid;
    }
    void InsertIntoRenderTree(DisplayObjectBase* owner, UPInt index);
    void ReplaceRenderTreeNode(DisplayObjectBase* owner, UPInt index);
public:
    void            AddDisplayObject(DisplayObjectBase* owner, const CharPosInfo &pos, DisplayObjectBase* ch, UInt32 addFlags);
    void            ReplaceDisplayObject(DisplayObjectBase* owner, const CharPosInfo &pos, DisplayObjectBase* ch);
    UPInt           FindDisplayIndex(int depth) const;
};
}}
namespace Scaleform { namespace GFx {
void    DisplayList::ReplaceDisplayObject(DisplayObjectBase* owner, const CharPosInfo &pos, DisplayObjectBase* ch)
{
    UPInt   size    = DisplayObjectArray.GetSize();
    int     depth   = pos.Depth;
    UPInt   index   = FindDisplayIndex(depth);
    if (index >= size)
    {
        AddDisplayObject(owner, pos, ch, Flags_ReplaceIfDepthIsOccupied);
        return;
    }
    DisplayEntry&   di = DisplayObjectArray[index];
    if (di.GetDepth() != depth)
    {
        AddDisplayObject(owner, pos, ch, Flags_ReplaceIfDepthIsOccupied);
        return;
    }
    ++ModId;
    Ptr<DisplayObjectBase>  poldCh = di.GetDisplayObject();
    ch->SetDepth(depth);
    ch->Restart();
    di.ClearMarkForRemove();
    if (!di.IsInRenderTree())
    {
        InsertIntoRenderTree(owner, index);
    }
    di.SetDisplayObject(ch);
    ch->SetCxform(pos.HasCxform() ? pos.ColorTransform : poldCh->GetCxform());
    ch->SetMatrix(pos.HasMatrix() ? pos.Matrix_1 : poldCh->GetMatrix());
    ch->SetBlendMode(pos.HasBlendMode() ?
        (DisplayObjectBase::BlendType)(pos.BlendMode) : poldCh->GetBlendMode());
    ch->SetRatio(pos.Ratio);
    ch->SetClipDepth(pos.ClipDepth);
    ch->SetFilters(pos.pFilters);
    if (pos.HasVisibility())
        ch->SetVisible(pos.Visible ? true : false);
    else
        ch->SetVisible(poldCh->GetVisible());
    ReplaceRenderTreeNode(owner, index);
    CheckAndInvalidateDepthMappings();
    pCachedChar = 0;
    poldCh->OnUnload();
    ch->OnEventLoad();
}
}}
}   // namespace ns_Scaleform_GFx_DisplayList_ReplaceDisplayObject

// @f4 0x142207c20  Scaleform/gfx/GFx_DisplayList.cpp:123
namespace ns_Scaleform_GFx_DisplayList_SwapDepths {
namespace Scaleform {
template <class T, int Stat> struct AllocatorLH {};
struct ArrayDefaultPolicy {};
template <class T, class A, class P> struct ArrayData {
  typedef T ValueType;
  T *Buffer;
  unsigned __int64 Size, Capacity;
  void Scaleform_ArrayDataBase_ResizeNoConstruct_DisplayList(const void *, unsigned __int64);
};
template <class D> class ArrayBase {
  typedef typename D::ValueType T;

public:
  typedef unsigned __int64 Index;
  D Data;
  T &operator[](Index i) { return Data.Buffer[i]; }
  void RemoveAt(Index);
  void InsertAt(Index i, const T &v) {
    const Index old = Data.Size;
    Data.Scaleform_ArrayDataBase_ResizeNoConstruct_DisplayList(this, old + 1);
    for (Index n = old; n < old + 1; ++n)
      new (Data.Buffer + n) T;
    if (i < Data.Size - 1)
      memmove(Data.Buffer + i + 1, Data.Buffer + i,
              (Data.Size - i - 1) * sizeof(T));
    new (Data.Buffer + i) T(v);
  }
};
namespace GFx {

class DisplayObjectBase {
public:
  void *vtable;
  unsigned RefCount;
  char objectState[32];
  int Depth;
  unsigned CreateFrame;
  char placementState[54];
  unsigned short Flags;
  bool IsMarkedForRemove() const { return (Flags >> 15) & 1; }
  void AddRef() { ++RefCount; }
  void Scaleform_RefCountNTSImpl_Release() const;
};
class DisplayList {
  typedef unsigned __int64 Index;
  class DisplayEntry {
  public:
    DisplayEntry() : pCharacter(0), TreeIndex(~0u), MaskTreeIndex(~0u) {}
    DisplayObjectBase *pCharacter;
    unsigned TreeIndex, MaskTreeIndex;
    DisplayEntry(const DisplayEntry &o) {
      pCharacter = o.pCharacter;
      if (pCharacter)
        pCharacter->AddRef();
      TreeIndex = o.TreeIndex;
      MaskTreeIndex = o.MaskTreeIndex;
    }
    ~DisplayEntry() {
      if (pCharacter)
        pCharacter->Scaleform_RefCountNTSImpl_Release();
    }
    void SetCharacter(DisplayObjectBase *p) {
      if (pCharacter)
        pCharacter->Scaleform_RefCountNTSImpl_Release();
      pCharacter = p;
      if (p)
        p->AddRef();
    }
    __forceinline DisplayEntry &operator=(const DisplayEntry &o) {
      SetCharacter(o.pCharacter);
      TreeIndex = o.TreeIndex;
      MaskTreeIndex = o.MaskTreeIndex;
      return *this;
    }
  };
  ArrayBase<
      ArrayData<DisplayEntry, AllocatorLH<DisplayEntry, 2>, ArrayDefaultPolicy>>
      DisplayObjectArray;
  void *DepthToIndexMap;
  DisplayObjectBase *pCachedChar;
  unsigned short ModId;
  unsigned char Flags;

public:
  Index FindDisplayIndex(int) const;

private:
  bool SwapRenderTreeNodes(DisplayObjectBase *, Index, Index);
  void RemoveFromRenderTree(DisplayObjectBase *, Index);
  void InsertIntoRenderTree(DisplayObjectBase *, Index);
  static void SetDepth(DisplayObjectBase *ch, int depth, unsigned frame) {
    if (ch) {
      ch->Depth = depth;
      ch->CreateFrame = frame + 1;
    }
  }

public:
  bool SwapDepths(DisplayObjectBase *owner, int depth1, int depth2,
                  unsigned frame);
};
// src: PC_PDB_2019 0x142207c20
bool DisplayList::SwapDepths(DisplayObjectBase *owner, int depth1, int depth2,
                             unsigned frame) {
  if (depth1 == depth2)
    return true;
  Index i = FindDisplayIndex(depth1);
  if (i >= DisplayObjectArray.Data.Size ||
      DisplayObjectArray[i].pCharacter->Depth != depth1 || i == Index(-1))
    return false;
  Index j = FindDisplayIndex(depth2);
  if ((i < DisplayObjectArray.Data.Size &&
       DisplayObjectArray[i].pCharacter->IsMarkedForRemove()) ||
      (j < DisplayObjectArray.Data.Size &&
       DisplayObjectArray[j].pCharacter->IsMarkedForRemove()))
    return false;
  pCachedChar = 0;
  if (j < DisplayObjectArray.Data.Size &&
      DisplayObjectArray[j].pCharacter->Depth == depth2) {
    {
      DisplayEntry &left = DisplayObjectArray[i],
                   &right = DisplayObjectArray[j];
      DisplayEntry temp(left);
      left = right;
      right = temp;
    }
    SwapRenderTreeNodes(owner, i, j);
    SetDepth(DisplayObjectArray[i].pCharacter, depth1, frame);
  } else {
    DisplayEntry de(DisplayObjectArray[i]);
    RemoveFromRenderTree(owner, i);
    DisplayObjectArray.RemoveAt(i);
    if (i < j)
      --j;
    DisplayObjectArray.InsertAt(j, de);
    InsertIntoRenderTree(owner, j);
  }
  SetDepth(DisplayObjectArray[j].pCharacter, depth2, frame);
  ++ModId;
  if (Flags & 2)
    Flags |= 1;
  return true;
}
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_DisplayList_SwapDepths

// @f4 0x142207ed0  Scaleform/gfx/GFx_DisplayList.cpp:181
namespace ns_Scaleform_GFx_DisplayList_SwapEntriesAtIndexes {
// src: PC_PDB_2019 0x142207ed0 (function name, class names)
// src: PDB 1.10.155 (members, parameter names, helper names, layouts, base classes, enum values, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (members, GetSize, operator[])
    template <class T, int Id, class Policy>
    class ArrayLH
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        T& operator[](unsigned __int64 index) { return Data[index]; }
        const T& operator[](unsigned __int64 index) const { return Data[index]; }

        T* Data;
        unsigned __int64 Size;
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (class)
    struct ArrayDefaultPolicy
    {
    };

    // src: PDB 1.10.155 (class)
    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

        mutable int RefCount;
    };

    // src: PDB 1.10.155 (base, AddRef, Release)
    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        void AddRef() const { ++RefCount; }
        void Release() const;
    };

    class WeakPtrProxy;

    // src: PDB 1.10.155 (base, member)
    class RefCountWeakSupportImpl : public RefCountNTSImpl
    {
    public:
        WeakPtrProxy* pWeakProxy;
    };

    // src: PDB 1.10.155 (base)
    template <class Parent, int Id>
    class RefCountBaseStatImpl : public Parent
    {
    };

    // src: PDB 1.10.155 (base)
    template <class Owner, int Id>
    class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Id>
    {
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (base, members, Mask_IndirectTransform, HasIndirectTransform)
        class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>
        {
        public:
            enum FlagMasks
            {
                Mask_IndirectTransform = 0x8000
            };

            bool HasIndirectTransform() const { return (Flags & Mask_IndirectTransform) != 0; }

            uint8_t unknown018[0x52];
            unsigned short Flags;
            uint8_t unknown06c[0x4];
        };

        // src: PDB 1.10.155 (DisplayEntry and its members and helpers, members, GetCount, GetDisplayObject, SwapRenderTreeNodes)
        class DisplayList
        {
        public:
            class DisplayEntry
            {
            public:
                DisplayEntry(const DisplayEntry& other)
                {
                    pCharacter = 0;
                    *this = other;
                }
                ~DisplayEntry()
                {
                    DisplayObjectBase* previous = GetDisplayObject();
                    if (previous)
                    {
                        previous->Release();
                    }
                }

                void operator=(const DisplayEntry& other)
                {
                    SetDisplayObject(other.GetDisplayObject());
                    TreeIndex = other.TreeIndex;
                    MaskTreeIndex = other.MaskTreeIndex;
                }
                void SetDisplayObject(DisplayObjectBase* object)
                {
                    DisplayObjectBase* previous = GetDisplayObject();
                    if (previous)
                    {
                        previous->Release();
                    }
                    pCharacter = object;
                    if (object)
                    {
                        object->AddRef();
                    }
                }
                DisplayObjectBase* GetDisplayObject() const { return pCharacter; }

                DisplayObjectBase* pCharacter;
                unsigned int TreeIndex;
                unsigned int MaskTreeIndex;
            };

            unsigned __int64 GetCount() const { return DisplayObjectArray.GetSize(); }
            DisplayObjectBase* GetDisplayObject(unsigned __int64 index) const { return DisplayObjectArray[index].GetDisplayObject(); }

            bool SwapEntriesAtIndexes(DisplayObjectBase* owner, unsigned __int64 origIndex1, unsigned __int64 origIndex2);

        private:
            bool SwapRenderTreeNodes(DisplayObjectBase* owner, unsigned __int64 origIndex1, unsigned __int64 origIndex2);

        public:
            ArrayLH<DisplayEntry, 2, ArrayDefaultPolicy> DisplayObjectArray;
            void* DepthToIndexMap;
            void* pCachedChar;
            unsigned short ModId;
            unsigned char Flags;
        };

        bool DisplayList::SwapEntriesAtIndexes(DisplayObjectBase* owner, unsigned __int64 origIndex1, unsigned __int64 origIndex2)
        {
            if (origIndex1 == origIndex2)
            {
                return true;
            }

            // keep the first entry while its slot is overwritten
            DisplayEntry first = DisplayObjectArray[origIndex1];

            // entries with an indirect transform are not swapped
            if (first.GetDisplayObject()->HasIndirectTransform() ||
                (origIndex2 < DisplayObjectArray.GetSize() && GetDisplayObject(origIndex2)->HasIndirectTransform()))
            {
                return false;
            }

            ++ModId;
            DisplayObjectArray[origIndex1] = DisplayObjectArray[origIndex2];
            DisplayObjectArray[origIndex2] = first;
            return SwapRenderTreeNodes(owner, origIndex1, origIndex2);
        }
    }
}
}   // namespace ns_Scaleform_GFx_DisplayList_SwapEntriesAtIndexes

// @f4 0x142208670  Scaleform/gfx/GFx_DisplayList.cpp:1283
namespace ns_Scaleform_GFx_DisplayList_VisitMembers {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_DisplayList.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142208670
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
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
class   WeakPtrProxy;
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
protected:
    mutable int    RefCount;
public:
     virtual ~RefCountNTSImplCore();
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
protected:
    mutable WeakPtrProxy*   pWeakProxy;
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
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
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
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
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
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx {
class InteractiveObject;
}}
namespace Scaleform { namespace GFx {
class   ASStringManager;
struct ASStringNode
{
    const char*         pData;
    ASStringManager*    pManager;
    union {
        ASStringNode*   pLower;
        ASStringNode*   pNextAlloc;
    };
    UInt32              RefCount;
    UInt32              HashFlags;
    unsigned            Size;
    void    Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void    ReleaseNode();
};
struct ASStringNodeHolder
{
    ASStringNode*  pNode;
};
class ASConstString : protected ASStringNodeHolder
{
public:
    bool        IsEmpty() const         { return pNode->Size == 0; }
};
class ASString : public ASConstString
{
public:
    ~ASString()
    {
        pNode->Release();
    }
};
}}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix4x4;
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
}}
namespace Scaleform {
class   AcquireInterface
{
};
class   Waitable : public RefCountBase<Waitable, Stat_Default_Mem>
{
};
}
namespace Scaleform { namespace GFx {
class ResourceId
{
};
class FileTypeConstants
{
};
}}
namespace Scaleform {
namespace GFx {
    class MovieImpl;
}
}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
public:
    virtual ~LogBase () ;
};
}}
namespace Scaleform { namespace Render {
class StateData
{
};
}}
namespace Scaleform { namespace Render {
class FilterSet;
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
};
}}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
};
}}
namespace Scaleform {
namespace GFx {
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, StatMV_Other_Mem>
{
};
}}
namespace Scaleform {
namespace GFx {
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
                          public LogBase<DisplayObjectBase>
{
public:
    struct GeomDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
    struct IndirectTransformDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
    struct PerspectiveDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
protected:
    enum FlagMasks
    {
        Mask_Scale9GridExists   = 0x01,
        Mask_TopmostLevel       = 0x02,
        Mask_HitTestNegative    = 0x04,
        Mask_HitTestPositive    = 0x08,
        Mask_HitTest            = Mask_HitTestNegative | Mask_HitTestPositive,
        Mask_Unloaded           = 0x10,
        Mask_JustLoaded         = 0x20,
        Mask_MarkedForRemove    = 0x40,
        Mask_InteractiveObject  = 0x80,
        Mask_ScriptableObject   = 0x100,
        Mask_DisplayObjContainer= 0x200,
        Mask_Sprite             = 0x400,
        Mask_MovieClip          = 0x800,
        Mask_Unloading          = 0x1000,
        Mask_Loaded             = 0x2000,
        Mask_Visible            = 0x4000,
        Mask_IndirectTransform  = 0x8000
    };
public:
    bool                        IsInteractiveObject() const
    {
        return (Flags & Mask_InteractiveObject) != 0;
    }
    InteractiveObject*          CharToInteractiveObject_Unsafe();
protected:
    ASMovieRootBase*        pASRoot;
    ResourceId              Id;
    int                     Depth;
    unsigned                CreateFrame;
    union
    {
        InteractiveObject*  pParent;
        DisplayObjectBase*  pParentChar;
    };
    mutable float           LastHitTestX;
    mutable Ptr<Render::TreeNode> pRenNode;
    GeomDataType*           pGeomData;
    PerspectiveDataType*    pPerspectiveData;
    IndirectTransformDataType* pIndXFormData;
    UInt16                  ClipDepth;
    mutable UInt16          Flags;
};
class DisplayObject : public DisplayObjectBase
{
public:
    ASString                GetName() const;
};
}}
namespace Scaleform { namespace GFx {
class InteractiveObject : public DisplayObject
{
};
inline
InteractiveObject* DisplayObjectBase::CharToInteractiveObject_Unsafe()
{
    return static_cast<InteractiveObject*>(this);
}
}}
namespace Scaleform { namespace GFx {
class DisplayList : public NewOverrideBase<StatMV_MovieClip_Mem>
{
public:
    class DisplayEntry
    {
    private:
        DisplayObjectBase*          pCharacter;
    public:
        unsigned                    TreeIndex;
    public:
        DisplayObjectBase* GetDisplayObject() const
        {
            return pCharacter;
        }
    };
    struct MemberVisitor
    {
        virtual ~MemberVisitor () ;
        virtual void    Visit(const ASString& name, InteractiveObject* pch) = 0;
    };
private:
    ArrayLH<DisplayEntry>  DisplayObjectArray;
public:
    void            VisitMembers(MemberVisitor *pvisitor) const;
};
}}
namespace Scaleform { namespace GFx {
void    DisplayList::VisitMembers(MemberVisitor *pvisitor) const
{
    for (UPInt i = 0, n = DisplayObjectArray.GetSize(); i < n; ++i)
    {
        const DisplayEntry& dobj = DisplayObjectArray[i];
        DisplayObjectBase*       ch   = dobj.GetDisplayObject();
        if (ch->IsInteractiveObject())
        {
            const ASString& name = ch->CharToInteractiveObject_Unsafe()->GetName();
            if (!name.IsEmpty())
                pvisitor->Visit(name, ch->CharToInteractiveObject_Unsafe());
        }
    }
}
}}
}   // namespace ns_Scaleform_GFx_DisplayList_VisitMembers
