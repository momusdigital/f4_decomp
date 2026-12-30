#include <xmmintrin.h>
#include "Scaleform_GFx_Value.h"

inline void* operator new(size_t, void* ptr) { return ptr; }
inline void operator delete(void*, void*) {}


namespace Scaleform {

class MemoryHeap {
public:
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18();
    virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38();
    virtual void v40(); virtual void v48(); virtual void* Alloc(size_t bytes, const void* info); virtual void v58();
    virtual void Free(void*);
};

class Memory {
public:
    static MemoryHeap* pGlobalHeap;
};

template<class T>
class ConstructorMov {
public:
    static void DestructArray(T*, size_t);
};

template<class T, int Stat> struct AllocatorGH {};
struct ArrayDefaultPolicy { size_t Capacity; };

template<class T, class Alloc, class Policy>
class ArrayData {
public:
    T* Data;
    size_t Size;
    Policy Storage;

    ArrayData(int size);
    ~ArrayData() {
        ConstructorMov<T>::DestructArray(Data, Size);
        if (Data) {
            Memory::pGlobalHeap->Free(Data);
        }
    }
};

template<class T, class Alloc, class Policy>
ArrayData<T, Alloc, Policy>::ArrayData(int size) : Data(0), Size(0) {
    Storage.Capacity = 0;
    const size_t count = size;
    if (count) {
        Storage.Capacity = (count + (count >> 2) + 3) & ~size_t(3);
        Data = static_cast<T*>(Memory::pGlobalHeap->Alloc(Storage.Capacity * sizeof(T), 0));
        Size = count;
        for (size_t i = 0; i < count; ++i)
            new (Data + i) T;
    }
}

template<class T>
struct Array {
    ArrayData<T, AllocatorGH<T, 2>, ArrayDefaultPolicy> Storage;
    Array(int size) : Storage(size) {}
    T& operator[](size_t i) { return Storage.Data[i]; }
    T* GetDataPtr() { return Storage.Data; }
};

namespace GFx {

struct ASStringNode {
    const char* pData;         // +0x00
    void* pManager;            // +0x08
    char pad10[0x08];
    unsigned int RefCount;     // +0x18
    unsigned int HashFlags;    // +0x1c
    unsigned int Size;         // +0x20

    void ReleaseNode();
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

namespace AS3 {

class MovieRoot;
class VM;
class Object;
struct ThunkInfo;

template<int Stat>
class RefCountBaseGC {
    void* vtbl;
    char pad08[0x18];
    mutable unsigned int RefCount;
    void ReleaseInternal() const;
public:
    void AddRef() const { RefCount = (RefCount + 1) & 0x8fbfffff; }
    void Release() const {
        if (RefCount & 0x3fffff) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

class GASRefCountBase : public RefCountBaseGC<328> {};

class Value;
class Object : public GASRefCountBase {
public:
    void ExecuteV0(const Value& self, Value& result, unsigned int argc, const Value* argv, bool discard);
    void ExecuteV1(const Value& self, Value& result, unsigned int argc, const Value* argv, bool discard);
    void ExecuteV2(const Value& self, Value& result, unsigned int argc, const Value* argv, bool discard);
};

class Namespace : public GASRefCountBase {
};

class Class : public Object {
};

struct WeakProxy {
    unsigned int RefCount;
    void Release() {
        if (--RefCount == 0) {
            Memory::pGlobalHeap->Free(this);
        }
    }
};

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kString = 10,
        kNamespace = 11,
        kObject = 12,
        kClass = 13,
        kFunction = 14,
        kThunkFunction = 15,
        kThunkClosure = 16,
        kVTableIndClosure = 17
    };

    struct VU {
        union {
            ASStringNode* VStr;
            Namespace* VNs;
            Object* VObj;
            Class* VClass;
            const ThunkInfo* VThunk;
            int VInd;
        } _1;
        union {
            Object* VThis;
        } _2;

        VU() {}
        VU(Object* v) { _1.VObj = v; }
        VU(Object* pthis, int ind) { _1.VInd = ind; _2.VThis = pthis; }
        VU(Object* pthis, const ThunkInfo* pthunk) { _1.VThunk = pthunk; _2.VThis = pthis; }
    };

    unsigned long Flags;
    WeakProxy* VWeak;
    VU value;

private:
    void ReleaseInternal();

public:
    __declspec(noalias) void Assign(const Value& other); // Q14: same-TU callee does not escape this

    KindType GetKind() const { return static_cast<KindType>(Flags & 31); }
    bool IsWeakRef() const { return (static_cast<unsigned char>(Flags >> 9) & 1) != 0; }

    Value() : Flags(kUndefined), VWeak(0) {}

    Value(Object* apObj) : Flags(kObject), VWeak(0), value(apObj) {
        if (apObj) {
            apObj->AddRef();
        }
    }

    Value(Object* pthis, int ind) : VWeak(0), value(pthis, ind) {
        if (pthis) {
            pthis->AddRef();
        }
        Flags = kVTableIndClosure;
    }

    Value(Object* pthis, const ThunkInfo* pthunk) : Flags(kThunkClosure), VWeak(0), value(pthis, pthunk) {
        if (pthis) {
            pthis->AddRef();
        }
    }

    void Release() {
        if (GetKind() > 9) {
            if (IsWeakRef()) {
                VWeak->Release();
                Flags &= ~0x21fu;
                VWeak = 0;
                value._1.VObj = 0;
                value._2.VThis = 0;
            } else {
                ReleaseInternal();
            }
        }
    }

    void SetUndefined() {
        Release();
        Flags &= ~0x1fu;
    }

    ~Value() {
        Release();
    }
};

inline void Value::ReleaseInternal() {
    switch (GetKind()) {
    case kString:
        value._1.VStr->Release();
        break;
    case kNamespace:
        {
            Namespace* p = value._1.VNs;
            if (reinterpret_cast<uintptr_t>(p) & 1) {
                value._1.VNs = reinterpret_cast<Namespace*>(reinterpret_cast<uintptr_t>(p) - 1);
            } else if (p) {
                p->Release();
            }
        }
        break;
    case kObject:
        {
            Object* p = value._1.VObj;
            if (reinterpret_cast<uintptr_t>(p) & 1) {
                value._1.VObj = reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(p) - 1);
            } else if (p) {
                p->Release();
            }
        }
        break;
    case kClass:
        {
            Class* p = value._1.VClass;
            if (reinterpret_cast<uintptr_t>(p) & 1) {
                value._1.VClass = reinterpret_cast<Class*>(reinterpret_cast<uintptr_t>(p) - 1);
            } else if (p) {
                p->Release();
            }
        }
        break;
    case kFunction:
    case kThunkFunction:
        {
            Object* p = value._1.VObj;
            if (reinterpret_cast<uintptr_t>(p) & 1) {
                value._1.VObj = reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(p) - 1);
            } else if (p) {
                p->Release();
            }
        }
        break;
    case kThunkClosure:
    case kVTableIndClosure:
        {
            Object* p = value._2.VThis;
            if (reinterpret_cast<uintptr_t>(p) & 1) {
                value._2.VThis = reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(p) - 1);
            } else if (p) {
                p->Release();
            }
        }
        break;
    default:
        break;
    }
}

class VM {
    char pad00[0xA8];
    void ExecuteInternalUnsafe(const Value&, const Value&, Value&, unsigned int, const Value*, bool);
public:
    bool HandleException;          // +0xA8
    Value ExceptionValue;          // +0xB0

    void OutputError(const Value& e);

    void OutputAndIgnoreException() {
        HandleException = false;
        OutputError(ExceptionValue);
        ExceptionValue.SetUndefined();
    }

    void Execute(const Value& fn, const Value& self, Value& result, unsigned int count, const Value* args) {
        ExecuteInternalUnsafe(fn, self, result, count, args, false);
    }
};

class MovieRoot {
public:
    char pad00[0x48];
    VM* pVM;                         // +0x48

    void GFxValue2ASValue(const GFx::Value&, Value*);
    void ASValue2GFxValue(const Value&, GFx::Value*) const;
};

// @f4-second-body
void VM::ExecuteInternalUnsafe(const Value& fn, const Value& self, Value& result, unsigned int count, const Value* args, bool discard) {
    _mm_prefetch(reinterpret_cast<const char*>(&fn), _MM_HINT_T1);
    _mm_prefetch(reinterpret_cast<const char*>(&self), _MM_HINT_T1);
    Object* obj = fn.value._1.VObj;
    Object* th = fn.value._2.VThis;
    switch (fn.GetKind()) {
    case Value::kObject:
        obj->ExecuteV0(self, result, count, args, discard);
        break;
    case Value::kClass:
        obj->ExecuteV1(self, result, count, args, discard);
        break;
    case Value::kFunction:
        obj->ExecuteV2(self, result, count, args, discard);
        break;
    case Value::kThunkFunction:
        obj->ExecuteV0(self, result, count, args, discard);
        obj->ExecuteV1(self, result, count, args, discard);
        break;
    case Value::kThunkClosure:
        th->ExecuteV0(self, result, count, args, discard);
        th->ExecuteV2(self, result, count, args, discard);
        break;
    case Value::kVTableIndClosure:
        th->ExecuteV1(self, result, count, args, discard);
        th->ExecuteV2(self, result, count, args, discard);
        break;
    case Value::kString:
        obj->ExecuteV0(self, result, count + 1, args, discard);
        obj->ExecuteV2(self, result, count + 2, args, discard);
        break;
    case Value::kNamespace:
        obj->ExecuteV1(self, result, count + 1, args, discard);
        obj->ExecuteV2(self, result, count + 2, args, discard);
        break;
    default:
        HandleException = true;
        OutputError(ExceptionValue);
        break;
    }
}

} // namespace AS3

class MovieImpl {
public:
    char pad00[0x18];
    AS3::MovieRoot* pASMovieRoot;
};

class Value::ObjectInterface {
    void* pContext;
    MovieImpl* pMovieRoot;
public:
    bool InvokeClosure(void* pdata, size_t dataAux, Value* presult, const Value* pargs, size_t nargs);
};

// src: PC_PDB_2019 0x1420b2690
bool Value::ObjectInterface::InvokeClosure(void* pdata, size_t dataAux, Value* presult, const Value* pargs, size_t nargs)
{
    AS3::MovieRoot* proot = pMovieRoot->pASMovieRoot;
    AS3::VM* vm = proot->pVM;

    AS3::Object* pthis = reinterpret_cast<AS3::Object*>(reinterpret_cast<uintptr_t>(pdata) & ~uintptr_t(2));
    AS3::Value asfn;
    AS3::Value asresult;

    if ((static_cast<unsigned char>(reinterpret_cast<uintptr_t>(pdata) >> 1) & 1) != 0) {
        asfn.Assign(AS3::Value(pthis, static_cast<int>(dataAux)));
    } else {
        asfn.Assign(AS3::Value(pthis, reinterpret_cast<const AS3::ThunkInfo*>(dataAux)));
    }

    if (nargs) {
        Array<AS3::Value> args(static_cast<int>(nargs));
        for (size_t i = 0; i < nargs; ++i) {
            proot->GFxValue2ASValue(pargs[i], &args[i]);
        }
        vm->Execute(asfn, AS3::Value(pthis), asresult, static_cast<unsigned int>(nargs), &args[0]);
    } else {
        vm->Execute(asfn, AS3::Value(pthis), asresult, 0, 0);
    }

    if (vm->HandleException) {
        vm->HandleException = false;
        vm->OutputError(vm->ExceptionValue);
        vm->ExceptionValue.SetUndefined();
        return false;
    }

    if (presult) {
        proot->ASValue2GFxValue(asresult, presult);
    }
    return true;
}

} // namespace GFx
} // namespace Scaleform
