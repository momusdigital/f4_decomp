// src: Scaleform GFx 4.3.28 Src/GFx/AS3/Obj/AS3_Obj_Array.cpp (Array::AS3every), with the declarations it needs from
//      Kernel/SF_Array.h, Kernel/SF_ArrayBase.h, Kernel/SF_Hash.h, GFx/AS3/AS3_Value.h, AS3_RefCountCollector.h,
//      AS3_Object.h, AS3_Traits.h, AS3_VM.h and Obj/AS3_Obj_Array.h
// src: PC_PDB_2019 0x142173d00
namespace Scaleform {
typedef size_t     UPInt;
typedef __int64    SPInt;
typedef long       SInt32;
typedef unsigned long UInt32;
typedef double     Double;

// src: Scaleform GFx 4.3.28 Kernel/SF_Stats.h (Stat_Default_Mem)
enum { Stat_Default_Mem = 2 };

// src: Scaleform GFx 4.3.28 Kernel/SF_Allocator.h (the allocator names the hash type is instantiated with)
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH : AllocatorBaseDH<SID>, ConstructorMov<T> {};

// src: Scaleform GFx 4.3.28 Kernel/SF_ArrayBase.h, Kernel/SF_Array.h (the members this function uses)
struct ArrayDefaultPolicy
{
private:
    UPInt Capacity;
};

template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T   ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};

template<class T, class Allocator, class SizePolicy> struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
{
    const void* pHeap;
};

template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;
    UPInt GetSize() const
    {
        return Data.Size;
    }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
protected:
    ArrayData Data;
};

template<class T, int SID = Stat_Default_Mem, class SizePolicy = ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};

// src: Scaleform GFx 4.3.28 Kernel/SF_Hash.h (FixedSizeHash, HashSetBase, HashNode, HashsetCachedNodeEntry, Hash, HashDH)
template<class C>
class FixedSizeHash
{
};

template<class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    template<class K>
    const C* GetAlt(const K& key) const
    {
        SPInt index = findIndexAlt(key);
        if (index >= 0)
            return &E(index).Value;
        return 0;
    }
private:
    template<class K>
    SPInt findIndexAlt(const K& key) const;

    const Entry& E(UPInt index) const
    {
        return *(((Entry*) (pTable + 1)) + index);
    }

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };
    TableType* pTable;
};

template<class C, class HashF, class AltHashF, int SID, class Entry>
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};

template<class C, class U, class HashF>
struct HashNode
{
    C First;
    U Second;

    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};

template<class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    SPInt NextInChain;
    UPInt HashValue;
    C     Value;
};

template<class C, class U, class HashF, class Allocator, class HashNode, class Entry, class Container>
class Hash
{
public:
    inline const U* Get(const C& key) const
    {
        const HashNode* p = mHash.GetAlt(key);
        return p ? &p->Second : 0;
    }
    Container mHash;
};

template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C, U, HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashDH
    : public Hash<C, U, HashF, AllocatorDH<C, SID>, HashNode, Entry,
                  HashSetDH<HashNode, typename HashNode::NodeHashF, typename HashNode::NodeAltHashF, SID, Entry> >
{
};
}

namespace Scaleform { namespace GFx { namespace AS3 {
class Object;
class Traits;
class VM;
class WeakProxy;

// src: Scaleform GFx 4.3.28 GFx/AS3/AS3_Value.h (Value: the members this function uses)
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
        kThunkClosure
    };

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
    explicit Value(UPInt v)
    : Flags(kUInt)
    , value(static_cast<UInt32>(v))
    {
    }
    ~Value()
    {
        Release();
    }

    bool AsBool() const
    {
        return value;
    }

    static const Value& GetNull();

    enum { kindMask = 0x1F, weakRefMask = 0x200 };
    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
    KindType GetKind() const
    {
        return static_cast<KindType>(Flags & kindMask);
    }

    bool IsNull() const
    {
        const KindType k = GetKind();
        return (IsObject(k) || IsString(k)) && value.VS._1.VObj == 0;
    }
    static bool IsBool(const KindType k) { return k == kBoolean; }
    bool IsBool() const { return IsBool(GetKind()); }
    static bool IsString(const KindType k) { return k == kString; }
    static bool IsUndefined(const KindType k) { return k == kUndefined; }
    bool IsNullOrUndefined() const { return IsUndefined(GetKind()) || IsNull(); }
    static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
    bool IsCallable() const;
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }

private:
    void AddRefInternal() const;
    void ReleaseInternal();
    void AddRefWeakRef() const;
    void ReleaseWeakRef();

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

    union Extra
    {
        Extra() : pWeakProxy(0) {}
        WeakProxy* pWeakProxy;
    };
    union V1U
    {
        bool    VBool;
        UInt32  VUInt;
        Object* VObj;
    };
    union V2U
    {
        Object*       VObj;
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
        VU(UInt32 v) { VS._1.VUInt = v; }
        operator bool() const { return VS._1.VBool; }

        double  VNumber;
        VStruct VS;
    };

    UInt32 Flags;
    Extra  Bonus;
    VU     value;
};

// Value::Value(Object*) (defined in AS3_Value.cpp; the game calls it): constructs the returned Value from an object
Value Scaleform_GFx_AS3_Value_ctor_Object(Object* v);

typedef ArrayDH<Value> ValueArrayDH;

// src: Scaleform GFx 4.3.28 GFx/AS3/AS3_RefCountCollector.h (RefCountBaseGC fields)
class GASRefCountBase
{
private:
    void*        pRCC;
    const void*  pNext;
    const void*  pPrev;
    mutable UInt32 RefCount;
};

// src: Scaleform GFx 4.3.28 GFx/AS3/AS3_Traits.h (Traits: the VM pointer at +0x80)
class Traits
{
public:
    VM& GetVM() const
    {
        return *pVM;
    }
private:
    char  BaseAndSlots[0x80];
    VM*   pVM;
};

// src: Scaleform GFx 4.3.28 GFx/AS3/AS3_VM.h (VM: ExecuteUnsafe and the exception flag at +0xa8)
class VM
{
public:
    bool IsException() const
    {
        return HandleException;
    }
    void ExecuteUnsafe(const Value& func, const Value& _this, Value& result, unsigned argc, const Value* argv)
    {
        ExecuteInternalUnsafe(func, _this, result, argc, argv);
    }
private:
    void ExecuteInternalUnsafe(const Value& func, const Value& _this, Value& result, unsigned argc, const Value* argv, bool result_on_stack = false);

    char  Members[0xa8];
    bool  HandleException;
};

// src: Scaleform GFx 4.3.28 GFx/AS3/AS3_Object.h (Object: traits pointer, dynamic attributes, user data)
class Object : public GASRefCountBase
{
public:
    virtual ~Object();

    const Traits& GetTraits() const
    {
        return *pTraits;
    }
    VM& GetVM() const
    {
        return GetTraits().GetVM();
    }
protected:
    bool IsException() const
    {
        return GetVM().IsException();
    }
private:
    Traits* pTraits;
    void*   DynAttrs;
    void*   pUserDataHolder;
};

class Instance : public Object
{
};

namespace Impl {
// src: Scaleform GFx 4.3.28 GFx/AS3/Obj/AS3_Obj_Array.h (SparseArray), AS3_Obj_Array.cpp (SparseArray::At)
class SparseArray
{
public:
    // Q14: defined out of line in AS3_Obj_Array.cpp; the game inlines it here, so it is written as an inline member
    const Value& At(UPInt ind) const
    {
        if (ind < ValueA.GetSize())
            return ValueA[ind];
        else if (ind < GetValueHLowInd() || ind > GetValueHHighInd())
            return DefaultValue;
        else
        {
            const Value* vp;
            if ((vp = ValueH.Get(ind)) != 0)
                return *vp;
            else
                return DefaultValue;
        }
    }
    UPInt GetSize() const { return Length; }
private:
    UPInt GetValueHLowInd() const
    {
        return ValueHLowInd;
    }
    UPInt GetValueHHighInd() const
    {
        return ValueHHighInd;
    }

    typedef HashDH<UPInt, Value> ValueHashDH;

    UPInt        Length;
    UPInt        ValueHLowInd;
    UPInt        ValueHHighInd;
    const Value  DefaultValue;
    ValueArrayDH ValueA;
    ValueHashDH  ValueH;
};
}

namespace Instances { namespace fl {
class Object : public Instance
{
};

// src: Scaleform GFx 4.3.28 GFx/AS3/Obj/AS3_Obj_Array.h (Array)
class Array : public Instances::fl::Object
{
public:
    const Value& At(UPInt ind) const { return SA.At(ind); }
    UPInt GetSize() const { return SA.GetSize(); }

    void AS3every(bool& result, const Value& callback, const Value& thisObject = Value::GetNull());
private:
    Impl::SparseArray SA;
};

void Array::AS3every(bool& result, const Value& callback, const Value& thisObject)
{
    if (!callback.IsNullOrUndefined())
    {
        Value _this(thisObject.IsNullOrUndefined() ? callback : thisObject);
        for (UPInt i = 0; i < GetSize(); ++i)
        {
            // Q14: the library writes Value(this); that constructor is reached by its address here
            const Value argv[3] = {At(i), Value(i), Scaleform_GFx_AS3_Value_ctor_Object(this)};
            if (!callback.IsCallable())
                break;
            Value result;
            GetVM().ExecuteUnsafe(callback, _this, result, 3, argv);
            if (IsException())
                break;
            if (!result.IsBool() || result.AsBool() == false)
                break;
        }
    }
    result = false;
}
}}
}}}
