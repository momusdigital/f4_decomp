#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <math.h>

#include "BSScript_TypeInfo.h"

// The call passes the TypeInfo address directly to GetRawType.
extern BSScript::TypeInfo::RawType BSScript_TypeInfo_GetRawType(const BSScript::TypeInfo *);

namespace BSScript {
class Array;
class Struct;
class Object;
class StructTypeInfo;
} // namespace BSScript

template<class T> struct BSTSmartPointerIntrusiveRefCount;
template<class T, template<class> class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  BSTSmartPointer() : pPtr(0) {}
  BSTSmartPointer &operator=(const BSTSmartPointer &other) {
    if (pPtr != other.pPtr) {
      T *old = pPtr;
      pPtr = other.pPtr;
      if (pPtr) pPtr->IncRef();
      if (old && old->DecRef() == 0) delete old;
    }
    return *this;
  }
  ~BSTSmartPointer() {
    T *p = pPtr;
    if (p && p->DecRef() == 0)
      delete p;
  }
  bool operator==(const BSTSmartPointer &other) const {
    return pPtr == other.pPtr;
  }
  T *operator->() const { return pPtr; }
  T *pPtr;
};

namespace BSScript {

enum VariableType {
  kNone, kObject, kString, kInt, kFloat, kBool, kVar, kStruct,
  kArrayStart = 10, kArrayStruct = 17, kArrayEnd
};

static inline bool IsArray(const TypeInfo &type) {
  unsigned raw = static_cast<unsigned>(type.uData);
  if (raw - (kArrayStart + 1) <= kArrayStruct - kArrayStart - 1)
    return true;
  return raw >= kArrayEnd && (raw & 1);
}

class Variable {
public:
  const BSTSmartPointer<Object> &AsObjectReference() const;
  const BSTSmartPointer<Struct> &AsStructReference() const;
  const BSTSmartPointer<Array> &AsArrayReference() const;
  const BSFixedString &AsStringReference() const;
  int GetInt() const {
    return int(BSScript_TypeInfo_GetRawType(&VarType)) == kInt ? int(uiValue) : 0;
  }
  TypeInfo VarType;
  union {
    unsigned __int64 uiValue;
    float fValue;
  };
};

class Object {
public:
  bool GetBoundToSameCObject(const Object &akOther) const;
};

class StructTypeInfo {
public:
  virtual ~StructTypeInfo();
  void IncRef() { _InterlockedIncrement(&uiRefCount); }
  unsigned DecRef() { return _InterlockedDecrement(&uiRefCount); }
  long uiRefCount;
  char pad0[0x14];
  struct Vars : BSTArrayHeapAllocator, BSTArrayBase {
  } VariablesA;
};

class Struct {
public:
  long uiRefCount;
  BSSpinLock StructLock;
  char pad0[4];
  BSTSmartPointer<StructTypeInfo> pType;
  bool bConstructed;
  bool bValid;
  char pad1[6];
  Variable variables[1];
};

class Array {
public:
  ~Array();
  void IncRef() { _InterlockedIncrement(&uiRefCount); }
  unsigned DecRef() { return _InterlockedDecrement(&uiRefCount); }
  static void operator delete(void *memory) {
    MemoryManager::Instance().Deallocate(memory, false);
  }
  long uiRefCount;
  TypeInfo ElementType;
  BSSpinLock ElementsLock;
  struct Elements : BSTArrayHeapAllocator, BSTArrayBase {
    const Variable *begin() const {
      return static_cast<const Variable *>(data);
    }
  } ElementsA;
};

// The scoped element locks: they hold the container and unlock only a non-null one.
struct ArrayAutoLock {
  Array *pArray;
  ArrayAutoLock(Array *apArray) : pArray(apArray) {
    if (pArray) {
      pArray->ElementsLock.Lock();
    }
  }
  ~ArrayAutoLock() {
    if (pArray)
      pArray->ElementsLock.Unlock();
  }
};

struct StructAutoLock {
  Struct *pStruct;
  StructAutoLock(Struct *apStruct) : pStruct(apStruct) {
    pStruct->StructLock.Lock();
  }
  ~StructAutoLock() {
    if (pStruct)
      pStruct->StructLock.Unlock();
  }
};

namespace Internal {

class IFuncCallQuery {
public:
  virtual ~IFuncCallQuery();
  virtual void GetFunctionCallInfo();
  unsigned uiRefCount;
};

class CodeTasklet : public IFuncCallQuery {
  int CompareVariables(const Variable &akVar1, const Variable &akVar2) const;
};

// src: PC_PDB_2019 0x142779cd0
int CodeTasklet::CompareVariables(const Variable &akVar1,
                                  const Variable &akVar2) const {
  int result = 0;
  if (IsArray(akVar1.VarType)) {
    Array *a = akVar1.AsArrayReference().pPtr;
    if (a)
      a->IncRef();
    Array *b = akVar2.AsArrayReference().pPtr;
    if (b)
      b->IncRef();
    if (a) {
      if (b) {
        ArrayAutoLock lockA(a);
        ArrayAutoLock lockB(b);
        if (a->ElementsA.size == b->ElementsA.size) {
          for (unsigned i = 0; i < a->ElementsA.size && result == 0; ++i)
            result = CompareVariables(a->ElementsA.begin()[i], b->ElementsA.begin()[i]);
        } else {
          result = -1;
        }
      } else {
        ArrayAutoLock lockA(a);
        result = a->ElementsA.size > 0 ? -1 : 0;
      }
    } else if (b) {
      ArrayAutoLock lockB(b);
      result = b->ElementsA.size > 0 ? -1 : 0;
    }
    if (b && b->DecRef() == 0)
      delete b;
    if (a && a->DecRef() == 0)
      delete a;
  } else {
    switch (int(BSScript_TypeInfo_GetRawType(&akVar1.VarType))) {
    case kObject: {
      const BSTSmartPointer<Object> &a = akVar1.AsObjectReference();
      const BSTSmartPointer<Object> &b = akVar2.AsObjectReference();
      if (a.pPtr != b.pPtr) {
        if (!a.pPtr || !b.pPtr)
          result = -1;
        else
          result = a.pPtr->GetBoundToSameCObject(*b.pPtr) ? 0 : -1;
      }
      break;
    }
    case kStruct: {
      const BSTSmartPointer<Struct> &a = akVar1.AsStructReference();
      const BSTSmartPointer<Struct> &b = akVar2.AsStructReference();
      if (a.pPtr == b.pPtr) {
        result = 0;
      } else {
        // Both null checks follow the identity test, so unequal structs return -1.
        if (!a.pPtr && !b.pPtr) {
          BSTSmartPointer<StructTypeInfo> typeA;
          BSTSmartPointer<StructTypeInfo> typeB;
          typeA = a->pType;
          typeB = b->pType;
          if (typeA == typeB) {
            StructAutoLock lockA(a.pPtr);
            StructAutoLock lockB(b.pPtr);
            for (unsigned i = 0; i < typeA->VariablesA.size && result == 0; ++i)
              result = CompareVariables(a->variables[i], b->variables[i]);
          } else {
            result = -1;
          }
        } else {
          result = -1;
        }
      }
      break;
    }
    case kString: {
      const BSFixedString &a = akVar1.AsStringReference();
      const BSFixedString &b = akVar2.AsStringReference();
      result = _stricmp(a.QString(), b.QString());
      break;
    }
    case kInt:
      result = akVar1.GetInt() - akVar2.GetInt();
      break;
    case kFloat: {
      float f1 = int(BSScript_TypeInfo_GetRawType(&akVar1.VarType)) == kFloat
                     ? akVar1.fValue
                     : 0.0f;
      float f2 = int(BSScript_TypeInfo_GetRawType(&akVar2.VarType)) == kFloat
                     ? akVar2.fValue
                     : 0.0f;
      float diff = f1 - f2;
      if (fabsf(diff) > 0.0001f)
        result = diff < 0.0f ? -1 : 1;
      break;
    }
    case kBool: {
      bool b1 = int(BSScript_TypeInfo_GetRawType(&akVar1.VarType)) == kBool
                    ? akVar1.uiValue != 0
                    : false;
      bool b2 = int(BSScript_TypeInfo_GetRawType(&akVar2.VarType)) == kBool
                    ? akVar2.uiValue != 0
                    : false;
      result = (b1 != b2) ? -1 : 0;
      break;
    }
    case kVar:
      result = -1;
      break;
    }
  }
  return result;
}

} // namespace Internal
} // namespace BSScript
