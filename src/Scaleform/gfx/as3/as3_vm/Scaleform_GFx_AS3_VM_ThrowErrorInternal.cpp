// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_VM.cpp:5810 (VM::ThrowErrorInternal),
//      AS3_VM.cpp:2236 (Resolve2ClassTraits), AS3_VM.cpp:1837 (VMAppDomain::GetClassTrait),
//      AS3_VM.cpp:4748 (VM::GetInternedNamespace), AS3_VM.h:1699 (VM::Error), AS3_VM.h:2287 (VM::Throw),
//      AS3_Value.h:345 (Value(SInt32)), AS3_Value.cpp:61 (Value(const ASString&)),
//      AS3_Object.cpp:160 (Value::ReleaseWeakRef), AS3_Object.h:626 (Object::AS3Constructor),
//      AS3_Instance.h:66 (InstanceTraits::Traits::MakeObject), AS3_Traits.h:370 (Traits virtuals),
//      Abc/AS3_Abc_Type.h:325 (TypeInfo), Abc/AS3_Abc_Type.h:133 (SPtr), AS3_GC.h:65 (RefCountBaseGC),
//      AS3_GC.h:1378 (WeakProxy), GFx_ASString.h:51 (ASStringNode), Kernel/SF_Hash.h:1115 (HashNode),
//      Kernel/SF_Memory.h:151 (Memory::Free), Kernel/SF_MemoryHeap.h:414 (MemoryHeap::Free),
//      Kernel/SF_RefCount.h:301 (Pickable)
// src: PC_PDB_2019 0x1420d8400
#include "f4_common.h"

void* operator new(size_t, void* p);
inline void operator delete(void* p, void* p2);

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64          SPInt;
typedef unsigned long    UInt32;
typedef unsigned short   UInt16;
typedef long             SInt32;
typedef unsigned char    UInt8;
typedef unsigned char    UByte;

inline UPInt SFstrlen(const char* str)
{
    return strlen(str);
}

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_MemoryHeap.h:301 (MemoryHeap virtual order, Free at slot 12)
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, void* sysAlloc);
    virtual void DestroyArena(UPInt arena);
    virtual bool ArenaIsEmpty(UPInt arena);
    virtual MemoryHeap* CreateHeap(const char* name, void* desc);
    virtual void SetLimitHandler(void* handler);
    virtual void SetLimit(UPInt newLimit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(UPInt size, const void* info);
    virtual void* Alloc(UPInt size, UPInt align, const void* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
};

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_Memory.h:103 (Memory), :151 (Memory::Free)
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
class Memory
{
public:
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

enum PickType { PickValue };

template <typename T>
class Pickable
{
public:
    Pickable() : pV(NULL) {}
    explicit Pickable(T* p) : pV(p) {}
    Pickable(T* p, PickType) : pV(p)
    {
        if (pV)
            pV->AddRef();
    }
    template <typename OT>
    Pickable(const Pickable<OT>& other) : pV(other.GetPtr()) {}
    T* GetPtr() const { return pV; }
private:
    T* pV;
};

template<class C>
class Ptr
{
    C* pObject;
};

template<class C, int SID>
struct AllocatorDH
{
};

template<class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    SPInt      NextInChain;
    UPInt      HashValue;
    C          Value;
    HashsetCachedNodeEntry()
        : NextInChain(-2) { }
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e)
        : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) { }
    HashsetCachedNodeEntry(const C& key, SPInt next)
        : NextInChain(next), Value(key) { }
    HashsetCachedNodeEntry(const typename C::NodeRef& keyRef, SPInt next)
        : NextInChain(next), Value(keyRef) { }
    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }
    UPInt GetCachedHash(UPInt maskValue) const { (void)maskValue; return HashValue; }
    void SetCachedHash(UPInt hashValue) { HashValue = hashValue; }
    void Clear();
    void Free() { Clear(); }
};

template<class C, class U, class HashF>
struct HashNode
{
    typedef HashNode<C, U, HashF> SelfType;
    typedef C FirstType;
    typedef U SecondType;
    C First;
    U Second;
    struct NodeRef
    {
        const C* pFirst;
        const U* pSecond;
        NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) { }
        NodeRef(const NodeRef& src) : pFirst(src.pFirst), pSecond(src.pSecond) { }
        inline UPInt GetHash() const { return HashF()(*pFirst); }
        operator const C& () const { return *pFirst; }
    };
    HashNode(const HashNode& src) : First(src.First), Second(src.Second) { }
    HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) { }
    void operator = (const NodeRef& src) { First = *src.pFirst; Second = *src.pSecond; }
    template<class K>
    bool operator == (const K& src) const { return (First == src); }
    template<class K>
    static UPInt CalcHash(const K& data) { return HashF()(data); }
    inline UPInt GetHash() const { return HashF()(First); }
    struct NodeHashF
    {
        template<class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
        template<class K>
        UPInt operator()(const K& data) const { return HashNode<C,U,HashF>::CalcHash(data); }
    };
};

template<class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
    enum { HashMinSize = 8 };
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;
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

template<class C, class HashF, class AltHashF, int SID, class Entry>
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
    void* pHeap;
public:
    typedef HashSetDH<C, HashF, AltHashF, SID, Entry> SelfType;
    typedef HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry> BaseType;
    template<class CRef>
    inline void Add(const CRef& key)
    {
        BaseType::Add(pHeap, key);
    }
};

template<class C, class U, class HashF, class Allocator, class HNode, class Entry, class Container>
class Hash
{
public:
    Container mHash;
    inline void Add(const C& key, const U& value)
    {
        typename HNode::NodeRef e(key, value);
        mHash.Add(e);
    }
};

template<class C, class U, class HashF, int SID, class HNode, class Entry>
class HashDH : public Hash<C, U, HashF, AllocatorDH<C, SID>, HNode, Entry,
    HashSetDH<HNode, typename HNode::NodeHashF, typename HNode::NodeAltHashF, SID, Entry> >
{
};

enum { Mem_Stat = 328 };

} // namespace Scaleform

namespace Scaleform { namespace GFx {

class ASStringManager;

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
    ASStringManager* GetManager() const { return pManager; }
    void AddRef() { RefCount++; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();
};

struct ASStringNodeHolder
{
    ASStringNodeHolder(ASStringNode* pnode = 0) : pNode(pnode) {}
    ASStringNodeHolder(const ASStringNodeHolder& other) : pNode(other.pNode) {}
    ASStringNode* pNode;
};

class ASString;

class ASConstString : protected ASStringNodeHolder
{
public:
    enum FlagConstants
    {
        Flag_HashMask = 0x00FFFFFF
    };
    explicit ASConstString(ASStringNode* pnode)
    : ASStringNodeHolder(pnode)
    {
    }
    explicit ASConstString(const ASString& other);
    ASConstString(const ASConstString& other)
    : ASStringNodeHolder(other)
    {
    }
    bool IsEmpty() const { return pNode->Size == 0; }
    bool IsNull() const;
    unsigned GetHashFlags() const { return pNode->HashFlags; }
    unsigned GetHash() const { return GetHashFlags() & Flag_HashMask; }
    ASStringNode* GetNode() const { return pNode; }
    ASStringManager* GetManager() const { return pNode->GetManager(); }
};

class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* pnode)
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
    bool operator == (const ASString& str) const
    {
        return pNode == str.pNode;
    }
};

inline
ASConstString::ASConstString(const ASString& other)
: ASStringNodeHolder(other.GetNode())
{
}

class ASStringManager
{
public:
    char pad[0x40];
    ASStringNode EmptyStringNode;
    ASStringNode NullStringNode;
    ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }
    ASStringNode* GetNullStringNode() { return &NullStringNode; }
    ASString CreateString(const char* pstr)
    {
        return ASString(CreateStringNode(pstr));
    }
    ASString CreateConstString(const char* pstr)
    {
        return ASString(CreateConstStringNode(pstr, SFstrlen(pstr), 0));
    }
    ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, UInt32 stringFlags);
    ASStringNode* CreateStringNode(const char* pstr);
};

// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ASString.h:841 (ASConstString::IsNull)
inline
bool ASConstString::IsNull() const { return pNode == GetManager()->GetNullStringNode(); }

class ASStringBuiltinManager
{
    ASStringNodeHolder Builtins[65];
    ASStringManager* pStringManager;
public:
    ASString CreateConstString(const char* pstr) const { return pStringManager->CreateConstString(pstr); }
    ASString CreateString(const char* pstr) const { return pStringManager->CreateString(pstr); }
    ASString CreateEmptyString() const { return ASString(pStringManager->GetEmptyStringNode()); }
};

namespace AS3 {

typedef GFx::ASStringBuiltinManager StringManager;

class Object;
class Class;
class WeakProxy;
class Value;
class Multiname;
class VMAbcFile;
class NamespaceInstanceFactory;
namespace Instances
{
    class Function;
    class ThunkFunction;
    namespace fl
    {
        class Namespace;
        class GlobalObjectCPP;
        class GlobalObjectScript;
        class XMLList;
    }
}

enum { StatMV_VM_VM_Mem = 329 };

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
}

struct TypeInfo
{
    UInt32 Flags;
    UInt16 InstanceSize;
    UInt16 ClassMethodNum;
    UInt16 ClassMemberNum;
    UInt16 InstanceMethodNum;
    UInt16 InstanceMemberNum;
    const char* GetName() const { return Name; }
    const char* GetPkgName() const { return PkgName; }
    const char* Name;
    const char* PkgName;
    const TypeInfo* Parent;
    const TypeInfo** Implements;
};

struct ThunkInfo
{
    void* Method;
    const TypeInfo** ArgType;
    const char* Name;
    const char* NamespaceName;
    const TypeInfo* GetResultType() const
    {
        return ArgType[0];
    }
};

} } } // namespace Scaleform::GFx::AS3 (reopened below)

namespace Scaleform { namespace GFx { namespace AS3 {

template <int Stat> class RefCountCollector;

template <int Stat = 2>
class RefCountBaseGC
{
    enum
    {
        Mask_State = 0x7,
        Shift_State = 28,
        Flag_ToBeFinalized = 0x0400000,
        Mask_RefCount = 0x03FFFFF
    };
    enum States
    {
        State_InUse = 0
    };
    void Increment() const
    {
        ++RefCount;
    }
    void SetState(States c) const
    {
        RefCount = (RefCount & ~(Mask_State << Shift_State)) |
                   (((UInt32)c & Mask_State) << Shift_State);
    }
public:
    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~Flag_ToBeFinalized;
    }
    inline void Release() const;
private:
    bool IsRefCntZero() const { return (RefCount & Mask_RefCount) == 0; }
    unsigned Decrement() const
    {
        return ((--RefCount) & Mask_RefCount);
    }
    void ReleaseInternal() const;
    typedef RefCountCollector<Stat>* Collector;
    typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild);
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
protected:
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC();
    union
    {
        mutable RefCountCollector<Stat>* _pRCC;
        mutable UPInt pRCCRaw;
    };
    union
    {
        mutable const RefCountBaseGC* pNext;
        mutable const RefCountBaseGC* pNextRoot;
    };
    mutable const RefCountBaseGC* pPrev;
    mutable UInt32 RefCount;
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

class GASRefCountBase : public RefCountBaseGC<Mem_Stat>
{
};

template <typename T>
class SPtr
{
public:
    typedef T ObjType;
    typedef SPtr<T> SelfType;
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
    SPtr(Pickable<ObjType> v)
        : pObject(v.GetPtr())
    {
    }
    SelfType& operator =(const SelfType& other)
    {
        return Set(other);
    }
    SelfType& operator =(ObjType* p)
    {
        return SetPtr(p);
    }
    SelfType& operator =(Pickable<ObjType> v)
    {
        return Pick(v);
    }
    SelfType& Pick(Pickable<ObjType> v)
    {
        if (v.GetPtr() != pObject)
        {
            Release();
            pObject = v.GetPtr();
        }
        return *this;
    }
    SelfType& SetPtr(ObjType* p)
    {
        if (p != pObject)
        {
            if (p)
                p->AddRef();
            Release();
            pObject = p;
        }
        return *this;
    }
    SelfType& Set(const SelfType& other)
    {
        if (&other != this)
        {
            other.AddRef();
            Release();
            pObject = other.pObject;
        }
        return *this;
    }
    ObjType* operator->() const
    {
        return pObject;
    }
    ObjType& operator*() const
    {
        return *pObject;
    }
    ObjType* GetPtr() const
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
            if ((UPInt)pObject & 1)
                pObject = (ObjType*)((UPInt)pObject - 1);
            else
            {
                pObject->Release();
            }
        }
    }
private:
    mutable ObjType* pObject;
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.h:102 (CheckResult)
class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    CheckResult(const CheckResult& other) : Result(other.Result) {}
    ~CheckResult() {}
    operator bool() const { return Result; }
    bool operator ==(bool v) const { return Result == v; }
    bool operator !() const { return !Result; }
    CheckResult& operator =(bool v) { Result = v; return *this; }
private:
    bool Result;
};

class Multiname;
class VMAbcFile;
struct AbsoluteIndex
{
    UInt32 Index;
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_GC.h:1378 (WeakProxy)
class WeakProxy
{
public:
    static void operator delete(void* p) { Memory::Free(p); }
    void Release() const
    {
        if (--RefCount == 0)
            delete this;
    }
private:
    mutable int RefCount;
    GASRefCountBase* pObject;
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.h:595 (Object virtual order, AS3Constructor at slot 11)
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
    virtual void Construct(Value& result, unsigned argc, const Value* argv, bool extCall = false) = 0;
    virtual void InitInstance(bool extCall = false) {}
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Traits.h:370 (Traits virtual order: IsGlobal..InitOnDemand)
class Traits : public GASRefCountBase
{
public:
    enum QNameFormat { qnfWithColons, qnfWithDot };
    virtual bool IsGlobal() const;
    virtual ASString GetName() const = 0;
    virtual ASString GetQualifiedName(QNameFormat f = qnfWithColons) const = 0;
    virtual unsigned GetFixedMemSize() const;
    virtual VMAbcFile* GetFilePtr() const;
    virtual CheckResult SetupSlotValues(Object& for_obj) const;
    virtual Instances::fl::GlobalObjectScript* GetGlobalObjectScript() const;
    virtual void InitOnDemand() const;
    char pad[0xa0];
};

namespace InstanceTraits
{
    // src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Instance.h:59 (InstanceTraits::Traits virtuals, MakeObject at slot 11)
    class Traits : public AS3::Traits
    {
    public:
        virtual void MakeObject(Value& result, Traits& t);
        virtual void AS3Constructor(const AS3::Traits& ot, const Value& _this, unsigned argc, const Value* argv) const;
        virtual bool SupportsInterface(const Traits& other) const;
    };
}
namespace ClassTraits
{
    class Traits;
}
class Value
{
public:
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
        kVTableIndClosure
    };
    enum { kindMask = 0x1F, weakRefMask = 0x200 };
    union Extra
    {
        Extra() : pWeakProxy(0) {}
        WeakProxy* pWeakProxy;
    };
    struct V1U
    {
        union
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
    };
    struct V2U
    {
        union
        {
            Object* VObj;
            const AS3::Traits* pTraits;
        };
    };
    struct VStruct
    {
        V1U _1;
        V2U _2;
    };
    union VU
    {
        VU() {}
        VU(SInt32 v) { VS._1.VInt = v; }
        VU(ASStringNode* v) { VS._1.VStr = v; }
        double VNumber;
        VStruct VS;
    };
    // src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.h:299 (Value copy constructor), :1539 (AddRef)
    Value(const Value& other)
    : Flags(other.Flags)
    , Bonus(other.Bonus)
    , value(other.value)
    {
        other.AddRef();
    }
    Value() : Flags(kUndefined)
    {
    }
    // src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.h:345 (Value(SInt32))
    explicit Value(SInt32 v)
    : Flags(kInt)
    , value(v)
    {
    }
    // src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.cpp:61 (Value(const ASString&))
    Value(const ASString& v)
    : Flags(kString)
    , value(v.GetNode())
    {
        if (v.IsNull())
        {
            value = (ASStringNode*)NULL;
            SetKind(kObject);
        }
        else
            AddRefString();
    }
    ~Value()
    {
        Release();
    }
    Value& operator =(const Value& other) { Assign(other); return *this; }
    void Assign(const Value& other);
    Object* GetObject() const { return value.VS._1.VObj; }
    KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); }
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
    // src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.h:1539 (Value::AddRef)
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
    // src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.h:1550 (Value::Release)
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
    static const Value& GetUndefined();
private:
    void AddRefString() const { value.VS._1.VStr->AddRef(); }
    void AddRefInternal() const;
    void AddRefWeakRef() const;
    void ReleaseInternal();
    // src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.cpp:160 (Value::ReleaseWeakRef)
    void ReleaseWeakRef()
    {
        Bonus.pWeakProxy->Release();
        Bonus.pWeakProxy = NULL;
        value.VS._1.VObj = NULL;
        value.VS._2.VObj = NULL;
        SetWeakRef(false);
        SetKind(kUndefined);
    }
    void SetKind(KindType v)
    {
        Flags = (Flags & ~kindMask) | (static_cast<UInt32>(v));
    }
    void SetWeakRef(bool v = true)
    {
        Flags = (Flags & ~weakRefMask) | (-static_cast<SInt32>(v) & weakRefMask);
    }
    UInt32 Flags;
    Extra Bonus;
    VU value;
};

const Value& Value::GetUndefined()
{
    static Value v;
    return v;
}

} } }

namespace Scaleform { namespace GFx { namespace AS3 {

namespace InstanceTraits
{
    namespace fl
    {
        class Namespace : public Traits
        {
        public:
            Instances::fl::Namespace& GetInternedInstance(Abc::NamespaceKind kind, const ASString& uri, const Value& prefix);
        };
    }
}
namespace ClassTraits
{
    class Traits : public AS3::Traits
    {
    public:
        SPtr<InstanceTraits::Traits> ITraits;
        InstanceTraits::Traits& GetInstanceTraits() const
        {
            return *ITraits;
        }
    };
    namespace fl
    {
        class Object : public Traits
        {
        };
        class Namespace : public Traits
        {
        };
    }
}

class VM;

namespace Instances { namespace fl {

class Namespace : public GASRefCountBase
{
public:
    bool operator == (const Namespace& other) const;
    Abc::NamespaceKind GetKind() const { return static_cast<Abc::NamespaceKind>(Kind); }
    static unsigned CalcHash(Abc::NamespaceKind kind, const ASString& uri)
    {
        return (uri.GetHash() << 2) ^ kind;
    }
    unsigned GetHash() const
    {
        return CalcHash(GetKind(), Uri);
    }
private:
    SPInt Kind:4;
    UPInt IsInterface:1;
    VM& VMRef;
    ASString Uri;
    Ptr<NamespaceInstanceFactory> pFactory;
    Value Prefix;
};

class GlobalObjectCPP : public GASRefCountBase
{
public:
    ClassTraits::Traits* GetClassTraits(const ASString& name, const Namespace& ns);
};

} }

template<class C, int SID>
class MultinameHash
{
    struct Key
    {
        ASString Name;
        SPtr<const Instances::fl::Namespace> pNs;
        Key(const ASString& name, const Instances::fl::Namespace* ns) : Name(name), pNs(ns) { }
        Key(const Key& other) : Name(other.Name), pNs(other.pNs) { }
        bool operator == (const Key& other) const
        { return (Name == other.Name) && (*pNs == *other.pNs); }
        struct HashFunctor
        {
            UPInt operator()(const Key& key) const
            { return key.Name.GetHash() ^ key.pNs->GetHash(); }
        };
    };
    typedef HashDH<Key, C, typename Key::HashFunctor, SID,
        HashNode<Key, C, typename Key::HashFunctor>,
        HashsetCachedNodeEntry<HashNode<Key, C, typename Key::HashFunctor>, typename HashNode<Key, C, typename Key::HashFunctor>::NodeHashF> > TContainer;
    TContainer Entries;
public:
    typedef C ValueType;
    C* Get(const ASString& name, const Instances::fl::Namespace& ns);
    void Add(const ASString& name, const Instances::fl::Namespace& ns, const C& val)
    {
        Entries.Add(Key(name, &ns), val);
    }
};

typedef MultinameHash<ClassTraits::Traits*, StatMV_VM_VM_Mem> TClassTraitsCache;

class VMAppDomain : public GASRefCountBase
{
public:
    ClassTraits::Traits** GetClassTrait(const ASString& name, const Instances::fl::Namespace& ns)
    {
        ClassTraits::Traits** classTrait = NULL;
        if (ParentDomain != NULL)
            classTrait = ParentDomain->GetClassTrait(name, ns);
        if (classTrait == NULL)
            classTrait = ClassTraitsSet.Get(name, ns);
        return classTrait;
    }
    void AddClassTrait(const ASString& name, const Instances::fl::Namespace& ns, ClassTraits::Traits* val)
    {
        ClassTraitsSet.Add(name, ns, val);
    }
private:
    VMAppDomain* ParentDomain;
    TClassTraitsCache ClassTraitsSet;
};

class VM
{
public:
    StringManager& GetStringManager() const
    {
        return StringManagerRef;
    }
    // src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_VM.cpp:4748 (VM::GetInternedNamespace(const ASString&))
    Instances::fl::Namespace& GetInternedNamespace(Abc::NamespaceKind kind, const ASString& uri) const
    {
        if (uri.IsEmpty() && kind == Abc::NS_Public)
            return GetPublicNamespace();
        InstanceTraits::fl::Namespace& nsInstanceTraits = static_cast<InstanceTraits::fl::Namespace&>(GetClassTraitsNamespace().GetInstanceTraits());
        return nsInstanceTraits.GetInternedInstance(kind, uri, Value::GetUndefined());
    }
    // src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_VM.cpp:4758 (VM::GetInternedNamespace(const char*))
    Instances::fl::Namespace& GetInternedNamespace(Abc::NamespaceKind kind, const char* name) const
    {
        if (!name) name = "";
        return GetInternedNamespace(kind, GetStringManager().CreateString(name));
    }
    // src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_VM.h:2287 (VM::Throw)
    void Throw(const Value& e)
    {
        HandleException = true;
        ExceptionObj = e;
    }
    const ClassTraits::Traits* GetRegisteredClassTraits(const ASString& name, const Instances::fl::Namespace& ns, VMAppDomain& appDomain)
    {
        ClassTraits::Traits** r = appDomain.GetClassTrait(name, ns);
        return r ? *r : NULL;
    }
    const ClassTraits::Traits* Resolve2ClassTraits(const ASString& name, const Instances::fl::Namespace& ns, VMAppDomain& appDomain)
    {
        const ClassTraits::Traits* result = GetRegisteredClassTraits(name, ns, appDomain);
        if (result == NULL)
        {
            ClassTraits::Traits* r = GetGlobalObjectCPP().GetClassTraits(name, ns);
            result = r;
            if (result)
                GetSystemAppDomain().AddClassTrait(name, ns, r);
        }
        return result;
    }
    Instances::fl::GlobalObjectCPP& GetGlobalObjectCPP() const
    {
        return *GlobalObject;
    }
    VMAppDomain& GetSystemAppDomain() const
    {
        return *SystemDomain;
    }
    // src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_VM.h:2691 (VM::GetCurrentAppDomain)
    VMAppDomain& GetCurrentAppDomain() const
    {
        return *CurrentDomain;
    }
    enum ErrorID
    {
        eOutOfMemoryError = 1000
    };
    // src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_VM.h:1699 (VM::Error)
    class Error
    {
    public:
        const ASString& GetMessage() const { return Message; }
        ErrorID GetErrorID() const { return ID; }
    private:
        ErrorID ID;
        ASString Message;
    };
    Instances::fl::Namespace& GetPublicNamespace() const
    {
        return *PublicNamespace;
    }
    const ClassTraits::fl::Namespace& GetClassTraitsNamespace() const
    {
        return *TraitsNamespace;
    }
    const ClassTraits::fl::Object& GetClassTraitsObject() const
    {
        return *TraitsObject;
    }
    InstanceTraits::Traits& GetITraitsObject() const
    {
        return GetClassTraitsObject().GetInstanceTraits();
    }
private:
    void ThrowErrorInternal(const Error& e, const TypeInfo& ti);
    char pad0[0x10];
    StringManager& StringManagerRef;
    char pad1a[0xa8 - 0x18];
    bool HandleException;
    Value ExceptionObj;
    char pad1b[0x198 - 0xd0];
    SPtr<VMAppDomain> SystemDomain;
    SPtr<VMAppDomain> CurrentDomain;
    SPtr<Instances::fl::Namespace> PublicNamespace;
    char pad3[0x1d8 - 0x1b0];
    SPtr<ClassTraits::fl::Object> TraitsObject;
    SPtr<ClassTraits::fl::Namespace> TraitsNamespace;
    char pad4[0x290 - 0x1e8];
    SPtr<Instances::fl::GlobalObjectCPP> GlobalObject;
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_VM.cpp:5810
void VM::ThrowErrorInternal(const Error& e, const TypeInfo& ti)
{
    const ClassTraits::Traits* ctr = Resolve2ClassTraits(
        GetStringManager().CreateConstString(ti.GetName()),
        GetInternedNamespace(Abc::NS_Public, ti.GetPkgName()),
        GetCurrentAppDomain()
        );

    Value obj;
    InstanceTraits::Traits& itr = ctr->GetInstanceTraits();
    itr.MakeObject(obj, itr);
    const Value argv[2] = {Value(e.GetMessage()), Value((SInt32)e.GetErrorID())};
    obj.GetObject()->AS3Constructor(2, argv);
    Throw(obj);
}

} } }
