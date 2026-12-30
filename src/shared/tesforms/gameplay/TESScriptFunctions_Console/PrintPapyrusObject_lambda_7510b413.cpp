#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSScript_TypeInfo.h"
#include "BSScript_IVirtualMachine.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "shared/BSTArrayIteratorBase.h"

extern const char str_s_2[];
extern const char str_No_variables[];
extern const char str_Variables[];
extern const char str_No_auto_properties[];
extern const char str_No_matching_auto_properties[];
extern const char str_Script_state_s[];
class ConsoleLog {
public:
    void PrintLine(const char*, ...);
};
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

template<class T>
struct NameIterator : BSTArrayIteratorBase {
    T* current;
    NameIterator(T* value) : current(value) {}
    bool operator!=(const NameIterator& rhs) const { return current != rhs.current; }
    NameIterator& operator++() { ++current; return *this; }
    T& operator*() const { return *current; }
};

template<class T, class Heap>
struct ManagedArray : BSTArray<T, Heap> {
    __forceinline ~ManagedArray() {
        T* first = static_cast<T*>(this->data);
        if (first) {
            if (this->size) {
                size_t count = this->size;
                do {
                    first->~T();
                    ++first;
                } while (--count);
            }
            this->Deallocate();
            this->size = 0;
        }
    }
    bool empty() const { return this->size == 0; }
    NameIterator<T> begin() { return NameIterator<T>(empty() ? 0 : static_cast<T*>(this->data)); }
    NameIterator<T> end() { return NameIterator<T>(empty() ? 0 : static_cast<T*>(this->data) + this->size); }
};

typedef ManagedArray<BSFixedString, BSScrapArrayAllocator> VariableNames;

class BSBitReader {
public:
    const uint64_t* words;
    size_t bitOffset;

    uint64_t Read(size_t width) {
        const size_t end = bitOffset + width;
        uint64_t value = words[0] >> bitOffset;
        if (end > 64)
            value += words[1] << (64 - bitOffset);
        bitOffset = end & 63;
        words += end >> 6;
        return value & ((uint64_t(1) << width) - 1);
    }
    unsigned Read32() {
        const size_t end = bitOffset + 32;
        uint64_t value = words[0] >> bitOffset;
        if (end > 64)
            value += words[1] << (64 - bitOffset);
        bitOffset = end & 63;
        words += end >> 6;
        return unsigned(value);
    }
};

namespace BSScript {
struct PropertyIterator {
    BSFixedString* current;
    PropertyIterator(BSFixedString* p) : current(p) {}
    ~PropertyIterator() {}
    PropertyIterator operator+(size_t n) const { return PropertyIterator(current + n); }
};
struct PropertyNames : BSTArray<BSFixedString, BSTArrayHeapAllocator> {
    PropertyIterator begin() { return PropertyIterator(static_cast<BSFixedString*>(data)); }
    PropertyIterator end() { return begin() + size; }
};
class PropertyGroupInfo : public BSIntrusiveRefCounted {
public:
    BSFixedString sGroupName, sDocString;
    unsigned uiUserFlags;
    PropertyNames kPropertyNames;
    ~PropertyGroupInfo();
    __forceinline void Release() {
        if (!DecRef()) {
            this->~PropertyGroupInfo();
            MemoryManager::Instance().Deallocate(this, false);
        }
    }
};

struct GroupRef {
    PropertyGroupInfo* pPtr;
    __forceinline ~GroupRef() { if (pPtr) pPtr->Release(); }
};
typedef ManagedArray<GroupRef, BSTArrayHeapAllocator> Groups;

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
    struct VariableInfo {
        BSFixedString sName;
        TypeInfo type;
        bool bConst;
    };
    const VariableInfo* QVariables() const {
        return reinterpret_cast<const VariableInfo*>(static_cast<const uint64_t*>(pData) + uiUserFlagCount);
    }
    const void* QVariableUserFlags() const {
        // Sizes below are in words of the packed type-data buffer.
        return (QVariables() + uiVariableCount)
            + 3 * uiInitialValueCount + 9 * uiPropertyCount + uiStaticFunctionCount
            + uiEmptyStateMemberFunctionCount + 2 * uiNamedStateCount;
    }

    BSFixedString sName;
    ObjectTypeInfo* pParentTypeInfo;
    BSFixedString sDocString;
    BSTArray<GroupRef, BSTArrayHeapAllocator> kPropertyGroups;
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
struct TypeRef {
    ObjectTypeInfo* pPtr;
    TypeRef(ObjectTypeInfo* type) : pPtr(0) {
        if (type) {
            _InterlockedIncrement(reinterpret_cast<long*>(&type->uiRefCount));
            pPtr = type;
        }
    }
    ~TypeRef() {
        ObjectTypeInfo* type = pPtr;
        if (type) {
            const unsigned count = type->DecRef();
            if (!count)
                delete type;
        }
    }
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
struct ObjectRef {
    Object* pPtr;
    ObjectRef(Object* object) : pPtr(object) { object->IncRef(); }
    __forceinline ~ObjectRef() {
        Object* object = pPtr;
        if (object && !object->DecRef()) {
            object->~Object();
            MemoryManager::Instance().Deallocate(object, false);
        }
    }
};
}

namespace GameScript { class TimerEventHandler; }
extern GameScript::TimerEventHandler* BSTSingletonSDMBase_pinstanceS_TimerEventHandler;
struct TimerCallback;
struct TimerVTable {
    void* copy;
    void* move;
    void* invoke;
    void* targetType;
    void (*destroy)(TimerCallback*, bool);
};
extern const TimerVTable std_Func_impl_vftable_lambda_8011a55e, std_Func_impl_vftable_lambda_eea0087e;
struct TimerCallback {
    const TimerVTable* vtable;
    void* storage[2];
    TimerCallback* target;
    TimerCallback(const TimerVTable& table) : vtable(&table), target(this) {}
    ~TimerCallback() { if (target) target->vtable->destroy(target, target != this); }
};

typedef BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> VMPtr;
struct PrintContext;
struct ContextObjectHeader {
    bool& printed;
    PrintContext& context;
};
struct ScriptHeader {
    bool& printed;
    const ContextObjectHeader& object;
    BSScript::TypeRef& type;
};
struct GroupHeader {
    bool& printed;
    ScriptHeader& script;
    BSScript::GroupRef& group;
};
struct VariableHeader { bool& printed; };
// The array argument is the scrap allocation and count used for the sorted names.
extern unsigned BSTArray_BSFixedString_BSScrapArrayAllocator_Add_BGSAnimationSubGraphDataSingleton(VariableNames*, const BSFixedString&);
struct NameCollector {
    VariableNames& names;
    int operator()(const BSFixedString& name, const BSScript::TypeInfo&, unsigned, bool) const {
        BSTArray_BSFixedString_BSScrapArrayAllocator_Add_BGSAnimationSubGraphDataSingleton(&names, name);
        return 1;
    }
};
struct PropertyGroupPrinter4 {
    BSScript::GroupRef& defaultGroup;
    bool& found;
    BSScript::ObjectRef& object;
    BSScript::TypeRef& type;
    VariableNames& names;
    const VMPtr& context;
    const BSFixedString& filter;
    ScriptHeader& header;
};
struct PropertyPrinter {
    bool& filtered;
    const BSFixedString& filter;
    BSScript::TypeRef& type;
    GroupHeader& header;
    BSScript::ObjectRef& object;
    const VMPtr& context;
    VariableNames& names;
    bool& found;
};
struct VariablePrinter {
    bool& filtered;
    const BSFixedString& filter;
    ScriptHeader& header;
    VariableHeader& variables;
    bool& found;
    BSScript::ObjectRef& object;
    BSScript::TypeRef& type;
    const VMPtr& context;
};
typedef int CompareNames(const BSFixedString&, const BSFixedString&);
extern CompareNames CaseInsensitiveCompare;
extern void TESScriptFunctions_Console_lambda_28a33824_operator_call(PrintContext&);
// Each timer visitor occupies three words of inline storage followed by its target.
extern void GameScript_TimerEventHandler_ForEachTimer(GameScript::TimerEventHandler*, const BSScript::Object&, const TimerCallback&);
// The game-time visitor has the same layout and a separate dispatch table.
extern void GameScript_TimerEventHandler_ForEachGameTimeTimer(GameScript::TimerEventHandler*, const BSScript::Object&, const TimerCallback&);
extern int BSScript_ObjectTypeInfo_ForEachVariable_lambda_2fa34c86(BSScript::ObjectTypeInfo*, const NameCollector&, int);

// Both sort calls pass the scrap array and a reference to the comparison function.
extern unsigned ArrayPartitionRecursive_BSFixedString_int(VariableNames&, CompareNames&, unsigned, unsigned);
extern void ArrayQuickSortRecursive_BSFixedString_int(VariableNames&, CompareNames&, unsigned, unsigned);
// The merge writes a heap array of single-pointer group references.
extern void BSScript_ObjectTypeInfo_MergePropertyGroups(BSScript::ObjectTypeInfo*, BSScript::Groups&, int);
// The visitor receives the merged array and references to all eight captures.
extern int BSTArray_ForEach_lambda_a02cfc8e(BSScript::Groups*, const PropertyGroupPrinter4&);
extern int TESScriptFunctions_Console_lambda_bb6ebe36_operator_call(const PropertyPrinter&, const BSFixedString&);
extern int TESScriptFunctions_Console_lambda_b549ae88_operator_call(const VariablePrinter&, const BSFixedString&);

// The inlined header callback reads a flag reference and a context from the fourth argument.
// src: REASONED 0x140542e80, script console visitor matching the property group traversal
bool PrintPapyrusObject(BSScript::Object* apObj, const VMPtr& apVM,
                        const BSFixedString& asVarMatchPattern, const ContextObjectHeader& aPrintHeader)
{
    bool found = false;
    bool bfilteringForVariables = asVarMatchPattern.QLength() != 0;
    BSScript::TypeRef ptype(apObj->pType);
    if (ptype.pPtr) {
        bool blocalHeaderPrinted = false;
        ScriptHeader printLocalHeader = { blocalHeaderPrinted, aPrintHeader, ptype };
        if (!bfilteringForVariables) {
            printLocalHeader.printed = true;
            if (!printLocalHeader.object.printed) {
                printLocalHeader.object.printed = true;
                TESScriptFunctions_Console_lambda_28a33824_operator_call(aPrintHeader.context);
            }
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_s_2, printLocalHeader.type.pPtr->sName.QString());
            GameScript_TimerEventHandler_ForEachTimer(BSTSingletonSDMBase_pinstanceS_TimerEventHandler, *apObj, TimerCallback(std_Func_impl_vftable_lambda_8011a55e));
            GameScript_TimerEventHandler_ForEachGameTimeTimer(BSTSingletonSDMBase_pinstanceS_TimerEventHandler, *apObj, TimerCallback(std_Func_impl_vftable_lambda_eea0087e));
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_Script_state_s, apObj->sCurrentState.QString());
        }
        VariableNames svarNamesA;
        NameCollector collector = { svarNamesA };
        BSScript::ObjectTypeInfo* info = ptype.pPtr;
        int result = 1;
        if (info->eLinkedValid == 3) {
            if (info->pParentTypeInfo)
                result = BSScript_ObjectTypeInfo_ForEachVariable_lambda_2fa34c86(info->pParentTypeInfo, collector, 0);
            BSBitReader flags = { static_cast<const uint64_t*>(info->QVariableUserFlags()), 0 };
            const BSScript::ObjectTypeInfo::VariableInfo* variable = info->QVariables();
            const BSScript::ObjectTypeInfo::VariableInfo* end = variable + info->uiVariableCount;
            for (; variable != end && result == 1; ++variable) {
                unsigned userFlags = 0;
                if (info->uiVariableUserFlagCount > 0) {
                    if (info->uiVariableUserFlagCount < 32)
                        userFlags = unsigned(flags.Read(info->uiVariableUserFlagCount));
                    else
                        userFlags = flags.Read32();
                }
                result = collector(variable->sName, variable->type, userFlags, variable->bConst);
            }
        }
        if (svarNamesA.size > 1) {
            unsigned last = svarNamesA.size - 1;
            if (0 < last) {
                unsigned pivot = ArrayPartitionRecursive_BSFixedString_int(svarNamesA, CaseInsensitiveCompare, 0, last);
                if (pivot)
                    ArrayQuickSortRecursive_BSFixedString_int(svarNamesA, CaseInsensitiveCompare, 0, pivot - 1);
                if (pivot < svarNamesA.size - 1)
                    ArrayQuickSortRecursive_BSFixedString_int(svarNamesA, CaseInsensitiveCompare, pivot + 1, last);
            }
        }
        BSScript::Groups ppropertyGroupsA;
        BSScript_ObjectTypeInfo_MergePropertyGroups(ptype.pPtr, ppropertyGroupsA, 0);
        bool bprintedProperties = false;
        BSScript::ObjectRef spobj(apObj);
        BSScript::GroupRef pungroupedGroup = { 0 };
        PropertyGroupPrinter4 groupPrinter = { pungroupedGroup, bprintedProperties, spobj, ptype,
                                               svarNamesA, apVM, asVarMatchPattern, printLocalHeader };
        BSTArray_ForEach_lambda_a02cfc8e(&ppropertyGroupsA, groupPrinter);
        if (pungroupedGroup.pPtr) {
            bool matched = false;
            bool filterProperties = asVarMatchPattern.QLength() != 0;
            BSScript::PropertyNames& properties = pungroupedGroup.pPtr->kPropertyNames;
            bool groupPrinted;
            if (pungroupedGroup.pPtr->kPropertyNames.size > 0) {
                groupPrinted = false;
                GroupHeader groupHeader = { groupPrinted, printLocalHeader, pungroupedGroup };
                PropertyPrinter printer = { filterProperties, asVarMatchPattern, ptype, groupHeader, spobj,
                                            apVM, svarNamesA, matched };
                BSFixedString* first = !properties.size ? 0 : properties.begin().current;
                BSFixedString* end = !properties.size ? 0 : properties.end().current;
                for (; first != end; ++first)
                    if (TESScriptFunctions_Console_lambda_bb6ebe36_operator_call(printer, *first) != 1)
                        break;
            }
            bprintedProperties = matched || bprintedProperties;
        }
        if (!bprintedProperties && blocalHeaderPrinted) {
            if (bfilteringForVariables)
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_No_matching_auto_properties);
            else
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_No_auto_properties);
        }
        bool bprintedVarHeader = false;
        VariableHeader printVarHeader = { bprintedVarHeader };
        if (!bfilteringForVariables) {
            bprintedVarHeader = true;
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_Variables);
        }
        bool bprintedVars = false;
        VariablePrinter printer = { bfilteringForVariables, asVarMatchPattern, printLocalHeader,
                                    printVarHeader, bprintedVars, spobj, ptype, apVM };
        for (BSFixedString& name : svarNamesA)
            if (TESScriptFunctions_Console_lambda_b549ae88_operator_call(printer, name) != 1)
                break;
        if (!bprintedVars && bprintedVarHeader)
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_No_variables);
        found = bprintedVars || bprintedProperties;
    }
    return found;
}
