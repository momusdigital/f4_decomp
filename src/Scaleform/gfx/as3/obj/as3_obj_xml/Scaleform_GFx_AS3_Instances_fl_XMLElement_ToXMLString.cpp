// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421a2870
typedef __int64 ptrdiff_t;
extern "C" size_t strlen(const char* text);
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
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
public:
    static void*   Alloc(const void* pheap, UPInt size, const char*, unsigned);
    static void*   Realloc(void* p, UPInt newSize, const char*, unsigned);
    static void Free(void *p);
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
    static void Construct(void* p, const T& source)
    {
        ::new(p) T(source);
    }
    static void Destruct(T* p);
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i=0; i<count; ++i, --p)
            p->~T();
    }
    static bool IsMovable() ;
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    bool  NeverShrinking() const { return 0; }
    UPInt GetCapacity()    const      { return Capacity; }
    void  SetCapacity(UPInt capacity) { Capacity = capacity; }
private:
    UPInt Capacity;
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ArrayDataBase()
        : Data(0), Size(0), Policy() {}
    ~ArrayDataBase()
    {
        Allocator::DestructArray(Data, Size);
        Allocator::Free(Data);
    }
    UPInt GetCapacity() const
    {
        return Policy.GetCapacity();
    }
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < GetCapacity())
            return;
        if (newCapacity < Policy.GetMinCapacity())
            newCapacity = Policy.GetMinCapacity();
        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                if (Allocator::IsMovable())
                {
                    Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity, "C:\\Users\\CHAOSEN3\\f4decomp\\ready\\sflayout\\shadow_kept\\Src\\Kernel/SF_Array.h", 137);
                }
                else
                {
                    T* newData = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity, "C:\\Users\\CHAOSEN3\\f4decomp\\ready\\sflayout\\shadow_kept\\Src\\Kernel/SF_Array.h", 142);
                    UPInt i, s;
                    s = (Size < newCapacity) ? Size : newCapacity;
                    for (i = 0; i < s; ++i)
                    {
                        Allocator::Construct(&newData[i], Data[i]);
                        Allocator::Destruct(&Data[i]);
                    }
                    for (i = s; i < Size; ++i)
                    {
                        Allocator::Destruct(&Data[i]);
                    }
                    Allocator::Free(Data);
                    Data = newData;
                }
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity, "C:\\Users\\CHAOSEN3\\f4decomp\\ready\\sflayout\\shadow_kept\\Src\\Kernel/SF_Array.h", 161);
            }
            Policy.SetCapacity(newCapacity);
        }
    }
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
            {
                Reserve(pheapAddr, newSize);
            }
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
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
    typedef ArrayDataBase<T, Allocator, SizePolicy>     BaseType;
    ArrayDataDH(MemoryHeap* heap)
        : BaseType(), pHeap(heap) { }
    void PushBack(const ValueType& val)
    {
        BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
    const MemoryHeap* pHeap;
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    ArrayBase(MemoryHeap* heap)
        : Data(heap) {}
    UPInt   GetSize()       const       { return Data.Size;  }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
    void    PushBack(const ValueType& val)
    {
        Data.PushBack(val);
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
public:
    typedef ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >     BaseType;
    ArrayDH(MemoryHeap* heap) : BaseType(heap) {}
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
public:
    typedef T                                                   ValueType;
private:
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T**   Pages;
};
template<typename T, int PageSh=6, int PtrPoolInc=64, int SID=Stat_Default_Mem>
class ArrayPagedCC :
    public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T, SID> >
{
private:
    ValueType DefaultValue;
};
}
namespace Scaleform { namespace Alg {
template <typename T> inline const T Min(const T a, const T b)
    { return (a < b) ? a : b; }
}}
namespace Scaleform {
class StringBuffer
{
public:
    void        AppendChar(UInt32 ch);
    void        AppendString(const char* putf8str, SPInt utf8StrSz = -1);
};
}
namespace Scaleform {
template<class C>
class FixedSizeHash
{
};
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF>
class HashsetCachedEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
public:
    struct ConstIterator
    {
    };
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
class HashSetLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
                  class AltHashF = HashF,
                  int SID = Stat_Default_Mem >
class HashSetUncachedLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, HashsetEntry<C, HashF> >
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
template<class C, class HashF>
class HashsetCachedNodeEntry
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
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem>
class HashUncachedLH
    : public HashLH<C, U, HashF, StatId, HashNode<C,U,HashF>,
                   HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> >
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
class RefCountImpl : public RefCountImplCore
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
enum PickType { PickValue };
template <typename T>
class Pickable
{
public:
    T* GetPtr() const { return pV; }
    T* operator->() const
    {
        return pV;
    }
private:
    T* pV;
};
template<class C>
class Ptr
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
    void    AddRef()
    {
        RefCount++;
    }
    void    Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void    ReleaseNode();
};
struct ASStringNodeHolder
{
    ASStringNodeHolder(ASStringNode* pnode = 0): pNode(pnode) {}
    ASStringNode*  pNode;
};
class ASConstString : protected ASStringNodeHolder
{
public:
    explicit ASConstString(ASStringNode *pnode)
    : ASStringNodeHolder(pnode)
    {
    }
public:
    const char* ToCStr() const          { return pNode->pData; }
    unsigned    GetSize() const         { return pNode->Size; }
    bool        IsEmpty() const         { return pNode->Size == 0; }
};
class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode *pnode)
    : ASConstString(pnode)
    {
        pNode->AddRef();
    }
    ~ASString()
    {
        pNode->Release();
    }
    void        Append(const char* str, UPInt len);
    void        Append(const char* str) { Append(str, strlen(str)); }
    bool        operator == (const ASString& str) const
    {
        return pNode == str.pNode;
    }
};
template<class C>
class ASStringNodeHashFunc
{
};
typedef HashSetUncachedLH<ASStringNode*,
                           ASStringNodeHashFunc<ASStringNode*>,
                           ASStringNodeHashFunc<ASStringNode*>,
                           StatMV_ASString_Mem> ASStringNodeHash;
class ASStringManager : public RefCountBase<ASStringManager, StatMV_ASString_Mem>
{
    ASStringNodeHash StringSet;
    MemoryHeap*      pHeap;
    struct StringNodePage
    {
    };
    struct TextPage
    {
        struct Entry
        {
        };
    };
    ASStringNode*   pFreeStringNodes;
    StringNodePage* pStringNodePages;
    TextPage::Entry* pFreeTextBuffers;
    TextPage*       pTextBufferPages;
    ASStringNode    EmptyStringNode;
public:
    ASStringNode* GetEmptyStringNode() { return &EmptyStringNode;  }
};
template<class Builtin_Type, unsigned Builtin_Count>
class ASStringBuiltinManagerT
{
    ASStringNodeHolder  Builtins[Builtin_Count];
    ASStringManager*    pStringManager;
public:
    ASString        CreateEmptyString() const                       { return ASString(pStringManager->GetEmptyStringNode()); }
};
}}
namespace Scaleform { namespace GFx { namespace AS3 {
enum BuiltinType
{
    AS3Builtin_empty_,
    AS3Builtin_undefined,
    AS3Builtin_null,
    AS3Builtin_void,
    AS3Builtin_true,
    AS3Builtin_false,
    AS3Builtin_boolean,
    AS3Builtin_number,
    AS3Builtin_string,
    AS3Builtin_function,
    AS3Builtin_object,
    AS3Builtin_xml,
    AS3Builtin_unknown,
    AS3Builtin_hitArea,
    AS3Builtin_comma,
    AS3Builtin_zero,
    AS3Builtin_NaN,
    AS3Builtin_Infinity,
    AS3Builtin_minusInfinity_,
    AS3Builtin_objPrefix,
    AS3Builtin_squareBracketClose,
    AS3Builtin_namespace,
    AS3Builtin_global,
    AS3Builtin_length,
    AS3Builtin_toString,
    AS3Builtin_valueOf,
    AS3Builtin_Class,
    AS3Builtin_Date,
    AS3Builtin_activate,
    AS3Builtin_added,
    AS3Builtin_addedToStage,
    AS3Builtin_removed,
    AS3Builtin_removedFromStage,
    AS3Builtin_deactivate,
    AS3Builtin_enterFrame,
    AS3Builtin_frameConstructed,
    AS3Builtin_exitFrame,
    AS3Builtin_timer,
    AS3Builtin_timerComplete,
    AS3Builtin_complete,
    AS3Builtin_progress,
    AS3Builtin_socketData,
    AS3Builtin_open,
    AS3Builtin_init,
    AS3Builtin_render,
	AS3Builtin_resize,
    AS3Builtin_mouseCursorChange,
    AS3Builtin_click,
    AS3Builtin_doubleClick,
    AS3Builtin_mouseDown,
    AS3Builtin_mouseMove,
    AS3Builtin_mouseOut,
    AS3Builtin_mouseOver,
    AS3Builtin_mouseUp,
    AS3Builtin_mouseWheel,
    AS3Builtin_rollOut,
    AS3Builtin_rollOver,
    AS3Builtin_keyDown,
    AS3Builtin_keyUp,
    AS3Builtin_gamePadAnalogChange,
    AS3Builtin_update,
	AS3Builtin_status,
    AS3Builtin_textInput,
    AS3Builtin_change,
    AS3Builtin_scroll,
    AS3BuiltinConst_Count_
};
class StringManager
    : public ASStringBuiltinManagerT<BuiltinType, AS3BuiltinConst_Count_>
{
};
}}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class VM;
class VMAppDomain;
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
    typedef SPtr<T> SelfType;
public:
    SPtr(ObjType* v = 0)
        : pObject(v)
    {
        AddRef();
    }
    SPtr(const SPtr<ObjType>& other)
        : pObject(other.pObject)
    {
        AddRef();
    }
    ~SPtr()
    {
        Release();
    }
public:
    SPtr(Pickable<ObjType> v)
        : pObject(v.GetPtr())
    {
    }
public:
    ObjType* operator->() const
    {
        return pObject;
    }
    operator ObjType*() const
    {
        return pObject;
    }
private:
    void AddRef() const
    {
        if (pObject)
            pObject->AddRef();
    }
    void Release()
    {
        if (pObject)
        {
            if ((Scaleform::UPInt)pObject & 1)
                pObject = (ObjType*)((Scaleform::UPInt)pObject - 1);
            else
            {
                pObject->Release();
            }
        }
    }
private:
    mutable ObjType* pObject;
};
namespace ClassTraits
{
    class Traits;
}
namespace Abc
{
    enum NamespaceKind
    {
        NS_Undefined = -1,
        NS_Public,
        NS_Protected,
        NS_StaticProtected,
        NS_Private,
        NS_Explicit,
        NS_PackageInternal
    };
    typedef SInt32 SInd;
    class MiInd
    {
    };
    class MbiInd
    {
    };
}
}}}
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
        class GlobalObject;
        class Namespace;
    }
}
namespace InstanceTraits
{
    class Traits;
}
class CheckResult
{
};
struct ThunkInfo
{
};
class Value
{
public:
    typedef Double Number;
    enum KindType
    {
        kUndefined = 0,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kMethodInd,
        kVTableInd,
        kInstanceTraits,
        kClassTraits,
        kString,
        kNamespace,
        kObject,
        kClass,
        kFunction,
        kThunkFunction,
        kThunkClosure,
        kVTableIndClosure,
    };
public:
    Value(const ASString& v);
    ~Value()
    {
        Release();
    }
public:
    void Assign(const Value& other);
public:
    Value& operator =(const Value& other) { Assign(other); return *this; }
public:
    ASStringNode* AsStringNode() const
    {
        return value;
    }
    ASString AsString() const
    {
        return ASString(value);
    }
public:
    static const Value& GetUndefined();
public:
    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
public:
    enum { kindMask = 0x1F, valueTypeMask = 0x60, valueTypeOffset = 5, withMask = 0x100, weakRefMask = 0x200, artClassMask = 0x400, superCallMask = 0x800 };
    inline
    KindType GetKind() const
    {
        return static_cast<KindType>(Flags & kindMask);
    }
public:
    bool IsNull() const
    {
        const KindType k = GetKind();
        return (IsObject(k) || IsString(k)) && value.VS._1.VObj == 0;
    }
    static bool IsString(const KindType k) { return k == kString; }
    bool IsString() const { return IsString(GetKind()); }
    static bool IsUndefined(const KindType k) { return k == kUndefined; }
    bool IsUndefined() const { return IsUndefined(GetKind()); }
    bool IsNullOrUndefined() const { return IsUndefined(GetKind()) || IsNull(); }
    static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
public:
    bool operator ==(const Value& other) const;
private:
    void ReleaseInternal();
    void ReleaseWeakRef();
    inline
    void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }
private:
    union Extra
    {
        Extra() : pWeakProxy(0) {}
        Extra(WeakProxy* v) : pWeakProxy(v) {}
        WeakProxy* pWeakProxy;
    };
    union V1U
    {
        bool VBool;
        SInt32 VInt;
        UInt32 VUInt;
        ASStringNode* VStr;
        Object* VObj;
        Class* VClass;
        Instances::Function* VFunct;
        const ThunkInfo* VThunk;
        Instances::ThunkFunction* VThunkFunct;
        Instances::fl::Namespace* VNs;
        InstanceTraits::Traits* ITr;
        ClassTraits::Traits* CTr;
    };
    union V2U
    {
        Object* VObj;
        const Traits* pTraits;
    };
    struct VStruct
    {
        V1U _1;
        V2U _2;
    };
    union VU
    {
    public:
        VU() {}
        VU(bool v) { VS._1.VBool = v; }
        VU(SInt32 v) { VS._1.VInt = v; }
        VU(UInt32 v) { VS._1.VUInt = v; }
        VU(float v) { VNumber = v; }
        VU(Number v) { VNumber = v; }
        VU(ASStringNode* v) { VS._1.VStr = v; }
        VU(Object* v) { VS._1.VObj = v; }
        VU(Class* v) { VS._1.VClass = v; }
        VU(Instances::Function* v) { VS._1.VFunct = v; }
        VU(const ThunkInfo& v) { VS._1.VThunk = &v; }
        VU(Instances::ThunkFunction* v) { VS._1.VThunkFunct = v; }
        VU(Instances::fl::Namespace* v) { VS._1.VNs = v; }
        VU(InstanceTraits::Traits& tr) { VS._1.ITr = &tr; }
        VU(ClassTraits::Traits& tr) { VS._1.CTr = &tr; }
        VU(Object* p, const ThunkInfo& f)
        {
            VS._2.VObj = p;
            VS._1.VThunk = &f;
        }
        VU(Object* p, SInt32 v)
        {
            VS._2.VObj = p;
            VS._1.VInt = v;
        }
        VU(SInt32 v, const Traits& tr)
        {
            VS._2.pTraits = &tr;
            VS._1.VInt = v;
        }
    public:
        operator bool&() { return VS._1.VBool; }
        operator bool() const { return VS._1.VBool; }
        operator SInt32&() { return VS._1.VInt; }
        operator SInt32() const { return VS._1.VInt; }
        operator UInt32&() { return VS._1.VUInt; }
        operator UInt32() const { return VS._1.VUInt; }
        operator UPInt() const { return VS._1.VUInt; }
        operator Number&() { return VNumber; }
        operator Number() const { return VNumber; }
        operator ASStringNode*() const { return VS._1.VStr; }
        operator Object*() const { return VS._1.VObj; }
        operator Class*() const { return VS._1.VClass; }
        operator Instances::Function*() const { return VS._1.VFunct; }
        operator const ThunkInfo&() const { return *VS._1.VThunk; }
        operator Instances::ThunkFunction*() const { return VS._1.VThunkFunct; }
        operator Instances::fl::Namespace*() const { return VS._1.VNs; }
        Instances::Function* GetFunct() const { return VS._1.VFunct; }
        const ThunkInfo& GetThunkFunct() const { return *VS._1.VThunk; }
        const Traits& GetTraits() const { return *VS._2.pTraits; }
    public:
        double  VNumber;
        VStruct VS;
    };
private:
    UInt32  Flags;
    Extra   Bonus;
    VU      value;
};
template <int Stat> class RefCountCollector;
typedef ArrayDH<Value>  ValueArrayDH;
typedef ValueArrayDH    ScopeStackType;
typedef ArrayLH<Instances::fl::GlobalObject*> TGlobalObjects;
bool StrictEqual(const Value& x, const Value& y);
enum Boolean3 { undefined3, true3, false3 };
inline
bool Value::operator ==(const Value& other) const
{
    return StrictEqual(*this, other);
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class AbsoluteIndex
{
public:
    explicit AbsoluteIndex(class GlobalSlotIndex ind);
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
    template <typename T> friend class SPtr;
public:
    typedef class RefCountCollector<Stat> Collector;
    typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild );
private:
    enum
    {
        Flag_InRootList     = 0x80000000u,
        Mask_State          = 0x7,
        Shift_State         = 28,
        Flag_DeleteLast     = 0x8000000,
        Flag_HasWeakRef     = 0x4000000,
        Flag_HasFinalize    = 0x2000000,
        Flag_InList         = 0x1000000,
        Flag_DelayedRelease = 0x0800000,
        Flag_ToBeFinalized  = 0x0400000,
        Mask_RefCount       = 0x03FFFFF
    };
    enum States
    {
        State_InUse     = 0,
        State_InCycle   = 1,
        State_Garbage   = 2,
        State_Root      = 3,
        State_Removed   = 4,
        State_TempInUse = 5
    };
    union
    {
        mutable Collector*            _pRCC;
        mutable UPInt                 pRCCRaw;
    };
    union
    {
        mutable const RefCountBaseGC* pNext;
        mutable const RefCountBaseGC* pNextRoot;
    };
    union
    {
        mutable const RefCountBaseGC* pPrev;
        mutable const RefCountBaseGC* pPrevRoot;
    };
    mutable UInt32                    RefCount;
    void Increment() const
    {
        ++RefCount;
    }
    unsigned Decrement() const
    {;
        return ((--RefCount) & Mask_RefCount);
    }
private:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
    bool IsRefCntZero() const { return (RefCount & Mask_RefCount) == 0; }
    void SetState(States c) const
    {
        RefCount = (RefCount & ~(Mask_State << Shift_State)) |
                   (((UInt32)c & Mask_State) << Shift_State);
    }
    void ReleaseInternal() const;
protected:
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC() ;
private:
    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~Flag_ToBeFinalized;
    }
private:
    void Release() const;
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat>
{
};
// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_GC.h:578
template <int Stat>
inline
void RefCountBaseGC<Stat>::Release() const
{
    if (IsRefCntZero())
        return;
    Decrement();
    ReleaseInternal();
}
class ASRefCountCollector : public RefCountCollector<Mem_Stat>
{
};
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
    class VMAbcFile;
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
    typedef ArrayLH_POD<UPInt, StatMV_VM_AbcFile_Mem>  TOpCode;
typedef const TOpCode::ValueType*   TOpCodeVTP;
class MethodInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class File;
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasCode : public HasTraits
{
};
class MethodBodyInfo : public HasTraits
{
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class SlotInfo
{
public:
    enum
    {
        aReadOnlyOffset     = 0,
        aDontEnumOffset     = 1,
        aDontDeleteOffset   = 2,
        aInternalOffset     = 3,
        aCppBindingOffset   = 4,
        aBindingTypeOffset  = 5,
        aValueIndOffset     = 9
    };
    enum Attribute
    {
        aNone       = 0,
        aReadOnly   = 1 << aReadOnlyOffset,
        aDontEnum   = 1 << aDontEnumOffset,
        aDontDelete = 1 << aDontDeleteOffset,
        aInternal   = 1 << aInternalOffset,
        aCppBinding = 1 << aCppBindingOffset
    };
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class XMLList;
}}
class Multiname
{
};
class PropRef
{
};
enum BuiltinTraitsType
{
    Traits_Unknown,
    Traits_Boolean,
    Traits_SInt,
    Traits_UInt,
    Traits_Number,
    Traits_String,
    Traits_Namespace,
    Traits_Array,
    Traits_Date,
    Traits_Function,
    Traits_Dictionary,
    Traits_Vector_object,
    Traits_QName,
    Traits_XML,
    Traits_XMLList,
    Traits_Activation,
    Traits_Catch,
    Traits_DisplayObject_Begin,
    Traits_DisplayObject = Traits_DisplayObject_Begin,
    Traits_InteractiveObject,
    Traits_Shape,
    Traits_MorphShape,
    Traits_AVM1Movie,
    Traits_Bitmap,
    Traits_SimpleButton,
    Traits_DisplayObjectContainer,
    Traits_Sprite,
    Traits_MovieClip,
    Traits_Stage,
    Traits_Loader,
    Traits_DisplayObject_End, Traits_ByteArray, Traits_Vector_int, Traits_Vector_uint, Traits_Vector_double, Traits_Vector_String
};
class Object : public GASRefCountBase
{
public:
    struct DynAttrsKey
    {
        struct HashFunctor
        {
        };
    };
    typedef HashLH<DynAttrsKey, Value, DynAttrsKey::HashFunctor> DynAttrsType;
public:
    virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
    virtual void GetDynamicProperty(AbsoluteIndex ind, Value& value);
    virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);
    virtual void GetDescendants(Instances::fl::XMLList& list, const Multiname& prop_name);
    virtual CheckResult DeleteProperty(const Multiname& prop_name);
    virtual void Call(const Value& _this, Value& result, unsigned argc, const Value* const argv);
    virtual CheckResult ExecutePropertyUnsafe(const Multiname& prop_name, Value& result, unsigned argc, const Value* argv);
    virtual void AS3Constructor(unsigned argc, const Value* argv);
    virtual void Construct(Value& result, unsigned argc, const Value* argv, bool extCall = false) = 0;
    virtual void InitInstance(bool  = false) ;
public:
    virtual void AddDynamicSlotValuePair(const Value& prop_name, const Value& v,
        SlotInfo::Attribute a = SlotInfo::aNone);
public:
    virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
    virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
    virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);
public:
    const Traits& GetTraits() const
    {
        return *pTraits;
    }
    Traits& GetTraits()
    {
        return *pTraits;
    }
    VM& GetVM() const;
public:
    virtual PropRef FindDynamicSlot(const Multiname& mn);
public:
    virtual const SlotInfo* InitializeOnDemand(
        const SlotInfo* si,
        const ASString& name,
        const Instances::fl::Namespace& ns,
        UPInt& index);
protected:
    struct UserDataHolder : public NewOverrideBase<StatMV_VM_Instance_Mem>
    {
    };
private:
    SPtr<Traits>    pTraits;
    DynAttrsType    DynAttrs;
    UserDataHolder* pUserDataHolder;
};
class Class : public Object
{
private:
    SPtr<Class>     ParentClass;
    SPtr<Object>    pPrototype;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class ASStringNodePtrHashFunc
{
};
class Slots
{
public:
    typedef HashUncachedLH<Ptr<ASStringNode>, UInt32, ASStringNodePtrHashFunc, StatMV_VM_SlotInfoHash_Mem> SetType;
private:
    struct Pair
    {
    };
    typedef ArrayLH<Pair, StatMV_VM_SlotInfo_Mem> VArrayType;
    UPInt           FirstOwnSlotNum;
    const Slots*    Parent;
    VArrayType      VArray;
    SetType         Set;
};
namespace Instances
{
    namespace fl
    {
        class GlobalObjectScript;
    }
}
class Traits : public GASRefCountBase, public Slots
{
public:
    Class& GetConstructor();
    Class& GetClass()
    {
        return GetConstructor();
    }
public:
    VM& GetVM() const
    {
        return *pVM;
    }
protected:
    AbsoluteIndex       FirstOwnSlotInd;
    UPInt               FixedValueSlotNumber;
private:
    enum {
        ArrayLikeOffset = 0,
        ObjectTypeOffset = 1,
        IsInterfaceOffset = 2,
        HasTailOffset = 3,
        IsAbcObjectOffset = 4,
        IsClassOffset = 5,
        IsFinalOffset = 6,
        TmpBitOffset = 7,
    };
    unsigned            MemSize;
    mutable SPInt       Flags;
    BuiltinTraitsType   TraitsType;
    VM*                 pVM;
};
namespace ClassTraits
{
    class Traits : public AS3::Traits
    {
    };
}
inline
VM& Object::GetVM() const
{
    return GetTraits().GetVM();
}
}}}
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
public:
    InstanceTraits::Traits& GetInstanceTraits()
    {
        return static_cast<InstanceTraits::Traits&>(GetTraits());
    }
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
namespace InstanceTraits { namespace fl
{
    class Object : public CTraits
    {
    };
}}
namespace ClassTraits { namespace fl
{
    class Object : public Traits
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class Function;
}
namespace ClassTraits
{
    class Function : public Traits
    {
    };
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class NamespaceInstanceFactory;
namespace Instances { namespace fl
{
    class Namespace : public GASRefCountBase
    {
    public:
        bool operator == (const Namespace& other) const
        {
            return (Uri == other.Uri) && (Kind == other.Kind);
        }
        const Value& GetPrefix() const      { return Prefix; }
        void SetPrefix(const Value& value)  { Prefix = value; }
        const ASString& GetUri() const      { return Uri; }
        VM& GetVM() const
        {
            return VMRef;
        }
    private:
        SPInt                           Kind:4;
        VM&                             VMRef;
        ASString                        Uri;
        Ptr<NamespaceInstanceFactory>   pFactory;
        Value                           Prefix;
    };
}}
namespace ClassTraits { namespace fl
{
    class Namespace : public fl::Object
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace ClassTraits
{
    class ClassClass : public Traits
    {
    };
}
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
public:
    typedef Value ValueType;
protected:
    ValueType*  pCurrent;
    ValueType*  pStack;
};
class ValueStack : public VSBase
{
public:
    struct Page
    {
    };
private:
    Page*   pCurrentPage;
    Page*   pReserved;
};
class VRFBase
{
public:
    typedef Value ValueType;
protected:
    UInt16      ReservedNum;
    ValueType*  pRF;
};
class ValueRegisterFile : public VRFBase
{
public:
    struct Page
    {
    };
private:
    UInt16      MaxReservedPageSize;
    Page*       pCurrentPage;
    Page*       pReserved;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace ClassTraits {
    namespace fl
    {
        class Boolean;
        class Number;
        class int_;
        class uint;
        class String;
        class Array;
        class Catch;
        class QName;
        class Domain;
    }
    namespace fl_vec
    {
        class Vector;
        class Vector_int;
        class Vector_uint;
        class Vector_double;
        class Vector_String;
    }
    namespace fl_system
    {
        class ApplicationDomain;
    }
}
class VMFile : public GASRefCountBase
{
};
typedef ValueRegisterFile RegistersType;
class CallFrame : public NewOverrideBase<StatMV_VM_CallFrame_Mem>
{
private:
    bool                        DiscardResult;
    UPInt                       ScopeStackBaseInd;
    mutable Abc::TOpCodeVTP     CP;
    RegistersType*              pRegisterFile;
    MemoryHeap*                 pHeap;
    VMAbcFile*                  pFile;
    Abc::MbiInd                 MBIIndex;
    const ScopeStackType*       pSavedScope;
    const Traits*               OriginationTraits;
    ScopeStackType*             pScopeStack;
    Value*                      PrevInitialStackPos;
    SPtr<Instances::fl::Namespace>  DefXMLNamespace;
    Value*                          PrevFirstStackPos;
    Value                           Invoker;
};
class XMLSupport : public GASRefCountBase
{
};
class VM : public NewOverrideBase<StatMV_VM_VM_Mem>
{
public:
    virtual ~VM();
public:
    typedef ValueStack OpStackType;
    typedef ArrayPagedCC<CallFrame, 6, 64, StatMV_VM_VM_Mem> CallStackType;
public:
    StringManager& GetStringManager() const
    {
        return StringManagerRef;
    }
public:
    MemoryHeap* GetMemoryHeap() const
    {
        return MHeap;
    }
public:
    Pickable<Instances::fl::Namespace> MakeNamespace(Abc::NamespaceKind kind, const ASString& uri,
                                        const Value& prefix = Value::GetUndefined()) const;
    Instances::fl::Namespace* GetDefXMLNamespace() const
    {
        return DefXMLNamespace;
    }
private:
    class GCGuard
    {
    };
private:
    bool                InDestructor;
    AS3::StringManager& StringManagerRef;
    GCGuard             GC;
    FlashUI&            UI;
    int                 InInitializer;
    MemoryHeap* const   MHeap;
    SPtr<XMLSupport>    XMLSupport_;
    OpStackType         OpStack;
    RegistersType       RegisterFile;
    ScopeStackType      ScopeStack;
    bool                HandleException;
    Value               ExceptionObj;
    TGlobalObjects      GlobalObjects;
    CallStackType       CallStack;
    SPtr<VMAppDomain> SystemDomain;
    SPtr<VMAppDomain> CurrentDomain;
    SPtr<Instances::fl::Namespace>          PublicNamespace;
    SPtr<Instances::fl::Namespace>          AS3Namespace;
    SPtr<Instances::fl::Namespace>          VectorNamespace;
    SPtr<Instances::fl::Namespace>          ProxyNamespace;
    SPtr<Instances::fl::Namespace>          XMLNamespace;
    SPtr<ClassTraits::ClassClass>               TraitsClassClass;
    SPtr<ClassTraits::fl::Object>               TraitsObject;
    SPtr<ClassTraits::fl::Namespace>            TraitsNamespace;
    SPtr<ClassTraits::Function>                 TraitsFunction;
    SPtr<ClassTraits::fl::Boolean>              TraitsBoolean;
    SPtr<ClassTraits::fl::Number>               TraitsNumber;
    SPtr<ClassTraits::fl::int_>                 TraitsInt;
    SPtr<ClassTraits::fl::uint>                 TraitsUint;
    SPtr<ClassTraits::fl::String>               TraitsString;
    SPtr<ClassTraits::fl::Array>                TraitsArray;
    SPtr<ClassTraits::fl::QName>                TraitsQName;
    SPtr<ClassTraits::fl::Catch>                TraitsCatch;
    SPtr<ClassTraits::fl_vec::Vector>           TraitsVector;
    SPtr<ClassTraits::fl_vec::Vector_int>       TraitsVector_int;
    SPtr<ClassTraits::fl_vec::Vector_uint>      TraitsVector_uint;
    SPtr<ClassTraits::fl_vec::Vector_double>    TraitsVector_Number;
    SPtr<ClassTraits::fl_vec::Vector_String>    TraitsVector_String;
    SPtr<ClassTraits::fl_system::ApplicationDomain>    TraitsApplicationDomain;
    SPtr<ClassTraits::fl::Domain>               TraitsDomain;
    SPtr<InstanceTraits::Traits>        TraitsNull;
    SPtr<InstanceTraits::Traits>        TraitsVoid;
    SPtr<InstanceTraits::Function>      NoFunctionTraits;
    SPtr<Instances::fl::Namespace>      DefXMLNamespace;
};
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
namespace Scaleform { namespace GFx { namespace AS3
{
class NamespaceArray
{
public:
    NamespaceArray(MemoryHeap* heap) : Namespaces(heap) {}
public:
    void Add(Instances::fl::Namespace& other, bool checkUnique = true);
    void AddUnique(const NamespaceArray& other);
    Instances::fl::Namespace& operator[](UPInt i) const { return *Namespaces[i]; }
    Instances::fl::Namespace& Get(UPInt i) const { return *Namespaces[i]; }
    UPInt GetSize() const { return Namespaces.GetSize(); }
    bool Find(const Instances::fl::Namespace& ns) const;
    bool FindByPrefix(const ASString& pref) const;
private:
    Scaleform::ArrayDH<SPtr<Instances::fl::Namespace> > Namespaces;
};
Pickable<Instances::fl::Namespace> LookupNamespace(const Instances::fl::Namespace& qName, const NamespaceArray* inScopeNamespaces);
namespace Instances { namespace fl
{
    class XML : public Instances::fl::Object
    {
    public:
        typedef ArrayLH<SPtr<Namespace> > NamespaceH;
        enum Kind {kNone, kElement, kText, kComment, kInstruction, kAttr};
    public:
        const ASString& GetText() const { return Text; }
        static void AppendIdent(StringBuffer& buf, SInt32 ident);
    public:
        virtual const NamespaceH* GetInScopeNamespaces() const;
        virtual void AddInScopeNamespace(const Namespace& ns);
        virtual void AppendChild(const SPtr<XML>& child);
        virtual CheckResult AppendChild(const Value& child);
        virtual void ToString(StringBuffer& buf, SInt32 ident);
        virtual void ToXMLString(StringBuffer& buf, SInt32 ident, const NamespaceArray* ancestorNamespaces, const NamespaceArray* usedNotDeclared);
        virtual Kind GetKind() const;
        virtual Boolean3 EqualsInternal(const XML& other);
        virtual bool HasSimpleContent() const;
        virtual bool HasOwnProperty(const ASString& p);
        virtual const ASString& GetName() const;
        virtual const Namespace& GetNamespace() const;
    protected:
        ASString    Text;
        SPtr<XML>   Parent;
    };
}}
namespace Classes { namespace fl
{
    class XML : public Class
    {
    public:
        bool ignoreComments;
        bool ignoreProcessingInstructions;
        bool ignoreWhitespace;
        bool prettyPrinting;
        SInt32 prettyIndent;
    };
}}
namespace Instances { namespace fl
{
    class XMLAttr : public XML
    {
    };
    class XMLElement : public XML
    {
    public:
        void MakeNsPrefix(StringBuffer& buf, const Namespace& ns, bool checkDefaultNs) const;
        void MakeNsSuffix(StringBuffer& buf, const Namespace& ns, bool checkDefaultNs) const;
    public:
        virtual void ToXMLString(StringBuffer& buf, SInt32 ident, const NamespaceArray* ancestorNamespaces, const NamespaceArray* usedNotDeclared);
    private:
        SPtr<Namespace>         Ns;
        NamespaceH              Namespaces;
        ArrayLH<SPtr<XMLAttr> > Attrs;
        ArrayLH<SPtr<XML> >     Children;
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
// @f4-second-body 0x1421869f0
bool NamespaceArray::Find(const Instances::fl::Namespace& ns) const
{
    bool result = false;
    const UPInt size = GetSize();
    for (UPInt i = 0; i < size; ++i)
    {
        const Instances::fl::Namespace& ansNs = *Namespaces[i];
        if (ansNs.GetUri() == ns.GetUri() && ansNs.GetPrefix() == ns.GetPrefix())
        {
            result = true;
            break;
        }
    }
    return result;
}
// @f4-second-body 0x142186b20
bool NamespaceArray::FindByPrefix(const ASString& pref) const
{
    bool result = false;
    const UPInt size = GetSize();
    for (UPInt i = 0; !result && i < size; ++i)
    {
        const Value& ns1prefix = Namespaces[i]->GetPrefix();
        if (!ns1prefix.IsNullOrUndefined())
            result = (ns1prefix.AsString() == pref);
    }
    return result;
}
// @f4-second-body 0x14217f6d0
void NamespaceArray::Add(Instances::fl::Namespace& other, bool checkUnique)
{
    if (checkUnique)
    {
        for (UPInt i = 0; i < Namespaces.GetSize(); ++i)
        {
            Instances::fl::Namespace& ns = *Namespaces[i];
            if (ns == other)
                return;
        }
    }
    Namespaces.PushBack(&other);
}
namespace Instances { namespace fl
{
    // @f4-second-body 0x1421981a0
    void XMLElement::MakeNsPrefix(StringBuffer& buf, const Namespace& ns, bool checkDefaultNs) const
    {
        if (checkDefaultNs)
        {
            Namespace* defNs = GetVM().GetDefXMLNamespace();
            if (defNs != 0 && defNs->GetUri() == ns.GetUri() && defNs->GetPrefix() == ns.GetPrefix())
            {
                return;
            }
        }
        const Value& pref = ns.GetPrefix();
        if (pref.IsString() && pref.AsStringNode()->Size != 0)
        {
            const ASStringNode* prefix = pref.AsStringNode();
            buf.AppendString(prefix->pData, prefix->Size);
            buf.AppendChar(':');
        }
    }
    // @f4-second-body 0x142198230
    void XMLElement::MakeNsSuffix(StringBuffer& buf, const Namespace& ns, bool checkDefaultNs) const
    {
        if (checkDefaultNs)
        {
            Namespace* defNs = GetVM().GetDefXMLNamespace();
            if (defNs != 0 && defNs->GetUri() == ns.GetUri() && defNs->GetPrefix() == ns.GetPrefix())
            {
                return;
            }
        }
        const Value& pref = ns.GetPrefix();
        if (pref.IsString() && pref.AsStringNode()->Size != 0)
        {
            const ASStringNode* prefix = pref.AsStringNode();
            buf.AppendChar(':');
            buf.AppendString(prefix->pData, prefix->Size);
        }
    }
    void XMLElement::ToXMLString(StringBuffer& buf, SInt32 ident, const NamespaceArray* ancestorNamespaces, const NamespaceArray* usedNotDeclared)
    {
        VM& vm = GetVM();
        const Classes::fl::XML& cl = static_cast<const Classes::fl::XML&>(GetInstanceTraits().GetClass());
        SInt32 prettyIndent = cl.prettyIndent;
        bool prettyPrinting = cl.prettyPrinting;
        if (prettyIndent < 0)
        {
            prettyPrinting = false;
            prettyIndent = 0;
        }
        if (prettyPrinting && ident > 0)
        {
            AppendIdent(buf, ident);
        }
        NamespaceArray ancestorsAndDeclarations(vm.GetMemoryHeap());
        if (ancestorNamespaces != 0)
            ancestorsAndDeclarations.AddUnique(*ancestorNamespaces);
        NamespaceArray namespaceDeclarations(vm.GetMemoryHeap());
        const UPInt sizei = Namespaces.GetSize();
        for (UPInt i = 0; i < sizei; ++i)
        {
            Namespace& cns = *Namespaces[i];
            const bool found = ancestorsAndDeclarations.Find(cns);
            if (!found)
            {
                namespaceDeclarations.Add(cns, true);
                ancestorsAndDeclarations.Add(cns, false);
            }
        }
        if (usedNotDeclared)
        {
            const UPInt size = usedNotDeclared->GetSize();
            for (UPInt i = 0; i < size; ++i)
            {
                Namespace& cns = usedNotDeclared->Get(i);
                const bool found = ancestorsAndDeclarations.Find(cns);
                if (!found)
                {
                    namespaceDeclarations.Add(cns, true);
                    ancestorsAndDeclarations.Add(cns, false);
                }
            }
        }
        NamespaceArray attrNamespaces(vm.GetMemoryHeap());
        SPtr<Namespace> nsCopy = LookupNamespace(*Ns, &ancestorsAndDeclarations);
        attrNamespaces.Add(*nsCopy);
        const UPInt sizeAttrs = Attrs.GetSize();
        for (UPInt i = 0; i < sizeAttrs; ++i)
        {
            const Namespace& nsAttr = Attrs[i]->GetNamespace();
            SPtr<Namespace> nsCopy = LookupNamespace(nsAttr, &ancestorsAndDeclarations);
            attrNamespaces.Add(*nsCopy);
        }
        const UPInt sizeAN = attrNamespaces.GetSize();
        for (UPInt i = 0; i < sizeAN; ++i)
        {
            Namespace& nsAttr = attrNamespaces[i];
            const bool found = ancestorsAndDeclarations.Find(nsAttr);
            if (!found && !nsAttr.GetUri().IsEmpty())
            {
                if (nsAttr.GetPrefix().IsUndefined())
                {
                    ASString newPrefix = vm.GetStringManager().CreateEmptyString();
                    bool matchFound = true;
                    while (matchFound)
                    {
                        matchFound = ancestorsAndDeclarations.FindByPrefix(newPrefix);
                        if (matchFound)
                            newPrefix.Append("aaa");
                    }
                    nsAttr.SetPrefix(newPrefix);
                }
                namespaceDeclarations.Add(nsAttr);
                ancestorsAndDeclarations.Add(nsAttr);
            }
        }
        buf.AppendChar('<');
        MakeNsPrefix(buf, attrNamespaces[0], true);
        buf.AppendString(Text.ToCStr(), Text.GetSize());
        for (UPInt i = 0; i < Attrs.GetSize(); ++i)
        {
            buf.AppendChar(' ');
            XMLAttr* an = Attrs[i];
            SPtr<Namespace> ans = LookupNamespace(an->GetNamespace(), &ancestorsAndDeclarations);
            if (!ans->GetUri().IsEmpty() && ans->GetPrefix().IsUndefined())
            {
                ASString newPrefix = vm.GetStringManager().CreateEmptyString();
                bool prefixFound = true;
                const UPInt sizeAD = ancestorsAndDeclarations.GetSize();
                while (prefixFound)
                {
                    prefixFound = ancestorsAndDeclarations.FindByPrefix(newPrefix);
                    if (prefixFound)
                        newPrefix.Append("aaa");
                }
                ans->SetPrefix(newPrefix);
                bool nsFound = false;
                for (UPInt j = 0; j < sizeAD; ++j)
                {
                    if (ancestorsAndDeclarations[j].GetPrefix().IsNullOrUndefined())
                    {
                        nsFound = (newPrefix.IsEmpty() || ancestorsAndDeclarations[j].GetUri() == ans->GetUri());
                    }
                    if (ancestorsAndDeclarations[j] == *ans)
                    {
                        nsFound = true;
                        break;
                    }
                }
                if (!nsFound)
                {
                    namespaceDeclarations.Add(*ans);
                }
            }
            MakeNsPrefix(buf, *ans, false);
            buf.AppendString(an->GetText().ToCStr(), an->GetText().GetSize());
            buf.AppendString("=\"");
            an->ToXMLString(buf, ident, &ancestorsAndDeclarations, 0);
            buf.AppendChar('"');
        }
        for (UPInt i = 0; i < namespaceDeclarations.GetSize(); ++i)
        {
            const Namespace& cns = namespaceDeclarations[i];
            buf.AppendString(" xmlns");
            SPtr<Namespace> ans = vm.MakeNamespace(Abc::NS_Public, cns.GetUri(), cns.GetPrefix());
            if (!ans->GetUri().IsEmpty() && ans->GetPrefix().IsUndefined())
            {
                ASString newPrefix = vm.GetStringManager().CreateEmptyString();
                bool prefixFound = true;
                while (prefixFound)
                {
                    prefixFound = ancestorsAndDeclarations.FindByPrefix(newPrefix);
                    if (prefixFound)
                    {
                        newPrefix.Append("aaa");
                    }
                }
                ans->SetPrefix(newPrefix);
            }
            MakeNsSuffix(buf, *ans, true);
            buf.AppendString("=\"");
            const ASString& uri = ans->GetUri();
            buf.AppendString(uri.ToCStr(), uri.GetSize());
            buf.AppendChar('"');
        }
        const UPInt xLength = Children.GetSize();
        if (xLength == 0)
        {
            buf.AppendString("/>");
            return;
        }
        buf.AppendChar('>');
        bool indentChildren = (xLength > 1 || (xLength == 1 && Children[0]->GetKind() != kText));
        SInt32 nextIndentLevel = (prettyPrinting && indentChildren) ? ident + prettyIndent : 0;
        for (UPInt i = 0; i < xLength; ++i)
        {
            if (prettyPrinting && indentChildren)
            {
                buf.AppendChar('\n');
            }
            Children[i]->ToXMLString(buf, nextIndentLevel, &ancestorsAndDeclarations, 0);
        }
        if (prettyPrinting && indentChildren)
        {
            buf.AppendChar('\n');
            AppendIdent(buf, ident);
        }
        buf.AppendString("</");
        MakeNsPrefix(buf, attrNamespaces[0], true);
        buf.AppendString(Text.ToCStr(), Text.GetSize());
        buf.AppendChar('>');
    }
}}
// @f4-second-body 0x142196b00
Pickable<Instances::fl::Namespace> LookupNamespace(const Instances::fl::Namespace& qName, const NamespaceArray* inScopeNamespaces)
{
    Pickable<Instances::fl::Namespace> resultNs = qName.GetVM().MakeNamespace(Abc::NS_Public, qName.GetUri(), qName.GetPrefix());
    if (inScopeNamespaces != 0)
    {
        const UPInt size = inScopeNamespaces->GetSize();
        for (UPInt i = 0; i < size; ++i)
        {
            Instances::fl::Namespace& ns = inScopeNamespaces->Get(i);
            if (ns.GetUri() == resultNs->GetUri())
            {
                resultNs->SetPrefix(ns.GetPrefix());
                break;
            }
        }
    }
    return resultNs;
}
namespace Instances { namespace fl
{
    // src: Scaleform GFx 4.3.28 Src/GFx/AS3/Obj/AS3_Obj_XML.cpp:4612
    // src: Scaleform GFx 4.3.28 Src/GFx/AS3/Obj/AS3_Obj_XML.cpp:4612 (static const char* offsets[11]; the symbol map has no name for it)
    extern const char* offsets[11];
    // @f4-second-body 0x142180b10
    void XML::AppendIdent(StringBuffer& buf, SInt32 ident)
    {
        while (ident)
        {
            const SInt32 n = Alg::Min<SInt32>(ident, 10);
            buf.AppendString(offsets[n], n);
            ident -= n;
        }
    }
}}
}}}
