#include "f4_common.h"
#include <math.h>
#include <new>
#include <xmmintrin.h>

// Q14: forced inline: the members marked __forceinline stand for the library's own inline macro. The number on a marked line is
// the size of VM::ExecuteCode when that one marker is taken off (13460 bytes with it; 8124 without all 86).
namespace Scaleform {
// src: PDB 1.10.155 (class and its first slots)
class MemoryHeap {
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

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

class Memory {
public:
    static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }
};

template <int Tag> class NewOverrideBase {
public:
    static void operator delete(void* ptr) { Memory::Free(ptr); }
};

struct ArrayDefaultPolicy {
    unsigned __int64 Capacity;
};

// src: PDB 1.10.155 (class templates of the arrays, members Data, Size, Policy, pHeap, Pages)
template <class T, int StatId> struct AllocatorDH;
template <class T, class Storage, class Growth> struct ArrayDataBase {
    T* Data;
    unsigned __int64 Size;
    Growth Policy;
};

template <class T, class Storage, class Growth> struct ArrayDataDH : public ArrayDataBase<T, Storage, Growth> {
    const MemoryHeap* pHeap;
};

template <class Contents> class ArrayBase {
public:
    void PopBack(unsigned __int64 count);
    unsigned __int64 GetSize() const { return Data.Size; }
    Contents Data;
};

template <class T, int StatId, class Growth> class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, StatId>, Growth> > {
public:
    const T& operator[](unsigned __int64 index) const { return this->Data.Data[index]; }
};

template <class T, int StatId, class Growth> class ArrayLH {
public:
    T& operator[](unsigned __int64 index) { return Data[index]; }
    const T& operator[](unsigned __int64 index) const { return Data[index]; }
    T* Data;
    unsigned __int64 Size;
    Growth Policy;
};

template <class T, int StatId, class Growth> class ArrayLH_POD {
public:
    unsigned __int64 GetSize() const { return Size; }
    const T* GetDataPtr() const { return Data; }
    const T& operator[](unsigned __int64 index) const { return Data[index]; }
    T* Data;
    unsigned __int64 Size;
    Growth Policy;
};

template <class T, int ShiftBits, int PerPage, int StatId> class ArrayPagedCC {
public:
    unsigned __int64 GetSize() const { return Size; }
    T& operator[](unsigned __int64 i) { return Pages[i >> ShiftBits][i & (PerPage - 1)]; }
    T& Back() { return (*this)[Size - 1]; }
    void PopBack() {
        if (Size) {
            Back().~T();
            --Size;
        }
    }
    const void* pHeap;
    unsigned __int64 Size, NumPages, MaxPages;
    T** Pages;
};

namespace GFx {
class ASStringManager;

// src: PDB 1.10.155 (NumberUtil::NaN, at this address; the shared map names it otherwise)
double Scaleform_GFx_NumberUtil_NaN();

// src: PDB 1.10.155 (struct, members, AddRef, Release, ReleaseNode)
struct ASStringNode {
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) { ReleaseNode(); } }
    void ReleaseNode();
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned long RefCount, HashFlags;
    unsigned int Size;
};

// src: PDB 1.10.155 (class, members up to NullStringNode, GetNullStringNode)
class ASStringManager {
public:
    ASStringNode* GetNullStringNode() { return &NullStringNode; }
    void* unknown00[8];
    ASStringNode EmptyStringNode, NullStringNode;
    void* unknown90[2];
};

// src: PDB 1.10.155 (class, member pNode, the constructors, IsNull)
class ASString {
public:
    ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
    bool operator<(const ASString& str) const;
    ASStringNode* GetNode() const { return pNode; }
    ASStringManager* GetManager() const { return pNode->pManager; }
    bool IsNull() const { return pNode == GetManager()->GetNullStringNode(); }
    ASStringNode* pNode;
};

namespace AS3 {
template <class Held> class SPtr;
class CallFrame;
class Class;
class Object;
class ThunkInfo;
class Traits;
class VM;
class VSBase;
class Value;
struct TypeInfo;
namespace ClassTraits { class Traits; }
enum Boolean3 { undefined3 = 0, true3 = 1, false3 = 2 };

// src: PDB 1.10.155 (class, member Result, the constructors, the destructor, operator bool)
class CheckResult {
public:
    CheckResult(const CheckResult& other);
    CheckResult(bool result) : Result(result) {}
    ~CheckResult() {}
    operator bool() const { return Result; }
    bool operator!() const;
    bool Result;
};

// src: PDB 1.10.155 (class, base ASStringBuiltinManagerT, member pStringManager)
class StringManager {
public:
    ASStringNode* Builtins[65];
    ASStringManager* pStringManager;
    void* unknown210;
};

// src: PDB 1.10.155 (class template, members, AddRef, Release, ReleaseInternal); count: the low 22 bits, state: the bits 28 to 30
template <int Id> class RefCountBaseGC : public NewOverrideBase<Id> {
public:
    enum States { State_InUse = 0, State_InCycle = 1, State_Garbage = 2, State_Root = 3, State_Removed = 4, State_TempInUse = 5 };
    virtual void ForEachChild_GC(void*, void (*)(void*, const RefCountBaseGC<Id>**)) const = 0;
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC();
private:
    template <class Held> friend class SPtr;
    friend class Value;
    void AddRef() const {
        Increment();
        SetState(State_InUse);
        RefCount &= ~0x400000u;
    }
    void Release() const {
        if (IsRefCntZero()) { return; }
        Decrement();
        ReleaseInternal();
    }
    bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
    void Increment() const { ++RefCount; }
    void Decrement() const { --RefCount; }
    void SetState(States state) const { RefCount = (RefCount & ~(7u << 28)) | ((static_cast<unsigned long>(state) & 7u) << 28); }
    void ReleaseInternal() const;
    void* pRCC;
    const RefCountBaseGC<Id>* pNext;
    const RefCountBaseGC<Id>* pPrev;
    mutable unsigned long RefCount;
};

class GASRefCountBase : public RefCountBaseGC<328> {};   // src: PDB 1.10.155 (class, base)

// src: PDB 1.10.155 (class template, member pObject, the constructor, SetPtr, Set, Release)
template <class Held> class SPtr {
public:
    SPtr(Held* ptr) : pObject(ptr) { AddRef(); }
    ~SPtr() { Release(); }
    SPtr<Held>& operator=(const SPtr<Held>& other) { return Set(other); }
private:
    SPtr<Held>& Set(const SPtr<Held>& other) {
        if (&other != this) {
            other.AddRef();
            Release();
            pObject = other.pObject;
        }
        return *this;
    }
    void AddRef() const { if (pObject) { pObject->AddRef(); } }
    void Release() {
        if (pObject) {
            // the low bit marks a pointer that holds no reference
            if (reinterpret_cast<unsigned __int64>(pObject) & 1) {
                pObject = reinterpret_cast<Held*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
            } else {
                pObject->Release();
            }
        }
    }
    mutable Held* pObject;
};

namespace Instances {
namespace fl {
// src: PDB 1.10.155 (class, base, member Uri); the other members are gaps
class Namespace : public GASRefCountBase {
public:
    void* unknown28[2];
    ASString Uri;
    void* unknown40[5];
};

class GlobalObject;
class GlobalObjectScript;
}
}

// src: PDB 1.10.155 (class, base, members RefCount and pObject, Release)
class WeakProxy : public NewOverrideBase<328> {
public:
    void AddRef() const { ++RefCount; }
    void Release() const { if (--RefCount == 0) { delete this; } }
    mutable int RefCount;
    GASRefCountBase* pObject;
};

// src: PDB 1.10.155 (class, members Flags, Bonus and value, the unions and the kind enumerators, the methods)
class Value {
public:
    enum KindType {
        kUndefined = 0, kBoolean = 1, kInt = 2, kUInt = 3, kNumber = 4, kThunk = 5, kMethodInd = 6, kVTableInd = 7,
        kInstanceTraits = 8, kClassTraits = 9, kString = 10, kNamespace = 11, kObject = 12, kClass = 13, kFunction = 14,
        kThunkFunction = 15, kThunkClosure = 16, kVTableIndClosure = 17
    };
    Value() : Flags(kUndefined) {}
    Value(Object* v) : Flags(kObject), value(v) { AddRefObject(); }
    Value(VSBase& from);
    enum NotRefCountedType { NotRefCounted };
    Value(const Value& other, NotRefCountedType) : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {}
    __forceinline Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value) { other.AddRef(); }   // Q14: 14592 B without
    ~Value() { Release(); }
    void Assign(const Value& other) {
        if (&other != this) {
            Release();
            _mm_prefetch(reinterpret_cast<const char*>(&other), _MM_HINT_T1);
            memcpy(this, &other, sizeof(Value));
            AddRef();
        }
    }
    // src: PDB 1.10.155 (AssignUnsafe for a Namespace, at this address; the shared map gives that name to its twin)
    void AssignUnsafe(Instances::fl::Namespace* v);
    void AssignUnsafe(const ASString& v) {
        if (v.IsNull()) {
            value = VU(static_cast<Object*>(0));
            SetKind(kObject);
        } else {
            SetKind(kString);
            value = VU(v.GetNode());
            AddRefString();
        }
    }
    void Pick(Value& other);
    void SetUndefinedUnsafe() { SetKind(kUndefined); }
    void Clean() { Release(); Flags = 0; }
    void SetNull();
    void SetNullUnsafe() { SetKind(kObject); value = VU(static_cast<Object*>(0)); }
    void SetBool(bool v);
    void SetBoolUnsafe(bool v) { SetKind(kBoolean); value = VU(v); }
    void SetSInt32(long v);
    void SetSInt32Unsafe(long v) { SetKind(kInt); value = VU(v); }
    void SetUInt32(unsigned long v);
    void SetUInt32Unsafe(unsigned long v) { SetKind(kUInt); value = VU(v); }
    void SetNumber(double v);
    void SetNumberUnsafe(double v) { SetKind(kNumber); value = VU(v); }
    bool AsBool() const { return value.VS._1.VBool; }
    bool& AsBool() { return value.VS._1.VBool; }
    long AsInt() const { return value.VS._1.VInt; }
    long& AsInt() { return value.VS._1.VInt; }
    unsigned long AsUInt() const { return value.VS._1.VUInt; }
    unsigned long& AsUInt() { return value.VS._1.VUInt; }
    double AsNumber() const { return value.VNumber; }
    double& AsNumber() { return value.VNumber; }
    ASStringNode* AsStringNode() const { return value.VS._1.VStr; }
    const Instances::fl::Namespace& AsNamespace() const { return *value.VS._1.VNs; }
    const ThunkInfo& AsThunk() const { return *value.VS._1.VThunk; }
    Object* GetObjectA() const { return value.VS._1.VObj; }
    Object* GetClosure() const { return value.VS._2.VObj; }
    long GetVTableInd() const { return value.VS._1.VInt; }
    const Traits& GetTraits() const { return *value.VS._2.pTraits; }
    Class& AsClass() { return *value.VS._1.VClass; }
    operator ASString() const;
    operator bool&() { return AsBool(); }
    operator long&() { return AsInt(); }
    operator double&() { return AsNumber(); }
    static const Value& GetUndefined();
    // the kind lives in the low five flag bits, bit 9 marks a weak reference
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    bool IsUndefined() const { return GetKind() == kUndefined; }
    static bool IsInt(const KindType kind) { return kind == kInt || kind == kUInt; }
    bool IsInt() const { return IsInt(GetKind()); }
    static bool IsUInt(const KindType kind) { return kind == kInt || kind == kUInt; }
    bool IsUInt() const { return IsUInt(GetKind()); }
    static bool IsNumber(const KindType kind) { return kind == kNumber; }
    bool IsNumber() const { return IsNumber(GetKind()); }
    static bool IsNumeric(const KindType kind) { return kind >= kInt && kind <= kNumber; }
    bool IsNumeric() const { return IsNumeric(GetKind()); }
    bool IsClass() const { return GetKind() == kClass; }
    static bool IsString(const KindType kind) { return kind == kString; }
    static bool IsObject(const KindType kind) { return kind >= kObject && kind <= kThunkFunction; }
    bool IsObject() const { return IsObject(GetKind()); }
    bool IsNull() const { const KindType kind = GetKind(); return (IsObject(kind) || IsString(kind)) && value.VS._1.VObj == 0; }
    bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }
    static bool IsRefCounted(const KindType kind) { return kind > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
    bool IsNaN() const;
    CheckResult Convert2PrimitiveValueUnsafeHintNumber(Value& result) const;
    bool Convert2Boolean() const;
    void ToBooleanValue() { SetBool(Convert2Boolean()); }
    CheckResult Convert2NumberInline(double& result) const;
    CheckResult ToNumberValueInline();
    CheckResult Convert2Number(double& result) const;
    CheckResult ToNumberValue();
    CheckResult Convert2Int32(long& result) const;
    CheckResult ToInt32Value();
    CheckResult Convert2UInt32(unsigned long& result) const;
    CheckResult ToUInt32Value();
    CheckResult ToStringValue(StringManager& sm);
private:
    void AddRefString() const { value.VS._1.VStr->AddRef(); }
    void AddRefObject() const;
    void AddRefClosure() const;
    void AddRefInternal() const {
        switch (GetKind()) {
        case kString: AddRefString(); break;
        case kNamespace: case kObject: case kClass: case kFunction: case kThunkFunction: AddRefObject(); break;
        case kThunkClosure: case kVTableIndClosure: AddRefClosure(); break;
        }
    }
    void ReleaseInternal() {
        switch (GetKind()) {
        case kString: value.VS._1.VStr->Release(); break;
        case kNamespace: ReleaseObject(value.VS._1.VNs); break;
        case kObject: case kClass: case kFunction: case kThunkFunction: ReleaseObject(value.VS._1.VObj); break;
        case kThunkClosure: case kVTableIndClosure: ReleaseObject(value.VS._2.VObj); break;
        }
    }
    // a pointer with its low bit set holds no reference: only the bit is cleared
    template <class T> static void ReleaseObject(T*& held) {
        const unsigned __int64 bits = reinterpret_cast<unsigned __int64>(held);
        if (bits & 1) {
            held = reinterpret_cast<T*>(bits - 1);
        } else if (held) {
            held->Release();
        }
    }
    void AddRefWeakRef() const { Bonus.pWeakProxy->AddRef(); }
    void ReleaseWeakRef() {
        Bonus.pWeakProxy->Release();
        Bonus.pWeakProxy = 0;
        value.VS._1.VObj = 0;
        value.VS._2.VObj = 0;
        SetWeakRef(false);
        SetKind(kUndefined);
    }
    __forceinline void AddRef() const {   // Q14: 13380 B without
        if (IsRefCounted()) {
            if (IsWeakRef()) { AddRefWeakRef(); } else { AddRefInternal(); }
        }
    }
    __forceinline void Release() {   // Q14: 13696 B without
        if (IsRefCounted()) {
            if (IsWeakRef()) { ReleaseWeakRef(); } else { ReleaseInternal(); }
        }
    }
    void SetWeakRef(bool weak) { SetFlags((Flags & ~0x200) | (-static_cast<long>(weak) & 0x200)); }
    void SetFlags(unsigned long flags) { Flags = flags; }
    void SetKind(KindType kind) { SetFlags((Flags & ~0x1f) | kind); }
    union Extra {
        Extra() : pWeakProxy(0) {}
        WeakProxy* pWeakProxy;
    };
    union V1U {
        bool VBool;
        long VInt;
        unsigned long VUInt;
        ASStringNode* VStr;
        Object* VObj;
        Class* VClass;
        const ThunkInfo* VThunk;
        Instances::fl::Namespace* VNs;
    };
    union V2U {
        Object* VObj;
        const Traits* pTraits;
    };
    struct VStruct {
        V1U _1;
        V2U _2;
    };
    union VU {
        VU() {}
        VU(bool v) { VS._1.VBool = v; }
        VU(long v) { VS._1.VInt = v; }
        VU(unsigned long v) { VS._1.VUInt = v; }
        VU(double v) { VNumber = v; }
        VU(ASStringNode* v) { VS._1.VStr = v; }
        VU(Object* v) { VS._1.VObj = v; }
        double VNumber;
        VStruct VS;
    };
    unsigned long Flags;
    Extra Bonus;
    VU value;
};

// src: PDB 1.10.155 (class, base, members)
class Object : public GASRefCountBase {
public:
    const Traits* pTraits;
    void* DynAttrs;
    void* pUserDataHolder;
};

// src: PDB 1.10.155 (class, base, members, GetClassTraits)
class Class : public Object {
public:
    const ClassTraits::Traits& GetClassTraits() const { return *reinterpret_cast<const ClassTraits::Traits*>(pTraits); }
    Class* ParentClass;
    Object* pPrototype;
};

namespace Instances {
namespace fl {
class Object : public AS3::Object {};
class GlobalObject : public Object {};
class GlobalObjectScript : public GlobalObject { bool Initialized; };   // src: PDB 1.10.155 (the three classes, bases, member Initialized)
}
}
inline void Value::AddRefObject() const { if (value.VS._1.VObj) { value.VS._1.VObj->AddRef(); } }
inline void Value::AddRefClosure() const { if (value.VS._2.VObj) { value.VS._2.VObj->AddRef(); } }
// src: PC_PDB_2019 0x1420872e0
// @f4-second-body 0x1420872e0
CheckResult Value::Convert2Number(double& result) const { return Convert2NumberInline(result); }

// src: PC_PDB_2019 0x1420d8de0
// @f4-second-body 0x1420d8de0
CheckResult Value::ToNumberValue() {
    CheckResult status = true;
    double result;
    if (Convert2Number(result)) { SetNumber(result); } else { status = false; }
    return status;
}

// src: PC_PDB_2019 0x1420ae1d0
// @f4-second-body 0x1420ae1d0
const Value& Value::GetUndefined() { static Value v; return v; }

CheckResult AbstractEqual(bool& result, const Value& l, const Value& r);
CheckResult Add(StringManager& sm, Value& result, const Value& l, const Value& r);

// src: PC_PDB_2019 0x142078dc0
// both values as primitives with numbers preferred; two strings by their own order, all else as numbers
CheckResult AbstractLessThan(Boolean3& result, const Value& l, const Value& r) {
    Value _1, _2;
    if (!l.Convert2PrimitiveValueUnsafeHintNumber(_1)) { return false; }
    if (!r.Convert2PrimitiveValueUnsafeHintNumber(_2)) { return false; }
    const Value::KindType kind1 = _1.GetKind();
    const Value::KindType kind2 = _2.GetKind();
    if (kind1 == Value::kInt && kind2 == Value::kInt) {
        result = _1.AsInt() < _2.AsInt() ? true3 : false3;
        return true;
    }
    if (kind1 == Value::kUInt && kind2 == Value::kUInt) {
        result = _1.AsUInt() < _2.AsUInt() ? true3 : false3;
        return true;
    }
    if (kind1 == Value::kString && kind2 == Value::kString && _1.AsStringNode() != 0 && _2.AsStringNode() != 0) {
        const ASString str1 = _1;
        const ASString str2 = _2;
        result = str1 < str2 ? true3 : false3;
        return true;
    }
    if (!_1.ToNumberValueInline()) { return false; }
    if (!_2.ToNumberValueInline()) { return false; }
    if (_1.IsNaN() || _2.IsNaN()) {
        result = undefined3;
        return true;
    }
    result = _1.AsNumber() < _2.AsNumber() ? true3 : false3;
    return true;
}

// src: PC_PDB_2019 0x1420b6280
// @f4-second-body 0x1420b6280
inline CheckResult LessThan(bool& result, const Value& l, const Value& r) {
    Boolean3 val_res = undefined3;
    const bool status = AbstractLessThan(val_res, l, r);
    result = val_res == true3;
    return status;
}

// src: PC_PDB_2019 0x1420af820
// @f4-second-body 0x1420af820
inline CheckResult GreaterThan(bool& result, const Value& l, const Value& r) {
    Boolean3 val_res = undefined3;
    const bool status = AbstractLessThan(val_res, r, l);
    result = val_res == true3;
    return status;
}

// src: PC_PDB_2019 0x1420b62d0
// @f4-second-body 0x1420b62d0
inline CheckResult LessThanOrEqual(bool& result, const Value& l, const Value& r) {
    Boolean3 val_res = undefined3;
    const bool status = AbstractLessThan(val_res, r, l);
    result = val_res == false3;
    return status;
}

// src: PC_PDB_2019 0x1420af870
// @f4-second-body 0x1420af870
inline CheckResult GreaterThanOrEqual(bool& result, const Value& l, const Value& r) {
    Boolean3 val_res = undefined3;
    const bool status = AbstractLessThan(val_res, l, r);
    result = val_res == false3;
    return status;
}

// src: PC_PDB_2019 0x1420d6340
// @f4-second-body 0x1420d6340
bool StrictEqual(const Value& x, const Value& y) {
    if (x.GetKind() != y.GetKind()) {
        if (x.IsNumeric() && y.IsNumeric()) {
            if (x.IsUInt()) {
                switch (y.GetKind()) {
                case Value::kInt:
                    if (y.AsInt() < 0) { return false; }
                    return x.AsUInt() == static_cast<unsigned long>(y.AsInt());
                case Value::kNumber: return x.AsUInt() == y.AsNumber();
                }
            } else if (x.IsInt()) {
                switch (y.GetKind()) {
                case Value::kUInt:
                    if (x.AsInt() < 0) { return false; }
                    return static_cast<unsigned long>(x.AsInt()) == y.AsUInt();
                case Value::kNumber: return x.AsInt() == y.AsNumber();
                }
            } else if (x.IsNumber()) {
                switch (y.GetKind()) {
                case Value::kInt: return x.AsNumber() == y.AsInt();
                case Value::kUInt: return x.AsNumber() == y.AsUInt();
                }
            }
        } else {
            return false;
        }
    }
    switch (x.GetKind()) {
    case Value::kUndefined: return true;
    case Value::kBoolean: return x.AsBool() == y.AsBool();
    case Value::kInt: return x.AsInt() == y.AsInt();
    case Value::kUInt: return x.AsUInt() == y.AsUInt();
    case Value::kNumber: return x.AsNumber() == y.AsNumber();
    case Value::kString: return x.AsStringNode() == y.AsStringNode();
    case Value::kNamespace: return &x.AsNamespace() == &y.AsNamespace();
    case Value::kFunction: case Value::kObject: case Value::kClass: case Value::kThunkFunction:
        return x.GetObjectA() == y.GetObjectA();
    case Value::kThunkClosure:
        if (x.GetClosure() == y.GetClosure() && &x.AsThunk() == &y.AsThunk()) { return true; }
        break;
    case Value::kVTableIndClosure:
        if (x.GetClosure() == y.GetClosure() && x.GetVTableInd() == y.GetVTableInd()) { return true; }
        break;
    case Value::kVTableInd: return x.GetVTableInd() == y.GetVTableInd() && &x.GetTraits() == &y.GetTraits();
    case Value::kThunk: return &x.AsThunk() == &y.AsThunk();
    }
    return false;
}

Value GetAbsObject(unsigned __int64 index);

// src: PDB 1.10.155 (class, members pCurrent and pStack, the methods); it points at its topmost value
class VSBase {
public:
    Value& Top0() const { return *pCurrent; }
    Value& Top1() const { return *(pCurrent - 1); }
    __forceinline void PushBack(const Value& v) { ++pCurrent; ::new (pCurrent) Value(v); }   // Q14: 14512 B without
    void PushBackNRC(Value& v) { ++pCurrent; ::new (pCurrent) Value(v, Value::NotRefCounted); }
    __forceinline void PopBack() { pCurrent->~Value(); --pCurrent; }   // Q14: 13440 B without
    __forceinline void PopBack2() { PopBack(); PopBack(); }   // Q14: 13448 B without
    void PopBack(unsigned int num) { while (num--) { PopBack(); } }
    template <class T> T PopPrimitive() { return static_cast<T>(*(pCurrent--)); }
    void Release0() { --pCurrent; }
    void Acquire1() { ++pCurrent; *reinterpret_cast<unsigned __int64*>(pCurrent) = 0; }
    void SwapTop();
    Value* pCurrent;
    Value* pStack;
};

inline Value::Value(VSBase& from)
    : Flags(from.Top0().Flags), Bonus(from.Top0().Bonus), value(from.Top0().value) {
    from.Release0();
}

// src: PDB 1.10.155 (class, base, members)
class ValueStack : public VSBase {
    void* pCurrentPage;
    void* pReserved;
};

// src: PDB 1.10.155 (class, members, At)
class VRFBase {
public:
    Value& At(unsigned __int64 num) { return pRF[num]; }
    unsigned short ReservedNum;
    Value* pRF;
};

class ValueRegisterFile : public VRFBase {
    unsigned short MaxReservedPageSize, MaxAllocatedPageSize;
    void* pCurrentPage;
    void* pReserved;
};

// src: PDB 1.10.155 (function template and its static)
template <class T> T& ToType(Value& v, bool& ok);

// src: PDB 1.10.155 (the static "tmp" of ToType for long, unsigned long and double, at these addresses): what is
// handed out when the conversion failed; the shared map does not name them
extern long Scaleform_GFx_AS3_ToType_long_tmp;
extern unsigned long Scaleform_GFx_AS3_ToType_unsigned_long_tmp;
extern double Scaleform_GFx_AS3_ToType_double_tmp;

template <> __forceinline long& ToType<long>(Value& v, bool& ok) {   // Q14: 13984 B without
    ok = ok && v.ToInt32Value();
    return ok ? v.AsInt() : Scaleform_GFx_AS3_ToType_long_tmp;
}

template <> __forceinline unsigned long& ToType<unsigned long>(Value& v, bool& ok) {   // Q14: 13232 B without
    ok = ok && v.ToUInt32Value();
    return ok ? v.AsUInt() : Scaleform_GFx_AS3_ToType_unsigned_long_tmp;
}

template <> __forceinline double& ToType<double>(Value& v, bool& ok) {   // Q14: 13080 B without
    ok = ok && v.ToNumberValue();
    return ok ? v.AsNumber() : Scaleform_GFx_AS3_ToType_double_tmp;
}

template <> inline bool& ToType<bool>(Value& v, bool& ok) {
    static bool tmp;
    if (ok) {
        v.ToBooleanValue();
        return v.AsBool();
    }
    return tmp;
}

// src: PDB 1.10.155 (struct templates SH1 and TSH1, members, the constructors): one operand, taken off the stack
template <int Kept, class First> struct SH1 {
    SH1(VSBase& s) : Success(true), _1(ToType<First>(s.Top0(), Success)) { s.Release0(); }
    bool Success;
    First _1;
};

template <int Kept, class First> struct TSH1 {
    TSH1(VSBase& s) : _1(static_cast<First&>(s.Top0())) { s.Release0(); }
    First _1;
};

// src: PDB 1.10.155 (struct templates SH2 and TSH2, members, the constructors, IsOK): the two operands on top
// of the stack; the instances with 1 leave the first one there for the result
template <int Kept, class First = Value, class Second = Value> struct SH2;
template <class First, class Second> struct SH2<1, First, Second> {
    __forceinline SH2(VSBase& s)   // Q14: 13248 B without
        : Success(true), _2(ToType<Second>(s.Top0(), Success)), _1(ToType<First>(s.Top1(), Success)) {
        s.PopBack();
    }
    bool IsOK() const { return Success; }
    bool Success;
    Second _2;
    First& _1;
};

template <> struct SH2<1, Value, Value> {
    SH2(VSBase& s) : _2(s), _1(s.Top0()) {}
    Value _2;
    Value& _1;
};

// both operands stay on the stack until the handler is done with them
template <> struct SH2<2, Value, Value> {
    SH2(VSBase& s) : Success(true), _2(s.Top0()), _1(s.Top1()), stack(s) {}
    __forceinline ~SH2() { stack.PopBack(2); }   // Q14: 13708 B without
    bool Success;
    Value& _2;
    Value& _1;
    VSBase& stack;
};

template <int Kept, class First, class Second> struct TSH2;
template <class First, class Second> struct TSH2<1, First, Second> {
    TSH2(VSBase& s) : _2(static_cast<Second&>(s.Top0())), _1(static_cast<First&>(s.Top1())) { s.Release0(); }
    Second _2;
    First& _1;
};

template <class First, class Second> struct TSH2<2, First, Second> {
    TSH2(VSBase& s) : _2(s.PopPrimitive<Second>()), _1(s.PopPrimitive<First>()) {}
    Second _2;
    First _1;
};

namespace Abc {
// src: PDB 1.10.155 (function templates and their unsigned __int64 instances); the code is 64-bit words, one for each opcode or operand
template <class T> int Read8(const T*& cp);
template <class T> int ReadS24(const T*& cp);
template <class T> int ReadU30(const T*& cp);
template <class T> unsigned __int64 ReadUPInt(const T*& cp);
template <> inline int Read8<unsigned __int64>(const unsigned __int64*& cp) { return static_cast<int>(*cp++); }
template <> inline int ReadS24<unsigned __int64>(const unsigned __int64*& cp) { return static_cast<int>(*cp++); }
template <> inline int ReadU30<unsigned __int64>(const unsigned __int64*& cp) { return static_cast<int>(*cp++); }
template <> inline unsigned __int64 ReadUPInt<unsigned __int64>(const unsigned __int64*& cp) { return *cp++; }

// src: PDB 1.10.155 (classes MiInd, MbiInd, member Ind, Get)
class MiInd {
public:
    explicit MiInd(long ind) : Ind(ind) {}
    long Ind;
};

class MbiInd {
public:
    long Get() const { return Ind; }
    long Ind;
};

class Multiname {
    long Ind, NextIndex, NameIndex;
    int Kind;
};

// src: PDB 1.10.155 (class, base, member const_multiname, GetMultiname); the other members are gaps
class ConstPool : public NewOverrideBase<339> {
public:
    const Multiname& GetMultiname(unsigned __int64 ind) const { return const_multiname[ind]; }
    void* unknown00[17];
    ArrayLH<Multiname, 339, ArrayDefaultPolicy> const_multiname;
    void* unknownA0[3];
};

// src: PDB 1.10.155 (class, member Const_Pool, GetConstPool); the members behind it are a gap
class File {
public:
    const ConstPool& GetConstPool() const { return Const_Pool; }
    void* unknown00[5];
    ConstPool Const_Pool;
    void* unknownE0[18];
};

// src: PDB 1.10.155 (nested classes ExceptionInfo and Exception, members)
class MethodBodyInfo {
public:
    class ExceptionInfo {
        unsigned long from, to, target, exc_type_ind, var_name_ind;
    };
    class Exception : public NewOverrideBase<338> {
    public:
        ArrayLH_POD<ExceptionInfo, 338, ArrayDefaultPolicy> info;
    };
};

namespace Code {
// src: PDB 1.10.155 (enumeration and its enumerators)
enum OpCode {
    op_nop = 0x02, op_throw, op_getsuper, op_setsuper, op_dxns, op_dxnslate, op_kill, op_label, op_inclocal_ti, op_declocal_ti,
    op_ifnlt, op_ifnle, op_ifngt, op_ifnge, op_jump, op_iftrue, op_iffalse, op_ifeq, op_ifne, op_iflt, op_ifle, op_ifgt, op_ifge,
    op_ifstricteq, op_ifstrictne, op_lookupswitch, op_pushwith, op_popscope, op_nextname, op_hasnext, op_pushnull,
    op_pushundefined, op_not_tb, op_nextvalue, op_pushbyte, op_pushshort, op_pushtrue, op_pushfalse, op_pushnan, op_pop, op_dup,
    op_swap, op_pushstring, op_pushint, op_pushuint, op_pushdouble, op_pushscope, op_pushnamespace, op_hasnext2, op_iftrue_tb,
    op_iffalse_tb, op_increment_tu, op_decrement_tu, op_inclocal_tu, op_declocal_tu, op_lf64, op_si8, op_si16, op_si32, op_sf32,
    op_sf64, op_negate_ti, op_newfunction, op_call, op_construct, op_callmethod, op_callstatic, op_callsuper, op_callproperty,
    op_returnvoid, op_returnvalue, op_constructsuper, op_constructprop, op_callproplex = 0x4c, op_callsupervoid = 0x4e,
    op_callpropvoid, op_sxi1, op_sxi8, op_sxi16, op_applytype, op_negate_td, op_newobject, op_newarray, op_newactivation,
    op_newclass, op_getdescendants, op_newcatch, op_findpropstrict = 0x5d, op_findproperty, op_getlex = 0x60, op_setproperty,
    op_getlocal, op_setlocal, op_getglobalscope, op_getscopeobject, op_getproperty, op_getouterscope, op_initproperty, op_dup_nrc,
    op_deleteproperty, op_pop_nrc, op_getslot, op_setslot, op_getglobalslot, op_setglobalslot, op_convert_s, op_esc_xelem,
    op_esc_xattr, op_convert_i, op_convert_u, op_convert_d, op_convert_b, op_convert_o, op_checkfilter, op_add_ti, op_subtract_ti,
    op_multiply_ti, op_add_td, op_subtract_td, op_multiply_td, op_divide_td, op_coerce, op_coerce_a = 0x82, op_coerce_s = 0x85,
    op_astype, op_astypelate, op_ifnlt_ti = 0x8a, op_ifnle_ti, op_ifngt_ti, op_ifnge_ti, op_ifeq_ti, op_ifge_ti, op_negate,
    op_increment, op_inclocal, op_decrement, op_declocal, op_typeof, op_not, op_bitnot, op_increment_ti, op_decrement_ti,
    op_add_d = 0x9b, op_ifgt_ti, op_ifle_ti, op_iflt_ti, op_ifne_ti, op_add, op_subtract, op_multiply, op_divide, op_modulo,
    op_lshift, op_rshift, op_urshift, op_bitand, op_bitor, op_bitxor, op_equals, op_strictequals, op_lessthan, op_lessequals,
    op_greaterthan, op_greaterequals, op_instanceof, op_istype, op_istypelate, op_in, op_getabsobject, op_getabsslot,
    op_setabsslot, op_initabsslot, op_callsupermethod, op_callgetter, op_callsupergetter, op_ifgt_td, op_ifle_td, op_iflt_td,
    op_ifne_td, op_increment_i, op_decrement_i, op_inclocal_i, op_declocal_i, op_negate_i, op_add_i, op_subtract_i, op_multiply_i,
    op_ifnlt_td, op_ifnle_td, op_ifngt_td, op_ifnge_td, op_ifeq_td, op_ifge_td, op_callobject, op_getlocal0 = 0xd0, op_getlocal1,
    op_getlocal2, op_getlocal3, op_setlocal0, op_setlocal1, op_setlocal2, op_setlocal3, op_debug = 0xef, op_debugline,
    op_debugfile, op_0xF2
};
}
}

// src: PDB 1.10.155 (struct, members)
struct MethodInfo {
    unsigned __int64 MaxOpStackSize;
    ArrayLH_POD<unsigned __int64, 338, ArrayDefaultPolicy> OpCode;
    Abc::MethodBodyInfo::Exception Exception;
};

// src: PDB 1.10.155 (class, base FlashUI, the constructor, the destructor, EmitCode); the members are gaps
class FlashUI {
public:
    virtual ~FlashUI();
    int State;
    bool NeedToCheck;
};

class Tracer : private FlashUI {
public:
    Tracer(MemoryHeap* heap, const CallFrame& cf, MethodInfo& mi);
    virtual ~Tracer();
    void EmitCode();
    void* unknown10[37];
};

// src: PDB 1.10.155 (class, base, member VMRef, GetVM, GetInternedNamespace)
class VMFile : public GASRefCountBase {
public:
    VM& GetVM() const { return VMRef; }
    Instances::fl::Namespace& GetInternedNamespace(unsigned __int64 ind);
    VM& VMRef;
    void* unknown30[13];
};

// src: PDB 1.10.155 (class, base, members File and MethodInfoArray, GetConstPool, GetOpCode)
class VMAbcFile : public VMFile {
public:
    const Abc::ConstPool& GetConstPool() const { return File->GetConstPool(); }
    const ArrayLH_POD<unsigned __int64, 338, ArrayDefaultPolicy>& GetOpCode(const CallFrame& cf);
    Abc::File* File;
    void* unknownA0[6];
    ArrayLH<MethodInfo, 340, ArrayDefaultPolicy> MethodInfoArray;
};

// src: PDB 1.10.155 (class, members, the accessors)
class CallFrame : public NewOverrideBase<330> {
public:
    ~CallFrame();
    Abc::MbiInd GetMethodBodyInd() const { return MBIIndex; }
    const Abc::MethodBodyInfo::Exception& GetException() const { return GetFile().MethodInfoArray[MBIIndex.Get()].Exception; }
    const ArrayLH_POD<unsigned __int64, 338, ArrayDefaultPolicy>& GetCode() const { return GetFile().GetOpCode(*this); }
    const unsigned __int64* GetCP() const { if (CP == 0) { CP = GetCode().GetDataPtr(); } return CP; }
    const ArrayDH<Value, 2, ArrayDefaultPolicy>& GetSavedScope() const { return *pSavedScope; }
    unsigned __int64 GetScopeStackBaseInd() const { return ScopeStackBaseInd; }
    const Traits& GetOriginationTraits() const { return *OriginationTraits; }
    VMAbcFile& GetFile() const { return *pFile; }
    Value& GetRegister(unsigned __int64 ind) const { return pRegisterFile->At(ind); }
    const Value& GetThis() const { return GetRegister(0); }
    Instances::fl::GlobalObjectScript* GetGlobalObject() const {
        if (pSavedScope->GetSize() != 0) {
            return static_cast<Instances::fl::GlobalObjectScript*>((*pSavedScope)[0].GetObjectA());
        }
        const Value& v = GetThis();
        if (v.IsObject()) { return static_cast<Instances::fl::GlobalObjectScript*>(v.GetObjectA()); }
        return 0;
    }
    void ClearOpStack();
    void SetCP(const unsigned __int64* cp) { CP = cp; }
    bool DiscardResult, ACopy;
    unsigned __int64 ScopeStackBaseInd;
    mutable const unsigned __int64* CP;
    ValueRegisterFile* pRegisterFile;
    MemoryHeap* pHeap;
    VMAbcFile* pFile;
    Abc::MbiInd MBIIndex;
    const ArrayDH<Value, 2, ArrayDefaultPolicy>* pSavedScope;
    const Traits* OriginationTraits;
    ArrayDH<Value, 2, ArrayDefaultPolicy>* pScopeStack;
    Value* PrevInitialStackPos;
    Instances::fl::Namespace* DefXMLNamespace;
    Value* PrevFirstStackPos;
    Value Invoker;
};

extern const TypeInfo Scaleform_GFx_AS3_fl_TypeErrorTI;   // fl::TypeErrorTI

// src: PDB 1.10.155 (class, members, the methods); gaps between CallStack and DefXMLNamespace and behind it
class VM : public NewOverrideBase<329> {
public:
    // src: PDB 1.10.155 (enumerations ErrorID and State, class Error with its members and constructor)
    enum ErrorID { eConvertNullToObjectError = 1009, eIsTypeMustBeClassError = 1041 };
    enum State { sExecute = 0, sStepInto = 1, sReturn = 2 };
    class Error {
    public:
        Error(ErrorID id, VM& vm);
        ErrorID ID;
        ASString Message;
    };
    virtual ~VM();
    bool IsException() const { return HandleException; }
    void IgnoreException() { HandleException = false; }
    Instances::fl::GlobalObjectScript* GetGlobalObject() const;
    MemoryHeap* GetMemoryHeap() const { return MHeap; }
    StringManager& GetStringManager() const { return StringManagerRef; }
    bool IsOfType(const Value& v, const ClassTraits::Traits& tr) const;
    void SetDefXMLNamespace(const SPtr<Instances::fl::Namespace>& ns) { DefXMLNamespace = ns; }
    void ThrowTypeError(const Error& e) { ThrowErrorInternal(e, Scaleform_GFx_AS3_fl_TypeErrorTI); }
    Value& GetRegister(unsigned __int64 index) { return RegisterFile.At(index); }
    int exec_throw(const unsigned __int64* cp, CallFrame& cf);
    void exec_getsuper(VMFile& file, const Traits& ot, const Abc::Multiname& mn);
    void exec_setsuper(VMFile& file, const Traits& ot, const Abc::Multiname& mn), exec_dxnslate(), exec_pushwith();
    void exec_nextname(), exec_hasnext(), exec_nextvalue(), exec_pushscope();
    void exec_hasnext2(unsigned long object_reg, unsigned long index_reg);
    void exec_newfunction(const CallFrame& cf, unsigned long method_ind), exec_call(unsigned long arg_count);
    void exec_callobject(unsigned long arg_count), exec_construct(unsigned long arg_count);
    void exec_callmethod(unsigned long method_index, unsigned long arg_count);
    void exec_callsupermethod(const Traits& ot, unsigned long method_index, unsigned long arg_count);
    void exec_callgetter(unsigned long method_index, unsigned long arg_count);
    void exec_callsupergetter(const Traits& ot, unsigned long method_index, unsigned long arg_count);
    void exec_callstatic(VMAbcFile& file, Abc::MiInd ind, unsigned long arg_count);
    void exec_callsuper(VMFile& file, const Traits& ot, const Abc::Multiname& mn, unsigned long arg_count);
    void exec_callproperty(VMFile& file, const Abc::Multiname& mn, unsigned long arg_count), exec_returnvoid();
    void exec_returnvalue(), exec_constructsuper(const Traits& ot, unsigned long arg_count);
    void exec_constructprop(VMFile& file, const Abc::Multiname& mn, unsigned long arg_count);
    void exec_callproplex(VMFile& file, const Abc::Multiname& mn, unsigned long arg_count);
    void exec_callsupervoid(VMFile& file, const Traits& ot, const Abc::Multiname& mn, unsigned long arg_count);
    void exec_callpropvoid(VMFile& file, const Abc::Multiname& mn, unsigned long arg_count);
    void exec_applytype(unsigned long arg_count), exec_newobject(unsigned long arg_count), exec_newarray(unsigned long arr_size);
    void exec_newactivation(const CallFrame& cf), exec_newclass(VMAbcFile& file, unsigned long v);
    void exec_getdescendants(VMFile& file, const Abc::Multiname& mn);
    void exec_newcatch(VMAbcFile& file, const Abc::MethodBodyInfo::ExceptionInfo& e);
    void exec_findpropstrict(VMFile& file, const Abc::Multiname& mn, const ArrayDH<Value, 2, ArrayDefaultPolicy>& ss);
    void exec_findproperty(VMFile& file, const Abc::Multiname& mn, const ArrayDH<Value, 2, ArrayDefaultPolicy>& ss, Instances::fl::GlobalObject& go);
    void exec_getlex(VMFile& file, const Abc::Multiname& mn, const ArrayDH<Value, 2, ArrayDefaultPolicy>& ss);
    void exec_setproperty(VMFile& file, const Abc::Multiname& mn), exec_getscopeobject(unsigned long index);
    void exec_getproperty(VMFile& file, const Abc::Multiname& mn), exec_getouterscope(CallFrame& cf, unsigned long scope_index);
    void exec_initproperty(VMFile& file, const Abc::Multiname& mn), exec_deleteproperty(VMFile& file, const Abc::Multiname& mn);
    void exec_getslot(unsigned long slot_index), exec_setslot(unsigned long slot_index);
    void exec_getglobalslot(unsigned long slot_index), exec_setglobalslot(unsigned long slot_index), exec_esc_xelem();
    void exec_esc_xattr(), exec_checkfilter(), exec_coerce(VMFile& file, const Abc::Multiname& mn);
    void exec_astype(VMFile& file, const Abc::Multiname& mn), exec_astypelate(), exec_typeof(), exec_instanceof();
    void exec_istype(VMFile& file, const Abc::Multiname& mn), exec_in(), exec_getabsslot(unsigned __int64 slot_ind);
    void exec_setabsslot(unsigned __int64 slot_ind), exec_initabsslot(unsigned __int64 slot_ind);
    // The opcodes the loop has expanded. An operand class takes its values off the stack when it is made or goes; a branch gives the
    // distance to jump or 0. _ti: the operands are known to be int, _tu: uint, _td: Number, _tb: Boolean; _nrc: no reference count
    // Q14: the distance of a branch is held in the local offset, kept for the bytes (the PDB lists no such local): with a conditional
    // return in the typed branches 9636 bytes of VM::ExecuteCode differ
    static void exec_nop() {}
    __forceinline void exec_dxns(CallFrame& cf, unsigned long index) {   // Q14: 13368 B without
        SetDefXMLNamespace(&cf.GetFile().GetInternedNamespace(index));
    }
    __forceinline void exec_kill(unsigned long v) { GetRegister(v).Assign(Value::GetUndefined()); }   // Q14: 13396 B without
    __forceinline int exec_ifnlt(long v) {   // Q14: 13508 B without
        SH2<2, Value, Value> stack(OpStack);
        int offset = 0;
        Boolean3 result;
        if (AbstractLessThan(result, stack._1, stack._2)) {
            if (result != true3) { offset = v; }
        }
        return offset;
    }
    int exec_ifnlt_ti(long v) {
        TSH2<2, long, long> stack(OpStack);
        int offset = 0;
        if (stack._1 >= stack._2) { offset = v; }
        return offset;
    }
    int exec_ifnlt_td(long v) {
        TSH2<2, double, double> stack(OpStack);
        int offset = 0;
        if (stack._1 >= stack._2) { offset = v; }
        return offset;
    }
    __forceinline int exec_ifnle(long v) {   // Q14: 13508 B without
        SH2<2, Value, Value> stack(OpStack);
        int offset = 0;
        Boolean3 result;
        if (AbstractLessThan(result, stack._2, stack._1)) {
            if (result != false3) { offset = v; }
        }
        return offset;
    }
    int exec_ifnle_ti(long v) {
        TSH2<2, long, long> stack(OpStack);
        int offset = 0;
        if (stack._1 > stack._2) { offset = v; }
        return offset;
    }
    int exec_ifnle_td(long v) {
        TSH2<2, double, double> stack(OpStack);
        int offset = 0;
        if (stack._1 > stack._2) { offset = v; }
        return offset;
    }
    __forceinline int exec_ifngt(long v) {   // Q14: 13508 B without
        SH2<2, Value, Value> stack(OpStack);
        int offset = 0;
        Boolean3 result;
        if (AbstractLessThan(result, stack._2, stack._1)) {
            if (result != true3) { offset = v; }
        }
        return offset;
    }
    int exec_ifngt_ti(long v) {
        TSH2<2, long, long> stack(OpStack);
        int offset = 0;
        if (stack._1 <= stack._2) { offset = v; }
        return offset;
    }
    int exec_ifngt_td(long v) {
        TSH2<2, double, double> stack(OpStack);
        int offset = 0;
        if (stack._1 <= stack._2) { offset = v; }
        return offset;
    }
    __forceinline int exec_ifnge(long v) {   // Q14: 13508 B without
        SH2<2, Value, Value> stack(OpStack);
        int offset = 0;
        Boolean3 result;
        if (AbstractLessThan(result, stack._1, stack._2)) {
            if (result != false3) { offset = v; }
        }
        return offset;
    }
    int exec_ifnge_ti(long v) {
        TSH2<2, long, long> stack(OpStack);
        int offset = 0;
        if (stack._1 < stack._2) { offset = v; }
        return offset;
    }
    int exec_ifnge_td(long v) {
        TSH2<2, double, double> stack(OpStack);
        int offset = 0;
        if (stack._1 < stack._2) { offset = v; }
        return offset;
    }
    static int exec_jump(long off) { return off; }
    __forceinline int exec_iftrue(long v) {   // Q14: 13528 B without
        SH1<1, bool> stack(OpStack);
        int offset = 0;
        if (stack._1 == true) { offset = v; }
        return offset;
    }
    int exec_iftrue_tb(long v) {
        TSH1<1, bool> stack(OpStack);
        int offset = 0;
        if (stack._1 == true) { offset = v; }
        return offset;
    }
    __forceinline int exec_iffalse(long v) {   // Q14: 13528 B without
        SH1<1, bool> stack(OpStack);
        int offset = 0;
        if (stack._1 == false) { offset = v; }
        return offset;
    }
    int exec_iffalse_tb(long v) {
        TSH1<1, bool> stack(OpStack);
        int offset = 0;
        if (stack._1 == false) { offset = v; }
        return offset;
    }
    __forceinline int exec_ifeq(long v) {   // Q14: 13496 B without
        SH2<2, Value, Value> stack(OpStack);
        int offset = 0;
        bool result;
        if (AbstractEqual(result, stack._1, stack._2)) {
            if (result) { offset = v; }
        }
        return offset;
    }
    int exec_ifeq_ti(long v) {
        TSH2<2, long, long> stack(OpStack);
        int offset = 0;
        if (stack._1 == stack._2) { offset = v; }
        return offset;
    }
    int exec_ifeq_td(long v) {
        TSH2<2, double, double> stack(OpStack);
        int offset = 0;
        if (stack._1 == stack._2) { offset = v; }
        return offset;
    }
    __forceinline int exec_ifne(long v) {   // Q14: 13492 B without
        SH2<2, Value, Value> stack(OpStack);
        int offset = 0;
        bool result;
        if (AbstractEqual(result, stack._1, stack._2)) {
            if (!result) { offset = v; }
        }
        return offset;
    }
    int exec_ifne_ti(long v) {
        TSH2<2, long, long> stack(OpStack);
        int offset = 0;
        if (stack._1 != stack._2) { offset = v; }
        return offset;
    }
    int exec_ifne_td(long v) {
        TSH2<2, double, double> stack(OpStack);
        int offset = 0;
        if (stack._1 != stack._2) { offset = v; }
        return offset;
    }
    __forceinline int exec_iflt(long v) {   // Q14: 13524 B without
        SH2<2, Value, Value> stack(OpStack);
        int offset = 0;
        bool result;
        if (LessThan(result, stack._1, stack._2)) {
            if (result) { offset = v; }
        }
        return offset;
    }
    int exec_iflt_ti(long v) {
        TSH2<2, long, long> stack(OpStack);
        int offset = 0;
        if (stack._1 < stack._2) { offset = v; }
        return offset;
    }
    int exec_iflt_td(long v) {
        TSH2<2, double, double> stack(OpStack);
        int offset = 0;
        if (stack._1 < stack._2) { offset = v; }
        return offset;
    }
    __forceinline int exec_ifle(long v) {   // Q14: 13528 B without
        SH2<2, Value, Value> stack(OpStack);
        int offset = 0;
        bool result;
        if (LessThanOrEqual(result, stack._1, stack._2)) {
            if (result) { offset = v; }
        }
        return offset;
    }
    int exec_ifle_ti(long v) {
        TSH2<2, long, long> stack(OpStack);
        int offset = 0;
        if (stack._1 <= stack._2) { offset = v; }
        return offset;
    }
    int exec_ifle_td(long v) {
        TSH2<2, double, double> stack(OpStack);
        int offset = 0;
        if (stack._1 <= stack._2) { offset = v; }
        return offset;
    }
    __forceinline int exec_ifgt(long v) {   // Q14: 13528 B without
        SH2<2, Value, Value> stack(OpStack);
        int offset = 0;
        bool result;
        if (GreaterThan(result, stack._1, stack._2)) {
            if (result) { offset = v; }
        }
        return offset;
    }
    int exec_ifgt_ti(long v) {
        TSH2<2, long, long> stack(OpStack);
        int offset = 0;
        if (stack._1 > stack._2) { offset = v; }
        return offset;
    }
    int exec_ifgt_td(long v) {
        TSH2<2, double, double> stack(OpStack);
        int offset = 0;
        if (stack._1 > stack._2) { offset = v; }
        return offset;
    }
    __forceinline int exec_ifge(long v) {   // Q14: 13524 B without
        SH2<2, Value, Value> stack(OpStack);
        int offset = 0;
        bool result;
        if (GreaterThanOrEqual(result, stack._1, stack._2)) {
            if (result) { offset = v; }
        }
        return offset;
    }
    int exec_ifge_ti(long v) {
        TSH2<2, long, long> stack(OpStack);
        int offset = 0;
        if (stack._1 >= stack._2) { offset = v; }
        return offset;
    }
    int exec_ifge_td(long v) {
        TSH2<2, double, double> stack(OpStack);
        int offset = 0;
        if (stack._1 >= stack._2) { offset = v; }
        return offset;
    }
    __forceinline int exec_ifstricteq(long v) {   // Q14: 13452 B without
        int offset = 0;
        if (StrictEqual(OpStack.Top0(), OpStack.Top1())) { offset = v; }
        OpStack.PopBack2();
        return offset;
    }
    __forceinline int exec_ifstrictne(long v) {   // Q14: 13452 B without
        int offset = 0;
        if (!StrictEqual(OpStack.Top0(), OpStack.Top1())) { offset = v; }
        OpStack.PopBack2();
        return offset;
    }
    __forceinline int exec_lookupswitch() {   // Q14: 13088 B without
        const int index = OpStack.Top0().AsInt();
        OpStack.PopBack();
        return index;
    }
    void exec_popscope() { ScopeStack.PopBack(1); }
    void exec_pushnull() { OpStack.Acquire1(); OpStack.Top0().SetNullUnsafe(); }
    void exec_pushundefined() { OpStack.Acquire1(); OpStack.Top0().SetUndefinedUnsafe(); }
    void exec_pushbyte(unsigned char v) {
        OpStack.Acquire1();
        OpStack.Top0().SetSInt32Unsafe(static_cast<signed char>(v));
    }
    void exec_pushshort(long v) { OpStack.Acquire1(); OpStack.Top0().SetSInt32Unsafe(v); }
    void exec_pushtrue() { OpStack.Acquire1(); OpStack.Top0().SetBoolUnsafe(true); }
    void exec_pushfalse() { OpStack.Acquire1(); OpStack.Top0().SetBoolUnsafe(false); }
    __forceinline void exec_pushnan() { OpStack.Acquire1(); OpStack.Top0().SetNumberUnsafe(Scaleform_GFx_NumberUtil_NaN()); }   // Q14: 13412 B without
    __forceinline void exec_pop() { OpStack.PopBack(); }   // Q14: 13452 B without
    __forceinline void exec_dup() { OpStack.PushBack(OpStack.Top0()); }   // Q14: 13416 B without
    void exec_pop_nrc() { OpStack.Release0(); }
    __forceinline void exec_dup_nrc() { OpStack.PushBackNRC(OpStack.Top0()); }   // Q14: 13416 B without
    void exec_swap() { OpStack.SwapTop(); }
    __forceinline void exec_pushstring(VMFile& file, const unsigned __int64 ind) {   // Q14: 13380 B without
        OpStack.Acquire1();
        OpStack.Top0().AssignUnsafe(ASString(reinterpret_cast<ASStringNode*>(ind)));
    }
    void exec_pushint(long v) { OpStack.Acquire1(); OpStack.Top0().SetSInt32Unsafe(v); }
    void exec_pushuint(unsigned long v) { OpStack.Acquire1(); OpStack.Top0().SetUInt32Unsafe(v); }
    void exec_pushdouble(double v) { OpStack.Acquire1(); OpStack.Top0().SetNumberUnsafe(v); }
    void exec_pushnamespace(Instances::fl::Namespace& v) { OpStack.Acquire1(); OpStack.Top0().AssignUnsafe(&v); }
    __forceinline void exec_getlocal(unsigned long v) { OpStack.PushBack(GetRegister(v)); }   // Q14: 13448 B without
    __forceinline void exec_setlocal(unsigned long v) { GetRegister(v).Pick(OpStack.Top0()); OpStack.Release0(); }   // Q14: 13444 B without
    __forceinline void exec_getglobalscope() { OpStack.PushBack(Value(GetGlobalObject())); }   // Q14: 13228 B without
    void exec_convert_s() { OpStack.Top0().ToStringValue(GetStringManager()); }
    __forceinline void exec_convert_i() {   // Q14: 13420 B without
        Value& value = OpStack.Top0();
        long v;
        if (value.Convert2Int32(v)) { value.SetSInt32(v); }
    }
    __forceinline void exec_convert_u() {   // Q14: 13420 B without
        Value& value = OpStack.Top0();
        unsigned long v;
        if (value.Convert2UInt32(v)) { value.SetUInt32(v); }
    }
    __forceinline void exec_convert_d() {   // Q14: 13412 B without
        Value& value = OpStack.Top0();
        double v;
        if (value.Convert2Number(v)) { value.SetNumber(v); }
    }
    __forceinline void exec_convert_b() { OpStack.Top0().ToBooleanValue(); }   // Q14: 13444 B without
    __forceinline void exec_convert_o() {   // Q14: 13380 B without
        if (OpStack.Top0().IsNullOrUndefined()) { ThrowTypeError(Error(eConvertNullToObjectError, *this)); }
    }
    __forceinline void exec_coerce_s() {   // Q14: 13408 B without
        Value& value = OpStack.Top0();
        if (value.IsNullOrUndefined()) { value.SetNull(); } else { value.ToStringValue(GetStringManager()); }
    }
    __forceinline void exec_not() {   // Q14: 13432 B without
        Value& value = OpStack.Top0();
        value.ToBooleanValue();
        value.AsBool() = !value.AsBool();
    }
    void exec_not_tb() { Value& value = OpStack.Top0(); value.AsBool() = !value.AsBool(); }
    __forceinline void exec_bitnot() {   // Q14: 13416 B without
        Value& value = OpStack.Top0();
        long v;
        if (value.Convert2Int32(v)) { value.SetSInt32(~v); }
    }
    __forceinline void exec_modulo() {   // Q14: 13240 B without
        SH2<1, double, double> stack(OpStack);
        if (stack.IsOK()) { stack._1 = fmod(stack._1, stack._2); }
    }
    __forceinline void exec_lshift() {   // Q14: 13268 B without
        SH2<1, long, unsigned long> stack(OpStack);
        if (stack.IsOK()) { stack._1 <<= stack._2 & 0x1f; }
    }
    __forceinline void exec_rshift() {   // Q14: 13268 B without
        SH2<1, long, unsigned long> stack(OpStack);
        if (stack.IsOK()) { stack._1 >>= stack._2 & 0x1f; }
    }
    __forceinline void exec_urshift() {   // Q14: 13268 B without
        SH2<1, unsigned long, unsigned long> stack(OpStack);
        if (stack.IsOK()) { stack._1 >>= stack._2 & 0x1f; }
    }
    __forceinline void exec_bitand() { SH2<1, long, long> stack(OpStack); if (stack.IsOK()) { stack._1 &= stack._2; } }   // Q14: 13268 B without
    __forceinline void exec_bitor() { SH2<1, long, long> stack(OpStack); if (stack.IsOK()) { stack._1 |= stack._2; } }   // Q14: 13268 B without
    __forceinline void exec_bitxor() { SH2<1, long, long> stack(OpStack); if (stack.IsOK()) { stack._1 ^= stack._2; } }   // Q14: 13268 B without
    __forceinline void exec_equals() {   // Q14: 13352 B without
        SH2<1, Value, Value> stack(OpStack);
        bool result;
        if (AbstractEqual(result, stack._1, stack._2)) { stack._1.SetBool(result); }
    }
    __forceinline void exec_strictequals() {   // Q14: 13372 B without
        SH2<1, Value, Value> stack(OpStack);
        stack._1.SetBool(StrictEqual(stack._1, stack._2));
    }
    __forceinline void exec_lessthan() {   // Q14: 13340 B without
        SH2<1, Value, Value> stack(OpStack);
        bool result;
        if (LessThan(result, stack._1, stack._2)) { stack._1.SetBool(result); }
    }
    __forceinline void exec_lessequals() {   // Q14: 13340 B without
        SH2<1, Value, Value> stack(OpStack);
        bool result;
        if (LessThanOrEqual(result, stack._1, stack._2)) { stack._1.SetBool(result); }
    }
    __forceinline void exec_greaterthan() {   // Q14: 13340 B without
        SH2<1, Value, Value> stack(OpStack);
        bool result;
        if (GreaterThan(result, stack._1, stack._2)) { stack._1.SetBool(result); }
    }
    __forceinline void exec_greaterequals() {   // Q14: 13340 B without
        SH2<1, Value, Value> stack(OpStack);
        bool result;
        if (GreaterThanOrEqual(result, stack._1, stack._2)) { stack._1.SetBool(result); }
    }
    __forceinline void exec_istypelate() {   // Q14: 13288 B without
        SH2<1, Value, Value> stack(OpStack);
        if (stack._2.IsClass()) {
            stack._1.SetBool(IsOfType(stack._1, stack._2.AsClass().GetClassTraits()));
        } else {
            ThrowTypeError(Error(eIsTypeMustBeClassError, *this));
        }
    }
    __forceinline void exec_getabsobject(unsigned __int64 addr) { OpStack.PushBack(GetAbsObject(addr)); }   // Q14: 13360 B without
    __forceinline void exec_increment() { Value& value = OpStack.Top0(); if (value.ToNumberValue()) { value.AsNumber() += 1.0; } }   // Q14: 13396 B without
    __forceinline void exec_increment_i() { Value& value = OpStack.Top0(); if (value.ToInt32Value()) { ++value.AsInt(); } }   // Q14: 13432 B without
    void exec_increment_ti() { ++OpStack.Top0().AsInt(); }
    void exec_increment_tu() { ++OpStack.Top0().AsUInt(); }
    __forceinline void exec_decrement() { Value& value = OpStack.Top0(); if (value.ToNumberValue()) { value.AsNumber() -= 1.0; } }   // Q14: 13396 B without
    __forceinline void exec_decrement_i() { Value& value = OpStack.Top0(); if (value.ToInt32Value()) { --value.AsInt(); } }   // Q14: 13432 B without
    void exec_decrement_ti() { --OpStack.Top0().AsInt(); }
    void exec_decrement_tu() { --OpStack.Top0().AsUInt(); }
    __forceinline void exec_inclocal(unsigned long v) {   // Q14: 13416 B without
        Value& value = GetRegister(v);
        double num;
        if (value.Convert2NumberInline(num)) { value.SetNumber(num + 1.0); }
    }
    __forceinline void exec_inclocal_i(unsigned long v) {   // Q14: 13428 B without
        Value& value = GetRegister(v);
        if (value.ToInt32Value()) { ++value.AsInt(); }
    }
    void exec_inclocal_ti(unsigned long v) { ++GetRegister(v).AsInt(); }
    void exec_inclocal_tu(unsigned long v) { ++GetRegister(v).AsUInt(); }
    __forceinline void exec_declocal(unsigned long v) {   // Q14: 13416 B without
        Value& value = GetRegister(v);
        double num;
        if (value.Convert2NumberInline(num)) { value.SetNumber(num - 1.0); }
    }
    __forceinline void exec_declocal_i(unsigned long v) {   // Q14: 13428 B without
        Value& value = GetRegister(v);
        if (value.ToInt32Value()) { --value.AsInt(); }
    }
    void exec_declocal_ti(unsigned long v) { --GetRegister(v).AsInt(); }
    void exec_declocal_tu(unsigned long v) { --GetRegister(v).AsUInt(); }
    __forceinline void exec_negate() {   // Q14: 13396 B without
        Value& value = OpStack.Top0();
        if (value.ToNumberValue()) { value.AsNumber() = -value.AsNumber(); }
    }
    __forceinline void exec_negate_i() {   // Q14: 13424 B without
        Value& value = OpStack.Top0();
        if (value.ToInt32Value()) { value.AsInt() = -value.AsInt(); }
    }
    void exec_negate_ti() { Value& value = OpStack.Top0(); value.AsInt() = -value.AsInt(); }
    void exec_negate_td() { Value& value = OpStack.Top0(); value.AsNumber() = -value.AsNumber(); }
    __forceinline void exec_add() { SH2<1, Value, Value> stack(OpStack); Add(GetStringManager(), stack._1, stack._1, stack._2); }   // Q14: 13368 B without
    __forceinline void exec_add_d() { SH2<1, double, double> stack(OpStack); if (stack.IsOK()) { stack._1 += stack._2; } }   // Q14: 13244 B without
    __forceinline void exec_add_i() { SH2<1, long, long> stack(OpStack); if (stack.IsOK()) { stack._1 += stack._2; } }   // Q14: 13268 B without
    void exec_add_ti() { TSH2<1, long, long> stack(OpStack); stack._1 += stack._2; }
    void exec_add_td() { TSH2<1, double, double> stack(OpStack); stack._1 += stack._2; }
    __forceinline void exec_subtract() {   // Q14: 13260 B without
        double left;
        double right = 0.0;
        SH2<1, Value, Value> stack(OpStack);
        if (stack._1.Convert2NumberInline(left) && stack._2.Convert2NumberInline(right)) { stack._1.SetNumber(left - right); }
    }
    __forceinline void exec_subtract_i() { SH2<1, long, long> stack(OpStack); if (stack.IsOK()) { stack._1 -= stack._2; } }   // Q14: 13268 B without
    void exec_subtract_ti() { TSH2<1, long, long> stack(OpStack); stack._1 -= stack._2; }
    void exec_subtract_td() { TSH2<1, double, double> stack(OpStack); stack._1 -= stack._2; }
    __forceinline void exec_multiply() {   // Q14: 13260 B without
        double left;
        double right = 0.0;
        SH2<1, Value, Value> stack(OpStack);
        if (stack._1.Convert2NumberInline(left) && stack._2.Convert2NumberInline(right)) { stack._1.SetNumber(left * right); }
    }
    __forceinline void exec_multiply_i() { SH2<1, long, long> stack(OpStack); if (stack.IsOK()) { stack._1 *= stack._2; } }   // Q14: 13268 B without
    void exec_multiply_ti() { TSH2<1, long, long> stack(OpStack); stack._1 *= stack._2; }
    void exec_multiply_td() { TSH2<1, double, double> stack(OpStack); stack._1 *= stack._2; }
    __forceinline void exec_divide() { SH2<1, double, double> stack(OpStack); if (stack.IsOK()) { stack._1 /= stack._2; } }   // Q14: 13244 B without
    void exec_divide_td() { TSH2<1, double, double> stack(OpStack); stack._1 /= stack._2; }
    __forceinline void exec_getlocal0() { OpStack.PushBack(GetRegister(0)); }   // Q14: 13452 B without
    __forceinline void exec_getlocal1() { OpStack.PushBack(GetRegister(1)); }   // Q14: 13448 B without
    __forceinline void exec_getlocal2() { OpStack.PushBack(GetRegister(2)); }   // Q14: 13448 B without
    __forceinline void exec_getlocal3() { OpStack.PushBack(GetRegister(3)); }   // Q14: 13448 B without
    __forceinline void exec_setlocal0() { GetRegister(0).Pick(OpStack.Top0()); OpStack.Release0(); }   // Q14: 13448 B without
    __forceinline void exec_setlocal1() { GetRegister(1).Pick(OpStack.Top0()); OpStack.Release0(); }   // Q14: 13444 B without
    __forceinline void exec_setlocal2() { GetRegister(2).Pick(OpStack.Top0()); OpStack.Release0(); }   // Q14: 13444 B without
    __forceinline void exec_setlocal3() { GetRegister(3).Pick(OpStack.Top0()); OpStack.Release0(); }   // Q14: 13444 B without
private:
    int ExecuteCode(unsigned int max_stack_depth);
    int OnException(unsigned __int64 offset, CallFrame& cf);
    __forceinline bool ProcessException(const unsigned __int64*& cp, CallFrame& cf, State& state) {   // Q14: 13656 B without
        if (IsException()) {
            const unsigned __int64* const base = cf.GetCode().GetDataPtr();
            const unsigned __int64 byteOffset = cp - base;
            const int handlerOffset = OnException(byteOffset, cf);
            if (handlerOffset < 0) {
                state = sReturn;
                return true;
            }
            cp = base + handlerOffset;
        }
        return false;
    }
    void ThrowErrorInternal(const Error& e, const TypeInfo& type);
    bool Initialized, InDestructor, LoadingAbcFile;
    StringManager& StringManagerRef;
    void* GC;
    FlashUI& UI;
    int InInitializer;
    MemoryHeap* const MHeap;
    void* XMLSupport_;
    ValueStack OpStack;
    ValueRegisterFile RegisterFile;
    ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;
    bool HandleException;
    Value ExceptionObj;
    ArrayLH<Instances::fl::GlobalObject*, 2, ArrayDefaultPolicy> GlobalObjects;
    ArrayPagedCC<CallFrame, 6, 64, 329> CallStack;
    void* unknown110[46];
    SPtr<Instances::fl::Namespace> DefXMLNamespace;
    void* unknown288[9];
};

// src: PC_PDB_2019 0x1420a9d40: a method is translated when it runs for the first time
// @f4-second-body 0x1420a9d40
inline const ArrayLH_POD<unsigned __int64, 338, ArrayDefaultPolicy>& VMAbcFile::GetOpCode(const CallFrame& cf) {
    VM& vm = GetVM();
    MethodInfo& mi = MethodInfoArray[cf.GetMethodBodyInd().Get()];
    if (mi.OpCode.GetSize() == 0) {
        Tracer tracer(vm.GetMemoryHeap(), cf, mi);
        if (!vm.IsException()) { tracer.EmitCode(); }
    }
    return mi.OpCode;
}

// src: PC_PDB_2019 0x142093ff0
int VM::ExecuteCode(unsigned int max_stack_depth) {
    for (unsigned __int64 stack_size = CallStack.GetSize(); stack_size > 0; stack_size = CallStack.GetSize()) {
        CallFrame& cf = CallStack.Back();
        VMAbcFile& abcFile = cf.GetFile();
        const Abc::ConstPool& const_pool = abcFile.GetConstPool();
        // an exception that is already pending is put aside while the code of the frame is made
        const bool tmpException = HandleException;
        const Value tmpExceptionValue = ExceptionObj;
        IgnoreException();
        ExceptionObj.Clean();
        const unsigned __int64* pc = cf.GetCP();
        _mm_prefetch(reinterpret_cast<const char*>(pc), _MM_HINT_T1);
        State loopState = sExecute;
        if (IsException()) {
            loopState = sReturn;
        } else {
            if (tmpException) {
                HandleException = tmpException;
                ExceptionObj.Assign(tmpExceptionValue);
            }
            ProcessException(pc, cf, loopState);
        }
        while (loopState == sExecute) {
            const unsigned __int64* const opStart = pc;
            const Abc::Code::OpCode opcode = static_cast<Abc::Code::OpCode>(Abc::ReadU30(pc));
            int offset;
            unsigned long mn, methodInd, numArgs, objReg, idxReg;
            switch (opcode) {
            case Abc::Code::op_nop: exec_nop(); break;
            case Abc::Code::op_throw: offset = exec_throw(pc, cf);
                if (offset < 0) { loopState = sReturn; } else { pc = cf.GetCode().GetDataPtr() + offset; }
                break;
            case Abc::Code::op_getsuper:
                exec_getsuper(abcFile, cf.GetOriginationTraits(), const_pool.GetMultiname(Abc::ReadU30(pc)));
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_setsuper:
                exec_setsuper(abcFile, cf.GetOriginationTraits(), const_pool.GetMultiname(Abc::ReadU30(pc)));
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_dxns: exec_dxns(cf, Abc::ReadU30(pc));
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_dxnslate: exec_dxnslate();
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_kill: exec_kill(Abc::ReadU30(pc)); break;
            case Abc::Code::op_ifnlt: offset = exec_ifnlt(Abc::ReadS24(pc));
                if (!ProcessException(pc, cf, loopState)) { pc += offset; }
                break;
            case Abc::Code::op_ifnlt_ti: pc += exec_ifnlt_ti(Abc::ReadS24(pc)); break;
            case Abc::Code::op_ifnlt_td: pc += exec_ifnlt_td(Abc::ReadS24(pc)); break;
            case Abc::Code::op_ifnle: offset = exec_ifnle(Abc::ReadS24(pc));
                if (!ProcessException(pc, cf, loopState)) { pc += offset; }
                break;
            case Abc::Code::op_ifnle_ti: pc += exec_ifnle_ti(Abc::ReadS24(pc)); break;
            case Abc::Code::op_ifnle_td: pc += exec_ifnle_td(Abc::ReadS24(pc)); break;
            case Abc::Code::op_ifngt: offset = exec_ifngt(Abc::ReadS24(pc));
                if (!ProcessException(pc, cf, loopState)) { pc += offset; }
                break;
            case Abc::Code::op_ifngt_ti: pc += exec_ifngt_ti(Abc::ReadS24(pc)); break;
            case Abc::Code::op_ifngt_td: pc += exec_ifngt_td(Abc::ReadS24(pc)); break;
            case Abc::Code::op_ifnge: offset = exec_ifnge(Abc::ReadS24(pc));
                if (!ProcessException(pc, cf, loopState)) { pc += offset; }
                break;
            case Abc::Code::op_ifnge_ti: pc += exec_ifnge_ti(Abc::ReadS24(pc)); break;
            case Abc::Code::op_ifnge_td: pc += exec_ifnge_td(Abc::ReadS24(pc)); break;
            case Abc::Code::op_jump: pc += exec_jump(Abc::ReadS24(pc)); break;
            case Abc::Code::op_iftrue: pc += exec_iftrue(Abc::ReadS24(pc)); break;
            case Abc::Code::op_iftrue_tb: pc += exec_iftrue_tb(Abc::ReadS24(pc)); break;
            case Abc::Code::op_iffalse: pc += exec_iffalse(Abc::ReadS24(pc)); break;
            case Abc::Code::op_iffalse_tb: pc += exec_iffalse_tb(Abc::ReadS24(pc)); break;
            case Abc::Code::op_ifeq: offset = exec_ifeq(Abc::ReadS24(pc));
                if (!ProcessException(pc, cf, loopState)) { pc += offset; }
                break;
            case Abc::Code::op_ifeq_ti: pc += exec_ifeq_ti(Abc::ReadS24(pc)); break;
            case Abc::Code::op_ifeq_td: pc += exec_ifeq_td(Abc::ReadS24(pc)); break;
            case Abc::Code::op_ifne: offset = exec_ifne(Abc::ReadS24(pc));
                if (!ProcessException(pc, cf, loopState)) { pc += offset; }
                break;
            case Abc::Code::op_ifne_ti: pc += exec_ifne_ti(Abc::ReadS24(pc)); break;
            case Abc::Code::op_ifne_td: pc += exec_ifne_td(Abc::ReadS24(pc)); break;
            case Abc::Code::op_iflt: offset = exec_iflt(Abc::ReadS24(pc));
                if (!ProcessException(pc, cf, loopState)) { pc += offset; }
                break;
            case Abc::Code::op_iflt_ti: pc += exec_iflt_ti(Abc::ReadS24(pc)); break;
            case Abc::Code::op_iflt_td: pc += exec_iflt_td(Abc::ReadS24(pc)); break;
            case Abc::Code::op_ifle: offset = exec_ifle(Abc::ReadS24(pc));
                if (!ProcessException(pc, cf, loopState)) { pc += offset; }
                break;
            case Abc::Code::op_ifle_ti: pc += exec_ifle_ti(Abc::ReadS24(pc)); break;
            case Abc::Code::op_ifle_td: pc += exec_ifle_td(Abc::ReadS24(pc)); break;
            case Abc::Code::op_ifgt: offset = exec_ifgt(Abc::ReadS24(pc));
                if (!ProcessException(pc, cf, loopState)) { pc += offset; }
                break;
            case Abc::Code::op_ifgt_ti: pc += exec_ifgt_ti(Abc::ReadS24(pc)); break;
            case Abc::Code::op_ifgt_td: pc += exec_ifgt_td(Abc::ReadS24(pc)); break;
            case Abc::Code::op_ifge: offset = exec_ifge(Abc::ReadS24(pc));
                if (!ProcessException(pc, cf, loopState)) { pc += offset; }
                break;
            case Abc::Code::op_ifge_ti: pc += exec_ifge_ti(Abc::ReadS24(pc)); break;
            case Abc::Code::op_ifge_td: pc += exec_ifge_td(Abc::ReadS24(pc)); break;
            case Abc::Code::op_callobject: exec_callobject(Abc::ReadU30(pc));
                if (!ProcessException(pc, cf, loopState) && stack_size != CallStack.GetSize()) { loopState = sStepInto; }
                break;
            case Abc::Code::op_ifstricteq: pc += exec_ifstricteq(Abc::ReadS24(pc)); break;
            case Abc::Code::op_ifstrictne: pc += exec_ifstrictne(Abc::ReadS24(pc)); break;
            case Abc::Code::op_lookupswitch: {
                const long defaultDelta = static_cast<long>(pc[0]);
                const unsigned long numCases = static_cast<unsigned long>(pc[1]);
                const int caseIdx = exec_lookupswitch();
                if (caseIdx < 0 || static_cast<unsigned long>(caseIdx) > numCases) {
                    pc = opStart + defaultDelta;
                } else {
                    pc = opStart + static_cast<long>(pc[2 + caseIdx]);
                }
                break;
            }
            case Abc::Code::op_pushwith: exec_pushwith();
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_popscope: exec_popscope(); break;
            case Abc::Code::op_nextname: exec_nextname();
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_hasnext: exec_hasnext();
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_pushnull: exec_pushnull(); break;
            case Abc::Code::op_pushundefined: exec_pushundefined(); break;
            case Abc::Code::op_not_tb: exec_not_tb(); break;
            case Abc::Code::op_nextvalue: exec_nextvalue();
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_pushbyte: exec_pushbyte(Abc::Read8(pc)); break;
            case Abc::Code::op_pushshort: exec_pushshort(Abc::ReadU30(pc)); break;
            case Abc::Code::op_pushtrue: exec_pushtrue(); break;
            case Abc::Code::op_pushfalse: exec_pushfalse(); break;
            case Abc::Code::op_pushnan: exec_pushnan(); break;
            case Abc::Code::op_pop: exec_pop(); break;
            case Abc::Code::op_dup: exec_dup(); break;
            case Abc::Code::op_swap: exec_swap(); break;
            case Abc::Code::op_pushstring: exec_pushstring(abcFile, Abc::ReadUPInt(pc)); break;
            case Abc::Code::op_pushint: exec_pushint(Abc::ReadU30(pc)); break;
            case Abc::Code::op_pushuint: exec_pushuint(Abc::ReadU30(pc)); break;
            case Abc::Code::op_pushdouble: {
                union {
                    double value;
                    unsigned __int64 data;
                } u;
                u.data = Abc::ReadUPInt(pc);
                exec_pushdouble(u.value);
                break;
            }
            case Abc::Code::op_pushscope: exec_pushscope();
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_pushnamespace: exec_pushnamespace(abcFile.GetInternedNamespace(Abc::ReadS24(pc))); break;
            case Abc::Code::op_hasnext2: objReg = Abc::ReadU30(pc);
                idxReg = Abc::ReadU30(pc);
                exec_hasnext2(objReg, idxReg);
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_increment_ti: exec_increment_ti(); break;
            case Abc::Code::op_decrement_ti: exec_decrement_ti(); break;
            case Abc::Code::op_inclocal_ti: exec_inclocal_ti(Abc::ReadU30(pc)); break;
            case Abc::Code::op_declocal_ti: exec_declocal_ti(Abc::ReadU30(pc)); break;
            case Abc::Code::op_increment_tu: exec_increment_tu(); break;
            case Abc::Code::op_decrement_tu: exec_decrement_tu(); break;
            case Abc::Code::op_inclocal_tu: exec_inclocal_tu(Abc::ReadU30(pc)); break;
            case Abc::Code::op_declocal_tu: exec_declocal_tu(Abc::ReadU30(pc)); break;
            case Abc::Code::op_newfunction: exec_newfunction(cf, Abc::ReadU30(pc)); break;
            case Abc::Code::op_call: exec_call(Abc::ReadU30(pc));
                if (!ProcessException(pc, cf, loopState) && stack_size != CallStack.GetSize()) { loopState = sStepInto; }
                break;
            case Abc::Code::op_construct: exec_construct(Abc::ReadU30(pc));
                if (!ProcessException(pc, cf, loopState) && stack_size != CallStack.GetSize()) { loopState = sStepInto; }
                break;
            case Abc::Code::op_callmethod: methodInd = Abc::ReadU30(pc);
                numArgs = Abc::ReadU30(pc);
                exec_callmethod(methodInd, numArgs);
                if (!ProcessException(pc, cf, loopState) && stack_size != CallStack.GetSize()) { loopState = sStepInto; }
                break;
            case Abc::Code::op_callsupermethod: methodInd = Abc::ReadU30(pc);
                numArgs = Abc::ReadU30(pc);
                exec_callsupermethod(cf.GetOriginationTraits(), methodInd, numArgs);
                if (!ProcessException(pc, cf, loopState) && stack_size != CallStack.GetSize()) { loopState = sStepInto; }
                break;
            case Abc::Code::op_callgetter: methodInd = Abc::ReadU30(pc);
                numArgs = Abc::ReadU30(pc);
                exec_callgetter(methodInd, numArgs);
                if (!ProcessException(pc, cf, loopState) && stack_size != CallStack.GetSize()) { loopState = sStepInto; }
                break;
            case Abc::Code::op_callsupergetter: methodInd = Abc::ReadU30(pc);
                numArgs = Abc::ReadU30(pc);
                exec_callsupergetter(cf.GetOriginationTraits(), methodInd, numArgs);
                if (!ProcessException(pc, cf, loopState) && stack_size != CallStack.GetSize()) { loopState = sStepInto; }
                break;
            case Abc::Code::op_callstatic: {
                const long ind = Abc::ReadS24(pc);
                const unsigned long numArgs = Abc::ReadU30(pc);
                exec_callstatic(abcFile, Abc::MiInd(ind), numArgs);
                if (!ProcessException(pc, cf, loopState) && stack_size != CallStack.GetSize()) { loopState = sStepInto; }
                break;
            }
            case Abc::Code::op_callsuper: mn = Abc::ReadU30(pc);
                numArgs = Abc::ReadU30(pc);
                exec_callsuper(abcFile, cf.GetOriginationTraits(), const_pool.GetMultiname(mn), numArgs);
                if (!ProcessException(pc, cf, loopState) && stack_size != CallStack.GetSize()) { loopState = sStepInto; }
                break;
            case Abc::Code::op_callproperty: mn = Abc::ReadU30(pc);
                numArgs = Abc::ReadU30(pc);
                exec_callproperty(abcFile, const_pool.GetMultiname(mn), numArgs);
                if (!ProcessException(pc, cf, loopState) && stack_size != CallStack.GetSize()) { loopState = sStepInto; }
                break;
            case Abc::Code::op_constructsuper: exec_constructsuper(cf.GetOriginationTraits(), Abc::ReadU30(pc));
                if (!ProcessException(pc, cf, loopState) && stack_size != CallStack.GetSize()) { loopState = sStepInto; }
                break;
            case Abc::Code::op_constructprop: mn = Abc::ReadU30(pc);
                numArgs = Abc::ReadU30(pc);
                exec_constructprop(abcFile, const_pool.GetMultiname(mn), numArgs);
                if (!ProcessException(pc, cf, loopState) && stack_size != CallStack.GetSize()) { loopState = sStepInto; }
                break;
            case Abc::Code::op_callproplex: mn = Abc::ReadU30(pc);
                numArgs = Abc::ReadU30(pc);
                exec_callproplex(abcFile, const_pool.GetMultiname(mn), numArgs);
                if (!ProcessException(pc, cf, loopState) && stack_size != CallStack.GetSize()) { loopState = sStepInto; }
                break;
            case Abc::Code::op_callsupervoid: mn = Abc::ReadU30(pc);
                numArgs = Abc::ReadU30(pc);
                exec_callsupervoid(abcFile, cf.GetOriginationTraits(), const_pool.GetMultiname(mn), numArgs);
                if (!ProcessException(pc, cf, loopState) && stack_size != CallStack.GetSize()) { loopState = sStepInto; }
                break;
            case Abc::Code::op_callpropvoid: mn = Abc::ReadU30(pc);
                numArgs = Abc::ReadU30(pc);
                exec_callpropvoid(abcFile, const_pool.GetMultiname(mn), numArgs);
                if (!ProcessException(pc, cf, loopState) && stack_size != CallStack.GetSize()) { loopState = sStepInto; }
                break;
            case Abc::Code::op_applytype: exec_applytype(Abc::ReadU30(pc));
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_newobject: exec_newobject(Abc::ReadU30(pc)); break;
            case Abc::Code::op_newarray: exec_newarray(Abc::ReadU30(pc)); break;
            case Abc::Code::op_newactivation: exec_newactivation(cf); break;
            case Abc::Code::op_newclass: exec_newclass(abcFile, Abc::ReadU30(pc));
                if (!ProcessException(pc, cf, loopState) && stack_size != CallStack.GetSize()) { loopState = sStepInto; }
                break;
            case Abc::Code::op_getdescendants: exec_getdescendants(abcFile, const_pool.GetMultiname(Abc::ReadU30(pc)));
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_newcatch: exec_newcatch(abcFile, cf.GetException().info[Abc::ReadS24(pc)]); break;
            case Abc::Code::op_findpropstrict:
                exec_findpropstrict(abcFile, const_pool.GetMultiname(Abc::ReadU30(pc)), cf.GetSavedScope());
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_findproperty:
                exec_findproperty(abcFile, const_pool.GetMultiname(Abc::ReadU30(pc)), cf.GetSavedScope(), *cf.GetGlobalObject());
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_getlex: exec_getlex(abcFile, const_pool.GetMultiname(Abc::ReadU30(pc)), cf.GetSavedScope());
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_setproperty: exec_setproperty(abcFile, const_pool.GetMultiname(Abc::ReadU30(pc)));
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_getlocal: exec_getlocal(Abc::ReadU30(pc)); break;
            case Abc::Code::op_setlocal: exec_setlocal(Abc::ReadU30(pc)); break;
            case Abc::Code::op_getglobalscope: exec_getglobalscope(); break;
            case Abc::Code::op_getscopeobject:
                exec_getscopeobject(Abc::ReadU30(pc) + static_cast<unsigned long>(cf.GetScopeStackBaseInd()));
                break;
            case Abc::Code::op_getproperty: exec_getproperty(abcFile, const_pool.GetMultiname(Abc::ReadU30(pc)));
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_getouterscope: exec_getouterscope(cf, Abc::ReadU30(pc)); break;
            case Abc::Code::op_initproperty: exec_initproperty(abcFile, const_pool.GetMultiname(Abc::ReadU30(pc)));
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_pop_nrc: exec_pop_nrc(); break;
            case Abc::Code::op_deleteproperty: exec_deleteproperty(abcFile, const_pool.GetMultiname(Abc::ReadU30(pc)));
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_dup_nrc: exec_dup_nrc(); break;
            case Abc::Code::op_getslot: exec_getslot(Abc::ReadU30(pc));
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_setslot: exec_setslot(Abc::ReadU30(pc));
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_getglobalslot: exec_getglobalslot(Abc::ReadU30(pc));
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_setglobalslot: exec_setglobalslot(Abc::ReadU30(pc));
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_convert_s: exec_convert_s();
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_esc_xelem: exec_esc_xelem();
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_esc_xattr: exec_esc_xattr();
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_convert_i: exec_convert_i();
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_convert_u: exec_convert_u();
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_convert_d: exec_convert_d();
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_convert_b: exec_convert_b(); break;
            case Abc::Code::op_convert_o: exec_convert_o();
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_checkfilter: exec_checkfilter(); break;
            case Abc::Code::op_coerce: exec_coerce(abcFile, const_pool.GetMultiname(Abc::ReadU30(pc)));
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_coerce_s: exec_coerce_s();
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_astype: exec_astype(abcFile, const_pool.GetMultiname(Abc::ReadU30(pc)));
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_astypelate: exec_astypelate();
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_negate: exec_negate();
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_increment: exec_increment();
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_inclocal: exec_inclocal(Abc::ReadU30(pc));
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_decrement: exec_decrement();
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_declocal: exec_declocal(Abc::ReadU30(pc));
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_typeof: exec_typeof(); break;
            case Abc::Code::op_not: exec_not(); break;
            case Abc::Code::op_bitnot: exec_bitnot();
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_add_d: exec_add_d();
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_add: exec_add();
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_subtract: exec_subtract();
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_multiply: exec_multiply();
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_divide: exec_divide();
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_divide_td: exec_divide_td(); break;
            case Abc::Code::op_modulo: exec_modulo();
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_lshift: exec_lshift();
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_rshift: exec_rshift();
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_urshift: exec_urshift();
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_bitand: exec_bitand();
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_bitor: exec_bitor();
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_bitxor: exec_bitxor();
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_equals: exec_equals();
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_strictequals: exec_strictequals(); break;
            case Abc::Code::op_lessthan: exec_lessthan();
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_lessequals: exec_lessequals();
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_greaterthan: exec_greaterthan();
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_greaterequals: exec_greaterequals();
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_instanceof: exec_instanceof();
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_istype: exec_istype(abcFile, const_pool.GetMultiname(Abc::ReadU30(pc)));
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_istypelate: exec_istypelate();
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_in: exec_in();
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_getabsobject: exec_getabsobject(Abc::ReadUPInt(pc)); break;
            case Abc::Code::op_getabsslot: exec_getabsslot(Abc::ReadS24(pc));
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_setabsslot: exec_setabsslot(Abc::ReadS24(pc));
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_initabsslot: exec_initabsslot(Abc::ReadS24(pc));
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_increment_i: exec_increment_i();
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_decrement_i: exec_decrement_i();
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_inclocal_i: exec_inclocal_i(Abc::ReadU30(pc));
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_declocal_i: exec_declocal_i(Abc::ReadU30(pc));
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_negate_i: exec_negate_i();
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_negate_ti: exec_negate_ti(); break;
            case Abc::Code::op_negate_td: exec_negate_td(); break;
            case Abc::Code::op_add_i: exec_add_i();
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_add_ti: exec_add_ti(); break;
            case Abc::Code::op_add_td: exec_add_td(); break;
            case Abc::Code::op_subtract_i: exec_subtract_i();
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_subtract_ti: exec_subtract_ti(); break;
            case Abc::Code::op_subtract_td: exec_subtract_td(); break;
            case Abc::Code::op_multiply_i: exec_multiply_i();
                if (ProcessException(pc, cf, loopState)) { continue; }
                break;
            case Abc::Code::op_multiply_ti: exec_multiply_ti(); break;
            case Abc::Code::op_multiply_td: exec_multiply_td(); break;
            case Abc::Code::op_getlocal0: exec_getlocal0(); break;
            case Abc::Code::op_getlocal1: exec_getlocal1(); break;
            case Abc::Code::op_getlocal2: exec_getlocal2(); break;
            case Abc::Code::op_getlocal3: exec_getlocal3(); break;
            case Abc::Code::op_setlocal0: exec_setlocal0(); break;
            case Abc::Code::op_setlocal1: exec_setlocal1(); break;
            case Abc::Code::op_setlocal2: exec_setlocal2(); break;
            case Abc::Code::op_setlocal3: exec_setlocal3(); break;
            case Abc::Code::op_returnvoid: exec_returnvoid();
                loopState = sReturn;
                break;
            case Abc::Code::op_returnvalue: exec_returnvalue();
                ProcessException(pc, cf, loopState);
                loopState = sReturn;
                break;
            // opcodes without an effect in this build
            case Abc::Code::op_lf64: case Abc::Code::op_si8: case Abc::Code::op_si16: case Abc::Code::op_si32:
            case Abc::Code::op_sf32: case Abc::Code::op_sf64: case Abc::Code::op_sxi1: case Abc::Code::op_sxi8:
            case Abc::Code::op_sxi16: case Abc::Code::op_coerce_a: case Abc::Code::op_label: break;
            case Abc::Code::op_debugline: case Abc::Code::op_debugfile: case Abc::Code::op_0xF2: Abc::ReadU30(pc); break;
            case Abc::Code::op_debug: pc += 4;
                break;
            }
        }
        if (loopState == sStepInto) {
            CallStack[stack_size - 1].SetCP(pc);
            ++max_stack_depth;
        } else {
            CallStack.Back().ClearOpStack();
            CallStack.PopBack();
            if (--max_stack_depth == 0) { break; }
        }
    }
    return max_stack_depth;
}
}
}
}
