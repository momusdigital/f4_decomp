#include "f4_common.h"
#include <new>

// src: PC_PDB_2019 0x1420c4c40 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena(size_t, void*) = 0;
        virtual void DestroyArena(size_t) = 0;
        virtual bool ArenaIsEmpty(size_t) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const void*) = 0;
        virtual void SetLimitHandler(void*) = 0;
        virtual void SetLimit(size_t) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t, const void*) = 0;
        virtual void* Alloc(size_t, size_t, const void*) = 0;
        virtual void* Realloc(void*, size_t) = 0;
        virtual void Free(void*) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Free)
    class Memory
    {
    public:
        static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }
    };

    // src: PDB 1.10.155 (class template and its delete operator)
    template <int Tag>
    class NewOverrideBase
    {
    public:
        static void operator delete(void* ptr) { Memory::Free(ptr); }
    };

typedef size_t UPInt;
typedef ptrdiff_t SPInt;

// src: PDB 1.10.155 (struct template; the allocator that takes the heap as an argument)
template <class T, int Id>
struct AllocatorDH
{
};

// src: PDB 1.10.155 (struct template of the library's hash node, its nested reference and functors)
template <class KeyT, class ValT, class HashT>
struct HashNode
{
    KeyT First;
    ValT Second;

    struct NodeRef
    {
        const KeyT* pFirst;
        const ValT* pSecond;

        NodeRef(const KeyT& f, const ValT& s) : pFirst(&f), pSecond(&s) {}
        NodeRef(const NodeRef& other) : pFirst(other.pFirst), pSecond(other.pSecond) {}

        UPInt GetHash() const { return HashT()(*pFirst); }
    };

    HashNode(const HashNode& src) : First(src.First), Second(src.Second) {}
    HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    void operator=(const NodeRef& src)
    {
        First = *src.pFirst;
        Second = *src.pSecond;
    }

    struct NodeHashF
    {
        template <class QueryT>
        UPInt operator()(const QueryT& data) const { return data.GetHash(); }
    };

    struct NodeAltHashF
    {
        template <class QueryT>
        UPInt operator()(const QueryT& data) const { return HashNode<KeyT, ValT, HashT>::CalcHash(data); }
    };

    template <class QueryT>
    static UPInt CalcHash(const QueryT& data) { return HashT()(data); }
};

// src: PDB 1.10.155 (class template, the chained table entry that caches the hash)
template <class NodeT, class HashT>
class HashsetCachedNodeEntry
{
public:
    SPInt NextInChain;
    UPInt HashValue;
    NodeT Value;

    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
    HashsetCachedNodeEntry(const typename NodeT::NodeRef& keyRef, SPInt next) : NextInChain(next), Value(keyRef) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt) const { return HashValue; }
    void SetCachedHash(UPInt hash) { HashValue = hash; }
};

// src: PDB 1.10.155 (class template, member pTable, Add, add)
template <class ValT, class HashT, class AltHashT, class AllocT, class EntryT>
class HashSetBase
{
public:
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    template <class RefT>
    void Add(void* pmemAddr, const RefT& key)
    {
        UPInt keyHash = HashT()(key);
        add(pmemAddr, key, keyHash);
    }

    void CheckExpand(void* pmemAddr)
    {
        if (pTable == 0)
        {
            setRawCapacity(pmemAddr, 8);
        }
        else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4)
        {
            setRawCapacity(pmemAddr, (pTable->SizeMask + 1) * 2);
        }
    }

    TableType* pTable;

private:
    template <class RefT>
    void add(void* pmemAddr, const RefT& key, UPInt hashValue)
    {
        CheckExpand(pmemAddr);
        hashValue &= pTable->SizeMask;

        pTable->EntryCount++;

        SPInt home = hashValue;
        EntryT* homeEntry = &(E(home));

        if (homeEntry->IsEmpty())
        {
            new (homeEntry) EntryT(key, -1);
        }
        else
        {
            SPInt vacant = home;
            do
            {
                vacant = (vacant + 1) & pTable->SizeMask;
            } while (!E(vacant).IsEmpty());

            EntryT* vacantEntry = &E(vacant);

            if (homeEntry->GetCachedHash(pTable->SizeMask) == (UPInt)home)
            {
                // The occupant belongs here: it moves to the vacant entry and the new node heads the chain
                new (vacantEntry) EntryT(*homeEntry);

                homeEntry->Value = key;
                homeEntry->NextInChain = vacant;
            }
            else
            {
                // The occupant belongs to another chain: the link to it is moved to the vacant entry
                SPInt walk = homeEntry->GetCachedHash(pTable->SizeMask);
                for (;;)
                {
                    EntryT* link = &E(walk);
                    if (link->NextInChain == home)
                    {
                        new (vacantEntry) EntryT(*homeEntry);
                        link->NextInChain = vacant;
                        break;
                    }
                    walk = link->NextInChain;
                }

                homeEntry->Value = key;
                homeEntry->NextInChain = -1;
            }
        }

        homeEntry->SetCachedHash(hashValue);
    }

    EntryT& E(UPInt pos)
    {
        return *(((EntryT*)(pTable + 1)) + pos);
    }

    void setRawCapacity(void* pheapAddr, UPInt newSize);
};

// src: PDB 1.10.155 (class template, member pHeap, Add)
template <class ValT, class HashT, class AltHashT, int Id, class EntryT>
class HashSetDH : public HashSetBase<ValT, HashT, AltHashT, AllocatorDH<ValT, Id>, EntryT>
{
public:
    typedef HashSetBase<ValT, HashT, AltHashT, AllocatorDH<ValT, Id>, EntryT> BaseType;

    template <class RefT>
    void Add(const RefT& key)
    {
        BaseType::Add(pHeap, key);
    }

    void* pHeap;
};

// src: PDB 1.10.155 (class template, member mHash, Add)
template <class KeyT, class ValT, class HashT, class AllocT, class NodeT, class EntryT, class ContainerT>
class Hash
{
public:
    void Add(const KeyT& key, const ValT& value)
    {
        typename NodeT::NodeRef e(key, value);
        mHash.Add(e);
    }

    ContainerT mHash;
};

// src: PDB 1.10.155 (class template, the hash of the heap-argument allocator)
template <class KeyT, class ValT, class HashT, int Id>
class HashDH
    : public Hash<KeyT, ValT, HashT, AllocatorDH<KeyT, Id>, HashNode<KeyT, ValT, HashT>,
        HashsetCachedNodeEntry<HashNode<KeyT, ValT, HashT>, typename HashNode<KeyT, ValT, HashT>::NodeHashF>,
        HashSetDH<HashNode<KeyT, ValT, HashT>, typename HashNode<KeyT, ValT, HashT>::NodeHashF,
            typename HashNode<KeyT, ValT, HashT>::NodeAltHashF, Id,
            HashsetCachedNodeEntry<HashNode<KeyT, ValT, HashT>, typename HashNode<KeyT, ValT, HashT>::NodeHashF> > >
{
};


    namespace GFx
    {
class ASStringManager;

// src: PDB 1.10.155 (struct, members, AddRef, Release, ReleaseNode)
struct ASStringNode
{
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
        {
            ReleaseNode();
        }
    }
    void ReleaseNode();

    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pNextAlloc;
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;
};

// src: PDB 1.10.155 (struct, member pNode, the constructor from a node)
struct ASStringNodeHolder
{
    ASStringNodeHolder(ASStringNode* pnode) : pNode(pnode) {}

    ASStringNode* pNode;
};

// src: PDB 1.10.155 (class, protected base, the copy constructor and the constructor from a node, GetHashFlags,
// GetHash); the hash is the low 24 bits of the node's flags
class ASConstString : protected ASStringNodeHolder
{
public:
    ASConstString(const ASConstString& other) : ASStringNodeHolder(other.pNode) {}
    ASConstString(ASStringNode* pnode) : ASStringNodeHolder(pnode) {}

    unsigned GetHashFlags() const { return pNode->HashFlags; }
    unsigned GetHash() const { return GetHashFlags() & 0xffffff; }
    bool IsEmpty() const { return pNode->Size == 0; }
};

// src: PDB 1.10.155 (class, base, the constructors, the destructor, operator=, AssignNode)
class ASString : public ASConstString
{
public:
    ASString(const ASString& src) : ASConstString(src) { pNode->AddRef(); }
    ASString(ASStringNode* pnode) : ASConstString(pnode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    void operator=(const ASString& src) { AssignNode(src.pNode); }

    void AssignNode(ASStringNode* pnode)
    {
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }
};

// src: PDB 1.10.155 (class, members up to EmptyStringNode, GetEmptyStringNode)
class ASStringManager
{
public:
    ASStringNode* CreateStringNode(const char* pstr);
    ASString CreateString(const char* pstr) { return ASString(CreateStringNode(pstr)); }
};

// src: PDB 1.10.155 (class template, members Builtins, pStringManager and pStaticStrings, CreateEmptyString)
template <class Builtin, unsigned int Count>
class ASStringBuiltinManagerT
{
public:
    ASString CreateString(const char* pstr) const { return pStringManager->CreateString(pstr); }

    ASStringNodeHolder Builtins[Count];
    ASStringManager* pStringManager;
    const char** pStaticStrings;
};

        namespace AS3
        {
            class Object;
            class Value;
            class Traits;
            namespace InstanceTraits
            {
                class Traits;
            }
            namespace ClassTraits
            {
                class Traits;
            }
            class VM;
            class Class;
            class VMAbcFile;
            namespace Instances
            {
                namespace fl
                {
                    class GlobalObjectScript;
                }
            }

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, base, member RefCount, the first slots, AddRef); the reference count
            // is the low 22 bits, the state bits are 28 to 30 and the to-be-finalized flag is 0x400000 (literals, the
            // PDB lacks the enumerators); the collector links before it are one gap
template <int Id>
class RefCountBaseGC : public NewOverrideBase<Id>
{
public:
    enum States
    {
        State_InUse,
        State_InCycle,
        State_Garbage,
        State_Root,
        State_Removed,
        State_TempInUse
    };

    virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC();

    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~0x400000u;
    }

    void Release() const;

private:
    bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
    void Increment() const { ++RefCount; }
    unsigned Decrement() const { return --RefCount & 0x3fffffu; }
    void ReleaseInternal() const;
    void SetState(States state) const { RefCount = (RefCount & ~(7u << 28)) | ((state & 7u) << 28); }

    unsigned char unknown008[0x18];
    mutable unsigned long RefCount;
};

// src: PC_PDB_2019 0x1420c5aa0 (function name; kept copy)
// the library defines it after the class
template <int Id>
inline void RefCountBaseGC<Id>::Release() const
{
    if (IsRefCntZero())
        return;

    Decrement();
    ReleaseInternal();
}

// src: PDB 1.10.155 (class, base)
class GASRefCountBase : public RefCountBaseGC<328>
{
};

            namespace Abc
            {
                // src: PDB 1.10.155 (enumeration and enumerators)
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

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base, members Kind, IsInterface, VMRef and Uri, GetKind, GetHash, CalcHash);
                    // the members after Uri are one gap
                    class Namespace : public GASRefCountBase
                    {
                    public:
                        Abc::NamespaceKind GetKind() const { return static_cast<Abc::NamespaceKind>(Kind); }

                        static unsigned CalcHash(Abc::NamespaceKind kind, const ASString& uri)
                        {
                            return (uri.GetHash() << 2) ^ kind;
                        }

                        unsigned GetHash() const { return CalcHash(GetKind(), Uri); }

                    private:
                        __int64 Kind : 4;
                        unsigned __int64 IsInterface : 1;
                        VM& VMRef;
                        ASString Uri;
                        unsigned char unknown040[0x28];
                    };
                }
            }

            // src: PDB 1.10.155 (class, base, members RefCount and pObject, Release): the proxy a weak value holds
            class WeakProxy : public NewOverrideBase<328>
            {
            public:
                void Release() const
                {
                    if (--RefCount == 0)
                        delete this;
                }

                mutable int RefCount;
                GASRefCountBase* pObject;
            };

            // src: PDB 1.10.155 (class, member Result, the constructors, the destructor)
            class CheckResult
            {
            public:
                CheckResult(bool r) : Result(r) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

            private:
                bool Result;
            };

            // src: PDB 1.10.155 (class template, member pObject)
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(T* v) : pObject(v)
    {
        if (pObject)
            pObject->AddRef();
    }
    SPtr(const SPtr<T>& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }

    SPtr<T>& operator=(const SPtr<T>& other)
    {
        return Set(other);
    }

    SPtr<T>& Set(const SPtr<T>& other)
    {
        if (&other != this)
        {
            if (other.pObject)
                other.pObject->AddRef();
            Release();

            pObject = other.pObject;
        }

        return *this;
    }

    ~SPtr()
    {
        Release();
    }

    T* GetPtr() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;

private:
    // an object pointer with its low bit set holds no reference: only the bit is cleared
    void Release()
    {
        if (pObject)
        {
            if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
            else
                pObject->Release();
        }
    }
};

            // src: PDB 1.10.155 (class, base, member pTraits, GetTraits, GetName); the members after pTraits are one gap
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits.GetPtr(); }

                ASString GetName() const;

                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
            };

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructor, the destructor, the
            // kind enumerators, GetKind, the release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kBoolean = 1,
                    kInt = 2,
                    kUInt = 3,
                    kNumber = 4,
                    kThunk = 5,
                    kMethodInd = 6,
                    kVTableInd = 7,
                    kInstanceTraits = 8,
                    kClassTraits = 9,
                    kString = 10,
                    kNamespace = 11,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15,
                    kThunkClosure = 16,
                    kVTableIndClosure = 17
                };

                Value() : Flags(0) {}

                // the shared undefined value (a local static of the library)
                static const Value& GetUndefined();

                ~Value() { Release(); }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }


            private:
                // src: PDB 1.10.155 (union Extra, member pWeakProxy)
                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU with its constructors)
                union V1U
                {
                    ASStringNode* VStr;
                    Object* VObj;
                    Instances::fl::Namespace* VNs;
                };

                union V2U
                {
                    Object* VObj;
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

            public:
                // the weak-reference bit is 0x200 (a literal, the PDB lacks the enumerator)
                static bool IsRefCounted(const KindType kind) { return kind > kClassTraits; }
                bool IsRefCounted() const { return IsRefCounted(GetKind()); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

            private:
                void SetKind(KindType kind) { Flags = (Flags & ~0x1f) | static_cast<unsigned long>(kind); }
                void SetWeakRef(bool weak) { Flags = (Flags & ~0x200) | (-static_cast<long>(weak) & 0x200); }


                void ReleaseWeakRef();

                void ReleaseInternal();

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

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            // src: PC_PDB_2019 0x1420c6b30 (function name)
            // @f4-second-body 0x1420c6b30
            // The weak proxy the value holds let go; the value becomes undefined
            void Value::ReleaseWeakRef()
            {
                Bonus.pWeakProxy->Release();

                Bonus.pWeakProxy = 0;
                value.VS._1.VObj = 0;
                value.VS._2.VObj = 0;

                SetWeakRef(false);
                SetKind(kUndefined);
            }

            // src: PC_PDB_2019 0x1420c6890 (function name)
            // @f4-second-body 0x1420c6890
            // The reference the value holds let go: a string's node, or the object of an object or a closure value (an
            // object pointer with its low bit set holds no reference: only the bit is cleared)
            void Value::ReleaseInternal()
            {
                switch (GetKind())
                {
                case kString:
                    value.VS._1.VStr->Release();
                    break;
                case kNamespace:
                    {
                        Instances::fl::Namespace* held = value.VS._1.VNs;

                        if (reinterpret_cast<unsigned __int64>(held) & 1)
                            value.VS._1.VNs = reinterpret_cast<Instances::fl::Namespace*>(reinterpret_cast<unsigned __int64>(held) - 1);
                        else if (held)
                            held->Release();
                    }
                    break;
                case kObject:
                case kClass:
                case kFunction:
                case kThunkFunction:
                    {
                        Object* held = value.VS._1.VObj;

                        if (reinterpret_cast<unsigned __int64>(held) & 1)
                            value.VS._1.VObj = reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(held) - 1);
                        else if (held)
                            held->Release();
                    }
                    break;
                case kThunkClosure:
                case kVTableIndClosure:
                    {
                        Object* held = value.VS._2.VObj;

                        if (reinterpret_cast<unsigned __int64>(held) & 1)
                            value.VS._2.VObj = reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(held) - 1);
                        else if (held)
                            held->Release();
                    }
                    break;
                default:
                    break;
                }
            }


            // src: PDB 1.10.155 (class, base, member pConstructor, the virtual slots up to InitOnDemand,
            // HasConstructorSetup, GetConstructor, GetClass); the members between and after are gaps
            class Traits : public GASRefCountBase
            {
            public:
                enum QNameFormat : int;

                virtual bool IsGlobal() const;
                virtual ASString GetName() const = 0;
                virtual ASString GetQualifiedName(QNameFormat fmt) const = 0;
                virtual unsigned GetFixedMemSize() const;
                virtual VMAbcFile* GetFilePtr() const;
                virtual CheckResult SetupSlotValues(Object&) const;
                virtual Instances::fl::GlobalObjectScript* GetGlobalObjectScript() const;
                virtual void InitOnDemand() const;

                bool HasConstructorSetup() const { return pConstructor.GetPtr() != 0; }

                Class& GetConstructor() const;

                const Class& GetClass() const { return GetConstructor(); }

            private:
                unsigned char unknown028[0x60];
                SPtr<Class> pConstructor;
                unsigned char unknown090[0x38];
            };

            namespace InstanceTraits
            {
                // src: PDB 1.10.155 (class, base)
                class Traits : public AS3::Traits
                {
                };
            }

            namespace ClassTraits
            {
                // src: PDB 1.10.155 (class, member ITraits, GetInstanceTraits)
                class Traits : public AS3::Traits
                {
                public:
                    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits.GetPtr(); }

                private:
                    SPtr<InstanceTraits::Traits> ITraits;
                };
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Namespace : public Traits
                    {
                    };
                }
            }

            // src: PDB 1.10.155 (class, base)
            class Class : public Object
            {
            };

            // The constructor class of the traits is made on demand
            Class& Traits::GetConstructor() const
            {
                if (!HasConstructorSetup())
                    InitOnDemand();

                return *pConstructor.GetPtr();
            }

            // src: PC_PDB_2019 0x1420a8d70 (function name)
            // @f4-second-body 0x1420a8d70
            ASString Object::GetName() const
            {
                return GetTraits().GetName();
            }

            // src: PDB 1.10.155 (class, base, GetInternedInstance)
            namespace InstanceTraits
            {
                namespace fl
                {
                    class Namespace : public AS3::InstanceTraits::Traits
                    {
                    public:
                        Instances::fl::Namespace& GetInternedInstance(Abc::NamespaceKind kind, const ASString& uri, const Value& value);
                    };
                }
            }

            // src: PDB 1.10.155 (class template, nested struct Key with its hash functor, the container, Add)
template <class MappedT, int Id>
class MultinameHash
{
    struct Key
    {
        ASString Name;
        SPtr<const Instances::fl::Namespace> pNs;

        Key(const ASString& name, const Instances::fl::Namespace* ns) : Name(name), pNs(ns) {}
        Key(const Key& other) : Name(other.Name), pNs(other.pNs) {}

        struct HashFunctor
        {
            UPInt operator()(const Key& data) const { return data.Name.GetHash() ^ data.pNs->GetHash(); }
        };
    };

    typedef HashDH<Key, MappedT, typename Key::HashFunctor, Id> TContainer;
    TContainer Entries;

public:
    void Add(const ASString& name, const Instances::fl::Namespace& ns, const MappedT& val)
    {
        Entries.Add(Key(name, &ns), val);
    }
};

// src: PDB 1.10.155 (class, base, members ParentDomain and ClassTraitsSet, AddClassTrait)
class VMAppDomain : public GASRefCountBase
{
public:
    void AddClassTrait(const ASString& name, const Instances::fl::Namespace& ns, ClassTraits::Traits* val);

    VMAppDomain* ParentDomain;
    MultinameHash<ClassTraits::Traits*, 329> ClassTraitsSet;
    unsigned char unknown040[0x18];
};

            // src: PDB 1.10.155 (enumeration of the built-in strings, class, base)
            enum BuiltinType
            {
                AS3Builtin_empty_ = 0
            };

            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            extern const char* Scaleform_GFx_AS3_NS_Vector;   // NS_Vector, the uri of the vector namespace (src: PDB 1.10.155)

            // src: PDB 1.10.155 (class, members StringManagerRef, PublicNamespace and TraitsNamespace, the namespace
            // interning, RegisterClassTraits, RegisterClassTraitsVector); the members between are gaps
            class VM
            {
            public:
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace.GetPtr(); }
                ClassTraits::fl::Namespace& GetClassTraitsNamespace() const { return *TraitsNamespace.GetPtr(); }
                StringManager& GetStringManager() const { return StringManagerRef; }

                Instances::fl::Namespace& GetInternedNamespace(Abc::NamespaceKind kind, const ASString& uri) const;
                Instances::fl::Namespace& GetInternedNamespace(Abc::NamespaceKind kind, const char* name) const;

                void RegisterClassTraits(const ASString& name, const Instances::fl::Namespace& ns, ClassTraits::Traits& ctr, VMAppDomain& appDomain);

                void RegisterClassTraitsVector(ClassTraits::Traits& tr, VMAppDomain& appDomain);

                unsigned char unknown000[0x10];
                StringManager& StringManagerRef;
                unsigned char unknown018[0x190];
                SPtr<Instances::fl::Namespace> PublicNamespace;
                unsigned char unknown1b0[0x30];
                SPtr<ClassTraits::fl::Namespace> TraitsNamespace;
                unsigned char unknown1e8[0xe8];
            };

            // src: PC_PDB_2019 0x14207b360 (function name, parameter names)
            // @f4-second-body 0x14207b360
            // The class traits of a name and namespace are added to the domain's set
            // written after the Scaleform GFx 4.3 source
            void VMAppDomain::AddClassTrait(const ASString& name, const Instances::fl::Namespace& ns, ClassTraits::Traits* val)
            {
                ClassTraitsSet.Add(name, ns, val);
            }

            // src: PC_PDB_2019 0x1420a75c0 (function name, parameter names)
            // @f4-second-body 0x1420a75c0
            Instances::fl::Namespace& VM::GetInternedNamespace(Abc::NamespaceKind kind, const ASString& uri) const
            {
                if (uri.IsEmpty() && kind == Abc::NS_Public)
                    return GetPublicNamespace();

                InstanceTraits::fl::Namespace& namespaceTraits = static_cast<InstanceTraits::fl::Namespace&>(GetClassTraitsNamespace().GetInstanceTraits());

                return namespaceTraits.GetInternedInstance(kind, uri, Value::GetUndefined());
            }

            // src: PC_PDB_2019 0x1420a7720 (function name, parameter names)
            // @f4-second-body 0x1420a7720
            Instances::fl::Namespace& VM::GetInternedNamespace(Abc::NamespaceKind kind, const char* name) const
            {
                if (!name)
                    name = "";

                return GetInternedNamespace(kind, GetStringManager().CreateString(name));
            }

            // src: PC_PDB_2019 0x1420ae1d0 (function name)
            // @f4-second-body 0x1420ae1d0
            const Value& Value::GetUndefined()
            {
                static Value v;

                return v;
            }

            // src: PC_PDB_2019 0x1420c4c10 (function name, parameter names)
            // @f4-second-body 0x1420c4c10
            void VM::RegisterClassTraits(const ASString& name, const Instances::fl::Namespace& ns, ClassTraits::Traits& ctr, VMAppDomain& appDomain)
            {
                appDomain.AddClassTrait(name, ns, &ctr);
            }

            // src: PC_PDB_2019 0x1420c4c40 (function name, parameter names)
            // written after the Scaleform GFx 4.3 source
            void VM::RegisterClassTraitsVector(ClassTraits::Traits& tr, VMAppDomain& appDomain)
            {
                const Instances::fl::Namespace& vectorNamespace = GetInternedNamespace(Abc::NS_Public, Scaleform_GFx_AS3_NS_Vector);

                RegisterClassTraits(tr.GetInstanceTraits().GetClass().GetName(), vectorNamespace, tr, appDomain);
            }
        }
    }
}
