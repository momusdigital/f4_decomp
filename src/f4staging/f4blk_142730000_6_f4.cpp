// src/f4staging/f4blk_142730000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1427369d0
namespace f4m_1427369d0 {
typedef unsigned __int64 Handle;
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class P = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  BSTSmartPointer(const BSTSmartPointer &r) : ptr(r.ptr) {
    if (r.ptr)
      r.ptr->IncRef();
  }
  ~BSTSmartPointer() {
    T *p = ptr;
    if (p && p->DecRef() == 0)
      delete p;
  }
  explicit BSTSmartPointer(T *p) : ptr(0) {
    if (p) {
      ptr = p;
      p->IncRef();
    }
  }
  void Set(T *p) {
    T *old = ptr;
    if (p != old) {
      if (p)
        p->IncRef();
      ptr = p;
      if (old && old->DecRef() == 0)
        delete old;
    }
  }
};
template <class T> class BSTThreadScrapFunction;
template <class T> class BSScrapArray;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *, unsigned *),
    FUN_141b0f2e0(void *, void *, bool);
extern __declspec(thread) unsigned DAT_146a8c9c0;
namespace BSScript {
class Variable;
class RefObject {
public:
  virtual ~RefObject();
  volatile long refCount;
  void IncRef() { _InterlockedIncrement(&refCount); }
  long DecRef() { return _InterlockedDecrement(&refCount); }
};
class IStackCallbackFunctor : public RefObject {
public:
  virtual void slot1();
  virtual void slot2();
  virtual void StartMultiDispatch();
  virtual void EndMultiDispatch();
};
class ObjectTypeInfo : public RefObject {
public:
  BSFixedString sName;
};
class Object {
public:
  unsigned __int64 flags;
  BSTSmartPointer<ObjectTypeInfo> pType;
  BSTSmartPointer<ObjectTypeInfo> GetType() const {
    return BSTSmartPointer<ObjectTypeInfo>(pType.ptr);
  }
  void IncRef();
  unsigned DecRef();
  Handle GetHandle() const;
  ~Object();
  static void operator delete(void *p) {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(DAT_1438cc980, p, false);
  }
};
class BoundScript {
public:
  Handle binding;
  BSFixedString sType;
  unsigned eDiffType : 3;
  unsigned uiPropertyCount : 29;
};
typedef BSTThreadScrapFunction<bool(BSScrapArray<Variable> &)> Arguments;
typedef BSTSmartPointer<IStackCallbackFunctor> Callback;
typedef BSTSmartPointer<Object> ObjectPtr;
class IVMObjectBindInterface {
public:
  virtual void unused0();
  virtual void unused1();
  virtual bool TypeCanBeBound(const BSFixedString &, Handle);
  virtual void BindObject(const ObjectPtr &, Handle, bool);
  virtual void unused4();
  virtual void unused5();
  virtual void unused6();
  virtual void unused7();
  virtual void unused8();
  virtual bool CreateObject(const BSFixedString &, unsigned, ObjectPtr &);
};
class ObjectBindPolicy {
public:
  virtual void u0();
  virtual void u1();
  virtual void u2();
  virtual void u3();
  virtual void u4();
  virtual void u5();
  virtual void u6();
  virtual void u7();
  virtual void u8();
  virtual void u9();
  virtual void u10();
  virtual void u11();
  virtual void u12();
  virtual void ResolveProperties(Handle, const ObjectPtr &,
                                 const BSTSmartPointer<BoundScript> &, bool);
};
class IVirtualMachine {
public:
  virtual ~IVirtualMachine();
  void *interfaceState;
};
namespace Internal {
class VirtualMachine : public IVirtualMachine, public IVMObjectBindInterface {
public:
  char interfaces[128];
  ObjectBindPolicy &rkObjectBindPolicy;
  char vmState[0xbf90 - 0xa0];
  BSSpinLock kQueuedUnbindLock;
  struct QueuedUnbindRefs {
    ObjectPtr object;
    unsigned count;
    QueuedUnbindRefs(const ObjectPtr &p) : object(p), count(1) {}
    QueuedUnbindRefs(const QueuedUnbindRefs &r)
        : object(r.object), count(r.count) {}
  };
  struct IteratorBase {
    ~IteratorBase() {}
  };
  struct Iterator : IteratorBase {
    QueuedUnbindRefs *p;
    explicit Iterator(QueuedUnbindRefs *v) : p(v) {}
    bool operator!=(const Iterator &r) const { return p != r.p; }
    void operator++() { ++p; }
    QueuedUnbindRefs &operator*() const { return *p; }
  };
  struct MemoryContext {
    unsigned saved;
    explicit MemoryContext(unsigned context) : saved(DAT_146a8c9c0) {
      DAT_146a8c9c0 = context;
    }
    ~MemoryContext() { DAT_146a8c9c0 = saved; }
  };
  struct Queue : BSTArrayHeapAllocator, BSTArrayBase {
    Iterator begin() {
      return Iterator(size ? static_cast<QueuedUnbindRefs *>(data) : 0);
    }
    Iterator end() {
      return Iterator(!size ? 0 : static_cast<QueuedUnbindRefs *>(data) + size);
    }
    void Append(const QueuedUnbindRefs &item) {
      BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> alloc(this);
      unsigned n = AddUninitialized(alloc, capacity, sizeof(item));
      new (static_cast<QueuedUnbindRefs *>(data) + n) QueuedUnbindRefs(item);
    }
  } kQueuedUnbinds;

private:
  bool DispatchMethodCallImpl(const ObjectPtr &, const BSFixedString &,
                              const Arguments &, const Callback &, bool);

public:
  virtual bool DispatchUnboundMethodCall(Handle,
                                         const BSTSmartPointer<BoundScript> &,
                                         const BSFixedString &,
                                         const Arguments &, const Callback &);
};
struct AutoMultiDispatchCallback {
  Callback callback;
  AutoMultiDispatchCallback(const Callback &c) : callback(c) {
    if (callback.ptr)
      callback.ptr->StartMultiDispatch();
  }
  ~AutoMultiDispatchCallback() {
    if (callback.ptr)
      callback.ptr->EndMultiDispatch();
  }
};
// src: PC_PDB_2019 0x1427369d0
bool VirtualMachine::DispatchUnboundMethodCall(
    Handle aCObjHandle, const BSTSmartPointer<BoundScript> &aspScript,
    const BSFixedString &aFuncName, const Arguments &aArguments,
    const Callback &aspCallback) {
  bool success = false;
  AutoMultiDispatchCallback autoDispatch(aspCallback);
  if (TypeCanBeBound(aspScript.ptr->sType, aCObjHandle)) {
    ObjectPtr spnewObj;
    {
      BSAutoLock<BSSpinLock> guard(kQueuedUnbindLock);
      for (auto &entry : kQueuedUnbinds) {
        if (entry.object.ptr && entry.object.ptr->GetHandle() == aCObjHandle) {
          BSTSmartPointer<ObjectTypeInfo> type = entry.object.ptr->GetType();
          if (type.ptr->sName.pData == aspScript.ptr->sType.pData) {
            spnewObj.Set(entry.object.ptr);
            ++entry.count;
            break;
          }
        }
      }
      if (!spnewObj.ptr &&
          CreateObject(aspScript.ptr->sType, aspScript.ptr->uiPropertyCount,
                       spnewObj)) {
        BindObject(spnewObj, aCObjHandle, true);
        rkObjectBindPolicy.ResolveProperties(aCObjHandle, spnewObj, aspScript,
                                             false);
        MemoryContext context(22);
        kQueuedUnbinds.Append(QueuedUnbindRefs(spnewObj));
      }
    }
    if (spnewObj.ptr)
      success = DispatchMethodCallImpl(spnewObj, aFuncName, aArguments,
                                       aspCallback, true);
  }
  return success;
}
} // namespace Internal
} // namespace BSScript
}   // namespace f4m_1427369d0
