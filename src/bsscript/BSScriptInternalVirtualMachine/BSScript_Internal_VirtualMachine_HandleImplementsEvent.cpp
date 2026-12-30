#include "BSScript_IVirtualMachine.h"
#include <intrin.h>

template <class T, template <class> class Policy> class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  BSTSmartPointer(const BSTSmartPointer &other) : ptr(other.ptr) { acquire(ptr); }

  ~BSTSmartPointer() { release(ptr); }

  BSTSmartPointer &operator=(const BSTSmartPointer &other) {
    T *next = other.ptr;
    if (next != ptr) {
      T *old = ptr;
      ptr = next;
      acquire(next);
      release(old);
    }
    return *this;
  }

  BSTSmartPointer &operator=(T *next) {
    if (next != ptr) {
      T *old = ptr;
      acquire(next);
      ptr = next;
      release(old);
    }
    return *this;
  }

private:
  static void acquire(T *object) {
    if (object)
      _InterlockedIncrement(reinterpret_cast<long *>(&object->uiRefCount));
  }
  static void release(T *object) {
    if (object && _InterlockedDecrement(reinterpret_cast<long *>(&object->uiRefCount)) == 0)
      delete object;
  }
};

namespace BSScript {
class IFunction : public BSIntrusiveRefCounted {
public:
  virtual ~IFunction();
};
class IComplexType : public BSIntrusiveRefCounted {
public:
  virtual ~IComplexType();
};
typedef BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> TypePtr;
typedef BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> FunctionPtr;
class ObjectTypeInfo : public IComplexType {
public:
  BSFixedString sName;
  TypePtr pParentTypeInfo;
  bool GetStateFunction(const BSFixedString &asStateName, const BSFixedString &asFunctionName,
                        FunctionPtr &apFunc, bool abCheckValid) const;
};
class IMemoryPagePolicy;
struct IObjectHandlePolicy {
  virtual ~IObjectHandlePolicy();
  virtual bool HandleIsType(unsigned type, unsigned __int64 handle) const = 0;
  virtual bool GetHandleType(unsigned __int64 handle, unsigned &type) const = 0;
};

extern const BSFixedString sEmptyStateNameC_BSScriptInternalVirtualMachine;
extern const BSFixedString sBaseObjectNameC_BSScriptInternalVirtualMachine;

namespace Internal {
class VirtualMachine : public IVirtualMachine {
public:
  virtual bool HandleImplementsEvent(unsigned __int64 ahObject, const BSFixedString &asEventName) const;
  bool GetMethod(const TypePtr &apObjType, const BSFixedString &asMethodName, const BSFixedString &asState,
                 TypePtr &apFoundObjType, FunctionPtr &apMethod) const;
  __forceinline bool FindMethodInState(const TypePtr &apObjType, const BSFixedString &asMethodName,
                                       const BSFixedString &asState, TypePtr &apFoundObjType,
                                       FunctionPtr &apMethod) const {
    TypePtr type;
    if (apObjType.ptr)
      type = apObjType;
    bool found = false;
    while (type.ptr && !found) {
      type.ptr->GetStateFunction(asState, asMethodName, apMethod, true);
      if (apMethod.ptr) {
        apFoundObjType = type.ptr;
        found = true;
      } else {
        type = type.ptr->pParentTypeInfo;
      }
    }
    if (!found && asState.pData != sEmptyStateNameC_BSScriptInternalVirtualMachine.pData)
      found = GetMethod(apObjType, asMethodName, sEmptyStateNameC_BSScriptInternalVirtualMachine, apFoundObjType, apMethod);
    return found;
  }
  unsigned char interfacesAndEventSource[0x70];
  ErrorLogger &rkErrorLogger;
  IMemoryPagePolicy &rkMemoryPagePolicy;
  IObjectHandlePolicy &rkHandlePolicy;
};

// src: PC_PDB_2019 0x142735650
bool VirtualMachine::HandleImplementsEvent(unsigned __int64 ahObject,
                                           const BSFixedString &asEventName) const {
  bool found;
  unsigned uitypeID = 0;
  TypePtr pnativeType;
  if (rkHandlePolicy.GetHandleType(ahObject, uitypeID) && GetScriptObjectTypeNoLoad(uitypeID, pnativeType) &&
      pnativeType.ptr) {
    TypePtr ptypeFunctionIsOn;
    FunctionPtr pfunction;
    found = FindMethodInState(pnativeType, asEventName, sEmptyStateNameC_BSScriptInternalVirtualMachine, ptypeFunctionIsOn, pfunction);
    found = found && pfunction.ptr && ptypeFunctionIsOn.ptr->sName.pData != sBaseObjectNameC_BSScriptInternalVirtualMachine.pData;
  } else {
    found = false;
  }
  return found;
}
}
}
