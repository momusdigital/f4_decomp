#include "f4_common.h"
#include <xmmintrin.h>
#include <string.h>
#include <new>

// src: PC_PDB_2019 0x1420df880 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
// src: PDB 1.10.155 (struct, member StatId, the constructor)
struct AllocInfo
{
    AllocInfo(unsigned int stat, const char*, unsigned int) : StatId(stat) {}

    unsigned int StatId;
};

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
    virtual void* Alloc(size_t, const AllocInfo*) = 0;
    virtual void* Alloc(size_t, size_t, const AllocInfo*) = 0;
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

namespace SIMD
{
    namespace SSE
    {
        // src: PDB 1.10.155 (class, Prefetch, PrefetchObj)
        class InstructionSet
        {
        public:
            // One cache line at the address plus the offset, brought into the second-level cache
            static void Prefetch(const void* line, int distance)
            {
                _mm_prefetch(static_cast<const char*>(line) + distance, _MM_HINT_T1);
            }

            // Every 32-byte line of the object, the last one first (objects up to eight lines)
            template <class Item>
            static void PrefetchObj(const Item* object)
            {
                switch ((sizeof(Item) - 1) / 32)
                {
                default:
                case 7:
                    Prefetch(object, 7 * 32);
                case 6:
                    Prefetch(object, 6 * 32);
                case 5:
                    Prefetch(object, 5 * 32);
                case 4:
                    Prefetch(object, 4 * 32);
                case 3:
                    Prefetch(object, 3 * 32);
                case 2:
                    Prefetch(object, 2 * 32);
                case 1:
                    Prefetch(object, 1 * 32);
                case 0:
                    Prefetch(object, 0);
                }
            }
        };
    }

    // src: PDB 1.10.155 (the default instruction set)
    typedef SSE::InstructionSet IS;
}

// src: PDB 1.10.155 (struct, member Capacity)
struct ArrayDefaultPolicy
{
private:
    size_t Capacity;
};

// src: PDB 1.10.155 (class template, Free: the dynamic-heap allocator frees in the global heap)
template <int Tag>
class AllocatorBaseDH
{
public:
    static void Free(void* block) { Memory::Free(block); }
};

// src: PDB 1.10.155 (class template, the local-heap allocator)
template <int Tag>
class AllocatorBaseLH
{
};

// src: PDB 1.10.155 (class template, Construct, Construct with a source, ConstructArray, DestructArray)
template <class ElemT>
class ConstructorMov
{
public:
    // a default object built in place
    static void Construct(void* where)
    {
        ::new (where) ElemT;
    }

    // a copy of the source built in place
    static void Construct(void* where, const ElemT& from)
    {
        ::new (where) ElemT(from);
    }

    // default objects built one after another
    static void ConstructArray(void* where, size_t total)
    {
        unsigned char* place = static_cast<unsigned char*>(where);
        for (size_t built = 0; built < total; ++built, place += sizeof(ElemT))
            Construct(place);
    }

    // the objects destroyed from the last one back
    static void DestructArray(ElemT* items, size_t total)
    {
        items += total - 1;
        for (size_t done = 0; done < total; ++done, --items)
            items->~ElemT();
    }
};

// src: PDB 1.10.155 (class template, base)
template <class ElemT>
class ConstructorPagedMovCC : public ConstructorMov<ElemT>
{
};

// src: PDB 1.10.155 (class template, plain data built without constructors)
template <class ElemT>
class ConstructorPOD
{
};

// src: PDB 1.10.155 (struct template, the allocator over those bases)
template <class ElemT, int Tag>
struct AllocatorDH : AllocatorBaseDH<Tag>, ConstructorMov<ElemT>
{
};

// src: PDB 1.10.155 (struct template, the local-heap allocator over those bases)
template <class ElemT, int Tag>
struct AllocatorLH : AllocatorBaseLH<Tag>, ConstructorMov<ElemT>
{
};

// src: PDB 1.10.155 (struct template, the plain-data allocator over those bases)
template <class ElemT, int Tag>
struct AllocatorLH_POD : AllocatorBaseLH<Tag>, ConstructorPOD<ElemT>
{
};

// src: PDB 1.10.155 (struct template, the paged allocator over those bases)
template <class ElemT, int Tag>
struct AllocatorPagedCC : AllocatorBaseLH<Tag>, ConstructorPagedMovCC<ElemT>
{
};

// src: PDB 1.10.155 (struct template, the array data base: Data, Size and Policy, the destructor, ResizeNoConstruct)
template <class ElemT, class AllocT, class PolicyT>
struct ArrayDataBase
{
    typedef ElemT ValueType;

    ~ArrayDataBase()
    {
        AllocT::DestructArray(Data, Size);
        AllocT::Free(Data);
    }

    void ResizeNoConstruct(const void*, size_t);

    ElemT* Data;
    size_t Size;
    PolicyT Policy;
};

// src: PDB 1.10.155 (struct template, the array data with a heap pointer, Resize)
template <class ElemT, class AllocT, class PolicyT>
struct ArrayDataDH : ArrayDataBase<ElemT, AllocT, PolicyT>
{
    // the size changed in the array's heap, the places added default-built
    void Resize(size_t wanted)
    {
        size_t had = this->Size;
        this->ResizeNoConstruct(pHeap, wanted);
        if (wanted > had)
            AllocT::ConstructArray(this->Data + had, wanted - had);
    }

    const MemoryHeap* pHeap;
};

// src: PDB 1.10.155 (class template, the array over its data, IsEmpty, Resize, GetDataPtr, operator[], GetSize)
template <class ArrayDataT>
class ArrayBase
{
public:
    typedef typename ArrayDataT::ValueType ValueType;

    bool IsEmpty() const { return Data.Size == 0; }
    void Resize(size_t wanted) { Data.Resize(wanted); }

    const ValueType* GetDataPtr() const { return Data.Data; }
    ValueType* GetDataPtr() { return Data.Data; }

    const ValueType& operator[](size_t pos) const { return Data.Data[pos]; }

    size_t GetSize() const { return Data.Size; }

    ArrayDataT Data;
};

template <class ElemT, int Tag, class PolicyT>
class ArrayDH : public ArrayBase<ArrayDataDH<ElemT, AllocatorDH<ElemT, Tag>, PolicyT> >
{
};

// src: PDB 1.10.155 (struct template, the general array data)
template <class ElemT, class AllocT, class PolicyT>
struct ArrayData : ArrayDataBase<ElemT, AllocT, PolicyT>
{
};

// src: PDB 1.10.155 (class template, the array in the local heap)
template <class ElemT, int Tag, class PolicyT>
class ArrayLH : public ArrayBase<ArrayData<ElemT, AllocatorLH<ElemT, Tag>, PolicyT> >
{
};

// src: PDB 1.10.155 (class template, the plain-data array in the local heap)
template <class ElemT, int Tag, class PolicyT>
class ArrayLH_POD : public ArrayBase<ArrayData<ElemT, AllocatorLH_POD<ElemT, Tag>, PolicyT> >
{
};

// src: PDB 1.10.155 (class template, base, members Size, NumPages, MaxPages and Pages, GetSize, PushBack,
// allocatePage, acquireDataPtr); a page holds 1 << Shift items
template <class ElemT, int Shift, int Grow, class AllocT>
class ArrayPagedBase : public AllocT
{
public:
    size_t GetSize() const { return Size; }

    // the item copied into the next free place, on a new page when the last one is full
    void PushBack(const ElemT& item)
    {
        AllocT::Construct(acquireDataPtr(), item);
        ++Size;
    }

private:
    void allocatePage(size_t);

    __forceinline ElemT* acquireDataPtr()
    {
        size_t page = Size >> Shift;
        if (page >= NumPages)
            allocatePage(page);

        return Pages[page] + (Size & ((1 << Shift) - 1));
    }

    size_t Size;
    size_t NumPages;
    size_t MaxPages;
    ElemT** Pages;
};

// src: PDB 1.10.155 (class template, base)
template <class ElemT, int Shift, int Grow, int Tag>
class ArrayPagedCC : public ArrayPagedBase<ElemT, Shift, Grow, AllocatorPagedCC<ElemT, Tag> >
{
};

// src: PDB 1.10.155 (class template, member pV, the constructor from a pointer, GetPtr)
template <class Held>
class Pickable
{
public:
    explicit Pickable(Held* ptr) : pV(ptr) {}

    Held* GetPtr() const { return pV; }
    Held* operator->() const { return pV; }

    Held* pV;
};

// src: PDB 1.10.155 (class template, member pObject, operator->)
template <class T>
class Ptr
{
public:
    __forceinline T* operator->() const { return pObject; }

    T* pObject;
};

// src: PDB 1.10.155 (struct, members, the nested NodeRef with its constructor)
template <class Elem, class Mapped, class HashFn>
struct HashNode
{
    struct NodeHashF;
    struct NodeAltHashF;

    struct NodeRef
    {
        NodeRef(const Elem& key, const Mapped& mapped) : pFirst(&key), pSecond(&mapped) {}

        const Elem* pFirst;
        const Mapped* pSecond;
    };

    Elem First;
    Mapped Second;
};

// src: PDB 1.10.155 (class template, members NextInChain, HashValue and Value)
template <class Elem, class HashFn>
class HashsetCachedNodeEntry
{
public:
    __int64 NextInChain;
    unsigned __int64 HashValue;
    Elem Value;
};

// src: PDB 1.10.155 (members, TableType, the member template Set)
template <class Elem, class HashFn, class AltHashFn, class Alloc, class TableEntry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    template <class RefType>
    void Set(void*, const RefType&);

    TableType* pTable;
};

template <class Elem, class HashFn, class AltHashFn, class Alloc, class TableEntry>
class HashSet : public HashSetBase<Elem, HashFn, AltHashFn, Alloc, TableEntry>
{
};

// src: PDB 1.10.155 (member, Set)
template <class Elem, class Mapped, class HashFn, class Alloc, class HashNodeType, class TableEntry, class SetType>
class Hash
{
public:
    void Set(const Elem& name, const Mapped& mapped)
    {
        typename HashNodeType::NodeRef entry(name, mapped);

        mHash.Set(this, entry);
    }

    SetType mHash;
};

template <class Elem, class Mapped, class HashFn, int Id, class HashNodeType, class TableEntry>
class HashLH
    : public Hash<Elem, Mapped, HashFn, AllocatorLH<Elem, Id>, HashNodeType, TableEntry,
                  HashSet<HashNodeType, typename HashNodeType::NodeHashF, typename HashNodeType::NodeAltHashF,
                          AllocatorLH<Elem, Id>, TableEntry> >
{
};

namespace GFx
{
class ASStringManager;
class ASString;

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
    ASStringNode* pLower;
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;
};

// src: PDB 1.10.155 (struct, member pNode)
struct ASStringNodeHolder
{
    ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}

    ASStringNode* pNode;
};

// src: PDB 1.10.155 (class, base, the constructor)
class ASConstString : protected ASStringNodeHolder
{
public:
    explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}
};

// src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor)
class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
    ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
};

// src: PDB 1.10.155 (class, CreateConstStringNode, CreateConstString); its members are one gap
class ASStringManager
{
public:
    ASStringNode* CreateConstStringNode(const char*, size_t, unsigned long);
    ASString CreateConstString(const char* text) { return ASString(CreateConstStringNode(text, strlen(text), 0)); }

    unsigned char unknown000[0xa0];
};

// src: PDB 1.10.155 (class template, members Builtins, pStringManager and pStaticStrings, CreateConstString)
template <class Builtin, unsigned int Count>
class ASStringBuiltinManagerT
{
public:
    ASString CreateConstString(const char* text) const { return pStringManager->CreateConstString(text); }

    ASStringNodeHolder Builtins[Count];
    ASStringManager* pStringManager;
    const char** pStaticStrings;
};

namespace AS3
{
class Object;
class Traits;
class VM;
class VMAbcFile;
class CheckResult;
class VSBase;
struct TypeInfo;

namespace Abc
{
    class Multiname;
    class ValueDetail;
}

namespace InstanceTraits
{
    class Traits;

    namespace fl
    {
        class Array;
    }
}

namespace ClassTraits
{
    class Traits;
}

template <int Id>
class RefCountCollector;

namespace Instances
{
    namespace fl
    {
        class Namespace;
        class GlobalObjectScript;
    }
}

// src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots, Increment,
// Decrement, SetState, IsRefCntZero, AddRef, Release, ReleaseInternal, the States enumerators); the reference
// count is the low 22 bits, the state bits are 28 to 30 and the to-be-finalized flag is 0x400000 (literals,
// the PDB lacks the enumerators); the collector links before it are one gap
template <int Id>
class RefCountBaseGC : public NewOverrideBase<Id>
{
    friend class RefCountCollector<Id>;
    friend class Value;
    template <typename T> friend class SPtr;

public:
    enum States
    {
        State_InUse = 0,
        State_InCycle = 1,
        State_Garbage = 2,
        State_Root = 3,
        State_Removed = 4,
        State_TempInUse = 5
    };

    virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC();

private:
    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~0x400000u;
    }

    void Release() const;

    bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
    void Increment() const { ++RefCount; }
    unsigned int Decrement() const { return (--RefCount) & 0x3fffffu; }
    void SetState(States state) const { RefCount = (RefCount & ~(7u << 28)) | ((static_cast<unsigned long>(state) & 7u) << 28); }
    void ReleaseInternal() const;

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

namespace Instances
{
    namespace fl
    {
        // src: PDB 1.10.155 (class, base); its members are one gap
        class Namespace : public GASRefCountBase
        {
            unsigned char unknown028[0x40];
        };
    }
}

// src: PDB 1.10.155 (class template, member pObject, the constructors, the destructor, operator=, SetPtr, Set,
// GetPtr, operator*, the conversion, AddRef, Release); a pointer with its low bit set holds no reference
template <class Pointee>
class SPtr
{
public:
    SPtr(Pointee* object = 0) : pObject(object) { AddRef(); }
    SPtr(const SPtr& source) : pObject(source.pObject) { AddRef(); }
    ~SPtr() { Release(); }

    SPtr& operator=(const SPtr& from) { return Set(from); }
    SPtr& operator=(Pointee* object) { return SetPtr(object); }

    // the new object taken, with a reference, in place of the held one
    // src: PC_PDB_2019 0x1420d1a30 (parameter name; kept copy)
    SPtr& SetPtr(Pointee* p)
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

    // the other pointer's object taken, with a reference, in place of this one's
    SPtr& Set(const SPtr& from)
    {
        if (&from != this)
        {
            from.AddRef();
            Release();

            pObject = from.pObject;
        }

        return *this;
    }

    Pointee* GetPtr() const { return pObject; }
    Pointee& operator*() const { return *pObject; }
    operator Pointee*() const { return pObject; }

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
            if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                pObject = reinterpret_cast<Pointee*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
            else
                pObject->Release();
        }
    }

    Pointee* pObject;
};

// src: PDB 1.10.155 (class, base, members RefCount and pObject, AddRef, Release): the proxy a weak value holds
class WeakProxy : public NewOverrideBase<328>
{
public:
    void AddRef() const { ++RefCount; }

    void Release() const
    {
        if (--RefCount == 0)
            delete this;
    }

    mutable int RefCount;
    GASRefCountBase* pObject;
};

// src: PDB 1.10.155 (class, member Result, the constructors, the destructor, operator!)
class CheckResult
{
public:
    CheckResult(bool passed) : Result(passed) {}
    CheckResult(const CheckResult& source) : Result(source.Result) {}
    ~CheckResult() {}

    bool operator!() const { return !Result; }

private:
    bool Result;
};

// src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors, the destructor, the kind
// enumerators, GetKind, IsUndefined, IsString, IsObject, IsNull, IsNullOrUndefined, GetObjectA, GetVTableInd,
// operator=, Assign, the weak-reference and kind helpers, SetSuperCall, AddRef, AddRefString, AddRefObject,
// AddRefClosure, AddRefInternal, AddRefWeakRef, Release, ReleaseInternal, ReleaseWeakRef, SetKind, SetWeakRef,
// PickUnsafe, GetUndefined)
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

    __forceinline Value() : Flags(0), Bonus() {}

    static const Value& GetUndefined();

    // a copy, with a reference taken on what it holds
    __forceinline Value(const Value& source)
        : Flags(source.Flags)
        , Bonus(source.Bonus)
        , value(source.value)
    {
        source.AddRef();
    }

    // the top value of the stack, taken off it
    Value(VSBase& stack);

    explicit Value(Object* object);

    // a closure over the object's virtual-table method, with a reference taken on the object
    __forceinline Value(Object* object, int slot, bool viaSuper)
        : Flags(kVTableIndClosure)
        , value(object, slot)
    {
        AddRefClosure();
        SetSuperCall(viaSuper);
    }

    // the object of a pickable pointer taken over without a new reference
    template <class Owned>
    Value(Pickable<Owned> owned) : Flags(0) { PickUnsafe(owned); }
    ~Value() { Release(); }

    // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
    __forceinline KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

    static bool IsUndefined(const KindType kind) { return kind == kUndefined; }
    bool IsUndefined() const { return IsUndefined(GetKind()); }
    static bool IsString(const KindType kind) { return kind == kString; }
    bool IsString() const { return IsString(GetKind()); }
    static bool IsObject(const KindType kind) { return kind > kNamespace && kind < kThunkClosure; }
    bool IsObject() const { return IsObject(GetKind()); }

    bool IsNull() const
    {
        const KindType kind = GetKind();
        return (IsObject(kind) || IsString(kind)) && value.VS._1.VObj == 0;
    }

    bool IsNullOrUndefined() const { return IsUndefined(GetKind()) || IsNull(); }

    Object* GetObjectA() const { return value.VS._1.VObj; }
    int GetVTableInd() const { return value; }

    Value& operator=(const Value& source)
    {
        Assign(source);
        return *this;
    }

    void Assign(const Value& other);

private:
    // src: PDB 1.10.155 (union Extra, member pWeakProxy)
    union Extra
    {
        Extra() : pWeakProxy(0) {}

        WeakProxy* pWeakProxy;
    };

    // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU with its constructors and conversion)
    union V1U
    {
        int VInt;
        ASStringNode* VStr;
        Object* VObj;
        Instances::fl::Namespace* VNs;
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
        VU() {}
        VU(Object* object) { VS._1.VObj = object; }
        VU(Object* object, int slot)
        {
            VS._2.VObj = object;
            VS._1.VInt = slot;
        }

        operator int() const { return VS._1.VInt; }

        double VNumber;
        VStruct VS;
    };

    // the weak-reference bit is 0x200 and the super-call bit 0x800 (literals, the PDB lacks the enumerators)
    static bool IsRefCounted(const KindType kind) { return kind > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
    bool IsWeakRef() const { return (Flags & 0x200) != 0; }

    __forceinline void SetKind(KindType kind) { Flags = (Flags & ~0x1f) | static_cast<unsigned long>(kind); }
    __forceinline void SetSuperCall(bool on) { Flags = (Flags & ~0x800) | (-static_cast<long>(on) & 0x800); }

    template <class Owned>
    void PickUnsafe(Pickable<Owned> owned) { PickUnsafe(owned.GetPtr()); }
    void PickUnsafe(Object* object);
    __forceinline void SetWeakRef(bool on) { Flags = (Flags & ~0x200) | (-static_cast<long>(on) & 0x200); }

    __forceinline void AddRefString() const { value.VS._1.VStr->AddRef(); }
    void AddRefObject() const;
    void AddRefClosure() const;
    void AddRefInternal() const;
    void ReleaseInternal();

    void AddRefWeakRef() const;
    void ReleaseWeakRef();

    __forceinline void AddRef() const
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }

    __forceinline void Release()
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

typedef ArrayDH<Value, 2, ArrayDefaultPolicy> ValueArrayDH;

// src: PDB 1.10.155 (class; its members are one gap)
class Slots
{
    unsigned char unknown000[0x30];
};

// src: PDB 1.10.155 (class, bases GASRefCountBase and Slots, the QNameFormat enumeration and its enumerators, the
// virtual slots 3 to 10, members MemSize, pVM and InitScope, GetVM, Alloc, GetStoredScopeStack); the members
// between are gaps
class Traits : public GASRefCountBase, public Slots
{
public:
    enum QNameFormat
    {
        qnfWithColons = 0,
        qnfWithDot = 1
    };

    virtual bool IsGlobal() const;
    virtual ASString GetName() const = 0;
    virtual ASString GetQualifiedName(QNameFormat) const = 0;
    virtual unsigned int GetFixedMemSize() const;
    virtual VMAbcFile* GetFilePtr() const;
    virtual CheckResult SetupSlotValues(Object&) const;
    virtual Instances::fl::GlobalObjectScript* GetGlobalObjectScript() const;
    virtual void InitOnDemand() const;

    VM& GetVM() const { return *pVM; }
    void* Alloc() const;
    const ValueArrayDH& GetStoredScopeStack() const { return InitScope; }

    unsigned char unknown058[0x10];
    unsigned int MemSize;
    unsigned char unknown06c[0x14];
    VM* pVM;
    unsigned char unknown088[0x20];
    ValueArrayDH InitScope;
};

namespace InstanceTraits
{
    // src: PDB 1.10.155 (class, base)
    class Traits : public AS3::Traits
    {
    };

    // src: PDB 1.10.155 (class, base)
    class CTraits : public Traits
    {
    };

    namespace fl
    {
        // src: PDB 1.10.155 (class, base)
        class Object : public CTraits
        {
        };
    }
}

namespace ClassTraits
{
    // src: PDB 1.10.155 (class, base, the virtual slot Coerce, member ITraits, GetInstanceTraits)
    class Traits : public AS3::Traits
    {
    public:
        virtual bool Coerce(const Value&, Value&) const;

        InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits.GetPtr(); }

    private:
        SPtr<InstanceTraits::Traits> ITraits;
    };

    // src: PDB 1.10.155 (class, base)
    class ClassClass : public Traits
    {
    };

    namespace fl
    {
        // src: PDB 1.10.155 (class, base)
        class Object : public Traits
        {
        };

        // src: PDB 1.10.155 (class, base)
        class Array : public Object
        {
        };
    }
}

// src: PDB 1.10.155 (class enumeration Attribute and its enumerators)
class SlotInfo
{
public:
    enum Attribute
    {
        aNone = 0,
        aReadOnly = 1,
        aDontEnum = 2,
        aDontDelete = 4,
        aInternal = 8,
        aCppBinding = 0x10
    };
};

// src: PDB 1.10.155 (class, base, members pTraits, DynAttrs and pUserDataHolder, the nested DynAttrsKey,
// ForEachChild_GC, GetTraits, AddDynamicSlotValuePair)
class Object : public GASRefCountBase
{
public:
    // src: PDB 1.10.155 (struct, members Flags and Name, the constructor)
    struct DynAttrsKey
    {
        struct HashFunctor;

        DynAttrsKey(const ASString& keyName, unsigned long keyFlags) : Flags(keyFlags), Name(keyName) {}

        unsigned long Flags;
        ASString Name;
    };

    typedef HashLH<DynAttrsKey, Value, DynAttrsKey::HashFunctor, 2,
                   HashNode<DynAttrsKey, Value, DynAttrsKey::HashFunctor>,
                   HashsetCachedNodeEntry<HashNode<DynAttrsKey, Value, DynAttrsKey::HashFunctor>,
                                          HashNode<DynAttrsKey, Value, DynAttrsKey::HashFunctor>::NodeHashF> >
        DynAttrsType;

    virtual void ForEachChild_GC(RefCountCollector<328>*, void (*)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const;

    const Traits& GetTraits() const { return *pTraits; }

    void AddDynamicSlotValuePair(const ASString& prop_name, const Value& v, SlotInfo::Attribute a = SlotInfo::aNone);

    struct UserDataHolder;

    SPtr<Traits> pTraits;
    DynAttrsType DynAttrs;
    UserDataHolder* pUserDataHolder;
};

// src: PDB 1.10.155 (class, base, the placement new and its delete)
class Instance : public Object
{
public:
    static void* operator new(size_t, void* ptr) { return ptr; }
    static void operator delete(void*, void*) {}
};

namespace Impl
{
    // src: PDB 1.10.155 (class, Append, PushBack); its members are one gap
    class SparseArray
    {
    public:
        void Append(unsigned int, const Value*);
        void PushBack(const Value&);

    private:
        unsigned char unknown000[0x68];
    };
}

namespace Instances
{
    namespace fl
    {
        // src: PDB 1.10.155 (class, base)
        class Object : public Instance
        {
        };

        // src: PDB 1.10.155 (class, base, member SA, the constructor from the traits, PushBack, Append)
        class Array : public Object
        {
        public:
            __forceinline void PushBack(const Value& item) { SA.PushBack(item); }
            __forceinline void Append(unsigned int count, const Value* items) { SA.Append(count, items); }

        protected:
            Array(InstanceTraits::Traits& traits);

        private:
            friend class InstanceTraits::fl::Array;

            Impl::SparseArray SA;
        };

        // src: PDB 1.10.155 (class, base)
        class GlobalObjectScript : public Object
        {
        };
    }
}

namespace InstanceTraits
{
    namespace fl
    {
        // src: PDB 1.10.155 (class, base, MakeInstance)
        class Array : public Object
        {
        public:
            // a new array of these traits, built in memory the traits allocate
            static Pickable<Instances::fl::Array> MakeInstance(Array& owner)
            {
                return Pickable<Instances::fl::Array>(new(owner.Alloc()) Instances::fl::Array(owner));
            }
        };
    }
}

// The object a value holds, with a reference taken
// src: PC_PDB_2019 0x14207db20 (function name)
inline void Value::AddRefObject() const
{
    if (value.VS._1.VObj)
        value.VS._1.VObj->AddRef();
}

// The object of a closure value, with a reference taken
// src: PC_PDB_2019 0x14207dac0 (function name)
inline void Value::AddRefClosure() const
{
    if (value.VS._2.VObj)
        value.VS._2.VObj->AddRef();
}

// src: PC_PDB_2019 0x14207dae0 (function name)
// @f4-second-body 0x14207dae0
// A reference taken on whatever the value's kind holds
void Value::AddRefInternal() const
{
    switch (GetKind())
    {
    case kString:
        AddRefString();
        break;
    case kNamespace:
    case kObject:
    case kClass:
    case kFunction:
    case kThunkFunction:
        AddRefObject();
        break;
    case kThunkClosure:
    case kVTableIndClosure:
        AddRefClosure();
        break;
    default:
        break;
    }
}

// src: PC_PDB_2019 0x14207db50 (function name)
// @f4-second-body 0x14207db50
// One more reference on the weak proxy
void Value::AddRefWeakRef() const
{
    Bonus.pWeakProxy->AddRef();
}

// src: PC_PDB_2019 0x1420c6b30 (function name)
// @f4-second-body 0x1420c6b30
// The weak proxy let go and the value cleared to undefined
void Value::ReleaseWeakRef()
{
    Bonus.pWeakProxy->Release();

    Bonus.pWeakProxy = 0;
    value.VS._1.VObj = 0;
    value.VS._2.VObj = 0;

    SetWeakRef(false);
    SetKind(kUndefined);
}

// An object value, with a reference taken on the object (the library defines it in its .cpp)
Value::Value(Object* object)
    : Flags(kObject)
    , value(object)
{
    if (object)
        object->AddRef();
}

// src: PDB 1.10.155 (function name)
// @f4-second-body 0x1420be410
// The object taken over as the value's object, with no reference added
void Value::PickUnsafe(Object* object)
{
    SetKind(kObject);
    value = object;
}

// src: PDB 1.10.155 (class, members pCurrent and pStack, GetCurrent, Release0)
class VSBase
{
    friend class Value;

public:
    __forceinline Value* GetCurrent() const { return pCurrent; }
    void Release0() { --pCurrent; }

protected:
    Value* pCurrent;
    Value* pStack;
};

// src: PDB 1.10.155 (class, base, Reserve, ReleaseReserved, GetFirst); the members after the base are one gap
class ValueStack : public VSBase
{
public:
    void Reserve(unsigned short);
    void ReleaseReserved(Value*);
    __forceinline Value* GetFirst() const { return pStack; }

private:
    unsigned char unknown010[0x10];
};

// src: PDB 1.10.155 (class, members ReservedNum and pRF, operator[])
class VRFBase
{
public:
    const Value& operator[](unsigned __int64 at) const { return pRF[at]; }
    Value& operator[](unsigned __int64 at) { return pRF[at]; }

protected:
    unsigned short ReservedNum;
    Value* pRF;
};

// src: PDB 1.10.155 (class, base, Reserve, ReleaseReserved); the members after the base are one gap
class ValueRegisterFile : public VRFBase
{
public:
    void Reserve(unsigned short);
    void ReleaseReserved(unsigned short);

private:
    unsigned char unknown010[0x18];
};

// the top value of the stack moves into the new value, and the stack drops it (the library defines it in its
// header after the register file class, forced inline)
__forceinline Value::Value(VSBase& stack)
    : Flags(stack.pCurrent->Flags)
    , Bonus(stack.pCurrent->Bonus)
    , value(stack.pCurrent->value)
{
    stack.Release0();
}

// src: PDB 1.10.155 (enumeration and the enumerator of the built-in string "valueOf")
enum BuiltinType
{
    AS3Builtin_valueOf = 25
};

// src: PDB 1.10.155 (class, base)
class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
{
};

namespace Abc
{
    // src: PDB 1.10.155 (class, member Ind, the constructor, Get)
    class MiInd
    {
    public:
        explicit MiInd(long index = -1) : Ind(index) {}

        long Get() const { return Ind; }

    private:
        long Ind;
    };

    // src: PDB 1.10.155 (class, member Ind, the constructor, Get)
    class MbiInd
    {
    public:
        explicit MbiInd(long index = -1) : Ind(index) {}

        long Get() const { return Ind; }

    private:
        long Ind;
    };

    // src: PDB 1.10.155 (class; its members are one gap)
    class Multiname
    {
        unsigned char unknown000[0x10];
    };

    // src: PDB 1.10.155 (class; its members are one gap)
    class ValueDetail
    {
        unsigned char unknown000[0x8];
    };

    // src: PDB 1.10.155 (class, member const_multiname, GetMultiname); the members around it are gaps
    class ConstPool
    {
    public:
        const Multiname& GetMultiname(unsigned __int64 at) const { return const_multiname[at]; }

    private:
        unsigned char unknown000[0x88];
        ArrayLH<Multiname, 339, ArrayDefaultPolicy> const_multiname;
        unsigned char unknown0a0[0x18];
    };

    // src: PDB 1.10.155 (class, base, the Flag enumeration and its enumerators, members Flags, RetTypeInd,
    // MethodBodyInfoInd, ParamTypes and OptionalParams, NeedArguments, NeedRest, HasOptionalParams,
    // GetOptionalParamCount, GetOptionalParam, GetParamType, GetParamCount, GetMethodBodyInfoInd); the member after
    // them is one gap
    class MethodInfo : public NewOverrideBase<338>
    {
    public:
        enum Flag
        {
            fNEED_ARGUMENTS = 0x01,
            fNEED_ACTIVATION = 0x02,
            fNEED_REST = 0x04,
            fHAS_OPTIONAL = 0x08,
            fSET_DXNS = 0x40,
            fHAS_PARAM_NAMES = 0x80
        };

        static bool NeedArguments(unsigned char bits) { return bits & fNEED_ARGUMENTS; }
        static bool NeedRest(unsigned char bits) { return (bits & fNEED_REST) != 0; }
        static bool HasOptionalParams(unsigned char bits) { return (bits & fHAS_OPTIONAL) != 0; }

        bool NeedArguments() const { return NeedArguments(Flags); }
        bool NeedRest() const { return NeedRest(Flags); }
        bool HasOptionalParams() const { return HasOptionalParams(Flags); }

        unsigned __int64 GetOptionalParamCount() const { return OptionalParams.GetSize(); }
        const ValueDetail& GetOptionalParam(unsigned __int64 at) const { return OptionalParams[at]; }
        const Multiname& GetParamType(const ConstPool& pool, unsigned __int64 at) const { return pool.GetMultiname(ParamTypes[at]); }
        unsigned __int64 GetParamCount() const { return ParamTypes.GetSize(); }
        MbiInd GetMethodBodyInfoInd() const { return MbiInd(MethodBodyInfoInd); }

    private:
        unsigned char Flags;
        long RetTypeInd;
        long MethodBodyInfoInd;
        ArrayLH_POD<unsigned int, 338, ArrayDefaultPolicy> ParamTypes;
        ArrayLH<ValueDetail, 338, ArrayDefaultPolicy> OptionalParams;
        unsigned char unknown040[0x18];
    };

    // src: PDB 1.10.155 (class, base, member Info, Get)
    class MethodTable : public NewOverrideBase<338>
    {
    public:
        const MethodInfo& Get(MiInd methodIndex) const { return *Info[methodIndex.Get()]; }

    private:
        ArrayLH_POD<MethodInfo*, 338, ArrayDefaultPolicy> Info;
    };

    // src: PDB 1.10.155 (class, base); its member is one gap
    class HasTraits : public NewOverrideBase<338>
    {
        unsigned char unknown000[0x18];
    };

    // src: PDB 1.10.155 (class, base, members method_info_ind, max_stack and local_reg_count, GetMethodInfo,
    // GetMaxStackSize, GetMaxLocalRegisterIndex); the members after them are one gap
    class MethodBodyInfo : public HasTraits
    {
    public:
        const MethodInfo& GetMethodInfo(const MethodTable& methods) const { return methods.Get(MiInd(method_info_ind)); }
        long GetMaxStackSize() const { return max_stack; }
        long GetMaxLocalRegisterIndex() const { return local_reg_count; }

    private:
        long method_info_ind;
        long max_stack;
        long local_reg_count;
        unsigned char unknown024[0x34];
    };

    // src: PDB 1.10.155 (class, base, member Info, Get)
    class MethodBodyTable : public NewOverrideBase<338>
    {
    public:
        const MethodBodyInfo& Get(MbiInd bodyIndex) const { return *Info[bodyIndex.Get()]; }

    private:
        ArrayLH_POD<MethodBodyInfo*, 338, ArrayDefaultPolicy> Info;
    };

    // src: PDB 1.10.155 (class, members Const_Pool, Methods and MethodBodies, GetConstPool, GetMethods,
    // GetMethodBodyTable); the members before them and between are gaps
    class File
    {
    public:
        const ConstPool& GetConstPool() const { return Const_Pool; }
        const MethodTable& GetMethods() const { return Methods; }
        const MethodBodyTable& GetMethodBodyTable() const { return MethodBodies; }

    private:
        unsigned char unknown000[0x28];
        ConstPool Const_Pool;
        MethodTable Methods;
        unsigned char unknown0f8[0x60];
        MethodBodyTable MethodBodies;
    };
}

// src: PDB 1.10.155 (class, base, member VMRef, GetVM); the members after it are one gap
class VMFile : public GASRefCountBase
{
public:
    VM& GetVM() const { return VMRef; }

private:
    VM& VMRef;
    unsigned char unknown030[0x68];
};

// src: PDB 1.10.155 (class, base, member File, GetAbcFile, GetConstPool, GetDetailValue, GetMethods, GetMethodBody,
// GetMethodInfo, GetMethodBodyInfoInd); the members after it are one gap
class VMAbcFile : public VMFile
{
public:
    const Abc::File& GetAbcFile() const { return *File.pObject; }
    const Abc::ConstPool& GetConstPool() const { return GetAbcFile().GetConstPool(); }
    Value GetDetailValue(const Abc::ValueDetail&);
    const Abc::MethodTable& GetMethods() const { return File->GetMethods(); }
    const Abc::MethodBodyTable& GetMethodBody() const { return File->GetMethodBodyTable(); }
    const Abc::MethodInfo& GetMethodInfo(Abc::MiInd methodIndex) const { return File->GetMethods().Get(methodIndex); }
    Abc::MbiInd GetMethodBodyInfoInd(Abc::MiInd methodIndex) const { return GetMethodInfo(methodIndex).GetMethodBodyInfoInd(); }

private:
    Ptr<Abc::File> File;
    unsigned char unknown0a0[0x48];
};

// src: PDB 1.10.155 (class, base, members, the constructor from a method body, the copy constructor, the
// destructor, GetMethodBodyInd, GetMethodBodyInfo, GetSavedScope, GetRegister, GetVM, GetFile, GetDefXMLNamespace,
// GetGlobalObject, ClearScopeStack, SetRegister, SetupRegisters)
class CallFrame : public NewOverrideBase<330>
{
    friend class VM;

public:
    CallFrame(const Value& owner, VMAbcFile& abcFile, Abc::MbiInd bodyIndex, bool dropResult, const ValueArrayDH& scope,
        const Traits& originTraits);
    CallFrame(const CallFrame& other);
    ~CallFrame();

    Abc::MbiInd GetMethodBodyInd() const { return MBIIndex; }
    const Abc::MethodBodyInfo& GetMethodBodyInfo() const { return GetFile().GetMethodBody().Get(GetMethodBodyInd()); }
    const ValueArrayDH& GetSavedScope() const { return *pSavedScope; }
    Value& GetRegister(unsigned __int64 at) const { return (*pRegisterFile)[at]; }
    VM& GetVM() const { return GetFile().GetVM(); }
    VMAbcFile& GetFile() const { return *pFile; }
    Instances::fl::Namespace* GetDefXMLNamespace() const { return DefXMLNamespace; }

    Instances::fl::GlobalObjectScript* GetGlobalObject() const;

    void ClearScopeStack() { pScopeStack->Resize(ScopeStackBaseInd); }

private:
    __forceinline void SetRegister(unsigned __int64 at, const Value& stored) { (*pRegisterFile)[at] = stored; }
    void SetupRegisters(const Abc::MethodInfo& mi, const Value& _this, unsigned int argc, const Value* argv);

    bool DiscardResult;
    bool ACopy;
    unsigned __int64 ScopeStackBaseInd;
    const unsigned __int64* CP;
    ValueRegisterFile* pRegisterFile;
    MemoryHeap* pHeap;
    VMAbcFile* pFile;
    Abc::MbiInd MBIIndex;
    const ValueArrayDH* pSavedScope;
    const Traits* OriginationTraits;
    ValueArrayDH* pScopeStack;
    Value* PrevInitialStackPos;
    SPtr<Instances::fl::Namespace> DefXMLNamespace;
    Value* PrevFirstStackPos;
    Value Invoker;
};

extern const TypeInfo Scaleform_GFx_AS3_fl_ErrorTI;   // fl::ErrorTI (src: PDB 1.10.155)
extern const TypeInfo Scaleform_GFx_AS3_fl_ReferenceErrorTI;   // fl::ReferenceErrorTI (src: PDB 1.10.155)
extern const TypeInfo Scaleform_GFx_AS3_fl_TypeErrorTI;   // fl::TypeErrorTI (src: PDB 1.10.155)
extern const TypeInfo Scaleform_GFx_AS3_fl_ArgumentErrorTI;   // fl::ArgumentErrorTI (src: PDB 1.10.155)

// src: PDB 1.10.155 (class, members StringManagerRef, MHeap, OpStack, RegisterFile, ScopeStack, HandleException,
// CallStack, TraitsClassClass, TraitsArray and DefXMLNamespace, the ErrorID enumeration and its enumerators, the
// nested class Error with ID, Message and its constructor, IsException, GetStringManager, GetClassTraitsClassClass,
// GetClassTraitsArray, GetMemoryHeap, MakeArray, Resolve2ClassTraits, ThrowError, ThrowReferenceError,
// ThrowTypeError, ThrowArgumentError, GetDefXMLNamespace, SetDefXMLNamespace, exec_callstatic, GetRegisters,
// GetScopeStack, AddFrame, ThrowErrorInternal); the members between are gaps
class VM
{
    friend class CallFrame;

public:
    enum ErrorID
    {
        eConvertNullToObjectError = 1009,
        eConvertUndefinedToObjectError = 1010,
        eClassNotFoundError = 1014,
        eStackOverflowError = 1023,
        eCheckTypeFailedError = 1034,
        eWrongArgumentCountError = 1063
    };

    class Error
    {
    public:
        Error(VM::ErrorID, VM&);

    private:
        VM::ErrorID ID;
        ASString Message;
    };

    bool IsException() const { return HandleException; }

    StringManager& GetStringManager() const { return StringManagerRef; }
    const ClassTraits::ClassClass& GetClassTraitsClassClass() const { return *TraitsClassClass; }
    const ClassTraits::fl::Array& GetClassTraitsArray() const { return *TraitsArray; }
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

    Pickable<Instances::fl::Array> MakeArray() const;

    const ClassTraits::Traits* Resolve2ClassTraits(VMFile&, const Abc::Multiname&);

    void ThrowError(const Error& error);
    void ThrowReferenceError(const Error& e);
    void ThrowTypeError(const Error& error);
    void ThrowArgumentError(const Error& error);

    Instances::fl::Namespace* GetDefXMLNamespace() const { return DefXMLNamespace; }
    void SetDefXMLNamespace(const SPtr<Instances::fl::Namespace>& space) { DefXMLNamespace = space; }

    void exec_callstatic(VMAbcFile& file, Abc::MiInd ind, unsigned long arg_count);

    unsigned char unknown000[0x10];
    StringManager& StringManagerRef;
    unsigned char unknown018[0x18];
    MemoryHeap* const MHeap;
    unsigned char unknown038[0x8];
    ValueStack OpStack;
    ValueRegisterFile RegisterFile;
    ValueArrayDH ScopeStack;
    bool HandleException;
    unsigned char unknown0a9[0x3f];
    ArrayPagedCC<CallFrame, 6, 64, 329> CallStack;
    unsigned char unknown110[0xc0];
    SPtr<ClassTraits::ClassClass> TraitsClassClass;
    unsigned char unknown1d8[0x40];
    SPtr<ClassTraits::fl::Array> TraitsArray;
    unsigned char unknown220[0x60];
    SPtr<Instances::fl::Namespace> DefXMLNamespace;
    unsigned char unknown288[0x48];

private:
    ValueRegisterFile& GetRegisters() { return RegisterFile; }
    ValueArrayDH& GetScopeStack() { return ScopeStack; }

    // a frame for the method body pushed on the call stack, its registers set from the receiver and the
    // arguments (the library forces it inline)
    __forceinline void AddFrame(const Value& owner, VMAbcFile& abcFile, Abc::MbiInd bodyIndex, const Value& receiver,
        int count, const Value* values, bool dropResult, const ValueArrayDH& scope, const Traits& originTraits)
    {
        // at most 128 frames (a literal, the PDB lacks the enumerator)
        if (CallStack.GetSize() == 128)
            return ThrowError(Error(eStackOverflowError, *this));

        CallFrame frame(owner, abcFile, bodyIndex, dropResult, scope, originTraits);

        const Abc::MethodInfo& method = abcFile.GetMethodBody().Get(bodyIndex).GetMethodInfo(abcFile.GetMethods());
        frame.SetupRegisters(method, receiver, count, values);

        if (IsException())
        {
            // marked as a copy, so that the frame's destructor gives back what it reserved
            frame.ACopy = true;
            return;
        }

        CallStack.PushBack(frame);
    }

    void ThrowErrorInternal(const Error&, const TypeInfo&);
};

// src: PC_PDB_2019 0x142080150 (function name)
// @f4-second-body 0x142080150
// Memory for an instance of these traits, from the machine's heap (statistics id 337, a literal: the PDB lacks the
// enumerator)
void* Traits::Alloc() const
{
    const AllocInfo allocId(337, 0, 0);

    return GetVM().MHeap->Alloc(MemSize, &allocId);
}

// src: PC_PDB_2019 0x142080fd0 (function name, parameter name)
// @f4-second-body 0x142080fd0
// written after the Scaleform GFx 4.3 source
// The other value copied in, the old one let go first
void Value::Assign(const Value& other)
{
    if (&other != this)
    {
        Release();
        SIMD::IS::PrefetchObj(&other);
        memcpy(this, &other, sizeof(Value));
        AddRef();
    }
}

// src: PC_PDB_2019 0x1420ae1d0 (function name)
// @f4-second-body 0x1420ae1d0
// written after the Scaleform GFx 4.3 source
const Value& Value::GetUndefined()
{
    static Value v;

    return v;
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

// The global object of a call frame: the first saved scope's object, else the object in register zero
// src: PC_PDB_2019 0x1420a6ac0 (function name)
// written after the Scaleform GFx 4.3 source
// @f4-second-body 0x1420a6ac0
Instances::fl::GlobalObjectScript* CallFrame::GetGlobalObject() const
{
    const ValueArrayDH& saved = GetSavedScope();

    if (!saved.IsEmpty())
        return static_cast<Instances::fl::GlobalObjectScript*>(saved[0].GetObjectA());

    const Value& first = GetRegister(0);
    if (first.IsObject())
        return static_cast<Instances::fl::GlobalObjectScript*>(first.GetObjectA());

    return 0;
}

// src: PC_PDB_2019 0x1420b6ec0 (function name)
// @f4-second-body 0x1420b6ec0
// written after the Scaleform GFx 4.3 source
// A new empty array, from the array class's instance traits
Pickable<Instances::fl::Array> VM::MakeArray() const
{
    InstanceTraits::fl::Array& traits = static_cast<InstanceTraits::fl::Array&>(GetClassTraitsArray().GetInstanceTraits());

    return traits.MakeInstance(traits);
}

// src: PC_PDB_2019 0x14207c120 (function name, parameter names)
// @f4-second-body 0x14207c120
// A dynamic property added or set; a property that must not be enumerated carries the key's first flag bit (0x1, a
// literal: the PDB lacks the enumerator)
void Object::AddDynamicSlotValuePair(const ASString& prop_name, const Value& v, SlotInfo::Attribute a)
{
    unsigned int keyFlags = a == SlotInfo::aDontEnum ? 0x1 : 0;

    DynAttrs.Set(DynAttrsKey(prop_name, keyFlags), v);
}

// src: PC_PDB_2019 0x1420d87d0 (function name, parameter name)
// @f4-second-body 0x1420d87d0
// A reference error thrown
void VM::ThrowReferenceError(const Error& e)
{
    ThrowErrorInternal(e, Scaleform_GFx_AS3_fl_ReferenceErrorTI);
}

// src: PDB 1.10.155 (function name)
// @f4-second-body 0x1420d8800
// A type error thrown
void VM::ThrowTypeError(const Error& error)
{
    ThrowErrorInternal(error, Scaleform_GFx_AS3_fl_TypeErrorTI);
}

// src: PDB 1.10.155 (function name)
// An argument error thrown (it equals the game's copy at 0x1420d83e0, which the shared map does not name)
void VM::ThrowArgumentError(const Error& error)
{
    ThrowErrorInternal(error, Scaleform_GFx_AS3_fl_ArgumentErrorTI);
}

// src: PDB 1.10.155 (function name)
// An error thrown (it equals the game's copy at 0x1420d83f0, which the shared map does not name)
void VM::ThrowError(const Error& error)
{
    ThrowErrorInternal(error, Scaleform_GFx_AS3_fl_ErrorTI);
}

// src: PC_PDB_2019 0x14205f480 (function name; kept copy)
// the frame of a method body: the caller's stack positions kept, room reserved on the stack and in the
// registers for the body, the default XML namespace taken over from the VM (the library defines it in its
// header after the VM class, forced inline)
__forceinline CallFrame::CallFrame(const Value& owner, VMAbcFile& abcFile, Abc::MbiInd bodyIndex, bool dropResult,
    const ValueArrayDH& scope, const Traits& originTraits)
    : DiscardResult(dropResult)
    , ACopy(false)
    , ScopeStackBaseInd(abcFile.GetVM().GetScopeStack().GetSize())
    , CP(0)
    , pRegisterFile(&abcFile.GetVM().GetRegisters())
    , pHeap(abcFile.GetVM().GetMemoryHeap())
    , pFile(&abcFile)
    , MBIIndex(bodyIndex)
    , pSavedScope(&scope)
    , OriginationTraits(&originTraits)
    , pScopeStack(&abcFile.GetVM().GetScopeStack())
    , Invoker(owner)
{
    ValueStack& opStack = abcFile.GetVM().OpStack;
    PrevInitialStackPos = opStack.GetCurrent();
    PrevFirstStackPos = opStack.GetFirst();

    const Abc::MethodBodyInfo& body = GetMethodBodyInfo();

    // one place more than the body needs: the return opcodes leave the result on the method's stack
    opStack.Reserve(static_cast<unsigned short>(body.GetMaxStackSize() + 1));

    pRegisterFile->Reserve(static_cast<unsigned short>(body.GetMaxLocalRegisterIndex()));

    VM& machine = GetVM();
    if (machine.GetDefXMLNamespace())
    {
        DefXMLNamespace = machine.GetDefXMLNamespace();
        machine.SetDefXMLNamespace(0);
    }
}

// src: PC_PDB_2019 0x14205f360 (function name, parameter name)
// @f4-second-body 0x14205f360
// written after the Scaleform GFx 4.3 source
// A copy of a frame, always marked as a copy (its destructor gives back what the frame reserved)
CallFrame::CallFrame(const CallFrame& other)
    : DiscardResult(other.DiscardResult)
    , ACopy(true)
    , ScopeStackBaseInd(other.ScopeStackBaseInd)
    , CP(other.CP)
    , pRegisterFile(other.pRegisterFile)
    , pHeap(other.pHeap)
    , pFile(other.pFile)
    , MBIIndex(other.MBIIndex)
    , pSavedScope(other.pSavedScope)
    , OriginationTraits(other.OriginationTraits)
    , pScopeStack(other.pScopeStack)
    , PrevInitialStackPos(other.PrevInitialStackPos)
    , DefXMLNamespace(other.DefXMLNamespace)
    , PrevFirstStackPos(other.PrevFirstStackPos)
    , Invoker(other.Invoker)
{
}

// src: PC_PDB_2019 0x14206bb00 (function name)
// @f4-second-body 0x14206bb00
// written after the Scaleform GFx 4.3 source
// A copy gives back what its frame reserved: the stack and register room, the scope entries above its base, and
// the default XML namespace goes back to the VM
CallFrame::~CallFrame()
{
    if (pRegisterFile && pScopeStack && ACopy)
    {
        ValueStack& operands = GetVM().OpStack;
        operands.ReleaseReserved(PrevFirstStackPos);
        pRegisterFile->ReleaseReserved(static_cast<unsigned short>(GetMethodBodyInfo().GetMaxLocalRegisterIndex()));
        ClearScopeStack();

        GetVM().SetDefXMLNamespace(GetDefXMLNamespace());
    }
}

// src: PC_PDB_2019 0x1420d5030 (function name, parameter and local names)
// @f4-second-body 0x1420d5030
// written after the Scaleform GFx 4.2 source
// The registers of a new frame: the receiver in register zero (the global object for a null or undefined one), each
// declared parameter coerced to its type (an optional one's default where the call passed too few), then the rest
// array or the arguments array with its "callee" property
void CallFrame::SetupRegisters(const Abc::MethodInfo& mi, const Value& _this, unsigned int argc, const Value* argv)
{
    int next = 0;
    SetRegister(next++, (_this.IsNullOrUndefined() ? Value(GetGlobalObject()) : _this));

    const unsigned __int64 declared = mi.GetParamCount();
    const unsigned __int64 firstDefaulted = declared - mi.GetOptionalParamCount();

    for (unsigned int param = 0; param < declared; ++param)
    {
        const Abc::Multiname& typeName = mi.GetParamType(GetFile().GetConstPool(), param);
        const ClassTraits::Traits* type = GetVM().Resolve2ClassTraits(GetFile(), typeName);

        if (type == 0)
            return GetVM().ThrowReferenceError(VM::Error(VM::eClassNotFoundError, GetVM()));

        Value result = Value::GetUndefined();

        if (param < argc)
        {
            if (!type->Coerce(argv[param], result))
                return GetVM().ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
        }
        else
        {
            if (mi.HasOptionalParams() && param >= firstDefaulted)
            {
                if (!type->Coerce(GetFile().GetDetailValue(mi.GetOptionalParam(param - firstDefaulted)), result))
                    return GetVM().ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
            }
            else if (type != &GetVM().GetClassTraitsClassClass())
            {
                return GetVM().ThrowArgumentError(VM::Error(VM::eWrongArgumentCountError, GetVM()));
            }
        }

        SetRegister(next++, result);
    }

    if (mi.NeedRest())
    {
        Pickable<Instances::fl::Array> rest = GetVM().MakeArray();
        SetRegister(next++, rest);

        if (argc > declared)
            rest->Append(static_cast<unsigned int>(argc - declared), argv + declared);
    }
    else if (mi.NeedArguments())
    {
        Pickable<Instances::fl::Array> arguments = GetVM().MakeArray();
        SetRegister(next++, arguments);

        // the declared parameters are copied from their registers (between the receiver and this array)
        const unsigned int inRegisters = next - 2;

        for (unsigned int index = 0; index < argc; ++index)
        {
            if (index < inRegisters)
                arguments->PushBack(GetRegister(index + 1));
            else
                arguments->PushBack(argv[index]);
        }

        {
            Value callee;

            Value::KindType kind = Invoker.GetKind();
            switch (kind)
            {
            case Value::kVTableInd:
                callee = Value(_this.GetObjectA(), Invoker.GetVTableInd(), false);
                break;
            case Value::kFunction:
                callee = Invoker;
                break;
            default:
                callee = Invoker;
            }

            arguments->AddDynamicSlotValuePair(GetVM().GetStringManager().CreateConstString("callee"), callee);
        }
    }
}

// src: PDB 1.10.155 (class, members VMRef and OpStack, the constructor, CheckObject, GetVM, GetOpStack)
class StackReader
{
public:
    StackReader(VM& owner)
        : VMRef(owner)
        , OpStack(owner.OpStack)
    {
    }

    // a null or undefined object throws a type error
    void CheckObject(const Value& subject) const
    {
        if (subject.IsNullOrUndefined())
            GetVM().ThrowTypeError(VM::Error(
                subject.IsNull() ? VM::eConvertNullToObjectError : VM::eConvertUndefinedToObjectError,
                GetVM()));
    }

protected:
    VM& GetVM() const { return VMRef; }
    ValueStack& GetOpStack() { return OpStack; }

private:
    VM& VMRef;
    ValueStack& OpStack;
};

// src: PDB 1.10.155 (struct, base, members ArgNum, FixedArr and CallArgs, the constructor, GetCallArgs)
struct ReadArgs : public StackReader
{
    ReadArgs(VM&, unsigned long);

    // the arguments: the fixed array for up to eight, else the heap array
    __forceinline const Value* GetCallArgs() const
    {
        if (ArgNum <= eFixedArrSize)
            return FixedArr;
        else
            return CallArgs.GetDataPtr();
    }

private:
    enum { eFixedArrSize = 8 };

    const unsigned ArgNum;
    Value FixedArr[eFixedArrSize];
    ValueArrayDH CallArgs;
};

// src: PDB 1.10.155 (struct, base, member ArgObject, the constructor)
struct ReadArgsObject : public ReadArgs
{
    __forceinline ReadArgsObject(VM& machine, unsigned long count)
        : ReadArgs(machine, count)
        , ArgObject(GetOpStack())
    {
        CheckObject(ArgObject);
    }

    Value ArgObject;
};

// src: PC_PDB_2019 0x1420df880 (function name, parameter and local names)
// written after the Scaleform GFx 4.3 source
void VM::exec_callstatic(VMAbcFile& file, Abc::MiInd ind, unsigned long arg_count)
{
    ReadArgsObject args(*this, arg_count);

    if (IsException())
        return;

    // the method at the index runs on the object, in the scope its class stored
    const Abc::MbiInd bodyIndex = file.GetMethodBodyInfoInd(ind);
    const Traits& objectTraits = args.ArgObject.GetObjectA()->GetTraits();

    AddFrame(Value::GetUndefined(), file, bodyIndex, args.ArgObject, arg_count, args.GetCallArgs(), false,
        objectTraits.GetStoredScopeStack(), objectTraits);
}
}
}
}
