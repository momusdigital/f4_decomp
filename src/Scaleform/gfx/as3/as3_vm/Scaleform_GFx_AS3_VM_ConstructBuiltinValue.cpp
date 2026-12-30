// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1420869d0
typedef __int64 ptrdiff_t;
extern "C" size_t strlen(const char* text);
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef char                SInt8;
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
inline void*   operator new        (Scaleform::UPInt n, void *ptr)   ;
inline void    operator delete     (void *ptr, void *ptr2)           ;
namespace Scaleform {
template <typename T1, typename T2>
struct Pair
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
namespace Scaleform {
inline UPInt __cdecl SFstrlen(const char* str)
{
    return strlen(str);
}
}
namespace Scaleform { namespace Alg {
inline bool IsMax(UPInt v) ;
}}
namespace Scaleform {
class String
{
public:
    String(const char* data);
    operator const char*() const        ;
    static int __stdcall   CompareNoCase(const char* a, const char* b, SPInt len);
};
class StringDataPtr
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
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
    void* pHeap;
public:
    typedef HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>     BaseType;
    template<class CRef>
    inline void Add(const CRef& key)
    {
        BaseType::Add(pHeap, key);
    }
};
template<class C, class U, class HashF>
struct HashNode
{
    C   First;
    U   Second;
    struct NodeRef
    {
        const C*   pFirst;
        const U*   pSecond;
        NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) { }
        inline UPInt GetHash() const            { return HashF()(*pFirst); }
    };
     HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond)  { }
    struct NodeHashF
    {
        template<class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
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
public:
    SPInt NextInChain;
    C     Value;
    HashsetCachedNodeEntry(const C& key, SPInt next);
    bool    IsEmpty() const            ;
    UPInt   GetCachedHash(UPInt maskValue) const  ;
    void    SetCachedHash(UPInt hashValue)        ;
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
public:
    inline void    Add(const C& key, const U& value)
    {
        typename HashNode::NodeRef e(key, value);
        mHash.Add(e);
    }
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
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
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
template <typename T>
class Pickable
{
};
template<class C>
class Ptr
{
public:
    inline Ptr() ;
    inline Ptr(C &robj) ;
    inline const Ptr<C>& operator = (const Ptr<C> &src);
    inline C* GetPtr() const               ;
    inline C* operator -> ()  const        ;
    inline operator C* () const            ;
};
}
namespace Scaleform { namespace GFx {
enum StatMovieData
{
    StatMD_Default = StatGroup_GFxMovieData,
    StatMD_Mem,
      StatMD_CharDefs_Mem,
      StatMD_ShapeData_Mem,
      StatMD_Tags_Mem,
      StatMD_Fonts_Mem,
      StatMD_Images_Mem,
      StatMD_ASBinaryData_Mem,
      StatMD_Other_Mem,
    StatMD_Time,
      StatMD_Load_Tks,
      StatMD_Bind_Tks
};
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
    bool        IsEmpty() const         { return pNode->Size == 0; }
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
    bool        operator == (const ASString& str) const;
};
inline
ASConstString::ASConstString(const ASString& other)
: ASStringNodeHolder(other.GetNode())
{
}
class ASStringManager : public RefCountBase<ASStringManager, StatMV_ASString_Mem>
{
public:
    ASString   CreateString(const char *pstr)
    {
        return ASString(CreateStringNode(pstr));
    }
    ASString   CreateConstString(const char *pstr)
    {
        return ASString(CreateConstStringNode(pstr, SFstrlen(pstr), 0));
    }
    ASStringNode*  CreateConstStringNode(const char* pstr, UPInt length, UInt32 stringFlags);
    ASStringNode*  CreateStringNode(const char* pstr);
};
template<class Builtin_Type, unsigned Builtin_Count>
class ASStringBuiltinManagerT
{
    ASStringNodeHolder  Builtins[Builtin_Count];
    ASStringManager*    pStringManager;
public:
    const ASString& GetBuiltin(Builtin_Type btype) const            ;
    ASString        CreateConstString(const char *pstr) const       { return pStringManager->CreateConstString(pstr); }
    ASString        CreateString(const char *pstr) const            { return pStringManager->CreateString(pstr); }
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
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
public:
    SPtr(ObjType* v = 0)
        : pObject(v)
    {
        AddRef();
    }
    ~SPtr()
    {
        Release();
    }
public:
    ObjType* operator->() const
    {
        return pObject;
    }
    ObjType*  GetPtr() const;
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
struct TypeInfo
{
    const char* GetName() const { return Name; }
    const char* GetPkgName() const { return PkgName; }
    UInt32              Flags;
    UInt16              InstanceSize;
    UInt16              ClassMethodNum;
    UInt16              ClassMemberNum;
    const char*         Name;
    const char*         PkgName;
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
    class MiInd
    {
    };
    class MbiInd
    {
    };
}
}}}
namespace Scaleform { namespace GFx {
class InteractiveObject;
class KeyboardState : public RefCountBase<KeyboardState, Stat_Default_Mem>
{
public:
    class IListener
    {
    };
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
}}
namespace Scaleform { namespace Render {
class Color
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
namespace Scaleform { namespace Render {
class Cxform
{
public:
    void    SetIdentity();
    bool    IsIdentity() const;
};
}}
namespace Scaleform {
namespace GFx {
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
public:
    CheckResult(bool r)
        : Result(r)
    {
    }
public:
    void DoNotCheck() const;
private:
    bool Result;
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
    inline
    Value() : Flags(kUndefined)
    {
    }
    inline
    explicit Value(bool v);
    Value(const ASString& v);
    explicit Value(Object* v);
    ~Value();
public:
    Object* GetObjectA() const
    {
        return value.VS._1.VObj;
    }
public:
    static const Value& GetUndefined();
    static const Value& GetNull();
public:
    bool IsObject() const ;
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
typedef ArrayLH<Value>  ValueArray;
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
namespace Scaleform {
namespace GFx {
    class MovieImpl;
    class LoadProcess;
}
}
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
struct PtrReleaseProxy : public RefCountBase<PtrReleaseProxy<Stat>, Stat>
{
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat>
{
};
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_GC.h:578
template <int Stat>
inline
void RefCountBaseGC<Stat>::Release() const
{
    if (IsRefCntZero())
        return;
    Decrement();
    ReleaseInternal();
}
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
enum MultinameKindBits
{
    MN_NS_Mask      = 0x03,
    MN_NS_Qualified = 0x00,
    MN_NS_Runtime   = 0x01,
    MN_NS_Multi     = 0x02,
    MN_NameLate     = 0x04,
    MN_Attr         = 0x08
};
class Multiname
{
};
class StringView
{
};
}}}}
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
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class Code : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class MethodBodyInfo : public HasTraits
{
};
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
namespace Instances { namespace fl
{
    class XMLList;
}}
class VMFile;
class Multiname
{
public:
    Multiname(Instances::fl::Namespace& ns, const Value& name = Value::GetUndefined());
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
    Traits_ByteArray,
    Traits_Date,
    Traits_Function,
    Traits_Dictionary,
    Traits_Vector_int,
    Traits_Vector_uint,
    Traits_Vector_double,
    Traits_Vector_String,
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
    Traits_DisplayObject_End
};
namespace Instances
{
    namespace fl
    {
        class GlobalObjectCPP;
    }
}
enum FindPropAttr
{
    FindGet,
    FindSet,
    FindCall,
};
class Object : public GASRefCountBase
{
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
};
class Class : public Object
{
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
    typedef SlotInfo ValueType;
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
    virtual bool IsGlobal() const;
public:
    enum QNameFormat { qnfWithColons, qnfWithDot };
    virtual ASString GetName() const = 0;
    virtual ASString GetQualifiedName(QNameFormat f = qnfWithColons) const = 0;
public:
    virtual unsigned GetFixedMemSize() const;
public:
    virtual VMAbcFile* GetFilePtr() const;
public:
    virtual CheckResult SetupSlotValues(Object& ) const;
    virtual Instances::fl::GlobalObjectScript* GetGlobalObjectScript() const;
protected:
    virtual void InitOnDemand() const;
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
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
    public:
        virtual void MakeObject(Value& result, Traits& t);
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
    class Function : public CTraits
    {
    };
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
namespace Instances { namespace fl
{
    class Namespace : public GASRefCountBase
    {
    public:
        Abc::NamespaceKind GetKind() const      { return static_cast<Abc::NamespaceKind>(Kind); }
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
        VM&                             VMRef;
        ASString                        Uri;
    };
}}
namespace InstanceTraits { namespace fl
{
    class Namespace : public fl::Object
    {
    public:
        Instances::fl::Namespace& GetInternedInstance(Abc::NamespaceKind kind, const ASString& uri,
            const Value& prefix = Value::GetUndefined());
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
template<class C, int SID = Stat_Default_Mem>
class MultinameHash
{
    struct Key
    {
        ASString                         Name;
        SPtr<const Instances::fl::Namespace> pNs;
        Key(const ASString& name, const Instances::fl::Namespace* ns) : Name(name), pNs(ns) { }
        struct HashFunctor
        {
            UPInt operator()(const Key& key) const
            { return key.Name.GetHash() ^ key.pNs->GetHash(); }
        };
    };
    typedef HashDH<Key, C, typename Key::HashFunctor, SID> TContainer;
    TContainer Entries;
public:
    C*  Get(const ASString& name, const Instances::fl::Namespace& ns);
    void Add(const ASString& name, const Instances::fl::Namespace& ns, const C& val)
    {
        Entries.Add(Key(name, &ns), val);
    }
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
namespace InstanceTraits
{
    namespace fl
    {
        class GlobalObject;
    }
}
typedef MultinameHash<ClassTraits::Traits*, StatMV_VM_VM_Mem>   TClassTraitsCache;
class VMAppDomain : public GASRefCountBase
{
public:
    ClassTraits::Traits** GetClassTrait(const ASString& name, const Instances::fl::Namespace& ns);
    void AddClassTrait(const ASString& name, const Instances::fl::Namespace& ns, ClassTraits::Traits* val);
public:
    VMAppDomain*        ParentDomain;
    TClassTraitsCache   ClassTraitsSet;
};
class VM : public NewOverrideBase<StatMV_VM_VM_Mem>
{
    friend class MovieRoot;
public:
    virtual ~VM();
public:
    const ClassTraits::Traits* GetRegisteredClassTraits(const ASString& name, const Instances::fl::Namespace& ns, VMAppDomain& appDomain);
    const ClassTraits::Traits* Resolve2ClassTraits(const ASString& name, const Instances::fl::Namespace& ns, VMAppDomain& appDomain);
public:
    typedef ValueStack OpStackType;
    typedef ArrayPagedCC<CallFrame, 6, 64, StatMV_VM_VM_Mem> CallStackType;
public:
    StringManager& GetStringManager() const
    {
        return StringManagerRef;
    }
public:
    const ClassTraits::fl::Namespace& GetClassTraitsNamespace() const
    {
        return *TraitsNamespace;
    }
public:
    bool IsException() const;
    void OutputAndIgnoreException();
public:
    Instances::fl::Namespace& GetInternedNamespace(Abc::NamespaceKind kind, const char* name) const;
    Instances::fl::Namespace& GetInternedNamespace(Abc::NamespaceKind kind, const ASString& uri) const;
    Instances::fl::Namespace& GetPublicNamespace() const
    {
        return *PublicNamespace;
    }
public:
    CheckResult ConstructBuiltinValue(Value& v, const TypeInfo& ti,
        unsigned argc = 0, const Value* argv = 0);
public:
    Instances::fl::GlobalObjectCPP& GetGlobalObjectCPP()
    {
        return *GlobalObject;
    }
private:
    class GCGuard
    {
    };
public:
    VMAppDomain& GetCurrentAppDomain() const
    {
        return *CurrentDomain;
    }
    VMAppDomain& GetSystemAppDomain() const
    {
        return *SystemDomain;
    }
private:
    bool                LoadingAbcFile;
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
    SPtr<InstanceTraits::fl::GlobalObject>  TraitaGlobalObject;
    SPtr<Instances::fl::GlobalObjectCPP>    GlobalObject;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace TR
{
    class State : public NewOverrideBase<Stat_Default_Mem>
    {
    };
    class StackReader
    {
    };
    class MnReader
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
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class GlobalObject : public Instances::fl::Object
    {
    };
    class GlobalObjectCPP : public GlobalObject
    {
    public:
        ClassTraits::Traits* GetClassTraits(
            const ASString& name,
            const Namespace& ns);
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.cpp
const Value& Value::GetUndefined()
{
    static Value v;
    return v;
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_VM.cpp
inline void VMAppDomain::AddClassTrait(const ASString& name, const Instances::fl::Namespace& ns, ClassTraits::Traits* val)
{
    ClassTraitsSet.Add(name, ns, val);
}
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_VM.cpp (listing-verified partial inline of VMAppDomain::GetClassTrait)
inline const ClassTraits::Traits* VM::GetRegisteredClassTraits(const ASString& name, const Instances::fl::Namespace& ns, VMAppDomain& appDomain)
{
    ClassTraits::Traits** r = 0;
    if (appDomain.ParentDomain != 0)
        r = appDomain.ParentDomain->GetClassTrait(name, ns);
    if (r == 0)
        r = appDomain.ClassTraitsSet.Get(name, ns);
    return r ? *r : 0;
}
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_VM.cpp
inline const ClassTraits::Traits* VM::Resolve2ClassTraits(const ASString& name, const Instances::fl::Namespace& ns, VMAppDomain& appDomain)
{
    const ClassTraits::Traits* result = GetRegisteredClassTraits(name, ns, appDomain);
    if (result == 0)
    {
        ClassTraits::Traits* r = GetGlobalObjectCPP().GetClassTraits(name, ns);
        result = r;
        if (result)
            GetSystemAppDomain().AddClassTrait(name, ns, r);
    }
    return result;
}
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_VM.cpp
inline Instances::fl::Namespace& VM::GetInternedNamespace(Abc::NamespaceKind kind,
                                               const ASString& uri) const
{
    if (uri.IsEmpty() && kind == Abc::NS_Public)
        return GetPublicNamespace();
    InstanceTraits::fl::Namespace& nsInstanceTraits = static_cast<InstanceTraits::fl::Namespace&>(GetClassTraitsNamespace().GetInstanceTraits());
    return nsInstanceTraits.GetInternedInstance(kind, uri, Value::GetUndefined());
}
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_VM.cpp
inline Instances::fl::Namespace& VM::GetInternedNamespace(Abc::NamespaceKind kind,
                                               const char* name) const
{
    if (!name) name = "";
    return GetInternedNamespace(kind, GetStringManager().CreateString(name));
}
CheckResult VM::ConstructBuiltinValue(Value& v, const TypeInfo& ti, unsigned argc, const Value* argv)
{
    bool result = false;
    const ClassTraits::Traits* ctr = Resolve2ClassTraits(
        GetStringManager().CreateConstString(ti.GetName()),
        GetInternedNamespace(Abc::NS_Public, ti.GetPkgName()),
        GetCurrentAppDomain()
        );
    if (ctr)
    {
        InstanceTraits::Traits& itr = ctr->GetInstanceTraits();
        itr.MakeObject(v, itr);
        v.GetObjectA()->AS3Constructor(argc, argv);
        result = true;
    }
    return result;
}
}}}
