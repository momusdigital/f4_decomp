// Functions of Havok/behavior/script/hkbScriptInternal in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <string.h>
#include <stdio.h>
#include <stdarg.h>
#include <share.h>
#include <intrin.h>
#include <ctype.h>
#include <stddef.h>
#include <cstddef>
#include <cstdint>
#include <stdlib.h>

// @f4 0x141a130a0  Havok/script/vm/debugger/Debugger.cpp:201
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
};


void hkbInternal_hks_Debugger_OnRuntimeProfileStats(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((vc0*)((__int64)(self)))->s12();
    return;
}

// @f4 0x141a130b0  Havok/script/vm/debugger/Debugger.cpp:229
namespace ns_hkbInternal_hks_Debugger_OnLuaAssertion {
// Havok Script (hks) debugger: the private hook the interpreter calls when a Lua assertion fails. The hks types are
// not in the shared headers yet; the stand-ins below carry the offsets the code needs.

namespace hkbInternal
{
struct hksInstruction;
struct lua_State;

// Debug information about one active function (filled by hksi_lua_getinfo).
struct lua_Debug
{
    int event;                 // 0x00
    const char* name;          // 0x08
    const char* namewhat;      // 0x10
    const char* what;          // 0x18
    const char* source;        // 0x20
    int currentline;           // 0x28
    int nups;                  // 0x2C
    int nparams;               // 0x30
    int ishksfunc;             // 0x34
    int linedefined;           // 0x38
    int lastlinedefined;       // 0x3C
    char short_src[512];       // 0x40
    int callstack_level;       // 0x240
    int is_tail_call;          // 0x244
};

int hksi_lua_getstack(lua_State* s, int level, lua_Debug* ar);
int hksi_lua_getinfo(lua_State* s, const char* what, lua_Debug* ar);

namespace hks
{
class Debugger;
class DebugInstance;

// The interpreter's call stack: 24-byte records from m_records up to m_current.
class CallStack
{
public:
    struct ActivationRecord
    {
        void* m_base;
        const hksInstruction* m_returnAddress;
        int m_tailCallDepth;
        int m_numVarargs;
    };

    const hksInstruction* getPC(lua_State* s, int level) const;
    ptrdiff_t getLevel() const { return m_current - m_records; }

    ActivationRecord* m_records;   // 0x00
    ActivationRecord* m_last;      // 0x08
    ActivationRecord* m_current;   // 0x10
};
}

struct lua_State
{
    char m_pad0[0x18];
    hks::CallStack m_callStack;    // 0x18
};

namespace hks
{
class DebugInstance
{
public:
    int m_savedObjects;            // 0x00
    int m_keepAliveObjects;        // 0x04
    lua_State* m_activeState;      // 0x08
    lua_State* m_mainState;        // 0x10
    Debugger* m_owner;             // 0x18
};

class Debugger
{
public:
    enum CallBackActions { CALLBACK_CONTINUE };

    virtual ~Debugger();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual CallBackActions OnPausedCallback(DebugInstance* instance, const char* source, int line);  // 0x38
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual CallBackActions OnException(DebugInstance* instance, const char* source, int line, int errorCode, const char* errorMessage);  // 0x58
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual CallBackActions OnLuaAssertionCallback(DebugInstance* instance, const char* source, int line, const char* errorMessage);  // 0x78

    const hksInstruction* m_entryPC;   // 0x08

private:
    void HandleCallBackAction(DebugInstance* instance, CallBackActions action);
    void OnLuaAssertion(DebugInstance* instance, const char* errorMessage);
};

// Records the entry pc for the duration of a callback if none is recorded yet; Restore() clears it again.
// Q14: the scope is closed by an explicit Restore() call: a destructor would need an exception frame here.
class Debugger_manageEntryPC
{
public:
    Debugger_manageEntryPC(Debugger* debugger, lua_State* s);
    void Restore();
    Debugger* m_debugger;
};

Debugger_manageEntryPC::Debugger_manageEntryPC(Debugger* debugger, lua_State* s)
{
    if (!debugger->m_entryPC)
    {
        m_debugger = debugger;
        const hksInstruction* pc = 0;
        // Q14: the level is kept as a 64-bit value and cut to int where it is used; an int variable
        // puts the call-stack difference in another register.
        ptrdiff_t level = s->m_callStack.getLevel();
        if ((int)level >= 0)
            pc = s->m_callStack.getPC(s, (int)level);
        debugger->m_entryPC = pc == 0 ? (const hksInstruction*)-1 : pc;
    }
    else
    {
        m_debugger = 0;
    }
}

void Debugger_manageEntryPC::Restore()
{
    if (m_debugger)
        m_debugger->m_entryPC = 0;
}

// src: PC_PDB_2019 0x141a130b0
void Debugger::OnLuaAssertion(DebugInstance* instance, const char* errorMessage)
{
    lua_State* s = instance->m_activeState;
    // Q14: the scope is handed the member expression, not the local.
    Debugger_manageEntryPC scope(this, instance->m_activeState);
    lua_Debug record;
    hksi_lua_getstack(s, 0, &record);
    hksi_lua_getinfo(s, "nSlu", &record);
    HandleCallBackAction(instance, OnLuaAssertionCallback(instance, record.short_src, record.currentline, errorMessage));
    scope.Restore();
}
}
}
}   // namespace ns_hkbInternal_hks_Debugger_OnLuaAssertion

// @f4 0x141a131b0  Havok/script/vm/debugger/Debugger.cpp:166
namespace ns_hkbInternal_hks_Debugger_HandleCallBackAction {
struct Debugger
{
    uint64_t unk00;
    uint64_t m_entryPC;
    union
    {
        uint64_t all;
        struct
        {
            uint32_t code;
            uint32_t high;
        } parts;
    } state;
    void* m_targetState;
};

struct DebugInstance
{
    uint64_t unk00;
    void* m_activeState;
    uint64_t m_mainState;
    uint64_t m_owner;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t stored_Hook_return_addr;
    uint32_t m_debugStepLastLine;
};

struct lua_Debug
{
    uint64_t unk00;
    uint64_t name;
    uint64_t namewhat;
    uint64_t what;
    uint64_t source;
    uint32_t currentline;
    uint8_t buffer[0x224];
};

extern uint8_t str_l;

int hkbInternal_hksi_lua_getstack(void* object, int mode, lua_Debug* state);
void hkbInternal_hksi_lua_getinfo(void* object, const void* tag, lua_Debug* state);

void hkbInternal_hks_Debugger_HandleCallBackAction(Debugger* output, DebugInstance* instance, uint32_t action)
{
    void* payload = instance->m_activeState;

    switch (action)
    {
    case 0:
        output->state.parts.code = 0;
        break;
    case 1:
        output->m_targetState = 0;
        output->state.parts.high = 0xffffffff;
        output->state.parts.code = 1;
        break;
    case 2:
        output->m_targetState = payload;
        output->state.parts.high = 1;
        output->state.parts.code = 2;
        break;
    case 3:
    {
        lua_Debug record;
        if (hkbInternal_hksi_lua_getstack(payload, 0, &record) != 0)
            hkbInternal_hksi_lua_getinfo(payload, &str_l, &record);
        uint32_t value = record.currentline;
        output->m_targetState = payload;
        output->state.all = 3;
        instance->m_debugStepLastLine = value;
        break;
    }
    }
}
}   // namespace ns_hkbInternal_hks_Debugger_HandleCallBackAction

// @f4 0x141a13270  Havok/script/vm/debugger/Breakpoint.cpp:25
char hkbInternal_hks_as_lower(const char c)
{
    if (c >= 'A' && c <= 'Z')
        return c + 0x20;
    return c;
}

// @f4 0x141a133d0  Havok/script/vm/virtualmachine/debug/hooks.cpp:27
namespace ns_hkbInternal_hks_debug_checkLineAndCountImpl {
// src: PC_PDB_2019 0x141a133d0
// void hkbInternal::hks::debug_checkLineAndCountImpl(lua_State*, const HksClosure*, const hksInstruction*)
// (Havok Behavior script VM): before an instruction runs, calls the line hook when the instruction starts a new
// source line (or jumped backwards) and the count hook every baseCount instructions, then remembers the instruction.

namespace hkbInternal
{
    // src: PC_PDB_2019 (hkbInternal::hksInstruction)
    struct hksInstruction
    {
        unsigned int code;   // 00
    };

    namespace hks
    {
        // The line table of a function prototype.  Reasoned name (fields used here only).
        struct MethodDebugInfo
        {
            char unk00[0x08];
            int m_lineCount;     // 08
            int* m_lineInfo;     // 10 source line of each instruction
        };

        // src: PC_PDB_2019 (hkbInternal::hks::Method, reduced)
        struct Method
        {
            char unk00[0x18];
            unsigned int m_numInstructions;      // 18
            hksInstruction* m_instructions;      // 20
            char unk28[0x48 - 0x28];
            MethodDebugInfo* m_debug;            // 48

            int getLine(const hksInstruction* pc) const { return m_debug->m_lineInfo[pc - m_instructions]; }
            __forceinline bool isSameLine(const hksInstruction* a, const hksInstruction* b) const
            {
                const hksInstruction* begin = m_instructions;
                const hksInstruction* end = begin + m_numInstructions;
                if (a && a >= begin && a <= end && b && b >= begin && b <= end)
                    return m_debug->m_lineInfo[a - begin] == m_debug->m_lineInfo[b - begin];
                return false;
            }
        };

        // src: PC_PDB_2019 (hkbInternal::hks::HksClosure, reduced)
        struct HksClosure
        {
            char m_header[0x10];          // 00 ChunkHeader
            Method* m_method;             // 10
        };

        // src: PC_PDB_2019 (hkbInternal::hks::DebugHook, reduced)
        struct DebugHook
        {
            void* m_callback;                        // 00
            int m_mask;                              // 08
            int m_baseCount;                         // 0C
            int m_count;                             // 10
            const hksInstruction* m_lastInstruction; // 18
        };
    }

    // src: PC_PDB_2019 (hkbInternal::lua_State, reduced)
    struct lua_State
    {
        char unk00[0xc8];
        hks::DebugHook m_debugHook;   // C8
    };

    namespace hks
    {
        enum
        {
            HKS_HOOK_LINE = 2,
            HKS_HOOK_COUNT = 3,
            HKS_MASK_LINE = 1 << HKS_HOOK_LINE,
            HKS_MASK_COUNT = 1 << HKS_HOOK_COUNT,
        };

        void debug_hook_call(lua_State* s, int event, const hksInstruction* pc, int line);

        void debug_checkLineAndCountImpl(lua_State* s, const HksClosure* c, const hksInstruction* PC)
        {
            const hksInstruction* lastPc = s->m_debugHook.m_lastInstruction;
            if (s->m_debugHook.m_mask & HKS_MASK_LINE)
            {
                const Method* method = c->m_method;
                if (method->m_debug && method->m_debug->m_lineCount)
                {
                    if (PC < lastPc || !method->isSameLine(lastPc, PC))
                        debug_hook_call(s, HKS_HOOK_LINE, PC, c->m_method->getLine(PC));
                }
            }
            ++s->m_debugHook.m_count;
            if ((s->m_debugHook.m_mask & HKS_MASK_COUNT) && s->m_debugHook.m_count >= s->m_debugHook.m_baseCount)
            {
                debug_hook_call(s, HKS_HOOK_COUNT, PC, -1);
                s->m_debugHook.m_count = 0;
            }
            s->m_debugHook.m_lastInstruction = PC;
        }
    }
}
}   // namespace ns_hkbInternal_hks_debug_checkLineAndCountImpl

// @f4 0x141a13530  Havok/script/vm/platform/timers/hkstimerswin.inl:18
// src: PDB 1.10.155 (names and layouts of this function and its classes)

uint64_t hkbInternal_hks_getPerfCounter()
{
    LARGE_INTEGER count;
    QueryPerformanceCounter(&count);
    return count.QuadPart;
}

// @f4 0x141a13550  Havok/script/vm/platform/timers/hkstimerswin.inl:24
// src: PDB 1.10.155 (names and layouts of this function and its classes)

double hkbInternal_hks_getPerfCounterFreq(void)
{
    LARGE_INTEGER freq;
    QueryPerformanceFrequency(&freq);
    return (double)freq.QuadPart;
}

// @f4 0x141a138a0  Havok/script/vm/debugger/luastatedebuginstance.cpp:314
namespace ns_hkbInternal_hks_createEnvironment {
namespace hkbInternal
{
struct HksObject
{
    unsigned int t;
    void* v;
};

struct lua_State
{
    void* header[9];
    HksObject* top;
    HksObject* base;
};

void hksi_lua_createtable(lua_State* s, int narr, int nrec);
void hksi_lua_getfenv(lua_State* s, int index);
void hksi_lua_pushvalue(lua_State* s, int index);
void hksi_hks_pushnamedcclosure(lua_State* s, int (*fn)(lua_State*), int n, const char* name, int treatAsCFunc);
void hksi_lua_setfield(lua_State* s, int index, const char* key);
int hksi_lua_setmetatable(lua_State* s, int index);

namespace hks
{
int debuggerIndexMeta(lua_State* s);
int debuggerNewIndexMeta(lua_State* s);
void createEnvironment(lua_State* s, void* stackEntry);
}
}

namespace
{
inline int GetTop(hkbInternal::lua_State* s)
{
    return static_cast<int>(s->top - s->base);
}
}

// src: PC_PDB_2019 0x141a138a0
void hkbInternal::hks::createEnvironment(lua_State* s, void* stackEntry)
{
    int functionIndex = GetTop(s) - 1;
    hksi_lua_createtable(s, 0, 0);
    int newIndexTable = GetTop(s);
    hksi_lua_createtable(s, 0, 0);
    int metaTable = GetTop(s);
    hksi_lua_createtable(s, 0, 0);
    int indexTable = GetTop(s);
    hksi_lua_getfenv(s, functionIndex);

    HksObject* slot = s->top;
    slot->v = stackEntry;
    slot->t = 2;
    s->top = slot + 1;

    hksi_lua_pushvalue(s, functionIndex);
    hksi_hks_pushnamedcclosure(s, debuggerIndexMeta, 3, "debuggerIndexMeta", 0);
    hksi_lua_setfield(s, indexTable, "__index");
    hksi_lua_setmetatable(s, metaTable);

    hksi_lua_createtable(s, 0, 0);
    int environment = GetTop(s);
    hksi_lua_pushvalue(s, metaTable);
    hksi_lua_setfield(s, environment, "__index");
    hksi_lua_pushvalue(s, metaTable);
    hksi_lua_pushvalue(s, newIndexTable);
    hksi_hks_pushnamedcclosure(s, debuggerNewIndexMeta, 2, "debuggerNewIndexMeta", 0);
    hksi_lua_setfield(s, environment, "__newindex");

    HksObject* top = s->top;
    *top = top[-1];
    s->top = top + 1;
    hksi_lua_setmetatable(s, environment);
}
}   // namespace ns_hkbInternal_hks_createEnvironment

// @f4 0x141a13a40  Havok/script/vm/debugger/luastatedebuginstance.cpp:190
namespace ns_hkbInternal_hks_runSideEffects {
// Havok script runtime: stack object and state.
// Field names and offsets follow the 1.10.155 PDB layout.
struct HksValue
{
    void* ptr;
};

struct HksObject
{
    unsigned int t;
    HksValue v;
};

struct lua_State
{
    char reserved[0x48];
    HksObject* top;
    HksObject* base;
};

struct lua_Debug;

extern const char str_KDB[];  // "KDB"

void  hkbInternal_hksi_luaL_checkstack(lua_State* s, int n, const char* message);
void  hkbInternal_hksi_lua_getfenv(lua_State* s, int functionIndex);
int   hkbInternal_hksi_lua_next(lua_State* s, int tableIndex);
const char* hkbInternal_hks_obj_tolstring(lua_State* s, HksObject* object, unsigned __int64* length);
void  hkbInternal_hksi_lua_setfield(lua_State* s, int fieldIndex, const char* name);
int   hkbInternal_hks_applyToLocals(lua_State* s, lua_Debug* stackEntry, int mode);
int   hkbInternal_hks_applyToUpValues(lua_State* s, int functionIndex, int mode);

namespace hkbInternal { namespace hks {

// src: PC_PDB_2019 0x141a13a40
void runSideEffects(lua_State* s, lua_Debug* stackEntry, int functionIndex, int NilTable, int DiffTable)
{
    hkbInternal_hksi_luaL_checkstack(s, 5, str_KDB);
    hkbInternal_hksi_lua_getfenv(s, functionIndex);

    HksObject* first = s->top;
    __int64 fieldIndex = ((char*)first - (char*)s->base) >> 4;
    first->t = 0;
    s->top = first + 1;

    while (hkbInternal_hksi_lua_next(s, DiffTable) != 0)
    {
        if (hkbInternal_hks_applyToLocals(s, stackEntry, 0) == 0 && hkbInternal_hks_applyToUpValues(s, functionIndex, 0) == 0)
        {
            HksObject* key = s->top - 2;
            if (key >= s->base)
            {
                const char* name = hkbInternal_hks_obj_tolstring(s, key, nullptr);
                if (name != nullptr && strlen(name) != 0)
                {
                    HksObject* dest = s->top;
                    *dest = *(dest - 1);
                    s->top = dest + 1;
                    hkbInternal_hksi_lua_setfield(s, (int)fieldIndex, name);
                }
            }
        }
        --s->top;
    }

    HksObject* nil = s->top;
    nil->t = 0;
    s->top = nil + 1;

    while (hkbInternal_hksi_lua_next(s, NilTable) != 0)
    {
        if (hkbInternal_hks_applyToLocals(s, stackEntry, 1) == 0 && hkbInternal_hks_applyToUpValues(s, functionIndex, 1) == 0)
        {
            HksObject* key = s->top - 2;
            if (key >= s->base)
            {
                const char* name = hkbInternal_hks_obj_tolstring(s, key, nullptr);
                if (name != nullptr && strlen(name) != 0)
                {
                    HksObject* nilTop = s->top;
                    nilTop->t = 0;
                    s->top = nilTop + 1;
                    hkbInternal_hksi_lua_setfield(s, (int)fieldIndex, name);
                }
            }
        }
        --s->top;
    }
    --s->top;
}

} }
}   // namespace ns_hkbInternal_hks_runSideEffects

// @f4 0x141a13c40  Havok/script/vm/debugger/luastatedebuginstance.cpp:108
namespace ns_hkbInternal_hks_applyToLocals {
namespace hkbInternal
{
struct lua_Debug;

struct HksObject
{
    unsigned int t;
    void* v;
};

struct HksClosure
{
    void* header[3];
    void* env;
    void* reserved[2];
    HksObject upvalues[1];
};

struct global_State
{
    char reserved[0x1c8];
    HksObject registry;
};

struct lua_State
{
    void* header[2];
    global_State* globalState;
    void* reserved[6];
    HksObject* top;
    HksObject* base;
    void* callInfo[3];
    HksObject globals;
    HksObject env;
};

const char* hks_obj_tolstring(lua_State* s, HksObject* o, unsigned __int64* len);
const char* hksi_lua_getlocal(lua_State* s, lua_Debug* ar, int n);
const char* hksi_lua_setlocal(lua_State* s, lua_Debug* ar, int n);

namespace hks
{
int applyToLocals(lua_State* s, lua_Debug* stackEntry, int setNil);
}
}

using namespace hkbInternal;

namespace
{
const int kRegistryIndex = -10000;
const int kEnvironIndex = -10001;
const int kGlobalsIndex = -10002;

inline int GetTop(lua_State* s)
{
    return static_cast<int>(s->top - s->base);
}

inline void Pop(lua_State* s)
{
    --s->top;
}

inline const char* ToString(lua_State* s, int index)
{
    HksObject* o = s->top + index;
    if (o < s->base)
        return 0;
    return hks_obj_tolstring(s, o, 0);
}
}

// src: PC_PDB_2019 0x141a13c40
int hkbInternal::hks::applyToLocals(lua_State* s, lua_Debug* stackEntry, int setNil)
{
    int top = GetTop(s);
    const char* name = ToString(s, -2);

    int count = 0;
    for (int i = 1; hksi_lua_getlocal(s, stackEntry, i); ++i)
    {
        Pop(s);
        ++count;
    }

    const char* localName = hksi_lua_getlocal(s, stackEntry, count);
    while (count > 0)
    {
        Pop(s);
        if (strcmp(name, localName) == 0)
        {
            if (setNil)
            {
                HksObject* slot = s->top;
                slot->t = 0;
                s->top = slot + 1;
            }
            else
            {
                HksObject* o;
                if (top > kRegistryIndex)
                {
                    if (top > 0)
                        o = s->base + top - 1;
                    else
                        o = s->top + top;
                }
                else if (top == kRegistryIndex)
                    o = &s->globalState->registry;
                else if (top == kGlobalsIndex)
                    o = &s->globals;
                else if (top == kEnvironIndex)
                {
                    HksClosure* function = static_cast<HksClosure*>(s->base[-1].v);
                    void* env = function->env;
                    o = &s->env;
                    o->t = 5;
                    s->env.v = env;
                }
                else
                {
                    HksClosure* function = static_cast<HksClosure*>(s->base[-1].v);
                    o = &function->upvalues[kGlobalsIndex - top - 1];
                }
                HksObject* slot = s->top;
                *slot = *o;
                s->top = slot + 1;
            }
            hksi_lua_setlocal(s, stackEntry, count);
            return 1;
        }
        localName = hksi_lua_getlocal(s, stackEntry, --count);
    }
    return 0;
}
}   // namespace ns_hkbInternal_hks_applyToLocals

// @f4 0x141a13e30  Havok/script/vm/debugger/luastatedebuginstance.cpp:150
namespace ns_hkbInternal_hks_applyToUpValues {
// src: PC_PDB_2019 0x141a13e30
// hkbInternal::hks::applyToUpValues (Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp): finds the upvalue of the function
// at funcIndex named by the string at stack slot -2 and sets it to the value on top of the stack (or to nil).

namespace hkbInternal
{
    struct HksTable;

    // src: hks (HksObject: type tag, then the value)
    struct HksObject
    {
        unsigned int t;
        union
        {
            void* ptr;
            HksTable* table;
        } v;
    };

    namespace hks
    {
        // src: hks (HksGlobal, reduced)
        struct HksGlobal
        {
            char pad0[0x1c8];
            HksObject m_registry;   // 1c8
        };

        // src: hks (ApiStack)
        struct ApiStack
        {
            HksObject* top;     // 00
            HksObject* base;    // 08
        };

        // src: hks (cclosure, reduced)
        struct cclosure
        {
            char pad0[0x18];
            HksTable* m_env;            // 18
            char pad20[0x10];
            HksObject m_upvalues[1];    // 30
        };
    }

    // src: hks (lua_State, reduced)
    struct lua_State
    {
        char pad0[0x10];
        hks::HksGlobal* m_global;   // 10
        char pad18[0x30];
        hks::ApiStack m_apistack;   // 48
        char pad58[0x18];
        HksObject globals;          // 70
        HksObject m_cEnv;           // 80
    };

    const char* hks_obj_tolstring(lua_State* s, HksObject* obj, unsigned __int64* len);
    const char* hksi_lua_getupvalue(lua_State* s, int funcindex, int n);
    const char* hksi_lua_setupvalue(lua_State* s, int funcindex, int n);

    namespace hks
    {
        int applyToUpValues(lua_State* s, int functionIndex, int setNil)
        {
            int valueIndex = (int)(s->m_apistack.top - s->m_apistack.base);
            HksObject* nameObj = s->m_apistack.top - 2;
            const char* name = nameObj < s->m_apistack.base ? 0 : hks_obj_tolstring(s, nameObj, 0);
            int n = 1;
            const char* upName;
            while ((upName = hksi_lua_getupvalue(s, functionIndex, n)) != 0)
            {
                s->m_apistack.top -= 1;
                if (strcmp(name, upName) == 0)
                {
                    if (setNil)
                    {
                        HksObject* top = s->m_apistack.top;
                        top->t = 0;
                        s->m_apistack.top = top + 1;
                    }
                    else
                    {
                        const HksObject* o;
                        if (valueIndex > -10000)
                        {
                            if (valueIndex > 0)
                                o = s->m_apistack.base + valueIndex - 1;
                            else
                                o = s->m_apistack.top + valueIndex;
                        }
                        else if (valueIndex == -10000)
                        {
                            o = &s->m_global->m_registry;
                        }
                        else if (valueIndex == -10002)
                        {
                            o = &s->globals;
                        }
                        else if (valueIndex == -10001)
                        {
                            HksObject* env = &s->m_cEnv;
                            HksTable* pEnv = ((cclosure*)s->m_apistack.base[-1].v.ptr)->m_env;
                            env->t = 5;
                            s->m_cEnv.v.table = pEnv;
                            o = env;
                        }
                        else
                        {
                            cclosure* pFunc = (cclosure*)s->m_apistack.base[-1].v.ptr;
                            o = &pFunc->m_upvalues[-10003 - valueIndex];
                        }
                        HksObject* top = s->m_apistack.top;
                        *top = *o;
                        s->m_apistack.top = top + 1;
                    }
                    hksi_lua_setupvalue(s, functionIndex, n);
                    return 1;
                }
                ++n;
            }
            return 0;
        }
    }
}
}   // namespace ns_hkbInternal_hks_applyToUpValues

// @f4 0x141a13fe0  Havok/script/vm/debugger/luastatedebuginstance.cpp:241
namespace ns_hkbInternal_hks_debuggerNewIndexMeta {
namespace hkbInternal
{
namespace hks
{
struct cclosure; // src: PC_PDB_2019
}

struct HksObject // src: PC_PDB_2019
{
    enum Type
    {
        TypeMask = 0xf,
        Nil = 0,
        Number = 3
    };

    Type type;
    uint32_t typeData;
    union
    {
        float number;
        hks::cclosure* closure;
    } value;
};

namespace hks
{
struct cclosure
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    HksObject assignedValues; // src: reasoned from the table used for ordinary assignments
    HksObject nilKeys;        // src: reasoned from the table used to record nil assignments
};
}

struct lua_State // src: PC_PDB_2019
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    HksObject* top;
    HksObject* base;
};

void hks_obj_settable(lua_State* L, const HksObject* table, const HksObject* key,
                      const HksObject* value); // src: PC_PDB_2019 0x141a0b830

namespace hks
{
// src: PC_PDB_2019 0x141a13fe0
int debuggerNewIndexMeta(lua_State* L)
{
    HksObject* base = L->base;
    HksObject* top = L->top;
    const HksObject* table;
    if (&base[2] < top && (base[2].type & HksObject::TypeMask) == HksObject::Nil)
    {
        ++top;
        top[-1] = base[1];
        L->top = top;
        top = L->top + 1;
        HksObject& value = top[-1];
        value.value.number = 0.0f;
        value.type = HksObject::Number;
        base = L->base;
        L->top = top;
        table = &base[-1].value.closure->nilKeys;
    }
    else
    {
        table = &base[-1].value.closure->assignedValues;
    }

    hks_obj_settable(L, table, top - 2, top - 1);
    L->top -= 2;
    return 0;
}
}
}
}   // namespace ns_hkbInternal_hks_debuggerNewIndexMeta

// @f4 0x141a14070  Havok/script/vm/debugger/luastatedebuginstance.cpp:263
namespace ns_hkbInternal_hks_debuggerIndexMeta {
namespace hkbInternal
{
    // A Havok Script value: its type tag and its payload.
    struct HksObject
    {
        unsigned int t;
        void* v;
    };

    struct lua_Debug;

    // The script function being called: its environment table and its first upvalue.
    struct HksClosure
    {
        void* m_next;
        size_t m_size;
        void* m_function;
        void* m_name;
        size_t m_numUpvalues;
        void* m_debugInfo;
        HksObject m_env;
        HksObject m_upvalue;
    };

    struct CallStack
    {
        void* m_records;
        void* m_lastrecord;
        void* m_current;
        const void* m_current_lua_pc;
        const void* m_hook_return_addr;
        int m_hook_level;
    };

    struct ApiStack
    {
        HksObject* top;
        HksObject* base;
        HksObject* alloc_top;
        HksObject* bottom;
    };

    struct lua_State
    {
        void* m_next;
        size_t m_size;
        void* m_global;
        CallStack m_callStack;
        ApiStack m_apistack;
    };

    const char* hks_obj_tolstring(lua_State* s, HksObject* obj, size_t* len);
    HksObject hks_obj_gettable(lua_State* s, HksObject table, const HksObject* key);
    const char* lua_getlocal(lua_State* s, lua_Debug* ar, int n);
    const char* lua_getupvalue(lua_State* s, int funcindex, int n);

    namespace hks
    {
        // Type tags of the script values this function reads.
        const unsigned int TLIGHTUSERDATA = 2;
        const unsigned int TUSERDATA = 7;
        // The pseudo-index of the function whose upvalues are searched.
        const int FUNCTION_UPVALUE_INDEX = -10005;
        // Size of a full userdata's header in front of its data.
        const int USERDATA_HEADER_SIZE = 0x20;

        // __index for the debugger's evaluation environment: looks the key up among the locals, then the upvalues,
        // then the globals of the function being debugged.
        // src: PC_PDB_2019 0x141a14070
        int debuggerIndexMeta(lua_State* L)
        {
            HksObject* keyObject = L->m_apistack.base + 1;
            const char* key = keyObject >= L->m_apistack.top ? NULL : hks_obj_tolstring(L, keyObject, NULL);

            lua_Debug* ar = NULL;
            const HksClosure* closure = static_cast<const HksClosure*>((L->m_apistack.base - 1)->v);
            const unsigned int type = closure->m_upvalue.t & 0xf;
            if (type == TUSERDATA)
            {
                ar = reinterpret_cast<lua_Debug*>(static_cast<char*>(closure->m_upvalue.v) + USERDATA_HEADER_SIZE);
            }
            else if (type == TLIGHTUSERDATA)
            {
                ar = static_cast<lua_Debug*>(closure->m_upvalue.v);
            }

            const char* name;
            for (int i = 1; (name = lua_getlocal(L, ar, i)) != NULL; i++)
            {
                if (name[0] != '(' && strcmp(name, key) == 0)
                {
                    return 1;
                }
                L->m_apistack.top--;
            }

            for (int i = 1; (name = lua_getupvalue(L, FUNCTION_UPVALUE_INDEX, i)) != NULL; i++)
            {
                if (strlen(name) != 0 && strcmp(name, key) == 0)
                {
                    return 1;
                }
                L->m_apistack.top--;
            }

            const HksClosure* function = static_cast<const HksClosure*>((L->m_apistack.base - 1)->v);
            L->m_apistack.top[-1] = hks_obj_gettable(L, function->m_env, L->m_apistack.top - 1);
            return 1;
        }
    }
}
}   // namespace ns_hkbInternal_hks_debuggerIndexMeta

// @f4 0x141a14200  Havok/script/vm/debugger/netTransportTCPIP.cpp:32
void* hkbInternal_hks_Debugger_Allocate(void*, int, int, int);
int hkbInternal_hks_netTransportTCPIP_ctor(void*, void*, int, int);

int hkbInternal_hks_netTransport_Create(void* apArg1, int apArg2, unsigned char apArg3)
{
    void* result = hkbInternal_hks_Debugger_Allocate(apArg1, 0, 0, 0x40);
    if (result == 0)
    {
        return 0;
    }
    return hkbInternal_hks_netTransportTCPIP_ctor(result, apArg1, apArg2, apArg3);
}

// @f4 0x141a14270  Havok/script/vm/debugger/netTransportTCPIP.cpp:43
namespace ns_hkbInternal_hks_netTransport_Destroy {
struct Debugger {
    unsigned long long opaque;
};

class netTransport {
public:
    virtual void v00(int zero);

    Debugger* m_parent;   // +0x08
};

extern void hkbInternal_hks_Debugger_Allocate(Debugger* parent, netTransport* transport,
                          int size, int zero);

// src: PC_PDB_2019 0x141a14270
void hkbInternal_hks_netTransport_Destroy(netTransport* transport)
{
    transport->v00(0);
    return hkbInternal_hks_Debugger_Allocate(transport->m_parent, transport, 0x40, 0);
}
}   // namespace ns_hkbInternal_hks_netTransport_Destroy

// @f4 0x141a142a0  Havok/script/vm/debugger/netTransport.cpp:54
namespace ns_hkbInternal_hks_netTransport_ctor {
struct netTransport;

struct netTransport
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    uint8_t pad14[0x4];
    void* m18; // +0x18
    void* m20; // +0x20
};

extern unsigned char hkbInternal_hks_netTransport_vftable[];

netTransport* hkbInternal_hks_netTransport_ctor(netTransport* apArg1, void* parent)
{
    apArg1->m8 = parent;
    apArg1->m0 = hkbInternal_hks_netTransport_vftable;
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    return apArg1;
}
}   // namespace ns_hkbInternal_hks_netTransport_ctor

// @f4 0x141a142d0  Havok/script/vm/debugger/netTransport.cpp:41
namespace ns_hkbInternal_hks_netTransport_dtor {
extern void* hkbInternal_hks_netTransport_vftable;

void hkbInternal_hks_Debugger_Allocate(void* a, void* b, void* c, int d);

struct netTransport
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
};

void hkbInternal_hks_netTransport_dtor(netTransport* self)
{
    void* p18 = self->unk18;
    self->vtable = &hkbInternal_hks_netTransport_vftable;
    if (p18 != 0)
    {
        void* p20 = self->unk20;
        void* p08 = self->unk08;
        hkbInternal_hks_Debugger_Allocate(p08, p18, p20, 0);
    }
}
}   // namespace ns_hkbInternal_hks_netTransport_dtor

// @f4 0x141a14300  Havok/script/vm/debugger/netTransport.cpp:18
namespace ns_hkbInternal_hks_netTransport_testBufferOverFlow {
extern uint64_t hkbInternal_hks_Debugger_Allocate(uint64_t, uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_netTransport_testBufferOverFlow(int64_t self,uint64_t reqSize,bool copyContents)
{
  uint64_t allocate;

  if (*(uint64_t *)(self + 0x20) < reqSize) {
    allocate = hkbInternal_hks_Debugger_Allocate((uint64_t)(*(uint64_t *)(self + 8)), (uint64_t)(0), (uint64_t)(0), (uint64_t)(reqSize));
    if (*(int64_t *)(self + 0x18) != 0) {
      if (copyContents != '\0') {
        memcpy((void *)(allocate), (const void *)(*(int64_t *)(self + 0x18)), (size_t)(*(uint64_t *)(self + 0x20)));
      }
      hkbInternal_hks_Debugger_Allocate((uint64_t)(*(uint64_t *)(self + 8)), (uint64_t)(*(uint64_t *)(self + 0x18)), (uint64_t)(*(uint64_t *)(self + 0x20)), (uint64_t)(0));
    }
    *(uint64_t *)(self + 0x18) = allocate;
    *(uint64_t *)(self + 0x20) = reqSize;
  }
  return;
}
}   // namespace ns_hkbInternal_hks_netTransport_testBufferOverFlow

// @f4 0x141a144d0  Havok/script/vm/debugger/nettransportmscommon.cpp:90
namespace ns_hkbInternal_hks_netTransportTCPIP_Send {
extern "C" unsigned long (__stdcall* imp_htonl)(unsigned long hostlong);   // __imp_htonl
extern "C" int (__stdcall* imp_send)(uintptr_t s, const char* buf, int len, int flags);   // __imp_send

namespace hkbInternal { namespace hks {
inline uint64_t htonll(uint64_t v) {
    union { uint64_t u64; uint32_t u32[2]; } x;
    x.u64 = v;
    uint32_t lo = x.u32[0];
    x.u32[0] = imp_htonl(static_cast<uint32_t>(x.u64 >> 32));
    x.u32[1] = imp_htonl(lo);
    return x.u64;
}
class netTransport {
public:
    virtual ~netTransport();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual int Error();
    virtual int Send(size_t len, const char* data);
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};
class netTransportTCPIP : public netTransport {
public:
    struct Header {
        char magic[8];
        uint64_t size;
    };
    virtual int Send(size_t len, const char* data);
    uintptr_t m_sock;   // 30
    int m_port;         // 38
    int m_errorCode;    // 3c
};
}}

using namespace hkbInternal::hks;

// src: PC_PDB_2019 0x141a144d0
int netTransportTCPIP::Send(size_t len, const char* data) {
    Header header;
    header.size = htonll(static_cast<uint32_t>(len));
    memset(header.magic, 'l', sizeof(header.magic));
    if (imp_send(m_sock, reinterpret_cast<const char*>(&header), sizeof(header), 0) != sizeof(header))
        return Error();
    unsigned int sent = 0;
    int r = 0;
    do {
        if (sent >= len)
            break;
        r = imp_send(m_sock, data + sent, static_cast<int>(len - sent), 0);
        sent += r;
    } while (r >= 0);
    if (r < 0 || sent != len)
        return Error();
    return 0;
}
}   // namespace ns_hkbInternal_hks_netTransportTCPIP_Send

// @f4 0x141a145b0  Havok/script/vm/debugger/netTransportTCPIP.cpp:95
namespace ns_hkbInternal_hks_netTransportTCPIP_Poll {
// src: PC_PDB_2019 0x141a145b0

struct timeval {
    int tv_sec;
    int tv_usec;
};

struct fd_set {
    unsigned int fd_count;
    unsigned __int64 fd_array[64];
};

extern "C" {
__declspec(dllimport) int __stdcall select(int nfds, fd_set* readfds, fd_set* writefds, fd_set* exceptfds, const struct timeval* timeout);
#ifdef __clang__   // winsock.h declares it too, with its own fd_set
int f4_WSAFDIsSet(unsigned __int64 fd, fd_set* set) __asm__("__WSAFDIsSet");
#define __WSAFDIsSet f4_WSAFDIsSet
#else
int __WSAFDIsSet(unsigned __int64 fd, fd_set* set);
#endif
}

namespace hkbInternal {
namespace hks {

class Debugger;

class netTransport {
public:
    enum Status : int {
        NOT_SETUP = 0,
        SETUP_FAILED = 1,
        NO_CLIENT = 2,
        NEW_CLIENT = 3,
        HAVE_CLIENT = 4
    };

    virtual void dtr_netTransport();
    virtual int Receive(unsigned __int64*, char**);
    virtual int Send(unsigned __int64, const char*);
    virtual int Poll(int);
    virtual int CheckForNewClient();
    virtual void Shutdown();
    virtual int Disconnect();
    virtual int StartNetworking();

    Debugger* m_parent;
    Status m_status;
    char* m_recvBuffer;
    unsigned __int64 m_recvBufferSize;
    bool m_haveDataOnSock;
};

class netTransportTCPIP : public netTransport {
public:
    virtual int Poll(int msTimeout); // src: PC_PDB_2019 0x141a145b0

    unsigned __int64 m_sock;
    int m_port;
    int m_errorCode;

private:
    static int isInvalidSocket(unsigned __int64 sock);
};

int netTransportTCPIP::Poll(int msTimeout) {
    unsigned __int64 sock = m_sock;
    m_haveDataOnSock = false;

    timeval tv;
    tv.tv_sec = (int)((double)msTimeout * 0.001);
    tv.tv_usec = 1000 * (msTimeout - 1000 * tv.tv_sec);

    fd_set reader;
    reader.fd_count = 0;

    fd_set exception;
    exception.fd_count = 0;

    if (isInvalidSocket(sock) != 0) {
        return 0;
    }

    reader.fd_array[0] = sock;
    reader.fd_count = 1;
    exception.fd_array[0] = sock;
    exception.fd_count = 1;

    if (select(0, &reader, nullptr, &exception, &tv) <= 0) {
        return 0;
    }

    if (__WSAFDIsSet(m_sock, &reader) != 0) {
        if (m_status == HAVE_CLIENT) {
            m_haveDataOnSock = true;
        } else {
            m_status = NEW_CLIENT;
        }
        return 1;
    }

    if (__WSAFDIsSet(m_sock, &exception) != 0) {
        if (m_status == NO_CLIENT) {
            Shutdown();
            return -1;
        }
        return Disconnect();
    }

    return 0;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_netTransportTCPIP_Poll

// @f4 0x141a14720  Havok/script/vm/debugger/netTransportTCPIP.cpp:279
namespace ns_hkbInternal_hks_netTransportTCPIP_CheckForNewClient {
struct netTransportTCPIP;

struct netTransportTCPIP
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void* vf5();
    uint8_t pad8[0x8];
    int m10; // +0x10
    uint8_t pad14[0x1c];
    void* m30; // +0x30
};

void* hkbInternal_hks_netTransportTCPIP_resetSocket(netTransportTCPIP*);
int hkbInternal_hks_netTransportTCPIP_getNetworkErrorCode(netTransportTCPIP*);
int hkbInternal_hks_netTransportTCPIP_isInvalidSocket(void*);
void* hkbInternal_hks_netTransportTCPIP_setBlocking(netTransportTCPIP*);
void* hkbInternal_setBuffLenImpl(void*, int);
void* hkbInternal_setNoLingerImpl(void*);
extern "C" __declspec(dllimport) void* __stdcall accept(void*, int, int);

int hkbInternal_hks_netTransportTCPIP_CheckForNewClient(netTransportTCPIP* apArg1)
{
    if (((unsigned int)(apArg1->m10 - 2)) > 1)
    {
        return 0;
    }
    void* result = accept(apArg1->m30, 0, 0);
    int result2 = hkbInternal_hks_netTransportTCPIP_isInvalidSocket(result);
    if (result2 != 0)
    {
        int result3 = hkbInternal_hks_netTransportTCPIP_getNetworkErrorCode(apArg1);
        if (result3 != 0x2733)
        {
            int result4 = hkbInternal_hks_netTransportTCPIP_isInvalidSocket(apArg1->m30);
            if (result4 != 0)
            {
                apArg1->vf5();
                return -1;
            }
            apArg1->m10 = 2;
        }
        return 0;
    }
    hkbInternal_hks_netTransportTCPIP_resetSocket(apArg1);
    apArg1->m30 = result;
    hkbInternal_hks_netTransportTCPIP_setBlocking(apArg1);
    hkbInternal_setBuffLenImpl(apArg1->m30, 0x78000);
    hkbInternal_setNoLingerImpl(apArg1->m30);
    apArg1->m10 = 4;
    return 1;
}
}   // namespace ns_hkbInternal_hks_netTransportTCPIP_CheckForNewClient

// @f4 0x141a147f0  Havok/script/vm/debugger/netTransportTCPIP.cpp:230
namespace ns_hkbInternal_hks_netTransportTCPIP_Shutdown {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

extern "C" __declspec(dllimport) int __stdcall shutdown(unsigned __int64 s, int how);

namespace hkbInternal {
namespace hks {
class netTransportTCPIP
{
public:
    void Shutdown();
    void resetSocket();
    void* vtable;
    void* m_parent;
    int m_status;
    char* m_recvBuffer;
    unsigned __int64 m_recvBufferSize;
    bool m_haveDataOnSock;
    unsigned __int64 m_sock;
    int m_port;
    int m_errorCode;
};
}
}

void hkbInternal_hks_netTransportTCPIP_resetSocket(hkbInternal::hks::netTransportTCPIP*);

namespace hkbInternal {
namespace hks {
// src: PC_PDB_2019 0x141a147f0
void netTransportTCPIP::Shutdown()
{
    if (m_status > 1)
    {
        if (m_status == 4)
        {
            shutdown(m_sock, 2);
        }
        hkbInternal_hks_netTransportTCPIP_resetSocket(this);
        m_status = 0;
        return;
    }
    m_status = 0;
}
}
}
}   // namespace ns_hkbInternal_hks_netTransportTCPIP_Shutdown

// @f4 0x141a14840  Havok/script/vm/debugger/netTransportTCPIP.cpp:218
namespace ns_hkbInternal_hks_netTransportTCPIP_Disconnect {
// src: PC_PDB_2019 0x141a14840
// hkbInternal::hks::netTransportTCPIP::Disconnect

namespace hkbInternal { namespace hks {

class netTransportTCPIP
{
public:
    virtual void reservedSlot();
    virtual int Disconnect();

private:
    unsigned char m_state[0x08];    // 0x08
    int m_stateCode;                // 0x10
};

extern "C" void hkbInternal_hks_netTransportTCPIP_resetSocket(netTransportTCPIP* self);
extern "C" void hkbInternal_hks_netTransportTCPIP_SetupListeningSocket(netTransportTCPIP* self);

int netTransportTCPIP::Disconnect()
{
    hkbInternal_hks_netTransportTCPIP_resetSocket(this);
    hkbInternal_hks_netTransportTCPIP_SetupListeningSocket(this);
    m_stateCode = 2;
    return -1;
}

} } // namespace hkbInternal::hks
}   // namespace ns_hkbInternal_hks_netTransportTCPIP_Disconnect

// @f4 0x141a14870  Havok/script/vm/debugger/netTransportTCPIP.cpp:258
namespace ns_hkbInternal_hks_netTransportTCPIP_StartNetworking {
namespace hkbInternal { namespace hks {

class netTransport
{
public:
    virtual void vfn00();
    uint64_t unk08;
    int m_state;
    int unk14;
    uint64_t unk18[3];
};

class netTransportTCPIP : public netTransport
{
public:
    int hkbInternal_hks_netTransportTCPIP_StartNetworking();
private:
    int isNetworkingConfigured();
    int initializeNetworking();
    void SetupListeningSocket();
    uint64_t m_sock;
    int m_port;
    int m_errorCode;
};

// src: PC_PDB_2019 0x141a14870
int netTransportTCPIP::hkbInternal_hks_netTransportTCPIP_StartNetworking()
{
    if (!isNetworkingConfigured())
        initializeNetworking();
    if (m_state == 0)
    {
        SetupListeningSocket();
        if (m_errorCode == 0)
            m_state = 2;
    }
    return 0;
}

}}
}   // namespace ns_hkbInternal_hks_netTransportTCPIP_StartNetworking

// @f4 0x141a148c0  Havok/script/vm/debugger/netTransportTCPIP.cpp:245
namespace ns_hkbInternal_hks_netTransportTCPIP_ctor {
struct netTransportTCPIP;

struct netTransportTCPIP
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
    uint8_t pad14[0x1c];
    __int64 m30; // +0x30
    int m38; // +0x38
    int m3c; // +0x3c
};

extern unsigned char hkbInternal_hks_netTransportTCPIP_vftable[];
void hkbInternal_hks_netTransport_ctor(void*, void*, int, unsigned char);
void hkbInternal_hks_netTransportTCPIP_StartNetworking(void*);

void* hkbInternal_hks_netTransportTCPIP_ctor(netTransportTCPIP* apArg1, void* parent, int port, bool deferNetworkStartup)
{
    hkbInternal_hks_netTransport_ctor(apArg1, parent, port, deferNetworkStartup);
    apArg1->m38 = port;
    apArg1->m0 = hkbInternal_hks_netTransportTCPIP_vftable;
    apArg1->m30 = -1;
    apArg1->m3c = 0;
    apArg1->m10 = 0;
    if (deferNetworkStartup == 0)
    {
        hkbInternal_hks_netTransportTCPIP_StartNetworking(apArg1);
    }
    return apArg1;
}
}   // namespace ns_hkbInternal_hks_netTransportTCPIP_ctor

// @f4 0x141a14930  Havok/script/vm/debugger/netTransportTCPIP.cpp:170
namespace ns_hkbInternal_hks_netTransportTCPIP_resetSocket {
extern void* imp_shutdown;
extern void* imp_closesocket;

uint32_t hkbInternal_hks_netTransportTCPIP_isInvalidSocket(uintptr_t socket);

struct netTransportTCPIP
{
    char unk00[0x30];
    uintptr_t socket;
    void resetSocket();
};

void netTransportTCPIP::resetSocket()
{
    if (hkbInternal_hks_netTransportTCPIP_isInvalidSocket(socket) == 0)
    {
        ((void (__stdcall *)(uintptr_t, int))imp_shutdown)(socket, 2);
        ((void (__stdcall *)(uintptr_t))imp_closesocket)(socket);
        socket = (uintptr_t)-1;
    }
}
}   // namespace ns_hkbInternal_hks_netTransportTCPIP_resetSocket

// @f4 0x141a14980  Havok/script/vm/debugger/nettransportmscommon.cpp:20
extern void (*imp_WSAGetLastError)(void);

void hkbInternal_hks_netTransportTCPIP_getNetworkErrorCode(void)
{
    imp_WSAGetLastError();
    return;
}

// @f4 0x141a14990  Havok/script/vm/debugger/netTransportTCPIP.cpp:181
namespace ns_hkbInternal_hks_netTransportTCPIP_SetupListeningSocket {
extern "C" __declspec(dllimport) uint64_t __stdcall socket(int af, int type, int protocol);
extern "C" __declspec(dllimport) int __stdcall listen(uint64_t s, int backlog);

struct netTransportTCPIP {
    uint8_t unk00[0x10];
    uint32_t state;
    uint8_t unk14[0x1c];
    uint64_t socketHandle;
    uint32_t listenParam;
    uint32_t errorCode;
    void SetupListeningSocket();
};

int hkbInternal_hks_netTransportTCPIP_isInvalidSocket(uint64_t handle);
int hkbInternal_hks_netTransportTCPIP_setNonBlocking(netTransportTCPIP* listener);
int hkbInternal_bindImpl(uint64_t handle, uint32_t value);
void hkbInternal_hks_netTransportTCPIP_resetSocket(netTransportTCPIP* listener);

void netTransportTCPIP::SetupListeningSocket()
{
    socketHandle = socket(2, 1, 6);

    if (hkbInternal_hks_netTransportTCPIP_isInvalidSocket(socketHandle) != 0)
    {
        errorCode = 0xfffffff1;
        state = 1;
        return;
    }

    if (hkbInternal_hks_netTransportTCPIP_setNonBlocking(this) != 0)
        goto failed;

    if (hkbInternal_bindImpl(socketHandle, listenParam) != 0)
        goto failed;

    if (listen(socketHandle, 0x7fffffff) != 0)
        goto failed;

    return;

failed:
    hkbInternal_hks_netTransportTCPIP_resetSocket(this);
    errorCode = 0xfffffff0;
    state = 1;
}
}   // namespace ns_hkbInternal_hks_netTransportTCPIP_SetupListeningSocket

// @f4 0x141a14a20  Havok/script/vm/debugger/nettransportmscommon.cpp:25
namespace ns_hkbInternal_hks_netTransportTCPIP_isInvalidSocket {
// src: PC_PDB_2019 0x141a14a20
// hkbInternal::hks::netTransportTCPIP::isInvalidSocket
// The invalid socket value is the all-ones socket handle.

namespace hkbInternal
{
namespace hks
{
    class netTransportTCPIP
    {
    private:
        static int isInvalidSocket(unsigned __int64 sock);
    };
}
}

int hkbInternal::hks::netTransportTCPIP::isInvalidSocket(unsigned __int64 sock)
{
    return sock == (unsigned __int64)-1;
}
}   // namespace ns_hkbInternal_hks_netTransportTCPIP_isInvalidSocket

// @f4 0x141a14a30  Havok/script/vm/debugger/nettransporttcpipwin.cpp:24
namespace ns_hkbInternal_hks_netTransportTCPIP_isNetworkingConfigured {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::netTransportTCPIP), 64 bytes
class netTransportTCPIP {
private:
    int isNetworkingConfigured();
};

}
}

// No network transport is configured.
// src: PC_PDB_2019 0x141a14a30
int hkbInternal::hks::netTransportTCPIP::isNetworkingConfigured()
{
    return 0;
}
}   // namespace ns_hkbInternal_hks_netTransportTCPIP_isNetworkingConfigured

// @f4 0x141a14a40  Havok/script/vm/debugger/nettransporttcpipwin.cpp:29
#pragma push_macro("MAKEWORD")
namespace ns_hkbInternal_hks_netTransportTCPIP_initializeNetworking {
struct WSAData
{
    unsigned short wVersion;
    unsigned short wHighVersion;
    unsigned short iMaxSockets;
    unsigned short iMaxUdpDg;
    char* lpVendorInfo;
    char szDescription[257];
    char szSystemStatus[129];
};

typedef unsigned char BYTE;
typedef unsigned short WORD;
typedef unsigned long DWORD;
typedef unsigned __int64 ULONG_PTR;
typedef ULONG_PTR DWORD_PTR;
typedef WSAData WSADATA;
typedef WSADATA* LPWSADATA;
#define MAKEWORD(a, b)      ((WORD)(((BYTE)(((DWORD_PTR)(a)) & 0xff)) | ((WORD)((BYTE)(((DWORD_PTR)(b)) & 0xff))) << 8))

extern "C" __declspec(dllimport) int __stdcall WSAStartup(WORD wVersionRequested, LPWSADATA lpWSAData);

namespace hkbInternal { namespace hks {

class netTransport
{
public:
    char pad00[0x30];
};

class netTransportTCPIP : public netTransport
{
public:
    int initializeNetworking();

    unsigned __int64 m_sock;    // 0x30
    int m_port;                 // 0x38
    int m_errorCode;            // 0x3c
};

// src: PC_PDB_2019 0x141a14a40
int netTransportTCPIP::initializeNetworking()
{
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0)
        return -1;
    return 0;
}
}}
}   // namespace ns_hkbInternal_hks_netTransportTCPIP_initializeNetworking
#pragma pop_macro("MAKEWORD")

// @f4 0x141a14a70  Havok/script/vm/debugger/nettransportmscommon.cpp:30
namespace ns_hkbInternal_hks_netTransportTCPIP_setNonBlocking {
struct netTransportTCPIP
{
    uint64_t unk00;
    uint64_t m_parent;
    uint64_t unk10;
    uint64_t m_recvBuffer;
    uint64_t m_recvBufferSize;
    uint64_t unk28;
    SOCKET socket;
    int setNonBlocking();
};

extern "C" int (__stdcall* imp_ioctlsocket)(SOCKET s, long cmd, u_long* argp);

int netTransportTCPIP::setNonBlocking()
{
    u_long iMode = 1;
    return imp_ioctlsocket(socket, 0x8004667e, &iMode);
}
}   // namespace ns_hkbInternal_hks_netTransportTCPIP_setNonBlocking

// @f4 0x141a14aa0  Havok/script/vm/debugger/nettransportmscommon.cpp:36
namespace ns_hkbInternal_hks_netTransportTCPIP_setBlocking {
extern int (*imp_ioctlsocket)(SOCKET socket, long command, u_long* argument);

struct netTransportTCPIP
{
    uint64_t unk00;
    uint64_t m_parent;
    uint64_t unk10;
    uint64_t m_recvBuffer;
    uint64_t m_recvBufferSize;
    uint64_t unk28;
    SOCKET socket;
    int setBlocking();
};

int netTransportTCPIP::setBlocking()
{
    u_long iMode = 0;
    return imp_ioctlsocket(socket, 0x8004667e, &iMode);
}
}   // namespace ns_hkbInternal_hks_netTransportTCPIP_setBlocking

// @f4 0x141a14ad0  Havok/script/vm/debugger/netTransportTCPIP.cpp:51
namespace ns_hkbInternal_bindImpl {
struct StackObj20
{
    unsigned short m0; // +0x0
    unsigned short m2; // +0x2
    int m4; // +0x4
};

extern "C" __declspec(dllimport) void __stdcall bind(void*, void*, int);
extern "C" __declspec(dllimport) unsigned short __stdcall htons(int, unsigned short);

void hkbInternal_bindImpl(void* sock, unsigned short port, void* apArg3, void* apArg4)
{
    StackObj20 serverInf;
    serverInf.m2 = htons(port, port);
    serverInf.m4 = 0;
    serverInf.m0 = 2;
    bind(sock, &serverInf, 2 + 0xe);
}
}   // namespace ns_hkbInternal_bindImpl

// @f4 0x141a14b20  Havok/script/vm/debugger/netTransportTCPIP.cpp:61
namespace ns_hkbInternal_setBuffLenImpl {
// src: PC_PDB_2019 0x141a14b20

extern "C" __declspec(dllimport) int __stdcall setsockopt(
    unsigned __int64 s,
    int level,
    int optname,
    const char* optval,
    int optlen);

namespace hkbInternal {

int setBuffLenImpl(unsigned __int64 sock, int len) {
    return setsockopt(sock, 0xFFFF, 0x1001, reinterpret_cast<const char*>(&len), sizeof(len));
}

}
}   // namespace ns_hkbInternal_setBuffLenImpl

// @f4 0x141a14b60  Havok/script/vm/debugger/netTransportTCPIP.cpp:73
namespace ns_hkbInternal_setNoLingerImpl {
extern "C" int (__stdcall* imp_setsockopt)(SOCKET s, int level, int optname, const char* optval, int optlen);

int hkbInternal_setNoLingerImpl(SOCKET sock)
{
    int no_linger = 1;
    return imp_setsockopt(sock, 0xffff, 0x80, (const char*)&no_linger, 4);
}
}   // namespace ns_hkbInternal_setNoLingerImpl

// @f4 0x141a14bb0  Havok/script/vm/luaplus/luaplus.cpp:43
extern void hkbInternal_lua_pushfstring(uint64_t, uint64_t, uint64_t);
extern uint64_t hkbInternal_hks_obj_tolstring(uint64_t, uint64_t, uint64_t);
extern void hkbInternal_LuaPlus_ReportStackTrace(uint64_t, uint64_t);

void hkbInternal_LuaPlus_ReportBadArgument(int64_t L,uint32_t narg)
{
  uint64_t tolstring;
  uint64_t value2;

  hkbInternal_lua_pushfstring((uint64_t)(L), (uint64_t)("bad argument #%d"), (uint64_t)(narg));
  value2 = *(int64_t *)(L + 0x48) - 0x10;
  if (value2 < *(uint64_t *)(L + 0x50)) {
    tolstring = 0;
  }
  else {
    tolstring = hkbInternal_hks_obj_tolstring((uint64_t)(L), (uint64_t)(value2), (uint64_t)(0));
  }
  hkbInternal_LuaPlus_ReportStackTrace((uint64_t)(L), (uint64_t)(tolstring));
  *(int64_t *)(L + 0x48) = *(int64_t *)(L + 0x48) + -0x10;
  return;
}

// @f4 0x141a14c10  Havok/script/vm/luaplus/luaplus.cpp:50
namespace ns_hkbInternal_LuaPlus_ReportStackTrace {
// src: PC_PDB_2019 0x141a14c10

namespace hkbInternal {

struct lua_State;

struct HksObject
{
    int m_type;
    union
    {
        void* m_pointer;
        double m_number;
        __int64 m_integer;
    } m_value;
};

namespace hks {

struct HksGlobal;

struct ChunkHeader
{
    void* m_unk00;
    void* m_unk08;
};

struct CallStack
{
    void growApiStack(lua_State* L, int count);

    void* m_unk00;
    void* m_unk08;
    void* m_unk10;
    void* m_unk18;
    void* m_unk20;
    void* m_unk28;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* end;
    HksObject* m_buffer;
};

}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

void hks_traceback(lua_State* L, lua_State* L2, int level, int limit);
char const* hks_obj_tolstring(lua_State* L, HksObject* obj, unsigned __int64* len);

namespace LuaPlus {

void ReportStackTrace(lua_State* L, char const* extramsg)
{
    if (L->m_apistack.top + 1 > L->m_apistack.end)
        L->m_callStack.growApiStack(L, 1);

    hks_traceback(L, L, 0, 10);

    HksObject* obj = L->m_apistack.top - 1;
    char const* message;
    if (obj < L->m_apistack.base)
        message = 0;
    else
        message = hks_obj_tolstring(L, obj, 0);

    printf("%s\n%s\n", extramsg, message);
    --L->m_apistack.top;
}

}

}
}   // namespace ns_hkbInternal_LuaPlus_ReportStackTrace

// @f4 0x141a14ca0  Havok/script/vm/luaplus/LuaState.cpp:23
namespace ns_hkbInternal_LuaPlus_LuaState_Create_hkbScriptInternal {
struct HksStateSettings {
    uint8_t data[0x90];
};

void hkbInternal_HksStateSettings_ctor(HksStateSettings* state);
void hkbInternal_LuaPlus_LuaState_Create_HksStateSettings(HksStateSettings* state, uint8_t flag);

void hkbInternal_LuaPlus_LuaState_Create_hkbScriptInternal(bool initStandardLibrary)
{
    HksStateSettings settings;
    hkbInternal_HksStateSettings_ctor(&settings);
    hkbInternal_LuaPlus_LuaState_Create_HksStateSettings(&settings, initStandardLibrary);
}
}   // namespace ns_hkbInternal_LuaPlus_LuaState_Create_hkbScriptInternal

// @f4 0x141a14ce0  Havok/script/vm/luaplus/LuaState.cpp:29
namespace ns_hkbInternal_LuaPlus_LuaState_Create_HksStateSettings {
struct HksStateSettings;

struct HksStateSettings
{
    uint8_t pad0[0x70];
    unsigned int m_heapAssertionFrequency; // +0x70
};

void* hkbInternal_hks_newstate(HksStateSettings*, unsigned char);
void hkbInternal_luaL_openlibs(void*);

void* hkbInternal_LuaPlus_LuaState_Create_HksStateSettings(HksStateSettings* settings, bool initStandardLibrary)
{
    settings->m_heapAssertionFrequency = 0xffffffff;
    void* result = hkbInternal_hks_newstate(settings, initStandardLibrary);
    if (initStandardLibrary != 0)
    {
        hkbInternal_luaL_openlibs(result);
    }
    return result;
}
}   // namespace ns_hkbInternal_LuaPlus_LuaState_Create_HksStateSettings

// @f4 0x141a14d20  Havok/script/vm/luaplus/LuaState.cpp:40
namespace ns_hkbInternal_LuaPlus_LuaState_CreateThread {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace hkbInternal {
struct HksObject
{
    void* t; // type tag (unsigned int) and padding
    void* v;
};

struct lua_State
{
    uint8_t pad0[0x48];
    HksObject* top; // m_apistack.top
};

namespace LuaPlus {
class LuaState;

class LuaObject
{
public:
    LuaState* m_state;
    HksObject m_object;
    LuaObject* m_next;
    LuaObject* m_prev;
};

class LuaState
{
public:
    static LuaObject CreateThread(LuaState* parentState);
};
}
}

hkbInternal::lua_State* hkbInternal_lua_newthread(hkbInternal::LuaPlus::LuaState*, hkbInternal::LuaPlus::LuaState*);
void hkbInternal_LuaPlus_LuaObject_ctor_int(hkbInternal::LuaPlus::LuaObject*, hkbInternal::lua_State*, int);

namespace hkbInternal {
namespace LuaPlus {
// src: PC_PDB_2019 0x141a14d20
LuaObject LuaState::CreateThread(LuaState* parentState)
{
    lua_State* parent = reinterpret_cast<lua_State*>(parentState);
    lua_State* thread = hkbInternal_lua_newthread(parentState, parentState);
    if (parent != thread)
    {
        HksObject* from = parent->top;
        HksObject* to = thread->top;
        thread->top->t = parent->top[-1].t;
        to->v = from[-1].v;
        ++thread->top;
        --parent->top;
    }
    LuaObject obj;
    hkbInternal_LuaPlus_LuaObject_ctor_int(&obj, thread, -1);
    --thread->top;
    return obj;
}
}
}
}   // namespace ns_hkbInternal_LuaPlus_LuaState_CreateThread

// @f4 0x141a14db0  Havok/script/vm/luaplus/LuaState.cpp:74
namespace ns_hkbInternal_LuaPlus_LuaState_Equal {
namespace hkbInternal
{
    struct lua_State;

    // Value slot of the Havok Script VM: type tag + payload.
    struct HksObject
    {
        unsigned int t;
        union
        {
            void* ptr;
            float number;
            int boolean;
        } v;
    };

    namespace hks
    {
        class CallStack
        {
        public:
            void growApiStack(lua_State* s, int n);

            void* m_records;
            void* m_lastrecord;
            void* m_current;
            void* m_current_lua_pc;
            void* m_hook_return_addr;
            int m_hook_level;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };

        enum
        {
            TNIL = 0,
            TBOOLEAN = 1,
            TLIGHTUSERDATA = 2,
            TNUMBER = 3
        };
    }

    struct lua_State
    {
        void* m_global;
        void* m_cEnv;
        void* m_debugHook;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
    };

    // API stack pushes (hks inlines these).
    inline void hks_pushobject(lua_State* L, const HksObject& o)
    {
        HksObject* top = L->m_apistack.top;
        *top = o;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnumber(lua_State* L, float n)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNUMBER;
        top->v.number = n;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnil(lua_State* L)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNIL;
        L->m_apistack.top = top + 1;
    }

    void hksi_lua_pushlstring(lua_State* s, const char* str, size_t l);

    inline void hks_pushstring(lua_State* L, const char* s)
    {
        if (!s)
        {
            hks_pushnil(L);
        }
        else
        {
            hksi_lua_pushlstring(L, s, strlen(s));
        }
    }

    int hks_obj_equal(lua_State* s, const HksObject* a, const HksObject* b);
    int hks_obj_lessthan(lua_State* s, const HksObject* a, const HksObject* b);

    // Stack slot of a negative (top-relative) index; null below the frame base.
    // Stack slot of a negative (top-relative) index; null (and isNull set) below the frame base.
    inline const HksObject* index2adr(lua_State* L, int idx, int& isNull)
    {
        const HksObject* p = L->m_apistack.top + idx;
        if (p >= L->m_apistack.base)
        {
            isNull = 0;
            return p;
        }
        isNull = 1;
        return 0;
    }

    inline int lua_equal(lua_State* L, int index1, int index2)
    {
        int null1;
        int null2;
        const HksObject* o1 = index2adr(L, index1, null1);
        const HksObject* o2 = index2adr(L, index2, null2);
        return (null1 || null2) ? 0 : hks_obj_equal(L, o1, o2);
    }

    inline int lua_lessthan(lua_State* L, int index1, int index2)
    {
        int null1;
        int null2;
        const HksObject* o1 = index2adr(L, index1, null1);
        const HksObject* o2 = index2adr(L, index2, null2);
        return (null1 || null2) ? 0 : hks_obj_lessthan(L, o1, o2);
    }

    inline void lua_pop(lua_State* L, int n) { L->m_apistack.top -= n; }

    inline void hks_checkstack(lua_State* L, int n)
    {
        if (L->m_apistack.top + n > L->m_apistack.alloc_top)
        {
            L->m_callStack.growApiStack(L, n);
        }
    }

    void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

    namespace LuaPlus
    {
        class LuaObject;

        class LuaState
        {
        public:
            int Equal(const LuaObject& index1, const LuaObject& index2);
            int LessThan(const LuaObject& index1, const LuaObject& index2);
        };

        class LuaObject
        {
        public:
            lua_State* GetCState() const { return reinterpret_cast<lua_State*>(m_state); }

            void ChangeState(LuaState* state);
            void AssignString(LuaState* state, const char* value);

            void Push() const { hks_pushobject(GetCState(), m_object); }


            LuaState* m_state;
            HksObject m_object;
            LuaObject* m_next;
            LuaObject* m_prev;
        };
    }
}

// Pushes both objects and compares them with lua_equal; 0 if either is out of the frame.
// src: PC_PDB_2019 0x141a14db0
int hkbInternal::LuaPlus::LuaState::Equal(const LuaObject& index1, const LuaObject& index2)
{
    index1.Push();
    index2.Push();
    lua_State* L = index1.GetCState();
    const int ret = lua_equal(L, -2, -1);
    lua_pop(L, 2);
    return ret;
}
}   // namespace ns_hkbInternal_LuaPlus_LuaState_Equal

// @f4 0x141a14e60  Havok/script/vm/luaplus/LuaState.cpp:86
namespace ns_hkbInternal_LuaPlus_LuaState_LessThan {
namespace hkbInternal
{
    struct lua_State;

    // Value slot of the Havok Script VM: type tag + payload.
    struct HksObject
    {
        unsigned int t;
        union
        {
            void* ptr;
            float number;
            int boolean;
        } v;
    };

    namespace hks
    {
        class CallStack
        {
        public:
            void growApiStack(lua_State* s, int n);

            void* m_records;
            void* m_lastrecord;
            void* m_current;
            void* m_current_lua_pc;
            void* m_hook_return_addr;
            int m_hook_level;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };

        enum
        {
            TNIL = 0,
            TBOOLEAN = 1,
            TLIGHTUSERDATA = 2,
            TNUMBER = 3
        };
    }

    struct lua_State
    {
        void* m_global;
        void* m_cEnv;
        void* m_debugHook;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
    };

    // API stack pushes (hks inlines these).
    inline void hks_pushobject(lua_State* L, const HksObject& o)
    {
        HksObject* top = L->m_apistack.top;
        *top = o;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnumber(lua_State* L, float n)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNUMBER;
        top->v.number = n;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnil(lua_State* L)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNIL;
        L->m_apistack.top = top + 1;
    }

    void hksi_lua_pushlstring(lua_State* s, const char* str, size_t l);

    inline void hks_pushstring(lua_State* L, const char* s)
    {
        if (!s)
        {
            hks_pushnil(L);
        }
        else
        {
            hksi_lua_pushlstring(L, s, strlen(s));
        }
    }

    int hks_obj_equal(lua_State* s, const HksObject* a, const HksObject* b);
    int hks_obj_lessthan(lua_State* s, const HksObject* a, const HksObject* b);

    // Stack slot of a negative (top-relative) index; null below the frame base.
    // Stack slot of a negative (top-relative) index; null (and isNull set) below the frame base.
    inline const HksObject* index2adr(lua_State* L, int idx, int& isNull)
    {
        const HksObject* p = L->m_apistack.top + idx;
        if (p >= L->m_apistack.base)
        {
            isNull = 0;
            return p;
        }
        isNull = 1;
        return 0;
    }

    inline int lua_equal(lua_State* L, int index1, int index2)
    {
        int null1;
        int null2;
        const HksObject* o1 = index2adr(L, index1, null1);
        const HksObject* o2 = index2adr(L, index2, null2);
        return (null1 || null2) ? 0 : hks_obj_equal(L, o1, o2);
    }

    inline int lua_lessthan(lua_State* L, int index1, int index2)
    {
        int null1;
        int null2;
        const HksObject* o1 = index2adr(L, index1, null1);
        const HksObject* o2 = index2adr(L, index2, null2);
        return (null1 || null2) ? 0 : hks_obj_lessthan(L, o1, o2);
    }

    inline void lua_pop(lua_State* L, int n) { L->m_apistack.top -= n; }

    inline void hks_checkstack(lua_State* L, int n)
    {
        if (L->m_apistack.top + n > L->m_apistack.alloc_top)
        {
            L->m_callStack.growApiStack(L, n);
        }
    }

    void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

    namespace LuaPlus
    {
        class LuaObject;

        class LuaState
        {
        public:
            int Equal(const LuaObject& index1, const LuaObject& index2);
            int LessThan(const LuaObject& index1, const LuaObject& index2);
        };

        class LuaObject
        {
        public:
            lua_State* GetCState() const { return reinterpret_cast<lua_State*>(m_state); }

            void ChangeState(LuaState* state);
            void AssignString(LuaState* state, const char* value);

            void Push() const { hks_pushobject(GetCState(), m_object); }


            LuaState* m_state;
            HksObject m_object;
            LuaObject* m_next;
            LuaObject* m_prev;
        };
    }
}

// Pushes both objects and compares them with lua_lessthan; 0 if either is out of the frame.
// src: PC_PDB_2019 0x141a14e60
int hkbInternal::LuaPlus::LuaState::LessThan(const LuaObject& index1, const LuaObject& index2)
{
    index1.Push();
    index2.Push();
    lua_State* L = index1.GetCState();
    const int ret = lua_lessthan(L, -2, -1);
    lua_pop(L, 2);
    return ret;
}
}   // namespace ns_hkbInternal_LuaPlus_LuaState_LessThan

// @f4 0x141a14f10  Havok/script/vm/luaplus/LuaState.cpp:65
namespace ns_hkbInternal_LuaPlus_LuaState_PushFString {
// src: PC_PDB_2019 0x141a14f10
struct HksObject { int type; int pad; void* value; };
struct lua_State { char pad[0x48]; HksObject* top; HksObject* base; };
struct LuaStackObject { lua_State* m_state; int m_stackIndex; };
void hkbInternal_lua_pushvfstring(lua_State* L, const char* fmt, va_list args);
LuaStackObject* hkbInternal_LuaPlus_LuaState_PushFString(lua_State* L, LuaStackObject* ret, const char* fmt, ...)
{
  va_list args;
  va_start(args, fmt);
  hkbInternal_lua_pushvfstring(L, fmt, args);
  va_end(args);
  HksObject* top = L->top;
  ret->m_state = L;
  ret->m_stackIndex = (int)(top - L->base);
  return ret;
}
}   // namespace ns_hkbInternal_LuaPlus_LuaState_PushFString

// @f4 0x141a14f60  Havok/script/vm/luaplus/LuaState.cpp:98
namespace ns_hkbInternal_LuaPlus_LuaState_Error {
struct HksObject
{
    uint64_t type;
    uint64_t value;
};

struct LuaState;

extern const char str_empty_12[];

void hkbInternal_luaL_where(LuaState* state, int level);
void hkbInternal_lua_pushvfstring(LuaState* state, const char* fmt, va_list args);
HksObject hkbInternal_hks_obj_newlstringhashed(LuaState* state, const char* str, size_t len, uint32_t hash);
void hkbInternal_hks_traceback(LuaState* state, LuaState* target, int level, int maxDepth);
void hkbInternal_lua_concat(LuaState* state, int count);
int hkbInternal_lua_error(LuaState* state);

struct LuaState
{
    uint8_t pad00[0x48];
    HksObject* top;

    int Error(const char* errorString, ...);
};

int LuaState::Error(const char* fmt, ...)
{
    va_list args;
    hkbInternal_luaL_where(this, 0);
    va_start(args, fmt);
    hkbInternal_lua_pushvfstring(this, fmt, args);
    va_end(args);

    HksObject obj = hkbInternal_hks_obj_newlstringhashed(this, str_empty_12, 1, 0x6b36abba);
    HksObject* slot = top;
    *slot = obj;
    top = slot + 1;
    hkbInternal_hks_traceback(this, this, 0, 10);
    hkbInternal_lua_concat(this, 4);
    return hkbInternal_lua_error(this);
}
}   // namespace ns_hkbInternal_LuaPlus_LuaState_Error

// @f4 0x141a16070  Havok/script/vm/luaplus/LuaObject.cpp:321
namespace ns_hkbInternal_LuaPlus_LuaObject_Insert_int {
extern const char str_table[];  // "table"
extern const char str_insert[];  // "insert"

namespace hkbInternal {
namespace LuaPlus {

struct LuaState;

struct LuaStackObject {
    LuaState* m_state;
    int m_stackIndex;
};

struct LuaObject {
    LuaState* m_state;
    unsigned char m_object[16];
    LuaObject* m_next;
    LuaObject* m_prev;

    void Insert(int index, const LuaObject& obj);
};

struct LuaFunction {
    LuaObject m_functionObj;
};

}  // namespace LuaPlus
}  // namespace hkbInternal

void hkbInternal_LuaPlus_LuaObject_ctor_LuaStackObject(void* pThis, const void* pSrc);
void hkbInternal_LuaPlus_LuaObject_operator_index_char(void* pThis, void* pResult, const char* key);
void hkbInternal_LuaPlus_LuaObject_dtor(void* pThis);
void* hkbInternal_LuaPlus_LuaObject_ctor_hkbScriptInternal(void* pThis, const void* pSrc);
void hkbInternal_LuaPlus_LuaFunction_void_operator_call_int_hkbScriptInternal_2(void* pThis, void* a1, int index, void* a2);

// src: PC_PDB_2019 0x141a16070
void hkbInternal::LuaPlus::LuaObject::Insert(int index, const LuaObject& obj)
{
    LuaStackObject src;
    LuaObject v9;
    LuaFunction table_insert_func;
    LuaObject table_table;
    LuaObject table_insert;
    LuaObject v13;

    src.m_state = m_state;
    src.m_stackIndex = -10002;
    hkbInternal_LuaPlus_LuaObject_ctor_LuaStackObject(&v9, &src);
    hkbInternal_LuaPlus_LuaObject_operator_index_char(&v9, &table_table, str_table);
    hkbInternal_LuaPlus_LuaObject_dtor(&v9);
    hkbInternal_LuaPlus_LuaObject_operator_index_char(&table_table, &table_insert, str_insert);
    hkbInternal_LuaPlus_LuaObject_ctor_hkbScriptInternal(&table_insert_func.m_functionObj, &table_insert);

    void* copiedObj = hkbInternal_LuaPlus_LuaObject_ctor_hkbScriptInternal(&v9, &obj);
    void* copiedThis = hkbInternal_LuaPlus_LuaObject_ctor_hkbScriptInternal(&v13, this);
    hkbInternal_LuaPlus_LuaFunction_void_operator_call_int_hkbScriptInternal_2(&table_insert_func, copiedThis, index, copiedObj);

    hkbInternal_LuaPlus_LuaObject_dtor(&table_insert_func.m_functionObj);
    hkbInternal_LuaPlus_LuaObject_dtor(&table_insert);
    hkbInternal_LuaPlus_LuaObject_dtor(&table_table);
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_Insert_int

// @f4 0x141a16170  Havok/script/vm/luaplus/LuaObject.cpp:330
namespace ns_hkbInternal_LuaPlus_LuaObject_Remove {
struct LuaObject;

struct LuaObject
{
    void* m0; // +0x0
    void Remove(int apArg2);
};

struct StackObj20
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

void* hkbInternal_LuaPlus_LuaObject_ctor_LuaStackObject(void*, void*);
void* hkbInternal_LuaPlus_LuaObject_ctor_hkbScriptInternal(void*, void*);
void* hkbInternal_LuaPlus_LuaObject_dtor(void*);
void* hkbInternal_LuaPlus_LuaObject_operator_index_char(void*, void*, const char*);
void* hkbInternal_LuaPlus_LuaFunction_void_operator_call_int_hkbScriptInternal(void*, void*, int);

void LuaObject::Remove(int index)
{
    StackObj20 tmp;
    unsigned char tmp2[40];
    unsigned char table_table[40];
    unsigned char table_remove[40];
    unsigned char table_remove_func[40];
    void* value = m0;
    tmp.m8 = 0xffffd8ee;
    tmp.m0 = value;
    hkbInternal_LuaPlus_LuaObject_ctor_LuaStackObject(tmp2, &tmp);
    hkbInternal_LuaPlus_LuaObject_operator_index_char(tmp2, table_table, "table");
    hkbInternal_LuaPlus_LuaObject_dtor(tmp2);
    hkbInternal_LuaPlus_LuaObject_operator_index_char(table_table, table_remove, "remove");
    hkbInternal_LuaPlus_LuaObject_ctor_hkbScriptInternal(table_remove_func, table_remove);
    void* result6 = hkbInternal_LuaPlus_LuaObject_ctor_hkbScriptInternal(tmp2, this);
    hkbInternal_LuaPlus_LuaFunction_void_operator_call_int_hkbScriptInternal(table_remove_func, result6, index);
    hkbInternal_LuaPlus_LuaObject_dtor(table_remove_func);
    hkbInternal_LuaPlus_LuaObject_dtor(table_remove);
    hkbInternal_LuaPlus_LuaObject_dtor(table_table);
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_Remove

// @f4 0x141a16250  Havok/script/vm/luaplus/LuaObject.cpp:339
namespace ns_hkbInternal_LuaPlus_LuaObject_Sort {
struct LuaObject;

struct LuaObject
{
    void* m0; // +0x0
    void Sort();
};

struct StackObj20
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

void hkbInternal_LuaPlus_LuaObject_ctor_LuaStackObject(void*, void*);
void* hkbInternal_LuaPlus_LuaObject_ctor_hkbScriptInternal(void*, void*);
void hkbInternal_LuaPlus_LuaObject_dtor(void*);
void hkbInternal_LuaPlus_LuaObject_operator_index_char(void*, void*, const char*);
void hkbInternal_LuaPlus_LuaFunction_void_operator_call_hkbScriptInternal(void*, void*);

void LuaObject::Sort()
{
    StackObj20 tmp;
    unsigned char tmp2[40];
    unsigned char table_table[40];
    unsigned char table_sort[40];
    unsigned char table_sort_func[40];
    void* value = m0;
    tmp.m8 = 0xffffd8ee;
    tmp.m0 = value;
    hkbInternal_LuaPlus_LuaObject_ctor_LuaStackObject(tmp2, &tmp);
    hkbInternal_LuaPlus_LuaObject_operator_index_char(tmp2, table_table, "table");
    hkbInternal_LuaPlus_LuaObject_dtor(tmp2);
    hkbInternal_LuaPlus_LuaObject_operator_index_char(table_table, table_sort, "sort");
    hkbInternal_LuaPlus_LuaObject_ctor_hkbScriptInternal(table_sort_func, table_sort);
    void* result6 = hkbInternal_LuaPlus_LuaObject_ctor_hkbScriptInternal(tmp2, this);
    hkbInternal_LuaPlus_LuaFunction_void_operator_call_hkbScriptInternal(table_sort_func, result6);
    hkbInternal_LuaPlus_LuaObject_dtor(table_sort_func);
    hkbInternal_LuaPlus_LuaObject_dtor(table_sort);
    hkbInternal_LuaPlus_LuaObject_dtor(table_table);
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_Sort

// @f4 0x141a16320  Havok/script/vm/luaplus/LuaObject.cpp:143
namespace ns_hkbInternal_LuaPlus_LuaObject_Reset {
struct LuaObject;

struct LuaObject
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    int m10; // +0x10
    int Reset();
};

void hkbInternal_LuaPlus_LuaObject_RemoveFromLinkedList(void*);

int LuaObject::Reset()
{
    hkbInternal_LuaPlus_LuaObject_RemoveFromLinkedList(this);
    m8 = 0;
    m10 = 0;
    return 0;
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_Reset

// @f4 0x141a16350  Havok/script/vm/luaplus/LuaObject.cpp:149
namespace ns_hkbInternal_LuaPlus_LuaObject_AssignBoolean {
struct LuaObject;

struct LuaObject
{
    uint8_t pad0[0x8];
    int m_object_t; // +0x8
    uint8_t padc[0x4];
    int m10; // +0x10
    bool AssignBoolean(void* apArg2, bool apArg3);
};

void hkbInternal_LuaPlus_LuaObject_ChangeState(void*, void*, unsigned char);

bool LuaObject::AssignBoolean(void* state, bool value)
{
    hkbInternal_LuaPlus_LuaObject_ChangeState(this, state, value);
    m_object_t = 1;
    m10 = (value != 0);
    return (value != 0);
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_AssignBoolean

// @f4 0x141a16390  Havok/script/vm/luaplus/LuaObject.cpp:156
namespace ns_hkbInternal_LuaPlus_LuaObject_AssignInteger {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal {
namespace LuaPlus {

class LuaState;

class LuaObject
{
public:
    uint8_t unknown000[0x8];
    uint32_t value008;
    uint8_t unknown00c[0x4];
    float value010;
    void ChangeState(LuaState* state);
};

}
}

void hkbInternal_LuaPlus_LuaObject_AssignInteger(hkbInternal::LuaPlus::LuaObject* object, hkbInternal::LuaPlus::LuaState* state, int value)
{
    object->ChangeState(state);
    object->value010 = static_cast<float>(value);
    object->value008 = 3;
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_AssignInteger

// @f4 0x141a163d0  Havok/script/vm/luaplus/LuaObject.cpp:163
namespace ns_hkbInternal_LuaPlus_LuaObject_AssignLightUserData {
struct LuaObject;

struct LuaObject
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void AssignLightUserData(void* apArg2, void* apArg3);
};

void hkbInternal_LuaPlus_LuaObject_ChangeState(void*, void*, void*);

void LuaObject::AssignLightUserData(void* state, void* value)
{
    hkbInternal_LuaPlus_LuaObject_ChangeState(this, state, value);
    m10 = value;
    m8 = 2;
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_AssignLightUserData

// @f4 0x141a16410  Havok/script/vm/luaplus/LuaObject.cpp:170
namespace ns_hkbInternal_LuaPlus_LuaObject_AssignNewTable {
// src: PC_PDB_2019 0x141a16410
// hkbInternal::LuaPlus::LuaObject::AssignNewTable

extern "C" void hkbInternal_lua_createtable(void* L, int narray, int numhash);

namespace hkbInternal {
    struct HksObject {
        uint64_t a;
        uint64_t b;
    };

    namespace LuaPlus {
        class LuaState {
        public:
            char pad0[0x48];
            HksObject* m_top;
        };

        class LuaObject {
        public:
            LuaState* m_state;
            HksObject m_object;
            LuaObject* m_next;
            LuaObject* m_prev;

            void ChangeState(LuaState* state);
            void AssignNewTable(LuaState* state, int narray, int numhash);
        };

        void LuaObject::AssignNewTable(LuaState* state, int narray, int numhash)
        {
            ChangeState(state);
            LuaState* s = m_state;
            hkbInternal_lua_createtable(s, narray, numhash);
            HksObject obj = *(s->m_top - 1);
            --s->m_top;
            m_object = obj;
        }
    }
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_AssignNewTable

// @f4 0x141a16480  Havok/script/vm/luaplus/LuaObject.cpp:179
namespace ns_hkbInternal_LuaPlus_LuaObject_AssignNil {
struct LuaObject;

struct LuaObject
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    void AssignNil();
};

void hkbInternal_LuaPlus_LuaObject_ChangeState(void*);

void LuaObject::AssignNil()
{
    hkbInternal_LuaPlus_LuaObject_ChangeState(this);
    m8 = 0;
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_AssignNil

// @f4 0x141a164b0  Havok/script/vm/luaplus/LuaObject.cpp:186
namespace ns_hkbInternal_LuaPlus_LuaObject_AssignNumber {
struct LuaObject
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t type;
    uint32_t unk0c;
    float value;
    void AssignNumber(float value, float extra);
};

void hkbInternal_LuaPlus_LuaObject_ChangeState(LuaObject* object);

void LuaObject::AssignNumber(float state, float value)
{
    float saved = value;
    hkbInternal_LuaPlus_LuaObject_ChangeState(this);
    type = 3;
    this->value = saved;
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_AssignNumber

// @f4 0x141a164f0  Havok/script/vm/luaplus/LuaObject.cpp:193
namespace ns_hkbInternal_LuaPlus_LuaObject_AssignString {
namespace hkbInternal
{
    struct lua_State;

    // Value slot of the Havok Script VM: type tag + payload.
    struct HksObject
    {
        unsigned int t;
        union
        {
            void* ptr;
            float number;
            int boolean;
        } v;
    };

    namespace hks
    {
        class CallStack
        {
        public:
            void growApiStack(lua_State* s, int n);

            void* m_records;
            void* m_lastrecord;
            void* m_current;
            void* m_current_lua_pc;
            void* m_hook_return_addr;
            int m_hook_level;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };

        enum
        {
            TNIL = 0,
            TBOOLEAN = 1,
            TLIGHTUSERDATA = 2,
            TNUMBER = 3
        };
    }

    struct lua_State
    {
        void* m_global;
        void* m_cEnv;
        void* m_debugHook;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
    };

    // API stack pushes (hks inlines these).
    inline void hks_pushobject(lua_State* L, const HksObject& o)
    {
        HksObject* top = L->m_apistack.top;
        *top = o;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnumber(lua_State* L, float n)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNUMBER;
        top->v.number = n;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnil(lua_State* L)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNIL;
        L->m_apistack.top = top + 1;
    }

    void hksi_lua_pushlstring(lua_State* s, const char* str, size_t l);

    inline void hks_pushstring(lua_State* L, const char* s)
    {
        if (!s)
        {
            hks_pushnil(L);
        }
        else
        {
            hksi_lua_pushlstring(L, s, strlen(s));
        }
    }

    int hks_obj_equal(lua_State* s, const HksObject* a, const HksObject* b);
    int hks_obj_lessthan(lua_State* s, const HksObject* a, const HksObject* b);

    // Stack slot of a negative (top-relative) index; null below the frame base.
    inline const HksObject* index2adr(lua_State* L, int idx)
    {
        const HksObject* p = L->m_apistack.top + idx;
        return (p < L->m_apistack.base) ? 0 : p;
    }

    inline int lua_equal(lua_State* L, int index1, int index2)
    {
        const HksObject* o1 = index2adr(L, index1);
        const HksObject* o2 = index2adr(L, index2);
        return (o1 == 0 || o2 == 0) ? 0 : hks_obj_equal(L, o1, o2);
    }

    inline int lua_lessthan(lua_State* L, int index1, int index2)
    {
        const HksObject* o1 = index2adr(L, index1);
        const HksObject* o2 = index2adr(L, index2);
        return (o1 == 0 || o2 == 0) ? 0 : hks_obj_lessthan(L, o1, o2);
    }

    inline void lua_pop(lua_State* L, int n) { L->m_apistack.top -= n; }

    inline void hks_checkstack(lua_State* L, int n)
    {
        if (L->m_apistack.top + n > L->m_apistack.alloc_top)
        {
            L->m_callStack.growApiStack(L, n);
        }
    }

    void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

    namespace LuaPlus
    {
        class LuaObject;

        class LuaState
        {
        public:
            int Equal(const LuaObject& index1, const LuaObject& index2);
            int LessThan(const LuaObject& index1, const LuaObject& index2);
        };

        class LuaObject
        {
        public:
            lua_State* GetCState() const { return reinterpret_cast<lua_State*>(m_state); }

            void ChangeState(LuaState* state);
            void AssignString(LuaState* state, const char* value);

            void Push() const { hks_pushobject(GetCState(), m_object); }


            LuaState* m_state;
            HksObject m_object;
            LuaObject* m_next;
            LuaObject* m_prev;
        };
    }
}

// Makes this object the string value (nil for a null pointer) in the given state.
// src: PC_PDB_2019 0x141a164f0
void hkbInternal::LuaPlus::LuaObject::AssignString(LuaState* state, const char* value)
{
    ChangeState(state);
    lua_State* L = GetCState();
    hks_pushstring(L, value);
    const HksObject o = L->m_apistack.top[-1];
    lua_pop(L, 1);
    m_object = o;
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_AssignString

// @f4 0x141a16580  Havok/script/vm/luaplus/LuaObject.cpp:202
namespace ns_hkbInternal_LuaPlus_LuaObject_AssignThread {
// src: PC_PDB_2019 0x141a16580
// Moves the object onto the thread state's current value pair and republishes it.

extern "C" void hkbInternal_LuaPlus_LuaObject_ChangeState(void* obj, void* state);
extern "C" int hkbInternal_lua_newthread(void* state);

struct LuaThreadEntry
{
    void* m00;
    void* m08;
};

struct LuaThreadState
{
    uint8_t pad00[0x48];
    LuaThreadEntry* m48;
};

struct LuaObject
{
    LuaThreadState* pState;
    void* pFirst;
    void* pSecond;
    void AssignThread(void* state);
};

void LuaObject::AssignThread(void* state)
{
    hkbInternal_LuaPlus_LuaObject_ChangeState(this, state);
    LuaThreadState* lua = pState;

    hkbInternal_lua_newthread(lua);

    LuaThreadEntry* entry = lua->m48;
    LuaThreadEntry prev = entry[-1];
    lua->m48 = lua->m48 - 1;
    pFirst = prev.m00;
    pSecond = prev.m08;
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_AssignThread

// @f4 0x141a165d0  Havok/script/vm/luaplus/LuaObject.cpp:349
namespace ns_hkbInternal_LuaPlus_LuaObject_GetMetaTable {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hkbInternal_hks_obj_getmetatable(void*, void*, void*);
void hkbInternal_LuaPlus_LuaObject_ctor_LuaState(void*, void*);

void* hkbInternal_LuaPlus_LuaObject_GetMetaTable(Object* apArg1, Object2* apArg2)
{
    hkbInternal_LuaPlus_LuaObject_ctor_LuaState(apArg2, apArg1->m0);
    hkbInternal_hks_obj_getmetatable(apArg1->m0, &apArg1->m8, &apArg2->m8);
    return apArg2;
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_GetMetaTable

// @f4 0x141a16610  Havok/script/vm/luaplus/LuaObject.cpp:358
namespace ns_hkbInternal_LuaPlus_LuaObject_ObjLen {
struct LuaObject;

struct LuaObject
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    void ObjLen();
};

void hkbInternal_hks_obj_objlen(void*, void*);

void LuaObject::ObjLen()
{
    hkbInternal_hks_obj_objlen(m0, &m8);
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_ObjLen

// @f4 0x141a16630  Havok/script/vm/luaplus/LuaObject.cpp:363
namespace ns_hkbInternal_LuaPlus_LuaObject_GetTableCount {
struct Object {
    uint8_t unk00[0x28];
};

struct WorkArea {
    uint64_t key;
    uint8_t unk08[0x20];
    Object first;
    Object second;
    uint8_t flag;
};

struct LuaObject {
    void* unk00;
    uint32_t GetTableCount();
};

void hkbInternal_LuaPlus_LuaObject_ctor_hkbScriptInternal(void* work, void* arg);
void hkbInternal_LuaPlus_LuaObject_ctor_LuaState(void* buffer, void* value);
void hkbInternal_LuaPlus_LuaObject_AssignNil(void* buffer, uint64_t key);
void hkbInternal_LuaPlus_LuaTableIterator_Next(void* work);
void hkbInternal_LuaPlus_LuaObject_dtor(void* object);

uint32_t LuaObject::GetTableCount()
{
    uint32_t count = 0;
    WorkArea it;
    hkbInternal_LuaPlus_LuaObject_ctor_hkbScriptInternal(&it, this);
    hkbInternal_LuaPlus_LuaObject_ctor_LuaState(&it.first, unk00);
    hkbInternal_LuaPlus_LuaObject_ctor_LuaState(&it.second, unk00);
    it.flag = 0;
    hkbInternal_LuaPlus_LuaObject_AssignNil(&it.first, it.key);
    hkbInternal_LuaPlus_LuaTableIterator_Next(&it);
    while (it.flag != 0) {
        ++count;
        hkbInternal_LuaPlus_LuaTableIterator_Next(&it);
    }
    hkbInternal_LuaPlus_LuaObject_dtor(&it.second);
    hkbInternal_LuaPlus_LuaObject_dtor(&it.first);
    hkbInternal_LuaPlus_LuaObject_dtor(&it);
    return count;
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_GetTableCount

// @f4 0x141a16700  Havok/script/vm/luaplus/LuaObject.cpp:378
namespace ns_hkbInternal_LuaPlus_LuaObject_CreateTable_char {
struct Container
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t end;
    uint64_t begin;
};

struct Holder
{
    Container* container;
};

struct Range
{
    Container* container;
    uint32_t count;
};

void hkbInternal_lua_createtable(Container* container, int a, int b);
void hkbInternal_LuaPlus_LuaObject_ctor_LuaStackObject(void* target, Range* range);
void hkbInternal_LuaPlus_LuaObject_SetByType_char(Holder* holder, void* arg, void* arg2);

void* hkbInternal_LuaPlus_LuaObject_CreateTable_char(Holder* holder, void* arg, void* key)
{
    Container* container = holder->container;
    hkbInternal_lua_createtable(container, 0, 0);

    Range range;
    int64_t diff = (int64_t)(container->end - container->begin);
    range.container = container;
    range.count = (uint32_t)(diff >> 4);
    hkbInternal_LuaPlus_LuaObject_ctor_LuaStackObject(arg, &range);

    holder->container->end -= 0x10;
    hkbInternal_LuaPlus_LuaObject_SetByType_char(holder, key, arg);
    return arg;
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_CreateTable_char

// @f4 0x141a16790  Havok/script/vm/luaplus/LuaObject.cpp:385
namespace ns_hkbInternal_LuaPlus_LuaObject_CreateTable_int {
struct Container;
struct Range;

struct LocalContainer
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t end;
    uint64_t begin;
};

struct Holder
{
    LocalContainer* container;
};

struct Snapshot
{
    LocalContainer* container;
    uint32_t count;
};
void hkbInternal_lua_createtable(Container*,int,int);
void hkbInternal_LuaPlus_LuaObject_ctor_LuaStackObject(void*,Range*);
void hkbInternal_LuaPlus_LuaObject_SetByType_int(Holder* holder, uint32_t count, void* dest);

void* hkbInternal_LuaPlus_LuaObject_CreateTable_int(Holder* holder, void* dest, uint32_t index)
{
    LocalContainer* container = holder->container;
    hkbInternal_lua_createtable((Container*)container, 0, 0);

    Snapshot snapshot;
    int64_t diff = (int64_t)container->end - (int64_t)container->begin;
    snapshot.container = container;
    snapshot.count = (uint32_t)(diff >> 4);
    hkbInternal_LuaPlus_LuaObject_ctor_LuaStackObject(dest, (Range*)&snapshot);

    holder->container->end -= 0x10;
    hkbInternal_LuaPlus_LuaObject_SetByType_int(holder, index, dest);
    return dest;
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_CreateTable_int

// @f4 0x141a16820  Havok/script/vm/luaplus/LuaObject.cpp:392
namespace ns_hkbInternal_LuaPlus_LuaObject_CreateTable_hkbScriptInternal {
struct Container;
struct Range;

struct LocalContainer
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t end;
    uint64_t begin;
};

struct Holder
{
    LocalContainer* container;
};

struct LocalRange
{
    LocalContainer* container;
    uint32_t count;
};
void hkbInternal_lua_createtable(Container*,int,int);
void hkbInternal_LuaPlus_LuaObject_ctor_LuaStackObject(void*,Range*);
void hkbInternal_LuaPlus_LuaObject_SetByType_hkbScriptInternal(Holder* holder, void* arg, void* arg2);

void* hkbInternal_LuaPlus_LuaObject_CreateTable_hkbScriptInternal(Holder* holder, void* arg, void* key)
{
    LocalContainer* container = holder->container;
    hkbInternal_lua_createtable((Container*)container, 0, 0);

    LocalRange range;
    int64_t diff = (int64_t)(container->end - container->begin);
    range.container = container;
    range.count = (uint32_t)(diff >> 4);
    hkbInternal_LuaPlus_LuaObject_ctor_LuaStackObject(arg, (Range*)&range);

    holder->container->end -= 0x10;
    hkbInternal_LuaPlus_LuaObject_SetByType_hkbScriptInternal(holder, key, arg);
    return arg;
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_CreateTable_hkbScriptInternal

// @f4 0x141a16a00  Havok/script/vm/luaplus/LuaObject.cpp:540
namespace ns_hkbInternal_LuaPlus_LuaObject_RegisterHelper {
struct HksObject
{
    void* first;
    void* v;
};

struct lua_State
{
    void* m_flags;
    void* m_next;
    void* m_global;
    void* m_callStack_m_records;
    void* m_callStack_m_lastrecord;
    void* m_callStack_m_current;
    void* m_callStack_m_current_lua_pc;
    void* m_callStack_m_hook_return_addr;
    void* unk40;
    HksObject* m_apistack_top;
};

struct LuaObject
{
    lua_State* builder;
    void* unk08;
    void* unk10;
    void RegisterHelper(void* scope, void* payload, int count, const void* prefixData, uint32_t prefixLength, const void* suffixData, uint32_t suffixLength);
};

uint8_t* hkbInternal_lua_newuserdata(lua_State* builder, uint32_t length);
void hkbInternal_hksi_lua_insert(lua_State* builder, int count);
void hkbInternal_hks_pushnamedcclosure(lua_State* builder, void* payload, int count, const char* name, int flags);
void hkbInternal_hksi_lua_setfield(lua_State* builder, int code, void* scope);

void LuaObject::RegisterHelper(void* funcName, void* function, int nupvalues,
                   const void* callee, uint32_t sizeofCallee, const void* func, uint32_t sizeofFunc)
{
    lua_State* builder = this->builder;
    HksObject* slot = builder->m_apistack_top;

    slot->first = unk08;
    slot->v = unk10;
    builder->m_apistack_top = slot + 1;

    if (sizeofFunc != 0)
    {
        uint8_t* buffer = hkbInternal_lua_newuserdata(builder, sizeofCallee + sizeofFunc);
        uint32_t copied = 0;
        if (sizeofCallee != 0)
        {
            memcpy(buffer, callee, sizeofCallee);
            copied = sizeofCallee;
        }
        memcpy(buffer + copied, func, sizeofFunc);
        ++nupvalues;
    }

    if (nupvalues > 0)
        hkbInternal_hksi_lua_insert(builder, -nupvalues);

    hkbInternal_hks_pushnamedcclosure(builder, function, nupvalues, "function", 0);
    hkbInternal_hksi_lua_setfield(builder, -2, funcName);
    builder->m_apistack_top -= 1;
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_RegisterHelper

// @f4 0x141a16b00  Havok/script/vm/luaplus/LuaObject.cpp:24
namespace ns_hkbInternal_LuaPlus_LuaObject_AddToLinkedList {
void hkbInternal_LuaPlus_LuaObject_AddToLinkedList(int64_t *self,int64_t state)
{
  int64_t value1;

  *self = state;
  value1 = *(int64_t *)(*(int64_t *)(state + 0x10) + 0x588);
  if (value1 == 0) {
    *(int64_t **)(*(int64_t *)(state + 0x10) + 0x588) = self;
    self[3] = 0;
    self[4] = 0;
    return;
  }
  self[3] = value1;
  *(int64_t **)(*(int64_t *)(state + 0x10) + 0x588) = self;
  *(int64_t **)(self[3] + 0x20) = self;
  self[4] = 0;
  return;
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_AddToLinkedList

// @f4 0x141a16b50  Havok/script/vm/luaplus/LuaObject.cpp:46
void hkbInternal_LuaPlus_LuaObject_RemoveFromLinkedList(int64_t *self)
{
  if (*self != 0) {
    if (self[4] == 0) {
      *(int64_t *)(*(int64_t *)(*self + 0x10) + 0x588) = self[3];
    }
    else {
      *(int64_t *)(self[4] + 0x18) = self[3];
    }
    if (self[3] != 0) {
      *(int64_t *)(self[3] + 0x20) = self[4];
    }
    *self = 0;
  }
  return;
}

// @f4 0x141a16ba0  Havok/script/vm/luaplus/LuaObject.cpp:72
namespace ns_hkbInternal_LuaPlus_LuaObject_ChangeState {
extern "C" void hkbInternal_LuaPlus_LuaObject_RemoveFromLinkedList(void*);
extern "C" void hkbInternal_LuaPlus_LuaObject_AddToLinkedList(void*, void*);
void hkbInternal_LuaPlus_LuaObject_ChangeState(void* self, void* state) {

    if (state == *(void**)self) return;
    hkbInternal_LuaPlus_LuaObject_RemoveFromLinkedList(self);
    hkbInternal_LuaPlus_LuaObject_AddToLinkedList(self, state);
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_ChangeState

// @f4 0x141a16be0  Havok/script/vm/luaplus/luaplus.cpp:38
namespace ns_hkbInternal_LuaPlus_ReportError {
// src: PC_PDB_2019 0x141a16be0
struct HksObject { int type; int pad; void* value; };
struct lua_State { char pad[0x48]; HksObject* top; HksObject* base; };
const char* hkbInternal_hks_obj_tolstring(lua_State* L, HksObject* obj, unsigned long long* len);
extern void (*hkbInternal_LuaPlus_g_errorFunction)(lua_State* L, const char* msg);
void hkbInternal_LuaPlus_ReportError(lua_State* L)
{
  HksObject* err = L->top - 1;
  const char* msg;
  if (err < L->base)
    msg = 0;
  else
    msg = hkbInternal_hks_obj_tolstring(L, err, 0);
  hkbInternal_LuaPlus_g_errorFunction(L, msg);
}
}   // namespace ns_hkbInternal_LuaPlus_ReportError

// @f4 0x141a16c30  Havok/script/vm/platform/file/filewindows.cpp:73
namespace ns_hkbInternal_hksf_fopen {
namespace hkbInternal
{
	typedef void* (*HksReallocFunc)(void*, void*, unsigned __int64, unsigned __int64);

	struct HksFile
	{
		FILE* m_file;  // 00
	};

	HksFile* hkbInternal_allocateFile(HksReallocFunc frealloc, void* allocatorUD);  // allocates an HksFile

	HksFile* hksf_fopen(const char* filename, const char* mode, HksReallocFunc frealloc, void* allocatorUD);

	// src: PC_PDB_2019 0x141a16c30
	HksFile* hksf_fopen(const char* filename, const char* mode, HksReallocFunc allocator, void* allocatorUD)
	{
		FILE* fp = _fsopen(filename, mode, _SH_DENYNO);
		if (fp) {
			HksFile* file = hkbInternal_allocateFile(allocator, allocatorUD);
			file->m_file = fp;
			return file;
		}
		return 0;
	}
}
}   // namespace ns_hkbInternal_hksf_fopen

// @f4 0x141a16c90  Havok/script/vm/platform/file/filewindows.cpp:89
namespace ns_hkbInternal_hksf_fprintf {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace hkbInternal {

struct HksFile {
    FILE* stream;
};

}

int hkbInternal_hksf_fprintf(hkbInternal::HksFile* file, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    int result = vfprintf(file->stream, format, args);
    va_end(args);
    return result;
}
}   // namespace ns_hkbInternal_hksf_fprintf

// @f4 0x141a16cc0  Havok/script/vm/platform/file/filewindows.cpp:99
namespace ns_hkbInternal_hksf_vfprint {
// src: PC_PDB_2019 0x141a16cc0

// The Havok script file wrapper is not part of the shared headers, so it is declared here.

namespace hkbInternal
{

// A script file: the C stream it writes to, the allocator that backs it and that allocator's
// user data.
struct HksFile
{
    _iobuf* m_file;          // 0x00
    void* m_allocator;       // 0x08
    void* m_allocatorUD;     // 0x10
};

// Formats one line of script output into the file's stream.
int hksf_vfprint(HksFile* file, const char* format, char* args)
{
    return vfprintf(file->m_file, format, args);
}

}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hksf_vfprint

// @f4 0x141a16cd0  Havok/script/vm/platform/file/filewindows.cpp:195
namespace ns_hkbInternal_hksf_fflush {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace hkbInternal
{
struct HksFile
{
    FILE* stream;
};

int hksf_fflush(HksFile* file)
{
    if (file != NULL)
        return fflush(file->stream);
    return fflush(NULL);
}
}
}   // namespace ns_hkbInternal_hksf_fflush

// @f4 0x141a16cf0  Havok/script/vm/platform/file/filewindows.cpp:207
namespace ns_hkbInternal_hksf_popen {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal
{
    struct HksFile
    {
        void* unknown000;
    };
}

typedef void* (__cdecl* FileCallback)(void*, void*, uint64_t, uint64_t);

hkbInternal::HksFile* hkbInternal_allocateFile(FileCallback callback, void* context);

hkbInternal::HksFile* hkbInternal_hksf_popen(char const* prog, char const* mode, FileCallback allocator, void* allocatorUD)
{
    hkbInternal::HksFile* file = hkbInternal_allocateFile(allocator, allocatorUD);
    file->unknown000 = _popen(prog, mode);
    return file;
}
}   // namespace ns_hkbInternal_hksf_popen

// @f4 0x141a16d40  Havok/script/vm/platform/file/filewindows.cpp:243
namespace ns_hkbInternal_hksf_pclose {
namespace hkbInternal {

typedef int (*function)();

// A script file the VM reads: the CRT stream, the allocator the VM installed for it, and the
// allocator's user data.
struct HksFile {
    FILE* m_file;              // +0x00
    function* m_allocator;     // +0x08
    void* m_allocatorUD;       // +0x10
};

// src: PC_PDB_2019 0x141a16d40
int hksf_feof(HksFile* file)
{
    return _pclose(file->m_file);
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hksf_pclose

// @f4 0x141a16d50  Havok/script/vm/platform/file/filewindows.cpp:221
extern uint64_t hkbInternal_allocateFile(uint64_t, uint64_t);

void hkbInternal_hksf_wrapFileHandle(uint64_t file,uint64_t allocator,uint64_t allocatorUD)
{
  uint64_t *value1;

  value1 = (uint64_t *)hkbInternal_allocateFile((uint64_t)(allocator), (uint64_t)(allocatorUD));
  *value1 = file;
  return;
}

// @f4 0x141a16d80  Havok/script/vm/platform/file/filewindows.cpp:229
namespace ns_hkbInternal_hksf_feof {
// src: PC_PDB_2019 0x141a16d80

// The Havok script file wrapper is not part of the shared headers, so it is declared here.

namespace hkbInternal
{

// A script file: the C stream it reads from, the allocator that backs it and that allocator's
// user data.
struct HksFile
{
    _iobuf* m_file;          // 0x00
    void* m_allocator;       // 0x08
    void* m_allocatorUD;     // 0x10
};

// Reports whether the file's stream has hit its end.
int hksf_fgetc(HksFile* file)
{
    return feof(file->m_file);
}

}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hksf_feof

// @f4 0x141a16d90  Havok/script/vm/platform/file/filewindows.cpp:236
namespace ns_hkbInternal_hksf_clearerr {
namespace hkbInternal {

// The serializer's file handle: the CRT stream plus the callbacks it was opened with.
struct HksFile
{
    FILE* fp;           // 0x00
};

// src: PC_PDB_2019 0x141a16d90
void hksf_clearerr(HksFile* file)
{
    clearerr(file->fp);
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hksf_clearerr

// @f4 0x141a16da0  Havok/script/vm/platform/file/filewindows.cpp:254
namespace ns_hkbInternal_hksf_fgetc {
namespace hkbInternal {

// The serializer's file handle: the CRT stream plus the callbacks it was opened with.
struct HksFile
{
    FILE* fp;           // 0x00
};

// Reads one character from the file.
// src: REASONED (the body is the CRT fgetc applied to the stream the handle holds)
int hksf_fgetc(HksFile* file)
{
    return fgetc(file->fp);
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hksf_fgetc

// @f4 0x141a16db0  Havok/script/vm/platform/file/filewindows.cpp:261
namespace ns_hkbInternal_hksf_fseek {
namespace hkbInternal {

// The serializer's file handle: the CRT stream plus the callbacks it was opened with.
struct HksFile
{
    FILE* fp;           // 0x00
};

// src: PC_PDB_2019 0x141a16db0
int hksf_fseek(HksFile* file, long offset, int whence)
{
    return fseek(file->fp, offset, whence);
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hksf_fseek

// @f4 0x141a16dc0  Havok/script/vm/platform/file/filewindows.cpp:268
namespace ns_hkbInternal_hksf_ftell {
namespace hkbInternal {

// The serializer's file handle: the CRT stream plus the callbacks it was opened with.
struct HksFile
{
    FILE* fp;           // 0x00
};

// The position the stream is at.
// src: REASONED (the body is the CRT ftell applied to the stream the handle holds)
long hksf_ftell(HksFile* file)
{
    return ftell(file->fp);
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hksf_ftell

// @f4 0x141a16dd0  Havok/script/vm/platform/file/filewindows.cpp:275
int hkbInternal_hksf_ungetc(int c, FILE** stream)
{
    return ungetc(c, *stream);
}

// @f4 0x141a16de0  Havok/script/vm/platform/file/filewindows.cpp:282
// Reads a line into buf from the stream held by the given handle.
char* hkbInternal_hksf_fgets(char* buf, int size, FILE** pfile)
{
    return fgets(buf, size, *pfile);
}

// @f4 0x141a16df0  Havok/script/vm/platform/file/filewindows.cpp:289
namespace ns_hkbInternal_hksf_readFloat {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

extern char str_f[];

namespace hkbInternal {
struct HksFile {
    FILE* stream;
};
}

int hkbInternal_hksf_readFloat(hkbInternal::HksFile* file, float* d)
{
    return fscanf_s(file->stream, str_f, d);
}
}   // namespace ns_hkbInternal_hksf_readFloat

// @f4 0x141a16e10  Havok/script/vm/platform/file/filewindows.cpp:296
namespace ns_hkbInternal_hksf_ferror {
namespace hkbInternal {

// The serializer's file handle: the CRT stream plus the callbacks it was opened with.
struct HksFile
{
    FILE* fp;           // 0x00
};

// The stream's error flag.
// src: REASONED (the body is the CRT ferror applied to the stream the handle holds)
int hksf_ferror(HksFile* file)
{
    return ferror(file->fp);
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hksf_ferror

// @f4 0x141a16e20  Havok/script/vm/platform/file/filewindows.cpp:303
namespace ns_hkbInternal_hksf_setVbuf {
// src: PC_PDB_2019 0x141a16e20
// hkbInternal::hksf_setVbuf

namespace hkbInternal {

struct HksFile
{
    FILE* m_file;               // 0x00
    void* m_allocator;          // 0x08
    void* m_allocatorUD;        // 0x10
};

int hksf_setVbuf(HksFile* file, char* buffer, int mode, unsigned __int64 size);

} // namespace hkbInternal

int hkbInternal::hksf_setVbuf(HksFile* file, char* buffer, int mode, unsigned __int64 size)
{
    return setvbuf(file->m_file, buffer, mode, size);
}
}   // namespace ns_hkbInternal_hksf_setVbuf

// @f4 0x141a16e30  Havok/script/vm/platform/file/filewindows.cpp:310
namespace ns_hkbInternal_hksf_freopen {
// src: PC_PDB_2019 0x141a16e30
// hkbInternal::hksf_freopen

extern "C" __declspec(dllimport) int __cdecl freopen_s(void** pFile, const char* filename, const char* mode, void* stream);

namespace hkbInternal {

class HksFile
{
public:
    void* m_file;           // 0x00
    void* m_allocator;      // 0x08
    void* m_allocatorUD;    // 0x10
};

HksFile* hksf_freopen(const char* filename, const char* mode, HksFile* file);

HksFile* hksf_freopen(const char* filename, const char* mode, HksFile* file)
{
    freopen_s(&file->m_file, filename, mode, file->m_file);
    return file;
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hksf_freopen

// @f4 0x141a16ea0  Havok/script/vm/platform/file/filewindows.cpp:106
namespace ns_hkbInternal_hksf_fclose {
int hkbInternal_deleteFile(void* object);

struct HksFile
{
    FILE* file;
};

int hkbInternal_hksf_fclose(HksFile* object, bool closeUnderlyingFile)
{
    int result = 0;
    if (closeUnderlyingFile)
        result = fclose(object->file);
    hkbInternal_deleteFile(object);
    return result;
}
}   // namespace ns_hkbInternal_hksf_fclose

// @f4 0x141a16ee0  Havok/script/vm/platform/file/filewindows.cpp:120
extern void (*imp_remove)(void);

void hkbInternal_hksf_remove(void)
{
    imp_remove();
    return;
}

// @f4 0x141a16ef0  Havok/script/vm/platform/file/filewindows.cpp:129
extern void (*imp_rename)(void);

void hkbInternal_hksf_rename(void)
{
    imp_rename();
    return;
}

// @f4 0x141a16f00  Havok/script/vm/platform/file/filewindows.cpp:169
namespace ns_hkbInternal_hksf_fileLength {
extern "C" __declspec(dllimport) long ftell(void* stream);
extern "C" __declspec(dllimport) int fseek(void* stream, long offset, int origin);

int64_t hkbInternal_hksf_fileLength(void** file)
{
    int64_t position = ftell(*file);
    fseek(*file, 0, 2);
    int64_t size = ftell(*file);
    fseek(*file, static_cast<long>(position), 0);
    return size;
}
}   // namespace ns_hkbInternal_hksf_fileLength

// @f4 0x141a16f60  Havok/script/vm/platform/file/filewindows.cpp:181
size_t hkbInternal_hksf_fwrite(void* buffer, size_t size, size_t count, FILE** stream)
{
    FILE* file = *stream;
    return fwrite(buffer, size, count, file);
}

// @f4 0x141a16f70  Havok/script/vm/platform/file/filewindows.cpp:188
namespace ns_hkbInternal_hksf_fread {
namespace hkbInternal
{
// Open file the Havok file layer reads through.
struct HksFile
{
    FILE* m_file;            // 0x00
    void (*m_allocator)();   // 0x08
    void* m_allocatorUD;     // 0x10
};

unsigned __int64 hksf_fread(void* buf, unsigned __int64 size, unsigned __int64 n, HksFile* file);
}

// src: PC_PDB_2019 0x141a16f70
unsigned __int64 hkbInternal::hksf_fread(void* buf, unsigned __int64 size, unsigned __int64 n,
                                         hkbInternal::HksFile* file)
{
    return fread(buf, size, n, file->m_file);
}
}   // namespace ns_hkbInternal_hksf_fread

// @f4 0x141a16f80  Havok/script/vm/platform/file/filewindows.cpp:66
namespace ns_hkbInternal_hksf_patchFilename {
namespace hkbInternal {

// The filename patch is a no-op.
// src: PC_PDB_2019 0x141a16f80
int hksf_patchFilename(char* outbuffer, const char* filename)
{
    return 0;
}

}
}   // namespace ns_hkbInternal_hksf_patchFilename

// @f4 0x141a16f90  Havok/script/vm/platform/file/filewindows.cpp:138
void hkbInternal_replace_with_slash(char *pname,char oldchar,char newchar)
{
  char value1;

  value1 = *pname;
  while (value1 != '\0') {
    if (*pname == oldchar) {
      *pname = newchar;
    }
    pname = pname + 1;
    value1 = *pname;
  }
  return;
}

// @f4 0x141a16fb0  Havok/script/vm/platform/file/filewindows.cpp:151
extern void (*imp_mkdir)(void);

void hkbInternal_hksf_mkdir(void)
{
    imp_mkdir();
    return;
}

// @f4 0x141a16fc0  Havok/script/vm/platform/file/filewindows.cpp:160
extern void (*imp_rmdir)(void);

void hkbInternal_hksf_rmdir(void)
{
    imp_rmdir();
    return;
}

// @f4 0x141a16fd0  Havok/script/vm/platform/file/filecommon.cpp:12
void hkbInternal_hksf_debugvprintf(void* owner, void* args);

void hkbInternal_hksf_debugprintf(void* owner, ...)
{
    void* args = (char*)&owner + 8;
    hkbInternal_hksf_debugvprintf(owner, args);
}

// @f4 0x141a17000  Havok/script/vm/platform/file/filewindows.cpp:331
namespace ns_hkbInternal_hksf_debugvprintf {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal
{

void hksf_debugvprintf(char const* format, char* args)
{
    char buf[1000];
    _vsnprintf_s(buf, 1000, (size_t)-1, format, (va_list)args);
    OutputDebugStringA(buf);
}

}
}   // namespace ns_hkbInternal_hksf_debugvprintf

// @f4 0x141a17040  Havok/script/vm/luaplus/luastate_dumpobject.cpp:31
namespace ns_hkbInternal_LuaPlus_LuaStateOutFile_ctor_hkbScriptInternal {
struct LuaStateOutFile;

struct LuaStateOutFile
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
};

extern unsigned char hkbInternal_LuaPlus_LuaStateOutFile_vftable[];

LuaStateOutFile* hkbInternal_LuaPlus_LuaStateOutFile_ctor_hkbScriptInternal(LuaStateOutFile* apArg1)
{
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    apArg1->m0 = hkbInternal_LuaPlus_LuaStateOutFile_vftable;
    return apArg1;
}
}   // namespace ns_hkbInternal_LuaPlus_LuaStateOutFile_ctor_hkbScriptInternal

// @f4 0x141a17060  Havok/script/vm/luaplus/luastate_dumpobject.cpp:36
namespace ns_hkbInternal_LuaPlus_LuaStateOutFile_ctor_lua_State {
struct LuaStateOutFile;

struct LuaStateOutFile
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
};

extern unsigned char hkbInternal_LuaPlus_LuaStateOutFile_vftable[];
void hkbInternal_LuaPlus_LuaStateOutFile_Open(LuaStateOutFile*);

void* hkbInternal_LuaPlus_LuaStateOutFile_ctor_lua_State(LuaStateOutFile* apArg1)
{
    apArg1->m8 = 0;
    apArg1->m0 = hkbInternal_LuaPlus_LuaStateOutFile_vftable;
    apArg1->m10 = 0;
    hkbInternal_LuaPlus_LuaStateOutFile_Open(apArg1);
    return apArg1;
}
}   // namespace ns_hkbInternal_LuaPlus_LuaStateOutFile_ctor_lua_State

// @f4 0x141a170a0  Havok/script/vm/luaplus/luastate_dumpobject.cpp:41
namespace ns_hkbInternal_LuaPlus_LuaStateOutFile_dtor {
struct LuaStateOutFile;

struct LuaStateOutFile
{
    void* m0; // +0x0
};

extern unsigned char hkbInternal_LuaPlus_LuaStateOutFile_vftable[];
void hkbInternal_LuaPlus_LuaStateOutFile_Close(LuaStateOutFile*);

void hkbInternal_LuaPlus_LuaStateOutFile_dtor(LuaStateOutFile* apArg1)
{
    apArg1->m0 = hkbInternal_LuaPlus_LuaStateOutFile_vftable;
    hkbInternal_LuaPlus_LuaStateOutFile_Close(apArg1);
}
}   // namespace ns_hkbInternal_LuaPlus_LuaStateOutFile_dtor

// @f4 0x141a170c0  Havok/script/vm/luaplus/luastate_dumpobject.cpp:46
namespace ns_hkbInternal_LuaPlus_LuaStateOutFile_Open {
struct LuaStateOutFile
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    void* field08;
};

extern char str_wb;

void* hkbInternal_lua_getallocf(void* arg, void** out);
void* hkbInternal_hksf_fopen(void* arg, const char* name, void* a, void* b);

bool hkbInternal_LuaPlus_LuaStateOutFile_Open(LuaStateOutFile* self, void* s, void* fileName)
{
    self->unk10();

    void* local;
    void* result = hkbInternal_lua_getallocf(s, &local);
    void* created = hkbInternal_hksf_fopen(fileName, &str_wb, result, local);
    self->field08 = created;
    return created != 0;
}
}   // namespace ns_hkbInternal_LuaPlus_LuaStateOutFile_Open

// @f4 0x141a17130  Havok/script/vm/luaplus/luastate_dumpobject.cpp:56
namespace ns_hkbInternal_LuaPlus_LuaStateOutFile_Close {
// addr: 0x141a17130
// src: reasoned from the guarded tail call

namespace hkbInternal
{
    struct HksFile;
    int hksf_fclose(HksFile* file, bool close);
}

struct LuaStateOutFile
{
    uint64_t unk00;
    hkbInternal::HksFile* file;
    uint8_t enabled;
};

void hkbInternal_LuaPlus_LuaStateOutFile_Close(LuaStateOutFile* self)
{
    if (self->file != 0 && self->enabled != 0)
        hkbInternal::hksf_fclose(self->file, true);
}
}   // namespace ns_hkbInternal_LuaPlus_LuaStateOutFile_Close

// @f4 0x141a17160  Havok/script/vm/luaplus/luastate_dumpobject.cpp:64
namespace ns_hkbInternal_LuaPlus_LuaStateOutFile_Print {
// src: PC_PDB_2019 0x141a17160

namespace hkbInternal
{
    struct HksFile
    {
    };

    // The printf-style helper of the Lua file interface.
    int hksf_fprintf(HksFile* pFile, char const* pfmt, ...);

    namespace LuaPlus
    {
        // A Lua output file; the file handle sits at offset 8.
        class LuaStateOutFile
        {
        public:
            virtual void Print(char const* pfmt, ...);

        private:
            HksFile* m_pFile;
        };

        // src: PC_PDB_2019 0x141a17160
        void LuaStateOutFile::Print(char const* str, ...)
        {
            va_list args;
            va_start(args, str);
            hksf_fprintf(m_pFile, str, args);
            va_end(args);
        }
    }
}
}   // namespace ns_hkbInternal_LuaPlus_LuaStateOutFile_Print

// @f4 0x141a171b0  Havok/script/vm/luaplus/luastate_dumpobject.cpp:672
namespace ns_hkbInternal_LuaPlus_LuaStateOutFile_Indent {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace hkbInternal { namespace LuaPlus {

struct LuaStateOutFile
{
    virtual void* unknown000(unsigned int flags);
    virtual bool unknown008(void* state, const char* filename);
    virtual void unknown010();
    virtual void unknown018(const char* format, ...);
};

}}

void hkbInternal_LuaPlus_LuaStateOutFile_Indent(hkbInternal::LuaPlus::LuaStateOutFile* object, unsigned int indentLevel)
{
    char spaces[500];
    unsigned int index = 0;
    for (; index < indentLevel; ++index)
        spaces[index] = 9;
    spaces[index] = 0;
    object->unknown018(spaces);
}
}   // namespace ns_hkbInternal_LuaPlus_LuaStateOutFile_Indent

// @f4 0x141a17200  Havok/script/vm/luaplus/luaplus.cpp:32
namespace ns_hkbInternal_LuaPlus_hks_default_luaplus_errorFunc {
namespace hkbInternal {

struct lua_State;

namespace LuaPlus {

// src: PC_PDB_2019 0x141a17200
void hks_default_luaplus_errorFunc(lua_State*, const char* msg)
{
    fprintf(stderr, "LuaFunction Error: %s\n", msg);
    __debugbreak();
}

}
}
}   // namespace ns_hkbInternal_LuaPlus_hks_default_luaplus_errorFunc

// @f4 0x141a17230  Havok/script/vm/luaplus/luastate_dumpobject.cpp:80
namespace ns_hkbInternal_LuaPlus_luaI_addquotedbinary {
// An output stream with a printf-style virtual writer; the class is not identified yet.
class LuaStateOutFile {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Printf(const char* format, ...);
};

// Writes a string in double quotes, escaping quotes, backslashes, control characters and unprintable bytes.
void hkbInternal_LuaPlus_luaI_addquotedbinary(LuaStateOutFile* file, const char* s, size_t l)
{
    file->Printf("%c", '"');
    for (; l--; ++s) {
        switch (*s) {
        case '"':
        case '\\':
            file->Printf("\\%c", *s);
            break;
        case '\a':
            file->Printf("\\a");
            break;
        case '\b':
            file->Printf("\\b");
            break;
        case '\f':
            file->Printf("\\f");
            break;
        case '\n':
            file->Printf("\\n");
            break;
        case '\r':
            file->Printf("\\r");
            break;
        case '\t':
            file->Printf("\\t");
            break;
        case '\v':
            file->Printf("\\v");
            break;
        default:
            if (isprint(static_cast<unsigned char>(*s))) {
                file->Printf("%c", *s);
            } else {
                file->Printf("\\x%02x", static_cast<unsigned char>(*s));
            }
            break;
        }
    }
    file->Printf("%c", '"');
}
}   // namespace ns_hkbInternal_LuaPlus_luaI_addquotedbinary

// @f4 0x141a17410  Havok/script/vm/luaplus/luastate_dumpobject.cpp:136
namespace ns_hkbInternal_LuaPlus_WriteKey {
extern "C" __declspec(dllimport) int isdigit(int ch);
extern "C" __declspec(dllimport) int isalnum(int ch);

extern const char str_s[];
extern const char str_empty_46[];
extern const char str_empty_35[];

namespace hkbInternal
{
struct lua_State;
struct HksObject;

float hks_obj_tonumber(lua_State* state, const HksObject* object);
const char* hks_obj_tolstring(lua_State* state, HksObject* object, unsigned __int64* length);

namespace LuaPlus
{
struct LuaStateOutFile
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void Print(const char* format, ...);
};

struct LuaObject
{
    lua_State* m_state;
    uint32_t m_type;

    unsigned __int64 ObjLen() const;
};
}
}

extern void hkbInternal_LuaPlus_luaI_addquotedbinary(hkbInternal::LuaPlus::LuaStateOutFile* file, const char* str, unsigned __int64 len);

namespace hkbInternal
{
namespace LuaPlus
{
// src: PC_PDB_2019 0x141a17410
void WriteKey(LuaStateOutFile* file, LuaObject* key)
{
    uint32_t kind = key->m_type & 0xf;

    if (kind == 3)
    {
        float value = hks_obj_tonumber(key->m_state, reinterpret_cast<const HksObject*>(&key->m_type));
        return file->Print("[%.16g]", value);
    }

    if (kind == 4)
    {
        const char* text = hks_obj_tolstring(key->m_state, reinterpret_cast<HksObject*>(&key->m_type), 0);
        const char* p = text;
        bool valid = true;
        if (isdigit(*p))
            valid = false;

        for (; *p; ++p)
        {
            if (!isalnum(*p) && *p != '_')
            {
                valid = false;
                break;
            }
        }

        if (valid)
        {
            const char* name = hks_obj_tolstring(key->m_state, reinterpret_cast<HksObject*>(&key->m_type), 0);
            file->Print(str_s, name);
            return;
        }

        file->Print(str_empty_46);
        unsigned __int64 len = key->ObjLen();
        const char* rest = hks_obj_tolstring(key->m_state, reinterpret_cast<HksObject*>(&key->m_type), 0);
        hkbInternal_LuaPlus_luaI_addquotedbinary(file, rest, len);
        file->Print(str_empty_35);
    }
}
}
}
}   // namespace ns_hkbInternal_LuaPlus_WriteKey

// @f4 0x141a17560  Havok/script/vm/platform/assert/assert.cpp:46
extern const char str_Havok_Script_Assertion_r_build_0x_08X_fa[];

// src: PC_PDB_2019 0x141a17560 hkbInternal::hksDefaultErrorFunction
int hkbInternal_hksDefaultErrorFunction(void* a, int b, void* c, int e, void* f, void* g)
{
  printf(str_Havok_Script_Assertion_r_build_0x_08X_fa, e, f, c, g, a, b);
  return 1;
}

// @f4 0x141a175b0  Havok/script/vm/platform/memory/Memory.cpp:43
void* hkbInternal_hks_defaultAllocator(void* unused, void* source, size_t size, size_t alignment)
{
    void* result = 0;

    if (alignment != 0)
    {
        result = _aligned_malloc(alignment, 0x10);

        if (source != 0)
            memcpy(result, source, size);
    }

    if (source != 0)
        _aligned_free(source);

    return result;
}

// @f4 0x141a17620  Havok/script/vm/platform/file/filewindows.cpp:35
namespace ns_hkbInternal_allocateFile {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal
{
    void* hks_defaultAllocator(void*, void*, unsigned __int64, unsigned __int64);
}

typedef void* (*Allocator)(void*, void*, unsigned __int64, unsigned __int64);

struct AllocatedBlock
{
    uint8_t unknown000[8];
    Allocator allocator;
    void* source;
};

void* hkbInternal_allocateFile(void* allocator, void* allocatorUD)
{
    Allocator chosen = allocator ? (Allocator)allocator : &hkbInternal::hks_defaultAllocator;
    AllocatedBlock* block;
    if (chosen)
    {
        block = (AllocatedBlock*)chosen(allocatorUD, nullptr, 0, 0x18);
        if (block)
        {
            block->allocator = chosen;
            block->source = allocatorUD;
        }
    }
    else
    {
        block = nullptr;
    }
    return block;
}
}   // namespace ns_hkbInternal_allocateFile

// @f4 0x141a17680  Havok/script/vm/platform/file/filewindows.cpp:53
namespace ns_hkbInternal_deleteFile {
void hkbInternal_deleteFile(void* file)
{
    struct Caller {
        uint8_t unknown000[8];
        void (*unknown008)(void*, void*, uint32_t, uint32_t);
        void* unknown010;
    };
    Caller* caller = static_cast<Caller*>(file);
    caller->unknown008(caller->unknown010, file, 0x18, 0);
}
}   // namespace ns_hkbInternal_deleteFile

// @f4 0x141a176a0  Havok/script/vm/platform/memory/hks_dlmalloc.cpp:3694
namespace ns_hkbInternal_hks_dlmalloc_hks_mmap {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal { namespace hks { namespace dlmalloc {

class malloc_state
{
public:
    uint8_t unknown000[0x390];
    void* (*unknown390)(void*, uint64_t, uint64_t, uint64_t);
    void* unknown398;
    uint8_t unknown3a0[0x10];
    uint64_t unknown3b0;
    uint64_t (*unknown3b8)(malloc_state*);
};

} } }

using namespace hkbInternal::hks::dlmalloc;

void* hkbInternal_hks_dlmalloc_hks_mmap(malloc_state* s, uint64_t nsize)
{
    if (s->unknown3b8(s) >= nsize)
    {
        void* context = s->unknown398;
        void* result = s->unknown390(context, 0, 0, nsize);
        if (result)
        {
            s->unknown3b0 += nsize;
            return result;
        }
    }
    return (void*)-1;
}
}   // namespace ns_hkbInternal_hks_dlmalloc_hks_mmap

// @f4 0x141a17700  Havok/script/vm/platform/memory/hks_dlmalloc.cpp:3718
namespace ns_hkbInternal_hks_dlmalloc_hks_unmap {
// addr: 0x141a17700
// src: reasoned

struct malloc_state {
    uint8_t unk000[0x390];
    uint64_t unk390;
    uint64_t unk398;
    uint8_t unk3a0[0x10];
    uint64_t unk3b0;
};

typedef uint64_t (*Callback)(uint64_t, void*, uint64_t, uint64_t);

int hkbInternal_hks_dlmalloc_hks_unmap(malloc_state* s, void* data, uint64_t size)
{
    Callback callback = (Callback)s->unk390;
    callback(s->unk398, data, size, 0);
    s->unk3b0 -= size;
    return 0;
}
}   // namespace ns_hkbInternal_hks_dlmalloc_hks_unmap

// @f4 0x141a17740  Havok/script/vm/platform/memory/hks_dlmalloc.cpp:3429
namespace ns_hkbInternal_hks_dlmalloc_hks_mspace_malloc {
namespace hkbInternal {
namespace hks {
namespace dlmalloc {

struct malloc_chunk {
    size_t prev_foot;
    size_t head;
    malloc_chunk* fd;
    malloc_chunk* bk;
};

struct malloc_tree_chunk {
    size_t prev_foot;
    size_t head;
    malloc_tree_chunk* fd;
    malloc_tree_chunk* bk;
    malloc_tree_chunk* child[2];
    malloc_tree_chunk* parent;
    uint32_t index;
};

struct malloc_segment {
    char* base;
    size_t size;
    malloc_segment* next;
    uint32_t sflags;
};

struct malloc_state {
    uint32_t smallmap;
    uint32_t treemap;
    size_t dvsize;
    size_t topsize;
    char* least_addr;
    malloc_chunk* dv;
    malloc_chunk* top;
    size_t trim_check;
    size_t release_checks;
    size_t magic;
    malloc_chunk* smallbins[66];
    malloc_tree_chunk* treebins[32];
    size_t footprint;
    size_t max_footprint;
    uint32_t mflags;
    malloc_segment seg;
};

extern "C" void* hkbInternal_hks_dlmalloc_tmalloc_small(malloc_state* m, size_t nb);
extern "C" void* hkbInternal_hks_dlmalloc_tmalloc_large(malloc_state* m, size_t nb);
extern "C" void* hkbInternal_hks_dlmalloc_sys_alloc(malloc_state* m, size_t nb);

// src: PC_PDB_2019 0x141a17740
void* hks_mspace_malloc(void* msp, size_t bytes) {
    malloc_state* m = static_cast<malloc_state*>(msp);
    void* mem;
    size_t nb;

    if (bytes <= 0xf0) {
        nb = (bytes < 0x17) ? 0x20 : ((bytes + 0xf) & ~static_cast<size_t>(7));
        uint32_t idx = static_cast<uint32_t>(nb >> 3);
        uint32_t smallbits = m->smallmap >> idx;

        if ((smallbits & 3) != 0) {
            idx += ~smallbits & 1;
            malloc_chunk* b = reinterpret_cast<malloc_chunk*>(&m->smallbins[idx << 1]);
            malloc_chunk* p = b->fd;
            malloc_chunk* f = p->fd;
            if (b == f) {
                m->smallmap &= ~(1u << idx);
            } else {
                b->fd = f;
                f->bk = b;
            }
            size_t psize = static_cast<size_t>(idx << 3);
            p->head = psize | 3;
            reinterpret_cast<malloc_chunk*>(reinterpret_cast<char*>(p) + psize)->head |= 1;
            return &p->fd;
        } else if (nb > m->dvsize) {
            if (smallbits != 0) {
                uint32_t leftbits = (smallbits << idx) & ((~static_cast<uint32_t>(0) << idx) << 1);
                uint32_t leastbit = leftbits & (0u - leftbits);
                unsigned long i;
                _BitScanForward(&i, leastbit);
                malloc_chunk* b = reinterpret_cast<malloc_chunk*>(&m->smallbins[i << 1]);
                malloc_chunk* p = b->fd;
                malloc_chunk* f = p->fd;
                if (b == f) {
                    m->smallmap &= ~(1u << i);
                } else {
                    b->fd = f;
                    f->bk = b;
                }
                size_t psize = static_cast<size_t>(i << 3);
                size_t rsize = psize - nb;
                if (rsize < 0x20) {
                    p->head = psize | 3;
                    reinterpret_cast<malloc_chunk*>(reinterpret_cast<char*>(p) + psize)->head |= 1;
                } else {
                    p->head = nb | 3;
                    malloc_chunk* r = reinterpret_cast<malloc_chunk*>(reinterpret_cast<char*>(p) + nb);
                    r->head = rsize | 1;
                    reinterpret_cast<malloc_chunk*>(reinterpret_cast<char*>(r) + rsize)->prev_foot = rsize;
                    if (m->dvsize != 0) {
                        malloc_chunk* dv = m->dv;
                        size_t dvsize = m->dvsize;
                        uint32_t dvidx = static_cast<uint32_t>(dvsize >> 3);
                        malloc_chunk* dvb = reinterpret_cast<malloc_chunk*>(&m->smallbins[dvidx << 1]);
                        malloc_chunk* dvf = dvb;
                        if ((m->smallmap & (1u << dvidx)) == 0) {
                            m->smallmap |= (1u << dvidx);
                        } else {
                            dvf = dvb->fd;
                        }
                        dvb->fd = dv;
                        dvf->bk = dv;
                        dv->fd = dvf;
                        dv->bk = dvb;
                    }
                    m->dvsize = rsize;
                    m->dv = r;
                }
                return &p->fd;
            } else if (m->treemap != 0 && (mem = hkbInternal_hks_dlmalloc_tmalloc_small(m, nb)) != 0) {
                return mem;
            }
        }
    } else if (bytes >= (0 - static_cast<size_t>(0x80))) {
        nb = ~static_cast<size_t>(0);
    } else {
        nb = (bytes + 0xf) & ~static_cast<size_t>(7);
        if (m->treemap != 0 && (mem = hkbInternal_hks_dlmalloc_tmalloc_large(m, nb)) != 0) {
            return mem;
        }
    }

    if (nb <= m->dvsize) {
        size_t rsize = m->dvsize - nb;
        malloc_chunk* p = m->dv;
        if (rsize >= 0x20) {
            malloc_chunk* r = m->dv = reinterpret_cast<malloc_chunk*>(reinterpret_cast<char*>(p) + nb);
            m->dvsize = rsize;
            r->head = rsize | 1;
            reinterpret_cast<malloc_chunk*>(reinterpret_cast<char*>(r) + rsize)->prev_foot = rsize;
            p->head = nb | 3;
        } else {
            size_t dvs = m->dvsize;
            m->dvsize = 0;
            m->dv = 0;
            p->head = dvs | 3;
            reinterpret_cast<malloc_chunk*>(reinterpret_cast<char*>(p) + dvs)->head |= 1;
        }
        return &p->fd;
    } else if (nb < m->topsize) {
        size_t rsize = m->topsize -= nb;
        malloc_chunk* p = m->top;
        malloc_chunk* r = m->top = reinterpret_cast<malloc_chunk*>(reinterpret_cast<char*>(p) + nb);
        r->head = rsize | 1;
        p->head = nb | 3;
        return &p->fd;
    }

    return hkbInternal_hks_dlmalloc_sys_alloc(m, nb);
}

}  // namespace dlmalloc
}  // namespace hks
}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_dlmalloc_hks_mspace_malloc

// @f4 0x141a17a30  Havok/script/vm/platform/memory/hks_dlmalloc.cpp:3541
#pragma push_macro("CINUSE_BIT")
#pragma push_macro("CORRUPTION_ERROR_ACTION")
#pragma push_macro("FLAG_BITS")
#pragma push_macro("INUSE_BITS")
#pragma push_macro("MMAP_FOOT_PAD")
#pragma push_macro("NSMALLBINS")
#pragma push_macro("NTREEBINS")
#pragma push_macro("PINUSE_BIT")
#pragma push_macro("POSTACTION")
#pragma push_macro("PREACTION")
#pragma push_macro("RTCHECK")
#pragma push_macro("SIZE_T_BITSIZE")
#pragma push_macro("SIZE_T_ONE")
#pragma push_macro("SMALLBIN_SHIFT")
#pragma push_macro("TREEBIN_SHIFT")
#pragma push_macro("USAGE_ERROR_ACTION")
#pragma push_macro("chunk_minus_offset")
#pragma push_macro("chunk_plus_offset")
#pragma push_macro("chunksize")
#pragma push_macro("cinuse")
#pragma push_macro("clear_pinuse")
#pragma push_macro("clear_smallmap")
#pragma push_macro("clear_treemap")
#pragma push_macro("idx2bit")
#pragma push_macro("is_mmapped")
#pragma push_macro("is_small")
#pragma push_macro("leftshift_for_tree_index")
#pragma push_macro("mark_smallmap")
#pragma push_macro("mark_treemap")
#pragma push_macro("mem2chunk")
#pragma push_macro("ok_address")
#pragma push_macro("ok_inuse")
#pragma push_macro("ok_magic")
#pragma push_macro("ok_next")
#pragma push_macro("ok_pinuse")
#pragma push_macro("pinuse")
#pragma push_macro("set_foot")
#pragma push_macro("set_free_with_pinuse")
#pragma push_macro("set_size_and_pinuse_of_free_chunk")
#pragma push_macro("should_trim")
#pragma push_macro("small_index")
#pragma push_macro("smallbin_at")
#pragma push_macro("smallmap_is_marked")
#pragma push_macro("treebin_at")
#pragma push_macro("treemap_is_marked")
namespace ns_hkbInternal_hks_dlmalloc_hks_mspace_free {
// Havok Script's embedded copy of Doug Lea's dlmalloc (public domain), built
// INSECURE, without FOOTERS and without locks.
namespace hkbInternal { namespace hks { namespace dlmalloc {

typedef unsigned int bindex_t;
typedef unsigned int binmap_t;

struct malloc_chunk
{
    size_t prev_foot;
    size_t head;
    malloc_chunk* fd;
    malloc_chunk* bk;
};
typedef malloc_chunk* mchunkptr;
typedef malloc_chunk* sbinptr;

struct malloc_tree_chunk
{
    size_t prev_foot;
    size_t head;
    malloc_tree_chunk* fd;
    malloc_tree_chunk* bk;
    malloc_tree_chunk* child[2];
    malloc_tree_chunk* parent;
    bindex_t index;
};
typedef malloc_tree_chunk* tchunkptr;
typedef malloc_tree_chunk* tbinptr;

struct malloc_state
{
    binmap_t smallmap;
    binmap_t treemap;
    size_t dvsize;
    size_t topsize;
    char* least_addr;
    mchunkptr dv;
    mchunkptr top;
    size_t trim_check;
    size_t release_checks;
    size_t magic;
    mchunkptr smallbins[(32 + 1) * 2];
    tbinptr treebins[32];
    size_t footprint;
};
typedef malloc_state* mstate;

int hks_unmap(malloc_state* m, void* ptr, size_t size);
size_t release_unused_segments(malloc_state* m);
int sys_trim(malloc_state* m, size_t pad);

#define SIZE_T_ONE ((size_t)1)
#define SIZE_T_BITSIZE (sizeof(size_t) << 3)
#define PINUSE_BIT (SIZE_T_ONE)
#define CINUSE_BIT ((size_t)2)
#define INUSE_BITS (PINUSE_BIT | CINUSE_BIT)
#define FLAG_BITS ((size_t)7)
#define MMAP_FOOT_PAD ((size_t)0x20)
#define NSMALLBINS (32U)
#define NTREEBINS (32U)
#define SMALLBIN_SHIFT (3U)
#define TREEBIN_SHIFT (8U)

#define mem2chunk(mem) ((mchunkptr)((char*)(mem) - 0x10))
#define chunksize(p) ((p)->head & ~(FLAG_BITS))
#define cinuse(p) ((p)->head & CINUSE_BIT)
#define pinuse(p) ((p)->head & PINUSE_BIT)
#define is_mmapped(p) (((p)->head & INUSE_BITS) == 0)
#define chunk_plus_offset(p, s) ((mchunkptr)(((char*)(p)) + (s)))
#define chunk_minus_offset(p, s) ((mchunkptr)(((char*)(p)) - (s)))
#define clear_pinuse(p) ((p)->head &= ~PINUSE_BIT)
#define set_foot(p, s) (((mchunkptr)((char*)(p) + (s)))->prev_foot = (s))
#define set_size_and_pinuse_of_free_chunk(p, s) ((p)->head = (s | PINUSE_BIT), set_foot(p, s))
#define set_free_with_pinuse(p, s, n) (clear_pinuse(n), set_size_and_pinuse_of_free_chunk(p, s))

#define is_small(s) (((s) >> SMALLBIN_SHIFT) < NSMALLBINS)
#define small_index(s) (bindex_t)((s) >> SMALLBIN_SHIFT)
#define smallbin_at(M, i) ((sbinptr)((char*)&((M)->smallbins[(i) << 1])))
#define treebin_at(M, i) (&((M)->treebins[i]))
#define idx2bit(i) ((binmap_t)(1) << (i))
#define mark_smallmap(M, i) ((M)->smallmap |= idx2bit(i))
#define clear_smallmap(M, i) ((M)->smallmap &= ~idx2bit(i))
#define smallmap_is_marked(M, i) ((M)->smallmap & idx2bit(i))
#define mark_treemap(M, i) ((M)->treemap |= idx2bit(i))
#define clear_treemap(M, i) ((M)->treemap &= ~idx2bit(i))
#define treemap_is_marked(M, i) ((M)->treemap & idx2bit(i))
#define leftshift_for_tree_index(i) ((i == NTREEBINS - 1) ? 0 : ((SIZE_T_BITSIZE - SIZE_T_ONE) - (((i) >> 1) + TREEBIN_SHIFT - 2)))
#define RTCHECK(e) (1)
#define ok_address(M, a) (1)
#define ok_next(b, n) (1)
#define ok_inuse(p) (1)
#define ok_pinuse(p) (1)
#define ok_magic(M) (1)
#define PREACTION(M) (0)
#define POSTACTION(M)
#define USAGE_ERROR_ACTION(m, p) abort()
#define CORRUPTION_ERROR_ACTION(m) abort()
#define should_trim(M, s) ((s) > (M)->trim_check)

static __forceinline bindex_t compute_tree_index(size_t S)
{
    bindex_t I;
    size_t X = S >> TREEBIN_SHIFT;
    if (X == 0)
        I = 0;
    else if (X > 0xFFFF)
        I = NTREEBINS - 1;
    else {
        unsigned int K;
        _BitScanReverse((unsigned long*)&K, (unsigned long)X);
        I = (bindex_t)((K << 1) + ((S >> (K + (TREEBIN_SHIFT - 1)) & 1)));
    }
    return I;
}

static __forceinline void insert_small_chunk(mstate M, mchunkptr P, size_t S)
{
    bindex_t I = small_index(S);
    mchunkptr B = smallbin_at(M, I);
    mchunkptr F = B;
    if (!smallmap_is_marked(M, I))
        mark_smallmap(M, I);
    else if (RTCHECK(ok_address(M, B->fd)))
        F = B->fd;
    else {
        CORRUPTION_ERROR_ACTION(M);
    }
    B->fd = P;
    F->bk = P;
    P->fd = F;
    P->bk = B;
}

static __forceinline void unlink_small_chunk(mstate M, mchunkptr P, size_t S)
{
    mchunkptr F = P->fd;
    mchunkptr B = P->bk;
    bindex_t I = small_index(S);
    if (F == B)
        clear_smallmap(M, I);
    else if (RTCHECK((F == smallbin_at(M, I) || ok_address(M, F)) &&
                     (B == smallbin_at(M, I) || ok_address(M, B)))) {
        F->bk = B;
        B->fd = F;
    }
    else {
        CORRUPTION_ERROR_ACTION(M);
    }
}

static __forceinline void insert_large_chunk(mstate M, tchunkptr X, size_t S)
{
    tbinptr* H;
    bindex_t I = compute_tree_index(S);
    H = treebin_at(M, I);
    X->index = I;
    X->child[0] = X->child[1] = 0;
    if (!treemap_is_marked(M, I)) {
        mark_treemap(M, I);
        *H = X;
        X->parent = (tchunkptr)H;
        X->fd = X->bk = X;
    }
    else {
        tchunkptr T = *H;
        size_t K = S << leftshift_for_tree_index(I);
        for (;;) {
            if (chunksize(T) != S) {
                tchunkptr* C = &(T->child[(K >> (SIZE_T_BITSIZE - SIZE_T_ONE)) & 1]);
                K <<= 1;
                if (*C != 0)
                    T = *C;
                else if (RTCHECK(ok_address(M, C))) {
                    *C = X;
                    X->parent = T;
                    X->fd = X->bk = X;
                    break;
                }
                else {
                    CORRUPTION_ERROR_ACTION(M);
                    break;
                }
            }
            else {
                tchunkptr F = T->fd;
                if (RTCHECK(ok_address(M, T) && ok_address(M, F))) {
                    T->fd = F->bk = X;
                    X->fd = F;
                    X->bk = T;
                    X->parent = 0;
                    break;
                }
                else {
                    CORRUPTION_ERROR_ACTION(M);
                    break;
                }
            }
        }
    }
}

static __forceinline void unlink_large_chunk(mstate M, tchunkptr X)
{
    tchunkptr XP = X->parent;
    tchunkptr R;
    if (X->bk != X) {
        tchunkptr F = X->fd;
        R = X->bk;
        if (RTCHECK(ok_address(M, F))) {
            F->bk = R;
            R->fd = F;
        }
        else {
            CORRUPTION_ERROR_ACTION(M);
        }
    }
    else {
        tchunkptr* RP;
        if (((R = *(RP = &(X->child[1]))) != 0) ||
            ((R = *(RP = &(X->child[0]))) != 0)) {
            tchunkptr* CP;
            while ((*(CP = &(R->child[1])) != 0) ||
                   (*(CP = &(R->child[0])) != 0)) {
                R = *(RP = CP);
            }
            if (RTCHECK(ok_address(M, RP)))
                *RP = 0;
            else {
                CORRUPTION_ERROR_ACTION(M);
            }
        }
    }
    if (XP != 0) {
        tbinptr* H = treebin_at(M, X->index);
        if (X == *H) {
            if ((*H = R) == 0)
                clear_treemap(M, X->index);
        }
        else if (RTCHECK(ok_address(M, XP))) {
            if (XP->child[0] == X)
                XP->child[0] = R;
            else
                XP->child[1] = R;
        }
        else
            CORRUPTION_ERROR_ACTION(M);
        if (R != 0) {
            if (RTCHECK(ok_address(M, R))) {
                tchunkptr C0, C1;
                R->parent = XP;
                if ((C0 = X->child[0]) != 0) {
                    if (RTCHECK(ok_address(M, C0))) {
                        R->child[0] = C0;
                        C0->parent = R;
                    }
                    else
                        CORRUPTION_ERROR_ACTION(M);
                }
                if ((C1 = X->child[1]) != 0) {
                    if (RTCHECK(ok_address(M, C1))) {
                        R->child[1] = C1;
                        C1->parent = R;
                    }
                    else
                        CORRUPTION_ERROR_ACTION(M);
                }
            }
            else
                CORRUPTION_ERROR_ACTION(M);
        }
    }
}

static __forceinline void unlink_chunk(mstate M, mchunkptr P, size_t S)
{
    if (is_small(S))
        unlink_small_chunk(M, P, S);
    else {
        tchunkptr TP = (tchunkptr)(P);
        unlink_large_chunk(M, TP);
    }
}

}}}

namespace hkbInternal { namespace hks { namespace dlmalloc {

// src: PC_PDB_2019 0x141a17a30
void hks_mspace_free(void* msp, void* mem)
{
    if (mem != 0) {
        mchunkptr p = mem2chunk(mem);
        mstate fm = (mstate)msp;
        if (!ok_magic(fm)) {
            USAGE_ERROR_ACTION(fm, p);
            return;
        }
        if (!PREACTION(fm)) {
            if (RTCHECK(ok_address(fm, p) && ok_inuse(p))) {
                size_t psize = chunksize(p);
                mchunkptr next = chunk_plus_offset(p, psize);
                if (!pinuse(p)) {
                    size_t prevsize = p->prev_foot;
                    if (is_mmapped(p)) {
                        psize += prevsize + MMAP_FOOT_PAD;
                        if (hks_unmap(fm, (char*)p - prevsize, psize) == 0)
                            fm->footprint -= psize;
                        goto postaction;
                    }
                    else {
                        mchunkptr prev = chunk_minus_offset(p, prevsize);
                        psize += prevsize;
                        p = prev;
                        if (RTCHECK(ok_address(fm, prev))) {
                            if (p != fm->dv) {
                                unlink_chunk(fm, p, prevsize);
                            }
                            else if ((next->head & INUSE_BITS) == INUSE_BITS) {
                                fm->dvsize = psize;
                                set_free_with_pinuse(p, psize, next);
                                goto postaction;
                            }
                        }
                        else
                            goto erroraction;
                    }
                }

                if (RTCHECK(ok_next(p, next) && ok_pinuse(next))) {
                    if (!cinuse(next)) {
                        if (next == fm->top) {
                            size_t tsize = fm->topsize += psize;
                            fm->top = p;
                            p->head = tsize | PINUSE_BIT;
                            if (p == fm->dv) {
                                fm->dv = 0;
                                fm->dvsize = 0;
                            }
                            if (should_trim(fm, tsize))
                                sys_trim(fm, 0);
                            goto postaction;
                        }
                        else if (next == fm->dv) {
                            size_t dsize = fm->dvsize += psize;
                            fm->dv = p;
                            set_size_and_pinuse_of_free_chunk(p, dsize);
                            goto postaction;
                        }
                        else {
                            size_t nsize = chunksize(next);
                            psize += nsize;
                            unlink_chunk(fm, next, nsize);
                            set_size_and_pinuse_of_free_chunk(p, psize);
                            if (p == fm->dv) {
                                fm->dvsize = psize;
                                goto postaction;
                            }
                        }
                    }
                    else
                        set_free_with_pinuse(p, psize, next);

                    if (is_small(psize)) {
                        insert_small_chunk(fm, p, psize);
                    }
                    else {
                        tchunkptr tp = (tchunkptr)p;
                        insert_large_chunk(fm, tp, psize);
                        if (--fm->release_checks == 0)
                            release_unused_segments(fm);
                    }
                    goto postaction;
                }
            }
        erroraction:
            USAGE_ERROR_ACTION(fm, p);
        postaction:
            POSTACTION(fm);
        }
    }
}

}}}
}   // namespace ns_hkbInternal_hks_dlmalloc_hks_mspace_free
#pragma pop_macro("CINUSE_BIT")
#pragma pop_macro("CORRUPTION_ERROR_ACTION")
#pragma pop_macro("FLAG_BITS")
#pragma pop_macro("INUSE_BITS")
#pragma pop_macro("MMAP_FOOT_PAD")
#pragma pop_macro("NSMALLBINS")
#pragma pop_macro("NTREEBINS")
#pragma pop_macro("PINUSE_BIT")
#pragma pop_macro("POSTACTION")
#pragma pop_macro("PREACTION")
#pragma pop_macro("RTCHECK")
#pragma pop_macro("SIZE_T_BITSIZE")
#pragma pop_macro("SIZE_T_ONE")
#pragma pop_macro("SMALLBIN_SHIFT")
#pragma pop_macro("TREEBIN_SHIFT")
#pragma pop_macro("USAGE_ERROR_ACTION")
#pragma pop_macro("chunk_minus_offset")
#pragma pop_macro("chunk_plus_offset")
#pragma pop_macro("chunksize")
#pragma pop_macro("cinuse")
#pragma pop_macro("clear_pinuse")
#pragma pop_macro("clear_smallmap")
#pragma pop_macro("clear_treemap")
#pragma pop_macro("idx2bit")
#pragma pop_macro("is_mmapped")
#pragma pop_macro("is_small")
#pragma pop_macro("leftshift_for_tree_index")
#pragma pop_macro("mark_smallmap")
#pragma pop_macro("mark_treemap")
#pragma pop_macro("mem2chunk")
#pragma pop_macro("ok_address")
#pragma pop_macro("ok_inuse")
#pragma pop_macro("ok_magic")
#pragma pop_macro("ok_next")
#pragma pop_macro("ok_pinuse")
#pragma pop_macro("pinuse")
#pragma pop_macro("set_foot")
#pragma pop_macro("set_free_with_pinuse")
#pragma pop_macro("set_size_and_pinuse_of_free_chunk")
#pragma pop_macro("should_trim")
#pragma pop_macro("small_index")
#pragma pop_macro("smallbin_at")
#pragma pop_macro("smallmap_is_marked")
#pragma pop_macro("treebin_at")
#pragma pop_macro("treemap_is_marked")

// @f4 0x141a17ef0  Havok/script/vm/platform/memory/hks_dlmalloc.cpp:3642
void hkbInternal_hks_dlmalloc_hks_mspace_malloc(void* a, void* b);
void hkbInternal_hks_dlmalloc_internal_realloc(void* a, void* b, void* c);

void hkbInternal_hks_dlmalloc_hks_mspace_realloc(void* a, void* b, void* c)
{
    if (b == 0)
        return hkbInternal_hks_dlmalloc_hks_mspace_malloc(a, c);
    return hkbInternal_hks_dlmalloc_internal_realloc(a, b, c);
}

// @f4 0x141a17f10  Havok/script/vm/platform/memory/hks_dlmalloc.cpp:3402
namespace ns_hkbInternal_hks_dlmalloc_hks_destroy_mspace {
struct malloc_segment
{
    void* base;
    uint64_t size;
    malloc_segment* next;
    uint32_t sflags;
};

struct malloc_state
{
    uint8_t unk00[0x370];
    malloc_segment seg;
};

int hkbInternal_hks_dlmalloc_hks_unmap(malloc_state* owner, void* data, uint64_t size);

uint64_t hkbInternal_hks_dlmalloc_hks_destroy_mspace(malloc_state* msp)
{
    uint64_t total = 0;
    malloc_segment* entry = &msp->seg;
    while (entry != 0)
    {
        uint32_t flags = entry->sflags;
        void* data = entry->base;
        uint64_t size = entry->size;
        entry = entry->next;
        if ((flags & 1) != 0 && (flags & 8) == 0)
        {
            if (hkbInternal_hks_dlmalloc_hks_unmap(msp, data, size) == 0)
                total += size;
        }
    }
    return total;
}
}   // namespace ns_hkbInternal_hks_dlmalloc_hks_destroy_mspace

// @f4 0x141a17f90  Havok/script/vm/platform/memory/hks_dlmalloc.cpp:3388
namespace ns_hkbInternal_hks_dlmalloc_hks_create_mspace_with_base {
// malloc_params of the dlmalloc allocator; magic is checked by every entry point
struct MParams {
    volatile unsigned __int64 magic;
    unsigned __int64 page_size;
};

extern "C" MParams mparams;

extern "C" void hkbInternal_hks_dlmalloc_init_mparams();

// malloc_state; the segment flags live at this offset
struct malloc_state {
    char pad0[0x388];
    int seg_sflags; // src: reasoned
};

extern "C" malloc_state* hkbInternal_hks_dlmalloc_init_user_mstate(char* base, unsigned __int64 capacity);

namespace hkbInternal {
namespace hks {
namespace dlmalloc {

// src: PC_PDB_2019 0x141a17f90
void* hks_create_mspace_with_base(void* base, unsigned __int64 capacity, int locked)
{
    (void)locked;
    if (mparams.magic == 0)
        hkbInternal_hks_dlmalloc_init_mparams();
    if (capacity <= 0x420 || capacity >= (unsigned __int64)(-0x420LL - (__int64)mparams.page_size))
        return 0;
    malloc_state* mspace = hkbInternal_hks_dlmalloc_init_user_mstate((char*)base, capacity);
    mspace->seg_sflags = 8;
    return mspace;
}

}
}
}
}   // namespace ns_hkbInternal_hks_dlmalloc_hks_create_mspace_with_base
