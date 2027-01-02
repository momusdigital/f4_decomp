// src/f4staging/f4blk_1421a0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <new>

// @f4 0x1421a6030
namespace f4m_1421a6030 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421a6030
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
typedef __int64             SInt64;
}
namespace Scaleform {
    typedef double  Double;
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
    enum MemReportType
    {
        MemReportBrief,
        MemReportFull,
        MemReportFileSummary,
        MemReportHeapDetailed
    };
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
    static void* __stdcall Alloc(UPInt size)                                       { return DAT_146577eb0->Alloc(size); }
    static void* __stdcall AllocAutoHeap(const void *p, UPInt size, const AllocInfo& info)              { return DAT_146577eb0->AllocAutoHeap(p, size, &info); }
    static void         __stdcall Free(void *p)                    { return DAT_146577eb0->Free(p); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
public:
    void* operator new(UPInt sz) { void *p = Scaleform::Memory::Alloc((sz)); return p; }   void* operator new(UPInt sz, Scaleform::MemAddressPtr adr) { void *p = Scaleform::Memory::AllocAutoHeap(adr, sz, Scaleform::AllocInfo(Stat,"Src/Kernel/SF_Memory.h",228)); return p; }       void operator delete(void *p) { ; Scaleform::Memory::Free((p)); }       void operator delete(void *p, Scaleform::MemAddressPtr) ;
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
    void Resize(UPInt newSize);
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    void    Clear()                     ;
    void    Resize(UPInt newSize)       { Data.Resize(newSize); }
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
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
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
template<typename T, int PageSh=6, int PtrPoolInc=64, int SID=Stat_Default_Mem>
class ArrayPagedCC :
    public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T, SID> >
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
        char    Data[1];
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
    String(const char* data, UPInt buflen);
    ~String()
    {
        GetData()->Release();
    }
    const char* ToCStr() const          { return GetData()->Data; }
    static bool HasAbsolutePath(const char* path);
    bool    HasAbsolutePath() const { return HasAbsolutePath(ToCStr()); }
    void        operator =  (const String& src);
    String      operator +  (const String& src)  const;
};
class StringDataPtr
{
protected:
    const char* pStr;
    UPInt       Size;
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
public:
     void    Release();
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
        if (pObject) pObject->Release();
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
    unsigned            Size;
    ASStringManager*   GetManager() const
    {
        return pManager;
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
    ASStringNode*  pNode;
};
class ASConstString : protected ASStringNodeHolder
{
public:
    const char* ToCStr() const          { return pNode->pData; }
    bool        IsNull() const;
    ASStringManager*    GetManager() const { return pNode->GetManager(); }
    unsigned        GetLength() const;
};
class ASString : public ASConstString
{
public:
    ~ASString()
    {
        pNode->Release();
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
    ASStringNode    NullStringNode;
public:
    ASStringNode* GetNullStringNode() { return &NullStringNode;  }
};
inline
bool ASConstString::IsNull() const
{
    return pNode == GetManager()->GetNullStringNode();
}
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
class VMAppDomain;
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
public:
    ~SPtr()
    {
        Release();
    }
public:
    operator ObjType*() const
    {
        return pObject;
    }
private:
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
};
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
    class MiInd
    {
    };
    class MbiInd
    {
    };
}
}}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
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
template <int Stat> class RefCountCollector;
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
    unsigned Decrement() const
    {;
        return ((--RefCount) & Mask_RefCount);
    }
private:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
    bool IsRefCntZero() const { return (RefCount & Mask_RefCount) == 0; }
    void ReleaseInternal() const;
private:
    void Release() const;
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat>
{
};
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
class NamespaceInfo
{
private:
    NamespaceKind   Kind;
    StringDataPtr   NameURI;
};
class NamespaceSetInfo
{
};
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
class ConstPool : public NewOverrideBase<StatMV_VM_AbcConstPool_Mem>
{
public:
    typedef ArrayLH_POD<SInt32, StatMV_VM_AbcConstPool_Mem> IntType;
    typedef ArrayLH_POD<UInt32, StatMV_VM_AbcConstPool_Mem> UIntType;
    typedef ArrayLH<Multiname, StatMV_VM_AbcConstPool_Mem> MultinamesType;
    typedef ArrayLH<StringView, StatMV_VM_AbcConstPool_Mem> StringsType;
    typedef ArrayLH<NamespaceInfo, StatMV_VM_AbcConstPool_Mem> NamespaceType;
    typedef ArrayLH_POD<NamespaceSetInfo, StatMV_VM_AbcConstPool_Mem> NamespaceSetType;
private:
    UInt32              DoubleCount;
    const UInt8*        Doubles;
    IntType             ConstInt;
    UIntType            ConstUInt;
    StringsType         ConstStr;
    NamespaceType       ConstNamespace;
    NamespaceSetType    const_ns_set;
    MultinamesType      const_multiname;
    const NamespaceInfo any_namespace;
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class MethodBodyInfo;
class MethodInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class MethodTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
private:
    ArrayLH_POD<MethodInfo*, StatMV_VM_AbcFile_Mem> Info;
};
class MetadataInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class MetadataTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
private:
    ArrayLH_POD<MetadataInfo*, StatMV_VM_AbcFile_Mem> Info;
};
class TraitInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class TraitTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
private:
    ArrayLH_POD<TraitInfo*, StatMV_VM_AbcFile_Mem> TraitInfos;
};
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasCode : public HasTraits
{
};
class ClassTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
private:
    ArrayLH_POD<ClassInfo*, StatMV_VM_AbcFile_Mem> Info;
};
class ScriptInfo : public HasCode
{
};
class ScriptTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
private:
    ArrayLH_POD<ScriptInfo*, StatMV_VM_AbcFile_Mem> Info;
};
class MethodBodyTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
private:
    ArrayLH_POD<MethodBodyInfo*, StatMV_VM_AbcFile_Mem> Info;
};
class File : public NewOverrideBase<StatMV_VM_AbcFile_Mem>, public RefCountImpl
{
public:
    File();
public:
    void SetDataSize(UInt32 value)
    {
        DataSize = value;
    }
public:
    void SetSource(const String& src)
    {
        Source = src;
    }
private:
    UInt32          DataSize;
    String          Source;
    UInt16          MinorVersion;
    ConstPool       Const_Pool;
    MethodTable     Methods;
    MetadataTable   Metadata;
    TraitTable      Traits;
    ClassTable      AS3_Classes;
    ScriptTable     Scripts;
    MethodBodyTable MethodBodies;
};
class Reader : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
public:
    Reader(const UInt8* data, UPInt size)
    : Size(size)
    , CP(data)
    {
    }
public:
    bool Read(File& obj);
private:
    const UPInt     Size;
    const UInt8*    CP;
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
};
}}}
namespace Scaleform {
template<class T> class AutoPtr
{
public:
    AutoPtr(T* p = 0) : pObject(p), Owner(true) {}
    ~AutoPtr(void) { Reset(); }
    T* operator->()     const { return  pObject; }
    T* Release()
    {
        Owner = false;
        return pObject;
    }
    void Reset(T* p = 0, bool owner = true)
    {
        if (pObject != p)
        {
            if (pObject && Owner)
                delete Release();
            pObject = p;
        }
        Owner = p != 0 && owner;
     }
private:
    T*   pObject;
    bool Owner;
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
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
    const Traits& GetTraits() const
    {
        return *pTraits;
    }
    VM& GetVM() const;
protected:
    struct UserDataHolder : public NewOverrideBase<StatMV_VM_Instance_Mem>
    {
    };
private:
    SPtr<Traits>    pTraits;
    DynAttrsType    DynAttrs;
    UserDataHolder* pUserDataHolder;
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
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VSBase
{
};
class ValueStack : public VSBase
{
};
class VRFBase
{
};
class ValueRegisterFile : public VRFBase
{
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
class CallFrame : public NewOverrideBase<StatMV_VM_CallFrame_Mem>
{
};
class XMLSupport : public GASRefCountBase
{
};
class VM : public NewOverrideBase<StatMV_VM_VM_Mem>
{
public:
    enum ErrorID
    {
        eOutOfMemoryError                               = 1000,
        eNotImplementedError                            = 1001,
        eInvalidPrecisionError                          = 1002,
        eInvalidRadixError                              = 1003,
        eInvokeOnIncompatibleObjectError                = 1004,
        eArrayIndexNotIntegerError                      = 1005,
        eCallOfNonFunctionError                         = 1006,
        eConstructOfNonFunctionError                    = 1007,
        eAmbiguousBindingError                          = 1008,
        eConvertNullToObjectError                       = 1009,
        eConvertUndefinedToObjectError                  = 1010,
        eIllegalOpcodeError                             = 1011,
        eLastInstExceedsCodeSizeError                   = 1012,
        eFindVarWithNoScopeError                        = 1013,
        eClassNotFoundError                             = 1014,
        eIllegalSetDxns                                 = 1015,
        eDescendentsError                               = 1016,
        eScopeStackOverflowError                        = 1017,
        eScopeStackUnderflowError                       = 1018,
        eGetScopeObjectBoundsError                      = 1019,
        eCannotFallOffMethodError                       = 1020,
        eInvalidBranchTargetError                       = 1021,
        eIllegalVoidError                               = 1022,
        eStackOverflowError                             = 1023,
        eStackUnderflowError                            = 1024,
        eInvalidRegisterError                           = 1025,
        eSlotExceedsCountError                          = 1026,
        eMethodInfoExceedsCountError                    = 1027,
        eDispIdExceedsCountError                        = 1028,
        eDispIdUndefinedError                           = 1029,
        eStackDepthUnbalancedError                      = 1030,
        eScopeDepthUnbalancedError                      = 1031,
        eCpoolIndexRangeError                           = 1032,
        eCpoolEntryWrongTypeError                       = 1033,
        eCheckTypeFailedError                           = 1034,
        eIllegalSuperCallError                          = 1035,
        eCannotAssignToMethodError                      = 1037,
        eRedefinedError                                 = 1038,
        eCannotVerifyUntilReferencedError               = 1039,
        eCantUseInstanceofOnNonObjectError              = 1040,
        eIsTypeMustBeClassError                         = 1041,
        eInvalidMagicError                              = 1042,
        eInvalidCodeLengthError                         = 1043,
        eInvalidMethodInfoFlagsError                    = 1044,
        eUnsupportedTraitsKindError                     = 1045,
        eMethodInfoOrderError                           = 1046,
        eMissingEntryPointError                         = 1047,
        ePrototypeTypeError                             = 1049,
        eConvertToPrimitiveError                        = 1050,
        eIllegalEarlyBindingError                       = 1051,
        eInvalidURIError                                = 1052,
        eIllegalOverrideError                           = 1053,
        eIllegalExceptionHandlerError                   = 1054,
        eWriteSealedError                               = 1056,
        eIllegalSlotError                               = 1057,
        eIllegalOperandTypeError                        = 1058,
        eClassInfoOrderError                            = 1059,
        eClassInfoExceedsCountError                     = 1060,
        eNumberOutOfRangeError                          = 1061,
        eWrongArgumentCountError                        = 1063,
        eCannotCallMethodAsConstructor                  = 1064,
        eUndefinedVarError                              = 1065,
        eFunctionConstructorError                       = 1066,
        eIllegalNativeMethodBodyError                   = 1067,
        eCannotMergeTypesError                          = 1068,
        eReadSealedError                                = 1069,
        ePropertyNotFoundError                          = 1069,
        eCallNotFoundError                              = 1070,
        eAlreadyBoundError                              = 1071,
        eZeroDispIdError                                = 1072,
        eDuplicateDispIdError                           = 1073,
        eConstWriteError                                = 1074,
        eMathNotFunctionError                           = 1075,
        eMathNotConstructorError                        = 1076,
        eWriteOnlyError                                 = 1077,
        eIllegalOpMultinameError                        = 1078,
        eIllegalNativeMethodError                       = 1079,
        eIllegalNamespaceError                          = 1080,
        eReadSealedErrorNs                              = 1081,
        eNoDefaultNamespaceError                        = 1082,
        eXMLPrefixNotBound                              = 1083,
        eXMLBadQName                                    = 1084,
        eXMLUnterminatedElementTag                      = 1085,
        eXMLOnlyWorksWithOneItemLists                   = 1086,
        eXMLAssignmentToIndexedXMLNotAllowed            = 1087,
        eXMLMarkupMustBeWellFormed                      = 1088,
        eXMLAssigmentOneItemLists                       = 1089,
        eXMLMalformedElement                            = 1090,
        eXMLUnterminatedCData                           = 1091,
        eXMLUnterminatedXMLDecl                         = 1092,
        eXMLUnterminatedDocTypeDecl                     = 1093,
        eXMLUnterminatedComment                         = 1094,
        eXMLUnterminatedAttribute                       = 1095,
        eXMLUnterminatedElement                         = 1096,
        eXMLUnterminatedProcessingInstruction           = 1097,
        eXMLNamespaceWithPrefixAndNoURI                 = 1098,
        eRegExpFlagsArgumentError                       = 1100,
        eNoScopeError                                   = 1101,
        eIllegalDefaultValue                            = 1102,
        eCannotExtendFinalClass                         = 1103,
        eXMLDuplicateAttribute                          = 1104,
        eCorruptABCError                                = 1107,
        eInvalidBaseClassError                          = 1108,
        eDanglingFunctionError                          = 1109,
        eCannotExtendError                              = 1110,
        eCannotImplementError                           = 1111,
        eCoerceArgumentCountError                       = 1112,
        eInvalidNewActivationError                      = 1113,
        eNoGlobalScopeError                             = 1114,
        eNotConstructorError                            = 1115,
        eApplyError                                     = 1116,
        eXMLInvalidName                                 = 1117,
        eXMLIllegalCyclicalLoop                         = 1118,
        eDeleteTypeError                                = 1119,
        eDeleteSealedError                              = 1120,
        eDuplicateMethodBodyError                       = 1121,
        eIllegalInterfaceMethodBodyError                = 1122,
        eFilterError                                    = 1123,
        eInvalidHasNextError                            = 1124,
        eOutOfRangeError                                = 1125,
        eVectorFixedError                               = 1126,
        eTypeAppOfNonParamType                          = 1127,
        eWrongTypeArgCountError                         = 1128,
        eFileOpenError                                  = 1500,
        eFileWriteError                                 = 1501,
        eScriptTimeoutError                             = 1502,
        eScriptTerminatedError                          = 1503,
        eEndOfFileError                                 = 1504,
        eStringIndexOutOfBoundsError                    = 1505,
        eInvalidRangeError                              = 1506,
        eNullArgumentError                              = 1507,
        eInvalidArgumentError                           = 1508,
        eShellCompressedDataError                       = 1509,
        eArrayFilterNonNullObjectError                  = 1510,
        eParamRangeError                                = 2006,
        eNullPointerError                               = 2007,
        eInvalidEnumError                               = 2008,
        eCannotInstantiateError                         = 2012,
        eArgumentError                                  = 2015,
        eAddObjectItselfError                           = 2024,
        eMustBeChildError                               = 2025,
        eMustBeNonNegative                              = 2027,
        eEOFError                                       = 2030,
        eCompressedDataError                            = 2058,
        eIllegalOperationError                          = 2077,
        eProxyGetPropertyError                          = 2088,
        eProxySetPropertyError                          = 2089,
        eProxyCallPropertyError                         = 2090,
        eProxyHasPropertyError                          = 2091,
        eProxyDeletePropertyError                       = 2092,
        eProxyGetDescendantsError                       = 2093,
        eProxyNextNameIndexError                        = 2105,
        eProxyNextNameError                             = 2106,
        eProxyNextValueError                            = 2107,
        eSceneNotFound                                  = 2108,
        eFrameLabelNotFoundInScene                      = 2109,
        eSWFHasInvalidData                              = 2136,
    };
public:
    SPtr<VMAbcFile> LoadFile(const Ptr<Abc::File>& file, VMAppDomain& appDomain, bool to_execute = false);
public:
    class Error
    {
    public:
        Error(VM::ErrorID id, VM& vm);
    private:
        VM::ErrorID ID;
        ASString Message;
    };
public:
    void FUN_1420d83f0(const Error& e);
    void FUN_1420d8800(const Error& e);
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
template <typename A0>
struct DefArgs1
{
};
template <typename A0, typename A1>
struct DefArgs2 : public DefArgs1<A0>
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
struct NamespaceKey
{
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
namespace Instances { namespace fl
{
    class Domain : public Instances::fl::Object
    {
    public:
        const String& GetPath() const
        {
            return Path;
        }
    public:
        void load(bool& result, const ASString& fileName);
        SPtr<VMAppDomain>           VMDomain;
        String                      Path;
        ArrayLH<UInt8, Mem_Stat>    FileData;
    };
}}
}}}
namespace Scaleform {
class FileConstants
{
public:
    enum OpenFlags
    {
        Open_Read       = 1,
        Open_Write      = 2,
        Open_ReadWrite  = 3,
        Open_Truncate   = 4,
        Open_Create     = 8,
        Open_CreateOnly = 24,
        Open_Buffered    = 32
    };
    enum Modes
    {
        Mode_Read       = 0444,
        Mode_Write      = 0222,
        Mode_Execute    = 0111,
        Mode_ReadWrite  = 0666
    };
};
class File : public RefCountBase<File, Stat_Default_Mem>, public FileConstants
{
public:
    virtual const char* GetFilePath()                                                        = 0;
    virtual bool        IsValid()                                                           = 0;
    virtual bool        IsWritable()                                                        = 0;
    virtual int         Tell ()                                                             = 0;
    virtual SInt64      LTell ()                                                            = 0;
    virtual int         GetLength ()                                                        = 0;
    virtual SInt64      LGetLength ()                                                       = 0;
    virtual int         GetErrorCode()                                                      = 0;
    virtual int         Write(const UByte *pbufer, int numBytes)                           = 0;
    virtual int         Read(UByte *pbufer, int numBytes)                                  = 0;
};
class DelegatedFile : public File
{
protected:
    Ptr<File>     pFile;
public:
    virtual const char* GetFilePath()                                           ;
    virtual bool        IsValid()                                               ;
    virtual bool        IsWritable()                                            ;
    virtual int         Tell()                                                  ;
    virtual SInt64      LTell()                                                 ;
    virtual int         GetLength()                                             { return pFile->GetLength(); }
    virtual SInt64      LGetLength()                                            ;
    virtual int         GetErrorCode()                                          ;
    virtual int         Write(const UByte *pbuffer, int numBytes)              ;
    virtual int         Read(UByte *pbuffer, int numBytes)                     { return pFile->Read(pbuffer,numBytes); }
};
}
namespace Scaleform {
class SysFile : public DelegatedFile
{
public:
     SysFile();
     bool  Open(const String& path, int flags = Open_Read|Open_Buffered, int mode = Mode_ReadWrite);
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    void Domain::load(bool& result, const ASString& fileName)
    {
        result = false;
        SysFile file;
        VM& vm = GetVM();
        if (fileName.IsNull())
            return GetVM().FUN_1420d8800(VM::Error(VM::eNullArgumentError, vm ));
        String name(String(fileName.ToCStr(), fileName.GetLength()));
        if (!name.HasAbsolutePath())
            name = GetPath() + name;
        if (file.Open(name))
        {
            const int size = file.GetLength();
            FileData.Resize(size);
            const int read = file.Read((UByte*)&FileData[0], size);
            if (read == size)
            {
                AutoPtr<Abc::Reader> reader(new Abc::Reader(&FileData[0], size));
                Ptr<Abc::File> pfile = *new((Scaleform::MemAddressPtr)((void*)this)) Abc::File();
                pfile->SetSource(fileName.ToCStr());
                pfile->SetDataSize(size);
                result = reader->Read(*pfile);
                if (result)
                    vm.LoadFile(pfile, *VMDomain);
            }
            if (!result)
                FileData.Clear();
        }
        else
            vm.FUN_1420d83f0(VM::Error(VM::eFileOpenError, GetVM() ));
    }
}}
}}}
}   // namespace f4m_1421a6030

// @f4 0x1421a6340
namespace f4m_1421a6340 {
// src: PC_PDB_2019 0x1421a6340
// Scaleform::GFx::AS3::Instances::fl::Domain::loadBytes

typedef unsigned __int64 UInt64;
typedef unsigned int UInt32;
typedef unsigned char UInt8;

namespace Scaleform {

class RefCountVImpl {
public:
    void Release() throw();
};

class MemoryHeap {
public:
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0;
    virtual void v03() = 0; virtual void v04() = 0; virtual void v05() = 0;
    virtual void v06() = 0; virtual void v07() = 0; virtual void v08() = 0;
    virtual void v09() = 0;
    virtual void* AllocateStream(UInt64 size, UInt64 align) throw() = 0;
    virtual void v11() = 0;
    virtual void Deallocate(void* ptr) throw() = 0;
    virtual void v13() = 0;
    virtual void* AllocateGC(void* owner, UInt64 size, const UInt32* id) throw() = 0;
};

extern "C" { extern MemoryHeap* DAT_146577eb0; }

class String {
    struct DataDesc {
        UInt64 Size;
        long RefCount;
        char Data[1];
    };
    union { DataDesc* pData; UInt64 HeapTypeBits; };
public:
    String(const char* text) throw();
    void operator=(const String& other) throw();
    ~String() throw() {
        DataDesc* block = reinterpret_cast<DataDesc*>(reinterpret_cast<UInt64>(pData) & ~static_cast<UInt64>(3));
        if (_InterlockedDecrement(&block->RefCount) == 0)
            DAT_146577eb0->Deallocate(block);
    }
};

struct ArrayDefaultPolicy {};
template<class T, unsigned int N> struct AllocatorLH {};

template<class T, class A, class P> struct ArrayDataBase {
    T* Data;
    UInt64 Size;
    UInt64 Capacity;
    void Reserve(const void* src, UInt64 count) throw();
    void Clear() {
        UInt64 oldSize = Size;
        if (0 < oldSize) {
            if (0 < (Capacity >> 1))
                Reserve(this, 0);
        }
        Size = 0;
    }
};

template<class T, class A, class P> struct ArrayData : ArrayDataBase<T, A, P> {
    void Resize(UInt64 count) throw();
};

template<class T> class Ptr {
public:
    T* pObject;
    Ptr(T* p) throw() : pObject(p) {}
    ~Ptr() throw() { if (pObject) pObject->Release(); }
};

namespace GFx { namespace AS3 {

class Value {
public:
    UInt64 Flags;
    UInt64 Bonus;
    UInt64 value[2];
};

template<unsigned int N> class RefCountBaseGC {
    template<class T> friend class SPtr;
    void ReleaseInternal() const throw();
public:
    void* vtbl_;
    char pad_[0x20 - 8];
    unsigned int refCount_;
};

class VMAbcFile : public RefCountBaseGC<328> {};

template<class T> class SPtr {
public:
    T* pObject;
    SPtr() : pObject(0) {}
    ~SPtr() throw() {
        T* p = pObject;
        if (!p) return;
        if ((UInt64)p & 1) return;
        unsigned int refs = p->refCount_;
        if ((refs & 0x3fffff) != 0) {
            --refs;
            p->refCount_ = refs;
            p->ReleaseInternal();
        }
    }
};

class VMAppDomain {};

namespace Abc {

class File : public Scaleform::RefCountVImpl {
public:
    File() throw();
    char pad0_[0x10];
    UInt32 DataSize;
    char pad1_[4];
    Scaleform::String Source;
};

class Reader {
public:
    UInt64 size;
    const UInt8* data;
    Reader(UInt64 s, const UInt8* d) throw() : size(s), data(d) {}
    bool Read(File& file) throw();
};

} // namespace Abc

template<class T> class AutoPtr {
public:
    T* ptr;
    AutoPtr(T* p) throw() : ptr(p) {}
    ~AutoPtr() throw() { if (ptr) DAT_146577eb0->Deallocate(ptr); }
    T* operator->() throw() { return ptr; }
};

class VM {
public:
    SPtr<VMAbcFile> LoadFile(const Ptr<Abc::File>& file, VMAppDomain& domain, bool flag) throw();
};

struct VMHolder {
    char pad_[0x80];
    VM* vm;
};

namespace Instances { namespace fl_utils {

class ByteArray {
public:
    char pad_[0x48];
    UInt32 Length;
    char pad1_[4];
    UInt8* DataPtr;
};

}} // namespace Instances::fl_utils

namespace Instances { namespace fl {

class Domain {
    char pad0_[0x28];
    VMHolder* holder_;
    char pad1_[0x10];
    VMAppDomain* VMDomain;
    Scaleform::String Path;
    Scaleform::ArrayData<UInt8, Scaleform::AllocatorLH<UInt8, 328>, Scaleform::ArrayDefaultPolicy> FileData;
public:
    void loadBytes(const Value& value, fl_utils::ByteArray* byteArray);
};

}} // namespace Instances::fl
}} // namespace GFx::AS3
} // namespace Scaleform

void Scaleform::GFx::AS3::Instances::fl::Domain::loadBytes(
    const Scaleform::GFx::AS3::Value& value,
    Scaleform::GFx::AS3::Instances::fl_utils::ByteArray* byteArray)
{
    UInt32 size = byteArray->Length;
    FileData.Resize(size);
    memcpy(FileData.Data, byteArray->DataPtr, size);

    void* rmem = DAT_146577eb0->AllocateStream(0x10, 0);
    AutoPtr<Abc::Reader> reader(rmem ? new (rmem) Abc::Reader(size, FileData.Data) : 0);

    UInt32 id = 0x152;
    Abc::File* raw = static_cast<Abc::File*>(DAT_146577eb0->AllocateGC(this, 0x170, &id));
    {
        Ptr<Abc::File> pfile(raw ? new (raw) Abc::File() : 0);

        {
            Scaleform::String source("ByteArray");
            pfile.pObject->Source = source;
        }
        pfile.pObject->DataSize = size;

        bool ok = reader->Read(*pfile.pObject);
        if (ok) {
            holder_->vm->LoadFile(pfile, *VMDomain, false);
        } else {
            FileData.Clear();
        }
    }
}
}   // namespace f4m_1421a6340

// @f4 0x1421a69f0
namespace f4m_1421a69f0 {
// src: PC_PDB_2019 0x1421a69f0 (function name, class names)
// src: PDB 1.10.155 (members, parameter and local names, layouts, base classes, virtual slots, enum values, helpers)
namespace Scaleform
{
    // src: PDB 1.10.155 (slot Free)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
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
        virtual void Free(void* p) = 0;
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (members, DataDesc with members, Release, GetSize; constructor, destructor, GetData)
    class String
    {
    public:
        struct DataDesc
        {
            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                {
                    DAT_146577eb0->Free(this);
                }
            }

            unsigned __int64 Size;
            volatile long RefCount;
            char Data[1];
        };

        String(const char* text, unsigned __int64 length);
        ~String() { GetData()->Release(); }

        // the low two bits of the pointer carry the heap type
        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(reinterpret_cast<unsigned __int64>(pData) & ~3ull); }

        DataDesc* pData;
    };

    // src: PDB 1.10.155 (class)
    class RefCountImpl
    {
    public:
        virtual ~RefCountImpl();

        void FUN_14210ec90();   // RefCountImpl::Release (src: PDB 1.10.155)

        int RefCount;
    };

    template <class T, int Group> class RefCountBase;

    template <class T> class Ptr;

    namespace GFx
    {
        class Movie;
        class State;
        class LogState;
        class UrlNavigator;
    }

    // src: PDB 1.10.155 (base)
    template <>
    class RefCountBase<GFx::Movie, 327> : public RefCountImpl
    {
    };

    // src: PDB 1.10.155 (base)
    template <>
    class RefCountBase<GFx::State, 2> : public RefCountImpl
    {
    };

    // src: PDB 1.10.155 (member, constructor, destructor, conversion)
    template <>
    class Ptr<GFx::LogState>
    {
    public:
        ~Ptr();

        operator GFx::LogState*() const { return pObject; }

        GFx::LogState* pObject;
    };

    // src: PDB 1.10.155 (member, constructor, destructor, conversion)
    template <>
    class Ptr<GFx::UrlNavigator>
    {
    public:
        Ptr(GFx::UrlNavigator& object) : pObject(&object) {}
        ~Ptr();

        operator GFx::UrlNavigator*() const { return pObject; }

        GFx::UrlNavigator* pObject;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (base, member, StateType values)
        class State : public RefCountBase<State, 2>
        {
        public:
            enum StateType
            {
                State_UrlNavigator = 0x24
            };

            StateType SType;
        };

        template <class T> class LogBase;

        // src: PDB 1.10.155 (LogWarning)
        template <>
        class LogBase<LogState>
        {
        public:
            void LogWarning(const char* format, ...) const;
        };

        // src: PDB 1.10.155 (bases, member)
        class LogState : public State, public LogBase<LogState>
        {
        public:
            void* pLog;
        };

        // src: PDB 1.10.155 (base, slots)
        class UrlNavigator : public State
        {
        public:
            virtual void NavigateToUrl(const String& url) = 0;
        };

        // src: PDB 1.10.155 (class)
        class FileTypeConstants
        {
        };

        // src: PDB 1.10.155 (base, slots, GetLogState, GetUrlNavigator)
        class StateBag : public FileTypeConstants
        {
        public:
            virtual StateBag* GetStateBagImpl() const;
            virtual ~StateBag();
            virtual void SetState(State::StateType which, State* entry);
            virtual State* GetStateAddRef(State::StateType which) const;

            Ptr<LogState> GetLogState() const;
            Ptr<UrlNavigator> GetUrlNavigator() const
            {
                return *static_cast<UrlNavigator*>(GetStateAddRef(State::State_UrlNavigator));
            }
        };

        // src: PDB 1.10.155 (bases)
        class Movie : public RefCountBase<Movie, 327>, public StateBag
        {
        };

        // src: PDB 1.10.155 (base)
        class MovieImpl : public Movie
        {
        };

        // src: PDB 1.10.155 (member, GetMovieImpl)
        class ASMovieRootBase
        {
        public:
            MovieImpl* GetMovieImpl() const { return pMovieImpl; }

            uint8_t unknown000[0x10];
            MovieImpl* pMovieImpl;
        };

        // src: PDB 1.10.155 (members, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            void ReleaseNode();
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }

            const char* pData;
            uint8_t unknown008[0x10];
            unsigned long RefCount;
            uint8_t unknown01c[0x4];
            unsigned int Size;
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base, ToCStr, GetSize)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            const char* ToCStr() const { return pNode->pData; }
            unsigned int GetSize() const { return pNode->Size; }
        };

        // src: PDB 1.10.155 (base, constructor, destructor)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node)
            {
                pNode = node;
                pNode->AddRef();
            }
            ~ASString() { pNode->Release(); }
        };

        // src: PDB 1.10.155 (member, GetEmptyStringNode)
        class ASStringManager
        {
        public:
            ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }

            uint8_t unknown000[0x40];
            ASStringNode EmptyStringNode;
        };

        // src: PDB 1.10.155 (members, CreateEmptyString)
        template <class Kind, int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString CreateEmptyString() const { return ASString(pStringManager->GetEmptyStringNode()); }

            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        namespace AS3
        {
            enum BuiltinType
            {
                AS3Builtin_undefined = 1
            };

            // src: PDB 1.10.155 (base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            class Value;

            // src: PDB 1.10.155 (base)
            class MovieRoot : public ASMovieRootBase
            {
            };

            // src: PDB 1.10.155 (member, GetStringManager)
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }

                uint8_t unknown000[0x10];
                StringManager& StringManagerRef;
            };

            // src: PDB 1.10.155 (base, member, GetMovieImpl)
            class ASVM : public VM
            {
            public:
                MovieImpl* GetMovieImpl() const { return pMovieRoot->GetMovieImpl(); }

                uint8_t unknown018[0x2b8];
                MovieRoot* pMovieRoot;
            };

            // src: PDB 1.10.155 (member, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown000[0x80];
                VM* pVM;
            };

            template <class T> class SPtr;

            // src: PDB 1.10.155 (member, operator*)
            template <>
            class SPtr<Traits>
            {
            public:
                Traits& operator*() const { return *pObject; }

                Traits* pObject;
            };

            // src: PDB 1.10.155 (member, GetTraits, GetVM, GetStringManager)
            class Object
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }
                StringManager& GetStringManager() const { return GetVM().GetStringManager(); }

                uint8_t unknown000[0x28];
                SPtr<Traits> pTraits;
            };

            namespace Instances
            {
                namespace fl_net
                {
                    // src: PDB 1.10.155 (base, urlGet)
                    class URLRequest : public Object
                    {
                    public:
                        void urlGet(ASString& result);
                    };
                }

                namespace fl
                {
                    // src: PDB 1.10.155 (base, navigateToURL)
                    class GlobalObjectCPP : public Object
                    {
                    public:
                        void navigateToURL(const Value& result, fl_net::URLRequest* request, const ASString& window);
                    };
                }
            }
        }
    }

    inline Ptr<GFx::LogState>::~Ptr()
    {
        if (pObject)
        {
            pObject->FUN_14210ec90();
        }
    }

    inline Ptr<GFx::UrlNavigator>::~Ptr()
    {
        if (pObject)
        {
            pObject->FUN_14210ec90();
        }
    }

    namespace GFx
    {
        namespace AS3
        {
            namespace Instances
            {
                namespace fl
                {
                    void GlobalObjectCPP::navigateToURL(const Value& result, fl_net::URLRequest* request, const ASString& window)
                    {
                        // the navigator interface is a state of the movie; warn in the log when none is set
                        MovieImpl* movie = static_cast<const ASVM&>(GetVM()).GetMovieImpl();
                        UrlNavigator* opener = movie->GetUrlNavigator();
                        if (!opener)
                        {
                            LogState* sink = static_cast<const ASVM&>(GetVM()).GetMovieImpl()->GetLogState();
                            if (sink)
                            {
                                sink->LogWarning("navigateToURL failed! UrlNavigator state is not installed.");
                            }
                            return;
                        }

                        ASString url = request->GetStringManager().CreateEmptyString();
                        request->urlGet(url);
                        opener->NavigateToUrl(String(url.ToCStr(), url.GetSize()));
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1421a69f0

// @f4 0x1421a6d70
namespace f4m_1421a6d70 {
// src: PC_PDB_2019 0x1421a6d70
// Private minimal views of the Scaleform AS3 types involved.
namespace Scaleform {
namespace GFx {

class ASStringNode
{
public:
    const char* pData;              // 00
    void*       pUnknown08;         // 08
    void*       pUnknown10;         // 10
    int         RefCount;           // 18
    unsigned    HashFlags;          // 1C
    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }
};

class ASStringManagerData
{
public:
    void*        pUnknown00;        // 00
    void*        pUnknown08;        // 08
    void*        pUnknown10;        // 10
    void*        pUnknown18;        // 18
    void*        pUnknown20;        // 20
    void*        pUnknown28;        // 28
    void*        pUnknown30;        // 30
    void*        pUnknown38;        // 38
    ASStringNode EmptyStringNode;   // 40
};

class ASString
{
public:
    ASStringNode* pNode;
    explicit ASString(ASStringNode* n) : pNode(n) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
    const char* ToCStr() const { return pNode->pData; }
};

namespace AS3 {

class CheckResult
{
public:
    bool Result;
    operator bool() const { return Result; }
};

class Value
{
public:
    CheckResult Convert2String(ASString& result) const;
    unsigned long Flags;
    void* Bonus;
    void* value;      // 10, VU union
    void* valueExtra; // 18
};

class VM
{
public:
    void* pUnknown00;
    void* pUnknown08;
    struct StringManagerHolder* pHolder; // 10
};

struct StringManagerHolder
{
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    void* pUnknownE0;
    void* pUnknownE8;
    void* pUnknownF0;
    void* pUnknownF8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
    void* pUnknown160;
    void* pUnknown168;
    void* pUnknown170;
    void* pUnknown178;
    void* pUnknown180;
    void* pUnknown188;
    void* pUnknown190;
    void* pUnknown198;
    void* pUnknown1A0;
    void* pUnknown1A8;
    void* pUnknown1B0;
    void* pUnknown1B8;
    void* pUnknown1C0;
    void* pUnknown1C8;
    void* pUnknown1D0;
    void* pUnknown1D8;
    void* pUnknown1E0;
    void* pUnknown1E8;
    void* pUnknown1F0;
    void* pUnknown1F8;
    void* pUnknown200;
    ASStringManagerData* pStringManager; // 208
};

class Traits
{
public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    VM* pVM;             // 80
};

class Class
{
public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    Traits* pTraits;                // 28
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
};

namespace Instances {
namespace fl {
class Date
{
public:
    class Parser
    {
    public:
        Parser(const char* s);
        double MakeDate(int localTime) const;
        void* pUnknown00; void* pUnknown08; void* pUnknown10;
        void* pUnknown18; void* pUnknown20; void* pUnknown28;
    };
};
}
}

namespace Classes {
namespace fl {
class Date : public Class
{
public:
    void parse(double& result, const Value& s);
};

void Date::parse(double& result, const Value& s)
{
    ASString str(&pTraits->pVM->pHolder->pStringManager->EmptyStringNode);
    if (s.Convert2String(str))
    {
        Instances::fl::Date::Parser parsedDate(str.ToCStr());
        result = parsedDate.MakeDate(0);
    }
}
}
}

}
}
}
}   // namespace f4m_1421a6d70

// @f4 0x1421a6df0
namespace f4m_1421a6df0 {
// strncmp through its import thunk (this unit calls the thunk directly; bound in the shared symbol map)
int FUN_142936c92(const char* _Str1, const char* _Str2, size_t _MaxCount);

namespace Scaleform {
    typedef size_t UPInt;
    typedef ptrdiff_t SPInt;

    // src: PC_PDB_2019 (class name).  The heap's Free is its 13th virtual.
    class MemoryHeap {
    public:
        virtual void VirtualFunction00();
        virtual void VirtualFunction01();
        virtual void VirtualFunction02();
        virtual void VirtualFunction03();
        virtual void VirtualFunction04();
        virtual void VirtualFunction05();
        virtual void VirtualFunction06();
        virtual void VirtualFunction07();
        virtual void VirtualFunction08();
        virtual void VirtualFunction09();
        virtual void VirtualFunction10();
        virtual void VirtualFunction11();
        virtual void Free(void* ptr);
    };
}

extern Scaleform::MemoryHeap* DAT_146577eb0;   // Scaleform::Memory::pGlobalHeap
extern const char DAT_142d27270[];             // "0x"
extern const char DAT_142ec3980[];             // "0X"

namespace Scaleform {
    // src: PC_PDB_2019 (class and constructor names)
    class String {
    public:
        struct DataDesc {
            UPInt Size;
            volatile long RefCount;

            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0) {
                    DAT_146577eb0->Free(this);
                }
            }
        };

        String(const char* data);
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<UPInt>(3)); }

        UPInt HeapTypeBits;
    };

    // src: PC_PDB_2019 (namespace and function name)
    namespace UTF8Util {
        SPInt GetByteIndex(SPInt index, const char* putf8str, SPInt length);
    }

    namespace GFx {
        // src: PC_PDB_2019 (class name).  Reasoned layout.
        class ASStringNode {
        public:
            const char* pData;
            uint8_t unk08[0x20 - 0x08];
            unsigned int Size;
        };

        // src: PC_PDB_2019 (class name)
        class ASString {
        public:
            const char* ToCStr() const { return pNode->pData; }
            unsigned int GetSize() const { return pNode->Size; }

            ASStringNode* pNode;
        };

        // src: PC_PDB_2019 (namespace and function names)
        namespace ASUtils {
            unsigned long SkipWhiteSpace(const String& str);
        }
        namespace NumberUtil {
            double StringToDouble(const char* str, unsigned long strLen, unsigned long* endcharindex);
        }

        namespace AS3 {
            namespace Instances {
                namespace fl {
                    // src: PC_PDB_2019 (class name and member)
                    class GlobalObjectCPP {
                    public:
                        void parseFloat(double& result, const ASString& str);
                    };
                }
            }
        }
    }
}

using namespace Scaleform;
using namespace Scaleform::GFx;

// src: PC_PDB_2019 0x1421a6df0
void Scaleform::GFx::AS3::Instances::fl::GlobalObjectCPP::parseFloat(double& result, const ASString& str)
{
    const unsigned int uiLength = str.GetSize();
    unsigned long offset = 0;
    const char* pStr = str.ToCStr();
    {
        const String kStr(pStr);
        offset = static_cast<unsigned long>(UTF8Util::GetByteIndex(ASUtils::SkipWhiteSpace(kStr), pStr, uiLength));
    }

    // Hexadecimal is not a float.
    const char* pNumber = pStr + offset;
    if (FUN_142936c92(pNumber, DAT_142d27270, 2) == 0 || FUN_142936c92(pNumber, DAT_142ec3980, 2) == 0) {
        result = 0.0;
        return;
    }
    result = NumberUtil::StringToDouble(pNumber, uiLength - offset, &offset);
}
}   // namespace f4m_1421a6df0
