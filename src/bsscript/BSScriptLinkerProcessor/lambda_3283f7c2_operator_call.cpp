#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSScript_ErrorLogger.h"
#include "BSScript_ICachedErrorMessage.h"
#include "BSScript_TypeInfo.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include "enums/BSContainer.h"

extern __declspec(thread) unsigned etMemContextS;
extern unsigned BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern const char str_empty[];
extern const BSFixedString sPropertyAutoArg1C;
extern const void *BSScript_Internal_NativeFunctionStub_vftable[];
extern const void *BSScript_IFunction_vftable[];
extern const void *BSScript_Internal_CachedErrorMessageImpl_lambda_e0106635_vftable[];
extern const void *BSScript_Internal_CachedErrorMessageImpl_lambda_d33580e7_vftable[];
extern void atexit_BSFixedString_QEmptyString_empty();
extern bool BSScript_LinkerProcessor_FunctionSignaturesMatch(void *, const void *, const void *);
extern void BSScript_PropertyTypeInfo_GetGetFunction(const void *, void *);
extern void BSScript_PropertyTypeInfo_GetSetFunction(const void *, void *);
extern void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void *, const void *, int);

static __forceinline const BSFixedString &EmptyString() {
  if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
    BSFixedString_QEmptyString_local_static_guard |= 1;
    new (&BSFixedString_QEmptyString_empty) BSFixedString(str_empty);
    atexit(atexit_BSFixedString_QEmptyString_empty);
  }
  return BSFixedString_QEmptyString_empty;
}

extern void BSScript_Internal_VDescTable_ctor_uint(void *, unsigned short, unsigned short);
namespace BSScript {
namespace Internal {
struct VDescEntry {
  BSFixedString name;
  TypeInfo type;
};
class VDescTable {
public:
  VDescTable();
  // This overload uses the entry-table constructor shared by both descriptor
  // types.
  __forceinline VDescTable(unsigned short params, unsigned short locals) {
    BSScript_Internal_VDescTable_ctor_uint(this, params, locals);
  }
  ~VDescTable();
  void Adopt(VDescTable &);
  VDescEntry *pEntries;
  unsigned short usParamCount;
  unsigned short usTotalEntries;
};
union ReturnType {
  TypeInfo value;
  void *complex;
  TypeInfo::RawType rawType;
  explicit ReturnType(TypeInfo::RawType raw) {
    complex = 0;
    rawType = raw;
  }
};
struct FunctionDescriptor {
  BSFixedString sName, sObjName, sStateName;
  ReturnType kRetType;
  VDescTable kDescTable;
  bool bStatic;
  unsigned uiUserFlags;
  BSFixedString sDocString;
  __forceinline ~FunctionDescriptor() {}
  __forceinline FunctionDescriptor()
      : kRetType(TypeInfo::RawType(0)), bStatic(false), uiUserFlags(0),
        sDocString(EmptyString()) {}
};
struct FunctionBase {
  const void **methods;
  unsigned refCount;
  FunctionBase() : methods(BSScript_Internal_NativeFunctionStub_vftable), refCount(0) {}
  ~FunctionBase() { methods = BSScript_IFunction_vftable; }
};
struct NativeFunctionStub : FunctionBase {
  BSFixedString sName, sObjName, sStateName;
  TypeInfo kRetType;
  VDescTable kDescTable;
  bool bStatic, bCallableFromTasklets;
  unsigned uiUserFlags;
  BSFixedString sDocString;
  __forceinline ~NativeFunctionStub() {}
  __forceinline NativeFunctionStub(FunctionDescriptor &source)
      : sName(source.sName), sObjName(source.sObjName),
        sStateName(source.sStateName), kRetType(source.kRetType.value),
        bStatic(source.bStatic), bCallableFromTasklets(false),
        uiUserFlags(source.uiUserFlags), sDocString(source.sDocString) {
    kDescTable.Adopt(source.kDescTable);
  }
};
} // namespace Internal
struct PropertyTypeInfo {
  BSFixedString sParentObjName, sPropertyName;
  TypeInfo kType;
  unsigned ePermissions;
  void *kGetFunction;
  void *kSetFunction;
  unsigned uiAutoVarIndex;
};
struct IFunction : BSIntrusiveRefCounted {
  virtual ~IFunction();
};
struct FunctionPtr {
  IFunction *ptr;
  __forceinline FunctionPtr() : ptr(0) {}
  __forceinline ~FunctionPtr() {
    IFunction *function = ptr;
    if (function &&
        !_InterlockedDecrement(reinterpret_cast<long *>(&function->uiRefCount)))
      delete function;
  }
};
class LinkerProcessor {
public:
  void *methods;
  void *pVM;
  ErrorLogger *rErrorHandler;
};
struct PropertyErrorContext {
  const BSFixedString *property;
  const BSFixedString *owner;
};
template <const void **Table>
struct __declspec(novtable) PropertyError : ICachedErrorMessage {
  const PropertyErrorContext *Message;
  BSFixedString sCachedValue;
  struct MessageBinding {
    static __forceinline const PropertyErrorContext *
    Bind(PropertyError *message, const PropertyErrorContext &context) {
      *reinterpret_cast<const void ***>(message) = Table;
      return &context;
    }
  };
  __forceinline PropertyError(const PropertyErrorContext &context)
      : Message(MessageBinding::Bind(this, context)) {}
  virtual void GetErrorMsg(BSFixedString &) const;
};
struct PropertyCheck {
  LinkerProcessor *linker;
  const BSFixedString *owner;
  bool *success;
  template <const void **Table>
  __forceinline void Report(const BSFixedString &name) {
    PropertyErrorContext context = {&name, owner};
    ErrorLogger *logger = linker->rErrorHandler;
    {
      PropertyError<Table> error(context);
      BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &error, 2);
    }
    *success = false;
  }
};
} // namespace BSScript
struct AllocationContext {
  unsigned previous;
  AllocationContext(unsigned current) : previous(etMemContextS) {
    etMemContextS = current;
  }
  ~AllocationContext() { etMemContextS = previous; }
};
using namespace BSScript;
int BSScriptLinkerProcessor_lambda_3283f7c2_operator_call(PropertyCheck *check, const BSFixedString &asName,
                  const PropertyTypeInfo &property) {
  AllocationContext context(0x15);
  if (property.uiAutoVarIndex == ~0u) {
    if (property.ePermissions == 1 || property.ePermissions == 3) {
      Internal::FunctionDescriptor funcCreationParams;
      funcCreationParams.kRetType.value = property.kType;
      Internal::NativeFunctionStub getter(funcCreationParams);
      FunctionPtr psetFunc;
      BSScript_PropertyTypeInfo_GetGetFunction(&property, &psetFunc);
      if (!BSScript_LinkerProcessor_FunctionSignaturesMatch(check->linker, &getter, psetFunc.ptr))
        check->Report<BSScript_Internal_CachedErrorMessageImpl_lambda_e0106635_vftable>(asName);
    }
    if (property.ePermissions == 2 || property.ePermissions == 3) {
      Internal::FunctionDescriptor funcCreationParams;
      Internal::VDescTable descTable(1, 0);
      descTable.pEntries[0].name = sPropertyAutoArg1C;
      descTable.pEntries[0].type = property.kType;
      funcCreationParams.kDescTable.Adopt(descTable);
      Internal::NativeFunctionStub setter(funcCreationParams);
      FunctionPtr psetFunc;
      BSScript_PropertyTypeInfo_GetSetFunction(&property, &psetFunc);
      if (!BSScript_LinkerProcessor_FunctionSignaturesMatch(check->linker, &setter, psetFunc.ptr))
        check->Report<BSScript_Internal_CachedErrorMessageImpl_lambda_d33580e7_vftable>(asName);
    }
  }
  return BSContainer::Continue;
}
