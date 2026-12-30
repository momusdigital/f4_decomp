// src: Scaleform GFx 4.3.28, Src/GFx/GFx_DisplayList.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142208230
extern "C" void* memmove(void* dst, const void* src, size_t count);
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
}
namespace Scaleform {
    typedef double  Double;
}
inline void*   operator new        (Scaleform::UPInt n, void *ptr)   ;
inline void    operator delete     (void *ptr, void *ptr2)           ;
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
public:
    static void Construct(void* p, const T& source)
    {
        ::new(p) T(source);
    }
    static void ConstructArray(void* p, UPInt count);
    static void Destruct(T* p)
    {
        p->~T();
        (p);
    }
    static void CopyArrayForward(T* dst, const T* src, UPInt count)
    {
        memmove(dst, src, count * sizeof(T));
    }
    static void CopyArrayBackward(T* dst, const T* src, UPInt count);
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
    typedef Allocator                                   AllocatorType;
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy>     BaseType;
    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if(newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    typedef typename ArrayData::AllocatorType   AllocatorType;
    UPInt   GetSize()       const       { return Data.Size;  }
    void    Clear()                     { Data.Resize(0); }
    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
    void    RemoveAt(UPInt index)
    {
        if (Data.Size == 1)
        {
            Clear();
        }
        else
        {
            AllocatorType::Destruct(Data.Data + index);
            AllocatorType::CopyArrayForward(
                Data.Data + index,
                Data.Data + index + 1,
                Data.Size - 1 - index);
            --Data.Size;
        }
    }
    void    InsertAt(UPInt index, const ValueType& val = ValueType())
    {
        Data.Resize(Data.Size + 1);
        if (index < Data.Size - 1)
        {
            AllocatorType::CopyArrayBackward(
                Data.Data + index + 1,
                Data.Data + index,
                Data.Size - 1 - index);
        }
        AllocatorType::Construct(Data.Data + index, val);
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
};
}}
namespace Scaleform {
namespace GFx {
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
    void                    SetParent(InteractiveObject* parent)   { pParent = parent; }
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
	virtual BlendType       GetBlendMode() const;
	virtual void            SetBlendMode(BlendType blend);
    virtual float           GetRatio() const ;
    virtual void            SetRatio(float)  ;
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
    void                    SetUnloading(bool v = true)
    {
        (v) ? (Flags |= Mask_Unloading)  : (Flags &= (~Mask_Unloading));
    }
    bool                    IsUnloading() const          { return (Flags & Mask_Unloading) != 0 || IsUnloadQueuedUp(); }
    bool                    IsUnloadQueuedUp() const     { return (Depth < -1); }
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
    inline bool          IsMarkedForRemove() const
    {
        return ( Flags & Mask_MarkedForRemove) != 0;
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
class DisplayList : public NewOverrideBase<StatMV_MovieClip_Mem>
{
public:
    class DisplayEntry
    {
    private:
        DisplayObjectBase*          pCharacter;
    public:
        unsigned                    TreeIndex;
        unsigned                    MaskTreeIndex;
    public:
        DisplayEntry(const DisplayEntry& di)
        {
            pCharacter = 0;
            *this= di;
        }
        ~DisplayEntry()
        {
            DisplayObjectBase* prevch = GetDisplayObject();
            if (prevch)
                prevch->Release();
        }
        void    operator=(const DisplayEntry& di)
        {
            SetDisplayObject(di.GetDisplayObject());
            TreeIndex       = di.TreeIndex;
            MaskTreeIndex   = di.MaskTreeIndex;
        }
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
        bool    IsMarkedForRemove() const
        {
            return GetDisplayObject()->IsMarkedForRemove();
        }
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
    void RemoveFromRenderTree(DisplayObjectBase* owner, UPInt index);
public:
    bool            UnloadAll(DisplayObjectBase* owner);
    bool            UnloadDisplayObjectAtIndex(DisplayObjectBase* owner, UPInt index);
    UPInt           FindDisplayIndex(int depth) const;
};
}}
namespace Scaleform { namespace GFx {
bool    DisplayList::UnloadAll(DisplayObjectBase* owner)
{
    pCachedChar = 0;
    bool mayRemove = true;
    for (UPInt i = 0; i < DisplayObjectArray.GetSize(); )
    {
        ++ModId;
        bool mayRemoveTheChild = UnloadDisplayObjectAtIndex(owner, i);
        if (!mayRemoveTheChild)
        {
            ++i;
            mayRemove = false;
        }
    }
    return mayRemove;
}
// @f4-second-body 0x142208440
bool    DisplayList::UnloadDisplayObjectAtIndex(DisplayObjectBase* owner, UPInt index)
{
    const DisplayEntry & dobj = DisplayObjectArray[index];
    RemoveFromRenderTree(owner, index);
    if (dobj.IsMarkedForRemove())
        return false;
    DisplayObjectBase* pch = dobj.GetDisplayObject();
    if (pch)
    {
        if (pch->IsUnloading())
            return false;
        bool mayRemove = pch->OnUnloading();
        pch->SetUnloading(true);
        if (mayRemove)
        {
            pch->OnUnload();
            if (DisplayObjectArray[index].GetDisplayObject())
                DisplayObjectArray[index].GetDisplayObject()->SetParent(0);
            DisplayObjectArray.RemoveAt(index);
        }
        else
        {
            if (dobj.GetDepth() >= 0)
            {
                int newDepth = -1 - dobj.GetDepth();
                DisplayEntry de(dobj);
                DisplayObjectArray.RemoveAt(index);
                de.GetDisplayObject()->SetDepth(newDepth);
                UPInt index2 = FindDisplayIndex(newDepth);
                DisplayObjectArray.InsertAt(index2, de);
            }
        }
        pCachedChar = 0;
        CheckAndInvalidateDepthMappings();
        return mayRemove;
    }
    else
    {
        if (DisplayObjectArray[index].GetDisplayObject())
            DisplayObjectArray[index].GetDisplayObject()->SetParent(0);
        DisplayObjectArray.RemoveAt(index);
        pCachedChar = 0;
        CheckAndInvalidateDepthMappings();
    }
    return true;
}
}}
