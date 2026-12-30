#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <functional>
#include <memory>
#include "shared/HandleManager.h"
#include "types/ScrapHeap.h"

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
class ExtraDataList {
public:
  void GetUniqueID(unsigned short &, unsigned &) const throw();
  RefHandle GetOriginalReferenceHandle() const throw();
};
class TESBoundObject;
struct IVirtualMachine {
  virtual ~IVirtualMachine();
  long uiRefCount;
};
struct VMPtr {
  IVirtualMachine *ptr;
};
namespace BSContainer {
enum ForEachResult { Stop, Continue };
}
struct PrintStack;
class BGSInventoryItem {
public:
  class Stack {
  public:
    void *refCountVtable;
    unsigned refCount;
    Stack *spNextStack;
    ExtraDataList *spExtra;
  };
  TESBoundObject *pObject;
  Stack *spStackData;
  template <class Visitor>
  BSContainer::ForEachResult ForEachStack(const Visitor &arFunctor) const throw();
};

struct PrintStack {
  const BGSInventoryItem *item;
  void *console;
  VMPtr *vm;
  const char *filter;
  BSContainer::ForEachResult operator()(BGSInventoryItem::Stack &stack, unsigned index) const
      throw();
};
struct PrintStackHeader {
  void operator()() const;
  bool *printed;
  const BGSInventoryItem::Stack *stack;
  const BGSInventoryItem *item;
};
struct HeaderReference {
  const PrintStackHeader *header;
};
extern void *std_Func_impl_vftable_lambda_8698aa50[];
extern void *PrintPapyrusObjectsOnAliasToConsole_vftable[];
extern void *TESObjectREFRDef_IAliasFunctor_vftable[];
template <class T> struct BSTThreadScrapSTLAllocator : public std::allocator<T> {
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
  void deallocate(T *memory, size_t count);
  BSTThreadScrapSTLAllocator() {}
  template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U> &) {}
  ~BSTThreadScrapSTLAllocator() {}
  T *allocate(size_t count) const {
    return static_cast<T *>(
        MemoryManager::Instance().GetThreadScrapHeap()->Allocate(sizeof(T) * count, __alignof(T)));
  }
};
template <> struct BSTThreadScrapSTLAllocator<void> : public std::allocator<void> {
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
  BSTThreadScrapSTLAllocator() {}
  template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U> &) {}
  ~BSTThreadScrapSTLAllocator() {}
};
extern void TESScriptFunctions_Console_lambda_8698aa50_operator_call(const PrintStackHeader *);
inline void PrintStackHeader::operator()() const { TESScriptFunctions_Console_lambda_8698aa50_operator_call(this); }
namespace std {
template <>
class __declspec(novtable)
_Func_impl<_Callable_obj<PrintStackHeader>, BSTThreadScrapSTLAllocator<void>, void>
    : public _Func_base<void> {
  typedef BSTThreadScrapSTLAllocator<_Func_impl> Allocator;
  PrintStackHeader header;
  Allocator allocator;

public:
  _Func_impl(const PrintStackHeader &capture, const Allocator &alloc = Allocator())
      : header(capture), allocator(alloc) {
    *reinterpret_cast<void ***>(this) = std_Func_impl_vftable_lambda_8698aa50;
  }
  _Func_base<void> *_Copy(void *);
  _Func_base<void> *_Move(void *);
  void _Do_call();
  const type_info &_Target_type() const;
  void _Delete_this(bool);
  const void *_Get() const;
};
}
struct PrinterBase {
  void **vtable;
  PrinterBase() : vtable(PrintPapyrusObjectsOnAliasToConsole_vftable) {}
  ~PrinterBase() { vtable = TESObjectREFRDef_IAliasFunctor_vftable; }
};
struct AliasPrinter : PrinterBase {
  std::function<void()> callback;
  VMPtr vm;
  const char *filter;
  AliasPrinter(const VMPtr &source, const char *name, const PrintStackHeader &header)
      : callback(std::allocator_arg, BSTThreadScrapSTLAllocator<void>(), header) {
    vm.ptr = source.ptr;
    if (source.ptr)
      _InterlockedIncrement(&source.ptr->uiRefCount);
    filter = name;
  }
  ~AliasPrinter() throw() {
    IVirtualMachine *owner = vm.ptr;
    if (owner && !_InterlockedDecrement(&owner->uiRefCount))
      delete owner;
  }
};
extern uint64_t GameScript_HandlePolicy_GetHandleForInventoryID(unsigned short, unsigned) throw();
extern void PrintPapyrusValues_lambda_81934d21(uint64_t, VMPtr *, const char *, const HeaderReference &) throw();
extern bool TESObjectREFR_HasAlias(const TESObjectREFR *) throw();
extern void TESObjectREFR_ForEachAlias(TESObjectREFR *, AliasPrinter *) throw();
template <class T> class NiPointer {
public:
  operator bool() const { return m_pObject != 0; }
  explicit NiPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle) throw();
  NiPointer() throw() : m_pObject(nullptr) {}
  ~NiPointer() throw() {
    if (m_pObject) {
      m_pObject->DecRefCount();
    }
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject) {
        apObject->IncRefCount();
      }
      m_pObject = apObject;
      if (pOld) {
        pOld->DecRefCount();
      }
    }
    return *this;
  }
  void reset() {
    if (m_pObject) {
      NiPointer previous;
      previous.m_pObject = m_pObject;
      m_pObject = nullptr;
    }
  }
  T *m_pObject;
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};


extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.m_pObject != nullptr;
}

template <class T>
inline NiPointer<T>::NiPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle) throw()
    : m_pObject(0) {
  BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, *this);
}
inline BSContainer::ForEachResult PrintStack::operator()(BGSInventoryItem::Stack &stack,
                                                         unsigned index) const throw() {
  bool printed = false;
  PrintStackHeader header = {&printed, &stack, item};
  unsigned short uniqueID = 0;
  unsigned baseID = 0;
  stack.spExtra->GetUniqueID(uniqueID, baseID);
  if (uniqueID) {
    uint64_t handle = GameScript_HandlePolicy_GetHandleForInventoryID(uniqueID, baseID);
    HeaderReference print = {&header};
    PrintPapyrusValues_lambda_81934d21(handle, vm, filter, print);
  }
  NiPointer<TESObjectREFR> original(stack.spExtra->GetOriginalReferenceHandle());
  if (original && TESObjectREFR_HasAlias(original.m_pObject)) {
    AliasPrinter printer(*vm, filter, header);
    TESObjectREFR_ForEachAlias(original.m_pObject, &printer);
  }
  return BSContainer::Continue;
}

// src: PC_PDB_2019 0x140540610
template <>
BSContainer::ForEachResult
BGSInventoryItem::ForEachStack<PrintStack>(const PrintStack &arFunctor) const throw() {
  unsigned index = 0;
  BSContainer::ForEachResult result = BSContainer::Continue;
  for (Stack *current = spStackData; result == BSContainer::Continue && current;
       current = current->spNextStack)
    result = arFunctor(*current, index++);
  return result;
}
