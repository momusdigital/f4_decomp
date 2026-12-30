// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Traits.cpp:945 (Traits::RetrieveParentClassTraits)
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_VM.cpp:2236 (Resolve2ClassTraits), AS3_VM.cpp:1837 (VMAppDomain::GetClassTrait),
//      AS3_VM.cpp:4726 (VM::MakeInternedNamespace), AS3_VM.h:2276 (declarations), AS3_Value.h:190 (ThunkInfo),
//      Abc/AS3_Abc_Type.h:325 (TypeInfo), Abc/AS3_Abc_Type.h:133 (SPtr), AS3_GC.h:65 (RefCountBaseGC),
//      GFx_ASString.h:51 (ASStringNode), Kernel/SF_Hash.h:1115 (HashNode), Kernel/SF_RefCount.h:301 (Pickable)
// src: PC_PDB_2019 0x1420ccf50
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
class NamespaceInstanceFactory;
namespace Instances
{
    class Function;
    class ThunkFunction;
    namespace fl
    {
        class Namespace;
        class GlobalObjectCPP;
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
protected:
    virtual ~RefCountBaseGC();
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

class VM;
class VMAppDomain;
struct MemberInfo;
namespace ClassTraits
{
    class Traits;
}

typedef Pickable<ClassTraits::Traits> (*TTraitsFactory)(VM&);

struct ClassInfo
{
    const TypeInfo* Type;
    TTraitsFactory Factory;
    const ThunkInfo* ClassMethod;
    const MemberInfo* ClassMember;
    const ThunkInfo* InstanceMethod;
    const MemberInfo* InstanceMember;
};

class Traits : public GASRefCountBase
{
public:
    char pad[0xa0];

    static const ClassTraits::Traits* RetrieveParentClassTraits(VM& vm, const ClassInfo& ci, VMAppDomain& appDomain);
};

namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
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
        double VNumber;
        VStruct VS;
    };
    Value() : Flags(kUndefined)
    {
    }
    ~Value()
    {
        Release();
    }
    static const Value& GetUndefined();
private:
    void Release();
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
            Pickable<Instances::fl::Namespace> MakeInternedInstance(Abc::NamespaceKind kind, const ASString& uri, const Value& prefix);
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
    Pickable<Instances::fl::Namespace> MakeInternedNamespace(Abc::NamespaceKind kind, const ASString& uri) const
    {
        if (uri.IsEmpty() && kind == Abc::NS_Public)
            return Pickable<Instances::fl::Namespace>(&GetPublicNamespace(), PickValue);
        InstanceTraits::fl::Namespace& nsInstanceTraits = static_cast<InstanceTraits::fl::Namespace&>(GetClassTraitsNamespace().GetInstanceTraits());
        return nsInstanceTraits.MakeInternedInstance(kind, uri, Value::GetUndefined());
    }
    Pickable<Instances::fl::Namespace> MakeInternedNamespace(Abc::NamespaceKind kind, const char* name) const
    {
        if (!name) name = "";
        return MakeInternedNamespace(kind, GetStringManager().CreateString(name));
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
    Instances::fl::Namespace& GetPublicNamespace() const
    {
        return *PublicNamespace;
    }
    const ClassTraits::fl::Namespace& GetClassTraitsNamespace() const
    {
        return *TraitsNamespace;
    }
private:
    char pad0[0x10];
    StringManager& StringManagerRef;
    char pad1[0x198 - 0x18];
    SPtr<VMAppDomain> SystemDomain;
    char pad2[8];
    SPtr<Instances::fl::Namespace> PublicNamespace;
    char pad3[0x1e0 - 0x1b0];
    SPtr<ClassTraits::fl::Namespace> TraitsNamespace;
    char pad4[0x290 - 0x1e8];
    SPtr<Instances::fl::GlobalObjectCPP> GlobalObject;
};

} } }

namespace Scaleform { namespace GFx { namespace AS3 {

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Traits.cpp:945
const ClassTraits::Traits* Traits::RetrieveParentClassTraits(VM& vm, const ClassInfo& ci, VMAppDomain& appDomain)
{
    const ClassTraits::Traits* ct = NULL;

    if (ci.Type->Parent)
    {
        SPtr<Instances::fl::Namespace> parentNs =
            vm.MakeInternedNamespace(Abc::NS_Public, ci.Type->Parent->PkgName);

        ct = vm.Resolve2ClassTraits(
            vm.GetStringManager().CreateConstString(ci.Type->Parent->Name),
            *parentNs,
            appDomain
            );
    }

    return ct;
}

} } }
