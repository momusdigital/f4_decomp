#include "f4_common.h"
#include "MemoryManager.h"

#include <new>
#include <type_traits>
#include "types/ScrapHeap.h"

class BSFixedString
{
public:
    BSFixedString() throw(); // Q14: String lifetime has no unwind cleanup here.
    explicit BSFixedString(const char* text) throw();


    BSFixedString& operator=(const BSFixedString& other) throw();
    BSFixedString& operator=(const char* text) throw();
    unsigned int QLength() const throw();

private:
    const char* data;
};


// src: PC_PDB_2019
class ConsoleLog
{
public:
    void PrintLine(const char* format, ...) throw();
};

extern const char str_empty[];  // src: empty string literal
extern BSFixedString BSFixedString_QEmptyString_empty;  // src: empty filter string
extern unsigned int BSFixedString_QEmptyString_local_static_guard;  // src: empty string initialization flags
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // src: console log singleton
extern "C" void atexit_BSFixedString_QEmptyString_empty();
extern "C" void BSFixedString_dtor(BSFixedString*);  // src: empty string cleanup
extern "C" void MakeSubstringMatch(BSFixedString* pattern);  // src: MakeSubstringMatch

struct ListHeader;
extern "C" void TESScriptFunctions_Console_lambda_8698aa50_operator_call(void* owner);  // src: owner header callback
// src: heading printed before the first Papyrus entry

// src: completion state shared between the visitor and the empty-result path
struct ListOutput
{
    bool* printedHeader;
    ListHeader* printHeader;
};

class IVirtualMachine;
struct ScriptVisitor;
struct ScriptVisitorImpl;

// src: visitor wrapper passed by reference to ForEachBoundObject
struct ScriptVisitor
{
    std::aligned_storage<3 * sizeof(void*), __alignof(void*)>::type inlineStorage;
    ScriptVisitorImpl* implementation;

    explicit ScriptVisitor(ScriptVisitorImpl* implementation) : implementation(implementation) {}
    void Reset();
};

// src: virtual callable interface for the bound-script visitor
struct ScriptVisitorVTable
{
    ScriptVisitorImpl* (*Copy)(const ScriptVisitorImpl*, void*);
    ScriptVisitorImpl* (*Move)(ScriptVisitorImpl*, void*);
    void (*Invoke)(ScriptVisitorImpl*);
    const void* (*TargetType)(const ScriptVisitorImpl*);
    void (*DeleteThis)(ScriptVisitorImpl*, bool);
};

// src: bound-object enumeration slot in the script virtual machine interface
class IVirtualMachine
{
public:
    virtual void Unmapped00();
    virtual void Unmapped08();
    virtual void Unmapped10();
    virtual void Unmapped18();
    virtual void Unmapped20();
    virtual void Unmapped28();
    virtual void Unmapped30();
    virtual void Unmapped38();
    virtual void Unmapped40();
    virtual void Unmapped48();
    virtual void Unmapped50();
    virtual void Unmapped58();
    virtual void Unmapped60();
    virtual void Unmapped68();
    virtual void Unmapped70();
    virtual void Unmapped78();
    virtual void Unmapped80();
    virtual void Unmapped88();
    virtual void Unmapped90();
    virtual void Unmapped98();
    virtual void UnmappedA0();
    virtual void UnmappedA8();
    virtual void UnmappedB0();
    virtual void UnmappedB8();
    virtual void UnmappedC0();
    virtual void UnmappedC8();
    virtual void UnmappedD0();
    virtual void UnmappedD8();
    virtual void UnmappedE0();
    virtual void UnmappedE8();
    virtual void ForEachBoundObject(uint64_t handle, const ScriptVisitor& visitor) throw();
};

// src: virtual machine smart pointer layout
struct ScriptMachinePtr
{
    IVirtualMachine* machine;
};

extern const ScriptVisitorVTable std_Func_impl_vftable_lambda_e6a7dd07;  // src: RTTI for the bound-script visitor

// src: captures of the bound-script visitor and its scrap allocation
struct ScriptVisitCaptures
{
    bool* hasScriptFilter;
    BSFixedString* scriptFilter;
    bool* foundMatch;
    const ScriptMachinePtr* machine;
    BSFixedString* memberFilter;
    ListOutput* output;
};

// src: callable and allocator layout inferred from its capture storage
struct ScriptVisitorImpl
{
    const ScriptVisitorVTable& virtualTable;
    ScriptVisitCaptures captures;
    struct ThreadScrapAllocator {} allocator;

    ScriptVisitorImpl() : virtualTable(std_Func_impl_vftable_lambda_e6a7dd07) {}

    static ScriptVisitorImpl* Bind(void* memory, const ScriptVisitCaptures& bindings)
    {
        ScriptVisitorImpl* implementation = new (memory) ScriptVisitorImpl();
        implementation->captures = bindings;
        return implementation;
    }
};

inline void ScriptVisitor::Reset()
{
    if (implementation)
    {
        implementation->virtualTable.DeleteThis(implementation, static_cast<void*>(implementation) != &inlineStorage);
    }
}

// src: script and member wildcard listing, inferred from the console messages
void PrintPapyrusValues_lambda_81934d21(uint64_t ahObj, const ScriptMachinePtr& machine, const char* pattern,
                   ListHeader& printHeader)
{
    // Q14: The local flag storage preserves the word initialization and the byte captures.
    union
    {
        unsigned int matchState;
        bool foundMatch;
    };
    matchState = 0;
    BSFixedString sscriptMatch;
    BSFixedString svarMatch;

    if (pattern && *pattern)
    {
        unsigned int initFlags = BSFixedString_QEmptyString_local_static_guard;
        if ((initFlags & 1) == 0)
        {
            // Q14: Keep the guard update in the placement expression.
            new ((BSFixedString_QEmptyString_local_static_guard = initFlags | 1, &BSFixedString_QEmptyString_empty)) BSFixedString(str_empty);
            atexit(atexit_BSFixedString_QEmptyString_empty);
        }
        sscriptMatch = BSFixedString_QEmptyString_empty;
        svarMatch = pattern;

        const char* separator = strchr(pattern, '.');
        if (separator)
        {
            unsigned int length = static_cast<unsigned int>(strlen(pattern)) + 1;
            MemoryManager::AutoScrapBuffer buffer(length, 8);
            char* copy = static_cast<char*>(buffer.pPtr);
            strcpy_s(copy, length, pattern);
            copy[separator - pattern] = '\0';
            sscriptMatch = copy;
            svarMatch = separator + 1;
        }

        MakeSubstringMatch(&sscriptMatch);
        MakeSubstringMatch(&svarMatch);
    }

    union
    {
        unsigned int scriptFilterState;
        bool hasScriptFilter;
    };
    hasScriptFilter = sscriptMatch.QLength() != 0;
    bool hasMemberFilter = svarMatch.QLength() != 0;
    ListOutput printHeaderWrapper;
    printHeaderWrapper.printHeader = &printHeader;
    foundMatch = false;
    union
    {
        unsigned int headerState;
        bool printedHeader;
    };
    printedHeader = false;
    printHeaderWrapper.printedHeader = &printedHeader;

    {
        const ScriptVisitCaptures captures = {&hasScriptFilter, &sscriptMatch, &foundMatch, &machine, &svarMatch, &printHeaderWrapper};
        void* memory = MemoryManager::Instance().GetThreadScrapHeap()->Allocate(sizeof(ScriptVisitorImpl), 8);
        ScriptVisitor visitor(memory ? ScriptVisitorImpl::Bind(memory, captures) : nullptr);
        machine.machine->ForEachBoundObject(ahObj, visitor);
        visitor.Reset();
    }

    if (!foundMatch)
    {
        if (!*printHeaderWrapper.printedHeader)
        {
            *printHeaderWrapper.printedHeader = true;
            TESScriptFunctions_Console_lambda_8698aa50_operator_call(*reinterpret_cast<void**>(printHeaderWrapper.printHeader));
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("--- Papyrus ---------------------------------");
        }
        const char* message =
            (hasScriptFilter || hasMemberFilter) ? "No matches found" : "No papyrus scripts attached";
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(message);
    }

    BSFixedString_dtor(&svarMatch);
    BSFixedString_dtor(&sscriptMatch);
}
