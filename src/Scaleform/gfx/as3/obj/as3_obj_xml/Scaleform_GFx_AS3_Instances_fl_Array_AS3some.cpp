// Scaleform::GFx::AS3::Instances::fl::Array::AS3some (0x14217aca0)
// src: Scaleform GFx 4.3.28 Src/GFx/AS3/Obj/AS3_Obj_Array.cpp (Array::AS3some, Impl::SparseArray::At)
// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Value.h, AS3_Object.h, AS3_Traits.h, AS3_VM.h, Kernel/SF_Hash.h, Kernel/SF_ArrayBase.h
// src: PC_PDB_2019 0x14217aca0 (params result, callback, thisObject; locals _this, r, argv)

typedef unsigned __int64 size_t;
typedef __int64 ptrdiff_t;

namespace Scaleform {

typedef size_t         UPInt;
typedef ptrdiff_t      SPInt;
typedef unsigned short UInt16;
typedef long           SInt32;
typedef unsigned long  UInt32;
typedef double         Double;

enum { Stat_Default_Mem = 2 };

// src: Scaleform GFx 4.3.28 Src/Kernel/SF_Allocator.h (names only; this function uses no allocator code)
template<class T, int SID> struct AllocatorDH;
template<class T> struct AllocatorGH;

// src: Scaleform GFx 4.3.28 Src/Kernel/SF_ArrayBase.h, SF_Array.h
struct ArrayDefaultPolicy
{
    UPInt Capacity;
};

template<class T> struct ArrayDataDH
{
    T*                 Data;
    UPInt              Size;
    ArrayDefaultPolicy Policy;
    const void*        pHeap;   // const MemoryHeap*
};

template<class T> class ArrayDH
{
public:
    UPInt GetSize() const { return Data.Size; }
    const T& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
protected:
    ArrayDataDH<T> Data;
};

// src: Scaleform GFx 4.3.28 Src/Kernel/SF_Hash.h
template<class C> class FixedSizeHash;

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

    struct NodeHashF;
    struct NodeAltHashF;
};

template<class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    SPInt NextInChain;
    UPInt HashValue;
    C     Value;
};

template<class C, class U, class HashNodeT, class Container>
class Hash
{
public:
    const U* Get(const C& key) const
    {
        const HashNodeT* p = mHash.GetAlt(key);
        return p ? &p->Second : 0;
    }
    Container mHash;
};

template<class C, class U, class HashF = FixedSizeHash<C>, int SID = Stat_Default_Mem>
class HashDH
    : public Hash<C, U, HashNode<C, U, HashF>,
                  HashSetDH<HashNode<C, U, HashF>,
                            typename HashNode<C, U, HashF>::NodeHashF,
                            typename HashNode<C, U, HashF>::NodeAltHashF, SID,
                            HashsetCachedNodeEntry<HashNode<C, U, HashF>,
                                                   typename HashNode<C, U, HashF>::NodeHashF> > >
{
};

namespace GFx { namespace AS3 {

class Object;
class Class;
class Traits;
class WeakProxy;
class VM;
struct ASStringNode;

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Value.h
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
        kVTableIndClosure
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

    // The library's own unions (AS3_Value.h); only the members this function reads are kept.
    union Extra
    {
        Extra() : pWeakProxy(0) {}
        WeakProxy* pWeakProxy;
    };
    union V1U
    {
        bool          VBool;
        UInt32        VUInt;
        ASStringNode* VStr;
        Object*       VObj;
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

// Q14: the library declares `explicit Value(Object* v)` (AS3_Value.h) and defines it in AS3_Value.cpp; the game
// calls it out of line at 0x142065d50, which the kit does not bind by name, so it is reached by its address here
// (the result is constructed in place, as the constructor does).
Value Scaleform_GFx_AS3_Value_ctor_Object(Object* v);

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Traits.h
class Traits
{
public:
    VM& GetVM() const
    {
        return *pVM;
    }
private:
    // GASRefCountBase (vtable, _pRCC, pNext, pPrev, RefCount) and Slots (FirstOwnSlotNum, Parent, VArray, Set),
    // then FirstOwnSlotInd, FixedValueSlotNumber, MemSize, Flags, TraitsType
    char  BasesAndFields[0x80];
    VM*   pVM;
};

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_VM.h
class VM
{
public:
    virtual ~VM();

    bool IsException() const
    {
        return HandleException;
    }
private:
    void ExecuteInternalUnsafe(const Value& func, const Value& _this, Value& result, unsigned argc,
                               const Value* argv, bool result_on_stack = false);
public:
    void ExecuteUnsafe(const Value& func, const Value& _this, Value& result, unsigned argc, const Value* argv)
    {
        ExecuteInternalUnsafe(func, _this, result, argc, argv);
    }
private:
    // InDestructor, StringManagerRef, GC, UI, InInitializer, MHeap, XMLSupport_, OpStack, RegisterFile, ScopeStack
    char Fields[0xa0];
    bool HandleException;
};

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Object.h
class Object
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
    // RefCountBaseGC: _pRCC, pNext, pPrev, RefCount
    void*   pRCC;
    void*   pNext;
    void*   pPrev;
    UInt32  RefCount;
    Traits* pTraits;
    void*   DynAttrs;          // HashLH<DynAttrsKey, Value>: one table pointer
    void*   pUserDataHolder;
};

namespace Impl {

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/Obj/AS3_Obj_Array.h
class SparseArray
{
public:
    const Value& At(UPInt ind) const;
    UPInt GetSize() const { return Length; }
private:
    UPInt GetValueHLowInd() const { return ValueHLowInd; }
    UPInt GetValueHHighInd() const { return ValueHHighInd; }

    typedef HashDH<UPInt, Value> ValueHashDH;

    UPInt        Length;
    UPInt        ValueHLowInd;
    UPInt        ValueHHighInd;
    const Value  DefaultValue;
    ArrayDH<Value> ValueA;
    ValueHashDH  ValueH;
};

// Q14: the library defines SparseArray::At out of line in AS3_Obj_Array.cpp; the game inlines it into AS3some
// (no call in the listing), so it is an inline member here.
// src: Scaleform GFx 4.3.28 Src/GFx/AS3/Obj/AS3_Obj_Array.cpp (SparseArray::At)
inline const Value& SparseArray::At(UPInt ind) const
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

} // namespace Impl

namespace Instances { namespace fl {

class Object : public AS3::Object
{
};

class Array : public Instances::fl::Object
{
public:
    const Value& At(UPInt ind) const { return SA.At(ind); }
    UPInt GetSize() const { return SA.GetSize(); }

    void AS3some(bool& result, const Value& callback, const Value& thisObject = Value::GetNull());
private:
    Impl::SparseArray SA;
};

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/Obj/AS3_Obj_Array.cpp (Array::AS3some)
void Array::AS3some(bool& result, const Value& callback, const Value& thisObject)
{
    if (!callback.IsNullOrUndefined())
    {
        Value _this(thisObject.IsNullOrUndefined() ? callback : thisObject);

        for (UPInt i = 0; i < GetSize(); ++i)
        {
            const Value argv[3] = {At(i), Value(i), Scaleform_GFx_AS3_Value_ctor_Object(this)};

            if (!callback.IsCallable())
                break;

            Value r;
            GetVM().ExecuteUnsafe(callback, _this, r, 3, argv);
            if (IsException())
                break;

            if (!r.IsBool() || r.AsBool() == true)
            {
                result = true;
                return;
            }
        }
    }

    result = false;
}

}} // namespace Instances::fl
}} // namespace GFx::AS3
} // namespace Scaleform
