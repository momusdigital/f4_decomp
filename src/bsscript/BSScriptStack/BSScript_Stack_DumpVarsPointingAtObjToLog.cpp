#include <functional>
#include "MemoryManager.h"
#include "BSFixedString.h"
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
  BSTThreadScrapFunction(const C &callable) throw()
      : std::function<F>(std::allocator_arg, BSTThreadScrapSTLAllocator<void>(),
                         callable) {}
};

namespace BSScript {
class ErrorLogger;
class Stack;
class IFunction;
class ObjectTypeInfo;

class Object {
public:
  unsigned __int64 GetHandle() const;
};

class Variable {
public:
  unsigned __int64 VarType;
  unsigned __int64 uiValue;
  void DumpToLogIfObjIs(
      ErrorLogger &arLogger,
      const BSTThreadScrapFunction<bool(const Object &)> &aPredicate,
      const BSTThreadScrapFunction<void(BSFixedString &)> &aNameGenerator)
      const throw();
};

class StackFrame {
public:
  Stack &rkParent;
  StackFrame *pPreviousFrame;
  IFunction *pOwningFunction;
  ObjectTypeInfo *pOwningObjectType;
  unsigned int uiIP;
  Variable kSelf;
  unsigned int uiSize;
  bool bInstructionsValid;
};

class MemoryPage {
public:
  unsigned int uiPageSize;
  char *Begin() { return reinterpret_cast<char *>(this + 1); }
  bool Contains(const char *address) {
    return address >= Begin() && address < Begin() + uiPageSize;
  }
};

class Stack {
public:
  struct MemoryPageData {
    MemoryPage *pPage;
    unsigned int uiAvailableMemoryInBytes;
  };
  // BSTSmallArray<MemoryPageData, 3>: the top bit of the capacity word marks
  // the inline buffer.
  struct PageArray {
    unsigned int uiCapacity;
    union {
      MemoryPageData *pHeap;
      MemoryPageData Local[3];
    } Buffer;
    unsigned int uiSize;
    MemoryPageData &operator[](unsigned int index) {
      return (uiCapacity >> 31 ? Buffer.Local : Buffer.pHeap)[index];
    }
  };

  unsigned int uiRefCount;
  void *rkPolicy;
  void *pProfilePolicy;
  mutable PageArray kPages;
  unsigned int uiFrames;
  StackFrame *pTop;

  Variable &FrameVariable(const char *frame, unsigned int frameSize,
                          unsigned int index, unsigned int &page) const {
    unsigned int offset =
        static_cast<unsigned int>(
            frame - reinterpret_cast<char *>(kPages[page].pPage)) +
        (frameSize - sizeof(MemoryPage)) +
        index * static_cast<unsigned int>(sizeof(Variable));
    while (offset + sizeof(Variable) > kPages[page].pPage->uiPageSize) {
      unsigned int size = kPages[page].pPage->uiPageSize;
      unsigned int available = kPages[page].uiAvailableMemoryInBytes;
      offset += available - size;
      ++page;
    }
    return *reinterpret_cast<Variable *>(kPages[page].pPage->Begin() + offset);
  }

  void DumpVarsPointingAtObjToLog(const char *apLinePrefix,
                                  unsigned __int64 aObject,
                                  ErrorLogger &arLogger) const;
};
} // namespace BSScript

// The two callables are lambdas in the game. FrameDescription's body is the
// lambda operator() kept at 0x1427076c0.
class ObjectHandlePredicate {
public:
  unsigned __int64 handle;
  bool operator()(const BSScript::Object &object) const {
    return object.GetHandle() == handle;
  }
};
class FrameDescription {
public:
  const char *apLinePrefix;
  unsigned int &curFrameIndex;
  int &curVarIndex;
  BSScript::StackFrame *&pcurFrame;
  const BSScript::Stack *pStack;
  void BSScriptStack_lambda_299489c7_operator_call(BSFixedString &description) const;
  void operator()(BSFixedString &description) const {
    BSScriptStack_lambda_299489c7_operator_call(description);
  }
};

extern const char std_Func_impl_vftable_lambda_95c1f664;
extern const char std_Func_impl_vftable_lambda_299489c7;

// Q14: the game stores the std::_Func_impl vtables of its two lambda types.
// Their symbol names carry compiler-made lambda hashes that source cannot
// reproduce, so each implementation type is specialised without a compiler
// vtable and a force-inlined base stores the game's vtable by its address.
template <class Base, const char *Table> struct StoredVtable : Base {
  __forceinline StoredVtable() {
    *reinterpret_cast<const char **>(this) = Table;
  }
};

template <>
class __declspec(novtable) std::_Func_impl<
    std::_Callable_obj<ObjectHandlePredicate>, BSTThreadScrapSTLAllocator<void>,
    bool, const BSScript::Object &>
    : public StoredVtable<std::_Func_base<bool, const BSScript::Object &>,
                          &std_Func_impl_vftable_lambda_95c1f664> {
public:
  typedef BSTThreadScrapSTLAllocator<_Func_impl> _Myalty;
  template <class Other>
  _Func_impl(Other &&value, const _Myalty &allocator = _Myalty())
      : _Callee(std::forward<Other>(value)), _Myal(allocator) {}
  virtual std::_Func_base<bool, const BSScript::Object &> *_Copy(void *);
  virtual std::_Func_base<bool, const BSScript::Object &> *_Move(void *);
  virtual bool _Do_call(const BSScript::Object &);
  virtual const type_info &_Target_type() const;
  virtual void _Delete_this(bool);

private:
  virtual const void *_Get() const;
  std::_Callable_obj<ObjectHandlePredicate> _Callee;
  _Myalty _Myal;
};

template <>
class __declspec(novtable) std::_Func_impl<
    std::_Callable_obj<FrameDescription>, BSTThreadScrapSTLAllocator<void>,
    void, BSFixedString &>
    : public StoredVtable<std::_Func_base<void, BSFixedString &>,
                          &std_Func_impl_vftable_lambda_299489c7> {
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
  std::_Callable_obj<FrameDescription> _Callee;
  _Myalty _Myal;
};

// src: PC_PDB_2019 0x142705860
void BSScript::Stack::DumpVarsPointingAtObjToLog(const char *apLinePrefix,
                                                 unsigned __int64 aObject,
                                                 ErrorLogger &arLogger) const {
  unsigned int curFrameIndex = 0;
  int curVarIndex = 0;
  StackFrame *pcurFrame = pTop;
  FrameDescription describe = {apLinePrefix, curFrameIndex, curVarIndex,
                               pcurFrame, this};
  ObjectHandlePredicate matches = {aObject};
  for (; pcurFrame; ++curFrameIndex, pcurFrame = pcurFrame->pPreviousFrame) {
    curVarIndex = -1;
    pcurFrame->kSelf.DumpToLogIfObjIs(arLogger, matches, describe);
    int count = pcurFrame->uiSize;
    for (curVarIndex = 0; curVarIndex < count; ++curVarIndex) {
      const BSTThreadScrapFunction<void(BSFixedString &)> &nameGenerator =
          describe;
      const BSTThreadScrapFunction<bool(const Object &)> &predicate = matches;
      const char *address = reinterpret_cast<char *>(pcurFrame);
      Stack &parent = pcurFrame->rkParent;
      unsigned int page = 0;
      if (!(page < parent.kPages.uiSize &&
            parent.kPages[page].pPage->Contains(address))) {
        bool found = false;
        while (page < parent.kPages.uiSize && !found) {
          found = parent.kPages[page].pPage->Contains(address);
          if (!found)
            ++page;
        }
      }
      Variable &value = pcurFrame->rkParent.FrameVariable(
          address, sizeof(*pcurFrame), curVarIndex, page);
      value.DumpToLogIfObjIs(arLogger, predicate, nameGenerator);
    }
  }
}
