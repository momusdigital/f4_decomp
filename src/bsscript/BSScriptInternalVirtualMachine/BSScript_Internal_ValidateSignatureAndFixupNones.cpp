#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSScript_TypeInfo.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include <string.h>
#include <utility>

int FormatTextBuffer(char *, size_t, const char *, ...);

namespace BSScript {
class IComplexType : public BSIntrusiveRefCounted {
public:
  virtual ~IComplexType();
  virtual unsigned GetRawType() const = 0;
};

enum {
  kNone = 0,
  kObject = 1,
  kStruct = 7,
  kArrayStart = 10,
  kArrayObject = 11,
  kArrayStruct = 17,
  kArrayEnd = 18
};

// The low 32 bits hold the raw type. A complex type uses the whole pointer with
// the low bit marking arrays.
static inline unsigned RawTag(const TypeInfo &type) {
  return static_cast<unsigned>(type.uData);
}
static inline void SetType(TypeInfo &type, unsigned tag) {
  type.uData = 0;
  reinterpret_cast<unsigned &>(type.uData) = tag;
}
static inline bool IsArray(const TypeInfo &type) {
  const unsigned raw = static_cast<unsigned>(type.uData);
  return (raw - kArrayObject <= kArrayStruct - kArrayObject) ||
         (raw >= kArrayEnd && (type.uData & 1));
}
static __forceinline unsigned GetRawType(const TypeInfo &type) {
  unsigned result = RawTag(type);
  if (RawTag(type) >= kArrayEnd) {
    IComplexType *info = reinterpret_cast<IComplexType *>(
        IsArray(type) ? type.uData & ~uintptr_t(1) : type.uData);
    unsigned array = IsArray(type) ? 1u : 0u;
    result = info->GetRawType() + (array ? kArrayStart : 0u);
  }
  return result;
}

class Variable {
public:
  void Cleanup();
  ~Variable() { Cleanup(); }
  TypeInfo VarType;
  uintptr_t uiValue;
  Variable(const TypeInfo &t) : uiValue(0) { VarType = t; }
  void swap(Variable &rhs) {
    std::swap(VarType, rhs.VarType);
    std::swap(uiValue, rhs.uiValue);
  }
};
class IFunction : public BSIntrusiveRefCounted {
public:
  virtual ~IFunction();
  virtual const BSFixedString &GetName() const = 0;
  virtual const BSFixedString &GetObjectTypeName() const = 0;
  virtual const BSFixedString &GetStateName() const = 0;
  virtual TypeInfo GetReturnType() const = 0;
  virtual unsigned GetParamCount() const = 0;
  virtual void GetParam(unsigned, BSFixedString &, TypeInfo &) const = 0;
};
} // namespace BSScript

template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class Policy> class BSTSmartPointer {
public:
  T *ptr;
  T *operator->() const { return ptr; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
  T &operator[](unsigned index) {
    return static_cast<T *>(this->QBuffer())[index];
  }
};

extern __declspec(thread) unsigned etMemContextS;

struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned category) : previous(etMemContextS) {
    etMemContextS = category;
  }
  void restore() const { etMemContextS = previous; }
};
namespace BSScript {
namespace Internal {
namespace {
// src: PC_PDB_2019 0x14274b100
bool ValidateSignatureAndFixupNones(
    const BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>
        &apFunction,
    BSScrapArray<Variable> &arguments, char *apErrors, unsigned auiStringSize) {
  MemoryContext context(18);
  bool valid = true;
  // Only a caller-supplied buffer is cleared before appending diagnostics.
  char perrors[256];
  char serrorText[1024];
  if (apErrors)
    *apErrors = 0;
  else {
    apErrors = perrors;
    auiStringSize = sizeof(perrors);
  }
  unsigned count = apFunction->GetParamCount();
  if (count == arguments.size) {
    for (unsigned i = 0; i < count; ++i) {
      BSFixedString sargName;
      TypeInfo expected;
      SetType(expected, kNone);
      apFunction->GetParam(i, sargName, expected);

      const unsigned int argumentNumber = i + 1;
      if (arguments[i].VarType.uData != expected.uData) {
        if (GetRawType(arguments[i].VarType) == kNone) {
          unsigned kind = GetRawType(expected);
          if (kind == kObject || kind == kStruct || IsArray(expected)) {
            Variable typedNone(expected);
            typedNone.swap(arguments[i]);
          } else {
            FormatTextBuffer(serrorText, sizeof(serrorText),
                             "Passing NONE to non-object argument %u. ",
                             argumentNumber);
            strcat_s(apErrors, auiStringSize, serrorText);
          }
        } else {
          FormatTextBuffer(serrorText, sizeof(serrorText),
                           "Type mismatch for argument %u. ", argumentNumber);
          strcat_s(apErrors, auiStringSize, serrorText);
          valid = false;
        }
      }
    }
  } else {
    FormatTextBuffer(
        serrorText, sizeof(serrorText),
        "Incorrect number of arguments passed. Expected %u, got %u. ", count,
        arguments.size);
    strcat_s(apErrors, auiStringSize, serrorText);
    valid = false;
  }
  context.restore();
  return valid;
}
} // namespace
} // namespace Internal
} // namespace BSScript
