// src/f4staging/f4blk_142180000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1421833b0
namespace f4m_1421833b0 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421833b0
typedef __int64 ptrdiff_t;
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
inline void*   operator new        (Scaleform::UPInt n, void *ptr)   ;
inline void    operator delete     (void *ptr, void *ptr2)           ;
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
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
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
    unsigned    StatId;
    AllocInfo(unsigned statId, const char*, unsigned) : StatId(statId)
    { }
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
    virtual void*   AllocAutoHeap(const void *thisPtr, UPInt size,
                                  const AllocInfo* info = 0) = 0;
    virtual void*   AllocAutoHeap(const void *thisPtr, UPInt size, UPInt align,
                                  const AllocInfo* info = 0) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *DAT_146577eb0;
    static void* __stdcall AllocAutoHeap(const void *p, UPInt size, const AllocInfo& info)              { return DAT_146577eb0->AllocAutoHeap(p, size, &info); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
public:
       void* operator new(UPInt sz, Scaleform::MemAddressPtr adr) { void *p = Scaleform::Memory::AllocAutoHeap(adr, sz, Scaleform::AllocInfo(Stat,"Src/Kernel/SF_Memory.h",228)); return p; }              void operator delete(void *p, Scaleform::MemAddressPtr) ;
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
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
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
namespace Scaleform {
template<class C, class HashF>
class HashsetEntry
{
public:
    SPInt       NextInChain;
    C           Value;
    HashsetEntry(const C& key, SPInt next)
        : NextInChain(next), Value(key) { }
    bool    IsEmpty() const          ;
    UPInt   GetCachedHash(UPInt maskValue) const  ;
    void    SetCachedHash(UPInt)                  ;
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
public:
    template<class CRef>
    inline void Add(void* pmemAddr, const CRef& key)
    {
        UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }
    void CheckExpand(void* pmemAddr);
private:
    template<class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue)
    {
        CheckExpand(pmemAddr);
        hashValue &= pTable->SizeMask;
        pTable->EntryCount++;
        SPInt   index        = hashValue;
        Entry*  naturalEntry = &(E(index));
        if (naturalEntry->IsEmpty())
        {
            new (naturalEntry) Entry(key, -1);
        }
        else
        {
            SPInt blankIndex = index;
            do {
                blankIndex = (blankIndex + 1) & pTable->SizeMask;
            } while(!E(blankIndex).IsEmpty());
            Entry*  blankEntry = &E(blankIndex);
            if (naturalEntry->GetCachedHash(pTable->SizeMask) == (UPInt)index)
            {
                new (blankEntry) Entry(*naturalEntry);
                naturalEntry->Value       = key;
                naturalEntry->NextInChain = blankIndex;
            }
            else
            {
                SPInt collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
                for (;;)
                {
                    Entry*  e = &E(collidedIndex);
                    if (e->NextInChain == index)
                    {
                        new (blankEntry) Entry(*naturalEntry);
                        e->NextInChain = blankIndex;
                        break;
                    }
                    collidedIndex = e->NextInChain;
                }
                naturalEntry->Value       = key;
                naturalEntry->NextInChain = -1;
            }
        }
        naturalEntry->SetCachedHash(hashValue);
    }
    Entry& E(UPInt index);
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };
    TableType*  pTable;
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> BaseType;
    template<class CRef>
    inline void Add(const CRef& key)
    {
        BaseType::Add(this, key);
    }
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
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
public:
     void    AddRef();
};
class RefCountNTSImpl : public RefCountNTSImplCore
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
template <typename T>
class Pickable
{
public:
    explicit Pickable(T* p) : pV(p) {}
public:
    T* GetPtr() const { return pV; }
    T* operator->() const
    {
        return pV;
    }
    T& operator*() const
    {
        return *pV;
    }
private:
    T* pV;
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
class ASString;
class ASConstString : protected ASStringNodeHolder
{
public:
    explicit ASConstString(ASStringNode *pnode)
    : ASStringNodeHolder(pnode)
    {
    }
    explicit ASConstString(const ASString& other);
public:
    enum FlagConstants
    {
        Flag_HashMask       = 0x00FFFFFF,
        Flag_FlagMask       = 0xFF000000,
        Flag_Builtin        = 0x80000000,
        Flag_ConstData      = 0x40000000,
        Flag_StandardMember = 0x20000000,
        Flag_CaseInsensitive= 0x10000000,
        Flag_LengthIsSize   = 0x08000000,
        Flag_PathCheck      = 0x04000000,
        Flag_IsNotPath      = 0x02000000
    };
public:
    unsigned    GetHashFlags() const    { return pNode->HashFlags; }
    unsigned    GetHash() const         { return GetHashFlags() & Flag_HashMask; }
    ASStringNode*       GetNode() const    { return pNode; }
};
class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode *pnode)
    : ASConstString(pnode)
    {
        pNode->AddRef();
    }
    ASString(const ASString& src)
    : ASConstString(src)
    {
        pNode->AddRef();
    }
    ~ASString()
    {
        pNode->Release();
    }
};
inline
ASConstString::ASConstString(const ASString& other)
: ASStringNodeHolder(other.GetNode())
{
}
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
public:
    operator ObjType*() const
    {
        return pObject;
    }
private:
    mutable ObjType* pObject;
};
namespace ClassTraits
{
    class Traits;
}
struct ThunkInfo;
struct ClassInfo
{
};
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
    inline
    Value(const Value& other)
    : Flags(other.Flags)
    , Bonus(other.Bonus)
    , value(other.value)
    {
        other.AddRef();
    }
public:
    void Assign(const Value& other);
public:
    Value& operator =(const Value& other) { Assign(other); return *this; }
public:
    template <typename OT>
    void Pick(Pickable<OT> v) { Pick(v.GetPtr()); }
    void Pick(Instances::fl::Namespace* v);
public:
    template <typename OT>
    Value& operator =(Pickable<OT> v) { Pick(v); return *this; }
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
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
private:
    void AddRefInternal() const;
    void ReleaseInternal();
    void AddRefWeakRef() const;
    void ReleaseWeakRef();
    inline
    void AddRef() const
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }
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
    inline
    void SetKind(KindType v)
    {
        Flags = (Flags & ~kindMask) | (static_cast<UInt32>(v));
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
        operator Number&() { return reinterpret_cast<Number&>(VNumber); }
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
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class AbsoluteIndex
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
public:
    typedef class RefCountCollector<Stat> Collector;
    typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild );
private:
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
private:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
public:
    RefCountBaseGC(class RefCountCollector<Stat>* prcc) : RefCount(1)
    {
        _pRCC = prcc;
    }
protected:
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC() ;
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat>
{
};
class ASRefCountCollector : public RefCountCollector<Mem_Stat>
{
};
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
public:
    GASRefCountBase(ASRefCountCollector* pcc) :
      GASRefCountBaseType(pcc) {}
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class File;
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VTable;
class SlotInfo
{
};
}}}
namespace Scaleform {
template<class T> class AutoPtr
{
private:
    T*   pObject;
    bool Owner;
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Multiname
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
    StringManager& GetStringManager() const;
private:
    SPtr<Traits>    pTraits;
};
class Class : public Object
{
public:
    ClassTraits::Traits& GetClassTraits();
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
class Traits : public GASRefCountBase, public Slots
{
public:
    BuiltinTraitsType GetTraitsType() const { return TraitsType; }
public:
    bool IsInstanceTraits() const { return (Flags & IsClassMask) == 0; }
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
    enum {
        ArrayLikeMask = 1 << ArrayLikeOffset,
        ObjectTypeMask = 1 << ObjectTypeOffset,
        IsInterfaceMask = 1 << IsInterfaceOffset,
        HasTailMask = 1 << HasTailOffset,
        IsAbcObjectMask = 1 << IsAbcObjectOffset,
        IsClassMask = 1 << IsClassOffset,
        IsFinalMask = 1 << IsFinalOffset,
        TmpBitMask = 1 << TmpBitOffset,
    };
    unsigned            MemSize;
    mutable SPInt       Flags;
    BuiltinTraitsType   TraitsType;
    VM*                 pVM;
    SPtr<Class>         pConstructor;
    SPtr<const Traits>  pParent;
    mutable AutoPtr<VTable> pVTable;
    ScopeStackType      InitScope;
};
namespace ClassTraits
{
    class Traits : public AS3::Traits
    {
    public:
        InstanceTraits::Traits& GetInstanceTraits() const
        {
            return *ITraits;
        }
    private:
        SPtr<InstanceTraits::Traits> ITraits;
    };
}
inline
ClassTraits::Traits& Class::GetClassTraits()
{
    return static_cast<ClassTraits::Traits&>(GetTraits());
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
    private:
        SPtr<Instances::fl::Namespace> Ns;
    };
    class CTraits : public Traits
    {
    private:
        const ClassInfo& CI;
        ArrayLH<Multiname> ImplementsInterfaces;
    };
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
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
class NamespaceInstanceFactory;
namespace InstanceTraits { namespace fl
{
    class Namespace;
}}
namespace Instances { namespace fl
{
    class Namespace : public GASRefCountBase
    {
        friend class InstanceTraits::fl::Namespace;
    protected:
        Namespace(
            VM& vm,
            NamespaceInstanceFactory* factory,
            Abc::NamespaceKind kind,
            const ASString& uri,
            const Value& prefix
            );
    public:
        virtual void AS3Constructor(unsigned argc, const Value* argv);
        Abc::NamespaceKind GetKind() const      { return static_cast<Abc::NamespaceKind>(Kind); }
        virtual void ForEachChild_GC(Collector* prcc, GcOp op) const;
        static unsigned CalcHash(Abc::NamespaceKind kind, const ASString& uri)
        {
            return (uri.GetHash() << 2) ^ kind;
        }
        unsigned  GetHash() const
        {
            return CalcHash(GetKind(), Uri);
        }
    private:
        SPInt                           Kind:4;
        UPInt                           IsInterface:1;
        VM&                             VMRef;
        ASString                        Uri;
        Ptr<NamespaceInstanceFactory>   pFactory;
        Value                           Prefix;
    };
}}
namespace InstanceTraits { namespace fl
{
    class Namespace : public fl::Object
    {
    public:
        Pickable<Instances::fl::Namespace> MakeInstance(Abc::NamespaceKind kind, const ASString& uri, const Value& prefix)
        {
            return Pickable<Instances::fl::Namespace>(new((Scaleform::MemAddressPtr)((void*)this)) Instances::fl::Namespace(GetVM(), pNamespaceFactory, kind, uri, prefix));
        }
        Ptr<NamespaceInstanceFactory> pNamespaceFactory;
    };
}}
namespace Classes { namespace fl
{
    class Namespace : public Class
    {
    public:
        virtual void Construct(Value& result, unsigned argc, const Value* argv, bool extCall = false);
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
class VMFile : public GASRefCountBase
{
};
class VMAbcFile : public VMFile
{
};
typedef ValueRegisterFile RegistersType;
class XMLSupport : public GASRefCountBase
{
};
class VM : public NewOverrideBase<StatMV_VM_VM_Mem>
{
public:
    virtual ~VM();
public:
    typedef ValueStack OpStackType;
public:
    Traits& GetValueTraits(const Value& v) const;
public:
    StringManager& GetStringManager() const
    {
        return StringManagerRef;
    }
public:
    ASRefCountCollector& GetGC() const
    {
        return GC.GetGC();
    }
public:
    bool IsException() const
    {
        return HandleException;
    }
private:
    class GCGuard
    {
    public:
        ASRefCountCollector& GetGC() const { return GC; }
    private:
        ASRefCountCollector& GC;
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
};
inline
StringManager& Object::GetStringManager() const
{
    return GetVM().GetStringManager();
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
inline void Value::Pick(Instances::fl::Namespace* v)
{
    Release();
    SetKind(kNamespace);
    value = v;
}
class NamespaceInstanceFactory : public RefCountBase<NamespaceInstanceFactory, StatMV_VM_ITraits_Mem>
{
public:
    void AddNamespace(Instances::fl::Namespace& ns)
    {
        NamespaceSet.Add(&ns);
    }
private:
    class NamespaceHashFunc
    {
    public:
        UPInt  operator() (const Instances::fl::Namespace*const& ns) const { return ns->GetHash(); }
    };
    typedef HashSetUncachedLH<Instances::fl::Namespace*, NamespaceHashFunc,
        NamespaceHashFunc, Stat_Default_Mem>  NamespacePtrHashType;
    NamespacePtrHashType            NamespaceSet;
};
namespace Instances { namespace fl
{
    inline Namespace::Namespace(
        VM& vm,
        NamespaceInstanceFactory* factory,
        Abc::NamespaceKind kind,
        const ASString& uri,
        const Value& prefix
        )
    : GASRefCountBase(&vm.GetGC())
    , Kind(kind)
    , IsInterface(false)
    , VMRef(vm)
    , Uri(uri)
    , pFactory(factory)
    , Prefix(prefix)
    {
    }
}}
namespace Classes { namespace fl
{
    void Namespace::Construct(Value& result, unsigned argc, const Value* argv, bool )
    {
        VM& vm = GetVM();
        if (argc == 1)
        {
            const Value& v = argv[0];
            const Traits& tr = vm.GetValueTraits(v);
            const BuiltinTraitsType tt = tr.GetTraitsType();
            if (tt == Traits_Namespace && tr.IsInstanceTraits())
            {
                result = v;
                return;
            }
        }
        InstanceTraits::fl::Namespace& itr = static_cast<InstanceTraits::fl::Namespace&>(GetClassTraits().GetInstanceTraits());
        Pickable<Instances::fl::Namespace> inst = itr.MakeInstance(Abc::NS_Public, GetStringManager().CreateEmptyString(), Value::GetUndefined());
        result = inst;
        inst->AS3Constructor(argc, argv);
        if (vm.IsException())
            return;
        itr.pNamespaceFactory->AddNamespace(*inst);
    }
}}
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
}   // namespace f4m_1421833b0

// @f4 0x142183690
namespace f4m_142183690 {
// Scaleform::GFx::AS3::Instances::ThunkFunction vftable (unnamed in the symbol map)
extern const void* const DAT_142ebef70[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    namespace GFx
    {
        namespace AS3
        {
            struct ThunkInfo;
            class Class;

            namespace Instances
            {
                class FunctionBase;
            }

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kThunk = 5,
                    kString = 10,
                    kObject = 12,
                    kThunkFunction = 15
                };

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsThunk() const { return GetKind() == kThunk; }
                bool IsString() const { return GetKind() == kString; }
                bool IsObject() const { return GetKind() >= 12 && GetKind() <= 15; }
                bool IsNull() const { return (IsObject() || IsString()) && value.VObj == 0; }
                bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                const ThunkInfo& AsThunk() const { return *value.VThunk; }

                void Assign(const Value& other);
                void ReleaseRef()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }
                void SetKind(KindType k) { Flags = (Flags & ~0x1Fu) | k; }
                void Pick(Instances::FunctionBase* v)
                {
                    ReleaseRef();
                    SetKind(kThunkFunction);
                    VU tmp;
                    tmp.VObj = v;
                    value = tmp;
                }

            private:
                void ReleaseInternal();
                void ReleaseWeakRef();

            public:
                unsigned Flags;
                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    void* pWeakProxy;
                    void* pPtr;
                } Bonus;
                union VU
                {
                    const ThunkInfo* VThunk;
                    Instances::FunctionBase* VObj;
                    void* VPtr[2];
                } value;
            };

            namespace InstanceTraits
            {
                class Traits;
            }

            class VM;

            // stand-in: traits keep the VM at 0x80 and the constructor at 0x88
            class Traits
            {
            public:
                virtual void vf00();
                virtual void vf08();
                virtual void vf10();
                virtual void vf18();
                virtual void vf20();
                virtual void vf28();
                virtual void vf30();
                virtual void vf38();
                virtual void vf40();
                virtual void vf48();
                virtual void vf50();
                virtual void MakeObject(Value& result, Traits& t);

                void* Alloc() const;
                // GetConstructor: unnamed in the symbol map
                Class& FUN_1420a3b70() const;
                Class& GetConstructor() const { return FUN_1420a3b70(); }
                VM& GetVM() const { return *pVM; }

                void* unk08[15];
                VM* pVM;
                Class* pConstructor;
            };

            namespace InstanceTraits
            {
                class Traits : public AS3::Traits
                {
                };
            }

            namespace ClassTraits
            {
                // stand-in: the instance traits are at 0xc8
                class Traits
                {
                public:
                    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }
                    VM& GetVM() const { return *pVM; }

                    void* unk00[16];
                    VM* pVM;
                    void* unk88[8];
                    InstanceTraits::Traits* ITraits;
                };

                // stand-in: the traits of thunk functions are at 0xd8
                class Function : public Traits
                {
                public:
                    InstanceTraits::Traits& GetThunkTraits() const { return *ThunkTraits; }

                    void* unkd0;
                    InstanceTraits::Traits* ThunkTraits;
                };
            }

            class VM
            {
            public:
                ClassTraits::Traits& GetClassTraitsFunction() const { return *TraitsFunction; }

                void* unk00[61];
                ClassTraits::Traits* TraitsFunction;
            };

            // stand-in: the class keeps its traits at 0x28
            class Class
            {
            public:
                ClassTraits::Traits& GetClassTraits() const { return *pTraits; }
                InstanceTraits::Traits& GetInstanceTraits() const { return pTraits->GetInstanceTraits(); }
                VM& GetVM() const { return pTraits->GetVM(); }

                virtual void vf00();

                void* unk08[4];
                ClassTraits::Traits* pTraits;
            };

            namespace Instances
            {
                class FunctionBase
                {
                protected:
                    FunctionBase(InstanceTraits::Traits& t);

                public:
                    const void* const* vfptr;
                    void* unk08[8];
                };

                class ThunkFunction : public FunctionBase
                {
                public:
                    ThunkFunction(InstanceTraits::Traits& t, const ThunkInfo& thunk) : FunctionBase(t), Thunk(thunk) { vfptr = DAT_142ebef70; }

                    static ThunkFunction* Make(InstanceTraits::Traits& t, const ThunkInfo& thunk) { return new (t.Alloc()) ThunkFunction(t, thunk); }

                    const ThunkInfo& Thunk;
                };
            }

            namespace Classes
            {
                namespace fl
                {
                    class Object : public Class
                    {
                    public:
                        virtual void Construct(Value& result, unsigned argc, const Value* argv, bool extCall);
                    };

                    // src: PC_PDB_2019 0x142183690
                    void Object::Construct(Value& result, unsigned argc, const Value* argv, bool extCall)
                    {
                        InstanceTraits::Traits& itr = GetInstanceTraits();
                        if (argc > 0)
                        {
                            if (argv[0].IsThunk())
                            {
                                const ThunkInfo& thunk = argv[0].AsThunk();
                                InstanceTraits::Traits& tr = static_cast<ClassTraits::Function&>(GetVM().GetClassTraitsFunction().GetInstanceTraits().GetConstructor().GetClassTraits()).GetThunkTraits();
                                result.Pick(new (tr.Alloc()) Instances::ThunkFunction(tr, thunk));
                                return;
                            }
                            if (!argv[0].IsNullOrUndefined())
                                return result.Assign(argv[0]);
                        }
                        itr.MakeObject(result, itr);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142183690

// @f4 0x142183840
namespace f4m_142183840 {
// src: PC_PDB_2019 0x142183840
namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void AddRef() { ++RefCount; }
    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    int RefCount; // 0x18
    unsigned int HashFlags;
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
    ASStringNode* pNode;
};

namespace AS3 {

class StringManager
{
public:
    ASString GetBuiltin(int i) const { return ASString(&Builtins[i]); }
    char pad[0x208];
    ASStringNode* Builtins; // 0x208
};

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
    bool Result;
};

class Value
{
public:
    CheckResult Convert2String(ASString& result) const;
    void Assign(const ASString& v);
    CheckResult ToStringValue(StringManager& sm);
    char data[0x20];
};

class VM
{
public:
    StringManager& GetStringManager() const { return *pStringManager; }
    char pad[0x10];
    StringManager* pStringManager; // 0x10
};

class Traits
{
public:
    char pad[0x80];
    VM* pVM; // 0x80
};

namespace Classes { namespace fl {
class String
{
public:
    virtual void Construct(Value& result, unsigned int argc, const Value* argv, bool extCall);
    VM& GetVM() const { return *pTraits->pVM; }
    char pad[0x20];
    Traits* pTraits; // 0x28
};

void String::Construct(Value& result, unsigned int argc, const Value* argv, bool extCall)
{
    ASString r = GetVM().GetStringManager().GetBuiltin(2);
    if (argc == 0 || argv[0].Convert2String(r))
        result.Assign(r);
}
} }

} } }
}   // namespace f4m_142183840

// @f4 0x1421838b0
namespace f4m_1421838b0 {
namespace Scaleform {
class StringDataPtr {
  public:
    const char *pStr;
    size_t Size;
};
struct MemoryHeap {
    struct Interface {
        void (*heapMethods[10])();
        void *(*Alloc)(MemoryHeap *, size_t, const void *);
    } *methods;
};
namespace GFx {
struct ASStringNode {
    const char *pData;
    void *pManager;
    ASStringNode *pNext;
    unsigned RefCount, HashFlags, Size;
    void ReleaseNode();
    void Release() {
        if (--RefCount == 0)
            ReleaseNode();
    }
};
class ASConstString {
  public:
    ASStringNode *pNode;
    ASStringNode *TruncateWhitespaceNode() const;
};
class ASString : public ASConstString {
  public:
    explicit ASString(ASStringNode *node) {
        pNode = node;
        ++pNode->RefCount;
    }
    ASString(const ASString &other) {
        pNode = other.pNode;
        ++pNode->RefCount;
    }
    ~ASString() { pNode->Release(); }
    void operator=(const ASString &other) {
        ++other.pNode->RefCount;
        pNode->Release();
        pNode = other.pNode;
    }
};
struct StringManager {
    struct Builtins {
        char managerState[0x40];
        ASStringNode EmptyString;
    };
    char builtins[0x208];
    Builtins *strings;
};
namespace ASUtils {
const char *SkipWhiteSpace(const char *, size_t);
}
namespace AS3 {
class Object {
  public:
    virtual ~Object();
};
template <class T> class Pickable {
    T *ptr;

  public:
    Pickable() {}
    Pickable(T *object) : ptr(object) {}
    T *GetPtr() const { return ptr; }
};
class XMLCopyable;
class Traits;
class CheckResult {
  public:
    bool Result;
    CheckResult(bool result) : Result(result) {}
};
class Value {
  public:
    unsigned Flags;
    void *Bonus;
    union {
        Object *pObject;
        ASStringNode *pString;
        XMLCopyable *pXML;
    } value;
    void *closure;
    void Assign(Object *);
    void Pick(Object *);
    void Pick(Pickable<Object> value) { Pick(value.GetPtr()); }
    CheckResult Convert2String(ASString &) const;
    unsigned GetKind() const { return Flags & 31; }
    bool IsNull() const {
        unsigned kind = GetKind();
        return (kind >= 12 && kind <= 15 || kind == 10) && !value.pObject;
    }
};
class VSBase {
  public:
    void PopBack(unsigned count);
};
class VM {
  public:
    char initState[16];
    StringManager *StringManagerRef;
    char gcAndUI[24];
    MemoryHeap *MHeap;
    void *XMLSupport_;
    VSBase OpStack;
    enum ErrorID { InvalidXML = 1004 };
    class Error {
        ErrorID ID;
        ASString Message;

      public:
        Error(ErrorID, VM &);
    };
    Traits &GetValueTraits(const Value &) const;
    void ThrowUninitializedError(const Error &);
    ASStringNode *EmptyNode() const { return &StringManagerRef->strings->EmptyString; }
};
class Traits {
  public:
    char slots[0x70];
    size_t Flags;
    int TraitsType;
    VM *pVM;
    bool IsClassTraits() const { return (Flags & (size_t(1) << 5)) != 0; }
    bool IsInstanceTraits() const { return (Flags & (size_t(1) << 5)) == 0; }
};
namespace InstanceTraits {
class Traits : public AS3::Traits {};
namespace fl {
class XML : public Traits {};
} // namespace fl
} // namespace InstanceTraits
class Instance : public Object {
    char objectState[0x38];

  public:
    Instance(InstanceTraits::Traits &);
    virtual ~Instance();
};
class XMLCopyable {
  public:
    struct Interface {
        void (*objectMethods[35])();
        // DeepCopy returns its object pointer through a caller-owned result slot.
        void (*DeepCopy)(Object *, Pickable<Object> *, Object *);
    } *methods;
};
namespace Instances {
namespace fl {
struct XMLList : Object {
    char instanceFields[0x50];
    Object **nodes;
    size_t count;
};
class XML : public Instance {
  public:
    ASString Name;
    Object *Parent;
    XML(InstanceTraits::Traits &traits, const ASString &name)
        : Instance(traits), Name(name), Parent(0) {}
    virtual ~XML();
};
class XMLText : public XML {
  public:
    XMLText(InstanceTraits::Traits &traits, const ASString &text) : XML(traits, text) {}
    virtual ~XMLText();
};
} // namespace fl
} // namespace Instances
static __forceinline Pickable<Object> MakeText(InstanceTraits::fl::XML *traits,
                                               const ASString &text) {
    typedef Instances::fl::XMLText Text;
    MemoryHeap *heap = traits->pVM->MHeap;
    void *memory = heap->methods->Alloc(heap, sizeof(Text), 0);
    return Pickable<Object>(new (memory) Text(*traits, text));
}
class XMLParser {
  public:
    char NsSep;
    int NodeKind;
    InstanceTraits::fl::XML &ITr;
    void *Parser;
    Object *pCurrElem;
    char RootElements[32];
    void *Text;
    struct {
        int *Data;
        size_t Size, Capacity;
        MemoryHeap *heap;
    } KindStack;
    XMLParser(InstanceTraits::fl::XML &);
    ~XMLParser();
    CheckResult Parse(const StringDataPtr &str, size_t &pos, bool isList);
};
namespace Classes {
namespace fl {
class XML {
    struct ClassTraits : Traits {
        char vtableAndScope[0x40];
        InstanceTraits::fl::XML *ITraits;
    };
    char objectHeader[0x20];
    ClassTraits *pTraits;
    char settings[0x22];
    bool IgnoreWhitespace;
    virtual void Construct(Value &result, unsigned argc, const Value *argv, bool extCall);
};

// src: shared symbol map, 0x1421838b0
void XML::Construct(Value &result, unsigned argc, const Value *argv, bool extCall) {
    VM &vm = *pTraits->pVM;
    InstanceTraits::fl::XML *itraits = pTraits->ITraits;
    if (argc) {
        const Traits &traits = vm.GetValueTraits(*argv);
        int traitType = traits.TraitsType;
        if (traits.IsClassTraits()) {
            if (!extCall)
                vm.OpStack.PopBack(argc);
            vm.ThrowUninitializedError(VM::Error(VM::InvalidXML, vm));
            return;
        }
        if (argv->GetKind() && !argv->IsNull() && traits.IsInstanceTraits()) {
            switch (traitType) {
            case 1:
            case 2:
            case 3:
            case 4: {
                ASString str(vm.EmptyNode());
                argv->Convert2String(str);
                result.Pick(MakeText(itraits, str));
                break;
            }
            case 5: {
                ASString str(argv->value.pString);
                const StringDataPtr text = {str.pNode->pData, str.pNode->Size};
                if (*ASUtils::SkipWhiteSpace(text.pStr, text.Size) != '<') {
                    if (IgnoreWhitespace)
                        str = ASString(str.TruncateWhitespaceNode());
                    result.Pick(MakeText(pTraits->ITraits, str));
                } else {
                    XMLParser parser(*itraits);
                    StringDataPtr data = {str.pNode->pData, str.pNode->Size};
                    size_t pos = 0;
                    if (parser.Parse(data, pos, false).Result)
                        result.Assign(parser.pCurrElem);
                    else {
                        Object *node;
                        {
                            InstanceTraits::fl::XML *traits = pTraits->ITraits;
                            node = MakeText(traits, ASString(vm.EmptyNode())).GetPtr();
                        }
                        result.Pick(node);
                    }
                }
                break;
            }
            case 13: {
                Pickable<Object> copy;
                argv->value.pXML->methods->DeepCopy(argv->value.pObject, &copy, 0);
                result.Pick(copy.GetPtr());
                break;
            }
            case 14: {
                Instances::fl::XMLList *list =
                    static_cast<Instances::fl::XMLList *>(argv->value.pObject);
                if (list->count == 1)
                    result.Assign(list->nodes[0]);
                else {
                    if (!extCall)
                        vm.OpStack.PopBack(argc);
                    vm.ThrowUninitializedError(VM::Error(VM::InvalidXML, vm));
                }
                break;
            }
            default:
                result.Pick(MakeText(itraits, ASString(vm.EmptyNode())));
                break;
            }
            return;
        }
    }
    result.Pick(MakeText(itraits, ASString(vm.EmptyNode())));
}
} // namespace fl
} // namespace Classes
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421838b0
