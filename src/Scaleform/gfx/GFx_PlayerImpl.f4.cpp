// Functions of Scaleform/gfx/GFx_PlayerImpl in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <xmmintrin.h>
#include <windows.h>
#include <intrin.h>
#include "stddef.h"

// @f4 0x1420f7330  Scaleform/gfx/GFx_PlayerImpl.h:293
namespace ns_Scaleform_GFx_FocusGroupDescr_ctor {
namespace Scaleform
{
    class MemoryHeap
    {
    public:
        virtual void VSlot00();
        virtual void VSlot01();
        virtual void VSlot02();
        virtual void VSlot03();
        virtual void VSlot04();
        virtual void VSlot05();
        virtual void VSlot06();
        virtual void VSlot07();
        virtual void VSlot08();
        virtual void VSlot09();
        virtual void VSlot10();
        virtual void VSlot11();
        virtual void VSlot12();
        virtual void VSlot13();
        virtual void VSlot14();
        virtual MemoryHeap* GetAllocHeap(const void* thisPtr);
    };
}

// The global heap (Scaleform::Memory::pGlobalHeap).
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class Memory
    {
    public:
        static MemoryHeap* GetHeapByAddress(const void* p) { return Scaleform_Memory_pGlobalHeap->GetAllocHeap(p); }
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        ~Ptr();

        C* pObject;
    };

    template <class C>
    class WeakPtr
    {
    public:
        WeakPtr() : pProxy(0) {}

        void* pProxy;
    };

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        uint64_t Capacity;
    };

    template <class T, int SID, class SizePolicy>
    class ArrayDH
    {
    public:
        ArrayDH(MemoryHeap* heap) : Data(0), Size(0), pHeap(heap) {}
        ~ArrayDH();

        T* Data;
        uint64_t Size;
        SizePolicy Policy;
        MemoryHeap* pHeap;
    };

    namespace Render
    {
        class TreeShape;

        template <class T>
        class __declspec(align(16)) Rect
        {
        public:
            Rect() : x1(0), y1(0), x2(0), y2(0) {}

            T x1, y1, x2, y2;
        };
    }

    namespace GFx
    {
        class InteractiveObject;
        class CharacterHandle;

        struct FocusGroupDescr
        {
            FocusGroupDescr(MemoryHeap* heap);

            Ptr<Render::TreeShape> FocusRectNode;                                      // +0x00
            ArrayDH<Ptr<InteractiveObject>, 327, ArrayDefaultPolicy> TabableArray;     // +0x08
            WeakPtr<InteractiveObject> LastFocused;                                    // +0x28
            Ptr<CharacterHandle> ModalClip;                                            // +0x30
            unsigned long LastFocusKeyCode;                                            // +0x38
            Render::Rect<float> LastFocusedRect;                                       // +0x40
            bool FocusRectShown;                                                       // +0x50
            uint8_t TabableArrayStatus;                                                // +0x51
        };

        // src: PC_PDB_2019 0x1420f7330
        FocusGroupDescr::FocusGroupDescr(MemoryHeap* heap)
            : TabableArray(heap ? heap : Memory::GetHeapByAddress(this)), LastFocusKeyCode(0), FocusRectShown(false), TabableArrayStatus(0)
        {
        }
    }
}
}   // namespace ns_Scaleform_GFx_FocusGroupDescr_ctor

// @f4 0x1420f8090  Scaleform/gfx/GFx_LoaderImpl.h:266
namespace ns_Scaleform_GFx_StateBagImpl_ctor {
extern const void* const Scaleform_GFx_StateBagImpl_vftable_RefCountBase[];   // Scaleform::GFx::StateBagImpl vtable
extern const void* const Scaleform_GFx_StateBagImpl_vftable_StateBag[];   // Scaleform::GFx::StateBagImpl vtable for StateBag
extern const void* const Scaleform_GFx_StateBagImpl_vftable_LogBase[];   // Scaleform::GFx::StateBagImpl vtable for LogBase

namespace Scaleform
{
    // src: Scaleform GFx SDK (Kernel/SF_RefCount.h)
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;   // 08
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    // src: Scaleform GFx SDK (Kernel/SF_RefCount.h)
    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr& operator=(C* pobj)
        {
            if (pobj)
                pobj->AddRef();
            if (pObject)
                pObject->Release();
            pObject = pobj;
            return *this;
        }

        C* pObject;
    };

    // src: Scaleform GFx SDK (Kernel/SF_Atomic.h)
    class Lock
    {
    public:
        Lock(unsigned spinCount = 0);

        struct CriticalSection
        {
            void* DebugInfo;
            long LockCount;
            long RecursionCount;
            void* OwningThread;
            void* LockSemaphore;
            unsigned __int64 SpinCount;
        };
        CriticalSection cs;
    };

namespace GFx
{
    class Log;

    template <class C, int Stat>
    class __declspec(novtable) RefCountBase : public RefCountVImpl
    {
    public:
        RefCountBase() { *reinterpret_cast<const void* const**>(this) = Scaleform_GFx_StateBagImpl_vftable_RefCountBase; }
    };

    // src: Scaleform GFx SDK (GFx/GFx_Loader.h)
    class __declspec(novtable) StateBag
    {
    public:
        StateBag() { *reinterpret_cast<const void* const**>(this) = Scaleform_GFx_StateBagImpl_vftable_StateBag; }
        virtual StateBag* GetStateBagImpl() const;
    };

    // src: Scaleform GFx SDK (GFx/GFx_Log.h)
    template <class C>
    class __declspec(novtable) LogBase
    {
    public:
        LogBase() { *reinterpret_cast<const void* const**>(this) = Scaleform_GFx_StateBagImpl_vftable_LogBase; }
        virtual Log* GetLog() const;
    };

    // src: PC_PDB_2019 0x1420f8090 (Scaleform/GFx/GFx_PlayerImpl.cpp)
    class __declspec(novtable) StateBagImpl : public RefCountBase<StateBagImpl, 2>, public StateBag, public LogBase<StateBagImpl>
    {
    public:
        StateBagImpl(StateBagImpl* pdelegate);

        struct StatePtrHashSet
        {
            StatePtrHashSet() : pTable(0) {}
            void* pTable;
        };

        Ptr<StateBagImpl> pDelegate;   // 20
        StatePtrHashSet States;        // 28
        Lock StateLock;                // 30
    };

    // src: PC_PDB_2019 0x1420f8090
    StateBagImpl::StateBagImpl(StateBagImpl* pdelegate)
    {
        pDelegate = pdelegate;
    }
}
}
}   // namespace ns_Scaleform_GFx_StateBagImpl_ctor

// @f4 0x1420f94e0  Scaleform/gfx/GFx_PlayerImpl.cpp:544
namespace ns_Scaleform_GFx_MovieImpl_dtor {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1420f94e0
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
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
template<class T, class B = T> class List
{
public:
    typedef T ValueType;
    void Clear()
    {
        Root.pNext = Root.pPrev = (ValueType*)&Root;
    }
          ValueType* GetFirst()       { return Root.pNext; }
    bool IsNull (const ValueType* p) const { return p == (const T*)(const B*)&Root; }
private:
    ListNode<B> Root;
};
template<class T, class Accessor> class List2
{
public:
    typedef T ValueType;
private:
    ValueType Root;
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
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
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static void         __stdcall Free(void *p)                    { return Scaleform_Memory_pGlobalHeap->Free(p); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
public:
              void operator delete(void *p) { ; Scaleform::Memory::Free((p)); }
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
protected:
    mutable int    RefCount;
public:
     virtual ~RefCountNTSImplCore();
};
class RefCountImpl : public RefCountImplCore
{
public:
     void    AddRef();
     void    Release();
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
    inline void    AddRef() const ;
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
    inline const Ptr<C>& operator = (const Ptr<C> &src)
    {
        if (src) src->AddRef();
        if (pObject) pObject->Release();
        pObject = src;
        return *this;
    }
    inline void    Clear()
    {
        if (pObject) pObject->Release();
        pObject = 0;
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
class WeakPtrProxy : public NewOverrideBase<Stat_Default_Mem>
{
public:
    inline void  Release()
    {
        RefCount--;
        if (RefCount == 0)
            delete this;
    }
private:
    int                         RefCount;
};
template<class C>
class WeakPtr
{
private:
    mutable Ptr<WeakPtrProxy> pProxy;
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
public:
    static void Free(void *p)
    {
        Memory::Free(p);
    }
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
public:
    static void Free(void *p)
    {
        Memory::Free(p);
    }
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
public:
    static void Free(void *p)
    {
        if (p)
            Memory::Free(p);
    }
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
public:
    static void ConstructArray(void* p, UPInt count);
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i=0; i<count; ++i, --p)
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
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ~ArrayDataBase()
    {
        Allocator::DestructArray(Data, Size);
        Allocator::Free(Data);
    }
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
template<class T, class Allocator, class SizePolicy> struct ArrayDataCC :
ArrayDataBase<T, Allocator, SizePolicy>
{
    ValueType   DefaultValue;
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    void    Clear()                     { Data.Resize(0); }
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
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayPOD : public ArrayBase<ArrayData<T, AllocatorGH_POD<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayCC : public ArrayBase<ArrayDataCC<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class String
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
class Point
{
public:
    T   x;
    T   y;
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
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
};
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
class   AcquireInterface
{
};
class   Waitable : public RefCountBase<Waitable, Stat_Default_Mem>
{
};
class Event : public Waitable, public AcquireInterface
{
};
typedef void* ThreadId;
}
namespace Scaleform { namespace Render {
class ThreadCommandQueue
{
};
}}
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
};
}
namespace Scaleform {
class AmpStats : public RefCountBase<AmpStats, Stat_Default_Mem>
{
};
class AmpMovieObjectDesc : public RefCountBase<AmpMovieObjectDesc, Stat_Default_Mem>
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
enum StatIME
{
    StatIME_Default = StatGroup_GFxIME,
    StatIME_Mem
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
}
namespace Scaleform { namespace GFx {
class AppLifecycleEvent;
class EventId;
class AccelerometerEvent;
class GeolocationEvent;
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
class OrientationEvent : public Event
{
public:
    enum OrientationType
    {
        Default,
        RotatedLeft,
        RotatedRight,
        UpsideDown,
        Unknown
    } Orientation;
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
class IMEEvent : public Event
{
};
}}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
public:
    ~HashSetBase();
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
public:
    Container   mHash;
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
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem>
class HashUncachedLH
    : public HashLH<C, U, HashF, StatId, HashNode<C,U,HashF>,
                   HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> >
{
};
}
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
};
class ASString : public ASConstString
{
public:
    ~ASString()
    {
        pNode->Release();
    }
};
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
    public:
        static const unsigned Rows = 3;
        T   M[Rows][4];
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
    typedef Matrix3x4<float> Matrix3F;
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
namespace Scaleform {
namespace GFx {
using Render::PointF;
enum FocusMovedType
{
    GFx_FocusMovedByMouse     = 1,
    GFx_FocusMovedByKeyboard  = 2,
    GFx_FocusMovedByAS        = 3
};
template <UInt32 mask>
inline void G_SetFlag(UInt32& pvalue, bool state)
{
    (state) ? (pvalue |= mask) : (pvalue &= (~mask));
}
}}
namespace Scaleform { namespace GFx {
class FileTypeConstants
{
};
class ResourceKey
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
public:
    void        Release();
    virtual ResourceKey  GetKey()                        ;
};
}}
namespace Scaleform { namespace Render { namespace Text {
class WordWrapHelper
{
};
}}}
namespace Scaleform {
namespace GFx {
class MovieDefImpl;
}}
namespace Scaleform {
namespace GFx {
class   IMEManagerBase;
class State :  public RefCountBase<State, Stat_Default_Mem>
{
public:
    enum StateType
    {
        State_None,
        State_Translator,
        State_Log,
        State_ActionControl,
        State_UserEventHandler,
        State_FSCommandHandler,
        State_ExternalInterface,
		State_MultitouchInterface,
		State_ExtensionContextInterface,
        State_VirtualKeyboardInterface,
		State_AccelerometerInterface,
		State_GeolocationInterface,
        State_FileOpener,
        State_URLBuilder,
        State_ImageCreator,
        State_ImageFileHandlerRegistry,
        State_ParseControl,
        State_ProgressHandler,
        State_ImportVisitor,
        State_FontPackParams,
        State_FontLib,
        State_DefaultFontLibName,
        State_FontProvider,
        State_FontMap,
        State_TaskManager,
        State_Clipboard,
        State_TextKeyMap,
        State_IMEManager,
        State_XMLSupport,
        State_ZlibSupport,
        State_FontCompactorParams,
        State_ImagePackerParams,
        State_Audio,
        State_Video,
        State_TestStream,
        State_SharedObject,
        State_UrlNavigator,
        State_LocSupport,
        State_AS2Support,
        State_AS3Support
    };
};
class UserEventHandler : public State
{
};
class FSCommandHandler : public State
{
};
class FileOpenerBase : public State
{
};
class URLBuilder : public State
{
public:
    friend class LoadStates;
};
class StateBag : public FileTypeConstants
{
protected:
    virtual StateBag* GetStateBagImpl() const ;
public:
    virtual ~StateBag () { }
    virtual void        SetState(State::StateType state, State* pstate);
    virtual State*      GetStateAddRef(State::StateType state) const;
    inline Ptr<IMEManagerBase>  GetIMEManager() const;
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
};
}}
namespace Scaleform { namespace Render {
class TreeCacheNode;
namespace ContextImpl {
    class Context;
    class ContextCaptureNotify;
    template <class C, class B> class ContextData_ImplMixin;
    template <class C> class DisplayHandle;
    template<class C> struct NonlocalCloneArg;
}
    using ContextImpl::Context;
    using ContextImpl::ContextCaptureNotify;
    using ContextImpl::DisplayHandle;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
struct EntryPage;
class EntryData;
class EntryChange;
class ContextLock : public RefCountBase<ContextLock, StatRender_Context_Mem>
{
};
class RTHandle
{
    friend class Context;
    struct HandleData : public RefCountBase<HandleData, StatRender_Context_Mem>,
                        public ListNode<HandleData>
    {
    };
    Ptr<HandleData> pData;
public:
    ~RTHandle();
    void    Clear() { pData.Clear(); }
};
template<class C>
class DisplayHandle : public RTHandle
{
};
class Entry
{
protected:
    friend class Snapshot;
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
    struct PropagateNode : public ListNode<PropagateNode>
    {
    };
    PropagateNode   PNode;
    void            destroyHelper();
public:
    inline void         AddRef()      ;
    inline void         Release()     { if (--RefCount == 0) destroyHelper(); }
};
struct EntryListAccessor
{
};
typedef List2<Entry, EntryListAccessor> EntryList;
class RenderNotify
{
public:
    struct ContextNode : public ListNode<ContextNode>
    {
        Context* pContext;
    };
};
class ContextCaptureNotify : public ListNode<ContextCaptureNotify>
{
};
struct EntryPageBase : public ListNode<EntryPageBase>
{
};
class EntryTable
{
    Context*        pContext;
    MemoryHeap*     pHeap;
    List<EntryPage, EntryPageBase> EntryPages;
    EntryList       FreeNodes;
    Snapshot*       pActiveSnapshot;
};
enum SnapshotState
{
    SS_Active,
    SS_Captured,
    SS_Displaying,
    SS_Finalizing,
    SS_Total_States
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
    ~Context();
    void    Shutdown(bool waitFlag);
private:
    MemoryHeap*       pHeap;
    ThreadId          CreateThreadId;
    EntryTable        Table;
    Ptr<ContextLock>  pCaptureLock;
    List<ContextCaptureNotify> CaptureNotifyList;
    RenderNotify*   pRenderer;
    bool            MultiThreadedUse;
    Event* pShutdownEvent;
    RenderNotify::ContextNode RenderNode;
    List<RTHandle::HandleData> RTHandleList;
    Snapshot*   pSnapshots[SS_Total_States];
    UInt64      SnapshotFrameIds[SS_Total_States];
    UInt64      FinalizedFrameId;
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
public:
    void        Remove(UPInt index, UPInt count);
    UPInt       GetSize() const;
};
class TreeRoot : public TreeContainer
{
};
}}
namespace Scaleform { namespace Render {
class DrawableImageContext : public RefCountBase<DrawableImageContext, Stat_Default_Mem>,
                             public ContextCaptureNotify
{
};
}}
namespace Scaleform { namespace Render {
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
}}
namespace Scaleform {
namespace GFx {
class InputEventsQueueEntry;
class MouseState;
class ASMovieRootBase;
class Viewport : public Render::Viewport
{
public:
    float Scale;
    float AspectRatio;
};
class MovieDef : public Resource, public StateBag
{
};
class Value
{
    friend class MovieImpl;
protected:
    class ObjectInterface : public NewOverrideBase<StatMV_Other_Mem>
    {
    public:
        virtual ~ObjectInterface() ;
    };
};
class FunctionHandler : public RefCountBase<FunctionHandler, Stat_Default_Mem>
{
public:
    struct Params
    {
    };
};
class ExternalInterface : public State
{
};
class MultitouchInterface : public State
{
public:
    enum MultitouchInputMode
    {
        MTI_None        = 0,
        MTI_TouchPoint  = 0x1,
        MTI_Gesture     = 0x2,
        MTI_Mixed       = (MTI_TouchPoint | MTI_Gesture)
    };
};
typedef Render::DisplayHandle<Render::TreeRoot> MovieDisplayHandle;
class Movie : public RefCountBase<Movie, StatMV_Other_Mem>, public StateBag
{
public:
    Ptr<ASMovieRootBase> pASMovieRoot;
    ~Movie();
    enum AlignType
    {
        Align_Center,
        Align_TopCenter,
        Align_BottomCenter,
        Align_CenterLeft,
        Align_CenterRight,
        Align_TopLeft,
        Align_TopRight,
        Align_BottomLeft,
        Align_BottomRight
    };
};
class ExternalLibPtr
{
};
}}
namespace Scaleform {
namespace GFx {
class LoadQueueEntry;
class DisplayObject;
class DisplayObjContainer;
struct ProcessFocusKeyInfo;
class MovieDefRootNode;
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, StatMV_Other_Mem>
{
public:
    virtual void SetMovie(MovieImpl* pmovie);
    virtual void        AdvanceFrame(bool nextFrame) =0;
    virtual void        ChangeMouseCursorType(unsigned mouseIdx, unsigned newCursorType) =0;
    virtual bool        CheckAvm() =0;
    virtual void        ClearDisplayList() =0;
    virtual MovieDefRootNode* CreateMovieDefRootNode(MemoryHeap* pheap, MovieDefImpl *pdefImpl, bool importFlag = false) =0;
    virtual void        DoActions() =0;
    virtual InteractiveObject* FindTarget(const ASString& path) const =0;
    virtual void        ForceCollect(unsigned gcFlags) =0;
    virtual void        ForceEmergencyCollect() =0;
    virtual void        SuspendGC(bool suspend) = 0;
    virtual void        ScheduleGC(unsigned gcFlags) = 0;
    virtual void        GenerateMouseEvents(unsigned mouseIndex) =0;
    virtual void        GenerateTouchEvents(unsigned ) ;
    virtual void        GenerateGestureEvents(InteractiveObject* ,
                                              unsigned ,
                                              const PointF& ,
                                              const PointF& ,
                                              const PointF& ,
                                              float ,
                                              unsigned ) ;
    virtual DisplayObjContainer* GetRootMovie(DisplayObject* dobj = 0) const =0;
    virtual bool        Init(MovieDefImpl* pmovieDef) =0;
    virtual void        NotifyMouseEvent(const InputEventsQueueEntry* qe,
                                         const MouseState& ms, int mi) =0;
    virtual void        NotifyOnResize() =0;
    virtual void        NotifyQueueSetFocus(InteractiveObject* ch, unsigned controllerIdx, FocusMovedType fmt) =0;
    virtual void        NotifyTransferFocus(InteractiveObject* curFocused,
                                            InteractiveObject* pNewFocus,
                                            unsigned controllerIdx) =0;
    virtual bool        NotifyOnFocusChange(InteractiveObject* curFocused,
                                            InteractiveObject* toBeFocused,
                                            unsigned controllerIdx,
                                            FocusMovedType fmt,
                                            ProcessFocusKeyInfo* pfocusKeyInfo = 0) =0;
    virtual void        NotifyGamePadAnalogEvent(const EventId* id) ;
	virtual void        NotifyStatusEvent(const EventId* id) ;
	virtual void        NotifyAccelerometerEvent(const EventId* id, int evtIdAvv) ;
	virtual void        NotifyGeolocationEvent(const EventId* id, int evtIdAvv) ;
    virtual void        OnMovieFocus(bool set) =0;
    virtual void        OnNextFrame() =0;
    virtual void        OnDeviceOrientationChanged(const OrientationEvent&) ;
    virtual void        OnAppLifecycleEvent(const AppLifecycleEvent&) ;
	virtual void		OnAccelerometerEvent(const AccelerometerEvent&) ;
	virtual void		OnGeolocationEvent(const GeolocationEvent&) ;
    virtual void        PrintObjectsReport(UInt32 flags = 0,
                                           Log* log = 0,
                                           const char* swfName = 0) ;
    virtual void        GetObjectsTree(Array<Ptr<AmpMovieObjectDesc> >* rootObjects, MemoryHeap* heap) ;
    virtual AmpMovieObjectDesc* GetDisplayObjectsTree(MemoryHeap* heap) const ;
    virtual void        ProcessLoadQueueEntry(GFx::LoadQueueEntry *pentry, LoadStates* pls) =0;
    virtual void        ProcessLoadVarsMT
        (GFx::LoadQueueEntry *pentry, LoadStates* pls,
        const String& data, UPInt fileLen, bool succeeded) =0;
    virtual void        ProcessLoadBinaryMT
        (GFx::LoadQueueEntry *pentry, LoadStates* pls,
        const ArrayPOD<UByte>& data, UPInt fileLen, bool succeeded) ;
    virtual void        RegisterAuxASClasses() =0;
    virtual void        ResolveStickyVariables(InteractiveObject *pcharacter) =0;
    virtual void        SetExternalInterfaceRetVal(const GFx::Value&) =0;
    virtual void        SetMemoryParams(unsigned frameBetweenCollections, unsigned maxRootCount) =0;
    virtual void        Shutdown() =0;
};
}}
namespace Scaleform {
namespace GFx {
class AvmDisplayObjBase
{
};
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
                          public LogBase<DisplayObjectBase>
{
};
class CharacterHandle : public NewOverrideBase<StatMV_MovieClip_Mem>
{
public:
    inline void              Release(unsigned flags=0);
};
class DisplayObject : public DisplayObjectBase
{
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
namespace Scaleform {
namespace GFx {
class FontResource : public Resource
{
};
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
};
class AvmInteractiveObjBase : public AvmDisplayObjBase
{
};
}}
namespace Scaleform { namespace GFx {
class DisplayObjContainer : public InteractiveObject
{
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
class DrawingContext : public RefCountBaseNTS<DrawingContext, StatMV_MovieClip_Mem>, public ListNode<DrawingContext>
{
};
}}
namespace Scaleform { namespace GFx {
class FontManagerStates : public RefCountBaseNTS<FontManagerStates, StatMV_Other_Mem>, public StateBag
{
};
}}
namespace Scaleform { namespace GFx {
class LoadQueueEntry : public NewOverrideBase<StatMV_Other_Mem>
{
    friend class MovieImpl;
    LoadQueueEntry*          pNext;
public:
    virtual ~LoadQueueEntry() ;
};
class LoadQueueEntryMT : public NewOverrideBase<StatMV_Other_Mem>
{
protected:
    friend class MovieImpl;
    LoadQueueEntryMT*      pNext;
public:
    virtual ~LoadQueueEntryMT();
    void Cancel();
    virtual bool LoadFinished() = 0;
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
    unsigned    mPresetCursorType;
    unsigned    CursorType;
    int         WheelDelta;
};
}}
namespace Scaleform { namespace Render {
class ScreenToWorld
{
private:
    float Sx, Sy;
    float LastX, LastY;
    Matrix4F MatProj;
    Matrix3F MatView;
    Matrix3F MatWorld;
    Matrix4F MatInvProj;
};
}}
namespace Scaleform {
namespace GFx {
class IMECandidateListStyle;
class ASIntervalTimerIntf : public RefCountBase<ASIntervalTimerIntf, StatMV_ActionScript_Mem>
{
public:
    virtual void            Start(MovieImpl* proot) =0;
    virtual bool            Invoke(MovieImpl* proot, float frameTime) =0;
    virtual bool            IsActive() const =0;
    virtual void            Clear() =0;
};
struct FocusGroupDescr
{
    Ptr<Render::TreeShape>              FocusRectNode;
    ArrayDH<Ptr<InteractiveObject>, StatMV_Other_Mem> TabableArray;
    // ArrayDataDH stores the allocation heap after its array storage.
    // The weak reference begins at +0x28, after that heap pointer.
    void* TabableArrayHeap;
    mutable WeakPtr<InteractiveObject>  LastFocused;
    Ptr<CharacterHandle>                ModalClip;
    UInt32                              LastFocusKeyCode;
    RectF                               LastFocusedRect;
    bool                                FocusRectShown;
};
static_assert(offsetof(FocusGroupDescr, LastFocused) == 0x28, "weak reference offset");
static_assert(sizeof(FocusGroupDescr) == 0x60, "focus group stride");
class MovieImpl : public Movie
{
public:
    typedef Matrix2F Matrix;
    struct LevelInfo
    {
        int                     Level;
        Ptr<InteractiveObject>  pSprite;
    };
    struct ReturnValueHolder : public NewOverrideBase<StatMV_ActionScript_Mem>
    {
        char*     CharBuffer;
        unsigned  CharBufferSize;
        ArrayCC<ASString, StatMV_ActionScript_Mem>   StringArray;
        ~ReturnValueHolder() { if (CharBuffer) Scaleform::Memory::Free((CharBuffer)); }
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
    struct IndirectTransPair
    {
        Ptr<TreeNode>            TransformParent;
        Ptr<DisplayObjectBase>   Obj;
        Ptr<DisplayObjContainer> OriginalParent;
    };
    enum MultitouchInputMode
    {
        MTI_None        = MultitouchInterface::MTI_None,
        MTI_TouchPoint  = MultitouchInterface::MTI_TouchPoint,
        MTI_Gesture     = MultitouchInterface::MTI_Gesture,
        MTI_Mixed       = MultitouchInterface::MTI_Mixed
    };
    ~MovieImpl();
    void ClearDisplayList() { pASMovieRoot->ClearDisplayList(); }
    LoadQueueEntry*     pLoadQueueHead;
    UInt32              LastLoadQueueEntryCnt;
    void                InvalidateOptAdvanceList() { G_SetFlag<Flag_OptimizedAdvanceListInvalid>(Flags, true); }
    void                CheckPlaylistConsistency(bool = false) {}
    void                ProcessUnloadQueue();
    void                ShutdownTimers();
    void                ClearStickyVariables();
    Ptr<AmpStats> AdvanceStats;
private:
    void                ClearDrawingContextList();
public:
    void                ClearIndirectTransformPairs();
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
    AlignType                   ViewAlignment;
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
    IMECandidateListStyle*                  pIMECandidateListStyle;
    LoadQueueEntryMT*                       pLoadQueueMTHead;
    struct FontDesc
    {
        Ptr<MovieDef>       pMovieDef;
        Ptr<FontResource>   pFont;
    };
    ArrayLH<FontDesc>                       RegisteredFonts;
private:
    List<DrawingContext>                    DrawingContextList;
    struct MDKillListEntry
    {
        UInt64              KillFrameId;
        Ptr<MovieDefImpl>   pMovieDef;
    };
    Array<MDKillListEntry, StatMV_Other_Mem> MovieDefKillList;
    Ptr<ASMovieRootBase>                    pSavedASMovieRoot;
    Render::Context                         RenderContext;
    char                                    PreviouslyCaptured;
    Ptr<Render::DrawableImageContext>       DIContext;
    Render::ThreadCommandQueue*             pRTCommandQueue;
    Ptr<MultitouchInterface>                MultitouchHAL;
    MultitouchInputMode                     MultitouchMode;
    Ptr<InteractiveObject>                  GestureTopMostChar;
    OrientationEvent::OrientationType       DeviceOrientation;
    ArrayLH<IndirectTransPair>              IndirectTransformPairs;
};
}}
namespace Scaleform { namespace GFx {
class IMECandidateListStyle : public NewOverrideBase<StatMV_Other_Mem>
{
};
class IMEManagerBase : public State
{
public:
	virtual UInt32 Init(Log* plog, FileOpenerBase* fileOpener = 0, const char* xmlFileName = 0, bool bcheckIMEExists = true);
	virtual void IMECommand(Movie* pmovie, const char* pcommand, const char* pparam);
	virtual void ProcessIMEMessage(const FunctionHandler::Params& params);
	virtual unsigned HandleIMEEvent(Movie* pmovie, const IMEEvent& imeEvent);
	virtual void    ClearCandidateListPath();
	virtual bool SetConversionMode(const UInt32 convMode);
	virtual const char* GetConversionMode() ;
	virtual bool SetEnabled(bool enable) ;
	virtual bool GetEnabled() ;
	virtual const String GetInputLanguage() ;
	virtual void BroadcastIMEConversion(const wchar_t* pString);
	virtual void BroadcastSwitchLanguage(const char* pString);
	virtual void BroadcastSetSupportedLanguages(const char* pString);
	virtual void BroadcastSetSupportedIMEs(const char* pString);
	virtual void BroadcastSetCurrentInputLanguage(const char* pString);
	virtual void BroadcastSetIMEName(const char* pString);
	virtual void BroadcastSetConversionStatus(const char* pString);
	virtual void BroadcastRemoveStatusWindow();
	virtual void BroadcastDisplayStatusWindow();
	virtual void SendLangBarMessage(GFx::DisplayObject* mc, const ASString& command, const ASString& message);
	virtual bool SetCompositionString(const char* pCompString) ;
	virtual const wchar_t* GetCompositionString();
	virtual void OnShutdown() ;
	virtual void OnFinalize() ;
	virtual void OnCandidateListStyleChanged(const IMECandidateListStyle& style) ;
	virtual void OnCandidateListLoaded(const char* pcandidateListPath) ;
	virtual void OnCandidateListStyleRequest(IMECandidateListStyle* pstyle) const;
	virtual void OnEnableIME(bool enable) ;
	virtual void SetActiveMovie(Movie* pmovie);
	virtual bool IsMovieActive(Movie* pmovie) const;
	virtual Movie* GetActiveMovie() const ;
	virtual void ClearActiveMovie();
};
inline Ptr<IMEManagerBase>  StateBag::GetIMEManager() const
{
    return *(IMEManagerBase*) GetStateAddRef(State::State_IMEManager);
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
namespace Scaleform {
class FmtResource
{
};
}
namespace Scaleform { namespace GFx {
Movie::~Movie()
{
}
MovieImpl::~MovieImpl()
{
    if (FocusRectContainerNode)
    {
        FocusRectContainerNode->Remove(0, FocusRectContainerNode->GetSize());
        for (unsigned i = 0; i < FocusGroupsCnt; ++i)
        {
            FocusGroups[i].FocusRectNode = 0;
        }
        FocusRectContainerNode = 0;
    }
    ClearDrawingContextList();
    ProcessUnloadQueue();
    pRenderRoot = 0;
    Ptr<IMEManagerBase> pIMEManager = GetIMEManager();
    if (pIMEManager)
    {
        if (pIMEManager->IsMovieActive(this))
            pIMEManager->ClearActiveMovie();
    }
    delete pIMECandidateListStyle;
    pFontManagerStates = 0;
    ShutdownTimers();
    InvalidateOptAdvanceList();
    CheckPlaylistConsistency();
    ClearDisplayList();
    ClearIndirectTransformPairs();
    ClearStickyVariables();
    delete pRetValHolder;
    LoadQueueEntryMT* plq = pLoadQueueMTHead;
    unsigned plqCount = 0;
    while (plq)
    {
        plqCount++;
        plq->Cancel();
        plq = plq->pNext;
    }
    unsigned plqDoneCount = 0;
    while (plqCount > plqDoneCount)
    {
        plqDoneCount = 0;
        plq = pLoadQueueMTHead;
        while (plq)
        {
            if (plq->LoadFinished())
                plqDoneCount++;
            plq = plq->pNext;
        }
    }
    while(pLoadQueueHead)
    {
        LoadQueueEntry *pentry = pLoadQueueHead;
        pLoadQueueHead = pentry->pNext;
        delete pentry;
    }
    while(pLoadQueueMTHead)
    {
        LoadQueueEntryMT *pentry = pLoadQueueMTHead;
        pLoadQueueMTHead = pentry->pNext;
        delete pentry;
    }
    TopmostLevelCharacters.Clear();
    delete pObjectInterface;
    pASMovieRoot->Shutdown();
    pASMovieRoot = 0;
    pTopMostRoot = 0;
    RenderContext.Shutdown(true);
     hDisplayRoot.Clear();
}
void    MovieImpl::ShutdownTimers()
{
    for (UPInt i = 0, n = IntervalTimers.GetSize(); i < n; ++i)
    {
        IntervalTimers[i]->Clear();
    }
    IntervalTimers.Clear();
}
void MovieImpl::ClearDrawingContextList()
{
    DrawingContext* curDC = DrawingContextList.GetFirst();
    DrawingContext* pnext;
    for (; !DrawingContextList.IsNull(curDC); curDC = pnext)
    {
        pnext = curDC->pNext;
        curDC->pPrev = curDC->pNext = 0;
    }
    DrawingContextList.Clear();
}
}}
}   // namespace ns_Scaleform_GFx_MovieImpl_dtor

// @f4 0x1420fbca0  Scaleform/gfx/GFx_PlayerImpl.cpp:5482
namespace ns_Scaleform_GFx_MovieImpl_AddMovieDefToKillList {
namespace Scaleform {
struct ArrayDefaultPolicy { size_t Capacity; };
template<class T, int Stat> struct AllocatorGH {};

template<class T, class Allocator, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    Policy PolicyData;
    void ResizeNoConstruct(const void* heapAddress, size_t count);

    void PushBack(const T& value)
    {
        ResizeNoConstruct(this, Size + 1);
        new (Data + (Size - 1)) T(value);
    }
};

namespace GFx {
class Resource {
public:
    void AddRef();
    void Release();
};
class MovieDefImpl : public Resource {};

template<class T> class ResourcePtr {
    T* pObject;
public:
    ResourcePtr(T* object)
    {
        if (object)
            object->AddRef();
        pObject = object;
    }
    ResourcePtr(const ResourcePtr& other)
    {
        T* object = other.pObject;
        if (object)
            object->AddRef();
        pObject = object;
    }
    ~ResourcePtr()
    {
        if (pObject)
            pObject->Release();
    }
    T* GetPtr() const { return pObject; }
};

class MovieImpl {
public:
    void AddMovieDefToKillList(MovieDefImpl* movieDef);

private:
    struct MDKillListEntry {
        uint64_t CaptureFrameId;
        ResourcePtr<MovieDefImpl> pMovieDef;

        MDKillListEntry(uint64_t frameId, MovieDefImpl* movieDef)
            : CaptureFrameId(frameId), pMovieDef(movieDef) {}
    };
    typedef ArrayDataBase<MDKillListEntry, AllocatorGH<MDKillListEntry, 0x147>, ArrayDefaultPolicy> KillListData;

    unsigned char movieState[0x2fc0];
    KillListData MovieDefKillList;
    unsigned char captureState[0xf0];
    uint64_t CaptureFrameId;
};

// src: PC_PDB_2019 0x1420fbca0
void MovieImpl::AddMovieDefToKillList(MovieDefImpl* md)
{
    if (!md)
        return;

    for (size_t index = 0; index < MovieDefKillList.Size; ++index) {
        if (MovieDefKillList.Data[index].pMovieDef.GetPtr() == md) {
            MovieDefKillList.Data[index].CaptureFrameId = CaptureFrameId;
            return;
        }
    }

    MovieDefKillList.PushBack(MDKillListEntry(CaptureFrameId, md));
}
}
}
}   // namespace ns_Scaleform_GFx_MovieImpl_AddMovieDefToKillList

// @f4 0x1420fd480  Scaleform/gfx/GFx_PlayerImpl.cpp:2451
namespace ns_Scaleform_GFx_MovieImpl_AdvanceFrame {
// src: PC_PDB_2019 0x1420fd480 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member, method, enumerator and parameter names, layouts, virtual slots, template
// arguments)
namespace Scaleform
{
    namespace SIMD
    {
        namespace SSE
        {
            // src: PDB 1.10.155 (Prefetch, PrefetchObj)
            class InstructionSet
            {
            public:
                // into the second-level cache only
                static void Prefetch(const void* p, int offset) { _mm_prefetch((const char*)p + offset, _MM_HINT_T1); }

                // every 32-byte line of the object, for objects up to 256 bytes
                template <class Fetched>
                static void PrefetchObj(const Fetched* obj)
                {
                    static const int lineSize = 32;
                    switch ((sizeof(Fetched) - 1) / lineSize)
                    {
                    default:
                    case 7:
                        Prefetch(obj, 7 * lineSize);
                    case 6:
                        Prefetch(obj, 6 * lineSize);
                    case 5:
                        Prefetch(obj, 5 * lineSize);
                    case 4:
                        Prefetch(obj, 4 * lineSize);
                    case 3:
                        Prefetch(obj, 3 * lineSize);
                    case 2:
                        Prefetch(obj, 2 * lineSize);
                    case 1:
                        Prefetch(obj, 1 * lineSize);
                    case 0:
                        Prefetch(obj, 0 * lineSize);
                    }
                }
            };
        }

        typedef SSE::InstructionSet IS;
    }

    // src: PDB 1.10.155 (member, constructor)
    struct AllocInfo
    {
        AllocInfo(unsigned int statId, const char*, unsigned int) : StatId(statId) {}

        unsigned int StatId;
    };

    // src: PDB 1.10.155 (slots 10, 11 and 12: Alloc, Realloc and Free with their parameters); the slots this function
    // does not call are named by their vtable offsets
    class MemoryHeap
    {
    public:
        virtual void unknownVirtual000();
        virtual void unknownVirtual008();
        virtual void unknownVirtual010();
        virtual void unknownVirtual018();
        virtual void unknownVirtual020();
        virtual void unknownVirtual028();
        virtual void unknownVirtual030();
        virtual void unknownVirtual038();
        virtual void unknownVirtual040();
        virtual void unknownVirtual048();
        virtual void* Alloc(unsigned __int64 size, const AllocInfo* info = 0) = 0;
        virtual void* Realloc(void* old, unsigned __int64 newSize) = 0;
        virtual void Free(void* memory) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Alloc, Realloc, Free)
    class Memory
    {
    public:
        static void* Alloc(unsigned __int64 size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
        static void* Realloc(void* old, unsigned __int64 newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(old, newSize); }
        static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }
    };

    // src: PDB 1.10.155 (member, AddRef, Release)
    class RefCountNTSImpl
    {
    public:
        virtual ~RefCountNTSImpl();

        void AddRef() const { ++RefCount; }
        void Release() const;

    private:
        mutable int RefCount;
    };

    // src: PDB 1.10.155 (member, constructors, destructor, the conversion to a pointer)
    template <class Pointee>
    class Ptr
    {
    public:
        Ptr(Pointee* pobj)
        {
            if (pobj)
                pobj->AddRef();
            pObject = pobj;
        }
        Ptr(const Ptr& src)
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

        operator Pointee*() const { return pObject; }

    private:
        Pointee* pObject;
    };

    // src: PDB 1.10.155 (StatId, Alloc, Realloc, Free): the global heap's allocator lets an empty block through
    template <int Id>
    class AllocatorBaseGH
    {
    public:
        enum
        {
            StatId = Id
        };

        static void* Alloc(const void*, unsigned __int64 size, const char*, unsigned int)
        {
            return Memory::Alloc(size, AllocInfo(StatId, 0, 0));
        }
        static void* Realloc(void* old, unsigned __int64 newSize, const char*, unsigned int)
        {
            return Memory::Realloc(old, newSize);
        }
        static void Free(void* memory)
        {
            if (memory)
                Memory::Free(memory);
        }
    };

    // src: PDB 1.10.155 (Construct, Destruct, DestructArray, IsMovable)
    template <class Element>
    class ConstructorMov
    {
    public:
        static void Construct(void* p, const Element& source) { ::new (p) Element(source); }
        static void Destruct(Element* p) { p->~Element(); }
        static bool IsMovable() { return true; }

        static void DestructArray(Element* p, unsigned __int64 count)
        {
            p += count - 1;
            for (unsigned __int64 n = 0; n < count; ++n, --p)
                p->~Element();
        }
    };

    // src: PDB 1.10.155 (bases)
    template <class Element, int Id>
    struct AllocatorGH : AllocatorBaseGH<Id>, ConstructorMov<Element>
    {
    };

    // src: PDB 1.10.155 (member, constructor, the capacity rules)
    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        unsigned __int64 GetMinCapacity() const { return 0; }
        unsigned __int64 GetGranularity() const { return 4; }
        bool NeverShrinking() const { return 0; }

        unsigned __int64 GetCapacity() const { return Capacity; }
        void SetCapacity(unsigned __int64 capacity) { Capacity = capacity; }

    private:
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (members, constructor, destructor, ResizeNoConstruct and its parameters)
    template <class Element, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        ArrayDataBase() : Data(0), Size(0) {}
        ~ArrayDataBase()
        {
            Allocation::DestructArray(Data, Size);
            Allocation::Free(Data);
        }

        unsigned __int64 GetCapacity() const { return Policy.GetCapacity(); }

        void Reserve(const void* pheapAddr, unsigned __int64 newCapacity)
        {
            if (Policy.NeverShrinking() && newCapacity < GetCapacity())
                return;

            if (newCapacity < Policy.GetMinCapacity())
                newCapacity = Policy.GetMinCapacity();

            if (newCapacity == 0)
            {
                if (Data)
                {
                    Allocation::Free(Data);
                    Data = 0;
                }
                Policy.SetCapacity(0);
            }
            else
            {
                unsigned __int64 granularity = Policy.GetGranularity();
                newCapacity = (newCapacity + granularity - 1) / granularity * granularity;
                if (Data)
                {
                    if (Allocation::IsMovable())
                    {
                        Data = (Element*)Allocation::Realloc(Data, sizeof(Element) * newCapacity, __FILE__, __LINE__);
                    }
                    else
                    {
                        Element* moved = (Element*)Allocation::Alloc(pheapAddr, sizeof(Element) * newCapacity, __FILE__,
                                                                    __LINE__);
                        unsigned __int64 n, kept;
                        kept = (Size < newCapacity) ? Size : newCapacity;
                        for (n = 0; n < kept; ++n)
                        {
                            Allocation::Construct(&moved[n], Data[n]);
                            Allocation::Destruct(&Data[n]);
                        }
                        for (n = kept; n < Size; ++n)
                        {
                            Allocation::Destruct(&Data[n]);
                        }
                        Allocation::Free(Data);
                        Data = moved;
                    }
                }
                else
                {
                    Data = (Element*)Allocation::Alloc(pheapAddr, sizeof(Element) * newCapacity, __FILE__, __LINE__);
                }
                Policy.SetCapacity(newCapacity);
            }
        }

        void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize)
        {
            unsigned __int64 previousSize = Size;

            if (newSize < previousSize)
            {
                Allocation::DestructArray(Data + newSize, previousSize - newSize);
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            // the size changes only once the storage is in place
            Size = newSize;
        }

        Element* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, PushBack)
    template <class Element, class Allocation, class Sizing>
    struct ArrayData : ArrayDataBase<Element, Allocation, Sizing>
    {
        void PushBack(const Element& val)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            Allocation::Construct(this->Data + this->Size - 1, val);
        }
    };

    // src: PDB 1.10.155 (member, GetSize, operator[], PushBack)
    template <class Storage>
    class ArrayBase;

    template <class Element, class Allocation, class Sizing>
    class ArrayBase<ArrayData<Element, Allocation, Sizing> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        Element& operator[](unsigned __int64 index) { return Data.Data[index]; }
        void PushBack(const Element& val) { Data.PushBack(val); }

    private:
        ArrayData<Element, Allocation, Sizing> Data;
    };

    // src: PDB 1.10.155 (base)
    template <class Element, int Id, class Sizing>
    class Array : public ArrayBase<ArrayData<Element, AllocatorGH<Element, Id>, Sizing> >
    {
    };

    namespace GFx
    {
        class MovieImpl;

        // src: PDB 1.10.155 (G_SetFlag, G_IsFlagSet)
        template <unsigned long Mask>
        inline void G_SetFlag(unsigned long& flags, bool state)
        {
            (state) ? (flags |= Mask) : (flags &= (~Mask));
        }

        template <unsigned long Mask>
        inline bool G_IsFlagSet(unsigned long flags)
        {
            return (flags & Mask) != 0;
        }

        // src: PDB 1.10.155 (base, member, the flag mask, virtual slot 71, CanAdvanceChar); the slots this function does
        // not call are named by their vtable offsets
        class DisplayObjectBase : public RefCountNTSImpl
        {
        public:
            enum FlagMasks
            {
                Mask_MarkedForRemove = 0x40
            };

            virtual void unknownVirtual008();
            virtual void unknownVirtual010();
            virtual void unknownVirtual018();
            virtual void unknownVirtual020();
            virtual void unknownVirtual028();
            virtual void unknownVirtual030();
            virtual void unknownVirtual038();
            virtual void unknownVirtual040();
            virtual void unknownVirtual048();
            virtual void unknownVirtual050();
            virtual void unknownVirtual058();
            virtual void unknownVirtual060();
            virtual void unknownVirtual068();
            virtual void unknownVirtual070();
            virtual void unknownVirtual078();
            virtual void unknownVirtual080();
            virtual void unknownVirtual088();
            virtual void unknownVirtual090();
            virtual void unknownVirtual098();
            virtual void unknownVirtual0a0();
            virtual void unknownVirtual0a8();
            virtual void unknownVirtual0b0();
            virtual void unknownVirtual0b8();
            virtual void unknownVirtual0c0();
            virtual void unknownVirtual0c8();
            virtual void unknownVirtual0d0();
            virtual void unknownVirtual0d8();
            virtual void unknownVirtual0e0();
            virtual void unknownVirtual0e8();
            virtual void unknownVirtual0f0();
            virtual void unknownVirtual0f8();
            virtual void unknownVirtual100();
            virtual void unknownVirtual108();
            virtual void unknownVirtual110();
            virtual void unknownVirtual118();
            virtual void unknownVirtual120();
            virtual void unknownVirtual128();
            virtual void unknownVirtual130();
            virtual void unknownVirtual138();
            virtual void unknownVirtual140();
            virtual void unknownVirtual148();
            virtual void unknownVirtual150();
            virtual void unknownVirtual158();
            virtual void unknownVirtual160();
            virtual void unknownVirtual168();
            virtual void unknownVirtual170();
            virtual void unknownVirtual178();
            virtual void unknownVirtual180();
            virtual void unknownVirtual188();
            virtual void unknownVirtual190();
            virtual void unknownVirtual198();
            virtual void unknownVirtual1a0();
            virtual void unknownVirtual1a8();
            virtual void unknownVirtual1b0();
            virtual void unknownVirtual1b8();
            virtual void unknownVirtual1c0();
            virtual void unknownVirtual1c8();
            virtual void unknownVirtual1d0();
            virtual void unknownVirtual1d8();
            virtual void unknownVirtual1e0();
            virtual void unknownVirtual1e8();
            virtual void unknownVirtual1f0();
            virtual void unknownVirtual1f8();
            virtual void unknownVirtual200();
            virtual void unknownVirtual208();
            virtual void unknownVirtual210();
            virtual void unknownVirtual218();
            virtual void unknownVirtual220();
            virtual void unknownVirtual228();
            virtual void unknownVirtual230();
            virtual void AdvanceFrame(bool nextFrame, float framePos);

            // only an object not marked for removal advances
            bool CanAdvanceChar() const { return !(Flags & Mask_MarkedForRemove); }

        private:
            uint8_t unknown010[0x5a];
            unsigned short Flags;
            uint8_t unknown06c[0x4];
        };

        // src: PDB 1.10.155 (base, member, the flag mask, IsExecutionAborted)
        class DisplayObject : public DisplayObjectBase
        {
        public:
            enum FlagMasks
            {
                Mask_ExecutionAborted = 0x20
            };

            bool IsExecutionAborted() const { return (Flags & Mask_ExecutionAborted) != 0; }

        private:
            uint8_t unknown070[0x18];
            unsigned short Flags;
        };

        // src: PDB 1.10.155 (base, members, the flag masks, virtual slot 103, the playlist and flag helpers); the slots
        // this function does not call are named by their vtable offsets
        class InteractiveObject : public DisplayObject
        {
        public:
            enum FlagMasks
            {
                Mask_ReqPartialAdvance = 0x100000,
                Mask_OptAdvList = 0x200000,
                Mask_MarkedToRemoveFromOptAdvList = 0x400000,
                Mask_OptAdvListMarker = 0x800000
            };

            virtual void unknownVirtual240();
            virtual void unknownVirtual248();
            virtual void unknownVirtual250();
            virtual void unknownVirtual258();
            virtual void unknownVirtual260();
            virtual void unknownVirtual268();
            virtual void unknownVirtual270();
            virtual void unknownVirtual278();
            virtual void unknownVirtual280();
            virtual void unknownVirtual288();
            virtual void unknownVirtual290();
            virtual void unknownVirtual298();
            virtual void unknownVirtual2a0();
            virtual void unknownVirtual2a8();
            virtual void unknownVirtual2b0();
            virtual void unknownVirtual2b8();
            virtual void unknownVirtual2c0();
            virtual void unknownVirtual2c8();
            virtual void unknownVirtual2d0();
            virtual void unknownVirtual2d8();
            virtual void unknownVirtual2e0();
            virtual void unknownVirtual2e8();
            virtual void unknownVirtual2f0();
            virtual void unknownVirtual2f8();
            virtual void unknownVirtual300();
            virtual void unknownVirtual308();
            virtual void unknownVirtual310();
            virtual void unknownVirtual318();
            virtual void unknownVirtual320();
            virtual void unknownVirtual328();
            virtual void unknownVirtual330();
            virtual int CheckAdvanceStatus(bool checkChildren);

            void SetOptAdvListFlag(bool v = true) { (v) ? Flags |= Mask_OptAdvList : Flags &= (~Mask_OptAdvList); }
            void ClearOptAdvListFlag() { SetOptAdvListFlag(false); }
            bool IsReqPartialAdvanceFlagSet() const { return (Flags & Mask_ReqPartialAdvance) != 0; }
            bool IsMarkedToRemoveFromOptimizedPlayList() const { return (Flags & Mask_MarkedToRemoveFromOptAdvList) != 0; }
            void SetOptAdvListMarker(bool v)
            {
                (v) ? Flags |= Mask_OptAdvListMarker : Flags &= (~Mask_OptAdvListMarker);
            }
            bool IsValidOptAdvListMember(MovieImpl* proot) const;
            void AddToOptimizedPlayList();
            void RemoveFromOptimizedPlayList();

            InteractiveObject* pPlayNext;
            uint8_t unknown098[0x8];
            InteractiveObject* pPlayNextOpt;
            InteractiveObject* pPlayPrevOpt;
            uint8_t unknown0b0[0x8];
            unsigned long Flags;
            uint8_t unknown0bc[0x1c];
        };

        // src: PDB 1.10.155 (virtual slot 28); the slots this function does not call are named by their vtable offsets
        class ASMovieRootBase
        {
        public:
            virtual void unknownVirtual000();
            virtual void unknownVirtual008();
            virtual void unknownVirtual010();
            virtual void unknownVirtual018();
            virtual void unknownVirtual020();
            virtual void unknownVirtual028();
            virtual void unknownVirtual030();
            virtual void unknownVirtual038();
            virtual void unknownVirtual040();
            virtual void unknownVirtual048();
            virtual void unknownVirtual050();
            virtual void unknownVirtual058();
            virtual void unknownVirtual060();
            virtual void unknownVirtual068();
            virtual void unknownVirtual070();
            virtual void unknownVirtual078();
            virtual void unknownVirtual080();
            virtual void unknownVirtual088();
            virtual void unknownVirtual090();
            virtual void unknownVirtual098();
            virtual void unknownVirtual0a0();
            virtual void unknownVirtual0a8();
            virtual void unknownVirtual0b0();
            virtual void unknownVirtual0b8();
            virtual void unknownVirtual0c0();
            virtual void unknownVirtual0c8();
            virtual void unknownVirtual0d0();
            virtual void unknownVirtual0d8();
            virtual void OnNextFrame() = 0;
        };

        // src: PDB 1.10.155 (members, the flag enumerators, IsOptAdvanceListInvalid, SetRegisteredFontsChanged,
        // AdvanceFrame and its parameters)
        class MovieImpl
        {
        public:
            enum FlagsType
            {
                Flag_OptimizedAdvanceListInvalid = 0x80000
            };

            enum Flags2Type
            {
                Flag2_RegisteredFontsChanged = 2,
                Flag2_OptAdvListMarker = 8
            };

            bool IsOptAdvanceListInvalid() const { return G_IsFlagSet<Flag_OptimizedAdvanceListInvalid>(Flags); }
            void SetRegisteredFontsChanged(bool changed) { G_SetFlag<Flag2_RegisteredFontsChanged>(Flags2, changed); }

            void AdvanceFrame(bool nextFrame, float framePos);

        private:
            uint8_t unknown000[0x18];
            ASMovieRootBase* pASMovieRoot;
            uint8_t unknown020[0x2f48];
            InteractiveObject* pPlayListHead;
            InteractiveObject* pPlayListOptHead;
            uint8_t unknown2f78[0x8];
            unsigned long Flags;
            unsigned long Flags2;
        };

        // Advances every object on the movie's playlist by a frame (or part of one when nextFrame is false). When the
        // optimized playlist is out of date it is rebuilt on the way from the full playlist; otherwise only the
        // objects on the optimized playlist advance. The objects are held in an array first, as advancing one may
        // change the lists.
        void MovieImpl::AdvanceFrame(bool nextFrame, float framePos)
        {
            if (nextFrame)
                pASMovieRoot->OnNextFrame();

            if (IsOptAdvanceListInvalid())
            {
                SIMD::IS::PrefetchObj(pPlayListHead);
                pPlayListOptHead = 0;
                G_SetFlag<Flag_OptimizedAdvanceListInvalid>(Flags, false);

                // flip the marker: the objects that join the optimized playlist from now on carry the new one
                bool newMarker = !G_IsFlagSet<Flag2_OptAdvListMarker>(Flags2);
                G_SetFlag<Flag2_OptAdvListMarker>(Flags2, newMarker);

                Array<Ptr<InteractiveObject>, 2, ArrayDefaultPolicy> playList;
                for (InteractiveObject* object = pPlayListHead; object != 0; object = object->pPlayNext)
                {
                    playList.PushBack(object);
                }
                for (unsigned __int64 index = 0; index < playList.GetSize(); ++index)
                {
                    InteractiveObject* object = playList[index];
                    InteractiveObject* next = object->pPlayNext;
                    SIMD::IS::PrefetchObj(next);

                    if (!object->IsValidOptAdvListMember(this))
                    {
                        object->ClearOptAdvListFlag();
                        object->SetOptAdvListMarker(newMarker);
                        object->pPlayNextOpt = object->pPlayPrevOpt = 0;
                    }

                    if (object->CanAdvanceChar() && !object->IsExecutionAborted())
                    {
                        if (!object->IsValidOptAdvListMember(this) && object->CheckAdvanceStatus(false) == 1)
                            object->AddToOptimizedPlayList();
                        if (nextFrame || object->IsReqPartialAdvanceFlagSet())
                        {
                            object->AdvanceFrame(nextFrame, framePos);
                        }
                    }
                }
            }
            else
            {
                SIMD::IS::PrefetchObj(pPlayListOptHead);
                Array<Ptr<InteractiveObject>, 2, ArrayDefaultPolicy> playList;
                for (InteractiveObject* object = pPlayListOptHead; object != 0; object = object->pPlayNextOpt)
                {
                    playList.PushBack(object);
                }
                for (unsigned __int64 index = 0; index < playList.GetSize(); ++index)
                {
                    InteractiveObject* object = playList[index];

                    InteractiveObject* next = object->pPlayNextOpt;
                    SIMD::IS::PrefetchObj(next);

                    if (object->IsMarkedToRemoveFromOptimizedPlayList())
                    {
                        object->RemoveFromOptimizedPlayList();
                        continue;
                    }

                    if (object->CanAdvanceChar() && (nextFrame || object->IsReqPartialAdvanceFlagSet()) &&
                        !object->IsExecutionAborted())
                    {
                        object->AdvanceFrame(nextFrame, framePos);
                    }
                }
            }
            SetRegisteredFontsChanged(false);
        }
    }
}
}   // namespace ns_Scaleform_GFx_MovieImpl_AdvanceFrame

// @f4 0x142100960  Scaleform/gfx/GFx_PlayerImpl.cpp:5051
namespace ns_Scaleform_GFx_MovieImpl_GetImageResourceByLinkageId {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142100960
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef LONG T;
    typedef T* InterlockTPtr;
    inline static T     ExchangeAdd_NoSync(T* p, T val)         { return _InterlockedExchangeAdd((InterlockTPtr)p, val); }
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
{
};
template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)>       Ops;
    typedef typename Ops::T               T;
    typedef typename Ops::T*     PT;
    union C2T_union { C c; T t; };
public:
    inline static C     ExchangeAdd_NoSync(C* p, C val)        { C2T_union u; u.c = val; u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t); return u.c; }
};
template<class T>
class AtomicValueBase
{
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
};
template<class T>
class AtomicInt : public AtomicValueBase<T>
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
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
template<class T, class B = T> class List
{
public:
    typedef T ValueType;
          ValueType* GetFirst()       { return Root.pNext; }
    bool IsNull (const ValueType* p) const { return p == (const T*)(const B*)&Root; }
private:
    ListNode<B> Root;
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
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
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static void* __stdcall AllocInHeap(MemoryHeap* heap, UPInt size)                                       { return heap->Alloc(size); }
    static void         __stdcall Free(void *p)                    { return Scaleform_Memory_pGlobalHeap->Free(p); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
public:
     void* operator new(UPInt sz, Scaleform::MemoryHeap* heap) { void *p = Scaleform::Memory::AllocInHeap((heap),(sz)); return p; }            void operator delete(void *p, Scaleform::MemoryHeap*) ;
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
class RefCountVImpl : public RefCountImplCore
{
public:
    virtual void      AddRef();
    virtual void      Release();
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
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
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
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
    inline Ptr() : pObject(0)
    { }
    inline Ptr(C &robj) : pObject(&robj)
    { }
    inline Ptr(C *pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    template<class R>
    inline Ptr(Ptr<R> &src)
    {
        if (src) src->AddRef();
        pObject = src;
    }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline const Ptr<C>& operator = (C *psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }
    inline const Ptr<C>& operator = (C &src)
    {
        if (pObject) pObject->Release();
        pObject = &src;
        return *this;
    }
    inline C* GetPtr() const               { return pObject; }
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH_POD : AllocatorBaseGH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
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
};
template<class ArrayData> class ArrayBase
{
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
        UPInt   Size;
        SInt32 RefCount;
        void    Release()
        {
            if ((AtomicOps<SInt32>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                Scaleform::Memory::Free((this));
        }
    };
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
public:
    String(const char* data);
    ~String()
    {
        GetData()->Release();
    }
};
}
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
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
typedef Matrix2x4<float> Matrix2F;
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
namespace GFx {
    class LoadProcess;
}
class AmpStats;
}
namespace Scaleform { namespace Render {
enum ImageUse
{
    ImageUse_Wrap            = 0x0001,
    ImageUse_GenMipmaps      = 0x0002,
    ImageUse_Update          = 0x0010,
    ImageUse_PartialUpdate   = 0x0020,
    ImageUse_MapSimThread    = 0x0040,
    ImageUse_MapRenderThread = 0x0080,
    ImageUse_Map_Mask        = ImageUse_MapSimThread | ImageUse_MapRenderThread,
    ImageUse_ReadOnly_Mask   = (ImageUse_Update|ImageUse_PartialUpdate|ImageUse_Map_Mask),
    ImageUse_InitOnly       = 0x0100,
    ImageUse_NoDataLoss     = ImageUse_InitOnly,
    ImageUse_RenderTarget    = 0x0400
};
class Image;
class Texture : public RefCountBase<Texture, StatRender_TextureManager_Mem>, public ListNode<Texture>
{
};
class ImageUpdateSync
{
};
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
class Image : public ImageBase
{
protected:
    AtomicPtr<Texture> pTexture;
    ImageUpdateSync*   pUpdateSync;
    Matrix2F*          pInverseMatrix;
};
class ImageDelegate : public Image
{
public:
    Ptr<Image>  pImage;
};
}}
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
class FileTypeConstants
{
};
class ResourceKey
{
public:
    typedef void*   KeyHandle;
    class KeyInterface
    {
    };
protected:
    KeyInterface* pKeyInterface;
    KeyHandle     hKeyData;
};
class ResourceLibBase : public RefCountBase<ResourceLibBase, Stat_Default_Mem>
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
private:
    AtomicInt<SInt32>  RefCount;
    ResourceLibBase* pLib;
public:
    void        AddRef();
    void        Release();
    virtual ~Resource();
    enum ResourceType
    {
        RT_CharacterDef_Bit = 0x0080,
        RT_None             = 0,
        RT_Image,
        RT_Font,
        RT_MovieDef,
        RT_SoundSample,
        RT_MovieDataDef     = RT_CharacterDef_Bit | 0,
        RT_ButtonDef,
        RT_TextDef,
        RT_EditTextDef,
        RT_SpriteDef,
        RT_ShapeDef,
        RT_VideoDef,
        RT_TypeCode_Mask    = 0xFF00,
        RT_TypeCode_Shift   = 8
    };
    enum ResourceUse
    {
        Use_None        = 0,
        Use_Bitmap      = 1,
        Use_Gradient    = 2,
        Use_FontTexture = 3,
        Use_SoundSample = 4,
        Use_TypeCode_Mask = 0xFF
    };
    virtual ResourceKey  GetKey()                        ;
    virtual unsigned        GetResourceTypeCode() const  ;
    inline ResourceType    GetResourceType() const
    {
        return (ResourceType)
            ((GetResourceTypeCode() & RT_TypeCode_Mask) >> RT_TypeCode_Shift);
    }
};
}}
namespace Scaleform {
namespace GFx {
struct  TagInfo;
class   ImageCreator;
class   ImageFileHandlerRegistry;
class State :  public RefCountBase<State, Stat_Default_Mem>
{
public:
    enum StateType
    {
        State_None,
        State_Translator,
        State_Log,
        State_ActionControl,
        State_UserEventHandler,
        State_FSCommandHandler,
        State_ExternalInterface,
		State_MultitouchInterface,
		State_ExtensionContextInterface,
        State_VirtualKeyboardInterface,
		State_AccelerometerInterface,
		State_GeolocationInterface,
        State_FileOpener,
        State_URLBuilder,
        State_ImageCreator,
        State_ImageFileHandlerRegistry,
        State_ParseControl,
        State_ProgressHandler,
        State_ImportVisitor,
        State_FontPackParams,
        State_FontLib,
        State_DefaultFontLibName,
        State_FontProvider,
        State_FontMap,
        State_TaskManager,
        State_Clipboard,
        State_TextKeyMap,
        State_IMEManager,
        State_XMLSupport,
        State_ZlibSupport,
        State_FontCompactorParams,
        State_ImagePackerParams,
        State_Audio,
        State_Video,
        State_TestStream,
        State_SharedObject,
        State_UrlNavigator,
        State_LocSupport,
        State_AS2Support,
        State_AS3Support
    };
};
class FileOpenerBase : public State
{
};
class FileOpener : public FileOpenerBase
{
};
class StateBag : public FileTypeConstants
{
protected:
    virtual StateBag* GetStateBagImpl() const ;
public:
    virtual ~StateBag () ;
    virtual void        SetState(State::StateType state, State* pstate);
    virtual State*      GetStateAddRef(State::StateType state) const;
    Ptr<Log>                    GetLog() const;
    inline Ptr<ImageFileHandlerRegistry> GetImageFileHandlerRegistry() const;
    inline  Ptr<FileOpenerBase> GetFileOpener() const              { return *(FileOpenerBase*)GetStateAddRef(State::State_FileOpener); }
    inline Ptr<ImageCreator>    GetImageCreator() const;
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
    template <class C, class B> class ContextData_ImplMixin;
    template <class C> class DisplayHandle;
}
    using ContextImpl::Context;
    using ContextImpl::DisplayHandle;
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
class TreeRoot : public TreeContainer
{
};
}}
namespace Scaleform {
namespace GFx {
class ASMovieRootBase;
class MovieDef : public Resource, public StateBag
{
};
class Value : public ListNode<Value>
{
    friend class MovieImpl;
protected:
    class ObjectInterface : public NewOverrideBase<StatMV_Other_Mem>
    {
    };
};
class Movie : public RefCountBase<Movie, StatMV_Other_Mem>, public StateBag
{
public:
    Ptr<ASMovieRootBase> pASMovieRoot;
};
}}
namespace Scaleform {
namespace GFx {
class LoadQueueEntry;
}}
namespace Scaleform {
namespace GFx {
class ResourceBinding;
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
                          public LogBase<DisplayObjectBase>
{
};
class DisplayObject : public DisplayObjectBase
{
};
}}
namespace Scaleform { namespace GFx {
struct ResourceBindData
{
    Ptr<Resource>       pResource;
    ResourceBinding*    pBinding;
    ResourceBindData()
    {
        pBinding = 0;
    }
};
}}
namespace Scaleform { namespace Render {
class ImageFileHandlerRegistry
{
};
}}
namespace Scaleform {
namespace GFx {
class StateBagImpl : public RefCountBase<StateBagImpl, Stat_Default_Mem>,
    public StateBag,
    public LogBase<StateBagImpl>
{
};
class LoaderImpl : public RefCountBase<LoaderImpl, Stat_Default_Mem>, public StateBag, public LogBase<LoaderImpl>
{
public:
    static bool IsProtocolImage(const String& url, bool *bilinear = 0, bool* sync = 0);
};
}}
namespace Scaleform { namespace GFx {
class ImageResource : public Resource
{
protected:
    Render::ImageBase*  pImage;
    class ImageDelegate : public Render::ImageDelegate
    {
    public:
    }                       Delegate;
    ResourceKey             Key;
    ResourceUse             UseType;
public:
    ImageResource(Render::Image* pimage, ResourceUse use = Use_Bitmap);
};
}}
namespace Scaleform { namespace GFx {
using Render::Image;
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
    CreateType      Type;
    MemoryHeap*     pHeap;
    unsigned        Use;
    Resource::ResourceUse RUse;
    Log*            pLog;
    FileOpener*     pFileOpener;
    ImageFileHandlerRegistry* pIFHRegistry;
    Movie*          pMovie;
    ImageCreateInfo(CreateType type, MemoryHeap* heap = 0, unsigned imageUse = Render::ImageUse_Wrap,
                    Resource::ResourceUse resourceUse = Resource::Use_Bitmap)
    : Type(type), pHeap(heap), Use(imageUse), RUse(resourceUse),
      pLog(0), pFileOpener(0), pIFHRegistry(0), pMovie(0)
    {
    }
    void    SetStates(Log* log, FileOpener* opener,
                      ImageFileHandlerRegistry* registry)
    {
        pFileOpener     = opener;
        pLog            = log;
        pIFHRegistry    = registry;
    }
};
class ImageCreator : public State
{
public:
    virtual Image*  LoadProtocolImage(const ImageCreateInfo& info, const String& url);
};
class ImageFileHandlerRegistry : public State, public Render::ImageFileHandlerRegistry
{
};
inline Ptr<ImageCreator> StateBag::GetImageCreator() const
{
    return *(ImageCreator*)GetStateAddRef(State::State_ImageCreator);
}
inline Ptr<ImageFileHandlerRegistry> StateBag::GetImageFileHandlerRegistry() const
{
    return *(ImageFileHandlerRegistry*)GetStateAddRef(State::State_ImageFileHandlerRegistry);
}
}}
namespace Scaleform {
namespace GFx {
class MovieDefImpl : public MovieDef
{
public:
    bool                    GetExportedResource(ResourceBindData *pdata, const String& symbol, MovieDefImpl* ignoreDef = 0);
    bool                    DoesDirectlyImport(const MovieDefImpl* import);
};
}}
namespace Scaleform { namespace GFx {
class InteractiveObject : public DisplayObject
{
};
}}
namespace Scaleform { namespace GFx {
class MouseState
{
};
}}
namespace Scaleform {
namespace GFx {
class MovieDefRootNode : public ListNode<MovieDefRootNode>, public NewOverrideBase<StatMV_Other_Mem>
{
public:
    virtual ~MovieDefRootNode() ;
    unsigned        SpriteRefCount;
    MovieDefImpl*   pDefImpl;
};
class MovieImpl : public Movie
{
public:
    struct LevelInfo
    {
    };
    MemoryHeap*             GetMovieHeap() const { return pHeap; }
    LoadQueueEntry*     pLoadQueueHead;
    UInt32              LastLoadQueueEntryCnt;
    Ptr<ImageResource>  GetImageResourceByLinkageId(MovieDefImpl* md, const char* linkageId);
    Ptr<AmpStats> AdvanceStats;
public:
    bool                FindExportedResource(MovieDefImpl* localDef, ResourceBindData *pdata, const String& symbol);
public:
    Value::ObjectInterface*     pObjectInterface;
    MemoryHeap*                 pHeap;
    Ptr<MovieDefImpl>           pMainMovieDef;
    InteractiveObject*          pMainMovie;
    ArrayLH<LevelInfo, StatMV_Other_Mem>  MovieLevels;
    List<MovieDefRootNode>      RootMovieDefNodes;
    Ptr<StateBagImpl>           pStateBag;
};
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
Ptr<ImageResource> MovieImpl::GetImageResourceByLinkageId(MovieDefImpl* md, const char* linkageId)
{
    Ptr<ImageResource> pimageRes;
    if (md)
    {
        bool    userImageProtocol = LoaderImpl::IsProtocolImage(String(linkageId));
        if (userImageProtocol)
        {
            StateBag* pss       = pStateBag;
            MemoryHeap* pheap   = GetMovieHeap();
            ImageCreator* pimageCreator = pss->GetImageCreator();
            if (pimageCreator)
            {
                ImageCreateInfo icinfo(ImageCreateInfo::Create_Protocol, pheap);
                icinfo.SetStates(pss->GetLog(), static_cast<FileOpener*>(pss->GetFileOpener().GetPtr()),
                                 pss->GetImageFileHandlerRegistry());
                icinfo.pMovie = this;
                Ptr<Image> pimg = *pimageCreator->LoadProtocolImage(icinfo, linkageId);
                if (pimg)
                {
                    pimageRes =
                        *new(pheap) ImageResource(pimg, Resource::Use_Bitmap);
                }
            }
        }
        else
        {
            ResourceBindData resBindData;
            if (!FindExportedResource(md, &resBindData, linkageId))
                return 0;
            if (resBindData.pResource->GetResourceType() == Resource::RT_Image)
            {
                pimageRes = (ImageResource*)resBindData.pResource.GetPtr();
            }
        }
    }
    return pimageRes;
}
// @f4-second-body 0x1420fff00
bool MovieImpl::FindExportedResource(MovieDefImpl* localDef, ResourceBindData *presBindData, const String& symbol)
{
    if (localDef->GetExportedResource(presBindData, symbol))
        return true;
    MovieDefImpl* curDef = localDef;
    MovieDefRootNode *pdefNode = RootMovieDefNodes.GetFirst();
    while(!RootMovieDefNodes.IsNull(pdefNode))
    {
        if (pdefNode->pDefImpl != localDef && pdefNode->pDefImpl->DoesDirectlyImport(curDef))
        {
            if (pdefNode->pDefImpl->GetExportedResource(presBindData, symbol))
                return true;
            curDef = pdefNode->pDefImpl;
        }
        pdefNode = pdefNode->pNext;
    }
    return false;
}
}}
}   // namespace ns_Scaleform_GFx_MovieImpl_GetImageResourceByLinkageId

// @f4 0x142101290  Scaleform/gfx/GFx_PlayerImpl.cpp:5599
namespace ns_Scaleform_GFx_MovieImpl_GetMaxTouchPoints {
void Scaleform_RefCountImpl_Release(void* object);

namespace Scaleform {
namespace GFx {

class MultitouchInterface {
public:
    virtual ~MultitouchInterface() = 0;
    virtual unsigned int GetMaxTouchPoints() const = 0;
};

class MovieBase {
    unsigned __int64 movieBaseData;
public:
    virtual ~MovieBase() = 0;
};

class MovieDefInterface {
public:
    virtual ~MovieDefInterface() = 0;
    virtual void* ReservedSlot1() = 0;
    virtual void* ReservedSlot2() = 0;
    virtual MultitouchInterface* GetMultitouch(unsigned int index) const = 0;
};

class AutoPtr {
public:
    MultitouchInterface* ptr;
    AutoPtr(MultitouchInterface* p) : ptr(p) {}
    ~AutoPtr() { if (ptr) Scaleform_RefCountImpl_Release(ptr); }
};

class MovieImpl : public MovieBase, public MovieDefInterface {
public:
    unsigned int GetMaxTouchPoints() const;
};

} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x142101290
unsigned int Scaleform::GFx::MovieImpl::GetMaxTouchPoints() const
{
    unsigned int points = 0;
    AutoPtr multi(GetMultitouch(7));
    if (multi.ptr)
        points = multi.ptr->GetMaxTouchPoints();
    return points;
}
}   // namespace ns_Scaleform_GFx_MovieImpl_GetMaxTouchPoints

// @f4 0x1421017d0  Scaleform/gfx/GFx_LoaderImpl.h:326
namespace ns_Scaleform_GFx_StateBagImpl_GetStatesAddRef {
namespace Scaleform {

class RefCountImplCore {
public:
    virtual ~RefCountImplCore();
    long refCount;
};

class RefCountVImpl : public RefCountImplCore {
public:
    void AddRef();
};

template<class T, int Stat> class RefCountBase : public RefCountVImpl {};
template<class T> class Ptr {
public:
    T* pObject;
};

class Lock {
public:
    class Locker {
    public:
        explicit Locker(Lock& lock) : held(lock) { EnterCriticalSection(&held.section); }
        ~Locker() { LeaveCriticalSection(&held.section); }
    private:
        Lock& held;
    };
private:
    CRITICAL_SECTION section;
};

template<class T, int Stat> struct AllocatorGH;
template<class T, class Hash> class HashsetCachedEntry {
public:
    intptr_t next;
    size_t bucket;
    T value;
};

template<class T, class Hash, class AltHash, class Allocator, class Entry>
class HashSet {
    struct Table {
        size_t count;
        size_t mask;
        Entry entries[1]; // Variable-length bucket storage follows the table header.
    };
    Table* table;

public:
    template<class Key>
    const T* GetAlt(const Key& key) const
    {
        if (!table)
            return 0;

        const size_t bucket = table->mask & static_cast<size_t>(key);
        intptr_t index = bucket;
        const Entry* entry = &table->entries[index];
        if (entry->next == -2 || entry->bucket != bucket)
            return 0;

        for (;;) {
            if (entry->bucket == bucket && entry->value.state->SType == key)
                break;
            index = entry->next;
            if (index == -1)
                return 0;
            entry = &table->entries[index];
        }
        return index >= 0 ? &table->entries[index].value : 0;
    }
};

namespace GFx {

class State : public RefCountBase<State, 2> {
public:
    enum StateType : int;
    StateType SType;
};

class StateBag {
public:
    virtual void UnknownVirtual00(); // unidentified slot, keeps offsets
    virtual ~StateBag();
    virtual void SetState(State::StateType, State*);
    virtual State* GetStateAddRef(State::StateType) const;
    virtual void GetStatesAddRef(State**, const State::StateType*, unsigned) const;
};

template<class T> class LogBase {
public:
    virtual ~LogBase();
};

class StateBagImpl : public RefCountBase<StateBagImpl, 2>, public StateBag,
                     public LogBase<StateBagImpl> {
    struct StatePtr { State* state; };
    struct StatePtrHashOp;
    Ptr<StateBagImpl> pDelegate;
    HashSet<StatePtr, StatePtrHashOp, StatePtrHashOp, AllocatorGH<StatePtr, 2>,
            HashsetCachedEntry<StatePtr, StatePtrHashOp> > States;
    mutable Lock StateLock;

public:
    virtual void GetStatesAddRef(State**, const State::StateType*, unsigned) const;
};

// src: PC_PDB_2019 0x1421017d0
void StateBagImpl::GetStatesAddRef(State** pstateList, const State::StateType* pstates,
                                   unsigned int count) const
{
    bool missing = false;
    {
        Lock::Locker guard(StateLock);
        for (unsigned i = 0; i < count; ++i) {
            if (!pstateList[i]) {
                const StatePtr* found = States.GetAlt(pstates[i]);
                if (found) {
                    found->state->AddRef();
                    pstateList[i] = found->state;
                } else {
                    missing = true;
                }
            }
        }
    }
    if (missing && pDelegate.pObject)
        pDelegate.pObject->GetStatesAddRef(pstateList, pstates, count);
}

} }
}   // namespace ns_Scaleform_GFx_StateBagImpl_GetStatesAddRef

// @f4 0x142102110  Scaleform/gfx/GFx_PlayerImpl.cpp:2798
namespace ns_Scaleform_GFx_MovieImpl_HandleEvent {
// src: PC_PDB_2019 0x142102110 (function name)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; the gaps and virtual slots are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class, the key modifier bits)
    class KeyModifiers
    {
    public:
        enum
        {
            Key_CapsToggled = 0x08,
            Key_NumToggled = 0x10,
            Key_ScrollToggled = 0x20,
            Key_ExtendedKey = 0x40,
            Initialized_Bit = 0x80,
            Initialized_Mask = 0xFF
        };

        KeyModifiers() : States(0) {}
        KeyModifiers(unsigned char st) : States((unsigned char)(st | Initialized_Bit)) {}

        bool IsCapsToggled() const { return (States & Key_CapsToggled) != 0; }
        bool IsNumToggled() const { return (States & Key_NumToggled) != 0; }
        bool IsScrollToggled() const { return (States & Key_ScrollToggled) != 0; }
        bool IsExtendedKey() const { return (States & Key_ExtendedKey) != 0; }
        bool IsInitialized() const { return (States & Initialized_Mask) != 0; }

        unsigned char States;
    };

    // src: PDB 1.10.155 (struct, the key codes the handler names)
    struct Key
    {
        enum Code
        {
            Shift = 16,
            Control = 17,
            Alt = 18,
            CapsLock = 20,
            NumLock = 144,
            ScrollLock = 145,
            LeftShift = 160,
            RightShift = 161,
            LeftControl = 162,
            RightControl = 163,
            LeftAlt = 164,
            RightAlt = 165
        };
    };

    class String;

    // src: PDB 1.10.155 (class, the base of the reference counted states)
    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        void Release();

        unsigned char unknown008[0x10];
    };

    namespace Render
    {
        // src: PDB 1.10.155 (class template, the 2D point)
        template <class T>
        class Point
        {
        public:
            Point() {}
            Point(T x2, T y2) { SetPoint(x2, y2); }

            void SetPoint(T x2, T y2)
            {
                x = x2;
                y = y2;
            }

            T x;
            T y;
        };

        // src: PDB 1.10.155 (class template, the 2x4 matrix: copy, SetInverse, Invert, Transform, TransformByInverse)
        template <class T>
        class Matrix2x4
        {
        public:
            Matrix2x4() {}

            Matrix2x4(const Matrix2x4& m) { SetMatrix(m); }

            void SetMatrix(const Matrix2x4& m)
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
                T det = m.M[0][0] * m.M[1][1] - m.M[0][1] * m.M[1][0];
                if (det == 0.0f)
                {
                    SetIdentity();
                    M[0][3] = -m.M[0][3];
                    M[1][3] = -m.M[1][3];
                }
                else
                {
                    T invDet = 1.0f / det;
                    M[0][0] = m.M[1][1] * invDet;
                    M[1][1] = m.M[0][0] * invDet;
                    M[0][1] = -m.M[0][1] * invDet;
                    M[1][0] = -m.M[1][0] * invDet;

                    M[0][3] = -(M[0][0] * m.M[0][3] + M[0][1] * m.M[1][3]);
                    M[1][3] = -(M[1][0] * m.M[0][3] + M[1][1] * m.M[1][3]);
                }
            }

            Matrix2x4& Invert()
            {
                SetInverse(Matrix2x4<T>(*this));
                return *this;
            }

            void Transform(Point<T>* result, const Point<T>& p) const
            {
                result->x = M[0][0] * p.x + M[0][1] * p.y + M[0][3];
                result->y = M[1][0] * p.x + M[1][1] * p.y + M[1][3];
            }

            void TransformByInverse(Point<T>* result, const Point<T>& p) const;

            T M[2][4];
        };

        template <class T>
        void Matrix2x4<T>::TransformByInverse(Point<T>* result, const Point<T>& p) const
        {
            Matrix2x4<T>(*this).Invert().Transform(result, p);
        }
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (flag test and set helpers of the library)
        template <unsigned flagBit, class T>
        inline bool G_IsFlagSet(T flags)
        {
            return (flags & flagBit) != 0;
        }

        template <unsigned flagBit, class T>
        inline void G_SetFlag(T& flags, bool state)
        {
            if (state)
                flags |= flagBit;
            else
                flags &= ~flagBit;
        }

        // src: PDB 1.10.155 (class, the event base: Type and Modifiers)
        class Event
        {
        public:
            enum EventType
            {
                Unknown = 0,
                MouseMove = 1,
                MouseDown = 2,
                MouseUp = 3,
                MouseWheel = 4,
                KeyDown = 5,
                KeyUp = 6,
                SetFocus = 8,
                KillFocus = 9,
                GamePadAnalog = 18,
                Accelerometer = 26,
                Geolocation = 27,
                Status = 28,
                Char = 29,
                IME = 30
            };

            EventType Type;
            KeyModifiers Modifiers;
        };

        // src: PDB 1.10.155 (class, the mouse event)
        class MouseEvent : public Event
        {
        public:
            float x;
            float y;
            float ScrollDelta;
            unsigned int Button;
            unsigned int MouseIndex;
        };

        // src: PDB 1.10.155 (class, the keyboard event)
        class KeyEvent : public Event
        {
        public:
            Key::Code KeyCode;
            unsigned char AsciiCode;
            unsigned int WcharCode;
            unsigned char KeyboardIndex;
        };

        // src: PDB 1.10.155 (class, the character event)
        class CharEvent : public Event
        {
        public:
            unsigned long WcharCode;
            unsigned char KeyboardIndex;
        };

        // src: PDB 1.10.155 (class, the set-focus event with the keys states)
        class SetFocusEvent : public Event
        {
        public:
            KeyModifiers KeysStates[1];
        };

        // src: PDB 1.10.155 (class, the analog gamepad event)
        class GamePadAnalogEvent : public Event
        {
        public:
            unsigned long Code;
            unsigned char ControllerIndex;
            float AnalogX;
            float AnalogY;
        };

        // src: PDB 1.10.155 (class, the accelerometer event)
        class AccelerometerEvent : public Event
        {
        public:
            int idAcc;
            double timestamp;
            double accelerationX;
            double accelerationY;
            double accelerationZ;
        };

        // src: PDB 1.10.155 (class, the geolocation event)
        class GeolocationEvent : public Event
        {
        public:
            int idGeo;
            double latitude;
            double longitude;
            double altitude;
            double hAccuracy;
            double vAccuracy;
            double speed;
            double heading;
            double timestamp;
        };

        // src: PDB 1.10.155 (class, the status event)
        class StatusEvent : public Event
        {
        public:
            String* code;
            String* level;
            String* extensionId;
            String* contextId;
        };

        // src: PDB 1.10.155 (class, the IME event)
        class IMEEvent : public Event
        {
        public:
            int IMEEvtType;
        };

        class Movie;

        // src: PDB 1.10.155 (class, the IME manager: HandleIMEEvent and SetActiveMovie)
        class IMEManagerBase : public RefCountVImpl
        {
        public:
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual unsigned int HandleIMEEvent(Movie* pmovie, const IMEEvent& imeEvent);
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
            virtual void SetActiveMovie(Movie* pmovie);
        };

        // src: PDB 1.10.155 (class template, the smart pointer)
        template <class ObjT>
        class Ptr
        {
        public:
            Ptr() : pObject(0) {}
            Ptr(ObjT& robj) : pObject(&robj) {}
            ~Ptr()
            {
                if (pObject)
                    pObject->Release();
            }

            ObjT* GetPtr() const { return pObject; }
            operator ObjT*() const { return pObject; }
            ObjT* operator->() const { return pObject; }

            ObjT* pObject;
        };

        // src: PDB 1.10.155 (class, the state base: the type code at 0x10)
        class State : public RefCountVImpl
        {
        public:
            enum StateType
            {
                State_IMEManager = 27
            };

            StateType SType;
        };

        // src: PDB 1.10.155 (class, the state bag interface: GetStateAddRef is its fourth virtual; GetIMEManager)
        class StateBag
        {
        public:
            virtual StateBag* GetStateBagImpl() const;
            virtual void unknown008();
            virtual void unknown010();
            virtual State* GetStateAddRef(State::StateType state) const;

            inline Ptr<IMEManagerBase> GetIMEManager() const
            {
                return *(IMEManagerBase*)GetStateAddRef(State::State_IMEManager);
            }
        };

        // src: PDB 1.10.155 (class, the keyboard state of one keyboard: size 0x688)
        class KeyboardState
        {
        public:
            void SetKeyToggled(int keyCode, bool state);
            void SetKeyDown(int code, unsigned char ascii, KeyModifiers mods = 0, bool putInQueue = true);
            void SetKeyUp(int code, unsigned char ascii, KeyModifiers mods = 0, bool putInQueue = true);
            void ResetState();

            unsigned char unknown000[0x688];
        };

        // src: PDB 1.10.155 (class, the mouse state of one mouse: size 0x50)
        class MouseState
        {
        public:
            void ResetState();

            unsigned char unknown000[0x50];
        };

        // src: PDB 1.10.155 (class, the input events queue: size 0x1f60)
        class InputEventsQueue
        {
        public:
            enum
            {
                MouseButton_Released = 0x80
            };

            void AddMouseMove(unsigned mouseIndex, const Render::Point<float>& pos);
            void AddMouseButtonEvent(unsigned mouseIndex, const Render::Point<float>& pos, unsigned buttonsSt, unsigned flags);
            void AddMouseWheel(unsigned mouseIndex, const Render::Point<float>& pos, int delta);
            void AddKeyEvent(unsigned long code, unsigned char ascii, unsigned long wcharCode, bool isKeyDown,
                             KeyModifiers specialKeysState = 0, unsigned char keyboardIndex = 0);
            void AddGamePadAnalogEvent(unsigned long code, float analogx, float analogy, unsigned controllerIdx);
            void AddAccelerometerEvent(int idAcc, double timestamp, double accelerationX, double accelerationY, double accelerationZ);
            void AddGeolocationEvent(int idGeo, double latitude, double longitude, double altitude, double hAccuracy,
                                     double vAccuracy, double speed, double heading, double timestamp);
            void AddStatusEvent(String* code, String* level, String* extensionId, String* contextId);

            void AddMousePress(unsigned mouseIndex, const Render::Point<float>& pos, unsigned buttonsSt)
            {
                AddMouseButtonEvent(mouseIndex, pos, buttonsSt, 0);
            }

            void AddMouseRelease(unsigned mouseIndex, const Render::Point<float>& pos, unsigned buttonsSt)
            {
                AddMouseButtonEvent(mouseIndex, pos, buttonsSt, MouseButton_Released);
            }

            void AddKeyDown(unsigned long code, unsigned char ascii, KeyModifiers specialKeysState = 0,
                            unsigned char keyboardIndex = 0)
            {
                AddKeyEvent(code, ascii, 0, true, specialKeysState, keyboardIndex);
            }

            void AddKeyUp(unsigned long code, unsigned char ascii, KeyModifiers specialKeysState = 0,
                          unsigned char keyboardIndex = 0)
            {
                AddKeyEvent(code, ascii, 0, false, specialKeysState, keyboardIndex);
            }

            void AddCharTyped(unsigned long wcharCode, unsigned char keyboardIndex = 0)
            {
                AddKeyEvent(0, 0, wcharCode, true, 0, keyboardIndex);
            }

            unsigned char unknown000[0x1f60];
        };

        // src: PDB 1.10.155 (class, the script root: OnMovieFocus is its 28th virtual)
        class ASMovieRootBase
        {
        public:
            virtual void unknown000();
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
            virtual void OnMovieFocus(bool set);
        };

        // src: PDB 1.10.155 (class, the movie interface: the reference count slots, 41 virtuals before IsMovieFocused)
        class MovieBase
        {
        public:
            virtual void unknown000();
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

            unsigned char padRefCount[8];
        };

        // src: PDB 1.10.155 (class, the movie: the state bag base at 0x10 and the script root at 0x18)
        class Movie : public MovieBase, public StateBag
        {
        public:
            ASMovieRootBase* pASMovieRoot;
        };

        // src: PDB 1.10.155 (class, members ViewportMatrix, InputEventsQueue, mMouseState, MouseCursorCount, KeyboardStates, Flags)
        class MovieImpl : public Movie
        {
        public:
            enum
            {
                Flag_MovieIsFocused = 0x40000
            };

            enum
            {
                HE_NotHandled = 0,
                HE_Handled = 1,
                HE_Completed = 3
            };

            enum
            {
                GFX_MAX_KEYBOARD_SUPPORTED = 1
            };

            virtual bool IsMovieFocused() const;
            virtual unsigned HandleEvent(const Event& event);
            void OnMovieFocus(bool set);

            KeyboardState* GetKeyboardState(unsigned keyboardIndex)
            {
                if (keyboardIndex < GFX_MAX_KEYBOARD_SUPPORTED)
                    return &KeyboardStates[keyboardIndex];
                return 0;
            }

            // src: PDB 1.10.155 (the mouse reset of the library, called by OnMovieFocus)
            void ResetMouseState()
            {
                for (unsigned i = 0; i < sizeof(mMouseState) / sizeof(mMouseState[0]); ++i)
                {
                    mMouseState[i].ResetState();
                }
            }

            // src: PDB 1.10.155 (the keyboard reset of the library, called by OnMovieFocus)
            void ResetKeyboardState()
            {
                for (unsigned i = 0; i < sizeof(KeyboardStates) / sizeof(KeyboardStates[0]); ++i)
                {
                    KeyboardStates[i].ResetState();
                }
            }

            unsigned char unknown020[0x110 - 0x20];
            Render::Matrix2x4<float> ViewportMatrix;
            unsigned char unknown130[0x268 - 0x130];
            InputEventsQueue InputEventsQueue;
            unsigned char unknown21c8[0x21d0 - 0x21c8];
            MouseState mMouseState[1];
            unsigned int MouseCursorCount;
            unsigned char unknown2224[0x2230 - 0x2224];
            KeyboardState KeyboardStates[1];
            unsigned char unknown28b8[0x2f80 - 0x28b8];
            unsigned long Flags;
        };

        // src: PC_PDB_2019 0x142104720 (function name)
        inline void MovieImpl::OnMovieFocus(bool set)
        {
            if (!set)
            {
                ResetKeyboardState();
                ResetMouseState();
            }
            G_SetFlag<Flag_MovieIsFocused>(Flags, set);
            Ptr<IMEManagerBase> pIMEManager = GetIMEManager();
            if (pIMEManager)
            {
                pIMEManager->SetActiveMovie(set ? this : 0);
            }
            pASMovieRoot->OnMovieFocus(set);
        }

        unsigned MovieImpl::HandleEvent(const Event& event)
        {
            if (!IsMovieFocused() && event.Type != Event::SetFocus)
                return HE_NotHandled;

            if (event.Type == Event::SetFocus)
            {
                const SetFocusEvent* pfocusEvent = static_cast<const SetFocusEvent*>(&event);

                for (unsigned i = 0; i < GFX_MAX_KEYBOARD_SUPPORTED; ++i)
                {
                    if (pfocusEvent->KeysStates[i].IsInitialized())
                    {
                        KeyboardState* keyboardState = GetKeyboardState(i);
                        keyboardState->SetKeyToggled(Key::NumLock, pfocusEvent->KeysStates[i].IsNumToggled());
                        keyboardState->SetKeyToggled(Key::CapsLock, pfocusEvent->KeysStates[i].IsCapsToggled());
                        keyboardState->SetKeyToggled(Key::ScrollLock, pfocusEvent->KeysStates[i].IsScrollToggled());
                    }
                }
                OnMovieFocus(true);
                return HE_Handled;
            }
            else if (event.Type == Event::KeyDown || event.Type == Event::KeyUp)
            {
                const KeyEvent* pkeyEvent = static_cast<const KeyEvent*>(&event);
                KeyboardState* keyboardState = GetKeyboardState(pkeyEvent->KeyboardIndex);
                if (keyboardState && pkeyEvent->Modifiers.IsInitialized())
                {
                    keyboardState->SetKeyToggled(Key::NumLock, pkeyEvent->Modifiers.IsNumToggled());
                    keyboardState->SetKeyToggled(Key::CapsLock, pkeyEvent->Modifiers.IsCapsToggled());
                    keyboardState->SetKeyToggled(Key::ScrollLock, pkeyEvent->Modifiers.IsScrollToggled());
                }
            }

            switch (event.Type)
            {
            case Event::MouseMove:
            {
                const MouseEvent* pmouseEvent = static_cast<const MouseEvent*>(&event);
                if (pmouseEvent->MouseIndex < MouseCursorCount)
                {
                    Render::Point<float> pt;
                    ViewportMatrix.TransformByInverse(&pt, Render::Point<float>(pmouseEvent->x, pmouseEvent->y));
                    InputEventsQueue.AddMouseMove(pmouseEvent->MouseIndex, pt);
                    return HE_Completed;
                }
                break;
            }

            case Event::MouseUp:
            {
                const MouseEvent* pmouseEvent = static_cast<const MouseEvent*>(&event);
                if (pmouseEvent->MouseIndex < MouseCursorCount)
                {
                    Render::Point<float> pt;
                    ViewportMatrix.TransformByInverse(&pt, Render::Point<float>(pmouseEvent->x, pmouseEvent->y));
                    InputEventsQueue.AddMouseRelease(pmouseEvent->MouseIndex, pt, (1 << pmouseEvent->Button));
                    return HE_Completed;
                }
                break;
            }

            case Event::MouseDown:
            {
                const MouseEvent* pmouseEvent = static_cast<const MouseEvent*>(&event);
                if (pmouseEvent->MouseIndex < MouseCursorCount)
                {
                    Render::Point<float> pt;
                    ViewportMatrix.TransformByInverse(&pt, Render::Point<float>(pmouseEvent->x, pmouseEvent->y));
                    InputEventsQueue.AddMousePress(pmouseEvent->MouseIndex, pt, (1 << pmouseEvent->Button));
                    return HE_Completed;
                }
                break;
            }

            case Event::MouseWheel:
            {
                const MouseEvent* pmouseEvent = static_cast<const MouseEvent*>(&event);
                if (pmouseEvent->MouseIndex < MouseCursorCount)
                {
                    Render::Point<float> pt;
                    ViewportMatrix.TransformByInverse(&pt, Render::Point<float>(pmouseEvent->x, pmouseEvent->y));
                    InputEventsQueue.AddMouseWheel(pmouseEvent->MouseIndex, pt, (int)pmouseEvent->ScrollDelta);
                    return HE_Completed;
                }
                break;
            }

            case Event::KeyDown:
            {
                const KeyEvent* pkeyEvent = static_cast<const KeyEvent*>(&event);
                KeyboardState* keyboardState = GetKeyboardState(pkeyEvent->KeyboardIndex);
                if (keyboardState)
                {
                    keyboardState->SetKeyDown(pkeyEvent->KeyCode, pkeyEvent->AsciiCode, pkeyEvent->Modifiers);
                    switch (pkeyEvent->KeyCode)
                    {
                    case Key::Shift:
                        if (!pkeyEvent->Modifiers.IsExtendedKey())
                            keyboardState->SetKeyDown(Key::LeftShift, 0, 0, false);
                        else
                            keyboardState->SetKeyDown(Key::RightShift, 0, 0, false);
                        break;
                    case Key::Control:
                        if (!pkeyEvent->Modifiers.IsExtendedKey())
                            keyboardState->SetKeyDown(Key::LeftControl, 0, 0, false);
                        else
                            keyboardState->SetKeyDown(Key::RightControl, 0, 0, false);
                        break;
                    case Key::Alt:
                        if (!pkeyEvent->Modifiers.IsExtendedKey())
                            keyboardState->SetKeyDown(Key::LeftAlt, 0, 0, false);
                        else
                            keyboardState->SetKeyDown(Key::RightAlt, 0, 0, false);
                        break;
                    default:;
                    }
                }
                InputEventsQueue.AddKeyDown(pkeyEvent->KeyCode, pkeyEvent->AsciiCode, pkeyEvent->Modifiers,
                                            pkeyEvent->KeyboardIndex);
                if (pkeyEvent->WcharCode == 13 || (pkeyEvent->WcharCode >= 32 && pkeyEvent->WcharCode != 127))
                {
                    InputEventsQueue.AddCharTyped(pkeyEvent->WcharCode, pkeyEvent->KeyboardIndex);
                }
                return HE_Completed;
            }

            case Event::KeyUp:
            {
                const KeyEvent* pkeyEvent = static_cast<const KeyEvent*>(&event);
                KeyboardState* keyboardState = GetKeyboardState(pkeyEvent->KeyboardIndex);
                if (keyboardState)
                {
                    keyboardState->SetKeyUp(pkeyEvent->KeyCode, pkeyEvent->AsciiCode, pkeyEvent->Modifiers);
                    switch (pkeyEvent->KeyCode)
                    {
                    case Key::Shift:
                        if (!pkeyEvent->Modifiers.IsExtendedKey())
                            keyboardState->SetKeyUp(Key::LeftShift, 0, 0, false);
                        else
                            keyboardState->SetKeyUp(Key::RightShift, 0, 0, false);
                        break;
                    case Key::Control:
                        if (!pkeyEvent->Modifiers.IsExtendedKey())
                            keyboardState->SetKeyUp(Key::LeftControl, 0, 0, false);
                        else
                            keyboardState->SetKeyUp(Key::RightControl, 0, 0, false);
                        break;
                    case Key::Alt:
                        if (!pkeyEvent->Modifiers.IsExtendedKey())
                            keyboardState->SetKeyUp(Key::LeftAlt, 0, 0, false);
                        else
                            keyboardState->SetKeyUp(Key::RightAlt, 0, 0, false);
                        break;
                    default:;
                    }
                }
                InputEventsQueue.AddKeyUp(pkeyEvent->KeyCode, pkeyEvent->AsciiCode, pkeyEvent->Modifiers,
                                          pkeyEvent->KeyboardIndex);
                return HE_Completed;
            }

            case Event::Char:
            {
                const CharEvent* pcharEvent = static_cast<const CharEvent*>(&event);
                InputEventsQueue.AddCharTyped(pcharEvent->WcharCode, pcharEvent->KeyboardIndex);
                return HE_Completed;
            }

            case Event::IME:
            {
                const IMEEvent* pimeEvent = static_cast<const IMEEvent*>(&event);
                Ptr<IMEManagerBase> pIMEManager = GetIMEManager();
                if (pIMEManager)
                {
                    return pIMEManager->HandleIMEEvent(this, *pimeEvent);
                }
            }
            break;

            case Event::KillFocus:
                OnMovieFocus(false);
                break;

            case Event::GamePadAnalog:
            {
                const GamePadAnalogEvent* pgamepadAnalogEvent = static_cast<const GamePadAnalogEvent*>(&event);
                InputEventsQueue.AddGamePadAnalogEvent(pgamepadAnalogEvent->Code, pgamepadAnalogEvent->AnalogX,
                                                       pgamepadAnalogEvent->AnalogY, pgamepadAnalogEvent->ControllerIndex);
                return HE_Completed;
            }

            case Event::Accelerometer:
            {
                const AccelerometerEvent* paccelerometerEvent = static_cast<const AccelerometerEvent*>(&event);
                InputEventsQueue.AddAccelerometerEvent(paccelerometerEvent->idAcc, paccelerometerEvent->timestamp,
                                                       paccelerometerEvent->accelerationX,
                                                       paccelerometerEvent->accelerationY,
                                                       paccelerometerEvent->accelerationZ);
                return HE_Completed;
            }

            case Event::Geolocation:
            {
                const GeolocationEvent* pgeolocationEvent = static_cast<const GeolocationEvent*>(&event);
                InputEventsQueue.AddGeolocationEvent(pgeolocationEvent->idGeo, pgeolocationEvent->latitude,
                                                     pgeolocationEvent->longitude, pgeolocationEvent->altitude,
                                                     pgeolocationEvent->hAccuracy, pgeolocationEvent->vAccuracy,
                                                     pgeolocationEvent->speed, pgeolocationEvent->heading,
                                                     pgeolocationEvent->timestamp);
                return HE_Completed;
            }

            case Event::Status:
            {
                const StatusEvent* pstatusEvent = static_cast<const StatusEvent*>(&event);
                InputEventsQueue.AddStatusEvent(pstatusEvent->code, pstatusEvent->level, pstatusEvent->extensionId,
                                                pstatusEvent->contextId);
                return HE_Completed;
            }

            default:
                break;
            }
            return HE_NotHandled;
        }
    }
}
}   // namespace ns_Scaleform_GFx_MovieImpl_HandleEvent

// @f4 0x142102e30  Scaleform/gfx/GFx_PlayerImpl.cpp:3915
namespace ns_Scaleform_GFx_MovieImpl_InitFocusKeyInfo {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.cpp, MovieImpl::InitFocusKeyInfo
// src: PC_PDB_2019 0x142102e30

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
typedef unsigned long  UInt32;
typedef unsigned long long UPInt;

class RefCountNTSImpl {
public:
    virtual ~RefCountNTSImpl();
    mutable int RefCount;
    int  GetRefCount() const { return RefCount;  }
    void AddRef() const { RefCount++; }
    void Release() const;
};

template<class C>
class Ptr {
public:
    C* pObject;
    Ptr() : pObject(0) {}
    Ptr(C* pobj) { if (pobj) pobj->AddRef(); pObject = pobj; }
    Ptr(C& r) : pObject(&r) {}
    Ptr(const Ptr<C>& p) : pObject(p.pObject) { if (pObject) pObject->AddRef(); }
    ~Ptr() { if (pObject) pObject->Release(); }
    C* GetPtr() const { return pObject; }
    C* operator->() const { return pObject; }
    operator C*() const { return pObject; }
    const Ptr<C>& operator = (const Ptr<C>& src)
    {
        if (src.pObject) src.pObject->AddRef();
        if (pObject) pObject->Release();
        pObject = src.pObject;
        return *this;
    }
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
    inline operator Ptr<C>() const
    {
        return Ptr<C>(GetObjectThroughProxy());
    }
private:
    inline C* GetObjectThroughProxy() const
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

template<class T, int SID>
class ArrayDH
{
public:
    T*     Data;
    UPInt  Size;
    UPInt  Policy;
    void*  pHeap;
    UPInt  GetSize() const { return Size; }
    const T& operator [] (UPInt index) const { return Data[index]; }
};

namespace Render {

template<class T>
class Rect
{
public:
    __declspec(align(16)) T x1;
    T y1, x2, y2;
    Rect() { }
    Rect(const Rect& r) : x1(r.x1), y1(r.y1), x2(r.x2), y2(r.y2) { }
    void SetRect(T l, T t, T r, T bb) { x1=l; y1=t; x2=r; y2=bb; }
    const Rect& operator = (const Rect& r) { SetRect(r.x1, r.y1, r.x2, r.y2); return *this; }
};

}

namespace GFx {

class InteractiveObject : public RefCountNTSImpl
{
public:
    int dummy;
};

struct FocusGroupDescr
{
    void*                                      FocusRectNode;
    ArrayDH<Ptr<InteractiveObject>, 327>       TabableArray;
    WeakPtr<InteractiveObject>                 LastFocused;
    void*                                      ModalClip;
    UInt32                                     LastFocusKeyCode;
    Render::Rect<float>                        LastFocusedRect;
    bool                                       FocusRectShown;
    UByte                                      TabableArrayStatus;

};

struct ProcessFocusKeyInfo
{
    FocusGroupDescr*         pFocusGroup;
    Ptr<InteractiveObject>   CurFocused;
    int                      CurFocusIdx;
    int                      pad0;
    Render::Rect<float>      Prev_aRect;
    UInt32                   PrevKeyCode;
    UInt32                   KeyCode;
    UByte                    KeyboardIndex;
    UByte                    KeysState;
    bool                     ManualFocus;
    bool                     InclFocusEnabled;
    bool                     Initialized;
};

struct InputEventsQueueEntry
{
    struct KeyEntry
    {
        UInt32 WcharCode;
        UInt32 Code;
        UByte  AsciiCode;
        UByte  KeysState;
        UByte  KeyboardIndex;
        bool   KeyIsDown;
    };
};

class MovieImpl
{
public:
    void InitFocusKeyInfo(ProcessFocusKeyInfo* pfocusInfo, const InputEventsQueueEntry::KeyEntry& keyEntry,
                          bool inclFocusEnabled, FocusGroupDescr* pfocusGroup);
    FocusGroupDescr& GetFocusGroup(unsigned controllerIdx) { return FocusGroups[FocusGroupIndexes[controllerIdx]]; }
protected:
    void FillTabableArray(const ProcessFocusKeyInfo* pfocusInfo);
public:
    char             pad0[0x2950];
    FocusGroupDescr  FocusGroups[1];
    char             pad4[0x2f54 - 0x29b0];
    UByte            FocusGroupIndexes[16];
};

void MovieImpl::InitFocusKeyInfo(ProcessFocusKeyInfo* pfocusInfo, const InputEventsQueueEntry::KeyEntry& keyEntry,
                                 bool inclFocusEnabled, FocusGroupDescr* pfocusGroup)
{
    if (!pfocusInfo->Initialized)
    {
        FocusGroupDescr& focusGroup = (!pfocusGroup) ? GetFocusGroup(keyEntry.KeyboardIndex) : *pfocusGroup;
        pfocusInfo->pFocusGroup     = &focusGroup;
        pfocusInfo->PrevKeyCode     = focusGroup.LastFocusKeyCode;
        pfocusInfo->Prev_aRect      = focusGroup.LastFocusedRect;
        pfocusInfo->InclFocusEnabled= inclFocusEnabled;
        pfocusInfo->ManualFocus     = false;
        pfocusInfo->KeyboardIndex   = keyEntry.KeyboardIndex;
        pfocusInfo->KeyCode         = keyEntry.Code;
        pfocusInfo->KeysState       = keyEntry.KeysState;

        FillTabableArray(pfocusInfo);

        pfocusInfo->CurFocusIdx = -1;
        pfocusInfo->CurFocused  = focusGroup.LastFocused;
        if (pfocusInfo->CurFocused)
        {
            for (UPInt i = 0; i < focusGroup.TabableArray.GetSize(); ++i)
            {
                if (focusGroup.TabableArray[i] == pfocusInfo->CurFocused)
                {
                    pfocusInfo->CurFocusIdx = (int)i;
                    break;
                }
            }
        }
        pfocusInfo->Initialized = true;
    }
}

} }
}   // namespace ns_Scaleform_GFx_MovieImpl_InitFocusKeyInfo

// @f4 0x142103360  Scaleform/gfx/GFx_PlayerImpl.cpp:5649
namespace ns_Scaleform_GFx_MovieImpl_IsAccelerometerSupported {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142103360
namespace Scaleform {
typedef size_t              UPInt;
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
     void    Scaleform_RefCountImpl_Release();
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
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
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr(C &robj) : pObject(&robj)
    { }
    inline ~Ptr()
    {
        if (pObject) pObject->Scaleform_RefCountImpl_Release();
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
}}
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
class FileTypeConstants
{
};
}}
namespace Scaleform {
namespace GFx {
class   AccelerometerInterface;
class State :  public RefCountBase<State, Stat_Default_Mem>
{
public:
    enum StateType
    {
        State_None,
        State_Translator,
        State_Log,
        State_ActionControl,
        State_UserEventHandler,
        State_FSCommandHandler,
        State_ExternalInterface,
		State_MultitouchInterface,
		State_ExtensionContextInterface,
        State_VirtualKeyboardInterface,
		State_AccelerometerInterface,
		State_GeolocationInterface,
        State_FileOpener,
        State_URLBuilder,
        State_ImageCreator,
        State_ImageFileHandlerRegistry,
        State_ParseControl,
        State_ProgressHandler,
        State_ImportVisitor,
        State_FontPackParams,
        State_FontLib,
        State_DefaultFontLibName,
        State_FontProvider,
        State_FontMap,
        State_TaskManager,
        State_Clipboard,
        State_TextKeyMap,
        State_IMEManager,
        State_XMLSupport,
        State_ZlibSupport,
        State_FontCompactorParams,
        State_ImagePackerParams,
        State_Audio,
        State_Video,
        State_TestStream,
        State_SharedObject,
        State_UrlNavigator,
        State_LocSupport,
        State_AS2Support,
        State_AS3Support
    };
};
class StateBag : public FileTypeConstants
{
protected:
    virtual StateBag* GetStateBagImpl() const ;
public:
    virtual ~StateBag () ;
    virtual void        SetState(State::StateType state, State* pstate);
    virtual State*      GetStateAddRef(State::StateType state) const;
    inline Ptr<AccelerometerInterface> GetAccelerometerInterface() const;
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
    template <class C> class DisplayHandle;
}
    using ContextImpl::Context;
    using ContextImpl::DisplayHandle;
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
class TreeRoot : public TreeContainer
{
};
}}
namespace Scaleform {
namespace GFx {
class AccelerometerInterface : public State
{
public:
	virtual bool	RegisterAccelerometer(int accelerometerId) = 0;
	virtual bool	UnregisterAccelerometer(int accelerometerId) = 0;
	virtual bool	IsAccelerometerMuted() const = 0;
	virtual bool	IsAccelerometerSupported() const = 0;
};
inline Ptr<AccelerometerInterface> StateBag::GetAccelerometerInterface() const
{
    return *(AccelerometerInterface*) GetStateAddRef(State::State_AccelerometerInterface);
}
class Movie : public RefCountBase<Movie, StatMV_Other_Mem>, public StateBag
{
};
}}
namespace Scaleform {
namespace GFx {
class MovieImpl : public Movie
{
public:
    bool                IsAccelerometerSupported() const;
};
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
bool MovieImpl::IsAccelerometerSupported() const
{
	Ptr<AccelerometerInterface> ai = GetAccelerometerInterface();
    if (ai)
    {
        return ai->IsAccelerometerSupported();
    }
    return false;
}
}}
}   // namespace ns_Scaleform_GFx_MovieImpl_IsAccelerometerSupported

// @f4 0x142103700  Scaleform/gfx/GFx_PlayerImpl.cpp:5688
namespace ns_Scaleform_GFx_MovieImpl_IsGeolocationMuted {
class GeolocationInterface
{
public:
    virtual void Slot00(); virtual void RegisterGeolocation(); virtual void UnregisterGeolocation();
    virtual bool GetBool();
};

class StateBag
{
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02();
    virtual GeolocationInterface* Get(uint32_t id);
};

struct MovieImpl
{
    char pad00[0x10];
    StateBag source;        // 0x10

    bool Scaleform_GFx_MovieImpl_IsGeolocationMuted();
};

void Scaleform_RefCountImpl_Release(GeolocationInterface* value);

struct Ref
{
    GeolocationInterface* ptr;
    explicit Ref(GeolocationInterface* p) throw() : ptr(p) {}
    ~Ref() throw() { if (ptr) Scaleform_RefCountImpl_Release(ptr); }
    GeolocationInterface* operator->() const { return ptr; }
    operator GeolocationInterface*() const { return ptr; }
};

bool MovieImpl::Scaleform_GFx_MovieImpl_IsGeolocationMuted()
{
    Ref value(source.Get(0xb));
    if (value)
        return value->GetBool();
    return false;
}
}   // namespace ns_Scaleform_GFx_MovieImpl_IsGeolocationMuted

// @f4 0x142104720  Scaleform/gfx/GFx_PlayerImpl.cpp:3806
namespace ns_Scaleform_GFx_MovieImpl_OnMovieFocus {
namespace Scaleform
{
    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        void Release();

        volatile int RefCount;
    };

    namespace GFx
    {
        class MovieImpl;

        // Owning pointer to a reference-counted object.
        template <class T>
        class Ptr
        {
        public:
            Ptr(T* apObject) : pObject(apObject) {}
            ~Ptr()
            {
                if (pObject)
                    pObject->Release();
            }
            T* operator->() const { return pObject; }
            operator T*() const { return pObject; }

            T* pObject;
        };

        class KeyboardState
        {
        public:
            void ResetState();

            uint8_t aData[0x10];
        };

        class MouseState
        {
        public:
            void ResetState();

            uint8_t aData[0x50];
        };

        // A movie state object that is told when the movie gains or loses focus.
        class FocusHandlerState : public RefCountVImpl
        {
        public:
            virtual void Reserved01();
            virtual void Reserved02();
            virtual void Reserved03();
            virtual void Reserved04();
            virtual void Reserved05();
            virtual void Reserved06();
            virtual void Reserved07();
            virtual void Reserved08();
            virtual void Reserved09();
            virtual void Reserved10();
            virtual void Reserved11();
            virtual void Reserved12();
            virtual void Reserved13();
            virtual void Reserved14();
            virtual void Reserved15();
            virtual void Reserved16();
            virtual void Reserved17();
            virtual void Reserved18();
            virtual void Reserved19();
            virtual void Reserved20();
            virtual void Reserved21();
            virtual void Reserved22();
            virtual void Reserved23();
            virtual void Reserved24();
            virtual void Reserved25();
            virtual void Reserved26();
            virtual void Reserved27();
            virtual void Reserved28();
            virtual void SetFocusMovie(MovieImpl* apMovie);
        };

        // Hands out the movie's state objects by type.
        class StateBag
        {
        public:
            virtual void Reserved00();
            virtual void Reserved01();
            virtual void Reserved02();
            virtual FocusHandlerState* GetStateAddRef(int aeStateType);
        };

        // The object that is told about the focus change.
        class FocusOwner
        {
        public:
            virtual void Reserved00();
            virtual void Reserved01();
            virtual void Reserved02();
            virtual void Reserved03();
            virtual void Reserved04();
            virtual void Reserved05();
            virtual void Reserved06();
            virtual void Reserved07();
            virtual void Reserved08();
            virtual void Reserved09();
            virtual void Reserved10();
            virtual void Reserved11();
            virtual void Reserved12();
            virtual void Reserved13();
            virtual void Reserved14();
            virtual void Reserved15();
            virtual void Reserved16();
            virtual void Reserved17();
            virtual void Reserved18();
            virtual void Reserved19();
            virtual void Reserved20();
            virtual void Reserved21();
            virtual void Reserved22();
            virtual void Reserved23();
            virtual void Reserved24();
            virtual void Reserved25();
            virtual void Reserved26();
            virtual void OnMovieFocus(bool abSet);
        };

        // A word of movie flags that can be set or cleared by mask.
        struct MovieFlags
        {
            uint32_t uiValue;

            void SetFlag(uint32_t auiMask, bool abSet)
            {
                if (abSet)
                    uiValue |= auiMask;
                else
                    uiValue &= ~auiMask;
            }
        };

        class MovieRefBase
        {
        public:
            virtual ~MovieRefBase();

            int iRefCount;
        };

        class MovieImpl : public MovieRefBase, public StateBag
        {
        public:
            void OnMovieFocus(bool set);

            FocusOwner* pFocusOwner;
            uint8_t aPad20[0x21B0];
            MouseState kMouseState;
            uint8_t aPad2220[0x10];
            KeyboardState kKeyboardState;
            uint8_t aPad2240[0xD40];
            MovieFlags kFlags;
        };

        // src: PC_PDB_2019 0x142104720
        void MovieImpl::OnMovieFocus(bool set)
        {
            if (!set)
            {
                kKeyboardState.ResetState();
                kMouseState.ResetState();
            }

            kFlags.SetFlag(0x40000, set);

            Ptr<FocusHandlerState> pHandler = GetStateAddRef(0x1B);
            if (pHandler)
                pHandler->SetFocusMovie(set ? this : 0);

            pFocusOwner->OnMovieFocus(set);

        }
    }
}
}   // namespace ns_Scaleform_GFx_MovieImpl_OnMovieFocus

// @f4 0x142105f20  Scaleform/gfx/GFx_PlayerImpl.cpp:2040
namespace ns_Scaleform_GFx_MovieImpl_ProcessKeyboard {
// src: PC_PDB_2019 0x142105f20 (function name, class names)
// src: PDB 1.10.155 (member, parameter and local names, layouts, base classes, virtual slots, enum values, helpers)
namespace Scaleform
{
    class SysAllocPaged;
    struct AllocInfo;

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
        virtual void* Realloc(void* old, size_t newSize) = 0;
        virtual void Free(void* memory) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (class)
    class RefCountImpl
    {
    public:
        virtual ~RefCountImpl();

        int RefCount;
    };

    // src: PDB 1.10.155 (members, GetRefCount)
    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

        int GetRefCount() const { return RefCount; }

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

    // src: PDB 1.10.155 (members, IsAlive, Release)
    class WeakPtrProxy
    {
    public:
        bool IsAlive() const { return pObject != 0; }
        void Release()
        {
            if (--RefCount == 0)
            {
                Scaleform_Memory_pGlobalHeap->Free(this);
            }
        }

        int RefCount;
        RefCountWeakSupportImpl* pObject;
    };

    template <class T> class Ptr;
    template <class T> class WeakPtr;

    template <>
    class Ptr<WeakPtrProxy>
    {
    public:
        operator WeakPtrProxy*() const { return pObject; }
        WeakPtrProxy* operator->() const { return pObject; }
        void Clear()
        {
            if (pObject)
            {
                pObject->Release();
            }
            pObject = 0;
        }

        WeakPtrProxy* pObject;
    };

    // src: PDB 1.10.155 (member, constructors)
    class KeyModifiers
    {
    public:
        KeyModifiers() : States(0) {}
        KeyModifiers(unsigned char states) : States(states | 0x80) {}

        unsigned char States;
    };

    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Id> struct AllocatorLH;

    // src: PDB 1.10.155 (members)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, operator[])
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        T& operator[](unsigned __int64 index) { return Data.Data[index]; }

        ArrayData<T, Allocation, Sizing> Data;
    };

    template <class T, int Id, class Sizing>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Id>, Sizing> >
    {
    };

    namespace GFx
    {
        struct ProcessFocusKeyInfo;

        // src: PDB 1.10.155 (header helpers G_Get3WayFlag, G_Is3WayFlagTrue)
        template <unsigned long Position> int G_Get3WayFlag(unsigned long value);
        template <unsigned long Position> bool G_Is3WayFlagTrue(unsigned long value);

        template <>
        inline int G_Get3WayFlag<30>(unsigned long value)
        {
            unsigned long state = (value >> 30) & 3;
            return state == 3 ? -1 : int(state);
        }

        template <>
        inline bool G_Is3WayFlagTrue<30>(unsigned long value)
        {
            return G_Get3WayFlag<30>(value) == 1;
        }

        // src: PDB 1.10.155 (enum values)
        class Event
        {
        public:
            enum EventType
            {
                KeyDown = 5,
                KeyUp = 6
            };
        };

        // src: PDB 1.10.155 (members, IdCode, constructor, ConvertKeyCodeToAscii)
        class EventId
        {
        public:
            enum IdCode
            {
                Event_KeyDown = 0x40,
                Event_KeyUp = 0x80
            };

            EventId(unsigned long id, unsigned long keyCode, unsigned char asciiCode, unsigned long wideCode,
                    unsigned char keyboard)
                : Id(id), WcharCode(wideCode), KeyCode(keyCode), AsciiCode(asciiCode), RollOverCnt(0),
                  KeyboardIndex(keyboard), MouseWheelDelta(0)
            {
            }

            unsigned char ConvertKeyCodeToAscii() const;

            unsigned long Id;
            unsigned long WcharCode;
            unsigned long KeyCode;
            unsigned char AsciiCode;
            uint8_t unknown00d[0x3];
            unsigned char RollOverCnt;
            char KeyboardIndex;
            KeyModifiers KeysState;
            char MouseWheelDelta;
        };

        // src: PDB 1.10.155 (members, GetKeyEntry)
        class InputEventsQueueEntry
        {
        public:
            struct KeyEntry
            {
                unsigned long WcharCode;
                unsigned long Code;
                unsigned char AsciiCode;
                unsigned char KeysState;
                unsigned char KeyboardIndex;
                bool KeyIsDown;
            };

            union Entry
            {
                KeyEntry keyEntry;
                uint8_t unknown000[0x48];
            };

            const KeyEntry& GetKeyEntry() const { return u.keyEntry; }

            uint8_t unknown000[0x8];
            Entry u;
        };

        // src: PDB 1.10.155 (base, slots)
        class InteractiveObject : public RefCountWeakSupportImpl
        {
        public:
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
            virtual void unknown270();
            virtual void unknown278();
            virtual void unknown280();
            virtual void unknown288();
            virtual void unknown290();
            virtual void unknown298();
            virtual void unknown2a0();
            virtual void unknown2a8();
            virtual void unknown2b0();
            virtual void unknown2b8();
            virtual void unknown2c0();
            virtual void unknown2c8();
            virtual void unknown2d0();
            virtual void unknown2d8();
            virtual void unknown2e0();
            virtual void unknown2e8();
            virtual void unknown2f0();
            virtual void unknown2f8();
            virtual void unknown300();
            virtual bool OnCharEvent(unsigned long wideCode, unsigned int keyboard);
            virtual void unknown310();
            virtual void unknown318();
            virtual void unknown320();
            virtual void PropagateKeyEvent(const EventId& id, int* keyMask);
        };
    }

    template <>
    class Ptr<GFx::InteractiveObject>
    {
    public:
        Ptr(GFx::InteractiveObject* p)
        {
            if (p)
            {
                p->AddRef();
            }
            pObject = p;
        }
        Ptr(const Ptr& other) : pObject(other.pObject)
        {
            if (pObject)
            {
                pObject->AddRef();
            }
        }
        ~Ptr()
        {
            if (pObject)
            {
                pObject->Release();
            }
        }

        operator GFx::InteractiveObject*() const { return pObject; }
        GFx::InteractiveObject* operator->() const { return pObject; }

        GFx::InteractiveObject* pObject;
    };

    // src: PDB 1.10.155 (member, conversion to Ptr, GetObjectThroughProxy)
    template <>
    class WeakPtr<GFx::InteractiveObject>
    {
    public:
        operator Ptr<GFx::InteractiveObject>() const { return Ptr<GFx::InteractiveObject>(GetObjectThroughProxy()); }

    private:
        GFx::InteractiveObject* GetObjectThroughProxy() const
        {
            GFx::InteractiveObject* object = 0;
            if (pProxy)
            {
                if (pProxy->IsAlive())
                {
                    object = static_cast<GFx::InteractiveObject*>(pProxy->pObject);
                    if (object->GetRefCount() == 0)
                    {
                        object = 0;
                    }
                }
                else
                {
                    pProxy.Clear();
                }
            }
            return object;
        }

    public:
        mutable Ptr<WeakPtrProxy> pProxy;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (member)
        struct FocusGroupDescr
        {
            uint8_t unknown000[0x28];
            WeakPtr<InteractiveObject> LastFocused;
            uint8_t unknown030[0x30];
        };

        // src: PDB 1.10.155 (NotifyListeners)
        class KeyboardState
        {
        public:
            void NotifyListeners(InteractiveObject* character, const EventId& id, int keyMask) const;

            uint8_t unknown000[0x688];
        };

        // src: PDB 1.10.155 (slots)
        class StateBag
        {
        public:
            virtual StateBag* GetStateBagImpl() const;
            virtual ~StateBag();
        };

        // src: PDB 1.10.155 (bases)
        class Movie : public RefCountImpl, public StateBag
        {
        public:
            uint8_t unknown018[0x8];
        };

        // src: PDB 1.10.155 (base, members, LevelInfo, GetKeyboardState, GetFocusGroup, IsDisableFocusKeys)
        class MovieImpl : public Movie
        {
        public:
            struct LevelInfo
            {
                int Level;
                Ptr<InteractiveObject> pSprite;
            };

            void ProcessKeyboard(const InputEventsQueueEntry* qe, ProcessFocusKeyInfo* focusKeyInfo);
            void ProcessFocusKey(Event::EventType event, const InputEventsQueueEntry::KeyEntry& keyEntry,
                                 ProcessFocusKeyInfo* focusKeyInfo);

            KeyboardState* GetKeyboardState(unsigned int keyboardIndex)
            {
                if (keyboardIndex < 1)
                {
                    return &KeyboardStates[keyboardIndex];
                }
                return 0;
            }

            FocusGroupDescr& GetFocusGroup(unsigned int controllerIdx)
            {
                return FocusGroups[FocusGroupIndexes[controllerIdx]];
            }

            bool IsDisableFocusKeys() const { return G_Is3WayFlagTrue<30>(Flags); }

            uint8_t unknown020[0x30];
            InteractiveObject* pMainMovie;
            ArrayLH<LevelInfo, 327, ArrayDefaultPolicy> MovieLevels;
            uint8_t unknown070[0x21c0];
            KeyboardState KeyboardStates[1];
            uint8_t unknown28b8[0x98];
            FocusGroupDescr FocusGroups[16];
            uint8_t unknown2f50[0x4];
            unsigned char FocusGroupIndexes[16];
            uint8_t unknown2f64[0x1c];
            unsigned long Flags;
        };

        void MovieImpl::ProcessKeyboard(const InputEventsQueueEntry* qe, ProcessFocusKeyInfo* focusKeyInfo)
        {
            int keyMask = 0;
            const InputEventsQueueEntry::KeyEntry& key = qe->GetKeyEntry();

            if (key.Code != 0)
            {
                EventId::IdCode code;
                Event::EventType type;
                if (key.KeyIsDown)
                {
                    code = EventId::Event_KeyDown;
                    type = Event::KeyDown;
                }
                else
                {
                    code = EventId::Event_KeyUp;
                    type = Event::KeyUp;
                }

                EventId eventId(static_cast<unsigned char>(code), key.Code, key.AsciiCode, key.WcharCode,
                                key.KeyboardIndex);
                eventId.KeysState = key.KeysState;
                if (!key.AsciiCode)
                {
                    eventId.AsciiCode = eventId.ConvertKeyCodeToAscii();
                }

                for (unsigned int level = static_cast<unsigned int>(MovieLevels.GetSize()); level > 0; --level)
                {
                    MovieLevels[level - 1].pSprite->PropagateKeyEvent(eventId, &keyMask);
                }

                const KeyboardState* keyboard = GetKeyboardState(key.KeyboardIndex);
                keyboard->NotifyListeners(pMainMovie, eventId, keyMask);

                if (!IsDisableFocusKeys())
                {
                    ProcessFocusKey(type, key, focusKeyInfo);
                }
            }
            else if (key.WcharCode != 0)
            {
                FocusGroupDescr& group = GetFocusGroup(key.KeyboardIndex);
                Ptr<InteractiveObject> focused = group.LastFocused;
                if (focused)
                {
                    focused->OnCharEvent(key.WcharCode, key.KeyboardIndex);
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_MovieImpl_ProcessKeyboard

// @f4 0x1421060e0  Scaleform/gfx/GFx_PlayerImpl.cpp:863
namespace ns_Scaleform_GFx_MovieImpl_ProcessLoadQueue {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.cpp, MovieImpl::ProcessLoadQueue
// src: PC_PDB_2019 0x1421060e0

typedef unsigned int UInt32;
typedef unsigned __int64 UPInt;

namespace Scaleform {

class MemoryHeap {
public:
    virtual void* v00();
    virtual void* v01();
    virtual void* v02();
    virtual void* v03();
    virtual void* v04();
    virtual void* v05();
    virtual void* v06();
    virtual void* v07();
    virtual void* v08();
    virtual void* v09();
    virtual void* Alloc(UPInt size, void* info);
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <class C>
class Ptr {
public:
    C* pObject;
    Ptr() : pObject(0) {}
    Ptr(C& robj) : pObject(&robj) {}
    ~Ptr() { if (pObject) pObject->Release(); }
    operator C*() const { return pObject; }
    C* GetPtr() const { return pObject; }
};

class RefCountImplCore {
public:
    virtual ~RefCountImplCore();
    unsigned RefCount;
};

class RefCountVImpl : public RefCountImplCore {
public:
    void AddRef();
    void Release();
};

namespace GFx {

class LoaderImpl;
class MovieDefBindStates;
class LoadQueueEntry;

class StateBag {
public:
    void* pData;
};

class StateBagImpl : public RefCountImplCore, public StateBag {
};

class LoadStates : public RefCountVImpl {
public:
    char pad[0x80];
    LoadStates(LoaderImpl* ploader, StateBag* pstates, MovieDefBindStates* pbindStates = 0);
    void* operator new(UPInt sz) throw() { return Scaleform_Memory_pGlobalHeap->Alloc(sz, 0); }
};

class LoadQueueEntry {
    friend class MovieImpl;
    LoadQueueEntry* pNext;
public:
    int Type;
    int Method;
    void* URL;
    UInt32 EntryTime;
    bool QuietOpen;
    bool Canceled;
    virtual ~LoadQueueEntry();
};

class MovieImpl;

class LoadQueueEntryMT {
protected:
    friend class MovieImpl;
    LoadQueueEntryMT* pNext;
    LoadQueueEntryMT* pPrev;
    MovieImpl* pMovieImpl;
    LoadQueueEntry* pQueueEntry;
public:
    virtual ~LoadQueueEntryMT();
    virtual bool LoadFinished() = 0;
    virtual bool IsPreloadingFinished() { return true; }
};

class ASMovieRootBase {
public:
    virtual ~ASMovieRootBase();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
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
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void ProcessLoadQueueEntry(LoadQueueEntry* entry, LoadStates* pls);
};

class MovieDefImpl {
public:
    char pad[0x28];
    LoaderImpl* pLoaderImpl;
};

class MovieImpl {
public:
    char pad0[0x18];
    ASMovieRootBase* pASMovieRoot;
    LoadQueueEntry* pLoadQueueHead;
    UInt32 LastLoadQueueEntryCnt;
    char pad1[0x48 - 0x2c];
    MovieDefImpl* pMainMovieDef;
    char pad2[0x80 - 0x50];
    Ptr<StateBagImpl> pStateBag;
    char pad3[0x2f90 - 0x88];
    LoadQueueEntryMT* pLoadQueueMTHead;

    LoaderImpl* GetLoaderImpl() const { return pMainMovieDef->pLoaderImpl; }
    void ProcessLoadQueue();
};

void MovieImpl::ProcessLoadQueue()
{
    UInt32 lastLoadQueueEntryCnt = LastLoadQueueEntryCnt;
    while (pLoadQueueHead != 0 && pLoadQueueHead->EntryTime <= lastLoadQueueEntryCnt)
    {
        LoadQueueEntry* pentry = pLoadQueueHead;
        pLoadQueueHead = pentry->pNext;

        Ptr<LoadStates> pls = *new LoadStates(GetLoaderImpl(), pStateBag);

        pASMovieRoot->ProcessLoadQueueEntry(pentry, pls);

        delete pentry;
    }

    LoadQueueEntryMT* pentry = pLoadQueueMTHead;
    while (pentry)
    {
        if (!pentry->IsPreloadingFinished())
            return;
        pentry = pentry->pNext;
    }
    pentry = pLoadQueueMTHead;
    while (pentry)
    {
        if (pentry->LoadFinished())
        {
            LoadQueueEntryMT* next = pentry->pNext;
            if (next)
                next->pPrev = pentry->pPrev;
            if (pentry->pPrev)
                pentry->pPrev->pNext = next;
            if (pLoadQueueMTHead == pentry)
                pLoadQueueMTHead = next;
            delete pentry;
            pentry = next;
        }
        else
        {
            pentry = pentry->pNext;
        }
    }
}

}}
}   // namespace ns_Scaleform_GFx_MovieImpl_ProcessLoadQueue

// @f4 0x142106250  Scaleform/gfx/GFx_PlayerImpl.cpp:2102
namespace ns_Scaleform_GFx_MovieImpl_ProcessMouse {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.cpp, MovieImpl::ProcessMouse
// src: PC_PDB_2019 0x142106250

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
typedef unsigned int   UInt32;

class RefCountNTSImpl {
public:
    virtual ~RefCountNTSImpl();
    mutable int RefCount;
    int  GetRefCount() const { return RefCount;  }
    void AddRef() const { RefCount++; }
    void Release() const;
};

class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    void AddRef();
    void Release();
};

template<class C>
class Ptr {
public:
    C* pObject;
    Ptr() : pObject(0) {}
    Ptr(C* pobj) { if (pobj) pobj->AddRef(); pObject = pobj; }
    Ptr(C& r) : pObject(&r) {}
    Ptr(const Ptr<C>& p) : pObject(p.pObject) { if (pObject) pObject->AddRef(); }
    ~Ptr() { if (pObject) pObject->Release(); }
    C* GetPtr() const { return pObject; }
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
    inline operator Ptr<C>() const
    {
        return Ptr<C>(GetObjectThroughProxy());
    }
private:
    inline C* GetObjectThroughProxy() const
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

namespace Render {

template<class T>
class Point {
public:
    T x, y;
    Point() { }
    Point(T x1, T y1) : x(x1), y(y1) { }
};
typedef Point<float> PointF;

}

namespace GFx {

class InteractiveObject;
class Movie;
class MovieImpl;
class MouseState;
struct ProcessFocusKeyInfo;

template <unsigned mask>
inline bool G_IsFlagSet(unsigned value)
{
    return (value & mask) != 0;
}

template <unsigned shift>
inline int G_Get3WayFlag(unsigned value)
{
    unsigned v = ((value >> shift) & 3);
    return (v == 3) ? -1 : int(v);
}

template <unsigned shift>
inline bool G_Is3WayFlagTrue(unsigned value)
{
    return G_Get3WayFlag<shift>(value) == 1;
}

enum FocusMovedType
{
    GFx_FocusMovedByMouse     = 1,
    GFx_FocusMovedByKeyboard  = 2,
    GFx_FocusMovedByAS        = 3
};

class KeyModifiers
{
public:
    UInt8 States;
    KeyModifiers() : States(0) { }
};

class EventId
{
public:
    enum IdCode
    {
        Event_Invalid,
        Event_MouseMove         = 0x000008,
        Event_MouseDown         = 0x000010,
        Event_MouseUp           = 0x000020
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
    KeyModifiers        KeysState;
    SInt8               MouseWheelDelta;

    EventId(UInt32 id)
        : Id(id), WcharCode(0), KeyCode(0), AsciiCode(0),
        RollOverCnt(0), MouseWheelDelta(0)
    {
        ControllerIndex = -1;
    }
};

class ButtonEventId : public EventId
{
public:
    ButtonEventId(UInt32 id, int mouseIndex = -1, unsigned rollOverCnt = 0, UInt8 buttonId = 0) :
      EventId(id)
      {
          ButtonId    = buttonId;
          MouseIndex  = (SInt8)mouseIndex;
          RollOverCnt = (UInt8)rollOverCnt;
      }
};

class InputEventsQueueEntry
{
public:
    typedef UInt16 ButtonsStateType;
    enum MouseButtonMask { MouseButton_Left = 1 };
    enum MouseButtonFlags
    {
        MouseButton_Released = 0x80,
        MouseButton_Move     = 0x40,
        MouseButton_Wheel    = 0x20
    };
    struct MouseEntry
    {
        float               PosX, PosY;
        ButtonsStateType    ButtonsState;
        SInt8               WheelScrollDelta;
        UInt8               Flags;
        UInt8               MouseIndex;

        Render::PointF GetPosition() const   { return Render::PointF(PosX, PosY); }
        bool IsButtonsStateChanged() const  { return ButtonsState != 0; }
        bool IsAnyButtonPressed() const
        {
            return !(Flags & (MouseButton_Move | MouseButton_Released)) &&
                ButtonsState != 0;
        }
        bool IsLeftButton() const     { return (ButtonsState & MouseButton_Left) != 0; }
        bool IsMouseWheel() const     { return (Flags & MouseButton_Wheel) != 0; }
    };
    int        t;
    int        pad;
    MouseEntry Mouse;
    const MouseEntry& GetMouseEntry() const { return Mouse; }
};

class MouseState
{
public:
    void UpdateState(const InputEventsQueueEntry&);
    void SetTopmostEntity(InteractiveObject* pch);
    bool IsMouseMoved() const  { return MouseMoved; }
    unsigned GetButtonsState() const { return CurButtonsState; }

    char        pad0[0x30];
    unsigned    CurButtonsState;
    unsigned    PrevButtonsState;
    Render::PointF LastPosition;
    unsigned    mPresetCursorType;
    unsigned    CursorType;
    int         WheelDelta;
    bool        TopmostEntityIsNull           :1;
    bool        PrevTopmostEntityWasNull      :1;
    bool        MouseInsideEntityLast         :1;
    bool        MouseMoved                    :1;
    bool        Activated                     :1;
};

class InteractiveObject : public RefCountNTSImpl
{
public:
    virtual void i01(); virtual void i02(); virtual void i03(); virtual void i04(); virtual void i05(); virtual void i06(); virtual void i07(); virtual void i08(); virtual void i09(); virtual void i10(); virtual void i11(); virtual void i12(); virtual void i13(); virtual void i14(); virtual void i15(); virtual void i16(); virtual void i17(); virtual void i18(); virtual void i19(); virtual void i20(); virtual void i21(); virtual void i22(); virtual void i23(); virtual void i24(); virtual void i25(); virtual void i26(); virtual void i27(); virtual void i28(); virtual void i29(); virtual void i30(); virtual void i31(); virtual void i32(); virtual void i33(); virtual void i34(); virtual void i35(); virtual void i36(); virtual void i37(); virtual void i38(); virtual void i39(); virtual void i40(); virtual void i41(); virtual void i42(); virtual void i43(); virtual void i44(); virtual void i45(); virtual void i46(); virtual void i47(); virtual void i48(); virtual void i49(); virtual void i50(); virtual void i51(); virtual void i52(); virtual void i53(); virtual void i54(); virtual void i55(); virtual void i56(); virtual void i57(); virtual void i58(); virtual void i59(); virtual void i60(); virtual void i61(); virtual void i62(); virtual void i63(); virtual void i64(); virtual void i65(); virtual void i66(); virtual void i67(); virtual void i68(); virtual void i69(); virtual void i70(); virtual void i71(); virtual void i72(); virtual void i73(); virtual void i74(); virtual void i75(); virtual void i76(); virtual void i77(); virtual void i78(); virtual void i79(); virtual void i80(); virtual void i81(); virtual void i82(); virtual void i83(); virtual void i84(); virtual void i85(); virtual void i86(); virtual void i87(); virtual void i88(); virtual void i89(); virtual void i90(); virtual void i91(); virtual void i92(); virtual void i93(); virtual void i94(); virtual void i95(); virtual void i96(); virtual void i97();
    virtual void OnMouseWheelEvent(int delta);
    virtual void PropagateMouseEvent(const EventId& id);
    void DoMouseDrag(unsigned mouseIndex);
};

class IMEManagerBase : public RefCountVImpl
{
public:
    virtual void m01(); virtual void m02(); virtual void m03(); virtual void m04(); virtual void m05(); virtual void m06(); virtual void m07(); virtual void m08(); virtual void m09(); virtual void m10(); virtual void m11(); virtual void m12(); virtual void m13(); virtual void m14(); virtual void m15(); virtual void m16(); virtual void m17(); virtual void m18(); virtual void m19(); virtual void m20(); virtual void m21(); virtual void m22(); virtual void m23(); virtual void m24(); virtual void m25(); virtual void m26(); virtual void m27(); virtual void m28(); virtual void m29();
    virtual bool IsMovieActive(Movie* pmovie) const;
    void OnMouseDown(Movie* pmovie, int buttonsState, InteractiveObject* ptopmost);
    void OnMouseUp(Movie* pmovie, int buttonsState, InteractiveObject* ptopmost);
};

class State : public RefCountVImpl
{
};

class StateBag
{
public:
    virtual StateBag* GetStateBagImpl() const;
    virtual ~StateBag();
    virtual void SetState(int state, State* pstate);
    virtual State* GetStateAddRef(int state) const;
    Ptr<IMEManagerBase> GetIMEManager() const
    {
        return *(IMEManagerBase*) GetStateAddRef(0x1b);
    }
};

class Movie
{
public:
    virtual ~Movie();
    char pad[8];
};

class ASMovieRootBase
{
public:
    virtual ~ASMovieRootBase();
    virtual void a01(); virtual void a02(); virtual void a03(); virtual void a04(); virtual void a05(); virtual void a06(); virtual void a07(); virtual void a08(); virtual void a09(); virtual void a10(); virtual void a11(); virtual void a12();
    virtual void GenerateMouseEvents(unsigned mouseIndex);
    virtual void b14(); virtual void b15(); virtual void b16(); virtual void b17();
    virtual void NotifyMouseEvent(const InputEventsQueueEntry* qe, const MouseState& ms, int mi);
};

struct DragState
{
    InteractiveObject* pCharacter;
    InteractiveObject* pTopmostEntity;
    char               pad[0x30 - 0x10];
};

struct FocusGroupDescr
{
    mutable WeakPtr<InteractiveObject> LastFocused;
    char                               pad[0x60 - 8];
};

struct LevelInfo
{
    unsigned long long Id;
    InteractiveObject* pSprite;
};

class MovieImpl : public Movie, public StateBag
{
public:
    enum
    {
        Flag_DisableFocusAutoRelByClick = 0x010000,
        Shift_DisableFocusAutoRelease   = 22
    };

    void ProcessMouse(const InputEventsQueueEntry* qe, unsigned long* miceProceededMask, bool avm2);
    InteractiveObject* GetTopMostEntity(const Render::PointF& mousePos, unsigned mouseIndex, bool testAll, const InteractiveObject* ignoreMC = 0);
    void HideFocusRect(unsigned controllerIdx);
    bool QueueSetFocusTo(InteractiveObject* pNewFocus, InteractiveObject* pNewFocusCh, unsigned controllerIdx, FocusMovedType fmt, ProcessFocusKeyInfo* focusKeyInfo = 0);

    bool IsDisableFocusAutoRelease() const { return G_Is3WayFlagTrue<Shift_DisableFocusAutoRelease>(Flags); }
    bool IsDisableFocusAutoReleaseByMouseClick() const { return G_IsFlagSet<Flag_DisableFocusAutoRelByClick>(Flags); }
    InteractiveObject* GetDraggingCharacter(unsigned mouseIndex) { return CurrentDragStates[mouseIndex].pCharacter; }
    FocusGroupDescr& GetFocusGroup(unsigned controllerIdx) { return FocusGroups[FocusGroupIndexes[controllerIdx]]; }

    ASMovieRootBase* pASMovieRoot;
private:
    void CheckMouseCursorType(unsigned mouseIndex, InteractiveObject* ptopMouseCharacter);
public:
    char             pad0[0x58 - 0x20];
    LevelInfo*       MovieLevelsData;
    unsigned long long MovieLevelsSize;
    char             pad1[0x21d0 - 0x68];
    MouseState       mMouseState[1];
    char             pad2[0x28c8 - 0x2220];
    DragState        CurrentDragStates[1];
    char             pad3[0x2978 - 0x28f8];
    FocusGroupDescr  FocusGroups[1];
    char             pad4[0x2f54 - 0x29d8];
    UByte            FocusGroupIndexes[1];
    char             pad5[0x2f80 - 0x2f55];
    unsigned         Flags;
};

void MovieImpl::ProcessMouse(const InputEventsQueueEntry* qe, unsigned long* miceProceededMask, bool avm2)
{
    *miceProceededMask |= (1 << qe->GetMouseEntry().MouseIndex);

    unsigned mi = qe->GetMouseEntry().MouseIndex;
    mMouseState[mi].UpdateState(*qe);

    Ptr<InteractiveObject> ptopMouseCharacter =
        GetTopMostEntity(qe->GetMouseEntry().GetPosition(), mi, avm2);
    mMouseState[mi].SetTopmostEntity(ptopMouseCharacter);

    if (GetDraggingCharacter(mi))
    {
        GetDraggingCharacter(mi)->DoMouseDrag(mi);
    }

    unsigned buttonsState = mMouseState[mi].GetButtonsState();
    if (qe->GetMouseEntry().IsButtonsStateChanged())
    {
        Ptr<IMEManagerBase> pIMEManager = GetIMEManager();
        if (pIMEManager && pIMEManager->IsMovieActive(this))
        {
            if (qe->GetMouseEntry().IsAnyButtonPressed())
                pIMEManager->OnMouseDown(this, buttonsState, ptopMouseCharacter);
            else
                pIMEManager->OnMouseUp(this, buttonsState, ptopMouseCharacter);
        }
    }

    EventId::IdCode buttonEvent = EventId::Event_Invalid;
    if (qe->GetMouseEntry().IsButtonsStateChanged() && qe->GetMouseEntry().IsLeftButton())
    {
        buttonEvent = (qe->GetMouseEntry().IsAnyButtonPressed()) ?
            EventId::Event_MouseDown : EventId::Event_MouseUp;
    }

    for (unsigned movieIndex = (unsigned)MovieLevelsSize; movieIndex > 0; movieIndex--)
    {
        InteractiveObject* pmovie = MovieLevelsData[movieIndex-1].pSprite;
        ButtonEventId evt(buttonEvent, mi);
        evt.MouseWheelDelta = qe->GetMouseEntry().WheelScrollDelta;

        if (buttonEvent != EventId::Event_Invalid)
            pmovie->PropagateMouseEvent(ButtonEventId(buttonEvent, mi));
        if (mMouseState[mi].IsMouseMoved())
        {
            pmovie->PropagateMouseEvent(ButtonEventId(EventId::Event_MouseMove, mi));
        }
    }
    if ((!IsDisableFocusAutoReleaseByMouseClick() && qe->GetMouseEntry().IsButtonsStateChanged()) ||
        (!IsDisableFocusAutoRelease() && mMouseState[mi].IsMouseMoved()))
    {
        HideFocusRect(mi);
    }

    if (qe->GetMouseEntry().IsMouseWheel())
    {
        if (ptopMouseCharacter)
            ptopMouseCharacter->OnMouseWheelEvent(qe->GetMouseEntry().WheelScrollDelta);
    }

    pASMovieRoot->NotifyMouseEvent(qe, mMouseState[mi], mi);

    CheckMouseCursorType(mi, ptopMouseCharacter);

    if (qe->GetMouseEntry().IsAnyButtonPressed() && qe->GetMouseEntry().IsLeftButton())
    {
        Ptr<InteractiveObject> curFocused = GetFocusGroup(mi).LastFocused;
        if (ptopMouseCharacter != curFocused)
        {
            QueueSetFocusTo(ptopMouseCharacter, ptopMouseCharacter, mi, GFx_FocusMovedByMouse);
        }
    }

    pASMovieRoot->GenerateMouseEvents(mi);
}

}}
}   // namespace ns_Scaleform_GFx_MovieImpl_ProcessMouse

// @f4 0x142106bd0  Scaleform/gfx/GFx_PlayerImpl.cpp:4546
namespace ns_Scaleform_GFx_MovieImpl_QueueSetFocusTo {
// src: PC_PDB_2019 0x142106bd0 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, virtual slots, enum values, helpers)
namespace Scaleform
{
    class SysAllocPaged;
    struct AllocInfo;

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
        virtual void* Realloc(void* old, size_t newSize) = 0;
        virtual void Free(void* memory) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (class)
    class RefCountImpl
    {
    public:
        virtual ~RefCountImpl();

        void Scaleform_RefCountImpl_Release();   // RefCountImpl::Release (src: PDB 1.10.155)

        int RefCount;
    };

    // src: PDB 1.10.155 (members, GetRefCount)
    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

        int GetRefCount() const { return RefCount; }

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

    // src: PDB 1.10.155 (members, IsAlive, Release)
    class WeakPtrProxy
    {
    public:
        bool IsAlive() const { return pObject != 0; }
        void Release()
        {
            if (--RefCount == 0)
            {
                Scaleform_Memory_pGlobalHeap->Free(this);
            }
        }

        int RefCount;
        RefCountWeakSupportImpl* pObject;
    };

    template <class T> class Ptr;
    template <class T> class WeakPtr;

    template <>
    class Ptr<WeakPtrProxy>
    {
    public:
        operator WeakPtrProxy*() const { return pObject; }
        WeakPtrProxy* operator->() const { return pObject; }
        void Clear()
        {
            if (pObject)
            {
                pObject->Release();
            }
            pObject = 0;
        }

        WeakPtrProxy* pObject;
    };

    namespace GFx
    {
        class Movie;
        class MovieImpl;
        class InteractiveObject;
        struct ProcessFocusKeyInfo;

        // src: PDB 1.10.155 (enum)
        enum FocusMovedType
        {
            GFx_FocusMovedByMouse = 0
        };

        // src: PDB 1.10.155 (members, State_IMEManager)
        class State : public RefCountImpl
        {
        public:
            enum StateType
            {
                State_IMEManager = 0x1b
            };

            StateType SType;
        };

        class ASIMEManager;
        class IMEManagerBase;
    }

    template <>
    class Ptr<GFx::ASIMEManager>
    {
    public:
        operator GFx::ASIMEManager*() const { return pObject; }
        GFx::ASIMEManager* operator->() const { return pObject; }

        GFx::ASIMEManager* pObject;
    };

    template <>
    class Ptr<GFx::IMEManagerBase>
    {
    public:
        Ptr(GFx::IMEManagerBase& obj) : pObject(&obj) {}
        ~Ptr();

        operator GFx::IMEManagerBase*() const { return pObject; }
        GFx::IMEManagerBase* operator->() const { return pObject; }

        GFx::IMEManagerBase* pObject;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (slots)
        class ASIMEManager : public RefCountImpl
        {
        public:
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
            virtual InteractiveObject* HandleFocus(Movie* movie, InteractiveObject* oldFocus,
                                                   InteractiveObject* newFocus, InteractiveObject* topMost);
        };

        // src: PDB 1.10.155 (base, member, HandleFocus)
        class IMEManagerBase : public State
        {
        public:
            InteractiveObject* HandleFocus(Movie* movie, InteractiveObject* oldFocus, InteractiveObject* newFocus,
                                           InteractiveObject* topMost)
            {
                if (pASIMEManager)
                {
                    return pASIMEManager->HandleFocus(movie, oldFocus, newFocus, topMost);
                }
                return newFocus;
            }

            Ptr<ASIMEManager> pASIMEManager;
        };
    }

    inline Ptr<GFx::IMEManagerBase>::~Ptr()
    {
        if (pObject)
        {
            pObject->Scaleform_RefCountImpl_Release();
        }
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (base, members, GetParent, slots)
        class InteractiveObject : public RefCountWeakSupportImpl
        {
        public:
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknownVirtual018();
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
            virtual void unknown270();
            virtual void unknown278();
            virtual void unknown280();
            virtual void unknown288();
            virtual void unknown290();
            virtual void unknown298();
            virtual void unknown2a0();
            virtual void unknown2a8();
            virtual void unknown2b0();
            virtual void unknown2b8();
            virtual void unknown2c0();
            virtual bool IsFocusEnabled(FocusMovedType fmt) const;
            virtual void unknown2d0();
            virtual void OnGettingKeyboardFocus(unsigned int controllerIdx, FocusMovedType fmt);
            virtual bool OnLosingKeyboardFocus(InteractiveObject* newFocus, unsigned int controllerIdx,
                                               FocusMovedType fmt);

            InteractiveObject* GetParent() const { return pParent; }

            uint8_t unknown018[0x20];
            InteractiveObject* pParent;
        };
    }

    template <>
    class Ptr<GFx::InteractiveObject>
    {
    public:
        Ptr(GFx::InteractiveObject* p)
        {
            if (p)
            {
                p->AddRef();
            }
            pObject = p;
        }
        Ptr(const Ptr& other) : pObject(other.pObject)
        {
            if (pObject)
            {
                pObject->AddRef();
            }
        }
        ~Ptr()
        {
            if (pObject)
            {
                pObject->Release();
            }
        }

        operator GFx::InteractiveObject*() const { return pObject; }
        GFx::InteractiveObject* operator->() const { return pObject; }

        GFx::InteractiveObject* pObject;
    };

    // src: PDB 1.10.155 (member, conversion to Ptr, GetObjectThroughProxy)
    template <>
    class WeakPtr<GFx::InteractiveObject>
    {
    public:
        operator Ptr<GFx::InteractiveObject>() const { return Ptr<GFx::InteractiveObject>(GetObjectThroughProxy()); }

    private:
        GFx::InteractiveObject* GetObjectThroughProxy() const
        {
            GFx::InteractiveObject* object = 0;
            if (pProxy)
            {
                if (pProxy->IsAlive())
                {
                    object = static_cast<GFx::InteractiveObject*>(pProxy->pObject);
                    if (object->GetRefCount() == 0)
                    {
                        object = 0;
                    }
                }
                else
                {
                    pProxy.Clear();
                }
            }
            return object;
        }

    public:
        mutable Ptr<WeakPtrProxy> pProxy;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (members)
        struct FocusGroupDescr
        {
            uint8_t unknown000[0x28];
            WeakPtr<InteractiveObject> LastFocused;
            uint8_t unknown030[0x30];
        };

        // src: PDB 1.10.155 (slots)
        class ASMovieRootBase : public RefCountImpl
        {
        public:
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
            virtual void NotifyQueueSetFocus(InteractiveObject* ch, unsigned int controllerIdx, FocusMovedType fmt) = 0;
            virtual void unknown0a8() = 0;
            virtual bool NotifyOnFocusChange(InteractiveObject* oldFocus, InteractiveObject* newFocus,
                                             unsigned int controllerIdx, FocusMovedType fmt,
                                             ProcessFocusKeyInfo* pfocusKeyInfo) = 0;
        };
    }

    template <>
    class Ptr<GFx::ASMovieRootBase>
    {
    public:
        GFx::ASMovieRootBase* operator->() const { return pObject; }

        GFx::ASMovieRootBase* pObject;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (slots, GetIMEManager)
        class StateBag
        {
        public:
            virtual StateBag* GetStateBagImpl() const;
            virtual ~StateBag();
            virtual void SetState(State::StateType state, State* pstate);
            virtual State* GetStateAddRef(State::StateType state) const;

            Ptr<IMEManagerBase> GetIMEManager() const
            {
                return *static_cast<IMEManagerBase*>(GetStateAddRef(State::State_IMEManager));
            }
        };

        // src: PDB 1.10.155 (bases, member)
        class Movie : public RefCountImpl, public StateBag
        {
        public:
            Ptr<ASMovieRootBase> pASMovieRoot;
        };

        // src: PDB 1.10.155 (base, members, GetFocusGroup)
        class MovieImpl : public Movie
        {
        public:
            bool QueueSetFocusTo(InteractiveObject* ch, InteractiveObject* ptopMostCh, unsigned int controllerIdx,
                                 FocusMovedType fmt, ProcessFocusKeyInfo* pfocusKeyInfo);

            FocusGroupDescr& GetFocusGroup(unsigned int controllerIdx)
            {
                return FocusGroups[FocusGroupIndexes[controllerIdx]];
            }

            uint8_t unknown020[0x2930];
            FocusGroupDescr FocusGroups[16];
            unsigned int FocusGroupsCnt;
            unsigned char FocusGroupIndexes[16];
            bool FocusRectChanged;
        };

        bool MovieImpl::QueueSetFocusTo(InteractiveObject* ch, InteractiveObject* ptopMostCh, unsigned int controllerIdx,
                                        FocusMovedType fmt, ProcessFocusKeyInfo* pfocusKeyInfo)
        {
            FocusGroupDescr& group = GetFocusGroup(controllerIdx);
            Ptr<InteractiveObject> current = group.LastFocused;
            if (current == ch)
            {
                return false;
            }

            FocusRectChanged = true;

            Ptr<IMEManagerBase> imeManager = GetIMEManager();
            if (imeManager)
            {
                ch = imeManager->HandleFocus(this, current, ch, ptopMostCh);
                if (current == ch)
                {
                    return false;
                }
            }

            if (!pASMovieRoot->NotifyOnFocusChange(current, ch, controllerIdx, fmt, pfocusKeyInfo))
            {
                return false;
            }

            if (ch && !ch->IsFocusEnabled(fmt))
            {
                ch = 0;
            }

            if (current && current->GetParent())
            {
                if (!current->OnLosingKeyboardFocus(ch, controllerIdx, fmt))
                {
                    return false;
                }
            }

            if (ch)
            {
                ch->OnGettingKeyboardFocus(controllerIdx, fmt);
            }

            pASMovieRoot->NotifyQueueSetFocus(ch, controllerIdx, fmt);
            return true;
        }
    }
}
}   // namespace ns_Scaleform_GFx_MovieImpl_QueueSetFocusTo

// @f4 0x142106e10  Scaleform/gfx/GFx_PlayerImpl.cpp:5101
namespace ns_Scaleform_GFx_MovieImpl_ReadTextData {
// src: PC_PDB_2019 0x142106e10 (function name, class names)
// src: PDB 1.10.155 (member, parameter and local names, layouts, virtual slots, enum values, helper names)
namespace Scaleform
{
    class SysAllocPaged;
    struct AllocInfo;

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
        virtual void* Alloc(size_t size, const AllocInfo* info = 0) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info = 0) = 0;
        virtual void* Realloc(void* old, size_t newSize) = 0;
        virtual void Free(void* memory) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (class and its first slots)
    class File
    {
    public:
        virtual ~File();
        virtual const char* GetFilePath() = 0;
        virtual bool IsValid() = 0;
        virtual bool IsWritable() = 0;
        virtual int Tell() = 0;
        virtual __int64 LTell() = 0;
        virtual int GetLength() = 0;
        virtual __int64 LGetLength() = 0;
        virtual int GetErrorCode() = 0;
        virtual int Write(const unsigned char* source, int count) = 0;
        virtual int Read(unsigned char* target, int count) = 0;
    };

    // src: PDB 1.10.155 (members, HeapType, constructor, destructor, operator=, AppendString, GetData, ToCStr, GetSize)
    class String
    {
    public:
        enum HeapType
        {
            HT_Global = 0,
            HT_Local = 1,
            HT_Dynamic = 2,
            HT_Mask = 3
        };

        struct DataDesc
        {
            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                {
                    Scaleform_Memory_pGlobalHeap->Free(this);
                }
            }

            unsigned __int64 Size;
            long RefCount;
            char Data[1];
        };

        String();
        ~String() { GetData()->Release(); }
        void operator=(const String& src);

        void AppendString(const wchar_t* text, __int64 length);
        void AppendString(const char* text, __int64 length);

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~(unsigned __int64)HT_Mask); }
        const char* ToCStr() const { return GetData()->Data; }
        // the top bit of Size is a flag, not part of the length
        unsigned __int64 GetSize() const { return GetData()->Size & 0x7fffffffffffffff; }

        unsigned __int64 HeapTypeBits;
    };

    namespace GFx
    {
        namespace ASUtils
        {
            void Unescape(const char* text, unsigned __int64 length, String* result);
        }

        // two-byte text units in this machine's byte order (a little-endian machine)
        inline unsigned short LittleEndianUnit(unsigned short unit)
        {
            return unit;
        }

        inline unsigned short BigEndianUnit(unsigned short unit)
        {
            return static_cast<unsigned short>((unit << 8) | (unit >> 8));
        }

        // src: PDB 1.10.155 (ReadTextData)
        class MovieImpl
        {
        public:
            static bool ReadTextData(String* pdata, File* pfile, int* pfileLen, bool urlEncoded);
        };

        bool MovieImpl::ReadTextData(String* pdata, File* pfile, int* pfileLen, bool urlEncoded)
        {
            if ((*pfileLen = pfile->GetLength()) == 0)
            {
                return false;
            }

            String str;
            unsigned char* bytes = static_cast<unsigned char*>(Scaleform_Memory_pGlobalHeap->Alloc(*pfileLen));
            pfile->Read(bytes, *pfileLen);

            // a byte-order mark picks the encoding; wide text is turned into this machine's order in place
            int length = *pfileLen;
            unsigned short* wide = reinterpret_cast<unsigned short*>(bytes);
            if (wide[0] == 0xfeff)
            {
                wide++;
                length = (*pfileLen / 2) - 1;
                // little-endian text is already in this machine's order: each unit is kept as it is
                for (int i = 0; i < length; i++)
                {
                    wide[i] = LittleEndianUnit(wide[i]);
                }
                str.AppendString(reinterpret_cast<const wchar_t*>(wide), length);
            }
            else if (wide[0] == 0xfffe)
            {
                wide++;
                length = (*pfileLen / 2) - 1;
                // big-endian text: the two bytes of each unit change places
                for (int i = 0; i < length; i++)
                {
                    wide[i] = BigEndianUnit(wide[i]);
                }
                str.AppendString(reinterpret_cast<const wchar_t*>(wide), length);
            }
            else if (*pfileLen > 2 && bytes[0] == 0xef && bytes[1] == 0xbb && bytes[2] == 0xbf)
            {
                length -= 3;
                str.AppendString(reinterpret_cast<const char*>(bytes + 3), length);
            }
            else
            {
                str.AppendString(reinterpret_cast<const char*>(bytes), length);
            }

            if (urlEncoded)
            {
                ASUtils::Unescape(str.ToCStr(), str.GetSize(), pdata);
            }
            else
            {
                *pdata = str;
            }

            Scaleform_Memory_pGlobalHeap->Free(bytes);
            return true;
        }
    }
}
}   // namespace ns_Scaleform_GFx_MovieImpl_ReadTextData

// @f4 0x142106fe0  Scaleform/gfx/GFx_PlayerImpl.cpp:5619
namespace ns_Scaleform_GFx_MovieImpl_RegisterAccelerometer {
// RefCountImpl::Release.  src: traced callee 0x14210ec90
extern "C" void Scaleform_RefCountImpl_Release(void* apObject);

namespace Scaleform {

// The accelerometer state interface.  src: reasoned from the v-table slots
// (slot 0 = deleting dtor, +0x08 Register, +0x10 Unregister, +0x18 ?, +0x20
// IsAccelerometerSupported)
class State {
public:
    virtual ~State();                                 // slot 0

    virtual bool RegisterAccelerometer(int aiId);     // v-table +0x08
    virtual bool UnregisterAccelerometer(int aiId);   // v-table +0x10
    virtual void Unk18();                             // v-table +0x18
    virtual bool IsAccelerometerSupported();          // v-table +0x20
};

// The intrusive smart pointer.  src: Scaleform::Ptr
template <class T>
class Ptr {
public:
    T* pObject;   // +0x00

    Ptr(T* apObject = 0) : pObject(apObject) {}
    ~Ptr()
    {
        if (pObject)
            Scaleform_RefCountImpl_Release(pObject);
    }

    T* operator->() const { return pObject; }
};

// src: reasoned from the v-table slot used here
class StateBag {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual State* GetState(int aeState);   // v-table +0x18
};

// src: PC_PDB_2019 (Scaleform::GFX::Movie)
class Movie {
public:
    virtual void Unk00();
    uint8_t m_pad008[8];   // to +0x10
};

// src: PC_PDB_2019 0x142106fe0 (Scaleform::GFX::MovieImpl)
class MovieImpl : public Movie, public StateBag {
public:
    bool RegisterAccelerometer(int accelerometerId);
};

}

// Registers an accelerometer with the movie's accelerometer state.
//
// The Ptr destructor makes this an /EHsc-less build (the target has no C++
// exception frame), so the checker takes its no-/EHsc pass.  The positive
// guard (`if (pState) return ...; return false;`) is what puts the false-return
// block after the epilogue — `if (!pState) return false;` inlines it and shifts
// every later target.
bool Scaleform::MovieImpl::RegisterAccelerometer(int accelerometerId)
{
    Ptr<State> pState = GetState(10);
    if (pState.pObject)
        return pState->RegisterAccelerometer(accelerometerId);

    return false;
}
}   // namespace ns_Scaleform_GFx_MovieImpl_RegisterAccelerometer

// @f4 0x142107040  Scaleform/gfx/GFx_PlayerImpl.cpp:5786
namespace ns_Scaleform_GFx_MovieImpl_RegisterFont {
// src: PC_PDB_2019 0x142107040 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (Construct)
    template <class T>
    struct ConstructorMov
    {
        static void Construct(void* place, const T& source) { ::new (place) T(source); }
    };

    // src: PDB 1.10.155 (bases)
    template <class T, int Id>
    struct AllocatorLH : public ConstructorMov<T>
    {
    };

    // src: PDB 1.10.155 (members, ResizeNoConstruct)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        void ResizeNoConstruct(const void* heapAddr, unsigned __int64 newSize);

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, PushBack)
    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
        void PushBack(const T& value)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            Allocation::Construct(this->Data + this->Size - 1, value);
        }
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, operator[], PushBack)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        T& operator[](unsigned __int64 index) { return Data.Data[index]; }
        void PushBack(const T& value) { Data.PushBack(value); }

        ArrayData<T, Allocation, Sizing> Data;
    };

    template <class T, int Id, class Sizing>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Id>, Sizing> >
    {
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (AddRef, Release)
        class Resource
        {
        public:
            void AddRef();
            void Release();
        };

        class MovieDef : public Resource
        {
        };

        class FontResource : public Resource
        {
        };
    }

    template <class T> class Ptr;

    template <>
    class Ptr<GFx::MovieDef>
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(const Ptr& other)
        {
            if (other.pObject)
            {
                other.pObject->AddRef();
            }
            pObject = other.pObject;
        }
        ~Ptr()
        {
            if (pObject)
            {
                pObject->Release();
            }
        }

        Ptr& operator=(GFx::MovieDef* p)
        {
            if (p)
            {
                p->AddRef();
            }
            if (pObject)
            {
                pObject->Release();
            }
            pObject = p;
            return *this;
        }

        operator GFx::MovieDef*() const { return pObject; }

        GFx::MovieDef* pObject;
    };

    template <>
    class Ptr<GFx::FontResource>
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(const Ptr& other)
        {
            if (other.pObject)
            {
                other.pObject->AddRef();
            }
            pObject = other.pObject;
        }
        ~Ptr()
        {
            if (pObject)
            {
                pObject->Release();
            }
        }

        Ptr& operator=(GFx::FontResource* p)
        {
            if (p)
            {
                p->AddRef();
            }
            if (pObject)
            {
                pObject->Release();
            }
            pObject = p;
            return *this;
        }

        operator GFx::FontResource*() const { return pObject; }

        GFx::FontResource* pObject;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (header helper G_SetFlag)
        template <unsigned long Mask> void G_SetFlag(unsigned long& flags, bool state);

        template <>
        inline void G_SetFlag<2>(unsigned long& flags, bool state)
        {
            if (state)
            {
                flags |= 2;
            }
            else
            {
                flags &= ~2;
            }
        }

        // src: PDB 1.10.155 (members, FontDesc, SetRegisteredFontsChanged)
        class MovieImpl
        {
        public:
            struct FontDesc
            {
                Ptr<MovieDef> pMovieDef;
                Ptr<FontResource> pFont;
            };

            bool RegisterFont(MovieDef* md, FontResource* fontRes);

            void SetRegisteredFontsChanged(bool changed) { G_SetFlag<2>(Flags2, changed); }

            uint8_t unknown000[0x2f84];
            unsigned long Flags2;
            uint8_t unknown2f88[0x10];
            ArrayLH<FontDesc, 2, ArrayDefaultPolicy> RegisteredFonts;
        };

        bool MovieImpl::RegisterFont(MovieDef* md, FontResource* fontRes)
        {
            for (unsigned __int64 i = 0, count = RegisteredFonts.GetSize(); i < count; ++i)
            {
                if (RegisteredFonts[i].pFont == fontRes && RegisteredFonts[i].pMovieDef == md)
                {
                    return false;
                }
            }

            FontDesc desc;
            desc.pFont = fontRes;
            desc.pMovieDef = md;
            RegisteredFonts.PushBack(desc);
            SetRegisteredFontsChanged(true);
            return true;
        }
    }
}
}   // namespace ns_Scaleform_GFx_MovieImpl_RegisterFont

// @f4 0x142107150  Scaleform/gfx/GFx_PlayerImpl.cpp:5668
namespace ns_Scaleform_GFx_MovieImpl_RegisterGeolocation {
// RefCountImpl::Release.  src: traced callee 0x14210ec90
extern "C" void Scaleform_RefCountImpl_Release(void* apObject);

namespace Scaleform {

// The geolocation/accelerometer state interface.  src: reasoned from the
// v-table slots (slot 0 = deleting dtor, +0x08 Register, +0x10 Unregister,
// +0x18 ?, +0x20 IsAccelerometerSupported)
class State {
public:
    virtual ~State();                                 // slot 0

    virtual bool RegisterAccelerometer(int aiId);     // v-table +0x08
    virtual bool UnregisterAccelerometer(int aiId);   // v-table +0x10
    virtual void Unk18();                             // v-table +0x18
    virtual bool IsAccelerometerSupported();          // v-table +0x20
};

// The intrusive smart pointer.  src: Scaleform::Ptr
template <class T>
class Ptr {
public:
    T* pObject;   // +0x00

    Ptr(T* apObject = 0) : pObject(apObject) {}
    ~Ptr()
    {
        if (pObject)
            Scaleform_RefCountImpl_Release(pObject);
    }

    T* operator->() const { return pObject; }
};

// src: reasoned from the v-table slot used here
class StateBag {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual State* GetState(int aeState);   // v-table +0x18
};

// src: PC_PDB_2019 (Scaleform::GFX::Movie)
class Movie {
public:
    virtual void Unk00();
    uint8_t m_pad008[8];   // to +0x10
};

// src: PC_PDB_2019 0x142107150 (Scaleform::GFX::MovieImpl)
class MovieImpl : public Movie, public StateBag {
public:
    bool RegisterGeolocation(int geolocationId);
};

}

// Registers a geolocation with the movie's state object.  The state type is
// 11 (the accelerometer siblings use 10); the register slot is +0x08.
// The Ptr destructor makes this an /EHsc-less build, and the positive guard
// keeps the false-return block after the epilogue.
bool Scaleform::MovieImpl::RegisterGeolocation(int geolocationId)
{
    Ptr<State> pState = GetState(11);
    if (pState.pObject)
        return pState->RegisterAccelerometer(geolocationId);

    return false;
}
}   // namespace ns_Scaleform_GFx_MovieImpl_RegisterGeolocation

// @f4 0x1421077e0  Scaleform/gfx/GFx_PlayerImpl.cpp:5747
namespace ns_Scaleform_GFx_MovieImpl_RemoveIndirectTransformPair {
// src: PC_PDB_2019 0x1421077e0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Id>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (members)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, operator[], RemoveAt)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        T& operator[](unsigned __int64 index) { return Data.Data[index]; }
        void RemoveAt(unsigned __int64 index);

        ArrayData<T, Allocation, Sizing> Data;
    };

    template <class T, int Id, class Sizing>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Id>, Sizing> >
    {
    };

    // src: PDB 1.10.155 (slot 0, member, AddRef, Release)
    class RefCountNTSImpl
    {
    public:
        virtual ~RefCountNTSImpl();

        void AddRef() const { RefCount++; }
        void Release() const;

        mutable int RefCount;
    };

    // src: PDB 1.10.155 (member, constructors, destructor, operator==)
    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(const Ptr& src)
        {
            if (src.pObject)
            {
                src.pObject->AddRef();
            }
            pObject = src.pObject;
        }
        ~Ptr()
        {
            if (pObject)
            {
                pObject->Release();
            }
        }

        bool operator==(T* p) const { return pObject == p; }

        T* pObject;
    };

    namespace Render
    {
        namespace ContextImpl
        {
            // src: PDB 1.10.155 (member, AddRef, Release, destroyHelper)
            class Entry
            {
            public:
                void AddRef() { ++RefCount; }
                void Release()
                {
                    if (--RefCount == 0)
                    {
                        destroyHelper();
                    }
                }

                uint8_t unknown000[0x8];
                unsigned __int64 RefCount;

            protected:
                void destroyHelper();
            };
        }

        // src: PDB 1.10.155 (base)
        class TreeNode : public ContextImpl::Entry
        {
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (base)
        class DisplayObjectBase : public RefCountNTSImpl
        {
        };

        class DisplayObjContainer : public DisplayObjectBase
        {
        };

        // src: PDB 1.10.155 (IndirectTransPair with its members and constructor, member, RemoveIndirectTransformPair)
        class MovieImpl
        {
        public:
            struct IndirectTransPair
            {
                IndirectTransPair() : OrigParentDepth(-1) {}

                Ptr<Render::TreeNode> TransformParent;
                Ptr<DisplayObjectBase> Obj;
                Ptr<DisplayObjContainer> OriginalParent;
                int OrigParentDepth;
            };

            IndirectTransPair RemoveIndirectTransformPair(DisplayObjectBase* obj);

            uint8_t unknown000[0x3128];
            ArrayLH<IndirectTransPair, 2, ArrayDefaultPolicy> IndirectTransformPairs;
        };

        MovieImpl::IndirectTransPair MovieImpl::RemoveIndirectTransformPair(DisplayObjectBase* obj)
        {
            // hands back the pair of the object and drops it from the list; an empty pair when there is none
            for (unsigned __int64 index = 0, count = IndirectTransformPairs.GetSize(); index < count; ++index)
            {
                if (IndirectTransformPairs[index].Obj == obj)
                {
                    IndirectTransPair pair = IndirectTransformPairs[index];
                    IndirectTransformPairs.RemoveAt(index);
                    return pair;
                }
            }
            return IndirectTransPair();
        }
    }
}
}   // namespace ns_Scaleform_GFx_MovieImpl_RemoveIndirectTransformPair

// @f4 0x142108af0  Scaleform/gfx/GFx_PlayerImpl.cpp:3489
namespace ns_Scaleform_GFx_MovieImpl_Restart {
// src: PC_PDB_2019 0x142108af0 (function name, parameter name)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; the gaps and virtual slots are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class, the key modifier states of an event)
    class KeyModifiers
    {
    public:
        KeyModifiers() : States(0) {}

        unsigned char States;
    };

    // src: PDB 1.10.155 (class, the reference count core: the count at 0x8)
    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    // src: PDB 1.10.155 (class, the reference count base: AddRef and Release are plain members)
    class RefCountImpl : public RefCountImplCore
    {
    public:
        virtual ~RefCountImpl();
        void Release();
    };

    // src: PDB 1.10.155 (class template, the statistics wrapper of the reference count base)
    template <class ParentT, int Tag>
    class RefCountBaseStatImpl : public ParentT
    {
    public:
        virtual ~RefCountBaseStatImpl();
    };

    // src: PDB 1.10.155 (class template, the reference counted base)
    template <class OwnerT, int Tag>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Tag>
    {
    public:
        virtual ~RefCountBase();
    };

    // src: PDB 1.10.155 (class, the heap interface: the virtual Free slot; the earlier slots are the heap's own)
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
        virtual void* Alloc(size_t size, const void* info) = 0;
        virtual void* Realloc(void* p, size_t newSize) = 0;
        virtual void Free(void* p) = 0;
    };

    // The library's global heap pointer has no name in the shared map.
    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

    // The library's Memory class wraps the global heap; its pointer has no name in the shared map.
    class Memory
    {
    public:
        static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };

    // src: PDB 1.10.155 (class template, the base of the library's heap-allocated classes: the delete operator)
    template <int Tag>
    class NewOverrideBase
    {
    public:
        static void operator delete(void* p) { Memory::Free(p); }
    };

    // src: PDB 1.10.155 (class template, the atomic value base: the volatile value)
    template <class T>
    class AtomicValueBase
    {
    public:
        volatile T Value;
    };

    // src: PDB 1.10.155 (class template, the atomic integer)
    template <class T>
    class AtomicInt : public AtomicValueBase<T>
    {
    };

    // src: PDB 1.10.155 (class template, the smart pointer)
    template <class ObjT>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(ObjT& robj) : pObject(&robj) {}
        Ptr(ObjT* pobj) : pObject(pobj)
        {
            if (pobj)
                pobj->AddRef();
        }
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        ObjT* GetPtr() const { return pObject; }
        operator ObjT*() const { return pObject; }
        ObjT* operator->() const { return pObject; }

        ObjT* pObject;
    };

    // src: PDB 1.10.155 (struct, the array policy: the capacity member)
    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

    private:
        size_t Capacity;
    };

    // src: PDB 1.10.155 (class template, the local-heap allocator base: Free goes to the global heap)
    template <int Tag>
    class AllocatorBaseLH
    {
    public:
        static void Free(void* p) { Memory::Free(p); }
    };

    // src: PDB 1.10.155 (class template, construction and destruction of movable objects)
    template <class T>
    class ConstructorMov
    {
    public:
        static void Construct(void* p) { ::new (p) T; }

        static void ConstructArray(void* p, size_t count)
        {
            for (size_t i = 0; i < count; ++i)
                Construct(static_cast<T*>(p) + i);
        }

        static void DestructArray(T* p, size_t count)
        {
            p += count - 1;
            for (size_t i = 0; i < count; ++i, --p)
                p->~T();
        }
    };

    // src: PDB 1.10.155 (struct template, the local-heap allocator of movable objects)
    template <class T, int Tag>
    struct AllocatorLH : AllocatorBaseLH<Tag>, ConstructorMov<T>
    {
    };

    // src: PDB 1.10.155 (struct template, the array data base: Data, Size and Policy)
    template <class T, class AllocT, class PolicyT>
    struct ArrayDataBase
    {
        ArrayDataBase() : Data(0), Size(0), Policy() {}

        ~ArrayDataBase()
        {
            AllocT::DestructArray(Data, Size);
            AllocT::Free(Data);
        }

        void ResizeNoConstruct(const void* pheapAddr, size_t newSize);

        T* Data;
        size_t Size;
        PolicyT Policy;
    };

    // src: PDB 1.10.155 (struct template, the general array data: Resize constructs the new elements)
    template <class T, class AllocT, class PolicyT>
    struct ArrayData : ArrayDataBase<T, AllocT, PolicyT>
    {
        typedef ArrayDataBase<T, AllocT, PolicyT> BaseType;

        void Resize(size_t newSize)
        {
            size_t oldSize = this->Size;
            BaseType::ResizeNoConstruct(this, newSize);
            if (newSize > oldSize)
                AllocT::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }
    };

    // src: PDB 1.10.155 (struct template, the array data that copy-constructs from a default value)
    template <class T, class AllocT, class PolicyT>
    struct ArrayDataCC : ArrayDataBase<T, AllocT, PolicyT>
    {
        T DefaultValue;
    };

    // src: PDB 1.10.155 (class template, the resizable array over its data)
    template <class ArrayDataT>
    class ArrayBase
    {
    public:
        size_t GetSize() const { return Data.Size; }
        void Clear() { Data.Resize(0); }

        ArrayDataT Data;
    };

    // src: PDB 1.10.155 (class template, the local-heap array)
    template <class T, int Tag, class PolicyT>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Tag>, PolicyT> >
    {
    };

    // src: PDB 1.10.155 (class template, the default-value array)
    template <class T, int Tag, class PolicyT>
    class ArrayCC : public ArrayBase<ArrayDataCC<T, AllocatorLH<T, Tag>, PolicyT> >
    {
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (flag set helper of the library)
        template <unsigned flagBit, class T>
        inline void G_SetFlag(T& flags, bool state)
        {
            if (state)
                flags |= flagBit;
            else
                flags &= ~flagBit;
        }

        // src: PDB 1.10.155 (3-way flag set helper of the library: two bits at the shift)
        template <unsigned bitShift, class T>
        inline void G_Set3WayFlag(T& value, int state)
        {
            value = (value & (~(3U << bitShift))) | (unsigned)((state & 3) << bitShift);
        }

        // src: PDB 1.10.155 (struct, the string node: the count at 0x18)
        struct ASStringNode
        {
            void ReleaseNode();

            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }

            unsigned char unknown000[0x18];
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        // src: PDB 1.10.155 (class, the holder of the string node)
        class ASStringNodeHolder
        {
        protected:
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, the constant string)
        class ASConstString : protected ASStringNodeHolder
        {
        };

        // src: PDB 1.10.155 (class, the script string: the destructor releases the node)
        class ASString : public ASConstString
        {
        public:
            ~ASString() { pNode->Release(); }
        };

        // src: PDB 1.10.155 (class, the event base: Type and Modifiers)
        class Event : public NewOverrideBase<2>
        {
        public:
            enum EventType
            {
                Unknown = 0,
                DoShowMouse = 0x15,
                DoSetMouseCursor = 0x17
            };

            Event(EventType eventType = Unknown) { Type = eventType; }

            EventType Type;
            KeyModifiers Modifiers;
        };

        // src: PDB 1.10.155 (class, the mouse cursor event)
        class MouseCursorEvent : public Event
        {
        public:
            enum CursorShapeType
            {
                ARROW = 0
            };

            MouseCursorEvent(EventType eventType, unsigned mouseIndex)
                : Event(eventType), mCursorShape(ARROW), MouseIndex(mouseIndex)
            {
            }

            MouseCursorEvent(CursorShapeType cursorShape, unsigned mouseIndex)
                : Event(Event::DoSetMouseCursor), mCursorShape(cursorShape), MouseIndex(mouseIndex)
            {
            }

            unsigned mCursorShape;
            unsigned MouseIndex;
        };

        // src: PDB 1.10.155 (class, the state base: the type code at 0x10)
        class State : public RefCountBase<State, 2>
        {
        public:
            enum StateType
            {
                State_IMEManager = 27
            };

            StateType SType;
        };

        class Movie;

        // src: PDB 1.10.155 (class, the user event handler state: HandleEvent is its first virtual)
        class UserEventHandler : public State
        {
        public:
            virtual void HandleEvent(Movie* pmovie, const Event& event) = 0;
        };

        // src: PDB 1.10.155 (class, the IME manager: IsMovieActive and SetActiveMovie)
        class IMEManagerBase : public State
        {
        public:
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
            virtual void SetActiveMovie(Movie* pmovie);
            virtual bool IsMovieActive(Movie* pmovie) const;
        };

        // src: PDB 1.10.155 (class, the IME candidate list style: heap allocated, plain data of 0x2c bytes)
        class IMECandidateListStyle : public NewOverrideBase<327>
        {
        public:
            unsigned long unknown000[11];
        };

        // src: PDB 1.10.155 (class, the state bag interface: GetStateAddRef is its fourth virtual; GetIMEManager)
        class StateBag
        {
        public:
            virtual StateBag* GetStateBagImpl() const;
            virtual ~StateBag();
            virtual void SetState(State::StateType state, State* pstate);
            virtual State* GetStateAddRef(State::StateType state) const;

            inline Ptr<IMEManagerBase> GetIMEManager() const
            {
                return *(IMEManagerBase*)GetStateAddRef(State::State_IMEManager);
            }
        };

        // src: PDB 1.10.155 (class, the keyboard state of one keyboard: size 0x688)
        class KeyboardState
        {
        public:
            void ResetState();

            unsigned char unknown000[0x688];
        };

        // src: PDB 1.10.155 (class, the mouse state of one mouse: size 0x50)
        class MouseState
        {
        public:
            void ResetState();

            unsigned char unknown000[0x50];
        };

        class ResourceLibBase;

        // src: PDB 1.10.155 (class, the shared resource: Release and AddRef are out of line)
        class Resource
        {
        public:
            virtual ~Resource();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();

            void AddRef();
            void Release();

            AtomicInt<long> RefCount;
            ResourceLibBase* pLib;
        };

        // src: PDB 1.10.155 (class, the movie definition base: a Resource and a StateBag)
        class MovieDef : public Resource, public StateBag
        {
        };

        // src: PDB 1.10.155 (class, the movie definition implementation)
        class MovieDefImpl : public MovieDef
        {
        };

        // src: PDB 1.10.155 (class, the interactive object: GetResourceMovieDef is its 67th virtual)
        class InteractiveObject
        {
        public:
            virtual ~InteractiveObject();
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

            void Release();
        };

        // src: PDB 1.10.155 (class, the script root: ForceCollect, Init and Shutdown are called)
        class ASMovieRootBase : public RefCountBase<ASMovieRootBase, 327>
        {
        public:
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void ForceCollect(unsigned int flags);
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual bool Init(MovieDefImpl* pmovieDef);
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
            virtual void Shutdown();
        };

        // src: PDB 1.10.155 (class, the queued load entry: the next pointer at 0x8)
        class LoadQueueEntry : public NewOverrideBase<327>
        {
        public:
            virtual ~LoadQueueEntry();

            LoadQueueEntry* pNext;
        };

        // src: PDB 1.10.155 (class, the queued threaded load entry: the next pointer at 0x8)
        class LoadQueueEntryMT : public NewOverrideBase<327>
        {
        public:
            virtual ~LoadQueueEntryMT();
            virtual bool LoadFinished() = 0;
            virtual bool IsPreloadingFinished();

            void Cancel();

            LoadQueueEntryMT* pNext;
        };

        // src: PDB 1.10.155 (class, the movie: reference counted base, the state bag base at 0x10, the script root at 0x18)
        class Movie : public RefCountBase<Movie, 327>, public StateBag
        {
        public:
            enum GCFlags
            {
                GCF_Quick = 0,
                GCF_Medium = 1,
                GCF_Full = 2
            };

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
            virtual void Restart(bool advance0);
            virtual float Advance(float deltaT, unsigned frameCatchUpCount = 2, bool capture = true);

            Ptr<ASMovieRootBase> pASMovieRoot;
        };

        // src: PDB 1.10.155 (struct, the return value holder: the character buffer and the string array)
        struct ReturnValueHolder : public NewOverrideBase<323>
        {
            ~ReturnValueHolder()
            {
                if (CharBuffer)
                    Memory::Free(CharBuffer);
            }

            char* CharBuffer;
            unsigned int CharBufferSize;
            ArrayCC<ASString, 323, ArrayDefaultPolicy> StringArray;
            unsigned int StringArrayPos;
        };

        // src: PDB 1.10.155 (class, members MovieLevels, the load queues, the mouse and keyboard states, Flags, Flags2)
        class MovieImpl : public Movie
        {
        public:
            struct LevelInfo
            {
                int Level;
                Ptr<InteractiveObject> pSprite;
            };

            enum
            {
                Flag_OptimizedAdvanceListInvalid = 0x080000,
                Flag2_Restarting = 0x0004,
                Shift_DisableFocusAutoRelease = 22,
                Shift_AlwaysEnableFocusArrowKeys = 24,
                Shift_AlwaysEnableKeyboardPress = 26,
                Shift_DisableFocusRolloverEvent = 28,
                Shift_DisableFocusKeys = 30
            };

            virtual void Restart(bool advance0);

            void ProcessUnloadQueue();
            bool ReleaseLevelMovie(int level);
            void ClearIndirectTransformPairs();
            void ResetFocusStates();

            void InvalidateOptAdvanceList() { G_SetFlag<Flag_OptimizedAdvanceListInvalid>(Flags, true); }

            void ResetMouseState()
            {
                for (unsigned i = 0; i < sizeof(mMouseState) / sizeof(mMouseState[0]); ++i)
                {
                    mMouseState[i].ResetState();
                }
            }

            void ResetKeyboardState()
            {
                for (unsigned i = 0; i < sizeof(KeyboardStates) / sizeof(KeyboardStates[0]); ++i)
                {
                    KeyboardStates[i].ResetState();
                }
            }

            LoadQueueEntry* pLoadQueueHead;
            unsigned char unknown028[0x50 - 0x28];
            InteractiveObject* pMainMovie;
            ArrayLH<LevelInfo, 327, ArrayDefaultPolicy> MovieLevels;
            unsigned char unknown070[0x228 - 0x70];
            Ptr<UserEventHandler> pUserEventHandler;
            unsigned char unknown230[0x21d0 - 0x230];
            MouseState mMouseState[1];
            unsigned int MouseCursorCount;
            unsigned char unknown2224[0x2230 - 0x2224];
            KeyboardState KeyboardStates[1];
            ReturnValueHolder* pRetValHolder;
            unsigned char unknown28c0[0x2f64 - 0x28c0];
            bool FocusRectChanged;
            InteractiveObject* pPlayListHead;
            InteractiveObject* pPlayListOptHead;
            unsigned char unknown2f78[0x2f80 - 0x2f78];
            unsigned long Flags;
            unsigned long Flags2;
            IMECandidateListStyle* pIMECandidateListStyle;
            LoadQueueEntryMT* pLoadQueueMTHead;
        };

        // src: PC_PDB_2019 0x142108af0 (function name)
        void MovieImpl::Restart(bool advance0)
        {
            if (pMainMovie)
            {
                G_SetFlag<Flag2_Restarting>(Flags2, true);
                ProcessUnloadQueue();

                Ptr<MovieDefImpl> rootMovieDef = pMainMovie->GetResourceMovieDef();

                int levelIndex;
                for (levelIndex = (int)MovieLevels.GetSize() - 1; levelIndex >= 0; levelIndex--)
                    ReleaseLevelMovie(levelIndex);
                MovieLevels.Clear();

                LoadQueueEntryMT* mtEntry = pLoadQueueMTHead;
                unsigned mtCount = 0;
                while (mtEntry)
                {
                    mtCount++;
                    mtEntry->Cancel();
                    mtEntry = mtEntry->pNext;
                }
                unsigned mtDoneCount = 0;
                while (mtCount > mtDoneCount)
                {
                    mtDoneCount = 0;
                    mtEntry = pLoadQueueMTHead;
                    while (mtEntry)
                    {
                        if (mtEntry->LoadFinished())
                            mtDoneCount++;
                        mtEntry = mtEntry->pNext;
                    }
                }

                while (pLoadQueueHead)
                {
                    LoadQueueEntry* entry = pLoadQueueHead;
                    pLoadQueueHead = entry->pNext;
                    delete entry;
                }
                while (pLoadQueueMTHead)
                {
                    LoadQueueEntryMT* entryMT = pLoadQueueMTHead;
                    pLoadQueueMTHead = entryMT->pNext;
                    delete entryMT;
                }
                pLoadQueueHead = 0;
                pLoadQueueMTHead = 0;

                InvalidateOptAdvanceList();
                pPlayListHead = pPlayListOptHead = 0;

                bool imeWasActive = false;

                Ptr<IMEManagerBase> imeManager = GetIMEManager();
                if (imeManager)
                {
                    if (imeManager->IsMovieActive(this))
                    {
                        imeWasActive = true;
                        imeManager->SetActiveMovie(0);
                    }
                }

                delete pIMECandidateListStyle;
                pIMECandidateListStyle = 0;

                pASMovieRoot->Shutdown();
                ClearIndirectTransformPairs();

                delete pRetValHolder;
                pRetValHolder = 0;

                ResetFocusStates();

                G_Set3WayFlag<Shift_DisableFocusAutoRelease>(Flags, 0);
                G_Set3WayFlag<Shift_AlwaysEnableFocusArrowKeys>(Flags, 0);
                G_Set3WayFlag<Shift_AlwaysEnableKeyboardPress>(Flags, 0);
                G_Set3WayFlag<Shift_DisableFocusRolloverEvent>(Flags, 0);
                G_Set3WayFlag<Shift_DisableFocusKeys>(Flags, 0);
                ResetMouseState();

                pASMovieRoot->ForceCollect(Movie::GCF_Full);

                G_SetFlag<Flag2_Restarting>(Flags2, false);
                pASMovieRoot->Init(rootMovieDef);

                if (!pMainMovie)
                {
                    return;
                }

                if (pUserEventHandler)
                {
                    for (unsigned i = 0; i < MouseCursorCount; ++i)
                    {
                        pUserEventHandler->HandleEvent(this, MouseCursorEvent(Event::DoShowMouse, i));
                        pUserEventHandler->HandleEvent(this, MouseCursorEvent(MouseCursorEvent::ARROW, i));
                    }
                }

                FocusRectChanged = true;

                ResetKeyboardState();

                if (imeWasActive)
                    imeManager->SetActiveMovie(this);

                if (advance0)
                    Advance(0.0f, 0);

                pASMovieRoot->ForceCollect(Movie::GCF_Full);
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_MovieImpl_Restart

// @f4 0x142108fa0  Scaleform/gfx/GFx_PlayerImpl.cpp:5659
namespace ns_Scaleform_GFx_MovieImpl_SetAccelerometerInterval {
// Releases an interface obtained from the input service.
void Scaleform_RefCountImpl_Release(void* pInterface);

namespace Scaleform {
namespace GFx {

// Interface returned by the input service for accelerometer devices.
class AccelerometerInterface {
public:
    virtual void reservedVirtual0() = 0;
    virtual void reservedVirtual1() = 0;
    virtual void reservedVirtual2() = 0;
    virtual void reservedVirtual3() = 0;
    virtual void reservedVirtual4() = 0;
    virtual void ApplyInterval(int accelerometerId, int interval) = 0;
};

// Owning handle for an accelerometer interface: the held reference is released
// when the handle leaves its scope.
class InterfacePtr {
public:
    AccelerometerInterface* pInterface;

    InterfacePtr(AccelerometerInterface* pValue) : pInterface(pValue) {}
    ~InterfacePtr() { if (pInterface) Scaleform_RefCountImpl_Release(pInterface); }

    operator bool() const { return pInterface != 0; }
    AccelerometerInterface* operator->() const { return pInterface; }
};

// The input service is embedded in the movie at offset 0x10.
class InputService {
public:
    virtual void reservedVirtual0() {}
    virtual void reservedVirtual1() {}
    virtual void reservedVirtual2() {}
    virtual AccelerometerInterface* GetAccelerometerInterface(int sensorType) { return 0; }
};

class MovieImpl {
    char reserved[0x10];
    InputService inputService;

public:
    void SetAccelerometerInterval(int accelerometerId, int interval);
};

} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x142108fa0
void Scaleform::GFx::MovieImpl::SetAccelerometerInterval(int accelerometerId, int interval)
{
    InterfacePtr pAccelerometer(inputService.GetAccelerometerInterface(10));
    if (pAccelerometer)
        pAccelerometer->ApplyInterval(accelerometerId, interval);
}
}   // namespace ns_Scaleform_GFx_MovieImpl_SetAccelerometerInterval

// @f4 0x142109300  Scaleform/gfx/GFx_PlayerImpl.cpp:4499
namespace ns_Scaleform_GFx_MovieImpl_SetFocusTo {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.cpp, MovieImpl::SetFocusTo
// src: PC_PDB_2019 0x142109300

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

class RefCountNTSImpl {
public:
    virtual ~RefCountNTSImpl();
    mutable int RefCount;
    int  GetRefCount() const { return RefCount;  }
    void AddRef() const { RefCount++; }
    void Release() const;
};

template<class C>
class Ptr {
public:
    C* pObject;
    Ptr() : pObject(0) {}
    Ptr(C* pobj) { if (pobj) pobj->AddRef(); pObject = pobj; }
    Ptr(C& r) : pObject(&r) {}
    Ptr(const Ptr<C>& p) : pObject(p.pObject) { if (pObject) pObject->AddRef(); }
    ~Ptr() { if (pObject) pObject->Release(); }
    C* GetPtr() const { return pObject; }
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
    inline operator Ptr<C>() const
    {
        return Ptr<C>(GetObjectThroughProxy());
    }
private:
    inline C* GetObjectThroughProxy() const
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

namespace GFx {

enum FocusMovedType
{
    GFx_FocusMovedByMouse     = 1,
    GFx_FocusMovedByKeyboard  = 2,
    GFx_FocusMovedByAS        = 3
};

class InteractiveObject : public RefCountNTSImpl
{
public:
    virtual void i01(); virtual void i02(); virtual void i03(); virtual void i04(); virtual void i05(); virtual void i06(); virtual void i07(); virtual void i08(); virtual void i09(); virtual void i10(); virtual void i11(); virtual void i12(); virtual void i13(); virtual void i14(); virtual void i15(); virtual void i16(); virtual void i17(); virtual void i18(); virtual void i19(); virtual void i20(); virtual void i21(); virtual void i22(); virtual void i23(); virtual void i24(); virtual void i25(); virtual void i26(); virtual void i27(); virtual void i28(); virtual void i29(); virtual void i30(); virtual void i31(); virtual void i32(); virtual void i33(); virtual void i34(); virtual void i35(); virtual void i36(); virtual void i37(); virtual void i38(); virtual void i39(); virtual void i40(); virtual void i41(); virtual void i42(); virtual void i43(); virtual void i44(); virtual void i45(); virtual void i46(); virtual void i47(); virtual void i48(); virtual void i49(); virtual void i50(); virtual void i51(); virtual void i52(); virtual void i53(); virtual void i54(); virtual void i55(); virtual void i56(); virtual void i57(); virtual void i58(); virtual void i59(); virtual void i60(); virtual void i61(); virtual void i62(); virtual void i63(); virtual void i64(); virtual void i65(); virtual void i66(); virtual void i67(); virtual void i68(); virtual void i69(); virtual void i70(); virtual void i71(); virtual void i72(); virtual void i73(); virtual void i74(); virtual void i75(); virtual void i76(); virtual void i77(); virtual void i78(); virtual void i79(); virtual void i80(); virtual void i81(); virtual void i82(); virtual void i83(); virtual void i84(); virtual void i85(); virtual void i86(); virtual void i87(); virtual void i88(); virtual void i89(); virtual void i90();
    virtual void OnGettingKeyboardFocus(unsigned controllerIdx, FocusMovedType fmt);
    virtual bool OnLosingKeyboardFocus(InteractiveObject* newFocus, unsigned controllerIdx, FocusMovedType fmt);
    char pad[0x38 - 0x10];
    InteractiveObject* pParent;
    InteractiveObject* GetParent() const { return pParent; }
};

class Movie
{
public:
    virtual ~Movie();
    char pad[8];
};
class StateBag
{
public:
    virtual StateBag* GetStateBagImpl() const;
    virtual ~StateBag();
};

struct FocusGroupDescr
{
    mutable WeakPtr<InteractiveObject> LastFocused;
    char                               pad[0x60 - 8];
};

class MovieImpl : public Movie, public StateBag
{
public:
    void TransferFocus(InteractiveObject* pNewFocus, unsigned controllerIdx, FocusMovedType fmt);
    FocusGroupDescr& GetFocusGroup(unsigned controllerIdx) { return FocusGroups[FocusGroupIndexes[controllerIdx]]; }
    bool SetFocusTo(InteractiveObject* ch, unsigned controllerIdx, FocusMovedType fmt);

    char             pad2[0x2978 - 0x18];
    FocusGroupDescr  FocusGroups[1];
    char             pad4[0x2f54 - 0x29d8];
    UByte            FocusGroupIndexes[1];
    char             pad5[0x2f64 - 0x2f55];
    bool             FocusRectChanged;
};

bool MovieImpl::SetFocusTo(InteractiveObject* ch, unsigned controllerIdx, FocusMovedType fmt)
{
    FocusGroupDescr& focusGroup = GetFocusGroup(controllerIdx);
    Ptr<InteractiveObject> curFocused = focusGroup.LastFocused;

    if (curFocused == ch) return false;

    FocusRectChanged = true;

    if (curFocused && curFocused->GetParent())
    {
        if (!curFocused->OnLosingKeyboardFocus(ch, controllerIdx, fmt))
            return false;
    }

    TransferFocus(ch, controllerIdx, fmt);

    if (ch)
    {
        ch->OnGettingKeyboardFocus(controllerIdx, fmt);
    }
    return true;
}

}}
}   // namespace ns_Scaleform_GFx_MovieImpl_SetFocusTo

// @f4 0x142109590  Scaleform/gfx/GFx_PlayerImpl.cpp:4650
namespace ns_Scaleform_GFx_MovieImpl_SetKeyboardFocusTo {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142109590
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
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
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
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static void         __stdcall Free(void *p)                    { return Scaleform_Memory_pGlobalHeap->Free(p); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
public:
              void operator delete(void *p) { ; Scaleform::Memory::Free((p)); }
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
    int             GetRefCount() const { return RefCount;  }
};
class RefCountImpl : public RefCountImplCore
{
public:
     void    Release();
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
    inline Ptr(C &robj) : pObject(&robj)
    { }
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
    inline void    Clear()
    {
        if (pObject) pObject->Release();
        pObject = 0;
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
class WeakPtrProxy : public NewOverrideBase<Stat_Default_Mem>
{
public:
    inline bool  IsAlive() const    { return (pObject != 0); }
    RefCountWeakSupportImpl* GetObjectA() const { return pObject; }
    inline void  Release()
    {
        RefCount--;
        if (RefCount == 0)
            delete this;
    }
private:
    int                         RefCount;
    RefCountWeakSupportImpl*    pObject;
};
template<class C>
class WeakPtr
{
public:
    inline operator Ptr<C>() const
    {
        return Ptr<C>(GetObjectThroughProxy());
    }
private:
    inline C* GetObjectThroughProxy() const
    {
        C* pobject = 0;
        if (pProxy)
        {
            if (pProxy->IsAlive())
            {
                pobject = (C*)pProxy->GetObjectA();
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
class Point
{
public:
    T   x;
    T   y;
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
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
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
};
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
enum StatIME
{
    StatIME_Default = StatGroup_GFxIME,
    StatIME_Mem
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
class   IMEManagerBase;
class   MovieDefImpl;
class   ASMovieRootBase;
class State :  public RefCountBase<State, Stat_Default_Mem>
{
public:
    void AddRef();
private:
public:
    enum StateType
    {
        State_None,
        State_Translator,
        State_Log,
        State_ActionControl,
        State_UserEventHandler,
        State_FSCommandHandler,
        State_ExternalInterface,
		State_MultitouchInterface,
		State_ExtensionContextInterface,
        State_VirtualKeyboardInterface,
		State_AccelerometerInterface,
		State_GeolocationInterface,
        State_FileOpener,
        State_URLBuilder,
        State_ImageCreator,
        State_ImageFileHandlerRegistry,
        State_ParseControl,
        State_ProgressHandler,
        State_ImportVisitor,
        State_FontPackParams,
        State_FontLib,
        State_DefaultFontLibName,
        State_FontProvider,
        State_FontMap,
        State_TaskManager,
        State_Clipboard,
        State_TextKeyMap,
        State_IMEManager,
        State_XMLSupport,
        State_ZlibSupport,
        State_FontCompactorParams,
        State_ImagePackerParams,
        State_Audio,
        State_Video,
        State_TestStream,
        State_SharedObject,
        State_UrlNavigator,
        State_LocSupport,
        State_AS2Support,
        State_AS3Support
    };
protected:
    StateType       SType;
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
public:
    virtual ~StateBag () ;
    virtual void        SetState(State::StateType state, State* pstate);
    virtual State*      GetStateAddRef(State::StateType state) const;
    inline Ptr<IMEManagerBase>  GetIMEManager() const;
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
class Sprite;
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
    InteractiveObject*      GetParent() const                   { return pParent; }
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
};
class CharacterHandle : public NewOverrideBase<StatMV_MovieClip_Mem>
{
};
class DisplayObject : public DisplayObjectBase
{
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
    mutable WeakPtr<InteractiveObject>    PrevTopmostEntity;
    mutable WeakPtr<InteractiveObject>    ActiveEntity;
    mutable ArrayLH<WeakPtr<InteractiveObject> > MouseButtonDownEntities;
    unsigned    CurButtonsState;
    unsigned    PrevButtonsState;
    PointF      LastPosition;
    unsigned    mPresetCursorType;
    unsigned    CursorType;
    bool        MouseMoved                    :1;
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
    Ptr<CharacterHandle>                ModalClip;
    UInt32                              LastFocusKeyCode;
    RectF                               LastFocusedRect;
    bool                                FocusRectShown;
    void                ResetFocusDirection() { LastFocusKeyCode = 0; }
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
    LoadQueueEntry*     pLoadQueueHead;
    UInt32              LastLoadQueueEntryCnt;
    Ptr<AmpStats> AdvanceStats;
protected:
    FocusGroupDescr&    GetFocusGroup(unsigned controllerIdx)
    {
        return FocusGroups[FocusGroupIndexes[controllerIdx]];
    }
public:
    bool                SetFocusTo(InteractiveObject*, unsigned controllerIdx, FocusMovedType fmt);
    void                SetKeyboardFocusTo(InteractiveObject*, unsigned controllerIdx, FocusMovedType fmt = GFx_FocusMovedByKeyboard);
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
    bool                                    FocusRectChanged;
};
}}
namespace Scaleform { namespace GFx {
class ASIMEManager : public RefCountBase<ASIMEManager, StatIME_Mem>
{
public:
	virtual void ShutDown() ;
	virtual void ASRootMovieCreated(Ptr<Sprite> spr) ;
	virtual void IMECommand(Movie* pmovie, const char* pcommand, const char* pparam);
	virtual void BroadcastIMEConversion(const wchar_t* pString) ;
	virtual void BroadcastSwitchLanguage(const char* pString);
	virtual void BroadcastSetSupportedLanguages(const char* pString);
	virtual void BroadcastSetSupportedIMEs(const char* pString);
	virtual void BroadcastSetCurrentInputLanguage(const char* pString);
	virtual void BroadcastSetIMEName(const char* pString);
	virtual void BroadcastSetConversionStatus(const char* pString);
	virtual void BroadcastRemoveStatusWindow(const char* pString) ;
	virtual void BroadcastDisplayStatusWindow(const char* pString) ;
	virtual bool IsCandidateListLoaded() const ;
	virtual bool IsTextFieldFocused() const ;
	virtual bool    Invoke(const char* ppathToMethod, GFx::Value *presult, const GFx::Value* pargs, unsigned numArgs);
	virtual InteractiveObject* HandleFocus(Movie* pmovie,
		InteractiveObject* poldFocusedItem,
		InteractiveObject* pnewFocusingItem,
		InteractiveObject* ptopMostItem);
};
}}
namespace Scaleform { namespace GFx {
class IMEManagerBase : public State
{
	Ptr<ASIMEManager>	pASIMEManager;
public:
	ASIMEManager* GetASIMEManager() {return pASIMEManager;}
	InteractiveObject* HandleFocus(Movie* pmovie,
		InteractiveObject* poldFocusedItem,
		InteractiveObject* pnewFocusingItem,
		InteractiveObject* ptopMostItem)
	{
		ASIMEManager* pasIMEManager = GetASIMEManager();
		if (pasIMEManager)
		{
			return pasIMEManager->HandleFocus(pmovie, poldFocusedItem, pnewFocusingItem, ptopMostItem);
		}
		return pnewFocusingItem;
	}
};
inline Ptr<IMEManagerBase>  StateBag::GetIMEManager() const
{
    return *(IMEManagerBase*) GetStateAddRef(State::State_IMEManager);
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
void MovieImpl::SetKeyboardFocusTo(InteractiveObject* ch, unsigned controllerIdx, FocusMovedType fmt)
{
    Ptr<IMEManagerBase> pIMEManager = GetIMEManager();
	if (pIMEManager && pIMEManager->GetASIMEManager() != 0)
	{
		FocusGroupDescr& focusGroup = GetFocusGroup(controllerIdx);
		Ptr<InteractiveObject> curFocused = focusGroup.LastFocused;
		if (curFocused != ch)
			ch = pIMEManager->HandleFocus(this, curFocused, ch, 0);
	}
    FocusGroupDescr& focusGroup = GetFocusGroup(controllerIdx);
    if (!ch || ch->GetType() != CharacterDef::TextField)
    {
        if (!focusGroup.FocusRectShown)
            FocusRectChanged = true;
        focusGroup.FocusRectShown = true;
    }
    else
    {
        if (focusGroup.FocusRectShown)
            FocusRectChanged = true;
        focusGroup.FocusRectShown = false;
    }
    focusGroup.ResetFocusDirection();
    if (!SetFocusTo(ch, controllerIdx, fmt))
        return;
    if (focusGroup.FocusRectShown)
    {
        InteractiveObject* cur = ch;
        for (; cur && cur->GetVisible(); cur = cur->GetParent());
        if (focusGroup.FocusRectShown != (!cur))
            FocusRectChanged = true;
        focusGroup.FocusRectShown = !cur;
    }
}
}}
}   // namespace ns_Scaleform_GFx_MovieImpl_SetKeyboardFocusTo

// @f4 0x14210b7a0  Scaleform/gfx/GFx_PlayerImpl.cpp:5629
namespace ns_Scaleform_GFx_MovieImpl_UnregisterAccelerometer {
// RefCountImpl::Release.  src: traced callee 0x14210ec90
extern "C" void Scaleform_RefCountImpl_Release(void* apObject);

namespace Scaleform {

// The accelerometer state interface.  src: reasoned from the v-table slots
// (slot 0 = deleting dtor, +0x08 Register, +0x10 Unregister, +0x18 ?,
// +0x20 IsAccelerometerSupported)
class State {
public:
    virtual ~State();                                 // slot 0

    virtual bool RegisterAccelerometer(int aiId);     // v-table +0x08
    virtual bool UnregisterAccelerometer(int aiId);   // v-table +0x10
    virtual void Unk18();                             // v-table +0x18
    virtual bool IsAccelerometerSupported();          // v-table +0x20
};

// The intrusive smart pointer.  src: Scaleform::Ptr
template <class T>
class Ptr {
public:
    T* pObject;   // +0x00

    Ptr(T* apObject = 0) : pObject(apObject) {}
    ~Ptr()
    {
        if (pObject)
            Scaleform_RefCountImpl_Release(pObject);
    }

    T* operator->() const { return pObject; }
};

// src: reasoned from the v-table slot used here
class StateBag {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual State* GetState(int aeState);   // v-table +0x18
};

// src: PC_PDB_2019 (Scaleform::GFX::Movie)
class Movie {
public:
    virtual void Unk00();
    uint8_t m_pad008[8];   // to +0x10
};

// src: PC_PDB_2019 0x14210b7a0 (Scaleform::GFX::MovieImpl)
class MovieImpl : public Movie, public StateBag {
public:
    bool UnregisterAccelerometer(int accelerometerId);
};

}

// Unregisters an accelerometer with the movie's accelerometer state (state
// type 10, the unregister slot at +0x10).  Sibling of 0x142106fe0.
// The Ptr destructor makes this an /EHsc-less build, and the positive guard
// keeps the false-return block after the epilogue.
bool Scaleform::MovieImpl::UnregisterAccelerometer(int accelerometerId)
{
    Ptr<State> pState = GetState(10);
    if (pState.pObject)
        return pState->UnregisterAccelerometer(accelerometerId);

    return false;
}
}   // namespace ns_Scaleform_GFx_MovieImpl_UnregisterAccelerometer

// @f4 0x14210cc50  Scaleform/kernel/sf_hash.h:829
namespace ns_Scaleform_HashSetBase_setRawCapacity_StateBagImpl {
// src: PC_PDB_2019 0x14210cc50
// Scaleform::HashSetBase<StatePtr,...>::setRawCapacity (Scaleform/GFx/GFx_PlayerImpl.cpp, Scaleform Hash.h): resizes
// the state bag's hash set to a power of two (at least 8), moving every entry into the new table; a size of 0 clears it.

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;
    typedef unsigned char UByte;

    // src: Scaleform SDK (AllocInfo, release build: the stat id only)
    struct AllocInfo
    {
        AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

    // src: Scaleform SDK (MemoryHeap: Alloc is virtual slot 10, Free slot 12)
    class MemoryHeap
    {
    public:
        virtual void VirtualSlot00();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
        virtual void VirtualSlot11();
        virtual void Free(void* ptr);
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

    namespace Alg
    {
        UByte UpperBit(UPInt val);
    }

    // src: Scaleform SDK (RefCountVImpl: virtual, reference count at +8)
    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();

        volatile int RefCount;   // 08
    };

    void Scaleform_RefCountImpl_Release(RefCountVImpl* pobject);  // RefCountVImpl::Release

    // src: Scaleform SDK (AllocatorGH: allocates from the global heap with a stat id)
    template <class T, int Stat>
    struct AllocatorGH
    {
        static void* Alloc(void*, UPInt size, const char*, unsigned)
        {
            AllocInfo info(Stat);
            return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
        }
        static void Free(void* p)
        {
            if (p)
                Scaleform_Memory_pGlobalHeap->Free(p);
        }
    };

    // src: Scaleform SDK (HashsetCachedEntry)
    template <class C, class HashF>
    class HashsetCachedEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        void Clear()
        {
            Value.~C();
            NextInChain = -2;
        }

        SPInt NextInChain;   // 00
        UPInt HashValue;     // 08
        C Value;             // 10
    };

    // src: Scaleform SDK (HashSetBase, reduced to what setRawCapacity uses)
    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        enum
        {
            HashMinSize = 8
        };

        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        HashSetBase() : pTable(0) {}
        ~HashSetBase()
        {
            if (pTable)
                Clear();
        }

        void Clear();

        template <class CRef>
        void Add(void* pheapAddr, const CRef& key)
        {
            UPInt hashValue = HashF()(key);
            add(pheapAddr, key, hashValue);
        }

        Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }

    private:
        template <class CRef>
        void add(void* pheapAddr, const CRef& key, UPInt hashValue);

        void setRawCapacity(void* pheapAddr, UPInt newSize);

        TableType* pTable;   // 00
    };

    namespace GFx
    {
        namespace StateBagImpl
        {
            // src: Scaleform SDK (GFx::State: its state type after the reference-counted base)
            struct State : public RefCountVImpl
            {
                int SType;               // 10
            };

            // src: Scaleform SDK (StateBagImpl::StatePtr)
            struct StatePtr
            {
                ~StatePtr()
                {
                    if (pState)
                        Scaleform_RefCountImpl_Release(pState);
                }

                State* pState;
            };

            // src: Scaleform SDK (StateBagImpl::StatePtrHashOp: hashes by state type)
            struct StatePtrHashOp
            {
                UPInt operator()(const StatePtr& p) const { return (UPInt)p.pState->SType; }
            };
        }
    }

    typedef HashSetBase<GFx::StateBagImpl::StatePtr, GFx::StateBagImpl::StatePtrHashOp, GFx::StateBagImpl::StatePtrHashOp,
        AllocatorGH<GFx::StateBagImpl::StatePtr, 2>,
        HashsetCachedEntry<GFx::StateBagImpl::StatePtr, GFx::StateBagImpl::StatePtrHashOp> > StatePtrHashSet;

    template <>
    void StatePtrHashSet::setRawCapacity(void* pheapAddr, UPInt newSize)
    {
        if (newSize == 0)
        {
            Clear();
            return;
        }

        if (newSize < HashMinSize)
            newSize = HashMinSize;
        else
        {
            newSize = UPInt(1) << (Alg::UpperBit(newSize - 1) + 1);
        }

        StatePtrHashSet newHash;
        newHash.pTable = (TableType*)AllocatorGH<GFx::StateBagImpl::StatePtr, 2>::Alloc(pheapAddr,
            sizeof(TableType) + sizeof(HashsetCachedEntry<GFx::StateBagImpl::StatePtr, GFx::StateBagImpl::StatePtrHashOp>) * newSize, 0, 0);
        newHash.pTable->EntryCount = 0;
        newHash.pTable->SizeMask = newSize - 1;
        UPInt i, n;

        for (i = 0; i < newSize; i++)
            newHash.E(i).NextInChain = -2;

        if (pTable)
        {
            for (i = 0, n = pTable->SizeMask; i <= n; i++)
            {
                HashsetCachedEntry<GFx::StateBagImpl::StatePtr, GFx::StateBagImpl::StatePtrHashOp>* e = &E(i);
                if (e->IsEmpty() == false)
                {
                    newHash.Add(pheapAddr, e->Value);
                    e->Clear();
                }
            }

            AllocatorGH<GFx::StateBagImpl::StatePtr, 2>::Free(pTable);
        }

        pTable = newHash.pTable;
        newHash.pTable = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_StateBagImpl

// @f4 0x14210cda0  Scaleform/kernel/sf_hash.h:829
namespace ns_Scaleform_HashSetBase_setRawCapacity_Font {
// src: PC_PDB_2019 0x14210cda0
// Scaleform::HashSetBase<Ptr<Render::Font>,...>::setRawCapacity (Scaleform/GFx/GFx_PlayerImpl.cpp, Scaleform Hash.h): resizes
// a font hash set to a power of two (at least 8), moving every entry into the new table; a size of 0 clears it.

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;
    typedef unsigned char UByte;

    // src: Scaleform SDK (AllocInfo, release build: the stat id only)
    struct AllocInfo
    {
        AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

    // src: Scaleform SDK (MemoryHeap: Alloc is virtual slot 10, Free slot 12)
    class MemoryHeap
    {
    public:
        virtual void VirtualSlot00();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
        virtual void VirtualSlot11();
        virtual void Free(void* ptr);
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

    namespace Alg
    {
        UByte UpperBit(UPInt val);
    }

    // src: Scaleform SDK (RefCountVImpl: virtual, reference count at +8)
    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();

        volatile int RefCount;   // 08
    };

    void Scaleform_RefCountImpl_Release(RefCountVImpl* pobject);  // RefCountVImpl::Release

    // src: Scaleform SDK (AllocatorGH: allocates from the global heap with a stat id)
    template <class T, int Stat>
    struct AllocatorGH
    {
        static void* Alloc(void*, UPInt size, const char*, unsigned)
        {
            AllocInfo info(Stat);
            return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
        }
        static void Free(void* p)
        {
            if (p)
                Scaleform_Memory_pGlobalHeap->Free(p);
        }
    };

    // src: Scaleform SDK (HashsetCachedEntry)
    template <class C, class HashF>
    class HashsetCachedEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        void Clear()
        {
            Value.~C();
            NextInChain = -2;
        }

        SPInt NextInChain;   // 00
        UPInt HashValue;     // 08
        C Value;             // 10
    };

    // src: Scaleform SDK (HashSetBase, reduced to what setRawCapacity uses)
    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        enum
        {
            HashMinSize = 8
        };

        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        HashSetBase() : pTable(0) {}
        ~HashSetBase()
        {
            if (pTable)
                Clear();
        }

        void Clear();

        template <class CRef>
        void Add(void* pheapAddr, const CRef& key)
        {
            UPInt hashValue = HashF()(key);
            add(pheapAddr, key, hashValue);
        }

        Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }

    private:
        template <class CRef>
        void add(void* pheapAddr, const CRef& key, UPInt hashValue);

        void setRawCapacity(void* pheapAddr, UPInt newSize);

        TableType* pTable;   // 00
    };

    // src: Scaleform SDK (Render::Font: reference-counted, virtual)
    namespace Render
    {
        class Font : public RefCountVImpl
        {
        };
    }

    // src: Scaleform SDK (Ptr<C>: releases its object when destroyed)
    template <class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                Scaleform_RefCountImpl_Release(pObject);
        }

        C* pObject;
    };

    // src: Scaleform SDK (FixedSizeHash: SDBM hash over the raw bytes of the value)
    template <class C>
    class FixedSizeHash
    {
    public:
        static UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
        {
            const UByte* data = (const UByte*)data_in;
            UPInt h = seed;
            while (size > 0)
            {
                size--;
                h = (h << 16) + (h << 6) - h + (UPInt)data[size];
            }
            return h;
        }

        UPInt operator()(const C& data) const { return SDBM_Hash(&data, sizeof(C)); }
    };

    typedef HashSetBase<Ptr<Render::Font>, FixedSizeHash<Ptr<Render::Font> >, FixedSizeHash<Ptr<Render::Font> >,
        AllocatorGH<Ptr<Render::Font>, 2>,
        HashsetCachedEntry<Ptr<Render::Font>, FixedSizeHash<Ptr<Render::Font> > > > FontHashSet;

    template <>
    void FontHashSet::setRawCapacity(void* pheapAddr, UPInt newSize)
    {
        if (newSize == 0)
        {
            Clear();
            return;
        }

        if (newSize < HashMinSize)
            newSize = HashMinSize;
        else
        {
            newSize = UPInt(1) << (Alg::UpperBit(newSize - 1) + 1);
        }

        FontHashSet newHash;
        newHash.pTable = (TableType*)AllocatorGH<Ptr<Render::Font>, 2>::Alloc(pheapAddr,
            sizeof(TableType) + sizeof(HashsetCachedEntry<Ptr<Render::Font>, FixedSizeHash<Ptr<Render::Font> >>) * newSize, 0, 0);
        newHash.pTable->EntryCount = 0;
        newHash.pTable->SizeMask = newSize - 1;
        UPInt i, n;

        for (i = 0; i < newSize; i++)
            newHash.E(i).NextInChain = -2;

        if (pTable)
        {
            for (i = 0, n = pTable->SizeMask; i <= n; i++)
            {
                HashsetCachedEntry<Ptr<Render::Font>, FixedSizeHash<Ptr<Render::Font> >>* e = &E(i);
                if (e->IsEmpty() == false)
                {
                    newHash.Add(pheapAddr, e->Value);
                    e->Clear();
                }
            }

            AllocatorGH<Ptr<Render::Font>, 2>::Free(pTable);
        }

        pTable = newHash.pTable;
        newHash.pTable = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_Font
