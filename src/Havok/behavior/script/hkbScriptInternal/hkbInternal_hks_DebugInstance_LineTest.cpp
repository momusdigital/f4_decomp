#include "f4_common.h"

// src: PC_PDB_2019 0x141a11630 (function name)
// src: PDB 1.10.155 (class, member and enumeration names; layouts of the stand-in types)

namespace hkbInternal
{
struct lua_State;
struct HksObject;

struct hksInstruction
{
    unsigned int code;
};

namespace hks
{
class InternString;
class HashTable;
struct Method;
class Debugger;
class Breakpoint;
class DebugInstance;
struct HksGlobal;

class GenericChunkHeader
{
public:
    unsigned char unknown000[8];
};

class ChunkHeader : public GenericChunkHeader
{
public:
    ChunkHeader* m_next;
};

class CallStack
{
public:
    struct ActivationRecord
    {
        HksObject* m_base;
        const hksInstruction* m_returnAddress;
        short m_tailCallDepth;
        short m_numVarargs;
        int m_numExpectedReturns;
    };

    ActivationRecord* m_records;
    ActivationRecord* m_lastrecord;
    ActivationRecord* m_current;
    const hksInstruction* m_current_lua_pc;
    const hksInstruction* m_hook_return_addr;
    int m_hook_level;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;
};

class InternString
{
public:
    unsigned char unknown000[0x14];
    char m_data[30];
};

struct Method
{
    template <typename T>
    struct Array
    {
        unsigned int size;
        unsigned char unknown004[4];
        T* data;
    };

    struct LocalInfo;

    struct DebugInfo
    {
        unsigned int line_defined;
        unsigned int last_line_defined;
        Array<unsigned int> lineInfo;
        Array<InternString*> upvalInfo;
        InternString* source;
        InternString* name;
        Array<LocalInfo> localInfo;
    };

    ChunkHeader base;
    unsigned char unknown010[0x48 - 0x10];
    DebugInfo* m_debug;
};

#include <pshpack1.h>
struct HksClosure : ChunkHeader
{
    Method* m_method;
    HashTable* m_env;
    unsigned char m_mayHaveUpvalues;

    struct MethodCache
    {
        const HksObject* consts;
        const hksInstruction* inst;
        unsigned short m_numRegisters;
        unsigned char m_flags;
        unsigned char num_params;
    };

    MethodCache m_cache;
    void* m_upvalues[1];
};
#include <poppack.h>

class Breakpoint
{
public:
    enum bpStates
    {
        NEW = 0,
        DISABLED = 1,
        ENABLED = 2
    };

    unsigned char unknown000[0x428];
    bpStates m_bpState;
    unsigned char unknown42c[4];
};

class Debugger
{
public:
    enum RunMode
    {
        RUN_CONTINUE = 0,
        RUN_STEP_IN = 1,
        RUN_STEP_OUT = 2,
        RUN_STEP_OVER = 3
    };

    virtual ~Debugger();

    // src: PDB 1.10.155 (hkbInternal::hks::Debugger::FindBreakpoint; no map name)
    Breakpoint* FindBreakpoint(const char* _fileName, int _lineNumber);

private:
    int OnBreakpoint(DebugInstance* instance, Breakpoint* bp);
    void OnStepping(DebugInstance* instance);

public:

    const hksInstruction* m_entryPC;
    RunMode m_runMode;
    int m_targetCallstackLevel;
    lua_State* m_targetState;
    int m_stackLevelLineNumTracking[64];
    unsigned char unknown120[0x568 - 0x120];

    friend class DebugInstance;
struct HksGlobal;
};

class DebugInstance
{
public:
    HksObject* LineTest(lua_State* s, const HksClosure* c, const hksInstruction* PC, HksObject* const fp);
    void SaveStateForDebugging(lua_State* s, const hksInstruction* PC);
    void RestoreStateAfterDebugging(lua_State* s);
    bool SteppingTest(lua_State* s, int line);

    int m_savedObjects;
    int m_keepAliveObjects;
    lua_State* m_activeState;
    lua_State* m_mainState;
    Debugger* m_owner;
    int m_DebuggerLevel;
    unsigned char unknown024[0x508 - 0x24];
};
}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
    unsigned char unknown068[0xe8 - 0x68];
};

namespace hks
{
struct HksGlobal
{
    unsigned char unknown000[0x5a8];
};
}

// src: PC_PDB_2019 0x141a11630
hkbInternal::HksObject* hkbInternal::hks::DebugInstance::LineTest(lua_State* s, const HksClosure* c, const hksInstruction* PC, HksObject* const fp)
{
    if (m_DebuggerLevel != 0)
        return fp;
    if (c->m_method->m_debug == 0 || c->m_method->m_debug->lineInfo.size == 0)
        return fp;
    int lineNumber = c->m_method->m_debug->lineInfo.data[PC - c->m_cache.inst];
    int level = static_cast<int>(s->m_callStack.m_current - s->m_callStack.m_records);
    int trackedLine = m_owner->m_stackLevelLineNumTracking[level % 64];
    if (lineNumber == trackedLine || lineNumber == -1)
        return fp;
    m_activeState = s;
    const char* fileName = c->m_method->m_debug->source != 0 ? c->m_method->m_debug->source->m_data : 0;
    bool handled = false;
    if (trackedLine != -lineNumber)
    {
        Breakpoint* breakpoint = m_owner->FindBreakpoint(fileName, lineNumber);
        if (breakpoint != 0 && breakpoint->m_bpState == Breakpoint::ENABLED)
        {
            SaveStateForDebugging(s, PC);
            int result = m_owner->OnBreakpoint(this, breakpoint);
            RestoreStateAfterDebugging(s);
            if (result != 0)
                handled = true;
        }
    }
    if (!handled && m_owner->m_runMode != Debugger::RUN_CONTINUE && SteppingTest(s, lineNumber))
    {
        SaveStateForDebugging(s, PC);
        m_owner->OnStepping(this);
        RestoreStateAfterDebugging(s);
    }
    m_activeState = 0;
    m_owner->m_stackLevelLineNumTracking[level % 64] = lineNumber;
    return s->m_apistack.base;
}
}
