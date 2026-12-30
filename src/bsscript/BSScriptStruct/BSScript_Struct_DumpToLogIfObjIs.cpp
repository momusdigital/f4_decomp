#include <functional>
#include "MemoryManager.h"

#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSScript_TypeInfo.h"
#include "BSScript_ErrorLogger.h"
#include "BSTArray_inst.h"
#include "types/ScrapHeap.h"

template <class T> class BSTThreadScrapSTLAllocator : public std::allocator<T> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
  BSTThreadScrapSTLAllocator() {}
  template <class U>
  BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U> &) {}
  ~BSTThreadScrapSTLAllocator() {}
  T *allocate(size_t count) {
    return static_cast<T *>(
        MemoryManager::Instance().GetThreadScrapHeap()->Allocate(
            count * sizeof(T), __alignof(T)));
  }
  void deallocate(T *memory, size_t) {
    MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(memory);
  }
};
template <>
class BSTThreadScrapSTLAllocator<void> : public std::allocator<void> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
};

template <class F> class BSTThreadScrapFunction : public std::function<F> {
public:
  template <class C>
  BSTThreadScrapFunction(const C &callable)
      : std::function<F>(std::allocator_arg, BSTThreadScrapSTLAllocator<void>(),
                         callable) {}
};

namespace BSScript {
class Object;
class ObjectTypeInfo;
class StructTypeInfo {
public:
    void *complexTypeMethods;
    unsigned int uiRefCount;
    BSFixedString sName;
    ObjectTypeInfo *pContainingObjTypeInfo;
    class StructVar;
    BSTArray<StructVar, BSTArrayHeapAllocator> VariablesA;
};

typedef BSTThreadScrapFunction<bool(const Object &)> ObjectPredicate;
typedef BSTThreadScrapFunction<void(BSFixedString &)> NameGenerator;

class Variable {
public:
    TypeInfo VarType;
    unsigned __int64 uiValue;
    void DumpToLogIfObjIs(ErrorLogger &arLogger, const ObjectPredicate &aPredicate,
                          const NameGenerator &aNameGenerator) const;
};

class Struct : public BSIntrusiveRefCounted {
    mutable BSSpinLock StructLock;
    StructTypeInfo *pType;
    bool bConstructed, bValid;
    void DumpToLogIfObjIs(ErrorLogger &arLogger, const ObjectPredicate &aPredicate,
                          const NameGenerator &aNameGenerator) const;
};
}

struct FieldDescription {
    const BSScript::Struct *object;
    unsigned int &index;
    const BSScript::NameGenerator &parent;
    void operator()(BSFixedString &name) const;
};

extern const char std_Func_impl_vftable_lambda_7f4e4e03;
template <class Base, const char *Table> struct StoredVtable : Base {
  __forceinline StoredVtable() {
    *reinterpret_cast<const char **>(this) = Table;
  }
};

template <>
class __declspec(novtable) std::_Func_impl<
    std::_Callable_obj<FieldDescription>, BSTThreadScrapSTLAllocator<void>,
    void, BSFixedString &>
    : public StoredVtable<std::_Func_base<void, BSFixedString &>,
                          &std_Func_impl_vftable_lambda_7f4e4e03> {
public:
  typedef BSTThreadScrapSTLAllocator<_Func_impl> _Myalty;
  template <class Other>
  _Func_impl(Other &&value, const _Myalty &allocator = _Myalty())
      : _Callee(std::forward<Other>(value)), _Myal(allocator) {}
  virtual std::_Func_base<void, BSFixedString &> *_Copy(void *);
  virtual std::_Func_base<void, BSFixedString &> *_Move(void *);
  virtual void _Do_call(BSFixedString &);
  virtual const type_info &_Target_type() const;
  virtual void _Delete_this(bool);

private:
  virtual const void *_Get() const;
  std::_Callable_obj<FieldDescription> _Callee;
  _Myalty _Myal;
};

// src: PC_PDB_2019 0x14271c7a0
void BSScript::Struct::DumpToLogIfObjIs(ErrorLogger &arLogger,
                                        const ObjectPredicate &aPredicate,
                                        const NameGenerator &aNameGenerator) const {
    unsigned int curVar = 0;
    FieldDescription describe = {this, curVar, aNameGenerator};
    BSAutoLock<BSSpinLock> lock(StructLock);
    unsigned int count = pType->VariablesA.size;
    for (; curVar < count; ++curVar) {
        reinterpret_cast<const Variable *>(this + 1)[curVar].DumpToLogIfObjIs(
            arLogger, aPredicate, describe);
    }
}
