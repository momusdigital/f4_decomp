// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "BSScrapArray.h"
#include "BSScript_IVirtualMachine.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>

class ConsoleLog {
public:
  void PrintLine(const char *, ...);
};
extern ConsoleLog *BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern const char str_s_2[], str_Script_state_s[], str_No_matching_auto_properties[], str_No_auto_properties[];
extern const char str_Variables[], str_No_variables[];

namespace BSScript {
class PropertyGroupInfo : public BSIntrusiveRefCounted {
public:
  BSFixedString sGroupName;
  BSFixedString sDocString;
  unsigned uiUserFlags;
  BSTArray<BSFixedString, BSTArrayHeapAllocator> kPropertyNames;
  ~PropertyGroupInfo();
};

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
  virtual ~ObjectTypeInfo();
  BSFixedString sName;
  ObjectTypeInfo *pParentTypeInfo;
  BSFixedString sDocString;
  BSTArray<PropertyGroupInfo *, BSTArrayHeapAllocator> kPropertyGroups;
  unsigned eLinkedValid : 2;
  unsigned bConst : 1;
  unsigned uiUserFlagCount : 5;
  unsigned uiVariableCount : 10;
  unsigned uiVariableUserFlagCount : 6;
  unsigned uiInitialValueCount : 10;
  unsigned uiPropertyCount : 10;
  unsigned uiStaticFunctionCount : 9;
  unsigned uiEmptyStateMemberFunctionCount : 11;
  unsigned uiNamedStateCount : 7;
  unsigned uiInitialState : 7;
  void *pData;
};

class Object {
public:
  unsigned bConstructed : 1;
  unsigned bInitialized : 1;
  unsigned bValid : 1;
  unsigned uiRemainingPropsToInit : 29;
  ObjectTypeInfo *pType;
  BSFixedString sCurrentState;
  void IncRef();
  unsigned DecRef();
  ~Object();
};
}

using BSScript::Object;
using BSScript::ObjectTypeInfo;
using BSScript::PropertyGroupInfo;
typedef BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> VMPtr;

struct TypePtr {
  ObjectTypeInfo *p;
  explicit TypePtr(ObjectTypeInfo *type) : p(0) {
    if (type) {
      _InterlockedIncrement(reinterpret_cast<long *>(&type->uiRefCount));
      p = type;
    }
  }
  __forceinline ~TypePtr() {
    ObjectTypeInfo *type = p;
    if (type && !type->DecRef())
      delete type;
  }
};

struct GroupPtr {
  PropertyGroupInfo *p;
  GroupPtr() : p(0) {}
  __forceinline ~GroupPtr() {
    PropertyGroupInfo *group = p;
    if (group && !group->DecRef()) {
      group->~PropertyGroupInfo();
      MemoryManager::Instance().Deallocate(group, false);
    }
  }
};
struct ObjectPtr {
  Object *p;
  explicit ObjectPtr(Object *obj) : p(obj) {
    if (p)
      p->IncRef();
  }
  __forceinline ~ObjectPtr() {
    Object *obj = p;
    if (obj && !obj->DecRef()) {
      obj->~Object();
      MemoryManager::Instance().Deallocate(obj, false);
    }
  }
};
template <class T, class A> struct LocalArray : BSTArray<T, A> {
  __forceinline ~LocalArray() {
    T *it = static_cast<T *>(this->data);
    if (it) {
      unsigned count = this->size;
      for (unsigned i = 0; i < count; ++i)
        it[i].~T();
      this->Deallocate();
      this->size = 0;
    }
  }
};
typedef LocalArray<GroupPtr, BSTArrayHeapAllocator> GroupArray;
typedef LocalArray<BSFixedString, BSScrapArrayAllocator> NameArray;

namespace GameScript {
class TimerEventHandler;
}
extern GameScript::TimerEventHandler *BSTSingletonSDMBase_pinstanceS_TimerEventHandler;
template <class T> struct BSTThreadScrapSTLAllocator {
  ~BSTThreadScrapSTLAllocator() {}
};
struct TimerFunction;
struct TimerMethods {
  void *operations[4];
  void (*destroy)(TimerFunction *, bool);
};
extern TimerMethods std_Func_impl_vftable_lambda_37beb9fc;
extern TimerMethods std_Func_impl_vftable_lambda_48efb91e;
struct TimerFunction {
  typedef BSTThreadScrapSTLAllocator<TimerFunction> AllocatorType;
  TimerMethods *methods;
  AllocatorType allocator;
  TimerFunction(TimerMethods *table, AllocatorType a = AllocatorType()) : methods(table), allocator(a) {}
};
struct TimerCallback {
  void *storage[3];
  TimerFunction *target;
  __forceinline void Reset(TimerMethods *table, BSTThreadScrapSTLAllocator<void>) {
    target = new (storage) TimerFunction(table);
  }
  explicit TimerCallback(TimerMethods &table) { Reset(&table, BSTThreadScrapSTLAllocator<void>()); }
  __forceinline ~TimerCallback() {
    if (target)
      target->methods->destroy(target, static_cast<void *>(target) != storage);
  }
};
// Both timer visits take the address of the inline callback storage.
extern void GameScript_TimerEventHandler_ForEachTimer(const GameScript::TimerEventHandler *, const Object &, const TimerCallback &);
extern void GameScript_TimerEventHandler_ForEachGameTimeTimer(const GameScript::TimerEventHandler *, const Object &, const TimerCallback &);

struct VariableInfo {
  BSFixedString sName;
  BSScript::TypeInfo type;
  bool bConst;
};
struct VariableNameCollector {
  NameArray &names;
  __forceinline unsigned Collect(const BSFixedString &, const BSScript::TypeInfo &, unsigned, bool);
};
// Parent traversal passes the collector by reference and starts at index zero.
extern unsigned BSScript_ObjectTypeInfo_ForEachVariable_lambda_e89ee0c7(const ObjectTypeInfo *, VariableNameCollector &, int);
// The add call receives the scrap array base and a string reference.
extern unsigned BSTArray_BSFixedString_BSScrapArrayAllocator_Add_BGSAnimationSubGraphDataSingleton(NameArray *, const BSFixedString &);
extern int CaseInsensitiveCompare(const BSFixedString &, const BSFixedString &);
typedef int NameCompare(const BSFixedString &, const BSFixedString &);
// Both sorting calls pass the scrap array and comparator by address.
extern unsigned ArrayPartitionRecursive_BSFixedString_int(NameArray &, NameCompare &, unsigned, unsigned);
extern void ArrayQuickSortRecursive_BSFixedString_int(NameArray &, NameCompare &, unsigned, unsigned);
// The merge fills the group pointer array and uses traversal order zero.
extern void BSScript_ObjectTypeInfo_MergePropertyGroups(const ObjectTypeInfo *, GroupArray &, int);

__forceinline unsigned VariableNameCollector::Collect(const BSFixedString &name,
                                                      const BSScript::TypeInfo &, unsigned, bool) {
  BSTArray_BSFixedString_BSScrapArrayAllocator_Add_BGSAnimationSubGraphDataSingleton(&names, name);
  return 1;
}
static inline const VariableInfo *Variables(const ObjectTypeInfo *type) {
  return reinterpret_cast<const VariableInfo *>(static_cast<const uint64_t *>(type->pData) +
                                                type->uiUserFlagCount);
}
static inline const uint64_t *FlagWords(const ObjectTypeInfo *type) {
  return reinterpret_cast<const uint64_t *>(Variables(type) + type->uiVariableCount) +
         3 * type->uiInitialValueCount + 9 * type->uiPropertyCount + type->uiStaticFunctionCount +
         type->uiEmptyStateMemberFunctionCount + 2 * type->uiNamedStateCount;
}
struct VariableFlags {
  const uint64_t *words;
  size_t offset;
  uint64_t Read(size_t width) {
    const size_t end = offset + width;
    uint64_t value = words[0] >> offset;
    if (end > 64)
      value |= words[1] << (64 - offset);
    offset = end & 63;
    words += end >> 6;
    return value & ((uint64_t(1) << width) - 1);
  }
  unsigned Read32() {
    const size_t end = offset + 32;
    uint64_t value = words[0] >> offset;
    if (end > 64)
      value |= words[1] << (64 - offset);
    offset = end & 63;
    words += end >> 6;
    return static_cast<unsigned>(value);
  }
};
static __forceinline void CollectNames(const ObjectTypeInfo *type, VariableNameCollector &collect) {
  unsigned result = 1;
  if (type->eLinkedValid == 3) {
    if (type->pParentTypeInfo)
      result = BSScript_ObjectTypeInfo_ForEachVariable_lambda_e89ee0c7(type->pParentTypeInfo, collect, 0);
    VariableFlags flags = {FlagWords(type), 0};
    const VariableInfo *it = Variables(type);
    const VariableInfo *end = it + type->uiVariableCount;
    for (; it != end && result == 1; ++it) {
      unsigned userFlags = 0;
      if (type->uiVariableUserFlagCount > 0) {
        if (type->uiVariableUserFlagCount < 32)
          userFlags = static_cast<unsigned>(flags.Read(type->uiVariableUserFlagCount));
        else
          userFlags = flags.Read32();
      }
      result = collect.Collect(it->sName, it->type, userFlags, it->bConst);
    }
  }
}
static __forceinline void SortNames(NameArray &names) {
  if (names.size > 1) {
    unsigned high = names.size - 1;
    if (high > 0) {
      unsigned pivot = ArrayPartitionRecursive_BSFixedString_int(names, CaseInsensitiveCompare, 0, high);
      if (pivot > 0)
        ArrayQuickSortRecursive_BSFixedString_int(names, CaseInsensitiveCompare, 0, pivot - 1);
      if (pivot < names.size - 1)
        ArrayQuickSortRecursive_BSFixedString_int(names, CaseInsensitiveCompare, pivot + 1, high);
    }
  }
}

extern const char str_Papyrus[];
struct lambda_8698aa507c43b9faeedde86dfe883944;
extern void TESScriptFunctions_Console_lambda_8698aa50_operator_call(const lambda_8698aa507c43b9faeedde86dfe883944 *);
struct PrintHeader {
  bool &printed;
  const lambda_8698aa507c43b9faeedde86dfe883944 *const &pPrintReferenceHeader;
  void Print() const {
    if (!printed) {
      printed = true;
      TESScriptFunctions_Console_lambda_8698aa50_operator_call(pPrintReferenceHeader);
      BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_Papyrus);
    }
  }
};
struct ScriptHeader {
  bool &printed;
  const PrintHeader &parent;
  TypePtr &type;
  __forceinline void Print() const {
    if (!printed) {
      printed = true;
      parent.Print();
      BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_s_2, type.p->sName.QString());
    }
  }
};
struct LocalHeader {
  bool &printed;
  ScriptHeader &parent;
  GroupPtr &group;
};
struct VariableHeader {
  bool &printed;
  __forceinline void Print() const {
    if (!printed) {
      printed = true;
      BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_Variables);
    }
  }
};
struct PropertyGroupPrinter {
  GroupPtr &ungrouped;
  bool &printed;
  ObjectPtr &obj;
  TypePtr &type;
  NameArray &names;
  const VMPtr &vm;
  const BSFixedString &pattern;
  ScriptHeader &header;
  PropertyGroupPrinter(GroupPtr &aUngrouped, bool &aPrinted, ObjectPtr &aObject, TypePtr &aType,
                        NameArray &aNames, const VMPtr &aVM, const BSFixedString &aPattern,
                        ScriptHeader &aHeader)
      : ungrouped(aUngrouped), printed(aPrinted), obj(aObject), type(aType), names(aNames), vm(aVM),
        pattern(aPattern), header(aHeader) {}
};
struct PropertyPrinter {
  bool &filtering;
  const BSFixedString &pattern;
  TypePtr &type;
  LocalHeader &header;
  ObjectPtr &obj;
  const VMPtr &vm;
  NameArray &names;
  bool &printed;
  PropertyPrinter(bool &aFiltering, const BSFixedString &aPattern, TypePtr &aType, LocalHeader &aHeader,
                  ObjectPtr &aObject, const VMPtr &aVM, NameArray &aNames, bool &aPrinted)
      : filtering(aFiltering), pattern(aPattern), type(aType), header(aHeader), obj(aObject), vm(aVM),
        names(aNames), printed(aPrinted) {}
};
extern bool WildCard_Match(const char *, const char *, unsigned);
extern unsigned BSScript_ObjectTypeInfo_GetVariableIndex(const ObjectTypeInfo *, const BSFixedString &);
// The object and type arguments are addresses of the owning pointer slots.
extern bool PrintPapyrusVariableToConsole(const ObjectPtr &, const TypePtr &, unsigned, const BSFixedString &,
                          const VMPtr &);
struct VariablePrinter {
  bool &filtering;
  const BSFixedString &pattern;
  ScriptHeader &header;
  VariableHeader &varHeader;
  bool &printed;
  ObjectPtr &obj;
  TypePtr &type;
  const VMPtr &vm;
  __forceinline unsigned operator()(const BSFixedString &name) const {
    if (!filtering || WildCard_Match(name.QString(), pattern.QString(), 0)) {
      header.Print();
      varHeader.Print();

      printed = PrintPapyrusVariableToConsole(obj, type, BSScript_ObjectTypeInfo_GetVariableIndex(type.p, name), name, vm) || printed;
    }
    return 1;
  }
};
// The group walk receives the array and the captured references.
extern int BSTArray_ForEach_lambda_40027e09(GroupArray *, const PropertyGroupPrinter &);
// The property visitor receives its captures followed by the name reference.
extern int TESScriptFunctions_Console_lambda_1b052bf3_operator_call(const PropertyPrinter *, const BSFixedString &);

static __forceinline void PrintProperties(const BSTArray<BSFixedString, BSTArrayHeapAllocator> &names,
                                          const PropertyPrinter &printer) {
  BSFixedString *it = names.size == 0 ? 0 : static_cast<BSFixedString *>(names.data);
  BSFixedString *end = names.size == 0 ? 0 : static_cast<BSFixedString *>(names.data) + names.size;
  for (; it != end; ++it)
    if (TESScriptFunctions_Console_lambda_1b052bf3_operator_call(&printer, *it) != 1)
      break;
}

struct IteratorBase {
  ~IteratorBase() {}
};
struct NameIterator : IteratorBase {
  BSFixedString *p;
  explicit NameIterator(BSFixedString *start) : p(start) {}
};

// This PrintPapyrusObject specialization captures only the outer heading flag.
// src: REASONED 0x140543ce0, console printer for a script object with a single heading flag
__declspec(nothrow) bool PrintPapyrusObject(Object *apObj, const VMPtr &apVM,
                   const BSFixedString &asVarMatchPattern, const PrintHeader &aPrintHeader) {
  bool printed = false;
  bool bfilteringForVariables = asVarMatchPattern.QLength() != 0;
  TypePtr ptype(apObj->pType);
  if (ptype.p) {
    bool blocalHeaderPrinted = false;
    ScriptHeader printLocalHeader = {blocalHeaderPrinted, aPrintHeader, ptype};
    if (!bfilteringForVariables) {
      printLocalHeader.Print();
      GameScript_TimerEventHandler_ForEachTimer(BSTSingletonSDMBase_pinstanceS_TimerEventHandler, *apObj, TimerCallback(std_Func_impl_vftable_lambda_37beb9fc));
      GameScript_TimerEventHandler_ForEachGameTimeTimer(BSTSingletonSDMBase_pinstanceS_TimerEventHandler, *apObj, TimerCallback(std_Func_impl_vftable_lambda_48efb91e));
      BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_Script_state_s, apObj->sCurrentState.QString());
    }
    NameArray svarNamesA;
    VariableNameCollector collector = {svarNamesA};
    CollectNames(ptype.p, collector);
    SortNames(svarNamesA);
    GroupArray ppropertyGroupsA;
    BSScript_ObjectTypeInfo_MergePropertyGroups(ptype.p, ppropertyGroupsA, 0);
    bool bprintedProperties = false;
    ObjectPtr spobj(apObj);
    GroupPtr pungroupedGroup;

    BSTArray_ForEach_lambda_40027e09(&ppropertyGroupsA,
                  PropertyGroupPrinter(pungroupedGroup, bprintedProperties, spobj, ptype, svarNamesA,
                                        apVM, asVarMatchPattern, printLocalHeader));
    if (pungroupedGroup.p) {
      bool printedGroup = false;
      bool filtering = asVarMatchPattern.QLength() != 0;
      PropertyGroupInfo *group = pungroupedGroup.p;
      bool printedHeader;
      if (group->kPropertyNames.size > 0) {
        printedHeader = false;
        LocalHeader header = {printedHeader, printLocalHeader, pungroupedGroup};

        PrintProperties(group->kPropertyNames,
                        PropertyPrinter(filtering, asVarMatchPattern, ptype, header, spobj, apVM,
                                        svarNamesA, printedGroup));
      }
      bprintedProperties = printedGroup || bprintedProperties;
    }
    if (!bprintedProperties && blocalHeaderPrinted) {
      if (bfilteringForVariables)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_No_matching_auto_properties);
      else
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_No_auto_properties);
    }

    bool bprintedVarHeader = false;
    VariableHeader printVarHeader = {bprintedVarHeader};
    if (!bfilteringForVariables)
      printVarHeader.Print();
    bool bprintedVars = false;
    VariablePrinter variables = {bfilteringForVariables,
                                 asVarMatchPattern,
                                 printLocalHeader,
                                 printVarHeader,
                                 bprintedVars,
                                 spobj,
                                 ptype,
                                 apVM};
    BSFixedString *data = static_cast<BSFixedString *>(svarNamesA.data);
    NameIterator it(svarNamesA.size == 0 ? 0 : data);
    BSFixedString *end = svarNamesA.size == 0 ? 0 : data + svarNamesA.size;
    for (; it.p != end; ++it.p)
      if (variables(*it.p) != 1)
        break;
    if (!bprintedVars && bprintedVarHeader)
      BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_No_variables);
    printed = bprintedVars || bprintedProperties;
  }
  return printed;
}
