#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "BSScript_IVirtualMachine.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>

class ConsoleLog {
public:
    void PrintLine(const char*, ...);
};
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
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
        ObjectTypeInfo* pParentTypeInfo;
        BSFixedString sDocString;
        BSTArray<PropertyGroupInfo*, BSTArrayHeapAllocator> kPropertyGroups;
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
        void* pData;
    };

    class Object {
    public:
        unsigned bConstructed : 1;
        unsigned bInitialized : 1;
        unsigned bValid : 1;
        unsigned uiRemainingPropsToInit : 29;
        ObjectTypeInfo* pType;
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
    ObjectTypeInfo* p;
    explicit TypePtr(ObjectTypeInfo* type) : p(0) {
        if (type) {
            _InterlockedIncrement(reinterpret_cast<long*>(&type->uiRefCount));
            p = type;
        }
    }
    __forceinline ~TypePtr() {
        ObjectTypeInfo* type = p;
        if (type && !type->DecRef()) delete type;
    }
};

struct GroupPtr {
    PropertyGroupInfo* p;
    GroupPtr() : p(0) {}
    __forceinline ~GroupPtr() {
        PropertyGroupInfo* group = p;
        if (group && !group->DecRef()) {
            group->~PropertyGroupInfo();
            MemoryManager::Instance().Deallocate(group, false);
        }
    }
};
struct ObjectPtr {
    Object* p;
    explicit ObjectPtr(Object* obj) : p(obj) { if (p) p->IncRef(); }
    __forceinline ~ObjectPtr() {
        Object* obj = p;
        if (obj && !obj->DecRef()) {
            obj->~Object();
            MemoryManager::Instance().Deallocate(obj, false);
        }
    }
};
// Both arrays destroy their elements in order before releasing their buffers.
template<class T, class A> struct LocalArray : BSTArray<T, A> {
    __forceinline ~LocalArray() {
        T* it = static_cast<T*>(this->data);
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

namespace GameScript { class TimerEventHandler; }
extern GameScript::TimerEventHandler* BSTSingletonSDMBase_pinstanceS_TimerEventHandler;
template<class T> struct BSTThreadScrapSTLAllocator {
    ~BSTThreadScrapSTLAllocator() {}
};
struct TimerFunction;
struct TimerMethods {
    void* operations[4];
    void (*destroy)(TimerFunction*, bool);
};
extern TimerMethods std_Func_impl_vftable_lambda_b0b33eca;
extern TimerMethods std_Func_impl_vftable_lambda_9ef11ac1;
struct TimerFunction {
    typedef BSTThreadScrapSTLAllocator<TimerFunction> AllocatorType;
    TimerMethods* methods;
    AllocatorType allocator;
    TimerFunction(TimerMethods* table, AllocatorType a = AllocatorType())
        : methods(table), allocator(a) {}
};
// Each timer visitor carries three words of inline storage and a dispatch pointer.
struct TimerCallback {
    void* storage[3];
    TimerFunction* target;
    __forceinline void Reset(TimerMethods* table, BSTThreadScrapSTLAllocator<void>) {
        target = new (storage) TimerFunction(table);
    }
    explicit TimerCallback(TimerMethods& table) {
        Reset(&table, BSTThreadScrapSTLAllocator<void>());
    }
    __forceinline ~TimerCallback() {
        if (target) target->methods->destroy(target, static_cast<void*>(target) != storage);
    }
};
extern void GameScript_TimerEventHandler_ForEachTimer(GameScript::TimerEventHandler const*, const Object&, const TimerCallback&);
extern void GameScript_TimerEventHandler_ForEachGameTimeTimer(GameScript::TimerEventHandler const*, const Object&, const TimerCallback&);

struct VariableInfo {
    BSFixedString name;
    BSScript::TypeInfo type;
    bool bConst;
};
struct VariableNameCollector {
    NameArray& names;
    __forceinline unsigned Collect(const BSFixedString&, const BSScript::TypeInfo&, unsigned, bool);
};
extern unsigned BSScript_ObjectTypeInfo_ForEachVariable_lambda_388d309d(const ObjectTypeInfo*, VariableNameCollector&, int);
extern unsigned BSTArray_BSFixedString_BSScrapArrayAllocator_Add_BGSAnimationSubGraphDataSingleton(NameArray*, const BSFixedString&);
extern int CaseInsensitiveCompare(const BSFixedString&, const BSFixedString&);
typedef int NameCompare(const BSFixedString&, const BSFixedString&);
extern unsigned ArrayPartitionRecursive_BSFixedString_int(NameArray&, NameCompare&, unsigned, unsigned);
extern void ArrayQuickSortRecursive_BSFixedString_int(NameArray&, NameCompare&, unsigned, unsigned);
extern void BSScript_ObjectTypeInfo_MergePropertyGroups(ObjectTypeInfo*, GroupArray&, int);

__forceinline unsigned VariableNameCollector::Collect(const BSFixedString& name, const BSScript::TypeInfo&, unsigned, bool) {
    BSTArray_BSFixedString_BSScrapArrayAllocator_Add_BGSAnimationSubGraphDataSingleton(&names, name);
    return 1;
}
static inline const VariableInfo* Variables(const ObjectTypeInfo* type) {
    return reinterpret_cast<const VariableInfo*>(static_cast<const uint64_t*>(type->pData) + type->uiUserFlagCount);
}
static inline const uint64_t* FlagWords(const ObjectTypeInfo* type) {
    return reinterpret_cast<const uint64_t*>(Variables(type) + type->uiVariableCount)
        + 3 * type->uiInitialValueCount + 9 * type->uiPropertyCount + type->uiStaticFunctionCount
        + type->uiEmptyStateMemberFunctionCount + 2 * type->uiNamedStateCount;
}
struct VariableFlags {
    const uint64_t* words;
    size_t offset;
    uint64_t Read(size_t width) {
        const size_t end = offset + width;
        uint64_t value = words[0] >> offset;
        if (end > 64) value |= words[1] << (64 - offset);
        offset = end & 63;
        words += end >> 6;
        return value & ((uint64_t(1) << width) - 1);
    }
    unsigned Read32() {
        const size_t end = offset + 32;
        uint64_t value = words[0] >> offset;
        if (end > 64) value |= words[1] << (64 - offset);
        offset = end & 63;
        words += end >> 6;
        return static_cast<unsigned>(value);
    }
};
static __forceinline void CollectNames(const ObjectTypeInfo* type, VariableNameCollector& collect) {
    unsigned result = 1;
    if (type->eLinkedValid == 3) {
        if (type->pParentTypeInfo)
            result = BSScript_ObjectTypeInfo_ForEachVariable_lambda_388d309d(type->pParentTypeInfo, collect, 0);
        VariableFlags flags = { FlagWords(type), 0 };
        const VariableInfo* it = Variables(type);
        const VariableInfo* end = it + type->uiVariableCount;
        for (; it != end && result == 1; ++it) {
            unsigned userFlags = 0;
            if (type->uiVariableUserFlagCount > 0) {
                if (type->uiVariableUserFlagCount < 32)
                    userFlags = static_cast<unsigned>(flags.Read(type->uiVariableUserFlagCount));
                else
                    userFlags = flags.Read32();
            }
            result = collect.Collect(it->name, it->type, userFlags, it->bConst);
        }
    }
}
static __forceinline void SortNames(NameArray& names) {
    if (names.size > 1) {
        unsigned high = names.size - 1;
        if (high > 0) {
            unsigned pivot = ArrayPartitionRecursive_BSFixedString_int(names, CaseInsensitiveCompare, 0, high);
            if (pivot > 0) ArrayQuickSortRecursive_BSFixedString_int(names, CaseInsensitiveCompare, 0, pivot - 1);
            if (pivot < names.size - 1) ArrayQuickSortRecursive_BSFixedString_int(names, CaseInsensitiveCompare, pivot + 1, high);
        }
    }
}

extern void TESScriptFunctions_Console_lambda_e4ea931f_operator_call(const void*);
// The visitors share their print flags and parent headers by reference.
struct PrintHeader {
    bool& printed;
    const void* context;
    void Print() const {
        if (!printed) {
            printed = true;
            TESScriptFunctions_Console_lambda_e4ea931f_operator_call(context);
        }
    }
};
struct ScriptHeader {
    bool& printed;
    const PrintHeader& parent;
    TypePtr& type;
    __forceinline void Print() const {
        if (!printed) {
            printed = true;
            parent.Print();
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_s_2, type.p->sName.QString());
        }
    }
};
struct LocalHeader {
    bool& printed;
    ScriptHeader& parent;
    GroupPtr& group;
};
struct VariableHeader {
    bool& printed;
    __forceinline void Print() const {
        if (!printed) {
            printed = true;
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_Variables);
        }
    }
};
struct PropertyGroupPrinter {
    GroupPtr& ungrouped;
    bool& printed;
    ObjectPtr& obj;
    TypePtr& type;
    NameArray& names;
    const VMPtr& vm;
    const BSFixedString& pattern;
    ScriptHeader& header;
};
struct PropertyPrinter {
    bool& filtering;
    const BSFixedString& pattern;
    TypePtr& type;
    LocalHeader& header;
    ObjectPtr& obj;
    const VMPtr& vm;
    NameArray& names;
    bool& printed;
};
struct VariablePrinter {
    bool& filtering;
    const BSFixedString& pattern;
    ScriptHeader& header;
    VariableHeader& varHeader;
    bool& printed;
    ObjectPtr& obj;
    TypePtr& type;
    const VMPtr& vm;
};
extern int BSTArray_ForEach_lambda_b74e43da(GroupArray*, const PropertyGroupPrinter&);
extern int TESScriptFunctions_Console_lambda_821bd9e7_operator_call(const PropertyPrinter*, const BSFixedString&);
extern int TESScriptFunctions_Console_lambda_a979ecb3_operator_call(const VariablePrinter*, const BSFixedString&);

static __forceinline void PrintProperties(const BSTArray<BSFixedString, BSTArrayHeapAllocator>& names,
                                           const PropertyPrinter& printer) {
    BSFixedString* it = names.size == 0 ? 0 : static_cast<BSFixedString*>(names.data);
    BSFixedString* end = names.size == 0 ? 0 : static_cast<BSFixedString*>(names.data) + names.size;
    for (; it != end; ++it)
        if (TESScriptFunctions_Console_lambda_821bd9e7_operator_call(&printer, *it) != 1) break;
}

// The variable cursor stays in a separate slot across calls to the visitor.
struct IteratorBase { ~IteratorBase() {} };
struct NameIterator : IteratorBase {
    BSFixedString* p;
    explicit NameIterator(BSFixedString* start) : p(start) {}
};

// The last parameter holds the two captures read by the inlined header callback.
// src: PC_PDB_2019 0x1405435b0
bool PrintPapyrusObject(Object* apObj, const VMPtr& apVM, const BSFixedString& asVarMatchPattern,
                        const PrintHeader& aPrintHeader) {
    bool printed = false;
    bool bfilteringForVariables = asVarMatchPattern.QLength() != 0;
    TypePtr ptype(apObj->pType);
    if (ptype.p) {
        bool blocalHeaderPrinted = false;
        ScriptHeader printLocalHeader = { blocalHeaderPrinted, aPrintHeader, ptype };
        if (!bfilteringForVariables) {
            printLocalHeader.Print();
            GameScript_TimerEventHandler_ForEachTimer(BSTSingletonSDMBase_pinstanceS_TimerEventHandler, *apObj, TimerCallback(std_Func_impl_vftable_lambda_b0b33eca));
            GameScript_TimerEventHandler_ForEachGameTimeTimer(BSTSingletonSDMBase_pinstanceS_TimerEventHandler, *apObj, TimerCallback(std_Func_impl_vftable_lambda_9ef11ac1));
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_Script_state_s, apObj->sCurrentState.QString());
        }
        NameArray svarNamesA;
        VariableNameCollector collector = { svarNamesA };
        CollectNames(ptype.p, collector);
        SortNames(svarNamesA);
        GroupArray ppropertyGroupsA;
        BSScript_ObjectTypeInfo_MergePropertyGroups(ptype.p, ppropertyGroupsA, 0);
        bool bprintedProperties = false;
        ObjectPtr spobj(apObj);
        GroupPtr pungroupedGroup;
        PropertyGroupPrinter groups = { pungroupedGroup, bprintedProperties, spobj, ptype,
                                        svarNamesA, apVM, asVarMatchPattern, printLocalHeader };
        BSTArray_ForEach_lambda_b74e43da(&ppropertyGroupsA, groups);
        if (pungroupedGroup.p) {
            bool printedGroup = false;
            bool filtering = asVarMatchPattern.QLength() != 0;
            PropertyGroupInfo* group = pungroupedGroup.p;
            bool printedHeader;
            if (group->kPropertyNames.size > 0) {
                printedHeader = false;
                LocalHeader header = { printedHeader, printLocalHeader, pungroupedGroup };
                PropertyPrinter printer = { filtering, asVarMatchPattern, ptype, header, spobj, apVM, svarNamesA, printedGroup };
                PrintProperties(group->kPropertyNames, printer);
            }
            bprintedProperties = printedGroup || bprintedProperties;
        }
        if (!bprintedProperties && blocalHeaderPrinted) {
            if (bfilteringForVariables) BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_No_matching_auto_properties);
            else BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_No_auto_properties);
        }

        bool bprintedVarHeader = false;
        VariableHeader printVarHeader = { bprintedVarHeader };
        if (!bfilteringForVariables) printVarHeader.Print();
        bool bprintedVars = false;
        VariablePrinter variables = { bfilteringForVariables, asVarMatchPattern, printLocalHeader,
                                      printVarHeader, bprintedVars, spobj, ptype, apVM };
        BSFixedString* data = static_cast<BSFixedString*>(svarNamesA.data);
        NameIterator it(svarNamesA.size == 0 ? 0 : data);
        BSFixedString* end = svarNamesA.size == 0 ? 0 : data + svarNamesA.size;
        for (; it.p != end; ++it.p)
            if (TESScriptFunctions_Console_lambda_a979ecb3_operator_call(&variables, *it.p) != 1) break;
        if (!bprintedVars && bprintedVarHeader)
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_No_variables);
        printed = bprintedVars || bprintedProperties;
    }
    return printed;
}
