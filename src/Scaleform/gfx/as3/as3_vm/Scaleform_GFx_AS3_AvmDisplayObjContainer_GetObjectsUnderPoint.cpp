// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_AvmDisplayObjContainer.cpp:659 (AvmDisplayObjContainer::GetObjectsUnderPoint)
// src: PC_PDB_2019 0x1420a9860
#include "f4_common.h"
namespace Scaleform {
typedef size_t              UPInt;
typedef __int64             SPInt;
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
typedef short               SInt16;
typedef double              Double;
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
namespace Scaleform {
template<class T>
struct ListNode
{
};
class SysAllocPaged
{
};
struct AllocInfo
{
};
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    virtual ~MemoryHeap();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void Free(void* ptr);
};
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap; // src: Scaleform GFx 4.3.28 Src/Kernel/SF_Memory.h (Memory::pGlobalHeap)
    static void         __stdcall Free(void *p)                    { if (p) Scaleform_Memory_pGlobalHeap->Free(p); }
};
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
public:
    enum { StatId = SID };
    static void Free(void *p)
    {
        if (p)
            Memory::Free(p);
    }
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
public:
    enum { StatId = SID };
    static void Free(void *p) { Memory::Free(p); }
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
public:
    enum { StatId = SID };
    static void Free(void *p) { Memory::Free(p); }
};
template<class T>
class ConstructorPOD
{
public:
    static void ConstructArray(void*, UPInt) {}
    static void DestructArray(T*, UPInt) {}
};
template<class T>
class ConstructorMov
{
public:
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH_POD : AllocatorBaseGH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    ArrayDefaultPolicy(const ArrayDefaultPolicy&) : Capacity(0) {}
    UPInt GetCapacity()    const      { return Capacity; }
    void  SetCapacity(UPInt capacity) { Capacity = capacity; }
    UPInt Capacity;
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    typedef Allocator                                   AllocatorType;
    typedef SizePolicy                                  SizePolicyType;
    ArrayDataBase()
        : Data(0), Size(0), Policy() {}
    ArrayDataBase(const SizePolicy& p)
        : Data(0), Size(0), Policy(p) {}
    ~ArrayDataBase()
    {
        Allocator::DestructArray(Data, Size);
        Allocator::Free(Data);
    }
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy>     BaseType;
    ArrayData()
        : BaseType() { }
    ArrayData(const SizePolicy& p)
        : BaseType(p) { }
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy>     BaseType;
    ArrayDataDH()
        : BaseType(), pHeap(0) { }
    ArrayDataDH(MemoryHeap* heap)
        : BaseType(), pHeap(heap) { }
    const MemoryHeap* pHeap;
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
    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
public:
    Array() : ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >() {}
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayPOD : public ArrayBase<ArrayData<T, AllocatorGH_POD<T, SID>, SizePolicy> >
{
public:
    ArrayPOD() : ArrayBase<ArrayData<T, AllocatorGH_POD<T, SID>, SizePolicy> >() {}
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
public:
    ArrayLH() : ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >() {}
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
public:
    ArrayDH(MemoryHeap* heap) : ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >() { Data.pHeap = heap; }
    ArrayDH() : ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >() {}
};
}
namespace Scaleform {
class WeakPtrProxy;
class RefCountImplCore
{
protected:
    int    RefCount;
public:
    virtual ~RefCountImplCore();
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
    void AddRef() const { RefCount++; }
    void Release() const;
};
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
protected:
    mutable WeakPtrProxy*   pWeakProxy;
public:
    virtual ~RefCountWeakSupportImpl();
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
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform { namespace Render {
class TreeNode
{
};
template<class T>
class Point
{
public:
    T x;
    T y;
    Point() { }
    Point(T x2, T y2) { SetPoint(x2, y2); }
    Point(const Point<T> &pt) { SetPoint(pt); }
    void SetPoint(T x2, T y2) { x = x2; y = y2; }
    void SetPoint(const Point<T> &pt) { SetPoint(pt.x, pt.y); }
    const Point<T>& operator = (const Point<T> &pt) { SetPoint(pt); return *this; }
};
typedef Point<float> PointF;
template<class T>
class __declspec(align(16)) Matrix2x4Data
{
public:
    T          M[2][4];
};
template<class T>
class Matrix2x4 : public Matrix2x4Data<T>
{
public:
    Matrix2x4() { SetIdentity(); }
    Matrix2x4(const Matrix2x4 &m) { SetMatrix(m); }
    void SetMatrix(const Matrix2x4 &m)
    {
        M[0][0] = m.M[0][0];
        M[0][1] = m.M[0][1];
        M[0][2] = m.M[0][2];
        M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0];
        M[1][1] = m.M[1][1];
        M[1][2] = m.M[1][2];
        M[1][3] = m.M[1][3];
    }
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
    void SetInverse(const Matrix2x4& m)
    {
        T   det = m.M[0][0] * m.M[1][1] - m.M[0][1] * m.M[1][0];
        if (det == 0.0f)
        {
            SetIdentity();
            M[0][3] = -m.M[0][3];
            M[1][3] = -m.M[1][3];
        }
        else
        {
            T   invDet = 1.0f / det;
            M[0][0] =  m.M[1][1] * invDet;
            M[1][1] =  m.M[0][0] * invDet;
            M[0][1] = -m.M[0][1] * invDet;
            M[1][0] = -m.M[1][0] * invDet;
            M[0][3] = -(M[0][0] * m.M[0][3] + M[0][1] * m.M[1][3]);
            M[1][3] = -(M[1][0] * m.M[0][3] + M[1][1] * m.M[1][3]);
        }
    }
    const Matrix2x4& operator = (const Matrix2x4 &m)
    {
        SetMatrix(m);
        return *this;
    }
    Matrix2x4& Prepend(const Matrix2x4& m)
    {
        Matrix2x4 t = *this;
        M[0][0] = t.M[0][0] * m.M[0][0] + t.M[0][1] * m.M[1][0];
        M[1][0] = t.M[1][0] * m.M[0][0] + t.M[1][1] * m.M[1][0];
        M[0][1] = t.M[0][0] * m.M[0][1] + t.M[0][1] * m.M[1][1];
        M[1][1] = t.M[1][0] * m.M[0][1] + t.M[1][1] * m.M[1][1];
        M[0][2] = M[1][2] = 0;
        M[0][3] = t.M[0][0] * m.M[0][3] + t.M[0][1] * m.M[1][3] + t.M[0][3];
        M[1][3] = t.M[1][0] * m.M[0][3] + t.M[1][1] * m.M[1][3] + t.M[1][3];
        return *this;
    }
    const Matrix2x4& operator *= (const Matrix2x4 &m)
    {
        return Prepend(m);
    }
    void Transform(Point<T>* result, const Point<T>& p) const
    {
        result->x = M[0][0] * p.x + M[0][1] * p.y + M[0][3];
        result->y = M[1][0] * p.x + M[1][1] * p.y + M[1][3];
    }
    Point<T> Transform(const Point<T>& p) const
    {
        Point<T> pt;
        Transform(&pt, p);
        return pt;
    }
    Matrix2x4& Invert()
    {
        SetInverse( Matrix2x4<T>(*this) );
        return *this;
    }
    void TransformByInverse(Point<T>* result, const Point<T>& p) const
    {
        Matrix2x4<T>(*this).Invert().Transform(result, p);
    }
    Point<T> TransformByInverse(const Point<T>& p) const
    {
        Point<T> pt;
        TransformByInverse(&pt, p);
        return pt;
    }
};
typedef Matrix2x4<float> Matrix2F;
}}
namespace Scaleform {
class String
{
};
}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
public:
    virtual ~LogBase();
    virtual bool IsVerboseActionErrors() const;
};
class ASMovieRootBase;
struct ResourceId
{
    UInt32    Id;
};
class MovieDefImpl;
class CharacterHandle;
class DisplayObject;
class DisplayObjContainer;
class InteractiveObject;
class EventId
{
};
class AvmInteractiveObjBase;
class AvmSpriteBase;
class AvmButtonBase;
class AvmTextFieldBase;
class AvmDisplayObjContainerBase;
class AvmDisplayObjBase
{
public:
    virtual ~AvmDisplayObjBase();
    virtual class AvmInteractiveObjBase*    ToAvmInteractiveObjBase() =0;
    virtual class AvmSpriteBase*            ToAvmSpriteBase() =0;
    virtual class AvmButtonBase*            ToAvmButttonBase() =0;
    virtual class AvmTextFieldBase*         ToAvmTextFieldBase() =0;
    virtual class AvmDisplayObjContainerBase* ToAvmDispContainerBase() =0;
    virtual const char*                     GetAbsolutePath(String *ppath) const =0;
};
class AvmInteractiveObjBase : public AvmDisplayObjBase
{
};
class AvmDisplayObjContainerBase : public AvmInteractiveObjBase
{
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
    enum HitTestMask
    {
        HitTest_TestShape       = 1,
        HitTest_IgnoreInvisible = 2
    };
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
    virtual ~DisplayObjectBase();
    virtual void vf02();
    virtual const Render::Matrix2F& GetMatrix() const;
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual bool GetVisible() const;
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual bool PointTestLocal(const Render::PointF &pt, UInt8 hitTestMask = 0) const;
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual bool IsUsedAsMask() const;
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
    mutable float           LastHitTestY;
    mutable Ptr<Render::TreeNode> pRenNode;
    GeomDataType*           pGeomData;
    PerspectiveDataType*    pPerspectiveData;
    IndirectTransformDataType* pIndXFormData;
    UInt16                  ClipDepth;
    mutable UInt16          Flags;
    UInt8                   BlendMode;
    UInt8                   AvmObjOffset;
    UInt16                  GetClipDepth() const                { return ClipDepth; }
    bool                    IsUnloaded() const           { return (Flags & Mask_Unloaded) != 0; }
    bool                    IsScriptableObject() const   { return (Flags & Mask_ScriptableObject) != 0; }
    DisplayObject*          CharToScriptableObject_Unsafe();
    const DisplayObject*    CharToScriptableObject_Unsafe() const;
    AvmDisplayObjBase*      GetAvmObjImpl();
    const AvmDisplayObjBase* GetAvmObjImpl() const;
    void                    GetWorldMatrix(Render::Matrix2F *pmat) const;
    Render::Matrix2F        GetWorldMatrix() const              { Render::Matrix2F m; GetWorldMatrix(&m); return m; }
    DisplayObject*          Scaleform_GFx_DisplayObject_GetMask() const;
    DisplayObject*          GetMask() const { return Scaleform_GFx_DisplayObject_GetMask(); }
};
inline AvmDisplayObjBase* DisplayObjectBase::GetAvmObjImpl()
{
    return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<UInt32*>(this) + AvmObjOffset);
}
inline const AvmDisplayObjBase* DisplayObjectBase::GetAvmObjImpl() const
{
    return reinterpret_cast<const AvmDisplayObjBase*>(reinterpret_cast<const UInt32*>(this) + AvmObjOffset);
}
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
inline DisplayObject* DisplayObjectBase::CharToScriptableObject_Unsafe()
{
    return static_cast<DisplayObject*>(this);
}
inline const DisplayObject* DisplayObjectBase::CharToScriptableObject_Unsafe() const
{
    return static_cast<const DisplayObject*>(this);
}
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
private:
    ArrayLH<DisplayEntry>  DisplayObjectArray;
public:
    UPInt           GetCount() const        { return DisplayObjectArray.GetSize(); }
    DisplayObjectBase*  GetDisplayObject(UPInt index) const  { return DisplayObjectArray[index].GetDisplayObject(); }
};
class DisplayObjContainer : public InteractiveObject
{
protected:
    DisplayList         mDisplayList;
public:
    const DisplayList&  GetDisplayList() const  { return mDisplayList; }
    void                CalcDisplayListHitTestMaskArray(Array<UByte> *phitTest, const Render::PointF &p, bool testShape) const;
};
}}
namespace Scaleform { namespace GFx { namespace AS3 {
class VMAppDomain;
namespace Instances
{
    namespace fl_display
    {
        class DisplayObject;
    }
    namespace fl_events
    {
        class Event;
    }
}
template <typename T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    ~SPtr() {}
    T* GetPtr() const { return pObject; }
    operator T*() const { return pObject; }
private:
    T* pObject;
};
class AvmDisplayObj :
    public NewOverrideBase<StatMV_ActionScript_Mem>,
    public AvmDisplayObjBase
{
private:
    SPtr<Instances::fl_display::DisplayObject>  pAS3CollectiblePtr;
    Instances::fl_display::DisplayObject*       pAS3RawPtr;
protected:
    ::Scaleform::GFx::DisplayObject*                  pDispObj;
private:
    virtual void Bind(::Scaleform::GFx::DisplayObject* po);
public:
    virtual bool                            HasEventHandler(const EventId& id) const;
    virtual bool                            OnEvent(const EventId& id);
    virtual void                            OnEventLoad();
    virtual void                            OnEventUnload();
    virtual void                            OnRemoved(bool byTimeline);
    virtual bool                            OnUnloading(bool m);
    virtual unsigned                        CreateASInstance(bool execute);
    virtual const char*                     GetDefaultASClassName() const;
    virtual String&                         GetASClassName(String* className) const;
    virtual void                            ForceShutdown();
    virtual void                            PropagateEvent(const Instances::fl_events::Event&, bool inclChildren = true);
    virtual void                            OnAdded(bool byTimeline);
    virtual bool                            GetObjectsUnderPoint
        (ArrayDH<Ptr<DisplayObjectBase> >* destArray, const Render::PointF& pt) const;
    virtual bool                            DetachChild(DisplayObjectBase*);
    ::Scaleform::GFx::DisplayObject*                          GetDispObj() const { return pDispObj; }
};
inline AvmDisplayObj* ToAvmDisplayObj(::Scaleform::GFx::DisplayObject* po)
{
    if (!po)
        return 0;
    return static_cast<AvmDisplayObj*>(po->GetAvmObjImpl());
}
class AvmInteractiveObj :
    public AvmDisplayObj,
    public AvmInteractiveObjBase
{
};
class AvmDisplayObjContainer :
    public AvmInteractiveObj,
    public AvmDisplayObjContainerBase
{
public:
    DisplayObjContainer*                GetDisplayObjContainer()
    {
        return static_cast<DisplayObjContainer*>(GetDispObj());
    }
    const DisplayObjContainer*          GetDisplayObjContainer() const
    {
        return static_cast<const DisplayObjContainer*>(GetDispObj());
    }
    virtual bool                        GetObjectsUnderPoint
        (ArrayDH<Ptr<DisplayObjectBase> >* destArray, const Render::PointF& pt) const;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
bool AvmDisplayObjContainer::GetObjectsUnderPoint(
    ArrayDH<Ptr<DisplayObjectBase> >* destArray, const Render::PointF& pt) const
{
    // iterate through children
    const DisplayObjContainer* dobjParent = GetDisplayObjContainer();

    if (!dobjParent->GetVisible())
        return false;

    const DisplayList& dl = dobjParent->GetDisplayList();
    SPInt i, n = (SPInt)dl.GetCount();
    const UInt8 hitMask = DisplayObjectBase::HitTest_TestShape | DisplayObjectBase::HitTest_IgnoreInvisible;

    DisplayObject* pmask = dobjParent->GetMask();
    if (pmask)
    {
        if (pmask->IsUsedAsMask() && !pmask->IsUnloaded())
        {
            Render::Matrix2F matrix;
            matrix.SetInverse(pmask->GetWorldMatrix());
            matrix *= dobjParent->GetWorldMatrix();
            Render::PointF p = matrix.Transform(pt);

            if (!pmask->PointTestLocal(p, hitMask))
                return false;
        }
    }

    Array<UByte> hitTest;
    dobjParent->CalcDisplayListHitTestMaskArray(&hitTest, pt, hitMask);

    Render::Matrix2F m;
    Render::PointF p = pt;
    UPInt oldSz = destArray->GetSize();

    // Go backwards, to check higher objects first.
    for (i = n - 1; i >= 0; i--)
    {
        DisplayObjectBase* pch = dl.GetDisplayObject(i);

        if (pch->IsScriptableObject())
        {
            if (!pch->GetVisible())
                continue;

            if (hitTest.GetSize() && (!hitTest[i] || pch->GetClipDepth()>0))
                continue;

            m = pch->GetMatrix();
            p = m.TransformByInverse(pt);

            ToAvmDisplayObj(pch->CharToScriptableObject_Unsafe())->
                GetObjectsUnderPoint(destArray, p);
        }
    }
    return destArray->GetSize() > oldSz;
}
}}}
