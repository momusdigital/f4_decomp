// Functions of Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x1422ae280  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:555
namespace ns_Scaleform_GFx_AS3_VectorBase_Filter_long {
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void *);
extern void Scaleform_GFx_AS3_Value_ReleaseWeakRef(void *);
extern void Scaleform_GFx_AS3_Value_ReleaseInternal(void *);
extern void Scaleform_GFx_AS3_Value_ctor_Object(void *, void *);
extern void Scaleform_GFx_AS3_VM_ExecuteInternalUnsafe(void *, const void *, const void *, void *, unsigned,
                          void *, bool);
extern void Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_PushBack(void *, long);
extern void Scaleform_GFx_ASStringNode_ReleaseNode(void *);
extern char Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_vftable[], Scaleform_GFx_AS3_VectorBase_long_vftable[];
namespace Scaleform {
namespace GFx {
namespace AS3 {
struct ASStringNode {
  char state[24];
  unsigned refs;
};
class VM {
public:
  enum ErrorID { NotCallable = 1034 };
  class Error {
    unsigned id;
    ASStringNode *message;

  public:
    Error(ErrorID, VM &);
    ~Error() {
      ASStringNode *node = message;
      if (!--node->refs)
        Scaleform_GFx_ASStringNode_ReleaseNode(node);
    }
  };
  char state[0x30];
  void *heap;
  char runtime[0x70];
  bool exception;
  void ThrowUninitializedError(const Error &);
};
class Traits {
public:
  void *Alloc() const;
  char state[0x80];
  VM *vm;
};
namespace InstanceTraits {
class Traits : public AS3::Traits {};
} // namespace InstanceTraits
namespace Instances {
namespace fl_vec {
class Vector_int;
}
} // namespace Instances
template <class T> class SPtr {
public:
  T *ptr;
  void pick(T *p) {
    T *old = ptr;
    if (p != old) {
      if (old) {
        if (reinterpret_cast<size_t>(old) & 1)
          ptr = reinterpret_cast<T *>(reinterpret_cast<char *>(old) - 1);
        else if (old->refs & 0x3fffff) {
          --old->refs;
          Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(old);
        }
      }
      ptr = p;
    }
  }
};
template <class T> static inline bool flag(T flags, unsigned n) {
  return static_cast<unsigned char>(flags >> n) & 1;
}
class Value {
private:
  void AddRefWeakRef() const;
  void AddRefInternal() const;

public:
  int kind() const { return flags & 31; }
  unsigned long flags;
  void *bonus;
  union {
    void *object;
    unsigned index;
    bool boolean;
  } data;
  void *second;
  Value() : flags(0), bonus(0) {}
  Value(long n) : flags(2), bonus(0) { data.index = static_cast<unsigned>(n); }
  Value(unsigned i) : flags(3), bonus(0) { data.index = i; }
  Value(Instances::fl_vec::Vector_int &obj) { Scaleform_GFx_AS3_Value_ctor_Object(this, &obj); }
  Value(const Value &src)
      : flags(src.flags), bonus(src.bonus), data(src.data), second(src.second) {
    if (src.kind() > 9) {
      if (flag(src.flags, 9))
        src.AddRefWeakRef();
      else
        src.AddRefInternal();
    }
  }
  ~Value() {
    if (kind() > 9) {
      if (flag(flags, 9))
        Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
      else
        Scaleform_GFx_AS3_Value_ReleaseInternal(this);
    }
  }
  bool nullish() const {
    int k = flags & 31;
    return !k || ((k >= 12 && k <= 15 || k == 10) && !data.object);
  }
};
struct ArrayBase {
  void *methods;
  bool fixed;
  VM *vm;
};
struct ArrayDefaultPolicy {
  size_t Capacity;
};
template <class T> struct ArrayDataBase {
  T *data;
  size_t size;
  ArrayDefaultPolicy Policy;
  void Clear() {
    data = 0;
    size = 0;
    Policy.Capacity = 0;
  }
};
template <class T> struct ValueArray : public ArrayDataBase<T> {
  void *heap;
};
template <class T> class VectorBase : public ArrayBase {
public:
  ValueArray<T> ValueA;

  void Init(Traits &t) {
    VM *machine = t.vm;
    void *heap = machine->heap;
    fixed = false;
    vm = machine;
    methods = Scaleform_GFx_AS3_VectorBase_long_vftable;
    ValueA.Clear();
    ValueA.heap = heap;
  }
  unsigned GetSize() const { return static_cast<unsigned>(ValueA.size); }
  T Get(size_t i) const { return ValueA.data[i]; }
  template <class U> void Filter(SPtr<U> &, const Value &, const Value &, U &);
};
namespace Instances {
namespace fl {
class Object {
public:
  void *vtable;
  char gc[24];
  unsigned refs;
  Traits *pTraits;
  char objectState[16];

protected:
  Object(InstanceTraits::Traits &t);
};
} // namespace fl
namespace fl_vec {
class Vector_int : public fl::Object {
public:
  VectorBase<long> V;
  Vector_int(InstanceTraits::Traits &t) : fl::Object(t) {
    vtable = Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_vftable;
    V.Init(t);
  }
};
} // namespace fl_vec
} // namespace Instances
typedef Instances::fl_vec::Vector_int CurrentVector;
// src: PC_PDB_2019 0x1422ae280
template <>
template <>
void VectorBase<long>::Filter<CurrentVector>(SPtr<CurrentVector> &result,
                                             const Value &callback,
                                             const Value &thisObject,
                                             CurrentVector &currObj) {
  InstanceTraits::Traits *traits =
      static_cast<InstanceTraits::Traits *>(currObj.pTraits);
  CurrentVector *out = new (traits->Alloc()) CurrentVector(*traits);
  result.pick(out);
  if (callback.nullish())
    return;
  int kind = callback.flags & 31;
  if (kind <= 4 || static_cast<unsigned>(kind - 8) <= 3) {
    VM &machine = *vm;
    machine.ThrowUninitializedError(VM::Error(VM::NotCallable, machine));
    return;
  }
  {
    Value receiver(!thisObject.nullish() ? thisObject : callback);
    for (size_t i = 0; i < GetSize(); ++i) {
      Value args[3] = {Value(Get(i)), Value(static_cast<unsigned>(i)),
                       Value(currObj)};
      Value ret;
      Scaleform_GFx_AS3_VM_ExecuteInternalUnsafe(vm, &callback, &receiver, &ret, 3, args, false);
      if (vm->exception)
        break;
      if ((ret.flags & 31) != 1 || !ret.data.boolean)
        continue;
      Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_PushBack(out, Get(i));
    }
  }
}
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Filter_long

// @f4 0x1422ae660  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:555
namespace ns_Scaleform_GFx_AS3_VectorBase_Filter_Vector_object {
// src: PC_PDB_2019 0x1422ae660

namespace Scaleform {

extern "C" const void* Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_vftable[];
extern "C" const void* Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_vftable[];

class MemoryHeap;

template <int SID>
class NewOverrideBase {
};

struct ArrayDefaultPolicy {
    ArrayDefaultPolicy() : Capacity(0) {}
    unsigned __int64 Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    typedef T ValueType;
    ArrayDataBase() : Data(nullptr), Size(0), Policy() {}

    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;
};

template <class T, int SID>
struct AllocatorDH {
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy> {
    ArrayDataDH(MemoryHeap* pheap) : pHeap(pheap) {}

    void PushBack(const T& val);

    const MemoryHeap* pHeap;
};

template <class ArrayData>
class ArrayBase {
public:
    typedef typename ArrayData::ValueType ValueType;
    ArrayBase(MemoryHeap* pheap) : Data(pheap) {}

    unsigned __int64 GetSize() const { return Data.Size; }
    const ValueType& operator[](unsigned __int64 i) const { return Data.Data[i]; }
    ValueType& operator[](unsigned __int64 i) { return Data.Data[i]; }

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    ArrayData Data;
};

template <class T, int SID, class Policy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, Policy> > {
public:
    typedef ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, Policy> > BaseType;
    ArrayDH(MemoryHeap* pheap) : BaseType(pheap) {}
};

template <class T, int SID, class Policy>
class ArrayLH_POD {
public:
    T* Data;
    unsigned __int64 Size;
    Policy SizePolicy;
};

template <class T, int SID, class Policy>
class ArrayLH {
public:
    T* Data;
    unsigned __int64 Size;
    Policy SizePolicy;
};

template <class T, int N1, int N2, int SID>
class ArrayPagedCC {
public:
    void* Data[13];
};

template <class C>
class Ptr {
public:
    C* pObject;
};

namespace GFx {

class ASStringManager;
class StringManager;

struct ASStringNode {
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned long RefCount;
    unsigned int HashFlags;
    unsigned int Size;

    void ReleaseNode();
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

class ASConstString {
public:
    ASStringNode* pNode;
};

class ASString : public ASConstString {
public:
    ~ASString() {
        pNode->Release();
    }
};

namespace AS3 {

class VM;
class Traits;
class Object;
class Class;
class Instance;
class VTable;
class VMAbcFile;
class Multiname;
class FlashUI;
class XMLSupport;
class VMAppDomain;
class CallFrame;
class GlobalSlotIndex;
class PropRef;

struct SlotInfo {
    enum Attribute {};
};

struct CheckResult {
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
    bool Result;
};

enum BuiltinTraitsType {};

namespace InstanceTraits {
class Traits;
}
namespace ClassTraits {
class Traits;
class ClassClass;
class Function;
namespace fl {
class Object;
class Namespace;
class Boolean;
class Number;
class int_;
class uint;
class String;
class Array;
}
}
namespace Instances {
namespace fl {
class GlobalObject;
class GlobalObjectScript;
class Namespace;
class XMLList;
}
namespace fl_vec {
class Vector_int;
class Vector_uint;
class Vector_String;
class Vector_double;
class Vector_object;
}
}

template <int SID>
class RefCountCollector;

template <int SID>
class RefCountBaseGC;

template <class T>
struct Pickable {
    explicit Pickable(T* p) : pV(p) {}
    T* pV;
};

template <class T>
class SPtr {
public:
    void Pick(T* p) {
        if (p != pObject) {
            if (pObject) {
                if (reinterpret_cast<unsigned __int64>(pObject) & 1) {
                    pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                } else {
                    pObject->Release();
                }
            }
            pObject = p;
        }
    }

    SPtr& operator=(Pickable<T> v) {
        Pick(v.pV);
        return *this;
    }

    T& operator*() const { return *pObject; }
    T* operator->() const { return pObject; }
    T* GetPtr() const { return pObject; }

    T* pObject;
};

template <class T>
class AutoPtr {
public:
    T* pObject;
};

class Value {
public:
    enum KindType {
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

    struct VStruct {};
    union V1U {
        bool VBool;
        long VInt;
        unsigned long VUInt;
        ASStringNode* VStr;
        Object* VObj;
        Class* VClass;
        Instance* VInst;
        Traits* VTraits;
    };
    union V2U {
        const VStruct* VS;
        Object* VObj;
    };
    union VU {
        struct {
            V1U _1;
            V2U _2;
        } VS;
        double VNumber;
    };
    union Extra {
        void* pWeakProxy;
    };

    unsigned long Flags;
    Extra Bonus;
    VU value;

    Value() : Flags(kUndefined) { Bonus.pWeakProxy = nullptr; }
    Value(double v) : Flags(kNumber) { Bonus.pWeakProxy = nullptr; value.VNumber = v; }
    Value(unsigned int v) : Flags(kUInt) { Bonus.pWeakProxy = nullptr; value.VS._1.VUInt = v; }
    Value(unsigned long v) : Flags(kUInt) { Bonus.pWeakProxy = nullptr; value.VS._1.VUInt = v; }
    Value(Object* v) { Scaleform_GFx_AS3_Value_ctor_Object(v); }
    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
        other.AddRef();
    }
    ~Value() {
        if (IsRefCounted()) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                ReleaseInternal();
            }
        }
    }

    void Scaleform_GFx_AS3_Value_ctor_Object(Object* v);
private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;
    void ReleaseInternal();
    void ReleaseWeakRef();
    void AddRef() const {
        if (IsRefCounted()) {
            if (IsWeakRef()) {
                AddRefWeakRef();
            } else {
                AddRefInternal();
            }
        }
    }

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsRefCounted() const { return GetKind() > kClassTraits; }
    bool IsWeakRef() const { return (Flags & 0x200) != 0; }
    bool IsBool() const { return GetKind() == kBoolean; }
    bool AsBool() const { return value.VS._1.VBool; }
    bool IsNullOrUndefined() const {
        KindType k = GetKind();
        return k == kUndefined || (((k >= kObject && k <= kThunkFunction) || k == kString) && value.VS._1.VObj == nullptr);
    }
    bool IsCallable() const {
        KindType k = GetKind();
        return k > kNumber && (k < kInstanceTraits || k > kNamespace);
    }

    void Pick(Object* pObj);

    operator long() const { return value.VS._1.VInt; }
    operator unsigned long() const { return value.VS._1.VUInt; }
    operator ASStringNode*() const { return value.VS._1.VStr; }
    Object* GetObject() const { return value.VS._1.VObj; }
};

template <int SID>
class RefCountBaseGC : public NewOverrideBase<SID> {
public:
    const void* vftable;

    void Release() const {
        if ((RefCount & 0x3FFFFF) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;

public:

    union {
        RefCountCollector<SID>* _pRCC;
        unsigned __int64 pRCCRaw;
    };
    union {
        const RefCountBaseGC<SID>* pNext;
        const RefCountBaseGC<SID>* pNextRoot;
    };
    union {
        const RefCountBaseGC<SID>* pPrev;
        const RefCountBaseGC<SID>* pPrevRoot;
    };
    mutable unsigned long RefCount;
};

class GASRefCountBase : public RefCountBaseGC<328> {
public:
};

class Slots {
public:
    unsigned char Data[48];
};

class AbsoluteIndex {
public:
    __int64 Index;
};

class Traits : public GASRefCountBase, public Slots {
public:
    const Class& Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All_2() const;
    void* Alloc() const;

    VM& GetVM() const { return *pVM; }
    bool IsObjectType() const { return (Flags & 1) != 0; }

    AbsoluteIndex FirstOwnSlotInd;
    unsigned __int64 FixedValueSlotNumber;
    unsigned int MemSize;
    __int64 Flags;
    BuiltinTraitsType TraitsType;
    VM* pVM;
    SPtr<Class> pConstructor;
    SPtr<const Traits> pParent;
    AutoPtr<VTable> pVTable;
    ArrayDH<Value, 2, ArrayDefaultPolicy> InitScope;
};

namespace InstanceTraits {
class Traits : public AS3::Traits {
public:
    SPtr<Instances::fl::Namespace> Ns;
};
} // namespace InstanceTraits

namespace ClassTraits {
class Traits : public AS3::Traits {
public:
    bool IsParentTypeOf(const Traits& other) const;

    SPtr<InstanceTraits::Traits> ITraits;
};
} // namespace ClassTraits

class Object : public GASRefCountBase {
public:
    struct DynAttrsKey {
        class HashFunctor {};
    };
    class UserDataHolder;

    const Traits& GetTraits() const { return *pTraits; }
    Traits& GetTraits() { return *pTraits; }

    SPtr<Traits> pTraits;
    unsigned __int64 DynAttrs;
    UserDataHolder* pUserDataHolder;
};

class Instance : public Object {
public:
    Instance(InstanceTraits::Traits& t);
};

class Class : public Object {
public:
    const ClassTraits::Traits& GetClassTraits() const {
        return reinterpret_cast<const ClassTraits::Traits&>(GetTraits());
    }

    SPtr<Class> ParentClass;
    SPtr<Object> pPrototype;
};

namespace Instances {
namespace fl {
class Object : public Instance {
protected:
    Object(InstanceTraits::Traits& t);
};
} // namespace fl
} // namespace Instances

class ValueStack {
public:
    unsigned char Data[32];
};

class ValueRegisterFile {
public:
    unsigned char Data[40];
};

class VM : public NewOverrideBase<329> {
public:
    enum ErrorID {
        eNotImplementedError = 1001,
        eCheckTypeFailedError = 1034,
        eVectorFixedError = 1126,
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm);
        ~Error() {}

        ErrorID ID;
        ASString Message;
    };

    class GCGuard {
    public:
        void* pGC;
    };

    const void* vftable;

    Traits& GetValueTraits(const Value& v) const;
    const ClassTraits::Traits& GetClassTraits(const Value& v) const;
    void Scaleform_GFx_AS3_VM_ThrowError(const Error& e);
    void Scaleform_GFx_AS3_VM_ThrowRangeError(const Error& e);
    void ThrowTypeError(const Error& e);
    void ExecuteUnsafe(const Value& func, const Value& _this, Value& result, unsigned int argc, const Value* argv) {
        ExecuteInternalUnsafe(func, _this, result, argc, argv, false);
    }
    bool IsException() const { return HandleException; }

private:
    void ExecuteInternalUnsafe(const Value& func, const Value& _this, Value& result, unsigned int argc, const Value* argv, bool result_on_stack = false);

public:

    MemoryHeap* GetMemoryHeap() const { return MHeap; }
    const ClassTraits::Traits& GetClassTraitsArray() const {
        return reinterpret_cast<const ClassTraits::Traits&>(*TraitsArray.pObject);
    }

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    GCGuard GC;
    FlashUI& UI;
    int InInitializer;
    MemoryHeap* const MHeap;
    SPtr<XMLSupport> XMLSupport_;
    ValueStack OpStack;
    ValueRegisterFile RegisterFile;
    ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;
    bool HandleException;
    Value ExceptionObj;
    ArrayLH<Instances::fl::GlobalObject*, 2, ArrayDefaultPolicy> GlobalObjects;
    ArrayPagedCC<int, 6, 64, 329> CallStack;
    SPtr<VMAppDomain> SystemDomain;
    SPtr<VMAppDomain> CurrentDomain;
    SPtr<Instances::fl::Namespace> PublicNamespace;
    SPtr<Instances::fl::Namespace> AS3Namespace;
    SPtr<Instances::fl::Namespace> VectorNamespace;
    SPtr<Instances::fl::Namespace> ProxyNamespace;
    SPtr<Instances::fl::Namespace> XMLNamespace;
    SPtr<ClassTraits::ClassClass> TraitsClassClass;
    SPtr<ClassTraits::fl::Object> TraitsObject;
    SPtr<ClassTraits::fl::Namespace> TraitsNamespace;
    SPtr<ClassTraits::Function> TraitsFunction;
    SPtr<ClassTraits::fl::Boolean> TraitsBoolean;
    SPtr<ClassTraits::fl::Number> TraitsNumber;
    SPtr<ClassTraits::fl::int_> TraitsInt;
    SPtr<ClassTraits::fl::uint> TraitsUint;
    SPtr<ClassTraits::fl::String> TraitsString;
    SPtr<ClassTraits::fl::Array> TraitsArray;
};

class ArrayBase {
public:
    ArrayBase(VM& vm) : Fixed(false), VMRef(vm) {}

    VM& GetVM() const { return VMRef; }
    bool GetFixed() const { return Fixed; }
    CheckResult CheckFixed() {
        if (Fixed) {
            GetVM().Scaleform_GFx_AS3_VM_ThrowRangeError(VM::Error(VM::eVectorFixedError, GetVM()));
        }
        return !Fixed;
    }

    const void* vftable;
    bool Fixed;
    VM& VMRef;
};

template <class ValueT>
class VectorBase : public AS3::ArrayBase {
public:
    VectorBase(MemoryHeap* pheap, VM& vm) : AS3::ArrayBase(vm), ValueA((vftable = Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_vftable, pheap)) {}

    unsigned long GetArraySize() const { return static_cast<unsigned long>(ValueA.GetSize()); }
    void Append(const VectorBase<ValueT>& other);
    void PushBack(const ValueT& v);

    template <class T>
    void Filter(SPtr<T>& result, const Value& callback, const Value& thisObject, T& currObj);

    ArrayDH<ValueT, 2, ArrayDefaultPolicy> ValueA;
};

namespace Instances {
namespace fl_vec {

class Vector_double : public fl::Object {
public:
    Vector_double(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_vftable, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_double& other) { V.Append(other.V); }
    void PushBack(double v);

    VectorBase<double> V;
};

class Vector_object : public fl::Object {
public:
    Vector_object(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_vftable, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_object& other) { V.Append(other.V); }
    void PushBack(const Value& v) { V.PushBack(v); }

    VectorBase<Value> V;
};

} // namespace fl_vec
} // namespace Instances

template <class ValueT>
template <class T>
void VectorBase<ValueT>::Filter(SPtr<T>& result, const Value& callback, const Value& thisObject, T& currObj) {
    InstanceTraits::Traits& it = reinterpret_cast<InstanceTraits::Traits&>(currObj.GetTraits());
    T* v = new (it.Alloc()) T(it);
    result.Pick(v);

    if (callback.IsNullOrUndefined()) {
        return;
    }
    if (!callback.IsCallable()) {
        GetVM().ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
        return;
    }

    const Value _this = !thisObject.IsNullOrUndefined() ? thisObject : callback;

    for (unsigned __int64 i = 0; i < GetArraySize(); ++i) {
        const Value argv[3] = { Value(ValueA[i]), Value(static_cast<unsigned long>(i)), Value(&currObj) };
        Value res;

        GetVM().ExecuteUnsafe(callback, _this, res, 3, argv);

        if (GetVM().IsException()) {
            break;
        }
        if (!res.IsBool() || !res.AsBool()) {
            continue;
        }
        v->PushBack(ValueA[i]);
    }
}

template void VectorBase<Value>::Filter<Instances::fl_vec::Vector_object>(SPtr<Instances::fl_vec::Vector_object>&, const Value&, const Value&, Instances::fl_vec::Vector_object&);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Filter_Vector_object

// @f4 0x1422aea80  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:555
namespace ns_Scaleform_GFx_AS3_VectorBase_Filter_ulong {
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void *);
extern void Scaleform_GFx_AS3_Value_ReleaseWeakRef(void *);
extern void Scaleform_GFx_AS3_Value_ReleaseInternal(void *);
extern void Scaleform_GFx_AS3_Value_ctor_Object(void *, void *);
extern void Scaleform_GFx_AS3_VM_ExecuteInternalUnsafe(void *, const void *, const void *, void *, unsigned,
                          void *, bool);
extern void Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_PushBack(void *, unsigned long);
extern void Scaleform_GFx_ASStringNode_ReleaseNode(void *);
extern char Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_vftable[], Scaleform_GFx_AS3_VectorBase_unsigned_long_vftable[];
namespace Scaleform {
namespace GFx {
namespace AS3 {
struct ASStringNode {
  char state[24];
  unsigned refs;
};
class VM {
public:
  enum ErrorID { NotCallable = 1034 };
  class Error {
    unsigned id;
    ASStringNode *message;

  public:
    Error(ErrorID, VM &);
    ~Error() {
      ASStringNode *node = message;
      if (!--node->refs)
        Scaleform_GFx_ASStringNode_ReleaseNode(node);
    }
  };
  char state[0x30];
  void *heap;
  char runtime[0x70];
  bool exception;
  void ThrowUninitializedError(const Error &);
};
class Traits {
public:
  void *Alloc() const;
  char state[0x80];
  VM *vm;
};
namespace InstanceTraits {
class Traits : public AS3::Traits {};
} // namespace InstanceTraits
namespace Instances {
namespace fl_vec {
class Vector_uint;
}
} // namespace Instances
template <class T> class SPtr {
public:
  T *ptr;
  void pick(T *p) {
    T *old = ptr;
    if (p != old) {
      if (old) {
        if (reinterpret_cast<size_t>(old) & 1)
          ptr = reinterpret_cast<T *>(reinterpret_cast<char *>(old) - 1);
        else if (old->refs & 0x3fffff) {
          --old->refs;
          Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(old);
        }
      }
      ptr = p;
    }
  }
};
template <class T> static inline bool flag(T flags, unsigned n) {
  return static_cast<unsigned char>(flags >> n) & 1;
}
class Value {
private:
  void AddRefWeakRef() const;
  void AddRefInternal() const;

public:
  int kind() const { return flags & 31; }
  unsigned long flags;
  void *bonus;
  union {
    void *object;
    unsigned index;
    bool boolean;
  } data;
  void *second;
  Value() : flags(0), bonus(0) {}
  Value(unsigned long n) : flags(3), bonus(0) {
    data.index = static_cast<unsigned>(n);
  }
  Value(unsigned i) : flags(3), bonus(0) { data.index = i; }
  Value(Instances::fl_vec::Vector_uint &obj) { Scaleform_GFx_AS3_Value_ctor_Object(this, &obj); }
  Value(const Value &src)
      : flags(src.flags), bonus(src.bonus), data(src.data), second(src.second) {
    if (src.kind() > 9) {
      if (flag(src.flags, 9))
        src.AddRefWeakRef();
      else
        src.AddRefInternal();
    }
  }
  ~Value() {
    if (kind() > 9) {
      if (flag(flags, 9))
        Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
      else
        Scaleform_GFx_AS3_Value_ReleaseInternal(this);
    }
  }
  bool nullish() const {
    int k = flags & 31;
    return !k || ((k >= 12 && k <= 15 || k == 10) && !data.object);
  }
};
struct ArrayBase {
  void *methods;
  bool fixed;
  VM *vm;
};
struct ArrayDefaultPolicy {
  size_t Capacity;
};
template <class T> struct ArrayDataBase {
  T *data;
  size_t size;
  ArrayDefaultPolicy Policy;
  void Clear() {
    data = 0;
    size = 0;
    Policy.Capacity = 0;
  }
};
template <class T> struct ValueArray : public ArrayDataBase<T> {
  void *heap;
};
template <class T> class VectorBase : public ArrayBase {
public:
  ValueArray<T> ValueA;

  void Init(Traits &t) {
    VM *machine = t.vm;
    void *heap = machine->heap;
    fixed = false;
    vm = machine;
    methods = Scaleform_GFx_AS3_VectorBase_unsigned_long_vftable;
    ValueA.Clear();
    ValueA.heap = heap;
  }
  unsigned GetSize() const { return static_cast<unsigned>(ValueA.size); }
  T Get(size_t i) const { return ValueA.data[i]; }
  template <class U> void Filter(SPtr<U> &, const Value &, const Value &, U &);
};
namespace Instances {
namespace fl {
class Object {
public:
  void *vtable;
  char gc[24];
  unsigned refs;
  Traits *pTraits;
  char objectState[16];

protected:
  Object(InstanceTraits::Traits &t);
};
} // namespace fl
namespace fl_vec {
class Vector_uint : public fl::Object {
public:
  VectorBase<unsigned long> V;
  Vector_uint(InstanceTraits::Traits &t) : fl::Object(t) {
    vtable = Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_vftable;
    V.Init(t);
  }
};
} // namespace fl_vec
} // namespace Instances
typedef Instances::fl_vec::Vector_uint CurrentVector;
// src: PC_PDB_2019 0x1422aea80
template <>
template <>
void VectorBase<unsigned long>::Filter<CurrentVector>(
    SPtr<CurrentVector> &result, const Value &callback, const Value &thisObject,
    CurrentVector &currObj) {
  InstanceTraits::Traits *traits =
      static_cast<InstanceTraits::Traits *>(currObj.pTraits);
  CurrentVector *out = new (traits->Alloc()) CurrentVector(*traits);
  result.pick(out);
  if (callback.nullish())
    return;
  int kind = callback.flags & 31;
  if (kind <= 4 || static_cast<unsigned>(kind - 8) <= 3) {
    VM &machine = *vm;
    machine.ThrowUninitializedError(VM::Error(VM::NotCallable, machine));
    return;
  }
  {
    Value receiver(!thisObject.nullish() ? thisObject : callback);
    for (size_t i = 0; i < GetSize(); ++i) {
      Value args[3] = {Value(Get(i)), Value(static_cast<unsigned>(i)),
                       Value(currObj)};
      Value ret;
      Scaleform_GFx_AS3_VM_ExecuteInternalUnsafe(vm, &callback, &receiver, &ret, 3, args, false);
      if (vm->exception)
        break;
      if ((ret.flags & 31) != 1 || !ret.data.boolean)
        continue;
      Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_PushBack(out, Get(i));
    }
  }
}
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Filter_ulong

// @f4 0x1422b06e0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:469
namespace ns_Scaleform_GFx_AS3_VectorBase_Map_Ptr {
// src: PC_PDB_2019 0x1422b06e0

namespace Scaleform {

extern "C" const void* Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_vftable[];
extern "C" const void* Scaleform_GFx_AS3_VectorBase_vftable[];

class MemoryHeap;

template <int SID>
class NewOverrideBase {
};

struct ArrayDefaultPolicy {
    ArrayDefaultPolicy() : Capacity(0) {}
    unsigned __int64 Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    typedef T ValueType;
    ArrayDataBase() : Data(nullptr), Size(0), Policy() {}

    void ResizeNoConstruct(const void* pheap, unsigned __int64 newSize);

    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;
};

template <class T, int SID>
struct AllocatorDH {
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy> {
    ArrayDataDH(MemoryHeap* pheap) : pHeap(pheap) {}

    void PushBack(const T& val) {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        T* p = this->Data + this->Size - 1;
        if (p) {
            new (p) T(val);
        }
    }

    const MemoryHeap* pHeap;
};

template <class ArrayData>
class ArrayBase {
public:
    typedef typename ArrayData::ValueType ValueType;
    ArrayBase(MemoryHeap* pheap) : Data(pheap) {}

    unsigned __int64 GetSize() const { return Data.Size; }
    const ValueType& operator[](unsigned __int64 i) const { return Data.Data[i]; }
    ValueType& operator[](unsigned __int64 i) { return Data.Data[i]; }

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    ArrayData Data;
};

template <class T, int SID, class Policy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, Policy> > {
public:
    typedef ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, Policy> > BaseType;
    ArrayDH(MemoryHeap* pheap) : BaseType(pheap) {}
};

template <class T, int SID, class Policy>
class ArrayLH_POD {
public:
    T* Data;
    unsigned __int64 Size;
    Policy SizePolicy;
};

template <class T, int SID, class Policy>
class ArrayLH {
public:
    T* Data;
    unsigned __int64 Size;
    Policy SizePolicy;
};

template <class T, int N1, int N2, int SID>
class ArrayPagedCC {
public:
    void* Data[22];
};

template <class C>
class Ptr {
public:
    operator C*() const { return pObject; }
    C* pObject;
};

namespace GFx {

class ASStringManager;
class StringManager;

struct ASStringNode {
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned long RefCount;
    unsigned int HashFlags;
    unsigned int Size;

    void ReleaseNode();
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

class ASConstString {
public:
    ASStringNode* pNode;
};

class ASString : public ASConstString {
public:
    ~ASString() {
        pNode->Release();
    }
};

namespace AS3 {

class VM;
class Traits;
class Object;
class Class;
class Instance;
class VTable;
class VMAbcFile;
class Multiname;
class FlashUI;
class XMLSupport;
class VMAppDomain;
class CallFrame;
class GlobalSlotIndex;
class PropRef;

struct SlotInfo {
    enum Attribute {};
};

struct CheckResult {
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
    bool Result;
};

enum BuiltinTraitsType {};

namespace InstanceTraits {
class Traits;
}
namespace ClassTraits {
class Traits;
class ClassClass;
class Function;
namespace fl {
class Object;
class Namespace;
class Boolean;
class Number;
class int_;
class uint;
class String;
class Array;
}
namespace fl_vec {
class Vector_object;
}
}
namespace Instances {
namespace fl {
class GlobalObject;
class GlobalObjectScript;
class Namespace;
class XMLList;
}
namespace fl_vec {
class Vector_int;
class Vector_uint;
class Vector_String;
class Vector_double;
class Vector_object;
}
}

template <int SID>
class RefCountCollector;

template <int SID>
class RefCountBaseGC;

template <class T>
struct Pickable {
    explicit Pickable(T* p) : pV(p) {}
    T* pV;
};

template <class T>
class SPtr {
public:
    void Pick(T* p) {
        if (p != pObject) {
            if (pObject) {
                if (reinterpret_cast<unsigned __int64>(pObject) & 1) {
                    pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                } else {
                    pObject->Release();
                }
            }
            pObject = p;
        }
    }

    SPtr& operator=(Pickable<T> v) {
        Pick(v.pV);
        return *this;
    }

    T& operator*() const { return *pObject; }
    T* operator->() const { return pObject; }
    T* GetPtr() const { return pObject; }

    T* pObject;
};

template <class T>
class AutoPtr {
public:
    T* pObject;
    bool Owner;
};

class Value {
public:
    enum KindType {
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

    struct VStruct {};
    union V1U {
        bool VBool;
        long VInt;
        unsigned long VUInt;
        ASStringNode* VStr;
        Object* VObj;
        Class* VClass;
        Instance* VInst;
        Traits* VTraits;
    };
    union V2U {
        const VStruct* VS;
        Object* VObj;
    };
    union VU {
        struct {
            V1U _1;
            V2U _2;
        } VS;
        double VNumber;
    };
    union Extra {
        void* pWeakProxy;
    };

    unsigned long Flags;
    Extra Bonus;
    VU value;

    Value() : Flags(kUndefined) { Bonus.pWeakProxy = nullptr; }
    Value(long v) : Flags(kInt) { Bonus.pWeakProxy = nullptr; value.VS._1.VInt = v; }
    Value(unsigned int v) : Flags(kUInt) { Bonus.pWeakProxy = nullptr; value.VS._1.VUInt = v; }
    Value(unsigned long v) : Flags(kUInt) { Bonus.pWeakProxy = nullptr; value.VS._1.VUInt = v; }
    Value(double v) : Flags(kNumber) { Bonus.pWeakProxy = nullptr; value.VNumber = v; }
    Value(ASStringNode* v);
    Value(Object* v) { Scaleform_GFx_AS3_Value_ctor_Object(v); }
    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
        other.AddRef();
    }
    ~Value() {
        if (IsRefCounted()) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                ReleaseInternal();
            }
        }
    }

    void Scaleform_GFx_AS3_Value_ctor_Object(Object* v);
private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;
    void ReleaseInternal();
    void ReleaseWeakRef();
    void AddRef() const {
        if (IsRefCounted()) {
            if (IsWeakRef()) {
                AddRefWeakRef();
            } else {
                AddRefInternal();
            }
        }
    }

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsRefCounted() const { return GetKind() > kClassTraits; }
    bool IsWeakRef() const { return (Flags & 0x200) != 0; }
    bool IsBool() const { return GetKind() == kBoolean; }
    bool AsBool() const { return value.VS._1.VBool; }
    bool IsNullOrUndefined() const {
        KindType k = GetKind();
        return k == kUndefined || (((k >= kObject && k <= kThunkFunction) || k == kString) && value.VS._1.VObj == nullptr);
    }
    bool IsCallable() const {
        KindType k = GetKind();
        return k > kNumber && (k < kInstanceTraits || k > kNamespace);
    }

    void Pick(Object* pObj);

    operator long() const { return value.VS._1.VInt; }
    operator unsigned long() const { return value.VS._1.VUInt; }
    operator double() const { return value.VNumber; }
    operator ASStringNode*() const { return value.VS._1.VStr; }
    Object* GetObject() const { return value.VS._1.VObj; }
};

template <int SID>
class RefCountBaseGC : public NewOverrideBase<SID> {
public:
    const void* const* vftable;

    void Release() const {
        if ((RefCount & 0x3FFFFF) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;

public:
    union {
        RefCountCollector<SID>* _pRCC;
        unsigned __int64 pRCCRaw;
    };
    union {
        const RefCountBaseGC<SID>* pNext;
        const RefCountBaseGC<SID>* pNextRoot;
    };
    union {
        const RefCountBaseGC<SID>* pPrev;
        const RefCountBaseGC<SID>* pPrevRoot;
    };
    mutable unsigned long RefCount;
};

class GASRefCountBase : public RefCountBaseGC<328> {
public:
};

class Slots {
public:
    unsigned char Data[48];
};

class AbsoluteIndex {
public:
    __int64 Index;
};

class Traits : public GASRefCountBase, public Slots {
public:
    const Class& Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All_2() const;
    void* Alloc() const;

    VM& GetVM() const { return *pVM; }
    bool IsObjectType() const { return (Flags & 1) != 0; }

    AbsoluteIndex FirstOwnSlotInd;
    unsigned __int64 FixedValueSlotNumber;
    unsigned int MemSize;
    __int64 Flags;
    BuiltinTraitsType TraitsType;
    VM* pVM;
    SPtr<Class> pConstructor;
    SPtr<const Traits> pParent;
    AutoPtr<VTable> pVTable;
    ArrayDH<Value, 2, ArrayDefaultPolicy> InitScope;
};

namespace InstanceTraits {
class Traits : public AS3::Traits {
public:
    SPtr<Instances::fl::Namespace> Ns;
};
} // namespace InstanceTraits

namespace ClassTraits {
class Traits : public AS3::Traits {
public:
    bool IsParentTypeOf(const Traits& other) const;
    bool Coerce(const Value& value, Value& result) const {
        typedef bool (*CoerceFn)(const Traits*, const Value&, Value&);
        return reinterpret_cast<CoerceFn>(vftable[11])(this, value, result);
    }

    SPtr<InstanceTraits::Traits> ITraits;
};

namespace fl_vec {
class Vector_object : public Traits {
public:
    const ClassTraits::Traits& GetEnclosedClassTraits() const {
        return *EnclosedClassTraits.pObject;
    }

    SPtr<const Traits> EnclosedClassTraits;
};
} // namespace fl_vec
} // namespace ClassTraits

class Object : public GASRefCountBase {
public:
    struct DynAttrsKey {
        class HashFunctor {};
    };
    class UserDataHolder;

    const Traits& GetTraits() const { return *pTraits; }
    Traits& GetTraits() { return *pTraits; }

    SPtr<Traits> pTraits;
    unsigned __int64 DynAttrs;
    UserDataHolder* pUserDataHolder;
};

class Instance : public Object {
public:
    Instance(InstanceTraits::Traits& t);
};

class Class : public Object {
public:
    const ClassTraits::Traits& GetClassTraits() const {
        return reinterpret_cast<const ClassTraits::Traits&>(GetTraits());
    }

    SPtr<Class> ParentClass;
    SPtr<Object> pPrototype;
};

namespace Instances {
namespace fl {
class Object : public Instance {
protected:
    Object(InstanceTraits::Traits& t);
};
} // namespace fl
} // namespace Instances

class ValueStack {
public:
    unsigned char Data[32];
};

class ValueRegisterFile {
public:
    unsigned char Data[40];
};

class VM : public NewOverrideBase<329> {
public:
    enum ErrorID {
        eNotImplementedError = 1001,
        eCheckTypeFailedError = 1034,
        eVectorFixedError = 1126,
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm);
        ~Error() {}

        ErrorID ID;
        ASString Message;
    };

    class GCGuard {
    public:
        void* pGC;
    };

    const void* vftable;

    Traits& GetValueTraits(const Value& v) const;
    const ClassTraits::Traits& GetClassTraits(const Value& v) const;
    void Scaleform_GFx_AS3_VM_ThrowError(const Error& e);
    void Scaleform_GFx_AS3_VM_ThrowRangeError(const Error& e);
    void ThrowTypeError(const Error& e);
    void ExecuteUnsafe(const Value& func, const Value& _this, Value& result, unsigned int argc, const Value* argv) {
        ExecuteInternalUnsafe(func, _this, result, argc, argv, false);
    }
    bool IsException() const { return HandleException; }

private:
    void ExecuteInternalUnsafe(const Value& func, const Value& _this, Value& result, unsigned int argc, const Value* argv, bool result_on_stack = false);

public:
    MemoryHeap* GetMemoryHeap() const { return MHeap; }
    const ClassTraits::Traits& GetClassTraitsNumber() const {
        return reinterpret_cast<const ClassTraits::Traits&>(*TraitsNumber.pObject);
    }
    const ClassTraits::Traits& GetClassTraitsInt() const {
        return reinterpret_cast<const ClassTraits::Traits&>(*TraitsInt.pObject);
    }
    const ClassTraits::Traits& GetClassTraitsUint() const {
        return reinterpret_cast<const ClassTraits::Traits&>(*TraitsUint.pObject);
    }
    const ClassTraits::Traits& GetClassTraitsString() const {
        return reinterpret_cast<const ClassTraits::Traits&>(*TraitsString.pObject);
    }
    const ClassTraits::Traits& GetClassTraitsArray() const {
        return reinterpret_cast<const ClassTraits::Traits&>(*TraitsArray.pObject);
    }

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    GCGuard GC;
    FlashUI& UI;
    int InInitializer;
    MemoryHeap* const MHeap;
    SPtr<XMLSupport> XMLSupport_;
    ValueStack OpStack;
    ValueRegisterFile RegisterFile;
    ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;
    bool HandleException;
    Value ExceptionObj;
    ArrayLH<Instances::fl::GlobalObject*, 2, ArrayDefaultPolicy> GlobalObjects;
    ArrayPagedCC<int, 6, 64, 329> CallStack;
    SPtr<VMAppDomain> SystemDomain;
    SPtr<VMAppDomain> CurrentDomain;
    SPtr<Instances::fl::Namespace> PublicNamespace;
    SPtr<Instances::fl::Namespace> AS3Namespace;
    SPtr<Instances::fl::Namespace> VectorNamespace;
    SPtr<Instances::fl::Namespace> ProxyNamespace;
    SPtr<Instances::fl::Namespace> XMLNamespace;
    SPtr<ClassTraits::ClassClass> TraitsClassClass;
    SPtr<ClassTraits::fl::Object> TraitsObject;
    SPtr<ClassTraits::fl::Namespace> TraitsNamespace;
    SPtr<ClassTraits::Function> TraitsFunction;
    SPtr<ClassTraits::fl::Boolean> TraitsBoolean;
    SPtr<ClassTraits::fl::Number> TraitsNumber;
    SPtr<ClassTraits::fl::int_> TraitsInt;
    SPtr<ClassTraits::fl::uint> TraitsUint;
    SPtr<ClassTraits::fl::String> TraitsString;
    SPtr<ClassTraits::fl::Array> TraitsArray;
};

class ArrayBase {
public:
    ArrayBase(VM& vm) : Fixed(false), VMRef(vm) {}

    VM& GetVM() const { return VMRef; }
    bool GetFixed() const { return Fixed; }
    CheckResult CheckFixed() {
        if (Fixed) {
            GetVM().Scaleform_GFx_AS3_VM_ThrowRangeError(VM::Error(VM::eVectorFixedError, GetVM()));
        }
        return !Fixed;
    }

    const void* vftable;
    bool Fixed;
    VM& VMRef;
};

template <class ValueT>
class VectorBase : public AS3::ArrayBase {
public:
    VectorBase(MemoryHeap* pheap, VM& vm) : AS3::ArrayBase(vm), ValueA((vftable = Scaleform_GFx_AS3_VectorBase_vftable, pheap)) {}

    unsigned long GetArraySize() const { return static_cast<unsigned long>(ValueA.GetSize()); }
    void Append(const VectorBase<ValueT>& other);
    void PushBack(const ValueT& v) {
        if (CheckFixed()) {
            ValueA.PushBack(v);
        }
    }

    template <class T>
    void Map(SPtr<T>& result, const Value& callback, const Value& thisObject, T* currObj);

    ArrayDH<ValueT, 2, ArrayDefaultPolicy> ValueA;
};

namespace Instances {
namespace fl_vec {

class Vector_int : public fl::Object {
public:
    Vector_int(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_vftable, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_int& other) { V.Append(other.V); }
    void PushBack(long v);

    VectorBase<long> V;
};

class Vector_uint : public fl::Object {
public:
    Vector_uint(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_vftable, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_uint& other) { V.Append(other.V); }
    void PushBack(unsigned long v);

    VectorBase<unsigned long> V;
};

class Vector_double : public fl::Object {
public:
    Vector_double(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_vftable, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_double& other) { V.Append(other.V); }
    void PushBack(double v);

    VectorBase<double> V;
};

class Vector_String : public fl::Object {
public:
    Vector_String(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_vftable, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_String& other) { V.Append(other.V); }
    void PushBack(ASStringNode* v);

    VectorBase<Ptr<ASStringNode> > V;
};

class Vector_object : public fl::Object {
public:
    Vector_object(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_vftable, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_object& other) { V.Append(other.V); }
    void PushBack(const Value& v) { V.PushBack(v); }

    VectorBase<Value> V;
};

} // namespace fl_vec
} // namespace Instances

static inline const ClassTraits::Traits& GetEnclosedTraits(const Instances::fl_vec::Vector_int& o, const Instances::fl_vec::Vector_int*) {
    return o.GetTraits().GetVM().GetClassTraitsInt();
}
static inline const ClassTraits::Traits& GetEnclosedTraits(const Instances::fl_vec::Vector_uint& o, const Instances::fl_vec::Vector_uint*) {
    return o.GetTraits().GetVM().GetClassTraitsUint();
}
static inline const ClassTraits::Traits& GetEnclosedTraits(const Instances::fl_vec::Vector_double& o, const Instances::fl_vec::Vector_double*) {
    return o.GetTraits().GetVM().GetClassTraitsNumber();
}
static inline const ClassTraits::Traits& GetEnclosedTraits(const Instances::fl_vec::Vector_String& o, const Instances::fl_vec::Vector_String*) {
    return o.GetTraits().GetVM().GetClassTraitsString();
}
static inline const ClassTraits::Traits& GetEnclosedTraits(const Instances::fl_vec::Vector_object&, const Instances::fl_vec::Vector_object* v) {
    return static_cast<const ClassTraits::fl_vec::Vector_object&>(v->GetTraits().Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All_2().GetClassTraits()).GetEnclosedClassTraits();
}

template <class ValueT>
template <class T>
void VectorBase<ValueT>::Map(SPtr<T>& result, const Value& callback, const Value& thisObject, T* currObj) {
    InstanceTraits::Traits& it = reinterpret_cast<InstanceTraits::Traits&>(currObj->GetTraits());
    T* v = new (it.Alloc()) T(it);
    result.Pick(v);

    if (callback.IsNullOrUndefined()) {
        return;
    }
    if (!callback.IsCallable()) {
        GetVM().ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
        return;
    }

    const Value _this = !thisObject.IsNullOrUndefined() ? thisObject : callback;
    const ClassTraits::Traits& ct = GetEnclosedTraits(*currObj, v);

    for (unsigned __int64 i = 0; i < GetArraySize(); ++i) {
        const Value argv[3] = { Value(ValueA[i]), Value(static_cast<unsigned long>(i)), Value(currObj) };
        Value res;

        GetVM().ExecuteUnsafe(callback, _this, res, 3, argv);

        if (GetVM().IsException()) {
            break;
        }

        Value coerced_result;
        if (!ct.Coerce(res, coerced_result)) {
            GetVM().ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
            return;
        }
        v->PushBack(coerced_result);
    }
}

template void VectorBase<Ptr<ASStringNode>>::Map<Instances::fl_vec::Vector_String>(SPtr<Instances::fl_vec::Vector_String>&, const Value&, const Value&, Instances::fl_vec::Vector_String*);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Map_Ptr

// @f4 0x1422b0b70  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:469
namespace ns_Scaleform_GFx_AS3_VectorBase_Map_double {
// src: PC_PDB_2019 0x1422b0b70

namespace Scaleform {

extern "C" const void* Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_vftable[];
extern "C" const void* Scaleform_GFx_AS3_VectorBase_double_vftable[];

class MemoryHeap;

template <int SID>
class NewOverrideBase {
};

struct ArrayDefaultPolicy {
    ArrayDefaultPolicy() : Capacity(0) {}
    unsigned __int64 Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    typedef T ValueType;
    ArrayDataBase() : Data(nullptr), Size(0), Policy() {}

    void ResizeNoConstruct(const void* pheap, unsigned __int64 newSize);

    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;
};

template <class T, int SID>
struct AllocatorDH {
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy> {
    ArrayDataDH(MemoryHeap* pheap) : pHeap(pheap) {}

    void PushBack(const T& val) {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        T* p = this->Data + this->Size - 1;
        if (p) {
            new (p) T(val);
        }
    }

    const MemoryHeap* pHeap;
};

template <class ArrayData>
class ArrayBase {
public:
    typedef typename ArrayData::ValueType ValueType;
    ArrayBase(MemoryHeap* pheap) : Data(pheap) {}

    unsigned __int64 GetSize() const { return Data.Size; }
    const ValueType& operator[](unsigned __int64 i) const { return Data.Data[i]; }
    ValueType& operator[](unsigned __int64 i) { return Data.Data[i]; }

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    ArrayData Data;
};

template <class T, int SID, class Policy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, Policy> > {
public:
    typedef ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, Policy> > BaseType;
    ArrayDH(MemoryHeap* pheap) : BaseType(pheap) {}
};

template <class T, int SID, class Policy>
class ArrayLH_POD {
public:
    T* Data;
    unsigned __int64 Size;
    Policy SizePolicy;
};

template <class T, int SID, class Policy>
class ArrayLH {
public:
    T* Data;
    unsigned __int64 Size;
    Policy SizePolicy;
};

template <class T, int N1, int N2, int SID>
class ArrayPagedCC {
public:
    void* Data[22];
};

template <class C>
class Ptr {
public:
    operator C*() const { return pObject; }
    C* pObject;
};

namespace GFx {

class ASStringManager;
class StringManager;

struct ASStringNode {
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned long RefCount;
    unsigned int HashFlags;
    unsigned int Size;

    void ReleaseNode();
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

class ASConstString {
public:
    ASStringNode* pNode;
};

class ASString : public ASConstString {
public:
    ~ASString() {
        pNode->Release();
    }
};

namespace AS3 {

class VM;
class Traits;
class Object;
class Class;
class Instance;
class VTable;
class VMAbcFile;
class Multiname;
class FlashUI;
class XMLSupport;
class VMAppDomain;
class CallFrame;
class GlobalSlotIndex;
class PropRef;

struct SlotInfo {
    enum Attribute {};
};

struct CheckResult {
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
    bool Result;
};

enum BuiltinTraitsType {};

namespace InstanceTraits {
class Traits;
}
namespace ClassTraits {
class Traits;
class ClassClass;
class Function;
namespace fl {
class Object;
class Namespace;
class Boolean;
class Number;
class int_;
class uint;
class String;
class Array;
}
namespace fl_vec {
class Vector_object;
}
}
namespace Instances {
namespace fl {
class GlobalObject;
class GlobalObjectScript;
class Namespace;
class XMLList;
}
namespace fl_vec {
class Vector_int;
class Vector_uint;
class Vector_String;
class Vector_double;
class Vector_object;
}
}

template <int SID>
class RefCountCollector;

template <int SID>
class RefCountBaseGC;

template <class T>
struct Pickable {
    explicit Pickable(T* p) : pV(p) {}
    T* pV;
};

template <class T>
class SPtr {
public:
    void Pick(T* p) {
        if (p != pObject) {
            if (pObject) {
                if (reinterpret_cast<unsigned __int64>(pObject) & 1) {
                    pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                } else {
                    pObject->Release();
                }
            }
            pObject = p;
        }
    }

    SPtr& operator=(Pickable<T> v) {
        Pick(v.pV);
        return *this;
    }

    T& operator*() const { return *pObject; }
    T* operator->() const { return pObject; }
    T* GetPtr() const { return pObject; }

    T* pObject;
};

template <class T>
class AutoPtr {
public:
    T* pObject;
    bool Owner;
};

class Value {
public:
    enum KindType {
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

    struct VStruct {};
    union V1U {
        bool VBool;
        long VInt;
        unsigned long VUInt;
        ASStringNode* VStr;
        Object* VObj;
        Class* VClass;
        Instance* VInst;
        Traits* VTraits;
    };
    union V2U {
        const VStruct* VS;
        Object* VObj;
    };
    union VU {
        struct {
            V1U _1;
            V2U _2;
        } VS;
        double VNumber;
    };
    union Extra {
        void* pWeakProxy;
    };

    unsigned long Flags;
    Extra Bonus;
    VU value;

    Value() : Flags(kUndefined) { Bonus.pWeakProxy = nullptr; }
    Value(long v) : Flags(kInt) { Bonus.pWeakProxy = nullptr; value.VS._1.VInt = v; }
    Value(unsigned int v) : Flags(kUInt) { Bonus.pWeakProxy = nullptr; value.VS._1.VUInt = v; }
    Value(unsigned long v) : Flags(kUInt) { Bonus.pWeakProxy = nullptr; value.VS._1.VUInt = v; }
    Value(double v) : Flags(kNumber) { Bonus.pWeakProxy = nullptr; value.VNumber = v; }
    Value(ASStringNode* v);
    Value(Object* v) { Scaleform_GFx_AS3_Value_ctor_Object(v); }
    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
        other.AddRef();
    }
    ~Value() {
        if (IsRefCounted()) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                ReleaseInternal();
            }
        }
    }

    void Scaleform_GFx_AS3_Value_ctor_Object(Object* v);
private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;
    void ReleaseInternal();
    void ReleaseWeakRef();
    void AddRef() const {
        if (IsRefCounted()) {
            if (IsWeakRef()) {
                AddRefWeakRef();
            } else {
                AddRefInternal();
            }
        }
    }

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsRefCounted() const { return GetKind() > kClassTraits; }
    bool IsWeakRef() const { return (Flags & 0x200) != 0; }
    bool IsBool() const { return GetKind() == kBoolean; }
    bool AsBool() const { return value.VS._1.VBool; }
    bool IsNullOrUndefined() const {
        KindType k = GetKind();
        return k == kUndefined || (((k >= kObject && k <= kThunkFunction) || k == kString) && value.VS._1.VObj == nullptr);
    }
    bool IsCallable() const {
        KindType k = GetKind();
        return k > kNumber && (k < kInstanceTraits || k > kNamespace);
    }

    void Pick(Object* pObj);

    operator long() const { return value.VS._1.VInt; }
    operator unsigned long() const { return value.VS._1.VUInt; }
    operator double() const { return value.VNumber; }
    operator ASStringNode*() const { return value.VS._1.VStr; }
    Object* GetObject() const { return value.VS._1.VObj; }
};

template <int SID>
class RefCountBaseGC : public NewOverrideBase<SID> {
public:
    const void* const* vftable;

    void Release() const {
        if ((RefCount & 0x3FFFFF) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;

public:
    union {
        RefCountCollector<SID>* _pRCC;
        unsigned __int64 pRCCRaw;
    };
    union {
        const RefCountBaseGC<SID>* pNext;
        const RefCountBaseGC<SID>* pNextRoot;
    };
    union {
        const RefCountBaseGC<SID>* pPrev;
        const RefCountBaseGC<SID>* pPrevRoot;
    };
    mutable unsigned long RefCount;
};

class GASRefCountBase : public RefCountBaseGC<328> {
public:
};

class Slots {
public:
    unsigned char Data[48];
};

class AbsoluteIndex {
public:
    __int64 Index;
};

class Traits : public GASRefCountBase, public Slots {
public:
    const Class& Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All_2() const;
    void* Alloc() const;

    VM& GetVM() const { return *pVM; }
    bool IsObjectType() const { return (Flags & 1) != 0; }

    AbsoluteIndex FirstOwnSlotInd;
    unsigned __int64 FixedValueSlotNumber;
    unsigned int MemSize;
    __int64 Flags;
    BuiltinTraitsType TraitsType;
    VM* pVM;
    SPtr<Class> pConstructor;
    SPtr<const Traits> pParent;
    AutoPtr<VTable> pVTable;
    ArrayDH<Value, 2, ArrayDefaultPolicy> InitScope;
};

namespace InstanceTraits {
class Traits : public AS3::Traits {
public:
    SPtr<Instances::fl::Namespace> Ns;
};
} // namespace InstanceTraits

namespace ClassTraits {
class Traits : public AS3::Traits {
public:
    bool IsParentTypeOf(const Traits& other) const;
    bool Coerce(const Value& value, Value& result) const {
        typedef bool (*CoerceFn)(const Traits*, const Value&, Value&);
        return reinterpret_cast<CoerceFn>(vftable[11])(this, value, result);
    }

    SPtr<InstanceTraits::Traits> ITraits;
};

namespace fl_vec {
class Vector_object : public Traits {
public:
    const ClassTraits::Traits& GetEnclosedClassTraits() const {
        return *EnclosedClassTraits.pObject;
    }

    SPtr<const Traits> EnclosedClassTraits;
};
} // namespace fl_vec
} // namespace ClassTraits

class Object : public GASRefCountBase {
public:
    struct DynAttrsKey {
        class HashFunctor {};
    };
    class UserDataHolder;

    const Traits& GetTraits() const { return *pTraits; }
    Traits& GetTraits() { return *pTraits; }

    SPtr<Traits> pTraits;
    unsigned __int64 DynAttrs;
    UserDataHolder* pUserDataHolder;
};

class Instance : public Object {
public:
    Instance(InstanceTraits::Traits& t);
};

class Class : public Object {
public:
    const ClassTraits::Traits& GetClassTraits() const {
        return reinterpret_cast<const ClassTraits::Traits&>(GetTraits());
    }

    SPtr<Class> ParentClass;
    SPtr<Object> pPrototype;
};

namespace Instances {
namespace fl {
class Object : public Instance {
protected:
    Object(InstanceTraits::Traits& t);
};
} // namespace fl
} // namespace Instances

class ValueStack {
public:
    unsigned char Data[32];
};

class ValueRegisterFile {
public:
    unsigned char Data[40];
};

class VM : public NewOverrideBase<329> {
public:
    enum ErrorID {
        eNotImplementedError = 1001,
        eCheckTypeFailedError = 1034,
        eVectorFixedError = 1126,
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm);
        ~Error() {}

        ErrorID ID;
        ASString Message;
    };

    class GCGuard {
    public:
        void* pGC;
    };

    const void* vftable;

    Traits& GetValueTraits(const Value& v) const;
    const ClassTraits::Traits& GetClassTraits(const Value& v) const;
    void Scaleform_GFx_AS3_VM_ThrowError(const Error& e);
    void Scaleform_GFx_AS3_VM_ThrowRangeError(const Error& e);
    void ThrowTypeError(const Error& e);
    void ExecuteUnsafe(const Value& func, const Value& _this, Value& result, unsigned int argc, const Value* argv) {
        ExecuteInternalUnsafe(func, _this, result, argc, argv, false);
    }
    bool IsException() const { return HandleException; }

private:
    void ExecuteInternalUnsafe(const Value& func, const Value& _this, Value& result, unsigned int argc, const Value* argv, bool result_on_stack = false);

public:
    MemoryHeap* GetMemoryHeap() const { return MHeap; }
    const ClassTraits::Traits& GetClassTraitsNumber() const {
        return reinterpret_cast<const ClassTraits::Traits&>(*TraitsNumber.pObject);
    }
    const ClassTraits::Traits& GetClassTraitsInt() const {
        return reinterpret_cast<const ClassTraits::Traits&>(*TraitsInt.pObject);
    }
    const ClassTraits::Traits& GetClassTraitsUint() const {
        return reinterpret_cast<const ClassTraits::Traits&>(*TraitsUint.pObject);
    }
    const ClassTraits::Traits& GetClassTraitsString() const {
        return reinterpret_cast<const ClassTraits::Traits&>(*TraitsString.pObject);
    }
    const ClassTraits::Traits& GetClassTraitsArray() const {
        return reinterpret_cast<const ClassTraits::Traits&>(*TraitsArray.pObject);
    }

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    GCGuard GC;
    FlashUI& UI;
    int InInitializer;
    MemoryHeap* const MHeap;
    SPtr<XMLSupport> XMLSupport_;
    ValueStack OpStack;
    ValueRegisterFile RegisterFile;
    ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;
    bool HandleException;
    Value ExceptionObj;
    ArrayLH<Instances::fl::GlobalObject*, 2, ArrayDefaultPolicy> GlobalObjects;
    ArrayPagedCC<int, 6, 64, 329> CallStack;
    SPtr<VMAppDomain> SystemDomain;
    SPtr<VMAppDomain> CurrentDomain;
    SPtr<Instances::fl::Namespace> PublicNamespace;
    SPtr<Instances::fl::Namespace> AS3Namespace;
    SPtr<Instances::fl::Namespace> VectorNamespace;
    SPtr<Instances::fl::Namespace> ProxyNamespace;
    SPtr<Instances::fl::Namespace> XMLNamespace;
    SPtr<ClassTraits::ClassClass> TraitsClassClass;
    SPtr<ClassTraits::fl::Object> TraitsObject;
    SPtr<ClassTraits::fl::Namespace> TraitsNamespace;
    SPtr<ClassTraits::Function> TraitsFunction;
    SPtr<ClassTraits::fl::Boolean> TraitsBoolean;
    SPtr<ClassTraits::fl::Number> TraitsNumber;
    SPtr<ClassTraits::fl::int_> TraitsInt;
    SPtr<ClassTraits::fl::uint> TraitsUint;
    SPtr<ClassTraits::fl::String> TraitsString;
    SPtr<ClassTraits::fl::Array> TraitsArray;
};

class ArrayBase {
public:
    ArrayBase(VM& vm) : Fixed(false), VMRef(vm) {}

    VM& GetVM() const { return VMRef; }
    bool GetFixed() const { return Fixed; }
    CheckResult CheckFixed() {
        if (Fixed) {
            GetVM().Scaleform_GFx_AS3_VM_ThrowRangeError(VM::Error(VM::eVectorFixedError, GetVM()));
        }
        return !Fixed;
    }

    const void* vftable;
    bool Fixed;
    VM& VMRef;
};

template <class ValueT>
class VectorBase : public AS3::ArrayBase {
public:
    VectorBase(MemoryHeap* pheap, VM& vm) : AS3::ArrayBase(vm), ValueA((vftable = Scaleform_GFx_AS3_VectorBase_double_vftable, pheap)) {}

    unsigned long GetArraySize() const { return static_cast<unsigned long>(ValueA.GetSize()); }
    void Append(const VectorBase<ValueT>& other);
    void PushBack(const ValueT& v) {
        if (CheckFixed()) {
            ValueA.PushBack(v);
        }
    }

    template <class T>
    void Map(SPtr<T>& result, const Value& callback, const Value& thisObject, T* currObj);

    ArrayDH<ValueT, 2, ArrayDefaultPolicy> ValueA;
};

namespace Instances {
namespace fl_vec {

class Vector_int : public fl::Object {
public:
    Vector_int(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_vftable, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_int& other) { V.Append(other.V); }
    void PushBack(long v);

    VectorBase<long> V;
};

class Vector_uint : public fl::Object {
public:
    Vector_uint(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_vftable, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_uint& other) { V.Append(other.V); }
    void PushBack(unsigned long v);

    VectorBase<unsigned long> V;
};

class Vector_double : public fl::Object {
public:
    Vector_double(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_vftable, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_double& other) { V.Append(other.V); }
    void PushBack(double v);

    VectorBase<double> V;
};

class Vector_String : public fl::Object {
public:
    Vector_String(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_vftable, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_String& other) { V.Append(other.V); }
    void PushBack(ASStringNode* v);

    VectorBase<Ptr<ASStringNode> > V;
};

class Vector_object : public fl::Object {
public:
    Vector_object(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_vftable, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_object& other) { V.Append(other.V); }
    void PushBack(const Value& v) { V.PushBack(v); }

    VectorBase<Value> V;
};

} // namespace fl_vec
} // namespace Instances

static inline const ClassTraits::Traits& GetEnclosedTraits(const Instances::fl_vec::Vector_int& o, const Instances::fl_vec::Vector_int*) {
    return o.GetTraits().GetVM().GetClassTraitsInt();
}
static inline const ClassTraits::Traits& GetEnclosedTraits(const Instances::fl_vec::Vector_uint& o, const Instances::fl_vec::Vector_uint*) {
    return o.GetTraits().GetVM().GetClassTraitsUint();
}
static inline const ClassTraits::Traits& GetEnclosedTraits(const Instances::fl_vec::Vector_double& o, const Instances::fl_vec::Vector_double*) {
    return o.GetTraits().GetVM().GetClassTraitsNumber();
}
static inline const ClassTraits::Traits& GetEnclosedTraits(const Instances::fl_vec::Vector_String& o, const Instances::fl_vec::Vector_String*) {
    return o.GetTraits().GetVM().GetClassTraitsString();
}
static inline const ClassTraits::Traits& GetEnclosedTraits(const Instances::fl_vec::Vector_object&, const Instances::fl_vec::Vector_object* v) {
    return static_cast<const ClassTraits::fl_vec::Vector_object&>(v->GetTraits().Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All_2().GetClassTraits()).GetEnclosedClassTraits();
}

template <class ValueT>
template <class T>
void VectorBase<ValueT>::Map(SPtr<T>& result, const Value& callback, const Value& thisObject, T* currObj) {
    InstanceTraits::Traits& it = reinterpret_cast<InstanceTraits::Traits&>(currObj->GetTraits());
    T* v = new (it.Alloc()) T(it);
    result.Pick(v);

    if (callback.IsNullOrUndefined()) {
        return;
    }
    if (!callback.IsCallable()) {
        GetVM().ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
        return;
    }

    const Value _this = !thisObject.IsNullOrUndefined() ? thisObject : callback;
    const ClassTraits::Traits& ct = GetEnclosedTraits(*currObj, v);

    for (unsigned __int64 i = 0; i < GetArraySize(); ++i) {
        const Value argv[3] = { Value(ValueA[i]), Value(static_cast<unsigned long>(i)), Value(currObj) };
        Value res;

        GetVM().ExecuteUnsafe(callback, _this, res, 3, argv);

        if (GetVM().IsException()) {
            break;
        }

        Value coerced_result;
        if (!ct.Coerce(res, coerced_result)) {
            GetVM().ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
            return;
        }
        v->PushBack(coerced_result);
    }
}

template void VectorBase<double>::Map<Instances::fl_vec::Vector_double>(SPtr<Instances::fl_vec::Vector_double>&, const Value&, const Value&, Instances::fl_vec::Vector_double*);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Map_double
