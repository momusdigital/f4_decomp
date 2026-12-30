// Functions of Havok/behavior/script/hkbScriptInternal in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <cstddef>
#include <cstdint>
#include <stddef.h>
#include <ctype.h>
#include <locale.h>
#include <stdlib.h>
#include <new>
#include "shared/CompilerToken.h"
#include "shared/CodeGenerator.h"
#include "enums/hkbInternal.h"
#include "enums/hkbInternal_hks.h"

// @f4 0x141a12310  Havok/script/vm/debugger/Debugger.cpp:60
namespace ns_hkbInternal_hks_Debugger_Init {
struct Debugger;

struct Debugger
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    int m10; // +0x10
    unsigned int m14; // +0x14
    void* m18; // +0x18
    unsigned char m20; // +0x20
    uint8_t pad21[0xff];
    void* m120; // +0x120
    void* m128; // +0x128
    void* m130; // +0x130
    unsigned char m138; // +0x138
    uint8_t pad139[0x40f];
    void* m548; // +0x548
    void* m550; // +0x550
    void* m558; // +0x558
    int m560; // +0x560
    void Init(void* apArg2, void* apArg3);
};

void hkbInternal_hks_BreakpointList_Init(void*, void*, void*);
void memset_2(void*, int, int);

void Debugger::Init(void* allocator, void* allocatorUserData)
{
    m120 = allocator;
    m128 = allocatorUserData;
    m14 = 0xffffffff;
    m548 = 0;
    m18 = 0;
    m558 = 0;
    m130 = 0;
    m10 = 0;
    m560 = 0;
    m8 = 0;
    m550 = 0;
    hkbInternal_hks_BreakpointList_Init(&m138, this, allocatorUserData);
    memset_2(&m20, 0, 0x100);
}
}   // namespace ns_hkbInternal_hks_Debugger_Init

// @f4 0x141a12400  Havok/script/vm/debugger/Debugger.cpp:326
namespace ns_hkbInternal_hks_Debugger_UnRegister {
struct DebugInstance
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    DebugInstance* next;
};

struct Debugger
{
    virtual void unk00();
    virtual void unk08();

    uint64_t unk08_data[0x548 / 8 - 1];
    DebugInstance* head;
};

struct lua_State
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

struct Target
{
    uint64_t unk00;
    uint64_t unk08;
    lua_State* unk10;
};

void hkbInternal_hks_DebugInstance_dtor(DebugInstance* node);
void hkbInternal_hks_Debugger_Allocate(void*,void*,void*,int);

void hkbInternal_hks_Debugger_UnRegister(Debugger* owner, Target* instance)
{
    owner->unk08();

    DebugInstance** link = &owner->head;
    DebugInstance* node = *link;
    while (node != 0) {
        if (node == (DebugInstance*)instance) {
            *link = node->next;
            void* inner = instance->unk10;
            void* slot = *(void**)((uint8_t*)inner + 0x10);
            *(uint64_t*)((uint8_t*)slot + 0x498) = 0;
            hkbInternal_hks_DebugInstance_dtor(node);
            hkbInternal_hks_Debugger_Allocate(owner, node, (void*)0x508, 0);
            return;
        }
        link = &node->next;
        node = node->next;
    }
}
}   // namespace ns_hkbInternal_hks_Debugger_UnRegister

// @f4 0x141a124a0  Havok/script/vm/debugger/Debugger.cpp:394
namespace ns_hkbInternal_hks_Debugger_AddBreakpoint {
struct Debugger;
struct Breakpoint;

struct Debugger
{
    uint8_t pad0[0x138];
    unsigned char m138; // +0x138
    void AddBreakpoint(Breakpoint* apArg2);
};

struct Breakpoint
{
    uint8_t pad0[0x428];
    int m428; // +0x428
};

void hkbInternal_hks_BreakpointList_Add(void*, void*);

void Debugger::AddBreakpoint(Breakpoint* bp)
{
    hkbInternal_hks_BreakpointList_Add(&m138, bp);
    bp->m428 = 2;
}
}   // namespace ns_hkbInternal_hks_Debugger_AddBreakpoint

// @f4 0x141a12540  Havok/script/vm/debugger/Debugger.cpp:389
namespace ns_hkbInternal_hks_Debugger_FindBreakpoint {
struct Debugger;

struct Debugger
{
    uint8_t pad0[0x138];
    unsigned char m138; // +0x138
    void FindBreakpoint();
};

void hkbInternal_hks_BreakpointList_Find(void*);

void Debugger::FindBreakpoint()
{
    hkbInternal_hks_BreakpointList_Find(&m138);
}
}   // namespace ns_hkbInternal_hks_Debugger_FindBreakpoint

// @f4 0x141a12560  Havok/script/vm/debugger/Debugger.cpp:93
namespace ns_hkbInternal_hks_Debugger_RemoveAllBreakpoints {
struct Debugger;

struct Debugger
{
    uint8_t pad0[0x138];
    unsigned char m138; // +0x138
    void RemoveAllBreakpoints();
};

void hkbInternal_hks_BreakpointList_DeleteAll(void*);

void Debugger::RemoveAllBreakpoints()
{
    hkbInternal_hks_BreakpointList_DeleteAll(&m138);
}
}   // namespace ns_hkbInternal_hks_Debugger_RemoveAllBreakpoints

// @f4 0x141a12580  Havok/script/vm/debugger/Debugger.cpp:364
int hkbInternal_hks_Debugger_CountRegisteredStates(int64_t self)
{
  int64_t value1;
  int value2;

  value2 = 0;
  for (value1 = *(int64_t *)(self + 0x548); value1 != 0; value1 = *(int64_t *)(value1 + 0x40)) {
    value2 = value2 + 1;
  }
  return value2;
}

// @f4 0x141a125b0  Havok/script/vm/debugger/Debugger.cpp:400
namespace ns_hkbInternal_hks_Debugger_pushBuildInfo {
namespace hkbInternal {

struct lua_State;

union HksValue {
    int boolean;
    float number;
    void* ptr;
};

struct HksObject {
    unsigned int t;
    unsigned int unk04;
    HksValue v;
};

struct lua_State {
    uint8_t unk00[0x48];
    HksObject* top;
};

void hksi_lua_createtable(lua_State* s, int narr, int nrec);
void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);
void hksi_lua_setfield(lua_State* s, int index, const char* k);

static __forceinline void hksi_lua_pushnumber_inline(lua_State* s, float n) {
    HksObject* top = s->top;
    top->v.number = n;
    top->t = 3;
    s->top = top + 1;
}

static __forceinline void hksi_lua_pushboolean_inline(lua_State* s, int b) {
    HksObject* top = s->top;
    top->v.boolean = b;
    top->t = 1;
    s->top = top + 1;
}

namespace hks {

struct Debugger {
    static void pushBuildInfo(lua_State* s);
};

// src: PC_PDB_2019 0x141a125b0
void Debugger::pushBuildInfo(lua_State* s) {
    hksi_lua_createtable(s, 0, 0);

    hksi_lua_pushlstring(s, "win64", 5);
    hksi_lua_setfield(s, -2, "Platform");

    hksi_lua_pushnumber_inline(s, 1.0f);
    hksi_lua_setfield(s, -2, "Endianness");

    hksi_lua_pushboolean_inline(s, 0);
    hksi_lua_setfield(s, -2, "Hks Number Integral");

    hksi_lua_pushnumber_inline(s, 8.0f);
    hksi_lua_setfield(s, -2, "void*");

    hksi_lua_pushnumber_inline(s, 4.0f);
    hksi_lua_setfield(s, -2, "HksNumber");

    hksi_lua_pushnumber_inline(s, 4.0f);
    hksi_lua_setfield(s, -2, "HksInteger");

    hksi_lua_pushnumber_inline(s, 16.0f);
    hksi_lua_setfield(s, -2, "HksObject");

    hksi_lua_pushnumber_inline(s, 4.0f);
    hksi_lua_setfield(s, -2, "hksInstruction");

    hksi_lua_pushnumber_inline(s, 8.0f);
    hksi_lua_setfield(s, -2, "HksValue");

    hksi_lua_pushlstring(s, "release", 7);
    hksi_lua_setfield(s, -2, "Build Config");

    hksi_lua_pushlstring(s, "$release", 8);
    hksi_lua_setfield(s, -2, "HKS_VERSION");

    hksi_lua_pushlstring(s, "$build", 6);
    hksi_lua_setfield(s, -2, "HKS_BUILDNO");

    hksi_lua_pushboolean_inline(s, 0);
    hksi_lua_setfield(s, -2, "HKS_SELF");

    hksi_lua_pushboolean_inline(s, 0);
    hksi_lua_setfield(s, -2, "HKS_UI64API");

    hksi_lua_pushboolean_inline(s, 0);
    hksi_lua_setfield(s, -2, "HKS_WITHDOUBLES");

    hksi_lua_pushboolean_inline(s, 1);
    hksi_lua_setfield(s, -2, "HKS_LUAPLUS");

    hksi_lua_pushboolean_inline(s, 1);
    hksi_lua_setfield(s, -2, "LUA_COMPAT_VARARG");

    hksi_lua_pushboolean_inline(s, 0);
    hksi_lua_setfield(s, -2, "HKS_INSTRUCTION_PROFILE");

    hksi_lua_pushboolean_inline(s, 0);
    hksi_lua_setfield(s, -2, "HKS_INSTRUCTION_DISPATCH_PROFILE");

    hksi_lua_pushboolean_inline(s, 1);
    hksi_lua_setfield(s, -2, "HKS_GETGLOBAL_MEMOIZATION");

    hksi_lua_pushboolean_inline(s, 0);
    hksi_lua_setfield(s, -2, "HKS_WITHASSERTS");

    hksi_lua_pushboolean_inline(s, 0);
    hksi_lua_setfield(s, -2, "HKS_ASSERT_OPCODES");

    hksi_lua_pushboolean_inline(s, 0);
    hksi_lua_setfield(s, -2, "HKS_WITHAPIASSERTS");

    hksi_lua_pushboolean_inline(s, 1);
    hksi_lua_setfield(s, -2, "HKS_STRUCTURE_EXTENSION_ON");

    hksi_lua_pushboolean_inline(s, 0);
    hksi_lua_setfield(s, -2, "HKS_DEBUG_HOOKS");

    hksi_lua_pushboolean_inline(s, 0);
    hksi_lua_setfield(s, -2, "HKS_DEBUGGER");

    hksi_lua_pushboolean_inline(s, 0);
    hksi_lua_setfield(s, -2, "HKS_SCRUB_MEMORY");

    hksi_lua_pushboolean_inline(s, 0);
    hksi_lua_setfield(s, -2, "HKS_SCRIPT_PROFILER");

    hksi_lua_pushboolean_inline(s, 0);
    hksi_lua_setfield(s, -2, "HKS_RUNTIME_PROFILER");

    hksi_lua_pushboolean_inline(s, 0);
    hksi_lua_setfield(s, -2, "HKS_PROFILER");

    hksi_lua_pushboolean_inline(s, 0);
    hksi_lua_setfield(s, -2, "HKS_HEAP_ASSERTIONS");
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_Debugger_pushBuildInfo

// @f4 0x141a12ac0  Havok/script/vm/debugger/Debugger.cpp:77
namespace ns_hkbInternal_hks_Debugger_Allocate {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal { namespace hks {

struct Debugger
{
    uint8_t unknown000[0x120];
    void* (*unknown120)(void*, void*, uint64_t, uint64_t);
    void* unknown128;
    uint64_t unknown130;
};

}}

void* hkbInternal_hks_Debugger_Allocate(hkbInternal::hks::Debugger* object, void* ptr, uint64_t oSize, uint64_t nSize)
{
    object->unknown130 += nSize - oSize;
    return object->unknown120(object->unknown128, ptr, oSize, nSize);
}
}   // namespace ns_hkbInternal_hks_Debugger_Allocate

// @f4 0x141a12af0  Havok/script/vm/debugger/Debugger.cpp:86
void hkbInternal_hks_Debugger_RemoveAllBreakpoints();

void hkbInternal_hks_Debugger_Release(void)
{
    hkbInternal_hks_Debugger_RemoveAllBreakpoints();
    return;
}

// @f4 0x141a12b00  Havok/script/vm/debugger/Debugger.cpp:117
class IForwarder
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Forward(void* a0, void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, int a7);
};

void hkbInternal_hks_Debugger_OnLoadNamedString(void* pThis, void* instance, void* buff, void* sz, void* chunkName, void* nameBuff, void* nameBuffSz, void* a6, int a7)
{
    ((IForwarder*)pThis)->Forward(instance, buff, sz, chunkName, nameBuff, nameBuffSz, a6, a7);
}

// @f4 0x141a12b10  Havok/script/vm/debugger/Debugger.cpp:126
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
};


void hkbInternal_hks_Debugger_OnFileLoad(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((vc0*)((__int64)(self)))->s4();
    return;
}

// @f4 0x141a12b20  Havok/script/vm/debugger/Debugger.cpp:136
namespace ns_hkbInternal_hks_Debugger_OnPrint {
struct Debugger;

struct Debugger
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual unsigned char vf6();
    int OnPrint();
};


int Debugger::OnPrint()
{
    return vf6();
}
}   // namespace ns_hkbInternal_hks_Debugger_OnPrint

// @f4 0x141a12b40  Havok/script/vm/debugger/Debugger.cpp:267
namespace ns_hkbInternal_hks_Debugger_OnPoll {
struct Debugger;

struct Debugger
{
    virtual void vf0();
    virtual void vf1();
    virtual unsigned char vf2();
    int OnPoll();
};


int Debugger::OnPoll()
{
    return vf2();
}
}   // namespace ns_hkbInternal_hks_Debugger_OnPoll

// @f4 0x141a12c30  Havok/script/vm/debugger/Debugger.cpp:248
namespace ns_hkbInternal_hks_Debugger_OnPaused {
// Havok Script (hks) debugger: the private hook the interpreter calls when a state paused. The hks types are not in
// the shared headers yet; the stand-ins below carry the offsets the code needs.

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
    virtual void unk48();
    virtual void unk50();
    virtual CallBackActions OnException(DebugInstance* instance, const char* source, int line, int errorCode, const char* errorMessage);  // 0x58

    const hksInstruction* m_entryPC;   // 0x08

private:
    void HandleCallBackAction(DebugInstance* instance, CallBackActions action);
    void OnPaused(DebugInstance* instance);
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

// src: PC_PDB_2019 0x141a12c30
void Debugger::OnPaused(DebugInstance* instance)
{
    lua_State* s = instance->m_activeState;
    // Q14: the scope is handed the member expression, not the local.
    Debugger_manageEntryPC scope(this, instance->m_activeState);
    lua_Debug record;
    hksi_lua_getstack(s, 0, &record);
    hksi_lua_getinfo(s, "nSlu", &record);
    HandleCallBackAction(instance, OnPausedCallback(instance, record.short_src, record.currentline));
    scope.Restore();
}
}
}
}   // namespace ns_hkbInternal_hks_Debugger_OnPaused

// @f4 0x141a12d20  Havok/script/vm/debugger/Debugger.cpp:98
namespace ns_hkbInternal_hks_Debugger_OnStepping {
// Havok Script (hks) debugger: private hook invoked by the interpreter while stepping.
// The hks types are not in the shared headers yet; the stand-ins below carry the offsets the code needs.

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
    virtual void OnBreakpointHit();
    virtual void OnBreakpointAdded();
    virtual void OnBreakpointRemoved();
    virtual void OnDebugInstanceCreated();
    virtual void OnDebugInstanceDestroyed();
    virtual void OnStateChanged();
    virtual CallBackActions OnPausedCallback(DebugInstance* instance, const char* source, int line);    // 0x38
    virtual CallBackActions OnSteppingCallback(DebugInstance* instance, const char* source, int line);  // 0x40
    virtual void OnScriptLoaded();
    virtual void OnScriptUnloaded();
    virtual CallBackActions OnException(DebugInstance* instance, const char* source, int line, int errorCode, const char* errorMessage);  // 0x58

    const hksInstruction* m_entryPC;   // 0x08

private:
    void HandleCallBackAction(DebugInstance* instance, CallBackActions action);
    void OnStepping(DebugInstance* instance);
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

// src: PC_PDB_2019 0x141a12d20
void Debugger::OnStepping(DebugInstance* instance)
{
    lua_State* s = instance->m_activeState;
    // Q14: the scope is handed the member expression, not the local.
    Debugger_manageEntryPC scope(this, instance->m_activeState);
    lua_Debug record;
    hksi_lua_getstack(s, 0, &record);
    hksi_lua_getinfo(s, "nSlu", &record);
    HandleCallBackAction(instance, OnSteppingCallback(instance, record.short_src, record.currentline));
    scope.Restore();
}
}
}
}   // namespace ns_hkbInternal_hks_Debugger_OnStepping

// @f4 0x141a12e10  Havok/script/vm/debugger/Debugger.cpp:278
namespace ns_hkbInternal_hks_Debugger_OnBreakpoint {
namespace hkbInternal {
struct lua_State;
int hksi_lua_toboolean(lua_State* state, int index);

struct hksInstruction {
	unsigned int code;
};

struct HksObject {
	unsigned int t;
	unsigned int reserved;
	unsigned __int64 value;
};

namespace hks {
struct ActivationRecord {
	HksObject* m_base;
	const hksInstruction* m_returnAddress;
	short m_tailCallDepth;
	short m_numVarargs;
	int m_numExpectedReturns;
};

struct CallStack {
	ActivationRecord* m_records;
	ActivationRecord* m_lastrecord;
	ActivationRecord* m_current;
	const hksInstruction* m_current_lua_pc;
	const hksInstruction* m_hook_return_addr;
	int m_hook_level;
	const hksInstruction* getPC(lua_State* state, int index) const;
};

struct ApiStack {
	HksObject* top;
	HksObject* base;
	HksObject* alloc_top;
	HksObject* bottom;
};
}

struct lua_State {
	unsigned char reserved[0x18];
	hks::CallStack m_callStack;
	hks::ApiStack m_apistack;
};

// src: PC_PDB_2019 0x141a526e0
inline void hksi_lua_pop(lua_State* state, int count)
{
	state->m_apistack.top -= count;
}

namespace hks {
class DebugInstance;
class Breakpoint;
class cclosure;

class Debugger {
	public:
	enum CallBackActions { ACTION_CONTINUE = 0 };

	const hksInstruction* m_entryPC;
	virtual void OnRegisterCallBack(DebugInstance* instance) = 0;
	virtual void OnUnRegisterCallBack(DebugInstance* instance) = 0;
	virtual bool OnPollCallback(DebugInstance* instance) = 0;
	virtual void OnTick(DebugInstance* instance) = 0;
	virtual void OnFileLoadCallback(DebugInstance* instance, const char* fileName) = 0;
	virtual void OnLoadNamedStringCallback(DebugInstance* instance, const char* name, unsigned __int64 length,
		const char* source, char* destination, unsigned __int64 destinationLength) = 0;
	virtual bool OnPrintCallBack(DebugInstance* instance, int value) = 0;
	virtual CallBackActions OnPausedCallBack(DebugInstance* instance, const char* fileName, int line) = 0;
	virtual CallBackActions OnSteppingCallBack(DebugInstance* instance, const char* fileName, int line) = 0;
	virtual bool OnCFunctionCallBack(DebugInstance* instance, const cclosure* function) = 0;
	virtual CallBackActions OnBreakpointCallBack(DebugInstance* instance, const Breakpoint* breakpoint) = 0;

	private:
	int OnBreakpoint(DebugInstance* instance, Breakpoint* bp);
	void HandleCallBackAction(DebugInstance* instance, CallBackActions action);
};

class DebugInstance {
	public:
	int m_savedObjects;
	int m_keepAliveObjects;
	lua_State* m_activeState;
	int Evaluate(const char* expression, int& numRets, int, int);
};

class Breakpoint {
	public:
	char m_file[512];
	char m_expression[512];
	Breakpoint* m_next;
	Breakpoint* m_nextInChain;
	lua_State* m_coroutine;
	int m_targetHitCount;
	int m_hitCount;
	int m_line;
	int m_refCount;
	int m_bpState;
	int m_hitCountExpression;
	int hitCountMatch();

	bool recordHit()
	{
		++m_hitCount;
		return hitCountMatch() != 0;
	}

	const char* expression() const
	{
		const char* condition = m_expression;
		if (!m_expression[0])
			condition = nullptr;
		return condition;
	}
};

// src: PC_PDB_2019 0x141a487c0
class Debugger_manageEntryPC {
	Debugger* debugger;

public:
	Debugger_manageEntryPC(Debugger* owner, lua_State* activeState)
	{
		if (!owner->m_entryPC) {
			debugger = owner;
			const hksInstruction* pc = nullptr;
			CallStack* callStack = &activeState->m_callStack;
			const int level = static_cast<int>(callStack->m_current - callStack->m_records);
			if (level >= 0)
				pc = callStack->getPC(activeState, level);
			owner->m_entryPC = pc == nullptr ? reinterpret_cast<const hksInstruction*>(-1LL) : pc;
		} else {
			debugger = nullptr;
		}
	}

	// Q14: Explicit cleanup keeps the default /EHsc build free of an unwind frame.
	void restore()
	{
		if (debugger)
			debugger->m_entryPC = nullptr;
	}
};

// src: PC_PDB_2019 0x141a12e10
int Debugger::OnBreakpoint(DebugInstance* instance, Breakpoint* bp)
{
	Debugger_manageEntryPC entryPC(this, instance->m_activeState);
	lua_State* coroutine = bp->m_coroutine;
	int result = 0;
	if (coroutine == nullptr || coroutine == instance->m_activeState) {
		bool shouldHit = !bp->expression();
		if (!shouldHit) {
			int status;
			int numRets;
			// Q14: Limit the output reference's lifetime to Evaluate.
			{
				int count;
				status = instance->Evaluate(bp->expression(), count, 0, 0);
				numRets = count;
			}
			if (status == 0 && numRets >= 1)
				shouldHit = hksi_lua_toboolean(instance->m_activeState, -numRets) != 0;
			hksi_lua_pop(instance->m_activeState, numRets);
		}
		if (shouldHit && bp->recordHit()) {
			CallBackActions action = OnBreakpointCallBack(instance, bp);
			HandleCallBackAction(instance, action);
			result = 1;
		}
	}
	entryPC.restore();
	return result;
}
}
}
}   // namespace ns_hkbInternal_hks_Debugger_OnBreakpoint

// @f4 0x141a12f90  Havok/script/vm/debugger/Debugger.cpp:211
namespace ns_hkbInternal_hks_Debugger_OnLuaException {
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
    int getLevel() const { return (int)(m_current - m_records); }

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
    enum RunMode { RUN_MODE_RUN };
    enum CallBackActions { CALLBACK_CONTINUE };

    virtual ~Debugger();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual CallBackActions OnException(DebugInstance* instance, const char* source, int line, int errorCode, const char* errorMessage);  // 0x58

private:
    // Records the entry pc for the duration of a callback if none is recorded yet.
    class EntryPCScope
    {
    public:
        EntryPCScope(Debugger* debugger, lua_State* s)
        {
            if (!debugger->m_entryPC)
            {
                m_debugger = debugger;
                const hksInstruction* pc = 0;
                int level = s->m_callStack.getLevel();
                if (level >= 0)
                    pc = s->m_callStack.getPC(s, level);
                debugger->m_entryPC = pc == 0 ? (const hksInstruction*)-1 : pc;
            }
            else
            {
                m_debugger = 0;
            }
        }
        void Restore()
        {
            if (m_debugger)
                m_debugger->m_entryPC = 0;
        }
        Debugger* m_debugger;
    };

    void HandleCallBackAction(DebugInstance* instance, CallBackActions action);
    void OnLuaException(DebugInstance* instance, int errorCode, const char* errorMessage);

    const hksInstruction* m_entryPC;   // 0x08
};

// src: PC_PDB_2019 0x141a12f90
void Debugger::OnLuaException(DebugInstance* instance, int errorCode, const char* errorMessage)
{
    lua_State* s = instance->m_activeState;
    EntryPCScope scope(this, s);
    lua_Debug record;
    hksi_lua_getstack(s, 0, &record);
    hksi_lua_getinfo(s, "nSlu", &record);
    HandleCallBackAction(instance, OnException(instance, record.short_src, record.currentline, errorCode, errorMessage));
    scope.Restore();
}
}
}
}   // namespace ns_hkbInternal_hks_Debugger_OnLuaException

// @f4 0x141a15010  Havok/script/vm/luaplus/luastate_dumpobject.cpp:689
namespace ns_hkbInternal_LuaPlus_LuaState_DumpGlobals_char {
struct Object;

struct LuaStateOutFile {
    uint8_t data[0x20];
};

void hkbInternal_LuaPlus_LuaStateOutFile_ctor_hkbScriptInternal(LuaStateOutFile* ctx);
bool hkbInternal_LuaPlus_LuaStateOutFile_Open(Object*, void*, void*);
bool hkbInternal_LuaPlus_LuaState_DumpGlobals_LuaStateOutFile(void* owner, LuaStateOutFile* ctx, uint32_t a, uint32_t b);
void hkbInternal_LuaPlus_LuaStateOutFile_dtor(LuaStateOutFile* ctx);

bool hkbInternal_LuaPlus_LuaState_DumpGlobals_char(void* owner, void* filename, uint32_t flags, uint32_t maxIndentLevel)
{
    LuaStateOutFile file;
    hkbInternal_LuaPlus_LuaStateOutFile_ctor_hkbScriptInternal(&file);

    bool result;
    if (!hkbInternal_LuaPlus_LuaStateOutFile_Open(reinterpret_cast<Object*>(&file), owner, filename))
        result = false;
    else
        result = hkbInternal_LuaPlus_LuaState_DumpGlobals_LuaStateOutFile(owner, &file, flags, maxIndentLevel);

    hkbInternal_LuaPlus_LuaStateOutFile_dtor(&file);
    return result;
}
}   // namespace ns_hkbInternal_LuaPlus_LuaState_DumpGlobals_char

// @f4 0x141a15090  Havok/script/vm/luaplus/luastate_dumpobject.cpp:705
int hkbInternal_LuaPlus_LuaState_Equal(__int64, __int64, __int64);
void hkbInternal_LuaPlus_LuaState_DumpObject(__int64, __int64, __int64, __int64, int, int, int);
void hkbInternal_LuaPlus_LuaObject_ctor_LuaState(__int64, __int64);
void hkbInternal_LuaPlus_LuaObject_ctor_LuaStackObject(__int64, __int64);
void hkbInternal_LuaPlus_LuaObject_ctor_hkbScriptInternal(__int64, __int64);
unsigned char hkbInternal_LuaPlus_LuaObject_dtor(__int64);
void hkbInternal_LuaPlus_LuaObject_AssignNil(__int64, __int64);
void hkbInternal_LuaPlus_LuaTableIterator_Next(__int64);

unsigned char hkbInternal_LuaPlus_LuaState_DumpGlobals_LuaStateOutFile(__int64 value, __int64 value2, int value3, int value4)
{
    struct Locals {
        __int64 first;
        int second;
        int third;
        __int64 fourth;
        __int64 fifth;
        __int64 sixth;
        __int64 seventh;
        __int64 eighth;
        __int64 ninth;
        __int64 tenth;
        __int64 eleventh;
        __int64 twelfth;
        __int64 item13;
        __int64 item14;
        __int64 item15;
        __int64 item16;
        __int64 item17;
        __int64 item18;
        __int64 item19;
        __int64 item20;
        __int64 item21;
        __int64 item22;
        __int64 item23;
        __int64 item24;
        unsigned char item25;
        char item26;
        char item27;
        char item28;
        int item29;
    } locals;
    locals.first = value;
    __int64 value5 = (__int64)&locals;
    __int64 fourth2 = (__int64)&locals.fourth;
    locals.second = -10002;
    hkbInternal_LuaPlus_LuaObject_ctor_LuaStackObject(fourth2, value5);
    hkbInternal_LuaPlus_LuaObject_ctor_hkbScriptInternal((__int64)&locals.tenth, (__int64)&locals.fourth);
    hkbInternal_LuaPlus_LuaObject_ctor_LuaState((__int64)&locals.item15, (__int64)locals.fourth);
    hkbInternal_LuaPlus_LuaObject_ctor_LuaState((__int64)&locals.item20, (__int64)locals.fourth);
    __int64 tenth2 = locals.tenth;
    __int64 item152 = (__int64)&locals.item15;
    locals.item25 = 0;
    hkbInternal_LuaPlus_LuaObject_AssignNil(item152, tenth2);
    hkbInternal_LuaPlus_LuaTableIterator_Next((__int64)&locals.tenth);
    if (locals.item25 != 0) {
        do {
            if ((unsigned int)hkbInternal_LuaPlus_LuaState_Equal((__int64)locals.item20, (__int64)&locals.item20, (__int64)&locals.fourth) == 0) {
                hkbInternal_LuaPlus_LuaState_DumpObject(value, value2, (__int64)&locals.item15, (__int64)&locals.item20, (unsigned int)value3, 0, (unsigned int)value4);
            }
            hkbInternal_LuaPlus_LuaTableIterator_Next((__int64)&locals.tenth);
        } while (locals.item25 != (unsigned char)0);
    }
    hkbInternal_LuaPlus_LuaObject_dtor((__int64)&locals.item20);
    hkbInternal_LuaPlus_LuaObject_dtor((__int64)&locals.item15);
    hkbInternal_LuaPlus_LuaObject_dtor((__int64)&locals.tenth);
    hkbInternal_LuaPlus_LuaObject_dtor((__int64)&locals.fourth);
    return 1;
}

// @f4 0x141a15b20  Havok/script/vm/luaplus/LuaObject.cpp:83
extern void hkbInternal_LuaPlus_LuaObject_AddToLinkedList(void);

uint64_t * hkbInternal_LuaPlus_LuaObject_ctor_LuaState(uint64_t *self)
{
  *self = 0;
  self[3] = 0;
  hkbInternal_LuaPlus_LuaObject_AddToLinkedList();
  *(uint32_t *)(self + 1) = 0;
  *(uint32_t *)(self + 2) = 0;
  return self;
}

// @f4 0x141a15b60  Havok/script/vm/luaplus/LuaObject.cpp:102
namespace ns_hkbInternal_LuaPlus_LuaObject_ctor_LuaStackObject {
struct LuaObject;
struct LuaStackObject;

struct LuaObject
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    void* m18; // +0x18
};

struct LuaStackObject
{
    void* m_state; // +0x0
    int m_stackIndex; // +0x8
};

void hkbInternal_LuaPlus_LuaObject_AddToLinkedList(LuaObject*, void*);
void hkbInternal_hks_obj_getstack(void*, int, void*);

void* hkbInternal_LuaPlus_LuaObject_ctor_LuaStackObject(LuaObject* apArg1, LuaStackObject* src)
{
    apArg1->m0 = 0;
    apArg1->m18 = 0;
    hkbInternal_LuaPlus_LuaObject_AddToLinkedList(apArg1, src->m_state);
    hkbInternal_hks_obj_getstack(src->m_state, src->m_stackIndex, &apArg1->m8);
    return apArg1;
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_ctor_LuaStackObject

// @f4 0x141a15bb0  Havok/script/vm/luaplus/LuaObject.cpp:92
namespace ns_hkbInternal_LuaPlus_LuaObject_ctor_int {
struct LuaObject;

struct LuaObject
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    void* m18; // +0x18
};

void hkbInternal_LuaPlus_LuaObject_AddToLinkedList(LuaObject*, void*, int);
void hkbInternal_hks_obj_getstack(void*, int, void*);

LuaObject* hkbInternal_LuaPlus_LuaObject_ctor_int(LuaObject* apArg1, void* state, int stackindex)
{
    apArg1->m0 = 0;
    apArg1->m18 = 0;
    hkbInternal_LuaPlus_LuaObject_AddToLinkedList(apArg1, state, stackindex);
    hkbInternal_hks_obj_getstack(state, stackindex, &apArg1->m8);
    return apArg1;
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_ctor_int

// @f4 0x141a15c00  Havok/script/vm/luaplus/LuaObject.cpp:112
extern void hkbInternal_LuaPlus_LuaObject_AddToLinkedList(uint64_t, uint64_t);

int64_t * hkbInternal_LuaPlus_LuaObject_ctor_hkbScriptInternal(int64_t *self,int64_t *src)
{
  int64_t value1;

  *self = 0;
  self[3] = 0;
  value1 = *src;
  *self = value1;
  if (value1 != 0) {
    hkbInternal_LuaPlus_LuaObject_AddToLinkedList((uint64_t)(self), (uint64_t)(*src));
  }
  self[1] = src[1];
  self[2] = src[2];
  return self;
}

// @f4 0x141a15c50  Havok/script/vm/luaplus/LuaObject.cpp:122
void hkbInternal_LuaPlus_LuaObject_RemoveFromLinkedList();

void hkbInternal_LuaPlus_LuaObject_dtor(void)
{
    hkbInternal_LuaPlus_LuaObject_RemoveFromLinkedList();
    return;
}

// @f4 0x141a15c60  Havok/script/vm/luaplus/LuaObject.cpp:127
namespace ns_hkbInternal_LuaPlus_LuaObject_operator_assign {
namespace hkbInternal {
struct HksObject {
    uint64_t a;
    uint64_t b;
};
namespace LuaPlus {
class LuaState;
class LuaObject {
public:
    LuaObject& operator=(const LuaObject& src);
    void AddToLinkedList(LuaState* state);
    void RemoveFromLinkedList();

    LuaState* m_state;
    HksObject m_object;
    LuaObject* m_next;
    LuaObject* m_prev;
};

// src: PC_PDB_2019 0x141a15c60
LuaObject& LuaObject::operator=(const LuaObject& src)
{
    RemoveFromLinkedList();
    m_state = src.m_state;
    m_object = src.m_object;
    if (m_state)
        AddToLinkedList(m_state);
    return *this;
}
}}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_operator_assign

// @f4 0x141a15cb0  Havok/script/vm/luaplus/LuaObject.cpp:275
void hkbInternal_LuaPlus_LuaObject_GetByType_char_0(void*, void*);

void* hkbInternal_LuaPlus_LuaObject_GetByName(void* apArg1, void* apArg2)
{
    hkbInternal_LuaPlus_LuaObject_GetByType_char_0(apArg1, apArg2);
    return apArg2;
}

// @f4 0x141a15cd0  Havok/script/vm/luaplus/LuaObject.cpp:279
void hkbInternal_LuaPlus_LuaObject_GetByType_int_0(void*, void*);

void* hkbInternal_LuaPlus_LuaObject_GetByIndex(void* apArg1, void* apArg2)
{
    hkbInternal_LuaPlus_LuaObject_GetByType_int_0(apArg1, apArg2);
    return apArg2;
}

// @f4 0x141a15cf0  Havok/script/vm/luaplus/LuaObject.cpp:283
void hkbInternal_LuaPlus_LuaObject_GetByType_hkbInternal_LuaPlus_LuaObject_0(void*, void*);

void* hkbInternal_LuaPlus_LuaObject_GetByObject(void* apArg1, void* apArg2)
{
    hkbInternal_LuaPlus_LuaObject_GetByType_hkbInternal_LuaPlus_LuaObject_0(apArg1, apArg2);
    return apArg2;
}

// @f4 0x141a15d10  Havok/script/vm/luaplus/LuaObject.cpp:287
void hkbInternal_LuaPlus_LuaObject_GetByType_char_1(void*, void*);

void* hkbInternal_LuaPlus_LuaObject_RawGetByName(void* apArg1, void* apArg2)
{
    hkbInternal_LuaPlus_LuaObject_GetByType_char_1(apArg1, apArg2);
    return apArg2;
}

// @f4 0x141a15d30  Havok/script/vm/luaplus/LuaObject.cpp:291
void hkbInternal_LuaPlus_LuaObject_GetByType_int_1(void*, void*);

void* hkbInternal_LuaPlus_LuaObject_RawGetByIndex(void* apArg1, void* apArg2)
{
    hkbInternal_LuaPlus_LuaObject_GetByType_int_1(apArg1, apArg2);
    return apArg2;
}

// @f4 0x141a15d50  Havok/script/vm/luaplus/LuaObject.cpp:295
void hkbInternal_LuaPlus_LuaObject_GetByType_hkbInternal_LuaPlus_LuaObject_1(void*, void*);

void* hkbInternal_LuaPlus_LuaObject_RawGetByObject(void* apArg1, void* apArg2)
{
    hkbInternal_LuaPlus_LuaObject_GetByType_hkbInternal_LuaPlus_LuaObject_1(apArg1, apArg2);
    return apArg2;
}

// @f4 0x141a15d90  Havok/script/vm/luaplus/LuaObject.cpp:303
void hkbInternal_LuaPlus_LuaObject_GetByType_int_1(void*, void*);

void* hkbInternal_LuaPlus_LuaObject_operator_index_int(void* apArg1, void* apArg2)
{
    hkbInternal_LuaPlus_LuaObject_GetByType_int_1(apArg1, apArg2);
    return apArg2;
}

// @f4 0x141a15db0  Havok/script/vm/luaplus/LuaObject.cpp:307
void hkbInternal_LuaPlus_LuaObject_GetByType_hkbInternal_LuaPlus_LuaObject_1(void*, void*);

void* hkbInternal_LuaPlus_LuaObject_operator_index_hkbScriptInternal(void* apArg1, void* apArg2)
{
    hkbInternal_LuaPlus_LuaObject_GetByType_hkbInternal_LuaPlus_LuaObject_1(apArg1, apArg2);
    return apArg2;
}

// @f4 0x141a15dd0  Havok/script/vm/luaplus/LuaObject.cpp:495
namespace ns_hkbInternal_LuaPlus_LuaObject_Lookup {
namespace hkbInternal {
struct HksObject {
    unsigned t;
    union { void* pointer; float number; } v;
};
struct lua_State {
    char stateHeader[0x48];
    struct ApiStack { HksObject* top; HksObject* base; } m_apistack;
};
void hksi_lua_pushlstring(lua_State*, const char*, size_t);
int hks_obj_isnumber(lua_State*, const HksObject*);
float hks_obj_tonumber(lua_State*, const HksObject*);
void hks_obj_rawget(lua_State*, const HksObject*, const HksObject*, HksObject*);

static __forceinline bool IsTable(lua_State* state, int index) {
    HksObject* value = state->m_apistack.top + index;
    return value >= state->m_apistack.base && ((value->t & 15) == 5 || (value->t & 15) == 12);
}
static __forceinline void Remove(lua_State* state, int index) {
    HksObject* top = state->m_apistack.top;
    for (int i = index; i < 0; ++i)
        top[i] = top[i + 1];
    state->m_apistack.top = top - 1;
}

namespace LuaPlus {
class LuaState {
public:
    lua_State* GetCState() { return reinterpret_cast<lua_State*>(this); }
};
class LuaObject {
public:
    LuaState* m_state;
    HksObject m_object;
    LuaObject* m_next;
    LuaObject* m_prev;
    LuaObject(LuaState*, int);
    LuaObject Lookup(const char* path) const;
};

LuaObject LuaObject::Lookup(const char* path) const {
    lua_State* state = m_state->GetCState();
    lua_State::ApiStack& stack = state->m_apistack;
    HksObject* top = stack.top;
    *top = m_object;
    stack.top = top + 1;
    const char* end;
    do {
        end = strchr(path, '.');
        if (!end)
            end = path + strlen(path);
        hksi_lua_pushlstring(state, path, end - path);
        HksObject* key = stack.top - 1;
        if (key >= stack.base && hks_obj_isnumber(state, key)) {
            key = stack.top - 1;
            float number = key < stack.base ? 0.0f : hks_obj_tonumber(state, key);
            HksObject* slot = stack.top;
            slot->v.number = number;
            slot->t = 3;
            stack.top = slot + 1;
            HksObject* top = stack.top;
            HksObject* replacement = top - 1;
            top[-2] = *replacement;
            stack.top = replacement;
        }
        hks_obj_rawget(state, stack.top - 2, stack.top - 1, stack.top - 1);
        if (!IsTable(state, -1)) {
            Remove(state, -2);
            break;
        }
        Remove(state, -2);
        path = end + 1;
    } while (*end == '.');
    LuaObject result(m_state, -1);
    --stack.top;
    return result;
}
}
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_Lookup

// @f4 0x141a15f80  Havok/script/vm/luaplus/LuaObject.cpp:312
namespace ns_hkbInternal_LuaPlus_LuaObject_Insert_hkbScriptInternal {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct LuaObject;

struct LuaObject
{
    void Insert(void* obj);
    void* m0; // +0x0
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
void* hkbInternal_LuaPlus_LuaFunction_void_operator_call_hkbScriptInternal_2(void*, void*, void*);

// src: PC_PDB_2019 0x141a15f80
void LuaObject::Insert(void* obj)
{
    StackObj20 tmp;
    unsigned char tmp2[40];
    unsigned char table_table[40];
    unsigned char table_insert[40];
    unsigned char table_insert_func[40];
    unsigned char tmp6[48];
    void* value = this->m0;
    tmp.m8 = 0xffffd8ee;
    tmp.m0 = value;
    hkbInternal_LuaPlus_LuaObject_ctor_LuaStackObject(tmp2, &tmp);
    hkbInternal_LuaPlus_LuaObject_operator_index_char(tmp2, table_table, "table");
    hkbInternal_LuaPlus_LuaObject_dtor(tmp2);
    hkbInternal_LuaPlus_LuaObject_operator_index_char(table_table, table_insert, "insert");
    hkbInternal_LuaPlus_LuaObject_ctor_hkbScriptInternal(table_insert_func, table_insert);
    void* result6 = hkbInternal_LuaPlus_LuaObject_ctor_hkbScriptInternal(tmp2, obj);
    void* result7 = hkbInternal_LuaPlus_LuaObject_ctor_hkbScriptInternal(tmp6, this);
    hkbInternal_LuaPlus_LuaFunction_void_operator_call_hkbScriptInternal_2(table_insert_func, result7, result6);
    hkbInternal_LuaPlus_LuaObject_dtor(table_insert_func);
    hkbInternal_LuaPlus_LuaObject_dtor(table_insert);
    hkbInternal_LuaPlus_LuaObject_dtor(table_table);
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_Insert_hkbScriptInternal

// @f4 0x141a18000  Havok/script/vm/platform/memory/hks_dlmalloc.cpp:1644
namespace ns_hkbInternal_hks_dlmalloc_segment_holding {
struct RangeNode {
    uint64_t start;
    uint64_t length;
    RangeNode* next;
};

struct malloc_state {
    char pad00[0x370];
    RangeNode root;
};

void hkbInternal_hks_dlmalloc_segment_holding(malloc_state* m, uint64_t addr)
{
    RangeNode* node = &m->root;
    for (;;) {
        if (addr >= node->start && addr < node->start + node->length)
            return;
        node = node->next;
        if (node == 0)
            return;
    }
}
}   // namespace ns_hkbInternal_hks_dlmalloc_segment_holding

// @f4 0x141a18030  Havok/script/vm/platform/memory/hks_dlmalloc.cpp:1655
namespace ns_hkbInternal_hks_dlmalloc_has_segment_link {
struct malloc_state
{
    uint64_t unk00;
    uint64_t unk08;
    malloc_state* next;
};

struct malloc_segment
{
    uint64_t start;
    uint64_t length;
};

int hkbInternal_hks_dlmalloc_has_segment_link(malloc_state* m, malloc_segment* ss)
{
    uint64_t start = ss->start;
    malloc_state* current = (malloc_state*)((char*)m + 0x370);

    for (;;)
    {
        if ((uint64_t)current >= start)
        {
            uint64_t end = ss->length + start;
            if ((uint64_t)current < end)
                return 1;
        }

        current = current->next;
        if (current == 0)
            return 0;
    }
}
}   // namespace ns_hkbInternal_hks_dlmalloc_has_segment_link

// @f4 0x141a18070  Havok/script/vm/platform/memory/hks_dlmalloc.cpp:2033
namespace ns_hkbInternal_hks_dlmalloc_init_mparams {
// src: PC_PDB_2019 0x141a18070
struct SYSTEM_INFO
{
    unsigned int dwOemId;
    unsigned int dwPageSize;
    void* lpMinimumApplicationAddress;
    void* lpMaximumApplicationAddress;
    unsigned __int64 dwActiveProcessorMask;
    unsigned int dwNumberOfProcessors;
    unsigned int dwProcessorType;
    unsigned int dwAllocationGranularity;
    unsigned short wProcessorLevel;
    unsigned short wProcessorRevision;
};
extern "C" __declspec(dllimport) void __stdcall GetSystemInfo(SYSTEM_INFO* lpSystemInfo);

namespace hkbInternal { namespace hks { namespace dlmalloc {

struct malloc_params
{
    volatile unsigned __int64 magic;
    unsigned __int64 page_size;
    unsigned __int64 granularity;
    unsigned __int64 mmap_threshold;
    unsigned __int64 trim_threshold;
    unsigned int default_mflags;
};

} } }

extern hkbInternal::hks::dlmalloc::malloc_params mparams; // mparams

namespace hkbInternal { namespace hks { namespace dlmalloc {

int init_mparams()
{
    if (mparams.magic == 0)
    {
        SYSTEM_INFO system_info;
        GetSystemInfo(&system_info);
        unsigned __int64 psize = system_info.dwPageSize;
        unsigned __int64 gsize = system_info.dwAllocationGranularity;
        if ((gsize & (gsize - 1)) != 0 || (psize & (psize - 1)) != 0)
            __debugbreak();
        mparams.granularity = gsize;
        mparams.page_size = psize;
        mparams.mmap_threshold = 0x40000;
        mparams.trim_threshold = 0x200000;
        mparams.default_mflags = 5;
        unsigned __int64 s = __rdtsc() ^ 0x5555555555555555ull;
        s |= 8;
        s &= ~(unsigned __int64)7;
        mparams.magic = s;
    }
    return 1;
}

} } }
}   // namespace ns_hkbInternal_hks_dlmalloc_init_mparams

// @f4 0x141a18110  Havok/script/vm/platform/memory/hks_dlmalloc.cpp:2640
namespace ns_hkbInternal_hks_dlmalloc_mmap_alloc {
// src: dlmalloc mstate (Havok's copy)
struct malloc_state {
    char unknown000[0x18];
    char* least_addr;
    char unknown020[0x358 - 0x20];
    size_t footprint;
    size_t max_footprint;
};

// src: dlmalloc malloc_chunk
struct malloc_chunk {
    size_t prev_foot;
    size_t head;
};

// src: dlmalloc mparams.page_size
extern size_t mparams_granularity;

char* hkbInternal_hks_dlmalloc_hks_mmap(malloc_state* m, size_t size);

// src: dlmalloc mmap_alloc
void* hkbInternal_hks_dlmalloc_mmap_alloc(malloc_state* m, size_t nb)
{
    size_t mmsize = (nb + 6 * sizeof(size_t) + 7 + (mparams_granularity - 1)) & ~(mparams_granularity - 1);
    if (mmsize > nb) {
        char* mm = hkbInternal_hks_dlmalloc_hks_mmap(m, mmsize);
        if (mm != (char*)~(size_t)0) {
            size_t offset = ((size_t)(mm + 16) & 7) == 0 ? 0 : ((8 - ((size_t)(mm + 16) & 7)) & 7);
            size_t psize = mmsize - offset - 0x20;
            malloc_chunk* p = (malloc_chunk*)(mm + offset);
            p->prev_foot = offset;
            p->head = psize;
            ((malloc_chunk*)((char*)p + psize))->head = 0xb;
            ((malloc_chunk*)((char*)p + psize + sizeof(size_t)))->head = 0;
            if (m->least_addr == 0 || mm < m->least_addr)
                m->least_addr = mm;
            if ((m->footprint += mmsize) > m->max_footprint)
                m->max_footprint = m->footprint;
            return (char*)p + 16;
        }
    }
    return 0;
}
}   // namespace ns_hkbInternal_hks_dlmalloc_mmap_alloc

// @f4 0x141a181e0  Havok/script/vm/platform/memory/hks_dlmalloc.cpp:2667
namespace ns_hkbInternal_hks_dlmalloc_mmap_resize {
extern uint64_t mparams_granularity;

struct Block {
    uint64_t unk00;
    uint64_t field08;
};

Block* hkbInternal_hks_dlmalloc_mmap_resize(Block* m, Block* oldp, uint64_t nb)
{
    uint64_t blockAddr = oldp->field08 & ~(uint64_t)7;
    uint64_t alignedPtr = nb & ~(uint64_t)7;

    if (alignedPtr < 0x100)
        goto fail;
    if (blockAddr < nb + 8)
        goto fail;
    if (blockAddr - nb > mparams_granularity * 2)
        goto fail;
    return oldp;
fail:
    return 0;
}
}   // namespace ns_hkbInternal_hks_dlmalloc_mmap_resize

// @f4 0x141a18220  Havok/script/vm/platform/memory/hks_dlmalloc.cpp:2703
namespace ns_hkbInternal_hks_dlmalloc_init_top {
struct malloc_state
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

extern uint64_t mparams_trim_threshold;

void hkbInternal_hks_dlmalloc_init_top(malloc_state* m, uint64_t p, uint64_t psize)
{
    uint64_t align = p & 7;
    if (align == 0)
        align = 0;
    else
        align = (uint64_t)(-(int64_t)align) & 7;

    p += align;
    psize -= align;

    m->unk28 = p;
    m->unk10 = psize;

    *(uint64_t*)(p + 8) = psize | 1;
    uint64_t marker = mparams_trim_threshold;
    *(uint64_t*)(p + psize + 8) = 0x48;
    m->unk30 = marker;
}
}   // namespace ns_hkbInternal_hks_dlmalloc_init_top

// @f4 0x141a18270  Havok/script/vm/platform/memory/hks_dlmalloc.cpp:2718
namespace ns_hkbInternal_hks_dlmalloc_init_bins {
struct malloc_chunk {
    malloc_chunk* prev_foot;
    size_t head;
    malloc_chunk* fd;
    malloc_chunk* bk;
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
};

void hkbInternal_hks_dlmalloc_init_bins(malloc_state* m)
{
    for (uint32_t i = 0; i < 32; ++i) {
        malloc_chunk* bin = (malloc_chunk*)&m->smallbins[i << 1];
        bin->fd = bin->bk = bin;
    }
}
}   // namespace ns_hkbInternal_hks_dlmalloc_init_bins

// @f4 0x141a182a0  Havok/script/vm/platform/memory/hks_dlmalloc.cpp:2748
namespace ns_hkbInternal_hks_dlmalloc_prepend_alloc {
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

static inline uint32_t compute_tree_index(size_t S) {
    size_t X = S >> 8;
    if (X == 0) {
        return 0;
    } else if (X > 0xffff) {
        return 31;
    } else {
        unsigned long K;
        _BitScanReverse(&K, static_cast<unsigned long>(X));
        return static_cast<uint32_t>((K << 1) + ((S >> (K + 7)) & 1));
    }
}

static inline malloc_chunk* align_as_chunk(char* A) {
    size_t a = reinterpret_cast<size_t>(A);
    size_t off = (a & 7) == 0 ? 0 : ((8 - (a & 7)) & 7);
    return reinterpret_cast<malloc_chunk*>(A + off);
}

// src: PC_PDB_2019 0x141a182a0
void* prepend_alloc(malloc_state* m, char* newbase, char* oldbase, size_t nb) {
    malloc_chunk* p = align_as_chunk(newbase);
    malloc_chunk* oldfirst = align_as_chunk(oldbase);
    size_t psize = static_cast<size_t>(reinterpret_cast<char*>(oldfirst) - reinterpret_cast<char*>(p));
    malloc_chunk* q = reinterpret_cast<malloc_chunk*>(reinterpret_cast<char*>(p) + nb);
    size_t qsize = psize - nb;
    p->head = nb | 3;

    if (oldfirst == m->top) {
        size_t tsize = m->topsize += qsize;
        m->top = q;
        q->head = tsize | 1;
    } else if (oldfirst == m->dv) {
        size_t dsize = m->dvsize += qsize;
        m->dv = q;
        q->head = dsize | 1;
        reinterpret_cast<malloc_chunk*>(reinterpret_cast<char*>(q) + dsize)->prev_foot = dsize;
    } else {
        if ((oldfirst->head & 3) == 1) {
            size_t nsize = oldfirst->head & ~static_cast<size_t>(7);
            if ((nsize >> 3) < 32) {
                uint32_t idx = static_cast<uint32_t>(nsize >> 3);
                malloc_chunk* f = oldfirst->fd;
                malloc_chunk* b = oldfirst->bk;
                if (f == b) {
                    m->smallmap &= ~(1u << idx);
                } else {
                    f->bk = b;
                    b->fd = f;
                }
            } else {
                malloc_tree_chunk* tp = reinterpret_cast<malloc_tree_chunk*>(oldfirst);
                malloc_tree_chunk* xp = tp->parent;
                malloc_tree_chunk* r;
                if (tp->bk != tp) {
                    malloc_tree_chunk* f = tp->fd;
                    r = tp->bk;
                    f->bk = r;
                    r->fd = f;
                } else {
                    malloc_tree_chunk** rp;
                    if ((r = *(rp = &(tp->child[1]))) != 0 || (r = *(rp = &(tp->child[0]))) != 0) {
                        malloc_tree_chunk** cp;
                        while ((*(cp = &(r->child[1])) != 0) || (*(cp = &(r->child[0])) != 0)) {
                            r = *(rp = cp);
                        }
                        *rp = 0;
                    }
                }
                if (xp != 0) {
                    malloc_tree_chunk** h = &m->treebins[tp->index];
                    if (tp == *h) {
                        if ((*h = r) == 0) {
                            m->treemap &= ~(1u << tp->index);
                        }
                    } else {
                        if (xp->child[0] == tp) {
                            xp->child[0] = r;
                        } else {
                            xp->child[1] = r;
                        }
                    }
                    if (r != 0) {
                        r->parent = xp;
                        malloc_tree_chunk* c0;
                        malloc_tree_chunk* c1;
                        if ((c0 = tp->child[0]) != 0) {
                            r->child[0] = c0;
                            c0->parent = r;
                        }
                        if ((c1 = tp->child[1]) != 0) {
                            r->child[1] = c1;
                            c1->parent = r;
                        }
                    }
                }
            }
            oldfirst = reinterpret_cast<malloc_chunk*>(reinterpret_cast<char*>(oldfirst) + nsize);
            qsize += nsize;
        }
        oldfirst->head &= ~static_cast<size_t>(1);
        q->head = qsize | 1;
        reinterpret_cast<malloc_chunk*>(reinterpret_cast<char*>(q) + qsize)->prev_foot = qsize;
        if ((qsize >> 3) < 32) {
            uint32_t sidx = static_cast<uint32_t>(qsize >> 3);
            malloc_chunk* b = reinterpret_cast<malloc_chunk*>(&m->smallbins[sidx << 1]);
            malloc_chunk* f = b;
            if ((m->smallmap & (1u << sidx)) == 0) {
                m->smallmap |= (1u << sidx);
            } else {
                f = b->fd;
            }
            b->fd = q;
            f->bk = q;
            q->fd = f;
            q->bk = b;
        } else {
            malloc_tree_chunk* tp = reinterpret_cast<malloc_tree_chunk*>(q);
            uint32_t tidx = compute_tree_index(qsize);
            tp->index = tidx;
            tp->child[0] = tp->child[1] = 0;
            malloc_tree_chunk** h = &m->treebins[tidx];
            if ((m->treemap & (1u << tidx)) == 0) {
                m->treemap |= (1u << tidx);
                *h = tp;
                tp->parent = reinterpret_cast<malloc_tree_chunk*>(h);
                tp->fd = tp->bk = tp;
            } else {
                malloc_tree_chunk* cur = *h;
                size_t k = qsize << ((tidx == 31) ? 0 : (static_cast<size_t>(63) - ((tidx >> 1) + 6)));
                for (;;) {
                    if ((cur->head & ~static_cast<size_t>(7)) != qsize) {
                        malloc_tree_chunk** c = &(cur->child[(k >> 63) & 1]);
                        k <<= 1;
                        if (*c != 0) {
                            cur = *c;
                        } else {
                            *c = tp;
                            tp->parent = cur;
                            tp->fd = tp->bk = tp;
                            break;
                        }
                    } else {
                        malloc_tree_chunk* f = cur->fd;
                        cur->fd = f->bk = tp;
                        tp->fd = f;
                        tp->bk = cur;
                        tp->parent = 0;
                        break;
                    }
                }
            }
        }
    }
    return &p->fd;
}

}  // namespace dlmalloc
}  // namespace hks
}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_dlmalloc_prepend_alloc

// @f4 0x141a18ae0  Havok/script/vm/platform/memory/hks_dlmalloc.cpp:3042
namespace ns_hkbInternal_hks_dlmalloc_release_unused_segments {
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

int hks_unmap(malloc_state* m, void* ptr, size_t size);

static inline uint32_t compute_tree_index(size_t S) {
    size_t X = S >> 8;
    if (X == 0) {
        return 0;
    } else if (X > 0xffff) {
        return 31;
    } else {
        unsigned long K;
        _BitScanReverse(&K, static_cast<unsigned long>(X));
        return static_cast<uint32_t>((K << 1) + ((S >> (K + 7)) & 1));
    }
}

// src: PC_PDB_2019 0x141a18ae0
size_t release_unused_segments(malloc_state* m) {
    size_t released = 0;
    int nsegs = 0;
    malloc_segment* pred = &m->seg;
    malloc_segment* sp = pred->next;
    while (sp != 0) {
        char* base = sp->base;
        size_t size = sp->size;
        malloc_segment* next = sp->next;
        ++nsegs;
        if ((sp->sflags & 1) != 0 && (sp->sflags & 8) == 0) {
            size_t align = (reinterpret_cast<size_t>(base) & 7) == 0
                ? 0
                : ((8 - (reinterpret_cast<size_t>(base) & 7)) & 7);
            malloc_chunk* p = reinterpret_cast<malloc_chunk*>(base + align);
            size_t psize = p->head & ~static_cast<size_t>(7);
            if ((p->head & 3) == 1 && reinterpret_cast<char*>(p) + psize >= base + size - 0x48) {
                malloc_tree_chunk* tp = reinterpret_cast<malloc_tree_chunk*>(p);
                if (p == m->dv) {
                    m->dv = 0;
                    m->dvsize = 0;
                } else {
                    malloc_tree_chunk* xp = tp->parent;
                    malloc_tree_chunk* r;
                    if (tp->bk != tp) {
                        malloc_tree_chunk* f = tp->fd;
                        r = tp->bk;
                        f->bk = r;
                        r->fd = f;
                    } else {
                        malloc_tree_chunk** rp;
                        if ((r = *(rp = &(tp->child[1]))) != 0 || (r = *(rp = &(tp->child[0]))) != 0) {
                            malloc_tree_chunk** cp;
                            while ((*(cp = &(r->child[1])) != 0) || (*(cp = &(r->child[0])) != 0)) {
                                r = *(rp = cp);
                            }
                            *rp = 0;
                        }
                    }
                    if (xp != 0) {
                        malloc_tree_chunk** h = &m->treebins[tp->index];
                        if (tp == *h) {
                            if ((*h = r) == 0) {
                                m->treemap &= ~(1u << tp->index);
                            }
                        } else {
                            if (xp->child[0] == tp) {
                                xp->child[0] = r;
                            } else {
                                xp->child[1] = r;
                            }
                        }
                        if (r != 0) {
                            r->parent = xp;
                            malloc_tree_chunk* c0;
                            malloc_tree_chunk* c1;
                            if ((c0 = tp->child[0]) != 0) {
                                r->child[0] = c0;
                                c0->parent = r;
                            }
                            if ((c1 = tp->child[1]) != 0) {
                                r->child[1] = c1;
                                c1->parent = r;
                            }
                        }
                    }
                }
                if (hks_unmap(m, base, size) == 0) {
                    released += size;
                    m->footprint -= size;
                    sp = pred;
                    sp->next = next;
                } else {
                    uint32_t idx = compute_tree_index(psize);
                    tp->index = idx;
                    tp->child[0] = tp->child[1] = 0;
                    malloc_tree_chunk** h = &m->treebins[idx];
                    if ((m->treemap & (1u << idx)) == 0) {
                        m->treemap |= (1u << idx);
                        *h = tp;
                        tp->parent = reinterpret_cast<malloc_tree_chunk*>(h);
                        tp->fd = tp->bk = tp;
                    } else {
                        malloc_tree_chunk* t = *h;
                        size_t k = psize << ((idx == 31) ? 0 : (static_cast<size_t>(63) - ((idx >> 1) + 6)));
                        for (;;) {
                            if ((t->head & ~static_cast<size_t>(7)) != psize) {
                                malloc_tree_chunk** c = &(t->child[(k >> 63) & 1]);
                                k <<= 1;
                                if (*c != 0) {
                                    t = *c;
                                } else {
                                    *c = tp;
                                    tp->parent = t;
                                    tp->fd = tp->bk = tp;
                                    break;
                                }
                            } else {
                                malloc_tree_chunk* f = t->fd;
                                t->fd = f->bk = tp;
                                tp->fd = f;
                                tp->bk = t;
                                tp->parent = 0;
                                break;
                            }
                        }
                    }
                }
            }
        }
        pred = sp;
        sp = next;
    }
    m->release_checks = (nsegs > 0xfff) ? nsegs : 0xfff;
    return released;
}

}  // namespace dlmalloc
}  // namespace hks
}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_dlmalloc_release_unused_segments

// @f4 0x141a18f30  Havok/script/vm/platform/memory/hks_dlmalloc.cpp:3157
namespace ns_hkbInternal_hks_dlmalloc_tmalloc_large {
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

static inline uint32_t compute_tree_index(size_t S) {
    size_t X = S >> 8;
    if (X == 0) {
        return 0;
    } else if (X > 0xffff) {
        return 31;
    } else {
        unsigned long K;
        _BitScanReverse(&K, static_cast<unsigned long>(X));
        return static_cast<uint32_t>((K << 1) + ((S >> (K + 7)) & 1));
    }
}

// src: PC_PDB_2019 0x141a18f30
void* tmalloc_large(malloc_state* m, size_t nb) {
    malloc_tree_chunk* v = 0;
    size_t rsize = 0 - nb;
    malloc_tree_chunk* t;
    uint32_t idx = compute_tree_index(nb);

    if ((t = m->treebins[idx]) != 0) {
        size_t sizebits = nb << ((idx == 31) ? 0 : (static_cast<size_t>(63) - ((idx >> 1) + 6)));
        malloc_tree_chunk* rst = 0;
        for (;;) {
            size_t trem = (t->head & ~static_cast<size_t>(7)) - nb;
            if (trem < rsize) {
                v = t;
                if ((rsize = trem) == 0) {
                    break;
                }
            }
            malloc_tree_chunk* rt = t->child[1];
            t = t->child[(sizebits >> 63) & 1];
            if (rt != 0 && rt != t) {
                rst = rt;
            }
            if (t == 0) {
                t = rst;
                break;
            }
            sizebits <<= 1;
        }
    }

    if (t == 0 && v == 0) {
        uint32_t leftbits = ((~static_cast<uint32_t>(0) << idx) << 1) & m->treemap;
        if (leftbits != 0) {
            uint32_t leastbit = leftbits & (0u - leftbits);
            unsigned long i;
            _BitScanForward(&i, leastbit);
            t = m->treebins[i];
        }
    }

    while (t != 0) {
        size_t trem = (t->head & ~static_cast<size_t>(7)) - nb;
        if (trem < rsize) {
            rsize = trem;
            v = t;
        }
        t = (t->child[0] != 0) ? t->child[0] : t->child[1];
    }

    if (v != 0 && rsize < m->dvsize - nb) {
        malloc_chunk* r = reinterpret_cast<malloc_chunk*>(reinterpret_cast<char*>(v) + nb);
        {
            malloc_tree_chunk* xp = v->parent;
            malloc_tree_chunk* rep;
            if (v->bk != v) {
                malloc_tree_chunk* f = v->fd;
                rep = v->bk;
                f->bk = rep;
                rep->fd = f;
            } else {
                malloc_tree_chunk** rp;
                if ((rep = *(rp = &(v->child[1]))) != 0 || (rep = *(rp = &(v->child[0]))) != 0) {
                    malloc_tree_chunk** cp;
                    while ((*(cp = &(rep->child[1])) != 0) || (*(cp = &(rep->child[0])) != 0)) {
                        rep = *(rp = cp);
                    }
                    *rp = 0;
                }
            }
            if (xp != 0) {
                malloc_tree_chunk** h = &m->treebins[v->index];
                if (v == *h) {
                    if ((*h = rep) == 0) {
                        m->treemap &= ~(1u << v->index);
                    }
                } else {
                    if (xp->child[0] == v) {
                        xp->child[0] = rep;
                    } else {
                        xp->child[1] = rep;
                    }
                }
                if (rep != 0) {
                    rep->parent = xp;
                    malloc_tree_chunk* c0;
                    malloc_tree_chunk* c1;
                    if ((c0 = v->child[0]) != 0) {
                        rep->child[0] = c0;
                        c0->parent = rep;
                    }
                    if ((c1 = v->child[1]) != 0) {
                        rep->child[1] = c1;
                        c1->parent = rep;
                    }
                }
            }
        }
        if (rsize < 0x20) {
            v->head = (rsize + nb) | 3;
            reinterpret_cast<malloc_chunk*>(reinterpret_cast<char*>(v) + rsize + nb)->head |= 1;
        } else {
            v->head = nb | 3;
            r->head = rsize | 1;
            reinterpret_cast<malloc_chunk*>(reinterpret_cast<char*>(r) + rsize)->prev_foot = rsize;
            if ((rsize >> 3) < 32) {
                uint32_t sidx = static_cast<uint32_t>(rsize >> 3);
                malloc_chunk* b = reinterpret_cast<malloc_chunk*>(&m->smallbins[sidx << 1]);
                malloc_chunk* f = b;
                if ((m->smallmap & (1u << sidx)) == 0) {
                    m->smallmap |= (1u << sidx);
                } else {
                    f = b->fd;
                }
                b->fd = r;
                f->bk = r;
                r->fd = f;
                r->bk = b;
            } else {
                malloc_tree_chunk* tp = reinterpret_cast<malloc_tree_chunk*>(r);
                uint32_t tidx = compute_tree_index(rsize);
                tp->index = tidx;
                tp->child[0] = tp->child[1] = 0;
                malloc_tree_chunk** h = &m->treebins[tidx];
                if ((m->treemap & (1u << tidx)) == 0) {
                    m->treemap |= (1u << tidx);
                    *h = tp;
                    tp->parent = reinterpret_cast<malloc_tree_chunk*>(h);
                    tp->fd = tp->bk = tp;
                } else {
                    malloc_tree_chunk* cur = *h;
                    size_t k = rsize << ((tidx == 31) ? 0 : (static_cast<size_t>(63) - ((tidx >> 1) + 6)));
                    for (;;) {
                        if ((cur->head & ~static_cast<size_t>(7)) != rsize) {
                            malloc_tree_chunk** c = &(cur->child[(k >> 63) & 1]);
                            k <<= 1;
                            if (*c != 0) {
                                cur = *c;
                            } else {
                                *c = tp;
                                tp->parent = cur;
                                tp->fd = tp->bk = tp;
                                break;
                            }
                        } else {
                            malloc_tree_chunk* f = cur->fd;
                            cur->fd = f->bk = tp;
                            tp->fd = f;
                            tp->bk = cur;
                            tp->parent = 0;
                            break;
                        }
                    }
                }
            }
        }
        return &v->fd;
    }
    return 0;
}

}  // namespace dlmalloc
}  // namespace hks
}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_dlmalloc_tmalloc_large

// @f4 0x141a19300  Havok/script/vm/platform/memory/hks_dlmalloc.cpp:3231
namespace ns_hkbInternal_hks_dlmalloc_tmalloc_small {
// src: PC_PDB_2019 0x141a19300

namespace hkbInternal {
namespace hks {
namespace dlmalloc {

struct mchunk {
    uint64_t prev_foot;
    uint64_t head;
    mchunk* fd;
    mchunk* bk;
};

struct tchunk {
    uint64_t prev_foot;
    uint64_t head;
    tchunk* fd;
    tchunk* bk;
    tchunk* child[2];
    tchunk* parent;
    uint32_t index;
    uint32_t pad;
};

struct mstate {
    uint32_t smallmap;
    uint32_t treemap;
    uint64_t dvsize;
    uint64_t topsize;
    uint8_t* least_addr;
    mchunk* dv;
    uint8_t unk28[0x20];
    mchunk* smallbins[66];
    tchunk* treebins[32];
};

static inline void insert_small_chunk(mstate* m, mchunk* p, uint64_t s) {
    uint32_t i = static_cast<uint32_t>(s >> 3);
    mchunk* b = reinterpret_cast<mchunk*>(&m->smallbins[i * 2]);
    mchunk* f = b;
    uint32_t bit = 1u << i;
    if ((m->smallmap & bit) == 0) {
        m->smallmap |= bit;
    } else {
        f = b->fd;
    }
    b->fd = p;
    f->bk = p;
    p->fd = f;
    p->bk = b;
}

void* tmalloc_small(mstate* m, uint64_t nb) {
    tchunk* t;
    tchunk* v;
    uint64_t rsize;
    unsigned long i;
    uint32_t leastbit = m->treemap & static_cast<uint32_t>(-static_cast<int32_t>(m->treemap));
    _BitScanForward(&i, leastbit);
    v = t = m->treebins[i];
    rsize = (t->head & ~7ULL) - nb;

    while ((t = t->child[0] ? t->child[0] : t->child[1]) != nullptr) {
        uint64_t trem = (t->head & ~7ULL) - nb;
        if (trem < rsize) {
            rsize = trem;
            v = t;
        }
    }

    tchunk* r = reinterpret_cast<tchunk*>(reinterpret_cast<uint8_t*>(v) + nb);
    tchunk* x = v->bk;
    tchunk* xp = v->parent;
    if (x != v) {
        tchunk* f = v->fd;
        f->bk = x;
        x->fd = f;
    } else {
        tchunk** rp = &v->child[1];
        if ((x = *rp) != nullptr || (rp = &v->child[0], (x = *rp) != nullptr)) {
            tchunk** cp;
            tchunk* c;
            for (;;) {
                cp = &x->child[1];
                c = *cp;
                if (c == nullptr) {
                    cp = &x->child[0];
                    c = *cp;
                    if (c == nullptr) {
                        break;
                    }
                }
                rp = cp;
                x = c;
            }
            *rp = nullptr;
        }
    }
    if (xp != nullptr) {
        if (v == m->treebins[v->index]) {
            m->treebins[v->index] = x;
            if (x == nullptr) {
                m->treemap &= ~(1u << v->index);
            }
        } else {
            if (xp->child[0] == v) {
                xp->child[0] = x;
            } else {
                xp->child[1] = x;
            }
        }
        if (x != nullptr) {
            tchunk* f;
            x->parent = xp;
            if ((f = v->child[0]) != nullptr) {
                x->child[0] = f;
                f->parent = x;
            }
            if ((f = v->child[1]) != nullptr) {
                x->child[1] = f;
                f->parent = x;
            }
        }
    }

    if (rsize < 0x20) {
        v->head = (rsize + nb) | 3ULL;
        reinterpret_cast<mchunk*>(reinterpret_cast<uint8_t*>(v) + rsize + nb)->head |= 1ULL;
    } else {
        v->head = nb | 3ULL;
        r->head = rsize | 1ULL;
        reinterpret_cast<mchunk*>(reinterpret_cast<uint8_t*>(r) + rsize)->prev_foot = rsize;
        if (m->dvsize != 0) {
            insert_small_chunk(m, m->dv, m->dvsize);
        }
        m->dvsize = rsize;
        m->dv = reinterpret_cast<mchunk*>(r);
    }
    return reinterpret_cast<uint8_t*>(v) + 0x10;
}

}  // namespace dlmalloc
}  // namespace hks
}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_dlmalloc_tmalloc_small

// @f4 0x141a197d0  Havok/script/vm/platform/memory/hks_dlmalloc.cpp:3729
// Same code as 0x1416dcfd0 (matched). Original name unknown.
int hkbInternal_hks_defaultOutOfMemory()
{
    return 0;
}

// @f4 0x141a197e0  Havok/script/vm/platform/memory/hks_dlmalloc.cpp:3735
// Same code as 0x140043a30 (matched). Original name unknown.

void hkbInternal_hks_defaultLowWarn()
{
}

// @f4 0x141a197f0  Havok/script/vm/virtualmachine/compiler/bytecodecompatibility.cpp:16
namespace ns_hkbInternal_hks_pushCompatibilityErrorString {
namespace hkbInternal {
    struct lua_State;
}

namespace hkbInternal { namespace hks {
    void pushCompatibilityErrorString(hkbInternal::lua_State*, char);
}}

namespace hkbInternal {
    // src: PC_PDB_2019 0x141a52750
    void hksi_lua_pushlstring(hkbInternal::lua_State*, const char*, unsigned __int64);

    // src: PC_PDB_2019 0x141a036c0
    void hksi_lua_concat(hkbInternal::lua_State*, int);
}

// src: PC_PDB_2019 0x141a197f0 (function name)
// src: PDB 1.10.155 (parameter names)
void hkbInternal::hks::pushCompatibilityErrorString(hkbInternal::lua_State* s, char bits)
{
    int value;

    hkbInternal::hksi_lua_pushlstring(s, "Header mismatch when loading bytecode. The following build settings differ:", 0x4b);
    value = 1;
    if ((bits & 1U) == 0)
    {
        hkbInternal::hksi_lua_pushlstring(s, " HKS_GETGLOBAL_MEMOIZATION", 0x1a);
        value = 2;
    }
    if ((bits & 2U) == 0)
    {
        hkbInternal::hksi_lua_pushlstring(s, " HKS_STRUCTURE_EXTENSION_ON", 0x1b);
        value = value + 1;
    }
    if ((bits & 4U) != 0)
    {
        hkbInternal::hksi_lua_pushlstring(s, " HKS_SELF", 9);
        value = value + 1;
    }
    if ((bits & 8U) != 0)
    {
        hkbInternal::hksi_lua_pushlstring(s, " HKS_WITHDOUBLES", 0x10);
        value = value + 1;
    }
    if ((bits & 0x10U) != 0)
    {
        hkbInternal::hksi_lua_pushlstring(s, " HKS_WITHNATIVEINT", 0x12);
        value = value + 1;
    }
    hkbInternal::hksi_lua_concat(s, value);
}
}   // namespace ns_hkbInternal_hks_pushCompatibilityErrorString

// @f4 0x141a198d0  Havok/script/vm/virtualmachine/compiler/BytecodeReader.cpp:315
namespace ns_hkbInternal_hks_BytecodeReader_ctor {
struct BytecodeReader;
struct lua_State;
struct HksGlobal;

struct BytecodeReader
{
    void* m0;
    void* m8;
    void* m10;
    uint8_t pad18[0x50];
    int m68;
    uint8_t pad6c[0xc];
    void* m78;
    void* m80;
    unsigned char m88;
    uint8_t pad89[0x3];
    int m8c;
};

struct lua_State
{
    uint8_t pad0[0x10];
    HksGlobal* m10;
};

struct HksGlobal
{
    uint8_t pad0[0x158];
    void* m158;
};

void hkbInternal_hks_BytecodeReader_Reader_ctor(void*, void*, void*, void*, void*, void*);

void* hkbInternal_hks_BytecodeReader_ctor(BytecodeReader* apArg1, lua_State* s, void* reader, void* readerData, void* lastFetchedData, void* lastFetchedSize, void* compilerSettings)
{
    apArg1->m0 = s;
    hkbInternal_hks_BytecodeReader_Reader_ctor(&apArg1->m10, s, reader, readerData, lastFetchedData, lastFetchedSize);
    apArg1->m68 = 0;
    apArg1->m80 = compilerSettings;
    apArg1->m78 = 0;
    apArg1->m88 = 0;
    apArg1->m8c = 0;
    apArg1->m8 = s->m10->m158;
    s->m10->m158 = apArg1;
    apArg1->m10 = apArg1;
    return apArg1;
}
}   // namespace ns_hkbInternal_hks_BytecodeReader_ctor

// @f4 0x141a19960  Havok/script/vm/virtualmachine/compiler/BytecodeReader.cpp:330
namespace ns_hkbInternal_hks_BytecodeReader_dtor {
// src: PC_PDB_2019 0x141a19960

namespace hkbInternal
{
class HksCompilerSettings;

namespace hks
{
class BytecodeReader;
class Method;

class HksGlobal
{
public:
    unsigned char m_reserved[0x158];
    BytecodeReader* m_bytecodeReader;
};

struct lua_State
{
    unsigned char m_reserved[16];
    HksGlobal* m_global;
};

class BytecodeReader
{
public:
    class Reader
    {
    public:
        void hkbInternal_hks_BytecodeReader_Reader_dtor();

    private:
        unsigned char m_reserved[88];
    };

    ~BytecodeReader();

private:
    lua_State* m_state;
    BytecodeReader* m_next;
    Reader m_reader;
    unsigned int m_ccallDepth;
    const char* m_chunkName;
    Method* m_method;
    const HksCompilerSettings* m_compilerSettings;
    char m_formatVersion;
    int m_prototypesDataPlace;
};

BytecodeReader::~BytecodeReader()
{
    m_state->m_global->m_bytecodeReader = m_next;
    m_reader.hkbInternal_hks_BytecodeReader_Reader_dtor();
}
}
}
}   // namespace ns_hkbInternal_hks_BytecodeReader_dtor

// @f4 0x141a19990  Havok/script/vm/virtualmachine/compiler/BytecodeReader.cpp:633
namespace ns_hkbInternal_hks_BytecodeReader_readBytecode {
namespace hkbInternal
{
struct HksObject
{
    int t;
    void* value;
};
struct lua_State
{
    char stateHeader[0x48];
    struct ApiStack
    {
        HksObject* top;
        HksObject* base;
    } m_apistack;
};
void hksi_lua_createtable(lua_State*, int, int);
void hksi_lua_pushlstring(lua_State*, const char*, size_t);
const void* hksi_lua_topointer(lua_State*, int);
namespace hks
{
extern const char str_binary_string[], HKS_DUMP_SIGNATURE[], str_Attempting_to_load_non_ref_bytecode_in_B[], str_Attempting_to_load_ref_bytecode_in_non_r[], str_Attempting_to_load_inplace_bytecode_dump[],
    str_Attempt_to_load_code_that_uses_Structure[];
void pushCompatibilityErrorString(lua_State*, char);
enum AllocTypes
{
    ALLOC_METHOD = 5
};
void* getMemoryNoSweep(lua_State*, size_t, AllocTypes);
class InternString;
struct Method
{
    char gcHeader[16];
    char body[64];
};
class BytecodeReader;
struct StructProto
{
    static int undumpPrototypes(lua_State*, int, BytecodeReader*);
};
struct HashTable
{
    char tableHeader[0x1c];
    unsigned lastIndex;
};
struct HksCompilerSettings
{
    char options[24];
    unsigned sharingMode;
};
struct BytecodeHeader
{
    char signature[4];
    char version, format, endian, intSize, sizeTSize, instructionSize, numberSize, integral, compatibility,
        shared;
};
// This specialization reads exactly four bytes into a signed integer.
extern int hkbInternal_hks_BytecodeReader_Reader_readInt(void*, int&);
class BytecodeReader
{
  public:
    int readBytecode(const char* name);

  protected:
    class Reader
    {
        friend class BytecodeReader;

      protected:
        template <int width> int readBytes(char*, size_t);
        char input[0x34];
        int swapEndian;
        int sizeTSize;
        char bufferState[0x1c];
        __forceinline int checkInt(int ok, int& value, int expected)
        {
            value = 0;
            return ok && hkbInternal_hks_BytecodeReader_Reader_readInt(this, value) && value == expected;
        }
        __forceinline int checkType(int ok, int& value, int tag, const char* expected)
        {
            ok = checkInt(ok, value, tag);
            value = 0;
            if (!ok || !hkbInternal_hks_BytecodeReader_Reader_readInt(this, value))
                return 0;
            const int length = value;
            char typeName[32];
            return readBytes<1>(typeName, length) && !typeName[length - 1] && !strcmp(typeName, expected);
        }
    };
    lua_State* m_state;
    void* m_input;
    Reader m_reader;
    unsigned m_depth;
    const char* m_name;
    Method* m_function;
    HksCompilerSettings* m_settings;
    char m_format;
    int m_storagePlace;
    int readFunction(Method*, InternString*);
    int updateStructBytecodes(Method*);
};

// src: PC_PDB_2019 0x141a19990
int BytecodeReader::readBytecode(const char* chunkName)
{
    hksi_lua_createtable(m_state, 0, 0);
    m_storagePlace = int(m_state->m_apistack.top - m_state->m_apistack.base);
    m_name = chunkName == HKS_DUMP_SIGNATURE ? str_binary_string : chunkName;
    BytecodeHeader headerBuffer;
    int ok = m_reader.readBytes<1>(reinterpret_cast<char*>(&headerBuffer), sizeof(headerBuffer));
    if (ok)
    {
        ok = !memcmp(headerBuffer.signature, HKS_DUMP_SIGNATURE, 4) && headerBuffer.version == 0x51;
        m_format = headerBuffer.format;
        ok = ok && m_format == 14;
        m_reader.swapEndian = headerBuffer.endian != 1;
        ok = ok && headerBuffer.intSize == 4 && (headerBuffer.sizeTSize == 4 || headerBuffer.sizeTSize == 8);
        m_reader.sizeTSize = headerBuffer.sizeTSize;
        ok = ok && headerBuffer.instructionSize == 4 && headerBuffer.numberSize == 4 && !headerBuffer.integral;
        if (ok)
        {
            if (headerBuffer.compatibility != 3)
            {
                pushCompatibilityErrorString(m_state, headerBuffer.compatibility);
                return 0;
            }
            if (m_settings->sharingMode == 2)
            {
                if (headerBuffer.shared != 1)
                {
                    hksi_lua_pushlstring(m_state, str_Attempting_to_load_non_ref_bytecode_in_B, 64);
                    return 0;
                }
            }
            else if (m_settings->sharingMode <= 1)
            {
                if (headerBuffer.shared)
                {
                    hksi_lua_pushlstring(m_state, str_Attempting_to_load_ref_bytecode_in_non_r, 55);
                    return 0;
                }
                if (m_settings->sharingMode == 1 && m_reader.swapEndian)
                {
                    hksi_lua_pushlstring(m_state, str_Attempting_to_load_inplace_bytecode_dump, 64);
                    return 0;
                }
            }
        }
        int value;
        ok = m_reader.checkInt(ok, value, 13);
        ok = m_reader.checkType(ok, value, 0, "TNIL");
        ok = m_reader.checkType(ok, value, 1, "TBOOLEAN");
        ok = m_reader.checkType(ok, value, 2, "TLIGHTUSERDATA");
        ok = m_reader.checkType(ok, value, 3, "TNUMBER");
        ok = m_reader.checkType(ok, value, 4, "TSTRING");
        ok = m_reader.checkType(ok, value, 5, "TTABLE");
        ok = m_reader.checkType(ok, value, 6, "TFUNCTION");
        ok = m_reader.checkType(ok, value, 7, "TUSERDATA");
        ok = m_reader.checkType(ok, value, 8, "TTHREAD");
        ok = m_reader.checkType(ok, value, 9, "TIFUNCTION");
        ok = m_reader.checkType(ok, value, 10, "TCFUNCTION");
        ok = m_reader.checkType(ok, value, 11, "TUI64");
        ok = m_reader.checkType(ok, value, 12, "TSTRUCT");
    }
    if (!ok)
    {
        hksi_lua_pushlstring(m_state, "Header mismatch when loading bytecode.", 38);
    }
    else
    {
        m_function = static_cast<Method*>(getMemoryNoSweep(m_state, sizeof(Method), ALLOC_METHOD));
        memset(m_function->body, 0, sizeof(m_function->body));
        ok = readFunction(m_function, 0) && StructProto::undumpPrototypes(m_state, m_storagePlace, this);
        const HashTable* table = static_cast<const HashTable*>(hksi_lua_topointer(m_state, m_storagePlace));
        if (table->lastIndex + 1)
        {
            if (m_settings->sharingMode == 0)
                ok = ok && updateStructBytecodes(m_function);
            else
            {
                hksi_lua_pushlstring(m_state, str_Attempt_to_load_code_that_uses_Structure, 83);
                return 0;
            }
        }
    }
    return ok;
}
}
}
}   // namespace ns_hkbInternal_hks_BytecodeReader_readBytecode

// @f4 0x141a1a320  Havok/script/vm/virtualmachine/compiler/BytecodeReader.cpp:895
// Stand-in for the class that owns hkbInternal_hks_BytecodeReader_getReadMethod; its layout is not yet in the
// shared headers. Only the slot this getter reads is meaningful here.
class Unk {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;

    void* hkbInternal_hks_BytecodeReader_getReadMethod();
};

// Returns the pointer stored at offset 0x78.
void* Unk::hkbInternal_hks_BytecodeReader_getReadMethod()
{
    return unk78;
}

// @f4 0x141a1a330  Havok/script/vm/virtualmachine/compiler/BytecodeReader.cpp:501
namespace ns_hkbInternal_hks_BytecodeReader_readFunction {
extern int hkbInternal_hks_BytecodeReader_Reader_readInt(void *, int &);
namespace hkbInternal {
struct lua_State;
struct HksCompilerSettings {
  char config[24];
  int sharing;
};
namespace hks {
class InternString;
enum AllocTypes {
  MethodAllocation = 5,
  InstructionAllocation = 10,
  ChildAllocation = 11
};
void *getMemoryNoHeader(lua_State *, size_t, AllocTypes);
void *getMemoryNoSweep(lua_State *, size_t, AllocTypes);
struct Method {
  struct DebugInfo {
    char lineData[40];
    InternString *source;
  };
  template <class T> struct Array {
    unsigned size;
    T *data;
  };
  char gcHeader[16];
  unsigned short num_upvals, m_numRegisters;
  unsigned char num_params, m_flags;
  Array<const unsigned> instructions;
  Array<void *> constants;
  Array<Method *> children;
  DebugInfo *m_debug;
  static void *operator new(size_t n, lua_State *state) {
    Method *fun =
        static_cast<Method *>(getMemoryNoSweep(state, n, MethodAllocation));
    memset(&fun->num_upvals, 0, sizeof(Method) - sizeof(fun->gcHeader));
    return fun;
  }
};
class BytecodeReader {
  class Reader {
    char streamState[88];
    friend class BytecodeReader;

  protected:
    int readByte(unsigned char &);
    int readSize(size_t &);
    int readVars(char *, size_t, size_t);
    void readAlignmentBytes();
    void *getNextReadPos();
    template <int Mode> int readBytes(char *, size_t);
  };
  lua_State *m_state;
  BytecodeReader *m_next;
  Reader m_reader;
  unsigned m_ccallDepth;
  const char *m_chunkName;
  Method *m_method;
  const HksCompilerSettings *m_compilerSettings;

protected:
  void signalError(const char *);
  int readConstants(Method *);
  int readDebug(Method::DebugInfo **, InternString *);
  int readFunction(Method *, InternString *);
};
// src: PC_PDB_2019 0x141a1a330
int BytecodeReader::readFunction(Method *fun, InternString *parent_name) {
  if (++m_ccallDepth > 128) {
    signalError("code too deep");
    return 0;
  }
  int success;
  {
    int tempVal = 0;
    success = hkbInternal_hks_BytecodeReader_Reader_readInt(&m_reader, tempVal) != 0;
    fun->num_upvals = static_cast<unsigned short>(tempVal);
    success = success && hkbInternal_hks_BytecodeReader_Reader_readInt(&m_reader, tempVal);
    fun->num_params = static_cast<unsigned char>(tempVal);
    success = success && m_reader.readByte(fun->m_flags);
    if (m_compilerSettings->sharing == 1)
      fun->m_flags |= 8;
    else if (m_compilerSettings->sharing == 2)
      fun->m_flags |= 24;
    success = success && hkbInternal_hks_BytecodeReader_Reader_readInt(&m_reader, tempVal);
    fun->m_numRegisters = static_cast<unsigned short>(tempVal);
  }
  {
    size_t sz = 0;
    success = success && m_reader.readSize(sz);
    fun->instructions.size = static_cast<unsigned>(sz);
  }
  fun->instructions.data = 0;
  if (success && fun->instructions.size) {
    if (m_compilerSettings->sharing == 0) {
      fun->instructions.data = static_cast<unsigned *>(getMemoryNoHeader(
          m_state, size_t(fun->instructions.size) * sizeof(unsigned),
          InstructionAllocation));
      m_reader.readAlignmentBytes();
      success =
          success &&
          m_reader.readVars(reinterpret_cast<char *>(
                                const_cast<unsigned *>(fun->instructions.data)),
                            size_t(fun->instructions.size) * sizeof(unsigned),
                            sizeof(unsigned)) != 0;
    } else if (m_compilerSettings->sharing == 1) {
      m_reader.readAlignmentBytes();
      const unsigned *inBytecode =
          static_cast<unsigned *>(m_reader.getNextReadPos());
      success =
          success && m_reader.readBytes<0>(0, size_t(fun->instructions.size) *
                                                  sizeof(unsigned)) != 0;
      if (success)
        fun->instructions.data = inBytecode;
      success = success && fun->instructions.data;
    } else if (m_compilerSettings->sharing == 2) {
      size_t lsz = 0;
      success = success && m_reader.readSize(lsz) != 0;
      if (success)
        fun->instructions.data = reinterpret_cast<const unsigned *>(lsz);
      success = success && fun->instructions.data;
    }
  }
  success = success && readConstants(fun);
  {
    int hasDebug;
    hkbInternal_hks_BytecodeReader_Reader_readInt(&m_reader, hasDebug);
    if (hasDebug)
      success = success && readDebug(&fun->m_debug, parent_name);
  }
  {
    int numChildren = 0;
    success = success && hkbInternal_hks_BytecodeReader_Reader_readInt(&m_reader, numChildren);
    if (success && numChildren > 0) {
      size_t bytes = sizeof(Method *) * numChildren;
      fun->children.data = static_cast<Method **>(
          getMemoryNoHeader(m_state, bytes, ChildAllocation));
      memset(fun->children.data, 0, bytes);
      for (int i = 0; success && i < numChildren; ++i) {
        Method *child = new (m_state) Method;
        fun->children.data[i] = child;
        fun->children.size = i + 1;
        success = success &&
                  readFunction(child, !fun->m_debug ? 0 : fun->m_debug->source);
      }
    }
  }
  --m_ccallDepth;
  return success;
}
} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_BytecodeReader_readFunction

// @f4 0x141a1a6a0  Havok/script/vm/virtualmachine/compiler/BytecodeReader.cpp:900
namespace ns_hkbInternal_hks_BytecodeReader_signalError {
struct BytecodeReader;

struct BytecodeReader
{
    void* m0; // +0x0
    uint8_t pad8[0x68];
    void* m70; // +0x70
    void signalError(void* apArg2);
};

void hkbInternal_hksi_lua_pushfstring(void*, const char*, void*, void*);

void BytecodeReader::signalError(void* msg)
{
    hkbInternal_hksi_lua_pushfstring(m0, "%s: %s in precompiled chunk", m70, msg);
}
}   // namespace ns_hkbInternal_hks_BytecodeReader_signalError

// @f4 0x141a1a6c0  Havok/script/vm/virtualmachine/compiler/BytecodeReader.cpp:336
namespace ns_hkbInternal_hks_BytecodeReader_readConstants {
extern const char str_lightuserdata_constant_without_lightuser[];
extern int hkbInternal_hks_BytecodeReader_Reader_readInt(void *, unsigned &);
namespace hkbInternal {
struct lua_State;
struct HksCompilerSettings {
  char config[24];
  int sharing;
  unsigned m_enableIntLiterals;
};
namespace hks {
class InternString;
enum AllocTypes { ConstantAllocation = 6 };
void *getMemoryNoHeader(lua_State *, size_t, AllocTypes);
struct Object {
  int type;
  union {
    InternString *string;
    size_t userdata;
    int boolean;
    float number;
  } value;
};
struct Method {
  struct DebugInfo {
    char lineData[40];
    InternString *source;
  };
  template <class T> struct Array {
    unsigned size;
    T *data;
  };
  char gcHeader[16];
  unsigned short num_upvals, m_numRegisters;
  unsigned char num_params, m_flags;
  Array<const unsigned> instructions;
  Array<Object> constants;
  Array<Method *> children;
  DebugInfo *m_debug;
};
class BytecodeReader {
  class Reader {
    char streamState[88];
    friend class BytecodeReader;

  protected:
    int readByte(unsigned char &);
    int readNumber(float &);
    int readString(InternString *&);
    int readSize(size_t &);
  };
  lua_State *m_state;
  BytecodeReader *m_next;
  Reader m_reader;
  unsigned m_ccallDepth;
  const char *m_chunkName;
  Method *m_method;
  const HksCompilerSettings *m_compilerSettings;

protected:
  void signalError(const char *);
  int readConstants(Method *);
};

// src: PC_PDB_2019 0x141a1a6c0
int BytecodeReader::readConstants(Method *fun) {
  unsigned count;
  int success;
  {
    unsigned numConsts = 0;
    success = hkbInternal_hks_BytecodeReader_Reader_readInt(&m_reader, numConsts);
    count = numConsts;
  }
  fun->constants.size = count;
  if (success && count) {
    fun->constants.data = static_cast<Object *>(getMemoryNoHeader(
        m_state, size_t(count) * sizeof(Object), ConstantAllocation));
    memset(fun->constants.data, 0,
           size_t(fun->constants.size) * sizeof(Object));
    for (unsigned i = 0; success && i < fun->constants.size; ++i) {
      Object &t = fun->constants.data[i];
      unsigned char oType;
      {
        unsigned char type = 14;
        success = success && m_reader.readByte(type);
        oType = type;
      }
      switch (oType) {
      case 0:
        t.type = 0;
        break;
      case 1: {
        unsigned char value = 0;
        success = success && m_reader.readByte(value);
        t.type = 1;
        t.value.boolean = value;
        break;
      }
      case 2: {
        if (m_compilerSettings->m_enableIntLiterals & 1) {
          size_t uData = 0;
          success = success && m_reader.readSize(uData);
          t.type = 2;
          t.value.userdata = uData;
        } else
          signalError(str_lightuserdata_constant_without_lightuser);
        break;
      }
      case 3: {
        float value = 0;
        success = success && m_reader.readNumber(value);
        t.type = 3;
        t.value.number = value;
        break;
      }
      case 4: {
        InternString *value = 0;
        success = success && m_reader.readString(value);
        t.type = 4;
        t.value.string = value;
        break;
      }
      default:
        signalError("bad constant");
        return 0;
      }
    }
  } else
    fun->constants.data = 0;
  return success;
}
} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_BytecodeReader_readConstants

// @f4 0x141a1a8e0  Havok/script/vm/virtualmachine/compiler/BytecodeReader.cpp:428
namespace ns_hkbInternal_hks_BytecodeReader_readDebug {
extern int hkbInternal_hks_BytecodeReader_Reader_readInt(void *, unsigned &);
namespace hkbInternal {
namespace hks {
class StringTable;
}
struct GlobalState;
struct lua_State {
  char header[16];
  GlobalState *m_global;
};
namespace hks {
class InternString;
enum AllocTypes { DebugInfoAllocation = 37 };
void *getMemoryNoHeader(lua_State *, size_t, AllocTypes);
class StringTable {
public:
  InternString *internPinned(lua_State *, const char *, size_t);
};
} // namespace hks
struct GlobalState {
  char state[0x1a8];
  hks::StringTable m_stringTable;
};
namespace hks {
class Method {
public:
  template <class T> struct Array {
    unsigned size;
    T *data;
  };
  struct LocalInfo {
    InternString *name;
    unsigned start_pc, end_pc;
  };
  struct DebugInfo {
    unsigned line_defined, last_line_defined;
    Array<unsigned> lineInfo;
    Array<InternString *> upvalInfo;
    InternString *source, *name;
    Array<LocalInfo> localInfo;
  };
};
class BytecodeReader {
  class Reader {
    char streamState[88];
    friend class BytecodeReader;

  protected:
    int readString(InternString *&);
    int readVars(char *, size_t, size_t);
    int readWord(unsigned &value) { return hkbInternal_hks_BytecodeReader_Reader_readInt(this, value); }
  };
  lua_State *m_state;
  BytecodeReader *m_next;
  Reader m_reader;

protected:
  int readDebug(Method::DebugInfo **debug, InternString *parent_name);
};
// src: PC_PDB_2019 0x141a1a8e0
int BytecodeReader::readDebug(Method::DebugInfo **debug,
                              InternString *parent_name) {
  int success = 1;
  unsigned numLineInfo;
  {
    unsigned count = 0;
    success = success && m_reader.readWord(count);
    numLineInfo = count;
  }
  unsigned numLocals;
  {
    unsigned count = 0;
    success = success && m_reader.readWord(count);
    numLocals = count;
  }
  unsigned numupvalues;
  {
    unsigned count = 0;
    success = success && m_reader.readWord(count);
    numupvalues = count;
  }
  Method::DebugInfo *info = static_cast<Method::DebugInfo *>(getMemoryNoHeader(
      m_state,
      sizeof(Method::DebugInfo) + sizeof(unsigned) * size_t(numLineInfo) +
          sizeof(Method::LocalInfo) * size_t(numLocals) +
          sizeof(InternString *) * size_t(numupvalues),
      DebugInfoAllocation));
  *debug = info;
  info->localInfo.size = numLocals;
  info->upvalInfo.size = numupvalues;
  info->lineInfo.size = numLineInfo;
  {
    unsigned tempVal = 0;
    success = success && m_reader.readWord(tempVal);
    info->line_defined = tempVal;
    success = success && m_reader.readWord(tempVal);
    info->last_line_defined = tempVal;
  }
  success = success && m_reader.readString(info->source);
  if (success) {
    if (!info->source) {
      if (parent_name)
        info->source = parent_name;
      else
        info->source =
            m_state->m_global->m_stringTable.internPinned(m_state, "=?", 2);
    }
    success = success && m_reader.readString(info->name);
  }
  if (success && numLineInfo) {
    info->lineInfo.data = reinterpret_cast<unsigned *>(info + 1);
    success = success &&
              m_reader.readVars(reinterpret_cast<char *>(info->lineInfo.data),
                                sizeof(unsigned) * info->lineInfo.size,
                                sizeof(unsigned));
  }
  if (success && numLocals) {
    info->localInfo.data = reinterpret_cast<Method::LocalInfo *>(
        reinterpret_cast<unsigned *>(info + 1) + info->lineInfo.size);
    for (unsigned i = 0; success && i < info->localInfo.size; ++i) {
      Method::LocalInfo &local = info->localInfo.data[i];
      success = success && m_reader.readString(local.name) &&
                m_reader.readWord(local.start_pc) &&
                m_reader.readWord(local.end_pc);
    }
  }
  if (success && static_cast<int>(numupvalues) > 0) {
    info->upvalInfo.data = reinterpret_cast<InternString **>(
        reinterpret_cast<Method::LocalInfo *>(
            reinterpret_cast<unsigned *>(info + 1) + info->lineInfo.size) +
        info->localInfo.size);
    for (unsigned i = 0; success && i < info->upvalInfo.size; ++i)
      success = success && m_reader.readString(info->upvalInfo.data[i]);
  }
  return success;
}
} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_BytecodeReader_readDebug

// @f4 0x141a1ab80  Havok/script/vm/virtualmachine/compiler/BytecodeReader.cpp:835
namespace ns_hkbInternal_hks_BytecodeReader_updateStructBytecodes {
namespace hkbInternal {
extern const char str_Malformed_bytecode_stream[];
struct lua_State;
struct HksCompilerSettings;
const void *hksi_lua_topointer(lua_State *, int);
void hksi_lua_pushlstring(lua_State *, const char *, size_t);

namespace hks {
struct HashTable;

struct Method {
  template <class T> struct Array {
    unsigned size;
    T *data;
  };
  char gcHeader[16];
  unsigned short num_upvals, m_numRegisters;
  unsigned char num_params, m_flags;
  Array<const unsigned> instructions;
  Array<void *> constants;
  Array<Method *> children;
};

enum Opcode {
  HKS_OPCODE_NEWSTRUCT = 75,
  HKS_OPCODE_SETSLOTS = 80,
  HKS_OPCODE_SETSLOTMT = 81,
  HKS_OPCODE_CHECKTYPES = 83,
  HKS_OPCODE_CHECKTYPE_D = 89
};

class BytecodeReader {
  lua_State *m_state;
  BytecodeReader *m_next;
  char m_reader[88];
  unsigned m_ccallDepth;
  const char *m_chunkName;
  Method *m_method;
  const HksCompilerSettings *m_compilerSettings;
  char m_formatVersion;
  int m_prototypesDataPlace;

protected:
  int convertLoadedProtoIdToNewId(HashTable *, unsigned, unsigned short &);
  int updateStructBytecodes(Method *fun);
};

// src: PC_PDB_2019 0x141a1ab80
int BytecodeReader::updateStructBytecodes(Method *fun) {
  HashTable *protoData = static_cast<HashTable *>(
      const_cast<void *>(hksi_lua_topointer(m_state, m_prototypesDataPlace)));
  int success = 1;
  for (unsigned *pc = const_cast<unsigned *>(fun->instructions.data);
       success && pc < fun->instructions.data + fun->instructions.size; ++pc) {
    unsigned short newProtoId;
    size_t opcode = static_cast<signed char>(*pc >> 25) & size_t(0x7f);
    if (opcode == HKS_OPCODE_NEWSTRUCT || opcode == HKS_OPCODE_SETSLOTS) {
      unsigned *payload;
      if (pc + 1 < fun->instructions.data + fun->instructions.size) {
        payload = pc + 1;
      } else {
        hksi_lua_pushlstring(m_state, str_Malformed_bytecode_stream, 25);
        success = 0;
        payload = 0;
      }
      newProtoId = 0;
      if (success && convertLoadedProtoIdToNewId(
                         protoData, (*payload >> 8) & 0x1ffff, newProtoId)) {
        success = 1;
        *payload &= ~0x1ffff00u;
        *payload |= (size_t(newProtoId) << 8) & 0x1ffff00;
      } else
        success = 0;
    } else if (opcode == HKS_OPCODE_SETSLOTMT) {
      if (((*pc >> 21) & 15) != 12)
        continue;
      unsigned *payload;
      if (pc + 1 < fun->instructions.data + fun->instructions.size) {
        payload = pc + 1;
      } else {
        hksi_lua_pushlstring(m_state, str_Malformed_bytecode_stream, 25);
        success = 0;
        payload = 0;
      }
      newProtoId = 0;
      if (success && convertLoadedProtoIdToNewId(
                         protoData, (*payload >> 8) & 0x1ffff, newProtoId)) {
        success = 1;
        *payload &= ~0x1ffff00u;
        *payload |= (size_t(newProtoId) << 8) & 0x1ffff00;
      } else
        success = 0;
    } else if (opcode == HKS_OPCODE_CHECKTYPES ||
               opcode == HKS_OPCODE_CHECKTYPE_D) {
      newProtoId = 0;
      if (success && convertLoadedProtoIdToNewId(
                         protoData, (*pc >> 8) & 0x1ffff, newProtoId)) {
        success = 1;
        *pc &= ~0x1ffff00u;
        *pc |= (size_t(newProtoId) << 8) & 0x1ffff00;
      } else
        success = 0;
    }
  }
  for (size_t i = 0; i < fun->children.size; ++i)
    success = success && updateStructBytecodes(fun->children.data[i]);
  return success;
}
} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_BytecodeReader_updateStructBytecodes

// @f4 0x141a1ad60  Havok/script/vm/virtualmachine/compiler/BytecodeReader.cpp:817
namespace ns_hkbInternal_hks_BytecodeReader_convertLoadedProtoIdToNewId {
namespace hkbInternal
{
	struct HksObject
	{
		unsigned int t;
		unsigned int pad;
		union { void* ptr; unsigned __int64 native; } v;
	};

	extern const char str_Malformed_opcode_stream_not_all_referenc[];  // error message

	namespace hks
	{
		struct HashTable
		{
			HksObject getValue(const HksObject* key) const;
		};

		class BytecodeReader
		{
		public:
			int convertLoadedProtoIdToNewId(HashTable* protoData, unsigned int loadedId, unsigned short& newId);
		protected:
			void signalError(const char* msg);
		};

		// src: PC_PDB_2019 0x141a1ad60
		int BytecodeReader::convertLoadedProtoIdToNewId(HashTable* protoData, unsigned int loadedId, unsigned short& newId)
		{
			HksObject key;
			key.v.native = loadedId;
			key.t = 2;
			HksObject value = protoData->getValue(&key);
			if ((value.t & 0xF) != 2) {
				signalError(str_Malformed_opcode_stream_not_all_referenc);
				return 0;
			}
			newId = static_cast<unsigned short>(value.v.native);
			return 1;
		}
	}
}
}   // namespace ns_hkbInternal_hks_BytecodeReader_convertLoadedProtoIdToNewId

// @f4 0x141a1ade0  Havok/script/vm/virtualmachine/compiler/BytecodeReader.cpp:46
namespace ns_hkbInternal_hks_BytecodeReader_Reader_ctor {
// addr: 0x141a1ade0
// src: reasoned from class layout in this build

struct Reader
{
    void* m00;          // 00
    void* m08;          // 08
    void* m10;          // 10
    void* m18;          // 18
    uint64_t m20;       // 20
    void* m28;          // 28
    uint32_t m30;       // 30
    char pad34[4];      // 34
    uint32_t m38;       // 38
    char pad3c[4];      // 3c
    uint64_t m40;       // 40
    uint64_t m48;       // 48
    uint64_t m50;       // 50
};

Reader* hkbInternal_hks_BytecodeReader_Reader_ctor(Reader* self, void* s, void* reader, void* readerData, void* lastFetchedData, uint64_t lastFetchedSize)
{
    self->m00 = 0;
    self->m08 = s;
    self->m10 = reader;
    self->m18 = readerData;
    self->m20 = lastFetchedSize;
    self->m28 = lastFetchedData;
    self->m30 = 0;
    self->m38 = 0;
    self->m40 = 0;
    self->m48 = 0;
    self->m50 = 0;
    return self;
}
}   // namespace ns_hkbInternal_hks_BytecodeReader_Reader_ctor

// @f4 0x141a1ae30  Havok/script/vm/virtualmachine/compiler/BytecodeReader.cpp:50
extern void hkbInternal_hks_MemoryManager_release(uint64_t, uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_BytecodeReader_Reader_dtor(int64_t self)
{
  if (*(int64_t *)(self + 0x40) == 0) {
    return;
  }
  hkbInternal_hks_MemoryManager_release((uint64_t)(*(uint64_t *)(*(int64_t *)(self + 8) + 0x10)), (uint64_t)(*(int64_t *)(self + 0x40)), (uint64_t)(*(uint64_t *)(self + 0x48)), (uint64_t)(0xc));
  return;
}

// @f4 0x141a1ae60  Havok/script/vm/virtualmachine/compiler/BytecodeReader.cpp:170
namespace ns_hkbInternal_hks_BytecodeReader_Reader_readVars {
namespace hkbInternal { namespace hks {

class BytecodeReader
{
public:
    class Reader
    {
    protected:
        enum StreamState { };

        int readVars(char* destination, unsigned __int64 byteCount, unsigned __int64 varSize);
        template <int N>
        int readBytes(char* destination, unsigned __int64 byteCount);
        void signalError(const char* message);

        BytecodeReader* m_owner;                    // +0
        void*           m_state;                    // +8
        void*           m_reader;                   // +16
        void*           m_readerData;               // +24
        unsigned __int64 m_bytesRemaining;          // +32
        const char*     m_bufferPos;                // +40
        StreamState     m_streamState;              // +48
        int             m_endianSwap;               // +52
        unsigned int    m_sizeTSize;                // +56
        char*           m_stringbuffer;             // +64
        unsigned __int64 m_stringbuffersize;        // +72
        unsigned __int64 m_offset;                  // +80
    };
};

}}

extern const char str_bad_size[];

// src: PC_PDB_2019 0x141a1ae60
int hkbInternal::hks::BytecodeReader::Reader::readVars(char* destination, unsigned __int64 byteCount, unsigned __int64 varSize)
{
    int result = 0;

    if (readBytes<1>(destination, byteCount)) {
        if (m_endianSwap != 0) {
            uint8_t* p = reinterpret_cast<uint8_t*>(destination);

            switch (varSize) {
            case 1:
                result = 1;
                break;
            case 2:
                if (byteCount != 0) {
                    unsigned __int64 count = (byteCount - 1) / 2 + 1;
                    do {
                        uint8_t tmp = p[0];
                        p[0] = p[1];
                        p[1] = tmp;
                        p += 2;
                    } while (--count);
                }
                result = 1;
                break;
            case 4:
                if (byteCount != 0) {
                    uint8_t* q = p + 1;
                    unsigned __int64 count = (byteCount - 1) / 4 + 1;
                    do {
                        uint8_t tmp = q[-1];
                        q[-1] = q[2];
                        q[2] = tmp;
                        tmp = q[0];
                        q[0] = q[1];
                        q[1] = tmp;
                        q += 4;
                    } while (--count);
                }
                result = 1;
                break;
            case 8:
                if (byteCount != 0) {
                    uint8_t* q = p + 1;
                    byteCount = (byteCount - 1) / 8 + 1;
                    do {
                        uint8_t tmp = q[-1];
                        q[-1] = q[6];
                        q[6] = tmp;
                        tmp = q[0];
                        q[0] = q[5];
                        q[5] = tmp;
                        tmp = q[1];
                        q[1] = q[4];
                        q[4] = tmp;
                        tmp = q[2];
                        q[2] = q[3];
                        q[3] = tmp;
                        q += 8;
                    } while (--byteCount);
                }
                result = 1;
                break;
            default:
                signalError(str_bad_size);
                result = 0;
                break;
            }
        } else {
            result = 1;
        }
    }

    return result;
}
}   // namespace ns_hkbInternal_hks_BytecodeReader_Reader_readVars

// @f4 0x141a1afc0  Havok/script/vm/virtualmachine/compiler/BytecodeReader.cpp:226
void hkbInternal_hks_BytecodeReader_Reader_readVars(void*, void*, int, int);

void hkbInternal_hks_BytecodeReader_Reader_readInt(void* apArg1, void* apArg2)
{
    hkbInternal_hks_BytecodeReader_Reader_readVars(apArg1, apArg2, 4, 4);
}

// @f4 0x141a1afe0  Havok/script/vm/virtualmachine/compiler/BytecodeReader.cpp:236
void hkbInternal_hks_BytecodeReader_Reader_readVars(void*, void*, int, int);

void hkbInternal_hks_BytecodeReader_Reader_readUint64(void* apArg1, void* apArg2)
{
    hkbInternal_hks_BytecodeReader_Reader_readVars(apArg1, apArg2, 8, 8);
}

// @f4 0x141a1b000  Havok/script/vm/virtualmachine/compiler/BytecodeReader.cpp:246
namespace ns_hkbInternal_hks_BytecodeReader_Reader_readSize {
struct Reader
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t size;
    uint32_t readSize(uint64_t* output);
};

uint32_t hkbInternal_hks_BytecodeReader_Reader_readVars(Reader* state, void* value, uint64_t length, uint64_t capacity);

uint32_t Reader::readSize(uint64_t* destination)
{
    uint32_t size = this->size;

    if (size == 4)
    {
        uint32_t t;
        uint32_t result = hkbInternal_hks_BytecodeReader_Reader_readVars(this, &t, 4, 4);
        *destination = t;
        return result;
    }
    else
    {
        uint64_t t;
        uint32_t result = hkbInternal_hks_BytecodeReader_Reader_readVars(this, &t, size, size);
        *destination = t;
        return result;
    }
}
}   // namespace ns_hkbInternal_hks_BytecodeReader_Reader_readSize

// @f4 0x141a1b060  Havok/script/vm/virtualmachine/compiler/BytecodeReader.cpp:231
void hkbInternal_hks_BytecodeReader_Reader_readVars(void*, void*, int, int);

void hkbInternal_hks_BytecodeReader_Reader_readNumber(void* apArg1, void* apArg2)
{
    hkbInternal_hks_BytecodeReader_Reader_readVars(apArg1, apArg2, 4, 4);
}

// @f4 0x141a1b080  Havok/script/vm/virtualmachine/compiler/BytecodeReader.cpp:264
void hkbInternal_hks_MemoryManager_release(__int64, __int64, __int64, int);
__int64 hkbInternal_hks_StringTable_internPinned(__int64, __int64, __int64, __int64);
int hkbInternal_hks_BytecodeReader_Reader_readSize(__int64, __int64);
__int64 hkbInternal_hks_getMemoryNoHeader(__int64, __int64, int);
int hkbInternal_hks_BytecodeReader_Reader_readBytes_1(__int64, __int64, __int64);

int hkbInternal_hks_BytecodeReader_Reader_readString(__int64 obj, __int64 obj2)
{
    unsigned int value;
    __int64 value2;
    __int64 value3;
    unsigned int value4;
    unsigned int result;
    __int64 value5;
    __int64 value6;
    __int64 value7;
    __int64 value8;
    __int64 ptr;
    __int64 value9;
    __int64 value10;
    __int64 value11;
    value = hkbInternal_hks_BytecodeReader_Reader_readSize(obj, (__int64)&value3);
    value2 = value3;
    value4 = value;
    if (value != 0) {
        if (value2 == 0) {
            result = (unsigned int)value2 + 1;
            *(__int64*)obj2 = 0;
            return result;
        }
    }
    value5 = *(__int64*)(obj + 0x48);
    if ((unsigned __int64)value2 > (unsigned __int64)value5) {
        value6 = *(__int64*)(obj + 0x40);
        if (value6 != 0) {
            hkbInternal_hks_MemoryManager_release(*(__int64*)((char*)*(__int64*)(obj + 8) + 0x10), value6, value5, hkbInternal::hks::Alloc_ByteCodeReader_Data);
        }
        value7 = *(__int64*)(obj + 8);
        value8 = value2 + 16;
        *(__int64*)(obj + 0x48) = value8;
        *(__int64*)(obj + 0x40) = hkbInternal_hks_getMemoryNoHeader(value7, value8, hkbInternal::hks::Alloc_ByteCodeReader_Data);
    }
    if (value4 != 0) {
        if ((unsigned int)hkbInternal_hks_BytecodeReader_Reader_readBytes_1(obj, *(__int64*)(obj + 0x40), value2) != 0) {
            ptr = *(__int64*)(obj + 8);
            value9 = *(__int64*)(obj + 0x40);
            value10 = value2 + -1;
            value11 = *(__int64*)(ptr + 0x10);
            value4 = 1;
            *(__int64*)obj2 = hkbInternal_hks_StringTable_internPinned(value11 + 424, ptr, value9, value10);
            goto done;
        }
        value4 = 0;
    }
    done:
    result = value4;
    return result;
}

// @f4 0x141a1b160  Havok/script/vm/virtualmachine/compiler/BytecodeReader.cpp:241
void hkbInternal_hks_BytecodeReader_Reader_readVars(void*, void*, int, int);

void hkbInternal_hks_BytecodeReader_Reader_readByte(void* apArg1, void* apArg2)
{
    hkbInternal_hks_BytecodeReader_Reader_readVars(apArg1, apArg2, 1, 1);
}

// @f4 0x141a1b180  Havok/script/vm/virtualmachine/compiler/BytecodeReader.cpp:58
namespace ns_hkbInternal_hks_BytecodeReader_Reader_getNextReadPos {
struct Reader;

struct Reader
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
    void* m28; // +0x28
    int m30; // +0x30
    void* getNextReadPos();
};

void hkbInternal_hks_BytecodeReader_Reader_getMore(Reader*);
void hkbInternal_hks_BytecodeReader_Reader_signalError(Reader*, const char*);

void* Reader::getNextReadPos()
{
    if (m20 > 0)
    {
        return m28;
    }
    hkbInternal_hks_BytecodeReader_Reader_getMore(this);
    if (m30 == 1)
    {
        hkbInternal_hks_BytecodeReader_Reader_signalError(this, "unexpected end");
        return 0;
    }
    return m28;
}
}   // namespace ns_hkbInternal_hks_BytecodeReader_Reader_getNextReadPos

// @f4 0x141a1b1d0  Havok/script/vm/virtualmachine/compiler/BytecodeReader.cpp:158
namespace ns_hkbInternal_hks_BytecodeReader_Reader_readAlignmentBytes {
// src: PC_PDB_2019 0x141a1b1d0
// hkbInternal::hks::BytecodeReader::Reader::readAlignmentBytes

extern "C" int hkbInternal_hks_BytecodeReader_Reader_readBytes_1(void* self, char* data, unsigned __int64 size);

namespace hkbInternal { namespace hks {

class BytecodeReader
{
public:
    class Reader
    {
    public:
        void readAlignmentBytes();

    private:
        unsigned char m_state[0x50];    // 0x00
        unsigned __int64 m_offset;      // 0x50
    };
};

} } // namespace hkbInternal::hks

void hkbInternal::hks::BytecodeReader::Reader::readAlignmentBytes()
{
    char checkPadding[4];
    hkbInternal_hks_BytecodeReader_Reader_readBytes_1(this, checkPadding, ((m_offset + 3) & ~static_cast<unsigned __int64>(3)) - m_offset);
}
}   // namespace ns_hkbInternal_hks_BytecodeReader_Reader_readAlignmentBytes

// @f4 0x141a1b200  Havok/script/vm/virtualmachine/compiler/BytecodeReader.cpp:134
namespace ns_hkbInternal_hks_BytecodeReader_Reader_getMore {
struct Reader
{
    uint64_t m_owner;
    void* m_state;
    void* (*load)(void* context, void* arg, void** out);
    void* m_readerData;
    uint64_t m_bytesRemaining;
    uint64_t m_bufferPos;
    uint32_t m_streamState;
    void getMore();
};

void Reader::getMore()
{
    void* size;
    void* result = load(m_state, m_readerData, &size);
    if (result != 0 && size != 0)
    {
        m_bytesRemaining = (uint64_t)size;
        m_bufferPos = (uint64_t)result;
    }
    else
    {
        m_streamState = 1;
    }
}
}   // namespace ns_hkbInternal_hks_BytecodeReader_Reader_getMore

// @f4 0x141a1b250  Havok/script/vm/virtualmachine/compiler/BytecodeReader.cpp:153
namespace ns_hkbInternal_hks_BytecodeReader_Reader_signalError {
struct Reader;

struct Reader
{
    void* m_owner; // +0x0
    void signalError();
};

void hkbInternal_hks_BytecodeReader_signalError(void*);

void Reader::signalError()
{
    hkbInternal_hks_BytecodeReader_signalError(m_owner);
}
}   // namespace ns_hkbInternal_hks_BytecodeReader_Reader_signalError

// @f4 0x141a1b260  Havok/script/vm/virtualmachine/compiler/BytecodeReader.cpp:910
namespace ns_hkbInternal_hks_LookaheadReader_ctor {
struct LookaheadReader
{
    void* unk00;
    void* unk08;
    void* unk10;
    uint32_t unk18;
    uint32_t unk1c;
    void* unk20;
    uint8_t unk28;
};

typedef void* (*Callback)(void* a, void* b, void* out);

LookaheadReader* hkbInternal_hks_LookaheadReader_ctor(LookaheadReader* self, void* s, void* readerFunction, void* userData)
{
    self->unk08 = readerFunction;
    self->unk00 = s;
    self->unk10 = userData;
    self->unk18 = 1;
    Callback callback = (Callback)readerFunction;
    self->unk20 = callback(s, userData, &self->unk28);
    return self;
}
}   // namespace ns_hkbInternal_hks_LookaheadReader_ctor

// @f4 0x141a1b2b0  Havok/script/vm/virtualmachine/compiler/BytecodeReader.cpp:917
namespace ns_hkbInternal_hks_LookaheadReader_reader {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace hkbInternal {
struct lua_State;
namespace hks {
class LookaheadReader
{
public:
    lua_State* const m_state;
    const char* (* const m_reader)(lua_State*, void*, unsigned __int64*);
    void* const m_userData;
    int m_read;
    const char* m_lastReadData;
    unsigned __int64 m_lastReadSize;
};
}
}

const char* hkbInternal_hks_LookaheadReader_reader(hkbInternal::lua_State* s, void* userData, unsigned __int64* size)
{
    hkbInternal::hks::LookaheadReader* reader = static_cast<hkbInternal::hks::LookaheadReader*>(userData);
    if (reader->m_read == 0)
    {
        reader->m_lastReadData = reader->m_reader(reader->m_state, reader->m_userData, &reader->m_lastReadSize);
    }
    *size = reader->m_lastReadSize;
    const char* data = reader->m_lastReadData;
    reader->m_read = 0;
    return data;
}
}   // namespace ns_hkbInternal_hks_LookaheadReader_reader

// @f4 0x141a1b300  Havok/script/vm/virtualmachine/compiler/BytecodeReader.cpp:934
namespace ns_hkbInternal_hks_LookaheadReader_hasNextByte {
struct LookaheadReader;

struct LookaheadReader
{
    uint8_t pad0[0x20];
    void* m_lastReadData; // +0x20
    void* m_lastReadSize; // +0x28
    int hasNextByte();
};


int LookaheadReader::hasNextByte()
{
    if (m_lastReadData != 0)
    {
        if (m_lastReadSize > 0)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace ns_hkbInternal_hks_LookaheadReader_hasNextByte

// @f4 0x141a1b320  Havok/script/vm/virtualmachine/compiler/BytecodeReader.cpp:939
namespace ns_hkbInternal_hks_LookaheadReader_peekNextByte {
struct LookaheadReader;
struct Object2;

struct LookaheadReader
{
    uint8_t pad0[0x20];
    Object2* m_lastReadData; // +0x20
    int peekNextByte();
};

struct Object2
{
    unsigned char m0; // +0x0
};


int LookaheadReader::peekNextByte()
{
    return m_lastReadData->m0;
}
}   // namespace ns_hkbInternal_hks_LookaheadReader_peekNextByte

// @f4 0x141a1b330  Havok/script/vm/virtualmachine/memoryutils.cpp:26
namespace ns_hkbInternal_hks_OutOfMemoryError {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace hkbInternal {
struct HksObject
{
    void* t; // type tag (unsigned int) and padding
    void* v;
};

namespace hks {
struct HksGlobal
{
    uint8_t pad0[0x58];
    unsigned char m_collector; // GarbageCollector
    uint8_t pad59[0x2ff];
    HksObject staticStringEntry; // an entry of m_staticStringCache
};

struct ApiStack
{
    HksObject* top;
};
}

struct lua_State
{
    uint8_t pad0[0x10];
    hks::HksGlobal* m_global;
    uint8_t pad18[0x30];
    hks::ApiStack m_apistack;
};
}

void hkbInternal_hksi_hks_error(void*, unsigned int, void*);
void hkbInternal_hks_GarbageCollector_clearValue(void*);

namespace hkbInternal {
namespace hks {
// src: PC_PDB_2019 0x141a1b330
int OutOfMemoryError(lua_State* s, unsigned __int64 request)
{
    hkbInternal_hks_GarbageCollector_clearValue(&s->m_global->m_collector);
    HksObject* top = s->m_apistack.top;
    HksGlobal* global = s->m_global;
    s->m_apistack.top->t = s->m_global->staticStringEntry.t;
    top->v = global->staticStringEntry.v;
    s->m_apistack.top = top + 1;
    hkbInternal_hksi_hks_error(s, 0xffffff38, global);
    return 0;
}
}
}
}   // namespace ns_hkbInternal_hks_OutOfMemoryError

// @f4 0x141a1b390  Havok/script/vm/virtualmachine/memoryutils.cpp:172
void hkbInternal_hks_getMemoryGeneric_hkbInternal_hks_getMemoryAllocator_1();

void hkbInternal_hks_getMemory(void)
{
    hkbInternal_hks_getMemoryGeneric_hkbInternal_hks_getMemoryAllocator_1();
    return;
}

// @f4 0x141a1b3a0  Havok/script/vm/virtualmachine/memoryutils.cpp:164
void hkbInternal_hks_getMemoryGeneric_getMemoryNoHeaderAllocator_1();

void hkbInternal_hks_getMemoryNoHeader(void)
{
    hkbInternal_hks_getMemoryGeneric_getMemoryNoHeaderAllocator_1();
    return;
}

// @f4 0x141a1b3b0  Havok/script/vm/virtualmachine/memoryutils.cpp:156
void hkbInternal_hks_getMemoryGeneric_getMemoryNoSweepAllocator();

void hkbInternal_hks_getMemoryNoSweep(void)
{
    hkbInternal_hks_getMemoryGeneric_getMemoryNoSweepAllocator();
    return;
}

// @f4 0x141a1b3c0  Havok/script/vm/virtualmachine/memoryutils.cpp:177
void hkbInternal_hks_getMemoryGeneric_getMemoryNoHeaderAllocator_0();

void hkbInternal_hks_tryGetMemoryNoHeader(void)
{
    hkbInternal_hks_getMemoryGeneric_getMemoryNoHeaderAllocator_0();
    return;
}

// @f4 0x141a1b3d0  Havok/script/vm/virtualmachine/memoryutils.cpp:38
__int64 hkbInternal_hks_MemoryManager_allocate(__int64, __int64, int);
__int64 hkbInternal_hks_MemoryManager_allocateNoHeader(__int64, __int64, int);
void hkbInternal_hks_MemoryManager_release(__int64, __int64, __int64, int);
__int64 hkbInternal_hks_GarbageCollector_checkStep(__int64, __int64, int);
void hkbInternal_hks_GarbageCollector_stepNonIncremental(__int64, __int64, int);
void hkbInternal_hks_OutOfMemoryError(__int64, __int64);
void memset_2(__int64, int, __int64);

void hkbInternal_hks_getTableMemory(__int64 obj, __int64 value, __int64 value2, __int64 value3, __int64 obj2)
{
    __int64 value4;
    __int64 value5;
    __int64 value6;
    __int64 value7;
    __int64 value8;
    unsigned int index;
    __int64 allocate;
    unsigned int value10;
    __int64 allocateNoHeader;
    __int64 allocateNoHeader2;
    __int64 value13;
    __int64 value14;
    __int64 value15;
    value4 = *(__int64*)(obj + 0x10);
    value5 = value + value2 + value3;
    value6 = value4 + 88;
    value7 = value5;
    hkbInternal_hks_GarbageCollector_checkStep(value6, obj, 3);
    value8 = 0;
    again:
    index = (unsigned int)value8;
    again2:
    allocate = hkbInternal_hks_MemoryManager_allocate(value4, value, ::hkbInternal::hks::Alloc_Table_Hdr);
    *(__int64*)obj2 = allocate;
    value10 = (unsigned int)(unsigned char)(allocate != 0) & 1;
    if (value2 != 0) {
        allocateNoHeader = hkbInternal_hks_MemoryManager_allocateNoHeader(value4, value2, ::hkbInternal::hks::Alloc_Table_Hash);
        *(__int64*)(obj2 + 8) = allocateNoHeader;
        value10 &= (unsigned char)(allocateNoHeader != 0);
    }
    if (value3 != 0) {
        allocateNoHeader2 = hkbInternal_hks_MemoryManager_allocateNoHeader(value4, value3, ::hkbInternal::hks::Alloc_Table_Array);
        *(__int64*)(obj2 + 0x10) = allocateNoHeader2;
        value10 &= (unsigned char)(allocateNoHeader2 != 0);
    }
    if (value10 == 0) {
        value13 = *(__int64*)obj2;
        if (value13 != 0) {
            memset_2(value13 + 16, 0, value + -16);
            *(__int64*)*(__int64*)obj2 &= (__int64)-2;
            value8 = 0;
            *(__int64*)obj2 = value8;
        } else {
            value8 = 0;
        }
        value14 = *(__int64*)(obj2 + 8);
        if (value14 != 0) {
            hkbInternal_hks_MemoryManager_release(*(__int64*)(obj + 0x10), value14, value2, ::hkbInternal::hks::Alloc_Table_Hash);
            *(__int64*)(obj2 + 8) = value8;
        }
        value15 = *(__int64*)(obj2 + 0x10);
        if (value15 != 0) {
            hkbInternal_hks_MemoryManager_release(*(__int64*)(obj + 0x10), value15, value3, ::hkbInternal::hks::Alloc_Table_Array);
            *(__int64*)(obj2 + 0x10) = value8;
        }
        hkbInternal_hks_GarbageCollector_stepNonIncremental(*(__int64*)(obj + 0x10) + 88, obj, ::hkbInternal::hks::GC_CALL_EMERGENCY);
        ++index;
        if ((int)index < 3) goto again2;
        hkbInternal_hks_OutOfMemoryError(obj, value7);
        goto again;
    }
}

// @f4 0x141a1b560  Havok/script/vm/virtualmachine/kstable/table.cpp:1580
namespace ns_hkbInternal_hks_HashTable_Create {
// src: PC_PDB_2019 0x141a1b560

extern "C" const unsigned char s_log_2[];

namespace hkbInternal {

struct HksObject {
    uint64_t m_raw[2];
};

namespace hks {
struct ChunkHeader {
    uint64_t m_header[2];
};
struct HksGlobal {
    char m_pad[0x1c4];
    unsigned int m_tableVersion;
};
struct Metatable;
}

struct lua_State : hks::ChunkHeader {
    hks::HksGlobal* m_global;
};

namespace hks {

class HashTable : ChunkHeader {
public:
    class Node {
    public:
        HksObject m_key;
        HksObject m_value;
    };

    Metatable* m_meta;
    unsigned int m_version;
    unsigned int m_mask;
    Node* m_hashPart;
    HksObject* m_arrayPart;
    unsigned int m_arraySize;
    Node* m_freeNode;
    Node* m_lastNode;

    static HashTable* Create(lua_State* s, unsigned int arraySize, unsigned int hashSize);
    static uint64_t getHashPartBytes(unsigned int hashSize);

protected:
    Node* hashPartAllocationToNodes(void* allocation) const;
};

void getTableMemory(lua_State* s, uint64_t tableBytes, uint64_t hashPartBytes,
                    uint64_t arrayPartBytes, void** allocations);

HashTable* HashTable::Create(lua_State* s, unsigned int arraySize, unsigned int hashSize)
{
    unsigned int nodeCount;
    if (hashSize != 0) {
        unsigned int v = hashSize - 1;
        unsigned int lg = 0;
        while (v >= 0x100) {
            v >>= 8;
            lg += 8;
        }
        nodeCount = 1u << (s_log_2[v] + lg);
    } else {
        nodeCount = 0;
    }

    uint64_t hashPartBytes = getHashPartBytes(nodeCount);
    unsigned int arrayPartBytes = arraySize << 4;

    void* allocations[3] = { 0 };
    getTableMemory(s, 0x48, hashPartBytes, arrayPartBytes, allocations);

    HashTable* __restrict t = (HashTable*)allocations[0];
    memset(&t->m_meta, 0, 0x38);

    s->m_global->m_tableVersion += 2;
    t->m_version = s->m_global->m_tableVersion << 4;
    t->m_mask = nodeCount - 1;

    void* hashAllocation = allocations[1];
    if (hashAllocation) {
        memset(hashAllocation, 0, (size_t)hashPartBytes);
        t->m_hashPart = t->hashPartAllocationToNodes(hashAllocation);
        t->m_freeNode = t->m_hashPart + (t->m_mask + 1);
    } else {
        t->m_hashPart = 0;
        t->m_freeNode = 0;
    }

    HksObject* arrayPart = (HksObject*)allocations[2];
    t->m_lastNode = 0;
    t->m_arrayPart = arrayPart;
    if (arrayPart && arrayPartBytes)
        memset(arrayPart, 0, arrayPartBytes);

    t->m_arraySize = arraySize;
    return t;
}

}
}
}   // namespace ns_hkbInternal_hks_HashTable_Create

// @f4 0x141a1b6f0  Havok/script/vm/virtualmachine/kstable/table.cpp:440
namespace ns_hkbInternal_hks_HashTable_insert {
namespace hkbInternal {

struct HksValue {
    unsigned __int64 m_bits;
};

struct HksObject {
    unsigned int t;
    HksValue v;
};

namespace hks {

class GenericChunkHeader { public:
    unsigned __int64 m_reserved[2];
};

struct ChunkHeader : GenericChunkHeader {
};

struct GarbageCollector {
    unsigned __int64 m_reserved[12];
    unsigned int m_phase;

    void writeBarrier(GenericChunkHeader const* parent, HksObject const* child);
};

struct HksGlobal {
    unsigned __int64 m_reserved[11];
    GarbageCollector m_gc;
};

struct HashTable;

} // namespace hks

struct lua_State {
    hks::ChunkHeader m_chunkHeader;
    hks::HksGlobal* m_global;
    unsigned __int64 m_reserved[25];
};

int hksi_luaL_error(lua_State* s, char const* message, ...);

namespace hks {

struct HashTable : ChunkHeader {
    class Node { public:
        HksObject m_key;
        HksObject m_value;
    };

    void* m_meta;
    unsigned int m_version;
    unsigned int m_mask;
    Node* m_hashPart;
    HksObject* m_arrayPart;
    unsigned int m_arraySize;
    unsigned int m_reserved;
    Node* m_freeNode;
    Node* m_lastNode;

protected:
    Node* findKeyPosition(HksObject const* key) const;
    Node* insertNewKey(lua_State* s, HksObject const* key, HksObject const* value, int& newArrayIndex);

private:
    void insert(lua_State* s, HksObject const* key, HksObject const* value);
};

} // namespace hks
} // namespace hkbInternal

inline bool isNilValue(hkbInternal::HksObject o) { return (o.t & 0xfu) == 0; }

// src: PC_PDB_2019 0x141a1b6f0
void hkbInternal::hks::HashTable::insert(hkbInternal::lua_State* s,
                                         hkbInternal::HksObject const* key,
                                         hkbInternal::HksObject const* value)
{
    if ((key->t & 0xfu) == 0) {
        hkbInternal::hksi_luaL_error(s, "table index is nil");
    }

    Node* node = findKeyPosition(key);
    if (node) {
        if (isNilValue(node->m_value)) {
            hkbInternal::hks::GarbageCollector* gc = &s->m_global->m_gc;
            if (gc->m_phase == 1) {
                gc->writeBarrier(this, key);
            }
        }
        HksObject const newValue = *value;
        node->m_value = newValue;
        unsigned int const v = m_version;
        m_version = (((v << 2) ^ v) & 0xffffffc0u) << 25 | ((v >> 1) & 0x7ffffff0u);
    } else {
        int newArrayIndex;
        node = insertNewKey(s, key, value, newArrayIndex);
        if (!node) {
            m_arrayPart[(unsigned int)newArrayIndex] = *value;
        } else {
            hkbInternal::hks::GarbageCollector* gc = &s->m_global->m_gc;
            if (gc->m_phase == 1) {
                gc->writeBarrier(this, key);
            }
            HksObject const newValue = *value;
            node->m_value = newValue;
        }
    }
}
}   // namespace ns_hkbInternal_hks_HashTable_insert

// @f4 0x141a1b810  Havok/script/vm/virtualmachine/kstable/table.cpp:358
namespace ns_hkbInternal_hks_HashTable_insertString {
// The script engine's interned-string hash table.

namespace hkbInternal
{
    union HksValue
    {
        void* p;
        __int64 i;
        double n;
    };

    struct HksObject
    {
        unsigned int t;  // 0x00 value type
        HksValue v;      // 0x08 value
    };

    enum HksObjectType
    {
        HKS_OBJECT_STRING = 4
    };

    struct lua_State;

    namespace hks
    {
        class GenericChunkHeader
        {
        public:
            void* m_memBlock;  // 0x00
        };

        struct ChunkHeader : GenericChunkHeader
        {
            void* m_allocator;  // 0x08
        };

        class Metatable;

        class InternString : public GenericChunkHeader
        {
        public:
            unsigned __int64 m_lengthbits;  // 0x08
            unsigned int m_hash;            // 0x10
            char m_data[30];                // 0x14
        };

        class GarbageCollector
        {
        public:
            void writeBarrier(GenericChunkHeader const* chunk, HksObject const* obj);
            unsigned char m_unused[0x60];
            int m_state;  // 0x60
        };

        struct HksGlobal
        {
            unsigned char m_unused[0x58];
            GarbageCollector m_gc;  // 0x58
        };
    }

    struct lua_State : hks::ChunkHeader
    {
        hks::HksGlobal* m_global;  // 0x10
    };

    namespace hks
    {
        class HashTable : public ChunkHeader
        {
        public:
            class Node
            {
            public:
                Node* m_next;           // 0x00
                InternString* m_key;    // 0x08
                HksObject m_value;      // 0x10
            };

            void insertString(lua_State* s, InternString* key, HksObject const* value);

            // True while the slot holds no value yet.
            static bool isEmptyObject(HksObject obj)
            {
                return (obj.t & 0x0F) == 0;
            }

            // Tells the collector about a reference the table now holds.
            static void writeBarrierFor(lua_State* s, HashTable* table, HksObject const* obj)
            {
                GarbageCollector& gc = s->m_global->m_gc;
                if (gc.m_state == 1)
                    gc.writeBarrier(table, obj);
            }

        protected:
            Node* findKeyStringPosition(InternString* const key) const;
            Node* insertNewKey(lua_State* s, HksObject const* key, HksObject const* value, int& newArrayIndex);

        public:
            Metatable* m_meta;         // 0x10
            unsigned int m_version;    // 0x18
            unsigned int m_mask;       // 0x1C
            Node* m_hashPart;          // 0x20
            HksObject* m_arrayPart;    // 0x28
            unsigned int m_arraySize;  // 0x30
            Node* m_freeNode;          // 0x38
            Node* m_lastNode;          // 0x40
        };

        // src: PC_PDB_2019 0x141a1b810
        void HashTable::insertString(lua_State* s, InternString* key, HksObject const* value)
        {
            int newArrayIndex;
            HksObject objKey;

            Node* node = findKeyStringPosition(key);
            if (node != 0)
            {
                if (isEmptyObject(node->m_value))
                {
                    HksObject keyObj;
                    keyObj.v.p = key;
                    keyObj.t = HKS_OBJECT_STRING;
                    writeBarrierFor(s, this, &keyObj);
                }
            }
            else
            {
                objKey.v.p = key;
                objKey.t = HKS_OBJECT_STRING;
                node = insertNewKey(s, &objKey, value, newArrayIndex);
                writeBarrierFor(s, this, &objKey);

                HksObject objValue = *value;
                node->m_value = objValue;
                writeBarrierFor(s, this, value);
                return;
            }

            HksObject objValue = *value;
            node->m_value = objValue;
            writeBarrierFor(s, this, value);

            unsigned int version = m_version;
            m_version = ((((version << 2) ^ version) & 0xFFFFFFC0u) << 25) | ((version >> 1) & 0x7FFFFFF0u);
        }
    }
}
}   // namespace ns_hkbInternal_hks_HashTable_insertString

// @f4 0x141a1ba10  Havok/script/vm/virtualmachine/kstable/table.cpp:315
namespace ns_hkbInternal_hks_HashTable_insertInteger {
struct HksObject {
    uint64_t first;
    uint64_t second;
};

struct HashTable {
    uint8_t unk00[0x28];
    HksObject* entries;
    uint32_t count;
};

struct Message {
    uint32_t kind;
    uint32_t unk04;
    float value;
    uint32_t unk0c;
};

struct GarbageCollector {
    uint8_t unk00[0x60];
    uint32_t flag;
};

struct HksGlobal {
    uint8_t unk00[0x58];
    GarbageCollector sub;
};

struct lua_State {
    uint8_t unk00[0x10];
    HksGlobal* parent;
};

void hkbInternal_hks_HashTable_insert(HashTable* state, lua_State* context, Message* message);
void hkbInternal_hks_GarbageCollector_writeBarrier(GarbageCollector* sub, HashTable* state, HksObject* value);

void hkbInternal_hks_HashTable_insertInteger(HashTable* state, lua_State* s, int key, HksObject* value)
{
    uint32_t index = (uint32_t)(key - 1);

    if (index < state->count)
    {
        state->entries[index] = *value;
    }
    else
    {
        Message k;
        k.kind = 3;
        k.value = (float)key;
        hkbInternal_hks_HashTable_insert(state, s, &k);
    }

    GarbageCollector* sub = &s->parent->sub;
    if (sub->flag == 1)
        hkbInternal_hks_GarbageCollector_writeBarrier(sub, state, value);
}
}   // namespace ns_hkbInternal_hks_HashTable_insertInteger

// @f4 0x141a1bc60  Havok/script/vm/virtualmachine/kstable/table.cpp:684
namespace ns_hkbInternal_hks_HashTable_getValue {
struct HksObject {
    union {
        uint64_t m0;
        uint32_t m0lo;
    };
    uint64_t m8;
};

struct Node {
    uint8_t pad0[0x10];
    uint64_t m10;
    uint64_t m18;
};

struct HashTable;

extern uint64_t hkbInternal_hks_NilValue;
extern uint64_t hkbInternal_hks_NilValue_v_cClosure;

void hkbInternal_hks_HashTable_getByString(HashTable* apThis, HksObject* result, HksObject value);
void hkbInternal_hks_HashTable_getByNumber(HashTable* apThis, HksObject* result, float value);
Node* hkbInternal_hks_HashTable_findKeyPosition(HashTable* apThis, HksObject const* key);

HksObject* hkbInternal_hks_HashTable_getValue(HashTable* apThis, HksObject* result, HksObject const* key) {
    uint32_t type = key->m0lo & 0xf;
    if (type == 4) {
        hkbInternal_hks_HashTable_getByString(apThis, result, *key);
        return result;
    }
    if (type == 3) {
        hkbInternal_hks_HashTable_getByNumber(apThis, result, *(float*)&key->m8);
        return result;
    }
    Node* node = hkbInternal_hks_HashTable_findKeyPosition(apThis, key);
    if (node != 0) {
        result->m0 = node->m10;
        result->m8 = node->m18;
        return result;
    }
    result->m0 = hkbInternal_hks_NilValue;
    result->m8 = hkbInternal_hks_NilValue_v_cClosure;
    return result;
}
}   // namespace ns_hkbInternal_hks_HashTable_getValue

// @f4 0x141a1bd00  Havok/script/vm/virtualmachine/kstable/table.cpp:333
namespace ns_hkbInternal_hks_HashTable_arrayInserts {
// src: PC_PDB_2019 0x141a1bd00
namespace hkbInternal {

struct HksObject
{
    unsigned __int64 t;
    void* v;
};

namespace hks {

class GenericChunkHeader
{
public:
    unsigned __int64 m_flags;
};

struct ChunkHeader : public GenericChunkHeader
{
    void* m_next;
};

class GarbageCollector
{
public:
    void writeBarrier(const GenericChunkHeader* object, const HksObject* value);
    char pad[0x60];
    int m_gcState; // +0x60
};

struct HksGlobal
{
    char pad[0x58];
    GarbageCollector m_collector; // +0x58
};

}

struct lua_State : public hks::ChunkHeader
{
    hks::HksGlobal* m_global; // +0x10
};

namespace hks {

struct HashTable : public ChunkHeader
{
    char pad10[0x18];
    HksObject* m_array;         // +0x28
    unsigned int m_arraySize;   // +0x30
    void setArraySize(lua_State* s, unsigned int size);
    void arrayInserts(lua_State* s, unsigned int from, unsigned int to, HksObject* src);
};

void HashTable::arrayInserts(lua_State* s, unsigned int from, unsigned int to, HksObject* src)
{
    if (m_arraySize < to)
        setArraySize(s, to + 1);
    for (unsigned int i = 0; i < to - from + 1; ++i, ++src)
    {
        m_array[from - 1 + i] = *src;
        GarbageCollector& gc = s->m_global->m_collector;
        if (gc.m_gcState == 1)
            gc.writeBarrier(this, src);
    }
}

}}
}   // namespace ns_hkbInternal_hks_HashTable_arrayInserts

// @f4 0x141a1bdb0  Havok/script/vm/virtualmachine/kstable/table.cpp:505
namespace ns_hkbInternal_hks_HashTable_contiguousArraySize {
struct HksObject {
    __m128 v;
};

struct Node {
    uint8_t pad[0x10];
    HksObject val;
};

struct HashTable {
    uint8_t pad0[0x1c];
    unsigned int m_mask;
    uint8_t pad20[0x8];
    HksObject* m_arrayPart;
    unsigned int m_arraySize;

    unsigned int contiguousArraySize() const;
};

const Node* hkbInternal_hks_HashTable_findKeyIntegerPosition(const HashTable* self, int key);

static inline bool isNil(const HksObject* obj)
{
    __m128 v = _mm_loadu_ps((const float*)obj);
    int t = _mm_cvtsi128_si32(_mm_castps_si128(v));
    return (t & 0xf) == 0;
}

unsigned int HashTable::contiguousArraySize() const
{
    if (m_arraySize != 0 && isNil(&m_arrayPart[m_arraySize - 1])) {
        unsigned int upper = m_arraySize;
        unsigned int lower = 0;
        while (upper - lower > 1) {
            unsigned int mid = (lower + upper) >> 1;
            if (isNil(&m_arrayPart[mid - 1])) {
                upper = mid;
            } else {
                lower = mid;
            }
        }
        return lower;
    }

    unsigned int arraySize = m_arraySize;
    if (m_mask + 1 < 1) {
        return arraySize;
    }

    unsigned int lower = arraySize;
    unsigned int upper = arraySize + 1;
    const Node* node = hkbInternal_hks_HashTable_findKeyIntegerPosition(this, (int)upper);
    while (node != 0 && !isNil(&node->val)) {
        lower = upper;
        upper += upper;
        if (upper > 0x7fffffff) {
            unsigned int i = 1;
            if (i <= arraySize) {
                HksObject* arrayPart = m_arrayPart;
                do {
                    if (isNil(&arrayPart[i - 1])) {
                        return i - 1;
                    }
                    ++i;
                } while (i <= arraySize);
            }
            while (hkbInternal_hks_HashTable_findKeyIntegerPosition(this, (int)i) != 0) {
                ++i;
            }
            return i - 1;
        }
        node = hkbInternal_hks_HashTable_findKeyIntegerPosition(this, (int)upper);
    }

    while (upper - lower > 1) {
        unsigned int mid = (upper + lower) >> 1;
        const Node* mnode = hkbInternal_hks_HashTable_findKeyIntegerPosition(this, (int)mid);
        if (mnode != 0 && !isNil(&mnode->val)) {
            lower = mid;
        } else {
            upper = mid;
        }
    }
    return lower;
}
}   // namespace ns_hkbInternal_hks_HashTable_contiguousArraySize

// @f4 0x141a1bf50  Havok/script/vm/virtualmachine/kstable/table.cpp:604
namespace ns_hkbInternal_hks_HashTable_setArraySize {
namespace hkbInternal {
struct lua_State;

namespace hks {
struct HashTable;

struct GarbageCollector {
    uint8_t pad00[0x60];
    int m_phase;

    void tableRehashBarrier(HashTable* table);
};

struct HksGlobal {
    uint8_t pad00[0x58];
    GarbageCollector m_collector;
};

struct HashTable {
    uint8_t pad00[0x1c];
    unsigned int m_mask;
    uint8_t pad20[0x10];
    unsigned int m_arraySize;

    void setArraySize(hkbInternal::lua_State* s, unsigned int arraySize);

protected:
    void resize(hkbInternal::lua_State* s, unsigned int arraySize, unsigned int hashSize);
};
} // namespace hks

struct lua_State {
    uint8_t pad00[0x10];
    hks::HksGlobal* m_global;
};
} // namespace hkbInternal

// src: PC_PDB_2019 0x141a1bf50
void hkbInternal::hks::HashTable::setArraySize(hkbInternal::lua_State* s, unsigned int arraySize) {
    if (arraySize > m_arraySize) {
        resize(s, arraySize, m_mask + 1);
        hks::GarbageCollector& gc = s->m_global->m_collector;
        if (gc.m_phase == 1) {
            gc.tableRehashBarrier(this);
        }
    }
}
}   // namespace ns_hkbInternal_hks_HashTable_setArraySize

// @f4 0x141a1c000  Havok/script/vm/virtualmachine/kstable/table.cpp:782
namespace ns_hkbInternal_hks_HashTable_hksNext {
namespace hkbInternal
{
// src: PC_PDB_2019 (hkbInternal::HksObject, 16 bytes: the type tag and the value)
struct HksObject
{
    unsigned int t;
    union
    {
        void* ptr;
        float number;
        int boolean;
        unsigned __int64 native;
    } v;
};

namespace hks
{
// src: reasoned name (the low four bits of the tag are the basic type)
enum
{
    TNIL = 0,
    TLIGHTUSERDATA = 2,
    TNUMBER = 3
};

// src: reasoned name (basic type of a value, read from a copy)
// Q14: the object is taken by value: the game copies all 16 bytes (movups) before reading the tag.
inline unsigned int getBasicType(HksObject obj)
{
    return obj.t & 0xf;
}

// src: reasoned name (copy of a value, as Lua's setobj)
// Q14: the source is taken by value: the game copies the key through one 16-byte register (movups load and store).
inline void setobj(HksObject& dst, HksObject src)
{
    dst = src;
}

struct Metatable;

// src: PC_PDB_2019 (hkbInternal::hks::ChunkHeader)
struct ChunkHeader
{
    unsigned __int64 m_flags;
    ChunkHeader* m_next;
};

// src: PC_PDB_2019 (hkbInternal::hks::HashTable, 0x48)
struct HashTable : public ChunkHeader
{
    // src: reasoned name (a hash node: key, then value)
    struct Node
    {
        HksObject m_key;
        HksObject m_value;
    };

    void hksNext(HksObject& it, HksObject& key, HksObject& val) const;

    // src: reasoned name (an iterator value with the top bit clear is an array index; set, a node pointer >> 1)
    static bool isArrayIterator(unsigned __int64 pos) { return (pos & 0x8000000000000000ull) == 0; }

    // src: reasoned name (the chain links are kept below the hash part, one per node, in reverse order)
    Node* getNextNode(const Node* n) const
    {
        return *(reinterpret_cast<Node* const*>(m_hashPart) - ((n - m_hashPart) + (m_mask + 1)) - 1);
    }

    Metatable* m_meta;          // 0x10
    unsigned int m_version;     // 0x18
    unsigned int m_mask;        // 0x1c
    Node* m_hashPart;           // 0x20
    HksObject* m_arrayPart;     // 0x28
    unsigned int m_arraySize;   // 0x30
    Node* m_freeNode;           // 0x38
    Node* m_lastNode;           // 0x40
};

// src: PC_PDB_2019 0x141a1c000
void HashTable::hksNext(HksObject& it, HksObject& key, HksObject& val) const
{
    const unsigned __int64 pos = it.v.native;
    // Q14: the iterator kind is kept in a bool and both starting values chosen from it (the game materializes the
    // bool with sete before one branch).
    const bool bArray = isArrayIterator(pos);
    unsigned __int64 index = bArray ? pos & 0x7fffffffffffffffull : m_arraySize;
    Node* node = bArray ? m_lastNode : reinterpret_cast<Node*>(pos << 1);

    val.t = TNIL;
    while (index < m_arraySize || node)
    {
        if (index < m_arraySize)
        {
            if (getBasicType(m_arrayPart[static_cast<unsigned int>(index)]) != TNIL)
            {
                key.v.number = static_cast<float>(index + 1);
                key.t = TNUMBER;
                // Q14: the element is copied through a local (both halves loaded before the stores, as the game).
                const HksObject obj = m_arrayPart[static_cast<unsigned int>(index)];
                val = obj;
            }
            ++index;
        }
        else
        {
            // Q14: the value is copied through a local (both halves loaded before the stores, as the game).
            const HksObject value = node->m_value;
            val = value;
            setobj(key, node->m_key);
            node = getNextNode(node);
        }
        if ((val.t & 0xf) != TNIL)
            break;
    }

    if ((val.t & 0xf) != TNIL)
    {
        // Q14: the tag is set in each branch (the game reads m_arraySize before storing it).
        if (index < m_arraySize)
        {
            it.t = TLIGHTUSERDATA;
            it.v.native = index;
        }
        else
        {
            it.t = TLIGHTUSERDATA;
            it.v.native = (reinterpret_cast<unsigned __int64>(node) >> 1) | 0x8000000000000000ull;
        }
    }
    else
    {
        it.t = TNIL;
    }
}
}
}
}   // namespace ns_hkbInternal_hks_HashTable_hksNext

// @f4 0x141a1c240  Havok/script/vm/virtualmachine/kstable/table.cpp:65
namespace ns_hkbInternal_hks_HashTable_getHashPartBytes {
namespace hkbInternal { namespace hks {
class HashTable { public: static unsigned __int64 getHashPartBytes(unsigned int nodeCount); };
// src: PC_PDB_2019 0x141a1c240
unsigned __int64 HashTable::getHashPartBytes(unsigned int nodeCount) { return static_cast<unsigned __int64>(nodeCount) * 56; }
} }
}   // namespace ns_hkbInternal_hks_HashTable_getHashPartBytes

// @f4 0x141a1c250  Havok/script/vm/virtualmachine/kstable/table.cpp:1694
namespace ns_hkbInternal_hks_HashTable_isUsedForReffing {
// src: PC_PDB_2019 0x141a1c250
// A table prepared for reffing carries a marker in its first array slot: a
// light-userdata value pointing at the static marker object. A table with an
// empty array part, or with anything else in slot zero, is not a reffing table.

namespace hkbInternal {

struct lua_State;

enum
{
    HKS_TMASK = 0xf,
    HKS_TLIGHTUSERDATA = 4
};

union HksValue
{
    void* p;
    double n;
};

struct HksObject
{
    unsigned int t;
    HksValue v;
};

namespace hks {

struct ChunkHeader
{
    unsigned int m_magic;
    unsigned int m_flags;
    void* m_allocator;
};

struct HashTable : ChunkHeader
{
    void* m_meta;
    unsigned int m_version;
    unsigned int m_mask;
    void* m_hashPart;
    HksObject* m_arrayPart;
    unsigned int m_arraySize;
    void* m_freeNode;
    void* m_lastNode;

    bool isUsedForReffing(lua_State* s) const;
};

} // namespace hks
} // namespace hkbInternal

extern hkbInternal::HksObject const hkbInternal_hks_StaticStringCache_s_strings_40_m_flags;

bool hkbInternal::hks::HashTable::isUsedForReffing(lua_State* s) const
{
    (void)s;
    if (m_arraySize == 0)
        return false;
    HksObject const marker = m_arrayPart[0];
    return marker.v.p == &hkbInternal_hks_StaticStringCache_s_strings_40_m_flags && (marker.t & HKS_TMASK) == HKS_TLIGHTUSERDATA;
}
}   // namespace ns_hkbInternal_hks_HashTable_isUsedForReffing

// @f4 0x141a1c290  Havok/script/vm/virtualmachine/kstable/table.cpp:1707
namespace ns_hkbInternal_hks_HashTable_assertCanUseForReffing {
struct HashTable
{
    void hkbInternal_hks_HashTable_assertCanUseForReffing();
};

void HashTable::hkbInternal_hks_HashTable_assertCanUseForReffing()
{
}
}   // namespace ns_hkbInternal_hks_HashTable_assertCanUseForReffing

// @f4 0x141a1c2a0  Havok/script/vm/virtualmachine/kstable/table.cpp:1725
namespace ns_hkbInternal_hks_HashTable_prepareForReffing {
// src: PC_PDB_2019 0x141a1c2a0
// Marks a hash table as a reffing table and lays a reference chain over its
// array part: slot zero gets the marker value, and every slot after it points
// at the index that follows, with the last slot ending the chain.

namespace hkbInternal {

struct lua_State;

enum
{
    HKS_TMASK = 0xf,
    HKS_TINT = 2,
    HKS_TLIGHTUSERDATA = 4
};

union HksValue
{
    void* p;
    double n;
    long long i;
    unsigned int u;
};

struct HksObject
{
    unsigned int t;
    HksValue v;
};

} // namespace hkbInternal

extern hkbInternal::HksObject const hkbInternal_hks_StaticStringCache_s_strings_40_m_flags;

namespace hkbInternal {

// The two halves of the reffing marker: a light-userdata value that points at
// the static marker object.
inline bool isMarkerValue(HksObject marker)
{
    return marker.v.p == &hkbInternal_hks_StaticStringCache_s_strings_40_m_flags;
}

inline int refIndex(HksObject marker)
{
    return (int)marker.v.i;
}

inline bool isMarkerType(HksObject marker)
{
    return (marker.t & HKS_TMASK) == HKS_TLIGHTUSERDATA;
}

namespace hks {

struct ChunkHeader
{
    unsigned int m_magic;
    unsigned int m_flags;
    void* m_allocator;
};

struct HashTable : ChunkHeader
{
    void* m_meta;
    unsigned int m_version;
    unsigned int m_mask;
    void* m_hashPart;
    HksObject* m_arrayPart;
    unsigned int m_arraySize;
    void* m_freeNode;
    void* m_lastNode;

    void setArraySize(lua_State* s, unsigned int newSize);
    int prepareForReffing(lua_State* s);
};

} // namespace hks
} // namespace hkbInternal

int hkbInternal::hks::HashTable::prepareForReffing(lua_State* s)
{
    setArraySize(s, 4);

    if (isMarkerValue(m_arrayPart[0]) || isMarkerType(m_arrayPart[0]))
        return refIndex(m_arrayPart[1]);

    HksObject o;
    o.t = HKS_TLIGHTUSERDATA;
    o.v.p = (void*)&hkbInternal_hks_StaticStringCache_s_strings_40_m_flags;
    m_arrayPart[0] = o;

    unsigned int firstRef = HKS_TINT;
    o.t = HKS_TINT;
    o.v.i = firstRef;
    m_arrayPart[1] = o;

    for (unsigned int i = firstRef; i < m_arraySize - 1; ++i)
    {
        o.t = HKS_TINT;
        o.v.i = i + 1;
        m_arrayPart[i] = o;
    }

    o.t = HKS_TINT;
    o.v.i = 0;
    m_arrayPart[m_arraySize - 1] = o;

    return (int)firstRef;
}
}   // namespace ns_hkbInternal_hks_HashTable_prepareForReffing

// @f4 0x141a1c3b0  Havok/script/vm/virtualmachine/kstable/table.cpp:1221
namespace ns_hkbInternal_hks_HashTable_findFreePlace {
namespace hkbInternal
{
    // Value slot of the Havok Script VM: type tag (low 4 bits) + payload.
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

    struct lua_State;

    namespace hks
    {
        enum
        {
            TNIL = 0
        };

        inline int typeOf(HksObject o) { return o.t & 0xf; }

        class HashTable
        {
        public:
            struct Node
            {
                HksObject m_key;
                HksObject m_value;
            };

            Node* findFreePlace();

            void* m_next;
            size_t m_flags;
            void* m_meta;
            unsigned int m_version;
            unsigned int m_mask;
            Node* m_hashPart;
            HksObject* m_arrayPart;
            unsigned int m_arraySize;
            Node* m_freeNode;
            Node* m_lastNode;
        };

        // Walks the free pointer down to the next node with a nil key; null when the hash part is full.
        // src: PC_PDB_2019 0x141a1c3b0
        HashTable::Node* HashTable::findFreePlace()
        {
            while (m_freeNode > m_hashPart)
            {
                m_freeNode--;
                if (typeOf(m_freeNode->m_key) == TNIL)
                {
                    return m_freeNode;
                }
            }
            return 0;
        }
    }
}
}   // namespace ns_hkbInternal_hks_HashTable_findFreePlace

// @f4 0x141a1cfc0  Havok/script/vm/virtualmachine/kstable/table.cpp:1490
uint32_t hkbInternal_hks_HashTable_computeNewArraySize(uint32_t unused, const uint32_t* weights, uint32_t* count)
{
    uint32_t total = *count;
    uint32_t sum = 0;
    uint32_t bestSum = 0;
    uint32_t bestIndex = 0;
    uint32_t index = 0;
    uint32_t threshold = 1;

    if (total != 0)
    {
        do
        {
            uint32_t weight = weights[index];
            if (weight != 0)
            {
                sum += weight;
                if (sum > (threshold >> 1))
                {
                    bestIndex = threshold;
                    bestSum = sum;
                }
            }
            if (sum == total)
                break;
            threshold *= 2;
            ++index;
        } while ((threshold >> 1) < total);
    }

    *count = bestIndex;
    return bestSum;
}

// @f4 0x141a1f340  Havok/script/vm/virtualmachine/compiler/CompilerLexer.cpp:385
namespace ns_hkbInternal_hks_CompilerLexer_advanceAndSave {
extern char str_lexical_element_too_long[];

struct ErrorInfo
{
    int status;
    uint32_t unk04;
    uint64_t unk08;
};

struct CompilerStateInterface
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(const char* message, ErrorInfo* info);
};

struct CompilerLexer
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
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    CompilerStateInterface* unk88;
    bool advanceAndSave();
};

bool hkbInternal_hks_CompilerReader_getNext(uint64_t* state);
int hkbInternal_hks_HksCharacterBuffer_push(uint64_t* state, bool flag);

bool CompilerLexer::advanceAndSave()
{
    bool flag = hkbInternal_hks_CompilerReader_getNext(&unk28);
    int status = hkbInternal_hks_HksCharacterBuffer_push(&unk08, flag);
    if (status == 0)
    {
        ErrorInfo info;
        info.status = status;
        unk88->unk10(str_lexical_element_too_long, &info);
    }
    return flag;
}
}   // namespace ns_hkbInternal_hks_CompilerLexer_advanceAndSave

// @f4 0x141a1f3a0  Havok/script/vm/virtualmachine/compiler/CompilerLexer.cpp:396
namespace ns_hkbInternal_hks_CompilerLexer_skipStringSeparator {
struct ParserState;

struct Stream {
    uint64_t unk00;
};

struct CompilerLexer {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Stream stream;
    int skipStringSeparator(uint8_t expected);
};

static inline Stream* streamOf(CompilerLexer* parser)
{
    return &parser->stream;
}

int hkbInternal_hks_CompilerReader_hasMore(Stream* stream);
uint8_t hkbInternal_hks_CompilerReader_peekNext(Stream* stream);
bool hkbInternal_hks_CompilerLexer_advanceAndSave(ParserState*);

int CompilerLexer::skipStringSeparator(uint8_t sep)
{
    int count = 0;

    if (hkbInternal_hks_CompilerReader_hasMore(streamOf(this))) {
        do {
            if (hkbInternal_hks_CompilerReader_peekNext(streamOf(this)) != 0x3d)
                break;
            ++count;
            hkbInternal_hks_CompilerLexer_advanceAndSave(reinterpret_cast<ParserState*>(this));
        } while (hkbInternal_hks_CompilerReader_hasMore(streamOf(this)));
    }

    uint8_t current = hkbInternal_hks_CompilerReader_hasMore(streamOf(this))
        ? hkbInternal_hks_CompilerReader_peekNext(streamOf(this)) : 0;

    if (current == sep)
        return count;
    return -1 - count;
}
}   // namespace ns_hkbInternal_hks_CompilerLexer_skipStringSeparator

// @f4 0x141a1f4e0  Havok/script/vm/virtualmachine/compiler/CompilerLexer.cpp:697
extern void hkbInternal_hks_CompilerReader_skipNext(uint64_t);
extern uint64_t hkbInternal_hks_CompilerReader_peekNext(uint64_t);
extern uint64_t hkbInternal_hks_CompilerReader_hasMore(uint64_t);

int * hkbInternal_hks_CompilerLexer_readTwoCharToken(int64_t argument1,int *argument2,char argument3,char argument4,int argument5)
{
  char peekNext;
  int hasMore;

  argument1 = argument1 + 0x28;
  hasMore = (int)hkbInternal_hks_CompilerReader_hasMore((uint64_t)(argument1));
  if (hasMore != 0) {
    peekNext = (char)hkbInternal_hks_CompilerReader_peekNext((uint64_t)(argument1));
    if (peekNext == argument4) {
      hkbInternal_hks_CompilerReader_skipNext((uint64_t)(argument1));
      goto finish;
    }
  }
  argument5 = (int)argument3;
finish:
  *argument2 = argument5;
  return argument2;
}

// @f4 0x141a1f550  Havok/script/vm/virtualmachine/compiler/CompilerLexer.cpp:430
namespace ns_hkbInternal_hks_CompilerLexer_readLongString {
// src: PC_PDB_2019 0x141a1f550 (Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp)
// hkbInternal::hks::CompilerLexer::readLongString: reads a [[...]] / [==[...]==] long string or comment body.

namespace hkbInternal
{
    struct lua_State;

namespace hks
{
    class InternString;

    // src: Havok Script (CompilerToken)
    class CompilerToken
    {
    public:
        CompilerToken(int id) : m_id(id) {}

        int m_id;   // 00
        union
        {
            float m_number;
            InternString* m_string;
            unsigned __int64 m_literalInt;
        };          // 08
    };

    // src: Havok Script (CompilerStateInterface, reduced)
    class CompilerStateInterface
    {
    public:
        virtual void unk00();
        virtual void unk08();
        virtual void signalError(const char* message, const CompilerToken& token);   // 10
    };

    // src: PC_PDB_2019 (HksCharacterBuffer, reduced)
    class HksCharacterBuffer
    {
    public:
        void reset();
        int push(char c);
        size_t hkbInternal_hks_HksCharacterBuffer_getDataLen();
        void setDataLen(size_t len);

        lua_State* m_state;     // 00
        char* m_data;           // 08
        size_t m_capacity;      // 10
        size_t m_dataLen;       // 18
    };

    // src: PC_PDB_2019 (CompilerReader, reduced)
    class CompilerReader
    {
    public:
        char getNext();
        void skipNext();
        char peekNext() const;
        int hasMore() const;

        lua_State* m_state;     // 00 (Lua ZIO layout)
        void* m_reader;         // 08
        void* m_userData;       // 10
        const char* m_current;  // 18
        size_t m_remaining;     // 20
        int m_eof;              // 28
    };

    struct CompilerTokens {};

    // src: PC_PDB_2019 (hkbInternal::hks::CompilerLexer, reduced)
    class CompilerLexer : public CompilerTokens
    {
    public:
        enum { TK_EOS = 0x400024 };

    protected:
        static int isNewline(char c);
        char advanceAndSave();
        int skipStringSeparator(char c);
        void skipNewline(char c);
        void readLongString(int sepLevel, int collect);

        lua_State* m_state;                         // 00
        HksCharacterBuffer m_currentBuffer;         // 08
        CompilerReader m_reader;                    // 28
        unsigned int m_lineNumber;                  // 58
        unsigned int m_lastLineNumber;              // 5c
        CompilerToken m_curToken;                   // 60
        CompilerToken m_nextToken;                  // 70
        const char* m_sourceName;                   // 80
        CompilerStateInterface* m_compilerState;    // 88
    };

    void CompilerLexer::readLongString(int sepLevel, int collect)
    {
        // skip a first newline
        if (m_reader.hasMore() && isNewline(m_reader.peekNext()))
            skipNewline(m_reader.getNext());

        while (m_reader.hasMore())
        {
            switch (m_reader.peekNext())
            {
            case '[':
                if (skipStringSeparator(advanceAndSave()) == sepLevel)
                {
                    if (sepLevel == 0)
                        m_compilerState->signalError("nesting of [[...]] is deprecated", CompilerToken('['));
                    advanceAndSave();
                }
                break;
            case ']':
                {
                    size_t len = m_currentBuffer.hkbInternal_hks_HksCharacterBuffer_getDataLen();
                    if (skipStringSeparator(advanceAndSave()) == sepLevel)
                    {
                        m_reader.skipNext();
                        if (collect)
                            m_currentBuffer.setDataLen(len);
                        return;
                    }
                }
                break;
            case '\n':
            case '\r':
                {
                    char c = m_reader.peekNext();
                    m_currentBuffer.push('\n');
                    m_reader.skipNext();
                    skipNewline(c);
                    if (!collect)
                        m_currentBuffer.reset();
                }
                break;
            default:
                advanceAndSave();
                break;
            }
        }
        m_compilerState->signalError(collect ? "unfinished long string" : "unfinished long comment", CompilerToken(TK_EOS));
    }
}
}
}   // namespace ns_hkbInternal_hks_CompilerLexer_readLongString

// @f4 0x141a1f720  Havok/script/vm/virtualmachine/compiler/CompilerLexer.cpp:586
namespace ns_hkbInternal_hks_CompilerLexer_readString {
namespace hkbInternal {
struct lua_State;

namespace hks {

// src: reasoned layout from the buffer operations and lexer member sizes
class HksCharacterBuffer {
public:
    int push(char character);

private:
    lua_State* m_state;
    char* m_buffer;
    size_t m_length;
    size_t m_capacity;
};

// src: reasoned layout from the reader callback signature and lexer member sizes
class CompilerReader {
public:
    char getNext();
    char peekNext() const;
    int hasMore() const;

private:
    lua_State* m_state;
    const char* (*m_read)(lua_State*, void*, size_t*);
    void* m_context;
    const char* m_current;
    const char* m_end;
    char m_previous;
};

// src: reasoned names for the lexer diagnostics
class CompilerTokens {
protected:
    enum TokenType {
        TOKEN_UNFINISHED_STRING = 0x400023,
        TOKEN_END_OF_INPUT = 0x400024
    };
};

// src: reasoned layout from the token diagnostics and lexer member sizes
class CompilerToken {
public:
    explicit CompilerToken(int type) : m_type(type) {}

private:
    int m_type;
    union {
        double m_number;
        const char* m_text;
    };
};

// src: reasoned virtual interface from the compiler-state overrides
class CompilerStateInterface {
public:
    virtual ~CompilerStateInterface();
    virtual void signalError(const char* message, const CompilerToken& token) = 0;
    virtual void signalError(const char* message) = 0;
};

// src: PC_PDB_2019 0x141a1f720
class CompilerLexer : public CompilerTokens {
protected:
    void readString(char quote);
    void skipNewline(char newline);

private:
    enum TextModes { TEXT_MODE_DEFAULT };

    lua_State* m_state;
    HksCharacterBuffer m_currentBuffer;
    CompilerReader m_reader;
    unsigned int m_lineNumber;
    unsigned int m_lastLineNumber;
    CompilerToken m_curToken;
    CompilerToken m_nextToken;
    const char* m_sourceName;
    CompilerStateInterface* m_compilerState;
    char m_localeDecPoint;
    TextModes m_textMode;
};

// src: PC_PDB_2019 0x141a1f720
void CompilerLexer::readString(char quote)
{
    while (m_reader.hasMore()) {
        char character = m_reader.getNext();
        if (character == quote)
            return;

        if (character == '\n' || character == '\r') {
            m_compilerState->signalError("unfinished string", CompilerToken(TOKEN_UNFINISHED_STRING));
        } else if (character != '\\') {
            m_currentBuffer.push(character);
        } else if (m_reader.hasMore()) {
            char escaped = m_reader.getNext();
            int decoded;
            switch (escaped) {
            case 'a':
                decoded = '\a';
                break;
            case 'b':
                decoded = '\b';
                break;
            case 'f':
                decoded = '\f';
                break;
            case 'n':
                decoded = '\n';
                break;
            case 'r':
                decoded = '\r';
                break;
            case 't':
                decoded = '\t';
                break;
            case 'v':
                decoded = '\v';
                break;
            case '\n':
            case '\r':
                m_currentBuffer.push('\n');
                skipNewline(escaped);
                continue;
            default:
                if (!isdigit(static_cast<unsigned char>(escaped))) {
                    m_currentBuffer.push(escaped);
                } else {
                    int digits = 0;
                    unsigned int value = 0;
                    do {
                        value = 10 * value + (escaped - '0');
                        if (digits >= 2 || !m_reader.hasMore() ||
                            !isdigit(static_cast<unsigned char>(m_reader.peekNext())))
                            break;
                        escaped = m_reader.getNext();
                        ++digits;
                    } while (digits < 3);

                    if (value > 255)
                        m_compilerState->signalError("escape sequence too large", CompilerToken(TOKEN_UNFINISHED_STRING));
                    else
                        m_currentBuffer.push(static_cast<char>(value));
                }
                continue;
            }
            m_currentBuffer.push(static_cast<char>(decoded));
        }
    }

    m_compilerState->signalError("unfinished string", CompilerToken(TOKEN_END_OF_INPUT));
}

}
}
}   // namespace ns_hkbInternal_hks_CompilerLexer_readString

// @f4 0x141a1fa50  Havok/script/vm/virtualmachine/compiler/CompilerLexer.cpp:710
namespace ns_hkbInternal_hks_CompilerLexer_readNumeral {
namespace hkbInternal {
namespace hks {
class HksCharacterBuffer {
  char storage[32];

public:
  int push(char);
  const char *getBuffer() const;
  void pop();
  size_t hkbInternal_hks_HksCharacterBuffer_getDataLen() const;
  void replaceChar(char, char);
};
class CompilerReader {
  char state[96];

public:
  int hasMore() const;
  char peekNext() const;
};
enum TokenType { Number = 0x40001f, Int64Literal, Error = 0x400024 };
class CompilerToken {
public:
  TokenType type;
  union {
    float number;
    unsigned __int64 integer;
  };
  explicit CompilerToken(TokenType kind) : type(kind) {}
  CompilerToken(TokenType kind, float f) : type(kind), number(f) {}
  CompilerToken(TokenType kind, unsigned __int64 i) : type(kind), integer(i) {}
};
class ErrorHandler {
public:
  virtual ~ErrorHandler();
  virtual void report(const char *);
  virtual void error(const char *, const CompilerToken &);
};
int stringToNumber(const char *, size_t, float &);
class CompilerLexer {
  void *state;
  HksCharacterBuffer buffer;
  CompilerReader reader;
  ErrorHandler *handler;
  char decimalPoint;

protected:
  char advanceAndSave();
  int bufferLiteralType();
  void error(const char *message, TokenType kind) {
    // Drop the trailing terminator before reporting the token.
    buffer.pop();
    handler->error(message, CompilerToken(kind));
  }
  bool nextIs(char a, char b) const {
    if (!reader.hasMore())
      return false;
    char c = reader.peekNext();
    return c == a || c == b;
  }

protected:
  CompilerToken readNumeral(char);
};
CompilerToken CompilerLexer::readNumeral(char first) {
  buffer.push(first);
  while (reader.hasMore() &&
         (isdigit(static_cast<unsigned char>(reader.peekNext())) ||
          reader.peekNext() == '.'))
    advanceAndSave();
  if (nextIs('e', 'E')) {
    advanceAndSave();
    if (nextIs('+', '-'))
      advanceAndSave();
  }
  while (reader.hasMore() &&
         (isalnum(static_cast<unsigned char>(reader.peekNext())) ||
          reader.peekNext() == '_'))
    advanceAndSave();
  buffer.push(0);
  buffer.replaceChar('.', decimalPoint);
  TokenType kind = static_cast<TokenType>(bufferLiteralType());
  if (kind == Number) {
    float value;
    if (!stringToNumber(buffer.getBuffer(), buffer.hkbInternal_hks_HksCharacterBuffer_getDataLen() - 1,
                        value)) {
      const lconv *locale = localeconv();
      char oldPoint = decimalPoint;
      decimalPoint = locale ? *locale->decimal_point : '.';
      buffer.replaceChar(oldPoint, decimalPoint);
      if (!stringToNumber(buffer.getBuffer(), buffer.hkbInternal_hks_HksCharacterBuffer_getDataLen() - 1,
                          value)) {
        buffer.replaceChar(decimalPoint, '.');
        error("malformed number", kind);
        return CompilerToken(Error);
      }
    }
    return CompilerToken(kind, value);
  } else {
    char *end;
    const char *digits = buffer.getBuffer() + 2;
    unsigned __int64 value = _strtoui64(digits, &end, 16);
    if (end == digits || digits + (buffer.hkbInternal_hks_HksCharacterBuffer_getDataLen() - 5) != end)
      error("malformed int literal", kind);
    if (kind == Int64Literal) {
      return CompilerToken(Int64Literal, value);
    }
    if (!(value & 15)) {
      return CompilerToken(kind, value);
    }
    error("60-bit literal must have lowest 4 bits zero", kind);
    return CompilerToken(kind, value);
  }
}
} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_CompilerLexer_readNumeral

// @f4 0x141a1fd50  Havok/script/vm/virtualmachine/compiler/CompilerLexer.cpp:425
int hkbInternal_hks_CompilerLexer_isNewline(unsigned char apArg1)
{
    if (apArg1 != 0xd)
    {
        if (apArg1 != 0xa)
        {
            return 0;
        }
    }
    return 1;
}

// @f4 0x141a1fd70  Havok/script/vm/virtualmachine/compiler/CompilerLexer.cpp:353
namespace ns_hkbInternal_hks_CompilerLexer_bufferLiteralType {
extern int (*imp_tolower)(int);

struct HksCharacterBuffer {
    uint64_t unk00;
};

struct CompilerLexer {
    uint64_t unk00;
    HksCharacterBuffer text;
    int bufferLiteralType() const;
};

const char* hkbInternal_hks_HksCharacterBuffer_getBuffer(const HksCharacterBuffer* text);
uint64_t hkbInternal_hks_HksCharacterBuffer_getDataLen(const HksCharacterBuffer* text);

int CompilerLexer::bufferLiteralType() const
{
    const HksCharacterBuffer* text = &this->text;
    const char* data = hkbInternal_hks_HksCharacterBuffer_getBuffer(text);
    uint64_t length = hkbInternal_hks_HksCharacterBuffer_getDataLen(text);

    if (length >= 6) {
        if (data[0] == '0') {
            if (imp_tolower(data[1] != 'x') == 0) {
                if (imp_tolower(data[length - 3]) == 'h') {
                    if (imp_tolower(data[length - 2]) == 'i')
                        return 0x400020;
                    return imp_tolower(data[length - 2]) == 'l' ? 0x400021 : 0x40001f;
                }
            }
        }
    }
    return 0x40001f;
}
}   // namespace ns_hkbInternal_hks_CompilerLexer_bufferLiteralType

// @f4 0x141a1fe20  Havok/script/vm/virtualmachine/compiler/CompilerLexer.cpp:520
namespace ns_hkbInternal_hks_CompilerLexer_readBOM {
struct Object
{
    uint8_t pad0[0x28];
    uint8_t m28;
};

struct Object2
{
    int m0;
};

extern "C" uint8_t hkbInternal_hks_CompilerReader_getNext(void*);
extern "C" uint8_t hkbInternal_hks_CompilerReader_peekNext(void*);

extern "C" void* hkbInternal_hks_CompilerLexer_readBOM(Object* lexer, Object2* token)
{
    uint8_t c = hkbInternal_hks_CompilerReader_getNext(&lexer->m28);
    if (c != 0xef)
    {
        if (c != 0xfe)
        {
            if (c != 0xff)
            {
                if (c == 0)
                {
                    if (hkbInternal_hks_CompilerReader_getNext(&lexer->m28) == 0)
                    {
                        if (hkbInternal_hks_CompilerReader_getNext(&lexer->m28) == 0xfe)
                        {
                            if (hkbInternal_hks_CompilerReader_getNext(&lexer->m28) == 0xff)
                            {
                                (&token->m0)[0] = 0x40002a;
                                return token;
                            }
                        }
                    }
                }
            }
            else
            {
                if (hkbInternal_hks_CompilerReader_getNext(&lexer->m28) == 0xfe)
                {
                    (&token->m0)[0] = 0x400027;
                    return token;
                }
            }
        }
        else
        {
            if (hkbInternal_hks_CompilerReader_getNext(&lexer->m28) == 0xff)
            {
                if (hkbInternal_hks_CompilerReader_peekNext(&lexer->m28) != 0)
                {
                    (&token->m0)[0] = 0x400028;
                    return token;
                }
                hkbInternal_hks_CompilerReader_getNext(&lexer->m28);
                if (hkbInternal_hks_CompilerReader_peekNext(&lexer->m28) == 0)
                {
                    (&token->m0)[0] = 0x400029;
                    return token;
                }
            }
        }
    }
    else
    {
        if (hkbInternal_hks_CompilerReader_getNext(&lexer->m28) == 0xbb)
        {
            if (hkbInternal_hks_CompilerReader_getNext(&lexer->m28) == 0xbf)
            {
                (&token->m0)[0] = 0x400026;
                return token;
            }
        }
    }
    (&token->m0)[0] = 0x400025;
    return token;
}
}   // namespace ns_hkbInternal_hks_CompilerLexer_readBOM

// @f4 0x141a1ff60  Havok/script/vm/virtualmachine/compiler/compilerparser.cpp:41
int64_t hkbInternal_hks_Parser_ctor(int64_t self,uint64_t state,uint64_t lexer,uint64_t acceptor, uint64_t stateInterface)
{
  *(uint64_t *)(self + 8) = state;
  *(uint64_t *)(self + 0x18) = lexer;
  *(uint64_t *)(self + 0x10) = stateInterface;
  *(uint64_t *)(self + 0x20) = acceptor;
  *(uint32_t *)(self + 0x28) = 0;
  *(uint64_t *)(self + 0x30) = 0;
  return self;
}

// @f4 0x141a1ff90  Havok/script/vm/virtualmachine/compiler/compilerparser.cpp:45
namespace ns_hkbInternal_hks_Parser_dtor {
struct Parser
{
    void hkbInternal_hks_Parser_dtor();
};

void Parser::hkbInternal_hks_Parser_dtor()
{
}
}   // namespace ns_hkbInternal_hks_Parser_dtor

// @f4 0x141a1ffa0  Havok/script/vm/virtualmachine/compiler/compilerparser.cpp:1200
namespace ns_hkbInternal_hks_Parser_parse {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x141a1ffa0 (declaration types; members are read and written at byte offsets)

extern uint8_t str_Invalid_or_unsupported_file_encoding_Onl[];
uint64_t hkbInternal_hks_CompilerLexer_getCurrentToken(uint64_t);
void hkbInternal_hks_CompilerLexer_readToken(uint8_t*);
void hkbInternal_hks_CompilerLexer_readFirstToken(uint8_t*);
void hkbInternal_hks_CompilerLexer_setTextMode(uint8_t*, int32_t);
void hkbInternal_hks_Parser_signalError(uint8_t*, uint8_t*);
void hkbInternal_hks_Parser_parseChunk(uint8_t*);
void hkbInternal_hks_Parser_checkExpectedToken(uint8_t*, int32_t);

struct Vol_0_uint32_t
{
    uint32_t volatile f;
};

void hkbInternal_hks_Parser_parse(uint8_t* self)
{
    uint64_t t0;
    uint64_t currentToken;
    hkbInternal_hks_CompilerLexer_readFirstToken((uint8_t*)*(uint64_t*)(self + 0x18));
    t0 = *(uint64_t*)(self + 0x18);
    currentToken = hkbInternal_hks_CompilerLexer_getCurrentToken(t0);
    if ((*(uint32_t*)((uint8_t*)(uint8_t*)currentToken) == 0x400026)) {
        hkbInternal_hks_CompilerLexer_setTextMode((uint8_t*)*(uint64_t*)(self + 0x18), 1);
        hkbInternal_hks_CompilerLexer_readToken((uint8_t*)*(uint64_t*)(self + 0x18));
    } else {
        if (((((Vol_0_uint32_t*)((uint8_t*)(uint8_t*)currentToken))->f - 0x400025) <= 5)) {
            hkbInternal_hks_Parser_signalError(self, str_Invalid_or_unsupported_file_encoding_Onl);
        }
    }
    ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x20)) + 0x8))(*(uint64_t*)(self + 0x20));
    hkbInternal_hks_Parser_parseChunk(self);
    ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x20)) + 0x10))(*(uint64_t*)(self + 0x20));
    hkbInternal_hks_Parser_checkExpectedToken(self, 0x400024);
}
}   // namespace ns_hkbInternal_hks_Parser_parse

// @f4 0x141a20030  Havok/script/vm/virtualmachine/compiler/compilerparser.cpp:49
namespace ns_hkbInternal_hks_Parser_signalError {
struct Parser;
struct CompilerStateInterface;

struct Parser
{
    uint8_t pad0[0x10];
    CompilerStateInterface* m10; // +0x10
    void signalError();
};

struct CompilerStateInterface
{
    virtual void vf0();
    virtual void vf1();
};


void Parser::signalError()
{
    m10->vf1();
}
}   // namespace ns_hkbInternal_hks_Parser_signalError

// @f4 0x141a20050  Havok/script/vm/virtualmachine/compiler/compilerparser.cpp:1225
namespace ns_hkbInternal_hks_Parser_parseChunk {
// src: PC_PDB_2019 0x141a20050
class CompilerParseAcceptor {
public:
  virtual void VSlot0();
  virtual void VSlot1();
  virtual void VSlot2();
  virtual void VSlot3();
  virtual void VSlot4();
  virtual void VSlot5();
  virtual void VSlot6();
  virtual void VSlot7();
  virtual void VSlot8();
  virtual void VSlot9();
  virtual void VSlot10();
  virtual void VSlot11();
  virtual void VSlot12();
  virtual void VSlot13();
  virtual void VSlot14();
  virtual void VSlot15();
  virtual void VSlot16();
  virtual void VSlot17();
  virtual void VSlot18();
  virtual void VSlot19();
  virtual void VSlot20();
  virtual void VSlot21();
  virtual void VSlot22();
  virtual void VSlot23();
  virtual void VSlot24();
  virtual void VSlot25();
  virtual void VSlot26();
  virtual void VSlot27();
  virtual void VSlot28();
  virtual void VSlot29();
  virtual void VSlot30();
  virtual void VSlot31();
  virtual void VSlot32();
  virtual void VSlot33();
  virtual void VSlot34();
  virtual void VSlot35();
  virtual void VSlot36();
  virtual void VSlot37();
  virtual void VSlot38();
  virtual void VSlot39();
  virtual void VSlot40();
  virtual void VSlot41();
  virtual void VSlot42();
  virtual void VSlot43();
  virtual void VSlot44();
  virtual void VSlot45();
  virtual void VSlot46();
  virtual void VSlot47();
  virtual void VSlot48();
  virtual void VSlot49();
  virtual void VSlot50();
  virtual void VSlot51();
  virtual void VSlot52();
  virtual void VSlot53();
  virtual void VSlot54();
  virtual void VSlot55();
  virtual void VSlot56();
  virtual void VSlot57();
  virtual void VSlot58();
  virtual void VSlot59();
  virtual void VSlot60();
  virtual void VSlot61();
  virtual void VSlot62();
  virtual void VSlot63();
  virtual void VSlot64();
  virtual void VSlot65();
  virtual void VSlot66();
  virtual void VSlot67();
  virtual void VSlot68();
  virtual void VSlot69();
  virtual void VSlot70();
  virtual void VSlot71();
  virtual void VSlot72();
  virtual void VSlot73();
  virtual void VSlot74();
  virtual void VSlot75();
  virtual void VSlot76();
  virtual void VSlot77();
  virtual void VSlot78();
  virtual void VSlot79();
  virtual void VSlot80();
  virtual void VSlot81();
  virtual void VSlot82();
  virtual void VSlot83();
  virtual void VSlot84();
  virtual void VSlot85();
  virtual void VSlot86();
  virtual void VSlot87();
  virtual void VSlot88();
  virtual void VSlot89();
  virtual void VSlot90();
  virtual void VSlot91();
  virtual void VSlot92();
  virtual void VSlot93();
  virtual void VSlot94();
  virtual void VSlot95();
  virtual void VSlot96();
  virtual void VSlot97();
  virtual void VSlot98();
  virtual void VSlot99();
  virtual void VSlot100();
  virtual void VSlot101();
  virtual void VSlot102();
  virtual void VSlot103();
  virtual void VSlot104();
  virtual void VSlot105();
  virtual void VSlot106();
  virtual void VSlot107();
  virtual void VSlot108();
  virtual void VSlot109();
  virtual void VSlot110();
  virtual void VSlot111();
  virtual void VSlot112();
  virtual void VSlot113();
  virtual void VSlot114();
  virtual void VSlot115();
  virtual void VSlot116();
  virtual void VSlot117();
  virtual void VSlot118();
  virtual void VSlot119();
  virtual void VSlot120();
  virtual void VSlot121();
  virtual void VSlot122();
  virtual void VSlot123();
  virtual void VSlot124();
  virtual void VSlot125();
  virtual void VSlot126();
  virtual void VSlot127();
  virtual void BeginStatement();
  virtual void EndStatement();
};
struct Parser {
  char pad[8]; void* m_state; void* m_compilerState; void* m_lexer; CompilerParseAcceptor* m_acceptor;
    void parseChunk();
};
void hkbInternal_hks_Parser_enterLevel(Parser* p);
int hkbInternal_hks_Parser_isFollowBlock(const Parser* p);
int hkbInternal_hks_Parser_parseStatement(Parser* p);
void hkbInternal_hks_Parser_skipOptionalToken(Parser* p, int tok);
void hkbInternal_hks_Parser_leaveLevel(Parser* p);
void Parser::parseChunk()
{
  hkbInternal_hks_Parser_enterLevel(this);
  int last = 0;
  while (!last) {
    if (hkbInternal_hks_Parser_isFollowBlock(this)) break;
    m_acceptor->BeginStatement();
    last = hkbInternal_hks_Parser_parseStatement(this);
    hkbInternal_hks_Parser_skipOptionalToken(this, 0x3b);
    m_acceptor->EndStatement();
  }
  hkbInternal_hks_Parser_leaveLevel(this);
}
}   // namespace ns_hkbInternal_hks_Parser_parseChunk

// @f4 0x141a200c0  Havok/script/vm/virtualmachine/compiler/compilerparser.cpp:119
namespace ns_hkbInternal_hks_Parser_parseConditional {
struct Parser;
struct CompilerParseAcceptor;

struct Parser
{
    uint8_t pad0[0x20];
    CompilerParseAcceptor* m20; // +0x20
    void parseConditional();
};

struct CompilerParseAcceptor
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
};

void hkbInternal_hks_Parser_parseExpression(void*);

void Parser::parseConditional()
{
    m20->vf133();
    hkbInternal_hks_Parser_parseExpression(this);
    m20->vf134();
}
}   // namespace ns_hkbInternal_hks_Parser_parseConditional

// @f4 0x141a20100  Havok/script/vm/virtualmachine/compiler/compilerparser.cpp:127
namespace ns_hkbInternal_hks_Parser_parseBlock {
struct Parser;
struct CompilerParseAcceptor;

struct Parser
{
    uint8_t pad0[0x20];
    CompilerParseAcceptor* m20; // +0x20
    void parseBlock();
};

struct CompilerParseAcceptor
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3(int);
    virtual void vf4();
};

void hkbInternal_hks_Parser_parseChunk(void*);

void Parser::parseBlock()
{
    m20->vf3(0);
    hkbInternal_hks_Parser_parseChunk(this);
    m20->vf4();
}
}   // namespace ns_hkbInternal_hks_Parser_parseBlock

// @f4 0x141a20140  Havok/script/vm/virtualmachine/compiler/compilerparser.cpp:136
namespace ns_hkbInternal_hks_Parser_parseIfTestThen {
struct Node
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
};

struct Parser
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    Node* node;
    void parseIfTestThen();
};

void hkbInternal_hks_CompilerLexer_readToken(void* self);
void hkbInternal_hks_Parser_parseConditional(void* self);
void hkbInternal_hks_Parser_checkExpectedToken(void* self, int flags);
void hkbInternal_hks_Parser_parseBlock(void* self);

void Parser::parseIfTestThen()
{
    node->unk28();
    hkbInternal_hks_CompilerLexer_readToken(unk18);
    hkbInternal_hks_Parser_parseConditional(this);
    hkbInternal_hks_Parser_checkExpectedToken(this, 0x400012);
    node->unk30();
    hkbInternal_hks_Parser_parseBlock(this);
    node->unk38();
}
}   // namespace ns_hkbInternal_hks_Parser_parseIfTestThen

// @f4 0x141a201a0  Havok/script/vm/virtualmachine/compiler/compilerparser.cpp:149
namespace ns_hkbInternal_hks_Parser_parseIf {
namespace hkbInternal { namespace hks {

struct CompilerToken { uint32_t type; };

class CompilerLexer
{
public:
    void readToken();
};

class CompilerParseAcceptor
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
};

class CompilerStateInterface;
class lua_State;

class Parser
{
public:
protected:
    void parseIf(unsigned int firstLine);
    void parseBlock();
    void parseIfTestThen();
    void checkExectedClosing(int a, int b, unsigned int line);
    void* m_pad; lua_State* m_state_;
    CompilerStateInterface* m_compilerState;
    CompilerLexer* m_lexer;
    CompilerParseAcceptor* m_acceptor;
};

} }

hkbInternal::hks::CompilerToken* hkbInternal_hks_CompilerLexer_getCurrentToken(hkbInternal::hks::CompilerLexer* lexer);

// src: PC_PDB_2019 0x141a201a0
void hkbInternal::hks::Parser::parseIf(unsigned int firstLine)
{
    m_acceptor->v8();
    parseIfTestThen();
    while (hkbInternal_hks_CompilerLexer_getCurrentToken(m_lexer)->type == 0x400005)
    {
        m_acceptor->v9();
        parseIfTestThen();
    }
    if (hkbInternal_hks_CompilerLexer_getCurrentToken(m_lexer)->type == 0x400004)
    {
        m_acceptor->v10();
        m_lexer->readToken();
        parseBlock();
        m_acceptor->v11();
    }
    else
    {
        m_acceptor->v12();
    }
    checkExectedClosing(0x40000a, 0x400006, firstLine);
}
}   // namespace ns_hkbInternal_hks_Parser_parseIf

// @f4 0x141a20260  Havok/script/vm/virtualmachine/compiler/compilerparser.cpp:175
namespace ns_hkbInternal_hks_Parser_parseWhile {
struct Parser;
struct CompilerParseAcceptor;

struct Parser
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
    CompilerParseAcceptor* m_acceptor; // +0x20
    void parseWhile(unsigned int apArg2);
};

struct CompilerParseAcceptor
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13(int);
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
};

void hkbInternal_hks_CompilerLexer_readToken(void*);
void hkbInternal_hks_Parser_parseConditional(void*);
void hkbInternal_hks_Parser_parseBlock(void*);
void hkbInternal_hks_Parser_checkExpectedToken(void*, int);
void hkbInternal_hks_Parser_checkExectedClosing(void*, int, int, int);

void Parser::parseWhile(unsigned int firstLine)
{
    m_acceptor->vf13(firstLine);
    hkbInternal_hks_CompilerLexer_readToken(m18);
    m_acceptor->vf15();
    hkbInternal_hks_Parser_parseConditional(this);
    m_acceptor->vf16();
    m_acceptor->vf17();
    hkbInternal_hks_Parser_checkExpectedToken(this, 0x400003);
    hkbInternal_hks_Parser_parseBlock(this);
    m_acceptor->vf18();
    hkbInternal_hks_Parser_checkExectedClosing(this, 0x400015, 0x400015 - 0xf, firstLine);
    m_acceptor->vf14();
}
}   // namespace ns_hkbInternal_hks_Parser_parseWhile

// @f4 0x141a20300  Havok/script/vm/virtualmachine/compiler/compilerparser.cpp:191
namespace ns_hkbInternal_hks_Parser_parseForBody {
struct Parser;
struct CompilerParseAcceptor;

struct Parser
{
    uint8_t pad0[0x20];
    CompilerParseAcceptor* m20; // +0x20
    void parseForBody();
};

struct CompilerParseAcceptor
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
};

void hkbInternal_hks_Parser_parseBlock(void*);
void hkbInternal_hks_Parser_checkExpectedToken(void*, int);

void Parser::parseForBody()
{
    m20->vf21();
    hkbInternal_hks_Parser_checkExpectedToken(this, 0x400003);
    m20->vf22();
    hkbInternal_hks_Parser_parseBlock(this);
    m20->vf23();
}
}   // namespace ns_hkbInternal_hks_Parser_parseForBody

// @f4 0x141a20360  Havok/script/vm/virtualmachine/compiler/compilerparser.cpp:204
namespace ns_hkbInternal_hks_Parser_parseForNumeric {
// src: PC_PDB_2019 0x141a20360
namespace hkbInternal {
namespace hks {
struct InternString;
struct Token { int type; int pad; void* value; };
class CompilerLexer { public: void readToken(); };
}
}
extern "C" hkbInternal::hks::Token* hkbInternal_hks_CompilerLexer_getCurrentToken(hkbInternal::hks::CompilerLexer* lexer);
namespace hkbInternal {
namespace hks {
class CompilerParseAcceptor {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void s24(unsigned int line);
    virtual void v25();
    virtual void s26(void* it);
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void s135(void* it, void* ty);
};
class lua_State;
class CompilerStateInterface;
class Parser {
protected:
    void parseForNumeric(InternString* firstIterator, InternString* firstIteratorType, unsigned int firstLine);
    void checkExpectedToken(int token);
    void parseSingleExpression();
    void parseForBody();
private:
    char pad0[8];
    lua_State* m_state;
    CompilerStateInterface* m_compilerState;
    CompilerLexer* m_lexer;
    CompilerParseAcceptor* m_acceptor;
    unsigned int m_numLevels;
    InternString* m_internedSource;
};
void Parser::parseForNumeric(InternString* firstIterator, InternString* firstIteratorType, unsigned int firstLine)
{
    m_acceptor->s24(firstLine);
    if (firstIteratorType) m_acceptor->s135(firstIterator, firstIteratorType);
    else m_acceptor->s26(firstIterator);
    checkExpectedToken(0x3d);
    m_acceptor->v27();
    parseSingleExpression();
    m_acceptor->v28();
    checkExpectedToken(0x2c);
    m_acceptor->v29();
    parseSingleExpression();
    m_acceptor->v30();
    CompilerLexer* lx = m_lexer;
    if (hkbInternal_hks_CompilerLexer_getCurrentToken(lx)->type == 0x2c) {
        lx->readToken();
        m_acceptor->v31();
        parseSingleExpression();
        m_acceptor->v32();
    } else {
        m_acceptor->v33();
    }
    parseForBody();
    m_acceptor->v25();
}
}
}
}   // namespace ns_hkbInternal_hks_Parser_parseForNumeric

// @f4 0x141a20480  Havok/script/vm/virtualmachine/compiler/compilerparser.cpp:252
namespace ns_hkbInternal_hks_Parser_parseForList {
typedef uint64_t vfunc_t(...);

namespace hkbInternal {
namespace hks {
class CompilerLexer;
class CompilerToken;
class InternString;
class Parser;
}
}
namespace hkbInternal {
namespace hks {
class CompilerLexer {
public:
    void readToken();
    hkbInternal::hks::CompilerToken const & peekNextToken();
};
class Parser {
protected:
    void parseForBody();
    void parseForList(hkbInternal::hks::InternString * firstIterator, hkbInternal::hks::InternString * firstIteratorType);
    unsigned int parseExpressionList();
    void signalTokenExpectedError(int);
    void checkExpectedToken(int);
    void checkCurrentToken(int);
};
}
}

uint64_t hkbInternal_hks_CompilerLexer_getCurrentToken(uint8_t *);

// src: PC_PDB_2019 0x141a20480
void hkbInternal::hks::Parser::parseForList(hkbInternal::hks::InternString * firstIterator, hkbInternal::hks::InternString * firstIteratorType)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)firstIterator;
    uint8_t * a2 = (uint8_t *)firstIteratorType;
    int v1;
    int64_t *v2;
    uint8_t *this_00;
    uint64_t v3;
    uint32_t v4;
    int *currentToken;
    int64_t v6;
    uint8_t *v7;
    int64_t currentToken2;

    (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(self + 0x20) + 0x110)))(*(int64_t **)(self + 0x20));
    (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(self + 0x20) + 0x120)))(*(int64_t **)(self + 0x20));
    v2 = *(int64_t **)(self + 0x20);
    if (a2 != (uint8_t *)0x0) {
        (*(vfunc_t *)(*(vfunc_t **)(*v2 + 0x440)))(v2,a1,a2);
    }
    else {
        (*(vfunc_t *)(*(vfunc_t **)(*v2 + 0x130)))(v2,a1);
    }
    this_00 = *(uint8_t **)(self + 0x18);
    currentToken = (int *)hkbInternal_hks_CompilerLexer_getCurrentToken(this_00);
    v1 = *currentToken;
    while (v1 == 0x2c) {
        ((hkbInternal::hks::CompilerLexer *)(this_00))->readToken();
        currentToken = (int *)hkbInternal_hks_CompilerLexer_getCurrentToken((uint8_t *)(*(uint64_t *)(self + 0x18)));
        if (*currentToken != 0x400022) {
            ((hkbInternal::hks::Parser *)(self))->signalTokenExpectedError(0x400022);
        }
        v6 = hkbInternal_hks_CompilerLexer_getCurrentToken((uint8_t *)(*(uint64_t *)(self + 0x18)));
        v3 = *(uint64_t *)(v6 + 8);
        v7 = ((uint8_t *)&(((hkbInternal::hks::CompilerLexer *)(*(uint8_t **)(self + 0x18)))->peekNextToken()));
        if (*(int *)v7 == 0x3a) {
            ((hkbInternal::hks::CompilerLexer *)(*(uint8_t **)(self + 0x18)))->readToken();
            ((hkbInternal::hks::CompilerLexer *)(*(uint8_t **)(self + 0x18)))->readToken();
            ((hkbInternal::hks::Parser *)(self))->checkCurrentToken(0x400022);
            v2 = *(int64_t **)(self + 0x20);
            v6 = *v2;
            currentToken2 = hkbInternal_hks_CompilerLexer_getCurrentToken((uint8_t *)(*(uint64_t *)(self + 0x18)));
            (*(vfunc_t *)(*(vfunc_t **)(v6 + 0x440)))(v2,v3,*(uint64_t *)(currentToken2 + 8));
        }
        else {
            (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(self + 0x20) + 0x130)))(*(int64_t **)(self + 0x20),v3);
        }
        ((hkbInternal::hks::CompilerLexer *)(*(uint8_t **)(self + 0x18)))->readToken();
        this_00 = *(uint8_t **)(self + 0x18);
        currentToken = (int *)hkbInternal_hks_CompilerLexer_getCurrentToken(this_00);
        v1 = *currentToken;
    }
    (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(self + 0x20) + 0x128)))(*(int64_t **)(self + 0x20));
    ((hkbInternal::hks::Parser *)(self))->checkExpectedToken(0x40000b);
    (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(self + 0x20) + 0x138)))(*(int64_t **)(self + 0x20));
    v6 = **(int64_t **)(self + 0x20);
    v4 = ((hkbInternal::hks::Parser *)(self))->parseExpressionList();
    (*(vfunc_t *)(*(vfunc_t **)(v6 + 0x140)))(*(uint64_t *)(self + 0x20),v4);
    ((hkbInternal::hks::Parser *)(self))->parseForBody();

    (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(self + 0x20) + 0x118)))(*(int64_t **)(self + 0x20));
    return;
}
}   // namespace ns_hkbInternal_hks_Parser_parseForList

// @f4 0x141a20620  Havok/script/vm/virtualmachine/compiler/compilerparser.cpp:308
namespace ns_hkbInternal_hks_Parser_parseFor {
// src: PC_PDB_2019 0x141a20620
namespace hkbInternal {
namespace hks {
class InternString;
struct Token { int type; int pad; void* value; };
class CompilerLexer { public: void readToken(); unsigned int getLineNumber() const; };
}
}
extern "C" void hkbInternal_hks_CompilerLexer_readToken(hkbInternal::hks::CompilerLexer* lexer);
extern "C" hkbInternal::hks::Token* hkbInternal_hks_CompilerLexer_getCurrentToken(hkbInternal::hks::CompilerLexer* lexer);
extern "C" const char str_or_expected[];
extern "C" void hkbInternal_hks_Parser_signalError(void*, const char*);
extern "C" void hkbInternal_hks_Parser_parseForList(void*, void*, void*);
extern "C" void hkbInternal_hks_Parser_parseForNumeric(void*, void*, void*, unsigned int);
extern "C" void hkbInternal_hks_Parser_checkExectedClosing(void*, unsigned int, unsigned int, unsigned int);
extern "C" void hkbInternal_hks_Parser_checkCurrentToken(void*, int);
namespace hkbInternal {
namespace hks {
class CompilerParseAcceptor {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void s19();
    virtual void s20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void s24(unsigned int line); virtual void v25(); virtual void s26(void* it);
    virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30();
    virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38();
    virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42();
    virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46();
    virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50();
    virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58();
    virtual void v59(); virtual void v60(); virtual void v61(); virtual void v62();
    virtual void v63(); virtual void v64(); virtual void v65(); virtual void v66();
    virtual void v67(); virtual void v68(); virtual void v69(); virtual void v70();
    virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74();
    virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78();
    virtual void v79(); virtual void v80(); virtual void v81(); virtual void v82();
    virtual void v83(); virtual void v84(); virtual void v85(); virtual void v86();
    virtual void v87(); virtual void v88(); virtual void v89(); virtual void v90();
    virtual void v91(); virtual void v92(); virtual void v93(); virtual void v94();
    virtual void v95(); virtual void v96(); virtual void v97(); virtual void v98();
    virtual void v99(); virtual void v100(); virtual void v101(); virtual void v102();
    virtual void v103(); virtual void v104(); virtual void v105(); virtual void v106();
    virtual void v107(); virtual void v108(); virtual void v109(); virtual void v110();
    virtual void v111(); virtual void v112(); virtual void v113(); virtual void v114();
    virtual void v115(); virtual void v116(); virtual void v117(); virtual void v118();
    virtual void v119(); virtual void v120(); virtual void v121(); virtual void v122();
    virtual void v123(); virtual void v124(); virtual void v125(); virtual void v126();
    virtual void v127(); virtual void v128(); virtual void v129(); virtual void v130();
    virtual void v131(); virtual void v132(); virtual void v133(); virtual void v134();
    virtual void s135(void* it, void* ty);
};
class lua_State;
class CompilerStateInterface;
class Parser {
public:
    void signalError(const char* msg);
protected:
    void parseFor(unsigned int firstLine);
    void checkCurrentToken(int token);
    void parseForList(InternString* a, InternString* b);
    void checkExectedClosing(int a, int b, unsigned int line);
    void parseForNumeric(InternString* firstIterator, InternString* firstIteratorType, unsigned int firstLine);
    void checkExpectedToken(int token);
    void parseSingleExpression();
    void parseForBody();
private:
    char pad0[8];
    lua_State* m_state;
    CompilerStateInterface* m_compilerState;
    CompilerLexer* m_lexer;
    CompilerParseAcceptor* m_acceptor;
    unsigned int m_numLevels;
    InternString* m_internedSource;
};
struct Wlx { CompilerLexer* p; };
void Parser::parseFor(unsigned int firstLine)
{
    unsigned int line = this->m_lexer->getLineNumber();
    this->m_acceptor->s19();
    this->m_lexer->readToken();
    checkCurrentToken(0x400022);
    InternString* it = (InternString*)hkbInternal_hks_CompilerLexer_getCurrentToken(this->m_lexer)->value;
    this->m_lexer->readToken();
    Wlx wlx = { this->m_lexer };
    InternString* ty = 0;
    if (hkbInternal_hks_CompilerLexer_getCurrentToken(wlx.p)->type == 0x3a) {
        wlx.p->readToken();
        checkCurrentToken(0x400022);
        ty = (InternString*)hkbInternal_hks_CompilerLexer_getCurrentToken(this->m_lexer)->value;
        hkbInternal_hks_CompilerLexer_readToken(this->m_lexer);
    }
    int t = hkbInternal_hks_CompilerLexer_getCurrentToken(this->m_lexer)->type;
    switch (t) {
    case 0x2c:
        break;
    case 0x3d:
        hkbInternal_hks_Parser_parseForNumeric(this, it, ty, line);
        goto done;
    case 0x40000b:
        break;
    default:
        hkbInternal_hks_Parser_signalError(this, str_or_expected);
        goto done;
    }
    hkbInternal_hks_Parser_parseForList(this, it, ty);
done:
    checkExectedClosing(0x400008, 0x400006, firstLine);
    this->m_acceptor->s20();
}
}
}
}   // namespace ns_hkbInternal_hks_Parser_parseFor

// @f4 0x141a20760  Havok/script/vm/virtualmachine/compiler/compilerparser.cpp:347
namespace ns_hkbInternal_hks_Parser_parseRepeat {
struct Parser;
struct CompilerParseAcceptor;

struct Parser
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
    CompilerParseAcceptor* m20; // +0x20
    void parseRepeat(unsigned int apArg2);
};

struct CompilerParseAcceptor
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41(int);
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
};

void hkbInternal_hks_CompilerLexer_readToken(void*);
void hkbInternal_hks_Parser_parseChunk(void*);
void hkbInternal_hks_Parser_parseConditional(void*);
void hkbInternal_hks_Parser_checkExectedClosing(void*, int, int, int);

void Parser::parseRepeat(unsigned int lineNumber)
{
    m20->vf41(lineNumber);
    hkbInternal_hks_CompilerLexer_readToken(m18);
    m20->vf43();
    hkbInternal_hks_Parser_parseChunk(this);
    m20->vf44();
    hkbInternal_hks_Parser_checkExectedClosing(this, 0x400010, 0x400010 + 4, lineNumber);
    m20->vf45();
    hkbInternal_hks_Parser_parseConditional(this);
    m20->vf46();
    m20->vf42();
}
}   // namespace ns_hkbInternal_hks_Parser_parseRepeat

// @f4 0x141a20800  Havok/script/vm/virtualmachine/compiler/compilerparser.cpp:367
namespace ns_hkbInternal_hks_Parser_parseFunctionName {
typedef uint64_t code_t(...);

void hkbInternal_hks_CompilerLexer_readToken(uint64_t);
int64_t hkbInternal_hks_CompilerLexer_getCurrentToken(int64_t a1);
void hkbInternal_hks_Parser_checkCurrentToken(int64_t a1,int a2);

uint64_t hkbInternal_hks_Parser_parseFunctionName(int64_t self)
{
  int32_t i1;
  int64_t *pl2;
  int64_t l3;
  uint64_t u4;
  int64_t currentToken;
  int * __restrict pi6;
  uint64_t res;

  hkbInternal_hks_Parser_checkCurrentToken(self,0x400022);
  l3 = **(int64_t **)(self + 0x20);
  pl2 = *(int64_t **)(self + 0x20);
  currentToken = hkbInternal_hks_CompilerLexer_getCurrentToken(*(uint64_t *)(self + 0x18));
  (**(code_t **)(l3 + 0x188))(pl2,*(uint64_t *)(currentToken + 8));
  hkbInternal_hks_CompilerLexer_readToken(*(uint64_t *)(self + 0x18));
  u4 = *(uint64_t *)(self + 0x18);
  pi6 = (int *)hkbInternal_hks_CompilerLexer_getCurrentToken(u4);
  i1 = *pi6;
  while (i1 == 0x2e) {
    hkbInternal_hks_CompilerLexer_readToken(u4);
    hkbInternal_hks_Parser_checkCurrentToken(self,0x400022);
    pl2 = *(int64_t **)(self + 0x20);
    l3 = *pl2;
    currentToken = hkbInternal_hks_CompilerLexer_getCurrentToken(*(uint64_t *)(self + 0x18));
    (**(code_t **)(l3 + 400))(pl2,*(uint64_t *)(currentToken + 8));
    hkbInternal_hks_CompilerLexer_readToken(*(uint64_t *)(self + 0x18));
    u4 = *(uint64_t *)(self + 0x18);
    pi6 = (int *)hkbInternal_hks_CompilerLexer_getCurrentToken(u4);
    i1 = *pi6;
  }
  u4 = *(uint64_t *)(self + 0x18);
  pi6 = (int *)hkbInternal_hks_CompilerLexer_getCurrentToken(u4);
  res = 0;
  if (*pi6 == 0x3a) {
    hkbInternal_hks_CompilerLexer_readToken(u4);
    hkbInternal_hks_Parser_checkCurrentToken(self,0x400022);
    pl2 = *(int64_t **)(0x20 + self);
    l3 = *pl2;
    currentToken = hkbInternal_hks_CompilerLexer_getCurrentToken(*(uint64_t *)(0x18 + self));
    (**(code_t **)(l3 + 0x198))(pl2,*(uint64_t *)(currentToken + 8));
    hkbInternal_hks_CompilerLexer_readToken(*(uint64_t *)(0x18 + self));
    res = 1;
  }
  return res;
}
}   // namespace ns_hkbInternal_hks_Parser_parseFunctionName

// @f4 0x141a20920  Havok/script/vm/virtualmachine/compiler/compilerparser.cpp:398
namespace ns_hkbInternal_hks_Parser_parseFunctionBody {
namespace hkbInternal
{
    struct lua_State;
}
namespace hkbInternal { namespace hks
{
    class CompilerLexer;
    class CompilerParseAcceptor;
    class CompilerStateInterface;
    class CompilerToken;
    class InternString;
    class HksCharacterBuffer;
    class CompilerReader;
    struct Method;
}}


namespace hkbInternal { namespace hks
{
    class CompilerTokens
    {
    public:
        static const int c_firstTokenId;
    };
}}


namespace hkbInternal { namespace hks
{
    class BinOperatorEnum
    {
    };
}}


namespace hkbInternal { namespace hks
{
    class UnOperatorEnum
    {
    };
}}


namespace hkbInternal { namespace hks
{
    class CompilerToken
    {
    public:
        CompilerToken(int id, unsigned __int64 literal);
        CompilerToken(int id, float number);
        CompilerToken(int tokId);
        CompilerToken(hkbInternal::lua_State* s, int tokenId, const hkbInternal::hks::HksCharacterBuffer& buffer);
        CompilerToken(char n);
        CompilerToken();

        int m_id;
        unsigned char unknown004[0x4];
        union
        {
            float m_number;
            hkbInternal::hks::InternString* m_string;
            unsigned __int64 m_literalInt;
        };
    };
}}


namespace hkbInternal { namespace hks
{
    class CompilerParseAcceptor
    {
    public:
        virtual ~CompilerParseAcceptor();
        virtual void onParseStart() = 0;
        virtual void onParseEnd() = 0;
        virtual void onEnterBlock(const int) = 0;
        virtual void onLeaveBlock() = 0;
        virtual void onIfBranch() = 0;
        virtual void onIfThenStart() = 0;
        virtual void onIfThenEnd() = 0;
        virtual void onIfStart() = 0;
        virtual void onElseifStart() = 0;
        virtual void onElseStart() = 0;
        virtual void onElseEnd() = 0;
        virtual void onIfEnd() = 0;
        virtual void onWhileStart() = 0;
        virtual void onWhileEnd() = 0;
        virtual void onWhileConditionStart() = 0;
        virtual void onWhileConditionEnd() = 0;
        virtual void onWhileBodyStart() = 0;
        virtual void onWhileBodyEnd() = 0;
        virtual void onForStart() = 0;
        virtual void onForEnd() = 0;
        virtual void onForBody() = 0;
        virtual void onForBodyStart() = 0;
        virtual void onForBodyEnd() = 0;
        virtual void onForNumericStart(const unsigned int) = 0;
        virtual void onForNumericEnd() = 0;
        virtual void onForNumericIterator(hkbInternal::hks::InternString*) = 0;
        virtual void onForNumericInitValueStart() = 0;
        virtual void onForNumericInitValueEnd() = 0;
        virtual void onForNumericLimitValueStart() = 0;
        virtual void onForNumericLimitValueEnd() = 0;
        virtual void onForNumericStepValueStart() = 0;
        virtual void onForNumericStepValueEnd() = 0;
        virtual void onForNumericDefaultStep() = 0;
        virtual void onForListStart() = 0;
        virtual void onForListEnd() = 0;
        virtual void onForListIteratorsStart() = 0;
        virtual void onForListIteratorsEnd() = 0;
        virtual void onForListIterator(hkbInternal::hks::InternString*) = 0;
        virtual void onForListIterSourceStart() = 0;
        virtual void onForListIterSourceEnd(const unsigned int) = 0;
        virtual void onRepeatStart() = 0;
        virtual void onRepeatEnd() = 0;
        virtual void onRepeatBodyStart() = 0;
        virtual void onRepeatBodyEnd() = 0;
        virtual void onRepeatConditionalStart() = 0;
        virtual void onRepeatConditionalEnd() = 0;
        virtual void onFunctionStart() = 0;
        virtual void onFunctionEnd(const unsigned int) = 0;
        virtual void onFunctionFirstName(hkbInternal::hks::InternString*) = 0;
        virtual void onFunctionNameField(hkbInternal::hks::InternString*) = 0;
        virtual void onFunctionNeedsSelf(hkbInternal::hks::InternString*) = 0;
        virtual void onFunctionArglistStart() = 0;
        virtual void onFunctionArglistEnd() = 0;
        virtual void onFunctionParam(hkbInternal::hks::InternString*) = 0;
        virtual void onFunctionParamVararg() = 0;
        virtual void onFunctionArglistEmpty() = 0;
        virtual void onFunctionBodyStart() = 0;
        virtual void onFunctionBodyEnd() = 0;
        virtual void onFunctionCall() = 0;
        virtual void onLocalFunctionStart() = 0;
        virtual void onLocalFunctionName(hkbInternal::hks::InternString*) = 0;
        virtual void onLocalFunctionEnd() = 0;
        virtual void onLocalDefStart() = 0;
        virtual void onLocalDefEnd() = 0;
        virtual void onLocalDefined(hkbInternal::hks::InternString*) = 0;
        virtual void onLocalDefAssignmentStart() = 0;
        virtual void onLocalDefAssignmentEnd(const unsigned int) = 0;
        virtual void onLocalDefNoAssignment() = 0;
        virtual void onReturnEmpty() = 0;
        virtual void onReturnListStart() = 0;
        virtual void onReturnListEnd(const unsigned int) = 0;
        virtual void onBreak() = 0;
        virtual void onPrefixSubExpressionStart() = 0;
        virtual void onPrefixSubExpressionEnd() = 0;
        virtual void onPrefixIdent(hkbInternal::hks::InternString*) = 0;
        virtual void onFieldSeparator() = 0;
        virtual void onField(hkbInternal::hks::InternString*) = 0;
        virtual void onIndexStart() = 0;
        virtual void onIndexEnd() = 0;
        virtual void onFunctionArgumentsStart() = 0;
        virtual void onFunctionArgumentsEnd(const unsigned int) = 0;
        virtual void onFunctionArgumentsEmpty() = 0;
        virtual void onFunctionArgumentsTable() = 0;
        virtual void onFunctionArgumentsLiteral(hkbInternal::hks::InternString*) = 0;
        virtual void onFunctionArgumentsListStart() = 0;
        virtual void onFunctionArgumentsListEnd() = 0;
        virtual void onFunctionBodystatStart(const int, const unsigned int) = 0;
        virtual void onFunctionBodystatEnd() = 0;
        virtual void onFunctionNameParsed() = 0;
        virtual void onConstructorStart() = 0;
        virtual void onConstructorEnd() = 0;
        virtual void onConstructorNextField() = 0;
        virtual void onConstructorListFieldStart() = 0;
        virtual void onConstructorListFieldEnd() = 0;
        virtual void onRecordFieldStart() = 0;
        virtual void onRecordFieldEnd() = 0;
        virtual void onRecordFieldIdent(hkbInternal::hks::InternString*) = 0;
        virtual void onRecordFieldAssignment() = 0;
        virtual void onExpressionStart() = 0;
        virtual void onExpressionEnd() = 0;
        virtual void onExpressionNumber(const float) = 0;
        virtual void onExpressionString(hkbInternal::hks::InternString*) = 0;
        virtual void onExpressionIntLiteral(const unsigned __int64, const int) = 0;
        virtual void onExpressionNil() = 0;
        virtual void onExpressionTrue() = 0;
        virtual void onExpressionFalse() = 0;
        virtual void onExpressionDots() = 0;
        virtual void onExpressionListNext() = 0;
        virtual void onSingleExpressionStart() = 0;
        virtual void onSingleExpressionEnd() = 0;
        virtual void onSubexpressionStart() = 0;
        virtual void onUnaryOperatorStart(const unsigned int) = 0;
        virtual void onUnaryOperatorEnd(const unsigned int) = 0;
        virtual void onInfixOperatorStart(const unsigned int) = 0;
        virtual void onInfixOperatorEnd(const unsigned int) = 0;
        virtual void onSubexpressionEnd() = 0;
        virtual void onExpressionIndexStart() = 0;
        virtual void onExpressionIndexEnd() = 0;
        virtual void onPrimaryExpressionStart() = 0;
        virtual void onPrimaryExpressionEnd() = 0;
        virtual void onSelfCall(hkbInternal::hks::InternString*) = 0;
        virtual void onAssignmentStart(const unsigned int) = 0;
        virtual void onAssignmentEnd(const unsigned int) = 0;
        virtual void onAssignmentNextStart() = 0;
        virtual void onAssignmentNextEnd() = 0;
        virtual void onAssignmentBodyStart() = 0;
        virtual void onAssignmentBodyEnd(const unsigned int) = 0;
        virtual void onStatementStart() = 0;
        virtual void onStatementEnd() = 0;
        virtual void onSimpleStatementStart() = 0;
        virtual void onSimpleStatementEnd() = 0;
        virtual void onSimpleStatementFuncall() = 0;
        virtual void onConditionalStart() = 0;
        virtual void onConditionalEnd() = 0;
        virtual void onForNumericIteratorTyped(hkbInternal::hks::InternString*, hkbInternal::hks::InternString*) = 0;
        virtual void onForListIteratorTyped(hkbInternal::hks::InternString*, hkbInternal::hks::InternString*) = 0;
        virtual void onFunctionParamTyped(hkbInternal::hks::InternString*, hkbInternal::hks::InternString*) = 0;
        virtual void onLocalDefinedTyped(hkbInternal::hks::InternString*, hkbInternal::hks::InternString*) = 0;
        virtual void onDefstruct(hkbInternal::hks::InternString*) = 0;
        virtual void onDefstructBacktable() = 0;
        virtual void onDefstructMetaslot(hkbInternal::hks::InternString*) = 0;
        virtual void onDefstructDefSlot(hkbInternal::hks::InternString*, hkbInternal::hks::InternString*) = 0;
        virtual void onDefstructEnd() = 0;
        virtual void onMkStructStart(hkbInternal::hks::InternString*) = 0;
        virtual void onMkStructEnd() = 0;
        virtual hkbInternal::hks::Method* getCompiledFunction() = 0;
        virtual hkbInternal::hks::CompilerStateInterface* setStateInterface(hkbInternal::hks::CompilerStateInterface*) = 0;
    };
}}


namespace hkbInternal { namespace hks
{
    class CompilerLexer : public hkbInternal::hks::CompilerTokens
    {
    public:
        CompilerLexer(hkbInternal::lua_State* s, hkbInternal::hks::CompilerReader reader, const char* sourceName, hkbInternal::hks::CompilerStateInterface* stateInterface);

        void readToken();
        const hkbInternal::hks::CompilerToken& peekNextToken();

        const hkbInternal::hks::CompilerToken& hkbInternal_hks_CompilerLexer_getCurrentToken() const;

        static const unsigned __int64 c_maxKeywordLen;
        static const char* const c_tokenNames[0];
        static const unsigned __int64 c_numKeywordTokens;

        hkbInternal::lua_State* const m_state;
        unsigned char unknown008[0x90];
    };
}}


namespace hkbInternal { namespace hks
{
    class Parser : public hkbInternal::hks::CompilerTokens, public hkbInternal::hks::BinOperatorEnum, public hkbInternal::hks::UnOperatorEnum
    {
    public:
        struct OperatorPriorityDesc;

        void operator=(const hkbInternal::hks::Parser&);
        Parser(hkbInternal::lua_State* state, hkbInternal::hks::CompilerLexer* lexer, hkbInternal::hks::CompilerParseAcceptor* acceptor, hkbInternal::hks::CompilerStateInterface* stateInterface);
        ~Parser();

        void signalError(const char* message);
    protected:
        void parseChunk();
        void parseFunctionBody(const int needsSelf, const unsigned int lineNumber);
        void checkExpectedToken(const int expected);
        void checkCurrentToken(const int expected);
        void checkExectedClosing(const int openToken, const int expectedClose, const unsigned int lineStarted);

    public:
        static const unsigned int c_unaryPriority;
        static const hkbInternal::hks::Parser::OperatorPriorityDesc c_opPriority[0];

        hkbInternal::lua_State* const m_state;
        hkbInternal::hks::CompilerStateInterface* const m_compilerState;
        hkbInternal::hks::CompilerLexer* const m_lexer;
        hkbInternal::hks::CompilerParseAcceptor* const m_acceptor;
        unsigned int m_numLevels;
        unsigned int unknown02c;
        hkbInternal::hks::InternString* m_internedSource;
    };
}}

// src: PC_PDB_2019 0x141a20920
void hkbInternal::hks::Parser::parseFunctionBody(const int needsSelf, const unsigned int lineNumber)
{
    m_acceptor->onFunctionBodystatStart(needsSelf, lineNumber);
    checkExpectedToken(0x28);
    if (m_lexer->hkbInternal_hks_CompilerLexer_getCurrentToken().m_id != 0x29)
    {
        m_acceptor->onFunctionArglistStart();
        while (true)
        {
            CompilerLexer* lexer = m_lexer;
            const CompilerToken& token = lexer->hkbInternal_hks_CompilerLexer_getCurrentToken();
            switch (token.m_id)
            {
            case 0x40001a:
                m_acceptor->onFunctionParamVararg();
                m_lexer->readToken();
                goto exitLoop;
            case 0x400022:
            {
                InternString* param = token.m_string;
                if (lexer->peekNextToken().m_id == 0x3a)
                {
                    m_lexer->readToken();
                    m_lexer->readToken();
                    checkCurrentToken(0x400022);
                    CompilerParseAcceptor* acceptor = m_acceptor;
                    acceptor->onFunctionParamTyped(param, m_lexer->hkbInternal_hks_CompilerLexer_getCurrentToken().m_string);
                }
                else
                {
                    m_acceptor->onFunctionParam(param);
                }
                m_lexer->readToken();
                break;
            }
            default:
                signalError("<name> or \"...\" expected");
                break;
            }

            CompilerLexer* tailLexer = m_lexer;
            if (tailLexer->hkbInternal_hks_CompilerLexer_getCurrentToken().m_id != 0x2c)
                break;
            tailLexer->readToken();
        }
    exitLoop:
        m_acceptor->onFunctionArglistEnd();
    }
    else
    {
        m_acceptor->onFunctionArglistEmpty();
    }

    checkExpectedToken(0x29);
    m_acceptor->onFunctionBodyStart();
    parseChunk();
    m_acceptor->onFunctionBodyEnd();
    checkExectedClosing(0x400009, 0x400006, lineNumber);
    m_acceptor->onFunctionBodystatEnd();
}
}   // namespace ns_hkbInternal_hks_Parser_parseFunctionBody

// @f4 0x141a20ae0  Havok/script/vm/virtualmachine/compiler/compilerparser.cpp:472
namespace ns_hkbInternal_hks_Parser_parseExpressionList {
// src: PC_PDB_2019 0x141a20ae0
class CompilerParseAcceptor {
public:
  virtual void VSlot0();
  virtual void VSlot1();
  virtual void VSlot2();
  virtual void VSlot3();
  virtual void VSlot4();
  virtual void VSlot5();
  virtual void VSlot6();
  virtual void VSlot7();
  virtual void VSlot8();
  virtual void VSlot9();
  virtual void VSlot10();
  virtual void VSlot11();
  virtual void VSlot12();
  virtual void VSlot13();
  virtual void VSlot14();
  virtual void VSlot15();
  virtual void VSlot16();
  virtual void VSlot17();
  virtual void VSlot18();
  virtual void VSlot19();
  virtual void VSlot20();
  virtual void VSlot21();
  virtual void VSlot22();
  virtual void VSlot23();
  virtual void VSlot24();
  virtual void VSlot25();
  virtual void VSlot26();
  virtual void VSlot27();
  virtual void VSlot28();
  virtual void VSlot29();
  virtual void VSlot30();
  virtual void VSlot31();
  virtual void VSlot32();
  virtual void VSlot33();
  virtual void VSlot34();
  virtual void VSlot35();
  virtual void VSlot36();
  virtual void VSlot37();
  virtual void VSlot38();
  virtual void VSlot39();
  virtual void VSlot40();
  virtual void VSlot41();
  virtual void VSlot42();
  virtual void VSlot43();
  virtual void VSlot44();
  virtual void VSlot45();
  virtual void VSlot46();
  virtual void VSlot47();
  virtual void VSlot48();
  virtual void VSlot49();
  virtual void VSlot50();
  virtual void VSlot51();
  virtual void VSlot52();
  virtual void VSlot53();
  virtual void VSlot54();
  virtual void VSlot55();
  virtual void VSlot56();
  virtual void VSlot57();
  virtual void VSlot58();
  virtual void VSlot59();
  virtual void VSlot60();
  virtual void VSlot61();
  virtual void VSlot62();
  virtual void VSlot63();
  virtual void VSlot64();
  virtual void VSlot65();
  virtual void VSlot66();
  virtual void VSlot67();
  virtual void VSlot68();
  virtual void VSlot69();
  virtual void VSlot70();
  virtual void VSlot71();
  virtual void VSlot72();
  virtual void VSlot73();
  virtual void VSlot74();
  virtual void VSlot75();
  virtual void VSlot76();
  virtual void VSlot77();
  virtual void VSlot78();
  virtual void VSlot79();
  virtual void VSlot80();
  virtual void VSlot81();
  virtual void VSlot82();
  virtual void VSlot83();
  virtual void VSlot84();
  virtual void VSlot85();
  virtual void VSlot86();
  virtual void VSlot87();
  virtual void VSlot88();
  virtual void VSlot89();
  virtual void VSlot90();
  virtual void VSlot91();
  virtual void VSlot92();
  virtual void VSlot93();
  virtual void VSlot94();
  virtual void VSlot95();
  virtual void VSlot96();
  virtual void VSlot97();
  virtual void VSlot98();
  virtual void VSlot99();
  virtual void VSlot100();
  virtual void VSlot101();
  virtual void VSlot102();
  virtual void VSlot103();
  virtual void VSlot104();
  virtual void VSlot105();
  virtual void VSlot106();
  virtual void VSlot107();
  virtual void OnComma();
};
struct Parser {
  char pad[8]; void* m_state; void* m_compilerState; void* m_lexer; CompilerParseAcceptor* m_acceptor;
    unsigned int parseExpressionList();
};
void hkbInternal_hks_CompilerLexer_readToken(void* lexer);
void hkbInternal_hks_Parser_parseExpression(Parser* p);
CompilerToken* hkbInternal_hks_CompilerLexer_getCurrentToken(void* lexer);
unsigned int Parser::parseExpressionList()
{
  unsigned int count = 1;
  hkbInternal_hks_Parser_parseExpression(this);
  void* lexer = m_lexer;
  while (hkbInternal_hks_CompilerLexer_getCurrentToken(lexer)->type == 0x2c) {
    hkbInternal_hks_CompilerLexer_readToken(lexer);
    m_acceptor->OnComma();
    hkbInternal_hks_Parser_parseExpression(this);
    lexer = m_lexer;
    count++;
  }
  return count;
}
}   // namespace ns_hkbInternal_hks_Parser_parseExpressionList

// @f4 0x141a20b60  Havok/script/vm/virtualmachine/compiler/compilerparser.cpp:488
namespace ns_hkbInternal_hks_Parser_parseFunction {
struct Vtbl
{
    uint8_t unk00[0x178];
    void (*slot178)(void* self);
    void (*slot180)(void* self, int value);
    uint8_t unk188[0x140];
    void (*slot2c8)(void* self);
};

struct CompilerParseAcceptor
{
    Vtbl* vtbl;
};

struct Parser
{
    uint8_t unk00[0x18];
    void* m_lexer;
    CompilerParseAcceptor* m_acceptor;
    void parseFunction(unsigned int value);
};

void hkbInternal_hks_CompilerLexer_readToken(void* obj);
int hkbInternal_hks_Parser_parseFunctionName(Parser* self);
void hkbInternal_hks_Parser_parseFunctionBody(Parser* self, int a, int b);

void Parser::parseFunction(unsigned int lineNumber)
{
    CompilerParseAcceptor* sub = m_acceptor;
    sub->vtbl->slot178(sub);

    hkbInternal_hks_CompilerLexer_readToken(m_lexer);
    int result = hkbInternal_hks_Parser_parseFunctionName(this);

    CompilerParseAcceptor* sub2 = m_acceptor;
    sub2->vtbl->slot2c8(sub2);

    hkbInternal_hks_Parser_parseFunctionBody(this, result, lineNumber);

    CompilerParseAcceptor* sub3 = m_acceptor;
    sub3->vtbl->slot180(sub3, lineNumber);
}
}   // namespace ns_hkbInternal_hks_Parser_parseFunction

// @f4 0x141a20be0  Havok/script/vm/virtualmachine/compiler/compilerparser.cpp:502
namespace ns_hkbInternal_hks_Parser_parseLocalFunction {
namespace hkbInternal
{
namespace hks
{

struct CompilerLexer;
struct CompilerParseAcceptor;

struct Parser
{
    uint8_t unknown00[0x18];
    CompilerLexer* m_lexer;
    CompilerParseAcceptor* m_acceptor;
    uint8_t unknown28[0x10];

    void parseLocalFunction();
    void checkCurrentToken(int token);
    void parseFunctionBody(int flags, unsigned int line);
};

}
}

namespace hkbInternal
{
namespace hks
{

struct CompilerParseAcceptorVTable
{
    uint8_t pad00[0x1e0];
    void (*unk1e0)(CompilerParseAcceptor* acceptor);
    void (*unk1e8)(CompilerParseAcceptor* acceptor, void* value);
    void (*unk1f0)(CompilerParseAcceptor* acceptor);
};

struct CompilerParseAcceptor
{
    CompilerParseAcceptorVTable* vtable;
};

struct CompilerToken
{
    uint8_t pad00[8];
    void* value;
};

void hkbInternal_hks_CompilerLexer_readToken(CompilerLexer* lexer);
unsigned int hkbInternal_hks_CompilerLexer_getLineNumber(const CompilerLexer* lexer);
CompilerToken* hkbInternal_hks_CompilerLexer_getCurrentToken(CompilerLexer* lexer);
void hkbInternal_hks_Parser_checkCurrentToken(Parser* parser, int token);
void hkbInternal_hks_Parser_parseFunctionBody(Parser* parser, int flags, unsigned int line);

// src: PC_PDB_2019 0x141a20be0
void Parser::parseLocalFunction()
{
    hkbInternal_hks_CompilerLexer_readToken(m_lexer);
    hkbInternal_hks_Parser_checkCurrentToken(this, 0x400022);

    CompilerParseAcceptor* acceptor = m_acceptor;
    CompilerParseAcceptorVTable* vtable = acceptor->vtable;
    vtable->unk1e0(acceptor);

    CompilerParseAcceptor* acceptor2 = m_acceptor;
    CompilerParseAcceptorVTable* vtable2 = acceptor2->vtable;
    CompilerToken* token = hkbInternal_hks_CompilerLexer_getCurrentToken(m_lexer);
    vtable2->unk1e8(acceptor2, token->value);

    hkbInternal_hks_CompilerLexer_readToken(m_lexer);
    unsigned int line = hkbInternal_hks_CompilerLexer_getLineNumber(m_lexer);
    hkbInternal_hks_Parser_parseFunctionBody(this, 0, line);

    CompilerParseAcceptor* acceptor3 = m_acceptor;
    CompilerParseAcceptorVTable* vtable3 = acceptor3->vtable;
    vtable3->unk1f0(acceptor3);
}

}
}
}   // namespace ns_hkbInternal_hks_Parser_parseLocalFunction

// @f4 0x141a20c80  Havok/script/vm/virtualmachine/compiler/compilerparser.cpp:516
namespace ns_hkbInternal_hks_Parser_parseLocalDefinition {
typedef uint64_t vfunc_t(...);

namespace hkbInternal {
namespace hks {
class CompilerLexer;
class CompilerToken;
class Parser;
}
}
namespace hkbInternal {
namespace hks {
class CompilerLexer {
public:
    void readToken();
    hkbInternal::hks::CompilerToken const & peekNextToken();
};
class Parser {
protected:
    unsigned int parseExpressionList();
    void parseLocalDefinition();
    void signalTokenExpectedError(int);
    void checkCurrentToken(int);
};
}
}

uint8_t * hkbInternal_hks_CompilerLexer_getCurrentToken(uint8_t *);

// src: PC_PDB_2019 0x141a20c80
void hkbInternal::hks::Parser::parseLocalDefinition()
{
    uint8_t *self = (uint8_t *)this;
    uint64_t v1;
    int64_t *v2;
    uint8_t *this_00;
    uint32_t v3;
    int *currentToken;
    uint8_t *v5;
    uint8_t *v6;
    uint8_t *currentToken2;

    (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(self + 0x20) + 0x1f8)))(*(int64_t **)(self + 0x20));
    while(true) {
        currentToken = (int *)hkbInternal_hks_CompilerLexer_getCurrentToken(*(uint8_t **)(self + 0x18));
        if (*currentToken != 0x400022) {
            ((hkbInternal::hks::Parser *)(self))->signalTokenExpectedError(0x400022);
        }
        v5 = hkbInternal_hks_CompilerLexer_getCurrentToken(*(uint8_t **)(self + 0x18));
        v1 = *(uint64_t *)(v5 + 8);
        v6 = ((uint8_t *)&(((hkbInternal::hks::CompilerLexer *)(*(uint8_t **)(self + 0x18)))->peekNextToken()));
        if (*(int *)v6 == 0x3a) {
            ((hkbInternal::hks::CompilerLexer *)(*(uint8_t **)(self + 0x18)))->readToken();
            ((hkbInternal::hks::CompilerLexer *)(*(uint8_t **)(self + 0x18)))->readToken();
            ((hkbInternal::hks::Parser *)(self))->checkCurrentToken(0x400022);
            v2 = *(int64_t **)(self + 0x20);
            v5 = (uint8_t *)*v2;
            currentToken2 = hkbInternal_hks_CompilerLexer_getCurrentToken(*(uint8_t **)(self + 0x18));
            (*(vfunc_t *)(*(vfunc_t **)(v5 + 0x450)))(v2,v1,*(uint64_t *)(currentToken2 + 8));
        }
        else {
            (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(self + 0x20) + 0x208)))(*(int64_t **)(self + 0x20),v1);
        }
        ((hkbInternal::hks::CompilerLexer *)(*(uint8_t **)(self + 0x18)))->readToken();
        this_00 = *(uint8_t **)(self + 0x18);
        currentToken = (int *)hkbInternal_hks_CompilerLexer_getCurrentToken(this_00);
        if (*currentToken != 0x2c) break;
        ((hkbInternal::hks::CompilerLexer *)(this_00))->readToken();
    }
    currentToken = (int *)hkbInternal_hks_CompilerLexer_getCurrentToken(this_00);
    if (*currentToken == 0x3d) {
        ((hkbInternal::hks::CompilerLexer *)(this_00))->readToken();
        (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(self + 0x20) + 0x210)))(*(int64_t **)(self + 0x20));
        v3 = ((hkbInternal::hks::Parser *)(self))->parseExpressionList();
        (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(self + 0x20) + 0x218)))(*(int64_t **)(self + 0x20),v3);
    }
    else {
        (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(self + 0x20) + 0x220)))(*(int64_t **)(self + 0x20));
    }

    (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(self + 0x20) + 0x200)))(*(int64_t **)(self + 0x20));
    return;
}
}   // namespace ns_hkbInternal_hks_Parser_parseLocalDefinition

// @f4 0x141a20dd0  Havok/script/vm/virtualmachine/compiler/compilerparser.cpp:566
namespace ns_hkbInternal_hks_Parser_parseReturn {
// src: PC_PDB_2019 0x141a20dd0
class CompilerParseAcceptor {
public:
  virtual void VSlot0();
  virtual void VSlot1();
  virtual void VSlot2();
  virtual void VSlot3();
  virtual void VSlot4();
  virtual void VSlot5();
  virtual void VSlot6();
  virtual void VSlot7();
  virtual void VSlot8();
  virtual void VSlot9();
  virtual void VSlot10();
  virtual void VSlot11();
  virtual void VSlot12();
  virtual void VSlot13();
  virtual void VSlot14();
  virtual void VSlot15();
  virtual void VSlot16();
  virtual void VSlot17();
  virtual void VSlot18();
  virtual void VSlot19();
  virtual void VSlot20();
  virtual void VSlot21();
  virtual void VSlot22();
  virtual void VSlot23();
  virtual void VSlot24();
  virtual void VSlot25();
  virtual void VSlot26();
  virtual void VSlot27();
  virtual void VSlot28();
  virtual void VSlot29();
  virtual void VSlot30();
  virtual void VSlot31();
  virtual void VSlot32();
  virtual void VSlot33();
  virtual void VSlot34();
  virtual void VSlot35();
  virtual void VSlot36();
  virtual void VSlot37();
  virtual void VSlot38();
  virtual void VSlot39();
  virtual void VSlot40();
  virtual void VSlot41();
  virtual void VSlot42();
  virtual void VSlot43();
  virtual void VSlot44();
  virtual void VSlot45();
  virtual void VSlot46();
  virtual void VSlot47();
  virtual void VSlot48();
  virtual void VSlot49();
  virtual void VSlot50();
  virtual void VSlot51();
  virtual void VSlot52();
  virtual void VSlot53();
  virtual void VSlot54();
  virtual void VSlot55();
  virtual void VSlot56();
  virtual void VSlot57();
  virtual void VSlot58();
  virtual void VSlot59();
  virtual void VSlot60();
  virtual void VSlot61();
  virtual void VSlot62();
  virtual void VSlot63();
  virtual void VSlot64();
  virtual void VSlot65();
  virtual void VSlot66();
  virtual void VSlot67();
  virtual void VSlot68();
  virtual void ReturnEmpty();
  virtual void BeginReturn();
  virtual void EndReturn(int n);
};
struct Parser {
  char pad[8]; void* m_state; void* m_compilerState; void* m_lexer; CompilerParseAcceptor* m_acceptor;
    void parseReturn();
};
void hkbInternal_hks_CompilerLexer_readToken(void* lexer);
int hkbInternal_hks_Parser_isFollowBlock(const Parser* p);
CompilerToken* hkbInternal_hks_CompilerLexer_getCurrentToken(void* lexer);
int hkbInternal_hks_Parser_parseExpressionList(Parser* p);
void Parser::parseReturn()
{
  hkbInternal_hks_CompilerLexer_readToken(m_lexer);
  if (hkbInternal_hks_Parser_isFollowBlock(this) || hkbInternal_hks_CompilerLexer_getCurrentToken(m_lexer)->type == 0x3b) {
    m_acceptor->ReturnEmpty();
  } else {
    m_acceptor->BeginReturn();
    int n = hkbInternal_hks_Parser_parseExpressionList(this);
    m_acceptor->EndReturn(n);
  }
}
}   // namespace ns_hkbInternal_hks_Parser_parseReturn

// @f4 0x141a20e40  Havok/script/vm/virtualmachine/compiler/compilerparser.cpp:584
namespace ns_hkbInternal_hks_Parser_parseBreak {
struct Parser;
struct CompilerParseAcceptor;

struct Parser
{
    uint8_t pad0[0x20];
    CompilerParseAcceptor* m20; // +0x20
    void parseBreak();
};

struct CompilerParseAcceptor
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
};


void Parser::parseBreak()
{
    m20->vf72();
}
}   // namespace ns_hkbInternal_hks_Parser_parseBreak

// @f4 0x141a20e60  Havok/script/vm/virtualmachine/compiler/compilerparser.cpp:724
namespace ns_hkbInternal_hks_Parser_parseStructConstructor {
struct Self;

struct Vtbl
{
    uint8_t unk00[0x480];
    void (*unk480)(void* self, void* arg);
    void (*unk488)(void* self);
};

struct CompilerParseAcceptor
{
    Vtbl* vtbl;
};

struct Parser
{
    uint8_t unk00[0x18];
    void* unk18;
    CompilerParseAcceptor* unk20;
    void parseStructConstructor();
};

void hkbInternal_hks_CompilerLexer_readToken(void* p);
void hkbInternal_hks_Parser_checkCurrentToken(Self*,int);
void* hkbInternal_hks_CompilerLexer_getCurrentToken(void* p);
void hkbInternal_hks_Parser_parseConstructor(Parser* self);

void Parser::parseStructConstructor()
{
    hkbInternal_hks_CompilerLexer_readToken(unk18);
    hkbInternal_hks_Parser_checkCurrentToken((Self*)this, 0x400022);

    CompilerParseAcceptor* obj = unk20;
    Vtbl* vtbl = obj->vtbl;
    void* arg = *(void**)((uint8_t*)hkbInternal_hks_CompilerLexer_getCurrentToken(unk18) + 8);
    vtbl->unk480(obj, arg);

    hkbInternal_hks_CompilerLexer_readToken(unk18);
    hkbInternal_hks_Parser_parseConstructor(this);

    CompilerParseAcceptor* obj2 = unk20;
    Vtbl* vtbl2 = obj2->vtbl;
    vtbl2->unk488(obj2);
}
}   // namespace ns_hkbInternal_hks_Parser_parseStructConstructor

// @f4 0x141a20ee0  Havok/script/vm/virtualmachine/compiler/compilerparser.cpp:590
namespace ns_hkbInternal_hks_Parser_parseDefstruct {
namespace hkbInternal {

struct lua_State;

namespace hks {

struct CompilerTokens {
    enum TokenType {
        TK_END = 0x400006,
        TK_NAME = 0x400022
    };
};

struct BinOperatorEnum {};
struct UnOperatorEnum {};

class CompilerStateInterface;

struct InternString {
    uint8_t pad0[0x14];
    char m_data[1];
};

struct Token {
    int m_type;
    uint32_t pad4;
    InternString* m_string;
};

class CompilerLexer;

} // namespace hks
} // namespace hkbInternal

extern "C" hkbInternal::hks::Token* hkbInternal_hks_CompilerLexer_getCurrentToken(hkbInternal::hks::CompilerLexer* lexer);

namespace hkbInternal {
namespace hks {

class CompilerLexer {
public:
    void readToken();

    bool testNext(int token) {
        if (hkbInternal_hks_CompilerLexer_getCurrentToken(this)->m_type == token) {
            readToken();
            return true;
        }
        return false;
    }
};

class CompilerParseAcceptor {
public:
    virtual void vfunc_000();
    virtual void vfunc_001();
    virtual void vfunc_002();
    virtual void vfunc_003();
    virtual void vfunc_004();
    virtual void vfunc_005();
    virtual void vfunc_006();
    virtual void vfunc_007();
    virtual void vfunc_008();
    virtual void vfunc_009();
    virtual void vfunc_010();
    virtual void vfunc_011();
    virtual void vfunc_012();
    virtual void vfunc_013();
    virtual void vfunc_014();
    virtual void vfunc_015();
    virtual void vfunc_016();
    virtual void vfunc_017();
    virtual void vfunc_018();
    virtual void vfunc_019();
    virtual void vfunc_020();
    virtual void vfunc_021();
    virtual void vfunc_022();
    virtual void vfunc_023();
    virtual void vfunc_024();
    virtual void vfunc_025();
    virtual void vfunc_026();
    virtual void vfunc_027();
    virtual void vfunc_028();
    virtual void vfunc_029();
    virtual void vfunc_030();
    virtual void vfunc_031();
    virtual void vfunc_032();
    virtual void vfunc_033();
    virtual void vfunc_034();
    virtual void vfunc_035();
    virtual void vfunc_036();
    virtual void vfunc_037();
    virtual void vfunc_038();
    virtual void vfunc_039();
    virtual void vfunc_040();
    virtual void vfunc_041();
    virtual void vfunc_042();
    virtual void vfunc_043();
    virtual void vfunc_044();
    virtual void vfunc_045();
    virtual void vfunc_046();
    virtual void vfunc_047();
    virtual void vfunc_048();
    virtual void vfunc_049();
    virtual void vfunc_050();
    virtual void vfunc_051();
    virtual void vfunc_052();
    virtual void vfunc_053();
    virtual void vfunc_054();
    virtual void vfunc_055();
    virtual void vfunc_056();
    virtual void vfunc_057();
    virtual void vfunc_058();
    virtual void vfunc_059();
    virtual void vfunc_060();
    virtual void vfunc_061();
    virtual void vfunc_062();
    virtual void vfunc_063();
    virtual void vfunc_064();
    virtual void vfunc_065();
    virtual void vfunc_066();
    virtual void vfunc_067();
    virtual void vfunc_068();
    virtual void vfunc_069();
    virtual void vfunc_070();
    virtual void vfunc_071();
    virtual void vfunc_072();
    virtual void vfunc_073();
    virtual void vfunc_074();
    virtual void vfunc_075();
    virtual void vfunc_076();
    virtual void vfunc_077();
    virtual void vfunc_078();
    virtual void vfunc_079();
    virtual void vfunc_080();
    virtual void vfunc_081();
    virtual void vfunc_082();
    virtual void vfunc_083();
    virtual void vfunc_084();
    virtual void vfunc_085();
    virtual void vfunc_086();
    virtual void vfunc_087();
    virtual void vfunc_088();
    virtual void vfunc_089();
    virtual void vfunc_090();
    virtual void vfunc_091();
    virtual void vfunc_092();
    virtual void vfunc_093();
    virtual void vfunc_094();
    virtual void vfunc_095();
    virtual void vfunc_096();
    virtual void vfunc_097();
    virtual void vfunc_098();
    virtual void vfunc_099();
    virtual void vfunc_100();
    virtual void vfunc_101();
    virtual void vfunc_102();
    virtual void vfunc_103();
    virtual void vfunc_104();
    virtual void vfunc_105();
    virtual void vfunc_106();
    virtual void vfunc_107();
    virtual void vfunc_108();
    virtual void vfunc_109();
    virtual void vfunc_110();
    virtual void vfunc_111();
    virtual void vfunc_112();
    virtual void vfunc_113();
    virtual void vfunc_114();
    virtual void vfunc_115();
    virtual void vfunc_116();
    virtual void vfunc_117();
    virtual void vfunc_118();
    virtual void vfunc_119();
    virtual void vfunc_120();
    virtual void vfunc_121();
    virtual void vfunc_122();
    virtual void vfunc_123();
    virtual void vfunc_124();
    virtual void vfunc_125();
    virtual void vfunc_126();
    virtual void vfunc_127();
    virtual void vfunc_128();
    virtual void vfunc_129();
    virtual void vfunc_130();
    virtual void vfunc_131();
    virtual void vfunc_132();
    virtual void vfunc_133();
    virtual void vfunc_134();
    virtual void vfunc_135();
    virtual void vfunc_136();
    virtual void vfunc_137();
    virtual void vfunc_138();
    virtual void beginDefstruct(InternString* name);
    virtual void acceptProxytable();
    virtual void acceptMeta(InternString* name);
    virtual void acceptStructField(InternString* name, InternString* typeName);
    virtual void endDefstruct();
};

class Parser : public CompilerTokens, public BinOperatorEnum, public UnOperatorEnum {
public:
    void signalError(const char* msg);

protected:
    void checkExpectedToken(int token);
    void checkCurrentToken(int token);
    void parseDefstruct();

    CompilerParseAcceptor* getAcceptor() { return m_acceptor; }
    CompilerLexer* getLexer() { return m_lexer; }

    lua_State* m_state;
    CompilerStateInterface* m_compilerState;
    CompilerLexer* m_lexer;
    CompilerParseAcceptor* m_acceptor;
    unsigned int m_numLevels;
    InternString* m_internedSource;
};

} // namespace hks
} // namespace hkbInternal

// Parses a defstruct block, handling optional leading proxytable/meta directives and typed fields.
// src: PC_PDB_2019 0x141a20ee0
void hkbInternal::hks::Parser::parseDefstruct() {
    checkCurrentToken(TK_NAME);
    // Q14: getLexer() preserves the rdi/rbx register assignment at the opening acceptor call.
    getAcceptor()->beginDefstruct(hkbInternal_hks_CompilerLexer_getCurrentToken(getLexer())->m_string);
    m_lexer->readToken();

    int seenField = 0;
    while (hkbInternal_hks_CompilerLexer_getCurrentToken(m_lexer)->m_type != TK_END) {
        checkCurrentToken(TK_NAME);
        InternString* name = hkbInternal_hks_CompilerLexer_getCurrentToken(m_lexer)->m_string;
        m_lexer->readToken();

        if (strcmp(name->m_data, "proxytable") == 0) {
            if (seenField) {
                signalError("proxytable/meta definition must be at the start of the struct.");
            }
            getAcceptor()->acceptProxytable();
        } else if (strcmp(name->m_data, "meta") == 0) {
            if (seenField) {
                signalError("proxytable/meta definition must be at the start of the struct.");
            }
            checkExpectedToken(':');
            checkCurrentToken(TK_NAME);
            getAcceptor()->acceptMeta(hkbInternal_hks_CompilerLexer_getCurrentToken(m_lexer)->m_string);
            m_lexer->readToken();
        } else {
            seenField = 1;
            checkExpectedToken(':');
            checkCurrentToken(TK_NAME);
            getAcceptor()->acceptStructField(name, hkbInternal_hks_CompilerLexer_getCurrentToken(m_lexer)->m_string);
            m_lexer->readToken();
        }

        m_lexer->testNext(';');
    }

    getAcceptor()->endDefstruct();
    m_lexer->readToken();
}
}   // namespace ns_hkbInternal_hks_Parser_parseDefstruct

// @f4 0x141a210c0  Havok/script/vm/virtualmachine/compiler/compilerparser.cpp:643
namespace ns_hkbInternal_hks_Parser_parsePrefixExpression {
struct Parser;
struct Object2;
struct CompilerParseAcceptor;

struct Parser
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
    CompilerParseAcceptor* m20; // +0x20
    void parsePrefixExpression();
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

struct CompilerParseAcceptor
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75(void*);
};

void hkbInternal_hks_CompilerLexer_readToken(void*);
Object2* hkbInternal_hks_CompilerLexer_getCurrentToken(void*);
int hkbInternal_hks_CompilerLexer_getLineNumber(void*, Object2*);
void hkbInternal_hks_Parser_signalError(void*, const char*);
void hkbInternal_hks_Parser_parseExpression(void*);
void hkbInternal_hks_Parser_checkExectedClosing(void*, int, int, int);

void Parser::parsePrefixExpression()
{
    Object2* result = hkbInternal_hks_CompilerLexer_getCurrentToken(m18);
    if (result->m0 != 0x28)
    {
        if (result->m0 != 0x400022)
        {
            hkbInternal_hks_Parser_signalError(this, "unexpected symbol");
            return;
        }
        m20->vf75(result->m8);
        hkbInternal_hks_CompilerLexer_readToken(m18);
        return;
    }
    int result3 = hkbInternal_hks_CompilerLexer_getLineNumber(m18, result);
    hkbInternal_hks_CompilerLexer_readToken(m18);
    m20->vf73();
    hkbInternal_hks_Parser_parseExpression(this);
    m20->vf74();
    hkbInternal_hks_Parser_checkExectedClosing(this, 0x28, 0x28 + 1, result3);
}
}   // namespace ns_hkbInternal_hks_Parser_parsePrefixExpression

// @f4 0x141a21180  Havok/script/vm/virtualmachine/compiler/compilerparser.cpp:673
namespace ns_hkbInternal_hks_Parser_parseField {
struct Vtbl
{
    uint8_t unk00[0x260];
    void (*unk260)(void* self);
    void (*unk268)(void* self, void* arg);
};

struct Parser
{
    uint8_t unk00[0x18];
    void* unk18;
    void* unk20;
    void parseField();
};

void hkbInternal_hks_CompilerLexer_readToken(void* p);
void* hkbInternal_hks_CompilerLexer_getCurrentToken(void* p);
void hkbInternal_hks_Parser_checkCurrentToken(Parser* self, int flags);

void Parser::parseField()
{
    void* handle = unk20;
    (*(Vtbl**)handle)->unk260(handle);

    hkbInternal_hks_CompilerLexer_readToken(unk18);

    hkbInternal_hks_Parser_checkCurrentToken(this, 0x400022);

    void* handle2 = unk20;
    Vtbl* vtbl = *(Vtbl**)handle2;
    void* result = hkbInternal_hks_CompilerLexer_getCurrentToken(unk18);
    vtbl->unk268(handle2, *(void**)((uint8_t*)result + 8));

    hkbInternal_hks_CompilerLexer_readToken(unk18);
}
}   // namespace ns_hkbInternal_hks_Parser_parseField

// @f4 0x141a211f0  Havok/script/vm/virtualmachine/compiler/compilerparser.cpp:684
namespace ns_hkbInternal_hks_Parser_parseIndex {
struct Parser;
struct CompilerParseAcceptor;

struct Parser
{
    uint8_t pad0[0x18];
    void* m18;
    CompilerParseAcceptor* m_acceptor;
    void parseIndex();
};

struct CompilerParseAcceptor
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
};

extern "C" int hkbInternal_hks_CompilerLexer_getLineNumber(void*);
extern "C" void hkbInternal_hks_CompilerLexer_readToken(void*);
extern "C" void hkbInternal_hks_Parser_parseExpression(void*);
extern "C" void hkbInternal_hks_Parser_checkExectedClosing(void*, int, int, int);

void Parser::parseIndex()
{
    Parser* __restrict parser = this;
    unsigned int lineNumber = hkbInternal_hks_CompilerLexer_getLineNumber((&parser->m18)[0]);
    hkbInternal_hks_CompilerLexer_readToken(parser->m18);
    parser->m_acceptor->vf78();
    hkbInternal_hks_Parser_parseExpression(parser);
    parser->m_acceptor->vf79();
    hkbInternal_hks_Parser_checkExectedClosing(parser, 0x5b, 0x5d, lineNumber);
}
}   // namespace ns_hkbInternal_hks_Parser_parseIndex

// @f4 0x141a21260  Havok/script/vm/virtualmachine/compiler/compilerparser.cpp:797
namespace ns_hkbInternal_hks_Parser_parseFunctionArguments {
// src: PC_PDB_2019 0x141a21260
namespace hkbInternal {
namespace hks {
class InternString;
struct Token { int type; int pad; void* value; };
class CompilerLexer { public: void readToken(); unsigned int getLineNumber() const; char pad[0x5c]; unsigned int m_prevLine; };
}
}
extern "C" hkbInternal::hks::Token* hkbInternal_hks_CompilerLexer_getCurrentToken(hkbInternal::hks::CompilerLexer* lexer);
namespace hkbInternal {
namespace hks {
class CompilerParseAcceptor {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void s80();
    virtual void s81(unsigned int line);
    virtual void s82();
    virtual void s83();
    virtual void s84(void* name);
    virtual void s85();
    virtual void s86();
};
class lua_State;
class CompilerStateInterface;
class Parser {
public:
    void signalError(const char* msg);
protected:
    void parseFunctionArguments();
    void parseConstructor();
    unsigned int parseExpressionList();
    void checkExectedClosing(int a, int b, unsigned int line);
private:
    char pad0[8];
    lua_State* m_state;
    CompilerStateInterface* m_compilerState;
    CompilerLexer* m_lexer;
    CompilerParseAcceptor* m_acceptor;
    unsigned int m_numLevels;
    InternString* m_internedSource;
};
void Parser::parseFunctionArguments()
{
    unsigned int line = m_lexer->getLineNumber();
    m_acceptor->s80();
    CompilerLexer* lx = m_lexer;
    Token* t = hkbInternal_hks_CompilerLexer_getCurrentToken(lx);
    int type = t->type;
    switch (type) {
    case 0x28:
        if (lx->getLineNumber() != lx->m_prevLine)
            signalError("ambiguous syntax (function call x new statement)");
        m_lexer->readToken();
        if (hkbInternal_hks_CompilerLexer_getCurrentToken(m_lexer)->type == 0x29) {
            m_acceptor->s82();
        } else {
            m_acceptor->s85();
            parseExpressionList();
            m_acceptor->s86();
        }
        checkExectedClosing(0x28, 0x29, line);
        break;
    case 0x7b:
        m_acceptor->s83();
        parseConstructor();
        break;
    case 0x400023:
        m_acceptor->s84(t->value);
        m_lexer->readToken();
        break;
    default:
        signalError("function arguments expected");
        break;
    }
    m_acceptor->s81(line);
}
}
}
}   // namespace ns_hkbInternal_hks_Parser_parseFunctionArguments

// @f4 0x141a21390  Havok/script/vm/virtualmachine/compiler/compilerparser.cpp:847
namespace ns_hkbInternal_hks_Parser_parseAssignment {
struct TokenStream;

struct Token {
    int type;
};

struct Local {
    uint64_t unk00;
};

struct CompilerParseAcceptor {
    virtual void unk000();
    virtual void unk008();
    virtual void unk010();
    virtual void unk018();
    virtual void unk020();
    virtual void unk028();
    virtual void unk030();
    virtual void unk038();
    virtual void unk040();
    virtual void unk048();
    virtual void unk050();
    virtual void unk058();
    virtual void unk060();
    virtual void unk068();
    virtual void unk070();
    virtual void unk078();
    virtual void unk080();
    virtual void unk088();
    virtual void unk090();
    virtual void unk098();
    virtual void unk0a0();
    virtual void unk0a8();
    virtual void unk0b0();
    virtual void unk0b8();
    virtual void unk0c0();
    virtual void unk0c8();
    virtual void unk0d0();
    virtual void unk0d8();
    virtual void unk0e0();
    virtual void unk0e8();
    virtual void unk0f0();
    virtual void unk0f8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual void unk2b8();
    virtual void unk2c0();
    virtual void unk2c8();
    virtual void unk2d0();
    virtual void unk2d8();
    virtual void unk2e0();
    virtual void unk2e8();
    virtual void unk2f0();
    virtual void unk2f8();
    virtual void unk300();
    virtual void unk308();
    virtual void unk310();
    virtual void unk318();
    virtual void unk320();
    virtual void unk328();
    virtual void unk330();
    virtual void unk338();
    virtual void unk340();
    virtual void unk348();
    virtual void unk350();
    virtual void unk358();
    virtual void unk360();
    virtual void unk368();
    virtual void unk370();
    virtual void unk378();
    virtual void unk380();
    virtual void unk388();
    virtual void unk390();
    virtual void unk398();
    virtual void unk3a0();
    virtual void unk3a8();
    virtual void unk3b0();
    virtual void unk3b8();
    virtual void unk3c0();
    virtual void unk3c8();
    virtual void unk3d0();
    virtual void unk3d8(uint32_t count);
    virtual void unk3e0();
    virtual void unk3e8();
    virtual void unk3f0();
    virtual void unk3f8(int value);
};

struct Parser {
    uint8_t unk00[0x18];
    TokenStream* token;
    CompilerParseAcceptor* state;
    uint32_t varCount;
    void parseAssignment(uint32_t count);
};
void* hkbInternal_hks_CompilerLexer_getCurrentToken(void*);
void hkbInternal_hks_CompilerLexer_readToken(void*);
void hkbInternal_hks_Parser_parsePrimaryExpression(Parser* parser, Local* local);
void hkbInternal_hks_Parser_signalError(void*, const char*);
void hkbInternal_hks_Parser_checkExpectedToken(void*, int);
int hkbInternal_hks_Parser_parseExpressionList(Parser* parser);

void Parser::parseAssignment(uint32_t numVarsSoFar)
{
    state->unk3d0();
    if (reinterpret_cast<Token*>(hkbInternal_hks_CompilerLexer_getCurrentToken(token))->type == 0x2c) {
        hkbInternal_hks_CompilerLexer_readToken(token);
        state->unk3e0();
        Local isExpressionCallIgnored;
        hkbInternal_hks_Parser_parsePrimaryExpression(this, &isExpressionCallIgnored);
        if (varCount + numVarsSoFar > 0x80)
            hkbInternal_hks_Parser_signalError(this, "too many variables in an assignment");
        state->unk3e8();
        parseAssignment(numVarsSoFar + 1);
    } else {
        state->unk3f0();
        hkbInternal_hks_Parser_checkExpectedToken(this, 0x3d);
        int value = hkbInternal_hks_Parser_parseExpressionList(this);
        state->unk3f8(value);
    }
    state->unk3d8(numVarsSoFar);
}
}   // namespace ns_hkbInternal_hks_Parser_parseAssignment

// @f4 0x141a21470  Havok/script/vm/virtualmachine/compiler/compilerparser.cpp:878
namespace ns_hkbInternal_hks_Parser_parseSimpleStatement {
// src: PC_PDB_2019 0x141a21470
class CompilerParseAcceptor {
public:
  virtual void VSlot0();
  virtual void VSlot1();
  virtual void VSlot2();
  virtual void VSlot3();
  virtual void VSlot4();
  virtual void VSlot5();
  virtual void VSlot6();
  virtual void VSlot7();
  virtual void VSlot8();
  virtual void VSlot9();
  virtual void VSlot10();
  virtual void VSlot11();
  virtual void VSlot12();
  virtual void VSlot13();
  virtual void VSlot14();
  virtual void VSlot15();
  virtual void VSlot16();
  virtual void VSlot17();
  virtual void VSlot18();
  virtual void VSlot19();
  virtual void VSlot20();
  virtual void VSlot21();
  virtual void VSlot22();
  virtual void VSlot23();
  virtual void VSlot24();
  virtual void VSlot25();
  virtual void VSlot26();
  virtual void VSlot27();
  virtual void VSlot28();
  virtual void VSlot29();
  virtual void VSlot30();
  virtual void VSlot31();
  virtual void VSlot32();
  virtual void VSlot33();
  virtual void VSlot34();
  virtual void VSlot35();
  virtual void VSlot36();
  virtual void VSlot37();
  virtual void VSlot38();
  virtual void VSlot39();
  virtual void VSlot40();
  virtual void VSlot41();
  virtual void VSlot42();
  virtual void VSlot43();
  virtual void VSlot44();
  virtual void VSlot45();
  virtual void VSlot46();
  virtual void VSlot47();
  virtual void VSlot48();
  virtual void VSlot49();
  virtual void VSlot50();
  virtual void VSlot51();
  virtual void VSlot52();
  virtual void VSlot53();
  virtual void VSlot54();
  virtual void VSlot55();
  virtual void VSlot56();
  virtual void VSlot57();
  virtual void VSlot58();
  virtual void VSlot59();
  virtual void VSlot60();
  virtual void VSlot61();
  virtual void VSlot62();
  virtual void VSlot63();
  virtual void VSlot64();
  virtual void VSlot65();
  virtual void VSlot66();
  virtual void VSlot67();
  virtual void VSlot68();
  virtual void VSlot69();
  virtual void VSlot70();
  virtual void VSlot71();
  virtual void VSlot72();
  virtual void VSlot73();
  virtual void VSlot74();
  virtual void VSlot75();
  virtual void VSlot76();
  virtual void VSlot77();
  virtual void VSlot78();
  virtual void VSlot79();
  virtual void VSlot80();
  virtual void VSlot81();
  virtual void VSlot82();
  virtual void VSlot83();
  virtual void VSlot84();
  virtual void VSlot85();
  virtual void VSlot86();
  virtual void VSlot87();
  virtual void VSlot88();
  virtual void VSlot89();
  virtual void VSlot90();
  virtual void VSlot91();
  virtual void VSlot92();
  virtual void VSlot93();
  virtual void VSlot94();
  virtual void VSlot95();
  virtual void VSlot96();
  virtual void VSlot97();
  virtual void VSlot98();
  virtual void VSlot99();
  virtual void VSlot100();
  virtual void VSlot101();
  virtual void VSlot102();
  virtual void VSlot103();
  virtual void VSlot104();
  virtual void VSlot105();
  virtual void VSlot106();
  virtual void VSlot107();
  virtual void VSlot108();
  virtual void VSlot109();
  virtual void VSlot110();
  virtual void VSlot111();
  virtual void VSlot112();
  virtual void VSlot113();
  virtual void VSlot114();
  virtual void VSlot115();
  virtual void VSlot116();
  virtual void VSlot117();
  virtual void VSlot118();
  virtual void VSlot119();
  virtual void VSlot120();
  virtual void VSlot121();
  virtual void VSlot122();
  virtual void VSlot123();
  virtual void VSlot124();
  virtual void VSlot125();
  virtual void VSlot126();
  virtual void VSlot127();
  virtual void VSlot128();
  virtual void VSlot129();
  virtual void BeginStatementExpr();
  virtual int EndStatementExpr();
  virtual void FunctionCallStatement();
};
struct Parser {
  char pad[8]; void* m_state; void* m_compilerState; void* m_lexer; CompilerParseAcceptor* m_acceptor;
    int parseSimpleStatement();
};
void hkbInternal_hks_Parser_parsePrimaryExpression(Parser* p, int& isCall);
void hkbInternal_hks_Parser_parseAssignment(Parser* p, unsigned int n);
int Parser::parseSimpleStatement()
{
  m_acceptor->BeginStatementExpr();
  bool isAssign;
  {
    int isExpressionCall = 0;
    hkbInternal_hks_Parser_parsePrimaryExpression(this, isExpressionCall);
    isAssign = (isExpressionCall == 0);
  }
  if (isAssign) {
    hkbInternal_hks_Parser_parseAssignment(this, 1);
    return m_acceptor->EndStatementExpr();
  }
  m_acceptor->FunctionCallStatement();
  return m_acceptor->EndStatementExpr();
}
}   // namespace ns_hkbInternal_hks_Parser_parseSimpleStatement

// @f4 0x141a214f0  Havok/script/vm/virtualmachine/compiler/compilerparser.cpp:897
namespace ns_hkbInternal_hks_Parser_parseSimpleExpression {
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts and virtual slots of the stand-in types; gaps named by their offset)
namespace hkbInternal
{
    struct lua_State;
}
namespace hkbInternal { namespace hks
{
    struct Method;
    class InternString;
    class CompilerStateInterface;
}}

// src: PDB 1.10.155 (static members, the size, 0x1, gaps named by their offset)
namespace hkbInternal { namespace hks
{
    class CompilerTokens
    {
    public:
        static const int c_firstTokenId;

        unsigned char unknown000[0x1];
    };
}}

// src: PDB 1.10.155 (the size, 0x1, gaps named by their offset)
namespace hkbInternal { namespace hks
{
    class BinOperatorEnum
    {
    public:
        unsigned char unknown000[0x1];
    };
}}

// src: PDB 1.10.155 (the size, 0x1, gaps named by their offset)
namespace hkbInternal { namespace hks
{
    class UnOperatorEnum
    {
    public:
        unsigned char unknown000[0x1];
    };
}}

// src: PDB 1.10.155 (the destructor, the constructor, methods operator=, parameter names, members at their offsets, the size, 0x20)
namespace hkbInternal { namespace hks
{
    class HksCharacterBuffer
    {
    public:
        HksCharacterBuffer(hkbInternal::lua_State* s, unsigned __int64 initSize);
        ~HksCharacterBuffer();
        void operator=(const hkbInternal::hks::HksCharacterBuffer&);

        hkbInternal::lua_State* const m_state;
        char* m_buffer;
        unsigned __int64 m_bufferSize;
        unsigned __int64 m_dataLen;
    };
}}

// src: PDB 1.10.155 (the destructor, the constructor, methods char*, operator=, parameter names, members at their offsets, the size, 0x30)
namespace hkbInternal { namespace hks
{
    class CompilerReader
    {
    public:
        enum StreamState;

        CompilerReader(hkbInternal::lua_State* s, const char* (* reader)(hkbInternal::lua_State*, void*, unsigned __int64*), void* udata);
        ~CompilerReader();
        void operator=(const hkbInternal::hks::CompilerReader&);

        hkbInternal::lua_State* const m_state;
        const char* (* const m_reader)(hkbInternal::lua_State*, void*, unsigned __int64*);
        void* const m_userData;
        unsigned __int64 m_bytesRemaining;
        const char* m_bufferPos;
        hkbInternal::hks::CompilerReader::StreamState m_streamState;
        char m_currentByte;
        char m_lastByte;
    };
}}

// src: PDB 1.10.155 (the constructors, parameter names, the members used, at their offsets, the size, 0x10, gaps named by their offset)
namespace hkbInternal { namespace hks
{
    class CompilerToken
    {
    public:
        CompilerToken(int id, unsigned __int64 literal);
        CompilerToken(int id, float number);
        CompilerToken(int tokId);
        CompilerToken(hkbInternal::lua_State* s, int tokenId, const hkbInternal::hks::HksCharacterBuffer& buffer);
        CompilerToken(char n);
        CompilerToken();

        int m_id;
        unsigned char unknown004[0x4];
        union
        {
            float m_number;
            hkbInternal::hks::InternString* m_string;
            unsigned __int64 m_literalInt;
        };
    };
}}

// src: PDB 1.10.155 (base, the constructor, methods getCurrentToken, getLineNumber, readToken, parameter names, the members used, at their offsets, static members, the size, 0x98)
namespace hkbInternal { namespace hks
{
    class CompilerLexer : public hkbInternal::hks::CompilerTokens
    {
    public:
        enum TextModes;

        CompilerLexer(hkbInternal::lua_State* s, hkbInternal::hks::CompilerReader reader, const char* sourceName, hkbInternal::hks::CompilerStateInterface* stateInterface);

        void readToken();
        // CompilerLexer::getCurrentToken (src: PDB 1.10.155): the shared map has no name at this address.
        const hkbInternal::hks::CompilerToken& hkbInternal_hks_CompilerLexer_getCurrentToken() const;
        unsigned int getLineNumber() const;

        static const unsigned __int64 c_maxKeywordLen;
        static const char* const c_tokenNames[0];
        static const unsigned __int64 c_numKeywordTokens;

        hkbInternal::lua_State* const m_state;
        hkbInternal::hks::HksCharacterBuffer m_currentBuffer;
        hkbInternal::hks::CompilerReader m_reader;
        unsigned int m_lineNumber;
        unsigned int m_lastLineNumber;
        hkbInternal::hks::CompilerToken m_curToken;
        hkbInternal::hks::CompilerToken m_nextToken;
        const char* const m_sourceName;
        hkbInternal::hks::CompilerStateInterface* const m_compilerState;
        char m_localeDecPoint;
        hkbInternal::hks::CompilerLexer::TextModes m_textMode;
    };
}}

// src: PDB 1.10.155 (the destructor, virtual slots 1 to 147 (overload groups in descending slot order), parameter names, the size, 0x8)
namespace hkbInternal { namespace hks
{
    class CompilerParseAcceptor
    {
    public:
        virtual ~CompilerParseAcceptor();
        virtual void onParseStart() = 0;
        virtual void onParseEnd() = 0;
        virtual void onEnterBlock(const int) = 0;
        virtual void onLeaveBlock() = 0;
        virtual void onIfBranch() = 0;
        virtual void onIfThenStart() = 0;
        virtual void onIfThenEnd() = 0;
        virtual void onIfStart() = 0;
        virtual void onElseifStart() = 0;
        virtual void onElseStart() = 0;
        virtual void onElseEnd() = 0;
        virtual void onIfEnd() = 0;
        virtual void onWhileStart() = 0;
        virtual void onWhileEnd() = 0;
        virtual void onWhileConditionStart() = 0;
        virtual void onWhileConditionEnd() = 0;
        virtual void onWhileBodyStart() = 0;
        virtual void onWhileBodyEnd() = 0;
        virtual void onForStart() = 0;
        virtual void onForEnd() = 0;
        virtual void onForBody() = 0;
        virtual void onForBodyStart() = 0;
        virtual void onForBodyEnd() = 0;
        virtual void onForNumericStart(const unsigned int) = 0;
        virtual void onForNumericEnd() = 0;
        virtual void onForNumericIterator(hkbInternal::hks::InternString*) = 0;
        virtual void onForNumericInitValueStart() = 0;
        virtual void onForNumericInitValueEnd() = 0;
        virtual void onForNumericLimitValueStart() = 0;
        virtual void onForNumericLimitValueEnd() = 0;
        virtual void onForNumericStepValueStart() = 0;
        virtual void onForNumericStepValueEnd() = 0;
        virtual void onForNumericDefaultStep() = 0;
        virtual void onForListStart() = 0;
        virtual void onForListEnd() = 0;
        virtual void onForListIteratorsStart() = 0;
        virtual void onForListIteratorsEnd() = 0;
        virtual void onForListIterator(hkbInternal::hks::InternString*) = 0;
        virtual void onForListIterSourceStart() = 0;
        virtual void onForListIterSourceEnd(const unsigned int) = 0;
        virtual void onRepeatStart() = 0;
        virtual void onRepeatEnd() = 0;
        virtual void onRepeatBodyStart() = 0;
        virtual void onRepeatBodyEnd() = 0;
        virtual void onRepeatConditionalStart() = 0;
        virtual void onRepeatConditionalEnd() = 0;
        virtual void onFunctionStart() = 0;
        virtual void onFunctionEnd(const unsigned int) = 0;
        virtual void onFunctionFirstName(hkbInternal::hks::InternString*) = 0;
        virtual void onFunctionNameField(hkbInternal::hks::InternString*) = 0;
        virtual void onFunctionNeedsSelf(hkbInternal::hks::InternString*) = 0;
        virtual void onFunctionArglistStart() = 0;
        virtual void onFunctionArglistEnd() = 0;
        virtual void onFunctionParam(hkbInternal::hks::InternString*) = 0;
        virtual void onFunctionParamVararg() = 0;
        virtual void onFunctionArglistEmpty() = 0;
        virtual void onFunctionBodyStart() = 0;
        virtual void onFunctionBodyEnd() = 0;
        virtual void onFunctionCall() = 0;
        virtual void onLocalFunctionStart() = 0;
        virtual void onLocalFunctionName(hkbInternal::hks::InternString*) = 0;
        virtual void onLocalFunctionEnd() = 0;
        virtual void onLocalDefStart() = 0;
        virtual void onLocalDefEnd() = 0;
        virtual void onLocalDefined(hkbInternal::hks::InternString*) = 0;
        virtual void onLocalDefAssignmentStart() = 0;
        virtual void onLocalDefAssignmentEnd(const unsigned int) = 0;
        virtual void onLocalDefNoAssignment() = 0;
        virtual void onReturnEmpty() = 0;
        virtual void onReturnListStart() = 0;
        virtual void onReturnListEnd(const unsigned int) = 0;
        virtual void onBreak() = 0;
        virtual void onPrefixSubExpressionStart() = 0;
        virtual void onPrefixSubExpressionEnd() = 0;
        virtual void onPrefixIdent(hkbInternal::hks::InternString*) = 0;
        virtual void onFieldSeparator() = 0;
        virtual void onField(hkbInternal::hks::InternString*) = 0;
        virtual void onIndexStart() = 0;
        virtual void onIndexEnd() = 0;
        virtual void onFunctionArgumentsStart() = 0;
        virtual void onFunctionArgumentsEnd(const unsigned int) = 0;
        virtual void onFunctionArgumentsEmpty() = 0;
        virtual void onFunctionArgumentsTable() = 0;
        virtual void onFunctionArgumentsLiteral(hkbInternal::hks::InternString*) = 0;
        virtual void onFunctionArgumentsListStart() = 0;
        virtual void onFunctionArgumentsListEnd() = 0;
        virtual void onFunctionBodystatStart(const int, const unsigned int) = 0;
        virtual void onFunctionBodystatEnd() = 0;
        virtual void onFunctionNameParsed() = 0;
        virtual void onConstructorStart() = 0;
        virtual void onConstructorEnd() = 0;
        virtual void onConstructorNextField() = 0;
        virtual void onConstructorListFieldStart() = 0;
        virtual void onConstructorListFieldEnd() = 0;
        virtual void onRecordFieldStart() = 0;
        virtual void onRecordFieldEnd() = 0;
        virtual void onRecordFieldIdent(hkbInternal::hks::InternString*) = 0;
        virtual void onRecordFieldAssignment() = 0;
        virtual void onExpressionStart() = 0;
        virtual void onExpressionEnd() = 0;
        virtual void onExpressionNumber(const float) = 0;
        virtual void onExpressionString(hkbInternal::hks::InternString*) = 0;
        virtual void onExpressionIntLiteral(const unsigned __int64, const int) = 0;
        virtual void onExpressionNil() = 0;
        virtual void onExpressionTrue() = 0;
        virtual void onExpressionFalse() = 0;
        virtual void onExpressionDots() = 0;
        virtual void onExpressionListNext() = 0;
        virtual void onSingleExpressionStart() = 0;
        virtual void onSingleExpressionEnd() = 0;
        virtual void onSubexpressionStart() = 0;
        virtual void onUnaryOperatorStart(const unsigned int) = 0;
        virtual void onUnaryOperatorEnd(const unsigned int) = 0;
        virtual void onInfixOperatorStart(const unsigned int) = 0;
        virtual void onInfixOperatorEnd(const unsigned int) = 0;
        virtual void onSubexpressionEnd() = 0;
        virtual void onExpressionIndexStart() = 0;
        virtual void onExpressionIndexEnd() = 0;
        virtual void onPrimaryExpressionStart() = 0;
        virtual void onPrimaryExpressionEnd() = 0;
        virtual void onSelfCall(hkbInternal::hks::InternString*) = 0;
        virtual void onAssignmentStart(const unsigned int) = 0;
        virtual void onAssignmentEnd(const unsigned int) = 0;
        virtual void onAssignmentNextStart() = 0;
        virtual void onAssignmentNextEnd() = 0;
        virtual void onAssignmentBodyStart() = 0;
        virtual void onAssignmentBodyEnd(const unsigned int) = 0;
        virtual void onStatementStart() = 0;
        virtual void onStatementEnd() = 0;
        virtual void onSimpleStatementStart() = 0;
        virtual void onSimpleStatementEnd() = 0;
        virtual void onSimpleStatementFuncall() = 0;
        virtual void onConditionalStart() = 0;
        virtual void onConditionalEnd() = 0;
        virtual void onForNumericIteratorTyped(hkbInternal::hks::InternString*, hkbInternal::hks::InternString*) = 0;
        virtual void onForListIteratorTyped(hkbInternal::hks::InternString*, hkbInternal::hks::InternString*) = 0;
        virtual void onFunctionParamTyped(hkbInternal::hks::InternString*, hkbInternal::hks::InternString*) = 0;
        virtual void onLocalDefinedTyped(hkbInternal::hks::InternString*, hkbInternal::hks::InternString*) = 0;
        virtual void onDefstruct(hkbInternal::hks::InternString*) = 0;
        virtual void onDefstructBacktable() = 0;
        virtual void onDefstructMetaslot(hkbInternal::hks::InternString*) = 0;
        virtual void onDefstructDefSlot(hkbInternal::hks::InternString*, hkbInternal::hks::InternString*) = 0;
        virtual void onDefstructEnd() = 0;
        virtual void onMkStructStart(hkbInternal::hks::InternString*) = 0;
        virtual void onMkStructEnd() = 0;
        virtual hkbInternal::hks::Method* getCompiledFunction() = 0;
        virtual hkbInternal::hks::CompilerStateInterface* setStateInterface(hkbInternal::hks::CompilerStateInterface*) = 0;
    };
}}

// src: PDB 1.10.155 (bases, the destructor, the constructor, methods operator=, parseConstructor, parseFunctionBody, parsePrimaryExpression, parseSimpleExpression, parseStructConstructor, parameter names, the members used, at their offsets, static members, the size, 0x38, gaps named by their offset)
namespace hkbInternal { namespace hks
{
    class Parser : public hkbInternal::hks::CompilerTokens, public hkbInternal::hks::BinOperatorEnum, public hkbInternal::hks::UnOperatorEnum
    {
    public:
        struct OperatorPriorityDesc;

        void operator=(const hkbInternal::hks::Parser&);
        Parser(hkbInternal::lua_State* state, hkbInternal::hks::CompilerLexer* lexer, hkbInternal::hks::CompilerParseAcceptor* acceptor, hkbInternal::hks::CompilerStateInterface* stateInterface);
        ~Parser();

    protected:
        void parseFunctionBody(const int needsSelf, const unsigned int lineNumber);
        void parseStructConstructor();
        void parseSimpleExpression();
        void parsePrimaryExpression(int& isExpressionCall);
        void parseConstructor();

    public:
        static const unsigned int c_unaryPriority;
        static const hkbInternal::hks::Parser::OperatorPriorityDesc c_opPriority[0];

        hkbInternal::lua_State* const m_state;
        hkbInternal::hks::CompilerStateInterface* const m_compilerState;
        hkbInternal::hks::CompilerLexer* const m_lexer;
        hkbInternal::hks::CompilerParseAcceptor* const m_acceptor;
        unsigned int m_numLevels;
        hkbInternal::hks::InternString* m_internedSource;
    };
}}


namespace hkbInternal { namespace hks
{
    // src: PC_PDB_2019 0x141a214f0
    void Parser::parseSimpleExpression()
    {
        const CompilerToken& token = m_lexer->hkbInternal_hks_CompilerLexer_getCurrentToken();

        switch (token.m_id)
        {
        case 0x7b:
            return parseConstructor();
        case 0x400007:
            m_acceptor->onExpressionFalse();
            break;
        case 0x400009:
            m_lexer->readToken();
            return parseFunctionBody(0, m_lexer->getLineNumber());
        case 0x40000d:
            m_acceptor->onExpressionNil();
            break;
        case 0x400013:
            m_acceptor->onExpressionTrue();
            break;
        case 0x400017:
            return parseStructConstructor();
        case 0x40001a:
            m_acceptor->onExpressionDots();
            break;
        case 0x40001f:
            m_acceptor->onExpressionNumber(token.m_number);
            break;
        case 0x400020:
        case 0x400021:
            m_acceptor->onExpressionIntLiteral(token.m_literalInt, token.m_id);
            break;
        case 0x400023:
            m_acceptor->onExpressionString(token.m_string);
            break;
        default:
        {
            int isExpressionCallIgnored;
            parsePrimaryExpression(isExpressionCallIgnored);
            return;
        }
        }

        m_lexer->readToken();
    }
}}
}   // namespace ns_hkbInternal_hks_Parser_parseSimpleExpression

// @f4 0x141a21690  Havok/script/vm/virtualmachine/compiler/compilerparser.cpp:696
namespace ns_hkbInternal_hks_Parser_parseListField {
struct Parser;
struct CompilerParseAcceptor;

struct Parser
{
    uint8_t pad0[0x20];
    CompilerParseAcceptor* m20; // +0x20
    void parseListField();
};

struct CompilerParseAcceptor
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
};

void hkbInternal_hks_Parser_parseExpression(void*);

void Parser::parseListField()
{
    m20->vf93();
    hkbInternal_hks_Parser_parseExpression(this);
    m20->vf94();
}
}   // namespace ns_hkbInternal_hks_Parser_parseListField

// @f4 0x141a216d0  Havok/script/vm/virtualmachine/compiler/compilerparser.cpp:704
namespace ns_hkbInternal_hks_Parser_parseRecordField {
struct CompilerParseAcceptor {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual void unk2b8();
    virtual void unk2c0();
    virtual void unk2c8();
    virtual void unk2d0();
    virtual void unk2d8();
    virtual void unk2e0();
    virtual void unk2e8();
    virtual void unk2f0();
    virtual void unk2f8();
    virtual void unk300();
    virtual void HandleMessage(void* message);
    virtual void unk308();
    virtual void unk318();
};

struct Message {
    uint32_t type;
    void* data;
};

struct Parser {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* other;
    CompilerParseAcceptor* interface;
    void* result;
    void parseRecordField();
};

void* hkbInternal_hks_CompilerLexer_getCurrentToken(void* other);
void hkbInternal_hks_CompilerLexer_readToken(void* other);
void hkbInternal_hks_Parser_parseIndex(Parser* context);
void hkbInternal_hks_Parser_checkExpectedToken(void*,int);
void hkbInternal_hks_Parser_parseExpression(Parser* context);

void Parser::parseRecordField()
{
    interface->unk2f8();

    Message* message = (Message*)hkbInternal_hks_CompilerLexer_getCurrentToken(other);
    if (message->type == 0x400022) {
        interface->HandleMessage(message->data);
        hkbInternal_hks_CompilerLexer_readToken(other);
    } else {
        hkbInternal_hks_Parser_parseIndex(this);
    }

    hkbInternal_hks_Parser_checkExpectedToken(this, 0x3d);
    interface->unk308();
    hkbInternal_hks_Parser_parseExpression(this);
    interface->unk300();
}
}   // namespace ns_hkbInternal_hks_Parser_parseRecordField

// @f4 0x141a218c0  Havok/script/vm/virtualmachine/compiler/compilerparser.cpp:737
namespace ns_hkbInternal_hks_Parser_parseConstructor {
// src: PC_PDB_2019 0x141a218c0

namespace hkbInternal {
namespace hks {

class CompilerToken {
public:
    int32_t m_type;
};

class CompilerLexer {
public:
    uint32_t getLineNumber() const;
    const CompilerToken& peekNextToken();
    void readToken();
};

class CompilerParseAcceptor {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64();
    virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69();
    virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74();
    virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79();
    virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83(); virtual void v84();
    virtual void v85(); virtual void v86(); virtual void v87(); virtual void v88(); virtual void v89();
    virtual void beginConstructor();      // +0x2d0 (90)
    virtual void endConstructor();        // +0x2d8 (91)
    virtual void beginConstructorField(); // +0x2e0 (92)
};

class Parser {
public:
    uint8_t unk00[0x18];
    CompilerLexer* m_lexer;            // +0x18
    CompilerParseAcceptor* m_acceptor; // +0x20

protected:
    void checkExpectedToken(int tok);
    void checkExectedClosing(int openTok, int closeTok, uint32_t line);
    void parseListField();
    void parseRecordField();
    void parseConstructor();
};

} // namespace hks
} // namespace hkbInternal

extern const hkbInternal::hks::CompilerToken& hkbInternal_hks_CompilerLexer_getCurrentToken(hkbInternal::hks::CompilerLexer* lexer);

void hkbInternal::hks::Parser::parseConstructor()
{
    uint32_t line = m_lexer->getLineNumber();
    m_acceptor->beginConstructor();
    checkExpectedToken('{');
    if (hkbInternal_hks_CompilerLexer_getCurrentToken(m_lexer).m_type != '}') {
        do {
            m_acceptor->beginConstructorField();
            CompilerLexer* lexer = m_lexer;
            int tok = hkbInternal_hks_CompilerLexer_getCurrentToken(lexer).m_type;
            switch (tok) {
            case '[':
                parseRecordField();
                break;
            case 0x400022:
                if (lexer->peekNextToken().m_type == '=') {
                    parseRecordField();
                } else {
                    parseListField();
                }
                break;
            default:
                parseListField();
                break;
            }
            CompilerLexer* lexer2 = m_lexer;
            int sep = hkbInternal_hks_CompilerLexer_getCurrentToken(lexer2).m_type;
            if (sep != ',' && sep != ';') {
                break;
            }
            lexer2->readToken();
        } while (hkbInternal_hks_CompilerLexer_getCurrentToken(m_lexer).m_type != '}');
    }
    checkExectedClosing('{', '}', line);
    m_acceptor->endConstructor();
}
}   // namespace ns_hkbInternal_hks_Parser_parseConstructor

// @f4 0x141a219d0  Havok/script/vm/virtualmachine/compiler/compilerparser.cpp:1023
int hkbInternal_hks_Parser_resolveUnOperator(void* unused, const int* value)
{
    int code = *value;
    switch (code)
    {
    case 0x23:
        return 2;
    case 0x2d:
        return 0;
    case 0x40000e:
        return 1;
    default:
        return 3;
    }
}

// @f4 0x141a21a00  Havok/script/vm/virtualmachine/compiler/compilerparser.cpp:1035
// src: PC_PDB_2019 0x141a21a00
int LocalFn(void*, const int* tok) {
    switch (*tok) {
    case 0x2b:
        return 0;
    case 0x2d:
        return 1;
    case 0x2a:
        return 2;
    case 0x2f:
        return 3;
    case 0x25:
        return 4;
    case 0x5e:
        return 5;
    case 0x400019:
        return 6;
    case 0x40001e:
        return 7;
    case 0x40001b:
        return 8;
    case 0x3c:
        return 9;
    case 0x40001d:
        return 10;
    case 0x3e:
        return 11;
    case 0x40001c:
        return 12;
    case 0x400001:
        return 13;
    case 0x40000f:
        return 14;
    default:
        return 15;
    }
}

// @f4 0x141a21b40  Havok/script/vm/virtualmachine/compiler/compilerparser.cpp:1059
namespace ns_hkbInternal_hks_Parser_parseSubexpression {
// src: PC_PDB_2019 0x141a21b40
namespace hkbInternal {
namespace hks {
class InternString;
class CompilerToken { public: int type; int pad; void* value; };
class CompilerLexer { public: void readToken(); };
}
}
extern "C" hkbInternal::hks::CompilerToken* hkbInternal_hks_CompilerLexer_getCurrentToken(hkbInternal::hks::CompilerLexer* lexer);
extern "C" const unsigned char hkbInternal_hks_Parser_c_opPriority[];
namespace hkbInternal {
namespace hks {
class CompilerParseAcceptor {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void sl0();
    virtual void sl1(unsigned int op);
    virtual void sl2(unsigned int op);
    virtual void sl3(unsigned int op);
    virtual void sl4(unsigned int op);
    virtual void sl5();
};
class lua_State;
class CompilerStateInterface;
class Parser {
protected:
    unsigned int parseSubexpression(int limit);
    void enterLevel();
    void leaveLevel();
    unsigned int resolveUnOperator(const CompilerToken& t) const;
    unsigned int resolveBinOperator(const CompilerToken& t) const;
    void parseSimpleExpression();
private:
    char pad0[8];
    lua_State* m_state;
    CompilerStateInterface* m_compilerState;
    CompilerLexer* m_lexer;
    CompilerParseAcceptor* m_acceptor;
    unsigned int m_numLevels;
    InternString* m_internedSource;
};
unsigned int Parser::parseSubexpression(int limit)
{
    enterLevel();
    m_acceptor->sl0();
    unsigned int op = resolveUnOperator(*hkbInternal_hks_CompilerLexer_getCurrentToken(m_lexer));
    if (op != 3) {
        m_acceptor->sl1(op);
        m_lexer->readToken();
        parseSubexpression(8);
        m_acceptor->sl2(op);
    } else {
        parseSimpleExpression();
    }
    unsigned int bin = resolveBinOperator(*hkbInternal_hks_CompilerLexer_getCurrentToken(m_lexer));
    while (bin != 0xf && (int)hkbInternal_hks_Parser_c_opPriority[(unsigned __int64)bin * 2] > limit) {
        m_lexer->readToken();
        m_acceptor->sl3(bin);
        unsigned int next = parseSubexpression(hkbInternal_hks_Parser_c_opPriority[(unsigned __int64)bin * 2 + 1]);
        m_acceptor->sl4(bin);
        bin = next;
    }
    m_acceptor->sl5();
    leaveLevel();
    return bin;
}
}
}
}   // namespace ns_hkbInternal_hks_Parser_parseSubexpression

// @f4 0x141a21c80  Havok/script/vm/virtualmachine/compiler/compilerparser.cpp:1096
namespace ns_hkbInternal_hks_Parser_parseExpression {
struct Parser;
struct CompilerParseAcceptor;

struct Parser
{
    uint8_t pad0[0x20];
    CompilerParseAcceptor* m20; // +0x20
    void parseExpression();
};

struct CompilerParseAcceptor
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
};

void hkbInternal_hks_Parser_parseSubexpression(void*, int);

void Parser::parseExpression()
{
    m20->vf99();
    hkbInternal_hks_Parser_parseSubexpression(this, 0);
    m20->vf100();
}
}   // namespace ns_hkbInternal_hks_Parser_parseExpression

// @f4 0x141a21cc0  Havok/script/vm/virtualmachine/compiler/compilerparser.cpp:1104
namespace ns_hkbInternal_hks_Parser_parseSingleExpression {
// addr: 0x141a21cc0
// src: reasoned name

struct Parser {
    char pad00[0x20];
    void* object;
    void parseSingleExpression();
};

struct Vtable {
    char pad00[0x368];
    void (*fn368)(void* self);
    void (*fn370)(void* self);
};

extern void hkbInternal_hks_Parser_parseExpression(void* self);

void Parser::parseSingleExpression()
{
    void* object = this->object;
    Vtable* vt = *(Vtable**)object;
    vt->fn368(object);
    hkbInternal_hks_Parser_parseExpression(this);
    object = this->object;
    vt = *(Vtable**)object;
    vt->fn370(object);
}
}   // namespace ns_hkbInternal_hks_Parser_parseSingleExpression

// @f4 0x141a21d00  Havok/script/vm/virtualmachine/compiler/compilerparser.cpp:1113
namespace ns_hkbInternal_hks_Parser_parseStatement {
struct Parser {
  char pad[8]; void* m_state; void* m_compilerState; void* m_lexer; void* m_acceptor;
  unsigned int m_numLevels; void* m_internedSource;
    int parseStatement();
};
void hkbInternal_hks_CompilerLexer_readToken(void* lexer);                 // CompilerLexer::readToken
unsigned int hkbInternal_hks_CompilerLexer_getLineNumber(const void* lexer);   // CompilerLexer::getLineNumber
CompilerToken* hkbInternal_hks_CompilerLexer_getCurrentToken(void* lexer);       // current token
void hkbInternal_hks_Parser_parseBlock(Parser* p);                   // parseBlock
void hkbInternal_hks_Parser_parseIf(Parser* p, unsigned int line); // parseIf
void hkbInternal_hks_Parser_parseWhile(Parser* p, unsigned int line); // parseWhile
void hkbInternal_hks_Parser_parseFor(Parser* p, unsigned int line); // parseFor
void hkbInternal_hks_Parser_parseRepeat(Parser* p, unsigned int line); // parseRepeat
void hkbInternal_hks_Parser_parseFunction(Parser* p, unsigned int line); // parseFunction
void hkbInternal_hks_Parser_parseLocalFunction(Parser* p);                   // parseLocalFunction
void hkbInternal_hks_Parser_parseLocalDefinition(Parser* p);                   // parseLocalDefinition
void hkbInternal_hks_Parser_parseReturn(Parser* p);                   // parseReturn
void hkbInternal_hks_Parser_parseBreak(Parser* p);                   // parseBreak
void hkbInternal_hks_Parser_parseDefstruct(Parser* p);                   // parseDefstruct
void hkbInternal_hks_Parser_parseSimpleStatement(Parser* p);                   // parseSimpleStatement
void hkbInternal_hks_Parser_checkExectedClosing(Parser* p, int what, int who, unsigned int line); // checkExectedClosing

int Parser::parseStatement()
{
  void* lexer = m_lexer;
  unsigned int line = hkbInternal_hks_CompilerLexer_getLineNumber(lexer);
  switch (hkbInternal_hks_CompilerLexer_getCurrentToken(lexer)->type) {
  case 0x40000a:  // if
    hkbInternal_hks_Parser_parseIf(this, line);
    return 0;
  case 0x400015:  // while
    hkbInternal_hks_Parser_parseWhile(this, line);
    return 0;
  case 0x400003:  // do
    hkbInternal_hks_CompilerLexer_readToken(lexer);
    hkbInternal_hks_Parser_parseBlock(this);
    hkbInternal_hks_Parser_checkExectedClosing(this, 0x400003, 0x400006, line);
    return 0;
  case 0x400008:  // for
    hkbInternal_hks_Parser_parseFor(this, line);
    return 0;
  case 0x400010:  // repeat
    hkbInternal_hks_Parser_parseRepeat(this, line);
    return 0;
  case 0x400009:  // function
    hkbInternal_hks_Parser_parseFunction(this, line);
    return 0;
  case 0x40000c:  // local
    hkbInternal_hks_CompilerLexer_readToken(lexer);
    if (hkbInternal_hks_CompilerLexer_getCurrentToken(m_lexer)->type == 0x400009)
      hkbInternal_hks_Parser_parseLocalFunction(this);
    else
      hkbInternal_hks_Parser_parseLocalDefinition(this);
    return 0;
  case 0x400011:  // return
    hkbInternal_hks_Parser_parseReturn(this);
    return 1;
  case 0x400002:  // break
    hkbInternal_hks_CompilerLexer_readToken(lexer);
    hkbInternal_hks_Parser_parseBreak(this);
    return 1;
  case 0x400016:  // defstruct
    hkbInternal_hks_CompilerLexer_readToken(lexer);
    hkbInternal_hks_Parser_parseDefstruct(this);
    return 0;
  default:
    hkbInternal_hks_Parser_parseSimpleStatement(this);
    return 0;
  }
}
}   // namespace ns_hkbInternal_hks_Parser_parseStatement

// @f4 0x141a21f40  Havok/script/vm/virtualmachine/compiler/compilerparser.cpp:1244
namespace ns_hkbInternal_hks_Parser_isFollowBlock {
// int hkbInternal::hks::Parser::isFollowBlock() const
// src: PC_PDB_2019 0x141a21f40
struct Token
{
    int token;
};

struct CompilerLexer
{
    const Token* hkbInternal_hks_CompilerLexer_getCurrentToken(); // the current token
};

struct Parser
{
    char pad[0x18];
    CompilerLexer* m_lexer;
    int hkbInternal_hks_Parser_isFollowBlock() const;
};

int Parser::hkbInternal_hks_Parser_isFollowBlock() const
{
    switch (m_lexer->hkbInternal_hks_CompilerLexer_getCurrentToken()->token)
    {
    case 0x400004:
    case 0x400005:
    case 0x400006:
    case 0x400014:
    case 0x400024:
        return 1;
    default:
        return 0;
    }
}
}   // namespace ns_hkbInternal_hks_Parser_isFollowBlock

// @f4 0x141a21f90  Havok/script/vm/virtualmachine/compiler/compilerparser.cpp:54
extern void hkbInternal_hkss_stringPrint(uint64_t, uint64_t, uint64_t, uint64_t);
extern void hkbInternal_hks_CompilerToken_toString(uint64_t, uint64_t, uint64_t);
extern void hkbInternal_hks_Parser_signalError(uint64_t, uint64_t);

void hkbInternal_hks_Parser_signalTokenExpectedError(uint64_t self,uint32_t expected)
{
  uint32_t buffer118 [4];
  uint8_t buffer108 [128];
  uint8_t buffer88 [128];

  buffer118[0] = expected;
  hkbInternal_hks_CompilerToken_toString((uint64_t)(buffer118), (uint64_t)(buffer108), (uint64_t)(0x80));
  hkbInternal_hkss_stringPrint((uint64_t)(buffer88), (uint64_t)(0x80), (uint64_t)("%s expected"), (uint64_t)(buffer108));
  hkbInternal_hks_Parser_signalError((uint64_t)(self), (uint64_t)(buffer88));
  return;
}

// @f4 0x141a22000  Havok/script/vm/virtualmachine/compiler/compilerparser.cpp:73
namespace ns_hkbInternal_hks_Parser_checkExpectedToken {
struct Parser;

struct Parser
{
    uint8_t pad0[0x18];
    void* m_lexer; // +0x18
    void checkExpectedToken();
};

void hkbInternal_hks_CompilerLexer_readToken(void*);
void hkbInternal_hks_Parser_checkCurrentToken(void*);

void Parser::checkExpectedToken()
{
    hkbInternal_hks_Parser_checkCurrentToken(this);
    hkbInternal_hks_CompilerLexer_readToken(m_lexer);
}
}   // namespace ns_hkbInternal_hks_Parser_checkExpectedToken

// @f4 0x141a22030  Havok/script/vm/virtualmachine/compiler/compilerparser.cpp:79
namespace ns_hkbInternal_hks_Parser_checkCurrentToken {
struct Parser;
struct Object2;

struct Parser
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
    void checkCurrentToken(int apArg2);
};

struct Object2
{
    int m0; // +0x0
};

Object2* hkbInternal_hks_CompilerLexer_getCurrentToken(void*, int);
void hkbInternal_hks_Parser_signalTokenExpectedError(void*, int);

void Parser::checkCurrentToken(int expected)
{
    if ((hkbInternal_hks_CompilerLexer_getCurrentToken(m18, expected))->m0 != expected)
    {
        hkbInternal_hks_Parser_signalTokenExpectedError(this, expected);
    }
}
}   // namespace ns_hkbInternal_hks_Parser_checkCurrentToken

// @f4 0x141a22070  Havok/script/vm/virtualmachine/compiler/compilerparser.cpp:88
namespace ns_hkbInternal_hks_Parser_checkExectedClosing {
extern const char str_s_expected_to_close_s_at_line_i[]; // src: STRING "%s expected (to close %s at line %i)"

namespace hkbInternal
{
struct lua_State;

// src: PC_PDB_2019 0x141a05f50
int hkss_stringPrint(char* buffer, size_t capacity, const char* format, ...);

namespace hks
{
class CompilerStateInterface;
class CompilerParseAcceptor;
class InternString;

// src: PC_PDB_2019, Parser base classes
class CompilerTokens {};
class BinOperatorEnum {};
class UnOperatorEnum {};

// src: PC_PDB_2019 0x141a1e8d0
class CompilerToken
{
public:
    explicit CompilerToken(int tokenType) : type(tokenType) {}
    bool operator!=(int tokenType) const { return type != tokenType; } // src: PC_PDB_2019 0x141a4ae00

    int type; // src: reasoned name for the token discriminator

    // src: reasoned token payload for number and string literals
    union
    {
        double number;
        InternString* string;
    } value;

    void toString(char* buffer, size_t capacity) const;
};

// src: PC_PDB_2019 0x141a1ec80, 0x141a1ed10
class CompilerLexer
{
public:
    const CompilerToken& hkbInternal_hks_CompilerLexer_getCurrentToken();
    void readToken();
    unsigned int getLineNumber() const;
};

// src: PC_PDB_2019 0x141a22070
class Parser : public CompilerTokens, public BinOperatorEnum, public UnOperatorEnum
{
public:
    void signalError(const char* message); // src: PC_PDB_2019 0x141a20030

protected:
    void signalTokenExpectedError(int expected); // src: PC_PDB_2019 0x141a21f90
    void checkExectedClosing(int openToken, int expectedClose, unsigned int lineStarted);

private:
    lua_State* m_state;
    CompilerStateInterface* m_compilerState;
    CompilerLexer* m_lexer;
    CompilerParseAcceptor* m_acceptor;
    unsigned int m_numLevels;
    InternString* m_internedSource;
};
}
}

// src: PC_PDB_2019 0x141a22070
void hkbInternal::hks::Parser::checkExectedClosing(
    int openToken, int expectedClose, unsigned int lineStarted)
{
    Parser* __restrict parser = this;
    const CompilerToken& currentToken = parser->m_lexer->hkbInternal_hks_CompilerLexer_getCurrentToken();
    CompilerLexer& lexer = *parser->m_lexer;
    if (currentToken != expectedClose)
    {
        const unsigned int currentLine = lexer.getLineNumber();
        if (currentLine == lineStarted)
        {
            parser->signalTokenExpectedError(expectedClose);
            return;
        }

        char errorMessage[256];
        char openTokenStr[128];
        char closeTokenStr[128];
        CompilerToken(openToken).toString(openTokenStr, sizeof openTokenStr);
        CompilerToken(expectedClose).toString(closeTokenStr, sizeof closeTokenStr);
        hkss_stringPrint(errorMessage, sizeof errorMessage,
            str_s_expected_to_close_s_at_line_i, closeTokenStr, openTokenStr, static_cast<int>(lineStarted));
        parser->signalError(errorMessage);
        return;
    }

    lexer.readToken();
}
}   // namespace ns_hkbInternal_hks_Parser_checkExectedClosing

// @f4 0x141a22160  Havok/script/vm/virtualmachine/compiler/compilerparser.cpp:65
namespace ns_hkbInternal_hks_Parser_skipOptionalToken {
struct Parser;
struct Object2;

struct Parser
{
    uint8_t pad0[0x18];
    void* m_lexer; // +0x18
    void skipOptionalToken(int apArg2);
};

struct Object2
{
    int m0; // +0x0
};

void hkbInternal_hks_CompilerLexer_readToken(void*);
Object2* hkbInternal_hks_CompilerLexer_getCurrentToken(void*, int);

void Parser::skipOptionalToken(int expected)
{
    void* value = m_lexer;
    if ((hkbInternal_hks_CompilerLexer_getCurrentToken(m_lexer, expected))->m0 == expected)
    {
        hkbInternal_hks_CompilerLexer_readToken(value);
    }
}
}   // namespace ns_hkbInternal_hks_Parser_skipOptionalToken

// @f4 0x141a221a0  Havok/script/vm/virtualmachine/compiler/compilerparser.cpp:1255
namespace ns_hkbInternal_hks_Parser_enterLevel {
void hkbInternal_hks_Parser_signalError(void* context, const char* message);

struct Parser
{
    uint64_t unk00;
    uint64_t m_state;
    uint64_t m_compilerState;
    uint64_t m_lexer;
    uint64_t m_acceptor;
    uint32_t m_numLevels;
    void enterLevel();
};

void Parser::enterLevel()
{
    if (m_numLevels > 0x7f)
        hkbInternal_hks_Parser_signalError(this, "chunk has too many syntax levels");
    m_numLevels++;
}
}   // namespace ns_hkbInternal_hks_Parser_enterLevel

// @f4 0x141a221e0  Havok/script/vm/virtualmachine/compiler/compilerparser.cpp:1264
namespace ns_hkbInternal_hks_Parser_leaveLevel {
// src: PC_PDB_2019 0x141a221e0  void hkbInternal::hks::Parser::leaveLevel()
struct hkbInternal_hks_Parser_leaveLevel
{
    uint8_t pad0[0x28];   // 0x00
    int value;                // 0x28
    void dec();
};

void hkbInternal_hks_Parser_leaveLevel::dec()
{
    --value;
}
}   // namespace ns_hkbInternal_hks_Parser_leaveLevel

// @f4 0x141a221f0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:46
namespace ns_hkbInternal_hks_CodeGenerator_ctor {
namespace hkbInternal {
namespace hks {class CodeGenerator;class HksGlobal;class InternString;class Method;}
struct lua_State {uint64_t chunkHeader[2];hks::HksGlobal* m_global;};
struct HksCompilerSettings {int m_emitStructCode;const char** m_stripNames;int m_emitGlobalMemoization,_m_isHksGlobalMemoTestingMode,m_bytecodeSharingFormat,m_enableIntLiterals;void* m_debugMap;};
namespace hks {
class HksGlobal {public:unsigned char globalState[0x150];CodeGenerator* m_codeGenerator;};
class CompilerStateInterface;
class __declspec(novtable) CompilerParseAcceptor {public:virtual ~CompilerParseAcceptor();};
class BinOperatorEnum {};class UnOperatorEnum {};
struct StructSlot {StructSlot():m_name(0),m_protoIndex(0),m_type(0),m_specialSlot(0){}InternString* m_name;unsigned short m_protoIndex;unsigned char m_type;int m_specialSlot;unsigned char m_slotIndex,m_slotPosIndex;};
struct StructProto {uint64_t m_slotsSize;int m_hasMeta,m_hasBacking,m_isForward;unsigned short m_protoIndex;InternString* m_name;StructSlot m_slots[1];};
template<class T,int Initial,int Growth> class HksDynamicVector {
public:
    struct Node {
        Node():m_buffer(reinterpret_cast<T*>(m_bufferStorage)),m_nextNode(0),m_prevNode(0){}
        uint64_t m_bufferStorage[sizeof(T)*Initial/8];
        T* m_buffer;
        Node* m_nextNode;Node* m_prevNode;
    };
    HksDynamicVector(lua_State* state):m_state(state),m_firstNode(0),m_currentNode(0),m_bufferCurrentPlace(0),m_bufferNextPlace(0),m_size(0),m_storageSize(0) {m_firstNode=&m_stackNode;m_currentNode=m_firstNode;m_bufferNextPlace=m_currentNode->m_buffer;m_storageSize=Initial;}
    lua_State* m_state;
    Node m_stackNode;
    Node *m_firstNode,*m_currentNode;
    T *m_bufferCurrentPlace,*m_bufferNextPlace;
    unsigned int m_size,m_storageSize;
};
template<class T,int Initial,int Growth> class HksDynamicDestructVector : public HksDynamicVector<T,Initial,Growth> {public:HksDynamicDestructVector(lua_State* state):HksDynamicVector<T,Initial,Growth>(state){}};
class CodeGenerator : public CompilerParseAcceptor,public BinOperatorEnum,public UnOperatorEnum {
public:
    struct ConstructorState {uint64_t stateStorage[34];};
    struct NamePart {InternString* m_name;int m_type;};
    struct FunctionGenerationState {uint64_t stateStorage[962];};
    CodeGenerator(lua_State*,CompilerStateInterface*,const HksCompilerSettings&);
    virtual ~CodeGenerator();
    lua_State* m_state;
    CodeGenerator* m_next;
    CompilerStateInterface* m_stateInterface;
    HksCompilerSettings m_settings;
    HksDynamicDestructVector<ConstructorState,4,2> m_tableConstructors;
    HksDynamicVector<NamePart,4,2> m_functionNameStack;
    HksDynamicDestructVector<FunctionGenerationState,4,4> m_fungenStack;
    int m_assignmentSkipStore;
    unsigned int m_assignmentNumExpressions;
    Method* m_parseResult;
    StructProto m_structProto;
    StructSlot m_dummySlots[223];
    const StructProto* m_mkStructProto;
};
// src: PC_PDB_2019 0x141a221f0
CodeGenerator::CodeGenerator(lua_State* s,CompilerStateInterface* stateInterface,const HksCompilerSettings& settings):m_state(s),m_stateInterface(stateInterface),m_settings(settings),m_tableConstructors(m_state),m_functionNameStack(m_state),m_fungenStack(m_state),m_parseResult(0),m_mkStructProto(0) {
    m_next=s->m_global->m_codeGenerator;
    s->m_global->m_codeGenerator=this;
}
}}
}   // namespace ns_hkbInternal_hks_CodeGenerator_ctor

// @f4 0x141a223c0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:90
namespace ns_hkbInternal_hks_CodeGenerator_dtor {
struct CodeGenerator;
struct lua_State;
struct HksGlobal;
struct Object4;
struct Object5;
struct Object6;

struct CodeGenerator
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    lua_State* m10; // +0x10
    void* m18; // +0x18
    uint8_t pad20[0x30];
    unsigned char m50; // +0x50
    uint8_t pad51[0x487];
    Object6* m4d8; // +0x4d8
    uint8_t pad4e0[0x58];
    Object4* m538; // +0x538
    uint8_t pad540[0x20];
    unsigned char m560; // +0x560
};

struct lua_State
{
    uint8_t pad0[0x10];
    HksGlobal* m10; // +0x10
};

struct HksGlobal
{
    uint8_t pad0[0x150];
    void* m150; // +0x150
};

struct Object4
{
    uint8_t pad0[0x48];
    void* m48; // +0x48
};

struct Object5
{
    uint8_t pad0[0x48];
    void* m48; // +0x48
};

struct Object6
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

extern unsigned char hkbInternal_hks_CompilerParseAcceptor_vftable[];
extern unsigned char hkbInternal_hks_CodeGenerator_vftable[];
void hkbInternal_hks_MemoryManager_release(void*, void*, int, int);
void hkbInternal_hks_HksDynamicDestructVector_dtor_ConstructorState(void*);
void hkbInternal_hks_HksDynamicDestructVector_dtor_FunctionGenerationState_4(void*, void*);

void* hkbInternal_hks_CodeGenerator_dtor(CodeGenerator* apArg1)
{
    apArg1->m0 = hkbInternal_hks_CodeGenerator_vftable;
    void* value = apArg1->m10->m10;
    apArg1->m10->m10->m150 = apArg1->m18;
    hkbInternal_hks_HksDynamicDestructVector_dtor_FunctionGenerationState_4(&apArg1->m560, value);
    if (apArg1->m538->m48 != 0)
    {
        void* value3 = apArg1->m538->m48;
        Object5* cur = (Object5*)value3;
        void* value5;
        do
        {
            value5 = cur->m48;
            hkbInternal_hks_MemoryManager_release(apArg1->m4d8->m10, cur, 0x21 + 0x37, 0x21);
            cur = (Object5*)value5;
        } while (cur != 0);
    }
    hkbInternal_hks_HksDynamicDestructVector_dtor_ConstructorState(&apArg1->m50);
    apArg1->m0 = hkbInternal_hks_CompilerParseAcceptor_vftable;
    return hkbInternal_hks_CompilerParseAcceptor_vftable;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_dtor

// @f4 0x141a22460  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:108
typedef void (*Callback)(__int64, __int64);
void hkbInternal_hks_CodeGenerator_markMethods(__int64 obj, __int64 value)
{
    __int64 value2;
    __int64 ptr;
    __int64 cursor;
    __int64 value3;
    __int64 ptr2;
    __int64 ptr3;
    __int64 cursor2;
    value2 = *(__int64*)(obj + 0x7df0);
    if (value2 != 0) {
        ((Callback)value)(*(__int64*)(obj + 0x10), value2);
        return;
    }
    if (*(__int64*)(obj + 0x7dd0) != 0) {
        ptr = *(__int64*)(obj + 0x7dc0);
        cursor = *(__int64*)(ptr + 0x7840);
        if (cursor != 0) {
            again:
            value3 = *(__int64*)(cursor + 8);
            if (value3 != 0) {
                ((Callback)value)(*(__int64*)(obj + 0x10), value3);
            }
            ptr2 = *(__int64*)(cursor + 8);
            if (ptr2 != 0) {
                if (*(__int64*)(ptr2 + 0x40) != 0) goto done2;
            }
            if (*(__int64*)(cursor + 0xcc0) != 0) {
                ptr3 = *(__int64*)(cursor + 0xcb0);
                cursor2 = *(__int64*)(ptr3 + 0x40);
                if (cursor2 != 0) {
                    again2:
                    ((Callback)value)(*(__int64*)(obj + 0x10), *(__int64*)cursor2);
                    if (cursor2 == *(__int64*)(ptr3 + 0x40) + 56) {
                        ptr3 = *(__int64*)(ptr3 + 0x48);
                        if (ptr3 != 0) {
                            cursor2 = *(__int64*)(ptr3 + 0x40);
                            goto done;
                        }
                        cursor2 = 0;
                        ptr3 = 0;
                        goto done;
                    }
                    cursor2 += 8;
                    done:
                    if (cursor2 != *(__int64*)(cursor + 0xcc8)) {
                        if (cursor2 != 0) goto again2;
                    }
                }
            }
            done2:
            if (cursor == *(__int64*)(ptr + 0x7840) + 23088) {
                ptr = *(__int64*)(ptr + 0x7848);
                if (ptr != 0) {
                    cursor = *(__int64*)(ptr + 0x7840);
                    goto done3;
                }
                cursor = 0;
                ptr = 0;
                goto done3;
            }
            cursor += 7696;
            done3:
            if (cursor != *(__int64*)(obj + 0x7dd8)) {
                if (cursor != 0) goto again;
            }
        }
    }
}

// @f4 0x141a225b0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:147
namespace ns_hkbInternal_hks_CodeGenerator_onParseStart {
struct CodeGenerator;
struct lua_State;
struct HksGlobal;
struct Object4;

struct CodeGenerator
{
    uint8_t pad0[0x10];
    lua_State* m10; // +0x10
    uint8_t pad18[0x24];
    int m3c; // +0x3c
    uint8_t pad40[0x520];
    unsigned char m560; // +0x560
};

struct lua_State
{
    uint8_t pad0[0x10];
    HksGlobal* m10; // +0x10
};

struct HksGlobal
{
    uint8_t pad0[0x1a8];
    unsigned char m1a8; // +0x1a8
};

struct Object4
{
    uint8_t pad0[0xf58];
    unsigned char mf58; // +0xf58
};

void* hkbInternal_hks_StringTable_internPinned(void*, void*, const char*, int);
void hkbInternal_hks_CodeGenerator_FunctionGenerationState_ctor(void*, void*, CodeGenerator*, void*);
void hkbInternal_hks_CodeGenerator_FunctionGenerationState_pushConstantsHash(Object4*);
Object4* hkbInternal_hks_CodeGenerator_getTopFun(CodeGenerator*);
void hkbInternal_hks_CodeGenerator_appendCodeABC(CodeGenerator*, int, int, int, int);
void* hkbInternal_hks_HksDynamicVector_increment_FunctionGenerationState_4(void*);

void hkbInternal_hks_CodeGenerator_onParseStart(CodeGenerator* apArg1)
{
    void* result = hkbInternal_hks_StringTable_internPinned(&apArg1->m10->m10->m1a8, apArg1->m10, "(main chunk)", 0xc);
    void* result2 = hkbInternal_hks_HksDynamicVector_increment_FunctionGenerationState_4(&apArg1->m560);
    if (result2 != 0)
    {
        hkbInternal_hks_CodeGenerator_FunctionGenerationState_ctor(result2, apArg1->m10, apArg1, result);
    }
    Object4* result4 = hkbInternal_hks_CodeGenerator_getTopFun(apArg1);
    result4->mf58 = 2;
    Object4* result5 = hkbInternal_hks_CodeGenerator_getTopFun(apArg1);
    hkbInternal_hks_CodeGenerator_FunctionGenerationState_pushConstantsHash(result5);
    if (apArg1->m3c != 0)
    {
        hkbInternal_hks_CodeGenerator_appendCodeABC(apArg1, 1 + 8, 0, 1, 0);
    }
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onParseStart

// @f4 0x141a22660  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:177
namespace ns_hkbInternal_hks_CodeGenerator_onParseEnd {
namespace hkbInternal {
namespace hks {

struct Method;

template <class T, unsigned int BlockSize, unsigned int RetainedBlocks>
class HksDynamicVector {
public:
    void decrement();

    void popBack()
    {
        const size_t topOffset = 0x7870;
        T* finished = *reinterpret_cast<T**>(reinterpret_cast<unsigned char*>(this) + topOffset);
        decrement();
        finished->~T();
    }
};

class CodeGenerator {
public:
    virtual void onParseEnd();

protected:
    class FunctionGenerationState {
    public:
        ~FunctionGenerationState();
        void popConstantsHash();
    };

    FunctionGenerationState& getTopFun() const;
    void closeFunction();
};

// src: PC_PDB_2019 0x141a22660
void CodeGenerator::onParseEnd()
{
    const size_t methodOffset = 0x8;
    const size_t functionsOffset = 0x560;
    const size_t resultOffset = 0x7df0;
    typedef HksDynamicVector<FunctionGenerationState, 4, 4> FunctionStack;

    closeFunction();
    unsigned char* generator = reinterpret_cast<unsigned char*>(this);
    const unsigned char* state = reinterpret_cast<const unsigned char*>(&getTopFun());
    *reinterpret_cast<Method**>(generator + resultOffset) = *reinterpret_cast<Method* const*>(state + methodOffset);
    getTopFun().popConstantsHash();

    reinterpret_cast<FunctionStack*>(generator + functionsOffset)->popBack();
}

}
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onParseEnd

// @f4 0x141a226c0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3146
void hkbInternal_hks_CodeGenerator_enterBlock();

void hkbInternal_hks_CodeGenerator_onEnterBlock(void)
{
    hkbInternal_hks_CodeGenerator_enterBlock();
    return;
}

// @f4 0x141a226d0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3151
void hkbInternal_hks_CodeGenerator_leaveBlock();

void hkbInternal_hks_CodeGenerator_onLeaveBlock(void)
{
    hkbInternal_hks_CodeGenerator_leaveBlock();
    return;
}

// @f4 0x141a226e0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1589
namespace ns_hkbInternal_hks_CodeGenerator_onIfBranch {
struct CodeGenerator
{
    void hkbInternal_hks_CodeGenerator_onIfBranch();
};

void CodeGenerator::hkbInternal_hks_CodeGenerator_onIfBranch()
{
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onIfBranch

// @f4 0x141a226f0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1594
namespace ns_hkbInternal_hks_CodeGenerator_onIfThenStart {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x1798];
    Object2* m1798; // +0x1798
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x8];
    int m14; // +0x14
};

Object* hkbInternal_hks_CodeGenerator_getTopFun(void*);

void hkbInternal_hks_CodeGenerator_onIfThenStart(void* apArg1)
{
    Object2* value = hkbInternal_hks_CodeGenerator_getTopFun(apArg1)->m1798;
    hkbInternal_hks_CodeGenerator_getTopFun(apArg1)->m1798->m8 = value->m14;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onIfThenStart

// @f4 0x141a22730  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1600
namespace ns_hkbInternal_hks_CodeGenerator_onIfThenEnd {
struct CodeGenerator
{
    void hkbInternal_hks_CodeGenerator_onIfThenEnd();
};

void CodeGenerator::hkbInternal_hks_CodeGenerator_onIfThenEnd()
{
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onIfThenEnd

// @f4 0x141a22740  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1583
namespace ns_hkbInternal_hks_CodeGenerator_onIfStart {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x1708];
    unsigned char m1708; // +0x1708
    uint8_t pad1709[0x8f];
    Object3* m1798; // +0x1798
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x10];
    unsigned int m14; // +0x14
};

struct Object3
{
    uint8_t pad0[0x4];
    unsigned int m4; // +0x4
};

Object* hkbInternal_hks_CodeGenerator_getTopFun(void*);
Object2* hkbInternal_hks_HksDynamicVector_increment_LoopState(void*);

Object* hkbInternal_hks_CodeGenerator_onIfStart(void* apArg1)
{
    Object* result = hkbInternal_hks_CodeGenerator_getTopFun(apArg1);
    Object2* result2 = hkbInternal_hks_HksDynamicVector_increment_LoopState(&result->m1708);
    if (result2 != 0)
    {
        result2->m0 = 3;
        result2->m14 = 0xffffffff;
    }
    Object* result3 = hkbInternal_hks_CodeGenerator_getTopFun(apArg1);
    result3->m1798->m4 = 0xffffffff;
    return result3;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onIfStart

// @f4 0x141a22790  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1605
namespace ns_hkbInternal_hks_CodeGenerator_onElseifStart {
struct Target;

struct Inner
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct Outer
{
    uint8_t unk00[0x1798];
    Inner* inner;
};
Target* hkbInternal_hks_CodeGenerator_getTopFun(Target*);
uint32_t hkbInternal_hks_CodeGenerator_appendCodeJump(void* self);
void hkbInternal_hks_CodeGenerator_concatJumpLists(void* self, uint32_t* ptr, uint32_t value);
void hkbInternal_hks_CodeGenerator_patchJumpsToHere(void* self, uint32_t value);

void hkbInternal_hks_CodeGenerator_onElseifStart(void* self)
{
    Outer* outer = (Outer*)hkbInternal_hks_CodeGenerator_getTopFun((Target*)self);
    Inner* inner = outer->inner;
    uint32_t value = hkbInternal_hks_CodeGenerator_appendCodeJump(self);
    hkbInternal_hks_CodeGenerator_concatJumpLists(self, &inner->unk04, value);

    Outer* outer2 = (Outer*)hkbInternal_hks_CodeGenerator_getTopFun((Target*)self);
    hkbInternal_hks_CodeGenerator_patchJumpsToHere(self, outer2->inner->unk08);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onElseifStart

// @f4 0x141a227f0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1611
namespace ns_hkbInternal_hks_CodeGenerator_onElseStart {
struct Target;

struct Inner
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct Outer
{
    uint8_t unk00[0x1798];
    Inner* inner;
};
Target* hkbInternal_hks_CodeGenerator_getTopFun(Target*);
uint32_t hkbInternal_hks_CodeGenerator_appendCodeJump(void* self);
void hkbInternal_hks_CodeGenerator_concatJumpLists(void* self, uint32_t* ptr, uint32_t value);
void hkbInternal_hks_CodeGenerator_patchJumpsToHere(void* self, uint32_t value);

void hkbInternal_hks_CodeGenerator_onElseStart(void* self)
{
    Outer* outer = (Outer*)hkbInternal_hks_CodeGenerator_getTopFun((Target*)self);
    Inner* inner = outer->inner;
    uint32_t value = hkbInternal_hks_CodeGenerator_appendCodeJump(self);
    hkbInternal_hks_CodeGenerator_concatJumpLists(self, &inner->unk04, value);

    Outer* outer2 = (Outer*)hkbInternal_hks_CodeGenerator_getTopFun((Target*)self);
    hkbInternal_hks_CodeGenerator_patchJumpsToHere(self, outer2->inner->unk08);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onElseStart

// @f4 0x141a22850  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1617
namespace ns_hkbInternal_hks_CodeGenerator_onElseEnd {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x1708];
    unsigned char m1708; // +0x1708
    uint8_t pad1709[0x8f];
    Object2* m1798; // +0x1798
};

struct Object2
{
    uint8_t pad0[0x4];
    int m4; // +0x4
};

Object* hkbInternal_hks_CodeGenerator_getTopFun(void*);
void hkbInternal_hks_CodeGenerator_patchJumpsToHere(void*, int);
void hkbInternal_hks_HksDynamicVector_decrement_LoopState(void*);

void hkbInternal_hks_CodeGenerator_onElseEnd(void* apArg1)
{
    hkbInternal_hks_CodeGenerator_patchJumpsToHere(apArg1, hkbInternal_hks_CodeGenerator_getTopFun(apArg1)->m1798->m4);
    hkbInternal_hks_HksDynamicVector_decrement_LoopState(&hkbInternal_hks_CodeGenerator_getTopFun(apArg1)->m1708);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onElseEnd

// @f4 0x141a22890  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1623
namespace ns_hkbInternal_hks_CodeGenerator_onIfEnd {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x1708];
    unsigned char m1708; // +0x1708
    uint8_t pad1709[0x8f];
    Object2* m1798; // +0x1798
};

struct Object2
{
    uint8_t pad0[0x4];
    int m4; // +0x4
    int m8; // +0x8
};

Object* hkbInternal_hks_CodeGenerator_getTopFun(void*);
void* hkbInternal_hks_CodeGenerator_concatJumpLists(void*, void*, int);
void* hkbInternal_hks_CodeGenerator_patchJumpsToHere(void*, int);
void hkbInternal_hks_HksDynamicVector_decrement_LoopState(void*);

void hkbInternal_hks_CodeGenerator_onIfEnd(void* apArg1)
{
    Object* result = hkbInternal_hks_CodeGenerator_getTopFun(apArg1);
    Object2* value2 = result->m1798;
    Object* result2 = hkbInternal_hks_CodeGenerator_getTopFun(apArg1);
    hkbInternal_hks_CodeGenerator_concatJumpLists(apArg1, &result2->m1798->m4, value2->m8);
    Object* result4 = hkbInternal_hks_CodeGenerator_getTopFun(apArg1);
    hkbInternal_hks_CodeGenerator_patchJumpsToHere(apArg1, result4->m1798->m4);
    Object* result6 = hkbInternal_hks_CodeGenerator_getTopFun(apArg1);
    hkbInternal_hks_HksDynamicVector_decrement_LoopState(&result6->m1708);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onIfEnd

// @f4 0x141a22910  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1549
namespace ns_hkbInternal_hks_CodeGenerator_onWhileStart {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x1708];
    unsigned char m1708; // +0x1708
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x10];
    unsigned int m14; // +0x14
};

Object* hkbInternal_hks_CodeGenerator_getTopFun();
Object2* hkbInternal_hks_HksDynamicVector_increment_LoopState(void*);

Object2* hkbInternal_hks_CodeGenerator_onWhileStart()
{
    Object* result = hkbInternal_hks_CodeGenerator_getTopFun();
    Object2* result2 = hkbInternal_hks_HksDynamicVector_increment_LoopState(&result->m1708);
    if (result2 != 0)
    {
        result2->m0 = 1;
        result2->m14 = 0xffffffff;
    }
    return result2;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onWhileStart

// @f4 0x141a22950  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1576
namespace ns_hkbInternal_hks_CodeGenerator_onWhileEnd {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x1708];
    unsigned char m1708; // +0x1708
    uint8_t pad1709[0x8f];
    Object2* m1798; // +0x1798
};

struct Object2
{
    uint8_t pad0[0x14];
    int m14; // +0x14
};

Object* hkbInternal_hks_CodeGenerator_getTopFun(void*);
void hkbInternal_hks_CodeGenerator_leaveBlock(void*);
void hkbInternal_hks_CodeGenerator_patchJumpsToHere(void*, int);
void hkbInternal_hks_HksDynamicVector_decrement_LoopState(void*);

void hkbInternal_hks_CodeGenerator_onWhileEnd(void* apArg1)
{
    hkbInternal_hks_CodeGenerator_leaveBlock(apArg1);
    hkbInternal_hks_CodeGenerator_patchJumpsToHere(apArg1, hkbInternal_hks_CodeGenerator_getTopFun(apArg1)->m1798->m14);
    hkbInternal_hks_HksDynamicVector_decrement_LoopState(&hkbInternal_hks_CodeGenerator_getTopFun(apArg1)->m1708);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onWhileEnd

// @f4 0x141a229a0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1554
namespace ns_hkbInternal_hks_CodeGenerator_onWhileConditionStart {
struct Target;

struct Stats {
    int32_t unk00;
    int32_t value4;
    int32_t value8;
};

struct GlobalState {
    uint8_t unk00[0x1798];
    Stats* stats;
};

struct CompilerStateInterface {
    virtual int32_t unk00();
    virtual int32_t unk08();
    virtual int32_t unk10();
    virtual int32_t unk18();
};

struct CodeGenerator {
    uint8_t unk00[0x20];
    CompilerStateInterface* subObject;
};
Target* hkbInternal_hks_CodeGenerator_getTopFun(Target*);
int32_t hkbInternal_hks_CodeGenerator_emitCurrentLabel(CodeGenerator* self);

void hkbInternal_hks_CodeGenerator_onWhileConditionStart(CodeGenerator* self)
{
    Stats* stats = reinterpret_cast<GlobalState*>(hkbInternal_hks_CodeGenerator_getTopFun(reinterpret_cast<Target*>(self)))->stats;
    stats->value8 = hkbInternal_hks_CodeGenerator_emitCurrentLabel(self);
    stats = reinterpret_cast<GlobalState*>(hkbInternal_hks_CodeGenerator_getTopFun(reinterpret_cast<Target*>(self)))->stats;
    stats->value4 = self->subObject->unk18();
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onWhileConditionStart

// @f4 0x141a22a00  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1560
void hkbInternal_hks_CodeGenerator_enterBlock(void*, int);

void hkbInternal_hks_CodeGenerator_onWhileConditionEnd(void* apArg1)
{
    hkbInternal_hks_CodeGenerator_enterBlock(apArg1, 1);
}

// @f4 0x141a22a10  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1565
namespace ns_hkbInternal_hks_CodeGenerator_onWhileBodyStart {
struct CodeGenerator
{
    void hkbInternal_hks_CodeGenerator_onWhileBodyStart();
};

void CodeGenerator::hkbInternal_hks_CodeGenerator_onWhileBodyStart()
{
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onWhileBodyStart

// @f4 0x141a22a20  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1570
namespace ns_hkbInternal_hks_CodeGenerator_onWhileBodyEnd {
struct Object;
struct Target;

struct Inner {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct Outer {
    uint8_t unk00[0x1798];
    Inner* inner;
};
Target* hkbInternal_hks_CodeGenerator_getTopFun(Target*);
uint32_t hkbInternal_hks_CodeGenerator_appendCodeJump(void*);
void hkbInternal_hks_CodeGenerator_patchJumpList(Object*, int, int);
void hkbInternal_hks_CodeGenerator_setLastInstructionLine(void* self, uint32_t value);

void hkbInternal_hks_CodeGenerator_onWhileBodyEnd(void* self)
{
    Outer* outer = reinterpret_cast<Outer*>(hkbInternal_hks_CodeGenerator_getTopFun(reinterpret_cast<Target*>(self)));
    Inner* inner = outer->inner;

    int value = hkbInternal_hks_CodeGenerator_appendCodeJump(self);
    hkbInternal_hks_CodeGenerator_patchJumpList(reinterpret_cast<Object*>(self), value, inner->unk08);

    Outer* outer2 = reinterpret_cast<Outer*>(hkbInternal_hks_CodeGenerator_getTopFun(reinterpret_cast<Target*>(self)));
    hkbInternal_hks_CodeGenerator_setLastInstructionLine(self, outer2->inner->unk04);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onWhileBodyEnd

// @f4 0x141a22a80  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1377
void hkbInternal_hks_CodeGenerator_enterBlock(void*, int);

void hkbInternal_hks_CodeGenerator_onForStart(void* apArg1)
{
    hkbInternal_hks_CodeGenerator_enterBlock(apArg1, 1);
}

// @f4 0x141a22a90  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1382
void hkbInternal_hks_CodeGenerator_leaveBlock();

void hkbInternal_hks_CodeGenerator_onForEnd(void)
{
    hkbInternal_hks_CodeGenerator_leaveBlock();
    return;
}

// @f4 0x141a22aa0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1495
void hkbInternal_hks_CodeGenerator_updateBlockVars(void*, int);

void hkbInternal_hks_CodeGenerator_onForBody(void* apArg1)
{
    hkbInternal_hks_CodeGenerator_updateBlockVars(apArg1, 3);
}

// @f4 0x141a22ab0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1500
namespace ns_hkbInternal_hks_CodeGenerator_onForBodyStart {
namespace hkbInternal {
namespace hks {

struct StructProto;
struct lua_State;

enum HksObjectType {
    HKS_OBJECT_TYPE_NONE
};

enum Opcode {
    HKS_OPCODE_FORPREP = 62
};

struct TypeInfo {
    HksObjectType m_type;
    const StructProto* m_proto;
    int m_isStaticType;
};

template <typename T, unsigned int N>
struct DynamicVectorNode {
    unsigned __int64 m_bufferStorage[N * sizeof(T) / 8];
    T* m_buffer;
    DynamicVectorNode* m_nextNode;
    DynamicVectorNode* m_prevNode;
};

template <typename T, unsigned int N>
struct DynamicVector {
    lua_State* const m_state;
    DynamicVectorNode<T, N> m_stackNode;
    DynamicVectorNode<T, N>* m_firstNode;
    DynamicVectorNode<T, N>* m_currentNode;
    T* m_bufferCurrentPlace;
    T* m_bufferNextPlace;
    unsigned int m_size;
    unsigned int m_storageSize;

    const T& operator[](unsigned int index) const {
        unsigned int nodeIndex = index >> 4;
        unsigned int elementIndex = index & 0xF;
        if (m_size >> 4 == nodeIndex)
            return m_currentNode->m_buffer[elementIndex];
        DynamicVectorNode<T, N>* node = m_firstNode;
        for (unsigned int i = 0; i < nodeIndex; ++i)
            node = node->m_nextNode;
        return node->m_buffer[elementIndex];
    }
};

struct ForData {
    unsigned int m_firstLine;
    unsigned int m_prepInstructionPC;
    unsigned __int16 m_firstRegister;
    unsigned __int16 m_numVars;
    int m_isNumeric;
};

struct LoopState {
    int m_kind;
    ForData m_fordata;
    int m_conditionalFalseJump;
};

class CodeGenerator;

struct FunctionGenerationState {
    unsigned __int8 m_reserved000[0xE88];
    unsigned int m_numActiveLocals;
    unsigned __int8 m_reservedE8C[0xF70 - 0xE8C];
    DynamicVector<TypeInfo, 16> m_localVarsTyping;
    unsigned __int8 m_reserved1138[0x1708 - 0x1138];
    DynamicVector<LoopState, 4> m_loopStack;
    unsigned int m_localsLHSCount;
    CodeGenerator* m_owner;
};

class CodeGenerator {
public:
    virtual void onForBodyStart();
};

}  // namespace hks
}  // namespace hkbInternal

extern "C" {
hkbInternal::hks::FunctionGenerationState* hkbInternal_hks_CodeGenerator_getTopFun(hkbInternal::hks::CodeGenerator* self);
void hkbInternal_hks_CodeGenerator_enterBlock(hkbInternal::hks::CodeGenerator* self, int isFunc);
unsigned int hkbInternal_hks_CodeGenerator_appendCodeAsBx(hkbInternal::hks::CodeGenerator* self, int op, unsigned int firstRegister, int sBx);
void hkbInternal_hks_CodeGenerator_emitTypeCheck(hkbInternal::hks::CodeGenerator* self, const hkbInternal::hks::TypeInfo* info, unsigned int reg);
void hkbInternal_hks_CodeGenerator_updateBlockVars(hkbInternal::hks::CodeGenerator* self, unsigned __int16 numVars);
void hkbInternal_hks_CodeGenerator_growStack(hkbInternal::hks::CodeGenerator* self, unsigned __int16 numVars);
unsigned int hkbInternal_hks_CodeGenerator_appendCodeJump(hkbInternal::hks::CodeGenerator* self);
}

namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 0x141a22ab0
void CodeGenerator::onForBodyStart() {
    LoopState* forData = hkbInternal_hks_CodeGenerator_getTopFun(this)->m_loopStack.m_bufferCurrentPlace;
    if (forData->m_fordata.m_isNumeric != 0)
        forData->m_fordata.m_prepInstructionPC = hkbInternal_hks_CodeGenerator_appendCodeAsBx(this, HKS_OPCODE_FORPREP, forData->m_fordata.m_firstRegister, -1);
    else
        forData->m_fordata.m_prepInstructionPC = hkbInternal_hks_CodeGenerator_appendCodeJump(this);
    hkbInternal_hks_CodeGenerator_enterBlock(this, 0);
    hkbInternal_hks_CodeGenerator_updateBlockVars(this, forData->m_fordata.m_numVars);
    hkbInternal_hks_CodeGenerator_growStack(this, forData->m_fordata.m_numVars);

    FunctionGenerationState* topFun = hkbInternal_hks_CodeGenerator_getTopFun(this);
    FunctionGenerationState* func = hkbInternal_hks_CodeGenerator_getTopFun(this);
    unsigned __int64 count = 0;
    int localIndex = func->m_numActiveLocals - 1;

    for (; count < forData->m_fordata.m_numVars; ++count) {
        hkbInternal_hks_CodeGenerator_emitTypeCheck(this, &topFun->m_localVarsTyping[localIndex], localIndex);
        --localIndex;
    }
}

}  // namespace hks
}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_CodeGenerator_onForBodyStart

// @f4 0x141a22bf0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1531
namespace ns_hkbInternal_hks_CodeGenerator_onForBodyEnd {
namespace hkbInternal
{
enum HksObjectType
{
    HKS_OBJECT_ANY = -1
};

namespace hks
{
class StructProto;

enum Opcode { OP_FOR_LOOP_GENERIC = 0x0e, OP_FOR_LOOP_NUMERIC = 0x3f };

class CodeGenerator
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void onForBodyEnd();

protected:
    class FunctionState
    {
    public:
        char pad00[4];
        unsigned int m_line;            // 0x04
        int m_jumpList;                 // 0x08
        uint16_t m_baseRegister;        // 0x0c
        uint16_t m_numVars;             // 0x0e
        int m_isNumeric;                // 0x10
    };

    class FunctionGenerationState
    {
    public:
        char pad00[0x1798];
        FunctionState* m_fs;            // 0x1798
    };

    FunctionGenerationState& getTopFun() const;
    void leaveBlock();
    unsigned int appendCodeABC(Opcode op, int a, int b, int c);
    unsigned int appendCodeAsBx(Opcode op, int a, int sbx);
    unsigned int appendCodeJump();
    void setLastInstructionLine(unsigned int line);
    void patchJumpList(int list, int target);
    void patchJumpsToHere(int list);
};

// src: PC_PDB_2019 0x141a22bf0
void CodeGenerator::onForBodyEnd()
{
    FunctionState* fs = getTopFun().m_fs;
    leaveBlock();
    patchJumpsToHere(fs->m_jumpList);
    unsigned int pc;
    if (fs->m_isNumeric)
        pc = appendCodeAsBx(OP_FOR_LOOP_NUMERIC, fs->m_baseRegister, -1);
    else
        pc = appendCodeABC(OP_FOR_LOOP_GENERIC, fs->m_baseRegister, 0, fs->m_numVars);
    setLastInstructionLine(fs->m_line);
    if (!fs->m_isNumeric)
        pc = appendCodeJump();
    patchJumpList(pc, fs->m_jumpList + 1);
}
}
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onForBodyEnd

// @f4 0x141a22ca0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1436
namespace ns_hkbInternal_hks_CodeGenerator_onForNumericStart {
namespace hkbInternal
{
    // src: PC_PDB_2019 (hkbInternal::HksObjectType)
    enum HksObjectType
    {
        TANY = -2,
        TNONE = -1,
        TNIL = 0,
        TBOOLEAN = 1,
        TLIGHTUSERDATA = 2,
        TNUMBER = 3
    };

    namespace hks
    {
        class StructProto;

        // src: PC_PDB_2019 (hkbInternal::hks::HksDynamicVector<T, N, G>)
        template <class T, int N, int G>
        class HksDynamicVector
        {
        public:
            T& increment();
        };

        // src: PC_PDB_2019 (hkbInternal::hks::CompilerParseAcceptor)
        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
        };

        // src: PC_PDB_2019 (hkbInternal::hks::CodeGenerator, the parts used here)
        class CodeGenerator : public CompilerParseAcceptor
        {
        public:
            // One open loop of the function being generated.
            class LoopState
            {
            public:
                LoopState() : m_breakJumps(0), m_continueLabel(-1) {}

                int            m_breakJumps;     // 00
                unsigned int   m_firstLine;      // 04
                int            m_unk08;          // 08
                unsigned short m_firstRegister;  // 0c
                int            m_loopType;       // 10
                int            m_continueLabel;  // 14
            };

            class FunctionGenerationState
            {
            public:
                char                                 m_unk0000[0xc44];
                unsigned short                       m_numActiveVariables;  // c44
                char                                 m_unk0c46[0x1708 - 0xc46];
                HksDynamicVector<LoopState, 4, 2>    m_loops;               // 1708
            };

            virtual void onForNumericStart(unsigned int firstLine);

        protected:
            FunctionGenerationState& getTopFun() const;
            void createLocalVariable(const char* name, unsigned int index, HksObjectType type, const StructProto* structProto);
        };

        // src: PC_PDB_2019 0x141a22ca0
        void CodeGenerator::onForNumericStart(unsigned int firstLine)
        {
            LoopState* loop = new (&getTopFun().m_loops.increment()) LoopState;
            loop->m_firstRegister = getTopFun().m_numActiveVariables;
            loop->m_firstLine = firstLine;
            loop->m_loopType = 1;
            createLocalVariable("(for index)", 0, TNUMBER, 0);
            createLocalVariable("(for limit)", 1, TNUMBER, 0);
            createLocalVariable("(for step)", 2, TNUMBER, 0);
        }
    }
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onForNumericStart

// @f4 0x141a22d80  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1490
namespace ns_hkbInternal_hks_CodeGenerator_onForNumericEnd {
struct Object;

struct Object
{
    uint8_t pad0[0x1708];
    unsigned char m1708; // +0x1708
};

Object* hkbInternal_hks_CodeGenerator_getTopFun();
void hkbInternal_hks_HksDynamicVector_decrement_LoopState(void*);

void hkbInternal_hks_CodeGenerator_onForNumericEnd()
{
    hkbInternal_hks_HksDynamicVector_decrement_LoopState(&hkbInternal_hks_CodeGenerator_getTopFun()->m1708);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onForNumericEnd

// @f4 0x141a22da0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1448
void hkbInternal_hks_CodeGenerator_createLocalVariable_InternString(void* owner, void* arg2, int arg3, int arg4, void* arg5);

void hkbInternal_hks_CodeGenerator_onForNumericIterator(void* owner, void* name)
{
    hkbInternal_hks_CodeGenerator_createLocalVariable_InternString(owner, name, 3, hkbInternal::TNONE, 0);
}

// @f4 0x141a22dd0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1453
namespace ns_hkbInternal_hks_CodeGenerator_onForNumericInitValueStart {
struct CodeGenerator
{
    void hkbInternal_hks_CodeGenerator_onForNumericInitValueStart();
};

void CodeGenerator::hkbInternal_hks_CodeGenerator_onForNumericInitValueStart()
{
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onForNumericInitValueStart

// @f4 0x141a22de0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1458
namespace ns_hkbInternal_hks_CodeGenerator_onForNumericInitValueEnd {
struct CodeGenerator
{
    void hkbInternal_hks_CodeGenerator_onForNumericInitValueEnd();
};

void CodeGenerator::hkbInternal_hks_CodeGenerator_onForNumericInitValueEnd()
{
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onForNumericInitValueEnd

// @f4 0x141a22df0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1463
namespace ns_hkbInternal_hks_CodeGenerator_onForNumericLimitValueStart {
struct CodeGenerator
{
    void hkbInternal_hks_CodeGenerator_onForNumericLimitValueStart();
};

void CodeGenerator::hkbInternal_hks_CodeGenerator_onForNumericLimitValueStart()
{
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onForNumericLimitValueStart

// @f4 0x141a22e00  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1468
namespace ns_hkbInternal_hks_CodeGenerator_onForNumericLimitValueEnd {
struct CodeGenerator
{
    void hkbInternal_hks_CodeGenerator_onForNumericLimitValueEnd();
};

void CodeGenerator::hkbInternal_hks_CodeGenerator_onForNumericLimitValueEnd()
{
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onForNumericLimitValueEnd

// @f4 0x141a22e10  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1473
namespace ns_hkbInternal_hks_CodeGenerator_onForNumericStepValueStart {
struct CodeGenerator
{
    void hkbInternal_hks_CodeGenerator_onForNumericStepValueStart();
};

void CodeGenerator::hkbInternal_hks_CodeGenerator_onForNumericStepValueStart()
{
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onForNumericStepValueStart

// @f4 0x141a22e20  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1478
namespace ns_hkbInternal_hks_CodeGenerator_onForNumericStepValueEnd {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x1798];
    Object2* m1798; // +0x1798
};

struct Object2
{
    uint8_t pad0[0xe];
    unsigned short me; // +0xe
};

Object* hkbInternal_hks_CodeGenerator_getTopFun();

int hkbInternal_hks_CodeGenerator_onForNumericStepValueEnd()
{
    hkbInternal_hks_CodeGenerator_getTopFun()->m1798->me = 1;
    return 1;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onForNumericStepValueEnd

// @f4 0x141a22e50  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1483
namespace ns_hkbInternal_hks_CodeGenerator_onForNumericDefaultStep {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xc44];
    int mc44; // +0xc44
    uint8_t padc48[0xb50];
    Object2* m1798; // +0x1798
};

struct Object2
{
    uint8_t pad0[0xe];
    unsigned short me; // +0xe
};

Object* hkbInternal_hks_CodeGenerator_getTopFun(void*);
void hkbInternal_hks_CodeGenerator_appendCodeABx(void*, int, int, int);
int hkbInternal_hks_CodeGenerator_resolveConstant_float(void*, float);
void hkbInternal_hks_CodeGenerator_growStack(void*, int);

Object* hkbInternal_hks_CodeGenerator_onForNumericDefaultStep(void* apArg1)
{
    int result = hkbInternal_hks_CodeGenerator_resolveConstant_float(apArg1, 1.0f);
    Object* result2 = hkbInternal_hks_CodeGenerator_getTopFun(apArg1);
    hkbInternal_hks_CodeGenerator_appendCodeABx(apArg1, 0x19, result2->mc44, result);
    hkbInternal_hks_CodeGenerator_growStack(apArg1, 1);
    Object* result5 = hkbInternal_hks_CodeGenerator_getTopFun(apArg1);
    result5->m1798->me = 1;
    return result5;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onForNumericDefaultStep

// @f4 0x141a22ec0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1387
namespace ns_hkbInternal_hks_CodeGenerator_onForListStart {
namespace hkbInternal {
namespace hks {

struct LoopState
{
    int m_kind;                      // +0x00
    char pad0[8];                    // +0x04
    unsigned short m_firstRegister;  // +0x0c
    char pad1[2];                    // +0x0e
    int m_isNumeric;                 // +0x10
    int m_conditionalFalseJump;      // +0x14
};

struct LoopStackVector {};

struct FunctionGenerationState
{
    char pad0[0xc44];
    unsigned short m_firstFreeReg;   // +0xc44
    char pad1[0x1708 - 0xc44 - 2];
    LoopStackVector m_loopStack;     // +0x1708
};

class CodeGenerator
{
public:
    virtual void onForListStart();
};

extern "C" {
FunctionGenerationState* hkbInternal_hks_CodeGenerator_getTopFun(void* self);
LoopState* hkbInternal_hks_HksDynamicVector_increment_LoopState(LoopStackVector* stack);
}

// src: PC_PDB_2019 0x141a22ec0
void CodeGenerator::onForListStart()
{
    FunctionGenerationState* topFun = hkbInternal_hks_CodeGenerator_getTopFun(this);
    LoopState* loopStack = hkbInternal_hks_HksDynamicVector_increment_LoopState(&topFun->m_loopStack);
    LoopState* v4;
    if (loopStack != nullptr)
    {
        v4 = loopStack;
        loopStack->m_kind = 0;
        loopStack->m_conditionalFalseJump = -1;
    }
    else
    {
        v4 = nullptr;
    }
    unsigned short firstReg = hkbInternal_hks_CodeGenerator_getTopFun(this)->m_firstFreeReg;
    v4->m_isNumeric = 0;
    v4->m_firstRegister = firstReg;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_CodeGenerator_onForListStart

// @f4 0x141a22f30  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1431
namespace ns_hkbInternal_hks_CodeGenerator_onForListEnd {
struct Object;

struct Object
{
    uint8_t pad0[0x1708];
    unsigned char m1708; // +0x1708
};

Object* hkbInternal_hks_CodeGenerator_getTopFun();
void hkbInternal_hks_HksDynamicVector_decrement_LoopState(void*);

void hkbInternal_hks_CodeGenerator_onForListEnd()
{
    hkbInternal_hks_HksDynamicVector_decrement_LoopState(&hkbInternal_hks_CodeGenerator_getTopFun()->m1708);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onForListEnd

// @f4 0x141a22f50  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1395
namespace ns_hkbInternal_hks_CodeGenerator_onForListIteratorsStart {
namespace hkbInternal
{
enum HksObjectType
{
    HKS_OBJECT_ANY = -1
};

namespace hks
{
class StructProto;

class CodeGenerator
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void onForListIteratorsStart();

protected:
    class FunctionState
    {
    public:
        char pad00[0xe];
        uint16_t m_numRegisters;    // 0x0e
    };

    class FunctionGenerationState
    {
    public:
        char pad00[0x1798];
        FunctionState* m_fs;        // 0x1798
    };

    FunctionGenerationState& getTopFun() const;
    void createLocalVariable(const char* name, unsigned int reg, HksObjectType type, const StructProto* proto);
};

// src: PC_PDB_2019 0x141a22f50
void CodeGenerator::onForListIteratorsStart()
{
    FunctionState* fs = getTopFun().m_fs;
    fs->m_numRegisters = 0;
    createLocalVariable("(for generator)", fs->m_numRegisters++, HKS_OBJECT_ANY, 0);
    createLocalVariable("(for state)", fs->m_numRegisters++, HKS_OBJECT_ANY, 0);
    createLocalVariable("(for control)", fs->m_numRegisters++, HKS_OBJECT_ANY, 0);
}
}
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onForListIteratorsStart

// @f4 0x141a23000  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1410
namespace ns_hkbInternal_hks_CodeGenerator_onForListIteratorsEnd {
struct CodeGenerator
{
    void hkbInternal_hks_CodeGenerator_onForListIteratorsEnd();
};

void CodeGenerator::hkbInternal_hks_CodeGenerator_onForListIteratorsEnd()
{
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onForListIteratorsEnd

// @f4 0x141a23010  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1405
namespace ns_hkbInternal_hks_CodeGenerator_onForListIterator {
struct Target;

struct CounterHolder
{
    uint8_t unk00[0xe];
    uint16_t counter;
};

struct Manager
{
    uint8_t unk00[0x1798];
    CounterHolder* holder;
};
Target* hkbInternal_hks_CodeGenerator_getTopFun(Target*);
void hkbInternal_hks_CodeGenerator_createLocalVariable_InternString(void*, void*, int, int, void*);

void hkbInternal_hks_CodeGenerator_onForListIterator(void* self, void* name)
{
    Manager* manager = reinterpret_cast<Manager*>(hkbInternal_hks_CodeGenerator_getTopFun(reinterpret_cast<Target*>(self)));
    CounterHolder* holder = manager->holder;
    uint16_t count = holder->counter;
    holder->counter = (uint16_t)(count + 1);
    hkbInternal_hks_CodeGenerator_createLocalVariable_InternString(self, name, count, hkbInternal::TNONE, 0);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onForListIterator

// @f4 0x141a23070  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1415
namespace ns_hkbInternal_hks_CodeGenerator_onForListIterSourceStart {
struct CodeGenerator;
struct Object2;
struct CompilerStateInterface;
struct Object4;

struct CodeGenerator
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    uint8_t pad18[0x8];
    CompilerStateInterface* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x1798];
    Object4* m1798; // +0x1798
    uint8_t pad17a0[0x20];
    unsigned char m17c0; // +0x17c0
};

struct CompilerStateInterface
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual int vf3();
};

struct Object4
{
    uint8_t pad0[0x4];
    int m4; // +0x4
};

void* hkbInternal_hks_CodeGenerator_getExpStack(void*);
Object2* hkbInternal_hks_CodeGenerator_getTopFun(void*);
void hkbInternal_hks_CodeGenerator_FunctionGenerationState_ExpListEntry_ctor(void*, void*);
void hkbInternal_hks_HksDynamicVector_increment_ExpDescription_8(void*);
void* hkbInternal_hks_HksDynamicVector_increment_ExpListEntry(void*);

void hkbInternal_hks_CodeGenerator_onForListIterSourceStart(CodeGenerator* apArg1)
{
    Object2* result = hkbInternal_hks_CodeGenerator_getTopFun(apArg1);
    Object4* value2 = result->m1798;
    int result2 = apArg1->m20->vf3();
    value2->m4 = result2;
    void* result3 = hkbInternal_hks_CodeGenerator_getExpStack(apArg1);
    hkbInternal_hks_HksDynamicVector_increment_ExpDescription_8(result3);
    Object2* result5 = hkbInternal_hks_CodeGenerator_getTopFun(apArg1);
    void* result6 = hkbInternal_hks_HksDynamicVector_increment_ExpListEntry(&result5->m17c0);
    if (result6 != 0)
    {
        hkbInternal_hks_CodeGenerator_FunctionGenerationState_ExpListEntry_ctor(result6, apArg1->m10);
    }
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onForListIterSourceStart

// @f4 0x141a230e0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1422
namespace ns_hkbInternal_hks_CodeGenerator_onForListIterSourceEnd {
struct Object;
struct Target;

void hkbInternal_hks_CodeGenerator_fixExpressionForAssignment(void* self, int mode, int value);
void hkbInternal_hks_CodeGenerator_checkStackGrownBy(void* self, int mode);
Target* hkbInternal_hks_CodeGenerator_getTopFun(Target*);
Object* hkbInternal_hks_CodeGenerator_getExpStack(void*);
void hkbInternal_hks_HksDynamicVector_decrement_ExpDescription(Object*);
void hkbInternal_hks_HksDynamicVector_decrement_ExpListEntry(void* self);
void hkbInternal_hks_CodeGenerator_FunctionGenerationState_ExpListEntry_dtor(void* self);

struct World
{
    uint8_t unk0000[0x1798];
    uint16_t* unk1798;
    uint8_t unk17A0[0x17C0 - 0x17A0];
    uint8_t unk17C0;
    uint8_t unk17C1[0x1D50 - 0x17C1];
    void* unk1D50;
};

void hkbInternal_hks_CodeGenerator_onForListIterSourceEnd(void* self, unsigned int numExpressions)
{
    hkbInternal_hks_CodeGenerator_fixExpressionForAssignment(self, 3, numExpressions);
    hkbInternal_hks_CodeGenerator_checkStackGrownBy(self, 3);

    World* world = (World*)hkbInternal_hks_CodeGenerator_getTopFun((Target*)self);
    uint16_t* field = world->unk1798;
    field[7] = (uint16_t)(field[7] + 0xFFFD);

    hkbInternal_hks_HksDynamicVector_decrement_ExpDescription((Object*)(hkbInternal_hks_CodeGenerator_getExpStack(self)));

    World* world2 = (World*)hkbInternal_hks_CodeGenerator_getTopFun((Target*)self);
    void* target = world2->unk1D50;
    hkbInternal_hks_HksDynamicVector_decrement_ExpListEntry(&world2->unk17C0);
    hkbInternal_hks_CodeGenerator_FunctionGenerationState_ExpListEntry_dtor(target);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onForListIterSourceEnd

// @f4 0x141a23160  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1320
namespace ns_hkbInternal_hks_CodeGenerator_onRepeatStart {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x1708];
    unsigned char m1708; // +0x1708
    uint8_t pad1709[0x8f];
    Object3* m1798; // +0x1798
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x10];
    unsigned int m14; // +0x14
};

struct Object3
{
    uint8_t pad0[0x4];
    int m4; // +0x4
};

Object* hkbInternal_hks_CodeGenerator_getTopFun(void*);
void hkbInternal_hks_CodeGenerator_enterBlock(void*, int);
int hkbInternal_hks_CodeGenerator_emitCurrentLabel(void*);
Object2* hkbInternal_hks_HksDynamicVector_increment_LoopState(void*);

void hkbInternal_hks_CodeGenerator_onRepeatStart(void* apArg1)
{
    Object* result = hkbInternal_hks_CodeGenerator_getTopFun(apArg1);
    Object2* result2 = hkbInternal_hks_HksDynamicVector_increment_LoopState(&result->m1708);
    if (result2 != 0)
    {
        result2->m0 = 2;
        result2->m14 = 0xffffffff;
    }
    Object* result3 = hkbInternal_hks_CodeGenerator_getTopFun(apArg1);
    Object3* value4 = result3->m1798;
    int result4 = hkbInternal_hks_CodeGenerator_emitCurrentLabel(apArg1);
    value4->m4 = result4;
    hkbInternal_hks_CodeGenerator_enterBlock(apArg1, 1);
    hkbInternal_hks_CodeGenerator_enterBlock(apArg1, 0);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onRepeatStart

// @f4 0x141a231e0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1351
namespace ns_hkbInternal_hks_CodeGenerator_onRepeatEnd {
// src: PC_PDB_2019 0x141a231e0

class CodeGenerator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
};

extern void* hkbInternal_hks_CodeGenerator_getTopFun(void* self);
extern void* hkbInternal_hks_CodeGenerator_getTopBlock(void* self);
extern void hkbInternal_hks_CodeGenerator_leaveBlock(void* self);
extern void hkbInternal_hks_CodeGenerator_patchJumpList(void* self, int first, int second);
extern void hkbInternal_hks_CodeGenerator_patchJumpsToHere(void* self, int value);
extern unsigned int hkbInternal_hks_CodeGenerator_appendCodeJump(void* self);
extern void hkbInternal_hks_HksDynamicVector_decrement_LoopState(void* self);

void hkbInternal_hks_CodeGenerator_onRepeatEnd(void* self) {
    char* block = static_cast<char*>(hkbInternal_hks_CodeGenerator_getTopBlock(self));
    if (*reinterpret_cast<int*>(block + 4) == 0) {
        hkbInternal_hks_CodeGenerator_leaveBlock(self);
        char* functionA = static_cast<char*>(hkbInternal_hks_CodeGenerator_getTopFun(self));
        char* loopA = *reinterpret_cast<char**>(functionA + 0x1798);
        char* functionB = static_cast<char*>(hkbInternal_hks_CodeGenerator_getTopFun(self));
        char* loopB = *reinterpret_cast<char**>(functionB + 0x1798);
        hkbInternal_hks_CodeGenerator_patchJumpList(self, *reinterpret_cast<int*>(loopB + 0x14),
            *reinterpret_cast<int*>(loopA + 4));
    } else {
        reinterpret_cast<CodeGenerator*>(self)->Slot72();
        char* functionC = static_cast<char*>(hkbInternal_hks_CodeGenerator_getTopFun(self));
        char* loopC = *reinterpret_cast<char**>(functionC + 0x1798);
        hkbInternal_hks_CodeGenerator_patchJumpsToHere(self, *reinterpret_cast<int*>(loopC + 0x14));
        hkbInternal_hks_CodeGenerator_leaveBlock(self);
        char* functionD = static_cast<char*>(hkbInternal_hks_CodeGenerator_getTopFun(self));
        char* loopD = *reinterpret_cast<char**>(functionD + 0x1798);
        int jump = static_cast<int>(hkbInternal_hks_CodeGenerator_appendCodeJump(self));
        hkbInternal_hks_CodeGenerator_patchJumpList(self, jump, *reinterpret_cast<int*>(loopD + 4));
    }
    hkbInternal_hks_CodeGenerator_leaveBlock(self);
    char* functionE = static_cast<char*>(hkbInternal_hks_CodeGenerator_getTopFun(self));
    hkbInternal_hks_HksDynamicVector_decrement_LoopState(functionE + 0x1708);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onRepeatEnd

// @f4 0x141a232a0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1331
namespace ns_hkbInternal_hks_CodeGenerator_onRepeatBodyStart {
struct CodeGenerator
{
    void hkbInternal_hks_CodeGenerator_onRepeatBodyStart();
};

void CodeGenerator::hkbInternal_hks_CodeGenerator_onRepeatBodyStart()
{
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onRepeatBodyStart

// @f4 0x141a232b0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1336
// src: PC_PDB_2019 0x141a232b0
class hkBaseObject { public: virtual void hkbInternal_hks_CodeGenerator_onRepeatBodyEnd(); };
void hkBaseObject::hkbInternal_hks_CodeGenerator_onRepeatBodyEnd() {}

// @f4 0x141a232c0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1341
namespace ns_hkbInternal_hks_CodeGenerator_onRepeatConditionalStart {
struct CodeGenerator
{
    void hkbInternal_hks_CodeGenerator_onRepeatConditionalStart();
};

void CodeGenerator::hkbInternal_hks_CodeGenerator_onRepeatConditionalStart()
{
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onRepeatConditionalStart

// @f4 0x141a232d0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1346
namespace ns_hkbInternal_hks_CodeGenerator_onRepeatConditionalEnd {
// src: PC_PDB_2019 0x141a232d0
namespace hkbInternal {
namespace hks {
class CodeGenerator {
public:
    virtual void onRepeatConditionalEnd();
};
}
}

void hkbInternal::hks::CodeGenerator::onRepeatConditionalEnd()
{
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onRepeatConditionalEnd

// @f4 0x141a232e0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1279
extern uint64_t hkbInternal_hks_CodeGenerator_getExpStack(void);
extern void hkbInternal_hks_HksDynamicVector_increment_ExpDescription_8(uint64_t);

void hkbInternal_hks_CodeGenerator_onFunctionStart(void)
{
  uint64_t expStack;

  expStack = hkbInternal_hks_CodeGenerator_getExpStack();
  hkbInternal_hks_HksDynamicVector_increment_ExpDescription_8((uint64_t)(expStack));
  return;
}

// @f4 0x141a23300  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1291
namespace ns_hkbInternal_hks_CodeGenerator_onFunctionEnd {
namespace hkbInternal { namespace hks {

class CodeGenerator;

template <class T, int N, int M>
class HksDynamicVector
{
public:
    void decrement();
    T& last() { return *m_bufferCurrentPlace; }

    char pad00[0x3b0];
    T* m_bufferCurrentPlace;        // 0x3b0
};

template <class T, int N, int M>
class HksDynamicDestructVector : public HksDynamicVector<T, N, M>
{
};

class CompilerParseAcceptor
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void onFunctionEnd(unsigned int lineNumber);
};

class CodeGenerator : public CompilerParseAcceptor
{
public:
    class ExpDescription
    {
    public:
        char data[0x40];
    };

    virtual void onFunctionEnd(unsigned int lineNumber);

protected:
    HksDynamicDestructVector<ExpDescription, 8, 2>& getExpStack() const;
    void storeVariable(ExpDescription& target, ExpDescription& value);
    void setLastInstructionLine(unsigned int lineNumber);
};

// src: PC_PDB_2019 0x141a23300
void CodeGenerator::onFunctionEnd(unsigned int lineNumber)
{
    HksDynamicDestructVector<ExpDescription, 8, 2>& stack = getExpStack();
    ExpDescription& value = stack.last();
    stack.decrement();
    storeVariable(getExpStack().last(), value);
    setLastInstructionLine(lineNumber);
    getExpStack().decrement();
}


} }
}   // namespace ns_hkbInternal_hks_CodeGenerator_onFunctionEnd

// @f4 0x141a23380  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1302
namespace ns_hkbInternal_hks_CodeGenerator_onFunctionFirstName {
struct CodeGenerator;
struct Object2;

struct CodeGenerator
{
    uint8_t pad0[0x4d8];
    unsigned char m4d8; // +0x4d8
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
};

void* hkbInternal_hks_CodeGenerator_getTopExp(void*);
void hkbInternal_hks_CodeGenerator_resolveVariable(void*, void*, void*);
Object2* hkbInternal_hks_HksDynamicVector_increment_NamePart(void*, void*);

void hkbInternal_hks_CodeGenerator_onFunctionFirstName(CodeGenerator* apArg1, void* name)
{
    Object2* result = hkbInternal_hks_HksDynamicVector_increment_NamePart(&apArg1->m4d8, name);
    if (result != 0)
    {
        result->m0 = name;
        result->m8 = 0;
    }
    void* result2 = hkbInternal_hks_CodeGenerator_getTopExp(apArg1);
    hkbInternal_hks_CodeGenerator_resolveVariable(apArg1, name, result2);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onFunctionFirstName

// @f4 0x141a233e0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1308
extern uint64_t hkbInternal_hks_CodeGenerator_getTopExp(uint64_t);
extern void hkbInternal_hks_CodeGenerator_generateField(uint64_t, uint64_t, uint64_t);
extern uint64_t hkbInternal_hks_HksDynamicVector_increment_NamePart(uint64_t);

void hkbInternal_hks_CodeGenerator_onFunctionNameField(int64_t self,uint64_t name)
{
  uint64_t *value1;
  uint64_t topExp;

  value1 = (uint64_t *)hkbInternal_hks_HksDynamicVector_increment_NamePart((uint64_t)(self + 0x4d8));
  if (value1 != (uint64_t *)0x0) {
    *value1 = name;
    *(uint32_t *)(value1 + 1) = 1;
  }
  topExp = hkbInternal_hks_CodeGenerator_getTopExp((uint64_t)(self));
  hkbInternal_hks_CodeGenerator_generateField((uint64_t)(self), (uint64_t)(name), (uint64_t)(topExp));
  return;
}

// @f4 0x141a23440  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1285
extern uint64_t hkbInternal_hks_CodeGenerator_getExpStack(void);
extern void hkbInternal_hks_HksDynamicVector_increment_ExpDescription_8(uint64_t);

void hkbInternal_hks_CodeGenerator_onFunctionNameParsed(void)
{
  uint64_t expStack;

  expStack = hkbInternal_hks_CodeGenerator_getExpStack();
  hkbInternal_hks_HksDynamicVector_increment_ExpDescription_8((uint64_t)(expStack));
  return;
}

// @f4 0x141a23460  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1314
namespace ns_hkbInternal_hks_CodeGenerator_onFunctionNeedsSelf {
struct CodeGenerator;
struct Object2;

struct CodeGenerator
{
    uint8_t pad0[0x4d8];
    unsigned char m4d8; // +0x4d8
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
};

void* hkbInternal_hks_CodeGenerator_getTopExp(void*);
void hkbInternal_hks_CodeGenerator_generateField(void*, void*, void*);
Object2* hkbInternal_hks_HksDynamicVector_increment_NamePart(void*, void*);

void hkbInternal_hks_CodeGenerator_onFunctionNeedsSelf(CodeGenerator* apArg1, void* name)
{
    Object2* result = hkbInternal_hks_HksDynamicVector_increment_NamePart(&apArg1->m4d8, name);
    if (result != 0)
    {
        result->m0 = name;
        result->m8 = 2;
    }
    void* result2 = hkbInternal_hks_CodeGenerator_getTopExp(apArg1);
    hkbInternal_hks_CodeGenerator_generateField(apArg1, name, result2);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onFunctionNeedsSelf

// @f4 0x141a234c0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:881
namespace ns_hkbInternal_hks_CodeGenerator_onFunctionArglistStart {
struct Object;

struct Object
{
    uint8_t pad0[0xf58];
    unsigned char mf58; // +0xf58
    uint8_t padf59[0x7];
    int mf60; // +0xf60
};

Object* hkbInternal_hks_CodeGenerator_getTopFun(void*);

void hkbInternal_hks_CodeGenerator_onFunctionArglistStart(void* apArg1)
{
    hkbInternal_hks_CodeGenerator_getTopFun(apArg1)->mf58 = 0;
    hkbInternal_hks_CodeGenerator_getTopFun(apArg1)->mf60 = 0;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onFunctionArglistStart

// @f4 0x141a23500  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:904
namespace ns_hkbInternal_hks_CodeGenerator_onFunctionArglistEnd {
struct Target;

struct State {
    uint8_t unk00[0xe88];
    uint32_t valueE88;
    uint8_t unkE8C[0xcc];
    uint8_t flagF58;
    uint8_t unkF59[0x7];
    uint32_t valueF60;
};
Target* hkbInternal_hks_CodeGenerator_getTopFun(Target*);
void hkbInternal_hks_CodeGenerator_updateBlockVars(void* self, uint32_t value);
void hkbInternal_hks_CodeGenerator_growStack(void* self, uint32_t value);

void hkbInternal_hks_CodeGenerator_onFunctionArglistEnd(void* self)
{
    hkbInternal_hks_CodeGenerator_updateBlockVars(self, reinterpret_cast<State*>(hkbInternal_hks_CodeGenerator_getTopFun(reinterpret_cast<Target*>(self)))->valueF60);

    uint32_t flag = reinterpret_cast<State*>(hkbInternal_hks_CodeGenerator_getTopFun(reinterpret_cast<Target*>(self)))->flagF58 & 1;
    uint32_t diff = reinterpret_cast<State*>(hkbInternal_hks_CodeGenerator_getTopFun(reinterpret_cast<Target*>(self)))->valueE88 - flag;
    reinterpret_cast<State*>(hkbInternal_hks_CodeGenerator_getTopFun(reinterpret_cast<Target*>(self)))->valueF60 = diff;

    hkbInternal_hks_CodeGenerator_growStack(self, reinterpret_cast<State*>(hkbInternal_hks_CodeGenerator_getTopFun(reinterpret_cast<Target*>(self)))->valueE88);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onFunctionArglistEnd

// @f4 0x141a23580  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:887
namespace ns_hkbInternal_hks_CodeGenerator_onFunctionParam {
struct Target;

struct Context;

struct State
{
    uint8_t unk00[0xf60];
    uint32_t counter;
};
Target* hkbInternal_hks_CodeGenerator_getTopFun(Target*);
void hkbInternal_hks_CodeGenerator_createLocalVariable_InternString(void*, void*, int, int, void*);

void hkbInternal_hks_CodeGenerator_onFunctionParam(Context* context, void* name)
{
    State* state = reinterpret_cast<State*>(hkbInternal_hks_CodeGenerator_getTopFun(reinterpret_cast<Target*>(context)));
    uint32_t counter = state->counter;
    hkbInternal_hks_CodeGenerator_createLocalVariable_InternString(context, name, counter, hkbInternal::TNONE, 0);
    state = reinterpret_cast<State*>(hkbInternal_hks_CodeGenerator_getTopFun(reinterpret_cast<Target*>(context)));
    ++state->counter;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onFunctionParam

// @f4 0x141a235e0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:893
namespace ns_hkbInternal_hks_CodeGenerator_onFunctionParamVararg {
struct Target;

struct StateBlock
{
    uint8_t unk00[0xf58];
    uint8_t unkF58;
    uint8_t unkF59[7];
    uint32_t unkF60;
};


extern uint8_t str_arg;
Target* hkbInternal_hks_CodeGenerator_getTopFun(Target*);
void hkbInternal_hks_CodeGenerator_createLocalVariable_char(CodeGenerator* owner, uint8_t* data, uint32_t count, int index, uint64_t extra);

void hkbInternal_hks_CodeGenerator_onFunctionParamVararg(CodeGenerator* owner)
{
    StateBlock* state = reinterpret_cast<StateBlock*>(hkbInternal_hks_CodeGenerator_getTopFun(reinterpret_cast<Target*>(owner)));
    uint32_t count = state->unkF60;

    hkbInternal_hks_CodeGenerator_createLocalVariable_char(owner, &str_arg, count, hkbInternal::TNONE, 0);

    state = reinterpret_cast<StateBlock*>(hkbInternal_hks_CodeGenerator_getTopFun(reinterpret_cast<Target*>(owner)));
    ++state->unkF60;

    state = reinterpret_cast<StateBlock*>(hkbInternal_hks_CodeGenerator_getTopFun(reinterpret_cast<Target*>(owner)));
    state->unkF58 = 7;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onFunctionParamVararg

// @f4 0x141a23640  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:911
namespace ns_hkbInternal_hks_CodeGenerator_onFunctionArglistEmpty {
struct Target;

struct State {
    uint8_t unk0000[0xe88];
    uint32_t unk0e88;
    uint8_t unk0e8c[0xf58 - 0xe8c];
    uint8_t unk0f58;
    uint8_t unk0f59[0xf60 - 0xf59];
    uint32_t unk0f60;
};
void hkbInternal_hks_CodeGenerator_updateBlockVars(void*, uint32_t);
Target* hkbInternal_hks_CodeGenerator_getTopFun(Target*);
void hkbInternal_hks_CodeGenerator_growStack(void* obj, uint32_t value);

void hkbInternal_hks_CodeGenerator_onFunctionArglistEmpty(void* obj)
{
    void* self = obj;
    hkbInternal_hks_CodeGenerator_updateBlockVars(self, 0);

    uint32_t flag = reinterpret_cast<State*>(hkbInternal_hks_CodeGenerator_getTopFun(reinterpret_cast<Target*>(self)))->unk0f58 & 1;
    uint32_t count = reinterpret_cast<State*>(hkbInternal_hks_CodeGenerator_getTopFun(reinterpret_cast<Target*>(self)))->unk0e88;
    uint32_t value = count - flag;
    reinterpret_cast<State*>(hkbInternal_hks_CodeGenerator_getTopFun(reinterpret_cast<Target*>(self)))->unk0f60 = value;
    uint32_t total = reinterpret_cast<State*>(hkbInternal_hks_CodeGenerator_getTopFun(reinterpret_cast<Target*>(self)))->unk0e88;
    hkbInternal_hks_CodeGenerator_growStack(self, total);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onFunctionArglistEmpty

// @f4 0x141a236c0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:928
namespace ns_hkbInternal_hks_CodeGenerator_onFunctionBodyStart {
namespace hkbInternal {
namespace hks {

struct TypeInfo {
    uint8_t data[0x18];
};

struct TypeList {
    uint8_t pad00[0x180];
    TypeInfo* begin;
    TypeList* next;
};

struct FunctionGenerationState {
    uint8_t pad00[0x1110];
    TypeList* typeList;
    uint8_t pad1118[8];
    TypeInfo* endMarker;
    TypeInfo* end;
};

enum Opcode {
    OPCODE_141A236C0_9 = 9
};

class CodeGenerator_a236c0 {
public:
    virtual void onFunctionBodyStart();

private:
    uint8_t pad08[0x34];
    int field3C;
};

extern "C" FunctionGenerationState* hkbInternal_hks_CodeGenerator_getTopFun(const CodeGenerator_a236c0* obj) throw();
extern "C" void hkbInternal_hks_CodeGenerator_emitTypeCheck(CodeGenerator_a236c0* obj, const TypeInfo* type, uint32_t index) throw();
extern "C" void hkbInternal_hks_CodeGenerator_appendCodeABC(CodeGenerator_a236c0* obj, Opcode opcode, int a, int b, int c) throw();

// src: PC_PDB_2019 0x141a236c0
void CodeGenerator_a236c0::onFunctionBodyStart()
{
    uint32_t index = 0;
    FunctionGenerationState* state = hkbInternal_hks_CodeGenerator_getTopFun(this);
    if (state->endMarker) {
        TypeList* list = state->typeList;
        TypeInfo* current = list->begin;
        if (current) {
            do {
                hkbInternal_hks_CodeGenerator_emitTypeCheck(this, current, index);
                ++index;
                TypeInfo* blockBegin = list->begin;
                TypeInfo* blockEnd = blockBegin + 0x168 / 0x18;
                if (current == blockEnd) {
                    list = list->next;
                    if (list)
                        current = list->begin;
                    else {
                        current = 0;
                        list = 0;
                    }
                } else {
                    current += 1;
                }
            } while (current != state->end && current);
        }
    }
    if (field3C)
        hkbInternal_hks_CodeGenerator_appendCodeABC(this, OPCODE_141A236C0_9, 0, 1, 0);
}

}
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onFunctionBodyStart

// @f4 0x141a237b0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1056
namespace ns_hkbInternal_hks_CodeGenerator_onFunctionBodyEnd {
struct CodeGenerator;
struct CompilerStateInterface;
struct Object3;

struct CodeGenerator
{
    uint8_t pad0[0x20];
    CompilerStateInterface* m20; // +0x20
};

struct CompilerStateInterface
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual int vf3();
};

struct Object3
{
    uint8_t pad0[0xf64];
    int mf64; // +0xf64
};

Object3* hkbInternal_hks_CodeGenerator_getTopFun(void*);

Object3* hkbInternal_hks_CodeGenerator_onFunctionBodyEnd(CodeGenerator* apArg1)
{
    int result = apArg1->m20->vf3();
    Object3* result2 = hkbInternal_hks_CodeGenerator_getTopFun(apArg1);
    result2->mf64 = result;
    return result2;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onFunctionBodyEnd

// @f4 0x141a237f0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1253
namespace ns_hkbInternal_hks_CodeGenerator_onLocalFunctionStart {
namespace hkbInternal {
namespace hks {
class CodeGenerator {
public:
    virtual void onLocalFunctionStart();
};
}
}

void hkbInternal::hks::CodeGenerator::onLocalFunctionStart()
{
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onLocalFunctionStart

// @f4 0x141a23800  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1258
namespace ns_hkbInternal_hks_CodeGenerator_onLocalFunctionName {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct CodeGenerator;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct CodeGenerator
{
    void onLocalFunctionName(void* name);
    uint8_t pad0[0x4d8];
    unsigned char m4d8; // +0x4d8
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
};

struct Object3
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    int m8; // +0x8
    uint8_t padc[0x2c];
    __int64 m38; // +0x38
    unsigned char m40; // +0x40
    uint8_t pad41[0x1f];
    int m60; // +0x60
    uint8_t pad64[0x4];
    void* m68; // +0x68
};

struct Object4
{
    uint8_t pad0[0xc44];
    int mc44; // +0xc44
};

struct Object5
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void* m18; // +0x18
};

void* hkbInternal_hks_CodeGenerator_getExpStack(void*);
Object4* hkbInternal_hks_CodeGenerator_getTopFun(void*);
void* hkbInternal_hks_CodeGenerator_updateBlockVars(void*, int);
void* hkbInternal_hks_CodeGenerator_createLocalVariable_InternString(void*, void*, int, int, __int64);
void* hkbInternal_hks_CodeGenerator_growStack(void*, int);
Object2* hkbInternal_hks_HksDynamicVector_increment_NamePart(void*, void*);
Object3* hkbInternal_hks_HksDynamicVector_increment_ExpDescription_8(void*);

// src: PC_PDB_2019 0x141a23800
void CodeGenerator::onLocalFunctionName(void* name)
{
    Object2* result = (Object2*)(hkbInternal_hks_HksDynamicVector_increment_NamePart(&this->m4d8, name));
    if (result != 0)
    {
        result->m0 = name;
        result->m8 = 0;
    }
    hkbInternal_hks_CodeGenerator_createLocalVariable_InternString(this, name, 0, hkbInternal::TIFUNCTION, 0);
    void* result3 = hkbInternal_hks_CodeGenerator_getExpStack(this);
    Object3* result4 = hkbInternal_hks_HksDynamicVector_increment_ExpDescription_8(result3);
    if (result4 != 0)
    {
        Object4* result5 = hkbInternal_hks_CodeGenerator_getTopFun(this);
        int value6 = result5->mc44;
        result4->m0 = 6;
        result4->m38 = -1;
        Object5* sub = (Object5*)&result4->m40;
        sub->m10 = &result4->m40;
        sub->m18 = ((uint8_t*)sub - 1);
        result4->m60 = 9;
        result4->m68 = 0;
        result4->m8 = value6;
    }
    hkbInternal_hks_CodeGenerator_growStack(this, 1);
    hkbInternal_hks_CodeGenerator_updateBlockVars(this, 1);
    void* result8 = hkbInternal_hks_CodeGenerator_getExpStack(this);
    hkbInternal_hks_HksDynamicVector_increment_ExpDescription_8(result8);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onLocalFunctionName

// @f4 0x141a238e0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1269
namespace ns_hkbInternal_hks_CodeGenerator_onLocalFunctionEnd {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        // Chunked vector: blocks of N elements in a linked list of nodes; the node holding the end is cached.
        template <typename T, int N, int M>
        class HksDynamicVector
        {
        public:
            struct Node
            {
                T m_elements[N];
                T* m_data;
                Node* m_next;
                Node* m_prev;
            };

            T& operator[](unsigned int index) const
            {
                const unsigned int block = index / N;
                const unsigned int offset = index % N;
                if (m_size / N == block)
                    return m_current->m_data[offset];
                Node* node = m_head;
                for (unsigned int i = 0; i < block; ++i)
                    node = node->m_next;
                return node->m_data[offset];
            }

            unsigned int size() const { return m_size; }
            void decrement();

            lua_State* m_state;
            Node m_firstNode;
            Node* m_head;
            Node* m_current;
            T* m_top;
            T* m_end;
            unsigned int m_size;
            unsigned int m_capacity;
        };

        struct Method
        {
            struct LocalInfo
            {
                void* m_name;
                int m_startpc;
                int m_endpc;
            };
        };

        template <typename T, int N, int M>
        class HksDynamicDestructVector : public HksDynamicVector<T, N, M>
        {
        };

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
        };

        struct BinOperatorEnum
        {
        };

        struct UnOperatorEnum
        {
        };

        class CodeGenerator : public CompilerParseAcceptor, public BinOperatorEnum, public UnOperatorEnum
        {
        public:
            class ExpDescription
            {
            public:
                char m_data[0x70];
            };

            class FunctionGenerationState
            {
            public:
                char m_header[0x3a8];
                HksDynamicVector<unsigned int, 256, 2> m_code;
                char m_pad7f0[0xcd8 - 0x7f0];
                HksDynamicVector<Method::LocalInfo, 16, 2> m_localInfos;
                HksDynamicVector<unsigned short, 16, 2> m_activeLocals;
                unsigned int m_numActiveLocals;
            };

            virtual void onLocalFunctionEnd();

        protected:
            HksDynamicDestructVector<ExpDescription, 8, 2>& getExpStack() const;
            FunctionGenerationState& getTopFun() const;
            void storeVariable(ExpDescription& var, ExpDescription& exp);
        };

        // src: PC_PDB_2019 0x141a238e0
        void CodeGenerator::onLocalFunctionEnd()
        {
            HksDynamicDestructVector<ExpDescription, 8, 2>& expStack = getExpStack();
            ExpDescription& body = *expStack.m_top;
            expStack.decrement();
            storeVariable(*getExpStack().m_top, body);
            const int pc = getTopFun().m_code.size();
            getTopFun().m_localInfos[getTopFun().m_activeLocals[getTopFun().m_numActiveLocals - 1]].m_startpc = pc;
            getExpStack().decrement();
        }
    }
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onLocalFunctionEnd

// @f4 0x141a23a10  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1185
extern uint64_t hkbInternal_hks_CodeGenerator_getExpStack(void);
extern uint64_t hkbInternal_hks_CodeGenerator_getTopFun(uint64_t);
extern void hkbInternal_hks_HksDynamicVector_increment_ExpDescription_8(uint64_t);

void hkbInternal_hks_CodeGenerator_onLocalDefStart(uint64_t self)
{
  uint64_t expStack;
  int64_t topFun;

  expStack = hkbInternal_hks_CodeGenerator_getExpStack();
  hkbInternal_hks_HksDynamicVector_increment_ExpDescription_8((uint64_t)(expStack));
  topFun = hkbInternal_hks_CodeGenerator_getTopFun((uint64_t)(self));
  *(uint32_t *)(topFun + 0x17b0) = 0;
  return;
}

// @f4 0x141a23a50  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1241
namespace ns_hkbInternal_hks_CodeGenerator_onLocalDefEnd {
struct CodeGenerator;
struct Object2;

struct CodeGenerator
{
    uint8_t pad0[0x7dec];
    int m7dec; // +0x7dec
};

struct Object2
{
    uint8_t pad0[0x17b0];
    int m17b0; // +0x17b0
    uint8_t pad17b4[0xc];
    unsigned char m17c0; // +0x17c0
    uint8_t pad17c1[0x58f];
    void* m1d50; // +0x1d50
    uint8_t pad1d58[0x10];
    unsigned char m1d68; // +0x1d68
};

void* hkbInternal_hks_CodeGenerator_getExpStack(void*);
Object2* hkbInternal_hks_CodeGenerator_getTopFun(void*);
void hkbInternal_hks_CodeGenerator_updateBlockVars(void*, int);
void hkbInternal_hks_CodeGenerator_fixExpressionForAssignment(void*, int, int);
void hkbInternal_hks_CodeGenerator_FunctionGenerationState_ExpListEntry_dtor(void*);
void hkbInternal_hks_HksDynamicVector_decrement_ExpDescription(void*);
void hkbInternal_hks_HksDynamicVector_decrement_ExpListEntry(void*);
void hkbInternal_hks_HksDynamicVector_reset(void*);

void hkbInternal_hks_CodeGenerator_onLocalDefEnd(CodeGenerator* apArg1)
{
    Object2* result = hkbInternal_hks_CodeGenerator_getTopFun(apArg1);
    hkbInternal_hks_CodeGenerator_fixExpressionForAssignment(apArg1, result->m17b0, apArg1->m7dec);
    Object2* result3 = hkbInternal_hks_CodeGenerator_getTopFun(apArg1);
    hkbInternal_hks_CodeGenerator_updateBlockVars(apArg1, result3->m17b0);
    void* result5 = hkbInternal_hks_CodeGenerator_getExpStack(apArg1);
    hkbInternal_hks_HksDynamicVector_decrement_ExpDescription(result5);
    Object2* result7 = hkbInternal_hks_CodeGenerator_getTopFun(apArg1);
    hkbInternal_hks_HksDynamicVector_reset(&result7->m1d68);
    if (apArg1->m7dec != 0)
    {
        Object2* result9 = hkbInternal_hks_CodeGenerator_getTopFun(apArg1);
        void* value10 = result9->m1d50;
        hkbInternal_hks_HksDynamicVector_decrement_ExpListEntry(&result9->m17c0);
        hkbInternal_hks_CodeGenerator_FunctionGenerationState_ExpListEntry_dtor(value10);
        return;
    }
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onLocalDefEnd

// @f4 0x141a23af0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1192
namespace ns_hkbInternal_hks_CodeGenerator_onLocalDefined {
namespace hkbInternal {

enum HksObjectType
{
    HKS_OBJECT_ANY = -1
};

namespace hks {

class StructProto;
class InternString;

template <class T, int N, int M>
class HksDynamicVector
{
public:
    T& increment() throw();
    T* m_data;
    unsigned int m_size;
};

class CodeGenerator
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void onLocalDefined(InternString* name);

protected:
    class FunctionGenerationState
    {
    public:
        class TypeInfo
        {
        public:
            TypeInfo(HksObjectType type) throw() : m_type(type), m_proto(0), m_flag(0) {}
            HksObjectType m_type;
            int pad04;
            const StructProto* m_proto;
            int m_flag;
            int pad14;
        };

        char pad0000[0x17b0];
        unsigned int m_numLocals;       // 0x17b0
        char pad17b4[0x1d68 - 0x17b4];
        HksDynamicVector<TypeInfo, 4, 2> m_types;   // 0x1d68
    };

    FunctionGenerationState& getTopFun() const throw();
    void createLocalVariable(InternString* name, unsigned int reg, HksObjectType type, const StructProto* proto) throw();
};

// src: PC_PDB_2019 0x141a23af0
void CodeGenerator::onLocalDefined(InternString* name)
{
    createLocalVariable(name, getTopFun().m_numLocals, HKS_OBJECT_ANY, 0);
    ++getTopFun().m_numLocals;
    getTopFun().m_types.increment() = FunctionGenerationState::TypeInfo(HKS_OBJECT_ANY);
}

} }
}   // namespace ns_hkbInternal_hks_CodeGenerator_onLocalDefined

// @f4 0x141a23d30  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1230
namespace ns_hkbInternal_hks_CodeGenerator_onLocalDefAssignmentEnd {
namespace hkbInternal { namespace hks {
class CodeGenerator { public: unsigned int unmodeledState[8057]; unsigned int numExpressions; virtual void onLocalDefAssignmentEnd(unsigned int numExpressions); };
// src: PC_PDB_2019 0x141a23d30
void CodeGenerator::onLocalDefAssignmentEnd(unsigned int count) { numExpressions = count; }
} }
}   // namespace ns_hkbInternal_hks_CodeGenerator_onLocalDefAssignmentEnd

// @f4 0x141a23d40  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1235
namespace ns_hkbInternal_hks_CodeGenerator_onLocalDefNoAssignment {
struct Object;
struct CodeGenerator;

struct Object
{
    int m0; // +0x0
};

struct CodeGenerator
{
    uint8_t pad0[0x7dec];
    int m_assignmentNumExpressions; // +0x7dec
};

Object* hkbInternal_hks_CodeGenerator_getTopExp(void*);

void hkbInternal_hks_CodeGenerator_onLocalDefNoAssignment(CodeGenerator* apArg1)
{
    hkbInternal_hks_CodeGenerator_getTopExp(apArg1)->m0 = 0;
    apArg1->m_assignmentNumExpressions = 0;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onLocalDefNoAssignment

// @f4 0x141a23d70  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1137
void hkbInternal_hks_CodeGenerator_appendReturn(void*, int, int);

void hkbInternal_hks_CodeGenerator_onReturnEmpty(void* apArg1)
{
    hkbInternal_hks_CodeGenerator_appendReturn(apArg1, 0, 0);
}

// @f4 0x141a23d80  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1142
extern uint64_t hkbInternal_hks_CodeGenerator_getExpStack(void);
extern uint64_t hkbInternal_hks_CodeGenerator_getTopFun(uint64_t);
extern void hkbInternal_hks_CodeGenerator_FunctionGenerationState_ExpListEntry_ctor(uint64_t, uint64_t);
extern void hkbInternal_hks_HksDynamicVector_increment_ExpDescription_8(uint64_t);
extern uint64_t hkbInternal_hks_HksDynamicVector_increment_ExpListEntry(uint64_t);

void hkbInternal_hks_CodeGenerator_onReturnListStart(int64_t self)
{
  uint64_t expStack;
  int64_t value2;

  expStack = hkbInternal_hks_CodeGenerator_getExpStack();
  hkbInternal_hks_HksDynamicVector_increment_ExpDescription_8((uint64_t)(expStack));
  value2 = hkbInternal_hks_CodeGenerator_getTopFun((uint64_t)(self));
  value2 = hkbInternal_hks_HksDynamicVector_increment_ExpListEntry((uint64_t)(value2 + 0x17c0));
  if (value2 == 0) {
    return;
  }
  hkbInternal_hks_CodeGenerator_FunctionGenerationState_ExpListEntry_ctor((uint64_t)(value2), (uint64_t)(*(uint64_t *)(self + 0x10)));
  return;
}
