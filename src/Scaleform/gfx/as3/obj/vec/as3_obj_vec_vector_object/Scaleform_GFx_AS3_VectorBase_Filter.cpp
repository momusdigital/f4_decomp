#include "f4_common.h"
#include <new>
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void *);
extern void Scaleform_GFx_AS3_Value_ReleaseWeakRef(void *);
extern void Scaleform_GFx_AS3_Value_ReleaseInternal(void *);
extern void Scaleform_GFx_AS3_Value_ctor_Object(void *, void *);
extern void Scaleform_GFx_AS3_VM_ExecuteInternalUnsafe(void *, const void *, const void *, void *, unsigned,
                          void *, bool);
extern void Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_PushBack(void *, void *);
extern void Scaleform_GFx_ASStringNode_ReleaseNode(void *);
extern char Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_vftable[], Scaleform_GFx_AS3_VectorBase_vftable[];
namespace Scaleform {
namespace GFx {
struct ASStringNode {
  char state[24];
  unsigned refs;
};
namespace AS3 {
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
class Vector_String;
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
  Value(Scaleform::GFx::ASStringNode *node);
  Value(unsigned i) : flags(3), bonus(0) { data.index = i; }
  Value(Instances::fl_vec::Vector_String &obj) { Scaleform_GFx_AS3_Value_ctor_Object(this, &obj); }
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
    methods = Scaleform_GFx_AS3_VectorBase_vftable;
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
class Vector_String : public fl::Object {
public:
  VectorBase<Scaleform::GFx::ASStringNode *> V;
  Vector_String(InstanceTraits::Traits &t) : fl::Object(t) {
    vtable = Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_vftable;
    V.Init(t);
  }
};
} // namespace fl_vec
} // namespace Instances
typedef Instances::fl_vec::Vector_String CurrentVector;
// Filters a string vector using the supplied callback.
template <>
template <>
void VectorBase<Scaleform::GFx::ASStringNode *>::Filter<CurrentVector>(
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
      Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_PushBack(out, Get(i));
    }
  }
}
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
