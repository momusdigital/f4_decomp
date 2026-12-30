// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: __forceinline is the library's own SF_INLINE (Kernel/SF_Types.h:388) on IRound (Kernel/SF_Alg.h:57).
// src: PC_PDB_2019 0x142104d50
extern "C" float floorf(float x);
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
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
template<class T, class B = T> class List
{
};
template<class T, class Accessor> class List2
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
    inline Ptr(const Ptr<C> &src)
    {
        if (src.pObject) src.pObject->AddRef();
        pObject = src.pObject;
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
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
template<class C>
class WeakPtr
{
private:
    mutable Ptr<WeakPtrProxy> pProxy;
};
}
namespace Scaleform { namespace Alg {
template <typename T> __forceinline int     IRound(const T a)
    { return (a > 0.0) ? (int)(a + 0.5) : (int)(a - 0.5); }
template <typename T>   inline const T Abs(const T v)
    { return (v>=0) ? v : -v; }
}}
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
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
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
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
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
namespace Scaleform { namespace Render {
class Color
{
};
}}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
};
template <class T>
class Point
{
public:
    T   x;
    T   y;
    inline Point()                     { }
    inline Point(T x2, T y2)           { SetPoint(x2,y2); }
    inline void SetPoint(T x2, T y2)           { x=x2; y=y2; }
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
public:
    enum NoInitType { NoInit };
    inline Rect( )                                         { SetRect(0, 0, 0, 0); }
    inline Rect(NoInitType)                                { }
    inline explicit Rect(T val)                            { SetRect(val, val); }
    inline Rect(const Rect<T> &rc)                         { SetRect(rc); }
    inline Rect(T left, T top, T right, T bottom)          { SetRect(left, top, right, bottom); }
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
    inline void SetRect(T w, T h)                                { SetRect(0, 0, w, h); }
    inline void SetRect(const Rect<T> &rc)                       { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
    inline void Clear()    ;
    inline bool IsNormal() const   { return (x2 >= x1) && (y2 >= y1); }
    inline T Width() const     { return x2-x1; }
    inline T Height() const    { return y2-y1; }
    inline Rect<T>& HClamp(T l, T r);
    inline Rect<T>& VClamp(T t, T b);
    inline Rect<T>& Intersect(T l, T t, T r, T b);
    inline Rect<T>& Intersect(const Rect<T> &r)      { return Intersect(r.x1,r.y1,r.x2,r.y2); }
    inline bool Intersects(const Rect<T> &r) const;
    inline const Rect<T>& operator =  (const Rect<T> &r)   { SetRect(r); return *this; }
};
template <class T>
inline Rect<T>& Rect<T>::HClamp(T left, T right)
{
    if (left>x1)  x1=left;
    if (right<x2) x2=right;
    return *this;
}
template <class T>
inline Rect<T>& Rect<T>::VClamp(T top, T bottom)
{
    if (top>y1)    y1=top;
    if (bottom<y2) y2=bottom;
    return *this;
}
template <class T>
inline Rect<T>& Rect<T>::Intersect(T left, T top, T right, T bottom)
{
    Rect<T> r (left, top, right, bottom);
    if (!Intersects(r))
    {
        Clear();
        return *this;
    }
    x1 = (x1>r.x1) ? x1    : r.x1;
    x2 = (x2>r.x2) ? r.x2  : x2;
    y1 = (y1>r.y1) ? y1    : r.y1;
    y2 = (y2>r.y2) ? r.y2  : y2;
    return *this;
}
template <class T>
inline bool    Rect<T>::Intersects(const Rect<T> &r) const
{
    if ( (y2>=r.y1)&&(r.y2>=y1) )
        if ( (r.x2>=x1)&&(x2>=r.x1) )
            return 1;
    return 0;
}
typedef Point<float> PointF;
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
    float y1, x2, y2;
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
 public:
    inline Matrix2x4();
     void     SetIdentity();
     void     EncloseTransform(Rect<T> *pr, const Rect<T>& r) const;
    Rect<T>            EncloseTransform(const Rect<T>& r) const;
};
template<typename T>
inline Matrix2x4<T>::Matrix2x4()
{
    SetIdentity();
}
template<typename T>
inline Rect<T>  Matrix2x4<T>::EncloseTransform(const Rect<T>& r) const
{
    Rect<T> d(Rect<T>::NoInit);
    EncloseTransform(&d, r);
    return d;
}
template<typename T>
void    Matrix2x4<T>::SetIdentity()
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
typedef Matrix2x4<float> Matrix2F;
template<>
class Matrix2x4Data<float>
{
public:
    static const unsigned Rows = 2;
    __declspec(align(16)) float M[Rows][4];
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
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
};
}
namespace Scaleform {
class AmpStats : public RefCountBase<AmpStats, Stat_Default_Mem>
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
namespace Scaleform {
class Key
{
public:
    enum Code
    {
        None            = 0,
        A               = 65,
        B,
        C,
        D,
        E,
        F,
        G,
        H,
        I,
        J,
        K,
        L,
        M,
        N,
        O,
        P,
        Q,
        R,
        S,
        T,
        U,
        V,
        W,
        X,
        Y,
        Z,
        Num0            = 48,
        Num1,
        Num2,
        Num3,
        Num4,
        Num5,
        Num6,
        Num7,
        Num8,
        Num9,
        KP_0            = 96,
        KP_1,
        KP_2,
        KP_3,
        KP_4,
        KP_5,
        KP_6,
        KP_7,
        KP_8,
        KP_9,
        KP_Multiply,
        KP_Add,
        KP_Enter,
        KP_Subtract,
        KP_Decimal,
        KP_Divide,
        F1              = 112,
        F2,
        F3,
        F4,
        F5,
        F6,
        F7,
        F8,
        F9,
        F10,
        F11,
        F12,
        F13,
        F14,
        F15,
        Backspace       = 8,
        Tab,
        Clear           = 12,
        Return,
        Shift           = 16,
        Control,
        Alt,
        Pause,
        CapsLock        = 20,
        Escape          = 27,
        Space           = 32,
        PageUp,
        PageDown,
        End             = 35,
        Home,
        Left,
        Up,
        Right,
        Down,
        PrintScreen     = 44,
        Insert          = 45,
        Delete,
        Help,
        NumLock         = 144,
        ScrollLock      = 145,
        LeftShift       = 160,
        RightShift,
        LeftControl,
        RightControl,
        LeftAlt,
        RightAlt,
        Semicolon       = 186,
        Equal           = 187,
        Comma           = 188,
        Minus           = 189,
        Period          = 190,
        Slash           = 191,
        Bar             = 192,
        BracketLeft     = 219,
        Backslash       = 220,
        BracketRight    = 221,
        Quote           = 222,
        OEM_AX          = 0xE1,
        OEM_102         = 0xE2,
        ICO_HELP        = 0xE3,
        ICO_00          = 0xE4,
        KeyCount
    };
};
class KeyModifiers
{
public:
    enum
    {
        Key_ShiftPressed    = 0x01,
        Key_CtrlPressed     = 0x02,
        Key_AltPressed      = 0x04,
        Key_CapsToggled     = 0x08,
        Key_NumToggled      = 0x10,
        Key_ScrollToggled   = 0x20,
        Key_ExtendedKey     = 0x40,
        Initialized_Bit     = 0x80,
        Initialized_Mask    = 0xFF
    };
    UInt8   States;
    KeyModifiers(UInt8 st) : States(UInt8(st | Initialized_Bit)) { }
    bool IsShiftPressed() const { return (States & Key_ShiftPressed) != 0; }
};
}
namespace Scaleform { namespace GFx {
class EventId;
class InteractiveObject;
class Event : public NewOverrideBase<Stat_Default_Mem>
{
public:
    enum EventType
    {
        Unknown,
        MouseMove,
        MouseDown,
        MouseUp,
        MouseWheel,
        KeyDown,
        KeyUp,
        SceneResize,
        SetFocus,
        KillFocus,
        TouchBegin,
        TouchEnd,
        TouchMove,
        TouchTap,
        GestureBegin,
        Gesture,
        GestureEnd,
        GestureSimple,
        GamePadAnalog,
        OrientationChanged,
        AppLifecycle,
        DoShowMouse,
        DoHideMouse,
        DoSetMouseCursor,
        EnableClipping,
        DisableClipping,
		Accelerometer,
		Geolocation,
		Status,
        Char,
        IME
    };
};
class KeyboardState : public RefCountBase<KeyboardState, Stat_Default_Mem>
{
public:
    class IListener
    {
    };
protected:
    IListener*          pListener;
    class KeyQueue
    {
    private:
        enum { KeyQueueSize = 100 };
        struct KeyRecord
        {
            UInt32              wcharCode;
            short               code;
            Event::EventType    event;
            UByte               ascii;
        }               Buffer[KeyQueueSize];
        unsigned        PutIdx;
        unsigned        GetIdx;
        unsigned        Count;
    public:
    } KeyQueue;
    UByte               Keymap[Key::KeyCount / 8 + 1];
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
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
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
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem>
class HashUncachedLH
    : public HashLH<C, U, HashF, StatId, HashNode<C,U,HashF>,
                   HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> >
{
};
}
namespace Scaleform { namespace GFx {
class   ASString;
struct ASStringHashFunctor
{
};
template<class U, class BaseType>
class ASStringHashBase : public BaseType
{
};
template <class U>
class ASStringHash : public ASStringHashBase<U, HashUncachedLH<ASString, U, ASStringHashFunctor, StatMV_ASString_Mem> >
{
};
}}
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
    template<>
    class Matrix3x4Data<float>
    {
    public:
        static const unsigned Rows = 3;
        __declspec(align(16)) float M[Rows][4];
    };
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix4x4Data
{
public:
    static const unsigned Rows = 4;
    T   M[Rows][4];
};
template <typename T>
class Matrix4x4 : public Matrix4x4Data<T>
{
};
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform { namespace Render {
template <typename T> T TwipsToPixels(T x) ;
template <> inline float  TwipsToPixels(float x)  { return x * 0.05f; }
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
enum FocusMovedType
{
    GFx_FocusMovedByMouse     = 1,
    GFx_FocusMovedByKeyboard  = 2,
    GFx_FocusMovedByAS        = 3
};
template <UInt32 shift>
inline int G_Get3WayFlag(UInt32 value)
{
    UInt32 v = ((value >> shift) & 3);
    return (v == 3) ? -1 : int(v);
}
template <UInt32 shift>
inline bool G_Is3WayFlagTrue(UInt32 value)
{
    return G_Get3WayFlag<shift>(value) == 1;
}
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
namespace Scaleform { namespace GFx {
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
public:
    enum CharacterDefType
    {
        Unknown,
        Shape,
        MovieData,
        Sprite,
        TextField,
        StaticText,
        Button,
        Video,
        Bitmap,
        EmptySprite
    };
};
}}
namespace Scaleform {
namespace GFx {
class   MovieDefImpl;
class   ASMovieRootBase;
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class UserEventHandler : public State
{
};
class FSCommandHandler : public State
{
};
class StateBag : public FileTypeConstants
{
protected:
    virtual StateBag* GetStateBagImpl() const ;
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    class ContextCaptureNotify;
    template <class C, class B> class ContextData_ImplMixin;
    template <class C> class DisplayHandle;
}
    using ContextImpl::Context;
    using ContextImpl::DisplayHandle;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class RTHandle
{
};
template<class C>
class DisplayHandle : public RTHandle
{
};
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
class Viewport
{
public:
    int      BufferWidth, BufferHeight;
    int      Left, Top;
    int      Width, Height;
    int      ScissorLeft,  ScissorTop;
    int      ScissorWidth, ScissorHeight;
    unsigned Flags;
};
}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
};
class TreeContainer : public TreeNode
{
};
class TreeRoot : public TreeContainer
{
};
}}
namespace Scaleform { namespace Render {
class MeshProvider
{
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
};
}}
namespace Scaleform {
namespace GFx {
class Viewport : public Render::Viewport
{
public:
    float Scale;
    float AspectRatio;
};
class Value : public ListNode<Value>
{
    friend class MovieImpl;
protected:
    class ObjectInterface : public NewOverrideBase<StatMV_Other_Mem>
    {
    };
};
class ExternalInterface : public State
{
};
typedef Render::DisplayHandle<Render::TreeRoot> MovieDisplayHandle;
class Movie : public RefCountBase<Movie, StatMV_Other_Mem>, public StateBag
{
public:
    Ptr<ASMovieRootBase> pASMovieRoot;
    enum ScaleModeType
    {
        SM_NoScale,
        SM_ShowAll,
        SM_ExactFit,
        SM_NoBorder
    };
};
class ExternalLibPtr
{
};
}}
namespace Scaleform {
namespace GFx {
class LoadQueueEntry;
}}
namespace Scaleform {
namespace GFx {
using Render::FilterSet;
class FontManager;
class DrawingContext;
class AvmDisplayObjBase
{
};
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
                          public LogBase<DisplayObjectBase>
{
public:
    typedef Matrix2F                    Matrix;
    typedef Render::BlendMode           BlendType;
protected:
    virtual Ptr<Render::TreeNode>   CreateRenderNode(Render::Context& context) const =0;
public:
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
    void                    GetLevelMatrix(Matrix *pmat) const;
    Matrix                  GetLevelMatrix() const              { Matrix m; GetLevelMatrix(&m); return m; }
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
    virtual Log*            GetLog() const;
    virtual bool            IsVerboseAction() const;
    virtual bool                IsUsedAsMask() const ;
    virtual void SetStateChangeFlags(UInt8 flags) ;
    virtual UInt8 GetStateChangeFlags() const ;
    virtual CharacterDef::CharacterDefType GetType() const ;
};
class DisplayObject : public DisplayObjectBase
{
protected:
    virtual ASString        CreateNewInstanceName() const;
public:
    virtual DrawingContext* GetDrawingContext() ;
    virtual void            DoDisplayCallback() ;
};
}}
namespace Scaleform {
namespace GFx {
class StateBagImpl : public RefCountBase<StateBagImpl, Stat_Default_Mem>,
    public StateBag,
    public LogBase<StateBagImpl>
{
};
}}
namespace Scaleform { namespace GFx {
class InteractiveObject : public DisplayObject
{
public:
    virtual bool   IsFocusAllowed(MovieImpl* proot, unsigned controllerIdx) const;
    virtual bool   IsFocusAllowed(MovieImpl* proot, unsigned controllerIdx);
public:
    virtual bool            IsTabable() const;
    virtual bool            IsFocusRectEnabled() const;
    virtual bool            IsFocusEnabled(FocusMovedType = GFx_FocusMovedByKeyboard) const;
    enum FocusEventType
    {
        KillFocus,
        SetFocus
    };
    virtual void            OnFocus(FocusEventType event,
        InteractiveObject* oldOrNewFocusCh, unsigned controllerIdx, FocusMovedType fmt);
    virtual void            OnGettingKeyboardFocus(unsigned controllerIdx, FocusMovedType) ;
    virtual bool            OnLosingKeyboardFocus
        (InteractiveObject* newFocusCh, unsigned controllerIdx, FocusMovedType fmt = GFx_FocusMovedByKeyboard);
    virtual RectF           GetFocusRect() const;
};
}}
namespace Scaleform { namespace Render {
class TreeShape : public TreeNode
{
};
}}
namespace Scaleform { namespace GFx {
using namespace Render;
}}
namespace Scaleform { namespace GFx {
class FontManagerStates : public RefCountBaseNTS<FontManagerStates, StatMV_Other_Mem>, public StateBag
{
};
}}
namespace Scaleform { namespace GFx {
class InputEventsQueueEntry
{
public:
    enum QueueEntryType
    {
        QE_Mouse,
        QE_Key,
        QE_Touch,
        QE_Gesture,
        QE_AnalogGamePad,
		QE_Accelerometer,
		QE_Geolocation,
		QE_Status
    } t;
    struct MouseEntry
    {
    };
    struct KeyEntry
    {
        UInt32              WcharCode;
        UInt32              Code;
        UByte               AsciiCode;
        UInt8               KeysState;
        UInt8               KeyboardIndex;
    };
    struct GamePadAnalogEntry
    {
    };
    struct TouchEntry
    {
    };
    struct GestureEntry
    {
    };
	struct AccelerometerEntry
    {
    };
	struct GeolocationEntry
    {
		int IdGeo;
		double Latitude, Longitude, Altitude;
		double HAccuracy, VAccuracy, Speed, Heading, Timestamp;
    };
	struct StatusEntry
    {
    };
    union Entry
    {
        MouseEntry      mouseEntry;
        KeyEntry        keyEntry;
        TouchEntry      touchEntry;
        GestureEntry    gestureEntry;
        GamePadAnalogEntry  gamepadAnalogEntry;
		AccelerometerEntry accelerometerEntry;
		GeolocationEntry geolocationEntry;
		StatusEntry statusEntry;
    } u;
};
class InputEventsQueue
{
public:
    typedef InputEventsQueueEntry                    QueueEntry;
protected:
    enum
    {
        Queue_Length = 100
    };
    QueueEntry  Queue[Queue_Length];
    UPInt       StartPos;
    UPInt       UsedEntries;
    PointF      LastMousePos[1];
    UInt32      LastMousePosMask;
};
class MouseState
{
protected:
    mutable WeakPtr<InteractiveObject>    TopmostEntity;
    mutable WeakPtr<InteractiveObject>    PrevTopmostEntity;
    mutable WeakPtr<InteractiveObject>    ActiveEntity;
    mutable ArrayLH<WeakPtr<InteractiveObject> > MouseButtonDownEntities;
    unsigned    CurButtonsState;
    unsigned    PrevButtonsState;
    PointF      LastPosition;
    bool        PrevTopmostEntityWasNull      :1;
};
}}
namespace Scaleform { namespace Render {
class ScreenToWorld
{
private:
    float LastX, LastY;
    Matrix4F MatProj;
    Matrix3F MatView;
    Matrix3F MatWorld;
    Matrix4F MatInvProj;
};
}}
namespace Scaleform {
namespace GFx {
class MovieDefRootNode : public ListNode<MovieDefRootNode>, public NewOverrideBase<StatMV_Other_Mem>
{
};
class ASIntervalTimerIntf : public RefCountBase<ASIntervalTimerIntf, StatMV_ActionScript_Mem>
{
};
struct FocusGroupDescr
{
    Ptr<Render::TreeShape>              FocusRectNode;
    ArrayDH<Ptr<InteractiveObject>, StatMV_Other_Mem> TabableArray;
    mutable WeakPtr<InteractiveObject>  LastFocused;
    UInt32                              LastFocusKeyCode;
    RectF                               LastFocusedRect;
    bool                                FocusRectShown;
};
struct ProcessFocusKeyInfo : public NewOverrideBase<StatMV_Other_Mem>
{
    FocusGroupDescr*        pFocusGroup;
    Ptr<InteractiveObject>  CurFocused;
    int                     CurFocusIdx;
    RectF                   Prev_aRect;
    UInt32                  PrevKeyCode;
    UInt32                  KeyCode;
    UInt8                   KeyboardIndex;
    UInt8                   KeysState;
    bool                    ManualFocus;
    bool                    InclFocusEnabled;
};
class MovieImpl : public Movie
{
public:
    typedef Matrix2F Matrix;
    struct LevelInfo
    {
    };
    struct ReturnValueHolder : public NewOverrideBase<StatMV_ActionScript_Mem>
    {
    };
    class DragState
    {
    public:
        InteractiveObject*  pCharacter;
        InteractiveObject*  pTopmostEntity;
        bool                LockCenter;
        PointF              BoundLT;
        PointF              BoundRB;
        PointF              CenterDelta;
    };
    struct StickyVarNode : public NewOverrideBase<StatMV_ActionScript_Mem>
    {
    };
    enum FlagsType
    {
        Flag_ViewportSet                    = 0x0001,
        Flag_CachedLogFlag                  = 0x0002,
        Flag_VerboseAction                  = 0x0004,
        Flag_LogRootFilenames               = 0x0008,
        Flag_LogChildFilenames              = 0x0010,
        Flag_LogLongFilenames               = 0x0020,
        Flag_SuppressActionErrors           = 0x0040,
        Flag_NeedMouseUpdate                = 0x0080,
        Flag_LevelClipsChanged              = 0x0100,
        Flag_AdvanceCalled                  = 0x0200,
        Flag_HasChanges                     = 0x0400,
        Flag_NoInvisibleAdvanceFlag         = 0x0800,
        Flag_SetCursorTypeFuncOverloaded    = 0x1000,
        Flag_ContinueAnimation              = 0x2000,
        Flag_StageAutoOrients               = 0x4000,
        Flag_OnEventLoadProgressCalled      = 0x8000,
        Flag_DisableFocusAutoRelByClick     = 0x010000,
        Flag_BackgroundSetByTag             = 0x020000,
        Flag_MovieIsFocused                 = 0x040000,
        Flag_OptimizedAdvanceListInvalid    = 0x080000,
        Flag_Paused                         = 0x100000,
        Flag_ExitRequested                  = 0x200000,
        Shift_DisableFocusAutoRelease       = 22,
        Shift_AlwaysEnableFocusArrowKeys    = 24,
        Shift_AlwaysEnableKeyboardPress     = 26,
        Shift_DisableFocusRolloverEvent     = 28,
        Shift_DisableFocusKeys              = 30
    };
    LoadQueueEntry*     pLoadQueueHead;
    UInt32              LastLoadQueueEntryCnt;
    Ptr<AmpStats> AdvanceStats;
    bool                IsAlwaysEnableFocusArrowKeys() const;
    void                InitFocusKeyInfo(ProcessFocusKeyInfo* pfocusInfo,
                                         const InputEventsQueue::QueueEntry::KeyEntry& keyEntry,
                                         bool inclFocusEnabled,
                                         FocusGroupDescr* pfocusGroup = 0);
    void                ProcessFocusKey(Event::EventType event,
                                        const InputEventsQueue::QueueEntry::KeyEntry& keyEntry,
                                        ProcessFocusKeyInfo* pfocusInfo);
protected:
    const FocusGroupDescr&  GetFocusGroup(unsigned controllerIdx) const
    {
        return FocusGroups[FocusGroupIndexes[controllerIdx]];
    }
public:
    inline bool         IsFocusRectShown(unsigned controllerIdx) const
    {
        return GetFocusGroup(controllerIdx).FocusRectShown;
    }
public:
    Value::ObjectInterface*     pObjectInterface;
    MemoryHeap*                 pHeap;
    Ptr<MovieDefImpl>           pMainMovieDef;
    InteractiveObject*          pMainMovie;
    ArrayLH<LevelInfo, StatMV_Other_Mem>  MovieLevels;
    List<MovieDefRootNode>      RootMovieDefNodes;
    Ptr<StateBagImpl>           pStateBag;
    Ptr<Render::TreeRoot>       pRenderRoot;
    MovieDisplayHandle          hDisplayRoot;
    Ptr<Render::TreeContainer>  pTopMostRoot;
    GFx::Viewport               mViewport;
    float                       PixelScale;
    float                       ViewScaleX, ViewScaleY;
    float                       ViewOffsetX, ViewOffsetY;
    ScaleModeType               ViewScaleMode;
    RectF                       VisibleFrameRect;
    RectF                       SafeRect;
    Matrix                      ViewportMatrix;
    Render::ScreenToWorld       ScreenToWorld;
    mutable Ptr<Log>            pCachedLog;
    Ptr<UserEventHandler>       pUserEventHandler;
    Ptr<FSCommandHandler>       pFSCommandHandler;
    Ptr<ExternalInterface>      pExtIntfHandler;
    Ptr<FontManagerStates>      pFontManagerStates;
    ExternalLibPtr*             pXMLObjectManager;
    UInt64                      TimeElapsed;
    float                       TimeRemainder;
    float                       FrameTime;
    unsigned                    ForceFrameCatchUp;
    GFx::InputEventsQueue			InputEventsQueue;
    Color                       BackgroundColor;
    MouseState                  mMouseState[1];
    unsigned                    MouseCursorCount;
    void*                       UserData;
    KeyboardState               KeyboardStates[1];
protected:
    ReturnValueHolder*          pRetValHolder;
public:
    UInt32                      InstanceNameCount;
    DragState                   CurrentDragStates[1];
    ASStringHash<StickyVarNode*> StickyVariables;
    ArrayLH<Ptr<InteractiveObject>, StatMV_Other_Mem> TopmostLevelCharacters;
    UInt64                                  StartTickMs, PauseTickMs;
    ArrayLH<Ptr<ASIntervalTimerIntf> ,StatMV_Other_Mem> IntervalTimers;
    int                                     LastIntervalTimerId;
    Ptr<Render::TreeContainer>              FocusRectContainerNode;
    FocusGroupDescr                         FocusGroups[16];
    unsigned                                FocusGroupsCnt;
    UInt8                                   FocusGroupIndexes[16];
    InteractiveObject*                      pPlayListHead;
    InteractiveObject*                      pPlayListOptHead;
    InteractiveObject*                      pUnloadListHead;
    UInt32                                  Flags;
};
inline bool MovieImpl::IsAlwaysEnableFocusArrowKeys() const
{
    return G_Is3WayFlagTrue<Shift_AlwaysEnableFocusArrowKeys>(Flags);
}
}}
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
void MovieImpl::ProcessFocusKey(Event::EventType event,
                                const InputEventsQueue::QueueEntry::KeyEntry& keyEntry,
                                ProcessFocusKeyInfo* pfocusInfo)
{
    if (event == Event::KeyDown)
    {
        if (keyEntry.Code == Key::Tab ||
            ((IsFocusRectShown(keyEntry.KeyboardIndex) || pfocusInfo->ManualFocus) &&
            (keyEntry.Code == Key::Left || keyEntry.Code == Key::Right ||
             keyEntry.Code == Key::Up || keyEntry.Code == Key::Down)))
        {
            InitFocusKeyInfo(pfocusInfo, keyEntry, false);
            const FocusGroupDescr& focusGroup = *pfocusInfo->pFocusGroup;
            int tabableArraySize = (int)focusGroup.TabableArray.GetSize();
            if (keyEntry.Code == Key::Tab)
            {
                int cnt;
                int curFocusIdx = pfocusInfo->CurFocusIdx;
                pfocusInfo->CurFocusIdx = -1;
                for (cnt = 0; cnt < tabableArraySize; ++cnt)
                {
                    if (KeyModifiers(keyEntry.KeysState).IsShiftPressed())
                    {
                        if (--curFocusIdx < 0)
                            curFocusIdx = tabableArraySize-1;
                    }
                    else
                    {
                        if (++curFocusIdx >= tabableArraySize)
                            curFocusIdx = 0;
                    }
                    if (focusGroup.TabableArray[curFocusIdx] &&
                        (pfocusInfo->InclFocusEnabled || focusGroup.TabableArray[curFocusIdx]->IsTabable()) &&
                        focusGroup.TabableArray[curFocusIdx]->IsFocusAllowed(this, pfocusInfo->KeyboardIndex))
                    {
                        pfocusInfo->CurFocusIdx = curFocusIdx;
                        break;
                    }
                }
            }
            else if (pfocusInfo->CurFocused)
            {
                if (pfocusInfo->CurFocused->IsFocusRectEnabled() || IsAlwaysEnableFocusArrowKeys() || pfocusInfo->ManualFocus)
                {
                    DisplayObjectBase::Matrix ma = pfocusInfo->CurFocused->GetLevelMatrix();
                    RectF aRect  = ma.EncloseTransform(pfocusInfo->CurFocused->GetFocusRect());
                    if (pfocusInfo->PrevKeyCode == keyEntry.Code)
                    {
                        if (keyEntry.Code == Key::Up || keyEntry.Code == Key::Down)
                        {
                            aRect.x1      = pfocusInfo->Prev_aRect.x1;
                            aRect.x2     = pfocusInfo->Prev_aRect.x2;
                        }
                        else if (keyEntry.Code == Key::Right || keyEntry.Code == Key::Left)
                        {
                            aRect.y1       = pfocusInfo->Prev_aRect.y1;
                            aRect.y2    = pfocusInfo->Prev_aRect.y2;
                        }
                    }
                    else
                    {
                        pfocusInfo->Prev_aRect  = aRect;
                        pfocusInfo->PrevKeyCode = keyEntry.Code;
                    }
                    if (keyEntry.Code == Key::Right || keyEntry.Code == Key::Left)
                    {
                        int newFocusIdx = pfocusInfo->CurFocusIdx;
                        RectF newFocusRect;
                        newFocusRect.x1 = newFocusRect.x2 = (keyEntry.Code == Key::Right) ? float(2147483647) : float((-2147483647 - 1));
                        newFocusRect.y1 = newFocusRect.y2 = float(2147483647);
                        bool hitStipe = false;
                        for (int i = 0; i < tabableArraySize - 1; ++i)
                        {
                            newFocusIdx = (keyEntry.Code == Key::Right) ? newFocusIdx + 1 : newFocusIdx - 1;
                            if (newFocusIdx >= tabableArraySize)
                                newFocusIdx = 0;
                            else if (newFocusIdx < 0)
                                newFocusIdx = tabableArraySize - 1;
                            Ptr<InteractiveObject> b = focusGroup.TabableArray[newFocusIdx];
                            if ((!pfocusInfo->InclFocusEnabled && !b->IsTabable()) ||
                                !b->IsFocusAllowed(this, pfocusInfo->KeyboardIndex))
                            {
                                continue;
                            }
                            DisplayObjectBase::Matrix mb = b->GetLevelMatrix();
                            RectF bRect  = mb.EncloseTransform(b->GetFocusRect());
                            bool  curHitStripe    = false;
                            RectF stripeRect;
                            if (keyEntry.Code == Key::Right)
                                stripeRect = RectF(aRect.x2+1, aRect.y1, float(3.402823466e+38F), aRect.y2);
                            else
                                stripeRect = RectF(float(1.175494351e-38F), aRect.y1, aRect.x1-1, aRect.y2);
                            if (bRect.Intersects(stripeRect))
                            {
                                RectF intersectionRect = bRect;
                                intersectionRect.Intersect(stripeRect);
                                if (intersectionRect.Height() >= 40)
                                    curHitStripe    = true;
                            }
                            if (curHitStripe)
                            {
                                if (!hitStipe)
                                {
                                    pfocusInfo->CurFocusIdx = newFocusIdx;
                                    newFocusRect            = bRect;
                                    hitStipe                = true;
                                    continue;
                                }
                            }
                            if (hitStipe && !curHitStripe)
                                continue;
                            PointF vector1, vector2;
                            if (keyEntry.Code == Key::Right)
                            {
                                PointF ptBeg(aRect.x2, aRect.y1 + aRect.Height()/2);
                                RectF brect(bRect), newrect(newFocusRect);
                                brect.HClamp  (aRect.x2, bRect.x2);
                                newrect.HClamp(aRect.x2, newFocusRect.x2);
                                if (!brect.IsNormal() || Alg::IRound(TwipsToPixels(brect.Width())) <= 3)
                                    continue;
                                PointF ptEnd1(brect.x1, bRect.y1 + bRect.Height()/2);
                                PointF ptEnd2(newrect.x1, newFocusRect.y1 + newFocusRect.Height()/2);
                                vector1.x = floorf(TwipsToPixels(ptEnd1.x - ptBeg.x));
                                vector1.y = floorf(TwipsToPixels(ptEnd1.y - ptBeg.y));
                                vector2.x = floorf(TwipsToPixels(ptEnd2.x - ptBeg.x));
                                vector2.y = floorf(TwipsToPixels(ptEnd2.y - ptBeg.y));
                                if (vector1.x < 0)
                                    continue;
                            }
                            else
                            {
                                PointF ptBeg(aRect.x1, aRect.y1 + aRect.Height()/2);
                                RectF brect(bRect), newrect(newFocusRect);
                                brect.HClamp  (bRect.x1, aRect.x1);
                                newrect.HClamp(newFocusRect.x1, aRect.x1);
                                if (!brect.IsNormal() || Alg::IRound(TwipsToPixels(brect.Width())) <= 3)
                                    continue;
                                PointF ptEnd1(brect.x2, bRect.y1 + bRect.Height()/2);
                                PointF ptEnd2(newrect.x2, newFocusRect.y1 + newFocusRect.Height()/2);
                                vector1.x = floorf(TwipsToPixels(ptEnd1.x - ptBeg.x));
                                vector1.y = floorf(TwipsToPixels(ptEnd1.y - ptBeg.y));
                                vector2.x = floorf(TwipsToPixels(ptEnd2.x - ptBeg.x));
                                vector2.y = floorf(TwipsToPixels(ptEnd2.y - ptBeg.y));
                                if (vector1.x > 0)
                                    continue;
                            }
                            if ((hitStipe &&
                                 (Alg::Abs(vector1.x) < Alg::Abs(vector2.x) || (vector1.x == vector2.x && Alg::Abs(vector1.y) < Alg::Abs(vector2.y)))) ||
                                (!hitStipe &&
                                (vector1.x*vector1.x + vector1.y*vector1.y <
                                vector2.x*vector2.x + vector2.y*vector2.y)))
                            {
                                pfocusInfo->CurFocusIdx = newFocusIdx;
                                newFocusRect            = bRect;
                            }
                        }
                    }
                    else if (keyEntry.Code == Key::Up || keyEntry.Code == Key::Down)
                    {
                        int newFocusIdx = pfocusInfo->CurFocusIdx;
                        RectF newFocusRect(0);
                        newFocusRect.x1 = float(2147483647);
                        newFocusRect.y1 = (keyEntry.Code == Key::Down) ? float(2147483647) : float((-2147483647 - 1));
                        bool hitStipe = false;
                        for (int i = 0; i < tabableArraySize - 1; ++i)
                        {
                            newFocusIdx = (keyEntry.Code == Key::Down) ? newFocusIdx + 1 : newFocusIdx - 1;
                            if (newFocusIdx >= tabableArraySize)
                                newFocusIdx = 0;
                            else if (newFocusIdx < 0)
                                newFocusIdx = tabableArraySize - 1;
                            Ptr<InteractiveObject> b  = focusGroup.TabableArray[newFocusIdx];
                            if ((!pfocusInfo->InclFocusEnabled && !b->IsTabable()) ||
                                !b->IsFocusAllowed(this, pfocusInfo->KeyboardIndex))
                            {
                                continue;
                            }
                            DisplayObjectBase::Matrix mb = b->GetLevelMatrix();
                            RectF bRect  = mb.EncloseTransform(b->GetFocusRect());
                            bool  curHitStripe    = false;
                            RectF stripeRect;
                            if (keyEntry.Code == Key::Down)
                                stripeRect = RectF(aRect.x1, aRect.y2 + 1, aRect.x2, float(3.402823466e+38F));
                            else
                                stripeRect = RectF(aRect.x1, float(1.175494351e-38F), aRect.x2, aRect.y1 - 1);
                            if (bRect.Intersects(stripeRect))
                            {
                                RectF intersectionRect = bRect;
                                intersectionRect.Intersect(stripeRect);
                                if (intersectionRect.Width() >= 40)
                                    curHitStripe    = true;
                            }
                            if (curHitStripe)
                            {
                                if (!hitStipe)
                                {
                                    pfocusInfo->CurFocusIdx = newFocusIdx;
                                    newFocusRect = bRect;
                                    hitStipe = true;
                                    continue;
                                }
                            }
                            if (hitStipe && !curHitStripe)
                                continue;
                            PointF vector1, vector2;
                            if (keyEntry.Code == Key::Up)
                            {
                                PointF ptBeg(aRect.x1 + aRect.Width()/2, aRect.y1);
                                RectF brect(bRect), newrect(newFocusRect);
                                brect.VClamp  (bRect.y1, aRect.y1);
                                newrect.VClamp(newFocusRect.y1, aRect.y1);
                                if (!brect.IsNormal() || Alg::IRound(TwipsToPixels(brect.Height())) <= 3)
                                    continue;
                                PointF ptEnd1(brect.x1 + brect.Width()/2, brect.y2);
                                PointF ptEnd2(newrect.x1 + newrect.Width()/2, newrect.y2);
                                vector1.x = floorf(TwipsToPixels(ptEnd1.x - ptBeg.x));
                                vector1.y = floorf(TwipsToPixels(ptEnd1.y - ptBeg.y));
                                vector2.x = floorf(TwipsToPixels(ptEnd2.x - ptBeg.x));
                                vector2.y = floorf(TwipsToPixels(ptEnd2.y - ptBeg.y));
                                if (vector1.y > 0)
                                    continue;
                            }
                            else
                            {
                                PointF ptBeg(aRect.x1 + aRect.Width()/2, aRect.y2);
                                RectF brect(bRect), newrect(newFocusRect);
                                brect.VClamp  (aRect.y2, bRect.y2);
                                newrect.VClamp(aRect.y2, newFocusRect.y2);
                                if (!brect.IsNormal() || Alg::IRound(TwipsToPixels(brect.Height())) <= 3)
                                    continue;
                                PointF ptEnd1(brect.x1 + brect.Width()/2, brect.y1);
                                PointF ptEnd2(newrect.x1 + newrect.Width()/2, newrect.y1);
                                vector1.x = floorf(TwipsToPixels(ptEnd1.x - ptBeg.x));
                                vector1.y = floorf(TwipsToPixels(ptEnd1.y - ptBeg.y));
                                vector2.x = floorf(TwipsToPixels(ptEnd2.x - ptBeg.x));
                                vector2.y = floorf(TwipsToPixels(ptEnd2.y - ptBeg.y));
                                if (vector1.y < 0)
                                    continue;
                            }
                            if ((hitStipe &&
                                (Alg::Abs(vector1.y) < Alg::Abs(vector2.y) || (vector1.y == vector2.y && Alg::Abs(vector1.x) < Alg::Abs(vector2.x)))) ||
                                (!hitStipe &&
                                (vector1.x*vector1.x + vector1.y*vector1.y <
                                vector2.x*vector2.x + vector2.y*vector2.y)))
                            {
                                pfocusInfo->CurFocusIdx = newFocusIdx;
                                newFocusRect = bRect;
                            }
                        }
                    }
                }
            }
            if (pfocusInfo->CurFocusIdx >= 0 && pfocusInfo->CurFocusIdx < tabableArraySize)
            {
                pfocusInfo->CurFocused = focusGroup.TabableArray[pfocusInfo->CurFocusIdx];
            }
            else
            {
                pfocusInfo->CurFocused = 0;
            }
        }
    }
}
}}
