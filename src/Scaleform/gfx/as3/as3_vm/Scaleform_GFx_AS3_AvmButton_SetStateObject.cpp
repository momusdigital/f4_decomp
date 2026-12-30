// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1420d33c0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
inline void*   operator new        (Scaleform::UPInt n, void *ptr)   { return ptr; (n); }
inline void    operator delete     (void *ptr, void *ptr2)           ;
namespace Scaleform {
struct AtomicOpsRawBase
{
};
template<class T>
class AtomicValueBase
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
class SysAlloc : public SysAllocBase
{
};
template<class A, class B>
class SysAllocBase_SingletonSupport : public B
{
};
}
namespace Scaleform {
struct AllocInfo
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
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
public:
    static void Construct(void* p)
    {
        ::new(p) T;
    }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = (UByte*)p;
        for (UPInt i=0; i< count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
};
template<class T>
class ConstructorCPP
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH_POD : AllocatorBaseDH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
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
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    void    Resize(UPInt newSize)       { Data.Resize(newSize); }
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
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<typename T>
class ConstructorPagedMovCC : public ConstructorMov<T>
{
};
template<typename T, int SID> struct AllocatorPagedCC : AllocatorBaseLH<SID>, ConstructorPagedMovCC<T> {};
template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator
{
};
}
namespace Scaleform {
class String
{
};
}
namespace Scaleform {
template<class C, class HashF>
class HashsetEntry
{
};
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
template <typename T>
class Pickable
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
    inline Ptr(C *pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline const Ptr<C>& operator = (const Ptr<C> &src)
    {
        if (src) src->AddRef();
        if (pObject) pObject->Release();
        pObject = src;
        return *this;
    }
    inline const Ptr<C>& operator = (C *psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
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
struct ASStringNode
{
};
}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class VM;
template <typename T>
class SPtr
{
};
namespace ClassTraits
{
    class Traits;
}
struct TypeInfo
{
};
struct ThunkInfo;
}}}
namespace Scaleform { namespace GFx {
class InteractiveObject;
class KeyboardState : public RefCountBase<KeyboardState, Stat_Default_Mem>
{
};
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
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
    typedef Matrix3x4<float> Matrix3F;
}}
namespace Scaleform {
namespace GFx {
using Render::PointF;
    typedef Scaleform::Double Double;
}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Traits;
class WeakProxy;
namespace Instances
{
    class Function;
    class ThunkFunction;
}
namespace Instances {
    namespace fl
    {
        class Namespace;
    }
}
namespace InstanceTraits
{
    class Traits;
}
class Value
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
};
template <int Stat = Stat_Default_Mem>
struct PtrReleaseProxy : public RefCountBase<PtrReleaseProxy<Stat>, Stat>
{
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat>
{
};
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object : public GASRefCountBase
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Slots
{
};
class Traits : public GASRefCountBase, public Slots
{
};
namespace ClassTraits
{
    class Traits : public AS3::Traits
    {
    };
}
}}}
namespace Scaleform {
template <class Allocator>
class FixedBitSetBase
{
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
    };
    class CTraits : public Traits
    {
    };
}
class Instance : public AS3::Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Object : public Instance
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class FlashUI
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VSBase
{
};
class VRFBase
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
template<class C, int SID = Stat_Default_Mem>
class MultinameHash
{
};
class VM : public NewOverrideBase<StatMV_VM_VM_Mem>
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace TR
{
    class StackReader
    {
    };
    class MnReader
    {
    };
    struct ReadArgs : public StackReader
    {
    };
}
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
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
class CharacterDef : public Resource
{
};
class TimelineDef : public CharacterDef
{
};
class TimelineIODef : public TimelineDef
{
};
}}
namespace Scaleform { namespace Render {
class TreeCacheNode;
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
}
    using ContextImpl::Context;
    using ContextImpl::ContextData_ImplMixin;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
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
    EntryData*      pNative;
    TreeCacheNode*  pRenderer;
    Entry*          pParent;
    void            destroyHelper();
public:
    inline Entry*       GetParent() const { return pParent; }
    inline void         AddRef()      { RefCount++; }
    inline void         Release()     { if (--RefCount == 0) destroyHelper(); }
};
class EntryData
{
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
    typedef ContextImpl::EntryData      EntryData;
};
template <class C, class B>
class ContextData_ImplMixin : public B
{
};
}}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
public:
    inline TreeNode*  GetParent() const;
};
class TreeNodeArray
{
};
class TreeContainer : public TreeNode
{
public:
    void        Remove(UPInt index, UPInt count);
    bool        Add(TreeNode* node) ;
    UPInt       GetSize() const;
};
inline TreeNode* TreeNode::GetParent() const
{
    return static_cast<TreeNode*>(Context::Entry::GetParent());
}
}}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class StateBag : public FileTypeConstants
{
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
protected:
    virtual bool    IsVerboseActionErrors() const   ;
};
}}
namespace Scaleform {
namespace GFx {
class MovieDef : public Resource, public StateBag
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
class AvmDisplayObjBase
{
public:
    virtual ~AvmDisplayObjBase() ;
    virtual class AvmInteractiveObjBase*    ToAvmInteractiveObjBase() =0;
    virtual class AvmSpriteBase*            ToAvmSpriteBase() =0;
    virtual class AvmButtonBase*            ToAvmButttonBase() =0;
    virtual class AvmTextFieldBase*         ToAvmTextFieldBase() =0;
    virtual class AvmDisplayObjContainerBase* ToAvmDispContainerBase() =0;
    virtual const char*                     GetAbsolutePath(String *ppath) const =0;
};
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
public:
    AvmDisplayObjBase*      GetAvmObjImpl();
    InteractiveObject*      GetParent() const                   { return pParent; }
    void                    SetParent(InteractiveObject* parent)   { pParent = parent; }
    Render::TreeNode*       GetRenderNode() const;
public:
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
    UInt8                   BlendMode;
    UInt8                   AvmObjOffset;
};
class CharacterHandle : public NewOverrideBase<StatMV_MovieClip_Mem>
{
};
class DisplayObject : public DisplayObjectBase
{
protected:
    mutable Ptr<CharacterHandle>    pNameHandle;
    union
    {
        DisplayObject*              pMaskCharacter;
        DisplayObject*              pMaskOwner;
    };
    struct ScrollRectInfo : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
    ScrollRectInfo*                 pScrollRect;
    UInt16                          Flags;
};
inline
AvmDisplayObjBase* DisplayObjectBase::GetAvmObjImpl()
{
    return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<UInt32*>(this) + AvmObjOffset);
}
}}
namespace Scaleform {
namespace GFx {
class MovieDefImpl : public MovieDef
{
};
}}
namespace Scaleform { namespace GFx {
class InteractiveObject : public DisplayObject
{
public:
    InteractiveObject*  pPlayNext;
    InteractiveObject*  pPlayPrev;
    union
    {
        InteractiveObject* pPlayNextOpt;
        InteractiveObject* pNextUnloaded;
    };
    InteractiveObject*  pPlayPrevOpt;
protected:
    Ptr<MovieDefImpl>               pDefImpl;
    UInt32      Flags;
    SInt16      TabIndex;
    UInt16      FocusGroupMask;
    UInt8       RollOverCnt;
public:
    void                    (__cdecl *pDisplayCallback)(void*);
    void*                   DisplayCallbackUserPtr;
};
class AvmInteractiveObjBase : public AvmDisplayObjBase
{
};
}}
namespace Scaleform { namespace GFx {
class EventId
{
};
}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances {
    namespace fl_events
    {
        class Event;
    }
}
namespace Instances { namespace fl_events
{
    class EventDispatcher : public Instances::fl::Object
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl_display
{
    class DisplayObject : public Instances::fl_events::EventDispatcher
    {
    };
}}
}}}
namespace Scaleform {
namespace GFx {
namespace AS3 {
class AvmDisplayObj :
    public NewOverrideBase<StatMV_ActionScript_Mem>,
    public AvmDisplayObjBase
{
private:
    SPtr<Instances::fl_display::DisplayObject>  pAS3CollectiblePtr;
    Instances::fl_display::DisplayObject*       pAS3RawPtr;
protected:
    DisplayObject*                  pDispObj;
private:
    virtual void Bind(DisplayObject* po);
public:
    virtual bool                            HasEventHandler(const EventId& id) const;
    virtual bool                            OnEvent(const EventId& id);
    virtual void                            OnEventLoad();
    virtual void                            OnEventUnload();
    virtual void                            OnRemoved(bool byTimeline);
    virtual bool                            OnUnloading(bool m);
    virtual unsigned                        CreateASInstance(bool execute);
    virtual const char*                     GetDefaultASClassName() const ;
    virtual String&                         GetASClassName(String* className) const;
    virtual void                            ForceShutdown();
    virtual void                            PropagateEvent(const Instances::fl_events::Event&, bool inclChildren = true);
    virtual void                            OnAdded(bool byTimeline);
    virtual bool                            GetObjectsUnderPoint
        (ArrayDH<Ptr<DisplayObjectBase> >* destArray, const PointF& pt) const;
    virtual bool                            DetachChild(DisplayObjectBase*) ;
};
inline AvmDisplayObj* ToAvmDisplayObj(DisplayObject* po)
{
    if (!po)
        return 0;
    return static_cast<AvmDisplayObj*>(po->GetAvmObjImpl());
}
}}}
namespace Scaleform {
namespace GFx {
namespace AS3 {
class AvmInteractiveObj :
    public AvmDisplayObj,
    public AvmInteractiveObjBase
{
};
}}}
namespace Scaleform { namespace GFx {
class ButtonRecord
{
public:
    enum MouseState
    {
        MouseUp,
        MouseDown,
        MouseOver
    };
};
class ButtonDef : public CharacterDef
{
};
}}
namespace Scaleform { namespace GFx {
class AvmButtonBase : public AvmInteractiveObjBase
{
};
class Button : public InteractiveObject
{
public:
    enum ButtonState
    {
        Up,
        Over,
        Down,
        Hit,
        StatesCount
    };
    struct CharToRec
    {
        Ptr<DisplayObjectBase> Char;
        const ButtonRecord*    Record;
    };
    typedef ArrayLH<CharToRec>  StateCharArray;
protected:
    ButtonDef*                          pDef;
    struct StateCharacters
    {
        Ptr<Render::TreeContainer> pRenNode;
        StateCharArray             Characters;
    }                                   States[StatesCount];
    int                                 LastMouseFlags;
    int                                 mMouseFlags;
    ButtonRecord::MouseState            MouseState;
public:
    StateCharacters&        GetCharacters(ButtonState buttonState)
    {
        return States[buttonState];
    }
    Render::TreeContainer*  GetStateRenderContainer(ButtonState buttonState) const
    {
        return States[buttonState].pRenNode;
    }
    Ptr<Render::TreeContainer> CreateStateRenderContainer(ButtonState buttonState);
    ButtonState             GetCurrentState() const { return GetButtonState(MouseState); }
    static ButtonState      GetButtonState(ButtonRecord::MouseState mouseState);
};
}}
namespace Scaleform {
namespace GFx {
namespace AS3 {
class AvmButton : public AvmInteractiveObj, public AvmButtonBase
{
private:
    Button*                 GetButton() const { return static_cast<Button*>(pDispObj); }
    void                    SetStateObject(Button::ButtonState state, DisplayObject* ch);
    void                    SwitchStateIntl(Button::ButtonState bs);
};
}}}
namespace Scaleform {
namespace GFx {
namespace AS3 {
void AvmButton::SetStateObject(Button::ButtonState state, DisplayObject* ch)
{
    Button* button  = GetButton();
    if (state != Button::Hit)
    {
        Ptr<Render::TreeContainer> pcontainer = button->GetStateRenderContainer(state);
        if (!pcontainer)
            pcontainer = button->CreateStateRenderContainer(state);
        else
        {
            pcontainer->Remove(0, pcontainer->GetSize());
        }
        if (ch->GetParent() && (ch->GetParent() != button ||
            ch->GetRenderNode()->GetParent() != pcontainer))
        {
            if (ToAvmDisplayObj(ch->GetParent())->DetachChild(ch))
            {
                ch->SetParent(button);
            }
        }
        if (!ch->GetRenderNode()->GetParent())
            pcontainer->Add(ch->GetRenderNode());
    }
    Button::StateCharArray& chars = button->GetCharacters(state).Characters;
    if (ch)
    {
        chars.Resize(1);
        chars[0].Char = ch;
    }
    else
        chars.Resize(0);
    if (button->GetCurrentState() == state)
        SwitchStateIntl(state);
}
}}}
