#include "f4_common.h"
#include <new>
#include <xmmintrin.h>
#include <string.h>

// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
// src: PDB 1.10.155 (struct, member StatId, the constructor)
struct AllocInfo
{
    AllocInfo(unsigned int statId, const char*, unsigned int) : StatId(statId) {}

    unsigned int StatId;
};

// src: PDB 1.10.155 (class and its slots up to AllocAutoHeap)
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
    virtual void* AllocAutoHeap(const void*, size_t, const AllocInfo*) = 0;
    virtual void* AllocAutoHeap(const void*, size_t, size_t, const AllocInfo*) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

// src: PDB 1.10.155 (Free, Realloc, AllocAutoHeap)
class Memory
{
public:
    static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }
    static void* Realloc(void* memory, size_t newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(memory, newSize); }

    static void* AllocInHeap(MemoryHeap* pheap, size_t size, const AllocInfo& info) { return pheap->Alloc(size, &info); }
};

// src: PDB 1.10.155 (class template and its delete operator)
template <int Tag>
class NewOverrideBase
{
public:
    static void operator delete(void* ptr) { Memory::Free(ptr); }
};

// src: PDB 1.10.155 (struct, member Capacity, the size policy functions)
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}

    size_t GetMinCapacity() const { return 0; }
    size_t GetGranularity() const { return 4; }
    bool NeverShrinking() const { return 0; }

    size_t GetCapacity() const { return Capacity; }
    void SetCapacity(size_t capacity) { Capacity = capacity; }

private:
    size_t Capacity;
};

// src: PDB 1.10.155 (class template, the dynamic-heap allocator base: Alloc takes the heap itself, Free and Realloc go to the global heap)
template <int Tag>
class AllocatorBaseDH
{
public:
    enum { StatId = Tag };

    static void* Alloc(const void* pheap, size_t size, const char*, unsigned)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheap, size, AllocInfo(StatId, 0, 0));
    }

    static void* Realloc(void* p, size_t newSize, const char*, unsigned)
    {
        return Memory::Realloc(p, newSize);
    }

    static void Free(void* p) { Memory::Free(p); }
};

// src: PDB 1.10.155 (class template, construction and destruction of movable objects)
template <class ElemT>
class ConstructorMov
{
public:
    static void Construct(void* p) { ::new (p) ElemT; }

    static void Construct(void* p, const ElemT& source) { ::new (p) ElemT(source); }

    static void ConstructArray(void* p, size_t count)
    {
        for (size_t i = 0; i < count; ++i)
            Construct(static_cast<ElemT*>(p) + i);
    }

    static void Destruct(ElemT* p) { p->~ElemT(); }

    static void DestructArray(ElemT* p, size_t count)
    {
        p += count - 1;
        for (size_t i = 0; i < count; ++i, --p)
            p->~ElemT();
    }

    static bool IsMovable() { return true; }
};

// src: PDB 1.10.155 (struct templates, the allocators over those bases)
template <class ElemT, int Tag>
struct AllocatorDH : AllocatorBaseDH<Tag>, ConstructorMov<ElemT>
{
};

// src: PDB 1.10.155 (struct template, the array data base: Data, Size and Policy; Reserve and ResizeNoConstruct)
template <class ElemT, class AllocT, class PolicyT>
struct ArrayDataBase
{
    typedef ElemT ValueType;
    typedef AllocT AllocatorType;
    typedef PolicyT SizePolicyType;

    ArrayDataBase() : Data(0), Size(0), Policy() {}

    ~ArrayDataBase()
    {
        AllocT::DestructArray(Data, Size);
        AllocT::Free(Data);
    }

    size_t GetCapacity() const { return Policy.GetCapacity(); }

    void Reserve(const void* pheapAddr, size_t newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < GetCapacity())
            return;

        if (newCapacity < Policy.GetMinCapacity())
            newCapacity = Policy.GetMinCapacity();

        if (newCapacity == 0)
        {
            if (Data)
            {
                AllocT::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            size_t gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                if (AllocT::IsMovable())
                {
                    Data = (ElemT*)AllocT::Realloc(Data, sizeof(ElemT) * newCapacity, "", 0);
                }
                else
                {
                    ElemT* newData = (ElemT*)AllocT::Alloc(pheapAddr, sizeof(ElemT) * newCapacity, "", 0);
                    size_t i, s;
                    s = (Size < newCapacity) ? Size : newCapacity;
                    for (i = 0; i < s; ++i)
                    {
                        AllocT::Construct(&newData[i], Data[i]);
                        AllocT::Destruct(&Data[i]);
                    }
                    for (i = s; i < Size; ++i)
                    {
                        AllocT::Destruct(&Data[i]);
                    }
                    AllocT::Free(Data);
                    Data = newData;
                }
            }
            else
            {
                Data = (ElemT*)AllocT::Alloc(pheapAddr, sizeof(ElemT) * newCapacity, "", 0);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    void ResizeNoConstruct(const void* pheapAddr, size_t newSize)
    {
        size_t oldSize = Size;

        if (newSize < oldSize)
        {
            AllocT::DestructArray(Data + newSize, oldSize - newSize);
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

    ElemT* Data;
    size_t Size;
    PolicyT Policy;
};

// src: PDB 1.10.155 (struct template, the array data with a heap pointer)
template <class ElemT, class AllocT, class PolicyT>
struct ArrayDataDH : ArrayDataBase<ElemT, AllocT, PolicyT>
{
    typedef ArrayDataBase<ElemT, AllocT, PolicyT> BaseType;

    ArrayDataDH(MemoryHeap* heap) : BaseType(), pHeap(heap) {}

    void PushBack(const ElemT& val)
    {
        BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
        AllocT::Construct(this->Data + this->Size - 1, val);
    }

    void Resize(size_t newSize)
    {
        size_t oldSize = this->Size;
        BaseType::ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize)
            AllocT::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    const MemoryHeap* pHeap;
};

// src: PDB 1.10.155 (class template, the resizable array over its data)
template <class ArrayDataT>
class ArrayBase
{
public:
    typedef typename ArrayDataT::ValueType ValueType;

    ArrayBase(MemoryHeap* heap) : Data(heap) {}

    size_t GetSize() const { return Data.Size; }

    void Resize(size_t newSize) { Data.Resize(newSize); }

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    ValueType& Back() { return Data.Data[Data.Size - 1]; }

    void PopBack(size_t count = 1) { Data.Resize(Data.Size - count); }

    ValueType Pop()
    {
        ValueType t = Back();
        PopBack();
        return t;
    }

    const ValueType& operator[](size_t index) const { return Data.Data[index]; }

    ArrayDataT Data;
};

template <class ElemT, int Tag, class PolicyT>
class ArrayDH : public ArrayBase<ArrayDataDH<ElemT, AllocatorDH<ElemT, Tag>, PolicyT> >
{
public:
    ArrayDH(MemoryHeap* heap) : ArrayBase<ArrayDataDH<ElemT, AllocatorDH<ElemT, Tag>, PolicyT> >(heap) {}
};

template <int Tag>
class AllocatorBaseLH
{
public:
    enum { StatId = Tag };

};

// src: PDB 1.10.155 (struct template, the general array data: the heap is the array's own address)
template <class ElemT, class AllocT, class PolicyT>
struct ArrayData : ArrayDataBase<ElemT, AllocT, PolicyT>
{
    typedef ArrayDataBase<ElemT, AllocT, PolicyT> BaseType;

};

template <class ElemT, int Tag>
struct AllocatorLH : AllocatorBaseLH<Tag>, ConstructorMov<ElemT>
{
};

// src: PDB 1.10.155 (class template, the array of movable objects in the global heap)
template <class ElemT, int Tag, class PolicyT>
class ArrayLH : public ArrayBase<ArrayData<ElemT, AllocatorLH<ElemT, Tag>, PolicyT> >
{
};

// src: PDB 1.10.155 (class template, the array of plain data in the global heap)
template <class ElemT, int Tag, class PolicyT>
class ArrayLH_POD : public ArrayBase<ArrayData<ElemT, AllocatorLH<ElemT, Tag>, PolicyT> >
{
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
    static void Prefetch(const void* p, int offset)
    {
        _mm_prefetch(static_cast<const char*>(p) + offset, _MM_HINT_T1);
    }

    // Every 32-byte line of the object, the last one first (objects up to eight lines)
    template <class T>
    static void PrefetchObj(const T* obj)
    {
        switch ((sizeof(T) - 1) / 32)
        {
        default:
        case 7:
            Prefetch(obj, 7 * 32);
        case 6:
            Prefetch(obj, 6 * 32);
        case 5:
            Prefetch(obj, 5 * 32);
        case 4:
            Prefetch(obj, 4 * 32);
        case 3:
            Prefetch(obj, 3 * 32);
        case 2:
            Prefetch(obj, 2 * 32);
        case 1:
            Prefetch(obj, 1 * 32);
        case 0:
            Prefetch(obj, 0);
        }
    }
};
}

// src: PDB 1.10.155 (the default instruction set)
typedef SSE::InstructionSet IS;
}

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
    ASStringNode* pLower;
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;
};

namespace AS3
{
template <int Id>
class RefCountCollector;

struct ThunkInfo;
class Object;
class Class;
class Traits;
class SlotInfo;
class VM;
class VMFile;
class VMAbcFile;
class VMAppDomain;
class VTable;

namespace Instances
{
class Function;
class ThunkFunction;
}

namespace InstanceTraits
{
class Traits;
class Thunk;
class ThunkFunction;
class MethodInd;
class VTableInd;
}

namespace ClassTraits
{
class Traits;
class Function;
class ClassClass;

namespace fl
{
class Boolean;
class Number;
class int_;
class uint;
}
}

// src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots, Increment,
// Decrement, SetState, IsRefCntZero, AddRef, Release, ReleaseInternal, the States enumerators); the reference
// count is the low 22 bits, the state bits are 28 to 30 and the to-be-finalized flag is 0x400000 (literals,
// the PDB lacks the enumerators); the collector links before it are one gap
template <int Id>
class RefCountBaseGC : public NewOverrideBase<Id>
{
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

    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~0x400000u;
    }

    void Release() const
    {
        if (IsRefCntZero())
            return;

        Decrement();
        ReleaseInternal();
    }

private:
    bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
    void Increment() const { ++RefCount; }
    void Decrement() const { --RefCount; }
    void SetState(States state) const { RefCount = (RefCount & ~(7u << 28)) | ((static_cast<unsigned long>(state) & 7u) << 28); }
    void ReleaseInternal() const;

    unsigned char unknown008[0x18];
    mutable unsigned long RefCount;
};

// src: PDB 1.10.155 (class, base)
class GASRefCountBase : public RefCountBaseGC<328>
{
};

namespace Instances
{
namespace fl
{
// src: PDB 1.10.155 (class, base)
class Namespace : public GASRefCountBase
{
public:
    unsigned char unknown028[0x40];
};
}
}

// src: PDB 1.10.155 (class, base, members RefCount and pObject, Release): the proxy a weak value holds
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

// src: PDB 1.10.155 (class template, member pObject, GetPtr)
template <class T>
class SPtr
{
public:
    T* GetPtr() const { return pObject; }
    T* operator->() const { return pObject; }

private:
    T* pObject;
};

// src: PDB 1.10.155 (class, base)
class Object : public GASRefCountBase
{
public:
    const Traits& GetTraits() const;

    SPtr<Traits> pTraits;
    unsigned char unknown030[0x10];
};

namespace Abc
{
// src: PDB 1.10.155 (class, member Ind, the constructor, Get)
class MiInd
{
public:
    MiInd(long ind) : Ind(ind) {}

    long Get() const { return Ind; }

private:
    long Ind;
};
}

// src: PDB 1.10.155 (class, member Index, the constructor, Get)
class AbsoluteIndex
{
public:
    AbsoluteIndex(__int64 ind) : Index(ind) {}

    unsigned long Get() const { return static_cast<unsigned long>(Index); }

private:
    __int64 Index;
};

// src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors, the destructor, the kind
// enumerators, TraceNullType, GetKind, SetTraceNullType, SetWith, the reference helpers, AddRef,
// AddRefInternal, Release, ReleaseInternal)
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

    enum TraceNullType
    {
        NotNull = 0,
        Null = 1,
        NullOrNot = 2
    };

    Value() : Flags(0), Bonus() {}

    // the library declares the copy constructor, the tracer constructors, AddRef and Release
    // force-inlined (SF_INLINE)
    __forceinline Value(const Value& other)
        : Flags(other.Flags)
        , Bonus(other.Bonus)
        , value(other.value)
    {
        other.AddRef();
    }

    __forceinline Value(InstanceTraits::Traits& tr, TraceNullType isNull)
        : Flags(kInstanceTraits)
        , value(tr)
    {
        SetTraceNullType(isNull);
        SetWith(false);
    }

    __forceinline Value(ClassTraits::Traits& tr, TraceNullType isNull)
        : Flags(kClassTraits)
        , value(tr)
    {
        SetTraceNullType(isNull);
        SetWith(false);
    }

    // a vtable index closure's kind carries the index and the traits it belongs to
    Value(long v, const Traits& tr, KindType k)
        : Flags(k)
        , value(v, tr)
    {
    }

    ~Value() { Release(); }

    Value& operator=(const Value& other)
    {
        Assign(other);
        return *this;
    }

    // a copy of another value over this one
    void Assign(const Value& other);

    // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

    // the function a function value stands for, the thunk behind a thunk value, the function object's thunk
    const Instances::Function& AsFunction() const;
    const ThunkInfo& AsThunk() const { return *value.VS._1.VThunk; }
    const Instances::ThunkFunction& AsThunkFunction() const;

    // the traits and the index of a method or vtable index value
    const Traits& GetTraits() const { return *value.VS._2.pTraits; }
    Abc::MiInd GetMethodInfoInd() const { return Abc::MiInd(value.VS._1.VInt); }
    long GetVTableInd() const { return value.VS._1.VInt; }

private:
    // src: PDB 1.10.155 (union Extra, member pWeakProxy)
    union Extra
    {
        Extra() : pWeakProxy(0) {}

        WeakProxy* pWeakProxy;
    };

    // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU)
    union V1U
    {
        long VInt;
        ASStringNode* VStr;
        Object* VObj;
        Class* VClass;
        const ThunkInfo* VThunk;
        Instances::fl::Namespace* VNs;
        InstanceTraits::Traits* VITraits;
        ClassTraits::Traits* VCTraits;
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
        VU(InstanceTraits::Traits& tr) { VS._1.VITraits = &tr; }
        VU(ClassTraits::Traits& tr) { VS._1.VCTraits = &tr; }
        VU(long v, const Traits& tr)
        {
            VS._1.VInt = v;
            VS._2.pTraits = &tr;
        }

        double VNumber;
        VStruct VS;
    };

    // the weak-reference bit is 0x200, the with bit 0x100, the null-type field the two bits from bit 5
    // (literals, the PDB lacks the enumerators)
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
    bool IsWeakRef() const { return (Flags & 0x200) != 0; }

    void SetKind(KindType v) { Flags = (Flags & ~0x1f) | static_cast<unsigned long>(v); }
    void SetWeakRef(bool v) { Flags = (Flags & ~0x200) | (-static_cast<long>(v) & 0x200); }
    void SetTraceNullType(TraceNullType v) { Flags = (Flags & ~0x60u) | (static_cast<unsigned long>(v) << 5); }
    void SetWith(bool v) { Flags = (Flags & ~0x100u) | (-static_cast<long>(v) & 0x100); }

    void AddRefString() const { value.VS._1.VStr->AddRef(); }
    void AddRefObject() const
    {
        if (value.VS._1.VObj)
            value.VS._1.VObj->AddRef();
    }

    void AddRefClosure() const
    {
        if (value.VS._2.VObj)
            value.VS._2.VObj->AddRef();
    }

    void AddRefInternal() const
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

    void ReleaseInternal();

    void AddRefWeakRef() const { Bonus.pWeakProxy->AddRef(); }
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

//BEGIN 1420c6890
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
//END 1420c6890

//BEGIN 1420c6b30
// src: PC_PDB_2019 0x1420c6b30 (function name)
// @f4-second-body 0x1420c6b30
// The weak reference let go: the proxy's count drops and the value becomes undefined
// written after the Scaleform GFx 4.3 source
void Value::ReleaseWeakRef()
{
    Bonus.pWeakProxy->Release();

    Bonus.pWeakProxy = 0;
    value.VS._1.VObj = 0;
    value.VS._2.VObj = 0;

    SetWeakRef(false);
    SetKind(kUndefined);
}
//END 1420c6b30

namespace Abc
{
// src: PDB 1.10.155 (struct, member kind, GetType, the Type enumerators)
struct TraitInfo
{
    enum Type
    {
        tSlot = 0,
        tMethod = 1,
        tGetter = 2,
        tSetter = 3,
        tClass = 4,
        tFunction = 5,
        tConst = 6
    };

    unsigned char kind;
    unsigned char unknown001[0x2f];
};
}

// src: PDB 1.10.155 (class, the bit fields and members, the binding-type enumerators, IsClass, GetDataType)
class SlotInfo
{
public:
    enum BindingType
    {
        BT_Unknown = 0,
        BT_ValueArray = 1
    };

    long ReadOnly : 2;
    long DontEnum : 2;
    long DontDelete : 2;
    long Internal : 2;
    long CppBinding : 2;
    long BindType : 5;
    long ValueInd : 17;
    long Padding01;
    unsigned char unknown008[0x18];
    const Abc::TraitInfo* TI;
};

// src: PDB 1.10.155 (class template, member pObject)
template <class T>
class Ptr
{
public:
    T* GetPtr() const { return pObject; }

private:
    T* pObject;
};

// src: PDB 1.10.155 (the array of the global heap with a statistics id; operator[], GetSize)
template <class T, int Id, class Sizing>
class ArrayLH
{
public:

    ArrayDataBase<T, AllocatorLH<T, Id>, Sizing> Storage;
};

// src: PDB 1.10.155 (class, members FirstOwnSlotNum, Parent and VArray, the nested Pair with Key, Prev and
// Value, GetSlotInfoNum, GetSlotInfo)
class Slots
{
public:
    struct Pair
    {
        Ptr<GFx::ASStringNode> Key;
        __int64 Prev;
        SlotInfo Value;
    };

private:
    unsigned __int64 FirstOwnSlotNum;
    const Slots* Parent;
    ArrayLH<Pair, 332, ArrayDefaultPolicy> VArray;
    unsigned char unknown028[8];
};

// src: PDB 1.10.155 (class, bases, members FirstOwnSlotInd and pVM and pParent, GetFirstOwnSlotIndex, GetVM,
// GetSlotInfo)
class Traits : public GASRefCountBase, public Slots
{
public:
    virtual bool IsGlobal() const;
    virtual void unknown020() const = 0;
    virtual void unknown028() const = 0;
    virtual unsigned int GetFixedMemSize() const;
    virtual VMAbcFile* GetFilePtr() const;

    VTable& GetVT() const;

private:
    AbsoluteIndex FirstOwnSlotInd;
    unsigned char unknown060[0x10];
    __int64 Flags;
    unsigned char unknown078[8];
    VM* pVM;
    unsigned char unknown088[8];
    SPtr<const Traits> pParent;
    unsigned char unknown098[0x30];
};

namespace InstanceTraits
{
// src: PDB 1.10.155 (classes, base)
class Traits : public AS3::Traits
{
};

class CTraits : public Traits
{
};

class Thunk : public CTraits
{
};

class ThunkFunction : public CTraits
{
};

class MethodInd : public CTraits
{
};

class VTableInd : public CTraits
{
};
}

// the traits of an object
inline const Traits& Object::GetTraits() const { return *pTraits.GetPtr(); }

namespace ClassTraits
{
// src: PDB 1.10.155 (class, base, member ITraits, GetInstanceTraits)
class Traits : public AS3::Traits
{
public:
    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits.GetPtr(); }

private:
    SPtr<InstanceTraits::Traits> ITraits;
};

// src: PDB 1.10.155 (class, base, members ThunkTraits, ThunkFunctionTraits, MethodIndTraits and
// VTableTraits)
class Function : public Traits
{
public:

private:
    SPtr<InstanceTraits::Thunk> ThunkTraits;
    SPtr<InstanceTraits::ThunkFunction> ThunkFunctionTraits;
    SPtr<InstanceTraits::MethodInd> MethodIndTraits;
    SPtr<InstanceTraits::VTableInd> VTableTraits;
};

// src: PDB 1.10.155 (classes, base)
class ClassClass : public Traits
{
};

namespace fl
{
class Object : public Traits
{
};

class Namespace : public Traits
{
};

class String : public Traits
{
};

class Boolean : public Object
{
};

class Number : public Object
{
};

class int_ : public Object
{
};

class uint : public Object
{
};
}
}

namespace Abc
{
// src: PDB 1.10.155 (class, the OpCode enumeration and the op_call enumerator)
class Code
{
public:
    enum OpCode
    {
        op_call = 0x41
    };
};
}

namespace Abc
{
// src: PDB 1.10.155 (class, members Ind, NextIndex, NameIndex and Kind)
class Multiname
{
    long Ind;
    long NextIndex;
    long NameIndex;
    long Kind;
};

// src: PDB 1.10.155 (class, members Flags and RetTypeInd, GetReturnType)
class ConstPool;

class MethodInfo
{
public:
    const Multiname& GetReturnType(const ConstPool& pool) const;

private:
    unsigned char Flags;
    long RetTypeInd;
    unsigned char unknown008[0x50];
};

// src: PDB 1.10.155 (class, member const_multiname, GetMultiname)
class ConstPool
{
public:
    const Multiname& GetMultiname(unsigned __int64 ind) const { return const_multiname[ind]; }

private:
    unsigned char unknown000[0x88];
    Scaleform::ArrayLH<Multiname, 339, ArrayDefaultPolicy> const_multiname;
    unsigned char unknown0a0[0x18];
};

// src: PDB 1.10.155 (class, member Info, Get)
class MethodTable
{
public:
    const MethodInfo& Get(MiInd ind) const { return *Info[ind.Get()]; }

private:
    Scaleform::ArrayLH_POD<MethodInfo*, 338, ArrayDefaultPolicy> Info;
};

// src: PDB 1.10.155 (class, members Const_Pool and Methods, GetConstPool, GetMethods)
class File
{
public:
    const ConstPool& GetConstPool() const { return Const_Pool; }
    const MethodTable& GetMethods() const { return Methods; }

private:
    unsigned char unknown000[0x28];
    ConstPool Const_Pool;
    MethodTable Methods;
    unsigned char unknown0f8[0x78];
};

inline const Multiname& MethodInfo::GetReturnType(const ConstPool& pool) const { return pool.GetMultiname(RetTypeInd); }
}

// src: PDB 1.10.155 (class, members VMRef and AppDomain, GetAppDomain, GetVM)
class VMFile : public GASRefCountBase
{
public:
    VMAppDomain& GetAppDomain() const { return *AppDomain.GetPtr(); }
    VM& GetVM() const { return VMRef; }

private:
    VM& VMRef;
    SPtr<VMAppDomain> AppDomain;
    unsigned char unknown038[0x60];
};

// src: PDB 1.10.155 (class, base, member File, GetAbcFile, GetConstPool, GetMethods, GetMethodInfo)
class VMAbcFile : public VMFile
{
public:
    const Abc::File& GetAbcFile() const { return *File.GetPtr(); }
    const Abc::ConstPool& GetConstPool() const { return GetAbcFile().GetConstPool(); }
    const Abc::MethodTable& GetMethods() const { return GetAbcFile().GetMethods(); }
    const Abc::MethodInfo& GetMethodInfo(Abc::MiInd ind) const { return GetMethods().Get(ind); }

private:
    Ptr<Abc::File> File;
    unsigned char unknown0a0[0x48];
};

// src: PDB 1.10.155 (class, members pTraits and VTMethods, GetRaw)
class VTable
{
public:
    const Value& GetRaw(AbsoluteIndex ind) const { return VTMethods[ind.Get()]; }

private:
    Traits* pTraits;
    Scaleform::ArrayLH<Value, 331, ArrayDefaultPolicy> VTMethods;
};

// src: PDB 1.10.155 (classes, bases and members MethodInfoInd and File, GetFile, GetReturnType)
namespace InstanceTraits
{
class Function : public CTraits
{
public:
    VMAbcFile& GetFile() const { return *File.GetPtr(); }
    const Abc::Multiname& GetReturnType() const;

private:
    unsigned char unknown0c8[0x28];
    Abc::MiInd MethodInfoInd;
    SPtr<VMAbcFile> File;
    unsigned char unknown100[8];
};
}

// src: PDB 1.10.155 (classes, bases, member Thunk, GetThunk, GetFile, GetReturnType,
// GetInstanceTraitsFunction)
namespace Instances
{
class FunctionBase : public Object
{
    unsigned char unknown040[8];
};

class Function : public FunctionBase
{
public:
    const Abc::Multiname& GetReturnType() const { return GetInstanceTraitsFunction().GetReturnType(); }
    VMAbcFile& GetFile() const { return GetInstanceTraitsFunction().GetFile(); }

    const InstanceTraits::Function& GetInstanceTraitsFunction() const
    {
        return static_cast<const InstanceTraits::Function&>(GetTraits());
    }

private:
    unsigned char unknown048[0x20];
};

class ThunkFunction : public FunctionBase
{
public:
    const ThunkInfo& GetThunk() const { return Thunk; }

private:
    const ThunkInfo& Thunk;
};
}

inline const Instances::Function& Value::AsFunction() const
{
    return static_cast<const Instances::Function&>(*value.VS._1.VObj);
}

inline const Instances::ThunkFunction& Value::AsThunkFunction() const
{
    return static_cast<const Instances::ThunkFunction&>(*value.VS._1.VObj);
}

// src: PDB 1.10.155 (class, members pFile and OriginationTraits, GetFile)
class CallFrame
{
public:
    VMAbcFile& GetFile() const { return *pFile; }

    unsigned char unknown000[0x28];
    VMAbcFile* pFile;
    unsigned char unknown030[0x10];
    const Traits* OriginationTraits;
    unsigned char unknown048[0x40];
};

namespace TR
{
class State;
class StackReader;
}

// src: PDB 1.10.155 (class, the ErrorID enumerator, the nested class Error with ID, Message and its
// constructor, ThrowVerifyError, ThrowErrorInternal, GetValueTraits and the traits members); the members
// between are gaps
class VM
{
    friend class TR::State;

public:
    const ClassTraits::fl::Object& GetClassTraitsObject() const { return *TraitsObject.GetPtr(); }

    const ClassTraits::fl::Boolean& GetClassTraitsBoolean() const { return *TraitsBoolean.GetPtr(); }
    const ClassTraits::fl::Number& GetClassTraitsNumber() const { return *TraitsNumber.GetPtr(); }
    const ClassTraits::fl::int_& GetClassTraitsSInt() const { return *TraitsInt.GetPtr(); }
    const ClassTraits::fl::uint& GetClassTraitsUInt() const { return *TraitsUint.GetPtr(); }

    InstanceTraits::Traits& GetITraitsBoolean() const { return GetClassTraitsBoolean().GetInstanceTraits(); }
    InstanceTraits::Traits& GetITraitsNumber() const { return GetClassTraitsNumber().GetInstanceTraits(); }
    InstanceTraits::Traits& GetITraitsSInt() const { return GetClassTraitsSInt().GetInstanceTraits(); }
    InstanceTraits::Traits& GetITraitsUInt() const { return GetClassTraitsUInt().GetInstanceTraits(); }
    InstanceTraits::Traits& GetITraitsObject() const { return GetClassTraitsObject().GetInstanceTraits(); }

    const ClassTraits::Traits* Resolve2ClassTraits(VMFile& file, const Abc::Multiname& mn);

    unsigned char unknown000[0x30];
    MemoryHeap* const MHeap;
    unsigned char unknown038[0x1d0 - 0x38];
    SPtr<ClassTraits::ClassClass> TraitsClassClass;
    SPtr<ClassTraits::fl::Object> TraitsObject;
    SPtr<ClassTraits::fl::Namespace> TraitsNamespace;
    SPtr<ClassTraits::Function> TraitsFunction;
    SPtr<ClassTraits::fl::Boolean> TraitsBoolean;
    SPtr<ClassTraits::fl::Number> TraitsNumber;
    SPtr<ClassTraits::fl::int_> TraitsInt;
    SPtr<ClassTraits::fl::uint> TraitsUint;
    SPtr<ClassTraits::fl::String> TraitsString;
    unsigned char unknown218[0x58];
    SPtr<InstanceTraits::Traits> TraitsVoid;

private:
    InstanceTraits::Traits& GetFunctReturnType(const ThunkInfo& thunk, VMAppDomain& appDomain);
    InstanceTraits::Traits& GetFunctReturnType(const Value& value, VMAppDomain& appDomain);
};

// src: PDB 1.10.155 (class, members CF and the getters, CanBeNull, GetValueTraits, GetSlotCTraits,
// PushNewOpCode)
class Tracer
{
    friend class TR::State;

public:
    VMAbcFile& GetFile() const { return CF.GetFile(); }
    VM& GetVM() const { return GetFile().GetVM(); }

    // null-ability of a traced value of the given type: the numeric and boolean types hold no null
    Value::TraceNullType CanBeNull(const InstanceTraits::Traits& tr) const
    {
        return IsNotNullableType(&tr) ? Value::NotNull : Value::NullOrNot;
    }

private:
    InstanceTraits::Traits& GetNumberType() const { return GetVM().GetITraitsNumber(); }
    InstanceTraits::Traits& GetSIntType() const { return GetVM().GetITraitsSInt(); }
    InstanceTraits::Traits& GetUIntType() const { return GetVM().GetITraitsUInt(); }
    InstanceTraits::Traits& GetBooleanType() const { return GetVM().GetITraitsBoolean(); }

    bool IsNumberType(const Traits* tr) const { return tr == &GetNumberType(); }
    bool IsSIntType(const Traits* tr) const { return tr == &GetSIntType(); }
    bool IsUIntType(const Traits* tr) const { return tr == &GetUIntType(); }
    bool IsNumericType(const Traits* tr) const { return IsSIntType(tr) || IsUIntType(tr) || IsNumberType(tr); }
    bool IsNotNullableType(const InstanceTraits::Traits* tr) const { return IsNumericType(tr) || tr == &GetBooleanType(); }

    void PushNewOpCode(Abc::Code::OpCode opcode, unsigned __int64 arg);

    unsigned char unknown000[0x20];
    const CallFrame& CF;
    unsigned char unknown028[0x110];
};

namespace TR
{
// src: PDB 1.10.155 (members up to ScopeStack, GetTracer, GetFile, GetVM, CanBeNull, PopOpValue,
// PushOp, exec_call)
class State
{
    friend class StackReader;

public:
    void exec_call(unsigned long arg_count);

    const Value& GetOpValue(unsigned __int64 ind) const { return OpStack[ind]; }

    Value PopOpValue() { return OpStack.Pop(); }
    void PushOp(const Value& v) { OpStack.PushBack(v); }

private:
    Tracer& GetTracer() const { return *pTracer; }
    VMAbcFile& GetFile() const { return GetTracer().GetFile(); }
    VM& GetVM() const { return GetTracer().GetVM(); }

    Value::TraceNullType CanBeNull(const InstanceTraits::Traits& tr) const { return GetTracer().CanBeNull(tr); }
    Tracer* pTracer;
    unsigned __int64 BCP;
    unsigned __int64 OpcodeCP;
    unsigned char unknown018[0x20];
    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
    unsigned char unknown058[0x30];
};

// src: PDB 1.10.155 (class, members VMRef, StateRef and Num, HaveRead)
class StackReader
{
public:
    StackReader(VM& vm, State& s) : VMRef(vm), StateRef(s), Num(0) {}

protected:
    VM& GetVM() const { return VMRef; }
    State& GetState() const { return StateRef; }
    ArrayDH<Value, 2, ArrayDefaultPolicy>& GetOpStack() const { return StateRef.OpStack; }
    void HaveRead(int n) { Num += n; }

private:
    VM& VMRef;
    State& StateRef;
    int Num;
};

// src: PDB 1.10.155 (struct, members ArgNum, CallArgs and FixedArr, the constructor and destructor)
struct ReadArgs : public StackReader
{
    ReadArgs(VM& vm, State& s, unsigned long arg_count);

private:
    const unsigned ArgNum;
    ArrayDH<Value, 2, ArrayDefaultPolicy> CallArgs;
    Value FixedArr[8];
};

// src: PDB 1.10.155 (structs, members ArgObject and value, the constructors)
struct ReadArgsObject : public ReadArgs
{
    ReadArgsObject(VM& vm, State& s, unsigned long arg_count)
        : ReadArgs(vm, s, arg_count)
        , ArgObject(s.PopOpValue())
    {
        HaveRead(1);
    }

    Value ArgObject;
};

struct ReadArgsObjectValue : public ReadArgsObject
{
    ReadArgsObjectValue(VM& vm, State& s, unsigned long arg_count)
        : ReadArgsObject(vm, s, arg_count)
        , value(s.PopOpValue())
    {
        HaveRead(1);
    }

    const Value value;
};
}

//BEGIN 142080fd0
// src: PC_PDB_2019 0x142080fd0 (function name, parameter name)
// @f4-second-body 0x142080fd0
// A copy of another value over this one: what it held is let go, the copy's reference is taken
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
//END 142080fd0

//BEGIN 142062330
// src: PC_PDB_2019 0x142062330 (function name, parameter names)
// @f4-second-body 0x142062330
// The arguments of a call taken off the operand stack: up to eight go to the fixed slots, more to the array;
// the stack is then that much shorter and the count read is noted (written after the Scaleform GFx 4.3 source)
TR::ReadArgs::ReadArgs(VM& vm, State& s, unsigned long arg_count)
    : StackReader(vm, s)
    , ArgNum(arg_count)
    , CallArgs(GetVM().MHeap)
{
    if (arg_count)
    {
        const unsigned __int64 size = GetOpStack().GetSize();

        if (arg_count <= 8)
        {
            unsigned j = 0;

            for (unsigned __int64 i = size - arg_count; i < size; ++i, ++j)
                FixedArr[j] = GetState().GetOpValue(i);
        }
        else
        {
            for (unsigned __int64 i = size - arg_count; i < size; ++i)
                CallArgs.PushBack(GetState().GetOpValue(i));
        }

        GetOpStack().Resize(size - arg_count);
    }

    HaveRead(arg_count);
}
//END 142062330


//BEGIN 1420a6700
// src: PC_PDB_2019 0x1420a6700 (function name, parameter names)
// @f4-second-body 0x1420a6700
// The type a call of the function value gives back: from the function object, the method or vtable entry
// (through the file's method table) or the thunk; the plain object type when nothing is declared
// written after the Scaleform GFx 4.3 source
InstanceTraits::Traits& VM::GetFunctReturnType(const Value& value, VMAppDomain& appDomain)
{
    const Value::KindType kind = value.GetKind();

    switch (kind)
    {
    case Value::kFunction:
        {
            const Instances::Function& f = value.AsFunction();
            const ClassTraits::Traits* ctr = Resolve2ClassTraits(f.GetFile(), f.GetReturnType());

            if (ctr)
                return ctr->GetInstanceTraits();
        }
        break;
    case Value::kVTableInd:
    case Value::kVTableIndClosure:
        {
            const VTable& vt = value.GetTraits().GetVT();
            const long ind = value.GetVTableInd();
            const Value& real_func = vt.GetRaw(AbsoluteIndex(ind));

            if (real_func.GetKind() == Value::kMethodInd)
            {
                const Abc::MiInd method_ind(real_func.GetMethodInfoInd());
                const Traits& real_tr = real_func.GetTraits();
                VMAbcFile& file = *real_tr.GetFilePtr();
                const Abc::MethodInfo& mi = file.GetMethodInfo(method_ind);
                const Abc::Multiname& rt = mi.GetReturnType(file.GetConstPool());
                const ClassTraits::Traits* ctr = Resolve2ClassTraits(file, rt);

                if (ctr)
                    return ctr->GetInstanceTraits();
            }
            else
            {
                switch (kind)
                {
                case Value::kVTableInd:
                    return GetFunctReturnType(real_func.AsThunk(), appDomain);
                case Value::kVTableIndClosure:
                    return GetFunctReturnType(real_func.AsThunk(), appDomain);
                default:
                    break;
                }
            }
        }
        break;
    case Value::kMethodInd:
        {
            const Abc::MiInd method_ind(value.GetMethodInfoInd());
            const Traits& real_tr = value.GetTraits();
            VMAbcFile& file = *real_tr.GetFilePtr();
            const Abc::MethodInfo& mi = file.GetMethodInfo(method_ind);
            const Abc::Multiname& rt = mi.GetReturnType(file.GetConstPool());
            const ClassTraits::Traits* ctr = Resolve2ClassTraits(file, rt);

            if (ctr)
                return ctr->GetInstanceTraits();
        }
        break;
    case Value::kThunk:
        return GetFunctReturnType(value.AsThunk(), appDomain);
    case Value::kThunkFunction:
        return GetFunctReturnType(value.AsThunkFunction().GetThunk(), appDomain);
    case Value::kThunkClosure:
        return GetFunctReturnType(value.AsThunk(), appDomain);
    default:
        break;
    }

    return GetITraitsObject();
}
//END 1420a6700

//BEGIN 1420dd7e0
// The call opcode: the function value under the receiver gives the type of the result, which is pushed
// src: PC_PDB_2019 0x1420dd7e0 (function name, parameter name, the local args)
// written after the Scaleform GFx 4.3 source
void TR::State::exec_call(unsigned long arg_count)
{
    GetTracer().PushNewOpCode(Abc::Code::op_call, arg_count);

    TR::ReadArgsObjectValue args(GetVM(), *this, arg_count);

    InstanceTraits::Traits& rt = GetVM().GetFunctReturnType(args.value, GetFile().GetAppDomain());
    PushOp(Value(rt, CanBeNull(rt)));
}
//END 1420dd7e0
}
}
}
